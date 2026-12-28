/* crypto/bn/bn_mfw.c */
/* Faydark: RSA's own, written from retail's code; not in SSLeay */
#include <stdio.h>
#include "cryptlib.h"
#include "bn_lcl.h"
#include "bn_me.h"

/* BN_from_montgomery() on the words: nd has 2*n words and is overwritten */
void bn_from_montgomery_words(r,nd,mod,n,n0)
BN_ULONG *r,*nd,*mod;
int n;
BN_ULONG n0;
	{
	BN_ULONG *p,v,l,c=0;
	int i;

	p= &(nd[n]);
	for (i=0; i<n; i++)
		{
		v=bn_mul_add_words(nd,mod,n,nd[0]*n0);
		nd++;
		v+=c;
		c=(v < c);
		l= *p+v;
		c+=(l < v);
		*(p++)=l;
		}
	i=n-1;
	if (c == 0)
		{
		if (nd[i] == mod[i])
			for (; i>0; i--)
				if (nd[i] != mod[i]) break;
		c=(nd[i] >= mod[i]);
		}
	if (c)
		bn_sub_words(r,nd,mod,n);
	else
		for (i=0; i<n; i++)
			r[i]=nd[i];
	}
