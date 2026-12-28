/* crypto/asn1/op.c */
/* Faydark: RSA's own, written from retail's code; not in SSLeay */
#include <stdio.h>
#include "cryptlib.h"
#include "asn1.h"
#include "r_eitem.h"
#include "op.h"

/* arg is the R_EITEMS that the numbers come from or go to */
int OP_default_callback(OP_CTX *ctx, R_EITEMS *items, long *reg, long what, long type, long id)
	{
	R_EITEM *item;

	if (what < 0x20)
		{
		if (R_EITEMS_find_item(items,type,id,NULL,&item,0) != 0) return(1);
		BER_ITEM_set_all(ctx->item,0,what,item->data,item->len,0,0);
		}
	else if (what == 0x41)
		{
		if (R_EITEMS_find_item(items,type,id,NULL,&item,0) != 0) return(1);
		BER_ITEM_set_all(ctx->item,0,item->unknown8,item->data,item->len,0,0);
		}
	else if (what == 0x44)
		{
		if (R_EITEMS_find_item(items,type,id,NULL,&item,0) != 0) return(1);
		reg[0]=item->len;
		}
	else if (what == 0x42)
		{
		R_EITEMS_add(items,type,id,ctx->item->tag,ctx->item->data,ctx->item->len,16);
		}
	else if (what == 0x43)
		{
		R_EITEMS_add(items,type,id,V_ASN1_INTEGER,NULL,reg[0],16);
		}
	else if (what == 0x40)
		{
		R_EITEMS_find_item(items,type,id,NULL,&item,0);
		reg[0]=(item != NULL);
		return(0);
		}
	else
		return(2);
	return(0);
	}

void OP_CTX_init(OP_CTX *ctx)
	{
	OP_CTX_init_meth(ctx,OP_all_funcs());
	}

void OP_CTX_init_read(OP_CTX *ctx)
	{
	OP_CTX_init_meth(ctx,OP_read_funcs());
	}

int OP_CTX_set_function(OP_CTX *ctx, int (*cb)())
	{
	ctx->callback=cb;
	return(0);
	}

int OP_CTX_code(OP_CTX *ctx, unsigned long *code)
	{
	int *labels;
	int i=0,max,j,label,mark,marks_num=0,labels_num=0;
	unsigned long op;

	max=ctx->labels_num;
	if (max == 0)
		{
		max=4;
		labels=(int *)Malloc(4*sizeof(int));
		}
	else
		{
		labels=ctx->labels;
		ctx->labels=NULL;
		}
	memset(labels,0xff,max*sizeof(int));
	ctx->current= -1;
	ctx->code_num=0;
	ctx->code=code;

	for (;;)
		{
		op=code[i++];
		ctx->code_num++;
		if (op == 0) break;
		label= -1;
		mark= -1;
		switch (op & 0xff)
			{
		case 0x10:
		case 0x11:
		case 0x12:
		case 0x13:
			mark=(op>>16)&0xffff;
			break;
		case 0x20:
			label=(op>>16)&0xffff;
			break;
		case 0x92:
			i++;		/* a number follows */
			break;
			}
		if (label >= 0)
			{
			if (label+1 > max)
				{
				labels=(int *)R_realloc(labels,
					(label+5)*sizeof(int),max*sizeof(int));
				max=label+4;
				ctx->labels_num=max;
				for (j=labels_num; j<max; j++)
					labels[j]=0xffff;
				}
			labels[label]=i;
			if (label+1 > labels_num) labels_num=label+1;
			}
		if (mark > marks_num) marks_num=mark;
		}

	ctx->labels_num=labels_num;
	if (ctx->labels != NULL) Free(ctx->labels);
	ctx->labels=labels;
	marks_num++;
	ctx->marks_num=marks_num;
	if (marks_num > 0)
		{
		if (ctx->marks != NULL) Free(ctx->marks);
		ctx->marks=(int *)Malloc(marks_num*sizeof(int));
		memset(ctx->marks,0,marks_num*sizeof(int));
		}
	else
		ctx->marks=NULL;
	return(0);
	}

