/* What GCC's makefile (mklibgcc) builds for libgcc: one object per function, "-DL_df_to_si dp-bit.c -DFINE_GRAINED_LIBRARIES".
   The file is included, unchanged. */
#define FINE_GRAINED_LIBRARIES
#define L_df_to_si
#include "dp-bit.c"
