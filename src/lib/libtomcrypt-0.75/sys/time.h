#ifdef __cplusplus
extern "C" { /* EXTC_ */
#endif
#ifndef T_
#define T_
typedef long time_t; typedef long clock_t; struct tm { int tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_wday, tm_yday, tm_isdst; };
time_t time(time_t *); struct tm *gmtime(const time_t *); struct tm *localtime(const time_t *); time_t mktime(struct tm *);
#endif
typedef long clock_t; clock_t clock(void);

#ifdef __cplusplus
}
#endif
