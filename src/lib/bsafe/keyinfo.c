#include "asn.h"

/* X.509 public key information and PKCS #8 private key information around a key */

static ASN_TEMPLATE PUBLIC_KEY_INFO_TEMPLATE[] = {
  {0x30, NULL, NULL, 0, NULL},
  {0x30, NULL, NULL, 0, NULL},
  {0x06, OldBERGetContents, OldBERSetContents, 1, NULL},
  {0x302, NULL, NULL, 2, NULL},
  {0x103, NULL, NULL, 0, NULL},
  {0x03, OldBERGetBitString, OldBERSetBitString, 3, NULL},
  {0x103, NULL, NULL, 0, NULL}
};

static UINT2 PRIVATE_KEY_INFO_VERSION = 0;

static ASN_TEMPLATE PRIVATE_KEY_INFO_TEMPLATE[] = {
  {0x30, NULL, NULL, 0, NULL},
  {0x02, OldBERConstrainUINT2, OldBERSetUINT2, 1, NULL},
  {0x30, NULL, NULL, 0, NULL},
  {0x06, OldBERGetContents, OldBERSetContents, 2, NULL},
  {0x302, NULL, NULL, 3, NULL},
  {0x103, NULL, NULL, 0, NULL},
  {0x04, OldBERGetContents, OldBERSetContents, 4, NULL},
  {0x12a0, NULL, NULL, 0, NULL},
  {0x103, NULL, NULL, 0, NULL},
  {0x103, NULL, NULL, 0, NULL}
};

int DecodePublicKeyInfo(ITEM *algorithmID, ITEM *parameters, ITEM *key, ITEM *encoding)
{
  int status;
  ASN_BIT_STRING bits;
  POINTER values[4];

  T_memset((POINTER)values, 0, sizeof(values));
  values[1] = (POINTER)algorithmID;
  values[2] = (POINTER)parameters;
  values[3] = (POINTER)&bits;
  if ((status = _A_BSafeError(ASN_Decode(PUBLIC_KEY_INFO_TEMPLATE, 0, encoding->data, encoding->len, NULL, values))) != 0)
    return (status);
  if (bits.unusedBits != 0)
    return (BE_INPUT_DATA);
  key->data = bits.data;
  key->len = bits.len;
  return (0);
}

int DecodePrivateKeyInfo(ITEM *algorithmID, ITEM *parameters, ITEM *key, ITEM *encoding)
{
  POINTER values[5];

  T_memset((POINTER)values, 0, sizeof(values));
  values[1] = (POINTER)&PRIVATE_KEY_INFO_VERSION;
  values[2] = (POINTER)algorithmID;
  values[3] = (POINTER)parameters;
  values[4] = (POINTER)key;
  return (_A_BSafeError(ASN_Decode(PRIVATE_KEY_INFO_TEMPLATE, 0, encoding->data, encoding->len, NULL, values)));
}

int EncodePublicKeyInfoAlloc(ITEM *encoding, ITEM *algorithmID, ITEM *parameters, ITEM *key)
{
  ASN_BIT_STRING bits;
  POINTER values[4];

  T_memset((POINTER)values, 0, sizeof(values));
  values[1] = (POINTER)algorithmID;
  values[2] = (POINTER)parameters;
  bits.data = key->data;
  bits.len = key->len;
  bits.unusedBits = 0;
  values[3] = (POINTER)&bits;
  return (_A_BSafeError(ASN_EncodeAlloc(PUBLIC_KEY_INFO_TEMPLATE, 0, values, encoding)));
}

int EncodePrivateKeyInfoAlloc(ITEM *encoding, ITEM *algorithmID, ITEM *parameters, ITEM *key)
{
  POINTER values[5];

  T_memset((POINTER)values, 0, sizeof(values));
  values[1] = (POINTER)&PRIVATE_KEY_INFO_VERSION;
  values[2] = (POINTER)algorithmID;
  values[3] = (POINTER)parameters;
  values[4] = (POINTER)key;
  return (_A_BSafeError(ASN_EncodeAlloc(PRIVATE_KEY_INFO_TEMPLATE, 0, values, encoding)));
}
