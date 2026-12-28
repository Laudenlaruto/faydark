/* Faydark: RSA's, written from retail's code */
#include <stdio.h>
#include "cryptlib.h"
#include "rsa.h"

static int (*sign_cb)()=NULL;
static int (*sign_ASN1_OCTET_cb)()=NULL;
static int (*verify_cb)()=NULL;
static int (*verify_ASN1_OCTET_cb)()=NULL;

void RSA_set_sign_cb(cb)
int (*cb)();
	{
	sign_cb=cb;
	}

void RSA_set_ASN1_OCTET_sign_cb(cb)
int (*cb)();
	{
	sign_ASN1_OCTET_cb=cb;
	}

void RSA_set_verify_cb(cb)
int (*cb)();
	{
	verify_cb=cb;
	}

void RSA_set_ASN1_OCTET_verify_cb(cb)
int (*cb)();
	{
	verify_ASN1_OCTET_cb=cb;
	}

int RSA_sign_ASN1_OCTET_STRING(type,m,m_len,sigret,siglen,rsa)
int type;
unsigned char *m;
unsigned int m_len;
unsigned char *sigret;
unsigned int *siglen;
RSA *rsa;
	{
	int ret=0;

	if (sign_ASN1_OCTET_cb != NULL)
		ret=(sign_ASN1_OCTET_cb(type,m,m_len,sigret,siglen,rsa));
	return(ret);
	}

int RSA_verify_ASN1_OCTET_STRING(dtype, m, m_len, sigbuf, siglen, rsa)
int dtype;
unsigned char *m;
unsigned int m_len;
unsigned char *sigbuf;
unsigned int siglen;
RSA *rsa;
	{
	int ret=0;

	if (verify_ASN1_OCTET_cb != NULL)
		ret=(verify_ASN1_OCTET_cb(dtype,m,m_len,sigbuf,siglen,rsa));
	return(ret);
	}

int SSL_enable_RSA()
	{
	RSA_set_sign_cb(rsa_sign_cb);
	RSA_set_verify_cb(rsa_verify_cb);
	RSA_set_ASN1_OCTET_sign_cb(rsa_sign_ASN1_OCTET_STRING_cb);
	RSA_set_ASN1_OCTET_verify_cb(rsa_verify_ASN1_OCTET_STRING_cb);
	return(1);
	}
