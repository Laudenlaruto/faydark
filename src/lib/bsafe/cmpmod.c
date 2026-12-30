#include "cmp.h"

#define HALF_BITS 32
int CMP_ModExpPrecomp1(CMPInt *, int *, int, int, int, CMPInt *, CMPWord, CMPInt *, A_SURRENDER_CTX *);
int CMP_ModExpPrecomp2(CMPInt *, int, int *, int, CMPWord, CMPInt *, CMPInt *, CMPInt *, A_SURRENDER_CTX *);
int CMP_ConvertFromMont(CMPInt *, CMPInt *, CMPWord, CMPInt *);
int CMP_AddCMPWord(CMPWord, CMPInt *);
int CMP_SubtractCMPWord(CMPWord, CMPInt *);
int CMP_AppendWord(CMPWord, CMPInt *);
int CMP_MontSquare(CMPInt *, CMPInt *, CMPWord, CMPInt *);
#define IS_ZERO(number) ((number)->value[(number)->length - 1] == 0)

int CMP_ModCube(CMPInt *base, CMPInt *modulus, CMPInt *result, A_SURRENDER_CTX *surrender)
{
  int status;
  CMPInt product, quotient;

  CMP_Constructor(&product);
  CMP_Constructor(&quotient);
  do {
    if ((status = CMP_Multiply(base, base, &product)) != 0)
      break;
    if ((status = CMP_Divide(&product, modulus, &quotient, result)) != 0)
      break;
    if ((status = CheckSurrender(surrender)) != 0)
      break;
    if ((status = CMP_Multiply(base, result, &product)) != 0)
      break;
    status = CMP_Divide(&product, modulus, &quotient, result);
  } while (0);
  CMP_Destructor(&product);
  CMP_Destructor(&quotient);
  return (status);
}

int CMP_ModAdd(CMPInt *a, CMPInt *b, CMPInt *modulus, CMPInt *result)
{
  int status;
  CMPInt remainder;

  CMP_Constructor(&remainder);
  do {
    if ((status = CMP_Add(a, b, result)) != 0)
      break;
    if (CMP_Compare(result, modulus) < 0)
      break;
    if ((status = CMP_SubtractInPlace(modulus, result)) != 0)
      break;
    if (CMP_Compare(result, modulus) < 0)
      break;
    if ((status = CMP_ModularReduce(result, modulus, &remainder)) != 0)
      break;
    status = CMP_Move(&remainder, result);
  } while (0);
  CMP_Destructor(&remainder);
  return (status);
}

int CMP_ModInvert(CMPInt *number, CMPInt *modulus, CMPInt *inverse)
{
  int status;
  CMPInt coefficient, gcd;

  CMP_Constructor(&coefficient);
  CMP_Constructor(&gcd);
  do {
    if (CMP_Compare(number, modulus) >= 0) {
      status = (modulus->value[modulus->length - 1] == 0) ? 263 : 264;
      break;
    }
    if ((status = CMP_ComputeExtendedGCD(number, modulus, inverse, &coefficient, &gcd)) != 0)
      break;
    if (gcd.length != 1 || gcd.value[0] != 1)
      status = 267;
  } while (0);
  CMP_Destructor(&coefficient);
  CMP_Destructor(&gcd);
  return (status);
}

int CMP_ModSubtract(CMPInt *a, CMPInt *b, CMPInt *modulus, CMPInt *result)
{
  int status;
  CMPInt temp;

  CMP_Constructor(&temp);
  do {
    if (CMP_Compare(a, b) >= 0) {
      if ((status = CMP_Subtract(a, b, result)) != 0)
        break;
      if (CMP_Compare(result, modulus) < 0)
        break;
      if ((status = CMP_ModularReduce(result, modulus, &temp)) != 0)
        break;
      status = CMP_Move(&temp, result);
      break;
    }
    if ((status = CMP_Subtract(b, a, &temp)) != 0)
      break;
    if (CMP_Compare(&temp, modulus) <= 0) {
      status = CMP_Subtract(modulus, &temp, result);
      break;
    }
    if ((status = CMP_Move(&temp, result)) != 0)
      break;
    if ((status = CMP_ModularReduce(result, modulus, &temp)) != 0)
      break;
    if (temp.length == 1 && temp.value[0] == 0) {
      result->length = 1;
      result->value[0] = 0;
      break;
    }
    status = CMP_Subtract(modulus, &temp, result);
  } while (0);
  CMP_Destructor(&temp);
  return (status);
}

