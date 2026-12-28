/* crypto/bio/bss_file.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 *
 * This package is an SSL implementation written
 * by Eric Young (eay@cryptsoft.com).
 * The implementation was written so as to conform with Netscapes SSL.
 * 
 * This library is free for commercial and non-commercial use as long as
 * the following conditions are aheared to.  The following conditions
 * apply to all code found in this distribution, be it the RC4, RSA,
 * lhash, DES, etc., code; not just the SSL code.  The SSL documentation
 * included with this distribution is covered by the same copyright terms
 * except that the holder is Tim Hudson (tjh@cryptsoft.com).
 * 
 * Copyright remains Eric Young's, and as such any Copyright notices in
 * the code are not to be removed.
 * If this package is used in a product, Eric Young should be given attribution
 * as the author of the parts of the library used.
 * This can be in the form of a textual message at program startup or
 * in documentation (online or textual) provided with the package.
 * 
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *    "This product includes cryptographic software written by
 *     Eric Young (eay@cryptsoft.com)"
 *    The word 'cryptographic' can be left out if the rouines from the library
 *    being used are not cryptographic related :-).
 * 4. If you include any Windows specific code (or a derivative thereof) from 
 *    the apps directory (application code) you must include an acknowledgement:
 *    "This product includes software written by Tim Hudson (tjh@cryptsoft.com)"
 * 
 * THIS SOFTWARE IS PROVIDED BY ERIC YOUNG ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 * 
 * The licence and distribution terms for any publically available version or
 * derivative of this code cannot be changed.  i.e. this code cannot simply be
 * copied and put under another distribution licence
 * [including the GNU Public Licence.]
 */

/*
 * 03-Dec-1997	rdenny@dc3.com  Fix bug preventing use of stdin/stdout
 *		with binary data (e.g. asn1parse -inform DER < xxx) under
 *		Windows
 */

#ifndef HEADER_BSS_FILE_C
#define HEADER_BSS_FILE_C

#include <stdio.h>
#include <errno.h>
#include "cryptlib.h"

/* RSA's: of Sony's sifdev.h */
#define SCE_RDONLY	0x0001
#define SCE_WRONLY	0x0002
#define SCE_RDWR	0x0003
#define SCE_CREAT	0x0200
#define SCE_TRUNC	0x0400
#define SCE_SEEK_SET	0
#define SCE_SEEK_CUR	1
#include "bio.h"
#include "err.h"

#if !defined(NO_STDIO)

#ifndef NOPROTO
static int MS_CALLBACK file_write(BIO *h,char *buf,int num);
static int MS_CALLBACK file_read(BIO *h,char *buf,int size);
static int MS_CALLBACK file_puts(BIO *h,char *str);
static int MS_CALLBACK file_gets(BIO *h,char *str,int size);
static long MS_CALLBACK file_ctrl(BIO *h,int cmd,long arg1,char *arg2);
static int MS_CALLBACK file_new(BIO *h);
static int MS_CALLBACK file_free(BIO *data);
#else
static int MS_CALLBACK file_write();
static int MS_CALLBACK file_read();
static int MS_CALLBACK file_puts();
static int MS_CALLBACK file_gets();
static long MS_CALLBACK file_ctrl();
static int MS_CALLBACK file_new();
static int MS_CALLBACK file_free();
#endif

static BIO_METHOD methods_filep=
	{
	BIO_TYPE_FILE,
	"FILE pointer",
	file_write,
	file_read,
	file_puts,
	file_gets,
	file_ctrl,
	file_new,
	file_free,
	};

/* RSA's: the calls of the PS2's kernel */
static int fd_write();
static int fd_read();
static int fd_puts();
static int fd_gets();
static long fd_ctrl();
static int fd_new();
static int fd_free();

static BIO_METHOD methods_fdp=
	{
	BIO_TYPE_FD,"file descriptor",
	fd_write,
	fd_read,
	fd_puts,
	fd_gets,
	fd_ctrl,
	fd_new,
	fd_free,
	};

