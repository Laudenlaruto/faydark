# Towards a native build

The game on a PC (first target: macOS on Apple silicon, so 64-bit from the start). The way there is in [ROADMAP.md](ROADMAP.md). What is here:

- `ee/`: a small interpreter of the PS2's processor. It runs single functions of the retail executable, as the reference for our own build of them.
- `mathtest/`: the engine's math (`src/engine/vi{matrix,quat,vect,bbox,plane}*.cpp`, 199 functions) built for this machine and compared with the reference on random input.
- `engine/`: what replaces the PS2's assembly.
- `data/`: the game's own data (item tables, resource lists, texts...), read from the player's copy of the executable when the port starts. The project holds only
  the description: `gen.py` (runs where the PS2 build runs) compiles every source file with debug information, takes the type of each variable that no C file defines, and writes its
  name, address and layout into `tables.inc`. `data.cpp` defines those variables, fills them, and turns the 4-byte addresses in them into pointers. `gen.py` also lists what does
  not fit together (`build/pcdata/report.txt`): variables declared with several types, addresses hidden in numbers, words the splitter misreads.
- `dashboard/`: the port's page on the dashboard (`/port`).

```bash
pc/build.sh                                                    # needs iso/SLUS_205.65 and build/symbol_map.json (tools/symbol_map.py)
build/pc/mathtest iso/SLUS_205.65 1000                         # with this machine's rounding and C library
build/pc/mathtest-newlib iso/SLUS_205.65 1000 ps2              # with the PS2's rounding and the game's own C library
build/pc/mathtest-newlib iso/SLUS_205.65 1000 ps2 cut          # the reference cuts its divisions off too
```

```bash
pc/data/build.sh && build/pc/datatest iso/SLUS_205.65          # reads all data, turns it back into the PS2's form and compares every byte; makes mistakes on purpose too
pc/data/layout.py                                              # does this machine's compiler lay out the classes as tables.inc says?
```

`pc/check.py` compiles all of the game's code for this machine (syntax only, ten seconds) and groups what stops it. `pc/tops2.sh` sends the changes to a copy on the build server and
checks that every function still matches the PS2's.

Addresses in 64 bits (`src/ptrint.h`; on the PS2 all of it is `int`, a plain pointer, `<?` and `>?`):

- `ptrint`, `uptrint`: a number that can hold an address. A position in a `VIList` is one, and so are the values of messages and calls that carry a pointer.
- `FILE_POINTER(T)`: a pointer inside a structure that comes from a file or goes into one. It stays four bytes, counted from the start of the game's memory, so the structure keeps its layout.
- `// PC64:` marks a place that compiles but does not work here yet, with the reason. `grep -rn "PC64:" src` is the list.

Rules:

- Code for the PC stands behind `#ifdef FAYDARK_PC` next to the original's. The matching build never defines it and stays byte-identical.
- One rounding per operation, as on the PS2: `-ffp-contract=off` (clang and GCC otherwise fuse a multiplication and an addition on arm64).
- A class must look the same in every file. Even a copy constructor that does nothing special changes how arm64 returns the class, so on a PC `vimath.h` has none.

The reference follows PCSX2's defaults (results cut off, div and sqrt rounded). The real FPU can differ from that in the last bit.
