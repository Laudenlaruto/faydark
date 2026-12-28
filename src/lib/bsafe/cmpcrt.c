#include "cmp.h"

/* Private key operations by the Chinese remainder theorem */

int CMP_ModExpMultiPrimeCRT(CMPInt *, int, CMPInt *, CMPInt *, CMPInt *, CMPInt *, A_SURRENDER_CTX *);

int CMP_ModExpCRT(CMPInt *base, CMPInt *prime, CMPInt *otherPrime, CMPInt *exponent, CMPInt *otherExponent, CMPInt *coefficient,
  CMPInt *result, A_SURRENDER_CTX *surrender)
{
  CMPInt primes[2], exponents[2];

  primes[0] = *prime;
  primes[1] = *otherPrime;
  exponents[0] = *exponent;
  exponents[1] = *otherExponent;
  return (CMP_ModExpMultiPrimeCRT(base, 2, primes, exponents, coefficient, result, surrender));
}
