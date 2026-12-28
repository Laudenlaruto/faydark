#include "bsafe.h"

int B_EncryptInit(B_ALGORITHM_OBJ algorithmObject, B_KEY_OBJ keyObject, B_ALGORITHM_CHOOSER chooser, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = AlgorithmWrapCheck(algorithmObject)) != 0)
    return (status);
  if ((status = KeyWrapCheck(keyObject)) != 0)
    return (status);
  return (B_AlgorithmEncryptInit(&algorithmObject->algorithm, &keyObject->key, chooser, surrender));
}

int B_EncryptUpdate(B_ALGORITHM_OBJ algorithmObject, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  unsigned char *partIn, unsigned int partInLen, B_ALGORITHM_OBJ randomAlgorithm, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = AlgorithmWrapCheck(algorithmObject)) != 0)
    return (status);
  if ((status = RandomAlgorithmCheck(randomAlgorithm)) != 0)
    return (status);
  return (B_AlgorithmEncryptUpdate(&algorithmObject->algorithm, partOut, partOutLen, maxPartOutLen, partIn, partInLen,
    &randomAlgorithm->algorithm, surrender));
}

int B_EncryptFinal(B_ALGORITHM_OBJ algorithmObject, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  B_ALGORITHM_OBJ randomAlgorithm, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = AlgorithmWrapCheck(algorithmObject)) != 0)
    return (status);
  if ((status = RandomAlgorithmCheck(randomAlgorithm)) != 0)
    return (status);
  return (B_AlgorithmEncryptFinal(&algorithmObject->algorithm, partOut, partOutLen, maxPartOutLen, &randomAlgorithm->algorithm, surrender));
}

int B_DecryptInit(B_ALGORITHM_OBJ algorithmObject, B_KEY_OBJ keyObject, B_ALGORITHM_CHOOSER chooser, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = AlgorithmWrapCheck(algorithmObject)) != 0)
    return (status);
  if ((status = KeyWrapCheck(keyObject)) != 0)
    return (status);
  return (B_AlgorithmDecryptInit(&algorithmObject->algorithm, &keyObject->key, chooser, surrender));
}

int B_DecryptUpdate(B_ALGORITHM_OBJ algorithmObject, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  unsigned char *partIn, unsigned int partInLen, B_ALGORITHM_OBJ randomAlgorithm, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = AlgorithmWrapCheck(algorithmObject)) != 0)
    return (status);
  if ((status = RandomAlgorithmCheck(randomAlgorithm)) != 0)
    return (status);
  return (B_AlgorithmDecryptUpdate(&algorithmObject->algorithm, partOut, partOutLen, maxPartOutLen, partIn, partInLen,
    &randomAlgorithm->algorithm, surrender));
}

int B_DecryptFinal(B_ALGORITHM_OBJ algorithmObject, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  B_ALGORITHM_OBJ randomAlgorithm, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = AlgorithmWrapCheck(algorithmObject)) != 0)
    return (status);
  if ((status = RandomAlgorithmCheck(randomAlgorithm)) != 0)
    return (status);
  return (B_AlgorithmDecryptFinal(&algorithmObject->algorithm, partOut, partOutLen, maxPartOutLen, &randomAlgorithm->algorithm, surrender));
}
