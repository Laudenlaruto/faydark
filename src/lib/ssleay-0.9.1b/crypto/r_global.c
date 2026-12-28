/* crypto/r_global.c */
/* Faydark: RSA's own, written from retail's code and data; not in SSLeay. All variables that the library
 * shares are in one struct (r_global.h); the tables of DES are those of SSLeay's spr.h */
#include <stdio.h>
#include "cryptlib.h"
#include "evp.h"
#include "bn_me.h"
#include "r_global.h"

EVP_MD *EVP_md5_digest();
EVP_MD *EVP_sha1_digest();
int crypto_sslc_encrypt_init();
int crypto_sslc_encrypt();
int crypto_sslc_decrypt_init();
int crypto_sslc_decrypt();
int crypto_sslc_digest_init();
int crypto_sslc_digest_update();
int crypto_sslc_digest_final();
int crypto_sslc_dh_key_exch_init();
int crypto_sslc_dh_key_exch_phase_1();
int crypto_sslc_dh_key_exch_phase_2();
int crypto_sslc_ecdh_key_exch_init();
int crypto_sslc_ecdh_key_exch_phase_1();
int crypto_sslc_ecdh_key_exch_phase_2();
int crypto_sslc_null_cipher_encrypt_init();
int crypto_sslc_null_cipher_encrypt();
int crypto_sslc_null_cipher_decrypt_init();
int crypto_sslc_null_cipher_decrypt();
int crypto_sslc_null_key_exch_init();
int crypto_sslc_null_key_exch_phase_1();
int crypto_sslc_null_key_exch_phase_2();
int crypto_sslc_random_seed();
int crypto_sslc_random_gen_rand();
int crypto_sslc_rsa_public_encrypt_init();
int crypto_sslc_rsa_public_encrypt();
int crypto_sslc_rsa_public_decrypt_init();
int crypto_sslc_rsa_public_decrypt();
int crypto_sslc_rsa_private_encrypt_init();
int crypto_sslc_rsa_private_encrypt();
int crypto_sslc_rsa_private_decrypt_init();
int crypto_sslc_rsa_private_decrypt();
int crypto_sslc_des_ctx_init();
int crypto_sslc_cipher_ctx_final();
int crypto_sslc_cipher_get_info();
int crypto_sslc_cipher_set_info();
int crypto_sslc_3des_ctx_init();
int crypto_sslc_digest_ctx_init();
int crypto_sslc_digest_ctx_final();
int crypto_sslc_digest_get_info();
int crypto_sslc_digest_set_info();
int crypto_sslc_dh_ctx_init();
int crypto_sslc_dh_ctx_final();
int crypto_sslc_dh_get_info();
int crypto_sslc_dh_set_info();
int crypto_sslc_ecdh_ctx_init();
int crypto_sslc_ecdh_ctx_final();
int crypto_sslc_ecdh_get_info();
int crypto_sslc_ecdh_set_info();
int crypto_sslc_rsa_ctx_init();
int crypto_sslc_rsa_ctx_final();
int crypto_sslc_rsa_get_info();
int crypto_sslc_rsa_set_info();
int crypto_sslc_null_cipher_ctx_init();
int crypto_sslc_null_cipher_ctx_final();
int crypto_sslc_null_cipher_get_info();
int crypto_sslc_null_cipher_set_info();
int crypto_sslc_null_key_exch_ctx_init();
int crypto_sslc_null_key_exch_ctx_final();
int crypto_sslc_null_key_exch_get_info();
int crypto_sslc_null_key_exch_set_info();
int crypto_sslc_random_ctx_init();
int crypto_sslc_random_ctx_final();
int crypto_sslc_random_get_info();
int crypto_sslc_random_set_info();

static int (*cipher_funcs[])()={
	crypto_sslc_encrypt_init,
	crypto_sslc_encrypt,
	crypto_sslc_decrypt_init,
	crypto_sslc_decrypt,
	};

