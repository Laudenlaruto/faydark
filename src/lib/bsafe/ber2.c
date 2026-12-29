#include "asn.h"

/* Bit strings, signed integers and directory strings */

int DEREncodeNamedBitString(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, ASN_BIT_STRING *value)
{
  int status;
  unsigned char unusedBits, last;
  unsigned int len;

  unusedBits = (unsigned char)value->unusedBits;
  if ((unsigned char)value->unusedBits != 0) {
    if (unusedBits >= 8 || value->len == 0)
      return (ASN_ERR_ARGUMENT);
  }
  len = value->len;
  while (len != 0 && !((value->data[len - 1] >> unusedBits) & 1)) {
    unusedBits++;
    if (unusedBits == 8) {
      unusedBits = 0;
      len--;
    }
  }
  if (len == 0) {
    unusedBits = 0;
    return (ASN_AddElement(context, tag, level, &unusedBits, 1));
  }
  if ((status = ASN_AddElement(context, tag | ASN_FLAG_MORE, level, &unusedBits, 1)) != 0)
    return (status);
  if (unusedBits != 0) {
    if (len >= 2) {
      if ((status = ASN_AddElement(context, tag | ASN_FLAG_MORE, level, value->data, len - 1)) != 0)
        return (status);
    }
    last = value->data[len - 1] & (-1 << unusedBits);
    return (ASN_AddElement(context, tag, level, &last, 1));
  }
  return (ASN_AddElement(context, tag, level, value->data, len));
}

int DEREncodeBitString(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, ASN_BIT_STRING *value)
{
  int status;
  unsigned char unusedBits, last;

  unusedBits = (unsigned char)value->unusedBits;
  if ((unsigned char)value->unusedBits != 0) {
    if (unusedBits >= 8 || value->len == 0)
      return (ASN_ERR_ARGUMENT);
  }
  if ((status = ASN_AddElement(context, tag | ASN_FLAG_MORE, level, &unusedBits, 1)) != 0)
    return (status);
  if (unusedBits != 0) {
    if (value->len >= 2) {
      if ((status = ASN_AddElement(context, tag | ASN_FLAG_MORE, level, value->data, value->len - 1)) != 0)
        return (status);
    }
    last = value->data[value->len - 1] & (-1 << unusedBits);
    return (ASN_AddElement(context, tag, level, &last, 1));
  }
  return (ASN_AddElement(context, tag, level, value->data, value->len));
}

#define SIGN_BYTE(item) (((item).data[0] & 0x80) ? 0xff : 0)
int BERDecodeInt(ASN_DECODE_CTX *context, int *value)
{
  ITEM item;
  unsigned int i, sign, inverse, negative;

  item = context->contents;
  if (item.len == 0)
    return (ASN_ERR_ENCODING);
  sign = SIGN_BYTE(item);
  while (item.len >= 2 && item.data[0] == sign) {
    /* the first byte says nothing that the top bit of the second one does not say */
    inverse = sign ^ 0xff;
    negative = inverse == 0;
    if ((item.data[1] & 0x80) ? inverse : negative)
      break;
    item.len--;
    item.data++;
  }
  if (item.len > 4)
    return (ASN_ERR_ENCODING);
  *value = 0;
  for (i = 0; i < item.len; i++)
    *value |= item.data[i] << (8 * (item.len - 1 - i));
  for (; i < 4; i++)
    *value |= sign << (8 * i);
  return (0);
}

int DEREncodeInt(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, int *value)
{
  ITEM item;
  unsigned char bytes[4];
  unsigned int i, sign, inverse, negative;
  int number;

  if (value == NULL)
    return (0);
  number = *value;
  for (i = 0; i < 4; i++)
    bytes[i] = (unsigned char)(number >> (8 * (3 - i)));
  item.data = bytes;
  item.len = 4;
  sign = SIGN_BYTE(item);
  while (item.len >= 2 && item.data[0] == sign) {
    /* the first byte says nothing that the top bit of the second one does not say */
    inverse = sign ^ 0xff;
    negative = inverse == 0;
    if ((item.data[1] & 0x80) ? inverse : negative)
      break;
    item.len--;
    item.data++;
  }
  return (ASN_AddElement(context, tag, level, item.data, item.len));
}

