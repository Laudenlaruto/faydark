#!/usr/bin/env python3
"""Find which EE-GCC version + flags reproduce retail functions byte-for-byte.

    tools/compiler_probe.py build/probe/lump.cpp lumpInitNames__FPv lumpHeaderSize__FPv
"""
import itertools
import subprocess
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parent.parent
# Linux builds only: the 2.95.x packages are SN Systems Windows executables, and
# the retail ELF names /usr/local/sce/ee/gcc, i.e. Sony's own Linux toolchain.
COMPILERS = sorted(p.name for p in (ROOT / "tools" / "compilers").iterdir()
                   if p.name.startswith("ee-gcc") and (p / "bin" / "ee-gcc").exists())
FLAGSETS = ["-O2", "-O1", "-O3", "-O2 -fno-strength-reduce", "-O2 -fno-schedule-insns",
            "-O2 -fno-schedule-insns2", "-O2 -fno-gcse", "-O2 -funroll-loops"]


def func_bytes(path: Path, names):
    elf = ELFFile(open(path, "rb"))
    out = {}
    syms = [s for s in elf.get_section_by_name(".symtab").iter_symbols() if s.name in names]
    for s in syms:
        sec = elf.get_section(s["st_shndx"])
        off = s["st_value"] - sec["sh_addr"]  # sh_addr is 0 in objects, the load address in the ELF
        out[s.name] = sec.data()[off:off + s["st_size"]]
    return out


def main():
    src = Path(sys.argv[1]).resolve()
    names = sys.argv[2:]
    want = func_bytes(ROOT / "iso" / "SLUS_205.65", names)
    results = []
    for cc, flags in itertools.product(COMPILERS, FLAGSETS):
        obj = ROOT / "build" / "probe" / f"{src.stem}.{cc}.{abs(hash(flags))}.o"
        r = subprocess.run([str(ROOT / "tools" / "ee-cc"), "-V", cc, *flags.split(), "-G0", "-c", str(src), "-o", str(obj)],
                           capture_output=True, text=True)
        if r.returncode != 0:
            results.append((cc, flags, "compile error: " + r.stderr.strip().splitlines()[-1] if r.stderr.strip() else "error"))
            continue
        got = func_bytes(obj, names)
        score = []
        for n in names:
            a, b = want[n], got.get(n, b"")
            same = sum(1 for i in range(0, min(len(a), len(b)), 4) if a[i:i + 4] == b[i:i + 4])
            score.append(f"{n.split('__')[0]}: {'MATCH' if a == b else f'{same}/{len(a) // 4} insns'}")
        results.append((cc, flags, ", ".join(score)))
    for cc, flags, s in results:
        print(f"{cc:22} {flags:28} {s}")


if __name__ == "__main__":
    main()
