# Sony SDK 2.8 libraries (decompiled)

The game links Sony's EE runtime libraries from SDK 2.8 (the binary keeps their version strings:
`PsIIlibkernl 2800`, `PsIIlibdma  2800`, `PsIIlibgraph2800`, `PsIIlibpad  2800`, `PsIIlibmc   2810`,
`PsIIlibcdvd 2800`, `PsIIlibmpeg 2800`, `PsIIlibipu  2800`, `PsIIlibinsck2810`, `PsIIlibnet  2800`...).
There is no source release: the files here are written from retail's code, like the game's own.
Do not use leaked SDK material.

## How Sony built them

- **Compiler: ee-gcc 2.9-ee-991111, `-O2 -G0`**, the egcs-based EE compiler, not the game's 2.96.
  Probing small functions with every package (`tools/compiler_probe.py`): the 2.9-ee builds reproduce
  them, 2.96 gets 9 of sceGifPkCnt's 29 instructions. The tell-tale sign: 2.9 turns a final call of a
  `void` function into a bare `j` with no frame (sceScfGetGMTfromRTC, _sceFsSigSema); 2.96 never does.
- **Assembler: the one of the 2.96 package** (binutils 2.10-era). The 1999 assembler leaves a call's
  delay slot empty where retail has a store in it (sceDmaReset) and adds a nop to sceDmaPutStallAddr.
- **Zero-division checks on** (`-mcheck-zero-division`, `src/lib/*`), as in every C library here.

`config/cflags.txt`: `src/lib/sce/* --compiler=ee-gcc2.9-991111 --assembler=ee-gcc2.96 -G0`
(`--compiler=` is tools/eecc.py's per-file compiler switch).

## What reproduces Sony's code

- **Register structures as in Sony's headers.** DMA channels are `sceDmaChan` with CHCR as the
  `tD_CHCR` bitfield: `d->chcr.MOD = 1; d->chcr.DIR = 1; d->chcr.STR = 1;` gives retail's single
  read-modify-write with signed masks (`li v1,-13`), where a hand-written `& ~0xc | 0x105` gives
  `lui/ori` masks. Whole-register accesses (sceDmaPause, sceDmaRestart) go through `*(u_int *)&d->chcr`.
- **Independent stores come out in a rotated order**: the scheduler moves the last of a run of
  stores first, so write them in the order that reproduces retail's (sceGifPkInit, sceDmaReset).
- **Small `static inline` helpers** are real: sceGifPkCloseGifTag's quadword padding is one (its
  parameter gets a register of its own).
- **Hardware registers are `volatile`**, as in Sony's eeregs.h (DGET_/DPUT_): retail keeps dead reads
  (sceDmaPutEnv) and re-reads registers in wait loops (WaitDma). Write them as casts,
  `*(volatile u_int *)0x1000E000` or `*(volatile u_int *)&d->chcr`: tools/fakematch.py allows a
  `(volatile T *)` cast in src/lib/sce (docs/decompiling.md, "When `volatile` is real").

- **A function that keeps the callee's value in a local** does not tail-call: sceGsSwapDBuffDc is
  `r = sceGsPutDrawEnv(...)` in both branches and `return r;` (two `jal`s and a frame). Written as two
  plain calls the compiler merges them into one.
- **A value converted through a local of its own type keeps the conversion.** sceGsSetDefDBuffDc
  stores a halved page number in three registers; retail sign-extends it for one of them only. It is
  `short half = fbp >> 1;` for that one and `fbp >> 1` for the others. With a cast in the expression
  the compiler folds the conversion away.
- **Bitfield statements grouped per object**: the two GIF tags of sceGsSetDefDBuffDc are filled one
  after the other (NLOOP, EOP, NREG, REGS0 of the first, then of the second), not field by field.
- **A structure read as one word**: sceGszbufaddr tests `(*(u_long *)gp & 0x0000ffff0000ffff) == 1`
  (interlace mode 1 and field mode 0 of sceGsGParam in one compare).

## Stays asm

- Functions with `sync`, `cfc2`/`ctc2` or a `syscall` in their body are inline or hand-written assembly
  in the original, and this tree has none: libgraph's sceGsResetPath, sceGsSyncPath,
  sceGsSetDefDrawEnv, sceGsSetDefDrawEnv2, sceGsSetDefClear (each ends with a `sync`) and
  _GetGsDxDyOffset; libvu0 (`sceVu0*`); libkernl's syscall stubs (`klib.s`), its interrupt masking (main/QueryIntrContext: all nine functions
  have `mfc0` or `sync`) and cache routines (`_sceSDC`, `SyncDCache`, `_sceIDC`, `InvalidDCache`); DNAS
  (`_sce_dnas2_symbol*`, obfuscated).

## Files

| File | Library | Functions |
|---|---|---|
| `libpkt_gif.c` | libpkt (GIF packets) | 12/12 |
| `waitdma.c` | libdma | 19/19 |
| `libgraph.c` | libgraph | 8/16 (2 drafts; 6 are asm) |
| `getromname.c` | libscf | 11/21 (10 drafts) |
| `queueinit.c` | libkernl (tty queue) | 3/7 (sceTty* not written) |
| `scesdc.c` | libkernl (cache) | 2/6 (the other 4 are asm: cache instructions, mfc0) |
| `initalarm.c` | libkernl (timer alarms) | 1/6 (2 drafts, 3 not written) |
| `sceFsIobSemaMK.c` | libfs | 1 |
| `set_sreg.c` | libsif | 2 |
| `supplement_crt0.c` | crt0 support | 1 |
| `setup_kbd_device.c` | keyboard/mouse support | 2 |

The rest of the SDK units (symbol map subsystem "SCE SDK": libgraph, libpad, libmtap, libmc,
libcdvd, libvu0, libipu/libmpeg, the SIF/RPC layer, libinsck...) are still asm. Part of libkernl
is assembly in the original (`klib.s`: the syscall stubs); those stay asm.
