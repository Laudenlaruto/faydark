/* crypto/os/r_ps2tm.c */
/* Faydark: RSA's own, written from retail's code; not in SSLeay */
#include <stdio.h>
#include "cryptlib.h"

/* The clock of the PS2 as seconds since 1970. The two last functions follow
 * mktime() of the GNU C library. */

/* what Sony's sceCdReadClock() gives, all in BCD */
typedef struct cd_clock_st
	{
	unsigned char stat;
	unsigned char second;
	unsigned char minute;
	unsigned char hour;
	unsigned char pad;
	unsigned char day;
	unsigned char month;
	unsigned char year;
	} CD_CLOCK;

/* a struct tm without the day of the week */
typedef struct clock_tm_st
	{
	int sec;
	int min;
	int hour;
	int mday;
	int mon;
	int year;
	int yday;
	} CLOCK_TM;

int sceCdReadClock(CD_CLOCK *clock);

static int from_bcd(unsigned char *p);
static int year_day(int year, int mon, int mday);
static long make_time(CLOCK_TM *tm);
static long tm_diff(int year, int yday, int hour, int min, int sec, CLOCK_TM *tp);

long sceGetTime()
	{
	CD_CLOCK clock;
	CLOCK_TM tm;

	if (sceCdReadClock(&clock) == 0) return(-1);
	if (clock.stat != 0) return(-1);
	tm.year=from_bcd(&(clock.year))+100;
	tm.mon=from_bcd(&(clock.month))-1;
	tm.mday=from_bcd(&(clock.day));
	tm.hour=from_bcd(&(clock.hour));
	tm.min=from_bcd(&(clock.minute));
	tm.sec=from_bcd(&(clock.second));
	tm.yday=year_day(tm.year+1900,tm.mon,tm.mday);
	return(make_time(&tm));
	}

static int from_bcd(unsigned char *p)
	{
	unsigned int c= *p;

	return((c>>4)*10+(c & 0x0f));
	}

/* days before each month, second row for leap years */
unsigned short __mon_yday[2][13]={
	{0,31,59,90,120,151,181,212,243,273,304,334,365},
	{0,31,60,91,121,152,182,213,244,274,305,335,366},
	};

#define IS_LEAP(year) \
	(((year)%4 == 0) && (((year)%100 != 0) || ((year)%400 == 0)))

static int year_day(int year, int mon, int mday)
	{
	return(__mon_yday[IS_LEAP(year)][mon]+mday);
	}

static long make_time(CLOCK_TM *tm)
	{
	CLOCK_TM epoch;
	int sec=tm->sec;
	int min=tm->min;
	int hour=tm->hour;
	int mday=tm->mday;
	int mon=tm->mon;
	int year_in=tm->year;
	int mon_rem=mon%12;
	int neg=(mon_rem < 0);
	int year=year_in+(mon/12-neg);
	int yday=__mon_yday[IS_LEAP(year+1900)][mon_rem+12*neg]+mday-1;

	if (sec < 0) sec=0;
	if (sec > 59) sec=59;

	epoch.year=70;
	epoch.yday=0;
	epoch.hour=0;
	epoch.min=0;
	epoch.sec=0;
	return(tm_diff(year,yday,hour,min,sec,&epoch));
	}

static long tm_diff(int year, int yday, int hour, int min, int sec, CLOCK_TM *tp)
	{
	int a4,b4,a100,b100,a400,b400,leap_days;
	long years,days;

	if (tp == NULL) return(1);
	a4=(year>>2)+(1900>>2)-!(year & 3);
	b4=(tp->year>>2)+(1900>>2)-!(tp->year & 3);
	a100=a4/25-(a4%25 < 0);
	b100=b4/25-(b4%25 < 0);
	a400=a100>>2;
	b400=b100>>2;
	leap_days=(a4-b4)-(a100-b100)+(a400-b400);
	years=(long)year-tp->year;
	days=365*years+leap_days+(yday-tp->yday);
	return(60*(60*(24*days+(hour-tp->hour))+(min-tp->min))+(sec-tp->sec));
	}
