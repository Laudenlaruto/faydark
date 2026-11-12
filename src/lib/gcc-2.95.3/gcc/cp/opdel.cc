/* What gcc/cp/Make-lang.in builds for libgcc ("opdel.o: cc1plus -DL_op_delete new2.cc"): one object per operator, so
   that a program which replaces one still links. The file is included, unchanged. */
#define L_op_delete
#include "new2.cc"
