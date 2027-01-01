# Faydark

Faydark is a matching decompilation of *Champions of Norrath* (PlayStation 2, USA, `SLUS_205.65`). It contains C and C++ source code. The original compilers make the retail executable from it, byte for byte.

To play the game on a Mac or on Linux, use the port: [kelethin](https://github.com/Laudenlaruto/kelethin).

**This repository does not contain game data.** You must have your own copy of the game.

## Status

The executable is identical to the original, and all the code of the game itself is C or C++.

| Functions | Number |
|---|---|
| Decompiled, or built from the original library source | 14,205 of 14,606 (99.6 % of the main code) |
| Match, but one detail of the source is a guess ([list](config/inferred.txt)) | 3 |
| Stay assembly: Sony's network login (156) and functions that were assembly in the original (242) | 398 |

[docs/remaining.md](docs/remaining.md) shows the status of each area.

## Start

1. Clone the repository into a folder with a path of 20 characters, for example `/home/me/ps2/faydark`.
2. Do the steps in [docs/building.md](docs/building.md).

The build is correct when it prints `OK: build/SLUS_205.65.elf matches SLUS_205.65`.

## Documentation

- [Build the executable](docs/building.md)
- [Decompile a function](docs/decompiling.md): the compiler, the steps and the rules
- [Matching notes](docs/matching-notes.md): what we know about this compiler
- [Repository contents](docs/repository.md)
- [Symbol map](docs/symbol-map.md): the functions of each subsystem
- [Asset formats](docs/asset-formats.md): the files on the disc
- [Progress log](docs/progress-log.md): the history

## Acknowledgements

- [EQOA matching decompilation](https://github.com/DabDavis/eqoa-decomp): the model for parts of `src/engine`. We used commit `e803a6a`, the last one with the [MIT license](LICENSES/eqoa-decomp-MIT.txt) (© 2026 DabDavis). Do not copy from later commits, because their license is the AGPL.
- [Champions of Norrath decomp project](https://github.com/ensapra/champions-of-norrath): a reference for many functions.

## License

The work of this project is in the public domain ([CC0](LICENSE)). CC0 does not apply to the game, to the libraries or to the parts that other persons made. Refer to [NOTICE.md](NOTICE.md).

This is an unofficial fan project. The publisher and the developer of the game did not make or approve it.
