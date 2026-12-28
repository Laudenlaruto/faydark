/* crypto/bn/bn_def.c */
/* Faydark: RSA's own, written from retail's code; not in SSLeay */
#include <stdio.h>
#include "cryptlib.h"
#include "bn_lcl.h"
#include "bn_me.h"

static int first=1;
static BN_BNME default_exp_table[]={
	{NULL,0,0,0},
	};

BN_BNME *BN_get_default_exp_table()
	{
	return(default_exp_table);
	}

int BN_default_init()
	{
	if (first)
		{
		first=0;
		BN_library_init(default_exp_table);
		}
	return(0);
	}
