/* This file does not see the prototypes of the T_ functions: retail keeps a value out of v0 after calls of T_memset, T_memcpy and
   T_memmove here, as after calls of functions that return int. The other files have them as void. */
#define T_FUNCTIONS_UNDECLARED
#include "asn.h"

/* The lengths and the encoding of the elements that wait in an encoding context, and the header of an encoded element */

extern char _A_BeginConstructed, _A_EndConstructedSet;

/* flags beside the tag that say how a template line is encoded */
#define ASN_TAG_FLAGS 0x8a00

/* the number of lines that belong to the first element of the template */
void _A_GetElementEntryCount(unsigned int *count, ASN_TEMPLATE *template)
{
  int depth;
  unsigned int tag, type;

  *count = 0;
  depth = 0;
  for (;;) {
    tag = template[*count].tag;
    type = tag & ~ASN_TAG_FLAGS;
    (*count)++;
    if (tag & 0x20) {
      if (type == 0x30 || type == 0x31 || (tag & 0x1400) == 0x1000)
        depth++;
      else
        continue;
    }
    else if (type == ASN_TAG_END)
      depth--;
    if (depth <= 0)
      break;
  }
}

int _A_GetElementLen(unsigned int *len, unsigned int *count, ASN_ELEMENT **elements)
{
  int status;
  unsigned int i, partLen, partCount;

  *len = 0;
  if (elements[0]->data == (POINTER)&_A_BeginConstructed) {
    i = 1;
    while (elements[i]->tag != ASN_TAG_END) {
      if ((status = _A_GetElementLen(&partLen, &partCount, elements + i)) != 0)
        return (status);
      *len += partLen;
      if (*len < partLen)
        return (ASN_ERR_OVERFLOW);
      i += partCount;
    }
    *count = i + 1;
  }
  else {
    for (i = 0; elements[i]->tag & ASN_FLAG_MORE; i++) {
      *len += elements[i]->len;
      if (*len < elements[i]->len)
        return (ASN_ERR_OVERFLOW);
    }
    *len += elements[i]->len;
    if (*len < elements[i]->len)
      return (ASN_ERR_OVERFLOW);
    *count = i + 1;
    if ((elements[i]->tag & 0x1ff) == ASN_TAG_ENCODING)
      return (0);
  }
  _A_EncodeType(NULL, &partLen, 0, elements[0]->tag, elements[0]->level, NULL, *len);
  *len += partLen;
  if (*len < partLen)
    return (ASN_ERR_OVERFLOW);
  return (0);
}

/* encodes the element that ends at elements[last], from the end of the output to its front */
void _A_ConstructElement(unsigned char *output, unsigned int *len, unsigned int outputLen, unsigned int *count, ASN_ELEMENT **elements,
  unsigned int last)
{
  unsigned int i, partLen, partCount, position;

  *len = 0;
  position = 0;
  if (elements[last]->tag == ASN_TAG_END) {
    i = last - 1;
    while (elements[i]->data != (POINTER)&_A_BeginConstructed) {
      _A_ConstructElement(output, &partLen, outputLen - *len, &partCount, elements, i);
      if (elements[last]->data == (POINTER)&_A_EndConstructedSet) {
        _A_FindPositionInSet(&position, output + outputLen - (*len + partLen), partLen, output + outputLen - *len, *len);
        if (position != 0) {
          T_memmove(output + outputLen - (*len + partLen), output + outputLen - *len, position);
          _A_ConstructElement(output + outputLen - (*len + partLen) + position, &partLen, partLen, &partCount, elements, i);
        }
      }
      *len += partLen;
      i -= partCount;
    }
    *count = last - i + 1;
  }
  else {
    i = last;
    T_memcpy(output + outputLen - elements[last]->len, elements[last]->data, elements[last]->len);
    *len += elements[last]->len;
    while (i > 0 && (elements[i - 1]->tag & ASN_FLAG_MORE)) {
      i--;
      T_memcpy(output + outputLen - (*len + elements[i]->len), elements[i]->data, elements[i]->len);
      *len += elements[i]->len;
    }
    *count = last - i + 1;
    if ((elements[i]->tag & 0x1ff) == ASN_TAG_ENCODING)
      return;
  }
  _A_EncodeType(NULL, &partLen, 0, elements[i]->tag, elements[i]->level, NULL, *len);
  _A_EncodeType(output + outputLen - (*len + partLen), &partLen, partLen, elements[i]->tag, elements[i]->level, NULL, *len);
  *len += partLen;
}

