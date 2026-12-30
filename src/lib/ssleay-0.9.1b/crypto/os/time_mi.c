/* Faydark: RSA's, written from retail's code. SSLeay has none of it. */
#include <stdio.h>
#include <ctype.h>
#include "cryptlib.h"
#include "r_os.h"
#include "bn.h"
#include "r_global.h"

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
	if (x->high > y->high)
		ret=1;
	else if (x->high < y->high)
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

int time_mi_time(TIME_MI *t)
	{
	int ret=0;
	long now;

	if (t == NULL)
		{
		ret=R_ERROR_NULL_ARG;
		goto end;
		}
	now=sceGetTime();
	if (now == -1)
		{
		ret=R_ERROR_NO_TIME;
		goto end;
		}
	t->time.nsec=0;
	t->time.sec=now;
	t->time.high=0;
end:
	return(ret);
	}

#define NSEC_PER_SEC	1000000000

int time_mi_loffset(TIME_MI *to, TIME_MI *from, int nsec, int sec)
	{
	int ret=0,carry=0;
	R_COMMON_GLOBAL *global=get_common_global();
	R_TIME *f,*t;
	int n,s,rest;
	unsigned int low;

	if (to == NULL)
		{
		ret=R_ERROR_NULL_ARG;
		goto end;
		}
	f=(from == NULL)?&(global->zero_time):&(from->time);
	t= &(to->time);
	n=(f->high > -1)?nsec:-nsec;
	s=sec;
	if ((n < 0) && (f->nsec < (unsigned int)-n))
		{
		s--;
		rest=n+NSEC_PER_SEC;
		t->nsec=f->nsec+rest;
		}
	else
		{
		t->nsec=f->nsec+n;
		if (t->nsec > NSEC_PER_SEC-1)
			{
			s=sec+1;
			t->nsec-=NSEC_PER_SEC;
			}
		}
	low=f->sec;
	t->sec=low+s;
	if ((s > 0) && (t->sec < low))
		carry=1;
	else if ((s < 0) && (low < t->sec))
		carry= -1;
	t->high=f->high+carry;
end:
	return(ret);
	}

int time_mi_offset(TIME_MI *to, TIME_MI *from, long msec)
	{
	int ret=0,carry=0;
	R_COMMON_GLOBAL *global=get_common_global();
	R_TIME *f,*t;
	int n,s,rest;
	unsigned int low;

	if (to == NULL)
		{
		ret=R_ERROR_NULL_ARG;
		goto end;
		}
	f=(from == NULL)?&(global->zero_time):&(from->time);
	t= &(to->time);
	n=(int)((msec%1000)*1000000);
	s=(int)(msec/1000);
	n=(f->high > -1)?n:-n;
	if ((n < 0) && (f->nsec < (unsigned int)-n))
		{
		s--;
		rest=n+NSEC_PER_SEC;
		t->nsec=f->nsec+rest;
		}
	else
		{
		t->nsec=f->nsec+n;
		if (t->nsec > NSEC_PER_SEC-1)
			{
			s++;
			t->nsec-=NSEC_PER_SEC;
			}
		}
	low=f->sec;
	t->sec=low+s;
	if ((s > 0) && (t->sec < low))
		carry=1;
	else if ((s < 0) && (low < t->sec))
		carry= -1;
	t->high=f->high+carry;
end:
	return(ret);
	}

/* the forms of a time as text */
#define R_TIME_UTCTIME		1	/* YYMMDDhhmm[ss](Z|+hhmm|-hhmm) */
#define R_TIME_GENERALIZED	2	/* YYYYMMDDhhmmss.f(Z|+hhmm|-hhmm) */
#define R_TIME_BINARY		3	/* seconds, highest byte first */
#define R_TIME_TEXT		6	/* YYYY:MM:DD:hh:mm:ss */

#define NUM_FIELDS		10

typedef struct time_field_st
	{
	int value;
	int digits;		/* at most */
	char sep;		/* the character before it, if any */
	} TIME_FIELD;

#define IS_LEAP(y)	((BN_mod_word(y,400) == 0) || \
			((BN_mod_word(y,4) == 0) && (BN_mod_word(y,100) != 0)))

