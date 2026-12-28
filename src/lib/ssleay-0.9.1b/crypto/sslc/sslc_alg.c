/* Faydark: RSA's, written from retail's code. SSLeay has none of it. */
#include <stdio.h>
#include "cryptlib.h"
#include "evp.h"
#include "hmac.h"
#include "pk.h"
#include "r_os.h"
#include "r_crypto.h"

#define CIPHER(ctx)	((EVP_CIPHER_CTX *)(ctx)->data)
#define DIGEST(ctx)	((HMAC_CTX *)(ctx)->data)
#define PKCTX(ctx)	((PK_CTX *)(ctx)->data)

int crypto_sslc_digest_init(CRYPTO_CTX *ctx, R_DATA *key)
	{
	int ret=0,len;
	unsigned char *data;

	if (!EVP_DigestInit(DIGEST(ctx)->md_ctx,DIGEST(ctx)->md))
		{
		ret=R_ERROR_FAILED;
		goto end;
		}
	if (ctx->mode == CRYPTO_MODE_HMAC)
		{
		data=NULL;
		len=0;
		if (key != NULL)
			{
			len=key->length;
			if (key->length > HMAC_MAX_MD_CBLOCK)
				{
				ret=R_ERROR_BAD_LENGTH;
				goto end;
				}
			data=key->data;
			}
		ret=HMAC_Init(DIGEST(ctx),data,len,DIGEST(ctx)->md)?0:R_ERROR_FAILED;
		}
end:
	return(ret);
	}

int crypto_sslc_digest_update(CRYPTO_CTX *ctx, unsigned char *data, unsigned int len)
	{
	if (ctx->mode == CRYPTO_MODE_HMAC)
		HMAC_Update(DIGEST(ctx),data,len);
	else
		EVP_DigestUpdate(DIGEST(ctx)->md_ctx,data,len);
	return(0);
	}

int crypto_sslc_digest_final(CRYPTO_CTX *ctx, unsigned char *md, unsigned int *len)
	{
	int ret=0;

	if (ctx->mode == CRYPTO_MODE_HMAC)
		{
		if (!HMAC_Final(DIGEST(ctx),md,len))
			ret=R_ERROR_FAILED;
		}
	else
		EVP_DigestFinal(DIGEST(ctx)->md_ctx,md,len);
	return(ret);
	}

int crypto_sslc_dh_key_exch_init(CRYPTO_CTX *ctx, R_EITEMS *items)
	{
	int ret=0;

	if (items == NULL)
		{
		ret=R_ERROR_NULL_ARG;
		goto end;
		}
	if (ctx->data == NULL)
		{
		ret=R_ERROR_NOT_SUPPORTED;
		goto end;
		}
	R_EITEMS_add(items,1,2,0,(unsigned char *)R_rand_get_default(),0,0);
	PK_CTX_set(PKCTX(ctx),PK_METH_dh(),items,0,0);
end:
	return(ret);
	}

int crypto_sslc_ecdh_key_exch_init(CRYPTO_CTX *ctx, R_EITEMS *items)
	{
	return(0);
	}

int crypto_sslc_ecdh_key_exch_phase_1(CRYPTO_CTX *ctx, unsigned char *out, unsigned int *outl)
	{
	if (memset(out,0,128) == NULL)
		return(R_ERROR_FAILED);
	*outl=128;
	return(0);
	}

int crypto_sslc_ecdh_key_exch_phase_2(CRYPTO_CTX *ctx, unsigned char *in, unsigned int inl, unsigned char *out, unsigned int *outl)
	{
	if (memset(out,0,256) == NULL)
		return(R_ERROR_FAILED);
	*outl=256;
	return(0);
	}

int crypto_sslc_encrypt_init(CRYPTO_CTX *ctx, R_DATA *key, R_DATA *iv)
	{
	unsigned char *data=NULL;

	if (key != NULL)
		{
		data=key->data;
		if ((data != NULL) && (key->length != CIPHER(ctx)->key_len))
			return(R_ERROR_BAD_KEY_LENGTH);
		}
	return(EVP_EncryptInit(CIPHER(ctx),NULL,data,iv->data)?0:R_ERROR_FAILED);
	}

int crypto_sslc_encrypt(CRYPTO_CTX *ctx, unsigned char *in, unsigned int inl, unsigned char *out, unsigned int *outl)
	{
	EVP_EncryptUpdate(CIPHER(ctx),out,outl,in,inl);
	return(0);
	}

int crypto_sslc_decrypt_init(CRYPTO_CTX *ctx, R_DATA *key, R_DATA *iv)
	{
	unsigned char *data=NULL;

	if (key != NULL)
		{
		data=key->data;
		if ((data != NULL) && (key->length != CIPHER(ctx)->key_len))
			return(R_ERROR_BAD_KEY_LENGTH);
		}
	return(EVP_DecryptInit(CIPHER(ctx),NULL,data,iv->data)?0:R_ERROR_FAILED);
	}

