/* crypto/pk/op_rpube.c */
/* Faydark: RSA's own, written from retail's code; not in SSLeay */
#include <stdio.h>
#include "cryptlib.h"
#include "r_eitem.h"
#include "pk.h"

/* the same the other way round. A program for OP_CTX_run(), see op.c: every number holds
 * the operation in the lowest byte and three arguments above it */
static unsigned long rsa_public_key_ex[]={
	0x100032L,0x11L,0x101031L,0x111031L,0x1L,
	0x0L,
	};

unsigned long *OP_rsa_pkcs1_public_key_encode()
	{
	return(rsa_public_key_ex);
	}
