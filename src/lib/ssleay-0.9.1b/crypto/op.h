/* Faydark: RSA's: a small machine that builds and reads ASN.1; its programs are tables of longs. Written from
 * retail's code; not in SSLeay */
#ifndef HEADER_OP_H
#define HEADER_OP_H

#include "ber.h"

#define OP_REGS		16

typedef struct op_ctx_st
	{
	int (**ops)();			/* 16 functions, by the high half of the first byte */
	int unknown4;
	BER_ITEMS_SK sk;
	int code_num;
	unsigned long *code;
	int pc;
	int marks_num;
	int labels_num;
	int unknown2C;
	int stack_num;
	int stack_max;
	unsigned long *stack;
	int *marks;			/* items to come back to */
	int *labels;			/* where in the code */
	int unknown44;
	long reg[OP_REGS];
	int (*callback)();
	char *arg;
	int current;			/* the item, -1 if there is none */
	int under;			/* the next item goes under the current one */
	BER_ITEM *item;			/* for the callback */
	int unknownDC;
	unsigned long flags;
	} OP_CTX;

#define OP_CTX_MALLOCED		0x01
#define OP_CTX_TRACE		0x02	/* the callback is called before every step */

#define OP_ERR_BAD_CODE		2
#define OP_ERR_NO_MEMORY	3
#define OP_ERR_EMPTY		4
#define OP_ERR_ZERO		5
#define OP_ERR_NO_END		9

/* an argument is a number or a register */
#define OP_IS_REG(a)	((a) & 0x80)
#define OP_REG(ctx,a)	(*((ctx)->reg+((a) & 0x0f)))
#define OP_VALUE(ctx,a)	(OP_IS_REG(a)?OP_REG(ctx,a):(a))

int OP_default_callback(OP_CTX *ctx, R_EITEMS *items, long *reg, long what, long type, long id);
void OP_CTX_init(OP_CTX *ctx);
void OP_CTX_init_read(OP_CTX *ctx);
int OP_CTX_set_function(OP_CTX *ctx, int (*cb)());
int OP_CTX_code(OP_CTX *ctx, unsigned long *code);
void OP_CTX_init_meth(OP_CTX *ctx, int (**ops)());
void OP_CTX_free(OP_CTX *ctx);
void OP_CTX_reset(OP_CTX *ctx);
int OP_CTX_encode(OP_CTX *ctx, unsigned char *out, long *outl, unsigned long max);
int OP_CTX_decode(OP_CTX *ctx, unsigned char *in, unsigned long len, long *used);
int OP_CTX_run(OP_CTX *ctx, char *arg);
int (**OP_all_funcs(void))();
int (**OP_read_funcs(void))();
int OP_decode(OP_CTX *ctx, unsigned long *code, char *arg, unsigned char *in, unsigned long len, long *used);
int OP_encode(OP_CTX *ctx, unsigned long *code, char *arg, unsigned char *out, long *outl, unsigned long max);

#endif
