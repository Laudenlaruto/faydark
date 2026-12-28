/* crypto/bn/bn_mword.c */
/* Faydark: RSA's own, written from retail's code; not in SSLeay */
#include <stdio.h>
#include "cryptlib.h"
#include "bn_lcl.h"
#include "bn_me.h"

/* the BN_MONT_CTX is behind the BN_ME_CTX */
typedef struct bn_me_ctx_word_st
	{
	BN_ME_CTX ctx;
	BN_MONT_CTX mont;
	} BN_ME_CTX_WORD;

int bn_mont_ctx_useit();
int bn_mod_exp_word();
int bn_mont_ctx_new_word();
int bn_mont_ctx_free_word();
int bn_mont_ctx_set_word();

static BN_ME_METHOD word_method={
	0,
	"Word",
	bn_mont_ctx_useit,
	bn_mod_exp_word,
	bn_mont_ctx_new_word,
	bn_mont_ctx_free_word,
	bn_mont_ctx_set_word,
	0,0,0
	};

BN_ME_METHOD *BN_ME_METH_word()
	{
	return(&word_method);
	}

int bn_mont_ctx_new_word(meth,ctx)
BN_ME_METHOD *meth;
BN_ME_CTX **ctx;
	{
	BN_ME_CTX *ret;

	ret=(BN_ME_CTX *)Malloc(sizeof(BN_ME_CTX_WORD));
	if (ret == NULL) return(1);
	memset(ret,0,sizeof(BN_ME_CTX));
	ret->meth=meth;
	ret->mont= &(((BN_ME_CTX_WORD *)ret)->mont);
	BN_MONT_CTX_init(ret->mont);
	ret->exp=NULL;
	ret->unknown18=NULL;
	*ctx=ret;
	return(0);
	}

int bn_mont_ctx_free_word(ctx)
BN_ME_CTX *ctx;
	{
	BN_MONT_CTX_free(ctx->mont);
	if (ctx->exp != NULL) Free(ctx->exp);
	if (ctx->unknown18 != NULL) Free(ctx->unknown18);
	Free(ctx);
	return(0);
	}

int bn_mont_ctx_set_word(ctx,a,type,flags,bn_ctx)
BN_ME_CTX *ctx;
BIGNUM *a;
int type;
int flags;
BN_CTX *bn_ctx;
	{
	BN_MONT_CTX *mont;
	unsigned char *exp;
	int ok,n;

	if (type == BN_ME_MODULUS)
		{
		mont=ctx->mont;
		ok=BN_MONT_CTX_set_word(mont,a,bn_ctx);
		n=ctx->meth->words;
		if (a->top < n)
			{
			bn_zexpand(&(mont->RR),n);
			bn_zexpand(&(mont->N),n);
			}
		return(!ok);
		}
	else if (type == BN_ME_EXPONENT)
		{
		n=BN_gen_exp_bits(a,&exp,flags,bn_ctx);
		if (n < 2) return(1);
		if (ctx->exp != NULL) Free(ctx->exp);
		ctx->exp=(unsigned char *)Malloc(n);
		if (ctx->exp == NULL) return(1);
		memcpy(ctx->exp,exp,n);
		return(0);
		}
	return(1);
	}

