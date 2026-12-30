/* Faydark: RSA's: the certificate functions the SSL code uses, one table of functions that SSLCERT_set_field() fills; written from
 * retail's code. SSLeay has none of it. */
#ifndef HEADER_SSLCERT_H
#define HEADER_SSLCERT_H

#include "x509.h"

typedef struct sslcert_item_st
	{
	int type;
	long length;
	unsigned char *data;
	} SSLCERT_ITEM;

typedef int (*SSLCERT_FUNC)();

#define SSLCERT_FIELD_NEW	1
#define SSLCERT_FIELD_FREE	2
#define SSLCERT_FIELD_VERIFY	3
#define SSLCERT_FIELD_DIGEST	4
#define SSLCERT_FIELD_TO_BINARY	5
#define SSLCERT_FIELD_FROM_BINARY	6
#define SSLCERT_FIELD_REFERENCE_INC	7
#define SSLCERT_FIELD_GET_SIGNATURE_TYPE	8
#define SSLCERT_FIELD_SUBJECT_NAME_CMP	9
#define SSLCERT_FIELD_GET_ISSUER_NAME	10
#define SSLCERT_FIELD_GET_SUBJECT_NAME	11
#define SSLCERT_FIELD_GET_PUBKEY	12
#define SSLCERT_FIELD_GET_SERIAL_ITEM	13
#define SSLCERT_FIELD_GET_NOTAFTER_ITEM	14
#define SSLCERT_FIELD_GET_NOTBEFORE_ITEM	15
#define SSLCERT_FIELD_NAME_NEW	16
#define SSLCERT_FIELD_NAME_FREE	17
#define SSLCERT_FIELD_NAME_DUP	18
#define SSLCERT_FIELD_NAME_HASH	19
#define SSLCERT_FIELD_NAME_CMP	21
#define SSLCERT_FIELD_NAME_FROM_BINARY	22
#define SSLCERT_FIELD_NAME_TO_BINARY	31
#define SSLCERT_FIELD_NAME_GET_ITEM	23
#define SSLCERT_FIELD_NAME_GET_ENTRY_COUNT	24
#define SSLCERT_FIELD_NAME_GET_ENTRY	25
#define SSLCERT_FIELD_NAME_ENTRY_GET_ITEMS	26
#define SSLCERT_FIELD_STORE_GET_BY_SUBJECT	27
#define SSLCERT_FIELD_STORE_NEW	35
#define SSLCERT_FIELD_STORE_FREE	36
#define SSLCERT_FIELD_STORE_LOAD_LOCATIONS	37
#define SSLCERT_FIELD_STORE_SET_DEFAULT_PATHS	38
#define SSLCERT_FIELD_STORE_SET_VERIFY_CB	39
#define SSLCERT_FIELD_CTX_NEW	40
#define SSLCERT_FIELD_CTX_INIT	41
#define SSLCERT_FIELD_CTX_FREE	42
#define SSLCERT_FIELD_CTX_CLEANUP	43
#define SSLCERT_FIELD_CTX_GET_EX_NEW_INDEX	44
#define SSLCERT_FIELD_CTX_CLEANUP_EX_DATA	45
#define SSLCERT_FIELD_CTX_SET_EX_DATA	46
#define SSLCERT_FIELD_CTX_GET_EX_DATA	47
#define SSLCERT_FIELD_CTX_GET_ERROR	48
#define SSLCERT_FIELD_CTX_SET_ERROR	49
#define SSLCERT_FIELD_CTX_GET_ERROR_DEPTH	50
#define SSLCERT_FIELD_CTX_GET_CURRENT_CERT	59
#define SSLCERT_FIELD_CTX_UNKNOWNB8	28
#define SSLCERT_FIELD_DO_APPLICATION_CB	29
#define SSLCERT_FIELD_DO_VERIFY_CB	30
#define SSLCERT_FIELD_CHECK_PRIVATE_KEY	32
#define SSLCERT_FIELD_PEM_READ_BIO	33
#define SSLCERT_FIELD_FROM_BINARY_BIO	34
#define SSLCERT_FIELD_PKEY_NEW	52
#define SSLCERT_FIELD_PKEY_FREE	53
#define SSLCERT_FIELD_PKEY_FROM_BINARY	51
#define SSLCERT_FIELD_PKEY_FROM_PUBKEY_BINARY	54
#define SSLCERT_FIELD_PKEY_REFERENCE_INC	55

#define SSLCERT_R_NOT_SET	14

