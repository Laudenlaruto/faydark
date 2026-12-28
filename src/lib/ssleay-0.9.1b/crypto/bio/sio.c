/* crypto/bio/sio.c */
/* Faydark: RSA's own names for what is in SSLeay's bss_sock.c, written from retail's code */
#include <stdio.h>
#include <errno.h>
#include "cryptlib.h"

int SIO_sock_non_fatal_error();
int SIO_fd_non_fatal_error();
int *__sceNetGlueErrnoLoc();

/* the values of newlib */
#define ERR_EINTR	4
#define ERR_EAGAIN	11
#define ERR_EPROTO	71
#define ERR_EINPROGRESS	119
#define ERR_EALREADY	120

int SIO_fd_should_retry(i)
int i;
	{
	if ((i == 0) || (i == -1))
		return(SIO_fd_non_fatal_error(errno));
	return(0);
	}

int SIO_fd_non_fatal_error(err)
int err;
	{
	switch (err)
		{
	case ERR_EPROTO:
	case ERR_EINTR:
	case ERR_EAGAIN:
	case ERR_EINPROGRESS:
	case ERR_EALREADY:
		return(1);
	default:
		break;
		}
	return(0);
	}

int SIO_sock_should_retry(i)
int i;
	{
	if ((i == 0) || (i == -1))
		return(SIO_sock_non_fatal_error(*__sceNetGlueErrnoLoc()));
	return(0);
	}

int SIO_sock_non_fatal_error(err)
int err;
	{
	switch (err)
		{
	case ERR_EPROTO:
	case ERR_EINTR:
	case ERR_EAGAIN:
	case ERR_EINPROGRESS:
	case ERR_EALREADY:
		return(1);
	default:
		break;
		}
	return(0);
	}
