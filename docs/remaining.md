# What's left

Shown on the dashboard (tools/worker/dashboard.py reads the table below). One row
per subsystem of build/symbol_map.json (tools/symbol_map.py): the Subsystem
column is the start of its label. The dashboard adds, live, the share done
(code bytes and functions in config/decompiled.txt) and the drafts
(`#ifdef NONMATCHING` blocks) of each; a subsystem missing here still gets a
row. Update a row's text when its state changes.

| Area | Subsystem | What's left | Next step | Status |
|------|-----------|-------------|-----------|--------|
| Game code | Game code | the game's own classes: the units in config/decomp_queue.txt | the agent works the queue top to bottom; the permuter farm retries drafts | in progress |
| Snowblind engine | Snowblind engine | the VI* engine classes: recipe found (ee-gcc 2.96, the game's flags + -mcheck-zero-division; src/engine/README.md), VIBBox started | the agent works the queued core units (vectors, boxes, planes, rects, lists, quaternions, matrices, strings), then the classes using them | in progress |
| C/C++ runtime | C/C++ runtime | newlib: _vfprintf_r, _vfiprintf_r, _strtod_r, __svfscanf, __sccl, __ieee754_fmodf (the game's newlib is a snapshot between 1.8.2 and 1.9.0), the R5900 assembly (memcpy, strlen, setjmp...); libio: _IO_strtod and two unlistable functions; libgcc (src/lib/gcc-20001003, src/runtime/ee_fpbit.h): dpmul, dpdiv, __throw and eh_context_specific are one to three branch-likely bits away, __sjthrow, __tfI80/__tfUI80; libstdc++: two of basic_string's replace overloads and Rep::clone | newlib's public history has the files of 2000-10-02 (github.com/cygwin/cygwin, commit 52b5a971; 9 files, 105 KB: a download to approve) for vfprintf, vfscanf, strtod; the branch-likely near-misses suit the permuter farm | in progress |
| libxml2 2.3.6 | libxml2 | nothing more to get: 861/865, the other 4 (xmlParseSystemLiteral, xmlParsePI, xmlParseCDSect, htmlParseTryOrFinish) are layout luck the original files' unknown text decided (src/lib/libxml2/README.md: every 2001 CVS revision tried) | — | done |
| Sony SDK | SCE SDK | SDK 2.8, no source release: matched by hand with Sony's own build (ee-gcc 2.9-ee-991111 -O2 -G0, the 2.96 assembler; src/lib/sce/README.md). Done: libpkt's GIF functions, libdma. libgraph: 8 of 16 match, sceGsResetGraph (96/100) and sceGsSetDefDispEnv are drafts, the other 6 have sync/cop2/syscall instructions and stay asm. libscf: 11 of 21 match, the rest are drafts (register choices, a two-instruction multiply in frombcd). libkernl: the tty queue helpers, iSyncDCache/iInvalidDCache and _InitAlarm match; AlarmHandler and SetTimerAlarm are drafts; sceTty*, iSetTimerAlarm and the two ReleaseTimerAlarm are not written; main/QueryIntrContext and the cache routines are asm. SIF layer (sifcmd, sifrpc, iopheap, loadfile, iopreset, rebootnotify, sifmrpc): 70 of 86 match; 7 are drafts (sceSifInitCmd 151/158, sceSifExecRequest 103/109, sceSifRegisterRpc, sceSifInitIopHeap 27/30, sceSifResetIop, sceSifRebootIop, sceSifMUnBindRpc), 9 read or switch $gp or are cache code and stay asm. Left: libpad, libmtap, libmc, libcdvd, libvu0, libipu/libmpeg, libnet (main/CallRpc: sceInet*, sceLibnet*), libinsck, DNAS (obfuscated) | library by library, smallest first (hardware registers through `(volatile T *)` casts, allowed in src/lib/sce) | in progress |
| Crypto | Crypto | not started. It is not OpenSSL: RSA SSL-C ("Big Number part of RCOM 1.1.0 06-Mar-2001", `R_*`, `SSLCERT_*`, `crypto_sslc_*`) and BSAFE Crypto-C, both closed source; plus one small AES + MPI unit (`rijndael_*`, `mp_*`/`s_mp_*`, compiled as C++) that looks like an early LibTomCrypt | by hand through the queue; for the AES + MPI unit, find the LibTomCrypt release (a download to approve) | todo |
| Online services | Online services | RealmService / GenericAPI: not started | through the queue | todo |
| Network stack | Network stack | inet / ppp / sockets: not started | through the queue | todo |
| Pawn scripting | Pawn scripting | the AMX abstract machine (amx.c, 27 functions; the rest are the game's natives): 130 opcodes, file format 3 with compact encoding, no SWAP.pri/PUSHADDR: Small 1.8-era, before 2.0 | find a Small 1.8.x source archive (a download to approve) and sweep amx.c | todo |
| Sound | Sound | mostly not started | through the queue | todo |
| Video playback | Video playback | SCE libmpeg / PSS: not started | through the queue | todo |
| zlib 1.1.4 | zlib | nothing: all 86 functions match | — | done |