void sslcert_set_clear();
int SSLCERT_set_flag(int flag, int value);
int SSLCERT_get_flag(int flag);
int SSLCERT_set_field(int field, SSLCERT_FUNC func);
int SSLCERT_normal_setup();
char *SSLCERT_OID_to_string(unsigned char *oid, int len, int short_name);
X509 *SSLCERT_new();
void SSLCERT_free(X509 *x);
int SSLCERT_verify(X509 *x, EVP_PKEY *key);
int SSLCERT_digest(X509 *x, EVP_MD *type, unsigned char *md, unsigned int *len);
int SSLCERT_to_binary(X509 *x, unsigned char **pp);
X509 *SSLCERT_from_binary(X509 **x, unsigned char **pp, long length);
void SSLCERT_reference_inc(X509 *x);
int SSLCERT_get_signature_type(X509 *x);
int SSLCERT_subject_name_cmp(X509 *a, X509 *b);
X509_NAME *SSLCERT_get_issuer_name(X509 *x);
X509_NAME *SSLCERT_get_subject_name(X509 *x);
EVP_PKEY *SSLCERT_get_pubkey(X509 *x);
X509_NAME *SSLCERT_NAME_new();
void SSLCERT_NAME_free(X509_NAME *name);
X509_NAME *SSLCERT_NAME_dup(X509_NAME *name);
unsigned long SSLCERT_NAME_hash(X509_NAME *name);
int SSLCERT_NAME_cmp(X509_NAME *a, X509_NAME *b);
X509_NAME *SSLCERT_NAME_from_binary(X509_NAME **name, unsigned char **pp, long length);
int SSLCERT_NAME_to_binary(X509_NAME *name, unsigned char **pp);
int SSLCERT_NAME_get_entry_count(X509_NAME *name);
X509_NAME_ENTRY *SSLCERT_NAME_get_entry(X509_NAME *name, int loc);
X509_STORE *SSLCERT_STORE_new();
void SSLCERT_STORE_free(X509_STORE *store);
int SSLCERT_STORE_load_locations(X509_STORE *store, char *file, char *path);
int SSLCERT_STORE_set_default_paths(X509_STORE *store);
int SSLCERT_STORE_get_by_subject(X509_STORE_CTX *ctx, int type, X509_NAME *name, X509_OBJECT *ret);
X509_STORE_CTX *SSLCERT_STORE_CTX_new();
void SSLCERT_STORE_CTX_init(X509_STORE_CTX *ctx, X509_STORE *store, X509 *x, STACK *chain);
void SSLCERT_STORE_CTX_free(X509_STORE_CTX *ctx);
void SSLCERT_STORE_CTX_cleanup(X509_STORE_CTX *ctx);
int SSLCERT_STORE_CTX_get_ex_new_index(long argl, char *argp, int (*new_func)(), int (*dup_func)(), void (*free_func)());
int SSLCERT_STORE_CTX_cleanup_ex_data();
int SSLCERT_STORE_CTX_set_ex_data(X509_STORE_CTX *ctx, int idx, char *data);
char *SSLCERT_STORE_CTX_get_ex_data(X509_STORE_CTX *ctx, int idx);
int SSLCERT_STORE_CTX_get_error(X509_STORE_CTX *ctx);
void SSLCERT_STORE_CTX_set_error(X509_STORE_CTX *ctx, int error);
int SSLCERT_STORE_CTX_get_error_depth(X509_STORE_CTX *ctx);
X509 *SSLCERT_STORE_CTX_get_current_cert(X509_STORE_CTX *ctx);
int SSLCERT_do_application_cb(char *s, X509 **chain, int (*cb)(), char *arg, long *error);
int SSLCERT_do_verify_cb(char *s, X509 **chain, X509_STORE *store, int (*app_cb)(), char *app_arg, long *error);
int SSLCERT_check_private_key(X509 *x, EVP_PKEY *key);
X509 *SSLCERT_PEM_read_bio_SSLCERT(BIO *bp, X509 **x, int (*cb)());
X509 *SSLCERT_from_binary_bio(BIO *bp, X509 **x);
EVP_PKEY *SSLCERT_PKEY_new();
void SSLCERT_PKEY_free(EVP_PKEY *key);
EVP_PKEY *SSLCERT_PKEY_from_binary(int type, EVP_PKEY **key, unsigned char **pp, long length);
EVP_PKEY *SSLCERT_PKEY_from_PUBKEY_binary(int type, EVP_PKEY **key, unsigned char **pp, long length);
void SSLCERT_PKEY_reference_inc(EVP_PKEY *key);
long SSLCERT_get_version(X509 *x);
int SSLCERT_get_serialNumber_info(X509 *x, int *type, unsigned char **data, long *length);
int SSLCERT_NAME_get_info(X509_NAME *name, unsigned char **data, long *length);
int SSLCERT_STORE_set_verify_cb(X509_STORE *store, int (*cb)());
int SSLCERT_NAME_ENTRY_get_info(X509_NAME_ENTRY *ne, int *oid_type, unsigned char **oid, long *oid_length, int *type, unsigned char **data, long *length);
int SSLCERT_NAME_ENTRY_get_oid_info(X509_NAME_ENTRY *ne, int *type, unsigned char **data, long *length);
int SSLCERT_NAME_ENTRY_get_data_info(X509_NAME_ENTRY *ne, int *type, unsigned char **data, long *length);
int SSLCERT_get_notAfter(X509 *x, int *type, unsigned char **data, long *length);
int SSLCERT_get_notBefore(X509 *x, int *type, unsigned char **data, long *length);

#endif