/* split the text into numbers and return how many there are */
static int get_fields(char *data, int len, TIME_FIELD *f, int max)
	{
	int i=0,n,digits;
	char c;

	for (n=0; (n < max) && (i < len) && ((c=data[i++]) != '\0'); n++)
		{
		if (!isdigit(c))
			{
			if ((f[n].sep != 0) && (f[n].sep != c)) goto end;
			f[n].sep=c;
			digits=0;
			f[n].value=0;
			}
		else
			{
			f[n].value=c-'0';
			digits=1;
			}
		while (digits < f[n].digits)
			{
			if (i >= len) goto end;
			c=data[i++];
			if (c == '\0') goto end;
			if (!isdigit(c)) goto end;
			digits++;
			f[n].value=f[n].value*10+(c-'0');
			}
		}
end:
	return(n);
	}

int time_mi_import(TIME_MI *t, int type, unsigned char *data, int len)
	{
	int frac=0,off_hour=0,off_min=0,off_sign=0,ret=0;
	R_COMMON_GLOBAL *global=get_common_global();
	R_TIME *time;

	if ((data == NULL) || (t == NULL))
		{
		ret=R_ERROR_NULL_ARG;
		goto end;
		}
	time= &(t->time);
	if ((type == R_TIME_UTCTIME) || (type == R_TIME_GENERALIZED) ||
		(type == R_TIME_TEXT))
		{
		int before=0,leap;
		TIME_FIELD f[NUM_FIELDS]={
			{0,2,0},{0,2,0},{0,2,0},{0,2,0},{0,2,0},
			{0,2,0},{0,2,0},{0,2,0},{0,2,0}};
		BIGNUM tmp;
		unsigned char buf[8];
		BIGNUM *d,*n;
		int num,year,mon,day,hour,min,sec,off;
		char sign;

		if ((d=BN_new()) == NULL)
			{
			ret=R_ERROR_ALLOC;
			goto end;
			}
		if (type == R_TIME_GENERALIZED)
			{
			f[0].digits=4;
			f[6].digits=1;
			}
		else if (type == R_TIME_TEXT)
			{
			f[0].digits=4;
			f[1].sep=f[2].sep=f[3].sep=f[4].sep=f[5].sep=':';
			}
		num=get_fields((char *)data,len,f,NUM_FIELDS);
		year=f[0].value;
		mon=f[1].value;
		day=f[2].value;
		hour=f[3].value;
		min=f[4].value;
		sec=f[5].value;
		sign=f[6].sep;
		if (type == R_TIME_UTCTIME)
			{
			if (num < 5)
				{
				ret=R_ERROR_BAD_TIME;
				goto end;
				}
			if (year < 50) year+=100;
			year+=1900;
			if (num == 5)
				{
				sec=0;
				sign=f[5].sep;
				}
			else if (num == 7)
				{
				off_sign=f[5].sep;
				off_hour=sec;
				off_min=f[6].value;
				}
			else if (num == 8)
				{
				off_hour=f[6].value;
				off_sign=sign;
				off_min=f[7].value;
				}
			BN_set_word(d,year);
			}
		else if (type == R_TIME_TEXT)
			{
			if (num != 6)
				{
				ret=R_ERROR_BAD_FORMAT;
				goto end;
				}
			sign='Z';
			BN_set_word(d,year);
			}
		else
			{
			if (num < 7)
				{
				ret=R_ERROR_BAD_FORMAT;
				goto end;
				}
			frac=f[6].value;
			sign=f[7].sep;
			if (num == 9)
				{
				off_hour=f[7].value;
				off_sign=sign;
				off_min=f[8].value;
				}
			BN_set_word(d,year);
			}
		leap=0;
		if (IS_LEAP(d))
			leap=1;
		else
			before=(d->neg == 0);

		if ((mon > 12) ||
			(global->month_days[leap][mon-1]+day > global->month_days[leap][mon]) ||
			(hour > 23) || (min > 59) || (sec > 60) ||
			(off_hour > 12) || (off_min > 59) ||
			((off_sign != '+') && (off_sign != '-') && (toupper(sign) != 'Z')))
			{
			ret=R_ERROR_BAD_TIME;
			goto end;
			}
		if (sec == 60) sec=59;

		/* days since 1970 */
		if ((n=BN_dup(d)) == NULL)
			{
			ret=R_ERROR_ALLOC;
			goto end;
			}
		BN_sub_word(d,1970);
		if (!d->neg) BN_sub_word(n,1);
		BN_mul_word(d,365);
		BN_div_word(n,4);
		BN_add(d,d,n);
		BN_div_word(n,25);
		BN_sub(d,d,n);
		BN_div_word(n,4);
		BN_add(d,d,n);
		BN_sub_word(d,477);
		if (before && d->neg) BN_add_word(d,1);
		BN_add_word(d,global->month_days[leap][mon-1]);
		BN_add_word(d,day-1);

		BN_mul_word(d,24);
		BN_add_word(d,hour);
		BN_mul_word(d,60);
		BN_add_word(d,min);
		BN_mul_word(d,60);
		BN_add_word(d,sec);

		BN_init(&tmp);
		BN_copy(&tmp,d);
		BN_mask_bits(&tmp,64);
		buf[0]=buf[1]=buf[2]=buf[3]=0;
		buf[4]=buf[5]=buf[6]=buf[7]=0;
		BN_bn2bin(&tmp,&(buf[8-BN_num_bytes(&tmp)]));
		BN_free(&tmp);
		time->sec=((unsigned long)buf[7])|((unsigned long)buf[6]<<8)|((unsigned long)buf[5]<<16)|((unsigned long)buf[4]<<24);
		time->high=((unsigned long)buf[3])|((unsigned long)buf[2]<<8)|((unsigned long)buf[1]<<16)|((unsigned long)buf[0]<<24);
		if (d->neg)
			{
			time->sec= ~time->sec;
			time->high= ~time->high;
			if (++(time->sec) == 0) time->high++;
			}
		time->nsec=frac*(NSEC_PER_SEC/10);
		BN_free(d);
		BN_free(n);

		off=(off_hour*60+off_min)*60;
		if (off_sign == '+') off= -off;
		time_mi_offset(t,t,off*1000);
		}
	else if (type == R_TIME_BINARY)
		{
		unsigned char *p,*q;
		int i;

		if (len > sizeof(time->sec)+sizeof(time->high))
			{
			ret=R_ERROR_BAD_TIME;
			goto end;
			}
		time->nsec=0;
		time->sec=0;
		time->high=0;
		p=data+len-1;
		q=(unsigned char *)&(time->sec);
		for (i=0; i<sizeof(time->sec); i++)
			{
			*(q++)= *(p--);
			if (p < data) break;
			}
		if (p < data) goto end;
		q=(unsigned char *)&(time->high);
		for (i=0; i<sizeof(time->high); i++)
			{
			*(q++)= *(p--);
			if (p < data) break;
			}
		}
	else
		ret=R_ERROR_BAD_FORMAT;
end:
	return(ret);
	}

