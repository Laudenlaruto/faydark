# Build the executable

## Before you start

- **The path of the folder must have 20 characters**, for example `/home/me/ps2/faydark`. The output of the original compiler can change with the length of the path. With a longer path, 17 library files were different and the last step stopped with `Killed`. [decompiling.md](decompiling.md) gives the details.
- On a Mac, and on Linux without 32-bit libraries, you must have Docker or OrbStack. The original compilers are 32-bit Linux programs.

## Steps

1. Install the Python packages:

   ```bash
   python3 -m venv .venv && .venv/bin/pip install -r requirements.txt
   ```

2. Build the PlayStation 2 binutils. This takes approximately five minutes:

   ```bash
   tools/build_binutils.sh
   ```

3. Download the compiler of the game:

   ```bash
   tools/get_compiler.sh
   ```

4. Download the older compiler for the libraries:

   ```bash
   tools/get_compiler.sh ee-gcc2.9-991111
   ```

5. Get the executable from your disc image:

   ```bash
   .venv/bin/python tools/extract_iso.py "/path/to/Champions of Norrath (USA).iso"
   ```

6. Prepare the build:

   ```bash
   .venv/bin/python configure.py
   ```

7. Build:

   ```bash
   .venv/bin/ninja
   ```

`ninja` compiles the code and links `build/SLUS_205.65.elf`. Then it compares each byte that the PlayStation 2 loads with the original:

```
OK: build/SLUS_205.65.elf matches SLUS_205.65 (0x1e18200 bytes, sha1 9d3925b2...)
```

## Extract the assets

This command writes approximately 11,800 files: textures as PNG, sounds as WAV, and the data of the levels. `--vat` also writes music and dialogue:

```bash
.venv/bin/python tools/assets/norrath.py extract-all iso -o extracted_assets --vat
```

Do not add these files to the repository.
