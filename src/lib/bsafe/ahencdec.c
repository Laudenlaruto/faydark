#include "bsafe.h"

static void AHEncryptDecryptDestructor(AH_HANDLER *);

#define V_TABLE(algorithm) ((AH_ENCRYPT_DECRYPT_V_TABLE *)(algorithm)->handler->vTable)

void AHEncryptDecryptConstructor(AH_HANDLER *handler, B_EXTENDED_ERROR *algorithm)
{
  handler->algorithm = algorithm;
  handler->Destructor = AHEncryptDecryptDestructor;
}

int B_AlgorithmEncryptInit(B_ALGORITHM *algorithm, B_KEY *key, B_ALGORITHM_CHOOSER chooser, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = B_AlgorithmCheckType(algorithm, AHEncryptDecryptDestructor)) != 0)
    return (status);
  algorithm->handler->choice = NULL;
  if ((status = V_TABLE(algorithm)->EncryptInit(algorithm->handler, key, chooser, surrender)) != 0)
    return (status);
  if (algorithm->handler->choice != NULL) {
    if ((status = SetDeviceName(algorithm, algorithm->handler->choice->type, 1, algorithm->handler->choice->alga, chooser)) != 0)
      return (status);
  }
  algorithm->flags |= B_FLAG_INITIALIZED;
  return (0);
}

int B_AlgorithmDecryptInit(B_ALGORITHM *algorithm, B_KEY *key, B_ALGORITHM_CHOOSER chooser, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = B_AlgorithmCheckType(algorithm, AHEncryptDecryptDestructor)) != 0)
    return (status);
  algorithm->handler->choice = NULL;
  if ((status = V_TABLE(algorithm)->DecryptInit(algorithm->handler, key, chooser, surrender)) != 0)
    return (status);
  if (algorithm->handler->choice != NULL) {
    if ((status = SetDeviceName(algorithm, algorithm->handler->choice->type, 0, algorithm->handler->choice->alga, chooser)) != 0)
      return (status);
  }
  algorithm->flags |= B_FLAG_INITIALIZED;
  return (0);
}

int B_AlgorithmEncryptUpdate(B_ALGORITHM *algorithm, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  unsigned char *partIn, unsigned int partInLen, B_ALGORITHM *random, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = B_AlgorithmCheckTypeAndInitFlag(algorithm, AHEncryptDecryptDestructor)) != 0)
    return (status);
  return (V_TABLE(algorithm)->EncryptUpdate(algorithm->handler, partOut, partOutLen, maxPartOutLen, partIn, partInLen, random, surrender));
}

int B_AlgorithmDecryptUpdate(B_ALGORITHM *algorithm, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  unsigned char *partIn, unsigned int partInLen, B_ALGORITHM *random, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = B_AlgorithmCheckTypeAndInitFlag(algorithm, AHEncryptDecryptDestructor)) != 0)
    return (status);
  return (V_TABLE(algorithm)->DecryptUpdate(algorithm->handler, partOut, partOutLen, maxPartOutLen, partIn, partInLen, random, surrender));
}

int B_AlgorithmEncryptFinal(B_ALGORITHM *algorithm, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  B_ALGORITHM *random, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = B_AlgorithmCheckTypeAndInitFlag(algorithm, AHEncryptDecryptDestructor)) != 0)
    return (status);
  return (V_TABLE(algorithm)->EncryptFinal(algorithm->handler, partOut, partOutLen, maxPartOutLen, random, surrender));
}

int B_AlgorithmDecryptFinal(B_ALGORITHM *algorithm, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  B_ALGORITHM *random, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = B_AlgorithmCheckTypeAndInitFlag(algorithm, AHEncryptDecryptDestructor)) != 0)
    return (status);
  return (V_TABLE(algorithm)->DecryptFinal(algorithm->handler, partOut, partOutLen, maxPartOutLen, random, surrender));
}

static void AHEncryptDecryptDestructor(AH_HANDLER *handler)
{
  ((AH_ENCRYPT_DECRYPT_V_TABLE *)handler->vTable)->Destructor(handler);
}