int CMP_ShiftLeftByCMPWords(int words, CMPInt *number)
{
  int status, length, newLength;
  CMPInt copy;

  if (words <= 0)
    return (0);
  length = number->length;
  newLength = length + words;
  if (number->space < newLength) {
    do {
      CMP_Constructor(&copy);
      if ((status = CMP_Move(number, &copy)) != 0)
        break;
      if ((status = CMP_reallocNoCopy(newLength + 1, number)) != 0)
        break;
      T_memset((POINTER)number->value, 0, words * sizeof(CMPWord));
      T_memcpy((POINTER)&number->value[words], (POINTER)copy.value, length * sizeof(CMPWord));
      CMP_SET_LENGTH(number, newLength);
    } while (0);
    CMP_Destructor(&copy);
    return (status);
  }
  T_memmove((POINTER)&number->value[words], (POINTER)number->value, length * sizeof(CMPWord));
  T_memset((POINTER)number->value, 0, words * sizeof(CMPWord));
  CMP_SET_LENGTH(number, newLength);
  return (0);
}

int CMP_ComputeWindowTable(CMPInt *exponent, int *windowSize, int **table, int *tableLen, int *maxWindow)
{
  int status, i, position, largest, bitCount, window;

  largest = 0;
  do {
    if (*table != NULL) {
      status = 260;
      break;
    }
    position = CMP_BitLengthOfCMPInt(exponent);
    *windowSize = CMP_GetWindowSize(position);
    *tableLen = 2 * ((position + *windowSize - 2) / *windowSize) + 2;
    if ((*table = (int *)T_malloc(*tableLen * sizeof(int))) == NULL) {
      *tableLen = 0;
      status = CMP_ERR_ALLOC;
      break;
    }
    T_memset((POINTER)*table, 0, *tableLen * sizeof(int));
    position -= 2;
    i = 0;
    do {
      if ((status = CMP_GetBitsAtIndex(exponent, position, *windowSize, &bitCount, &window)) != 0)
        break;
      position -= bitCount;
      (*table)[i] = bitCount;
      (*table)[i + 1] = window;
      i += 2;
      if (largest < window)
        largest = window;
    } while (position >= 0);
  } while (0);
  *maxWindow = largest;
  return (status);
}

int CMP_ModExp(CMPInt *base, CMPInt *exponent, CMPInt *modulus, CMPInt *result, A_SURRENDER_CTX *surrender)
{
  int status, bits, windowSize, *table, tableLen, maxWindow;
  CMPWord coefficient;

  tableLen = 0;
  maxWindow = 0;
  table = NULL;
  do {
    if ((status = CheckSurrender(surrender)) != 0)
      break;
    if (CMP_Compare(base, modulus) >= 0) {
      status = 264;
      break;
    }
    bits = CMP_BitLengthOfCMPInt(exponent);
    if (bits < 2)
      return (CMP_ModExpSpecialExponent(base, exponent, modulus, result, bits, surrender));
    if ((status = CMP_ComputeMontCoeff(modulus, &coefficient)) != 0)
      break;
    if ((status = CMP_ComputeWindowTable(exponent, &windowSize, &table, &tableLen, &maxWindow)) != 0)
      break;
    status = CMP_ModExpPrecomp1(base, table, tableLen, windowSize, maxWindow, modulus, coefficient, result, surrender);
  } while (0);
  if (table != NULL) {
    T_memset((POINTER)table, 0, tableLen * sizeof(int));
    T_free((POINTER)table);
  }
  return (status);
}

