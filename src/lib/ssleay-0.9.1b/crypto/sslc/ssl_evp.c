/* Faydark: RSA's, written from retail's code: the key functions as the SSL code calls them. SSLeay has none of it but
 * SSL_X509_certificate_type(), its X509_certificate_type(). */
#include <stdio.h>
#include "cryptlib.h"
#include "evp.h"
#include "x509.h"
#include "sslcert.h"

#define SSL_FEATURE_DSA	2

unsigned int SSL_feature_test();

int SSL_EVP_PKEY_bits(EVP_PKEY *pkey)
	{
	if ((pkey->type == EVP_PKEY_DSA) && !SSL_feature_test(SSL_FEATURE_DSA))
		return(0);
	return(EVP_PKEY_bits(pkey));
	}

int SSL_EVP_PKEY_size(EVP_PKEY *pkey)
	{
	if (pkey == NULL) return(0);
	if ((pkey->type == EVP_PKEY_DSA) && !SSL_feature_test(SSL_FEATURE_DSA))
		return(0);
	return(EVP_PKEY_size(pkey));
	}

int SSL_EVP_PKEY_save_parameters(EVP_PKEY *pkey, int mode)
	{
	if (SSL_feature_test(SSL_FEATURE_DSA))
		return(EVP_PKEY_save_parameters(pkey,mode));
	else
		return(0);
	}

int SSL_EVP_PKEY_copy_parameters(EVP_PKEY *to, EVP_PKEY *from)
	{
	if (SSL_feature_test(SSL_FEATURE_DSA))
		return(EVP_PKEY_copy_parameters(to,from));
	else
		return(0);
	}

int SSL_EVP_PKEY_missing_parameters(EVP_PKEY *pkey)
	{
	if (SSL_feature_test(SSL_FEATURE_DSA))
		return(EVP_PKEY_missing_parameters(pkey));
	return(0);
	}

int SSL_EVP_PKEY_cmp_parameters(EVP_PKEY *a, EVP_PKEY *b)
	{
	if (SSL_feature_test(SSL_FEATURE_DSA))
		return(EVP_PKEY_cmp_parameters(a,b));
	else
		return(-1);
	}

EVP_PKEY *SSL_EVP_PKEY_new()
	{
	return(EVP_PKEY_new());
	}

void SSL_EVP_PKEY_reference_inc(EVP_PKEY *pkey)
	{
	EVP_PKEY_reference_inc(pkey);
	}

int SSL_EVP_PKEY_assign(EVP_PKEY *pkey, int type, char *key)
	{
	return(EVP_PKEY_assign(pkey,type,key));
	}

int SSL_EVP_PKEY_key_type(EVP_PKEY *pkey)
	{
	return(EVP_PKEY_key_type(pkey));
	}

void SSL_EVP_PKEY_free(EVP_PKEY *pkey)
	{
	EVP_PKEY_free(pkey);
	}

int SSL_X509_certificate_type_ex(int sig, EVP_PKEY *pkey)
	{
	int ret=0;

	if (pkey == NULL) return(0);

	switch (SSL_EVP_PKEY_key_type(pkey))
		{
	case EVP_PKEY_RSA:
		ret=EVP_PK_RSA|EVP_PKT_SIGN;
/*		if (!sign only extension) */
			ret|=EVP_PKT_ENC;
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

	switch (sig)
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

int SSL_X509_certificate_type(X509 *x, EVP_PKEY *pkey)
	{
	EVP_PKEY *pk;

	if (x == NULL) return(0);

	if (pkey == NULL)
		pk=SSLCERT_get_pubkey(x);
	else
		pk=pkey;

	if (pk == NULL) return(0);

	return(SSL_X509_certificate_type_ex(SSLCERT_get_signature_type(x),pk));
	}
