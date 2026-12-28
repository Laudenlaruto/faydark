#include "bsafe.h"

int B_KeySetInfo(B_KEY *key, B_KEY_INFO_TYPE *infoType, POINTER info)
{
  if (key == NULL)
    return (BE_KEY_OBJ);
  if (key->cache.count != 0)
    return (BE_KEY_ALREADY_SET);
  return (infoType->AddInfo(key, info));
}

int B_KeyGetInfo(B_KEY *key, POINTER *info, B_KEY_INFO_TYPE *infoType)
{
  int status;

  if (key == NULL)
    return (BE_KEY_OBJ);
  if (key->cache.count == 0)
    return (BE_KEY_NOT_SET);
  if (B_InfoCacheFindInfo(&key->cache, info, infoType) == 0)
    return (0);
  if ((status = infoType->MakeInfo(info, key)) != 0)
    return (status);
  return (B_InfoCacheAddInfo(&key->cache, infoType, *info));
}

int B_KeyAddItemInfo(B_KEY *key, unsigned char *data, unsigned int len)
{
  int status;
  ITEM *item;

  if ((status = B_MemoryPoolAlloc(&key->cache.pool, (POINTER *)&item, sizeof(*item))) != 0)
    return (status);
  item->data = data;
  item->len = len;
  return (B_InfoCacheAddInfo(&key->cache, &KITItem, (POINTER)item));
}

unsigned int B_IntegerBits(unsigned char *integer, unsigned int integerLen)
{
  unsigned char mask, byte;
  unsigned int bytes, bits;

  for (bytes = 0; bytes < integerLen && integer[bytes] == 0; bytes++)
    ;
  if (bytes == integerLen)
    return (0);
  byte = integer[bytes++];
  for (bits = 8, mask = 0x80; (byte & mask) == 0; bits--, mask >>= 1)
    ;
  return (8 * (integerLen - bytes) + bits);
}
