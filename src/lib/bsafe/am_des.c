#include "bsafe.h"

/* DES and triple DES as algorithm methods; each has only one direction */

static int AMDesDecryptQuery(unsigned int *contextLen, unsigned char *key, POINTER params)
{
  *contextLen = sizeof(DES_CTX);
  return (0);
}

static int AMDesDecryptInit(DES_CTX *context, unsigned char *key, POINTER params)
{
  DESDecryptInit(context, key);
  return (0);
}

static int AMDesDecryptBlock(DES_CTX *context, POINTER input, POINTER output)
{
  DES(context, input, output);
  return (0);
}

static int AMDesDecryptNotSupported()
{
  return (AE_NOT_SUPPORTED);
}

static int AMDesDecryptGetBlockLen(POINTER context, unsigned int *blockLen)
{
  *blockLen = 8;
  return (0);
}

static ALGA_BLOCK AMDesDecrypt_ALGA = {
  AMDesDecryptQuery, AMDesDecryptInit, AMDesDecryptNotSupported, AMDesDecryptBlock, AMDesDecryptGetBlockLen, NULL
};

B_ALGORITHM_METHOD AM_DES_DECRYPT = {&AIT_DES, 0, &KIT_8Byte, &AMDesDecrypt_ALGA};

static int AMDesEncryptQuery(unsigned int *contextLen, unsigned char *key, POINTER params)
{
  *contextLen = sizeof(DES_CTX);
  return (0);
}

static int AMDesEncryptInit(DES_CTX *context, unsigned char *key, POINTER params)
{
  DESEncryptInit(context, key);
  return (0);
}

static int AMDesEncryptBlock(DES_CTX *context, POINTER input, POINTER output)
{
  DES(context, input, output);
  return (0);
}

static int AMDesEncryptNotSupported()
{
  return (AE_NOT_SUPPORTED);
}

static int AMDesEncryptGetBlockLen(POINTER context, unsigned int *blockLen)
{
  *blockLen = 8;
  return (0);
}

static ALGA_BLOCK AMDesEncrypt_ALGA = {
  AMDesEncryptQuery, AMDesEncryptInit, AMDesEncryptBlock, AMDesEncryptNotSupported, AMDesEncryptGetBlockLen, NULL
};

B_ALGORITHM_METHOD AM_DES_ENCRYPT = {&AIT_DES, 1, &KIT_8Byte, &AMDesEncrypt_ALGA};

static int AMDesEdeDecryptQuery(unsigned int *contextLen, unsigned char *key, POINTER params)
{
  *contextLen = 3 * sizeof(DES_CTX);
  return (0);
}

static int AMDesEdeDecryptInit(DES_CTX *context, unsigned char *key, POINTER params)
{
  DESDecryptInit(&context[2], key);
  DESEncryptInit(&context[1], key + 8);
  DESDecryptInit(&context[0], key + 16);
  return (0);
}

static int AMDesEdeDecryptBlock(DES_CTX *context, POINTER input, POINTER output)
{
  DES_EDE(context, input, output);
  return (0);
}

static int AMDesEdeDecryptNotSupported()
{
  return (AE_NOT_SUPPORTED);
}

static int AMDesEdeDecryptGetBlockLen(POINTER context, unsigned int *blockLen)
{
  *blockLen = 8;
  return (0);
}

static ALGA_BLOCK AMDesEdeDecrypt_ALGA = {
  AMDesEdeDecryptQuery, AMDesEdeDecryptInit, AMDesEdeDecryptNotSupported, AMDesEdeDecryptBlock, AMDesEdeDecryptGetBlockLen, NULL
};

B_ALGORITHM_METHOD AM_DES_EDE_DECRYPT = {&AIT_DES_EDE, 0, &KIT_24Byte, &AMDesEdeDecrypt_ALGA};

static int AMDesEdeEncryptQuery(unsigned int *contextLen, unsigned char *key, POINTER params)
{
  *contextLen = 3 * sizeof(DES_CTX);
  return (0);
}

static int AMDesEdeEncryptInit(DES_CTX *context, unsigned char *key, POINTER params)
{
  DESEncryptInit(&context[0], key);
  DESDecryptInit(&context[1], key + 8);
  DESEncryptInit(&context[2], key + 16);
  return (0);
}

static int AMDesEdeEncryptBlock(DES_CTX *context, POINTER input, POINTER output)
{
  DES_EDE(context, input, output);
  return (0);
}

static int AMDesEdeEncryptNotSupported()
{
  return (AE_NOT_SUPPORTED);
}

static int AMDesEdeEncryptGetBlockLen(POINTER context, unsigned int *blockLen)
{
  *blockLen = 8;
  return (0);
}

static ALGA_BLOCK AMDesEdeEncrypt_ALGA = {
  AMDesEdeEncryptQuery, AMDesEdeEncryptInit, AMDesEdeEncryptBlock, AMDesEdeEncryptNotSupported, AMDesEdeEncryptGetBlockLen, NULL
};

B_ALGORITHM_METHOD AM_DES_EDE_ENCRYPT = {&AIT_DES_EDE, 1, &KIT_24Byte, &AMDesEdeEncrypt_ALGA};
