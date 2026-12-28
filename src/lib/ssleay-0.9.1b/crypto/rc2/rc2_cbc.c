/* crypto/rc2/rc2_cbc.c */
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

#include "rc2.h"
#include "rc2_locl.h"

void RC2_cbc_encrypt(in, out, length, ks, iv, encrypt)
unsigned char *in;
unsigned char *out;
long length;
RC2_KEY *ks;
unsigned char *iv;
int encrypt;
	{
	register unsigned long tin0,tin1;
	register unsigned long tout0,tout1,xor0,xor1;
	register long l=length;
	unsigned long tin[2];

	if (encrypt)
		{
		c2l(iv,tout0);
		c2l(iv,tout1);
		iv-=8;
		for (l-=8; l>=0; l-=8)
			{
			c2l(in,tin0);
			c2l(in,tin1);
			tin0^=tout0;
			tin1^=tout1;
			tin[0]=tin0;
			tin[1]=tin1;
			RC2_encrypt(tin,ks);
			tout0=tin[0]; l2c(tout0,out);
			tout1=tin[1]; l2c(tout1,out);
			}
		if (l != -8)
			{
			c2ln(in,tin0,tin1,l+8);
			tin0^=tout0;
			tin1^=tout1;
			tin[0]=tin0;
			tin[1]=tin1;
			RC2_encrypt(tin,ks);
			tout0=tin[0]; l2c(tout0,out);
			tout1=tin[1]; l2c(tout1,out);
			}
		l2c(tout0,iv);
		l2c(tout1,iv);
		}
	else
		{
		c2l(iv,xor0);
		c2l(iv,xor1);
		iv-=8;
		for (l-=8; l>=0; l-=8)
			{
			c2l(in,tin0); tin[0]=tin0;
			c2l(in,tin1); tin[1]=tin1;
			RC2_decrypt(tin,ks);
			tout0=tin[0]^xor0;
			tout1=tin[1]^xor1;
			l2c(tout0,out);
			l2c(tout1,out);
			xor0=tin0;
			xor1=tin1;
			}
		if (l != -8)
			{
			c2l(in,tin0); tin[0]=tin0;
			c2l(in,tin1); tin[1]=tin1;
			RC2_decrypt(tin,ks);
			tout0=tin[0]^xor0;
			tout1=tin[1]^xor1;
			l2cn(tout0,tout1,out,l+8);
			xor0=tin0;
			xor1=tin1;
			}
		l2c(xor0,iv);
		l2c(xor1,iv);
		}
	tin0=tin1=tout0=tout1=xor0=xor1=0;
	tin[0]=tin[1]=0;
	}

/* RSA's: unrolled, with 16 bit variables; and compiled without optimization,
 * the whole file (as the code of RC2_cbc_encrypt() shows too) */

/* the rotation of the last one is done together with the next one */
#define ENC_FIRST(n) \
	x0+=p0[n]; \
	x0+=(x3&x2)+(~x3&x1);

#define ENC(a,b,c,d,s,n) \
	a+=p0[n]; \
	t=b<<s; b>>=(16-s); b|=t; \
	a+=(b&c)+(~b&d);

#define ENC_LAST(n) \
	x3+=p0[n]; \
	t=x2<<3; x2>>=13; x2|=t; \
	x3+=(x2&x1); \
	x3+=(~x2&x0); \
	t=x3<<5; x3>>=11; x3|=t;

#define DEC(a,b,c,d,s,n) \
	t=a<<(16-s); a>>=s; a|=t; \
	a=a-p0[n]-(b&c)-(~b&d);

