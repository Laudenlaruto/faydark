/* crypto/pk/pk_rsa.c */
/* Faydark: RSA's own, written from retail's code; not in SSLeay */
#include <stdio.h>
#include "cryptlib.h"
#include "r_os.h"
#include "r_eitem.h"
#include "bn_me.h"
#include "pk.h"

/* three numbers for every prime: the prime p, the private exponent modulo p-1,
 * and the inverse of the product of the primes before it, modulo p */
#define PRIME_P(rsa,i)		(&((rsa)->primes[(i)*3]))
#define PRIME_D(rsa,i)		(&((rsa)->primes[(i)*3+1]))
#define PRIME_INV(rsa,i)	(&((rsa)->primes[(i)*3+2]))

typedef struct pk_rsa_sslc_st
	{
	int unknown0;
	BIGNUM n;
	BIGNUM e;
	BIGNUM d;
	int primes_num;
	BIGNUM *primes;
	R_RAND *rand;
	R_CALLBACK *cb;
	BN_ME_CTX **prime_me;
	BN_ME_CTX *me;
	int (**padding)();
	} PK_RSA_SSLC;

#define RSA_DATA(ctx)	((PK_RSA_SSLC *)(ctx)->data)

#define PAD_ADD_1(rsa)		((rsa)->padding[0])
#define PAD_CHECK_1(rsa)	((rsa)->padding[1])
#define PAD_ADD_2(rsa)		((rsa)->padding[2])
#define PAD_CHECK_2(rsa)	((rsa)->padding[3])

/* the padding functions, and the method behind them */
typedef struct pk_rsa_method_st
	{
	int (*padding[4])();
	PK_METHOD meth;
	} PK_RSA_METHOD;

int rsa_padding_add_pkcs1_type_1();
int rsa_padding_check_pkcs1_type_1();
int rsa_padding_add_pkcs1_type_2();
int rsa_padding_check_pkcs1_type_2();
int rsa_padding_add_SSLv23();
int rsa_padding_check_SSLv23();
int pk_unimplemented();
int pk_rsa_sslc_init(PK_CTX *ctx, R_EITEMS *items);
int pk_rsa_sslc_cleanup(PK_CTX *ctx);
int pk_rsa_sslc(PK_CTX *ctx, int op, unsigned char *out, int *outl, unsigned int max, unsigned char *in, unsigned int inl, int arg);
int pk_rsa_private_encrypt_sslc(PK_CTX *ctx, int op, unsigned char *out, int *outl, unsigned int max, unsigned char *in, unsigned int inl, int arg);
int pk_rsa_private_decrypt_sslc(PK_CTX *ctx, int op, unsigned char *out, int *outl, unsigned int max, unsigned char *in, unsigned int inl, int arg);
int pk_rsa_public_encrypt_sslc(PK_CTX *ctx, int op, unsigned char *out, int *outl, unsigned int max, unsigned char *in, unsigned int inl, int arg);
int pk_rsa_public_decrypt_sslc(PK_CTX *ctx, int op, unsigned char *out, int *outl, unsigned int max, unsigned char *in, unsigned int inl, int arg);
int pk_rsa_verify(PK_CTX *ctx, int op, unsigned char *sig, int *ok, unsigned int max, unsigned char *in, unsigned int inl, int arg);
int pk_rsa_crt_sslc(BIGNUM *r, BIGNUM *a, PK_RSA_SSLC *rsa);
int pk_rsa_get(PK_CTX *ctx, int what, int id, void *out);

PK_METHOD *PK_METH_rsa_pkcs1()
	{
	static PK_RSA_METHOD rsa_method={
		{
		rsa_padding_add_pkcs1_type_1,
		rsa_padding_check_pkcs1_type_1,
		rsa_padding_add_pkcs1_type_2,
		rsa_padding_check_pkcs1_type_2,
		},{
		pk_rsa_sslc_init,
		(void (*)())pk_rsa_sslc_cleanup,
		pk_unimplemented,
		pk_rsa_sslc,
		pk_unimplemented,
		pk_unimplemented,
		pk_rsa_get,
		rsa_method.padding,
		}};

	return(&(rsa_method.meth));
	}