int CMP_EstimateMSWQuotient(CMPInt *dividend, CMPInt *divisor, CMPInt *quotient, CMPInt *product)
{
  int status, length, divisorLength;
  CMPInt high, divisorHigh;
  CMPWord rest, guess;

  CMP_Constructor(&high);
  CMP_Constructor(&divisorHigh);
  do {
    divisorLength = divisor->length;
    length = dividend->length;
    if (length <= divisorLength) {
      if (product->space < 1) {
        if ((status = CMP_reallocNoCopy(2, product)) != 0)
          break;
      }
      product->value[0] = 0;
      product->length = 1;
      if (quotient->space < 1) {
        if ((status = CMP_reallocNoCopy(2, quotient)) != 0)
          break;
      }
      quotient->value[0] = 0;
      quotient->length = 1;
      status = 0;
      break;
    }
    if ((status = CMP_Move(dividend, &high)) != 0)
      break;
    if ((status = CMP_Move(divisor, &divisorHigh)) != 0)
      break;
    CMP_ShiftRightByCMPWords((length - 3 < 0) ? 0 : length - 3, &high);
    CMP_ShiftRightByCMPWords((divisorLength - 2 < 0) ? 0 : divisorLength - 2, &divisorHigh);
    CMP_DivideTwoWordsByWord(divisorHigh.value[divisorHigh.length - 1], high.value[high.length - 1], high.value[high.length - 2], &guess,
      &rest);
    quotient->value[0] = guess;
    quotient->length = 1;
    CMP_Multiply(quotient, divisor, product);
  } while (0);
  CMP_Destructor(&high);
  CMP_Destructor(&divisorHigh);
  return (status);
}

int CMP_ModularReduce(CMPInt *number, CMPInt *modulus, CMPInt *remainder)
{
  int status, i, shift, length, modulusLength;
  CMPInt quotient, product;

  CMP_Constructor(&quotient);
  CMP_Constructor(&product);
  do {
    if (CMP_Compare(number, modulus) < 0) {
      status = CMP_Move(number, remainder);
      break;
    }
    if ((status = CMP_GetOffsetOfMSB(modulus, &shift)) != 0)
      break;
    if (shift == CMP_WORD_SIZE) {
      status = 263;
      break;
    }
    if (shift > 0) {
      if ((status = CMP_ShiftLeftByBits(shift, modulus)) != 0)
        break;
      if ((status = CMP_ShiftLeftByBits(shift, number)) != 0)
        break;
    }
    length = number->length;
    modulusLength = modulus->length;
    if ((status = CMP_Move(number, remainder)) != 0)
      break;
    if (length > modulusLength) {
      if ((status = CMP_ShiftRightByCMPWords(length - modulusLength, remainder)) != 0)
        break;
    }
    else {
      if ((status = CMP_SubtractInPlace(modulus, remainder)) != 0)
        break;
    }
    if ((status = CMP_reallocNoCopy(length, &product)) != 0)
      break;
    if ((status = CMP_reallocNoCopy(2, &quotient)) != 0)
      break;
    for (i = length - modulusLength - 1; i >= 0; i--) {
      if (CMP_Compare(remainder, modulus) >= 0) {
        if ((status = CMP_SubtractInPlace(modulus, remainder)) != 0)
          break;
      }
      if ((status = CMP_AppendWord(number->value[i], remainder)) != 0)
        break;
      if (remainder->length > modulusLength) {
        if ((status = CMP_EstimateMSWQuotient(remainder, modulus, &quotient, &product)) != 0)
          break;
        while (CMP_Compare(&product, remainder) > 0) {
          if ((status = CMP_SubtractInPlace(modulus, &product)) != 0)
            break;
        }
        if (status != 0)
          break;
        if ((status = CMP_SubtractInPlace(&product, remainder)) != 0)
          break;
      }
    }
    if (status != 0)
      break;
    if (shift > 0) {
      CMP_ShiftRightByBits(shift, remainder);
      CMP_ShiftRightByBits(shift, number);
      CMP_ShiftRightByBits(shift, modulus);
    }
    if (CMP_Compare(remainder, modulus) >= 0)
      status = CMP_SubtractInPlace(modulus, remainder);
  } while (0);
  CMP_Destructor(&quotient);
  CMP_Destructor(&product);
  return (status);
}

