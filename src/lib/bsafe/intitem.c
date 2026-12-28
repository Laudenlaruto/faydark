#include "bsafe.h"

unsigned int A_IntegerBits(unsigned char *integer, unsigned int integerLen)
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

/* copies the integers of a structure without their leading zeros; items[i] is a member of the structure "base" */
int AllocAndCopyIntegerItems(POINTER destination, POINTER source, POINTER base, ITEM **items, unsigned int count, B_MEMORY_POOL *pool)
{
  int status;
  unsigned int i, offset;
  ITEM item, *output;

  for (i = 0; i < count; i++) {
    offset = (POINTER)items[i] - base;
    item = *(ITEM *)(source + offset);
    output = (ITEM *)(destination + offset);
    while (item.len != 0 && *item.data == 0) {
      item.len--;
      item.data++;
    }
    output->len = item.len;
    if ((status = B_MemoryPoolAllocAndCopy(pool, &output->data, item.data, item.len)) != 0)
      return (status);
  }
  return (0);
}
