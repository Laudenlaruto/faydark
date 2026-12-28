#include "bsafe.h"

/* RSA as an algorithm method: the raw operation, for encryption and decryption alike */

typedef struct {
  unsigned char alg[36];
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
