# State of each area

The matching work is finished: all of the game's own code is built from source. What still comes from disassembly was
assembly in the original, or is Sony's protected network login (DNAS), which stays untouched.

The dashboard shows this table (tools/worker/dashboard.py reads it), with the share done of each area counted live.
One row per area (`area_of` in tools/worker/dashboard.py files every function by the folder of its source): the Subsystem column is the start of its name.
Keep each text to one short line.

| Area | Subsystem | What's left | Next step | Status |
|------|-----------|-------------|-----------|--------|
| Game code | Game code | finished; Player's constructor and creature steering have a guessed detail and are not counted | — | done |
| Snowblind engine | Snowblind engine | finished; radial flora has a guessed detail and is not counted | — | done |
| C/C++ runtime | C/C++ runtime | finished; start code, setjmp, string and memory functions were assembly in the original | — | done |
| libxml2 | libxml2 | finished | — | done |
| Sony SDK | SCE SDK | finished; system calls and vector library were assembly in the original | — | done |
| Online login | DNAS | Sony's protected login library: left alone on purpose, only its outer interface is written | — | done |
| Encryption | Crypto | finished | — | done |
| Online services | Online services | finished | — | done |
| Network | Network stack | finished | — | done |
| Scripting | Pawn scripting | finished | — | done |
| Voice and sound | Sound | finished | — | done |
| Video playback | Video playback | finished; motion compensation was assembly in the original | — | done |
| zlib | zlib | finished | — | done |
