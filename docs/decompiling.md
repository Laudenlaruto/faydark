# Decompiling functions

## The compiler

The retail executable was built with **Sony's ee-gcc 2.96 (`2.96-ee-001003-1`)**
at **`-O2`**, default small-data threshold (`-G8`), as C++ with the GCC 2 ABI.
Established by compiling reconstructed functions with every candidate EE
compiler and comparing bytes (`tools/compiler_probe.py`):

| Compiler | `lumpInitNames` | `lumpHeaderSize` |
|---|---|---|
| ee-gcc 2.9-990721 | 4/13 | 3/8 |
| ee-gcc 2.9-991111 (and -01, a) | 8/13 | 3/8 |
| **ee-gcc 2.96** | **match** | **match** |

The 2.95.x packages are SN Systems Windows builds; the ELF's embedded
`/usr/local/sce/ee/gcc` paths point at Sony's Linux toolchain, so they were not
considered.

ee-gcc is a 32-bit Linux binary. `tools/ee-cc` runs it in a `linux/386`
container (Docker or OrbStack), mounting the repo at the same path:

```bash
tools/get_compiler.sh            # downloads ee-gcc2.96 from decomp.me's archive
tools/ee-cc -O2 -c foo.cpp -o foo.o
```

## Workflow

1. Pick a function in `asm/` (names are the real ones, demangle with
   `tools/gcc2_demangle.py`; [symbol-map.md](symbol-map.md) shows the class and
   its unit). Leaf functions in game code are the easiest start.
2. Write C++ for it in `src/<region>/<name>.cpp`. Iterate quickly with
   `tools/compiler_probe.py src/... <mangled name>` (or decomp.me, preset
   "ee-gcc2.96", flags `-O2`), until it matches.
3. Add its address range to `config/decompiled.txt` (end = start of the next
   function, i.e. including alignment padding):

   ```
   0x00166548 0x00166580 main/lump_init     # lumpInitNames(void *)
   ```

4. `python3 configure.py --split && ninja`. The check must still say `OK`.
   `tools/progress.py` reports how much is decompiled.

Matching tips for this compiler:

- Loops are often written with an index (`for (i = 0; i < h->count; i++) e[i]...`);
  GCC's strength reduction then produces the pointer-increment code you see.
- Order of operands in `a + b` changes `addu` operand order; intermediate
  pointer variables change register allocation.
- The `nop` before short backward branches is the compiler's R5900
  short-loop erratum workaround, not something to reproduce in source.

## How a decompiled range is linked

`gen_config.py` cuts each `config/decompiled.txt` range out of the surrounding
asm piece and emits a splat `cpp` subsegment. `configure.py` compiles it with
`tools/ee-cc` and, because ee-gcc objects have 8-byte aligned `.text` while
the asm pieces are linked with `SUBALIGN(4)`, inserts `. = ALIGN(8)` after each
compiled object, exactly like the original link did.

Once every function of an original translation unit is decompiled, merge the
ranges into one `.cpp` file per unit (unit boundaries are in the splat config).

## Towards a PC port

A Dusklight-style port needs the game logic as C++ but replaces the PS2
platform layer. In this executable that layer is well separated:

- **Rendering:** GS/VIF/VU1 code (`sceGs*`, `sceVif*`, `dma*`, the `.vutext`
  microcode, `draw*` and `VIRaster`) → reimplement on a modern API.
- **Input / memory card / disc:** `pad*`, `MC*` / `sceMc*`, `cd*` → SDL and
  the host filesystem (assets already readable with `tools/assets/`).
- **Audio:** `sound*` + IOP `SNDDRV.IRX` → software mixer playing decoded
  VAG/VAT streams.
- **Online (`RealmService`, `GenericAPI`, SSL, DNAS):** stub out.

Game code (`GameObject` → `Creature` → monsters, `Player`, skills, items,
world/route logic, Pawn level scripts) is what to decompile first; see the
class hierarchy in [symbol-map.md](symbol-map.md).
