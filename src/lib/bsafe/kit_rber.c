#include "asn.h"

/* RSA public keys as X.509 public key information */

typedef struct {
  ITEM modulus;
  ITEM exponent;
} A_RSA_KEY;

static ASN_TEMPLATE RSA_PUBLIC_KEY_TEMPLATE[] = {
  {0x30, NULL, NULL, 0, NULL},
  {0x02, OldBERGetCanonicalInteger, OldBERSetNonNegativeInteger, 1, NULL},
  {0x02, OldBERGetCanonicalInteger, OldBERSetNonNegativeInteger, 2, NULL},
  {0x103, NULL, NULL, 0, NULL}
};

static unsigned char RSA_ENCRYPTION_ID[] = {0x2a, 0x86, 0x48, 0x86, 0xf7, 0x0d, 0x01, 0x01, 0x01};
static unsigned char X509_RSA_ID[] = {0x55, 0x08, 0x01, 0x01};
static ITEM X509_RSA = {X509_RSA_ID, 4};
static ITEM RSA_ENCRYPTION = {RSA_ENCRYPTION_ID, 9};

int KIT_RSAPublicBERAddInfo(B_KEY *key, ITEM *info)
{
  int status;
  A_RSA_KEY publicKey;
  ITEM encodedKey, algorithmID, parameters;
  POINTER values[3];

  if ((status = DecodePublicKeyInfo(&algorithmID, &parameters, &encodedKey, info)) != 0)
    return (status);
  if (!B_ItemEqual(&algorithmID, &RSA_ENCRYPTION) && !B_ItemEqual(&algorithmID, &X509_RSA))
    return (BE_WRONG_KEY_INFO);
  T_memset((POINTER)values, 0, sizeof(values));
  values[1] = (POINTER)&publicKey.modulus;
  values[2] = (POINTER)&publicKey.exponent;
  if ((status = _A_BSafeError(ASN_Decode(RSA_PUBLIC_KEY_TEMPLATE, 0, encodedKey.data, encodedKey.len, NULL, values))) != 0)
    return (status);
  return (KIT_RSAPublicAddInfo(key, &publicKey));
}

int KIT_RSAPublicBERMakeInfo(ITEM **info, B_KEY *key)
{
  int status;
  ITEM encodedKey, *result;
  POINTER values[3];
  A_RSA_KEY *publicKey;

  if ((status = B_KeyGetInfo(key, (POINTER *)&publicKey, &KIT_RSAPublic)) != 0)
    return (status);
  if ((status = B_MemoryPoolAlloc(&key->cache.pool, (POINTER *)info, sizeof(**info))) != 0)
    return (status);
  result = *info;
  do {
    encodedKey.data = NULL;
    T_memset((POINTER)values, 0, sizeof(values));
    values[1] = (POINTER)&publicKey->modulus;
    values[2] = (POINTER)&publicKey->exponent;
    if ((status = _A_BSafeError(ASN_EncodeAlloc(RSA_PUBLIC_KEY_TEMPLATE, 0, values, &encodedKey))) != 0)
      break;
    if ((status = EncodePublicKeyInfoAlloc(result, &RSA_ENCRYPTION, (ITEM *)ASN_NullEncoding, &encodedKey)) != 0)
      break;
    status = B_MemoryPoolAdoptData(&key->cache.pool, &result->data, result->len);
  } while (0);
  T_free(encodedKey.data);
  return (status);
}

B_KEY_INFO_TYPE KIT_RSAPublicBER = {KIT_RSAPublicBERAddInfo, KIT_RSAPublicBERMakeInfo};
