/* What libc/stdlib/Makefile.am builds as mallocr.o ("-DINTERNAL_NEWLIB -DDEFINE_MALLOC mallocr.c"). The file is
   included, unchanged. */
#define INTERNAL_NEWLIB
#define DEFINE_MALLOC
#include "mallocr.c"
