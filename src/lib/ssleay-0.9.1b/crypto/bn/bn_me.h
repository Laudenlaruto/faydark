/* Faydark: RSA's: the methods for modular exponentiation, chosen by the size of the number */
#ifndef HEADER_BN_ME_H
#define HEADER_BN_ME_H

#include "bn.h"

typedef struct bn_me_method_st
	{
	int words;		/* the numbers are widened to so many words */
	char *name;
	int (*useit)();
	int (*mod_exp)();
	int (*ctx_new)();
	int (*ctx_free)();
	int (*ctx_set)();
	int unknown1C;
	int unknown20;
	int unknown24;
	} BN_ME_METHOD;

typedef struct bn_me_ctx_st
	{
	BN_ME_METHOD *meth;
	int unknown4;
	int unknown8;
	int unknownC;
	BN_MONT_CTX *mont;
	unsigned char *exp;	/* made by BN_gen_exp_bits() */
	char *unknown18;
	int unknown1C;
	} BN_ME_CTX;

/* for BN_ME_CTX_set() */
#define BN_ME_MODULUS		1
#define BN_ME_EXPONENT		3

/* the numbers of bits a method is good for */
typedef struct bn_bnme_st
	{
	BN_ME_METHOD *(*meth)();
	int min;
	int max;
	int flags;
	} BN_BNME;

#define BN_BNME_EXACT		1
#define BN_BNME_BITS		2	/* min and max are bits, not words */
#define BN_BNME_MAX		32

BN_ME_CTX *BN_ME_CTX_new(BN_ME_METHOD *meth, BN_ME_CTX **ctx);
void	BN_ME_CTX_free(BN_ME_CTX *ctx);
int	BN_ME_CTX_set(BN_ME_CTX *ctx, BIGNUM *a, int type, int flags, BN_CTX *bn_ctx);
int	BN_ME_CTX_mod_exp(BN_ME_CTX *ctx, BIGNUM *r, BIGNUM *a, BIGNUM *p, BIGNUM *m, BN_CTX *bn_ctx);
BN_ME_METHOD *BN_ME_METH_word(void);
BN_BNME *BN_bnme_get_info(int i);
int	BN_bnme_delete(int i);
int	BN_bnme_insert(BN_ME_METHOD *(*meth)(), int min, int max, int flags, int pos);
void	BN_bnme_clear(void);
int	BN_bnme_set(BN_ME_METHOD *(*meth)(), int min, int max, int flags);
BN_ME_METHOD *(*BN_bnme_get(int bits, int flags))();
int	BN_library_init(BN_BNME *table);
int	BN_default_init(void);
BN_BNME *BN_get_default_exp_table(void);
int	BN_gen_exp_bits(BIGNUM *a, unsigned char **out, int mode, BN_CTX *ctx);
int	BN_gen_exp_string(unsigned char *out, BIGNUM *a, int window);
void bn_zexpand(BIGNUM *a, int words);
void	bn_from_montgomery_words(BN_ULONG *r, BN_ULONG *nd, BN_ULONG *mod, int n, BN_ULONG n0);
int	BN_MONT_CTX_set_word(BN_MONT_CTX *mont, BIGNUM *mod, BN_CTX *ctx);
BN_ULONG BN_mod_inverse_word(BN_ULONG n);

#endif
