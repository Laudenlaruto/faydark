/* Faydark: RSA's, not SSLeay's; written from retail's instructions. */
#include <stdio.h>
#include "ssl_locl.h"

/* The SSL_FEATURE_ bits that SSL_library_evp_setup() turned on */
static int ssl_features=0;

int SSL_feature_reset()
	{
	ssl_features=0;
	return(1);
	}

int SSL_feature_set(feature)
long feature;
	{
	ssl_features|=feature;
	return(1);
	}

int SSL_feature_clear(feature)
long feature;
	{
	ssl_features&= ~feature;
	return(1);
	}

int SSL_feature_test(feature)
long feature;
	{
	return(ssl_features&feature);
	}
