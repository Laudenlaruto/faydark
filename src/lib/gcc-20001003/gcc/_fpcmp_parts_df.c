/* What GCC's makefile (mklibgcc) builds for libgcc: one object per function, "-DL_fpcmp_parts_df dp-bit.c -DFINE_GRAINED_LIBRARIES".
   The file is included, unchanged. */
#define FINE_GRAINED_LIBRARIES
#define L_fpcmp_parts_df
#include "dp-bit.c"
