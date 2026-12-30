#include "cmp.h"

void CMP_Constructor(CMPInt *number)
{
  number->space = 0;
  number->length = 0;
  number->value = NULL;
}

void CMP_Destructor(CMPInt *number)
{
  if (number->value != NULL) {
    T_memset((POINTER)number->value, 0, number->space * sizeof(CMPWord));
    T_free((POINTER)number->value);
    number->value = NULL;
  }
  number->space = 0;
  number->length = 0;
}

int CMP_realloc(int space, CMPInt *number)
{
  CMPWord *value;
  unsigned int size;
  if (number->space >= space)
    return (0);
  size = space * sizeof(CMPWord);
  if (number->value == NULL) {
    number->space = space;
    if ((number->value = (CMPWord *)T_malloc(size)) != NULL) {
      
      return (0);
    }
    number->space = 0;
    return (CMP_ERR_ALLOC);
  }
  value = (CMPWord *)T_malloc(size);
  if (value != NULL) {
    T_memcpy((POINTER)value, (POINTER)number->value, number->length * sizeof(CMPWord));
    T_memset((POINTER)number->value, 0, number->space * sizeof(CMPWord));
    T_free((POINTER)number->value);
    number->space = space;
    number->value = value;

    return (0);
  }
  T_memset((POINTER)number->value, 0, number->space * sizeof(CMPWord));
  T_free((POINTER)number->value);
    number->space = 0;
    number->length = 0;
    number->value = NULL;
  return (CMP_ERR_ALLOC);
}

int CMP_reallocNoCopy(int space, CMPInt *number)
{
  CMPWord *value;
  unsigned int size;
  if (number->space >= space)
    return (0);
  size = space * sizeof(CMPWord);
  if (number->value == NULL) {
    number->space = space;
    if ((number->value = (CMPWord *)T_malloc(size)) != NULL) {
      
      return (0);
    }
    number->space = 0;
    return (CMP_ERR_ALLOC);
  }
  value = (CMPWord *)T_malloc(size);
  if (value != NULL) {
    T_memset((POINTER)number->value, 0, number->space * sizeof(CMPWord));
    T_free((POINTER)number->value);
    number->space = space;
    number->value = value;
    number->length = 0;
    return (0);
  }
  T_memset((POINTER)number->value, 0, number->space * sizeof(CMPWord));
  T_free((POINTER)number->value);
    number->space = 0;
    number->length = 0;
    number->value = NULL;
  return (CMP_ERR_ALLOC);
}

void CMP_free(CMPInt *number)
{
  if (number->value != NULL) {
    T_memset((POINTER)number->value, 0, number->space * sizeof(CMPWord));
    T_free((POINTER)number->value);
    number->value = NULL;
  }
  number->space = 0;
  number->length = 0;
}

int CMP_SwapContents(CMPInt *a, CMPInt *b)
{
  CMPInt temp;

  temp.space = a->space;
  temp.length = a->length;
  temp.value = a->value;
  a->value = b->value;
  a->space = b->space;
  a->length = b->length;
  b->value = temp.value;
  b->space = temp.space;
  b->length = temp.length;
  return (0);
}

int CMP_Move(CMPInt *source, CMPInt *destination)
{
  int status, length;

  length = source->length;
  if (destination->space < length) {
    if ((status = CMP_reallocNoCopy(length, destination)) != 0)
      return (status);
  }
  T_memcpy((POINTER)destination->value, (POINTER)source->value, length * sizeof(CMPWord));
  destination->length = length;
  return (0);
}

int CMP_Compare(CMPInt *a, CMPInt *b)
{
  int i, aLength = a->length, bLength = b->length;
  CMPWord *aValue = a->value, *bValue = b->value;

  if (aLength == bLength) {
    i = aLength - 1;
    while (i >= 0 && aValue[i] == bValue[i])
      i--;
    if (i < 0)
      return (0);
    return ((aValue[i] > bValue[i]) ? 1 : -1);
  }
  return ((aLength > bLength) ? 1 : -1);
}

int CMP_AddCMPWord(CMPWord word, CMPInt *number)
{
  int status, i, length;
  CMPWord *value = number->value;

  value[0] += word;
  if (value[0] >= word)
    return (0);
  length = number->length;
  for (i = 1; i < length; i++) {
    value[i]++;
    if (value[i] != 0)
      return (0);
  }
  length++;
  if (number->space < length) {
    if ((status = CMP_realloc(length + 1, number)) != 0)
      return (status);
  }
  number->value[i] = 1;
  number->length = length;
  return (0);
}