int crypto_sslc_decrypt(CRYPTO_CTX *ctx, unsigned char *in, unsigned int inl, unsigned char *out, unsigned int *outl)
	{
	/* EVP_EncryptUpdate, not Decrypt: that is what retail calls */
	EVP_EncryptUpdate(CIPHER(ctx),out,outl,in,inl);
	return(0);
	}

int crypto_sslc_null_cipher_encrypt_init(CRYPTO_CTX *ctx, R_DATA *key, R_DATA *iv)
	{
	return(0);
	}

int crypto_sslc_null_cipher_encrypt(CRYPTO_CTX *ctx, unsigned char *in, unsigned int inl, unsigned char *out, unsigned int *outl)
	{
	if (memcpy(out,in,inl) != NULL)
		{
		*outl=inl;
		return(0);
		}
	return(R_ERROR_FAILED);
	}

int crypto_sslc_null_cipher_decrypt_init(CRYPTO_CTX *ctx, R_DATA *key, R_DATA *iv)
	{
	return(0);
	}

int crypto_sslc_null_cipher_decrypt(CRYPTO_CTX *ctx, unsigned char *in, unsigned int inl, unsigned char *out, unsigned int *outl)
	{
	if (memcpy(out,in,inl) != NULL)
		{
		*outl=inl;
		return(0);
		}
	return(R_ERROR_FAILED);
	}

int crypto_sslc_null_key_exch_init(CRYPTO_CTX *ctx, R_EITEMS *items)
	{
	return(0);
	}

int crypto_sslc_null_key_exch_phase_1(CRYPTO_CTX *ctx, unsigned char *out, unsigned int *outl)
	{
	if (memset(out,0,128) == NULL)
		return(R_ERROR_FAILED);
	*outl=128;
	return(0);
	}

int crypto_sslc_null_key_exch_phase_2(CRYPTO_CTX *ctx, unsigned char *in, unsigned int inl, unsigned char *out, unsigned int *outl)
	{
	if (memset(out,0,256) == NULL)
		return(R_ERROR_FAILED);
	*outl=256;
	return(0);
	}

int crypto_sslc_random_seed(CRYPTO_CTX *ctx, R_DATA *seed)
	{
	R_rand_seed(R_rand_get_default(),seed->data,seed->length);
	return(0);
	}

int crypto_sslc_random_gen_rand(CRYPTO_CTX *ctx, int num, unsigned char *out, int *outl)
	{
	*outl=R_rand_bytes(R_rand_get_default(),out,num);
	return(0);
	}

int crypto_sslc_rsa_public_encrypt_init(CRYPTO_CTX *ctx, R_EITEMS *items)
	{
	int ret,index=0;
	R_EITEM *item;

	if (items == NULL)
		return(R_ERROR_NULL_ARG);
	if (ctx->data == NULL)
		return(R_ERROR_NOT_SUPPORTED);
	ret=R_EITEMS_add(items,1,2,0,(unsigned char *)R_rand_get_default(),0,0);
	if (ret != 0) return(ret);
	ret=R_EITEMS_find_item(items,16,4097,&index,&item,0);
	if (ret == 0)
		{
		if (item == NULL)
			return(R_ERROR_NOT_FOUND);
		if (item->len == 1)
			return(PK_CTX_set(PKCTX(ctx),PK_METH_rsa_pkcs1(),items,0,0));
		return(R_ERROR_BAD_VALUE);
		}
	return(ret);
	}

int crypto_sslc_rsa_public_encrypt(CRYPTO_CTX *ctx, unsigned char *in, unsigned int inl, unsigned char *out, unsigned int *outl)
	{
	return(PK_pub_enc(PKCTX(ctx),out,outl,(unsigned int)-1,in,inl,0));
	}

int crypto_sslc_rsa_public_decrypt_init(CRYPTO_CTX *ctx, R_EITEMS *items)
	{
	int ret,index=0;
	R_EITEM *item;

	if (items == NULL)
		return(R_ERROR_NULL_ARG);
	if (ctx->data == NULL)
		return(R_ERROR_NOT_SUPPORTED);
	ret=R_EITEMS_add(items,1,2,0,(unsigned char *)R_rand_get_default(),0,0);
	if (ret != 0) return(ret);
	ret=R_EITEMS_find_item(items,16,4097,&index,&item,0);
	if (ret == 0)
		{
		if (item == NULL)
			return(R_ERROR_NOT_FOUND);
		if (item->len == 1)
			return(PK_CTX_set(PKCTX(ctx),PK_METH_rsa_pkcs1(),items,0,0));
		return(R_ERROR_BAD_VALUE);
		}
	return(ret);
	}

