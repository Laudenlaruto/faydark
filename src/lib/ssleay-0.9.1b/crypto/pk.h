/* Faydark: RSA's public key methods, written from retail's code */
#ifndef HEADER_PK_H
#define HEADER_PK_H

#include "r_eitem.h"

typedef struct pk_method_st
	{
	int (*init)();
	void (*cleanup)();
	int (*start)();
	int (*crypt)();
	int (*final)();
	int (*unknown14)();
	int (*get)();
	int (**padding)();	/* RSA: add and check, type 1 and type 2 */
	} PK_METHOD;

typedef struct pk_ctx_st
	{
	PK_METHOD *meth;
	R_EITEMS *items;
	char *data;
	int flags;
	} PK_CTX;

#define PK_FLAG_PUBLIC		0x01	/* what a RSA key can do */
#define PK_FLAG_MALLOCED	0x01
#define PK_FLAG_PRIVATE		0x04

#define PK_OP_PRIV_ENC		1
#define PK_OP_PRIV_DEC		2
#define PK_OP_PUB_ENC		3
#define PK_OP_PUB_DEC		4
#define PK_OP_PHASE1		5
#define PK_OP_PHASE2		6
#define PK_OP_GET_PUBKEY	8
#define PK_OP_VERIFY		9
#define PK_OP_SIGN		10
#define PK_GET_EITEM		257
#define PK_GET_NAME		258	/* of the method for modular exponentiation */
#define PK_GET_SIZE		259

#define R_ITEM_RSA_N		16
#define R_ITEM_RSA_E		17

PK_CTX *PK_CTX_new(void);
void PK_CTX_free(PK_CTX *ctx);
int PK_CTX_set(PK_CTX *ctx, PK_METHOD *meth, R_EITEMS *items, int a, int b);
int PK_priv_enc(PK_CTX *ctx, unsigned char *out, int *outl, unsigned int max, unsigned char *in, int inl, int arg);
int PK_pub_dec(PK_CTX *ctx, unsigned char *out, int *outl, unsigned int max, unsigned char *in, int inl, int arg);
int PK_sign(PK_CTX *ctx, unsigned char *out, int *outl, unsigned int max, unsigned char *in, int inl, int arg);
int PK_pub_enc(PK_CTX *ctx, unsigned char *out, int *outl, unsigned int max, unsigned char *in, int inl, int arg);
int PK_priv_dec(PK_CTX *ctx, unsigned char *out, int *outl, unsigned int max, unsigned char *in, int inl, int arg);
int PK_phase1(PK_CTX *ctx, int arg);
int PK_phase2(PK_CTX *ctx, unsigned char *out, int *outl, unsigned int max, unsigned char *in, int inl, int arg);
int PK_get_pubkey(PK_CTX *ctx, unsigned char *out, int *outl, int max, int arg);
int PK_get_eitem(PK_CTX *ctx, R_EITEM *item, int id, int flags);
int PK_get_info(PK_CTX *ctx, int what, int arg, void *out);
PK_METHOD *PK_METH_dh(void);
PK_METHOD *PK_METH_rsa_pkcs1(void);
PK_METHOD *PK_METH_rsa_pkcs1_SSLv23(void);
int PK_encode_pkcs1_digest(unsigned char *out, int *outl, int max, char *oid, unsigned char *md, int mdlen);
int PK_encode_rsa_public_key();
int PK_decode_rsa_public_key();
int PK_decode_rsa_private_key();
unsigned long *OP_rsa_pkcs1_private_key_decode(void);
unsigned long *OP_rsa_pkcs1_public_key_decode(void);
unsigned long *OP_rsa_pkcs1_public_key_encode(void);
int OP_encode();
int OP_decode();

#endif