PK_METHOD *PK_METH_rsa_pkcs1_SSLv23()
	{
	static PK_RSA_METHOD rsa_method={
		{
		rsa_padding_add_pkcs1_type_1,
		rsa_padding_check_pkcs1_type_1,
		rsa_padding_add_SSLv23,
		rsa_padding_check_SSLv23,
		},{
		pk_rsa_sslc_init,
		(void (*)())pk_rsa_sslc_cleanup,
		pk_unimplemented,
		pk_rsa_sslc,
		pk_unimplemented,
		pk_unimplemented,
		pk_rsa_get,
		rsa_method.padding,
		}};

	return(&(rsa_method.meth));
	}

int pk_rsa_sslc_cleanup(PK_CTX *ctx)
	{
	PK_RSA_SSLC *rsa=RSA_DATA(ctx);
	int i,n;

	if (rsa == NULL) return(0);
	n=rsa->primes_num;
	BN_free(&(rsa->n));
	BN_free(&(rsa->e));
	BN_free(&(rsa->d));
	for (i=0; i<n; i++)
		{
		BN_free(PRIME_P(rsa,i));
		BN_free(PRIME_D(rsa,i));
		BN_free(PRIME_INV(rsa,i));
		if (rsa->prime_me[i] != NULL)
			BN_ME_CTX_free(rsa->prime_me[i]);
		}
	if (rsa->primes != NULL) Free(rsa->primes);
	if (rsa->prime_me != NULL) Free(rsa->prime_me);
	if (rsa->me != NULL) BN_ME_CTX_free(rsa->me);
	Free(rsa);
	return(0);
	}

/* what has to be there */
static int private_items[]={16,18,22,23,19,20,24,0};
static int public_items[]={16,17,0};