/* where an element belongs in a set: the elements of a set are sorted by their encodings */
int _A_FindPositionInSet(unsigned int *position, unsigned char *element, unsigned int elementLen, unsigned char *set, unsigned int setLen)
{
  int status, order;
  unsigned int i, len, tag, tagLen;
  ITEM contents;

  for (i = 0; i < setLen; i += len) {
    if ((status = _A_DecodeType(&len, &tag, &tagLen, &contents, set + i, setLen - i)) != 0)
      return (status);
    order = T_memcmp(element, set + i, (elementLen < len) ? elementLen : len);
    if (order < 0 || (order == 0 && elementLen < len)) {
      *position = i;
      return (0);
    }
  }
  *position = setLen;
  return (0);
}

int _A_GetIndefiniteElementLen(unsigned int *len, unsigned char *encoding, unsigned int encodingLen)
{
  int status;
  unsigned int tag, tagLen, partLen, contentsLen, otherLen;
  ITEM contents;

  if ((status = _A_DecodeType(len, &tag, &tagLen, &contents, encoding, encodingLen)) != 0)
    return (status);
  if (*len != 0)
    return (0);
  contentsLen = 0;
  otherLen = tagLen + 4;
  while (contents.data[contentsLen] != 0 || contents.data[contentsLen + 1] != 0) {
    if ((status = _A_GetIndefiniteElementLen(&partLen, contents.data + contentsLen, encodingLen - (contentsLen + otherLen))) != 0)
      return (status);
    contentsLen += partLen;
  }
  *len = contentsLen + otherLen;
  return (0);
}

/* puts "name[index]" or "name" of the template line in front of the field name */
int _A_ConstructFieldName(int status, ASN_TEMPLATE *template, char *fieldName, unsigned int index, char **newFieldName)
{
  char *result, *rest;
  unsigned int indexLen, restLen, nameLen, number;

  rest = fieldName;
  result = fieldName;
  if (template->name != NULL) {
    indexLen = 0;
    if (index != -1) {
      indexLen = 3;
      for (number = index; number > 10; number /= 10)
        indexLen++;
    }
    if (indexLen != 0)
      _A_StripFirstField(&rest);
    restLen = 0;
    if (rest != NULL)
      restLen = T_strlen(rest) + 1;
    nameLen = T_strlen(template->name);
    if ((result = (char *)T_realloc((POINTER)rest, nameLen + (restLen + indexLen) + 1)) == NULL) {
      *newFieldName = NULL;
      return (status);
    }
    if (restLen != 0) {
      T_memmove((POINTER)result + nameLen + indexLen + 1, (POINTER)result, restLen + 1);
      result[nameLen + indexLen] = '.';
    }
    else
      result[nameLen + indexLen] = 0;
    T_memcpy((POINTER)result, (POINTER)template->name, nameLen);
    if (index != -1) {
      indexLen--;
      result[nameLen + indexLen] = ']';
      do {
        indexLen--;
        result[nameLen + indexLen] = (char)(index % 10 + '0');
        index /= 10;
      } while (index != 0);
      result[nameLen] = '[';
    }
  }
  *newFieldName = result;
  return (status);
}

void _A_StripFirstField(char **fieldName)
{
  unsigned int i;

  if (*fieldName == NULL)
    return;
  for (i = 0; (*fieldName)[i] != '.' && (*fieldName)[i] != 0; i++)
    ;
  if ((*fieldName)[i] == 0) {
    T_free((POINTER)(*fieldName));
    *fieldName = NULL;
  }
  else {
  T_memmove((POINTER)*fieldName, (POINTER)*fieldName + i + 1, T_strlen((*fieldName) + i + 1) + 1);
  }
}

