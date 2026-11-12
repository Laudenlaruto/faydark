/* What libc/stdlib/Makefile.am builds as freer.o ("-DINTERNAL_NEWLIB -DDEFINE_FREE mallocr.c"). The file is
   included, unchanged. */
#define INTERNAL_NEWLIB
#define DEFINE_FREE
#include "mallocr.c"
