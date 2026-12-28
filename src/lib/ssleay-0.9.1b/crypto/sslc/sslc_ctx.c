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

int crypto_sslc_3des_ctx_init(CRYPTO_CTX *ctx)
	{
	int ret;

	ret=crypto_sslc_cipher_ctx_init(ctx);
	if (ret == 0)
		{
		CIPHER(ctx)->cipher->key_len=24;
		CIPHER(ctx)->key_len=24;
		CIPHER(ctx)->cipher->iv_len=8;
		}
	return(ret);
	}

int crypto_sslc_cipher_ctx_init(CRYPTO_CTX *ctx)
	{
	if (ctx->data != NULL)
		{
		EVP_CIPHER_CTX_free(CIPHER(ctx));
		ctx->data=NULL;
		}
	ctx->data=(char *)EVP_CIPHER_CTX_new();
	if (ctx->data == NULL)
		return(R_ERROR_ALLOC);
	if ((CIPHER(ctx)->cipher=(EVP_CIPHER *)ctx->method->algorithm()) == NULL)
		return(R_ERROR_FAILED);
	return(EVP_CIPHER_CTX_init(CIPHER(ctx))?0:R_ERROR_FAILED);
	}

int crypto_sslc_cipher_ctx_final(CRYPTO_CTX *ctx)
	{
	if (ctx->data != NULL)
		{
		EVP_CIPHER_CTX_free(CIPHER(ctx));
		ctx->data=NULL;
		}
	return(0);
	}

int crypto_sslc_cipher_get_info(CRYPTO_CTX *ctx, int what, void *out)
	{
	int ret=0;

	if (what == CRYPTO_INFO_KEY_LEN)
		*(int *)out=CIPHER(ctx)->cipher->key_len;
	else if (what == CRYPTO_INFO_CTX_KEY_LEN)
		*(int *)out=CIPHER(ctx)->key_len;
	else if (what == CRYPTO_INFO_IV_LEN)
		*(int *)out=CIPHER(ctx)->cipher->iv_len;
	else if (what == CRYPTO_INFO_BLOCK_SIZE)
		*(int *)out=CIPHER(ctx)->cipher->block_size;
	else if (what == CRYPTO_INFO_EX_LONG)
		memcpy(out,&(CIPHER(ctx)->ex_long),8);
	else
		ret=R_ERROR_NOT_SUPPORTED;
	return(ret);
	}

int crypto_sslc_cipher_set_info(CRYPTO_CTX *ctx, int what, void *in)
	{
	int ret=0;

	if (what == CRYPTO_INFO_KEY_LEN)
		CIPHER(ctx)->cipher->key_len= *(int *)in;
	else if (what == CRYPTO_INFO_CTX_KEY_LEN)
		CIPHER(ctx)->key_len= *(int *)in;
	else if (what == CRYPTO_INFO_IV_LEN)
		CIPHER(ctx)->cipher->iv_len= *(int *)in;
	else if (what == CRYPTO_INFO_BLOCK_SIZE)
		CIPHER(ctx)->cipher->block_size= *(int *)in;
	else if (what == CRYPTO_INFO_EX_LONG)
		memcpy(&(CIPHER(ctx)->ex_long),in,8);
	else
		ret=R_ERROR_NOT_SUPPORTED;
	return(ret);
	}

int crypto_sslc_des_ctx_init(CRYPTO_CTX *ctx)
	{
	int ret;

	ret=crypto_sslc_cipher_ctx_init(ctx);
	if (ret == 0)
		{
		CIPHER(ctx)->cipher->key_len=8;
		CIPHER(ctx)->key_len=8;
		CIPHER(ctx)->cipher->iv_len=8;
		}
	return(ret);
	}

int crypto_sslc_digest_ctx_init(CRYPTO_CTX *ctx)
	{
	int ret;

	if (ctx->data != NULL)
		{
		HMAC_free(DIGEST(ctx));
		ctx->data=NULL;
		}
	ctx->data=(char *)HMAC_new();
	if (ctx->data == NULL)
		ret=R_ERROR_ALLOC;
	else
		ret=((DIGEST(ctx)->md=(EVP_MD *)ctx->method->algorithm())
			== NULL)?R_ERROR_FAILED:0;
	return(ret);
	}

int crypto_sslc_digest_ctx_final(CRYPTO_CTX *ctx)
	{
	if (ctx->data != NULL)
		{
		if (DIGEST(ctx)->md != NULL)
			DIGEST(ctx)->md=NULL;
		HMAC_free(DIGEST(ctx));
		ctx->data=NULL;
		}
	return(0);
	}

int crypto_sslc_digest_get_info(CRYPTO_CTX *ctx, int what, void *out)
	{
	int ret=0;

	if (what == CRYPTO_INFO_KEY_LEN)
		*(int *)out=DIGEST(ctx)->key_length;
	else if (what == CRYPTO_INFO_DIGEST_SIZE)
		*(int *)out=DIGEST(ctx)->md->md_size;
	else
		ret=R_ERROR_NOT_SUPPORTED;
	return(ret);
	}

int crypto_sslc_digest_set_info(CRYPTO_CTX *ctx, int what, void *in)
	{
	int ret=0;

	if (what == CRYPTO_INFO_KEY_LEN)
		DIGEST(ctx)->key_length= *(int *)in;
	else if (what == CRYPTO_INFO_DIGEST_SIZE)
		DIGEST(ctx)->md->md_size= *(int *)in;
	else
		ret=R_ERROR_NOT_SUPPORTED;
	return(ret);
	}

