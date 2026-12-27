/* Faydark: RSA's, written from retail's code. SSLeay has none of it. */
#include <stdio.h>
#include "cryptlib.h"
#include "r_os.h"

int SSL_enable_time()
	{
	R_time_set_func(R_mtime);
	R_time_set_offset_func(R_mtime_offset);
	R_time_set_cmp_func(R_mtime_cmp);
	R_time_set_import_func(R_mtime_import);
	R_time_set_export_func(R_mtime_export);
	return(1);
	}

int time_mi_cmp(TIME_MI *a, TIME_MI *b, int *result)
	{
	R_TIME zero,*x,*y;
	int ret;

	memset(&zero,0,sizeof(zero));
	x=(a == NULL)?&zero:&(a->time);
	y=(b == NULL)?&zero:&(b->time);
	if (x->day > y->day)
		ret=1;
	else if (x->day < y->day)
		ret= -1;
	else if (x->sec > y->sec)
		ret=1;
	else if (x->sec < y->sec)
		ret= -1;
	else if (x->nsec > y->nsec)
		ret=1;
	else if (x->nsec < y->nsec)
		ret= -1;
	else
		ret=0;
	*result=ret;
	return(0);
	}