void OP_CTX_init_meth(OP_CTX *ctx, int (**ops)())
	{
	memset(ctx,0,sizeof(OP_CTX));
	BER_ITEMS_SK_init(&(ctx->sk),NULL,0,0);
	ctx->ops=ops;
	}

void OP_CTX_free(OP_CTX *ctx)
	{
	BER_ITEMS_SK_free(&(ctx->sk));
	if (ctx->marks != NULL) Free(ctx->marks);
	if (ctx->labels != NULL) Free(ctx->labels);
	if (ctx->stack != NULL) Free(ctx->stack);
	if (ctx->flags & OP_CTX_MALLOCED) Free(ctx);
	}

void OP_CTX_reset(OP_CTX *ctx)
	{
	BER_ITEMS_SK_free(&(ctx->sk));
	BER_ITEMS_SK_init(&(ctx->sk),NULL,0,0);
	ctx->stack_num=0;
	ctx->current= -1;
	memset(ctx->reg,0,sizeof(ctx->reg));
	}

int OP_CTX_encode(OP_CTX *ctx, unsigned char *out, long *outl, unsigned long max)
	{
	long len;

	len=BER_ITEMS_recalc_length(ctx->sk.items);
	if (outl != NULL) *outl=len;
	if (out == NULL) return(0);
	return(BER_ITEMS_encode(ctx->sk.items,out,outl,max));
	}

int OP_CTX_decode(OP_CTX *ctx, unsigned char *in, unsigned long len, long *used)
	{
	int n,ret;

	n=ctx->sk.num;
	ret=BER_parse(&(ctx->sk),in,len,used);
	if (ret == 0)
		{
		if (n != ctx->sk.num) ctx->current=n;
		}
	return(ret);
	}

int op_finish(),op_mark(),op_label(),op_asn1_encode(),op_call(),op_asn1_get();
int op_asn1_check(),op_if(),op_maths(),op_load(),op_push_pop(),op_undef();

int (**OP_all_funcs())()
	{
	static int (*funcs[16])()={
		op_finish,op_mark,op_label,op_asn1_encode,
		op_call,op_asn1_get,op_asn1_check,op_if,
		op_maths,op_load,op_push_pop,op_undef,
		op_undef,op_undef,op_undef,op_undef,
		};

	return(funcs);
	}

int (**OP_read_funcs())()
	{
	static int (*funcs[16])()={
		op_finish,op_mark,op_label,op_undef,
		op_call,op_asn1_get,op_asn1_check,op_if,
		op_maths,op_load,op_undef,op_undef,
		op_undef,op_undef,op_undef,op_undef,
		};

	return(funcs);
	}

int op_finish(OP_CTX *ctx, int sub, int a, int b, int c)
	{
	return(OP_VALUE(ctx,a));
	}

int op_mark(OP_CTX *ctx, int sub, int a, int b, int c)
	{
	long n=0,start=0;
	BER_ITEM *it=NULL;

	if (sub & 8)
		{
		n=OP_VALUE(ctx,b);
		start=n;
		if (ctx->current < 0) return(OP_ERR_BAD_CODE);
		it= &(ctx->sk.items[ctx->current]);
		}
	switch (sub)
		{
	case 0:
		ctx->marks[b|(c<<8)]=ctx->current;
		return(0);
	case 1:
		ctx->under=1;
		goto use;
	case 2:
		ctx->under=0;
		goto use;
	case 3:
		goto use;
	case 8:
		while ((n > 0) && (it->child != NULL))
			{
			n--;
			it=it->child;
			}
		break;
	case 9:
		while ((n > 0) && (it->parent != NULL))
			{
			n--;
			it=it->parent;
			}
		break;
	case 10:
		while ((n > 0) && (it->next != NULL))
			{
			n--;
			it=it->next;
			}
		break;
	default:
		return(3);
		}
	if (OP_IS_REG(a))
		OP_REG(ctx,a)=start-n;
	else if (n != 0)
		return(OP_ERR_BAD_CODE);
	ctx->current=it-ctx->sk.items;
	return(0);
use:
	if (a != 0) ctx->current=ctx->marks[a];
	return(0);
	}

static unsigned char asn1_true=0xff;
static unsigned char asn1_false=0;