int CMP_FullCMPWordModReduce(CMPInt *number, CMPWord divisor, CMPWord *remainder)
{
  int status, i;
  CMPInt modulus, factor, rest, product;
  CMPWord wordRemainder;

  wordRemainder = -divisor;
  CMP_Constructor(&modulus);
  CMP_Constructor(&factor);
  CMP_Constructor(&rest);
  CMP_Constructor(&product);
  if (wordRemainder >= divisor)
    wordRemainder %= divisor;
  do {
    if ((status = CMP_reallocNoCopy(1, &modulus)) != 0)
      break;
    modulus.value[0] = divisor;
    modulus.length = 1;
    if ((status = CMP_reallocNoCopy(1, &factor)) != 0)
      break;
    factor.value[0] = wordRemainder;
    factor.length = 1;
    if ((status = CMP_reallocNoCopy(2, &product)) != 0)
      break;
    product.value[0] = number->value[number->length - 1];
    product.length = 1;
    if ((status = CMP_ModularReduce(&product, &modulus, &rest)) != 0)
      break;
    for (i = number->length - 2; i >= 0; i--) {
      if ((status = CMP_Multiply(&factor, &rest, &product)) != 0)
        break;
      if ((status = CMP_AddCMPWord(number->value[i], &product)) != 0)
        break;
      if ((status = CMP_ModularReduce(&product, &modulus, &rest)) != 0)
        break;
    }
  } while (0);
  if (status == 0)
    *remainder = rest.value[0];
  CMP_Destructor(&modulus);
  CMP_Destructor(&factor);
  CMP_Destructor(&rest);
  CMP_Destructor(&product);
  return (status);
}

int CMP_ComputeGCD(CMPInt *a, CMPInt *b, CMPInt *gcd)
{
  int status, last;
  CMPInt x, y;

  CMP_Constructor(&x);
  CMP_Constructor(&y);
  do {
    if (CMP_Compare(a, b) >= 0) {
      if ((status = CMP_Move(a, &x)) != 0)
        break;
      if ((status = CMP_Move(b, gcd)) != 0)
        break;
    }
    else {
      if ((status = CMP_Move(b, &x)) != 0)
        break;
      if ((status = CMP_Move(a, gcd)) != 0)
        break;
    }
    last = 3;
    while (!IS_ZERO(gcd)) {
      if ((status = CMP_ModularReduce(&x, gcd, &y)) != 0)
        break;
      last = 0;
      if (IS_ZERO(&y))
        break;
      if ((status = CMP_ModularReduce(gcd, &y, &x)) != 0)
        break;
      last = 2;
      if (IS_ZERO(&x))
        break;
      if ((status = CMP_ModularReduce(&y, &x, gcd)) != 0)
        break;
      last = 1;
    }
    if (status != 0)
      break;
    switch (last) {
      case 1:
        status = CMP_Move(&x, gcd);
        break;
      case 2:
        status = CMP_Move(&y, gcd);
        break;
      case 3:
        if (IS_ZERO(&x))
          status = 266;
        else
          status = CMP_Move(&x, gcd);
        break;
    }
  } while (0);
  CMP_Destructor(&x);
  CMP_Destructor(&y);
  return (status);
}

