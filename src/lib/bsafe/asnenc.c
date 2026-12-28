#include "asn.h"

int ASN_AddElement(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, POINTER data, unsigned int len)
{
  POINTER copy;

  if (len == 0)
    copy = data;
  else {
    if (U_MemPoolMallocAndCopy(context->pool, len, data, &copy) != 0)
      return (ASN_ERR_ALLOC);
  }
  return (ASN_AddElementPointer(context, tag, level, copy, len));
}

int ASN_AddElementPointer(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, POINTER data, unsigned int len)
{
  ASN_ELEMENT **elements;
  unsigned int newMax, size;

  if (tag == 31 && level == 0)
    return (ASN_ERR_ARGUMENT);
  if (context->count >= context->max) {
    newMax = context->max + 10;
    size = newMax * sizeof(*elements);
    if (size < context->max * sizeof(*elements))
      return (ASN_ERR_ALLOC);
    if ((elements = (ASN_ELEMENT **)T_malloc(size)) == NULL)
      return (ASN_ERR_ALLOC);
    T_memset((POINTER)elements, 0, size);
    T_memcpy((POINTER)elements, (POINTER)context->elements, context->max * sizeof(*elements));
    T_free((POINTER)context->elements);
    context->elements = elements;
    for (; context->max < newMax; context->max++) {
      if ((context->elements[context->max] = (ASN_ELEMENT *)T_malloc(sizeof(**elements))) == NULL)
        return (ASN_ERR_ALLOC);
    }
  }
  context->elements[context->count]->data = data;
  context->elements[context->count]->len = len;
  context->elements[context->count]->tag = tag;
  context->elements[context->count]->level = level;
  context->count++;
  return (0);
}

void ASN_GetSubTemplate(ASN_TEMPLATE *template, unsigned int index, ASN_TEMPLATE **subTemplate)
{
  unsigned int count, i;

  _A_GetElementEntryCount(&count, template);
  for (i = 0; i < count; i++) {
    if (template[i].index == index) {
      *subTemplate = &template[i];
      return;
    }
  }
  *subTemplate = NULL;
}

int ASN_IsPrintableString(unsigned char *string, unsigned int len)
{
  unsigned int i;
  unsigned char c;

  for (i = 0; i < len; i++) {
    c = string[i];
    if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ' || (c >= '\'' && c <= ':' && c != '*') || c == '=' || c == '?'))
      return (0);
  }
  return (1);
}

void ASN_SetEncodeFieldName(ASN_ENCODE_CTX *context, char *fieldName)
{
  if (context->fieldName != NULL)
    T_free((POINTER)context->fieldName);
  context->fieldName = fieldName;
}

void ASN_SetDecodeFieldName(ASN_DECODE_CTX *context, char *fieldName)
{
  if (context->fieldName != NULL)
    T_free((POINTER)context->fieldName);
  context->fieldName = fieldName;
}

int _A_AlgaError(int error)
{
  switch (error) {
    case ASN_ERR_SHORT:
      return (AE_INPUT_LEN);
    case ASN_ERR_ENCODING:
      return (AE_INPUT_DATA);
    case ASN_ERR_OVERFLOW:
      return (AE_OUTPUT_LEN);
    case ASN_ERR_ALLOC:
      return (AE_ALLOC);
    case ASN_ERR_ARGUMENT:
      return (AE_DATA);
    default:
      return (error);
  }
}

int _A_BSafeError(int error)
{
  switch (error) {
    case 600:
      return (BE_ALLOC);
    case ASN_ERR_ENCODING:
    case 2053:
    case 2054:
    case 2055:
    case 2056:
      return (BE_INPUT_DATA);
    case ASN_ERR_ARGUMENT:
    case 2057:
      return (BE_DATA);
    case ASN_ERR_ALLOC:
      return (BE_ALLOC);
    case ASN_ERR_OVERFLOW:
      return (BE_OUTPUT_LEN);
    case ASN_ERR_SHORT:
      return (BE_INPUT_LEN);
  }
  return (error);
}

int ASN_EncodeAlloc(ASN_TEMPLATE *template, unsigned int unknown, POINTER *values, ITEM *encoding)
{
  int status;
  ASN_STREAM stream;
  ASN_ENCODE_CTX context;
  char *fieldName;

  T_memset((POINTER)&stream, 0, sizeof(stream));
  T_memset((POINTER)&context, 0, sizeof(context));
  ASN_AllocStreamConstructor(&stream, encoding);
  status = _A_BSafeError(ASN_EncodeCtxConstructor(&context, &stream));
  if (status == 0) {
  fieldName = NULL;
  status = _A_BSafeError(_A_EncodeElement(&context, template, values, &fieldName));
  if (fieldName != NULL)
    T_free((POINTER)fieldName);
  ASN_EncodeCtxDestructor(&context);
  }
  return (status);
}

