/* What libc/stdlib/Makefile.am builds as mallinfor.o ("-DINTERNAL_NEWLIB -DDEFINE_MALLINFO mallocr.c"). The file is
   included, unchanged. */
#define INTERNAL_NEWLIB
#define DEFINE_MALLINFO
#include "mallocr.c"