/* RSA's: BIO_ctrl() opens it */
int BIO_open_file(b,filename,mode)
BIO *b;
char *filename;
char *mode;
	{
	char *arg[2];
	int ret= -1;

	arg[0]=filename;
	arg[1]=mode;
	if (BIO_ctrl(b,BIO_C_OPEN_FILE,1,(char *)arg))
		ret=1;
	return(ret);
	}

BIO *BIO_new_file(filename,mode)
char *filename;
char *mode;
	{
	BIO *ret;

	ret=BIO_new(BIO_s_file());
	if (ret != NULL)
		{
		if (BIO_open_file(ret,filename,mode) > 0) return(ret);
		BIO_free(ret);
		}
	return(NULL);
	}

BIO *BIO_new_fp(stream,close_flag)
FILE *stream;
int close_flag;
	{
	BIO *ret;

	if ((ret=BIO_new(BIO_s_file())) == NULL)
		return(NULL);

	BIO_set_fp(ret,stream,close_flag);
	return(ret);
	}

/* RSA's: on the PS2 a file is a file descriptor; the functions for stdio are
 * there all the same */
BIO_METHOD *BIO_s_file()
	{
	return(&methods_fdp);
	}

static int MS_CALLBACK file_new(bi)
BIO *bi;
	{
	bi->init=0;
	bi->num=0;
	bi->ptr=NULL;
	return(1);
	}

static int MS_CALLBACK file_free(a)
BIO *a;
	{
	if (a == NULL) return(0);
	if (a->shutdown)
		{
		if ((a->init) && (a->ptr != NULL))
			{
			fclose((FILE *)a->ptr);
			a->ptr=NULL;
			}
		a->init=0;
		}
	return(1);
	}
	
static int MS_CALLBACK file_read(b,out,outl)
BIO *b;
char *out;
int outl;
	{
	int ret=0;

	if (b->init && (out != NULL))
		{
		ret=fread(out,1,(int)outl,(FILE *)b->ptr);
		}
	return(ret);
	}

static int MS_CALLBACK file_write(b,in,inl)
BIO *b;
char *in;
int inl;
	{
	int ret=0;

	if (b->init && (in != NULL))
		{
		if (fwrite(in,(int)inl,1,(FILE *)b->ptr))
			ret=inl;
		/* ret=fwrite(in,1,(int)inl,(FILE *)b->ptr); */
		/* acording to Tim Hudson <tjh@cryptsoft.com>, the commented
		 * out version above can cause 'inl' write calls under
		 * some stupid stdio implementations (VMS) */
		}
	return(ret);
	}

