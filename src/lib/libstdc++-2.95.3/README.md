# libstdc++ of GCC 2.95.3 (vendored: string and allocator instantiations)

The game uses `std::string` and the SGI STL of its toolchain. Template code is compiled where it
is instantiated, so most of it belongs to the game's own files; what libstdc++ itself
instantiates can be built from its sources. These are the libstdc++ headers (`std/`, `stl/`) and
the two instantiation files of GCC 2.95.3, unchanged. 11 functions match
(`config/decompiled.txt`): `basic_string<char>::find`, `find_first_of`, `find_first_not_of`
(two), `Rep::alloc`, `resize`, `compare`, `replace(size_type, size_type, const char *,
size_type)`, and the allocator's `_S_refill`, `_S_chunk_alloc`, `_S_oom_malloc`.

- **Source:** `gcc-g++-2.95.3.tar.gz` from https://ftp.gnu.org/gnu/gcc/gcc-2.95.3/ (1,627,575
  bytes, sha256 `f82baf09502b0e908851bb983847c4431c8029493038e4b375c8a98f0ec7e73f`): its
  `libstdc++/` directory without the other `.cc` files, tests and build files. Licence: GPL
  with the libstdc++ exception stated in the files (`COPYING`); `stl/` is SGI's and HP's.
- **`cstrmain.cc`:** what the makefile builds as `cstrmain.o` (`-DC` and every name of
  `STRFUNCS`, `sinst.cc`). Ours defines the macros and includes the file.
- **`cstrmain_ndebug.cc`:** the same with `NDEBUG`, as in the game's release build: the range
  checks of bastring.h are `assert`s when exceptions are off, and retail's `resize`, `compare`
  and `replace` have none. (`alloc` only matches without it: these instantiations come from
  different files of the game.)
- **Flags** (`config/cflags.txt`): `-mcheck-zero-division -G0 -g -fno-fast-math`, libio's and
  newlib's headers, `<new>`/`<exception>` of `../gcc-20001003/gcc/cp/inc`, `-include .../wrap/malloc.h`, `--source-path=../../../../src/libstdc++/`,
  `--assembler=ee-gcc2.9-991111`.
- These functions are in link-once sections (`.gnu.linkonce.t.<name>`); tools/eecc.py splits
  them like `-ffunction-sections`' own.

Not matching: two of `basic_string<char>::replace`'s overloads and `Rep::clone` (the
2000-10-03 headers give the same code: it is which file instantiated them, not the version). The STL instantiations for the game's own
types (`vector<...>::_M_insert_aux`, `_Rb_tree<...>`) belong to the game's files.

Do not edit these files to change the code they compile to.
