# What's left

Shown on the dashboard (tools/worker/dashboard.py reads the table below). One row
per subsystem of build/symbol_map.json (tools/symbol_map.py): the Subsystem
column is the start of its label. The dashboard adds, live, the share done
(code bytes and functions in config/decompiled.txt) and the drafts
(`#ifdef NONMATCHING` blocks) of each; a subsystem missing here still gets a
row. Update a row's text when its state changes, and keep it to one short line.

| Area | Subsystem | What's left | Next step | Status |
|------|-----------|-------------|-----------|--------|
| Game code | Game code | level generator, player constructor, potions, items by level and creature steering: exact, but only with a guess | — | in progress |
| Snowblind engine | Snowblind engine | radial flora | — | in progress |
| C/C++ runtime | C/C++ runtime | string and memory functions and setjmp, which are assembly in the original | leave as assembly | in progress |
| libxml2 | libxml2 | nothing more to get (3 functions match only with dummy declarations) | — | done |
| Sony SDK | SCE SDK | DNAS (network login), vector library and system calls (assembly in the original), about 5 near misses | — | in progress |
| Encryption | Crypto | SHA-1 and MD5 (need the old malloc under the compiler), one certificate callback, one time function | — | in progress |
| Online services | Online services | done but for one small function | — | in progress |
| Network | Network stack | done but for one small function | — | in progress |
| Scripting | Pawn scripting | done | — | done |
| Voice and sound | Sound | nothing known | — | in progress |
| Video playback | Video playback | motion compensation (assembly in the original) | — | in progress |
| zlib | zlib | done | — | done |
