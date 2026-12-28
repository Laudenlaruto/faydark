#include "asn.h"

/* A stream that is decoded while it is read: a buffer of 32000 bytes in front of another stream */

#define FLUSH_BUFFER_LEN 32000

typedef struct {
  int (**vTable)();
  unsigned char *buffer;
  int atEnd;
  unsigned int bufferLen;
  unsigned int usedLen;
  unsigned int unknown14;
  ASN_STREAM *source;
  unsigned int unknown1C;
} ASN_FLUSH_STREAM;

static int (*FLUSH_STREAM_V_TABLE[])();

int ASN_FlushStreamConstructor(ASN_FLUSH_STREAM *stream, ASN_STREAM *source)
{
  stream->source = source;
  T_memset((POINTER)&stream->buffer, 0, 8);
  stream->vTable = FLUSH_STREAM_V_TABLE;
}

void ASN_FlushStreamDestructor(ASN_FLUSH_STREAM *stream)
{
  if (stream->buffer != NULL) {
    T_memset(stream->buffer, 0, stream->bufferLen);
    T_free(stream->buffer);
  }
}

int ASN_EncodeToStream(ASN_TEMPLATE *template, unsigned int unknown, POINTER *values, ASN_STREAM *stream)
{
  int status;
  ASN_ENCODE_CTX context;
  char *fieldName;
  fieldName = NULL;
  do {
    if ((status = ASN_EncodeCtxConstructor(&context, stream)) != 0)
      break;
    status = _A_EncodeElement(&context, template, values, &fieldName);
    if (fieldName != NULL)
      T_free((POINTER)fieldName);
    ASN_EncodeCtxDestructor(&context);
  } while (0);
  return (status);
}

int ASN_EncodeToStreamX(ASN_TEMPLATE *template, unsigned int unknown, POINTER *values, ASN_STREAM *stream, char **fieldName)
{
  int status;
  ASN_ENCODE_CTX context;

  do {
    if ((status = ASN_EncodeCtxConstructor(&context, stream)) != 0)
      break;
    status = _A_EncodeElement(&context, template, values, fieldName);

    ASN_EncodeCtxDestructor(&context);
  } while (0);
  return (status);
}

int ASN_DecodeFromStream(ASN_TEMPLATE *template, unsigned int unknown, ASN_STREAM *source, POINTER *values)
{
  int status;
  ASN_FLUSH_STREAM stream;
  unsigned int len;
  char *fieldName;

  fieldName = NULL;
  ASN_FlushStreamConstructor(&stream, source);
  status = _A_DecodeElement(template, unknown, NULL, 0, &stream, &len, values, &fieldName);
  if (fieldName != NULL)
    T_free((POINTER)fieldName);
  ASN_FlushStreamDestructor(&stream);
  return (status);
}

int ASN_DecodeFromStreamX(ASN_TEMPLATE *template, unsigned int unknown, ASN_STREAM *source, POINTER *values, char **fieldName)
{
  int status;
  ASN_FLUSH_STREAM stream;
  unsigned int len;

  ASN_FlushStreamConstructor(&stream, source);
  status = _A_DecodeElement(template, unknown, NULL, 0, &stream, &len, values, fieldName);
  ASN_FlushStreamDestructor(&stream);
  return (status);
}

int ASN_FlushStreamFlush(ASN_FLUSH_STREAM *stream, unsigned char **position, unsigned int *len)
{
  int status;
  unsigned int readLen;

  if (stream->buffer == NULL) {
    if ((stream->buffer = T_malloc(FLUSH_BUFFER_LEN)) == NULL)
      return (ASN_ERR_ALLOC);
    *position = stream->buffer + FLUSH_BUFFER_LEN;
    stream->usedLen = FLUSH_BUFFER_LEN;
    stream->bufferLen = FLUSH_BUFFER_LEN;
    stream->unknown14 = 0;
  }
  if (*position != stream->buffer) {
    stream->usedLen -= *position - stream->buffer;
    T_memmove(stream->buffer, *position, stream->usedLen);
    stream->unknown14 = 0;
    if (!stream->atEnd) {
      if ((status = stream->source->vTable[1](stream->source, stream->buffer + stream->usedLen, &readLen,
        stream->bufferLen - stream->usedLen)) != 0)
        return (status);
      stream->usedLen += readLen;
      if (stream->usedLen < stream->bufferLen)
        stream->atEnd = 1;
    }
  }
  *position = stream->buffer;
  *len = stream->usedLen;
  return (0);
}

/* a bigger buffer, for an element that has "extraLen" bytes to come */
int _A_FlushStreamFlushExtended(ASN_FLUSH_STREAM *stream, unsigned char **position, unsigned int *len, unsigned int extraLen)
{
  int status;
  unsigned char *buffer;
  unsigned int readLen;

  if (extraLen == 0)
    return (0);
  stream->bufferLen = extraLen + 50;
  if ((buffer = T_malloc(extraLen + 50)) == NULL)
    return (ASN_ERR_ALLOC);
  T_memcpy(buffer, stream->buffer, stream->usedLen);
  T_free(stream->buffer);
  stream->buffer = buffer;
  if (!stream->atEnd) {
    if ((status = stream->source->vTable[1](stream->source, buffer + stream->usedLen, &readLen, stream->bufferLen - stream->usedLen)) != 0)
      return (status);
    stream->usedLen += readLen;
    if (stream->usedLen < stream->bufferLen)
      stream->atEnd = 1;
  }
  *position = stream->buffer;
  stream->unknown14 = 0;
  *len = stream->usedLen;
  return (0);
}

static int (*FLUSH_STREAM_V_TABLE[])() = {ASN_FlushStreamFlush};