int BERDecodeLargeInt(ASN_DECODE_CTX *context, ITEM *value)
{
  ITEM item;
  unsigned int sign, inverse, negative;

  item.data = context->contents.data;
  item.len = context->contents.len;
  if (item.len == 0)
    return (ASN_ERR_ENCODING);
  sign = SIGN_BYTE(item);
  while (item.len >= 2 && item.data[0] == sign) {
    /* the first byte says nothing that the top bit of the second one does not say */
    inverse = sign ^ 0xff;
    negative = inverse == 0;
    if ((item.data[1] & 0x80) ? inverse : negative)
      break;
    item.len--;
    item.data++;
  }
  *value = context->contents;
  return (0);
}

int DEREncodeLargeInt(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, ITEM *value)
{
  ITEM item;
  unsigned int sign, inverse, negative;

  if (value == NULL || value->data == NULL)
    return (ASN_ERR_ARGUMENT);
  item.data = value->data;
  item.len = value->len;
  sign = SIGN_BYTE(item);
  while (item.len >= 2 && item.data[0] == sign) {
    /* the first byte says nothing that the top bit of the second one does not say */
    inverse = sign ^ 0xff;
    negative = inverse == 0;
    if ((item.data[1] & 0x80) ? inverse : negative)
      break;
    item.len--;
    item.data++;
  }
  return (ASN_AddElement(context, tag, level, item.data, item.len));
}

#define TAG_PRINTABLE_STRING 19
#define TAG_T61_STRING 20
#define TAG_UNIVERSAL_STRING 28
#define TAG_BMP_STRING 30
#define ASN_ERR_STRING 2184

int BERDecodeDirectoryString(ASN_DECODE_CTX *context, ASN_DIRECTORY_STRING *value)
{
  int tag, status = 0;
  char *fieldName = NULL;
  unsigned int len;

  tag = context->tag;
  value->tag = tag;
  switch (tag) {
    case TAG_T61_STRING:
      value->len = context->contents.len;
      value->data = context->contents.data;
      break;
    case TAG_PRINTABLE_STRING:
      value->len = context->contents.len;
      value->data = context->contents.data;
      break;
    case TAG_UNIVERSAL_STRING:
      if (context->contents.len % 4 != 0) {
        fieldName = "universalString";
        status = ASN_ERR_STRING;
      }
      else {
        value->len = context->contents.len / 4;
        value->data = context->contents.data;
      }
      break;
    case TAG_BMP_STRING:
      if (context->contents.len % 2 != 0) {
        fieldName = "bmpString";
        status = ASN_ERR_STRING;
      }
      else {
        value->len = context->contents.len / 2;
        value->data = context->contents.data;
      }
      break;
    default:
      status = ASN_ERR_STRING;
  }
  if (fieldName != NULL) {
    len = T_strlen(fieldName) + 1;
    if ((context->fieldName = (char *)T_malloc(len)) != NULL)
      T_memcpy((POINTER)context->fieldName, (POINTER)fieldName, len);
  }
  return (status);
}

int DEREncodeDirectoryString(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, ASN_DIRECTORY_STRING *value)
{
  int status = 0;
  char *fieldName;
  unsigned int len;

  if (value != NULL && tag == value->tag && value->data != NULL) {
    switch (tag) {
      case TAG_UNIVERSAL_STRING:
        len = 4 * value->len;
        break;
      case TAG_BMP_STRING:
        len = 2 * value->len;
        break;
      default:
        len = value->len;
    }
    status = ASN_AddElement(context, tag, level, value->data, len);
  }
  if (status != 0) {
    switch (tag) {
      case TAG_T61_STRING:
        fieldName = "t61String";
        break;
      case TAG_PRINTABLE_STRING:
        fieldName = "printableString";
        break;
      case TAG_UNIVERSAL_STRING:
        fieldName = "universalString";
        break;
      case TAG_BMP_STRING:
        fieldName = "bmpString";
        break;
      default:
        fieldName = NULL;
    }
    if (fieldName != NULL) {
      len = T_strlen(fieldName) + 1;
      if ((context->fieldName = (char *)T_malloc(len)) != NULL)
        T_memcpy((POINTER)context->fieldName, (POINTER)fieldName, len);
    }
  }
  return (status);
}
