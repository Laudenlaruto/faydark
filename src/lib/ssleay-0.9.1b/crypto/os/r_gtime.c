/* Faydark: RSA's, written from retail's code. SSLeay has none of it. */
#include <stdio.h>
#include "cryptlib.h"
#include "r_os.h"

static R_TIME *(*time_func)()=NULL;

int R_time_size()
	{
	return(sizeof(R_TIME));
	}

R_TIME *R_time(R_TIME *t)
	{
	if (time_func != NULL)
		return(time_func(t));
	return(NULL);
	}

R_TIME *(*R_time_get_func())()
	{
	return(time_func);
	}

void R_time_set_func(R_TIME *(*func)())
	{
	time_func=func;
	}
