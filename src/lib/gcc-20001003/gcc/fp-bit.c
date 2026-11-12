/* What gcc/config/mips/t-elf generates ("fp-bit.c: $(srcdir)/config/fp-bit.c"): these lines, then fp-bit.c
   itself, here included instead of copied. */
#define FLOAT
#ifdef __MIPSEL__
#define FLOAT_BIT_ORDER_MISMATCH
#endif
#define US_SOFTWARE_GOFAST
#include "config/fp-bit.c"
