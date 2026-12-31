# What's left

Shown on the dashboard (tools/worker/dashboard.py reads the table below). One row
per subsystem of build/symbol_map.json (tools/symbol_map.py): the Subsystem
column is the start of its label. The dashboard adds, live, the share done
(code bytes and functions in config/decompiled.txt) and the drafts
(`#ifdef NONMATCHING` blocks) of each; a subsystem missing here still gets a
row. Update a row's text when its state changes, and keep it to one short line.

| Area | Subsystem | What's left | Next step | Status |
|------|-----------|-------------|-----------|--------|
| Game code | Game code | Player's constructor and creature steering are exact, but with a guessed detail: inferred, not counted | evidence for the guess | done |
| Snowblind engine | Snowblind engine | radial flora: the same | evidence for the guess | done |
| C/C++ runtime | C/C++ runtime | start code, setjmp, string and memory functions: assembly in the original | leave as assembly | done |
| libxml2 | libxml2 | done | — | done |
| Sony SDK | SCE SDK | DNAS (network login, not touched); vector library and system calls (assembly in the original) | — | done |
| Encryption | Crypto | done | — | done |
| Online services | Online services | done | — | done |
| Network | Network stack | done | — | done |
| Scripting | Pawn scripting | done | — | done |
| Voice and sound | Sound | done | — | done |
| Video playback | Video playback | motion compensation: assembly in the original | — | done |
| zlib | zlib | done | — | done |
