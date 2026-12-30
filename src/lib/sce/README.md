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
- **A value read into a local before the stores** keeps retail's load-load-store-store order: the SIF
  handlers copy a packet's address and client with `paddr = p->pkt_addr; cl = p->cl;` first
  (_request_call, _request_rdata, _request_bind). Written store by store, each load follows the
  previous store, because the compiler cannot tell the two packets apart.
- **Early returns and loop exits are placed as written.** sceSifBindRpc and sceSifGetOtherData test
  `if (!(mode & 1)) { ...wait on a semaphore...; return 0; }` before the no-wait path; _lf_bind keeps
  the whole "bound" tail inside the retry loop; sceSifGetIopAddr is an if/else chain, not a `switch`.
- **Results read into locals before being handed out**: `res = _senddata.r.res; id = _senddata.r.id;
  *result = res; return id;` (_sceSifLoadModuleBuffer, _sceSifLoadModule, sceSifStopModule).
- **A packet type with an alignment attribute** is accessed in 64-bit units: sceSifResetIop clears
  the header's 24-bit size field with `ld`/`and`/`sd`, which the plain structure (32-bit `lw`/`sw`)
  never gives. The reset packet type is `__attribute__((aligned(16)))`.
- **Packet numbers**: _sceRpcGetPacket is `if (++rd->pid == 1) { rd->pid++; rid = 1; } else rid = rd->pid;`
  (retail reloads the constant 1).
- **Store order**: when only the order of a run of stores differs, try moving the statements one
  at a time; sceSifInitRpc and sceSifMInitRpc matched with `pid = 1` moved after the other fields.
- **Debug output compiled out**: libmtap's DPRINT is an empty variadic function (its prologue still
  spills the argument registers).
- **A value kept in a local across a store**: libpad's _send_to_iop is `count = p->count + 1; addr = ... +
  (count & 1) * 32; p->count = count;` (retail loads the IOP address between the increment and the store).
- **A local pointer to a global buffer** keeps its address in one saved register across a loop and a call
  (scePadSetActAlign: `int *b = buffer;`); written with the global's name the address is formed twice.
- **Cross-jumping merges identical blocks**: _send_to_iop prints its warning in two places in the source;
  retail has one copy, entered from the first test in the middle of the second.
- **An unused array still takes stack**: _send_to_iop declares `sceSifDmaData sdd[16]` and uses one.
- **Folding stops at a statement boundary.** sceMcWrite's count of leading unaligned bytes is two
  statements, `e = (u_int)b - 16; n = (((u_int)b - 1) & 0xfffffff0) - e;` (retail subtracts the two values).
  As one expression the compiler folds it to `(... + 16) - b`.
- **A parameter updated in place stays in its register**: sceMcSetFileInfo is `valid &= 7;` then the store.
- **A flag set by an `if`** gives `slti`: sceMcSync is `r = 0; if (PollSema(...) < 0) r = 1;` where
  `r = PollSema(...) < 0` gives a shift. Its tail is `if (r) { ... } return r;`, not an early return.
- **Early returns as written**: sceCdStRead tests `stm_status` before clearing its counters, and its
  retry loop is `do { ... } while (cnt != size && (e == 0 || rsize != 0));`.
- **A static of the same name in two units**: libipu's setD4_CHCR is in both; each file maps it to its
  retail name with `#define setD4_CHCR setD4_CHCR_<addr>` (tools/place_data.py looks the object up by it).
- **tools/match.py does not check jump-table contents.** _getpic matched there with `case 4: break;`;
  the full build found one byte wrong in its table: in retail case 4 shares case 3's code.
- **Error helpers take the bad value**: libmpeg's `_Error1(d, fmt, d->outbuf)` (the third argument is
  why retail loads the buffer address into a2).
- **Two calls merged by cross-jumping**: sceNetGlueSetsockopt and sceNetGlueGetsockopt call libinsck in
  each branch (`return sceInsockSetsockopt(s, 0, optname, &val, 4);` and the plain call); retail has one
  `jal` with each branch setting up its arguments.
- **tools/match.py does not compare literal data either.** sceInsockInetNtoa matched there with the wrong
  string; the full build showed retail's is BSD's `strcpy(ret, "[inet_ntoa error]")` (an inlined 18-byte copy).
- **errno through a macro, not an inline function**: libinsck sets its own errno and copies it to the C
  library's when the errno mode says so. As a macro the constant is loaded after the call, as in retail;
  as an inline function's argument it is kept in a saved register.
