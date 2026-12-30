#include "bsafe.h"

/* RSA keys as key information */

typedef struct {
  ITEM modulus;
  ITEM publicExponent;
  ITEM privateExponent;
  ITEM prime[2];
  ITEM primeExponent[2];
  ITEM coefficient;
} A_PKCS_RSA_PRIVATE_KEY;

typedef struct {
  ITEM modulus;
  ITEM publicExponent;
  ITEM privateExponent;
  unsigned int primeCount;
  ITEM *prime;
  ITEM *primeExponent;
  ITEM *coefficient;
} A_PKCS_RSA_MULTI_PRIME_PRIVATE_KEY;

typedef struct {
  ITEM modulus;
  ITEM exponent;
} A_RSA_KEY;

int AllocAndCopyIntegerItems(POINTER, POINTER, POINTER, ITEM **, unsigned int, B_KEY *);
int KIT_PKCS_RSAMultiPrimeAddInfo(B_KEY *, A_PKCS_RSA_MULTI_PRIME_PRIVATE_KEY *);

int KI_PKCS_RSAPrivate(B_KEY_INFO_TYPE **infoType)
{
  *infoType = &KIT_PKCS_RSAPrivate;
  return (1);
}

int KI_PKCS_RSAMultiPrimePrivate(B_KEY_INFO_TYPE **infoType)
{
  *infoType = &KIT_PKCS_RSAMultiPrimePrivate;
  return (1);
}

int KIT_PKCS_RSAPrivateAddInfo(B_KEY *key, A_PKCS_RSA_PRIVATE_KEY *info)
{
  A_PKCS_RSA_MULTI_PRIME_PRIVATE_KEY multiPrime;
  ITEM *prime = info->prime, *primeExponent = info->primeExponent, *coefficient = &info->coefficient;

  multiPrime.modulus.data = info->modulus.data;
  multiPrime.modulus.len = info->modulus.len;
  multiPrime.publicExponent.data = info->publicExponent.data;
  multiPrime.publicExponent.len = info->publicExponent.len;
  multiPrime.privateExponent.data = info->privateExponent.data;
  multiPrime.privateExponent.len = info->privateExponent.len;
  multiPrime.primeCount = 2;
  multiPrime.prime = prime;
  multiPrime.primeExponent = primeExponent;
  multiPrime.coefficient = coefficient;
  return (KIT_PKCS_RSAMultiPrimeAddInfo(key, &multiPrime));
}

int KIT_PKCS_RSAPrivateMakeInfo(A_PKCS_RSA_PRIVATE_KEY **info, B_KEY *key)
{
  int status;
  A_PKCS_RSA_MULTI_PRIME_PRIVATE_KEY *multiPrime;
  A_PKCS_RSA_PRIVATE_KEY *result;

  if ((status = B_KeyGetInfo(key, (POINTER *)&multiPrime, &KIT_PKCS_RSAMultiPrimePrivate)) != 0)
    return (status);
  if (multiPrime->primeCount != 2)
    return (BE_KEY_INFO);
  if ((status = B_MemoryPoolAlloc(&key->cache.pool, (POINTER *)info, sizeof(**info))) != 0)
    return (status);
  result = *info;
  result->modulus.data = multiPrime->modulus.data;
  result->modulus.len = multiPrime->modulus.len;
  result->publicExponent.data = multiPrime->publicExponent.data;
  result->publicExponent.len = multiPrime->publicExponent.len;
  result->privateExponent.data = multiPrime->privateExponent.data;
  result->privateExponent.len = multiPrime->privateExponent.len;
  result->prime[0].data = multiPrime->prime[0].data;
  result->prime[0].len = multiPrime->prime[0].len;
  result->prime[1].data = multiPrime->prime[1].data;
  result->prime[1].len = multiPrime->prime[1].len;
  result->primeExponent[0].data = multiPrime->primeExponent[0].data;
  result->primeExponent[0].len = multiPrime->primeExponent[0].len;
  result->primeExponent[1].data = multiPrime->primeExponent[1].data;
  result->primeExponent[1].len = multiPrime->primeExponent[1].len;
  result->coefficient.data = multiPrime->coefficient[0].data;
  result->coefficient.len = multiPrime->coefficient[0].len;
  return (0);
}

int KIT_PKCS_RSAMultiPrimeMakeInfo()
{
  return (BE_KEY_INFO);
}

B_KEY_INFO_TYPE KIT_PKCS_RSAPrivate = {KIT_PKCS_RSAPrivateAddInfo, KIT_PKCS_RSAPrivateMakeInfo};

B_KEY_INFO_TYPE KIT_PKCS_RSAMultiPrimePrivate = {KIT_PKCS_RSAMultiPrimeAddInfo, KIT_PKCS_RSAMultiPrimeMakeInfo};

int KI_RSAPublicBER(B_KEY_INFO_TYPE **infoType)
{
  *infoType = &KIT_RSAPublicBER;
  return (1);
}

int KI_RSAPublic(B_KEY_INFO_TYPE **infoType)
{
  *infoType = &KIT_RSAPublic;
  return (1);
}

int KIT_RSAPublicAddInfo(B_KEY *key, A_RSA_KEY *info)
{
  int status;
  A_RSA_KEY *result;
  A_RSA_KEY items;
  ITEM *list[2];

  if ((status = B_MemoryPoolAlloc(&key->cache.pool, (POINTER *)&result, sizeof(*result))) != 0)
    return (status);
  list[0] = &items.modulus;
  list[1] = &items.exponent;
  if ((status = AllocAndCopyIntegerItems((POINTER)result, (POINTER)info, (POINTER)&items, list, 2, key)) != 0)
    return (status);
  return (B_InfoCacheAddInfo(&key->cache, &KIT_RSAPublic, (POINTER)result));
}

int KIT_RSAPublicMakeInfo(A_RSA_KEY **info, B_KEY *key)
{
  int status;
  A_PKCS_RSA_MULTI_PRIME_PRIVATE_KEY *privateKey;
  A_RSA_KEY *result;

  if ((status = B_KeyGetInfo(key, (POINTER *)&privateKey, &KIT_PKCS_RSAMultiPrimePrivate)) != 0)
    return (status);
  if ((status = B_MemoryPoolAlloc(&key->cache.pool, (POINTER *)info, sizeof(**info))) != 0)
    return (status);
  result = *info;
  result->modulus.data = privateKey->modulus.data;
  result->modulus.len = privateKey->modulus.len;
  result->exponent.data = privateKey->publicExponent.data;
  result->exponent.len = privateKey->publicExponent.len;
  return (0);
}
