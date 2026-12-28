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

extern char _A_EndConstructedSet;
static int BeginConstructed(ASN_ENCODE_CTX *, unsigned int, ASN_TEMPLATE *);
static int EndConstructed(ASN_ENCODE_CTX *);
static int WriteElements(ASN_ENCODE_CTX *);

/* adds the elements of a template to the context and writes them when the outermost one is complete */
int _A_EncodeElement(ASN_ENCODE_CTX *context, ASN_TEMPLATE *template, POINTER *values, char **fieldName)
{
  char *name;
  unsigned int count, firstCount;
  int status, index;
  unsigned int tag, i, oldCount;
  ITEM *encoding;

  *fieldName = NULL;
  index = -1;
  name = NULL;
  firstCount = context->count;
  do {
    tag = template->tag & ~0x200;
    if (template->Encode != NULL) {
      if ((status = template->Encode(context, tag & 0x1ff, 0, values[template->index])) != 0) {
        name = context->fieldName;
        _A_StripFirstField(&name);
        return (_A_ConstructFieldName(status, template, name, -1, fieldName));
      }
      if (context->count > firstCount) {
        if (context->elements[context->count - 1]->tag == ASN_TAG_END) {
          context->count--;
          if ((status = BeginConstructed(context, tag & 0x1ff, template)) != 0)
            return (_A_ConstructFieldName(status, template, name, -1, fieldName));
          if ((status = ASN_AddElementPointer(context, ASN_TAG_END, 0, NULL, 0)) != 0)
            return (_A_ConstructFieldName(status, template, name, -1, fieldName));
        }
        break;
      }
    }
    else if ((encoding = (ITEM *)values[template->index]) != NULL) {
      if ((status = ASN_AddElementPointer(context, ASN_TAG_ENCODING, 0, encoding->data, encoding->len)) != 0)
        return (_A_ConstructFieldName(status, template, name, -1, fieldName));
      break;
    }
    if (!(tag & 0x20)) {
      if (template->tag & 0x200)
        return (0);
      return (_A_ConstructFieldName(2057, template, name, -1, fieldName));
    }
    if ((tag & 0xc0) && !(tag & 0x1000)) {
      if ((status = BeginConstructed(context, tag & 0x1ff, template)) != 0)
        return (_A_ConstructFieldName(status, template, name, -1, fieldName));
      if ((status = _A_EncodeElement(context, template + 1, values, &name)) != 0)
        return (_A_ConstructFieldName(status, template, name, -1, fieldName));
      if ((status = ASN_AddElementPointer(context, ASN_TAG_END, 0, NULL, 0)) != 0)
        return (_A_ConstructFieldName(status, template, name, -1, fieldName));
      break;
    }
    if (template[1].tag == ASN_TAG_END) {
      if (template->tag & 0x200)
        return (0);
      return (_A_ConstructFieldName(2057, template, name, -1, fieldName));
    }
    if (tag & 0x400) {
      if (template->Encode == NULL)
        return (_A_ConstructFieldName(ASN_ERR_ARGUMENT, template, name, -1, fieldName));
      if ((status = BeginConstructed(context, tag & 0x1ff, template)) != 0)
        return (_A_ConstructFieldName(status, template, name, -1, fieldName));
      do {
        status = _A_EncodeElement(context, template + 1, values, &name);
        index++;
        if (status != 0)
          return (_A_ConstructFieldName(status, template, name, index, fieldName));
        oldCount = context->count;
        if ((status = template->Encode(context, tag & 0x1ff, 0, values[template->index])) != 0) {
          name = context->fieldName;
          _A_StripFirstField(&name);
          return (_A_ConstructFieldName(status, template, name, index, fieldName));
        }
      } while (context->count <= oldCount || context->elements[context->count - 1]->tag != ASN_TAG_END);
      context->elements[context->count - 1]->data =
        (tag == 0x431 || (tag & 0x3020) == 0x3020) ? (POINTER)&_A_EndConstructedSet : NULL;
      break;
    }
    if (tag == 0x30 || tag == 0x31 || (tag & 0x1000)) {
      if ((status = BeginConstructed(context, tag & 0x1ff, template)) != 0)
        return (_A_ConstructFieldName(status, template, name, -1, fieldName));
      i = 1;
      while (template[i].tag != ASN_TAG_END) {
        if ((status = _A_EncodeElement(context, &template[i], values, &name)) != 0)
          return (_A_ConstructFieldName(status, template, name, -1, fieldName));
        _A_GetElementEntryCount(&count, &template[i]);
        i += count;
      }
      if ((status = ASN_AddElementPointer(context, ASN_TAG_END, 0,
        (tag == 0x31 || (tag & 0x3020) == 0x3020) ? (POINTER)&_A_EndConstructedSet : NULL, 0)) != 0)
        return (_A_ConstructFieldName(status, template, name, -1, fieldName));
    }
  } while (0);
  if (firstCount == 0) {
  if (context->count != 0 && context->elements[context->count - 1]->tag == ASN_TAG_END) {
    if ((status = EndConstructed(context)) != 0)
      return (_A_ConstructFieldName(status, template, name, -1, fieldName));
  }
  if ((status = WriteElements(context)) != 0)
    return (_A_ConstructFieldName(status, template, name, -1, fieldName));
  }
  return (0);
}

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

