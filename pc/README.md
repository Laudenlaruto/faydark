# Towards a native build

The game on a PC (first target: macOS on Apple silicon, so 64-bit from the start). The way there is in [ROADMAP.md](ROADMAP.md). What is here:

- `ee/`: a small interpreter of the PS2's processor. It runs single functions of the retail executable, as the reference for our own build of them.
- `mathtest/`: the engine's math (`src/engine/vi{matrix,quat,vect,bbox,plane}*.cpp`, 199 functions) built for this machine and compared with the reference on random input.
- `engine/`: what replaces the PS2's assembly.
- `dashboard/`: the port's page on the dashboard (`/port`).

```bash
pc/build.sh                                                    # needs iso/SLUS_205.65 and build/symbol_map.json (tools/symbol_map.py)
build/pc/mathtest iso/SLUS_205.65 1000                         # with this machine's rounding and C library
build/pc/mathtest-newlib iso/SLUS_205.65 1000 ps2              # with the PS2's rounding and the game's own C library
build/pc/mathtest-newlib iso/SLUS_205.65 1000 ps2 cut          # the reference cuts its divisions off too
```

Rules:

- Code for the PC stands behind `#ifdef FAYDARK_PC` next to the original's. The matching build never defines it and stays byte-identical.
- One rounding per operation, as on the PS2: `-ffp-contract=off` (clang and GCC otherwise fuse a multiplication and an addition on arm64).
- A class must look the same in every file. Even a copy constructor that does nothing special changes how arm64 returns the class, so on a PC `vimath.h` has none.

The reference follows PCSX2's defaults (results cut off, div and sqrt rounded). The real FPU can differ from that in the last bit.