int CMP_BitLengthOfCMPInt(CMPInt *number)
{
  CMPWord word;
  int bits, i;

  if (number->value != NULL) {
    i = number->length - 1;
    word = number->value[i] >> 1;
    for (bits = 1; word != 0; bits++)
      word >>= 1;
    return (i * CMP_WORD_SIZE + bits);
  }
  return (0);
}

int CMP_GetBit(int position, CMPInt *number, int *bit)
{
  int word, shift;

  word = position / CMP_WORD_SIZE;
  shift = position - word * CMP_WORD_SIZE;
  if (word < number->length) {
    *bit = (int)((number->value[word] >> shift) & 1);
    return (0);
  }
  *bit = 0;
  return (0);
}

int CMP_ClearBit(int position, CMPInt *number)
{
  int word, shift;

  word = position / CMP_WORD_SIZE;
  shift = position - word * CMP_WORD_SIZE;
  if (word < number->length) {
    number->value[word] &= ~((CMPWord)1 << shift);
    CMP_RecomputeLength(number->length - 1, number);
    return (0);
  }
  return (0);
}

int CMP_SetBit(int position, CMPInt *number)
{
  int status, word, shift;

  word = position / CMP_WORD_SIZE;
  shift = position - word * CMP_WORD_SIZE;
  if (word < number->length) {
    number->value[word] |= (CMPWord)1 << shift;
    return (0);
  }
  {
    if (number->space < word + 1) {
      if ((status = CMP_realloc(word + 2, number)) != 0)
        return (status);
    }
    T_memset((POINTER)&number->value[number->length], 0, (number->space - number->length) * sizeof(CMPWord));
    number->value[word] = (CMPWord)1 << shift;
    CMP_RecomputeLength(word, number);
  }
  return (0);
}

int CMP_CMPWordToCMPInt(CMPWord word, CMPInt *number)
{
  int status;

  if (number->space < 1) {
    if ((status = CMP_reallocNoCopy(2, number)) != 0)
      return (status);
  }
  number->value[0] = word;
  number->length = 1;
  return (0);
}

int CMP_PowerOfTwo(int exponent, CMPInt *number)
{
  int status, word, shift;
  CMPWord bit;

  if (exponent < 0)
    return (260);
  word = exponent / CMP_WORD_SIZE;
  shift = exponent % CMP_WORD_SIZE;
  if (number->space < word + 1) {
    if ((status = CMP_reallocNoCopy(word + 2, number)) != 0)
      return (status);
  }
  number->length = word + 1;
  T_memset((POINTER)number->value, 0, word * sizeof(CMPWord));
  bit = (CMPWord)1 << shift;
  number->value[word] = bit;
  return (0);
}


int CMP_ModExpSpecialExponent(CMPInt *base, CMPInt *exponent, CMPInt *modulus, CMPInt *result, int exponentWord, A_SURRENDER_CTX *surrender)
{
  if (exponentWord < 2) {
    if (exponent->value[0] == 0)
      return (CMP_CMPWordToCMPInt((CMPWord)1, result));
    return (CMP_Move(base, result));
  }
  if (exponent->value[0] == 3)
    return (CMP_ModCube(base, modulus, result, surrender));
  return (CMP_ModMultiply(base, base, modulus, result));
}

int CMP_GetWindowSize(int exponentBits)
{
  if (exponentBits >= 1020)
    return (6);
  if (exponentBits >= 382)
    return (5);
  if (exponentBits >= 80)
    return (4);
  if (exponentBits >= 19)
    return (3);
  return (2);
}

int CMP_ModMultiply(CMPInt *a, CMPInt *b, CMPInt *modulus, CMPInt *result)
{
  int status;
  CMPInt product;

  CMP_Constructor(&product);
  if ((status = CMP_Multiply(a, b, &product)) == 0)
    status = CMP_ModularReduce(&product, modulus, result);
  CMP_Destructor(&product);
  return (status);
}

int CMP_ComputeMontCoeff(CMPInt *modulus, CMPWord *coefficient)
{
  CMPWord word, power, inverse, mask;
  int i;

  word = modulus->value[0];
  if (!(word & 1))
    return (263);
  mask = 3;
  power = 2;
  inverse = 1;
  if ((word & mask) > power)
    inverse = 3;
  for (i = 61; i >= 0; i--) {
    power <<= 1;
    mask |= power;
    if (((word * inverse) & mask) > power)
      inverse += power;
  }
  *coefficient = ~inverse + 1;
  return (0);
}

int CMP_AppendWord(CMPWord word, CMPInt *number)
{
  int status, length;

  length = number->length;
  if (number->value[length - 1] != 0) {
    if (number->space < length + 1) {
      if ((status = CMP_realloc(length + 2, number)) != 0)
        return (status);
    }
    T_memmove((POINTER)&number->value[1], (POINTER)number->value, length * sizeof(CMPWord));
    number->value[0] = word;
    number->length++;
    return (0);
  }
  number->value[0] = word;
  number->length = 1;
  return (0);
}

