/* main/powf: libm wrapper over the fdlibm kernel. */

float __ieee754_powf(float x, float y);

float powf(float x, float y) { return __ieee754_powf(x, y); }
