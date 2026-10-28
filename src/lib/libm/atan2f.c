/* main/atan2f: libm wrapper over the fdlibm kernel. */

float __ieee754_atan2f(float y, float x);

float atan2f(float y, float x) { return __ieee754_atan2f(y, x); }