int ASN_EncodeAllocX(ASN_TEMPLATE *template, unsigned int unknown, POINTER *values, ITEM *encoding, char **fieldName)
{
  int status;
  ASN_ENCODE_CTX context;
  ASN_STREAM stream;

  T_memset((POINTER)&stream, 0, sizeof(stream));
  T_memset((POINTER)&context, 0, sizeof(context));
  ASN_AllocStreamConstructor(&stream, encoding);
  status = _A_BSafeError(ASN_EncodeCtxConstructor(&context, &stream));
  if (status == 0) {
  status = _A_BSafeError(_A_EncodeElement(&context, template, values, fieldName));
  ASN_EncodeCtxDestructor(&context);
  }
  return (status);
}

int ASN_AllocStreamWrite(ASN_STREAM *, unsigned char *, unsigned int);

static int (*ALLOC_STREAM_V_TABLE[])() = {ASN_AllocStreamWrite};

void ASN_AllocStreamConstructor(ASN_STREAM *stream, ITEM *output)
{
  stream->handle = (POINTER)output;
  output->data = NULL;
  output->len = 0;
  stream->vTable = ALLOC_STREAM_V_TABLE;
}

int ASN_AllocStreamWrite(ASN_STREAM *stream, unsigned char *data, unsigned int len)
{
  ITEM *output;

  if (((ITEM *)stream->handle)->data != NULL)
    return (ASN_ERR_ARGUMENT);
  if ((((ITEM *)stream->handle)->data = T_malloc(len)) == NULL)
    return (ASN_ERR_ALLOC);
  output = (ITEM *)stream->handle;
  output->len = len;
  T_memcpy(output->data, data, len);
  return (0);
}

int ASN_Decode(ASN_TEMPLATE *template, unsigned int unknown, unsigned char *encoding, unsigned int encodingLen, unsigned int *len,
  POINTER *values)
{
  int status;
  unsigned int usedLen;
  char *fieldName;

  fieldName = NULL;
  status = _A_DecodeElement(template, unknown, encoding, encodingLen, NULL, &usedLen, values, &fieldName);
  if (fieldName != NULL)
    T_free((POINTER)fieldName);
  if (status != 0)
    return (status);
  if (len != NULL)
    *len = usedLen;
  return (0);
}

int ASN_DecodeX(ASN_TEMPLATE *template, unsigned int unknown, unsigned char *encoding, unsigned int encodingLen, unsigned int *len,
  POINTER *values, char **fieldName)
{
  int status;
  unsigned int usedLen;

  if ((status = _A_DecodeElement(template, unknown, encoding, encodingLen, NULL, &usedLen, values, fieldName)) != 0)
    return (status);
  if (len != NULL)
    *len = usedLen;
  return (0);
}

int ASN_DecodeAny(unsigned int tag, unsigned char *encoding, unsigned int encodingLen, ITEM *contents)
{
  int status;
  unsigned int len, foundTag, tagLen;

  if ((status = _A_DecodeType(&len, &foundTag, &tagLen, contents, encoding, encodingLen)) != 0)
    return (status);
  if (foundTag != tag || len == 0)
    return (ASN_ERR_ENCODING);
  return (0);
}

int ASN_EncodeCtxConstructor(ASN_ENCODE_CTX *context, ASN_STREAM *stream)
{
  int status;

  T_memset((POINTER)&context->count, 0, 24);
  if ((status = U_MemPoolCreate(&context->pool)) != 0)
    return (status);
  context->stream = stream;
  return (0);
}

void ASN_EncodeCtxDestructor(ASN_ENCODE_CTX *context)
{
  unsigned int i;

  if (context->buffer != NULL) {
    T_memset(context->buffer, 0, context->bufferLen);
    T_free(context->buffer);
  }
  for (i = 0; i < context->max; i++)
    T_free((POINTER)context->elements[i]);
  T_free((POINTER)context->elements);
  if (context->pool != NULL)
    U_MemPoolDestroy(&context->pool);
}

int ASN_EncodeAnyAlloc(unsigned int tag, unsigned char *contents, unsigned int contentsLen, unsigned char **encoding, unsigned int *encodingLen)
{
  int status;

  if ((status = _A_EncodeType(NULL, encodingLen, 0, tag, 0, contents, contentsLen)) != 0)
    return (status);
  if ((*encoding = T_malloc(*encodingLen)) == NULL)
    return (ASN_ERR_ALLOC);
  if ((status = _A_EncodeType(*encoding, encodingLen, *encodingLen, tag, 0, contents, contentsLen)) != 0)
    return (status);
  return (0);
}

int ASN_EncodeAnyExtendedAlloc(unsigned int tag, unsigned int unknown, unsigned char *contents, unsigned int contentsLen,
  unsigned char **encoding, unsigned int *encodingLen)
{
  int status;

  if ((status = _A_EncodeType(NULL, encodingLen, 0, tag, unknown, contents, contentsLen)) != 0)
    return (status);
  if ((*encoding = T_malloc(*encodingLen)) == NULL)
    return (ASN_ERR_ALLOC);
  if ((status = _A_EncodeType(*encoding, encodingLen, *encodingLen, tag, unknown, contents, contentsLen)) != 0)
    return (status);
  return (0);
}
