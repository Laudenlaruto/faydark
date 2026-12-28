#line 1 "./pubkey/rsa/../../pubkey/rsa/rsa_pk.c"
/* Faydark: RSA's, written from retail's code: an RSA key is a list of items (n, e...) and a public key context. Of SSLeay's
 * crypto/rsa/ only the names are left. */
#include <stdio.h>
#include "cryptlib.h"
#include "rsa.h"
#include "evp.h"
#include "objects.h"
#include "pk.h"
#include "r_os.h"

static RSA_METHOD *(*default_RSA_meth)()=PK_METH_rsa_pkcs1_SSLv23;

RSA *RSA_new_meth(meth)
RSA_METHOD *meth;
	{
	RSA *rsa,*ret=NULL;

	if (meth == NULL)
		{
		RSAerr(RSA_F_RSA_NEW_METH,RSA_R_NOT_SET);
		return(NULL);
		}
	rsa=(RSA *)Malloc(sizeof(RSA));
	if (rsa == NULL)
		{
		RSAerr(RSA_F_RSA_NEW_METH,ERR_R_MALLOC_FAILURE);
		return(NULL);
		}
	memset(rsa,0,sizeof(RSA));
	rsa->meth=meth;
	rsa->references=1;
	rsa->ctx=NULL;
	rsa->cb_data=NULL;
	if ((rsa->items=R_EITEMS_new()) == NULL) goto err;
	rsa->references=1;
	R_EITEMS_add(rsa->items,1,2,0,(unsigned char *)R_rand_get_default(),0,0);
	R_EITEMS_add(rsa->items,1,3,0,NULL,0,0);
	ret=rsa;
	rsa=NULL;
err:
	if (rsa == NULL) return(ret);
	if (rsa->items != NULL) R_EITEMS_free(rsa->items);
	Free(rsa);
	return(ret);
	}

void RSA_free(r)
RSA *r;
	{
	int i;

	if (r == NULL) return;

#line 219
	i=CRYPTO_add(&r->references,-1,CRYPTO_LOCK_RSA);
	if (i > 0) return;

	if (r->ctx != NULL) PK_CTX_free(r->ctx);
	if (r->items != NULL) R_EITEMS_free(r->items);
	if (r->cb_data != NULL) Free(r->cb_data);
	Free(r);
	}

RSA *RSA_new()
	{
	return(RSA_new_meth(default_RSA_meth()));
	}

void RSA_set_default_meth(meth)
RSA_METHOD *(*meth)();
	{
	default_RSA_meth=meth;
	}

int RSA_get(r,id,data,len)
RSA *r;
int id;
unsigned char **data;
int *len;
	{
	R_EITEM *item;

	R_EITEMS_find_item(r->items,16,id,NULL,&item,0);
	if (item != NULL)
		{
		if (data != NULL) *data=item->data;
		if (len != NULL) *len=item->len;
		return(0);
		}
	if (data != NULL) *data=NULL;
	if (len != NULL) *len=0;
	return(0);
	}

int RSA_set(r,id,data,len)
RSA *r;
int id;
unsigned char *data;
int len;
	{
	return(R_EITEMS_add(r->items,16,id,0,data,len,
		R_EITEM_FLAG_REPLACE|R_EITEM_FLAG_DATA) == 0);
	}

int RSA_size(r)
RSA *r;
	{
	int ret=0,index;
	R_EITEM *item;

	item=NULL;
	index=0;
	R_EITEMS_find_item(r->items,16,R_ITEM_RSA_N,&index,&item,0);
	if (item != NULL)
		{
		ret=item->len;
		if (item->data[0] == 0) ret--;
		}
	return(ret);
	}

int RSA_verify(dtype, m, m_len, sigbuf, siglen, rsa)
int dtype;
unsigned char *m;
unsigned int m_len;
unsigned char *sigbuf;
unsigned int siglen;
RSA *rsa;
	{
	PK_CTX *ctx;
	R_EITEM *item=NULL;
	int index=0;
	unsigned int len;
	int ret=0;
	unsigned char *s=NULL;

	if ((ctx=rsa_get_pk_ctx(rsa)) == NULL) goto err;
	if (R_EITEMS_find_item(rsa->items,16,R_ITEM_RSA_N,&index,&item,0) != 0) goto err;
	if (item == NULL) goto err;
	len=item->len;
	s=(unsigned char *)Malloc(len);
	if (s == NULL) goto err;
	if (PK_pub_dec(ctx,s,&len,len,sigbuf,siglen,0) != 0) goto err;
	if ((m_len != 0) && (m_len < len) && (memcmp(m,&(s[len-m_len]),m_len) == 0))
		ret=1;
	else
		ret=0;
err:
	if (s != NULL) Free(s);
	return(ret);
	}

int RSA_sign(type,m,m_len,sigret,siglen,rsa)
int type;
unsigned char *m;
unsigned int m_len;
unsigned char *sigret;
unsigned int *siglen;
RSA *rsa;
	{
	int ret= -1,size,len;
	char *oid;
	PK_CTX *ctx;

	if ((ctx=rsa_get_pk_ctx(rsa)) == NULL) goto err;
	if (PK_get_info(ctx,PK_GET_SIZE,0,&size) != 0) goto err;
	switch (type)
		{
	case NID_md5:
		oid="\x2a\x86\x48\x86\xf7\x0d\x02\x05";
		break;
	case NID_sha:
		oid="\x2b\x0e\x03\x02\x12";
		break;
	case NID_sha1:
		oid="\x2b\x0e\x03\x02\x1a";
		break;
	case NID_md2:
		oid="\x2a\x86\x48\x86\xf7\x0d\x02\x02";
		break;
	case NID_ripemd160:
		oid="\x2b\x24\x03\x02\x01";
		break;
	default:
		goto err;
		}
	PK_encode_pkcs1_digest(sigret,&len,10000,oid,m,m_len);
	if (PK_sign(ctx,sigret,siglen,size,sigret,len,0) == 0)
		ret=size;
err:
	return(ret);
	}