/* gcd = the greatest common divisor of a and b, with inverse * a - coefficient * b = +-gcd */
int CMP_ComputeExtendedGCD(CMPInt *a, CMPInt *b, CMPInt *inverse, CMPInt *coefficient, CMPInt *gcd)
{
  int status, last, previousSign, sign;
  CMPInt x, y, previous, temp, product, *larger, *smaller;
  int swapped;

  sign = 1;
  previousSign = 1;
  swapped = 0;
  CMP_Constructor(&x);
  CMP_Constructor(&y);
  CMP_Constructor(&previous);
  CMP_Constructor(&temp);
  CMP_Constructor(&product);
  do {
    if (CMP_Compare(a, b) >= 0) {
      larger = a;
      smaller = b;
      if ((status = CMP_Move(a, &x)) != 0)
        break;
      if ((status = CMP_Move(b, &y)) != 0)
        break;
      swapped = 1;
    }
    else {
      larger = b;
      smaller = a;
      if ((status = CMP_Move(b, &x)) != 0)
        break;
      if ((status = CMP_Move(a, &y)) != 0)
        break;
      swapped = 0;
    }
    if ((status = CMP_reallocNoCopy(1, &previous)) != 0)
      break;
    previous.length = 1;
    previous.value[0] = 1;
    if (inverse->space < 1) {
      if ((status = CMP_reallocNoCopy(1, inverse)) != 0)
        break;
    }
    inverse->length = 1;
    inverse->value[0] = 0;
    if (IS_ZERO(smaller)) {
      if (IS_ZERO(larger)) {
        status = 266;
        break;
      }
      if ((status = CMP_Move(larger, gcd)) != 0)
        break;
      if (coefficient->space < 1) {
        if ((status = CMP_reallocNoCopy(1, coefficient)) != 0)
          break;
      }
      coefficient->length = 1;
      coefficient->value[0] = 1;
      break;
    }
    if ((status = CMP_Divide(&x, &y, coefficient, gcd)) != 0)
      break;
    if (IS_ZERO(gcd)) {
      coefficient->length = 1;
      coefficient->value[0] = 1;
      status = CMP_Move(smaller, gcd);
      break;
    }
    do {
      if ((status = CMP_UpdateCoefficients(&temp, &product, coefficient, &previousSign, &sign, &previous, inverse)) != 0)
        break;
      if ((status = CMP_Divide(&y, gcd, coefficient, &x)) != 0)
        break;
      last = 1;
      if (IS_ZERO(&x))
        break;
      if ((status = CMP_UpdateCoefficients(&temp, &product, coefficient, &previousSign, &sign, &previous, inverse)) != 0)
        break;
      if ((status = CMP_Divide(gcd, &x, coefficient, &y)) != 0)
        break;
      last = 2;
      if (IS_ZERO(&y))
        break;
      if ((status = CMP_UpdateCoefficients(&temp, &product, coefficient, &previousSign, &sign, &previous, inverse)) != 0)
        break;
      if ((status = CMP_Divide(&x, &y, coefficient, gcd)) != 0)
        break;
      last = 0;
    } while (!IS_ZERO(gcd));
    if (status != 0)
      break;
    switch (last) {
      case 0:
        CMP_Move(&y, gcd);
        break;
      case 2:
        CMP_Move(&x, gcd);
        break;
    }
    if ((status = CMP_Multiply(inverse, larger, &temp)) != 0)
      break;
    if (sign > 0) {
      if ((status = CMP_Subtract(&temp, gcd, &product)) != 0)
        break;
    }
    else {
      if ((status = CMP_Add(&temp, gcd, &product)) != 0)
        break;
    }
    if ((status = CMP_Divide(&product, smaller, coefficient, &temp)) != 0)
      break;
    if (sign > 0) {
      if ((status = CMP_Subtract(larger, coefficient, &product)) != 0)
        break;
      status = CMP_Move(&product, coefficient);
    }
    else {
      if ((status = CMP_Subtract(smaller, inverse, &product)) != 0)
        break;
      status = CMP_Move(&product, inverse);
    }
  } while (0);
  if (!swapped && status == 0) {
    if ((status = CMP_Move(inverse, &temp)) == 0) {
      if ((status = CMP_Move(coefficient, inverse)) == 0)
        status = CMP_Move(&temp, coefficient);
    }
  }
  CMP_Destructor(&x);
  CMP_Destructor(&y);
  CMP_Destructor(&previous);
  CMP_Destructor(&temp);
  CMP_Destructor(&product);
  return (status);
}