int crypto_sslc_dh_ctx_init(CRYPTO_CTX *ctx)
	{
	if ((ctx->data=(char *)PK_CTX_new()) == NULL)
		return(R_ERROR_ALLOC);
	return(0);
	}

int crypto_sslc_dh_ctx_final(CRYPTO_CTX *ctx)
	{
	if (ctx->data != NULL)
		PK_CTX_free(PKCTX(ctx));
	return(0);
	}

int crypto_sslc_dh_get_info(CRYPTO_CTX *ctx, int what, void *out)
	{
	if (what == CRYPTO_INFO_KEY_LEN)
		return(PK_get_info(PKCTX(ctx),PK_GET_SIZE,0,out));
	else
		return(R_ERROR_NOT_SUPPORTED);
	}

int crypto_sslc_dh_set_info(CRYPTO_CTX *ctx, int what, void *in)
	{
	if (what != CRYPTO_INFO_KEY_LEN)
		return(R_ERROR_NOT_SUPPORTED);
	return(0);
	}

int crypto_sslc_ecdh_ctx_init(CRYPTO_CTX *ctx)
	{
	return(0);
	}

int crypto_sslc_ecdh_ctx_final(CRYPTO_CTX *ctx)
	{
	return(0);
	}

int crypto_sslc_ecdh_get_info(CRYPTO_CTX *ctx, int what, void *out)
	{
	return(R_ERROR_NOT_SUPPORTED);
	}

int crypto_sslc_ecdh_set_info(CRYPTO_CTX *ctx, int what, void *in)
	{
	return(R_ERROR_NOT_SUPPORTED);
	}

int crypto_sslc_null_cipher_ctx_init(CRYPTO_CTX *ctx)
	{
	return(0);
	}

int crypto_sslc_null_cipher_ctx_final(CRYPTO_CTX *ctx)
	{
	return(0);
	}

int crypto_sslc_null_cipher_get_info(CRYPTO_CTX *ctx, int what, void *out)
	{
	int ret=0;

	if ((what == CRYPTO_INFO_KEY_LEN) || (what == CRYPTO_INFO_CTX_KEY_LEN) ||
		(what == CRYPTO_INFO_IV_LEN) || (what == CRYPTO_INFO_EX_LONG) ||
		(what == CRYPTO_INFO_7))
		*(int *)out=0;
	else
		ret=R_ERROR_NOT_SUPPORTED;
	return(ret);
	}

int crypto_sslc_null_cipher_set_info(CRYPTO_CTX *ctx, int what, void *in)
	{
	int ret=0;

	if ((what != CRYPTO_INFO_KEY_LEN) && (what != CRYPTO_INFO_CTX_KEY_LEN) &&
		(what != CRYPTO_INFO_IV_LEN) && (what != CRYPTO_INFO_EX_LONG) &&
		(what != CRYPTO_INFO_7))
		ret=R_ERROR_NOT_SUPPORTED;
	return(ret);
	}

int crypto_sslc_null_key_exch_ctx_init(CRYPTO_CTX *ctx)
	{
	return(0);
	}

int crypto_sslc_null_key_exch_ctx_final(CRYPTO_CTX *ctx)
	{
	return(0);
	}

int crypto_sslc_null_key_exch_get_info(CRYPTO_CTX *ctx, int what, void *out)
	{
	int ret=0;

	if (what == CRYPTO_INFO_KEY_LEN)
		*(int *)out=0;
	else
		ret=R_ERROR_NOT_SUPPORTED;
	return(ret);
	}

int crypto_sslc_null_key_exch_set_info(CRYPTO_CTX *ctx, int what, void *in)
	{
	if (what != CRYPTO_INFO_KEY_LEN)
		return(R_ERROR_NOT_SUPPORTED);
	return(0);
	}

int crypto_sslc_random_ctx_init(CRYPTO_CTX *ctx)
	{
	return(0);
	}

int crypto_sslc_random_ctx_final(CRYPTO_CTX *ctx)
	{
	R_rand_free(R_rand_get_default());
	return(0);
	}

int crypto_sslc_random_get_info(CRYPTO_CTX *ctx, int what, void *out)
	{
	int ret=0;

	if (what == CRYPTO_INFO_RANDOM)
		*(int *)out=ctx->global->random;
	else
		ret=R_ERROR_NOT_SUPPORTED;
	return(ret);
	}

int crypto_sslc_random_set_info(CRYPTO_CTX *ctx, int what, void *in)
	{
	int ret=0;

	if (what == CRYPTO_INFO_RANDOM)
		ctx->global->random= *(int *)in;
	else
		ret=R_ERROR_NOT_SUPPORTED;
	return(ret);
	}

int crypto_sslc_rsa_ctx_init(CRYPTO_CTX *ctx)
	{
	if ((ctx->data=(char *)PK_CTX_new()) == NULL)
		return(R_ERROR_ALLOC);
	return(0);
	}

int crypto_sslc_rsa_ctx_final(CRYPTO_CTX *ctx)
	{
	if (ctx->data != NULL)
		PK_CTX_free(PKCTX(ctx));
	return(0);
	}

int crypto_sslc_rsa_get_info(CRYPTO_CTX *ctx, int what, void *out)
	{
	if (what != CRYPTO_INFO_KEY_LEN)
		return(R_ERROR_NOT_SUPPORTED);
	return(0);
	}

int crypto_sslc_rsa_set_info(CRYPTO_CTX *ctx, int what, void *in)
	{
	if (what != CRYPTO_INFO_KEY_LEN)
		return(R_ERROR_NOT_SUPPORTED);
	return(0);
	}
