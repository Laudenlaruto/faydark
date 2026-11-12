/* What gcc/cp/Make-lang.in builds for libgcc ("opvnew.o: cc1plus -DL_op_vnew new2.cc"): one object per operator, so
   that a program which replaces one still links. The file is included, unchanged. */
#define L_op_vnew
#include "new2.cc"
