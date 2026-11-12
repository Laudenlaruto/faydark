/* What libc/stdlib/Makefile.am builds as callocr.o ("-DINTERNAL_NEWLIB -DDEFINE_CALLOC mallocr.c"). The file is
   included, unchanged. */
#define INTERNAL_NEWLIB
#define DEFINE_CALLOC
#include "mallocr.c"