/* decodes the element at "encoding", or the next one of the stream, by the template; "len" is the length of the whole element */
int _A_DecodeElement(ASN_TEMPLATE *template, unsigned int unknown, unsigned char *encoding, unsigned int encodingLen,
  ASN_FLUSH_STREAM *stream, unsigned int *len, POINTER *values, char **fieldName)
{
  int status, hasPieces, isExplicit;
  unsigned int templateTag, endLen, headerLen, i, offset, total, restLen;
  int index;
  ITEM contents;
  ASN_DECODE_CTX context;
  unsigned int tag, longTagLen;
  char *name;
  unsigned int partLen, count;

  *fieldName = NULL;
  templateTag = template->tag & ~0x200;
  name = NULL;
  hasPieces = HasPieces(template);
  endLen = 0;
  index = -1;
  if (stream != NULL) {
    if (encoding == NULL || (template->tag & 0x8800)) {
      if ((status = stream->vTable[0](stream, &encoding, &encodingLen)) != 0)
        return (_A_ConstructFieldName(status, template, name, -1, fieldName));
      if (_A_DecodeType(len, &tag, &longTagLen, &contents, encoding, encodingLen) != 0) {
        if (template->tag & 0x8000) {
          if ((status = _A_FlushStreamFlushExtended(stream, &encoding, &encodingLen, *len)) != 0)
            return (_A_ConstructFieldName(status, template, name, -1, fieldName));
        }
      }
    }
  }
  if (values[template->index] == (POINTER)ASN_NoEncoding) {
    *len = 0;
    return (0);
  }
  if ((status = _A_DecodeType(len, &tag, &longTagLen, &contents, encoding, encodingLen)) != 0) {
    if (status == ASN_ERR_SHORT && (templateTag & ASN_FLAG_MORE)) {
      status = DecodePieces(len, template, values, encoding, encodingLen, stream, tag, &contents, &name);
      return (_A_ConstructFieldName(status, template, name, -1, fieldName));
    }
    if (!hasPieces)
      return (_A_ConstructFieldName(status, template, name, -1, fieldName));
  }
  if (*len == 0)
    endLen = longTagLen + 4;
  headerLen = contents.data - encoding;
  if ((templateTag & 0x1ff) != 0x102) {
    if (tag != (templateTag & 0xff)) {
      if ((templateTag & 0x4420) == 0x4420 && !(template[1].tag & 0x20) && tag == (templateTag & 0xdf)) {
        if ((status = _A_DecodeElement(template + 1, unknown, encoding, *len, stream, &partLen, values, &name)) != 0)
          return (_A_ConstructFieldName(status, template, name, -1, fieldName));
      }
      else {
        if (template->tag & 0x200) {
          *len = 0;
          return (0);
        }
        return (_A_ConstructFieldName(2055, template, name, -1, fieldName));
      }
    }
    if (tag & 0x20) {
      _A_GetElementEntryCount(&count, template);
      for (offset = 1; offset < count; offset++) {
        if (template[offset].tag != ASN_TAG_END && values[template[offset].index] != NULL)
          break;
      }
      if (offset >= count) {
        if (*len == 0) {
          if ((status = _A_GetIndefiniteElementLen(len, encoding, encodingLen)) != 0)
            return (_A_ConstructFieldName(status, template, name, -1, fieldName));
          contents.len = *len - endLen;
        }
      }
      else {
        if (*len == 0)
          contents.len = encodingLen - endLen;
        isExplicit = (templateTag & 0xc0) && !(templateTag & 0x1000);
        if (stream != NULL) {
          contents.data = stream->buffer;
          stream->position += headerLen;
          offset = stream->position;
        }
        else
          offset = 0;
        total = 0;
        i = 1;
        for (;;) {
          if (!isExplicit) {
            if (templateTag & 0x400)
              index++;
            else if (template[i].tag == ASN_TAG_END)
              break;
            if (*len == 0) {
              if (contents.data[offset] == 0 && contents.data[offset + 1] == 0)
                break;
            }
            else if (total >= contents.len)
              break;
          }
          if (stream != NULL)
            restLen = stream->usedLen - stream->position;
          else
            restLen = contents.len - offset;
          if ((status = _A_DecodeElement(&template[i], unknown, contents.data + offset, restLen, stream, &partLen, values, &name)) != 0)
            return (_A_ConstructFieldName(status, template, name, index, fieldName));
          if (stream != NULL) {
            contents.data = stream->buffer;
            offset = stream->position;
          }
          else
            offset += partLen;
          total += partLen;
          if (isExplicit)
            break;
          if (!(templateTag & 0x400)) {
            _A_GetElementEntryCount(&count, &template[i]);
            i += count;
          }
        }
        if (*len == 0) {
          if (stream != NULL) {
            endLen = 2;
            stream->position += endLen;
          }
          contents.len = offset;
          *len = offset + endLen;
        }
        else if (total != contents.len)
          return (_A_ConstructFieldName(2054, template, name, index, fieldName));
        if (!isExplicit && !(templateTag & 0x400)) {
          while (template[i].tag != ASN_TAG_END) {
            if (!(template[i].tag & 0x200) && values[template[i].index] != (POINTER)ASN_NoEncoding) {
              if (template[i].name != NULL) {
                name = (char *)T_malloc(T_strlen(template[i].name) + 1);
                if (name != NULL)
                  T_strcpy(name, template[i].name);
              }
              return (_A_ConstructFieldName(2053, template, name, index, fieldName));
            }
            _A_GetElementEntryCount(&count, &template[i]);
            i += count;
          }
        }
      }
    }
  }
  else if (*len == 0) {
    if ((status = _A_GetIndefiniteElementLen(len, encoding, encodingLen)) != 0)
      return (_A_ConstructFieldName(status, template, name, -1, fieldName));
    contents.len = *len - endLen;
  }
  if (values[template->index] != NULL) {
    if (template->Decode != NULL) {
      context.tag = tag;
      context.longTag = encoding + 1;
      context.unknown8 = unknown;
      context.encoding.data = encoding;
      context.encoding.len = *len;
      context.contents = contents;
      context.fieldName = NULL;
      status = template->Decode(&context, values[template->index]);
      name = context.fieldName;
      _A_StripFirstField(&name);
      if (status != 0)
        return (_A_ConstructFieldName(status, template, name, index, fieldName));
      if (stream != NULL && (!(template->tag & 0x20) || template[1].tag == ASN_TAG_END))
        stream->position += *len;
    }
    else {
      ((ITEM *)values[template->index])->data = encoding;
      ((ITEM *)values[template->index])->len = *len;
      if (stream != NULL)
        stream->position += *len;
    }
  }
  if (template->tag & 0x8000) {
    encoding += *len;
    if ((status = stream->vTable[0](stream, &encoding, &encodingLen)) != 0)
      return (status);
  }
  return (0);
}
