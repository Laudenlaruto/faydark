#!/usr/bin/env python3
"""Fast matching loop for one C++ file (no re-split, no full link).

    tools/match.py src/main/lump.cpp            # every function in the file
    tools/match.py src/main/lump.cpp lumpLoad   # only functions containing "lumpLoad"

Compiles with ee-gcc 2.96 -O2, links the object's .text at the original address
of its first function against every symbol of the current build (so calls,
globals and extern'd string literals resolve to their real addresses), then
compares each function byte-for-byte with retail and shows a side-by-side diff.

The full `ninja` check stays the authority; this is for iterating quickly.
"""

from __future__ import annotations

import os
import subprocess
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from gcc2_demangle import demangle  # noqa: E402

BIN = ROOT / "tools" / "binutils" / "bin" / "mips64r5900el-ps2-elf-"
ORIG = ROOT / "iso" / "SLUS_205.65"
BUILT = ROOT / "build" / "SLUS_205.65.elf"
OUT = ROOT / "build" / "match"
GP = 0x004879F0
CFLAGS = os.environ.get("EE_CFLAGS", "-O2 -G8").split()


def elf_syms(path: Path):
    e = ELFFile(open(path, "rb"))
    out = {}
    for s in e.get_section_by_name(".symtab").iter_symbols():
        if s.name and s["st_info"]["type"] in ("STT_FUNC", "STT_OBJECT", "STT_NOTYPE") and s["st_shndx"] != "SHN_UNDEF":
            out.setdefault(s.name, (s["st_value"], s["st_size"], s["st_info"]["type"]))
    return out


def read_at(path: Path, addr: int, size: int) -> bytes:
    e = ELFFile(open(path, "rb"))
    for s in e.iter_sections():
        if s["sh_flags"] & 2 and s["sh_type"] == "SHT_PROGBITS" and s["sh_addr"] <= addr < s["sh_addr"] + s["sh_size"]:
            o = addr - s["sh_addr"]
            return s.data()[o:o + size]
    return b""


def syms_ld(defined: set) -> Path:
    """PROVIDE() every symbol of the current build at its real address."""
    path = OUT / "syms.ld"
    src = BUILT if BUILT.exists() else ORIG
    lines = [f"_gp = 0x{GP:08X};  /* assigned, not PROVIDEd: ld would otherwise compute its own */"]
    for name, (addr, _, _) in elf_syms(src).items():
        if name in defined or name == "_gp" or not name.replace("_", "a").replace("$", "a").replace(".", "a").isalnum():
            continue
        lines.append(f'PROVIDE("{name}" = 0x{addr:08X});')
    path.write_text("\n".join(lines) + "\n")
    return path


