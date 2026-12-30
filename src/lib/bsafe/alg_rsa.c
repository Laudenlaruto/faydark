#include "cmp.h"

/* The raw RSA operation: blocks as long as the modulus, one after the other */

typedef struct {
  unsigned int blockLen;
  unsigned char *block;
  unsigned int inputLen;
  CMPInt modulus;
  CMPInt exponent;
  int (*ModExp)();
} A_RSA_CTX;

int ALG_ErrorCode(int);
static int RSAOperation(A_RSA_CTX *, unsigned char *, unsigned int *, unsigned int, unsigned char *, A_SURRENDER_CTX *);

int ALG_RSAInit(A_RSA_CTX *context, ITEM *key)
{
  int status;
  CMPInt one;

  CMP_Constructor(&context->modulus);
  CMP_Constructor(&context->exponent);
  CMP_Constructor(&one);
  context->block = NULL;
  do {
    if ((status = CMP_OctetStringToCMPInt(key[0].data, key[0].len, &context->modulus)) != 0)
      break;
    if ((status = CMP_OctetStringToCMPInt(key[1].data, key[1].len, &context->exponent)) != 0)
      break;
    if ((status = CMP_CMPWordToCMPInt((CMPWord)1, &one)) != 0)
      break;
    if (CMP_Compare(&context->exponent, &one) == 0) {
      status = 17;
      break;
    }
    context->blockLen = (CMP_BitLengthOfCMPInt(&context->modulus) + 7) / 8;
    if ((context->block = T_malloc(context->blockLen)) == NULL) {
      status = AE_ALLOC;
      break;
    }
    context->inputLen = 0;
  } while (0);
  CMP_Destructor(&one);
  if (status == 0)
    return (0);
  return (ALG_ErrorCode(status));
}

int ALG_RSAUpdate(A_RSA_CTX *context, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen, unsigned char *partIn,
  unsigned int partInLen, A_SURRENDER_CTX *surrender)
{
  int status;
  unsigned int len, outLen;

  *partOutLen = 0;
  if (context->inputLen + partInLen < context->blockLen) {
    T_memcpy(context->block + context->inputLen, partIn, partInLen);
    context->inputLen += partInLen;
    return (0);
  }
  if (context->inputLen != 0) {
    len = context->blockLen - context->inputLen;
    T_memcpy(context->block + context->inputLen, partIn, len);
    partIn += len;
    partInLen -= len;
    if ((status = RSAOperation(context, partOut, &outLen, maxPartOutLen, context->block, surrender)) != 0)
      return (ALG_ErrorCode(status));
    *partOutLen += outLen;
    partOut += outLen;
    maxPartOutLen -= outLen;
  }
  while (partInLen >= context->blockLen) {
    if ((status = RSAOperation(context, partOut, &outLen, maxPartOutLen, partIn, surrender)) != 0)
      return (ALG_ErrorCode(status));
    partInLen -= context->blockLen;
    partIn += context->blockLen;
    *partOutLen += outLen;
    partOut += outLen;
    maxPartOutLen -= outLen;
  }
  T_memcpy(context->block, partIn, context->inputLen = partInLen);
  return (0);
}

int ALG_RSAFinal(A_RSA_CTX *context)
{
  if (context->inputLen != 0)
    return (AE_INPUT_LEN);
  context->inputLen = 0;
  return (0);
}

static int RSAOperation(A_RSA_CTX *context, unsigned char *output, unsigned int *outputLen, unsigned int maxOutputLen, unsigned char *input,
  A_SURRENDER_CTX *surrender)
{
  int status;
  CMPInt base, result;

  CMP_Constructor(&result);
  CMP_Constructor(&base);
  do {
    if ((*outputLen = context->blockLen) > maxOutputLen) {
      status = AE_OUTPUT_LEN;
      break;
    }
    if ((status = CMP_OctetStringToCMPInt(input, context->blockLen, &base)) != 0)
      break;
    if ((status = context->ModExp(&base, &context->exponent, &context->modulus, &result, surrender)) != 0)
      break;
    status = CMP_CMPIntToFixedLenOctetStr(&result, (CMP_BitLengthOfCMPInt(&context->modulus) + 7) / 8, maxOutputLen, outputLen, output);
  } while (0);
  CMP_Destructor(&base);
  CMP_Destructor(&result);
  if (status == 0)
    return (0);
  return (ALG_ErrorCode(status));
}

void ALG_RSAContextDestroy(A_RSA_CTX *context)
{
  CMP_Destructor(&context->modulus);
  CMP_Destructor(&context->exponent);
  if (context->block != NULL) {
    T_memset(context->block, 0, context->blockLen);
    T_free(context->block);
  }
}

/* the errors of the big numbers (CMP_ERR_...) and others as errors of the algorithms */
int ALG_ErrorCode(int error)
{
  if (error == 0)
    return (0);
  switch (error) {
    case 262:
      return (AE_INPUT_DATA);
    case 267:
      return (AE_INPUT_DATA);
    case 100:
    case 101:
    case 500:
    case 501:
    case 503:
    case 504:
    case 507:
    case 1002:
    case 1007:
    case 1009:
    case 1010:
    case 1011:
    case 1012:
    case 1201:
    case 1202:
    case 1203:
      return (AE_INPUT_DATA);
    case 268:
      return (AE_OUTPUT_LEN);
    case 257:
    case 258:
    case 259:
    case 260:
      return (AE_INPUT_DATA);
    case 261:
      return (AE_INPUT_DATA);
    case 266:
      return (AE_INPUT_DATA);
    case 1001:
      return (AE_ALLOC);
    case 505:
    case 1008:
      return (AE_OUTPUT_LEN);
    case 256:
      return (AE_ALLOC);
    case 264:
      return (AE_INPUT_DATA);
    case 265:
      return (AE_INPUT_DATA);
    case 263:
      return (AE_MODULUS_7);
  }
  return (error);
}
