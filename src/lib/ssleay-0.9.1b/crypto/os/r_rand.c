/* Faydark: RSA's, written from retail's code. SSLeay has none of it (its crypto/rand/ is another interface). */
#include <stdio.h>
#include "cryptlib.h"
#include "r_os.h"

static R_RAND default_rand;
static int default_rand_init=1;

int R_rand_set_default(R_RAND *r)
	{
	R_RAND *def;

	def=R_rand_get_default();
	R_rand_free(def);
	*def= *r;
	return(0);
	}

int R_rand_seed(R_RAND *r, unsigned char *buf, int num)
	{
	if ((r == NULL) || (r->seed == NULL))
		return(-1);
	return(r->seed(r,buf,num));
	}

int R_rand_bytes(R_RAND *r, unsigned char *buf, int num)
	{
	if ((r == NULL) || (r->bytes == NULL))
		return(-1);
	return(r->bytes(r,buf,num));
	}

R_RAND *R_rand_new(R_RAND *meth)
	{
	R_RAND *ret;

	if (meth == NULL)
		return(R_rand_new(R_rand_get_default()));
	ret=(R_RAND *)Malloc(sizeof(R_RAND));
	if (ret == NULL) return(NULL);
	memset(ret,0,sizeof(R_RAND));
	ret->flags|=R_RAND_FLAG_MALLOCED;
	*ret= *meth;
	ret->data=NULL;
	ret->flags|=R_RAND_FLAG_MALLOCED;
	if (meth->ctrl != NULL)
		{
		if (meth->ctrl(meth,R_RAND_CTRL_NEW,ret))
			{
			Free(ret);
			ret=NULL;
			}
		}
	return(ret);
	}

void R_rand_free(R_RAND *r)
	{
	if (r == NULL) return;
	if (r->ctrl != NULL)
		r->ctrl(r,R_RAND_CTRL_FREE,r);
	if (r->flags & R_RAND_FLAG_MALLOCED)
		Free(r);
	}

int R_rand_lib_cleanup()
	{
	R_rand_free(R_rand_get_default());
	return(0);
	}

int R_rand_add_entropy(R_RAND *r, int num)
	{
	if ((r == NULL) || (r->ctrl == NULL))
		return(0);
	return(r->ctrl(r,R_RAND_CTRL_ADD,&num));
	}

int R_rand_entropy_count(R_RAND *r, long *num)
	{
	int ret=0;
	long n;

	if ((r == NULL) || (r->ctrl == NULL))
		n=0;
	else
		ret=r->ctrl(r,R_RAND_CTRL_COUNT,&n);
	if (num != NULL)
		*num=n;
	return(ret);
	}

R_RAND *R_rand_get_default()
	{
	if (default_rand_init)
		{
		default_rand= *R_rand_meth_sha1(NULL);
		default_rand_init=0;
		}
	return(&default_rand);
	}
