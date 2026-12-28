/* crypto/bn/bn_me.c */
/* Faydark: RSA's own, written from retail's code; not in SSLeay */
#include <stdio.h>
#include "cryptlib.h"
#include "r_global.h"
#include "bn_lcl.h"
#include "bn_me.h"

int bn_mont_ctx_useit(meth)
BN_ME_METHOD *meth;
	{
	return(0);
	}

BN_ME_CTX *BN_ME_CTX_new(meth,ctx)
BN_ME_METHOD *meth;
BN_ME_CTX **ctx;
	{
	BN_ME_METHOD *(*def)()=get_common_global()->bn_me_method;
	BN_ME_CTX *ret;

	if (ctx == NULL) ctx= &ret;
	if (meth == NULL) meth=def();
	if (meth->ctx_new(meth,ctx) != 0) return(NULL);
	return(*ctx);
	}

void BN_ME_CTX_free(ctx)
BN_ME_CTX *ctx;
	{
	ctx->meth->ctx_free(ctx);
	}

int BN_ME_CTX_set(ctx,a,type,flags,bn_ctx)
BN_ME_CTX *ctx;
BIGNUM *a;
int type;
int flags;
BN_CTX *bn_ctx;
	{
	BN_ME_METHOD *(*def)()=get_common_global()->bn_me_method;
	BN_ME_METHOD *(*meth)();

	/* the modulus says which method is the best */
	if ((type == BN_ME_MODULUS) && (ctx->meth != NULL) && !(flags & 1))
		{
		meth=BN_bnme_get(BN_num_bits(a),BN_BNME_BITS);
		if (meth != NULL)
			ctx->meth=meth();
		else
			ctx->meth=def();
		}
	return(ctx->meth->ctx_set(ctx,a,type,flags,bn_ctx));
	}

int BN_ME_CTX_mod_exp(ctx,r,a,p,m,bn_ctx)
BN_ME_CTX *ctx;
BIGNUM *r,*a,*p,*m;
BN_CTX *bn_ctx;
	{
	if (BN_is_zero(a))
		{
		BN_zero(r);
		return(0);
		}
	if (p != NULL)
		{
		if (BN_is_zero(p))
			{
			BN_one(r);
			return(0);
			}
		if (BN_is_one(p))
			{
			BN_copy(r,a);
			return(0);
			}
		}
	bn_zexpand(a,ctx->meth->words);
	return(ctx->meth->mod_exp(ctx,r,a,p,bn_ctx));
	}
