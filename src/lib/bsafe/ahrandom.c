#include "bsafe.h"

static void AHRandomDestructor(AH_HANDLER *);

#define V_TABLE(algorithm) ((AH_RANDOM_V_TABLE *)(algorithm)->handler->vTable)

void AHRandomConstructor(AH_HANDLER *handler, B_EXTENDED_ERROR *algorithm)
{
  handler->algorithm = algorithm;
  handler->Destructor = AHRandomDestructor;
}

int B_AlgorithmRandomInit(B_ALGORITHM *algorithm, B_ALGORITHM_CHOOSER chooser, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = B_AlgorithmCheckType(algorithm, AHRandomDestructor)) != 0)
    return (status);
  if ((status = V_TABLE(algorithm)->RandomInit(algorithm->handler, chooser, surrender)) != 0)
    return (status);
  algorithm->flags |= B_FLAG_INITIALIZED;
  return (0);
}

int B_AlgorithmRandomUpdate(B_ALGORITHM *algorithm, unsigned char *input, unsigned int inputLen, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = B_AlgorithmCheckTypeAndInitFlag(algorithm, AHRandomDestructor)) != 0) {
    if (status == BE_ALGORITHM_NOT_INITIALIZED)
      return (BE_RANDOM_NOT_INITIALIZED);
    return (status);
  }
  return (V_TABLE(algorithm)->RandomUpdate(algorithm->handler, input, inputLen, surrender));
}

int B_AlgorithmGenerateRandomBytes(B_ALGORITHM *algorithm, unsigned char *output, unsigned int outputLen, A_SURRENDER_CTX *surrender)
{
  int status;

  if (algorithm == NULL)
    return (BE_RANDOM_OBJ);
  if ((status = B_AlgorithmCheckTypeAndInitFlag(algorithm, AHRandomDestructor)) != 0) {
    if (status == BE_ALGORITHM_NOT_INITIALIZED)
      return (BE_RANDOM_NOT_INITIALIZED);
    return (status);
  }
  return (V_TABLE(algorithm)->GenerateRandomBytes(algorithm->handler, output, outputLen, surrender));
}

static void AHRandomDestructor(AH_HANDLER *handler)
{
  ((AH_RANDOM_V_TABLE *)handler->vTable)->Destructor(handler);
}
