/* crypto/os/r_rsha1.c */
/* Faydark: RSA's own, written from retail's code; not in SSLeay */
#include <stdio.h>
#include "cryptlib.h"
#include "r_os.h"
#include "evp.h"

#define STATE_SIZE	24

typedef struct rand_sha1_st
	{
	unsigned char state[STATE_SIZE];
	unsigned char *pool;	/* STATE_SIZE bytes too */
	unsigned int count;
	EVP_MD *md;
	EVP_MD_CTX *ctx;
	long entropy;
	int flags;
	} RAND_SHA1;

#define RAND_SHA1_MALLOCED	0x01
#define RAND_SHA1_READY		0x02

#define SHA1_DATA(r)	((RAND_SHA1 *)(r)->data)

static int sha1_bytes(R_RAND *r, unsigned char *buf, int num);
static int sha1_seed(R_RAND *r, unsigned char *buf, int num);
static int sha1_ctrl(R_RAND *r, int cmd, void *arg);

static RAND_SHA1 rand_state={
	{ 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,10,11,
	 12,13,14,15,16,17,18,19,20,21,22,23},
	NULL,0,NULL,NULL,0,0,
	};

static R_RAND rand_sha1={
	sha1_bytes,
	sha1_seed,
	sha1_ctrl,
	(char *)&rand_state,
	0,
	};

R_RAND *R_rand_meth_sha1(char *arg)
	{
	int n;

	if (!(rand_state.flags & RAND_SHA1_READY))
		{
		n=2;
		rand_state.flags|=RAND_SHA1_READY;
		rand_state.pool=rand_state.state;
		rand_state.md=EVP_sha1_digest();
		rand_state.ctx=NULL;
		sha1_ctrl(&rand_sha1,R_RAND_CTRL_ADD,&n);
		}
	return(&rand_sha1);
	}

/* stir a digest into both halves; count says where */
#define MIX(st,md,n) \
	a=(st->count*(n/2))%STATE_SIZE; \
	b=(a+n/2)%STATE_SIZE; \
	for (i=0; i<n/2; i++) \
		{ \
		st->state[(a+i)%STATE_SIZE]^=md[i]; \
		st->pool[(b+i)%STATE_SIZE]^=md[i+n/2]; \
		}

static int sha1_bytes(R_RAND *r, unsigned char *buf, int num)
	{
	unsigned char md[EVP_MAX_MD_SIZE];
	unsigned int len;
	RAND_SHA1 *st=SHA1_DATA(r);
	EVP_MD_CTX *ctx;
	int done,n,i,a,b;

	ctx=st->ctx;
	if (ctx == NULL)
		{
		if ((ctx=EVP_MD_CTX_new()) == NULL) return(0);
		}
	/* whatever is in the buffer cannot make it worse */
	sha1_seed(r,buf,num);
	done=0;
	n=EVP_MD_size(st->md);
	while (done < num)
		{
		EVP_DigestInit(ctx,st->md);
		EVP_DigestUpdate(ctx,st->state,STATE_SIZE);
		EVP_DigestUpdate(ctx,st->pool,STATE_SIZE);
		EVP_DigestUpdate(ctx,(unsigned char *)&(st->count),sizeof(st->count));
		st->count++;
		EVP_DigestFinal(ctx,md,&len);
		for (i=n; (done < num) && (i != 0); )
			buf[done++]=md[--i];

		EVP_DigestInit(ctx,st->md);
		EVP_DigestUpdate(ctx,st->state,STATE_SIZE);
		EVP_DigestUpdate(ctx,st->pool,STATE_SIZE);
		EVP_DigestUpdate(ctx,(unsigned char *)&(st->count),sizeof(st->count));
		EVP_DigestUpdate(ctx,md,n);
		EVP_DigestFinal(ctx,md,&len);
		MIX(st,md,n);
		}
	if (st->ctx == NULL) EVP_MD_CTX_free(ctx);
	return(num);
	}

static int sha1_seed(R_RAND *r, unsigned char *buf, int num)
	{
	unsigned char md[EVP_MAX_MD_SIZE];
	unsigned int len;
	RAND_SHA1 *st=SHA1_DATA(r);
	EVP_MD_CTX *ctx;
	int n,i,a,b;

	ctx=st->ctx;
	if (ctx == NULL)
		{
		if ((ctx=EVP_MD_CTX_new()) == NULL) return(0);
		}
	n=EVP_MD_size(st->md);
	EVP_DigestInit(ctx,st->md);
	EVP_DigestUpdate(ctx,buf,num);
	EVP_DigestUpdate(ctx,st->state,STATE_SIZE);
	EVP_DigestUpdate(ctx,st->pool,STATE_SIZE);
	EVP_DigestUpdate(ctx,(unsigned char *)&(st->count),sizeof(st->count));
	st->count++;
	EVP_DigestFinal(ctx,md,&len);
	MIX(st,md,n);
	if (st->ctx == NULL) EVP_MD_CTX_free(ctx);
	return(num);
	}

static int sha1_ctrl(R_RAND *r, int cmd, void *arg)
	{
	RAND_SHA1 *st,*from;
	long t;

	switch (cmd)
		{
	case R_RAND_CTRL_NEW:
		if (r == NULL) r= &rand_sha1;
		if ((st=(RAND_SHA1 *)Malloc(sizeof(RAND_SHA1))) == NULL) return(1);
		from=SHA1_DATA(r);
		st->pool=from->pool;
		memcpy(st->state,from->state,STATE_SIZE);
		st->entropy=from->entropy;
		st->count=0;
		st->md=from->md;
		st->ctx=EVP_MD_CTX_new();
		st->flags=RAND_SHA1_MALLOCED;
		((R_RAND *)arg)->data=(char *)st;
		return(0);
	case R_RAND_CTRL_FREE:
		if (r == NULL) r= &rand_sha1;
		st=SHA1_DATA(r);
		if (st == NULL) return(0);
		if (st->ctx != NULL)
			{
			EVP_MD_CTX_free(st->ctx);
			st->ctx=NULL;
			}
		if (st->flags & RAND_SHA1_MALLOCED) Free(r->data);
		return(0);
	case R_RAND_CTRL_COUNT:
		st=SHA1_DATA(r);
		if (arg == NULL) return(0);
		*((long *)arg)=st->entropy;
		return(0);
	case R_RAND_CTRL_ADD:
		st=SHA1_DATA(r);
		t=sceGetTime();
		sha1_seed(r,(unsigned char *)&t,sizeof(t));
		st->entropy++;
		return(0);
	default:
		return(0);
		}
	}
