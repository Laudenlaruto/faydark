/* crypto/bn/bn_estr.c */
/* Faydark: RSA's own, written from retail's code; not in SSLeay */
#include <stdio.h>
#include "cryptlib.h"
#include "bn_lcl.h"
#include "bn_me.h"

/* An exponent as a text of bytes, highest bits first: pairs of a window
 * (odd) and the number of bits to square afterwards. Four bytes are in front:
 * the length (2 bytes), the size of the window and the number of powers. */

static unsigned char exp_zeros[64];

/* the zero bits at the end, one table for every size of the window */
static unsigned char *exp_table[7]={
	&(exp_zeros[63]),
	&(exp_zeros[62]),
	&(exp_zeros[60]),
	&(exp_zeros[56]),
	&(exp_zeros[48]),
	&(exp_zeros[32]),
	&(exp_zeros[ 0]),
	};

static unsigned char exp_3[16]=		{0,8,1,1,1, 1,1,0,0,0};
static unsigned char exp_17[16]=	{0,8,1,1,1, 4,1,0,0,0};
static unsigned char exp_65537[16]=	{0,8,1,1,1,16,1,0,0,0};

static unsigned char exp_zeros[64]={
	6,0,1,0,2,0,1,0,3,0,1,0,2,0,1,0,
	4,0,1,0,2,0,1,0,3,0,1,0,2,0,1,0,
	5,0,1,0,2,0,1,0,3,0,1,0,2,0,1,0,
	4,0,1,0,2,0,1,0,3,0,1,0,2,0,1,0,
	};

int BN_gen_exp_bits(a,out,mode,ctx)
BIGNUM *a;
unsigned char **out;
int mode;
BN_CTX *ctx;
	{
	BIGNUM *tmp;
	unsigned char *p=NULL;
	int n,len,window,num;

	tmp= &(ctx->bn[ctx->tos]);
	n=BN_BITS2*a->top;
	if (a->top == 0) return(0);
	if (a->top == 1)
		{
		if (a->d[0] == 65537)
			p=exp_65537;
		else if (a->d[0] == 17)
			p=exp_17;
		else if (a->d[0] == 3)
			p=exp_3;
		window=1;
		num=1;
		n=64;
		}
	else if (n >= 256)
		{
		window=5;
		num=16;
		n=13;
		}
	else if (n >= 128)
		{
		window=4;
		num=8;
		n=16;
		}
	else
		{
		window=3;
		num=4;
		n=22;
		}
	len=(a->top*n+5)/4;
	if (p == NULL)
		{
		bn_wexpand(tmp,len);
		p=(unsigned char *)tmp->d;
		n=BN_gen_exp_string(&(p[4]),a,window)+2;
		p[0]=n>>8;
		p[1]=n;
		p[2]=window;
		p[3]=num;
		}
	else
		n=8;
	*out=p;
	return(n+2);
	}

/* the next bits that are not used yet */
#define EXP_BITS(w) \
	if (bit == 0) \
		w=l; \
	else \
		w=(l>>bit)|(h<<(BN_BITS2-bit));

/* go on to the next word */
#define EXP_WORD() \
	top--; \
	l=h; \
	if (top >= 2) \
		h= *(d++); \
	else \
		h=0; \
	bit-=BN_BITS2;

int BN_gen_exp_string(out,a,window)
unsigned char *out;
BIGNUM *a;
int window;
	{
	unsigned int bit=0,zeros;
	BN_ULONG *d,l,h=0,w;
	unsigned char *p,*table;
	int c,n,top,mask;

	if (window > 6) window=6;
	table=exp_table[window];
	n=(a->top*BN_BITS2+window-1)/window;
	mask=(1<<window)-1;
	p= &(out[n*2+2]);
	*(p--)=0;
	*(p--)=0;
	d=a->d;
	top=a->top;
	w=l= *(d++);
	if (top >= 2) h= *(d++);

	zeros=0;
	for (;;)
		{
		for (;;)
			{
			c=((int)w)&mask;
			n=table[c];
			if (n == 0) break;
			zeros+=n;
			bit+=n;
			if (zeros >= 256)
				{
				*(p--)=zeros;
				zeros-=256;
				*(p--)=0;
				}
			if (bit >= BN_BITS2)
				{
				if (top < 2) break;
				EXP_WORD();
				}
			EXP_BITS(w);
			}
		if (c == 0) break;
		*(p--)=zeros;
		zeros=window;
		*(p--)=c;
		bit+=window;
		if (bit >= BN_BITS2)
			{
			if (top < 2) break;
			EXP_WORD();
			}
		EXP_BITS(w);
		}
	p++;
	n=2;
	while (*p != 0)
		{
		out[0]=p[0];
		out[1]=p[1];
		p+=2;
		out+=2;
		n+=2;
		}
	out[0]=0;
	out[1]=0;
	return(n);
	}
