#!/usr/bin/env python3
"""Verify a rebuilt ELF against the retail SLUS_205.65.

"Matching" means the program the PS2 loads is identical: every allocatable,
non-NOBITS byte at every address, plus the entry point. This is what
`objcopy -O binary --gap-fill=0` captures, so we compare exactly that image,
and on mismatch report which symbols/sections differ.

    tools/check.py build/SLUS_205.65.elf
"""

from __future__ import annotations

import bisect
import hashlib
import re
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parent.parent
ORIG = ROOT / "iso" / "SLUS_205.65"
# sha1 of `objcopy -O binary --gap-fill=0x00 SLUS_205.65` (0x100000-0x1F18200)
EXPECTED_IMAGE_SHA1 = "9d3925b2cc7d46c7344a0f34c295df00629556fd"


def image(path: Path):
    """Flat memory image of allocatable PROGBITS sections, like objcopy -O binary."""
    elf = ELFFile(open(path, "rb"))
    chunks = []
    for s in elf.iter_sections():
        if not (s["sh_flags"] & 2) or s["sh_type"] in ("SHT_NOBITS",) or s["sh_size"] == 0:
            continue
        if s.name in (".MIPS.abiflags",):
            continue
        chunks.append((s["sh_addr"], s.data(), s.name))
    lo = min(a for a, _, _ in chunks)
    hi = max(a + len(d) for a, d, _ in chunks)
    buf = bytearray(hi - lo)
    for a, d, _ in chunks:
        buf[a - lo:a - lo + len(d)] = d
    return lo, bytes(buf), elf.header.e_entry, chunks


def load_image(path: Path):
    """What the PS2 loader sees: PT_LOAD file bytes placed at their load address."""
    elf = ELFFile(open(path, "rb"))
    raw = path.read_bytes()
    segs = []
    for seg in elf.iter_segments():
        if seg["p_type"] != "PT_LOAD" or seg["p_filesz"] == 0:
            continue
        if seg["p_paddr"] != seg["p_vaddr"]:
            raise SystemExit(f"{path}: segment at {seg['p_vaddr']:#x} has load address {seg['p_paddr']:#x}")
        segs.append((seg["p_vaddr"], raw[seg["p_offset"]:seg["p_offset"] + seg["p_filesz"]]))
    lo = min(a for a, _ in segs)
    hi = max(a + len(d) for a, d in segs)
    buf = bytearray(hi - lo)
    for a, d in segs:
        buf[a - lo:a - lo + len(d)] = d
    return lo, bytes(buf)


def symbols(path: Path):
    elf = ELFFile(open(path, "rb"))
    st = elf.get_section_by_name(".symtab")
    syms = sorted((s["st_value"], s.name) for s in st.iter_symbols()
                  if s.name and s["st_info"]["type"] in ("STT_FUNC", "STT_OBJECT"))
    return syms


def data_sections(built: Path):
    """[(start, end, owner)] of the functions' own data (the .fdataN sections of build/data_place.ld)."""
    owner = {}
    place = ROOT / "build" / "data_place.ld"
    if place.exists():
        for line in place.read_text().splitlines():
            m = re.match(r"\s*(\.fdata\d+) .*\{ \S+?\((\S+)\) \}\s*/\* (.*?) \*/", line)
            if m:
                owner[m.group(1)] = f"{m.group(2)} of {m.group(3)}"
    return [(s["sh_addr"], s["sh_addr"] + s["sh_size"], owner[s.name])
            for s in ELFFile(open(built, "rb")).iter_sections() if s.name in owner]