/* one step for the coefficients: previous, current = current, previous + quotient * current; the signs are kept apart */
int CMP_UpdateCoefficients(CMPInt *next, CMPInt *product, CMPInt *quotient, int *previousSign, int *sign, CMPInt *previous, CMPInt *current)
{
  int status, oldSign, differenceSign;

  oldSign = *previousSign;
  *previousSign = *sign;
  do {
    if ((status = CMP_Multiply(quotient, current, product)) != 0)
      break;
    if (*sign != oldSign) {
      if ((status = CMP_Add(previous, product, next)) != 0)
        break;
      *sign = -*sign;
    }
    else {
      /* retail compares, it does not set the status */
      if (status != CMP_AbsDifference(previous, product, &differenceSign, next))
        break;
      *sign *= differenceSign;
    }
    if ((status = CMP_Move(current, previous)) != 0)
      break;
    status = CMP_Move(next, current);
  } while (0);
  return (status);
}

int CMP_ModExpPrecomp1(CMPInt *base, int *table, int tableLen, int windowSize, int maxWindow, CMPInt *modulus, CMPWord coefficient,
  CMPInt *result, A_SURRENDER_CTX *surrender)
{
  int status, i, count;
  CMPInt square, *powers;

  CMP_Constructor(&square);
  do {
    count = 1 << (windowSize - 1);
    if ((powers = (CMPInt *)T_malloc(count * sizeof(CMPInt))) == NULL) {
      count = 0;
      status = CMP_ERR_ALLOC;
      break;
    }
    for (i = 0; i < count; i++)
      CMP_Constructor(&powers[i]);
    if ((status = CMP_ConvertToMont(base, modulus, &powers[0])) != 0)
      break;
    if (maxWindow != 1) {
      if ((status = CMP_MontSquare(&powers[0], modulus, coefficient, &square)) != 0)
        break;
      if ((status = CheckSurrender(surrender)) != 0)
        break;
      for (i = 1; i < count && 2 * i + 1 <= maxWindow; i++) {
        if ((status = CMP_MontProduct(&powers[i - 1], &square, modulus, coefficient, &powers[i])) != 0)
          break;
      }
      if (status != 0)
        break;
    }
    status = CMP_ModExpPrecomp2(powers, count, table, tableLen, coefficient, &square, modulus, result, surrender);
  } while (0);
  if (powers != NULL) {
    for (i = 0; i < count; i++)
      CMP_Destructor(&powers[i]);
    T_free((POINTER)powers);
  }
  CMP_Destructor(&square);
  return (status);
}

int CMP_ModExpPrecomp2(CMPInt *powers, int powerCount, int *table, int tableLen, CMPWord coefficient, CMPInt *temp, CMPInt *modulus,
  CMPInt *result, A_SURRENDER_CTX *surrender)
{
  int status, i, bits, window, inResult;

  do {
    if ((status = CheckSurrender(surrender)) != 0)
      break;
    if ((status = CMP_Move(&powers[0], temp)) != 0)
      break;
    bits = table[0];
    window = table[1];
    i = 2;
    inResult = 0;
    do {
      if ((status = CheckSurrender(surrender)) != 0)
        break;
      if (inResult == 1) {
        if ((status = CMP_MontSquare(result, modulus, coefficient, temp)) != 0)
          break;
        bits--;
        inResult = 0;
      }
      while (bits > 0) {
        if ((status = CMP_MontSquare(temp, modulus, coefficient, result)) != 0)
          break;
        bits--;
        inResult = 1;
        if (bits <= 0)
          break;
        if ((status = CMP_MontSquare(result, modulus, coefficient, temp)) != 0)
          break;
        bits--;
        inResult = 0;
      }
      if (status != 0)
        break;
      if (window != 0) {
        window = (window - 1) >> 1;
        if (inResult == 0) {
          if ((status = CMP_MontProduct(&powers[window], temp, modulus, coefficient, result)) != 0)
            break;
          inResult = 1;
        }
        else {
          if ((status = CMP_MontProduct(&powers[window], result, modulus, coefficient, temp)) != 0)
            break;
          inResult = 0;
        }
      }
      if (i >= tableLen)
        break;
      bits = table[i];
      window = table[i + 1];
      i += 2;
    } while (bits != 0);
    if (status != 0)
      break;
    if (inResult == 0)
      status = CMP_ConvertFromMont(temp, modulus, coefficient, result);
    else {
      if ((status = CMP_ConvertFromMont(result, modulus, coefficient, temp)) != 0)
        break;
      status = CMP_Move(temp, result);
    }
  } while (0);
  return (status);
}