void CMP_DivideTwoWordsByWord(CMPWord divisor, CMPWord high, CMPWord low, CMPWord *quotient, CMPWord *remainder)
{
  CMPWord quotientHigh, remainderHigh, quotientLow, remainderLow;

  if (high < divisor) {
    CMP_DivOneAndHalfWordsByWord(divisor, high, low, &quotientHigh, &remainderHigh);
    CMP_DivOneAndHalfWordsByWord(divisor, remainderHigh, low << 32, &quotientLow, &remainderLow);
    *quotient = (quotientHigh << 32) + quotientLow;
    *remainder = remainderLow;
  }
  else {
    *quotient = (CMPWord)-1;
    *remainder = 0;
  }
}

int CMP_AbsDifference(CMPInt *a, CMPInt *b, int *sign, CMPInt *result)
{
  if (CMP_Compare(a, b) >= 0) {
    *sign = 1;
    return (CMP_Subtract(a, b, result));
  }
  *sign = -1;
  return (CMP_Subtract(b, a, result));
}

int CMP_ShiftRightByCMPWords(int words, CMPInt *number)
{
  number->length -= words;
  if (number->length > 0) {
    T_memmove((POINTER)number->value, (POINTER)&number->value[words], number->length * sizeof(CMPWord));
    return (0);
  }
  else {
    number->length = 1;
    number->value[0] = 0;
  }
  return (0);
}

int CMP_ShiftRightByBits(int bits, CMPInt *number)
{
  int status, words, i, last, up;
  CMPWord *value;

  if (bits <= 0)
    return (0);
  if (bits >= CMP_WORD_SIZE) {
    words = bits / CMP_WORD_SIZE;
    if ((status = CMP_ShiftRightByCMPWords(words, number)) != 0)
      return (status);
    if ((bits -= words * CMP_WORD_SIZE) == 0)
      return (0);
  }
  value = number->value;
  last = number->length - 1;
  up = CMP_WORD_SIZE - bits;
  for (i = 0; i < last; i++)
    value[i] = (value[i] >> bits) | (value[i + 1] << up);
  value[last] >>= bits;
  if (value[last] == 0 && last != 0)
    number->length--;
  return (0);
}

int CMP_RecomputeLength(int last, CMPInt *number)
{
  while (number->value[last] == 0 && last > 0)
    last--;
  number->length = last + 1;
  return (0);
}

int CMP_GetOffsetOfMSB(CMPInt *number, int *offset)
{
  int i;
  CMPWord word;

  word = number->value[number->length - 1];
  i = 0;
  if (word != 0) {
    while (!(word & CMP_TOP_BIT)) {
      word <<= 1;
      i++;
    }
    *offset = i;
    return (0);
  }
  *offset = CMP_WORD_SIZE;
  return (0);
}

int CMP_ShiftRight1Bit(CMPInt *number)
{
  int i, last;
  CMPWord *value;

  value = number->value;
  last = number->length - 1;
  for (i = 0; i < last; i++)
    value[i] = (value[i] >> 1) | (value[i + 1] << 63);
  value[last] >>= 1;
  if (value[last] == 0 && last != 0)
    number->length--;
  return (0);
}

int CMP_ShiftRight1BitNotInPlace(CMPInt *source, CMPInt *destination)
{
  int status, i, last, length;
  CMPWord *sourceValue, *value;

  length = source->length;
  if (destination->space < length) {
    if ((status = CMP_reallocNoCopy(length, destination)) != 0)
      return (status);
  }
  last = source->length - 1;
  sourceValue = source->value;
  value = destination->value;
  destination->length = length;
  for (i = 0; i < last; i++)
    value[i] = (sourceValue[i] >> 1) | (sourceValue[i + 1] << 63);
  value[last] = sourceValue[last] >> 1;
  if (value[last] == 0 && last != 0)
    destination->length--;
  return (0);
}

int CMP_IsCMPEven(CMPInt *number)
{
  return (!(int)(number->value[0] & 1));
}

int CMP_IsCMPOdd(CMPInt *number)
{
  return ((int)(number->value[0] & 1));
}

int CMP_SubtractCMPWord(CMPWord word, CMPInt *number)
{
  int i, last;
  CMPWord *value = number->value;

  if (value[0] >= word) {
    value[0] -= word;
    return (0);
  }
  value[0] -= word;
  last = number->length - 1;
  for (i = 1; i <= last; i++) {
    if (--value[i] != (CMPWord)-1)
      break;
  }
  if (i < last)
    return (0);
  if (i > last)
    return (265);
  if (value[i] == 0)
    number->length--;
  return (0);
}
