#line 1 "./pubkey/dh/../../pubkey/dh/dh_meth.c"
/* Faydark: RSA's, written from retail's code: a DH key is a list of items (p, g...) and a public key context. Of SSLeay's
 * crypto/dh/ only the names are left. */
#include <stdio.h>
#include "cryptlib.h"
#include "dh.h"
#include "pk.h"
#include "r_os.h"

#define DH_ITEMS	18

#define DH_FLAG_CTX_SET	0x100

static PK_METHOD *(*default_DH_meth)()=PK_METH_dh;

DH *DH_new_meth(meth)
PK_METHOD *meth;
	{
	DH *dh,*ret=NULL;

	if (meth == NULL)
		{
		DHerr(DH_F_DH_NEW_METH,DH_R_NOT_SET);
		return(NULL);
		}
	dh=(DH *)Malloc(sizeof(DH));
	if (dh == NULL)
		{
		DHerr(DH_F_DH_NEW_METH,ERR_R_MALLOC_FAILURE);
		return(NULL);
		}
	memset(dh,0,sizeof(DH));
	dh->meth=meth;
	if ((dh->ctx=PK_CTX_new()) == NULL) goto err;
	if ((dh->items=R_EITEMS_new()) == NULL) goto err;
	dh->references=1;
	ret=dh;
	R_EITEMS_add(dh->items,1,2,0,(unsigned char *)R_rand_get_default(),0,0);
	dh=NULL;
err:
	if (dh != NULL)
		{
		if (dh->ctx != NULL) PK_CTX_free(dh->ctx);
		if (dh->items != NULL) R_EITEMS_free(dh->items);
		Free(dh);
		}
	return(ret);
	}

DH *DH_new()
	{
	return(DH_new_meth(default_DH_meth()));
	}

void DH_set_default_meth(meth)
PK_METHOD *(*meth)();
	{
	default_DH_meth=meth;
	}

void DH_free(r)
DH *r;
	{
	int i;

	if (r == NULL) return;

#line 112
	i=CRYPTO_add(&r->references,-1,CRYPTO_LOCK_DH_METHOD);
	if (i > 0) return;

	if (r->ctx != NULL) PK_CTX_free(r->ctx);
	if (r->items != NULL) R_EITEMS_free(r->items);
	Free(r);
	}

int DH_size(dh)
DH *dh;
	{
	int ret=0;
	R_EITEM *item;

	if (R_EITEMS_find_item(dh->items,DH_ITEMS,DH_ITEM_P,NULL,&item,0) == 0)
		{
		ret=item->len;
		if ((ret > 0) && (item->data[0] == 0)) ret--;
		}
	return(ret);
	}

int DH_set(dh,id,data,len)
DH *dh;
int id;
unsigned char *data;
int len;
	{
	return(R_EITEMS_add(dh->items,DH_ITEMS,id,2,data,len,
		R_EITEM_FLAG_REPLACE|R_EITEM_FLAG_DATA));
	}

int DH_get(dh,id,data,len)
DH *dh;
int id;
unsigned char **data;
int *len;
	{
	R_EITEM *item=NULL,tmp;
	int again=1;

	for (;;)
		{
		if (R_EITEMS_find_item(dh->items,DH_ITEMS,id,NULL,&item,0) == 0)
			{
			if (data != NULL) *data=item->data;
			if (len != NULL) *len=item->len;
			return(0);
			}
		if ((dh->ctx == NULL) || !again) break;
		again=0;
		R_EITEM_init(&tmp);
		if (PK_get_eitem(dh->ctx,&tmp,id,0) != 0) break;
		if (tmp.len == 0)
			{
			R_EITEM_free(&tmp);
			break;
			}
		if (R_EITEMS_add(dh->items,DH_ITEMS,id,2,tmp.data,tmp.len,
			R_EITEM_FLAG_REPLACE|R_EITEM_FLAG_DATA) != 0)
			{
			R_EITEM_free(&tmp);
			break;
			}
		R_EITEM_free(&tmp);
		}
	if (data != NULL) *data=NULL;
	if (len != NULL) *len=0;
	return(1);
	}

int DH_generate_key(dh)
DH *dh;
	{
	if (!(dh->flags & DH_FLAG_CTX_SET))
		{
		dh->flags|=DH_FLAG_CTX_SET;
		PK_CTX_set(dh->ctx,dh->meth,dh->items,0,0);
		}
	return(PK_phase1(dh->ctx,0) == 0);
	}

int DH_compute_key(key,keylen,max,pub,publen,dh)
unsigned char *key;
int *keylen;
int max;
unsigned char *pub;
int publen;
DH *dh;
	{
	int len,i;

	if (!(dh->flags & DH_FLAG_CTX_SET))
		{
		dh->flags|=DH_FLAG_CTX_SET;
		PK_CTX_set(dh->ctx,dh->meth,dh->items,0,0);
		}
	i=PK_phase2(dh->ctx,key,&len,max,pub,publen,0);
	if (keylen != NULL) *keylen=len;
	return((i != 0)?0:len);
	}

DH *DH_params_dup(dh)
DH *dh;
	{
	DH *ret;

	ret=DH_new_meth(dh->meth);
	if (ret == NULL) return(NULL);
	if (R_EITEMS_dup(ret->items,dh->items,R_EITEM_FLAG_REPLACE|R_EITEM_FLAG_DATA) == NULL)
		{
		DH_free(ret);
		return(NULL);
		}
	R_EITEMS_delete(ret->items,DH_ITEMS,DH_ITEM_PUB_KEY,0);
	R_EITEMS_delete(ret->items,DH_ITEMS,DH_ITEM_PRIV_KEY,0);
	return(ret);
	}

int SSL_enable_DH()
	{
	DH_set_default_meth(PK_METH_dh);
	return(1);
	}
