/* What gcc/cp/Make-lang.in builds for libgcc ("opnew.o: cc1plus -DL_op_new new1.cc"): one object per operator, so
   that a program which replaces one still links. The file is included, unchanged. */
#define L_op_new
#include "new1.cc"
