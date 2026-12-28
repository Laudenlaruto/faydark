/* crypto/pk/pk_dh.c */
/* Faydark: RSA's own, written from retail's code; not in SSLeay */
#include <stdio.h>
#include "cryptlib.h"
#include "r_os.h"
#include "r_eitem.h"
#include "bn_me.h"
#include "dh.h"
#include "pk.h"

typedef struct pk_dh_sslc_st
	{
	int unknown0;
	int flags;
	int bits;		/* of the private key */
	BIGNUM p;
	BIGNUM g;
	BIGNUM pub_key;
	BIGNUM priv_key;
	R_RAND *rand;
	R_CALLBACK *cb;
	BN_ME_CTX *me;
	} PK_DH_SSLC;

#define PK_DH_HAS_PARAMS	0x01
#define PK_DH_HAS_PUB_KEY	0x02
#define PK_DH_HAS_PRIV_KEY	0x04

#define DH_DATA(ctx)	((PK_DH_SSLC *)(ctx)->data)

int pk_dh_sslc_init(PK_CTX *ctx, R_EITEMS *items);
int pk_dh_sslc_cleanup(PK_CTX *ctx);
int pk_dh_sslc_generate_key(PK_CTX *ctx, int op, int unknown, int arg);
int pk_dh_sslc_compute_key(PK_CTX *ctx, int op, unsigned char *out, int *outl, unsigned int max, unsigned char *in, int inl);
int pk_dh_sslc_final(PK_CTX *ctx, int op, unsigned char *out, int *outl);
int pk_dh_sslc_get(PK_CTX *ctx, int what, int id, void *out);
int pk_unimplemented();

PK_METHOD *PK_METH_dh()
	{
	static PK_METHOD dh_method={
		pk_dh_sslc_init,
		(void (*)())pk_dh_sslc_cleanup,
		pk_dh_sslc_generate_key,
		pk_dh_sslc_compute_key,
		pk_dh_sslc_final,
		pk_unimplemented,
		pk_dh_sslc_get,
		NULL,
		};

	return(&dh_method);
	}

int pk_dh_sslc_cleanup(PK_CTX *ctx)
	{
	PK_DH_SSLC *dh=DH_DATA(ctx);

	if (dh == NULL) return(0);
	BN_free(&(dh->p));
	BN_free(&(dh->g));
	BN_free(&(dh->pub_key));
	BN_free(&(dh->priv_key));
	if (dh->me != NULL) BN_ME_CTX_free(dh->me);
	Free(dh);
	return(0);
	}

int pk_dh_sslc_init(PK_CTX *ctx, R_EITEMS *items)
	{
	PK_DH_SSLC *dh;
	BN_CTX *bn_ctx;
	R_EITEM *item;
	int index,ret=1;

	if ((bn_ctx=BN_CTX_new()) == NULL) return(1);
	dh=DH_DATA(ctx);
	if (dh != NULL) pk_dh_sslc_cleanup(ctx);
	dh=(PK_DH_SSLC *)Malloc(sizeof(PK_DH_SSLC));
	if (dh == NULL) goto end;
	memset(dh,0,sizeof(PK_DH_SSLC));
	ctx->data=(char *)dh;
	BN_init(&(dh->p));
	BN_init(&(dh->g));
	BN_init(&(dh->pub_key));
	BN_init(&(dh->priv_key));
	dh->flags=0;

	index=0;
	R_EITEMS_find_item(items,1,2,&index,&item,R_EITEM_FLAG_WRAP);
	dh->rand=(item != NULL)?(R_RAND *)item->data:NULL;
	R_EITEMS_find_item(items,1,3,&index,&item,R_EITEM_FLAG_WRAP);
	dh->cb=(item != NULL)?(R_CALLBACK *)item->data:NULL;

	index=0;
	R_EITEMS_find_item(items,DH_ITEMS,DH_ITEM_P,&index,&item,R_EITEM_FLAG_WRAP);
	if (item == NULL) goto end;
	BN_bin2bn(item->data,item->len,&(dh->p));
	if (!BN_is_odd(&(dh->p))) goto end;
	R_EITEMS_find_item(items,DH_ITEMS,DH_ITEM_G,&index,&item,R_EITEM_FLAG_WRAP);
	if (item == NULL) goto end;
	BN_bin2bn(item->data,item->len,&(dh->g));
	dh->flags|=PK_DH_HAS_PARAMS;
	BN_ME_CTX_new(NULL,&(dh->me));
	if (BN_ME_CTX_set(dh->me,&(dh->p),BN_ME_MODULUS,0,bn_ctx) != 0) goto end;

	R_EITEMS_find_item(items,DH_ITEMS,DH_ITEM_BITS,&index,&item,R_EITEM_FLAG_WRAP);
	index=BN_num_bits(&(dh->p));
	if (item == NULL)
		dh->bits=index;
	else
		dh->bits=(index < item->len)?index:item->len;

	if (R_EITEMS_find_item(items,DH_ITEMS,DH_ITEM_PRIV_KEY,&index,&item,R_EITEM_FLAG_WRAP) == 0)
		{
		BN_bin2bn(item->data,item->len,&(dh->priv_key));
		dh->flags|=PK_DH_HAS_PRIV_KEY;
		}
	if (R_EITEMS_find_item(items,DH_ITEMS,DH_ITEM_PUB_KEY,&index,&item,R_EITEM_FLAG_WRAP) == 0)
		{
		BN_bin2bn(item->data,item->len,&(dh->pub_key));
		dh->flags|=PK_DH_HAS_PUB_KEY;
		}
	ret=0;
end:
	if (bn_ctx != NULL) BN_CTX_free(bn_ctx);
	return(ret);
	}

