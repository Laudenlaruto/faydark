# What's left

Shown on the dashboard (tools/worker/dashboard.py reads the table below). One row
per subsystem of build/symbol_map.json (tools/symbol_map.py): the Subsystem
column is the start of its label. The dashboard adds, live, the share done
(code bytes and functions in config/decompiled.txt) and the drafts
(`#ifdef NONMATCHING` blocks) of each; a subsystem missing here still gets a
row. Update a row's text when its state changes, and keep it to one short line.

| Area | Subsystem | What's left | Next step | Status |
|------|-----------|-------------|-----------|--------|
| Game code | Game code | the largest functions: route planner, level generator, creature factory, map drawing, texture unpacking | round of 2026-12-30 on the last 50 | in progress |
| Snowblind engine | Snowblind engine | about a dozen near misses: film player, radial flora, spell timing | the same round | in progress |
| C/C++ runtime | C/C++ runtime | string and memory functions and setjmp, which are assembly in the original | leave as assembly | in progress |
| libxml2 | libxml2 | nothing more to get (3 functions match only with dummy declarations) | — | done |
| Sony SDK | SCE SDK | DNAS (network login), vector library and system calls (assembly in the original), some of libgraph, libpad, libcdvd | next round: libgraph, libpad, libcdvd, sifcmd | in progress |
| Encryption | Crypto | about 20 stubborn functions | next round | in progress |
| Online services | Online services | one Unicode reader and one small function | next round | in progress |
| Network | Network stack | two functions: memory of the socket library, tree check | next round | in progress |
| Scripting | Pawn scripting | done | — | done |
| Voice and sound | Sound | ambient sound, one dialog lookup | round of 2026-12-30 | in progress |
| Video playback | Video playback | motion compensation (assembly in the original), reference pictures | next round: reference pictures | in progress |
| zlib | zlib | done | — | done |