int pk_rsa_sslc_init(PK_CTX *ctx, R_EITEMS *items)
	{
	PK_RSA_SSLC *rsa;
	BIGNUM *primes;
	BN_CTX *bn_ctx;
	BN_ME_CTX **me;
	R_EITEM *item;
	int index,index2=0,ret=1,n;

	rsa=RSA_DATA(ctx);
	if (rsa != NULL) pk_rsa_sslc_cleanup(ctx);
	rsa=(PK_RSA_SSLC *)Malloc(sizeof(PK_RSA_SSLC));
	if (rsa == NULL) return(1);
	memset(rsa,0,sizeof(PK_RSA_SSLC));
	ctx->data=(char *)rsa;
	ctx->flags&= ~(PK_FLAG_PUBLIC|PK_FLAG_PRIVATE);
	index=0;
	if (R_EITEMS_check_list(items,16,private_items) == 0)
		{
		index=1;
		ctx->flags|=PK_FLAG_PRIVATE;
		}
	if (R_EITEMS_check_list(items,16,public_items) == 0)
		{
		index=1;
		ctx->flags|=PK_FLAG_PUBLIC;
		}
	if (index == 0) return(4);
	rsa->padding=ctx->meth->padding;

	index=0;
	R_EITEMS_find_item(items,1,2,&index,&item,R_EITEM_FLAG_WRAP);
	rsa->rand=(item != NULL)?(R_RAND *)item->data:NULL;
	R_EITEMS_find_item(items,1,3,&index,&item,R_EITEM_FLAG_WRAP);
	rsa->cb=(item != NULL)?(R_CALLBACK *)item->data:NULL;

	if ((bn_ctx=BN_CTX_new()) == NULL) goto end;
	bn_ctx->cb=rsa->cb;

	if (ctx->flags & PK_FLAG_PRIVATE)
		{
		index=0;
		R_EITEMS_find_item(items,16,1,&index,&item,R_EITEM_FLAG_WRAP);
		if (item == NULL)
			{
			ret=2;
			goto end;
			}
		n=item->len;
		rsa->primes_num=n;
		primes=(BIGNUM *)Malloc(n*(3*sizeof(BIGNUM)));
		if (primes == NULL) goto end;
		for (index=0; index<n*3; index++)
			BN_init(&(primes[index]));
		me=(BN_ME_CTX **)Malloc(n*sizeof(BN_ME_CTX *));
		if (me == NULL) goto end;
		rsa->prime_me=me;
		for (index=0; index<n; index++)
			BN_ME_CTX_new(NULL,&(me[index]));
		rsa->primes=primes;

		R_EITEMS_find_item(items,16,18,&index,&item,R_EITEM_FLAG_WRAP);
		BN_bin2bn(item->data,item->len,&(rsa->d));

		for (index=0; index<n; index++)
			{
			R_EITEMS_find_item(items,16,index*3+19,&index2,&item,R_EITEM_FLAG_WRAP);
			BN_bin2bn(item->data,item->len,&(primes[index*3]));
			R_EITEMS_find_item(items,16,index*3+20,&index2,&item,R_EITEM_FLAG_WRAP);
			if (item == NULL) goto end;
			BN_bin2bn(item->data,item->len,&(primes[index*3+1]));
			if (index != 0)
				{
				R_EITEMS_find_item(items,16,index*3+21,&index2,&item,R_EITEM_FLAG_WRAP);
				if (item == NULL) goto end;
				BN_bin2bn(item->data,item->len,&(primes[index*3+2]));
				}
			if (BN_ME_CTX_set(me[index],&(primes[index*3]),BN_ME_MODULUS,0,bn_ctx) != 0)
				goto end;
			if (BN_ME_CTX_set(me[index],&(primes[index*3+1]),BN_ME_EXPONENT,0,bn_ctx) != 0)
				goto end;
			}
		}

	index=0;
	R_EITEMS_find_item(items,16,R_ITEM_RSA_N,&index,&item,R_EITEM_FLAG_WRAP);
	BN_bin2bn(item->data,item->len,&(rsa->n));
	if (ctx->flags & PK_FLAG_PUBLIC)
		{
		R_EITEMS_find_item(items,16,R_ITEM_RSA_E,&index,&item,R_EITEM_FLAG_WRAP);
		if (item == NULL) goto end;
		BN_bin2bn(item->data,item->len,&(rsa->e));
		BN_ME_CTX_new(NULL,&(rsa->me));
		if (BN_ME_CTX_set(rsa->me,&(rsa->n),BN_ME_MODULUS,0,bn_ctx) != 0)
			goto end;
		if (BN_ME_CTX_set(rsa->me,&(rsa->e),BN_ME_EXPONENT,0,bn_ctx) != 0)
			goto end;
		}
	ret=0;
end:
	if (bn_ctx != NULL) BN_CTX_free(bn_ctx);
	return(ret);
	}

int pk_rsa_sslc(PK_CTX *ctx, int op, unsigned char *out, int *outl, unsigned int max, unsigned char *in, unsigned int inl, int arg)
	{
	switch (op)
		{
	case PK_OP_PRIV_ENC:
	case PK_OP_SIGN:
		return(pk_rsa_private_encrypt_sslc(ctx,op,out,outl,max,in,inl,arg));
	case PK_OP_PUB_DEC:
		return(pk_rsa_public_decrypt_sslc(ctx,op,out,outl,max,in,inl,arg));
	case PK_OP_PRIV_DEC:
		return(pk_rsa_private_decrypt_sslc(ctx,op,out,outl,max,in,inl,arg));
	case PK_OP_PUB_ENC:
		return(pk_rsa_public_encrypt_sslc(ctx,op,out,outl,max,in,inl,arg));
	case PK_OP_VERIFY:
		return(pk_rsa_verify(ctx,op,out,outl,max,in,inl,arg));
	default:
		return(2);
		}
	}

