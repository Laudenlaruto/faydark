/* crypto/evp/m_md5d.c */
/* Faydark: RSA's own, written from retail's code; not in SSLeay */
#include <stdio.h>
#include "cryptlib.h"
#include "evp.h"
#include "objects.h"

/* only the digest: no signatures */
static EVP_MD md5d_md=
	{
	NID_md5,
	0,
	MD5_DIGEST_LENGTH,
	MD5_Init,
	MD5_Update,
	MD5_Final,
	NULL,NULL,{0,0,0,0,0},
	MD5_CBLOCK,
	sizeof(EVP_MD *)+sizeof(MD5_CTX),
	};

EVP_MD *EVP_md5_digest()
	{
	return(&md5d_md);
	}
