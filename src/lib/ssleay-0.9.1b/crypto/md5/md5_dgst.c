/* crypto/md5/md5_dgst.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 *
 * This package is an SSL implementation written
 * by Eric Young (eay@cryptsoft.com).
 * The implementation was written so as to conform with Netscapes SSL.
 * 
 * This library is free for commercial and non-commercial use as long as
 * the following conditions are aheared to.  The following conditions
 * apply to all code found in this distribution, be it the RC4, RSA,
 * lhash, DES, etc., code; not just the SSL code.  The SSL documentation
 * included with this distribution is covered by the same copyright terms
 * except that the holder is Tim Hudson (tjh@cryptsoft.com).
 * 
 * Copyright remains Eric Young's, and as such any Copyright notices in
 * the code are not to be removed.
 * If this package is used in a product, Eric Young should be given attribution
 * as the author of the parts of the library used.
 * This can be in the form of a textual message at program startup or
 * in documentation (online or textual) provided with the package.
 * 
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *    "This product includes cryptographic software written by
 *     Eric Young (eay@cryptsoft.com)"
 *    The word 'cryptographic' can be left out if the rouines from the library
 *    being used are not cryptographic related :-).
 * 4. If you include any Windows specific code (or a derivative thereof) from 
 *    the apps directory (application code) you must include an acknowledgement:
 *    "This product includes software written by Tim Hudson (tjh@cryptsoft.com)"
 * 
 * THIS SOFTWARE IS PROVIDED BY ERIC YOUNG ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 * 
 * The licence and distribution terms for any publically available version or
 * derivative of this code cannot be changed.  i.e. this code cannot simply be
 * copied and put under another distribution licence
 * [including the GNU Public Licence.]
 */

#include <stdio.h>
#include "md5_locl.h"

char *MD5_version="MD5 part of RCOM 1.1.0 06-Mar-2001";

/* Implemented from RFC1321 The MD5 Message-Digest Algorithm
 * Faydark: RSA's own, written to be small: the rounds are loops over two
 * tables, and the data is kept as bytes until a block is full.
 */

#define INIT_DATA_A (MD5_LONG)0x67452301L
#define INIT_DATA_B (MD5_LONG)0xefcdab89L
#define INIT_DATA_C (MD5_LONG)0x98badcfeL
#define INIT_DATA_D (MD5_LONG)0x10325476L

#ifndef NOPROTO
void md5_block_small(MD5_CTX *c, MD5_LONG *X);
#else
void md5_block_small();
#endif

static MD5_LONG md5_T[64]={
	0xd76aa478L,0xe8c7b756L,0x242070dbL,0xc1bdceeeL,
	0xf57c0fafL,0x4787c62aL,0xa8304613L,0xfd469501L,
	0x698098d8L,0x8b44f7afL,0xffff5bb1L,0x895cd7beL,
	0x6b901122L,0xfd987193L,0xa679438eL,0x49b40821L,
	0xf61e2562L,0xc040b340L,0x265e5a51L,0xe9b6c7aaL,
	0xd62f105dL,0x02441453L,0xd8a1e681L,0xe7d3fbc8L,
	0x21e1cde6L,0xc33707d6L,0xf4d50d87L,0x455a14edL,
	0xa9e3e905L,0xfcefa3f8L,0x676f02d9L,0x8d2a4c8aL,
	0xfffa3942L,0x8771f681L,0x6d9d6122L,0xfde5380cL,
	0xa4beea44L,0x4bdecfa9L,0xf6bb4b60L,0xbebfbc70L,
	0x289b7ec6L,0xeaa127faL,0xd4ef3085L,0x04881d05L,
	0xd9d4d039L,0xe6db99e5L,0x1fa27cf8L,0xc4ac5665L,
	0xf4292244L,0x432aff97L,0xab9423a7L,0xfc93a039L,
	0x655b59c3L,0x8f0ccc92L,0xffeff47dL,0x85845dd1L,
	0x6fa87e4fL,0xfe2ce6e0L,0xa3014314L,0x4e0811a1L,
	0xf7537e82L,0xbd3af235L,0x2ad7d2bbL,0xeb86d391L,
	};

/* the word that is used in the rounds 1, 2 and 3 */
static unsigned char md5_X[48]={
	 1, 6,11, 0, 5,10,15, 4, 9,14, 3, 8,13, 2, 7,12,
	 5, 8,11,14, 1, 4, 7,10,13, 0, 3, 6, 9,12,15, 2,
	 0, 7,14, 5,12, 3,10, 1, 8,15, 6,13, 4,11, 2, 9,
	};

static MD5_LONG md5_endian=1;

void MD5_Init(c)
MD5_CTX *c;
	{
	c->A=INIT_DATA_A;
	c->B=INIT_DATA_B;
	c->C=INIT_DATA_C;
	c->D=INIT_DATA_D;
	c->Nl=0;
	c->Nh=0;
	c->num=0;
	memset(c->data,0,sizeof(c->data));
	}