int op_asn1_encode(OP_CTX *ctx, int sub, int a, int b, int c)
	{
	long x,y,z;
	int index,ret,edit;
	BER_ITEM *it,*cur;

	x=OP_VALUE(ctx,a);
	y=OP_VALUE(ctx,b);
	z=OP_VALUE(ctx,c);
	edit=sub & 8;
	if (!edit)
		{
		if ((ret=BER_ITEMS_SK_get(&(ctx->sk),&index)) != 0) return(ret);
		it= &(ctx->sk.items[index]);
		}
	else
		{
		if (ctx->current < 0) return(OP_ERR_BAD_CODE);
		it= &(ctx->sk.items[ctx->current]);
		}
	switch (sub)
		{
	case 0:
		ctx->item=it;
		if (ctx->callback == NULL) return(OP_ERR_EMPTY);
		ctx->callback(ctx,ctx->arg,ctx->reg,x,y,z);
		break;
	case 1:
		/* a number: a zero in front if it would look negative */
		ctx->item=it;
		if (ctx->callback == NULL) return(OP_ERR_EMPTY);
		ctx->callback(ctx,ctx->arg,ctx->reg,V_ASN1_INTEGER,x,y);
		if ((it->len != 0) && (it->data[0] & 0x80))
			BER_ITEM_set_prefix_byte(it,0);
		break;
	case 2:
		BER_ITEM_set_all(it,x,y,NULL,0,z,0);
		break;
	case 3:
		BER_ITEM_set_long(it,x,NULL);
		break;
	case 4:
		BER_ITEM_set_all(it,0,V_ASN1_BOOLEAN,(x)?&asn1_true:&asn1_false,
			1,0,0);
		return(0);
	case 8:
		it->tag=x;
		it->type=(y & 0xc0)|(z & 0x2f);
		goto end;
	case 9:
		BER_ITEM_set_prefix_byte(it,x);
		return(0);
	default:
		return(3);
		}
	if (edit) return(0);
	if (ctx->current >= 0)
		{
		cur= &(ctx->sk.items[ctx->current]);
		if (ctx->under)
			BER_ITEMS_under(cur,it);
		else
			BER_ITEMS_append(cur,it);
		}
	ctx->under=0;
	ctx->current=index;
end:
	return(0);
	}

int op_call(OP_CTX *ctx, int sub, int a, int b, int c)
	{
	long x,y,z;
	int ret,skip;
	BER_ITEM *it=NULL;

	if (ctx->callback == NULL) return(OP_ERR_BAD_CODE);
	x=OP_VALUE(ctx,a);
	y=OP_VALUE(ctx,b);
	z=OP_VALUE(ctx,c);
	if (ctx->current < 0)
		ctx->item=NULL;
	else
		ctx->item= &(ctx->sk.items[ctx->current]);
	skip=(sub == 1);
	if (skip)
		{
		/* without the first byte */
		it=ctx->item;
		if (it->len == 0) return(3);
		it->len--;
		it->data++;
		}
	ret=ctx->callback(ctx,ctx->arg,ctx->reg,x,y,z);
	if (skip)
		{
		it->len++;
		it->data--;
		}
	return(ret);
	}

int op_asn1_get(OP_CTX *ctx, int sub, int a, int b, int c)
	{
	BER_ITEM *it;
	BER_ELEM tmp,*e;
	int n;

	if (ctx->current < 0) return(OP_ERR_BAD_CODE);
	it= &(ctx->sk.items[ctx->current]);
	if (sub == 0)
		{
		if (OP_IS_REG(a)) OP_REG(ctx,a)=it->type & 0xc0;
		if (OP_IS_REG(b)) OP_REG(ctx,b)=it->tag;
		if (OP_IS_REG(c)) OP_REG(ctx,c)=it->type & 0x2f;
		return(0);
		}
	else if (sub == 1)
		{
		if (!OP_IS_REG(a)) return(OP_ERR_BAD_CODE);
		n=OP_VALUE(ctx,b);
		if (n != 0)
			{
			/* whatever the tag is */
			tmp= *((BER_ELEM *)it);
			it->tag=V_ASN1_INTEGER;
			e= &tmp;
			}
		else
			e=(BER_ELEM *)it;
		return(BER_ITEM_get_long((BER_ITEM *)e,&OP_REG(ctx,a)));
		}
	return(OP_ERR_BAD_CODE);
	}

