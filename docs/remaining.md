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
| C/C++ runtime | C/C++ runtime | newlib libc: _vfprintf_r, _strtod_r, _dtoa_r, __svfscanf, __sccl (the game's newlib is a snapshot between 1.8.2 and 1.9.0), the malloc wrappers; newlib libm: the 17 single-precision fdlibm functions (they need a newlib after 1.9.0: src/lib/newlib-1.9.0/README.md); libgcc, libstdc++, RTTI and EH not started | newlib 1.10.0 for the float libm (a download to approve); for the rest, the GCC 2.96-ee sources (a download to approve) | needs approval |
| libxml2 2.3.6 | libxml2 | 4 misses (xmlParseSystemLiteral, xmlParsePI, xmlParseCDSect, htmlParseTryOrFinish); nothing else: the other functions once labelled libxml2 were the game's own UTF8_*/UTF16_* string helpers (C++) | no layout pad fixes the 4 | blocked |
| Sony SDK | SCE SDK | Sony's runtime libraries: no source release, matched by hand | through the queue, as for game code | in progress |
| Crypto | Crypto | RSA BSAFE / OpenSSL: not started | identify the OpenSSL version (its sources are public, like zlib) | todo |
| Online services | Online services | RealmService / GenericAPI: not started | through the queue | todo |
| Network stack | Network stack | inet / ppp / sockets: not started | through the queue | todo |
| Pawn scripting | Pawn scripting | the AMX abstract machine: partly done by hand | identify the Pawn/Small version (its sources are public) and sweep it | todo |
| Sound | Sound | mostly not started | through the queue | todo |
| Video playback | Video playback | SCE libmpeg / PSS: not started | through the queue | todo |
| zlib 1.1.4 | zlib | nothing: all 86 functions match | — | done |
