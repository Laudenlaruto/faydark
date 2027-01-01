# Faydark

A matching decompilation of *Champions of Norrath* (PS2, USA, `SLUS_205.65`): C and C++ source that the original compilers turn
back into the retail executable, byte for byte. The long-term aim is a native port in the spirit of Dusklight ([roadmap](pc/ROADMAP.md)); it goes on in its own repository, `kelethin`.

This is an unofficial fan project, not affiliated with or endorsed by the game's publisher or developer.

**Status:** the executable rebuilds **byte-for-byte**, and all of the game's own code is written in C and C++.

- 14205 functions are decompiled (or built from the original library source) out of 14606; that is 99.6 % of the main code.
- 3 more match as well, but a detail of their source is a guess, so they are not counted ([config/inferred.txt](config/inferred.txt)).
- The other 398 are linked from disassembly: 156 belong to Sony's protected network login (DNAS), which stays untouched, and 242 were
  assembly in the original.

By area: [docs/remaining.md](docs/remaining.md).

**You need your own copy of the game.** Nothing from the disc is in this repo.

## Setup

**Clone into a folder whose full path is 20 characters long**, for example `/home/me/ps2/faydark`. The original compiler's output can
depend on the length of that path: in a longer one, 17 library files came out different and the last build step ended with
just `Killed`. Other lengths may work but are not tested; see "A second checkout must have a path of the same length" in
[docs/decompiling.md](docs/decompiling.md).

```bash
python3 -m venv .venv && .venv/bin/pip install -r requirements.txt
tools/build_binutils.sh                           # PS2 (R5900) binutils, ~5 min
tools/get_compiler.sh                             # ee-gcc 2.96 (needs Docker/OrbStack)
tools/get_compiler.sh ee-gcc2.9-991111            # Sony's older compiler and assembler, for the libraries
.venv/bin/python tools/extract_iso.py "/path/to/Champions of Norrath (USA).iso"
.venv/bin/python configure.py
.venv/bin/ninja
```

`ninja` compiles and assembles everything, links `build/SLUS_205.65.elf`, and checks that every byte the PS2 loads is identical to
retail:

```
OK: build/SLUS_205.65.elf matches SLUS_205.65 (0x1e18200 bytes, sha1 9d3925b2...)
```

## Working on a function

```bash
.venv/bin/python tools/show.py <mangled name>            # its disassembly, with strings and call targets
.venv/bin/python tools/draft.py <mangled name>           # a first draft by m2c (tools/get_ext_tools.sh fetches it)
.venv/bin/python tools/match.py src/main/resource.cpp    # compile a file and compare it with retail
.venv/bin/python tools/progress.py                       # how far the project is
```

A function counts only when the full build is still identical. Code that exists just to steer the compiler is not accepted
(`tools/fakematch.py`; the few exceptions, with their evidence, are in `tools/fakematch_exceptions.txt`). The whole workflow is in
[docs/decompiling.md](docs/decompiling.md).

## What's here

| | |
|---|---|
| `src/main/` | the game |
| `src/engine/` | the Snowblind engine, `VI*` classes ([README](src/engine/README.md)) |
| `src/lib/` | the libraries, one folder each; most have a README with their source, licence and flags |
| `src/runtime/` | parts of the compiler's runtime that Sony changed |
| `src/perm/` | hints for the permuter ([README](src/perm/README.md)) |
| `config/decompiled.txt` | the functions built from `src/` instead of disassembly |
| `config/inferred.txt` | the three of them with a guessed detail |
| `config/data_words.txt` | addresses and numbers in the disassembled data that the splitter mixes up; corrected after every split (`tools/fix_data_words.py`) |
| `config/cflags.txt` | compiler and flags per folder or file, with the evidence |
| `config/symbol_addrs.txt`, `config/SLUS_205.65.yaml` | symbols of the retail ELF (it was shipped unstripped) and the splat config; made by `tools/gen_config.py` |
| `configure.py` | generates `build.ninja`; runs the splitter on first use |
| `tools/` | the build and matching tools; each says at its top what it does |
| `tools/assets/norrath.py` | unpacks the game's archives |
| `pc/` | the native port up to January 2027; it goes on in the repository `kelethin` ([README](pc/README.md)). Still needed here: `data/gen.py` and the dashboard |
| `tools/worker/` | the server jobs: dashboard and helpers ([README](tools/worker/README.md)) |

## Docs

- [docs/decompiling.md](docs/decompiling.md): the compiler, the workflow and its rules, the path to a PC port
- [docs/matching-notes.md](docs/matching-notes.md): what was learned about matching this compiler (search it)
- [docs/remaining.md](docs/remaining.md): the state of each area, and what stays assembly
- [docs/symbol-map.md](docs/symbol-map.md): what the functions are, by subsystem; class hierarchy
- [docs/asset-formats.md](docs/asset-formats.md): the disc's file formats and what is decoded
- [docs/progress-log.md](docs/progress-log.md): the history, newest entry first

## Assets

```bash
.venv/bin/python tools/assets/norrath.py extract-all iso -o extracted_assets [--vat]
```

Writes ~11,800 files: 2,230 textures as PNG, 3,641 sound effects as WAV, the 25 levels' world/object/script/cutscene data and the
UI scenes; `--vat` also splits each level's music, ambience and dialogue bank into named WAVs.

## Acknowledgements

- The [EQOA matching decompilation](https://github.com/DabDavis/eqoa-decomp) (EverQuest Online Adventures, the same Snowblind engine) is
  the model for parts of `src/engine`. The code comes from commit `e803a6a`, the last one under the MIT licence (© 2026 DabDavis,
  [LICENSES/eqoa-decomp-MIT.txt](LICENSES/eqoa-decomp-MIT.txt)). Later commits are AGPL: do not copy from them.
- The [Champions of Norrath decomp project](https://github.com/ensapra/champions-of-norrath) (MIT licence, © its contributors)
  publishes C for many functions of the same executable. It was used as a reference; Faydark's C++ is written and matched here.
- The original sources of the libraries the game links are in `src/lib/`, each under its own licence.
