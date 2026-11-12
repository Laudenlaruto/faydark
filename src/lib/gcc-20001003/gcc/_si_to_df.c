/* What GCC's makefile (mklibgcc) builds for libgcc: one object per function, "-DL_si_to_df dp-bit.c -DFINE_GRAINED_LIBRARIES".
   The file is included, unchanged. */
#define FINE_GRAINED_LIBRARIES
#define L_si_to_df
#include "dp-bit.c"
