/* Faydark: RSA's, written from retail's code. SSLeay has none of it. */
#include <stdio.h>
#include "cryptlib.h"
#include "pk.h"

int pk_unimplemented();

static PK_METHOD unimplemented_method=
	{
	pk_unimplemented,
	pk_unimplemented,
	pk_unimplemented,
	pk_unimplemented,
	pk_unimplemented,
	pk_unimplemented,
	pk_unimplemented,
	};

PK_CTX *PK_CTX_new()
	{
	PK_CTX *ret;

	ret=(PK_CTX *)Malloc(sizeof(PK_CTX));
	if (ret == NULL) return(NULL);
	ret->flags=PK_FLAG_MALLOCED;
	ret->meth= &unimplemented_method;
	ret->items=NULL;
	ret->data=NULL;
	return(ret);
	}

void PK_CTX_free(PK_CTX *ctx)
	{
	if (ctx->meth != NULL)
		ctx->meth->cleanup(ctx);
	if (ctx->items != NULL)
		R_EITEMS_free(ctx->items);
	if (ctx->flags & PK_FLAG_MALLOCED)
		Free(ctx);
	}

int PK_CTX_set(PK_CTX *ctx, PK_METHOD *meth, R_EITEMS *items, int a, int b)
	{
	ctx->meth=meth;
	return(meth->init(ctx,items,a,b));
	}

int PK_priv_enc(PK_CTX *ctx, unsigned char *out, int *outl, unsigned int max, unsigned char *in, int inl, int arg)
	{
	return(ctx->meth->crypt(ctx,PK_OP_PRIV_ENC,out,outl,max,in,inl,arg));
	}

int PK_pub_dec(PK_CTX *ctx, unsigned char *out, int *outl, unsigned int max, unsigned char *in, int inl, int arg)
	{
	return(ctx->meth->crypt(ctx,PK_OP_PUB_DEC,out,outl,max,in,inl,arg));
	}

int PK_sign(PK_CTX *ctx, unsigned char *out, int *outl, unsigned int max, unsigned char *in, int inl, int arg)
	{
	return(ctx->meth->crypt(ctx,PK_OP_SIGN,out,outl,max,in,inl,arg));
	}

int PK_pub_enc(PK_CTX *ctx, unsigned char *out, int *outl, unsigned int max, unsigned char *in, int inl, int arg)
	{
	return(ctx->meth->crypt(ctx,PK_OP_PUB_ENC,out,outl,max,in,inl,arg));
	}

int PK_priv_dec(PK_CTX *ctx, unsigned char *out, int *outl, unsigned int max, unsigned char *in, int inl, int arg)
	{
	return(ctx->meth->crypt(ctx,PK_OP_PRIV_DEC,out,outl,max,in,inl,arg));
	}

int PK_phase1(PK_CTX *ctx, int arg)
	{
	return(ctx->meth->start(ctx,PK_OP_PHASE1,0,arg));
	}

int PK_phase2(PK_CTX *ctx, unsigned char *out, int *outl, unsigned int max, unsigned char *in, int inl, int arg)
	{
	return(ctx->meth->crypt(ctx,PK_OP_PHASE2,out,outl,max,in,inl,arg));
	}

int PK_get_pubkey(PK_CTX *ctx, unsigned char *out, int *outl, int max, int arg)
	{
	return(ctx->meth->final(ctx,PK_OP_GET_PUBKEY,out,outl,max,arg));
	}

int PK_get_eitem(PK_CTX *ctx, R_EITEM *item, int id, int flags)
	{
	return(ctx->meth->get(ctx,PK_GET_EITEM,id,item));
	}

int PK_get_info(PK_CTX *ctx, int what, int arg, void *out)
	{
	return(ctx->meth->get(ctx,what,arg,out));
	}

int PK_encode_rsa_public_key(int a, int b, int c, int d)
	{
	return(OP_encode(NULL,OP_rsa_pkcs1_public_key_encode(),a,b,c,d));
	}

int PK_decode_rsa_public_key(int a, int b, int c, int d)
	{
	return(OP_decode(NULL,OP_rsa_pkcs1_public_key_decode(),a,b,c,d));
	}

int PK_decode_rsa_private_key(int a, int b, int c, int d)
	{
	return(OP_decode(NULL,OP_rsa_pkcs1_private_key_decode(),a,b,c,d));
	}

int PK_encode_pkcs1_digest(unsigned char *out, int *outl, int max, char *oid, unsigned char *md, int mdlen)
	{
	int len,total;
	unsigned char *p;

	/* SEQUENCE { SEQUENCE { OBJECT, NULL }, OCTET STRING } */
	len=strlen(oid);
	total=(len+4)+(mdlen+4);
	*outl=total+2;
	if (max < total+2) return(1);
	p=out;
	*(p++)=0x30;
	*(p++)=total;
	total-=mdlen+4;
	*(p++)=0x30;
	*(p++)=total;
	*(p++)=0x06;
	*(p++)=len;
	memcpy(p,oid,len);
	p= &(out[len+6]);
	p[0]=0x05;
	p[1]=0x00;
	p[2]=0x04;
	p[3]=mdlen;
	memcpy(&(p[4]),md,mdlen);
	return(0);
	}
