# Repository contents

| Path | Contents |
|---|---|
| `src/main/` | The game |
| `src/engine/` | The Snowblind engine, `VI*` classes ([README](../src/engine/README.md)) |
| `src/lib/` | The libraries, one folder each. Most have a README with their source, license and flags. |
| `src/runtime/` | The parts of the compiler runtime that Sony changed |
| `src/perm/` | Hints for the permuter ([README](../src/perm/README.md)) |
| `config/decompiled.txt` | The functions that the build takes from `src/` |
| `config/inferred.txt` | The three functions with a guessed detail |
| `config/data_words.txt` | Corrections for addresses and numbers that the splitter confuses |
| `config/cflags.txt` | Compiler and flags for each folder or file |
| `config/symbol_addrs.txt`, `config/SLUS_205.65.yaml` | The symbols of the original, and the configuration of the splitter |
| `configure.py` | Writes `build.ninja`. It starts the splitter the first time. |
| `tools/` | Tools for the build and for matching. The start of each file tells you what it does. |
| `tools/port_tables.py` | Describes the data of the game for the port |
| `tools/worker/` | The server and its web page ([README](../tools/worker/README.md)) |

Code for the port is between `#ifdef FAYDARK_PC` and `#endif`. Comments there that name `pc/` refer to the folder `port/` in the [kelethin](https://github.com/Laudenlaruto/kelethin) repository.

## Usual commands

Show the assembly of a function:

```bash
.venv/bin/python tools/show.py <mangled name>
```

Write a first draft of a function with m2c (`tools/get_ext_tools.sh` downloads it):

```bash
.venv/bin/python tools/draft.py <mangled name>
```

Compile a file and compare it with the original:

```bash
.venv/bin/python tools/match.py src/main/resource.cpp
```

Show the progress:

```bash
.venv/bin/python tools/progress.py
```
