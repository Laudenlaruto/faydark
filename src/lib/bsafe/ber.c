#include "asn.h"

/* Decoding of the contents of one element and encoding of it, by type of the value */

int BERDecodeItem(ASN_DECODE_CTX *context, ITEM *value)
{
  *value = context->contents;
  return (0);
}

int DEREncodeItem(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, ITEM *value)
{
  if (value == NULL || value->data == NULL)
    return (0);
  return (ASN_AddElement(context, tag, level, value->data, value->len));
}

int BERDecodeBitString(ASN_DECODE_CTX *context, ASN_BIT_STRING *value)
{
  if (context->contents.data[0] >= 8)
    return (ASN_ERR_ENCODING);
  if (context->contents.data[0] != 0 && context->contents.len < 2)
    return (ASN_ERR_ENCODING);
  if (context->contents.len == 1) {
    value->data = NULL;
    value->len = 0;
    value->unusedBits = 0;
  }
  else {
    value->data = context->contents.data + 1;
    value->len = context->contents.len - 1;
    value->unusedBits = context->contents.data[0];
  }
  return (0);
}

int BERDecodeUint2(ASN_DECODE_CTX *context, UINT2 *value)
{
  int status;
  ITEM item;
  unsigned char bytes[2];

  item.data = bytes;
  item.len = 2;
  if ((status = BERDecodeUnsignedInt(context, &item)) != 0)
    return (status);
  *value = (UINT2)((bytes[0] << 8) | bytes[1]);
  return (0);
}

int DEREncodeUint2(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, UINT2 *value)
{
  ITEM item;
  unsigned char bytes[2];

  if (value == NULL)
    return (0);
  bytes[1] = (unsigned char)*value;
  bytes[0] = (unsigned char)(*value >> 8);
  item.data = bytes;
  item.len = 2;
  return (DEREncodeUnsignedInt(context, tag, level, &item));
}

int BERDecodeUint(ASN_DECODE_CTX *context, unsigned int *value)
{
  int status;
  ITEM item;
  unsigned char bytes[4];
  unsigned int i, result;

  item.data = bytes;
  item.len = 4;
  if ((status = BERDecodeUnsignedInt(context, &item)) != 0) {
    return (status);
  }
  *value = 0;
  for (i = 0; i < 4; i++)
    *value |= (unsigned int)bytes[i] << (8 * (3 - i));
  return (0);
}

int DEREncodeUint(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, unsigned int *value)
{
  ITEM item;
  unsigned char bytes[4];
  unsigned int i, number;

  if (value == NULL)
    return (0);
  number = *value;
  for (i = 0; i < 4; i++)
    bytes[i] = (unsigned char)(number >> (8 * (3 - i)));
  item.data = bytes;
  item.len = 4;
  return (DEREncodeUnsignedInt(context, tag, level, &item));
}

int BERConstraintUint2(ASN_DECODE_CTX *context, UINT2 *wanted)
{
  int status;
  UINT2 value;

  if ((status = BERDecodeUint2(context, &value)) != 0)
    return (status);
  if (value != *wanted)
    return (ASN_ERR_ENCODING);
  return (0);
}

int BERDecodeUint4(ASN_DECODE_CTX *context, UINT4 *value)
{
  int status;
  unsigned char bytes[4];
  ITEM item;

  item.data = bytes;
  item.len = 4;
  if ((status = BERDecodeUnsignedInt(context, &item)) != 0)
    return (status);
  *value = ((UINT4)bytes[0] << 24) + ((UINT4)bytes[1] << 16) + ((UINT4)bytes[2] << 8) + (UINT4)bytes[3];
  return (0);
}

int DEREncodeUint4(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, UINT4 *value)
{
  ITEM item;
  unsigned char bytes[4];
  UINT4 number;

  if (value == NULL)
    return (0);
  number = *value;
  bytes[3] = (unsigned char)number;
  number >>= 8;
  bytes[2] = (unsigned char)number;
  number >>= 8;
  bytes[1] = (unsigned char)number;
  number >>= 8;
  bytes[0] = (unsigned char)number;
  item.data = bytes;
  item.len = 4;
  return (DEREncodeUnsignedInt(context, tag, level, &item));
}

