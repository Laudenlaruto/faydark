/* What libc/stdlib/Makefile.am builds as malignr.o ("-DINTERNAL_NEWLIB -DDEFINE_MEMALIGN mallocr.c"). The file is
   included, unchanged. */
#define INTERNAL_NEWLIB
#define DEFINE_MEMALIGN
#include "mallocr.c"
