/* What gcc/config/mips/t-elf generates for libgcc ("fp-bit.c: $(srcdir)/config/fp-bit.c"): these lines, then
   fp-bit.c itself. Here the file is included instead of copied, so that it stays the unchanged upstream one. */
#define FLOAT
#ifdef __MIPSEL__
#define FLOAT_BIT_ORDER_MISMATCH
#endif
#define US_SOFTWARE_GOFAST
#include "config/fp-bit.c"