static int (*digest_funcs[])()={
	crypto_sslc_digest_init,
	crypto_sslc_digest_update,
	crypto_sslc_digest_final,
	NULL,
	};

static int (*dh_funcs[])()={
	crypto_sslc_dh_key_exch_init,
	crypto_sslc_dh_key_exch_phase_1,
	crypto_sslc_dh_key_exch_phase_2,
	NULL,
	};

static int (*ecdh_funcs[])()={
	crypto_sslc_ecdh_key_exch_init,
	crypto_sslc_ecdh_key_exch_phase_1,
	crypto_sslc_ecdh_key_exch_phase_2,
	NULL,
	};

static int (*null_cipher_funcs[])()={
	crypto_sslc_null_cipher_encrypt_init,
	crypto_sslc_null_cipher_encrypt,
	crypto_sslc_null_cipher_decrypt_init,
	crypto_sslc_null_cipher_decrypt,
	};

static int (*null_key_exch_funcs[])()={
	crypto_sslc_null_key_exch_init,
	crypto_sslc_null_key_exch_phase_1,
	crypto_sslc_null_key_exch_phase_2,
	NULL,
	};

static int (*random_funcs[])()={
	crypto_sslc_random_seed,
	crypto_sslc_random_gen_rand,
	};

static int (*rsa_public_funcs[])()={
	crypto_sslc_rsa_public_encrypt_init,
	crypto_sslc_rsa_public_encrypt,
	crypto_sslc_rsa_public_decrypt_init,
	crypto_sslc_rsa_public_decrypt,
	};

static int (*rsa_private_funcs[])()={
	crypto_sslc_rsa_private_encrypt_init,
	crypto_sslc_rsa_private_encrypt,
	crypto_sslc_rsa_private_decrypt_init,
	crypto_sslc_rsa_private_decrypt,
	};