/* Faydark: retail aligns the label of the last "ret=" (0x12FECA8, the nop at 0x12FECA4) to 8 bytes, as the compiler does only
 * behind the start of a loop: a loop that left no code ended the R_TIME_BINARY branch. What it was cannot be read from the
 * code; an empty macro is the least that says so. Listed in tools/fakematch_exceptions.txt. */
int time_mi_export(TIME_MI *t, int type, unsigned char *data, int *outlen, int max)
	{
	int ret=0;
	R_COMMON_GLOBAL *global=get_common_global();
	R_TIME *time;

	if ((data == NULL) || (t == NULL))
		{
		ret=R_ERROR_NULL_ARG;
		goto end;
		}
	time= &(t->time);
	if ((type == R_TIME_UTCTIME) || (type == R_TIME_GENERALIZED) ||
		(type == R_TIME_TEXT))
		{
		R_TIME tmp;
		BIGNUM *d,*y,*n,*l;
		int day= -1,neg=0,leap,yday,year,mon,hour,min,sec;

		if ((d=BN_new()) == NULL)
			{
			ret=R_ERROR_ALLOC;
			goto end;
			}
		if (time->high < 0)
			{
			tmp.high= ~time->high;
			tmp.sec= ~time->sec;
			tmp.nsec=time->nsec;
			time= &tmp;
			if (++(time->sec) == 0) time->high++;
			neg=1;
			}
		BN_set_word(d,time->high);
		BN_lshift(d,d,32);
		BN_add_word(d,time->sec);
		if (neg) d->neg=1;
		sec=BN_div_word(d,60);
		min=BN_div_word(d,60);
		hour=BN_div_word(d,24);

		/* 146097 days are 400 years */
		if ((y=BN_dup(d)) == NULL)
			{
			ret=R_ERROR_ALLOC;
			goto end;
			}
		BN_mul_word(y,400);
		BN_div_word(y,146097);
		if ((n=BN_dup(y)) == NULL)
			{
			ret=R_ERROR_ALLOC;
			goto end;
			}
		BN_add_word(y,1970);
		if ((l=BN_dup(y)) == NULL)
			{
			ret=R_ERROR_ALLOC;
			goto end;
			}
		if (!d->neg) BN_sub_word(l,1);
		BN_mul_word(n,365);
		BN_div_word(l,4);
		BN_add(n,n,l);
		BN_div_word(l,25);
		BN_sub(n,n,l);
		BN_div_word(l,4);
		BN_add(n,n,l);
		BN_sub_word(n,477);
		if (d->neg && !y->neg && !IS_LEAP(y)) BN_add_word(n,1);
		BN_sub(d,d,n);
		if (d->neg)
			{
			BN_sub_word(y,1);
			BN_add_word(d,(IS_LEAP(y))?366:365);
			}
		yday=BN_get_word(d);
		leap=0;
		if (IS_LEAP(y))
			{
			if (yday >= 366)
				{
				BN_add_word(y,1);
				yday-=366;
				}
			else
				leap=1;
			}
		else if (yday >= 365)
			{
			BN_add_word(y,1);
			yday-=365;
			if (IS_LEAP(y)) leap=1;
			}
		for (mon=1; mon<13; mon++)
			{
			if (yday < global->month_days[leap][mon])
				{
				day=yday-global->month_days[leap][mon-1];
				break;
				}
			}
		day++;

		if (type == R_TIME_UTCTIME)
			{
			year=BN_get_word(y);
			if (y->neg || (year >= 2050) || (year < 1950))
				{
				ret=R_ERROR_NO_TIME;
				goto end;
				}
			*outlen=14;
			if (max < 14)
				{
				ret=R_ERROR_BUFFER_TOO_SMALL;
				goto end;
				}
			sprintf((char *)data,"%02ld%02ld%02ld%02ld%02ld%02ldZ",
				year%100,mon,day,hour,min,sec);
			}
		else if (type == R_TIME_GENERALIZED)
			{
			year=BN_get_word(y);
			if (y->neg || (year >= 10000))
				{
				ret=R_ERROR_NO_TIME;
				goto end;
				}
			*outlen=17;
			if (max < 17)
				{
				ret=R_ERROR_BUFFER_TOO_SMALL;
				goto end;
				}
			sprintf((char *)data,"%04ld%02ld%02ld%02ld%02ld%02ld.%ldZ",
				year,mon,day,hour,min,sec,time->nsec/(NSEC_PER_SEC/10));
			}
		else if (type == R_TIME_TEXT)
			{
			year=BN_get_word(y);
			if (y->neg || (year >= 10000))
				{
				ret=R_ERROR_NO_TIME;
				goto end;
				}
			*outlen=20;
			if (max < 20)
				{
				ret=R_ERROR_BUFFER_TOO_SMALL;
				goto end;
				}
			sprintf((char *)data,"%04ld:%02ld:%02ld:%02ld:%02ld:%02ld",
				year,mon,day,hour,min,sec);
			}
		BN_free(d);
		BN_free(y);
		BN_free(n);
		BN_free(l);
		}
	else if (type == R_TIME_BINARY)
		{
		unsigned char *p,*q;
		int i,v,n=8,fill=0,sign=1,found=0;

		if (t->time.high < 0)
			{
			sign= -1;
			fill= -1;
			}
		/* how many bytes are needed */
		v=sign*t->time.high;
		for (i=3; i>=0; i--)
			{
			if ((v>>(i*8))&0xff)
				{
				found=1;
				break;
				}
			n--;
			}
		if (!found)
			{
			v=sign*time->sec;
			for (i=3; i>=0; i--)
				{
				if ((v>>(i*8))&0xff) break;
				n--;
				}
			}
		if (max < n)
			{
			*outlen=n;
			ret=R_ERROR_BUFFER_TOO_SMALL;
			goto end;
			}
		memset(data,fill,max-n);
		*outlen=max;
		q=data+max-1;
		p=(unsigned char *)&(time->sec);
		for (i=0; i<sizeof(time->sec); i++)
			{
			*(q--)= *(p++);
			if (i == n) break;
			}
		if (i == n) goto end;
		p=(unsigned char *)&(time->high);
		for (i=0; i<sizeof(time->high); i++)
			{
			*(q--)= *(p++);
			if (i+4 == n) break;
			}
		do {} while (0);	/* a macro that is empty here */
		}
	else
		ret=R_ERROR_BAD_FORMAT;
end:
	return(ret);
	}
