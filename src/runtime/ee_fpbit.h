/* Sony's changes to GCC's soft-float library for the EE (their gcc/config/fp-bit.c; not public), reconstructed
   from the retail code on top of GCC's fp-bit.h of 2000-10-03 (src/lib/gcc-20001003). The R5900's FPU has no
   denormals and does not round, and its largest exponent is an ordinary number; their library follows it:
   - pack: no rounding of the guard bits, a result below the smallest normal number is zero;
   - unpack: a zero exponent is zero whatever the fraction; infinity also gets an exponent and the implicit bit.
   Single precision has no NaN or infinity at all (the FPU's largest exponent holds numbers): pack and unpack
   know only zero and numbers, and pack saturates at the largest exponent.
   - multiply and divide (double only: single precision is the FPU's): GCC's text without the final rounding.
   Included by ee_dpbit.c (double) and ee_fpbit.c (float, FLOAT defined), as GCC builds dp-bit.c and fp-bit.c. */

// PC64: left out: this machine calculates with doubles itself, but it rounds where these cut off, and has denormals
#ifndef FAYDARK_PC

#ifdef __MIPSEL__
#define FLOAT_BIT_ORDER_MISMATCH
#endif
#define US_SOFTWARE_GOFAST
#define FINE_GRAINED_LIBRARIES
#include "config/fp-bit.h"

INLINE static int isnan(fp_number_type *x) { return x->class == CLASS_SNAN || x->class == CLASS_QNAN; }
INLINE static int isinf(fp_number_type *x) { return x->class == CLASS_INFINITY; }
INLINE static int iszero(fp_number_type *x) { return x->class == CLASS_ZERO; }

FLO_type pack_d(fp_number_type *src) {
    FLO_union_type dst;
    fractype fraction = src->fraction.ll;
    int sign = src->sign;
    int exp = 0;

#ifndef FLOAT
    if (isnan(src)) {
        exp = EXPMAX;
        fraction |= QUIET_NAN;
    } else if (isinf(src)) {
        exp = EXPMAX;
        fraction = 0;
    } else
#endif
    if (iszero(src)) {
        exp = 0;
        fraction = 0;
    } else if (fraction == 0) {
        exp = 0;
    } else {
        if (src->normal_exp < NORMAL_EXPMIN) {
            exp = 0;
            fraction = 0;
#ifdef FLOAT
        } else if (src->normal_exp > EXPBIAS + 1 || (src->normal_exp == EXPBIAS + 1 && fraction >= IMPLICIT_2)) {
            exp = EXPMAX;
            fraction = 0;
        } else {
            exp = src->normal_exp + EXPBIAS;
            fraction >>= NGARDS;
        }
#else
        } else if (src->normal_exp > EXPBIAS) {
            exp = EXPMAX;
            fraction = 0;
        } else {
            exp = src->normal_exp + EXPBIAS;
            fraction >>= NGARDS;
        }
#endif
    }

    dst.bits.fraction = fraction;
    dst.bits.exp = exp;
    dst.bits.sign = sign;
    return dst.value;
}

void unpack_d(FLO_union_type *src, fp_number_type *dst) {
    fractype fraction;
    int exp;
    int sign;

    fraction = src->bits.fraction;
    exp = src->bits.exp;
    sign = src->bits.sign;

    dst->sign = sign;
    if (exp == 0) {
        dst->class = CLASS_ZERO;
#ifndef FLOAT
    } else if (exp == EXPMAX) {
        dst->normal_exp = EXPBIAS;
        if (fraction == 0) {
            dst->class = CLASS_INFINITY;
            dst->fraction.ll = IMPLICIT_1;
        } else {
            if (fraction & QUIET_NAN) {
                dst->class = CLASS_QNAN;
            } else {
                dst->class = CLASS_SNAN;
            }
            dst->fraction.ll = fraction;
        }
#endif
    } else {
        dst->normal_exp = exp - EXPBIAS;
        dst->class = CLASS_NUMBER;
        dst->fraction.ll = (fraction << NGARDS) | IMPLICIT_1;
    }
}

#endif