def disasm(path: Path, start: int, size: int) -> list[str]:
    r = subprocess.run([f"{BIN}objdump", "-d", "--no-show-raw-insn", f"--start-address=0x{start:x}",
                        f"--stop-address=0x{start + size:x}", str(path)], capture_output=True, text=True)
    out = []
    for line in r.stdout.splitlines():
        if ":\t" in line and line.strip()[:1].isalnum() and not line.endswith(">:"):
            out.append(line.split(":\t", 1)[1].replace("\t", " "))
    return out


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    src = Path(sys.argv[1]).resolve()
    only = sys.argv[2:]
    OUT.mkdir(parents=True, exist_ok=True)
    obj = OUT / (src.stem + ".o")
    # -ffunction-sections lets every function be placed at its own retail
    # address, so a file can be checked before all of its functions exist.
    r = subprocess.run([str(ROOT / "tools" / "ee-cc"), *CFLAGS, "-DNONMATCHING", "-ffunction-sections", "-c", str(src), "-o", str(obj)],
                       capture_output=True, text=True, cwd=ROOT)
    if r.returncode != 0:
        sys.stderr.write(r.stderr)
        sys.exit(1)

    o = ELFFile(open(obj, "rb"))
    secnames = {i: s.name for i, s in enumerate(o.iter_sections())}
    funcs = sorted((secnames[s["st_shndx"]], s["st_size"], s.name) for s in o.get_section_by_name(".symtab").iter_symbols()
                   if s["st_info"]["type"] == "STT_FUNC" and isinstance(s["st_shndx"], int))
    if not funcs:
        sys.exit("no functions in object")
    orig = elf_syms(ORIG)

    defined = {s.name for s in o.get_section_by_name(".symtab").iter_symbols()
               if s.name and s["st_shndx"] != "SHN_UNDEF" and s["st_info"]["bind"] != "STB_LOCAL"}
    script = OUT / "match.ld"
    script.write_text(f"""INCLUDE {syms_ld(defined)}
SECTIONS {{
  .rodata 0x02000000 : {{ *(.rodata) *(.rodata.*) }}
  .data : {{ *(.data) *(.sdata) *(.lit4) *(.lit8) }}
  .bss : {{ *(.sbss) *(.bss) *(COMMON) *(.scommon) }}
  /DISCARD/ : {{ *(.reginfo) *(.mdebug*) *(.pdr) *(.comment) *(.gnu.attributes) *(.MIPS.abiflags) *(.eh_frame) }}
}}
""")

    def link(target: str, linked: Path):
        """Link with `target` at its retail address and every other function
        parked in spare memory, so a wrong-sized neighbour cannot overlap it."""
        placement = []
        moved.clear()
        spare = 0x02100000
        t0 = orig[target][0] if target in orig else -1
        t1 = t0 + max(orig[target][1], 4) if target in orig else -1
        for sec, size, name in funcs:
            if name in orig:
                a = orig[name][0]
                overlaps = name != target and a < t1 and a + size > t0
                if not overlaps:
                    placement.append(f"--section-start={sec}=0x{a:08X}")
                    continue
            placement.append(f"--section-start={sec}=0x{spare:08X}")
            if name in orig:
                moved[spare] = orig[name][0]
            spare += (size + 15) & ~15
        r = subprocess.run([f"{BIN}ld", "-EL", "-m", "elf32lr5900", "-nostdlib", "--no-check-sections", "-e", "0",
                            "--noinhibit-exec", *placement, "-T", str(script), "-o", str(linked), str(obj)],
                           capture_output=True, text=True)
        return [l for l in r.stderr.splitlines() if "undefined reference" in l]

    moved = {}  # parked address -> retail address, for calls into moved neighbours

    def same(got: bytes, want: bytes, addr: int) -> bool:
        """Equal, treating a `jal` into a parked neighbour as a jal to its retail address."""
        if got == want:
            return True
        if len(got) != len(want):
            return False
        for i in range(0, len(got), 4):
            g = int.from_bytes(got[i:i + 4], "little")
            w = int.from_bytes(want[i:i + 4], "little")
            if g == w:
                continue
            if g >> 26 == 3 and w >> 26 == 3:
                region = (addr + i) & 0xF0000000
                if moved.get(region | ((g & 0x3FFFFFF) << 2)) == region | ((w & 0x3FFFFFF) << 2):
                    continue
            return False
        return True

    linked = OUT / (src.stem + ".elf")
    undefined = link(funcs[0][2], linked)
    for l in sorted(set(undefined))[:10]:
        print("  ! " + l.split(": ", 1)[-1])

    o2 = ELFFile(open(obj, "rb"))
    if o2.get_section_by_name(".rodata") is not None and o2.get_section_by_name(".rodata")["sh_size"]:
        print("  note: object has its own .rodata (string literals / jump tables / constants); "
              "references to it cannot match until that data is migrated")

    total = ok = 0
    for _sec, size, name in funcs:
        pretty = demangle(name).pretty
        if only and not any(k in name or k in pretty for k in only):
            continue
        total += 1
        if name not in orig:
            print(f"?? {pretty}: not in retail (wrong name/signature: {name})")
            continue
        oaddr, osize, _ = orig[name]
        link(name, linked)
        got = read_at(linked, oaddr, size)
        want = read_at(ORIG, oaddr, osize)
        if same(got, want, oaddr):
            ok += 1
            print(f"OK {pretty}")
            continue
        a, b = disasm(ORIG, oaddr, osize), disasm(linked, oaddr, size)
        n_same = sum(1 for x, y in zip(a, b) if x == y)
        print(f"-- {pretty}: {n_same}/{len(a)} instructions identical, size {size:#x} vs {osize:#x}")
        for i in range(max(len(a), len(b))):
            x = a[i] if i < len(a) else ""
            y = b[i] if i < len(b) else ""
            mark = "  " if x == y else "!="
            print(f"   {i * 4:4x} {mark} {x:44.44} | {y}")
    print(f"{ok}/{total} functions match")


if __name__ == "__main__":
    main()
