#include "bsafe.h"

/* The electronic code book mode, as algorithm methods for encryption and decryption */

typedef struct {
  unsigned char *block;
  unsigned int blockLen;
} ECB_CTX;

static int ECBQuery(unsigned int *contextLen, POINTER keyInfo, POINTER params)
{
  *contextLen = sizeof(ECB_CTX);
  return (0);
}

static int ECBInit(ECB_CTX *context, POINTER keyInfo, unsigned char *params)
{
  unsigned int blockLen;

  blockLen = *params;
  if ((context->block = T_malloc(blockLen)) == NULL)
    return (AE_ALLOC);
  context->blockLen = blockLen;
  return (0);
}

static int ECBEncryptUpdate(ECB_CTX *context, ALGA_BLOCK *cipher, POINTER cipherContext, unsigned char *partOut, unsigned int *partOutLen,
  unsigned char *partIn, unsigned int partInLen, A_SURRENDER_CTX *surrender)
{
  unsigned int blockLen = context->blockLen, outLen = 0, j, k;
  UINT4 *block = (UINT4 *)context->block;

  while (partInLen >= blockLen) {
    for (j = 0, k = 0; j < blockLen; j += 8, k += 2) {
      block[k] = (UINT4)partIn[j] + ((UINT4)partIn[j + 1] << 8) + ((UINT4)partIn[j + 2] << 16) + ((UINT4)partIn[j + 3] << 24);
      block[k + 1] = (UINT4)partIn[j + 4] + ((UINT4)partIn[j + 5] << 8) + ((UINT4)partIn[j + 6] << 16) + ((UINT4)partIn[j + 7] << 24);
      }
    cipher->Encrypt(cipherContext, block, block);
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

static int ECBDecryptUpdate(ECB_CTX *context, ALGA_BLOCK *cipher, POINTER cipherContext, unsigned char *partOut, unsigned int *partOutLen,
  unsigned char *partIn, unsigned int partInLen, A_SURRENDER_CTX *surrender)
{
  unsigned int blockLen = context->blockLen, outLen = 0, j, k;
  UINT4 *block = (UINT4 *)context->block;

  while (partInLen >= blockLen) {
    for (j = 0, k = 0; j < blockLen; j += 8, k += 2) {
      block[k] = (UINT4)partIn[j] + ((UINT4)partIn[j + 1] << 8) + ((UINT4)partIn[j + 2] << 16) + ((UINT4)partIn[j + 3] << 24);
      block[k + 1] = (UINT4)partIn[j + 4] + ((UINT4)partIn[j + 5] << 8) + ((UINT4)partIn[j + 6] << 16) + ((UINT4)partIn[j + 7] << 24);
      }
    cipher->Decrypt(cipherContext, block, block);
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

static int ECBFinal(ECB_CTX *context)
{
  return (0);
}

static int ECBGetBlockLen(ECB_CTX *context, unsigned int *blockLen)
{
  if ((*blockLen = context->blockLen) == 0)
    return (AE_MODULUS_LEN);
  return (0);
}

static int ECBDestroyContext(ECB_CTX *);

static int ECBSetContextDestructor(RESIZE_CONTEXT *context)
{
  context->Destructor = (void (*)())ECBDestroyContext;
  return (0);
}

static int ECBDestroyContext(ECB_CTX *context)
{
  if (context == NULL)
    return (0);
  if (context->block != NULL) {
    T_memset(context->block, 0, context->blockLen);
    T_free(context->block);
  }
  return (0);
}

static int ECBResetIV()
{
  return (AE_NOT_SUPPORTED);
}

static ALGA_FEEDBACK ECB_ENCRYPT = {
  ECBQuery, ECBInit, ECBResetIV, ECBEncryptUpdate, ECBFinal, ECBGetBlockLen, ECBSetContextDestructor
};

B_ALGORITHM_METHOD AM_ECB_ENCRYPT = {&AIT_ECB, 1, NULL, &ECB_ENCRYPT};

static ALGA_FEEDBACK ECB_DECRYPT = {
  ECBQuery, ECBInit, ECBResetIV, ECBDecryptUpdate, ECBFinal, ECBGetBlockLen, ECBSetContextDestructor
};

B_ALGORITHM_METHOD AM_ECB_DECRYPT = {&AIT_ECB, 0, NULL, &ECB_DECRYPT};