void RC2_encrypt(d,key)
unsigned long *d;
RC2_KEY *key;
	{
	RC2_INT t,x0,x1,x2,x3;
	RC2_INT *p0;
	unsigned long l;

	p0=key->data;
	l=d[0];
	x0=(RC2_INT)l;
	x1=(RC2_INT)(l>>16L);
	l=d[1];
	x2=(RC2_INT)l;
	x3=(RC2_INT)(l>>16L);

	ENC_FIRST(0);
	ENC(x1,x0,x3,x2,1,1);
	ENC(x2,x1,x0,x3,2,2);
	ENC(x3,x2,x1,x0,3,3);
	ENC(x0,x3,x2,x1,5,4);
	ENC(x1,x0,x3,x2,1,5);
	ENC(x2,x1,x0,x3,2,6);
	ENC(x3,x2,x1,x0,3,7);
	ENC(x0,x3,x2,x1,5,8);
	ENC(x1,x0,x3,x2,1,9);
	ENC(x2,x1,x0,x3,2,10);
	ENC(x3,x2,x1,x0,3,11);
	ENC(x0,x3,x2,x1,5,12);
	ENC(x1,x0,x3,x2,1,13);
	ENC(x2,x1,x0,x3,2,14);
	ENC(x3,x2,x1,x0,3,15);
	ENC(x0,x3,x2,x1,5,16);
	ENC(x1,x0,x3,x2,1,17);
	ENC(x2,x1,x0,x3,2,18);
	ENC_LAST(19);

	x0+=p0[x3&0x3f];
	x1+=p0[x0&0x3f];
	x2+=p0[x1&0x3f];
	x3+=p0[x2&0x3f];

	ENC_FIRST(20);
	ENC(x1,x0,x3,x2,1,21);
	ENC(x2,x1,x0,x3,2,22);
	ENC(x3,x2,x1,x0,3,23);
	ENC(x0,x3,x2,x1,5,24);
	ENC(x1,x0,x3,x2,1,25);
	ENC(x2,x1,x0,x3,2,26);
	ENC(x3,x2,x1,x0,3,27);
	ENC(x0,x3,x2,x1,5,28);
	ENC(x1,x0,x3,x2,1,29);
	ENC(x2,x1,x0,x3,2,30);
	ENC(x3,x2,x1,x0,3,31);
	ENC(x0,x3,x2,x1,5,32);
	ENC(x1,x0,x3,x2,1,33);
	ENC(x2,x1,x0,x3,2,34);
	ENC(x3,x2,x1,x0,3,35);
	ENC(x0,x3,x2,x1,5,36);
	ENC(x1,x0,x3,x2,1,37);
	ENC(x2,x1,x0,x3,2,38);
	ENC(x3,x2,x1,x0,3,39);
	ENC(x0,x3,x2,x1,5,40);
	ENC(x1,x0,x3,x2,1,41);
	ENC(x2,x1,x0,x3,2,42);
	ENC_LAST(43);

	x0+=p0[x3&0x3f];
	x1+=p0[x0&0x3f];
	x2+=p0[x1&0x3f];
	x3+=p0[x2&0x3f];

	ENC_FIRST(44);
	ENC(x1,x0,x3,x2,1,45);
	ENC(x2,x1,x0,x3,2,46);
	ENC(x3,x2,x1,x0,3,47);
	ENC(x0,x3,x2,x1,5,48);
	ENC(x1,x0,x3,x2,1,49);
	ENC(x2,x1,x0,x3,2,50);
	ENC(x3,x2,x1,x0,3,51);
	ENC(x0,x3,x2,x1,5,52);
	ENC(x1,x0,x3,x2,1,53);
	ENC(x2,x1,x0,x3,2,54);
	ENC(x3,x2,x1,x0,3,55);
	ENC(x0,x3,x2,x1,5,56);
	ENC(x1,x0,x3,x2,1,57);
	ENC(x2,x1,x0,x3,2,58);
	ENC(x3,x2,x1,x0,3,59);
	ENC(x0,x3,x2,x1,5,60);
	ENC(x1,x0,x3,x2,1,61);
	ENC(x2,x1,x0,x3,2,62);
	ENC_LAST(63);

	d[0]=x0|((unsigned long)x1<<16L);
	d[1]=x2|((unsigned long)x3<<16L);
	}