int CMP_ModExpMultiPrimeCRT(CMPInt *base, int count, CMPInt *primes, CMPInt *exponents, CMPInt *coefficients, CMPInt *result,
  A_SURRENDER_CTX *surrender)
{
  int status, i, sign;
  CMPInt product, temp, **parts;

  parts = NULL;
  CMP_Constructor(&temp);
  CMP_Constructor(&product);
  CMP_SwapContents(&primes[0], &primes[1]);
  CMP_SwapContents(&exponents[0], &exponents[1]);
  do {
    if ((status = CheckSurrender(surrender)) != 0)
      break;
    if ((parts = (CMPInt **)T_malloc(count * sizeof(*parts))) == NULL) {
      status = CMP_ERR_ALLOC;
      break;
    }
    T_memset((POINTER)parts, 0, count * sizeof(*parts));
    for (i = 0; i < count; i++) {
      if (i == 0)
        parts[0] = result;
      else {
        if ((parts[i] = (CMPInt *)T_malloc(sizeof(CMPInt))) == NULL) {
          status = CMP_ERR_ALLOC;
          break;
        }
        CMP_Constructor(parts[i]);
      }
      if ((status = CMP_ModularReduce(base, &primes[i], &temp)) != 0)
        break;
      if ((status = CMP_ModExp(&temp, &exponents[i], &primes[i], parts[i], surrender)) != 0)
        break;
    }
    if (status != 0)
      break;
    if ((status = CMP_Move(&primes[0], &product)) != 0)
      break;
    for (i = 1; ; i++) {
      if ((status = CMP_SubtractSigned(parts[i], 1, parts[0], 1, &temp, &sign)) != 0)
        break;
      if (sign < 0) {
        if (CMP_Compare(&primes[i], &temp) >= 0) {
          if ((status = CMP_Subtract(&primes[i], &temp, parts[i])) != 0)
            break;
        }
        else {
          if ((status = CMP_ModularReduce(&temp, &primes[i], parts[i])) != 0)
            break;
          if ((status = CMP_Subtract(&primes[i], parts[i], &temp)) != 0)
            break;
          CMP_SwapContents(&temp, parts[i]);
        }
      }
      else
        CMP_SwapContents(&temp, parts[i]);
      if ((status = CMP_Multiply(parts[i], &coefficients[i - 1], &temp)) != 0)
        break;
      if ((status = CMP_ModularReduce(&temp, &primes[i], parts[i])) != 0)
        break;
      if (CMP_Multiply(&product, parts[i], &temp) != 0)
        break;
      if (CMP_AddInPlace(&temp, parts[0]) != 0)
        break;
      if (i >= count - 1)
        break;
      if ((status = CMP_Multiply(&product, &primes[i], &temp)) != 0)
        break;
      if ((status = CMP_SwapContents(&product, &temp)) != 0)
        break;
    }
  } while (0);
  if (parts != NULL) {
    for (i = 1; i < count; i++) {
      if (parts[i] != NULL) {
        CMP_Destructor(parts[i]);
        T_free((POINTER)parts[i]);
      }
    }
    T_free((POINTER)parts);
  }
  CMP_Destructor(&temp);
  CMP_Destructor(&product);
  CMP_SwapContents(&primes[0], &primes[1]);
  CMP_SwapContents(&exponents[0], &exponents[1]);
  return (status);
}

