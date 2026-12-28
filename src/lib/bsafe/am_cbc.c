#include "bsafe.h"

/* The cipher block chaining mode, as algorithm methods for encryption and decryption */

typedef struct {
  unsigned char *iv;
  unsigned char *feedback;
  unsigned char *block;
  unsigned int blockLen;
} CBC_CTX;

int CBCQuery(unsigned int *contextLen, POINTER keyInfo, ITEM *params)
{
  *contextLen = sizeof(CBC_CTX);
  return (0);
}

int CBCInit(CBC_CTX *context, POINTER keyInfo, ITEM *params)
{
  unsigned int blockLen;

  blockLen = params->len;
  context->blockLen = blockLen;
  if ((context->iv = T_malloc(blockLen)) == NULL)
    return (AE_ALLOC);
  if ((context->feedback = T_malloc(blockLen)) == NULL)
    return (AE_ALLOC);
  if ((context->block = T_malloc(blockLen)) == NULL)
    return (AE_ALLOC);
  T_memcpy(context->iv, params->data, blockLen);
  T_memcpy(context->feedback, params->data, blockLen);
  return (0);
}

#define GET_UINT4(p) ((UINT4)(p)[0] + ((UINT4)(p)[1] << 8) + ((UINT4)(p)[2] << 16) + ((UINT4)(p)[3] << 24))

static int CBCEncryptUpdate(CBC_CTX *context, ALGA_BLOCK *cipher, POINTER cipherContext, unsigned char *partOut, unsigned int *partOutLen,
  unsigned char *partIn, unsigned int partInLen, A_SURRENDER_CTX *surrender)
{
  unsigned int blockLen = context->blockLen, words, outLen = 0, i, j, k;
  UINT4 *block = (UINT4 *)context->block;

  words = blockLen / 4;
  while (partInLen >= blockLen) {
    for (j = 0, k = 0; j < blockLen; j += 8, k += 2) {
      block[k] = (UINT4)partIn[j] + ((UINT4)partIn[j + 1] << 8) + ((UINT4)partIn[j + 2] << 16) + ((UINT4)partIn[j + 3] << 24);
      block[k + 1] = (UINT4)partIn[j + 4] + ((UINT4)partIn[j + 5] << 8) + ((UINT4)partIn[j + 6] << 16) + ((UINT4)partIn[j + 7] << 24);
      }
    for (i = 0; i < words; i++)
      block[i] ^= ((UINT4 *)context->feedback)[i];
    cipher->Encrypt(cipherContext, block, block);
    for (i = 0; i < words; i++)
      ((UINT4 *)context->feedback)[i] = block[i];
    for (j = 0, k = 0; j < blockLen; j += 8, k += 2) {
      partOut[j] = (unsigned char)block[k];
      partOut[j + 1] = (unsigned char)(block[k] >> 8);
      partOut[j + 2] = (unsigned char)(block[k] >> 16);
      partOut[j + 3] = (unsigned char)(block[k] >> 24);
      partOut[j + 4] = (unsigned char)block[k + 1];
      partOut[j + 5] = (unsigned char)(block[k + 1] >> 8);
      partOut[j + 6] = (unsigned char)(block[k + 1] >> 16);
      partOut[j + 7] = (unsigned char)(block[k + 1] >> 24);
      }
    partInLen -= blockLen;
    partIn += blockLen;
    partOut += blockLen;
    outLen += blockLen;
  }
  *partOutLen = outLen;
  return (0);
}

static int CBCDecryptUpdate(CBC_CTX *context, ALGA_BLOCK *cipher, POINTER cipherContext, unsigned char *partOut, unsigned int *partOutLen,
  unsigned char *partIn, unsigned int partInLen, A_SURRENDER_CTX *surrender)
{
  unsigned int blockLen = context->blockLen, words, outLen = 0, i, j, k;
  UINT4 *block = (UINT4 *)context->block;

  words = blockLen / 4;
  while (partInLen >= blockLen) {
    for (j = 0, k = 0; j < blockLen; j += 8, k += 2) {
      block[k] = (UINT4)partIn[j] + ((UINT4)partIn[j + 1] << 8) + ((UINT4)partIn[j + 2] << 16) + ((UINT4)partIn[j + 3] << 24);
      block[k + 1] = (UINT4)partIn[j + 4] + ((UINT4)partIn[j + 5] << 8) + ((UINT4)partIn[j + 6] << 16) + ((UINT4)partIn[j + 7] << 24);
      }
    cipher->Decrypt(cipherContext, block, block);
    for (i = 0; i < words; i++)
      block[i] ^= ((UINT4 *)context->feedback)[i];
    for (i = 0; i < words; i++)
      ((UINT4 *)context->feedback)[i] = ((UINT4 *)partIn)[i];
    for (j = 0, k = 0; j < blockLen; j += 8, k += 2) {
      partOut[j] = (unsigned char)block[k];
      partOut[j + 1] = (unsigned char)(block[k] >> 8);
      partOut[j + 2] = (unsigned char)(block[k] >> 16);
      partOut[j + 3] = (unsigned char)(block[k] >> 24);
      partOut[j + 4] = (unsigned char)block[k + 1];
      partOut[j + 5] = (unsigned char)(block[k + 1] >> 8);
      partOut[j + 6] = (unsigned char)(block[k + 1] >> 16);
      partOut[j + 7] = (unsigned char)(block[k + 1] >> 24);
      }
    partInLen -= blockLen;
    partIn += blockLen;
    partOut += blockLen;
    outLen += blockLen;
  }
  *partOutLen = outLen;
  return (0);
}

int CBCFinal(CBC_CTX *context)
{
  T_memcpy(context->feedback, context->iv, context->blockLen);
  return (0);
}

int CBCGetBlockLen(CBC_CTX *context, unsigned int *blockLen)
{
  if ((*blockLen = context->blockLen) == 0)
    return (AE_MODULUS_LEN);
  return (0);
}

static int CBCDestroyContext(CBC_CTX *);

int CBCSetContextDestructor(RESIZE_CONTEXT *context)
{
  context->Destructor = (void (*)())CBCDestroyContext;
  return (0);
}

static int CBCDestroyContext(CBC_CTX *context)
{
  if (context == NULL)
    return (0);
  if (context->block != NULL) {
    T_memset(context->block, 0, context->blockLen);
    T_free(context->block);
  }
  if (context->iv != NULL) {
    T_memset(context->iv, 0, context->blockLen);
    T_free(context->iv);
  }
  if (context->feedback != NULL) {
    T_memset(context->feedback, 0, context->blockLen);
    T_free(context->feedback);
  }
  return (0);
}

int CBCResetIV(CBC_CTX *context, ITEM *params)
{
  if (context->blockLen != params->len)
    return (AE_INPUT_LEN);
  T_memcpy(context->iv, params->data, context->blockLen);
  return (0);
}

static ALGA_FEEDBACK CBC_ENCRYPT = {
  CBCQuery, CBCInit, CBCResetIV, CBCEncryptUpdate, CBCFinal, CBCGetBlockLen, CBCSetContextDestructor
};

B_ALGORITHM_METHOD AM_CBC_ENCRYPT = {&AIT_CBC, 1, NULL, &CBC_ENCRYPT};

static ALGA_FEEDBACK CBC_DECRYPT = {
  CBCQuery, CBCInit, CBCResetIV, CBCDecryptUpdate, CBCFinal, CBCGetBlockLen, CBCSetContextDestructor
};

B_ALGORITHM_METHOD AM_CBC_DECRYPT = {&AIT_CBC, 0, NULL, &CBC_DECRYPT};
