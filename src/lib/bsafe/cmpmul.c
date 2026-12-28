#include "cmp.h"

/* Multiplication and division of big numbers; words are multiplied in halves of 32 bits */

#define HALF_BITS 32
#define LOW_HALF(word) ((word) & 0xffffffffUL)
#define HIGH_HALF(word) ((word) >> HALF_BITS)

int CMP_Multiply(CMPInt *a, CMPInt *b, CMPInt *product)
{
  int status, i, aLen, bLen, length;
  CMPWord *value;

  bLen = b->length;
  aLen = a->length;
  length = bLen + aLen;
  if (product->space < length) {
    if ((status = CMP_reallocNoCopy(length, product)) != 0)
      return (status);
  }
  value = product->value;
  T_memset((POINTER)value, 0, length * sizeof(CMPWord));
  for (i = 0; i < aLen; i++)
    CMP_VectorMultiply(a->value[i], b, 0, bLen, product, i);
  while (length > 0) {
    length--;
    if (value[length] != 0)
      break;
  }
  length++;
  product->length = length;
  return (0);
}

/* product[offset...] += word * b[start...] */
void CMP_VectorMultiply(CMPWord word, CMPInt *b, int start, int length, CMPInt *product, int offset)
{
  int i;
  CMPWord *bValue, *value, wordLow, wordHigh, bLow, bHigh, low, high, middle, middle2, carry;

  bValue = &b->value[start];
  value = &product->value[offset];
  carry = 0;
  for (i = 0; i < length; i++) {
    wordHigh = HIGH_HALF(word);
    wordLow = LOW_HALF(word);
    bLow = LOW_HALF(bValue[i]);
    bHigh = HIGH_HALF(bValue[i]);
    low = wordLow * bLow;
    high = wordHigh * bHigh;
    middle = wordLow * bHigh;
    middle2 = middle + bLow * wordHigh;
    if (middle2 < middle)
      high += (CMPWord)1 << HALF_BITS;
    high += HIGH_HALF(middle2);
    middle2 <<= HALF_BITS;
    low += middle2;
    high += low < middle2;
    low += value[i];
    high += low < value[i];
    low += carry;
    high += low < carry;
    value[i] = low;
    carry = high;
  }
  value[i] += carry;
  if (value[i] < carry) {
    i++;
    while (value[i] == (CMPWord)-1) {
      value[i] = 0;
      i++;
    }
    value[i]++;
  }
}

/* result += the squares of the words of a, each at twice its place */
void CMP_AddInTrace(CMPInt *a, CMPInt *result)
{
  int i, j;
  CMPWord *aValue, *value, wordLow, wordHigh, low, high, middle, middle2, carry;

  carry = 0;
  value = result->value;
  aValue = a->value;
  j = 0;
  for (i = 0; i < a->length; i++) {
    wordLow = LOW_HALF(aValue[i]);
    wordHigh = HIGH_HALF(aValue[i]);
    low = wordLow * wordLow;
    high = wordHigh * wordHigh;
    middle = wordLow * wordHigh;
    middle2 = middle << 1;
    if (middle2 < middle)
      high += (CMPWord)1 << HALF_BITS;
    high += HIGH_HALF(middle2);
    middle2 <<= HALF_BITS;
    low += middle2;
    high += low < middle2;
    low += value[j];
    high += low < value[j];
    low += carry;
    high += low < carry;
    value[j] = low;
    high += value[j + 1];
    carry = high < value[j + 1];
    value[j + 1] = high;
    j += 2;
  }
  if (carry) {
    while (value[j] == (CMPWord)-1) {
      value[j] = 0;
      j++;
    }
    value[j]++;
  }
}

int CMP_MontProduct(CMPInt *a, CMPInt *b, CMPInt *modulus, CMPWord coefficient, CMPInt *result)
{
  int status, i, aLen, length, doubleLength;
  CMPWord *aValue, *value;

  length = modulus->length;
  doubleLength = 2 * length;
  if (result->space < doubleLength + 3) {
    if ((status = CMP_reallocNoCopy(doubleLength + 3, result)) != 0)
      return (status);
  }
  value = result->value;
  T_memset((POINTER)value, 0, (doubleLength + 3) * sizeof(CMPWord));
  result->length = 1;
  aLen = a->length;
  aValue = a->value;
  for (i = 0; i < aLen; i++) {
    CMP_VectorMultiply(aValue[i], b, 0, b->length, result, i);
    CMP_VectorMultiply(value[i] * coefficient, modulus, 0, length, result, i);
  }
  for (; i < length; i++)
    CMP_VectorMultiply(value[i] * coefficient, modulus, 0, length, result, i);
  result->length = doubleLength + 1;
  CMP_ShiftRightByCMPWords(length, result);
  CMP_RecomputeLength(length, result);
  if (CMP_Compare(result, modulus) >= 0) {
    if ((status = CMP_SubtractInPlace(modulus, result)) != 0)
      return (status);
  }
  return (0);
}

