#include "cmp.h"

/* Addition, subtraction and shifts of big numbers */

int CMP_Add(CMPInt *a, CMPInt *b, CMPInt *sum)
{
  int status, longerLen, shorterLen, i;
  CMPWord *longer, *shorter, *value, word, carry;

  if (a->length >= b->length) {
    longer = a->value;
    longerLen = a->length;
    shorter = b->value;
    shorterLen = b->length;
  }
  else {
    longer = b->value;
    longerLen = b->length;
    shorter = a->value;
    shorterLen = a->length;
  }
  if (sum->space < longerLen) {
    if ((status = CMP_reallocNoCopy(longerLen + 1, sum)) != 0)
      return (status);
  }
  value = sum->value;
  carry = 0;
  for (i = 0; i < shorterLen; i++) {
    word = *shorter + *longer++;
    *value = word + carry;
    carry = 0;
    if (word < *shorter++ || *value < word)
      carry = 1;
    value++;
  }
  for (; i < longerLen; i++) {
    *value = *longer + carry;
    carry = *value < *longer;
    longer++;
    value++;
  }
  sum->length = i;
  if (carry == 0)
    return (0);
  i++;
  if (sum->space < i) {
    if ((status = CMP_realloc(i, sum)) != 0)
      return (status);
  }
  sum->length = i;
  sum->value[longerLen] = 1;
  return (0);
}

int CMP_AddInPlace(CMPInt *a, CMPInt *b)
{
  int status, i;
  CMPWord *aValue, *value, word, result, carry;

  if (b->length < a->length) {
    i = a->length;
    if (b->space < i) {
      if ((status = CMP_realloc(i + 1, b)) != 0)
        return (status);
    }
    T_memset((POINTER)&b->value[b->length], 0, (i - b->length) * sizeof(CMPWord));
    b->length = i;
  }
  value = b->value;
  carry = 0;
  aValue = a->value;
  for (i = 0; i < a->length; i++) {
    word = *value + *aValue;
    result = word + carry;
    carry = 0;
    *value++ = result;
    if (word < *aValue++ || result < word)
      carry = 1;
  }
  if (carry == 0)
    return (0);
  while (i < b->length) {
    *value += carry;
    carry = (*value == 0);
    if (carry == 0)
      break;
    i++;
    value++;
  }
  if (carry == 0)
    return (0);
  i = b->length + 1;
  if (b->space < i) {
    if ((status = CMP_realloc(i, b)) != 0)
      return (status);
  }
  b->value[i - 1] = 1;
  b->length = i;
  return (0);
}

int CMP_Subtract(CMPInt *a, CMPInt *b, CMPInt *difference)
{
  int status, i, aLen, bLen, borrow;
  CMPWord *aValue, *bValue, *value, word;

  aLen = a->length;
  aValue = a->value;
  bLen = b->length;
  bValue = b->value;
  if (aLen < bLen)
    return (CMP_ERR_NEGATIVE_RESULT);
  if (difference->space < aLen) {
    if ((status = CMP_reallocNoCopy(aLen + 1, difference)) != 0)
      return (status);
  }
  value = difference->value;
  value[0] = aValue[0] - bValue[0];
  borrow = aValue[0] < value[0];
  for (i = 1; i < bLen; i++) {
    word = aValue[i] - bValue[i];
    if (!borrow) {
      value[i] = word;
      borrow = aValue[i] < word;
    }
    else {
      word--;
      value[i] = word;
      borrow = aValue[i] <= word;
    }
  }
  if (i == aLen) {
    if (borrow)
      return (CMP_ERR_NEGATIVE_RESULT);
    return (CMP_RecomputeLength(aLen - 1, difference));
  }
  if (!borrow) {
    T_memcpy((POINTER)&value[i], (POINTER)&aValue[i], (aLen - i) * sizeof(CMPWord));
    difference->length = aLen;
  }
  else {
    for (; i < aLen; i++) {
      value[i] = aValue[i] - borrow;
      borrow = aValue[i] < value[i];
    }
    if (borrow)
      return (CMP_ERR_NEGATIVE_RESULT);
    CMP_SET_LENGTH(difference, aLen);
  }
  return (0);
}

/* b = b - a */
int CMP_SubtractInPlace(CMPInt *a, CMPInt *b)
{
  int i, j, aLen, bLen, borrow;
  CMPWord *aValue, *value, word;

  value = b->value;
  aValue = a->value;
  aLen = a->length;
  bLen = b->length;
  borrow = 0;
  if (bLen < aLen)
    return (CMP_ERR_NEGATIVE_RESULT);
  for (i = 0; i < aLen; i++) {
    word = value[i];
    value[i] = word - aValue[i];
    borrow = word < value[i];
    if (borrow) {
      for (j = i + 1; j < bLen; j++) {
        word = value[j];
        value[j] = word - 1;
        borrow = word < value[j];
        if (!borrow)
          break;
      }
    }
  }
  if (borrow)
    return (CMP_ERR_NEGATIVE_RESULT);
  CMP_TRIM(b);
  return (0);
}

int CMP_SubtractSigned(CMPInt *a, int aSign, CMPInt *b, int bSign, CMPInt *result, int *sign)
{
  if (CMP_Compare(a, b) >= 0) {
    *sign = aSign;
    if (aSign == bSign)
      return (CMP_Subtract(a, b, result));
    return (CMP_Add(a, b, result));
  }
  *sign = -bSign;
  if (aSign == bSign)
    return (CMP_Subtract(b, a, result));
  return (CMP_Add(a, b, result));
}

int CMP_ShiftLeftByBits(int bits, CMPInt *number)
{
  int status, words, i, down;
  CMPWord *value, word, overflow;

  if (bits <= 0)
    return (0);
  if (bits >= CMP_WORD_SIZE) {
    words = bits / CMP_WORD_SIZE;
    if ((status = CMP_ShiftLeftByCMPWords(words, number)) != 0)
      return (status);
    if ((bits -= words * CMP_WORD_SIZE) == 0)
      return (0);
  }
  i = number->length;
  value = number->value;
  down = CMP_WORD_SIZE - bits;
  overflow = value[i - 1] >> down;
  if (overflow != 0) {
    if (number->space < i + 1) {
      if ((status = CMP_realloc(i + 2, number)) != 0)
        return (status);
      value = number->value;
    }
    value[i] = overflow;
    number->length++;
    value = number->value;
  }
  i--;
  if (i == 0) {
    value[0] <<= bits;
    return (0);
  }
  value[i] <<= bits;
  while (i-- > 0) {
    word = value[i];
    value[i] = word << bits;
    value[i + 1] |= word >> down;
  }
  return (0);
}

