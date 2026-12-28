#include "bsafe.h"

/* RSA as an algorithm method: the raw operation, for encryption and decryption alike */

typedef struct {
  unsigned int blockLen;
  unsigned char alg[32];
  int (*modularOperations[7])();
} RSA_METHOD_CTX;

int ALG_RSAInit(RSA_METHOD_CTX *, ITEM *);
int ALG_RSAUpdate();
int ALG_RSAFinal();
void ALG_RSAContextDestroy();
void A_SetModularOperations();

static int RSAQuery(unsigned int *contextLen, ITEM *key, POINTER params)
{
  if (A_IntegerBits(key->data, key->len) > 2048)
    return (AE_MODULUS_7);
  *contextLen = sizeof(RSA_METHOD_CTX);
  return (0);
}

static int RSAInit(RSA_METHOD_CTX *context, ITEM *key, POINTER params)
{
  A_SetModularOperations(context->modularOperations, 0, 0, 0, 0, 0, 0, 0);
  return (ALG_RSAInit(context, key));
}

static int RSAUpdate(RSA_METHOD_CTX *context, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  unsigned char *partIn, unsigned int partInLen, A_SURRENDER_CTX *surrender)
{
  return (ALG_RSAUpdate(context, partOut, partOutLen, maxPartOutLen, partIn, partInLen, surrender));
}

static int RSAFinal(RSA_METHOD_CTX *context, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen)
{
  *partOutLen = 0;
  return (ALG_RSAFinal(context));
}

static int RSAGetMaxOutputLen(RSA_METHOD_CTX *context, unsigned int *outputLen, unsigned int inputLen)
{
  if (inputLen % context->blockLen != 0)
    inputLen += context->blockLen - inputLen % context->blockLen;
  *outputLen = inputLen;
  return (0);
}

static int RSAGetBlockLen(RSA_METHOD_CTX *context, unsigned int *blockLen)
{
  *blockLen = context->blockLen;
  return (0);
}

static int RSASetContextDestructor(RESIZE_CONTEXT *context)
{
  context->Destructor = ALG_RSAContextDestroy;
  return (0);
}

static ALGA_ENCRYPT RSA_ALGA = {
  RSAQuery, RSAInit, RSAUpdate, RSAFinal, RSAGetMaxOutputLen, RSAGetBlockLen, RSASetContextDestructor
};

B_ALGORITHM_METHOD AM_RSA_DECRYPT = {&AIT_RSAPublic, 0, &KIT_RSAPublic, &RSA_ALGA};

B_ALGORITHM_METHOD AM_RSA_ENCRYPT = {&AIT_RSAPublic, 1, &KIT_RSAPublic, &RSA_ALGA};
