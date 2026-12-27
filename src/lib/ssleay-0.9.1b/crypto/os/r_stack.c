/* Faydark: RSA's, written from retail's code. SSLeay has none of it. */
#include <stdio.h>
#include "cryptlib.h"
#include "bio.h"
#include "r_os.h"

static unsigned int stack_low=0;
static unsigned int stack_datum=0;
static int stack_line=0;
static int stack_hit=0;
static char *stack_file=NULL;

int R_DIAG_set_stack_datum(unsigned int p)
	{
	stack_datum=p;
	stack_low=p;
	return(0);
	}

unsigned int R_DIAG_get_stack_datum()
	{
	return(stack_datum);
	}

int R_DIAG_check_stack(unsigned int p, char *file, int line, int hit)
	{
	if (p < stack_low)
		{
		stack_low=p;
		stack_file=file;
		stack_line=line;
		stack_hit=hit;
		}
	return(0);
	}

int R_DIAG_get_stack_low_water_mark(int *used, char **file, int *line, int *hit)
	{
	if (stack_datum == 0)
		return(R_ERROR_NOT_AVAILABLE);
	if (used != NULL)
		*used=stack_datum-stack_low;
	if (file != NULL)
		*file=stack_file;
	if (line != NULL)
		*line=stack_line;
	if (hit != NULL)
		*hit=stack_hit;
	return(0);
	}

int R_DIAG_print_stack_depth(BIO *bp)
	{
	int used,line,hit,ret;
	char *file;

	if ((ret=R_DIAG_get_stack_low_water_mark(&used,&file,&line,&hit)) != 0)
		return(ret);
	BIO_printf(bp,"Peek stack usage = %d bytes [%s:%d, Hit#%d]\n",
		used,file,line,hit);
	return(0);
	}
