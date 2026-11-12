/* What GCC's makefile builds for libgcc ("for name in $(LIB2FUNCS): gcc -c -DL$name libgcc2.c -o $name.o"): one
   object per function. The file is included, unchanged. */
#define L_fixunsdfdi
#include "libgcc2.c"