int pk_dh_sslc_generate_key(PK_CTX *ctx, int op, int unknown, int arg)
	{
	PK_DH_SSLC *dh;
	BN_CTX *bn_ctx;
	int ret;

	if (op != PK_OP_PHASE1) return(2);
	if ((bn_ctx=BN_CTX_new()) == NULL) return(1);
	dh=DH_DATA(ctx);
	if (!(dh->flags & PK_DH_HAS_PARAMS))
		{
		ret=3;
		goto end;
		}
	if (dh->rand == NULL)
		{
		ret=4;
		goto end;
		}
	/* with arg 1 a private key that is there is used again */
	if (!(arg & 1) || !(dh->flags & PK_DH_HAS_PRIV_KEY))
		BN_rand(&(dh->priv_key),dh->rand,dh->bits,1,0);
	ret=BN_ME_CTX_mod_exp(dh->me,&(dh->pub_key),&(dh->g),&(dh->priv_key),NULL,bn_ctx);
	if (ret == 0)
		dh->flags|=PK_DH_HAS_PUB_KEY|PK_DH_HAS_PRIV_KEY;
end:
	if (bn_ctx != NULL) BN_CTX_free(bn_ctx);
	return(ret);
	}

int pk_dh_sslc_compute_key(PK_CTX *ctx, int op, unsigned char *out, int *outl, unsigned int max, unsigned char *in, int inl)
	{
	PK_DH_SSLC *dh;
	BN_CTX *bn_ctx;
	BIGNUM peer,key;
	int ret=1,size,pad;

	if (op != PK_OP_PHASE2) return(2);
	if ((bn_ctx=BN_CTX_new()) == NULL) return(1);
	BN_init(&peer);
	BN_init(&key);
	dh=DH_DATA(ctx);
	if ((dh->flags & (PK_DH_HAS_PARAMS|PK_DH_HAS_PRIV_KEY)) != (PK_DH_HAS_PARAMS|PK_DH_HAS_PRIV_KEY))
		{
		ret=3;
		goto end;
		}
	size=BN_num_bytes(&(dh->p));
	if (max < size)
		{
		ret=4;
		goto end;
		}
	BN_bin2bn(in,inl,&peer);
	if (BN_is_zero(&peer) || BN_is_one(&peer))
		{
		ret=5;
		goto end;
		}
	ret=BN_ME_CTX_mod_exp(dh->me,&key,&peer,&(dh->priv_key),NULL,bn_ctx);
	if (ret != 0) goto end;
	/* zeros in front */
	pad=size-BN_num_bytes(&key);
	if (pad != 0) memset(out,0,pad);
	*outl=BN_bn2bin(&key,&(out[pad]))+pad;
end:
	if (bn_ctx != NULL) BN_CTX_free(bn_ctx);
	BN_free(&peer);
	BN_free(&key);
	return(ret);
	}

int pk_dh_sslc_final(PK_CTX *ctx, int op, unsigned char *out, int *outl)
	{
	PK_DH_SSLC *dh;
	int size,n,pad;

	if (op != PK_OP_GET_PUBKEY) return(2);
	dh=DH_DATA(ctx);
	if (!(dh->flags & PK_DH_HAS_PUB_KEY)) return(3);
	size=BN_num_bytes(&(dh->p));
	n=BN_num_bytes(&(dh->pub_key));
	pad=size-n;
	if (out != NULL)
		{
		/* zeros in front */
		if (pad != 0) memset(out,0,pad);
		*outl=BN_bn2bin(&(dh->pub_key),&(out[pad]))+pad;
		}
	else
		*outl=n+pad;
	return(0);
	}

int pk_dh_sslc_get(PK_CTX *ctx, int what, int id, void *out)
	{
	PK_DH_SSLC *dh;
	BIGNUM *bn;
	unsigned char *p;
	int n;
	R_EITEM *item;
	char *name;

	if ((ctx == NULL) || ((dh=DH_DATA(ctx)) == NULL)) return(2);
	if (what == PK_GET_EITEM)
		{
		item=(R_EITEM *)out;
		if (item == NULL) return(2);
		if (id == DH_ITEM_PRIV_KEY)
			bn= &(dh->priv_key);
		else if ((id == DH_ITEM_PUB_KEY) && (dh->flags & PK_DH_HAS_PUB_KEY))
			bn= &(dh->pub_key);
		else if (id == DH_ITEM_P)
			bn= &(dh->p);
		else if (id == DH_ITEM_G)
			bn= &(dh->g);
		else
			return(2);
		if (bn == NULL) return(3);
		n=BN_num_bytes(bn);
		if ((p=(unsigned char *)Malloc(n)) == NULL) return(1);
		BN_bn2bin(bn,p);
		R_EITEM_set(item,DH_ITEMS,id,p,n,0);
		item->unknown8=2;
		item->flags|=R_EITEM_FLAG_DATA;
		return(0);
		}
	else if (what == PK_GET_NAME)
		{
		if ((dh->me == NULL) || (dh->me->meth == NULL))
			*((char **)out)="-";
		else
			*((char **)out)=dh->me->meth->name;
		goto end;
		}
	else if (what == PK_GET_SIZE)
		{
		*((int *)out)=BN_num_bytes(&(dh->p));
		goto end;
		}
end:
	return(0);
	}
