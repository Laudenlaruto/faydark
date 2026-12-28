#include "bsafe.h"

/* PKCS #1 blocks for a public key: type 2 (0, 2, random bytes other than 0, 0, the data) to encrypt, type 1 (0, 1, 0xff..., 0, the data) to decrypt */

static AH_RSA_PADDING PKCS_PUBLIC_PADDING;

AH_RSA_ENCRYPTION *AH_RSAEncrypPublicConstructor(AH_RSA_ENCRYPTION *handler, B_EXTENDED_ERROR *algorithm)
{
  if (handler == NULL) {
    if ((handler = (AH_RSA_ENCRYPTION *)T_malloc(sizeof(*handler))) == NULL)
      return (NULL);
  }
  AH_RSAEncryptionConstructor1(handler, algorithm, &AIT_RSAPublic);
  handler->paddingMethod = &PKCS_PUBLIC_PADDING;
  return (handler);
}

static int EncodeBlockType2(AH_RSA_ENCRYPTION *handler, B_ALGORITHM *random, A_SURRENDER_CTX *surrender)
{
  int status;
  unsigned int i, padLen;
  unsigned char byte;

  if (handler->blockLen < handler->inputLen + 3)
    return (BE_INPUT_LEN);
  padLen = handler->blockLen - handler->inputLen - 3;
  T_memmove(handler->block + padLen + 3, handler->block, handler->inputLen);
  handler->block[0] = 0;
  handler->block[1] = 2;
  for (i = 2; i < padLen + 2; i++) {
    do {
      if ((status = B_AlgorithmGenerateRandomBytes(random, &byte, 1, surrender)) != 0)
        return (status);
    } while (byte == 0);
    handler->block[i] = byte;
  }
  handler->block[padLen + 2] = 0;
  return (0);
}

static int DecodeBlockType1(AH_RSA_ENCRYPTION *handler, ITEM *data, unsigned int blockLen)
{
  unsigned int i;

  if (handler->block[0] != 0 || handler->block[1] != 1)
    return (BE_INPUT_DATA);
  for (i = 2; i < blockLen && handler->block[i] == 0xff; i++)
    ;
  i++;
  if (i > blockLen || handler->block[i - 1] != 0)
    return (BE_INPUT_DATA);
  data->len = blockLen - i;
  data->data = handler->block + i;
  return (0);
}

static AH_RSA_PADDING PKCS_PUBLIC_PADDING = {EncodeBlockType2, DecodeBlockType1};