void MD5_Update(c, data, len)
MD5_CTX *c;
unsigned char *data;
unsigned long len;
	{
	unsigned long l;
	unsigned char *p=(unsigned char *)c->data;
	int i,n;

	if (len == 0) return;

	l=(c->Nl+(len<<3))&0xffffffffL;
	/* 95-05-24 eay Fixed a bug with the overflow handling, thanks to
	 * Wei Dai <weidai@eskimo.com> for pointing it out. */
	if (l < c->Nl) /* overflow */
		c->Nh++;
	c->Nh+=(len>>29);
	c->Nl=l;

	if (c->num != 0)
		{
		if ((c->num+len) < MD5_CBLOCK)
			{
			n=(int)len;
			memcpy(&(p[c->num]),data,n);
			c->num+=n;
			return;
			}
		i=MD5_CBLOCK-c->num;
		memcpy(&(p[c->num]),data,i);
		len-=i;
		data+=i;
		md5_block_small(c,(MD5_LONG *)p);
		c->num=0;
		/* drop through and do the rest */
		}
	while (len >= MD5_CBLOCK)
		{
		memcpy(p,data,MD5_CBLOCK);
		md5_block_small(c,(MD5_LONG *)p);
		data+=MD5_CBLOCK;
		len-=MD5_CBLOCK;
		}
	c->num=(int)len;
	if (len != 0)
		memcpy(p,data,c->num);
	}

void md5_block_small(c, X)
MD5_CTX *c;
MD5_LONG *X;
	{
	MD5_LONG A,B,C,D;
	unsigned long t;
	int i,s=0,inc=0;

	A=c->A;
	B=c->B;
	C=c->C;
	D=c->D;

	if (md5_endian != *(unsigned char *)&md5_endian)
		{
		MD5_LONG *p=X;

		for (i=0; i<MD5_LBLOCK; i++)
			{
			Endian_Reverse32(*p);
			p++;
			}
		}

	/* Round 0 */
	for (i=0; i<16; i++)
		{
		if ((i&3) == 0)
			s=7;
		else
			s+=5;
		A+=X[i]+md5_T[i]+F(B,C,D);
		A=ROTATE(A,s);
		A+=B;
		t=A; A=D; D=C; C=B; B=t;
		}
	/* Round 1 */
	for (i=16; i<32; i++)
		{
		if ((i&3) == 0)
			{
			s=5;
			inc=4;
			}
		else
			{
			s+=inc;
			inc++;
			}
		A+=X[*(md5_X+i-16)]+md5_T[i]+G(B,C,D);
		A=ROTATE(A,s);
		A+=B;
		t=A; A=D; D=C; C=B; B=t;
		}
	/* Round 2 */
	for (i=32; i<48; i++)
		{
		if ((i&3) == 0)
			s=4;
		else
			{
			s+=7;
			if ((i&1) == 0)
				s-=2;
			}
		A+=X[*(md5_X+i-16)]+md5_T[i]+H(B,C,D);
		A=ROTATE(A,s);
		A+=B;
		t=A; A=D; D=C; C=B; B=t;
		}
	/* Round 3 */
	for (i=48; i<64; i++)
		{
		if ((i&3) == 0)
			{
			s=6;
			inc=4;
			}
		else
			{
			s+=inc;
			inc++;
			}
		A+=X[*(md5_X+i-16)]+md5_T[i]+I(B,C,D);
		A=ROTATE(A,s);
		A+=B;
		t=A; A=D; D=C; C=B; B=t;
		}

	A+=c->A;
	B+=c->B;
	C+=c->C;
	D+=c->D;
	c->A=A;
	c->B=B;
	c->C=C;
	c->D=D;
	}

void MD5_Final(md, c)
unsigned char *md;
MD5_CTX *c;
	{
	int i;
	MD5_LONG l;
	unsigned char *p;

	p=(unsigned char *)c->data;
	i=c->num;

	/* c->num should definitly have room for at least one more byte. */
	p[i]=0x80;
	i++;
	if (c->num >= MD5_LAST_BLOCK)
		{
		for (; i<MD5_CBLOCK; i++)
			p[i]=0;
		md5_block_small(c,(MD5_LONG *)p);
		i=0;
		}
	memset(&(p[i]),0,MD5_LAST_BLOCK-i);

	l=c->Nl;
	p[56]=(unsigned char)(l    );
	p[57]=(unsigned char)(l>> 8);
	p[58]=(unsigned char)(l>>16);
	p[59]=(unsigned char)(l>>24);
	l=c->Nh;
	p[60]=(unsigned char)(l    );
	p[61]=(unsigned char)(l>> 8);
	p[62]=(unsigned char)(l>>16);
	p[63]=(unsigned char)(l>>24);
	md5_block_small(c,(MD5_LONG *)p);

	p=md;
	l=c->A; l2c(l,p);
	l=c->B; l2c(l,p);
	l=c->C; l2c(l,p);
	l=c->D; l2c(l,p);
	c->num=0;
	}

void MD5_Transform(c,b)
MD5_CTX *c;
unsigned char *b;
	{
	MD5_LONG p[MD5_LBLOCK];
	MD5_LONG *q;
	MD5_LONG l;
	int i;

	q=p;
	for (i=(MD5_LBLOCK/4); i; i--)
		{
		c2l(b,l); *(q++)=l;
		c2l(b,l); *(q++)=l;
		c2l(b,l); *(q++)=l;
		c2l(b,l); *(q++)=l; 
		} 
	md5_block_small(c,p);
	}