static R_COMMON_GLOBAL common_global={
	NULL,NULL,NULL,
	BN_ME_METH_word,
	0,0,
	"0123456789ABCDEF",
	0,
	NULL,NULL,NULL,NULL,NULL,NULL,NULL,
	{
		{"DES_CBC",12,
		crypto_sslc_des_ctx_init,crypto_sslc_cipher_ctx_final,
		crypto_sslc_cipher_get_info,crypto_sslc_cipher_set_info,
		cipher_funcs,0,EVP_des_cbc},
		{"3DES_CBC_EDE",13,
		crypto_sslc_3des_ctx_init,crypto_sslc_cipher_ctx_final,
		crypto_sslc_cipher_get_info,crypto_sslc_cipher_set_info,
		cipher_funcs,0,EVP_des_ede3_cbc},
		{"MD5",22,
		crypto_sslc_digest_ctx_init,crypto_sslc_digest_ctx_final,
		crypto_sslc_digest_get_info,crypto_sslc_digest_set_info,
		digest_funcs,0,EVP_md5_digest},
		{"SHA1",21,
		crypto_sslc_digest_ctx_init,crypto_sslc_digest_ctx_final,
		crypto_sslc_digest_get_info,crypto_sslc_digest_set_info,
		digest_funcs,0,EVP_sha1_digest},
		{"DH",1,
		crypto_sslc_dh_ctx_init,crypto_sslc_dh_ctx_final,
		crypto_sslc_dh_get_info,crypto_sslc_dh_set_info,
		dh_funcs,2,NULL},
		{"ECDH",2,
		crypto_sslc_ecdh_ctx_init,crypto_sslc_ecdh_ctx_final,
		crypto_sslc_ecdh_get_info,crypto_sslc_ecdh_set_info,
		ecdh_funcs,2,NULL},
		{"RSA (PUBLIC)",3,
		crypto_sslc_rsa_ctx_init,crypto_sslc_rsa_ctx_final,
		crypto_sslc_rsa_get_info,crypto_sslc_rsa_set_info,
		rsa_public_funcs,1,NULL},
		{"RSA (PRIVATE)",4,
		crypto_sslc_rsa_ctx_init,crypto_sslc_rsa_ctx_final,
		crypto_sslc_rsa_get_info,crypto_sslc_rsa_set_info,
		rsa_private_funcs,1,NULL},
		{"NULL Cipher",10,
		crypto_sslc_null_cipher_ctx_init,crypto_sslc_null_cipher_ctx_final,
		crypto_sslc_null_cipher_get_info,crypto_sslc_null_cipher_set_info,
		null_cipher_funcs,0,NULL},
		{"NULL Key Exchange",0,
		crypto_sslc_null_key_exch_ctx_init,crypto_sslc_null_key_exch_ctx_final,
		crypto_sslc_null_key_exch_get_info,crypto_sslc_null_key_exch_set_info,
		null_key_exch_funcs,0,NULL},
		{"RANDOM MD",31,
		crypto_sslc_random_ctx_init,crypto_sslc_random_ctx_final,
		crypto_sslc_random_get_info,crypto_sslc_random_set_info,
		random_funcs,0,NULL},
	},
	{
		{0,31,59,90,120,151,181,212,243,273,304,334,365},
		{0,31,60,91,121,152,182,213,244,274,305,335,366},
	},
	{0,0,0},
	0,
	{
{
/* nibble 0 */
0x02080800L, 0x00080000L, 0x02000002L, 0x02080802L,
0x02000000L, 0x00080802L, 0x00080002L, 0x02000002L,
0x00080802L, 0x02080800L, 0x02080000L, 0x00000802L,
0x02000802L, 0x02000000L, 0x00000000L, 0x00080002L,
0x00080000L, 0x00000002L, 0x02000800L, 0x00080800L,
0x02080802L, 0x02080000L, 0x00000802L, 0x02000800L,
0x00000002L, 0x00000800L, 0x00080800L, 0x02080002L,
0x00000800L, 0x02000802L, 0x02080002L, 0x00000000L,
0x00000000L, 0x02080802L, 0x02000800L, 0x00080002L,
0x02080800L, 0x00080000L, 0x00000802L, 0x02000800L,
0x02080002L, 0x00000800L, 0x00080800L, 0x02000002L,
0x00080802L, 0x00000002L, 0x02000002L, 0x02080000L,
0x02080802L, 0x00080800L, 0x02080000L, 0x02000802L,
0x02000000L, 0x00000802L, 0x00080002L, 0x00000000L,
0x00080000L, 0x02000000L, 0x02000802L, 0x02080800L,
0x00000002L, 0x02080002L, 0x00000800L, 0x00080802L,
},{
/* nibble 1 */
0x40108010L, 0x00000000L, 0x00108000L, 0x40100000L,
0x40000010L, 0x00008010L, 0x40008000L, 0x00108000L,
0x00008000L, 0x40100010L, 0x00000010L, 0x40008000L,
0x00100010L, 0x40108000L, 0x40100000L, 0x00000010L,
0x00100000L, 0x40008010L, 0x40100010L, 0x00008000L,
0x00108010L, 0x40000000L, 0x00000000L, 0x00100010L,
0x40008010L, 0x00108010L, 0x40108000L, 0x40000010L,
0x40000000L, 0x00100000L, 0x00008010L, 0x40108010L,
0x00100010L, 0x40108000L, 0x40008000L, 0x00108010L,
0x40108010L, 0x00100010L, 0x40000010L, 0x00000000L,
0x40000000L, 0x00008010L, 0x00100000L, 0x40100010L,
0x00008000L, 0x40000000L, 0x00108010L, 0x40008010L,
0x40108000L, 0x00008000L, 0x00000000L, 0x40000010L,
0x00000010L, 0x40108010L, 0x00108000L, 0x40100000L,
0x40100010L, 0x00100000L, 0x00008010L, 0x40008000L,
0x40008010L, 0x00000010L, 0x40100000L, 0x00108000L,
},{
/* nibble 2 */
0x04000001L, 0x04040100L, 0x00000100L, 0x04000101L,
0x00040001L, 0x04000000L, 0x04000101L, 0x00040100L,
0x04000100L, 0x00040000L, 0x04040000L, 0x00000001L,
0x04040101L, 0x00000101L, 0x00000001L, 0x04040001L,
0x00000000L, 0x00040001L, 0x04040100L, 0x00000100L,
0x00000101L, 0x04040101L, 0x00040000L, 0x04000001L,
0x04040001L, 0x04000100L, 0x00040101L, 0x04040000L,
0x00040100L, 0x00000000L, 0x04000000L, 0x00040101L,
0x04040100L, 0x00000100L, 0x00000001L, 0x00040000L,
0x00000101L, 0x00040001L, 0x04040000L, 0x04000101L,
0x00000000L, 0x04040100L, 0x00040100L, 0x04040001L,
0x00040001L, 0x04000000L, 0x04040101L, 0x00000001L,
0x00040101L, 0x04000001L, 0x04000000L, 0x04040101L,
0x00040000L, 0x04000100L, 0x04000101L, 0x00040100L,
0x04000100L, 0x00000000L, 0x04040001L, 0x00000101L,
0x04000001L, 0x00040101L, 0x00000100L, 0x04040000L,
},{
/* nibble 3 */
0x00401008L, 0x10001000L, 0x00000008L, 0x10401008L,
0x00000000L, 0x10400000L, 0x10001008L, 0x00400008L,
0x10401000L, 0x10000008L, 0x10000000L, 0x00001008L,
0x10000008L, 0x00401008L, 0x00400000L, 0x10000000L,
0x10400008L, 0x00401000L, 0x00001000L, 0x00000008L,
0x00401000L, 0x10001008L, 0x10400000L, 0x00001000L,
0x00001008L, 0x00000000L, 0x00400008L, 0x10401000L,
0x10001000L, 0x10400008L, 0x10401008L, 0x00400000L,
0x10400008L, 0x00001008L, 0x00400000L, 0x10000008L,
0x00401000L, 0x10001000L, 0x00000008L, 0x10400000L,
0x10001008L, 0x00000000L, 0x00001000L, 0x00400008L,
0x00000000L, 0x10400008L, 0x10401000L, 0x00001000L,
0x10000000L, 0x10401008L, 0x00401008L, 0x00400000L,
0x10401008L, 0x00000008L, 0x10001000L, 0x00401008L,
0x00400008L, 0x00401000L, 0x10400000L, 0x10001008L,
0x00001008L, 0x10000000L, 0x10000008L, 0x10401000L,
},{
/* nibble 4 */
0x08000000L, 0x00010000L, 0x00000400L, 0x08010420L,
0x08010020L, 0x08000400L, 0x00010420L, 0x08010000L,
0x00010000L, 0x00000020L, 0x08000020L, 0x00010400L,
0x08000420L, 0x08010020L, 0x08010400L, 0x00000000L,
0x00010400L, 0x08000000L, 0x00010020L, 0x00000420L,
0x08000400L, 0x00010420L, 0x00000000L, 0x08000020L,
0x00000020L, 0x08000420L, 0x08010420L, 0x00010020L,
0x08010000L, 0x00000400L, 0x00000420L, 0x08010400L,
0x08010400L, 0x08000420L, 0x00010020L, 0x08010000L,
0x00010000L, 0x00000020L, 0x08000020L, 0x08000400L,
0x08000000L, 0x00010400L, 0x08010420L, 0x00000000L,
0x00010420L, 0x08000000L, 0x00000400L, 0x00010020L,
0x08000420L, 0x00000400L, 0x00000000L, 0x08010420L,
0x08010020L, 0x08010400L, 0x00000420L, 0x00010000L,
0x00010400L, 0x08010020L, 0x08000400L, 0x00000420L,
0x00000020L, 0x00010420L, 0x08010000L, 0x08000020L,
},{
/* nibble 5 */
0x80000040L, 0x00200040L, 0x00000000L, 0x80202000L,
0x00200040L, 0x00002000L, 0x80002040L, 0x00200000L,
0x00002040L, 0x80202040L, 0x00202000L, 0x80000000L,
0x80002000L, 0x80000040L, 0x80200000L, 0x00202040L,
0x00200000L, 0x80002040L, 0x80200040L, 0x00000000L,
0x00002000L, 0x00000040L, 0x80202000L, 0x80200040L,
0x80202040L, 0x80200000L, 0x80000000L, 0x00002040L,
0x00000040L, 0x00202000L, 0x00202040L, 0x80002000L,
0x00002040L, 0x80000000L, 0x80002000L, 0x00202040L,
0x80202000L, 0x00200040L, 0x00000000L, 0x80002000L,
0x80000000L, 0x00002000L, 0x80200040L, 0x00200000L,
0x00200040L, 0x80202040L, 0x00202000L, 0x00000040L,
0x80202040L, 0x00202000L, 0x00200000L, 0x80002040L,
0x80000040L, 0x80200000L, 0x00202040L, 0x00000000L,
0x00002000L, 0x80000040L, 0x80002040L, 0x80202000L,
0x80200000L, 0x00002040L, 0x00000040L, 0x80200040L,
},{
/* nibble 6 */
0x00004000L, 0x00000200L, 0x01000200L, 0x01000004L,
0x01004204L, 0x00004004L, 0x00004200L, 0x00000000L,
0x01000000L, 0x01000204L, 0x00000204L, 0x01004000L,
0x00000004L, 0x01004200L, 0x01004000L, 0x00000204L,
0x01000204L, 0x00004000L, 0x00004004L, 0x01004204L,
0x00000000L, 0x01000200L, 0x01000004L, 0x00004200L,
0x01004004L, 0x00004204L, 0x01004200L, 0x00000004L,
0x00004204L, 0x01004004L, 0x00000200L, 0x01000000L,
0x00004204L, 0x01004000L, 0x01004004L, 0x00000204L,
0x00004000L, 0x00000200L, 0x01000000L, 0x01004004L,
0x01000204L, 0x00004204L, 0x00004200L, 0x00000000L,
0x00000200L, 0x01000004L, 0x00000004L, 0x01000200L,
0x00000000L, 0x01000204L, 0x01000200L, 0x00004200L,
0x00000204L, 0x00004000L, 0x01004204L, 0x01000000L,
0x01004200L, 0x00000004L, 0x00004004L, 0x01004204L,
0x01000004L, 0x01004200L, 0x01004000L, 0x00004004L,
},{
/* nibble 7 */
0x20800080L, 0x20820000L, 0x00020080L, 0x00000000L,
0x20020000L, 0x00800080L, 0x20800000L, 0x20820080L,
0x00000080L, 0x20000000L, 0x00820000L, 0x00020080L,
0x00820080L, 0x20020080L, 0x20000080L, 0x20800000L,
0x00020000L, 0x00820080L, 0x00800080L, 0x20020000L,
0x20820080L, 0x20000080L, 0x00000000L, 0x00820000L,
0x20000000L, 0x00800000L, 0x20020080L, 0x20800080L,
0x00800000L, 0x00020000L, 0x20820000L, 0x00000080L,
0x00800000L, 0x00020000L, 0x20000080L, 0x20820080L,
0x00020080L, 0x20000000L, 0x00000000L, 0x00820000L,
0x20800080L, 0x20020080L, 0x20020000L, 0x00800080L,
0x20820000L, 0x00000080L, 0x00800080L, 0x20020000L,
0x20820080L, 0x00800000L, 0x20800000L, 0x20000080L,
0x00820000L, 0x00020080L, 0x20020080L, 0x20800000L,
0x00000080L, 0x20820000L, 0x00820080L, 0x00000000L,
0x20000000L, 0x20800080L, 0x00020000L, 0x00820080L,
}
	}
	};

R_COMMON_GLOBAL *get_common_global()
	{
	return(&common_global);
	}
