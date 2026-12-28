#include "bsafe.h"

void B_AlgorithmConstructor(B_ALGORITHM *algorithm)
{
  B_InfoCacheConstructor(&algorithm->cache);
  B_ExtendedErrorConstructor(&algorithm->error);
  T_memset((POINTER)&algorithm->handler, 0, sizeof(algorithm->handler) + sizeof(algorithm->flags));
}

void B_AlgorithmDestructor(B_ALGORITHM *algorithm)
{
  B_ExtendedErrorDestructor(&algorithm->error);
  if (algorithm->handler != NULL) {
    algorithm->handler->Destructor(algorithm->handler);
    T_free((POINTER)algorithm->handler);
  }
  B_MemoryPoolDestructor(&algorithm->cache.pool);
}

int B_AlgorithmCheckType(B_ALGORITHM *algorithm, void (*type)())
{
  if (algorithm->handler == NULL)
    return (BE_ALGORITHM_NOT_SET);
  if (algorithm->handler->Destructor != type)
    return (BE_ALG_OPERATION_UNKNOWN);
  return (0);
}

int B_AlgorithmCheckTypeAndInitFlag(B_ALGORITHM *algorithm, void (*type)())
{
  int status;

  if ((status = B_AlgorithmCheckType(algorithm, type)) != 0)
    return (status);
  if (!(algorithm->flags & B_FLAG_INITIALIZED))
    return (BE_ALGORITHM_NOT_INITIALIZED);
  return (0);
}

int B_AlgorithmSetInfo(B_ALGORITHM *algorithm, B_ALGORITHM_INFO_TYPE *infoType, POINTER info)
{
  int status;

  if (algorithm->cache.count != 0 && !((algorithm->flags & B_FLAG_CBC_IV8) && infoType == &AIT_CBC_IV8) &&
      !((algorithm->flags & B_FLAG_EC_TABLE) && infoType == &AIT_ECAcceleratorTable) &&
      !((algorithm->flags & B_FLAG_RESET_IV) && infoType == &AIT_RESET_IV))
    return (BE_ALGORITHM_ALREADY_SET);
  if ((status = infoType->vTable->AddInfo(infoType, algorithm, info)) != 0)
    return (status);
  if (infoType->vTable->NewHandler != NULL) {
    if ((algorithm->handler = infoType->vTable->NewHandler(infoType, algorithm)) == NULL)
      return (BE_ALLOC);
  }
  return (0);
}

int B_AlgorithmGetInfo(B_ALGORITHM *algorithm, POINTER *info, B_ALGORITHM_INFO_TYPE *infoType)
{
  int status;

  if (algorithm->cache.count == 0)
    return (BE_ALGORITHM_NOT_SET);
  if (B_InfoCacheFindInfo(&algorithm->cache, info, infoType) == 0)
    return (0);
  if ((status = infoType->vTable->MakeInfo(infoType, info, algorithm)) != 0)
    return (status);
  return (B_InfoCacheAddInfo(&algorithm->cache, infoType, *info));
}
