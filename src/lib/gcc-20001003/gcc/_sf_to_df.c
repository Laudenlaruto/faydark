/* What GCC's makefile (mklibgcc) builds for libgcc: one object per function, "-DL_sf_to_df fp-bit.c -DFINE_GRAINED_LIBRARIES".
   The file is included, unchanged. */
#define FINE_GRAINED_LIBRARIES
#define L_sf_to_df
#include "fp-bit.c"