int op_asn1_check(OP_CTX *ctx, int sub, int a, int b, int c)
	{
	long x,y,z;
	int ret;
	BER_ITEM *it;

	if (ctx->current < 0) return(OP_ERR_BAD_CODE);
	it= &(ctx->sk.items[ctx->current]);
	x=OP_VALUE(ctx,a);
	y=OP_VALUE(ctx,b);
	z=OP_VALUE(ctx,c);
	if (!(sub & 4))
		{
		ret=0;
		if ((((sub & 3)<<6)^(it->type & 0xc0)) != 0) ret|=1;
		if ((x^it->tag) != 0) ret|=2;
		if ((((it->type & ~0xc0) & z)^y) != 0) ret|=4;
		}
	else
		{
		ret=(x != (it->type & 0xc0));
		z=1<<it->tag;
		if ((z & y) != z) ret|=2;
		}
	if (sub & 8)
		{
		ctx->reg[0]=ret;
		return(0);
		}
	return((ret)?3:0);
	}

int op_if(OP_CTX *ctx, int sub, int a, int b, int c)
	{
	long x;
	int more,none,less,jump;

	b|=(c<<8);
	x=OP_VALUE(ctx,a);
	more=(x > 0);
	none=(x == 0);
	less=(x < 0);
	jump=0;
	switch (sub)
		{
	case 0:
		jump=none;
		break;
	case 1:
		jump= !none;
		break;
	case 2:
		jump=none;
		/* fall through */
	case 4:
		jump|=less;
		break;
	case 3:
		jump=none;
		/* fall through */
	case 5:
		jump|=more;
		break;
	case 6:
		/* a call: the register gets the place to come back to */
		jump=1;
		if (!OP_IS_REG(a)) return(OP_ERR_BAD_CODE);
		OP_REG(ctx,a)=ctx->pc;
		break;
	case 7:
		ctx->pc=x;
		jump=0;
		break;
	default:
		return(OP_ERR_BAD_CODE);
		}
	if (jump)
		{
		if (b >= ctx->labels_num) return(OP_ERR_BAD_CODE);
		ctx->pc=ctx->labels[b];
		}
	return(0);
	}

int op_maths(OP_CTX *ctx, int sub, int a, int b, int c)
	{
	long x,y,*r;

	if (!OP_IS_REG(a)) return(OP_ERR_BAD_CODE);
	r= &OP_REG(ctx,a);
	x=OP_VALUE(ctx,b);
	y=OP_VALUE(ctx,c);
	switch (sub)
		{
	case 0:
		*r=x+y;
		break;
	case 1:
		*r=x-y;
		break;
	case 2:
		*r=x*y;
		break;
	case 3:
		if (y == 0) return(OP_ERR_ZERO);
		*r=x/y;
		break;
	case 4:
		if (y == 0) return(OP_ERR_ZERO);
		*r=x%y;
		break;
	case 5:
		*r=x|y;
		break;
	case 6:
		*r=x&y;
		break;
	case 7:
		*r=x^y;
		break;
	default:
		return(OP_ERR_BAD_CODE);
		}
	return(0);
	}

int op_load(OP_CTX *ctx, int sub, int a, int b, int c)
	{
	long *r;

	if (!OP_IS_REG(a)) return(OP_ERR_BAD_CODE);
	r= &OP_REG(ctx,a);
	switch (sub)
		{
	case 0:
		*r=b|(c<<8);
		break;
	case 1:
		*r=(*r & 0xffff)|((long)(b|(c<<8))<<16);
		break;
	case 2:
		*r=ctx->code[ctx->pc++];
		break;
	default:
		return(OP_ERR_BAD_CODE);
		}
	return(0);
	}

