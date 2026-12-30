# What's left

Shown on the dashboard (tools/worker/dashboard.py reads the table below). One row
per subsystem of build/symbol_map.json (tools/symbol_map.py): the Subsystem
column is the start of its label. The dashboard adds, live, the share done
(code bytes and functions in config/decompiled.txt) and the drafts
(`#ifdef NONMATCHING` blocks) of each; a subsystem missing here still gets a
row. Update a row's text when its state changes, and keep it to one short line.

| Area | Subsystem | What's left | Next step | Status |
|------|-----------|-------------|-----------|--------|
| Game code | Game code | Player's constructor (6 instructions off), creature steering (4 off): several sources are exact, retail does not show which | — | in progress |
| Snowblind engine | Snowblind engine | radial flora (6 off): the same | — | in progress |
| C/C++ runtime | C/C++ runtime | start code, setjmp, string and memory functions: assembly in the original | leave as assembly | done |
| libxml2 | libxml2 | xmlParseCDSect: the source is right; the compiler's garbage collector decides the order of two loads | searching the header text in front of it | in progress |
| Sony SDK | SCE SDK | DNAS (network login, not touched); vector library and system calls (assembly in the original) | — | done |
| Encryption | Crypto | done | — | done |
| Online services | Online services | done | — | done |
| Network | Network stack | done | — | done |
| Scripting | Pawn scripting | done | — | done |
| Voice and sound | Sound | done | — | done |
| Video playback | Video playback | motion compensation: assembly in the original | — | done |
| zlib | zlib | done | — | done |
