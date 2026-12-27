/* Faydark: RSA's, written from retail's code. SSLeay has none of it. */
#include <stdio.h>
#include "cryptlib.h"
#include "r_os.h"

static R_TIME *(*time_offset_func)()=NULL;
static int (*time_cmp_func)()=NULL;
static int (*time_import_func)()=NULL;
static int (*time_export_func)()=NULL;

R_TIME *R_time_new()
	{
	R_TIME *t,*ret=NULL;

	t=(R_TIME *)Malloc(sizeof(R_TIME));
	if (t != NULL)
		{
		ret=R_time(t);
		if (ret == NULL) Free(t);
		}
	return(ret);
	}

void R_time_free(R_TIME *t)
	{
	Free(t);
	}

R_TIME *R_time_offset(R_TIME *to, R_TIME *from, int sec, int nsec)
	{
	if (time_offset_func != NULL)
		return(time_offset_func(to,from,sec,nsec));
	return(NULL);
	}

R_TIME *(*R_time_get_offset_func())()
	{
	return(time_offset_func);
	}

void R_time_set_offset_func(R_TIME *(*func)())
	{
	time_offset_func=func;
	}

int R_time_from_int(R_TIME *t, unsigned int i)
	{
	unsigned int v;
	unsigned char *p;

	p=(unsigned char *)&i;
	v =((unsigned int)p[0])<<24;
	v|=((unsigned int)p[1])<<16;
	v|=((unsigned int)p[2])<<8;
	v|=((unsigned int)p[3]);
	return(R_time_import((unsigned char *)&v,4,3,t));
	}

unsigned int R_time_to_int(R_TIME *t)
	{
	unsigned char p[4];
	int ret;

	if (R_time_export(t,3,p,4) == 0)
		{
		ret =((unsigned int)p[0])<<24;
		ret|=((unsigned int)p[1])<<16;
		ret|=((unsigned int)p[2])<<8;
		ret|=((unsigned int)p[3]);
		}
	else
		ret= -1;
	return(ret);
	}

int R_time_cmp(R_TIME *a, R_TIME *b)
	{
	if (time_cmp_func != NULL)
		return(time_cmp_func(a,b));
	return(0);
	}

int (*R_time_get_cmp_func())()
	{
	return(time_cmp_func);
	}

void R_time_set_cmp_func(int (*func)())
	{
	time_cmp_func=func;
	}

int R_time_import(unsigned char *data, int len, int type, R_TIME *t)
	{
	if (time_import_func != NULL)
		return(time_import_func(data,len,type,t));
	return(0);
	}

int (*R_time_get_import_func())()
	{
	return(time_import_func);
	}

void R_time_set_import_func(int (*func)())
	{
	time_import_func=func;
	}

int R_time_export(R_TIME *t, int type, unsigned char *data, int len)
	{
	if (time_export_func != NULL)
		return(time_export_func(t,type,data,len));
	return(0);
	}

int (*R_time_get_export_func())()
	{
	return(time_export_func);
	}

void R_time_set_export_func(int (*func)())
	{
	time_export_func=func;
	}