int CMP_MontSquare(CMPInt *a, CMPInt *modulus, CMPWord coefficient, CMPInt *result)
{
  int status, i, last, length, order;
  CMPWord *value;

  length = modulus->length;
  i = a->length;
  if (result->space < 2 * length + 3) {
    if ((status = CMP_reallocNoCopy(2 * length + 3, result)) != 0)
      return (status);
  }
  value = result->value;
  T_memset((POINTER)value, 0, (2 * length + 3) * sizeof(CMPWord));
  result->length = 1;
  last = i - 1;
  for (i = 0; i < last; i++)
    CMP_VectorMultiply(a->value[i], a, i + 1, a->length - i - 1, result, 2 * i + 1);
  if ((status = CMP_RecomputeLength(2 * length, result)) != 0)
    return (status);
  if ((status = CMP_ShiftLeftByBits(1, result)) != 0)
    return (status);
  CMP_AddInTrace(a, result);
  for (i = 0; i < length; i++)
    CMP_VectorMultiply(value[i] * coefficient, modulus, 0, length, result, i);
  result->length = 2 * length + 1;
  CMP_ShiftRightByCMPWords(length, result);
  CMP_RecomputeLength(length, result);
  order = CMP_Compare(modulus, result);
  if (order < 0) {
    if ((status = CMP_SubtractInPlace(modulus, result)) != 0)
      return (status);
  }
  else if (order == 0) {
    result->value[0] = 0;
    result->length = 1;
  }
  return (0);
}

/* the high three halves of "high" and "low" divided by "divisor" */
void CMP_DivOneAndHalfWordsByWord(CMPWord divisor, CMPWord high, CMPWord low, CMPWord *quotient, CMPWord *remainder)
{
  CMPWord divisorLow, divisorHigh, quotientLow, quotientHigh, guess, number, numberHigh, productLow, productHigh, middle, middle2;

  divisorHigh = HIGH_HALF(divisor);
  divisorLow = LOW_HALF(divisor);
  number = (high << HALF_BITS) | HIGH_HALF(low);
  numberHigh = HIGH_HALF(high);
  guess = high / divisorHigh;
  quotientLow = LOW_HALF(guess);
  quotientHigh = HIGH_HALF(guess);
  productLow = quotientLow * divisorLow;
  productHigh = quotientHigh * divisorHigh;
  middle = quotientLow * divisorHigh;
  middle2 = middle + divisorLow * quotientHigh;
  if (middle2 < middle)
    productHigh += (CMPWord)1 << HALF_BITS;
  productHigh += HIGH_HALF(middle2);
  middle2 <<= HALF_BITS;
  productLow += middle2;
  productHigh += productLow < middle2;
  while (numberHigh < productHigh || (productHigh == numberHigh && number < productLow)) {
    guess--;
    if (productLow >= divisor)
      productLow -= divisor;
    else {
      productHigh--;
      productLow = ~(divisor - productLow) + 1;
    }
  }
  *remainder = (number >= productLow) ? number - productLow : ~(productLow - number) + 1;
  *quotient = guess;
}

int CMP_CMPWordModularReduce(CMPInt *number, CMPWord divisor, CMPWord *remainder)
{
  int i;
  CMPWord halfRemainder, word, low, high;

  if (divisor == 0)
    return (263);
  if ((divisor & 0xffffffff00000000UL) != 0)
    return (CMP_FullCMPWordModReduce(number, divisor, remainder));
  halfRemainder = ((CMPWord)1 << HALF_BITS) % divisor;
  word = number->value[number->length - 1];
  high = (word & 0xffffffff00000000UL) >> HALF_BITS;
  low = LOW_HALF(word);
  *remainder = high % divisor;
  *remainder = *remainder * halfRemainder + low;
  *remainder = *remainder % divisor;
  for (i = number->length - 2; i >= 0; i--) {
    word = number->value[i];
    high = (word & 0xffffffff00000000UL) >> HALF_BITS;
    low = LOW_HALF(word);
    *remainder = *remainder * halfRemainder + high;
    *remainder = *remainder % divisor;
    *remainder = *remainder * halfRemainder + low;
    *remainder = *remainder % divisor;
  }
  return (0);
}
