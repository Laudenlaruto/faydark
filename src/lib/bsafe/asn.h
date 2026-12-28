/* ASN.1 part of BSAFE: decompiled, the names of types and members are chosen here */
#ifndef ASN_H
#define ASN_H

#include "bsafe.h"

#define ASN_ERR_SHORT 2048              /* the encoding is not complete */
#define ASN_ERR_ENCODING 2049
#define ASN_ERR_OVERFLOW 2050
#define ASN_ERR_ALLOC 2051
#define ASN_ERR_ARGUMENT 2052

#define ASN_TAG_INTEGER 0x02
#define ASN_TAG_BIT_STRING 0x03
#define ASN_TAG_SEQUENCE 0x30
#define ASN_TAG_ENCODING 0x100
#define ASN_TAG_END 0x103
#define ASN_FLAG_MORE 0x800             /* the next element goes on with the contents */

/* one line of a template */
typedef struct {
  unsigned int tag;
  int (*Decode)();
  int (*Encode)();
  unsigned int index;
  char *name;
} ASN_TEMPLATE;

typedef struct {
  unsigned char *data;
  unsigned int len;
  unsigned int tag;
  unsigned int level;
} ASN_ELEMENT;

typedef struct ASN_STREAM {
  int (**vTable)();
  POINTER handle;
} ASN_STREAM;

typedef struct {
  B_MEMORY_POOL *pool;
  unsigned int count;
  unsigned int max;
  ASN_ELEMENT **elements;
  unsigned int bufferLen;
  unsigned char *buffer;
  char *fieldName;
  ASN_STREAM *stream;
} ASN_ENCODE_CTX;

typedef struct {
  unsigned int tag;
  unsigned char *longTag;
  unsigned int unknown8;
  ITEM contents;
  ITEM encoding;                        /* with tag and length */
  char *fieldName;
} ASN_DECODE_CTX;

typedef struct {
  unsigned char *data;
  unsigned int len;
  unsigned int unusedBits;
} ASN_BIT_STRING;

typedef struct {
  unsigned int tag;
  unsigned int len;                     /* characters */
  unsigned char *data;
} ASN_DIRECTORY_STRING;

int ASN_AddElement(ASN_ENCODE_CTX *, unsigned int, unsigned int, POINTER, unsigned int);
int ASN_AddElementPointer(ASN_ENCODE_CTX *, unsigned int, unsigned int, POINTER, unsigned int);
int ASN_Decode(ASN_TEMPLATE *, unsigned int, unsigned char *, unsigned int, unsigned int *, POINTER *);
int ASN_DecodeAny(unsigned int, unsigned char *, unsigned int, ITEM *);
int ASN_EncodeAlloc(ASN_TEMPLATE *, unsigned int, POINTER *, ITEM *);
int ASN_EncodeAnyAlloc(unsigned int, unsigned char *, unsigned int, unsigned char **, unsigned int *);
int ASN_EncodeCtxConstructor(ASN_ENCODE_CTX *, ASN_STREAM *);
void ASN_EncodeCtxDestructor(ASN_ENCODE_CTX *);
void ASN_AllocStreamConstructor(ASN_STREAM *, ITEM *);
extern int ASN_NullEncoding[2], ASN_NoEncoding[2];
int _A_BSafeError(int);
int _A_AlgaError(int);
int _A_EncodeElement(ASN_ENCODE_CTX *, ASN_TEMPLATE *, POINTER *, char **);
int _A_DecodeElement();
void _A_GetElementEntryCount(unsigned int *, ASN_TEMPLATE *);
void _A_ConstructElement(unsigned char *, unsigned int *, unsigned int, unsigned int *, ASN_ELEMENT **, unsigned int);
void _A_StripFirstField(char **);
int _A_ConstructFieldName(int, ASN_TEMPLATE *, char *, unsigned int, char **);
int _A_DecodeType();
int _A_EncodeType();

int BERDecodeItem(), BERDecodeBitString(), BERDecodeUint2(), BERDecodeUint(), BERConstraintUint2(), BERDecodeUint4(), BERDecodeUnsignedInt(),
  BERDecodeUnsignedIntPointer(), BERDecodeUTCTime(), BERDecodeGeneralizedTime(), BERDecodeInt();
int DEREncodeItem(), DEREncodeNamedBitString(), DEREncodeBitString(), DEREncodeUint2(), DEREncodeUint(), DEREncodeUint4(),
  DEREncodeUnsignedInt(), DEREncodeUTCTime(), DEREncodeGeneralizedTime(), DEREncodeFull();
int OldBERConstrainUINT2(), OldBERGetBitString(), OldBERGetContents(), OldBERGetCanonicalInteger(), OldBERSetBitString(), OldBERSetContents(),
  OldBERSetUINT2(), OldBERSetNonNegativeInteger();

#endif
