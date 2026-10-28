/* main/fmod: libm wrapper over the fdlibm kernel. */

double __ieee754_fmod(double x, double y);

double fmod(double x, double y) { return __ieee754_fmod(x, y); }
