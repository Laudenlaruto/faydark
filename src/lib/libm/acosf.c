/* main/acosf: libm wrapper over the fdlibm kernel. */

float __ieee754_acosf(float x);

float acosf(float x) { return __ieee754_acosf(x); }
