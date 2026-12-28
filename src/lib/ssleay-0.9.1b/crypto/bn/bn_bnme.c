/* crypto/bn/bn_bnme.c */
/* Faydark: RSA's own, written from retail's code; not in SSLeay */
#include <stdio.h>
#include "cryptlib.h"
#include "bn_lcl.h"
#include "bn_me.h"

static int bnme_num=0;
static BN_BNME bnme_table[BN_BNME_MAX]={0};

BN_BNME *BN_bnme_get_info(i)
int i;
	{
	if (i >= bnme_num) return(NULL);
	return(&(bnme_table[i]));
	}

int BN_bnme_delete(i)
int i;
	{
	int j,n=bnme_num;

	if (i < n)
		{
		for (j=i; j+1<n; j++)
			*(bnme_table+j)= *(bnme_table+j+1);
		bnme_num--;
		return(0);
		}
	return(1);
	}

int BN_bnme_insert(meth,min,max,flags,pos)
BN_ME_METHOD *(*meth)();
int min,max,flags,pos;
	{
	int i;

	if (bnme_num >= BN_BNME_MAX) return(1);
	for (i=bnme_num; i>pos; i--)
		*(bnme_table+i)= *(bnme_table+i-1);
	bnme_table[i].meth=meth;
	bnme_table[i].min=min;
	bnme_table[i].max=max;
	bnme_table[i].flags=flags;
	bnme_num++;
	return(0);
	}

void BN_bnme_clear()
	{
	bnme_num=0;
	}

int BN_bnme_set(meth,min,max,flags)
BN_ME_METHOD *(*meth)();
int min,max,flags;
	{
	BN_ME_METHOD *m;
	int i,j= -1,ret,exact;

	m=meth();
	if ((ret=m->useit(m)) != 0) return(ret);

	if (!(flags & BN_BNME_BITS))
		{
		if (min != -1) min=min*BN_BITS2-(BN_BITS2-1);
		if (max != -1) max=max*BN_BITS2;
		}
	if ((min == -1) || (max == -1))
		{
		if (min == -1)
			{
			if (m->words != 0)
				min=(m->words-1)*BN_BITS2+1;
			else
				min=0;
			}
		if (max == -1)
			{
			max=0x7fffffff;
			if (m->words != 0) max=m->words*BN_BITS2;
			}
		}
	flags|=BN_BNME_BITS;
	exact=flags&BN_BNME_EXACT;

	j= -1;
	for (i=0; i<bnme_num; i++)
		{
		if (!(bnme_table[i].flags & BN_BNME_EXACT) && (j == -1)) j=i;
		if ((exact && (bnme_table[i].flags & BN_BNME_EXACT)) == exact)
			if (bnme_table[i].min >= min) break;
		}
	if (i == bnme_num)
		{
		if (exact) i=(j == -1)?0:j;
		return(BN_bnme_insert(meth,min,max,flags,i));
		}
	if ((ret=BN_bnme_insert(meth,min,max,flags,i)) != 0) return(ret);
	i++;
	j++;
	if (i == bnme_num) return(0);

	/* cut or drop what the new one covers */
	if (exact)
		{
		while ((bnme_table[i].flags & BN_BNME_EXACT) == exact)
			{
			if (bnme_table[i].max > max)
				{
				if (bnme_table[i].min <= max)
					{
					bnme_table[i].min=max+1;
					break;
					}
				}
			else
				{
				BN_bnme_delete(i);
				j--;
				}
			if (i >= j) break;
			}
		}
	else
		{
		for (;;)
			{
			if (bnme_table[i].max <= max)
				{
				BN_bnme_delete(i);
				if (i >= bnme_num) return(0);
				}
			else
				{
				if (bnme_table[i].min <= max)
					bnme_table[i].min=max+1;
				return(0);
				}
			}
		}
	return(0);
	}

BN_ME_METHOD *(*BN_bnme_get(bits,flags))()
int bits,flags;
	{
	int i,j= -1;

	if (!(flags & BN_BNME_BITS)) bits*=BN_BITS2;
	for (i=0; i<bnme_num; i++)
		{
		if (bnme_table[i].max >= bits)
			{
			if (bnme_table[i].min <= bits)
				{
				if (!(bnme_table[i].flags & BN_BNME_EXACT))
					return(bnme_table[i].meth);
				j=i;
				}
			else
				break;
			}
		}
	if (j != -1) return(bnme_table[j].meth);
	return(NULL);
	}

int BN_library_init(table)
BN_BNME *table;
	{
	int i;

	for (i=0; table[i].meth != NULL; i++)
		BN_bnme_set(table[i].meth,table[i].min,table[i].max,
			table[i].flags);
	return(0);
	}
