/* Stand-in for the tconfig.h/tm.h GCC generates when it is configured for a target (here Sony's EE port,
   mips/r5900.h, which GCC 2.95.3 does not have): what libgcc2.c and frame.c read from them. */
#ifndef FAYDARK_TCONFIG_H
#define FAYDARK_TCONFIG_H
#ifndef __cplusplus /* its CONST macro is an enumerator in tinfo2.cc */
#include "gansidecl.h"
#endif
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
/* the DWARF 2 unwinder (frame.c, libgcc2.c's exception part): mips.h's register numbering, which the CIEs of
   the game's .eh_frame confirm (return address column 0x40) */
#define DWARF2_UNWIND_INFO 1
#define STACK_GROWS_DOWNWARD
#define EH_FRAME_SECTION_ASM_OP "\t.section\t.eh_frame,\"aw\""
#define EH_FRAME_SECTION

#define FIRST_PSEUDO_REGISTER 122
#define GP_REG_FIRST 0
#define FP_REG_LAST 63
#define STACK_POINTER_REGNUM 29
#define DWARF_FRAME_RETURN_COLUMN (FP_REG_LAST + 1)
#define DWARF_FRAME_REGNUM(REG) ((REG) == GP_REG_FIRST + 31 ? DWARF_FRAME_RETURN_COLUMN : (REG))
#endif
