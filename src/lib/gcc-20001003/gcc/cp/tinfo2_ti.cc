/* Faydark: GCC's tinfo2.cc, unchanged, and the two fundamental types that the
   R5900's compiler has more: the 128-bit integers (mode TI), mangled I80 and
   UI80. Retail has their type_info functions right after __tfSc. */

#include "tinfo2.cc"

BUILTIN (I80);
BUILTIN (UI80);
