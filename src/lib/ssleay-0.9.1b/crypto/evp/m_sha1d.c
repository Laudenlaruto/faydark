/* crypto/evp/m_sha1d.c */
/* Faydark: RSA's own, written from retail's code; not in SSLeay */
#include <stdio.h>
#include "cryptlib.h"
#include "evp.h"
#include "objects.h"

/* only the digest: no signatures */
static EVP_MD sha1d_md=
	{
	NID_sha1,
	NID_sha1WithRSAEncryption,
	SHA_DIGEST_LENGTH,
	SHA1_Init,
	SHA1_Update,
	SHA1_Final,
	NULL,NULL,{0,0,0,0,0},
	SHA_CBLOCK,
	sizeof(EVP_MD *)+sizeof(SHA_CTX),
	(void (*)())SHA1_Setup,
	NULL,
	};

EVP_MD *EVP_sha1_digest()
	{
	return(&sha1d_md);
	}