int pk_rsa_private_encrypt_sslc(PK_CTX *ctx, int op, unsigned char *out, int *outl, unsigned int max, unsigned char *in, unsigned int inl, int arg)
	{
	PK_RSA_SSLC *rsa;
	BIGNUM a,b;
	int ret=1,size,n,i;

	if ((op != PK_OP_PRIV_ENC) && (op != PK_OP_SIGN)) return(2);
	BN_init(&a);
	BN_init(&b);
	rsa=RSA_DATA(ctx);
	size=BN_num_bytes(&(rsa->n));
	if (max < size)
		{
		ret=1;
		goto end;
		}
	if (PAD_ADD_1(rsa)(rsa->rand,out,size,in,inl,arg) != 0) goto end;
	BN_bin2bn(out,size,&a);
	if (pk_rsa_crt_sslc(&b,&a,rsa) != 0) goto end;
	i=BN_num_bytes(&b);
	if (size < i) goto end;
	n=BN_bn2bin(&b,&(out[size-i]));
	n=size-n;
	for (i=0; i<n; i++)
		out[i]=0;
	*outl=size;
	ret=0;
end:
	BN_free(&b);
	BN_free(&a);
	return(ret);
	}

/* the chinese remainder theorem, for any number of primes */
int pk_rsa_crt_sslc(BIGNUM *r, BIGNUM *a, PK_RSA_SSLC *rsa)
	{
	BIGNUM t,m,x;
	BN_CTX *ctx;
	int ret=1,i;

	if ((ctx=BN_CTX_new()) == NULL) goto end;
	ctx->cb=rsa->cb;
	BN_init(&x);
	BN_init(&t);
	BN_init(&m);

	if (BN_ME_CTX_mod_exp(rsa->prime_me[0],r,a,NULL,NULL,ctx) != 0) goto end;
	for (i=1; i<rsa->primes_num; i++)
		{
		/* m is the product of the primes so far */
		if (i < 2)
			BN_copy(&m,PRIME_P(rsa,0));
		else
			BN_mul(&m,&m,PRIME_P(rsa,i-1),ctx);
		if (BN_ME_CTX_mod_exp(rsa->prime_me[i],&x,a,NULL,NULL,ctx) != 0) goto end;
		if (!BN_sub(&x,&x,r)) goto end;
		if (x.neg)
			{
			if (!BN_add(&x,&x,PRIME_P(rsa,i))) goto end;
			if (x.neg)
				{
				if (!BN_mod(&x,&x,PRIME_P(rsa,i),ctx)) goto end;
				if (!BN_add(&x,&x,PRIME_P(rsa,i))) goto end;
				}
			}
		if (!BN_mul(&t,&x,PRIME_INV(rsa,i),ctx)) goto end;
		if (!BN_mod(&x,&t,PRIME_P(rsa,i),ctx)) goto end;
		if (!BN_mul(&t,&x,&m,ctx)) goto end;
		if (!BN_add(r,r,&t)) goto end;
		}
	ret=0;
end:
	if (ctx != NULL) BN_CTX_free(ctx);
	BN_clear_free(&x);
	BN_clear_free(&t);
	BN_clear_free(&m);
	return(ret);
	}

int pk_rsa_private_decrypt_sslc(PK_CTX *ctx, int op, unsigned char *out, int *outl, unsigned int max, unsigned char *in, unsigned int inl, int arg)
	{
	PK_RSA_SSLC *rsa;
	BIGNUM a,b;
	int ret=1,n;
	unsigned int size;

	if (op != PK_OP_PRIV_DEC) return(2);
	BN_init(&a);
	BN_init(&b);
	rsa=RSA_DATA(ctx);
	size=BN_num_bytes(&(rsa->n));
	if (max < size) goto end;
	if (size < inl)
		{
		ret=3;
		goto end;
		}
	BN_bin2bn(in,inl,&a);
	if (pk_rsa_crt_sslc(&b,&a,rsa) != 0) goto end;
	n=BN_bn2bin(&b,out);
	if (PAD_CHECK_2(rsa)(out,&size,out,n,size,arg) == 0)
		{
		ret=0;
		*outl=size;
		}
end:
	BN_free(&b);
	BN_free(&a);
	return(ret);
	}

