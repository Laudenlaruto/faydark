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
- tools for store order: when only the order of a run of stores differs, try moving the statements one
  at a time; sceSifInitRpc and sceSifMInitRpc matched with `pid = 1` moved after the other fields.

- **A C function at the end of a run loses retail's alignment padding.** sceMtapGetModVersion matches
  (tools/match.py), but the kernel stubs after it start on a 64-byte boundary and the 24 bytes of padding
  belong to its asm; listed in config/decompiled.txt, everything after it moves. It stays unlisted.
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
- **Drafts that matched functions call** keep a plain (non-static) prototype, so the matched callers link
  against the retail asm of thread_enter, connect_check, add_listen and the others.

## Processor instructions in C

Some functions need an instruction C has no word for. Each is a small `asm` statement at the place where retail has it,
usually in a static inline named after what it does (`get_status`, `sync`, `GetGp`, `SetGp`): reading the status register
(`mfc0 $12`), `di`, `ei`, `sync`, `sync.p`, taking, setting, storing or loading `$gp`, and a bare `cfc2`/`ctc2`. Never
ordinary loads, moves or arithmetic, and nothing to hold a register.

- The statements that take or set `$gp` declare `"memory"`: retail loads the globals again behind them.
- `SetGp` is one statement (old value out, new value in); as two, sceSifExecNotifyHandler gets other registers.
- A callback runs with the `$gp` of the code that set it, so the setters store it and the callers switch to it and back.

## Stays asm

- `sceSifWriteBackDCache`, `_sceSDC`, `_sceIDC` (cache loops), `SetT2`, `iGetTimerSystemTime`, `GetTimerSystemTime` and
  `sceGsResetPath` (one block that holds ordinary instructions too), the exception handlers in SetTLBHandler.c, libkernl's
  syscall stubs (`klib.s`), `_GetGsDxDyOffset`, libvu0 (`sceVu0*` with VU0 or 128-bit instructions), libmpeg's block copies
  (`_rix_*`, `_ri0_*`, `_copyRefImage`, `_copyAddRefImage`) and the protected part of DNAS (93 functions, left alone).
- Still open, not decided: `DIntr`, `_sceSifCmdIntrHdlr`, `_sdrCB`, `_Cdvd_cbLoop`, `InitTLB32MB` (drafts, or none yet).

## Files

| File | Library | Functions |
|---|---|---|
| `libpkt_gif.c` | libpkt (GIF packets) | 13/13 |
| `waitdma.c` | libdma | 19/19 |
| `supplement_crt0.c` | libkernl (startup, syscall table) | 6/10 (4 are syscall stubs) |
| `timer.c` | libkernl (timers, alarms) | 21 matched, the rest drafts |
| `libgraph.c` | libgraph | 8/16 (2 drafts; 6 are asm) |
| `getromname.c` | libscf | 11/21 (10 drafts) |
| `queueinit.c` | libkernl (tty queue) | 3/7 (sceTty* not written) |
| `scesdc.c` | libkernl (cache) | 2/6 (the other 4 are asm: cache instructions, mfc0) |
| `initalarm.c` | libkernl (timer alarms) | 1/6 (2 drafts, 3 not written) |
| `sceFsIobSemaMK.c` | libfs | 1 |
| `set_sreg.c` | libsif | 2 |
| `sifcmd.c` | libkernl (SIF commands) | 10/14 (sceSifInitCmd is a draft; 3 are asm: $gp, sync/ei, cache) |
| `sifrpc.c` | libkernl (SIF RPC) | 20/24 (2 drafts; _request_end and sceSifCallRpc are asm: $gp) |
| `iopheap.c` | libkernl (IOP heap) | 10/11 (sceSifInitIopHeap is a draft) |
| `loadfile.c` | libkernl (module loading) | 18/18 |
| `iopreset.c` | libkernl (IOP reset) | 2/4 (2 drafts) |
| `rebootnotify.c` | libkernl (reboot handlers) | 3/5 (2 are asm: $gp) |
| `sifmrpc.c` | libkernl (multi-thread RPC) | 7/10 (sceSifMUnBindRpc is a draft; 2 are asm: $gp) |
| `libmtap.c` | libmtap | 6/7 (sceMtapGetModVersion matches but stays asm: see below) |
| `libpad.c` | libpad | 29/30 (scePadPortOpen is a draft, 103/121) |
| `libmc.c` | libmc | 27/27 |
| `libcdvd_scmd.c` | libcdvd (S commands, streaming) | 16/16 |
| `libcdvd.c` | libcdvd (init, callbacks, N commands, reads) | 6/23 (13 first-pass drafts; 4 are asm: $gp) |
| `libipu.c`, `ipuinit.c` | libipu | 6/7 (sceIpuInit is a draft) |
| `libmpeg.c` (+ `mpeg_struct.inc`) | libmpeg (decoder object, picture loop) | 35/36 (1 draft) |
<<<<<<< ours
<<<<<<< ours
<<<<<<< ours
| `libmpegdec.c` (+ `mpeg_local.inc`) | libmpeg (bit reader, picture headers, motion vectors, output) | 35/47 (2 drafts, 10 to do; 18 more are MMI blocks) |
| `libmpegseq.c` | libmpeg (errors, sequence headers, feeding the IPU) | 19/21 (1 draft, `_initSeq` to do) |
| `libmpegcsc.c` | libmpeg (colour conversion) | 4/5 (`_csc_storeRefImage` to do) |
| `libmpegdemux.c` | libmpeg (program stream) | 11/15 (1 draft, 3 to do) |
=======
=======
>>>>>>> theirs
=======
>>>>>>> theirs
| `libmpegdec.c` (+ `mpeg_local.inc`) | libmpeg (bit reader, picture headers, motion vectors, output) | 44/47 (3 drafts; 18 more are MMI blocks) |
| `libmpegseq.c` | libmpeg (errors, sequence headers, feeding the IPU) | 19/21 (2 drafts) |
| `libmpegcsc.c` | libmpeg (colour conversion) | 5/5 |
| `libmpegdemux.c` | libmpeg (program stream) | 14/15 (1 draft) |
| `libvu0.c` | libvu0 (the functions that are ordinary C) | 7/42 (35 are asm) |
<<<<<<< ours
<<<<<<< ours
>>>>>>> theirs
=======
>>>>>>> theirs
=======
>>>>>>> theirs
| `netglue.c` | netglue (BSD names over libinsck) | 33/33 |
| `inet_addr.c`, `inet_ntoa.c`, `inet_ntop.c` | libinsck (address helpers, BSD/ISC) | 11/11 |
| `libinsck.c` | libinsck (socket layer over libnet) | 49/52 (3 drafts: the allocator) |
| `libsdr.c` | libsdr (sound remote calls) | 4/8 (1 draft; 3 are asm: $gp) |
| `supplement_crt0.c` | crt0 support | 1 |
| `setup_kbd_device.c` | keyboard/mouse support | 2 |

The rest of the SDK units (symbol map subsystem "SCE SDK": libgraph, libpad, libmtap, libmc,
libcdvd, libvu0, libipu/libmpeg, the SIF/RPC layer, libinsck...) are still asm. Part of libkernl
is assembly in the original (`klib.s`: the syscall stubs); those stay asm.
