#include "bsafe.h"

/* Key info types: KI_<name> gives the type; its table says how a key is made from the information, and the information from a key */

int KI_24Byte(B_KEY_INFO_TYPE **infoType)
{
  *infoType = &KIT_24Byte;
  return (1);
}

int KIT_24ByteAddInfo(B_KEY *key, POINTER info)
{
  int status;
  unsigned char *data;

  if ((status = B_MemoryPoolAllocAndCopy(&key->cache.pool, &data, info, 24)) != 0)
    return (status);
  if ((status = B_KeyAddItemInfo(key, data, 24)) != 0)
    return (status);
  return (B_InfoCacheAddInfo(&key->cache, &KIT_24Byte, data));
}

int KIT_24ByteMakeInfo(POINTER *info, B_KEY *key)
{
  int status;
  ITEM *item;

  if ((status = B_KeyGetInfo(key, (POINTER *)&item, &KITItem)) != 0)
    return (status);
  if (item->len != 24)
    return (BE_WRONG_KEY_INFO);
  *info = item->data;
  return (0);
}

B_KEY_INFO_TYPE KIT_24Byte = {KIT_24ByteAddInfo, KIT_24ByteMakeInfo};

int KI_8Byte(B_KEY_INFO_TYPE **infoType)
{
  *infoType = &KIT_8Byte;
  return (1);
}

int KIT_8ByteAddInfo(B_KEY *key, POINTER info)
{
  int status;
  unsigned char *data;

  if ((status = B_MemoryPoolAllocAndCopy(&key->cache.pool, &data, info, 8)) != 0)
    return (status);
  if ((status = B_KeyAddItemInfo(key, data, 8)) != 0)
    return (status);
  return (B_InfoCacheAddInfo(&key->cache, &KIT_8Byte, data));
}

int KIT_8ByteMakeInfo(POINTER *info, B_KEY *key)
{
  int status;
  ITEM *item;

  if ((status = B_KeyGetInfo(key, (POINTER *)&item, &KITItem)) != 0)
    return (status);
  if (item->len != 8)
    return (BE_WRONG_KEY_INFO);
  *info = item->data;
  return (0);
}

B_KEY_INFO_TYPE KIT_8Byte = {KIT_8ByteAddInfo, KIT_8ByteMakeInfo};

int KI_DES8(B_KEY_INFO_TYPE **infoType)
{
  *infoType = &KIT_DES8;
  return (1);
}

int KIT_DES8AddInfo(B_KEY *key, POINTER info)
{
  int status;
  unsigned char *data;

  if ((status = B_MemoryPoolAllocAndCopy(&key->cache.pool, &data, info, 8)) != 0)
    return (status);
  SetDESParity(data);
  if ((status = B_KeyAddItemInfo(key, data, 8)) != 0)
    return (status);
  return (B_InfoCacheAddInfo(&key->cache, &KIT_DES8, data));
}

int KIT_DES8MakeInfo(POINTER *info, B_KEY *key)
{
  int status;

  if ((status = B_KeyGetInfo(key, info, &KIT_8Byte)) != 0)
    return (status);
  return (CheckDESParity(*info));
}

B_KEY_INFO_TYPE KIT_DES8 = {KIT_DES8AddInfo, KIT_DES8MakeInfo};

int KI_Item(B_KEY_INFO_TYPE **infoType)
{
  *infoType = &KITItem;
  return (1);
}

int KITItemAddInfo(B_KEY *key, ITEM *info)
{
  int status;
  unsigned char *data;

  if ((status = B_MemoryPoolAllocAndCopy(&key->cache.pool, &data, info->data, info->len)) != 0)
    return (status);
  return (B_KeyAddItemInfo(key, data, info->len));
}

B_KEY_INFO_TYPE KITItem = {KITItemAddInfo, B_KeyInfoTypeMakeError};

int B_KeyInfoTypeMakeError()
{
  return (BE_WRONG_KEY_INFO);
}
