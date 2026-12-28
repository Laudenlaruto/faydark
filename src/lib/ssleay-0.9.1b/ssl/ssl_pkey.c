/* Faydark: RSA's, not SSLeay's; written from retail's instructions.
 * The EVP_PKEY functions as the ssl part calls them: without DSA
 * (SSL_FEATURE_DSA) nothing may need the DSA code. */
#include <stdio.h>
#include "ssl_locl.h"

int SSL_EVP_PKEY_bits(pkey)
EVP_PKEY *pkey;
	{
	if ((pkey->type != EVP_PKEY_DSA) || SSL_feature_test(SSL_FEATURE_DSA))
		return(EVP_PKEY_bits(pkey));
	return(0);
	}

int SSL_EVP_PKEY_size(pkey)
EVP_PKEY *pkey;
	{
	if (pkey == NULL)
		return(0);
	if ((pkey->type != EVP_PKEY_DSA) || SSL_feature_test(SSL_FEATURE_DSA))
		return(EVP_PKEY_size(pkey));
	return(0);
	}

int SSL_EVP_PKEY_save_parameters(pkey,mode)
EVP_PKEY *pkey;
int mode;
	{
	if (SSL_feature_test(SSL_FEATURE_DSA))
		return(EVP_PKEY_save_parameters(pkey,mode));
	return(0);
	}

int SSL_EVP_PKEY_copy_parameters(to,from)
EVP_PKEY *to;
EVP_PKEY *from;
	{
	if (SSL_feature_test(SSL_FEATURE_DSA))
		return(EVP_PKEY_copy_parameters(to,from));
	return(0);
	}

int SSL_EVP_PKEY_missing_parameters(pkey)
EVP_PKEY *pkey;
	{
	if (SSL_feature_test(SSL_FEATURE_DSA))
		return(EVP_PKEY_missing_parameters(pkey));
	return(0);
	}

int SSL_EVP_PKEY_cmp_parameters(a,b)
EVP_PKEY *a;
EVP_PKEY *b;
	{
	if (SSL_feature_test(SSL_FEATURE_DSA))
		return(EVP_PKEY_cmp_parameters(a,b));
	return(-1);
	}

EVP_PKEY *SSL_EVP_PKEY_new()
	{
	return(EVP_PKEY_new());
	}

void SSL_EVP_PKEY_reference_inc(pkey)
EVP_PKEY *pkey;
	{
	EVP_PKEY_reference_inc(pkey);
	}

int SSL_EVP_PKEY_assign(pkey,type,key)
EVP_PKEY *pkey;
int type;
char *key;
	{
	return(EVP_PKEY_assign(pkey,type,key));
	}

int SSL_EVP_PKEY_key_type(pkey)
EVP_PKEY *pkey;
	{
	return(EVP_PKEY_key_type(pkey));
	}

void SSL_EVP_PKEY_free(pkey)
EVP_PKEY *pkey;
	{
	EVP_PKEY_free(pkey);
	}

/* X509_certificate_type() in two parts and without EVP_PKT_EXCH */
int SSL_X509_certificate_type_ex(sig_type,pkey)
int sig_type;
EVP_PKEY *pkey;
	{
	int ret=0;

	if (pkey == NULL)
		return(0);

	switch (SSL_EVP_PKEY_key_type(pkey))
		{
	case EVP_PKEY_RSA:
		ret=EVP_PK_RSA|EVP_PKT_SIGN|EVP_PKT_ENC;
		break;
	case EVP_PKEY_DSA:
		ret=EVP_PK_DSA|EVP_PKT_SIGN;
		break;
	case EVP_PKEY_DH:
		ret=EVP_PK_DH|EVP_PKT_EXCH;
		break;
	default:
		break;
		}

	switch (sig_type)
		{
	case EVP_PKEY_RSA:
		ret|=EVP_PKS_RSA;
		break;
	case EVP_PKS_DSA:
		ret|=EVP_PKS_DSA;
		break;
	default:
		break;
		}

	if (SSL_EVP_PKEY_size(pkey) <= 512)
		ret|=EVP_PKT_EXP;
	return(ret);
	}

int SSL_X509_certificate_type(x,pkey)
X509 *x;
EVP_PKEY *pkey;
	{
	EVP_PKEY *pk;

	if (x == NULL)
		return(0);

	if (pkey == NULL)
		pk=SSLCERT_get_pubkey(x);
	else
		pk=pkey;
	if (pk == NULL)
		return(0);

	return(SSL_X509_certificate_type_ex(SSLCERT_get_signature_type(x),pk));
	}
