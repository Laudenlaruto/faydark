/* What GCC's makefile (mklibgcc) builds for libgcc: one object per function, "-DL_addsub_df dp-bit.c -DFINE_GRAINED_LIBRARIES".
   The file is included, unchanged. */
#define FINE_GRAINED_LIBRARIES
#define L_addsub_df
#include "dp-bit.c"