static int push(OP_CTX *ctx, int *arg, int num)
	{
	int i;
	unsigned long *stack;

	if (ctx->stack_num+num >= ctx->stack_max)
		{
		stack=(unsigned long *)R_realloc(ctx->stack,
			ctx->stack_max*sizeof(long)+6,ctx->stack_max*sizeof(long));
		if (stack == NULL) return(OP_ERR_NO_MEMORY);
		ctx->stack=stack;
		ctx->stack_max+=6;
		}
	for (i=num-1; i>=0; i--)
		if (OP_IS_REG(arg[i]))
			ctx->stack[ctx->stack_num++]=OP_VALUE(ctx,arg[i]);
	return(0);
	}

static int pop(OP_CTX *ctx, int *arg, int num)
	{
	int i;

	if (ctx->stack_num == 0) return(OP_ERR_EMPTY);
	for (i=0; i<num; i++)
		if (OP_IS_REG(arg[i]))
			OP_REG(ctx,arg[i])=ctx->stack[--ctx->stack_num];
	return(0);
	}

int op_push_pop(OP_CTX *ctx, int sub, int a, int b, int c)
	{
	int arg[3];
	int ret;

	arg[0]=a;
	arg[1]=b;
	arg[2]=c;
	if (sub == 0)
		{
		if ((ret=push(ctx,arg,3)) != 0) return(ret);
		}
	else if (sub == 1)
		{
		if ((ret=pop(ctx,arg,3)) != 0) return(ret);
		}
	else
		return(OP_ERR_BAD_CODE);
	return(0);
	}

int op_undef(OP_CTX *ctx, int sub, int a, int b, int c)
	{
	return(OP_ERR_BAD_CODE);
	}

int OP_CTX_run(OP_CTX *ctx, char *arg)
	{
	int ret=0,trace;
	unsigned int f;
	unsigned long op,*code;

	ctx->pc=0;
	trace=ctx->flags & OP_CTX_TRACE;
	code=ctx->code;
	if (trace && (ctx->callback == NULL)) trace=0;
	ctx->arg=arg;
	for (;;)
		{
		if (ctx->pc > ctx->code_num) return(OP_ERR_NO_END);
		if (trace)
			{
			ret=ctx->callback(ctx,ctx->arg,ctx->reg,0xffffffff,0,0);
			if (ret != 0) break;
			}
		op=code[ctx->pc++];
		if (op == 0) return(ret);
		f=op & 0xff;
		ret=ctx->ops[f>>4](ctx,f & 0x0f,(int)((op>>8) & 0xff),
			(int)((op>>16) & 0xff),(int)((op>>24) & 0xff));
		if (ret != 0) break;
		if (f == 1) break;
		}
	return(ret);
	}

int OP_decode(OP_CTX *ctx, unsigned long *code, char *arg, unsigned char *in, unsigned long len, long *used)
	{
	OP_CTX tmp,*c;
	int ret;

	if (ctx == NULL)
		{
		OP_CTX_init_read(&tmp);
		OP_CTX_set_function(&tmp,OP_default_callback);
		c= &tmp;
		}
	else
		{
		OP_CTX_reset(ctx);
		c=ctx;
		}
	if (code != NULL)
		{
		if ((ret=OP_CTX_code(c,code)) != 0) goto end;
		}
	if ((ret=OP_CTX_decode(c,in,len,used)) != 0) goto end;
	ret=OP_CTX_run(c,arg);
end:
	if (ctx == NULL) OP_CTX_free(&tmp);
	return(ret);
	}

int OP_encode(OP_CTX *ctx, unsigned long *code, char *arg, unsigned char *out, long *outl, unsigned long max)
	{
	OP_CTX tmp,*c;
	int ret;

	if (ctx == NULL)
		{
		OP_CTX_init(&tmp);
		OP_CTX_set_function(&tmp,OP_default_callback);
		c= &tmp;
		}
	else
		{
		OP_CTX_reset(ctx);
		c=ctx;
		}
	if (code != NULL)
		{
		if ((ret=OP_CTX_code(c,code)) != 0) goto end;
		}
	if ((ret=OP_CTX_run(c,arg)) != 0) goto end;
	ret=OP_CTX_encode(c,out,outl,max);
end:
	if (ctx == NULL) OP_CTX_free(&tmp);
	return(ret);
	}