int CMP_Divide(CMPInt *dividend, CMPInt *divisor, CMPInt *quotient, CMPInt *remainder)
{
  int status, i, shift, length, divisorLength;
  CMPInt guess, product;

  CMP_Constructor(&guess);
  CMP_Constructor(&product);
  do {
    if (quotient->space < 1) {
      if ((status = CMP_reallocNoCopy(2, quotient)) != 0)
        break;
    }
    quotient->value[0] = 0;
    quotient->length = 1;
    if (CMP_Compare(dividend, divisor) < 0) {
      status = CMP_Move(dividend, remainder);
      break;
    }
    if ((status = CMP_GetOffsetOfMSB(divisor, &shift)) != 0)
      break;
    if (shift == CMP_WORD_SIZE) {
      status = 262;
      break;
    }
    if (shift > 0) {
      if ((status = CMP_ShiftLeftByBits(shift, divisor)) != 0)
        break;
      if ((status = CMP_ShiftLeftByBits(shift, dividend)) != 0)
        break;
    }
    length = dividend->length;
    divisorLength = divisor->length;
    if ((status = CMP_Move(dividend, remainder)) != 0)
      break;
    if (length > divisorLength) {
      if ((status = CMP_ShiftRightByCMPWords(length - divisorLength, remainder)) != 0)
        break;
    }
    else {
      quotient->value[0] = 1;
      quotient->length = 1;
      if ((status = CMP_SubtractInPlace(divisor, remainder)) != 0)
        break;
    }
    if ((status = CMP_reallocNoCopy(length, &product)) != 0)
      break;
    if ((status = CMP_reallocNoCopy(2, &guess)) != 0)
      break;
    for (i = length - divisorLength - 1; i >= 0; i--) {
      if (CMP_Compare(remainder, divisor) >= 0) {
        if ((status = CMP_SubtractInPlace(divisor, remainder)) != 0)
          break;
        if ((status = CMP_AddCMPWord(1, quotient)) != 0)
          break;
      }
      if ((status = CMP_AppendWord(dividend->value[i], remainder)) != 0)
        break;
      if ((status = CMP_ShiftLeftByCMPWords(1, quotient)) != 0)
        break;
      if (remainder->length > divisorLength) {
        if ((status = CMP_EstimateMSWQuotient(remainder, divisor, &guess, &product)) != 0)
          break;
        while (CMP_Compare(&product, remainder) > 0) {
          if ((status = CMP_SubtractCMPWord(1, &guess)) != 0)
            break;
          if ((status = CMP_SubtractInPlace(divisor, &product)) != 0)
            break;
        }
        if (status != 0)
          break;
        if ((status = CMP_AddCMPWord(guess.value[0], quotient)) != 0)
          break;
        if ((status = CMP_SubtractInPlace(&product, remainder)) != 0)
          break;
      }
    }
    if (status != 0)
      break;
    if (shift > 0) {
      CMP_ShiftRightByBits(shift, remainder);
      CMP_ShiftRightByBits(shift, dividend);
      CMP_ShiftRightByBits(shift, divisor);
    }
    if (CMP_Compare(remainder, divisor) >= 0) {
      if ((status = CMP_SubtractInPlace(divisor, remainder)) != 0)
        break;
      status = CMP_AddCMPWord(1, quotient);
    }
  } while (0);
  CMP_Destructor(&guess);
  CMP_Destructor(&product);
  return (status);
}

int CMP_ConvertFromMont(CMPInt *number, CMPInt *modulus, CMPWord coefficient, CMPInt *result)
{
  int status;
  CMPInt one;

  CMP_Constructor(&one);
  do {
    if ((status = CMP_reallocNoCopy(1, &one)) != 0)
      break;
    one.value[0] = 1;
    one.length = 1;
    status = CMP_MontProduct(number, &one, modulus, coefficient, result);
  } while (0);
  CMP_Destructor(&one);
  return (status);
}
