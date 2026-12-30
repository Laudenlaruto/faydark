#line 1 "./os/lock/../../os/lock/r_lock.c"
/* Faydark: SSLeay's crypto/cryptlib.c as RSA's code has it: the functions are named R_, setting a callback returns 1,
 * the locks are one R_lock_ctrl() that says whether it worked, and the list of the application's locks is locked. */
#include <stdio.h>
#include <string.h>
#include "cryptlib.h"
#include "crypto.h"

static int (*lock_callback)()=NULL;
static int (*locked_add_callback)()=NULL;
static unsigned long (*id_callback)()=NULL;

/* real #defines in crypto.h, keep these upto date */
static char* lock_names[CRYPTO_NUM_LOCKS] =
	{
	"<<ERROR>>",
	"err",
	"err_hash",
	"x509",
	"x509_info",
	"x509_pkey",
	"x509_crl",
	"x509_req",
	"dsa",
	"rsa",
	"evp_pkey",
	"x509_store",
	"ssl_ctx",
	"ssl_cert",
	"ssl_session",
	"ssl",
	"rand",
	"debug_malloc",
	"BIO",
	"bio_gethostbyname",
	"<<RESERVED>>",
	"debug_malloc_mode",
	"RSA_method",
	"DH_method",
	"app_lock",
	"R_CACHE_LOCK",
	"GET_MODULE",
	};

static STACK *app_locks=NULL;

static char *lock_get_name(type)
int type;
	{
	char *ret;

	if (type < 0)
		ret="";
	else if (type < CRYPTO_NUM_LOCKS)
		ret=lock_names[type];
	else if ((app_locks == NULL) || (type-CRYPTO_NUM_LOCKS >= sk_num(app_locks)))
		ret="";
	else
		ret=sk_value(app_locks,type-CRYPTO_NUM_LOCKS);
	return(ret);
	}

int R_lockid_new(name)
char *name;
	{
	char *str;
	int i,num;

	num=R_lock_num();
#line 116
	CRYPTO_w_lock(CRYPTO_LOCK_APP_LOCK);
	if (name != NULL)
		{
		for (i=0; i<num; i++)
			{
			str=lock_get_name(i);
			if ((str != NULL) && (strcmp(str,name) == 0))
				goto end;
			}
		}
	if (((app_locks == NULL) && ((app_locks=sk_new_null()) == NULL)) ||
		((str=BUF_strdup(name)) == NULL))
		i=0;
	else
		{
		i=sk_push(app_locks,str);
		if (!i)
			Free(str);
		else
			i+=CRYPTO_NUM_LOCKS-1;
		}
end:
#line 165
	CRYPTO_w_unlock(CRYPTO_LOCK_APP_LOCK);
	return(i);
	}

void R_lockids_free()
	{
#line 174
	CRYPTO_w_lock(CRYPTO_LOCK_APP_LOCK);
	if (app_locks != NULL)
		{
		while (sk_num(app_locks) != 0)
			Free(sk_pop(app_locks));
		sk_free(app_locks);
		app_locks=NULL;
		}
#line 188
	CRYPTO_w_unlock(CRYPTO_LOCK_APP_LOCK);
	}

int R_lock_num()
	{
	int ret;

#line 196
	CRYPTO_w_lock(CRYPTO_LOCK_APP_LOCK);
	ret=CRYPTO_NUM_LOCKS;
	if (app_locks != NULL)
		ret+=sk_num(app_locks);
#line 202
	CRYPTO_w_unlock(CRYPTO_LOCK_APP_LOCK);
	return(ret);
	}

char *R_lock_get_name(type)
int type;
	{
	char *ret;

	if (type < 0)
		ret="ERROR";
	else if (type < CRYPTO_NUM_LOCKS)
		ret=lock_names[type];
	else
		{
#line 218
		CRYPTO_w_lock(CRYPTO_LOCK_APP_LOCK);
		if ((app_locks == NULL) || (type-CRYPTO_NUM_LOCKS >= sk_num(app_locks)))
			ret="ERROR";
		else
			ret=sk_value(app_locks,type-CRYPTO_NUM_LOCKS);
#line 224
		CRYPTO_w_unlock(CRYPTO_LOCK_APP_LOCK);
		}
	return(ret);
	}

int (*R_lock_get_cb())()
	{
	return(lock_callback);
	}

int (*R_locked_add_get_cb())()
	{
	return(locked_add_callback);
	}

int R_lock_set_cb(func)
int (*func)();
	{
	lock_callback=func;
	return(1);
	}

int R_locked_add_set_cb(func)
int (*func)();
	{
	locked_add_callback=func;
	return(1);
	}

int R_lock_ctrl(mode,type,file,line)
int mode;
int type;
char *file;
int line;
	{
	int ret=1;

	if (lock_callback != NULL)
		ret=lock_callback(mode,type,file,line);
	return(ret);
	}

int R_locked_add(pointer,amount,type,file,line)
int *pointer;
int amount;
int type;
char *file;
int line;
	{
	int ret;

	if (locked_add_callback != NULL)
		{
		ret=locked_add_callback(pointer,amount,type,file,line);
		}
	else
		{
		if (!R_lock_ctrl(CRYPTO_LOCK|CRYPTO_WRITE,type,file,line))
			ret= -1;
		else
			{
			ret= *pointer+amount;
			*pointer=ret;
			if (!R_lock_ctrl(CRYPTO_UNLOCK|CRYPTO_WRITE,type,file,line))
				ret= -1;
			}
		}
	return(ret);
	}

unsigned long (*R_thread_get_id_cb())()
	{
	return(id_callback);
	}

int R_thread_id_set_cb(func)
unsigned long (*func)();
	{
	id_callback=func;
	return(1);
	}

unsigned long R_thread_id()
	{
	unsigned long ret=0;

	if (id_callback == NULL)
		ret=(unsigned long)getpid();
	else
		ret=id_callback();
	return(ret);
	}
