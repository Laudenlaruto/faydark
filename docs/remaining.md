# What's left

Shown on the dashboard (tools/worker/dashboard.py reads the table below). One row
per subsystem of build/symbol_map.json (tools/symbol_map.py): the Subsystem
column is the start of its label. The dashboard adds, live, the share done
(code bytes and functions in config/decompiled.txt) and the drafts
(`#ifdef NONMATCHING` blocks) of each; a subsystem missing here still gets a
row. Update a row's text when its state changes, and keep it to one short line.

| Area | Subsystem | What's left | Next step | Status |
|------|-----------|-------------|-----------|--------|
| Game code | Game code | Player's constructor and creature steering (each a few registers off), three small type-info functions | worked on | in progress |
| Snowblind engine | Snowblind engine | radial flora (6 instructions off), VIEEDMAIsBusy | worked on | in progress |
| C/C++ runtime | C/C++ runtime | start code, setjmp, string and memory functions: assembly in the original; one tiny stream function | leave as assembly | in progress |
| libxml2 | libxml2 | three parser functions: the source is right, the compiler's memory layout differs | worked on | in progress |
| Sony SDK | SCE SDK | DNAS (network login, not touched); vector library and system calls (assembly in the original) | — | done |
| Encryption | Crypto | time_mi_export (one instruction), B_CreateHardwareChooser, a few unnamed pieces | worked on | in progress |
| Online services | Online services | done | — | done |
| Network | Network stack | done | — | done |
| Scripting | Pawn scripting | done | — | done |
| Voice and sound | Sound | done | — | done |
| Video playback | Video playback | motion compensation: assembly in the original | — | done |
| zlib | zlib | done | — | done |