int RSA_public_encrypt(flen, from, to, rsa, padding)
int flen;
unsigned char *from;
unsigned char *to;
RSA *rsa;
int padding;
	{
	int ret=0,len,mode;
	PK_CTX *ctx;

	mode=(padding == RSA_SSLV23_PADDING)?2048:0;
	if ((ctx=rsa_get_pk_ctx(rsa)) != NULL)
		{
		if (PK_pub_enc(ctx,to,&len,(unsigned int)-1,from,flen,mode) == 0)
			ret=len;
		}
	return(ret);
	}

int RSA_private_encrypt(flen, from, to, rsa, padding)
int flen;
unsigned char *from;
unsigned char *to;
RSA *rsa;
int padding;
	{
	int ret=0,len,mode;
	PK_CTX *ctx;

	mode=(padding == RSA_SSLV23_PADDING)?2048:0;
	if ((ctx=rsa_get_pk_ctx(rsa)) != NULL)
		{
		if (PK_priv_enc(ctx,to,&len,(unsigned int)-1,from,flen,mode) == 0)
			ret=len;
		}
	return(ret);
	}

int RSA_public_decrypt(flen, from, to, rsa, padding)
int flen;
unsigned char *from;
unsigned char *to;
RSA *rsa;
int padding;
	{
	int ret=0,len,mode;
	PK_CTX *ctx;

	mode=(padding == RSA_SSLV23_PADDING)?2048:0;
	if ((ctx=rsa_get_pk_ctx(rsa)) != NULL)
		{
		if (PK_pub_dec(ctx,to,&len,(unsigned int)-1,from,flen,mode) == 0)
			ret=len;
		}
	return(ret);
	}

RSA *d2i_RSAPublicKey(a,pp,length)
RSA **a;
unsigned char **pp;
long length;
	{
	RSA *ret=NULL;
	long len;

	if (a != NULL) ret= *a;
	if (ret == NULL)
		{
		if ((ret=RSA_new()) == NULL) goto err;
		}
	if ((PK_decode_rsa_public_key(ret->items,*pp,length,&len) != 0) ||
		(R_EITEMS_compact(ret->items,0) != 0))
		{
		if ((a == NULL) || (ret != *a)) RSA_free(ret);
		ret=NULL;
		}
err:
	if ((a != NULL) && (ret != NULL)) *a=ret;
	return(ret);
	}

RSA *d2i_RSAPrivateKey(a,pp,length)
RSA **a;
unsigned char **pp;
long length;
	{
	RSA *ret=NULL;
	long len;

	if (a != NULL) ret= *a;
	if (ret == NULL)
		{
		if ((ret=RSA_new()) == NULL) goto err;
		}
	if ((PK_decode_rsa_private_key(ret->items,*pp,length,&len) != 0) ||
		(R_EITEMS_compact(ret->items,0) != 0))
		{
		if ((a == NULL) || (*a != ret)) RSA_free(ret);
		ret=NULL;
		}
err:
	if ((ret != NULL) && (a != NULL)) *a=ret;
	return(ret);
	}

int i2d_RSAPublicKey(a,pp)
RSA *a;
unsigned char **pp;
	{
	int ret= -1;
	long len;

	if (PK_encode_rsa_public_key(a->items,NULL,&len,0) == 0)
		{
		ret=(int)len;
		if (pp != NULL)
			{
			if (PK_encode_rsa_public_key(a->items,*pp,&len,len) != 0)
				ret= -1;
			}
		}
	return(ret);
	}

RSA *RSA_dup(r)
RSA *r;
	{
	RSA *ret;

	ret=RSA_new_meth(r->meth);
	if (ret == NULL) return(NULL);
	if (R_EITEMS_dup(ret->items,r->items,R_EITEM_FLAG_REPLACE|R_EITEM_FLAG_DATA) == NULL)
		goto err;
	if (r->cb_data != NULL)
		{
		ret->cb_data=(RSA_CB_DATA *)Malloc(sizeof(RSA_CB_DATA));
		if (ret->cb_data == NULL) goto err;
		ret->cb_data->unknown0=r->cb_data->unknown0;
		ret->cb_data->unknown4=r->cb_data->unknown4;
		ret->cb_data->unknown8=r->cb_data->unknown8;
		}
	return(ret);
err:
	if (ret != NULL) RSA_free(ret);
	return(NULL);
	}

int RSA_flags(r)
RSA *r;
	{
	return((r == NULL)?0:r->flags);
	}

PK_CTX *rsa_get_pk_ctx(r)
RSA *r;
	{
	PK_CTX *ctx;

	if (r->ctx == NULL)
		{
#line 850
		CRYPTO_w_lock(CRYPTO_LOCK_RSA);
		if (r->ctx == NULL)
			{
			ctx=PK_CTX_new();
			if (ctx != NULL)
				{
				if (PK_CTX_set(ctx,r->meth,r->items,0,0) != 0)
					{
					PK_CTX_free(ctx);
					ctx=NULL;
					}
				else
					r->ctx=ctx;
				}
			}
		else
			ctx=r->ctx;
#line 871
		CRYPTO_w_unlock(CRYPTO_LOCK_RSA);
		}
	else
		ctx=r->ctx;
	return(ctx);
	}

