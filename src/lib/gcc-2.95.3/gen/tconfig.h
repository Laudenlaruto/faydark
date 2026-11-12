/* Stand-in for the tconfig.h/tm.h GCC generates when it is configured for a target (here Sony's EE port,
   mips/r5900.h, which GCC 2.95.3 does not have): what libgcc2.c and frame.c read from them. */
#ifndef FAYDARK_TCONFIG_H
#define FAYDARK_TCONFIG_H
#include "gansidecl.h"
#define BITS_PER_UNIT 8
#define BITS_PER_WORD 64
#define UNITS_PER_WORD 8
#define MIN_UNITS_PER_WORD 4
#define BYTES_BIG_ENDIAN 0
#define WORDS_BIG_ENDIAN 0
#define FLOAT_WORDS_BIG_ENDIAN 0
#define LONG_DOUBLE_TYPE_SIZE 64
#define LONG_LONG_TYPE_SIZE 64
#define POINTER_SIZE 32
#define TARGET_FLOAT_FORMAT 1 /* IEEE_FLOAT_FORMAT */
#define IEEE_FLOAT_FORMAT 1
#endif