int BERDecodeUnsignedInt(ASN_DECODE_CTX *context, ITEM *value)
{
  int status;
  ITEM item;
  unsigned int zeros;

  if ((status = BERDecodeUnsignedIntPointer(context, &item)) != 0)
    return (status);
  if (item.len > value->len)
    return (ASN_ERR_ENCODING);
  zeros = value->len - item.len;
  T_memset(value->data, 0, zeros);
  T_memcpy(value->data + zeros, item.data, item.len);
  return (0);
}

int BERDecodeUnsignedIntPointer(ASN_DECODE_CTX *context, ITEM *value)
{
  *value = context->contents;
  if (value->len == 0 || (value->data[0] & 0x80))
    return (ASN_ERR_ENCODING);
  while (value->len != 0 && value->data[0] == 0) {
    value->data++;
    value->len--;
  }
  return (0);
}

static unsigned char ZERO_BYTE = 0;

int DEREncodeUnsignedInt(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, ITEM *value)
{
  int status;
  ITEM item;

  item = *value;
  while (item.len != 0 && item.data[0] == 0) {
    item.len--;
    item.data++;
  }
  if (item.len == 0 || (item.data[0] & 0x80)) {
    if ((status = ASN_AddElement(context, tag | ASN_FLAG_MORE, level, &ZERO_BYTE, 1)) != 0)
      return (status);
  }
  return (ASN_AddElement(context, tag, level, item.data, item.len));
}

int DEREncodeFull(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, ITEM *value)
{
  return (ASN_AddElement(context, ASN_TAG_ENCODING, level, value->data, value->len));
}

int BERDecodeSequence(ASN_DECODE_CTX *context, ITEM *value)
{
  return (ASN_EncodeAnyAlloc(ASN_TAG_SEQUENCE, context->contents.data, context->contents.len, &value->data, &value->len));
}

int DEREncodeSequence(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, ITEM *value)
{
  int status;
  ITEM contents;

  if (value == NULL || value->data == NULL)
    return (0);
  if ((status = ASN_DecodeAny(ASN_TAG_SEQUENCE, value->data, value->len, &contents)) != 0)
    return (status);
  return (ASN_AddElement(context, tag, level, contents.data, contents.len));
}

typedef struct {
  int present;
  int value;
} OPTIONAL_VALUE;

int BERDecodeOptionalInt(ASN_DECODE_CTX *context, OPTIONAL_VALUE *value)
{
  value->present = 1;
  return (BERDecodeInt(context, &value->value));
}

int BERDecodeOptionalUint2(ASN_DECODE_CTX *context, OPTIONAL_VALUE *value)
{
  value->present = 1;
  return (BERDecodeUint2(context, &value->value));
}

int BERDecodeOptionalUint4(ASN_DECODE_CTX *context, OPTIONAL_VALUE *value)
{
  value->present = 1;
  return (BERDecodeUint4(context, &value->value));
}

int BERIndicatePresent(ASN_DECODE_CTX *context, int *present)
{
  *present = 1;
  return (0);
}

int BERDecodeChar(ASN_DECODE_CTX *context, char *value)
{
  if (context->contents.len != 1)
    return (ASN_ERR_ENCODING);
  *value = context->contents.data[0];
  return (0);
}

int DEREncodeChar(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, char *value)
{
  if (value == NULL || *value == 0)
    return (0);
  return (ASN_AddElement(context, tag, level, (POINTER)value, 1));
}

int BERDecodeBool(ASN_DECODE_CTX *context, int *value)
{
  if (context->contents.len != 1)
    return (ASN_ERR_ENCODING);
  *value = (context->contents.data[0] != 0);
  return (0);
}

int DEREncodeBool(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, int *value)
{
  unsigned char byte;

  if (value == NULL)
    return (0);
  if (*value)
    byte = 0xff;
  else
    byte = 0;
  return (ASN_AddElement(context, tag, level, &byte, 1));
}

int ConvertBitStringToUINT4(UINT4 *value, ASN_BIT_STRING *bits, unsigned int bitCount)
{
  unsigned int i;

  if (bitCount > 32 || bits->unusedBits >= 8 || 8 * bits->len - bits->unusedBits > bitCount)
    return (ASN_ERR_ENCODING);
  *value = 0;
  for (i = 0; i < bits->len; i++)
    *value = (*value << 8) | bits->data[i];
  if (bits->unusedBits != 0)
    *value &= -1 << bits->unusedBits;
  if (8 * bits->len < bitCount)
    *value <<= bitCount - 8 * bits->len;
  else
    *value >>= 8 * bits->len - bitCount;
  return (0);
}
