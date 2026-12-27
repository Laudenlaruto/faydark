/* Faydark: RSA's, written from retail's code. SSLeay has none of it. */
#include <stdio.h>
#include "cryptlib.h"
#include "r_os.h"

R_TIME *R_mtime(R_TIME *t)
	{
	TIME_MI mi;

	if (t == NULL) goto err;
	if (time_mi_time(&mi) != 0) goto err;
	*t=mi.time;
	return(t);
err:
	return(NULL);
	}

int R_mtime_set()
	{
	R_time_set_func(R_mtime);
	return(0);
	}

R_TIME *R_mtime_offset(R_TIME *to, R_TIME *from, int sec, int nsec)
	{
	TIME_MI mi;

	memset(&mi,0,sizeof(mi));
	if (to == NULL) goto err;
	if (from != NULL)
		mi.time= *from;
	if (time_mi_loffset(&mi,&mi,nsec,sec) != 0) goto err;
	*to=mi.time;
	return(to);
err:
	return(NULL);
	}

int R_mtime_cmp(R_TIME *a, R_TIME *b)
	{
	TIME_MI ma,mb;
	int ret;

	memset(&ma,0,sizeof(ma));
	memset(&mb,0,sizeof(mb));
	if (a != NULL)
		ma.time= *a;
	if (b != NULL)
		mb.time= *b;
	time_mi_cmp(&ma,&mb,&ret);
	return(ret);
	}

int R_mtime_import(unsigned char *data, int len, int type, R_TIME *t)
	{
	int ret;
	TIME_MI mi;

	if (t == NULL) return(R_ERROR_NULL_ARG);
	ret=time_mi_import(&mi,type,data,len);
	*t=mi.time;
	return(ret);
	}

int R_mtime_export(R_TIME *t, int type, unsigned char *data, int len)
	{
	TIME_MI mi;
	unsigned char *end;

	if (t == NULL) return(R_ERROR_NULL_ARG);
	mi.time= *t;
	return(time_mi_export(&mi,type,data,&end,len));
	}

int R_mtime_set_all()
	{
	R_mtime_set();
	R_time_set_offset_func(R_mtime_offset);
	R_time_set_cmp_func(R_mtime_cmp);
	R_time_set_import_func(R_mtime_import);
	R_time_set_export_func(R_mtime_export);
	return(0);
	}
