/* Faydark: RSA's cryptography methods (crypto_sslc_), written from retail's code; the table is in r_global.h */
#ifndef HEADER_R_CRYPTO_H
#define HEADER_R_CRYPTO_H

#include "r_global.h"

typedef struct r_data_st
	{
	unsigned int length;
	unsigned char *data;
	} R_DATA;

typedef struct crypto_ctx_st
	{
	struct { int unknown[5]; int random; } *global;
	CRYPTO_METHOD *method;
	int unknown8;
	int unknownC;
	int unknown10;
	int mode;
	int unknown18;
	char *data;
	} CRYPTO_CTX;

#define CRYPTO_MODE_HMAC	3

#define CRYPTO_INFO_KEY_LEN		1
#define CRYPTO_INFO_CTX_KEY_LEN		5
#define CRYPTO_INFO_IV_LEN		6
#define CRYPTO_INFO_7			7
#define CRYPTO_INFO_EX_LONG		8
#define CRYPTO_INFO_BLOCK_SIZE		10
#define CRYPTO_INFO_DIGEST_SIZE		11
#define CRYPTO_INFO_RANDOM		12

#define R_ERROR_FAILED		10001
#define R_ERROR_ALLOC		10005
#define R_ERROR_NOT_FOUND	10008
#define R_ERROR_BAD_VALUE	10011
#define R_ERROR_NULL_ARG	10017
#define R_ERROR_NOT_SUPPORTED	10018
#define R_ERROR_BAD_LENGTH	10022
#define R_ERROR_BAD_KEY_LENGTH	10023

#endif
