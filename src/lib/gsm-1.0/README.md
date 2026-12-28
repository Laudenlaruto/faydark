# GSM 06.10 (vendored)

The game's voice codec contains the GSM 06.10 library of Jutta Degener and Carsten Bormann, Technische Universitaet Berlin. These are its sources,
adapted to what retail's code shows.

- **Source:** gsm-1.0 patchlevel 13, `gsm-1.0.13.tar.gz` from https://www.quut.com/gsm/ (65,318 bytes, sha256
  `52c518244d428c2e56c543b98c9135f4a76ff780c32455580b793f60a0a092ad`). The game's is an older patchlevel; between 1996 and 13 only the place of `e[50]`
  and the WAV49 format changed. Licence: `COPYRIGHT` (free use, modification and redistribution with the notice).
- All 27 functions of the library that retail has match.
- `decode.c`, `code.c` and `preprocess.c` are not compiled on their own: `gsm_decode.c` and `gsm_encode.c` include them.
- Flags: `config/cflags.txt`. `-O3` matters: it inlines the small static functions, which retail's symbol table therefore lacks.

## Changed from the original (marked "Faydark" in the text, unless only the type of a sample changed)

```
  private.h     word is a 64-bit long, uword too; no e[50] in struct gsm_state. Samples in and out are gsm_signal
                (short), no conversion of a frame to words. GSM_MULT_R does not round; GSM_ADD is written like GSM_SUB;
                GSM_ABS without the overflow case; new GSM_SAT(a). Some prototypes lose the unused S.
  add.c         only gsm_norm() is left; the others are macros or written out.
  gsm_decode.c  includes decode.c; returns 0 for a bad magic number and 160 (samples) instead of -1 and 0.
  gsm_encode.c  includes preprocess.c and code.c; returns 33 (bytes).
  decode.c      28672 instead of 28180 (de-emphasis), one plain addition, memcpy for the copy loop.
  preprocess.c  the recursive part of the offset filter has 1 instead of 32735/32768; -28672 instead of -28180; plain additions.
  code.c        e[50] is local and cleared; "ep = e + 5" set at the top (matters: it gets no register there), dp for dpp.
  gsm_option.c  only GSM_OPT_LTP_CUT.
  lpc.c         scales into a local array by a shift, the input stays as it is; plain additions; gsm_div() is a static function here
                with a plain "/" (inlined). That is exact, so the call of __divdi3() by its name in src/lib/lgcodec/autocorrelation.c
                was never needed.
  rpe.c         weighting filter with sums of two powers of 2 (-128 -256 0 2048 5120 8192 ...) as shifts, loop counts down.
  long_term.c   no wt[] in the cut version, best_k starts at 0; the full version does 8 values at a time (power: 4);
                pointers in the analysis filter and the synthesis.
  short_term.c  plain additions where nothing can overflow; both lattice filters hold the 8 values and coefficients in
                variables and saturate only at the end; the first step of the analysis is written out.
  table.c, gsm_create.c, gsm_destroy.c, config.h, proto.h, unproto.h: as in the original.
  table.c       tables 4.1 and 4.2 are left out (not in retail); the other five and add.c's bitoff[] were compared: equal.
```
