/* What libc/stdlib/Makefile.am builds as malloptr.o ("-DINTERNAL_NEWLIB -DDEFINE_MALLOPT mallocr.c"). The file is
   included, unchanged. */
#define INTERNAL_NEWLIB
#define DEFINE_MALLOPT
#include "mallocr.c"
