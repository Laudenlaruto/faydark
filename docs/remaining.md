# What's left

Shown on the dashboard (tools/worker/dashboard.py reads the table below). One row
per subsystem of build/symbol_map.json (tools/symbol_map.py): the Subsystem
column is the start of its label. The dashboard adds, live, the share done
(code bytes and functions in config/decompiled.txt) and the drafts
(`#ifdef NONMATCHING` blocks) of each; a subsystem missing here still gets a
row. Update a row's text when its state changes, and keep it to one short line.

| Area | Subsystem | What's left | Next step | Status |
|------|-----------|-------------|-----------|--------|
| Game code | Game code | mostly large functions: the player, the monsters, the shop and skill screens | — | in progress |
| Snowblind engine | Snowblind engine | windows and text, scenes and light, sprites, spell events | — | in progress |
| C/C++ runtime | C/C++ runtime | list and text containers made for the game's types; some assembly | — | in progress |
| libxml2 | libxml2 | nothing more to get (4 functions depend on a text nobody has) | — | done |
| Sony SDK | SCE SDK | DNAS (network login), vector and network libraries | — | in progress |
| Encryption | Crypto | about 25 stubborn functions | — | in progress |
| Online services | Online services | the large reply handlers, Unicode tables | — | in progress |
| Network | Network stack | the connection protocol and routes | — | in progress |
| Scripting | Pawn scripting | the script interpreter | — | in progress |
| Voice and sound | Sound | the larger sound functions, keyboard and headset drivers | — | in progress |
| Video playback | Video playback | not started | — | todo |
| zlib | zlib | done | — | done |