int crypto_sslc_rsa_public_decrypt(CRYPTO_CTX *ctx, unsigned char *in, unsigned int inl, unsigned char *out, unsigned int *outl)
	{
	return(PK_pub_dec(PKCTX(ctx),out,outl,(unsigned int)-1,in,inl,0));
	}

int crypto_sslc_rsa_private_encrypt_init(CRYPTO_CTX *ctx, R_EITEMS *items)
	{
	int ret,index=0;
	R_EITEM *item;

	if (items == NULL)
		return(R_ERROR_NULL_ARG);
	if (ctx->data == NULL)
		return(R_ERROR_NOT_SUPPORTED);
	ret=R_EITEMS_add(items,1,2,0,(unsigned char *)R_rand_get_default(),0,0);
	if (ret != 0) return(ret);
	ret=R_EITEMS_find_item(items,16,4097,&index,&item,0);
	if (ret == 0)
		{
		if (item == NULL)
			return(R_ERROR_NOT_FOUND);
		if (item->len == 1)
			return(PK_CTX_set(PKCTX(ctx),PK_METH_rsa_pkcs1(),items,0,0));
		return(R_ERROR_BAD_VALUE);
		}
	return(ret);
	}

int crypto_sslc_rsa_private_encrypt(CRYPTO_CTX *ctx, unsigned char *in, unsigned int inl, unsigned char *out, unsigned int *outl)
	{
	return(PK_priv_enc(PKCTX(ctx),out,outl,(unsigned int)-1,in,inl,0));
	}

int crypto_sslc_rsa_private_decrypt_init(CRYPTO_CTX *ctx, R_EITEMS *items)
	{
	int ret,index=0;
	R_EITEM *item;

	if (items == NULL)
		return(R_ERROR_NULL_ARG);
	if (ctx->data == NULL)
		return(R_ERROR_NOT_SUPPORTED);
	ret=R_EITEMS_add(items,1,2,0,(unsigned char *)R_rand_get_default(),0,0);
	if (ret != 0) return(ret);
	ret=R_EITEMS_find_item(items,16,4097,&index,&item,0);
	if (ret == 0)
		{
		if (item == NULL)
			return(R_ERROR_NOT_FOUND);
		if (item->len == 1)
			return(PK_CTX_set(PKCTX(ctx),PK_METH_rsa_pkcs1(),items,0,0));
		return(R_ERROR_BAD_VALUE);
		}
	return(ret);
	}

int crypto_sslc_rsa_private_decrypt(CRYPTO_CTX *ctx, unsigned char *in, unsigned int inl, unsigned char *out, unsigned int *outl)
	{
	return(PK_priv_dec(PKCTX(ctx),out,outl,(unsigned int)-1,in,inl,0));
	}
int crypto_sslc_dh_key_exch_phase_1(CRYPTO_CTX *ctx, unsigned char *out, int *outl)
	{
	unsigned int len;
	int ret,i,j,n,k;

	if (ctx->data == NULL)
		{
		ret=R_ERROR_NOT_SUPPORTED;
		goto end;
		}
	if ((ret=PK_phase1(PKCTX(ctx),0)) != 0) goto end;
	if ((ret=PK_get_info(PKCTX(ctx),PK_GET_SIZE,0,&len)) != 0) goto end;
	if ((ret=PK_get_pubkey(PKCTX(ctx),out,outl,len,0)) != 0) goto end;
	n= *outl;
	if (n < len)
		{
		/* zeros in front */
		k=len-n;
		for (i=len-1,j=n-1; i>=k; i--,j--)
			out[i]=out[j];
		for (; i>=0; i--)
			out[i]=0;
		*outl=len;
		}
	else if (n > len)
		ret=R_ERROR_FAILED;
end:
	return(ret);
	}
int crypto_sslc_dh_key_exch_phase_2(CRYPTO_CTX *ctx, unsigned char *in, int inl, unsigned char *out, int *outl)
	{
	unsigned int len;
	int ret,i,j,n;

	if (ctx->data == NULL)
		{
		ret=R_ERROR_NOT_SUPPORTED;
		goto end;
		}
	if ((ret=PK_get_info(PKCTX(ctx),PK_GET_SIZE,0,&len)) != 0) goto end;
	if (len != inl)
		{
		ret=R_ERROR_FAILED;
		goto end;
		}
	if ((ret=PK_phase2(PKCTX(ctx),out,outl,inl,in,inl,0)) != 0)
		{
		ret=R_ERROR_FAILED;
		goto end;
		}
	n= *outl;
	if (n < len)
		{
		/* zeros in front */
		for (i=inl-1,j=n-1; i>=inl-n; i--,j--)
			out[i]=out[j];
		for (; i>=0; i--)
			out[i]=0;
		*outl=inl;
		}
	else if (n > len)
		ret=R_ERROR_FAILED;
end:
	return(ret);
	}