static long MS_CALLBACK file_ctrl(b,cmd,num,ptr)
BIO *b;
int cmd;
long num;
char *ptr;
	{
	long ret=1;
	FILE *fp=(FILE *)b->ptr;
	FILE **fpp;
	char p[4];
	char *arg[2];

	switch (cmd)
		{
	case BIO_C_FILE_SEEK:
	case BIO_CTRL_RESET:
		if (fseek(fp,num,0) != 0) ret= -1;	/* RSA's */
		break;
	case BIO_CTRL_EOF:
		ret=(long)feof(fp);
		break;
	case BIO_C_FILE_TELL:
	case BIO_CTRL_INFO:
		ret=ftell(fp);
		break;
	case BIO_C_SET_FILE_PTR:
		file_free(b);
		b->shutdown=(num&BIO_CLOSE)?1:0;
		b->ptr=(char *)ptr;
		b->init=1;
#if defined(MSDOS) || defined(WINDOWS)
		/* Set correct text/binary mode */
		if (num & BIO_FP_TEXT)
			_setmode(fileno((FILE *)ptr),_O_TEXT);
		else
			_setmode(fileno((FILE *)ptr),_O_BINARY);
#endif
		break;
	case BIO_C_SET_FILENAME:
		if (num & BIO_FP_APPEND)
			{
			if (num & BIO_FP_READ)
				strcpy(p,"a+");
			else	strcpy(p,"a");
			}
		else if ((num & BIO_FP_READ) && (num & BIO_FP_WRITE))
			strcpy(p,"r+");
		else if (num & BIO_FP_WRITE)
			strcpy(p,"w");
		else if (num & BIO_FP_READ)
			strcpy(p,"r");
		else
			{
			BIOerr(BIO_F_FILE_CTRL,BIO_R_BAD_FOPEN_MODE);
			ret=0;
			break;
			}
#if defined(MSDOS) || defined(WINDOWS)
		if (!(num & BIO_FP_TEXT))
			strcat(p,"b");
		else
			strcat(p,"t");
#endif
		arg[0]=ptr;
		arg[1]=p;
		goto open;
	case BIO_C_OPEN_FILE:	/* RSA's: name and mode, see BIO_open_file() */
		arg[0]=((char **)ptr)[0];
		arg[1]=((char **)ptr)[1];
open:
		file_free(b);
		b->shutdown=(num&BIO_CLOSE)?1:0;
		fp=fopen(arg[0],arg[1]);
		if (fp == NULL)
			{
			SYSerr(SYS_F_FOPEN,get_last_sys_error());
			ERR_add_error_data(5,"fopen('",arg[0],"','",arg[1],"')");
			BIOerr(BIO_F_FILE_CTRL,ERR_R_SYS_LIB);
			ret=0;
			break;
			}
		b->ptr=(char *)fp;
		b->init=1;
		break;
	case BIO_C_GET_FILE_PTR:
		/* the ptr parameter is actually a FILE ** in this case. */
		if (ptr != NULL)
			{
			fpp=(FILE **)ptr;
			*fpp=(FILE *)b->ptr;
			}
		break;
	case BIO_CTRL_GET_CLOSE:
		ret=(long)b->shutdown;
		break;
	case BIO_CTRL_SET_CLOSE:
		b->shutdown=(num&BIO_CLOSE)?1:0;
		break;
	case BIO_CTRL_FLUSH:
		if (fflush((FILE *)b->ptr) != 0) ret= -1;
		break;
	case BIO_CTRL_DUP:
		ret=1;
		break;

	case BIO_CTRL_WPENDING:
	case BIO_CTRL_PENDING:
	case BIO_CTRL_PUSH:
	case BIO_CTRL_POP:
	default:
		ret=0;
		break;
		}
	return(ret);
	}

static int MS_CALLBACK file_gets(bp,buf,size)
BIO *bp;
char *buf;
int size;
	{
	int ret=0;

	buf[0]='\0';
	fgets(buf,size,(FILE *)bp->ptr);
	if (buf[0] != '\0')
		ret=strlen(buf);
	return(ret);
	}

static int MS_CALLBACK file_puts(bp,str)
BIO *bp;
char *str;
	{
	int n,ret;

	n=strlen(str);
	ret=file_write(bp,str,n);
	return(ret);
	}

/* RSA's: as bss_fd.c, for sceOpen(), sceRead(), ... */
static int fd_new(bi)
BIO *bi;
	{
	bi->init=0;
	bi->num=0;
	bi->ptr=NULL;
	bi->flags=0;
	return(1);
	}

static int fd_free(a)
BIO *a;
	{
	if (a == NULL) return(0);
	if (a->shutdown)
		{
		if (a->init)
			sceClose(a->num);
		a->init=0;
		a->flags=0;
		}
	return(1);
	}

static int fd_read(b,out,outl)
BIO *b;
char *out;
int outl;
	{
	int ret=0;

	if (out != NULL)
		{
		errno=0;
		ret=sceRead(b->num,out,outl);
		BIO_clear_retry_flags(b);
		if (ret <= 0)
			{
			if (SIO_fd_should_retry(ret))
				BIO_set_retry_read(b);
			}
		}
	return(ret);
	}

static int fd_write(b,in,inl)
BIO *b;
char *in;
int inl;
	{
	int ret;

	errno=0;
	ret=sceWrite(b->num,in,inl);
	BIO_clear_retry_flags(b);
	if (ret <= 0)
		{
		if (SIO_fd_should_retry(ret))
			BIO_set_retry_write(b);
		}
	return(ret);
	}

