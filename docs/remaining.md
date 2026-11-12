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
| Snowblind engine | Snowblind engine | the VI* engine classes: not started | queue its units after the game code they serve | todo |
| C/C++ runtime | C/C++ runtime | newlib libc: _vfprintf_r, _strtod_r, __svfscanf, __sccl (the game's newlib is a snapshot between 1.8.2 and 1.9.0), the malloc wrappers; newlib libm: __ieee754_fmodf; libio: matches from GCC 2.95.3 and, for iostream.cc, from GCC's sources of 2000-10-03 (src/lib/gcc-20001003), but _IO_strtod and two unlistable functions (see the READMEs); C++ runtime: 35 functions of gcc/cp match (the __tf* functions, __rtti_*, operator new), the dynamic-cast and exception code needs the 2.96 snapshot's text; libgcc: 11 soft-float functions match from GCC 2.95.3's fp-bit.c (src/lib/gcc-2.95.3), 7 need the 2.96 snapshot's text; libgcc2.c: 10 functions match, the divisions and the exception runtime need the 2.96 snapshot's text and Sony's target headers; frame.c: 8 match; libstdc++ (src/lib/libstdc++-2.95.3): 8 string and allocator instantiations match, basic_string's replace/resize/compare/clone do not | the GCC 2.95.3 sources are in build/gcc-2.95.3-dl on nyx:  for what 2.95.3 does not match (fp-bit's pack/unpack/mul/div, libgcc2's divisions and exception runtime, tinfo.cc, exception.cc, endl/ends, basic_string's replace...), the same files from GCC's public history on the toolchain's date (commit 7e51098e, 2000-10-03, of github.com/gcc-mirror/gcc): 20 are in build/gcc-20001003-dl on nyx and the divisions match in tests; their companion headers (about 30 files, 229 KB) are a download to approve | in progress |
| libxml2 2.3.6 | libxml2 | 4 misses (xmlParseSystemLiteral, xmlParsePI, xmlParseCDSect, htmlParseTryOrFinish); nothing else: the other functions once labelled libxml2 were the game's own UTF8_*/UTF16_* string helpers (C++) | no layout pad fixes the 4 | blocked |
| Sony SDK | SCE SDK | Sony's runtime libraries: no source release, matched by hand | through the queue, as for game code | in progress |
| Crypto | Crypto | not started. It is not OpenSSL: RSA SSL-C ("Big Number part of RCOM 1.1.0 06-Mar-2001", `R_*`, `SSLCERT_*`, `crypto_sslc_*`) and BSAFE Crypto-C, both closed source; plus one small AES + MPI unit (`rijndael_*`, `mp_*`/`s_mp_*`, compiled as C++) that looks like an early LibTomCrypt | by hand through the queue; for the AES + MPI unit, find the LibTomCrypt release (a download to approve) | todo |
| Online services | Online services | RealmService / GenericAPI: not started | through the queue | todo |
| Network stack | Network stack | inet / ppp / sockets: not started | through the queue | todo |
| Pawn scripting | Pawn scripting | the AMX abstract machine (amx.c, 27 functions; the rest are the game's natives): 130 opcodes, file format 3 with compact encoding, no SWAP.pri/PUSHADDR: Small 1.8-era, before 2.0 | find a Small 1.8.x source archive (a download to approve) and sweep amx.c | todo |
| Sound | Sound | mostly not started | through the queue | todo |
| Video playback | Video playback | SCE libmpeg / PSS: not started | through the queue | todo |
| zlib 1.1.4 | zlib | nothing: all 86 functions match | — | done |
