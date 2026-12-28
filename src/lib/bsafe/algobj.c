#include "bsafe.h"

static int ALGORITHM_WRAP_TYPE_TAG = 0;

int B_CreateAlgorithmObject(B_ALGORITHM_OBJ *algorithmObject)
{
  ALGORITHM_WRAP *wrap;

  if ((*algorithmObject = wrap = (ALGORITHM_WRAP *)T_malloc(sizeof(*wrap))) == NULL)
    return (BE_ALLOC);
  B_AlgorithmConstructor(&wrap->algorithm);
  wrap->typeTag = (POINTER)&ALGORITHM_WRAP_TYPE_TAG;
  wrap->self = wrap;
  return (0);
}

void B_GetExtendedErrorInfo(B_ALGORITHM_OBJ algorithmObject, ITEM *errorData, POINTER *algorithmMethod)
{
  B_EXTENDED_ERROR *error = &algorithmObject->algorithm.error;

  errorData->len = error->context.size;
  errorData->data = error->context.context;
  *algorithmMethod = error->algorithmMethod;
}

void B_ExtendedErrorDestructor(B_EXTENDED_ERROR *error)
{
  if (error != NULL)
    ResizeContextDestructor(&error->context);
}

void B_ExtendedErrorConstructor(B_EXTENDED_ERROR *error)
{
  ResizeContextConstructor(&error->context);
  error->algorithmMethod = NULL;
}

void B_DestroyAlgorithmObject(B_ALGORITHM_OBJ *algorithmObject)
{
  ALGORITHM_WRAP *wrap = *algorithmObject;

  if (AlgorithmWrapCheck(wrap) == 0) {
    wrap->self = NULL;
    B_AlgorithmDestructor(&wrap->algorithm);
    T_free((POINTER)wrap);
  }
  *algorithmObject = NULL;
}

int B_SetAlgorithmInfo(B_ALGORITHM_OBJ algorithmObject, B_INFO_TYPE infoType, POINTER info)
{
  int status;
  B_ALGORITHM_INFO_TYPE *type;

  if ((status = AlgorithmWrapCheck(algorithmObject)) != 0)
    return (status);
  if (infoType(&type) != 0)
    return (BE_KEY_OPERATION_UNKNOWN);
  return (B_AlgorithmSetInfo(&algorithmObject->algorithm, type, info));
}

int B_GetAlgorithmInfo(POINTER *info, B_ALGORITHM_OBJ algorithmObject, B_INFO_TYPE infoType)
{
  int status;
  B_ALGORITHM_INFO_TYPE *type;

  if ((status = AlgorithmWrapCheck(algorithmObject)) != 0)
    return (status);
  if (infoType(&type) != 0)
    return (BE_KEY_OPERATION_UNKNOWN);
  return (B_AlgorithmGetInfo(&algorithmObject->algorithm, info, type));
}

int AlgorithmWrapCheck(ALGORITHM_WRAP *wrap)
{
  return ((wrap == NULL || wrap->self != wrap || wrap->typeTag != (POINTER)&ALGORITHM_WRAP_TYPE_TAG) ? BE_ALGORITHM_OBJ : 0);
}

int RandomAlgorithmCheck(ALGORITHM_WRAP *wrap)
{
  if (wrap == NULL)
    return (0);
  return ((AlgorithmWrapCheck(wrap) != 0) ? BE_RANDOM_OBJ : 0);
}
