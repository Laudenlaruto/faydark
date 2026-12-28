/* crypto/pk/rsa_pad.c */
/* Faydark: RSA's own, written from retail's code; SSLeay has other ones */
#include <stdio.h>
#include "cryptlib.h"
#include "r_os.h"

#define SSL_ROLLBACK	0x800	/* arg: the 8 bytes with 3 that SSL uses */

int rsa_padding_add_pkcs1_type_1(R_RAND *rand, unsigned char *to, int tlen, unsigned char *from, int flen, int arg)
	{
	unsigned char *p;
	int i,n;

	if (tlen < flen+11) return(1);
	/* it may be the same buffer */
	p= &(to[tlen])-flen;
	for (i=flen-1; i>=0; i--)
		p[i]=from[i];
	i=flen+3;
	n=tlen-i;
	p=to;
	*(p++)=0;
	*(p++)=1;
	memset(p,0xff,n);
	p[n]=0;
	return(0);
	}

int rsa_padding_check_pkcs1_type_1(unsigned char *to, int *tolen, unsigned char *from, int flen, int num, int arg)
	{
	unsigned char *p,*end;
	int i;

	if ((flen >= num) || (flen < 10)) goto err;
	p=from;
	end=p+flen;
	if (*p != 1) goto err;
	p++;
	for (i=0; i<8; i++)
		if (*(p++) != 0xff) goto err;
	if (p == end) goto err;
	while (*p == 0xff)
		{
		p++;
		if (p == end) goto err;
		}
	if (p == end) goto err;
	if (*(p++) != 0) goto err;
	*tolen=end-p;
	while (p != end)
		*(to++)= *(p++);
	return(0);
err:
	return(2);
	}

int rsa_padding_add_pkcs1_type_2(R_RAND *rand, unsigned char *to, int tlen, unsigned char *from, int flen, int arg)
	{
	unsigned char *p;
	int i,n;

	if (rand == NULL) return(2);
	if (tlen < flen+11) return(1);
	p= &(to[tlen])-flen;
	for (i=flen-1; i>=0; i--)
		p[i]=from[i];
	i=flen+3;
	n=tlen-i;
	p=to;
	*(p++)=0;
	*(p++)=2;
	R_rand_bytes(rand,p,n);
	for (i=0; i<n; i++)
		{
		if (p[i] == 0)
			{
			R_rand_bytes(rand,&(p[i]),1);
			i--;
			}
		}
	p[n]=0;
	return(0);
	}

int rsa_padding_check_pkcs1_type_2(unsigned char *to, int *tolen, unsigned char *from, int flen, int num, int arg)
	{
	unsigned char *p,*end;
	int i;

	if ((flen >= num) || (flen < 10)) goto err;
	p=from;
	end=p+flen;
	if (*p != 2) goto err;
	for (i=1; i<flen; i++)
		if (p[i] == 0) break;
	if (i < 9) goto err;
	if (i == flen) goto err;
	p= &(p[i+1]);
	*tolen=end-p;
	while (p != end)
		*(to++)= *(p++);
	return(0);
err:
	return(2);
	}

int rsa_padding_add_SSLv23(R_RAND *rand, unsigned char *to, int tlen, unsigned char *from, int flen, int arg)
	{
	unsigned char *p;
	int i,n;

	if (!(arg & SSL_ROLLBACK))
		return(rsa_padding_add_pkcs1_type_2(rand,to,tlen,from,flen,arg & ~SSL_ROLLBACK));
	if (rand == NULL) return(2);
	if (tlen < flen+11) return(1);
	p= &(to[tlen])-flen;
	for (i=flen-1; i>=0; i--)
		p[i]=from[i];
	i=flen+3;
	n=tlen-i-8;
	p=to;
	*(p++)=0;
	*(p++)=2;
	R_rand_bytes(rand,p,n);
	for (i=0; i<n; i++)
		{
		if (p[i] == 0)
			{
			R_rand_bytes(rand,&(p[i]),1);
			i--;
			}
		}
	p+=n;
	memset(p,3,8);
	p[8]=0;
	return(0);
	}

int rsa_padding_check_SSLv23(unsigned char *to, int *tolen, unsigned char *from, int flen, int num, int arg)
	{
	unsigned char *p,*end;
	int i,j;

	if (!(arg & SSL_ROLLBACK))
		return(rsa_padding_check_pkcs1_type_2(to,tolen,from,flen,num,arg & ~SSL_ROLLBACK));
	if ((flen >= num) || (flen < 10)) goto err;
	p=from;
	end=p+flen;
	if (*p != 2) goto err;
	for (i=1; i<flen; i++)
		if (p[i] == 0) break;
	if (i < 9) goto err;
	if (i == flen) goto err;
	for (j=i-8; j<i; j++)
		if (p[j] != 3) goto err;
	p= &(p[i+1]);
	*tolen=end-p;
	while (p != end)
		*(to++)= *(p++);
	return(0);
err:
	return(2);
	}