int _A_EncodeType(unsigned char *output, unsigned int *outputLen, unsigned int maxOutputLen, unsigned int tag, unsigned char *longTag,
  unsigned char *contents, unsigned int contentsLen)
{
  unsigned int longTagLen, lenLen;

  longTagLen = 0;
  if ((tag & 0x1f) == 0x1f) {
    while (longTag[longTagLen] & 0x80)
      longTagLen++;
    longTagLen++;
  }
  if (contentsLen < 128)
    lenLen = 1;
  else if (contentsLen < 256)
    lenLen = 2;
  else if (contentsLen <= 0xffff)
    lenLen = 3;
  else if (contentsLen <= 0xffffff)
    lenLen = 4;
  else
    lenLen = 5;
  *outputLen = longTagLen + lenLen + 1;
  if (contents != NULL)
    *outputLen += contentsLen;
  if (output == NULL)
    return (0);
  if (maxOutputLen < *outputLen)
    return (ASN_ERR_OVERFLOW);
  *output++ = (unsigned char)tag;
  if ((tag & 0x1f) == 0x1f) {
    T_memcpy(output, longTag, longTagLen);
    output += longTagLen;
  }
  if (contentsLen < 128)
    *output++ = (unsigned char)contentsLen;
  else if (contentsLen < 256) {
    *output++ = 0x81;
    *output++ = (unsigned char)contentsLen;
  }
  else if (contentsLen <= 0xffff) {
    *output++ = 0x82;
    *output++ = (unsigned char)(contentsLen >> 8);
    *output++ = (unsigned char)contentsLen;
  }
  else if (contentsLen <= 0xffffff) {
    *output++ = 0x83;
    *output++ = (unsigned char)(contentsLen >> 16);
    *output++ = (unsigned char)(contentsLen >> 8);
    *output++ = (unsigned char)contentsLen;
  }
  else {
    *output++ = 0x84;
    *output++ = (unsigned char)(contentsLen >> 24);
    *output++ = (unsigned char)(contentsLen >> 16);
    *output++ = (unsigned char)(contentsLen >> 8);
    *output++ = (unsigned char)contentsLen;
  }
  if (contents != NULL)
    T_memcpy(output, contents, contentsLen);
  return (0);
}

/* "len" is the length of the whole element, 0 if it is not told */
int _A_DecodeType(unsigned int *len, unsigned int *tag, unsigned int *longTagLen, ITEM *contents, unsigned char *encoding,
  unsigned int encodingLen)
{
  unsigned char *lenByte;

  if (encodingLen == 0)
    return (ASN_ERR_SHORT);
  *tag = encoding[0];
  *longTagLen = 0;
  if ((*tag & 0x1f) == 0x1f) {
    do {
      if (encodingLen < *longTagLen + 2)
        return (ASN_ERR_SHORT);
    } while (encoding[(*longTagLen)++ + 1] & 0x80);
  }
  if (encodingLen < *longTagLen + 2)
    return (ASN_ERR_SHORT);
  lenByte = encoding + *longTagLen + 1;
  if (*lenByte < 0x80) {
    contents->len = *lenByte;
    *len = contents->len + *longTagLen + 2;
    contents->data = lenByte + 1;
  }
  else if (*lenByte == 0x80) {
    if (!(*tag & 0x20))
      return (ASN_ERR_ENCODING);
    contents->len = 0;
    contents->data = lenByte + 1;
    *len = 0;
  }
  else if (*lenByte == 0x81) {
    if (encodingLen < *longTagLen + 3)
      return (ASN_ERR_SHORT);
    contents->len = lenByte[1];
    *len = contents->len + *longTagLen + 3;
    contents->data = lenByte + 2;
  }
  else if (*lenByte == 0x82) {
    if (encodingLen < *longTagLen + 4)
      return (ASN_ERR_SHORT);
    contents->len = ((unsigned int)lenByte[1] << 8) | lenByte[2];
    *len = contents->len + *longTagLen + 4;
    contents->data = lenByte + 3;
  }
  else if (*lenByte == 0x83) {
    if (encodingLen < *longTagLen + 5)
      return (ASN_ERR_SHORT);
    contents->len = ((unsigned int)lenByte[1] << 16) | ((unsigned int)lenByte[2] << 8) | lenByte[3];
    *len = contents->len + *longTagLen + 5;
    contents->data = lenByte + 4;
  }
  else if (*lenByte == 0x84) {
    if (encodingLen < *longTagLen + 6)
      return (ASN_ERR_SHORT);
    contents->len = ((unsigned int)lenByte[1] << 24) | ((unsigned int)lenByte[2] << 16) | ((unsigned int)lenByte[3] << 8) | lenByte[4];
    *len = contents->len + *longTagLen + 6;
    contents->data = lenByte + 5;
  }
  else
    return (ASN_ERR_ENCODING);
  return ((*len > encodingLen) ? ASN_ERR_SHORT : 0);
}
