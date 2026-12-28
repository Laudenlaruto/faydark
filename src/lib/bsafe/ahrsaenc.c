#include "bsafe.h"

/* Algorithm handlers of RSA encryption with padding: a block is collected, padded and given to the cipher in one piece */

static int InitBlock(AH_RSA_ENCRYPTION *, int);

static int (*RSA_ENCRYPTION_V_TABLE[8])();
static int (*RSA_SIGNATURE_V_TABLE[8])();

void AH_RSAEncryptionConstructor1(AH_RSA_ENCRYPTION *handler, B_EXTENDED_ERROR *algorithm, B_ALGORITHM_INFO_TYPE *infoType)
{
  AHChooseEncryptConstructor2(&handler->base, algorithm, infoType, NULL);
  T_memset((POINTER)&handler->block, 0, 8);
  handler->base.handler.vTable = RSA_ENCRYPTION_V_TABLE;
}

void AH_RSAEncryptionDestructor(AH_RSA_ENCRYPTION *handler)
{
  T_memset(handler->block, 0, handler->blockLen);
  T_free(handler->block);
  AHChooseEncryptDestructor(&handler->base);
}

int AH_RSAEncryptionGetBlockLen()
{
  return (BE_NOT_SUPPORTED);
}

int AH_RSAEncryptionEncryptInit(AH_RSA_ENCRYPTION *handler, B_KEY *key, B_ALGORITHM_CHOOSER chooser, A_SURRENDER_CTX *surrender)
{
  int status;

  handler->base.handler.algorithm->unknown4 = 0;
  if ((status = AHChooseEncryptEncryptInit(&handler->base, key, chooser, surrender)) != 0)
    return (status);
  if (handler->base.handler.algorithm->unknown4 != 0)
    handler->paddingMethod->Encode = handler->base.handler.algorithm->unknown4;
  return (InitBlock(handler, 1));
}

int AH_RSAEncryptionDecryptInit(AH_RSA_ENCRYPTION *handler, B_KEY *key, B_ALGORITHM_CHOOSER chooser, A_SURRENDER_CTX *surrender)
{
  int status;

  handler->base.handler.algorithm->unknown4 = 0;
  if ((status = AHChooseEncryptDecryptInit(&handler->base, key, chooser, surrender)) != 0)
    return (status);
  if (handler->base.handler.algorithm->unknown4 != 0)
    handler->paddingMethod->Decode = handler->base.handler.algorithm->unknown4;
  return (InitBlock(handler, 0));
}

int AH_RSAEncryptionUpdate(AH_RSA_ENCRYPTION *handler, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  unsigned char *partIn, unsigned int partInLen, B_ALGORITHM *random, A_SURRENDER_CTX *surrender)
{
  *partOutLen = 0;
  if (handler->maxInputLen < handler->inputLen + partInLen)
    return (BE_INPUT_LEN);
  T_memcpy(handler->block + handler->inputLen, partIn, partInLen);
  handler->inputLen += partInLen;
  return (0);
}

int AH_RSAEncryptionEncryptFinal(AH_RSA_ENCRYPTION *handler, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  B_ALGORITHM *random, A_SURRENDER_CTX *surrender)
{
  int status;
  unsigned int finalLen;

  if ((status = handler->paddingMethod->Encode(handler, random, surrender)) != 0)
    return (status);
  if ((status = AHChooseEncryptEncryptUpdate(&handler->base, partOut, partOutLen, maxPartOutLen, handler->block, handler->blockLen, NULL,
    surrender)) != 0)
    return (status);
  if ((status = AHChooseEncryptEncryptFinal(&handler->base, NULL, &finalLen, 0, NULL, surrender)) != 0)
    return (status);
  handler->inputLen = 0;
  return (0);
}

