/* What libc/stdlib/Makefile.am builds as mallstatsr.o ("-DINTERNAL_NEWLIB -DDEFINE_MALLOC_STATS mallocr.c"). The file is
   included, unchanged. */
#define INTERNAL_NEWLIB
#define DEFINE_MALLOC_STATS
#include "mallocr.c"
