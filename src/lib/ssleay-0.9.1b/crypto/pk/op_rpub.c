/* crypto/pk/op_rpub.c */
/* Faydark: RSA's own, written from retail's code; not in SSLeay */
#include <stdio.h>
#include "cryptlib.h"
#include "r_eitem.h"
#include "pk.h"

/* RSAPublicKey: SEQUENCE { INTEGER n, INTEGER e }. A program for OP_CTX_run(), see op.c: every number holds
 * the operation in the lowest byte and three arguments above it */
static unsigned long rsa_public_key[]={
	0x1060L,0x10018L,0x260L,0x10104240L,0x1001aL,
	0x260L,0x11104240L,0x1L,0x0L,
	};

unsigned long *OP_rsa_pkcs1_public_key_decode()
	{
	return(rsa_public_key);
	}
