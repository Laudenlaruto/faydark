/* Faydark: RSA's: what SSLeay keeps in static variables of its files is one structure in RSA's SSL-C, get_common_global() */
#ifndef HEADER_R_GLOBAL_H
#define HEADER_R_GLOBAL_H

#include "stack.h"
#include "lhash.h"
#include "r_os.h"

typedef struct crypto_method_st
	{
	char *name;
	int id;
	int (*ctx_init)();
	int (*ctx_final)();
	int (*get_info)();
	int (*set_info)();
	int (**funcs)();		/* what each one of them is depends on the type */
	int type;
	char *(*algorithm)();
	} CRYPTO_METHOD;

typedef struct r_common_global_st
	{
	STACK *bio_meth;
	LHASH *error_hash;
	LHASH *thread_hash;
	struct bn_me_method_st *(*bn_me_method)();
	int unknown10;
	int unknown14;
	char *unknown18;
	int des_check_key;
	struct dsa_st *(*dsa_new)();
	void (*dsa_free)();
	int (*dsa_size)();
	int (*dsa_sign_setup)();
	int (*dsa_sign)();
	int (*dsa_verify)();
	struct dsa_st *(*dsa_params_dup)();
	CRYPTO_METHOD methods[11];
	int month_days[2][13];		/* days before each month, second row for leap years */
	R_TIME zero_time;
	int unknown23C;
	unsigned long des_tables[8][64];
	} R_COMMON_GLOBAL;

R_COMMON_GLOBAL *get_common_global();

#endif
