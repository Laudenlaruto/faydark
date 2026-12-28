# What's left

Shown on the dashboard (tools/worker/dashboard.py reads the table below). One row
per subsystem of build/symbol_map.json (tools/symbol_map.py): the Subsystem
column is the start of its label. The dashboard adds, live, the share done
(code bytes and functions in config/decompiled.txt) and the drafts
(`#ifdef NONMATCHING` blocks) of each; a subsystem missing here still gets a
row. Update a row's text when its state changes.

| Area | Subsystem | What's left | Next step | Status |
|------|-----------|-------------|-----------|--------|
| Game code | Game code | the game's own classes. Most of what is left is in large functions: Player::msg_run (27 KB), routePlot (20 KB, written, not exact yet), megatileGenerate, the shop and skill screens, the monsters' msg_runs | interactive workers: monsters and spells; inventory, shop and skill tree; browser, setup screens and world. The agent takes the queue, the permuter farm retries drafts | in progress |
| Snowblind engine | Snowblind engine | the VI* classes. How it was built is known (ee-gcc 2.96, -G0, zero checks, malloc and free under their own names; src/engine/README.md). Left: windows and text (VIWnd*, VIUIWindow), scenes and light (VIScene, VIAtmosphere), sprites, spell events | interactive worker: small and medium functions, whole classes together; then the large ones | in progress |
| C/C++ runtime | C/C++ runtime | newlib, libio and libgcc are done but for the R5900 assembly (memcpy, strlen, setjmp...). Left: copies of vector, map and basic_string made for the game's and the engine's types, two of basic_string's replace overloads, and a few game functions the symbol map counts here (map::draw) | the containers come with the classes that use them | in progress |
| libxml2 2.3.6 | libxml2 | nothing more to get: the last 4 of its own functions (xmlParseSystemLiteral, xmlParsePI, xmlParseCDSect, htmlParseTryOrFinish) are layout luck the original files' unknown text decided (src/lib/libxml2/README.md). The other few are the game's UTF-8 helpers | — | done |
| Sony SDK | SCE SDK | SDK 2.8, no source release: matched by hand with Sony's own compiler (src/lib/sce/README.md). Done or nearly: libpkt, libdma, libpad, libmc, netglue, the SIF layer, libmtap. Partly: libgraph, libscf, libkernl, libcdvd, libinsck. Some functions are assembly ($gp, cop2, cache). Left: DNAS (the largest part, obfuscated), libvu0, libnet, the rest of libmpeg | library by library, smallest first | in progress |
| Crypto | Crypto | nearly done. RSA SSL-C from the public SSLeay 0.9.1b with RSA's changes, BSAFE Crypto-C written from the instructions, LibTomCrypt from its own source. Left: about 25 functions that are close, mostly two registers swapped (BN_mod_exp_mont, SHA1_Update, sha1_block, CMP_Subtract, CMP_ComputeExtendedGCD...) | only when a new idea comes up | in progress |
| Online services | Online services | RealmService and GenericAPI: requests, messages and their destructors are done. Left: the two responseCallbacks, the larger unpack functions, eleven requests (login, logout...: order of the argument moves), the Unicode tables, Base::MD5 | with the engine | in progress |
| Network stack | Network stack | lists, trees, keys, endpoints and small connection functions are done. Left: the drdp protocol (connection_*, drdp_process_*), routes, TcpManager | with the engine | in progress |
| Pawn scripting | Pawn scripting | the game's script functions are nearly done. Left: the AMX interpreter (amx_Exec, 9 KB, and five small ones; Small 1.8 of before 2.0, no public source of that time found) and four of the game's natives | amx_Exec by hand | in progress |
| Voice and sound | Sound | the GSM 06.10 voice library comes from its public source (src/lib/gsm-1.0). Left: the sound system's larger functions (soundPlaySound, the ambient and streaming tasks), the keyboard and headset drivers, Logitech's frame coder | the drafts first | in progress |
| Video playback | Video playback | Sony's libmpeg and the PSS player: not started | after the game code | todo |
| zlib 1.1.4 | zlib | nothing: all functions match | — | done |
