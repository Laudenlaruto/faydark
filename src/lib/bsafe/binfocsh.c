#include "bsafe.h"

void B_InfoCacheConstructor(B_INFO_CACHE *infoCache)
{
  B_MemoryPoolConstructor(&infoCache->pool);
  T_memset((POINTER)&infoCache->count, 0, sizeof(infoCache->count) + sizeof(infoCache->list));
}

int B_InfoCacheAddInfo(B_INFO_CACHE *infoCache, void *infoType, POINTER info)
{
  int status;

  if ((status = B_MemoryPoolRealloc(&infoCache->pool, (POINTER *)&infoCache->list, (infoCache->count + 1) * sizeof(B_INFO))) != 0)
    return (status);
  infoCache->list[infoCache->count].type = infoType;
  infoCache->list[infoCache->count].info = info;
  infoCache->count++;
  return (0);
}

int B_InfoCacheFindInfo(B_INFO_CACHE *infoCache, POINTER *info, void *infoType)
{
  unsigned int i;

  for (i = 0; i < infoCache->count; i++) {
    if (infoCache->list[i].type == infoType) {
      *info = infoCache->list[i].info;
      return (0);
    }
  }
  return (BE_NOT_SUPPORTED);
}

void B_InfoCacheReset(B_INFO_CACHE *infoCache)
{
  B_MemoryPoolReset(&infoCache->pool);
  T_memset((POINTER)&infoCache->count, 0, sizeof(infoCache->count) + sizeof(infoCache->list));
}
