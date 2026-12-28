/* Faydark: the part of RSA's SSL-C between the library and the system (retail's os/), written from retail's code.
 * What SSLeay has of it is in crypto/cryptlib.c and crypto/mem.c under other names. */
#ifndef HEADER_R_OS_H
#define HEADER_R_OS_H

typedef struct r_time_st
	{
	int high;		/* upper half of the seconds */
	unsigned int sec;	/* lower half */
	unsigned int nsec;
	} R_TIME;

/* what the time_mi_ functions work on */
typedef struct time_mi_st
	{
	int type;
	int unknown4;
	R_TIME time;
	} TIME_MI;

#define R_ERROR_NULL_ARG	10017
#ifndef R_ERROR_ALLOC
#define R_ERROR_ALLOC		10005	/* in r_crypto.h too */
#endif
#define R_ERROR_BUFFER_TOO_SMALL	10016
#define R_ERROR_NO_TIME		10019
#define R_ERROR_BAD_FORMAT	10020
#define R_ERROR_BAD_TIME	10022
#define R_ERROR_NOT_AVAILABLE	10077

int R_time_size(void);
R_TIME *R_time(R_TIME *t);
R_TIME *(*R_time_get_func(void))();
void R_time_set_func(R_TIME *(*func)());
R_TIME *R_time_new(void);
void R_time_free(R_TIME *t);
R_TIME *R_time_offset(R_TIME *to, R_TIME *from, int sec, int nsec);
R_TIME *(*R_time_get_offset_func(void))();
void R_time_set_offset_func(R_TIME *(*func)());
int R_time_from_int(R_TIME *t, unsigned int i);
unsigned int R_time_to_int(R_TIME *t);
int R_time_cmp(R_TIME *a, R_TIME *b);
int (*R_time_get_cmp_func(void))();
void R_time_set_cmp_func(int (*func)());
int R_time_import(unsigned char *data, int len, int type, R_TIME *t);
int (*R_time_get_import_func(void))();
void R_time_set_import_func(int (*func)());
int R_time_export(R_TIME *t, int type, unsigned char *data, int len);
int (*R_time_get_export_func(void))();
void R_time_set_export_func(int (*func)());

R_TIME *R_mtime(R_TIME *t);
int R_mtime_set(void);
R_TIME *R_mtime_offset(R_TIME *to, R_TIME *from, int sec, int nsec);
int R_mtime_cmp(R_TIME *a, R_TIME *b);
int R_mtime_import(unsigned char *data, int len, int type, R_TIME *t);
int R_mtime_export(R_TIME *t, int type, unsigned char *data, int len);
int R_mtime_set_all(void);
int SSL_enable_time(void);
int time_mi_time(TIME_MI *t);
int time_mi_loffset(TIME_MI *to, TIME_MI *from, int nsec, int sec);
int time_mi_cmp(TIME_MI *a, TIME_MI *b, int *result);
int time_mi_import(TIME_MI *t, int type, unsigned char *data, int len);
int time_mi_export(TIME_MI *t, int type, unsigned char *data, int *outlen, int max);
int time_mi_offset(TIME_MI *to, TIME_MI *from, long msec);

int R_DIAG_check_stack();
#define R_DIAG_CHECK_STACK() \
	{ static int hit=0; char c=0; \
	hit++; R_DIAG_check_stack(&c,__FILE__,__LINE__,hit); }

typedef struct r_rand_st
	{
	int (*bytes)();
	int (*seed)();
	int (*ctrl)();
	char *data;
	int flags;
	} R_RAND;

#define R_RAND_FLAG_MALLOCED	0x01
#define R_RAND_CTRL_NEW		1
#define R_RAND_CTRL_FREE	2
#define R_RAND_CTRL_COUNT	3
#define R_RAND_CTRL_ADD		16

int R_rand_set_default(R_RAND *r);
int R_rand_seed(R_RAND *r, unsigned char *buf, int num);
int R_rand_bytes(R_RAND *r, unsigned char *buf, int num);
R_RAND *R_rand_new(R_RAND *meth);
void R_rand_free(R_RAND *r);
int R_rand_lib_cleanup(void);
int R_rand_add_entropy(R_RAND *r, int num);
int R_rand_entropy_count(R_RAND *r, long *num);
R_RAND *R_rand_get_default(void);
R_RAND *R_rand_meth_sha1(char *arg);

#endif