- **A 64-bit return type shows as a move after the call**: libinsck's send/receive functions return
  `ssize_t` (`long`, 64 bits on the EE) while thread_leave returns `int`, so `return thread_leave(t, e);`
  is followed by `daddu v0,v0,zero`. Declared `int`, the four functions miss that instruction.

## Processor instructions in C

Some functions need an instruction C has no word for. Each is a small `asm` statement at the place where retail has it,
usually in a static inline named after what it does (`get_status`, `sync`, `GetGp`, `SetGp`): reading the status register
(`mfc0 $12`), `di`, `ei`, `sync`, `sync.p`, taking, setting, storing or loading `$gp`, and a bare `cfc2`/`ctc2`. Never
ordinary loads, moves or arithmetic, and nothing to hold a register.

- The statements that take or set `$gp` declare `"memory"`: retail loads the globals again behind them.
- `SetGp` is one statement (old value out, new value in); as two, sceSifExecNotifyHandler gets other registers.
- A callback runs with the `$gp` of the code that set it, so the setters store it and the callers switch to it and back.

## Stays asm, and what is open

- **Assembly in the original:** libkernl's syscall stubs (`klib.s`), the cache loops (`sceSifWriteBackDCache`, `_sceSDC`, `_sceIDC`),
  the TLB and exception handlers (`_kTLBException`, `_kDebugException`...), `_GetGsDxDyOffset`, 35 functions of libvu0 (VU0 or 128-bit
  instructions), libmpeg's block copies (`_rix_*`, `_ri0_*`, `_copyRefImage`, `_copyAddRefImage`), and `SetT2`, `iGetTimerSystemTime`,
  `GetTimerSystemTime` and `sceGsResetPath` (one block that holds ordinary instructions too).
- **DNAS**, the network login: the protected part is left alone. Its outer interface is in `../dnas`.
- **Drafts:** `DIntr`, `_sceSifCmdIntrHdlr`, `sceSifInitCmd`, `sceSifExecRequest`, `_Cdvd_cbLoop`, `sceCdInit`, `sceGsResetGraph`,
  `sceGsSetDefDispEnv`, `scePadPortOpen`, `sceIoctl`, `dmaRefImage`, `_getAllRefs` and libinsck's allocator (`mem_alloc`, `mem_free`,
  `sceInsockInitMemory`). `InitTLB32MB` has none yet.

## Files

Matched functions per file, from `config/decompiled.txt` (682 in all, December 2026).

| Library | Files |
|---|---|
| libkernl: threads, interrupts, start-up | `queryintrcontext.c` 9, `topthread.c` 7, `Copy.c` 7, `SetTLBHandler.c` 6, `supplement_crt0.c` 6, `scesdc.c` 4, `initexecps2.c` 3, `initalarmsetup.c` 2, `vsync.c` 2, `dintr.c` 1 |
| libkernl: timers | `timer.c` 33, `initalarm.c` 6, `get_time.c` (a draft) |
| libkernl: console, debugging | `sceDeci2Open.c` 12, `kputchar.c` 8, `queueinit.c` 7 |
| libkernl: talking to the IOP | `sifrpc.c` 23, `loadfile.c` 18, `sifcmd.c` 11, `iopheap.c` 11, `sifmrpc.c` 10, `rebootnotify.c` 5, `iopreset.c` 4 |
| libsif, libfs | `set_sreg.c` 2; `sceFsIobSemaMK.c` 38, `sceSync.c` 1 |
| libdma, libpkt, libgraph | `waitdma.c` 19; `libpkt_gif.c` 13; `libgraph.c` 12 |
| libpad, libmtap, libmc, keyboard/mouse | `libpad.c` 29; `libmtap.c` 7; `libmc.c` 27; `setup_kbd_device.c` 2 |
| libcdvd, libscf | `libcdvd.c` 21, `libcdvd_scmd.c` 16; `getromname.c` 21 |
| libmpeg, libipu | `libmpegdec.c` 44, `libmpeg.c` 36, `libmpegseq.c` 20, `libmpegdemux.c` 15, `libmpegcsc.c` 5; `libipu.c` 5, `ipuinit.c` 2 |
| libvu0 (what is ordinary C) | `libvu0.c` 7 |
| libinsck, netglue, libnet | `libinsck.c` 49, `inet_addr.c` 7, `inet_ntop.c` 3, `inet_ntoa.c` 1; `netglue.c` 33; `CallRpc.c` 44 |
| libsdr | `libsdr.c` 8 |

`mpeg_struct.inc` and `mpeg_local.inc` hold libmpeg's shared types.