def shifted(built: Path):
    """Name the function whose size changed: the first one at its wrong address follows it."""
    copies: dict[str, set] = {}
    for addr, name in symbols(ORIG):
        copies.setdefault(name, set()).add(addr)
    # a static with several copies (atanhi) has no single right address
    want = {name: next(iter(addrs)) for name, addrs in copies.items() if len(addrs) == 1}
    prev = None
    for addr, name in symbols(built):
        if name not in want:
            continue
        if addr != want[name]:
            if prev:
                grow = (addr - want[name])
                print(f"  {name} sits at {addr:#x} instead of {want[name]:#x}: the function before it, {prev}, "
                      f"is {abs(grow)} bytes {'longer' if grow > 0 else 'shorter'} in the build (alignment included)")
            else:
                print(f"  {name}, the first symbol, sits at {addr:#x} instead of {want[name]:#x}")
            return
        prev = name


def main():
    built = Path(sys.argv[1] if len(sys.argv) > 1 else ROOT / "build" / "SLUS_205.65.elf")
    olo, obuf, oentry, _ = image(ORIG)
    blo, bbuf, bentry, bchunks = image(built)

    ok = True
    if oentry != bentry:
        print(f"entry point differs: {bentry:#x} != {oentry:#x}")
        ok = False
    # Trailing zero bytes are equivalent to gap fill.
    if blo != olo:
        print(f"image start differs: {blo:#x} != {olo:#x}")
        ok = False
    n = max(len(obuf), len(bbuf))
    a = obuf.ljust(n, b"\0")
    b = bbuf.ljust(n, b"\0")

    # The retail .reginfo lives outside its PT_LOAD (filesz stops before it), so
    # the loader image can only be compared outside that 0x18-byte window.
    llo, lorig = load_image(ORIG)
    blo2, lbuilt = load_image(built)
    m = max(len(lorig), len(lbuilt))
    lorig, lbuilt = bytearray(lorig.ljust(m, b"\0")), bytearray(lbuilt.ljust(m, b"\0"))
    for buf in (lorig, lbuilt):
        buf[0x31F420 - llo:0x31F438 - llo] = bytes(0x18)
    if llo != blo2 or lorig != lbuilt:
        print("loader image (PT_LOAD segments) differs")
        ok = False
        if llo == blo2:
            # The functions' own data is linked on top of the disassembled data, so a wrong constant can show up
            # here only, with 0 differing bytes in the section image below.
            own = data_sections(built)
            words = [i for i in range(0, m, 4) if lorig[i:i + 4] != lbuilt[i:i + 4]]
            for i in words[:12]:
                addr = llo + i
                who = ", ".join(n for lo, hi, n in own if lo <= addr < hi)
                print(f"  {addr:#010x}: retail {int.from_bytes(lorig[i:i + 4], 'little'):08x}, built "
                      f"{int.from_bytes(lbuilt[i:i + 4], 'little'):08x}" + (f"  (wrong data: {who})" if who else ""))
            if len(words) > 12:
                print(f"  ... {len(words)} differing words")

    if ok and a == b:
        sha = hashlib.sha1(obuf).hexdigest()
        assert sha == EXPECTED_IMAGE_SHA1, "retail ELF is not the expected one"
        print(f"OK: {built} matches SLUS_205.65 ({len(obuf):#x} bytes, sha1 {sha})")
        return 0

    # Report differing regions by symbol.
    syms = symbols(ORIG)
    keys = [s[0] for s in syms]
    diffs = []
    i = 0
    while i < n and len(diffs) < 40:
        if a[i] != b[i]:
            j = i
            while j < n and a[j] != b[j]:
                j += 1
            diffs.append((olo + i, olo + j))
            i = j
        else:
            i += 1
    total = sum(1 for x, y in zip(a, b) if x != y)
    print(f"MISMATCH: {total} differing bytes")
    shifted(built)
    for start, end in diffs:
        k = bisect.bisect_right(keys, start) - 1
        sym = f"{syms[k][1]}+{start - syms[k][0]:#x}" if k >= 0 else "?"
        print(f"  {start:#010x}-{end:#010x} ({end - start} bytes) in {sym}")
    return 1


if __name__ == "__main__":
    sys.exit(main())