static long fd_ctrl(b,cmd,num,ptr)
BIO *b;
int cmd;
long num;
char *ptr;
	{
	long ret=1;
	int *ip,fd,flags;
	char p[64];
	struct	{
		char *name;
		char *mode;
		int flags;
		} arg;

	switch (cmd)
		{
	case BIO_CTRL_RESET:
		num=0;
	case BIO_C_FILE_SEEK:
		if (sceLseek(b->num,(int)num,SCE_SEEK_SET) != num) ret= -1;
		break;
	case BIO_C_FILE_TELL:
	case BIO_CTRL_INFO:
		ret=(long)sceLseek(b->num,0,SCE_SEEK_CUR);
		break;
	case BIO_CTRL_EOF:
	case BIO_C_SET_FILE_PTR:
		break;
	case BIO_C_SET_FILENAME:
		if (num & BIO_FP_APPEND)
			{
			if (num & BIO_FP_READ)
				{
				strcpy(p,"SCE_CREAT | SCE_RDWR");
				flags=SCE_CREAT|SCE_RDWR;
				}
			else
				{
				strcpy(p,"SCE_CREAT | SCE_WRONLY");
				flags=SCE_CREAT|SCE_WRONLY;
				}
			}
		else if ((num & BIO_FP_READ) && (num & BIO_FP_WRITE))
			{
			strcpy(p,"SCE_RDWR");
			flags=SCE_RDWR;
			}
		else if (num & BIO_FP_WRITE)
			{
			strcpy(p,"SCE_WRONLY");
			strcpy(p,"SCE_CREAT | SCE_TRUNC | SCE_WRONLY");
			flags=SCE_CREAT|SCE_TRUNC|SCE_WRONLY;
			}
		else if (num & BIO_FP_READ)
			{
			strcpy(p,"SCE_RDONLY");
			flags=SCE_RDONLY;
			}
		else
			{
			BIOerr(BIO_F_FILE_CTRL,BIO_R_BAD_FOPEN_MODE);
			ret=0;
			break;
			}
		arg.flags=flags;
		arg.name=ptr;
		arg.mode=p;
		goto open;
	case BIO_C_SET_FD:
		fd_free(b);
		b->num= *((int *)ptr);
		b->shutdown=(num&BIO_CLOSE)?1:0;
		b->init=1;
		break;
	case BIO_C_GET_FD:
		if (b->init)
			{
			ip=(int *)ptr;
			if (ip != NULL) *ip=b->num;
			ret=b->num;
			}
		else
			ret= -1;
		break;
	case BIO_C_OPEN_FILE:
		/* the flags are not set here in retail either */
		arg.name=((char **)ptr)[0];
		arg.mode=((char **)ptr)[1];
open:
		fd_free(b);
		b->num= *((int *)ptr);
		b->shutdown=(num&BIO_CLOSE)?1:0;
		fd=sceOpen(arg.name,arg.flags);
		if (fd < 0)
			{
			ret=0;
			break;
			}
		b->num=fd;
		b->init=1;
		break;
	case BIO_CTRL_GET_CLOSE:
		ret=b->shutdown;
		break;
	case BIO_CTRL_SET_CLOSE:
		b->shutdown=(num&BIO_CLOSE)?1:0;
		break;
	case BIO_CTRL_DUP:
	case BIO_CTRL_FLUSH:
		ret=1;
		break;
	default:
		ret=0;
		break;
		}
	return(ret);
	}

static int fd_puts(bp,str)
BIO *bp;
char *str;
	{
	int n,ret;

	n=strlen(str);
	ret=fd_write(bp,str,n);
	return(ret);
	}

/* read more than the line and go back to its end */
static int fd_gets(b,buf,size)
BIO *b;
char *buf;
int size;
	{
	int ret=0,pos,n;

	buf[0]='\0';
	if (size <= 0) return(0);
	pos=sceLseek(b->num,0,SCE_SEEK_CUR);
	if (pos == -1) return(0);
	if (sceRead(b->num,buf,size-1) <= 0) return(0);
	n=strcspn(buf,"\n");
	if (buf[n] == '\n') n++;
	buf[n]='\0';
	if (buf[0] != '\0') ret=strlen(buf);
	if (sceLseek(b->num,pos+n,SCE_SEEK_SET) == -1) ret=0;
	return(ret);
	}

#endif /* NO_STDIO */

#endif /* HEADER_BSS_FILE_C */


