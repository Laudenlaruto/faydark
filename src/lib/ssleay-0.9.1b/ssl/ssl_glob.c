/* Faydark: RSA's, not SSLeay's; written from retail's instructions. */
#include <stdio.h>
#include "ssl_locl.h"

static SSLC_GLOBAL sslc_global={
	NULL,
	0,
	NULL,
	0,
	{
	ssl_undefined_function,
	ssl_undefined_function,
	ssl_undefined_function,
	ssl_undefined_function,
	ssl_undefined_function,
	ssl_undefined_function,
	}
	};

SSLC_GLOBAL *get_sslc_global()
	{
	return(&sslc_global);
	}