int pk_rsa_public_encrypt_sslc(PK_CTX *ctx, int op, unsigned char *out, int *outl, unsigned int max, unsigned char *in, unsigned int inl, int arg)
	{
	PK_RSA_SSLC *rsa;
	BIGNUM a,b;
	BN_CTX *bn_ctx=NULL;
	int ret=1,size,n,i;

	if (op != PK_OP_PUB_ENC) return(2);
	BN_init(&a);
	BN_init(&b);
	rsa=RSA_DATA(ctx);
	size=BN_num_bytes(&(rsa->n));
	if (max < size) goto end;
	if (size < inl) goto end;
	ret=PAD_ADD_2(rsa)(rsa->rand,out,size,in,inl,arg);
	if (ret != 0) goto end;
	if (BN_bin2bn(out,size,&a) == NULL) goto end;
	if ((bn_ctx=BN_CTX_new()) == NULL)
		{
		ret=1;
		goto end;
		}
	bn_ctx->cb=rsa->cb;
	ret=BN_ME_CTX_mod_exp(rsa->me,&b,&a,NULL,NULL,bn_ctx);
	if (ret != 0) goto end;
	n=BN_num_bytes(&b);
	BN_bn2bin(&b,&(out[size-n]));
	if (size < n) goto end;
	for (i=0; i<size-n; i++)
		out[i]=0;
	*outl=size;
	ret=0;
end:
	if (bn_ctx != NULL) BN_CTX_free(bn_ctx);
	BN_free(&b);
	BN_free(&a);
	return(ret);
	}

int pk_rsa_verify(PK_CTX *ctx, int op, unsigned char *sig, int *ok, unsigned int max, unsigned char *in, unsigned int inl, int arg)
	{
	unsigned char *buf;
	unsigned int len;
	int ret=1,same=0;

	buf=(unsigned char *)Malloc(max);
	if (buf == NULL) goto end;
	ret=pk_rsa_public_decrypt_sslc(ctx,PK_OP_PUB_DEC,buf,&len,max,sig,max,arg);
	if ((ret == 0) && (len >= inl))
		same=(memcmp(in,&(buf[len-inl]),inl) == 0);
end:
	if (ok != NULL) *ok=same;
	if (buf != NULL) Free(buf);
	return(ret);
	}

int pk_rsa_public_decrypt_sslc(PK_CTX *ctx, int op, unsigned char *out, int *outl, unsigned int max, unsigned char *in, unsigned int inl, int arg)
	{
	PK_RSA_SSLC *rsa;
	BIGNUM a,b;
	BN_CTX *bn_ctx=NULL;
	int ret=1,size,n;

	if ((op != PK_OP_PUB_DEC) && (op != PK_OP_VERIFY)) return(2);
	BN_init(&a);
	BN_init(&b);
	rsa=RSA_DATA(ctx);
	size=BN_num_bytes(&(rsa->n));
	if (max < size)
		{
		ret=1;
		goto end;
		}
	if (size < inl)
		{
		ret=1;
		goto end;
		}
	if ((bn_ctx=BN_CTX_new()) == NULL) goto end;
	bn_ctx->cb=rsa->cb;
	if (BN_bin2bn(in,inl,&a) == NULL) goto end;
	ret=BN_ME_CTX_mod_exp(rsa->me,&b,&a,NULL,NULL,bn_ctx);
	if (ret != 0) goto end;
	n=BN_bn2bin(&b,out);
	if (size < n) goto end;
	if ((ret=PAD_CHECK_1(rsa)(out,outl,out,n,size,arg)) != 0) goto end;
	ret=0;
end:
	if (bn_ctx != NULL) BN_CTX_free(bn_ctx);
	BN_free(&b);
	BN_free(&a);
	return(ret);
	}

int pk_rsa_get(PK_CTX *ctx, int what, int id, void *out)
	{
	PK_RSA_SSLC *rsa=RSA_DATA(ctx);
	BN_ME_CTX *me;
	char *name;

	if (what == PK_GET_NAME)
		{
		if (id == 0)
			me=rsa->me;
		else
			{
			if (id > rsa->primes_num) id=rsa->primes_num;
			if (rsa->prime_me == NULL)
				me=NULL;
			else
				me=rsa->prime_me[id-1];
			}
		if ((me == NULL) || (me->meth == NULL))
			name="-";
		else
			name=me->meth->name;
		*((char **)out)=name;
		return(0);
		}
	else if (what == PK_GET_SIZE)
		{
		*((int *)out)=BN_num_bytes(&(rsa->n));
		return(0);
		}
	return(2);
	}
