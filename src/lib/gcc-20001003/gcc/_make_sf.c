/* What GCC's makefile (mklibgcc) builds for libgcc: one object per function, "-DL_make_sf fp-bit.c -DFINE_GRAINED_LIBRARIES".
   The file is included, unchanged. */
#define FINE_GRAINED_LIBRARIES
#define L_make_sf
#include "fp-bit.c"