void RC2_decrypt(d,key)
unsigned long *d;
RC2_KEY *key;
	{
	RC2_INT t,x0,x1,x2,x3;
	RC2_INT *p0;
	unsigned long l;

	p0=key->data;
	l=d[0];
	x0=(RC2_INT)l;
	x1=(RC2_INT)(l>>16L);
	l=d[1];
	x2=(RC2_INT)l;
	x3=(RC2_INT)(l>>16L);

	DEC(x3,x2,x1,x0,5,63);
	DEC(x2,x1,x0,x3,3,62);
	DEC(x1,x0,x3,x2,2,61);
	DEC(x0,x3,x2,x1,1,60);
	DEC(x3,x2,x1,x0,5,59);
	DEC(x2,x1,x0,x3,3,58);
	DEC(x1,x0,x3,x2,2,57);
	DEC(x0,x3,x2,x1,1,56);
	DEC(x3,x2,x1,x0,5,55);
	DEC(x2,x1,x0,x3,3,54);
	DEC(x1,x0,x3,x2,2,53);
	DEC(x0,x3,x2,x1,1,52);
	DEC(x3,x2,x1,x0,5,51);
	DEC(x2,x1,x0,x3,3,50);
	DEC(x1,x0,x3,x2,2,49);
	DEC(x0,x3,x2,x1,1,48);
	DEC(x3,x2,x1,x0,5,47);
	DEC(x2,x1,x0,x3,3,46);
	DEC(x1,x0,x3,x2,2,45);
	DEC(x0,x3,x2,x1,1,44);

	x3-=p0[x2&0x3f];
	x2-=p0[x1&0x3f];
	x1-=p0[x0&0x3f];
	x0-=p0[x3&0x3f];

	DEC(x3,x2,x1,x0,5,43);
	DEC(x2,x1,x0,x3,3,42);
	DEC(x1,x0,x3,x2,2,41);
	DEC(x0,x3,x2,x1,1,40);
	DEC(x3,x2,x1,x0,5,39);
	DEC(x2,x1,x0,x3,3,38);
	DEC(x1,x0,x3,x2,2,37);
	DEC(x0,x3,x2,x1,1,36);
	DEC(x3,x2,x1,x0,5,35);
	DEC(x2,x1,x0,x3,3,34);
	DEC(x1,x0,x3,x2,2,33);
	DEC(x0,x3,x2,x1,1,32);
	DEC(x3,x2,x1,x0,5,31);
	DEC(x2,x1,x0,x3,3,30);
	DEC(x1,x0,x3,x2,2,29);
	DEC(x0,x3,x2,x1,1,28);
	DEC(x3,x2,x1,x0,5,27);
	DEC(x2,x1,x0,x3,3,26);
	DEC(x1,x0,x3,x2,2,25);
	DEC(x0,x3,x2,x1,1,24);
	DEC(x3,x2,x1,x0,5,23);
	DEC(x2,x1,x0,x3,3,22);
	DEC(x1,x0,x3,x2,2,21);
	DEC(x0,x3,x2,x1,1,20);

	x3-=p0[x2&0x3f];
	x2-=p0[x1&0x3f];
	x1-=p0[x0&0x3f];
	x0-=p0[x3&0x3f];

	DEC(x3,x2,x1,x0,5,19);
	DEC(x2,x1,x0,x3,3,18);
	DEC(x1,x0,x3,x2,2,17);
	DEC(x0,x3,x2,x1,1,16);
	DEC(x3,x2,x1,x0,5,15);
	DEC(x2,x1,x0,x3,3,14);
	DEC(x1,x0,x3,x2,2,13);
	DEC(x0,x3,x2,x1,1,12);
	DEC(x3,x2,x1,x0,5,11);
	DEC(x2,x1,x0,x3,3,10);
	DEC(x1,x0,x3,x2,2,9);
	DEC(x0,x3,x2,x1,1,8);
	DEC(x3,x2,x1,x0,5,7);
	DEC(x2,x1,x0,x3,3,6);
	DEC(x1,x0,x3,x2,2,5);
	DEC(x0,x3,x2,x1,1,4);
	DEC(x3,x2,x1,x0,5,3);
	DEC(x2,x1,x0,x3,3,2);
	DEC(x1,x0,x3,x2,2,1);
	DEC(x0,x3,x2,x1,1,0);

	d[0]=x0|((unsigned long)x1<<16L);
	d[1]=x2|((unsigned long)x3<<16L);
	}
