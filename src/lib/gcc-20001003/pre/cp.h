/* Given with -include to the gcc/cp files (config/cflags.txt). It stands in for what the toolchain's own copies
   of these files had and GCC 2.95.3's do not: the compiler they were built with (2.96) no longer declares
   strcmp by itself (tinfo.cc, tinfo2.cc). And malloc/free go to the --wrap versions, as everywhere in the game. */
#include <string.h>
#include "../../newlib-1.9.0/wrap/malloc.h"