int AH_RSAEncryptionDecryptFinal(AH_RSA_ENCRYPTION *handler, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  B_ALGORITHM *random, A_SURRENDER_CTX *surrender)
{
  int status;
  ITEM data;
  unsigned int blockLen, finalLen;

  if ((status = AHChooseEncryptDecryptUpdate(&handler->base, handler->block, &blockLen, handler->blockLen, handler->block,
    handler->inputLen, NULL, surrender)) != 0)
    return (status);
  if ((status = AHChooseEncryptDecryptFinal(&handler->base, NULL, &finalLen, 0, NULL, surrender)) != 0)
    return (status);
  handler->inputLen = 0;
  if ((status = handler->paddingMethod->Decode(handler, &data, blockLen)) != 0)
    return (status);
  if (data.len > handler->blockLen - 11)
    return (BE_INPUT_DATA);
  *partOutLen = data.len;
  if (data.len > maxPartOutLen)
    return (BE_OUTPUT_LEN);
  T_memcpy(partOut, data.data, data.len);
  return (0);
}

int AH_RSASignatureDecryptFinal(AH_RSA_ENCRYPTION *handler, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  B_ALGORITHM *random, A_SURRENDER_CTX *surrender)
{
  int status;
  ITEM data;
  unsigned int blockLen, finalLen;

  blockLen = *partOutLen;
  if ((status = AHChooseEncryptDecryptUpdate(&handler->base, partOut, &blockLen, handler->blockLen, handler->block, handler->inputLen,
    NULL, surrender)) != 0)
    return (status);
  T_memcpy(handler->block, partOut, blockLen);
  if ((status = AHChooseEncryptDecryptFinal(&handler->base, NULL, &finalLen, 0, NULL, surrender)) != 0)
    return (status);
  handler->inputLen = 0;
  if ((status = handler->paddingMethod->Decode(handler, &data, blockLen)) != 0)
    return (status);
  if (data.len > handler->blockLen - 11)
    return (BE_INPUT_DATA);
  *partOutLen = data.len;
  if (data.len > maxPartOutLen)
    return (BE_OUTPUT_LEN);
  T_memcpy(partOut, data.data, data.len);
  return (0);
}

static int InitBlock(AH_RSA_ENCRYPTION *handler, int encryptFlag)
{
  int status;
  unsigned int blockLen;

  if ((status = AHChooseEncryptGetBlockLen(&handler->base, &blockLen)) != 0)
    return (status);
  if (blockLen < 12)
    return (BE_NOT_SUPPORTED);
  handler->maxInputLen = encryptFlag ? blockLen - 11 : blockLen;
  handler->inputLen = 0;
  T_memset(handler->block, 0, handler->blockLen);
  if ((handler->block = T_realloc(handler->block, blockLen)) == NULL) {
    handler->blockLen = 0;
    return (BE_ALLOC);
  }
  handler->blockLen = blockLen;
  return (0);
}

static int (*RSA_ENCRYPTION_V_TABLE[8])() = {
  (int (*)())AH_RSAEncryptionDestructor, AH_RSAEncryptionGetBlockLen, AH_RSAEncryptionEncryptInit, AH_RSAEncryptionDecryptInit,
  AH_RSAEncryptionUpdate, AH_RSAEncryptionUpdate, AH_RSAEncryptionEncryptFinal, AH_RSAEncryptionDecryptFinal
};

static int (*RSA_SIGNATURE_V_TABLE[8])() = {
  (int (*)())AH_RSAEncryptionDestructor, AH_RSAEncryptionGetBlockLen, AH_RSAEncryptionEncryptInit, AH_RSAEncryptionDecryptInit,
  AH_RSAEncryptionUpdate, AH_RSAEncryptionUpdate, AH_RSAEncryptionEncryptFinal, AH_RSASignatureDecryptFinal
};

void AH_RSAEncrypSignatureConstructor2(AH_RSA_ENCRYPTION *handler)
{
  handler->base.handler.vTable = RSA_SIGNATURE_V_TABLE;
}
