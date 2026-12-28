# RSA BSAFE Crypto-C

**This is decompiled code.** No source of BSAFE was available, looked for or used: everything here was written from the instructions
of the retail executable (SLUS_205.65). Function names and the names of public tables are retail's symbols. The names of types,
members, locals, file-static functions and files are chosen here, and so is which function stands in which file (files follow
retail's address order and the common subject).

Addresses: 0x1305870 (`AHFeedbackCipherConstructor`) to 0x131A2C8 (`CheckSurrender`). What follows in retail (`__sce_dnas2_symbol*`)
is Sony's DNAS library, not BSAFE.

## How it was built

`ee-gcc 2.96` (the engine's compiler) with `-O2 -G0 -mcheck-zero-division -fno-strict-aliasing`, and that compiler's assembler.

Evidence, from retail's instructions:

- Saved registers lie 8 bytes apart (`sd s0,0(sp)`, `sd s1,8(sp)`): 2.96 does that, the 2.9 compilers (990721, 991111) use 16.
  `B_CreateAlgorithmObject` compiled with the three compilers and nine sets of flags matches only 2.96's way.
- No access through `gp`, small constants and strings included: `-G0`.
- Every division has its check (`beqzl divisor` / `break 0x0,0x7`): `-mcheck-zero-division`.
- Loads are not moved over stores of other types (`AHChooseFeedbackFinal`, `B_AlgorithmEncryptInit`): they match only with
  `-fno-strict-aliasing`.

## Files

| Files | Subject |
| --- | --- |
| `bsafe.h`, `asn.h`, `cmp.h` | shared types and prototypes; ASN.1; big numbers |
| `bmempool.c`, `binfocsh.c`, `umempool.c`, `resizctx.c`, `tfuncs.c` | memory pools, information caches, contexts, the functions a program gives to BSAFE |
| `algobj.c`, `keyobj.c`, `balg.c`, `bkey.c`, `crypt.c`, `algchoic.c`, `hwchoose.c` | algorithm and key objects (`B_*`), choosers |
| `ah*.c` | algorithm handlers (`AH*`) |
| `ait1.c`, `ait2.c`, `ait_fb.c` | algorithm info types (`AI_*`, `AIT_*`) |
| `am_*.c`, `des.c`, `alg_rsa.c` | algorithm methods (`AM_*`) and the ciphers |
| `kit_*.c`, `keyinfo.c`, `intitem.c`, `algutil.c` | key info types (`KI_*`, `KIT_*`), PKCS #8 and X.509 key information |
| `asn*.c`, `ber.c`, `ber2.c`, `oldber.c` | ASN.1 encoding and decoding |
| `cmp*.c` | big numbers (`CMP_*`); `cmpmod.c`: division, exponentiation, greatest common divisor |

## Error handling, and what is open

Functions whose steps stand in another order in retail (the last one first, with a jump over it) are `do { ... break; ... } while (0)`: 21 of them,
accepted one by one by the project owner on 2026-12-28 (tools/fakematch_exceptions.txt has the list and the evidence). Do not use the form elsewhere
without asking. `cmpmod.c` keeps the big-number ones together: the compiler gives other jumps when a called function stands above its caller.
Not matched yet: about 15 functions that are close or need a decision (they stand here in a form that differs, or are missing; config/decompiled.txt says which
functions are taken from these files), among them `CMP_Subtract`, `BERDecodeInt`, `CMP_ComputeExtendedGCD` and `B_CreateHardwareChooser`.
