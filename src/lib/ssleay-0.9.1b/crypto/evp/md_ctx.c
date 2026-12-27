/* Faydark: RSA's functions on their digest context, written from retail's code. SSLeay has none of them. */
#include <stdio.h>
#include "cryptlib.h"
#include "evp.h"

int EVP_MD_CTX_size(EVP_MD_CTX *ctx)
	{
	return(ctx->digest->md_size);
	}

EVP_MD *EVP_MD_CTX_digest(EVP_MD_CTX *ctx)
	{
	return(ctx->digest);
	}

int EVP_MD_CTX_set_digest(EVP_MD_CTX *ctx, EVP_MD *md)
	{
	if (ctx->digest != NULL)
		{
		memset(ctx->data,0,ctx->size);
		if (ctx->size != md->ctx_size)
			{
			Free(ctx->data);
			ctx->data=NULL;
			ctx->size=0;
			}
		}
	if ((md != NULL) && (ctx->data == NULL))
		{
		ctx->data=Malloc(md->ctx_size);
		if (ctx->data == NULL)
			{
			EVPerr(EVP_F_EVP_MD_CTX_SET_DIGEST,ERR_R_MALLOC_FAILURE);
			return(0);
			}
		}
	ctx->digest=md;
	if (md != NULL)
		ctx->size=md->ctx_size;
	if (ctx->size > 0)
		memset(ctx->data,0,ctx->size);
	return(1);
	}

int EVP_MD_CTX_init(EVP_MD_CTX *ctx)
	{
	ctx->unknown4=0;
	if ((ctx->digest != NULL) && (ctx->size != ctx->digest->ctx_size))
		{
		if (ctx->data != NULL)
			{
			memset(ctx->data,0,ctx->size);
			Free(ctx->data);
			}
		ctx->data=Malloc(ctx->digest->ctx_size);
		if (ctx->data == NULL)
			{
			EVPerr(EVP_F_EVP_MD_CTX_INIT,ERR_R_MALLOC_FAILURE);
			return(0);
			}
		ctx->size=ctx->digest->ctx_size;
		}
	if (ctx->data != NULL)
		memset(ctx->data,0,ctx->size);
	return(1);
	}

EVP_MD_CTX *EVP_MD_CTX_new()
	{
	EVP_MD_CTX *ret;

	if ((ret=(EVP_MD_CTX *)Malloc(sizeof(EVP_MD_CTX))) == NULL)
		goto err;
	ret->digest=NULL;
	ret->data=NULL;
	ret->size=0;
	if (!EVP_MD_CTX_init(ret))
		goto err;
	return(ret);
err:
	if (ret != NULL) Free(ret);
	EVPerr(EVP_F_EVP_MD_CTX_NEW,ERR_R_MALLOC_FAILURE);
	return(NULL);
	}

void EVP_MD_CTX_free(EVP_MD_CTX *ctx)
	{
	if (ctx->data != NULL)
		{
		memset(ctx->data,0,ctx->size);
		Free(ctx->data);
		}
	Free(ctx);
	}

int EVP_MD_CTX_copy(EVP_MD_CTX *to, EVP_MD_CTX *from)
	{
	if (!EVP_MD_CTX_set_digest(to,from->digest))
		return(0);
	to->unknown4=from->unknown4;
	if (from->data != NULL)
		memcpy(to->data,from->data,from->size);
	return(1);
	}
