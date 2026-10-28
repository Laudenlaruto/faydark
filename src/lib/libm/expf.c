/* main/expf: libm wrapper over the fdlibm kernel. */

float __ieee754_expf(float x);

float expf(float x) { return __ieee754_expf(x); }