int bn_mod_exp_word(ctx,r,a,p,bn_ctx)
BN_ME_CTX *ctx;
BIGNUM *r,*a,*p;
BN_CTX *bn_ctx;
	{
	BN_ULONG *table[16];
	unsigned char *exp;
	int ret=0,i,c,zeros,n,start,num;
	BIGNUM *aa,*tmp,*N;
	BN_MONT_CTX *mont;
	BN_ULONG *t,*t2,*x,*np,n0;
	R_CALLBACK *cb;
	int count=0;

	mont=ctx->mont;
	cb=bn_ctx->cb;
	N= &(mont->N);
	n=mont->N.top;
	start=bn_ctx->tos;

	if ((a->top == n) && (a->d[n-1] < mont->N.d[n-1]))
		aa=a;
	else if (a->top >= n)
		{
		aa= &(bn_ctx->bn[bn_ctx->tos++]);
		if (!BN_mod(aa,a,N,bn_ctx)) goto err;
		}
	else
		{
		aa= &(bn_ctx->bn[bn_ctx->tos++]);
		BN_copy(aa,a);
		}
	bn_zexpand(aa,n);

	if (p != NULL)
		{
		if (BN_gen_exp_bits(p,&exp,0,bn_ctx) < 2) goto err;
		bn_ctx->tos++;
		}
	else
		{
		if (ctx->exp == NULL) return(1);
		exp=ctx->exp;
		}
	num=exp[3];
	exp+=4;
	tmp= &(bn_ctx->bn[bn_ctx->tos++]);

	bn_wexpand(r,n);
	bn_wexpand(tmp,n*(num+6));
	t=tmp->d;
	t2= &(t[n*2]);
	x= &(t[n*4]);
	table[0]= &(t[n*6]);
	np=mont->N.d;
	n0=mont->n0;

	bn_mul_normal(t,aa->d,n,mont->RR.d,n);
	bn_from_montgomery_words(table[0],t,np,n,n0);
	if (num > 1)
		{
		bn_sqr_normal(t,table[0],n,t2);
		bn_from_montgomery_words(t2,t,np,n,n0);
		for (i=1; i<num; i++)
			{
			table[i]=table[i-1]+n;
			bn_mul_normal(t,table[i-1],n,t2,n);
			bn_from_montgomery_words(table[i],t,np,n,n0);
			}
		}

	c= *(exp++);
	zeros= *(exp++);
	memcpy(x,table[c>>1],n*sizeof(BN_ULONG));
	while (zeros != 0)
		{
		for (i=0; i<zeros; i++)
			{
			bn_sqr_normal(t,x,n,t2);
			bn_from_montgomery_words(x,t,np,n,n0);
			}
		c= *(exp++);
		zeros= *(exp++);
		if ((c == 0) && (zeros == 0)) goto zero;
		if ((zeros != 0) || (c != 1))
			{
			bn_mul_normal(t,x,n,table[c>>1],n);
			bn_from_montgomery_words(x,t,np,n,n0);
			if ((cb != NULL) &&
				((ret=cb->func(cb,0xff,count++)) != 0))
				goto err;
			}
		else
			{
			/* the last one: aa is not in montgomery form, so
			 * the result is not either */
			bn_mul_normal(t,x,n,aa->d,n);
			bn_from_montgomery_words(r->d,t,np,n,n0);
			goto end;
			}
		}
zero:
	for (i=n; i<n*2; i++)
		x[i]=0;
	bn_from_montgomery_words(r->d,x,np,n,n0);
end:
	ret=0;
	r->top=n;
	bn_fix_top(r);
err:
	if (cb != NULL)
		{
		ret=cb->func(cb,0xff,-1);
		if (ret != 0) goto err;
		}
	bn_ctx->tos=start;
	return(ret);
	}

int BN_MONT_CTX_set_word(mont,mod,ctx)
BN_MONT_CTX *mont;
BIGNUM *mod;
BN_CTX *ctx;
	{
	BIGNUM Ri,*R;
	BN_ULONG n;

	if (mod->top == 0) return(0);

	BN_init(&Ri);
	R= &(mont->RR);					/* grab RR as a temp */
	BN_copy(&(mont->N),mod);			/* Set N */
	mont->use_word=1;

	mont->ri=(BN_num_bits(mod)+(BN_BITS2-1))/BN_BITS2;
	BN_zero(R);
	BN_set_bit(R,BN_BITS2);
	n=mod->d[0];
	BN_set_word(&Ri,BN_mod_inverse_word(n));
	BN_lshift(&Ri,&Ri,BN_BITS2);			/* R*Ri */
	if (!BN_is_zero(&Ri))
		BN_sub_word(&Ri,1);
	else
		BN_set_word(&Ri,BN_MASK2);
	mont->n0=bn_div_words((Ri.top > 1)?Ri.d[1]:0,
		(Ri.top > 0)?Ri.d[0]:0,n);
	BN_free(&Ri);

	/* setup RR for conversions */
	BN_zero(R);
	BN_set_bit(R,mont->ri*2*BN_BITS2);
	BN_mod(R,R,&(mont->N),ctx);
	bn_zexpand(R,mont->ri);
	return(1);
	}
