#include "bsafe.h"

static int KEY_WRAP_TYPE_TAG = 0;

int B_CreateKeyObject(B_KEY_OBJ *keyObject)
{
  KEY_WRAP *wrap;

  if ((*keyObject = wrap = (KEY_WRAP *)T_malloc(sizeof(*wrap))) == NULL)
    return (BE_ALLOC);
  B_InfoCacheConstructor(&wrap->key.cache);
  B_ExtendedErrorConstructor(&wrap->key.error);
  wrap->typeTag = (POINTER)&KEY_WRAP_TYPE_TAG;
  wrap->self = wrap;
  return (0);
}

void B_GetKeyExtendedErrorInfo(B_KEY_OBJ keyObject, ITEM *errorData, POINTER *algorithmMethod)
{
  B_EXTENDED_ERROR *error = &keyObject->key.error;

  errorData->len = error->context.size;
  errorData->data = error->context.context;
  *algorithmMethod = error->algorithmMethod;
}

void B_DestroyKeyObject(B_KEY_OBJ *keyObject)
{
  KEY_WRAP *wrap = *keyObject;

  if (wrap == NULL)
    return;
  if (KeyWrapCheck(wrap) == 0) {
    wrap->self = NULL;
    B_ExtendedErrorDestructor(&wrap->key.error);
    B_MemoryPoolDestructor(&wrap->key.cache.pool);
    T_free((POINTER)wrap);
  }
  *keyObject = NULL;
}

int B_SetKeyInfo(B_KEY_OBJ keyObject, B_INFO_TYPE infoType, POINTER info)
{
  int status;
  B_KEY_INFO_TYPE *type;

  if ((status = KeyWrapCheck(keyObject)) != 0)
    return (status);
  if (infoType(&type) == 0)
    return (BE_ALG_OPERATION_UNKNOWN);
  return (B_KeySetInfo(&keyObject->key, type, info));
}

int B_GetKeyInfo(POINTER *info, B_KEY_OBJ keyObject, B_INFO_TYPE infoType)
{
  int status;
  B_KEY_INFO_TYPE *type;

  if ((status = KeyWrapCheck(keyObject)) != 0)
    return (status);
  if (infoType(&type) == 0)
    return (BE_ALG_OPERATION_UNKNOWN);
  return (B_KeyGetInfo(&keyObject->key, info, type));
}

int KeyWrapCheck(KEY_WRAP *wrap)
{
  if (wrap == NULL)
    return (0);
  return ((wrap->self != wrap || wrap->typeTag != (POINTER)&KEY_WRAP_TYPE_TAG) ? BE_KEY_OBJ : 0);
}
