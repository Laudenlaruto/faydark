# Faydark

A matching decompilation of *Champions of Norrath* (PS2, USA, `SLUS_205.65`),
aiming eventually at a native PC port in the spirit of Dusklight.

This is an unofficial fan project, not affiliated with or endorsed by the
game's publisher or developer.

**Status:** the executable rebuilds **byte-for-byte** from source (1,464
disassembled objects + decompiled C++), with the original compiler identified
and working. 5099 functions are decompiled so far across the resource, item,
creature, and other units; the pipeline handles the rest. The asset formats
are mapped and most of them convert to PNG/WAV.

You need your own copy of the game. Nothing from the disc is in this repo.

## Setup

**Clone into a folder whose full path is 20 characters long**, for example `/home/me/ps2/faydark`. The original compiler's output can
depend on the length of that path: in a longer one, 17 library files came out different and the last build step ended with
just `Killed`. Other lengths may work but are not tested; see "A second checkout must have a path of the same length" in
[docs/decompiling.md](docs/decompiling.md).

```bash
python3 -m venv .venv && .venv/bin/pip install -r requirements.txt
tools/build_binutils.sh                           # PS2 (R5900) binutils, ~5 min
tools/get_compiler.sh                             # ee-gcc 2.96 (needs Docker/OrbStack)
tools/get_compiler.sh ee-gcc2.9-991111            # its binutils 2.9-ee assembles libxml2
.venv/bin/python tools/extract_iso.py "/path/to/Champions of Norrath (USA).iso"
.venv/bin/python configure.py
.venv/bin/ninja
```

`ninja` assembles/compiles everything, links `build/SLUS_205.65.elf`, and
checks that every byte the PS2 loads is identical to retail:

```
OK: build/SLUS_205.65.elf matches SLUS_205.65 (0x1e18200 bytes, sha1 9d3925b2...)
```

## What's here

| | |
|---|---|
| `configure.py` | generates `build.ninja`; runs the splitter on first use |
| `config/SLUS_205.65.yaml` | splat config: 426 game/engine units in `.text`, 1,024 code/data/blob pieces in `.srs` |
| `config/symbol_addrs.txt` | 18,961 symbols recovered from the retail ELF (it was shipped unstripped) |
| `config/decompiled.txt` | functions built from `src/` instead of `asm/` (byte-matching only) |
| `src/` | decompiled C++ |
| `tools/gen_config.py` | builds the splat config + symbols from the retail ELF |
| `tools/check.py` | matching check (section image, loader image, entry point) |
| `tools/symbol_map.py` | code map: units, subsystems, classes, hierarchy, vtables |
| `tools/gcc2_demangle.py` | demangler for GCC 2.x C++ names (modern `c++filt` dropped it) |
| `tools/ee-cc`, `tools/ee-cc-daemon`, `tools/compiler_probe.py` | run the original compiler; find matching source/flags |
| `tools/match.py`, `tools/show.py`, `tools/draft.py`, `tools/permute.py` | decompiling: check a file against retail, read asm, m2c drafts, decomp-permuter |
| `tools/import_upstream.py` | verify and promote local drafts already matched upstream |
| `tools/upstream_candidates.py`, `tools/worker/upstream-sync.sh` | refresh upstream references and generate the unattended agent's candidate queue |
| `tools/assets/norrath.py` | unpack `.lmp`/`.gob`/`.csf`, convert textures/audio |

## Docs

- [docs/symbol-map.md](docs/symbol-map.md): what the 14,370 functions are, by subsystem; class hierarchy
- [docs/asset-formats.md](docs/asset-formats.md): disc file formats, what's decoded
- [docs/decompiling.md](docs/decompiling.md): compiler, workflow, path to a PC port
- [docs/matching-notes.md](docs/matching-notes.md): what the runs learned about matching this compiler (search it)

## Assets

```bash
.venv/bin/python tools/assets/norrath.py extract-all iso -o extracted_assets [--vat]
```

Writes ~11,800 files: 2,230 textures as PNG, 3,641 sound effects as WAV, the
25 levels' world/object/script/cutscene data, UI scenes; `--vat` also splits
each level's music/ambience/dialogue bank into named WAVs.

## Acknowledgements

The [EQOA matching decompilation](https://github.com/DabDavis/eqoa-decomp) (EverQuest Online Adventures, the same Snowblind
engine) is the model for parts of `src/engine`. The code comes from commit `e803a6a`, the last one under the MIT licence
(© 2026 DabDavis; [LICENSES/eqoa-decomp-MIT.txt](LICENSES/eqoa-decomp-MIT.txt)). Later commits are AGPL: do not copy from them.

The [Champions of Norrath decompdecomp project](https://github.com/ensapra/champions-of-norrath)
(MIT licence, © its contributors) publishes C for many functions of the same
executable. The unattended agent reads it as a reference (see
[tools/worker/README.md](tools/worker/README.md)); Faydark's C++ is written and
matched here.
