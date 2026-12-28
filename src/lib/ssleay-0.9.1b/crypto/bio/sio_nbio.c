/* crypto/bio/sio_nbio.c */
/* Faydark: RSA's own, written from retail's code; not in SSLeay */
#include <stdio.h>
#include "cryptlib.h"
#include "bio.h"

int SIO_socket_nbio(sock,mode)
int sock,mode;
	{
	SIOerr(SIO_F_SIO_SOCKET_NBIO,SIO_R_NOT_SUPPORTED);
	return(0);
	}
