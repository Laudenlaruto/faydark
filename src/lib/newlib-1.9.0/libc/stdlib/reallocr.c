/* What libc/stdlib/Makefile.am builds as reallocr.o ("-DINTERNAL_NEWLIB -DDEFINE_REALLOC mallocr.c"). The file is
   included, unchanged. */
#define INTERNAL_NEWLIB
#define DEFINE_REALLOC
#include "mallocr.c"
