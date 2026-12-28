#include "asn.h"

/* Helpers of the encoder and the decoder; in retail they are static functions beside them */

extern char _A_BeginConstructed;

typedef struct {
  int (**vTable)();
  unsigned char *buffer;
  int atEnd;
  unsigned int bufferLen;
  unsigned int usedLen;
  unsigned int position;
  ASN_STREAM *source;
  unsigned int unknown1C;
} ASN_FLUSH_STREAM;

/* the contents of one element, given to the template line's function in the pieces the stream has */
static int DecodePieces(unsigned int *len, ASN_TEMPLATE *template, POINTER *values, unsigned char *encoding, unsigned int encodingLen,
  ASN_FLUSH_STREAM *stream, unsigned int tag, ITEM *contents, char **fieldName)
{
  int status;
  unsigned int total, done, rest;
  ASN_DECODE_CTX context;

  total = *len;
  done = 0;
  *fieldName = NULL;
  if (stream == NULL)
    return (2056);
  encodingLen = stream->usedLen - stream->position;
  if ((template->tag & 0x820) != ASN_FLAG_MORE || values[template->index] == NULL || template->Decode == NULL)
    return (ASN_ERR_ARGUMENT);
  if (encodingLen < *len)
    *len = encodingLen;
  context.tag = tag | ASN_FLAG_MORE;
  context.longTag = encoding + 1;
  context.contents.data = contents->data;
  context.contents.len = *len - (contents->data - encoding);
  context.encoding.data = encoding;
  context.encoding.len = *len;
  context.fieldName = NULL;
  for (;;) {
    if ((status = template->Decode(&context, values[template->index])) != 0) {
      if (context.fieldName != NULL) {
        *fieldName = context.fieldName;
        _A_StripFirstField(fieldName);
      }
      return (status);
    }
    stream->position += *len;
    encoding += *len;
    done += *len;
    if ((status = stream->vTable[0](stream, &encoding, &encodingLen)) != 0)
      return (status);
    if (context.tag & ASN_FLAG_MORE) {
      rest = total - done;
      if (encodingLen < rest)
        *len = encodingLen;
      else {
        context.tag &= ~ASN_FLAG_MORE;
        *len = rest;
      }
      context.encoding.data = encoding;
      context.contents.data = encoding;
      context.encoding.len = *len;
      context.contents.len = *len;
      continue;
    }
    break;
  }
  if (done != total)
    return (ASN_ERR_ARGUMENT);
  *len = total;
  return (0);
}

/* does the first element of the template have a line that is decoded piece by piece? */
static int HasPieces(ASN_TEMPLATE *template)
{
  int depth;
  unsigned int tag, type;

  depth = 0;
  for (;;) {
    tag = template->tag;
    template++;
    type = tag & ~0x200;
    if (tag & 0x8800)
      return (1);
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
  return (0);
}

static int BeginConstructed(ASN_ENCODE_CTX *context, unsigned int tag, ASN_TEMPLATE *template)
{
  unsigned int i, count;
  unsigned char header[2];

  _A_GetElementEntryCount(&count, template);
  for (i = 0; i < count; i++) {
    if (template[i].tag & 0x4000)
      break;
  }
  if (i < count) {
    header[0] = (unsigned char)tag;
    header[1] = 0x80;
    return (context->stream->vTable[0](context->stream, header, 2));
  }
  return (ASN_AddElementPointer(context, tag, 0, (POINTER)&_A_BeginConstructed, 0));
}

static unsigned char END_OF_CONTENTS[2] = {0, 0};

static int EndConstructed(ASN_ENCODE_CTX *context)
{
  if (context->count == 1) {
    context->count = 0;
    return (context->stream->vTable[0](context->stream, END_OF_CONTENTS, 2));
  }
  return (0);
}

/* encodes the elements that wait and writes them to the stream */
static int WriteElements(ASN_ENCODE_CTX *context)
{
  int status;
  unsigned int len, count;

  if (context->count == 0)
    return (0);
  if ((status = _A_GetElementLen(&len, &count, context->elements)) != 0)
    return (status);
  if (context->bufferLen < len) {
    if (context->buffer != NULL)
      T_memset(context->buffer, 0, context->bufferLen);
    if ((context->buffer = T_realloc(context->buffer, len)) == NULL)
      return (ASN_ERR_ALLOC);
    context->bufferLen = len;
  }
  _A_ConstructElement(context->buffer, &len, len, &count, context->elements, context->count - 1);
  U_MemPoolReset(context->pool, 1);
  context->count = 0;
  return (context->stream->vTable[0](context->stream, context->buffer, len));
}
