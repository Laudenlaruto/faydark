#include "asn.h"

/* The BER functions of the older interface: today's, with the errors of the algorithms */

int OldBERConstrainUINT2(ASN_DECODE_CTX *context, POINTER value)
{
  return (_A_BSafeError(BERConstraintUint2(context, value)));
}

int OldBERGetBitString(ASN_DECODE_CTX *context, POINTER value)
{
  return (_A_BSafeError(BERDecodeBitString(context, value)));
}

int OldBERGetContents(ASN_DECODE_CTX *context, POINTER value)
{
  return (_A_BSafeError(BERDecodeItem(context, value)));
}

int OldBERGetNonNegativeInteger(ASN_DECODE_CTX *context, POINTER value)
{
  return (_A_BSafeError(BERDecodeUnsignedInt(context, value)));
}

int OldBERGetCanonicalInteger(ASN_DECODE_CTX *context, POINTER value)
{
  return (_A_BSafeError(BERDecodeUnsignedIntPointer(context, value)));
}

int OldBERGetUINT2(ASN_DECODE_CTX *context, POINTER value)
{
  return (_A_BSafeError(BERDecodeUint2(context, value)));
}

int OldBERGetUINT4(ASN_DECODE_CTX *context, POINTER value)
{
  return (_A_BSafeError(BERDecodeUint4(context, value)));
}

int OldBERGetUTCTime(ASN_DECODE_CTX *context, POINTER value)
{
  return (_A_BSafeError(BERDecodeUTCTime(context, value)));
}

int OldBERSetBitString(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, POINTER value)
{
  return (_A_BSafeError(DEREncodeBitString(context, tag, level, value)));
}

int OldBERSetNamedBitString(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, POINTER value)
{
  return (_A_BSafeError(DEREncodeNamedBitString(context, tag, level, value)));
}

int OldBERSetContents(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, POINTER value)
{
  return (_A_BSafeError(DEREncodeItem(context, tag, level, value)));
}

int OldBERSetEncoding(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, POINTER value)
{
  return (_A_BSafeError(DEREncodeFull(context, tag, level, value)));
}

int OldBERSetNonNegativeInteger(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, POINTER value)
{
  return (_A_BSafeError(DEREncodeUnsignedInt(context, tag, level, value)));
}

int OldBERSetUINT2(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, POINTER value)
{
  return (_A_BSafeError(DEREncodeUint2(context, tag, level, value)));
}

int OldBERSetUINT4(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, POINTER value)
{
  return (_A_BSafeError(DEREncodeUint4(context, tag, level, value)));
}

int OldBERSetUTCTime(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, POINTER value)
{
  return (_A_BSafeError(DEREncodeUTCTime(context, tag, level, value)));
}
