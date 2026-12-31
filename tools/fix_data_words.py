#!/usr/bin/env python3
"""Correct the words of the disassembled data that splat reads the wrong way.

    tools/fix_data_words.py [retail elf]        # configure.py runs it right after the split

splat guesses what a word of data is. Some addresses come out as numbers, texts or raw bytes (they would keep pointing at the old place if
anything moved), and some numbers and texts come out as addresses (they would change). config/data_words.txt lists both. The bytes stay the
same: the build is as identical with this step as without it.
"""

from __future__ import annotations

import bisect
import re
import struct
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parent.parent
LIST = ROOT / "config" / "data_words.txt"
MEMORY = [(0x100000, 0x8EC91C), (0x1000000, 0x13590AC), (0x1E00000, 0x1F18200)]
# a directive, or an instruction in a file splat took for code
LINE = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8})(?: [0-9A-F]+)? \*/\s+\.?(\w+)")
LABEL = re.compile(r"^\s*[dgj]label (\S+)")
MORE = re.compile(r"^\s*\.(ascii|asciz|byte|short|word)\b")  # without an address: the rest of the line above
INCBIN = re.compile(r'^\s*\.incbin "([^"]+)"')
SECTION = re.compile(r"^\s*\.section (\.\w+)")
SIZE = {"word": 4, "float": 4, "short": 2, "byte": 1}


class Memory:
    """The bytes the retail executable has at an address."""

    def __init__(self, elf: Path):
        e = ELFFile(open(elf, "rb"))
        self.parts = [(s["p_vaddr"], s.data()) for s in e.iter_segments() if s["p_type"] == "PT_LOAD"]
        self.sections = {s.name: (s["sh_addr"], s["sh_size"]) for s in e.iter_sections() if s["sh_addr"]}

    def read(self, at: int, size: int) -> bytes:
        for lo, data in self.parts:
            if lo <= at and at + size <= lo + len(data):
                return data[at - lo:at - lo + size]
        raise ValueError(f"{at:#x} is not in the executable")

    def word(self, at: int) -> int:
        return struct.unpack("<I", self.read(at, 4))[0]


def is_address(value: int) -> bool:
    return any(lo <= value < hi for lo, hi in MEMORY)


def read_list(path: Path) -> list[tuple[int, int, str]]:
    rows = []
    for line in path.read_text().splitlines():
        if line.strip() and not line.startswith("#"):
            span, kind = line.split()[:2]
            first, last = (int(x, 16) for x in span.split("-"))
            if kind not in ("pointer", "number") or first % 4 or last % 4 or last < first:
                raise SystemExit(f"{path.name}: {line}")
            rows.append((first, last, kind))
    return rows


class Names:
    """Turns an address into something the assembler and the linker know: a name, a name + offset, or a .L label of a function."""

    def __init__(self, files: dict[Path, list[str]], symbols: Path, memory: Memory):
        self.functions = {}
        for m in re.finditer(r"(?m)^(\S+) = 0x(\w+); // type:func size:0x(\w+)", symbols.read_text(errors="replace")):
            self.functions.setdefault(int(m[2], 16), (m[1], int(m[3], 16)))
        self.starts = sorted(self.functions)
        address = {m[1]: int(m[2], 16) for m in re.finditer(r"(?m)^(\S+) = 0x(\w+);", symbols.read_text(errors="replace"))}
        self.labels = {}
        for lines in files.values():
            waiting, section = [], None
            for line in lines:
                if m := SECTION.match(line):
                    section = m[1]
                elif INCBIN.match(line):
                    for name in waiting:
                        if at := memory.sections.get(section, (0,))[0] if section != ".text" else address.get(name):
                            self.labels.setdefault(at, name)
                    waiting = []
                elif m := LABEL.match(line):
                    waiting.append(m[1])
                elif m := LINE.match(line):
                    for name in waiting:
                        self.labels.setdefault(int(m[1], 16), name)
                    waiting = []
        self.at = sorted(self.labels)

    def of(self, value: int) -> str:
        if value in self.functions:
            return self.functions[value][0]
        i = bisect.bisect_right(self.starts, value) - 1
        if i >= 0 and value < self.starts[i] + self.functions[self.starts[i]][1]:
            return f".L{value:08X}"  # configure.py gives every one of these its address (write_jtbl_labels)
        i = bisect.bisect_right(self.at, value) - 1
        if i < 0 or value - self.at[i] > 0x70000:
            raise SystemExit(f"no name for {value:#x}")
        off = value - self.at[i]
        return self.labels[self.at[i]] + (f" + {off:#x}" if off else "")


def raw(data: bytes) -> list[str]:
    return [f"    .byte {', '.join(f'0x{b:02X}' for b in data)}"] if data else []


def fix_file(lines: list[str], wanted: dict[int, str], memory: Memory, read_file=lambda name: Path(name).read_bytes()) -> tuple[list[str], set[int]]:
    """`wanted`: address -> the word as it should be written. Returns the new lines and the addresses that were found."""
    done, out, section, i = set(), [], None, 0
    where = [(k, int(m[1], 16), m[2]) for k, line in enumerate(lines) if (m := LINE.match(line))]
    follow = {k: where[j + 1][1] if j + 1 < len(where) else None for j, (k, _, _) in enumerate(where)}
    info = {k: (a, d) for k, a, d in where}
    dropping = False  # the line above was rewritten as a whole, so its rest goes too
    skip_to = 0  # address up to which the bytes are written already
    for i, line in enumerate(lines):
        if m := SECTION.match(line):
            section = m[1]
        if INCBIN.match(line) and section != ".text" and section in memory.sections and any(memory.sections[section][0] <= a < sum(memory.sections[section]) for a in wanted):
            start = memory.sections[section][0]
            data = read_file(INCBIN.match(line)[1])  # the padding behind the section included
            for k in range(0, len(data) // 4 * 4, 4):
                out.append(f"    .word {wanted.get(start + k) or '0x%08X' % struct.unpack_from('<I', data, k)}")
                done.update({start + k} & wanted.keys())
            out += raw(data[len(data) // 4 * 4:])
            continue
        if i not in info:
            if dropping and MORE.match(line):
                continue
            dropping = False
            if LABEL.match(line) and skip_to and i + 1 in info and info[i + 1][0] < skip_to:
                raise SystemExit(f"a label inside a corrected word: {line.strip()}")
            out.append(line)
            continue
        at, directive = info[i]
        dropping = False
        end = at + SIZE.get(directive, 4) if directive not in ("ascii", "asciz", "space") else follow[i]
        if directive == "space" or end is None or not any(a in wanted for a in range(at & ~3, end, 4)):
            if at >= skip_to:
                out.append(line)
            elif end is not None and end > skip_to:
                out += raw(memory.read(skip_to, end - skip_to))
                dropping = True
            else:
                dropping = True
            continue
        dropping = True
        pos = max(at, skip_to)
        for a in range(at & ~3, end, 4):
            if a not in wanted or a < pos and a + 4 <= pos:
                continue
            if a < pos:
                raise SystemExit(f"{a:#x}: a corrected word starts inside another line")
            out += raw(memory.read(pos, a - pos))
            out.append(f"    /* {a:08X} */ .word {wanted[a]}")
            done.add(a)
            pos = a + 4
        if pos < end:
            out += raw(memory.read(pos, end - pos))
        skip_to = max(skip_to, pos)
    return out, done


def main() -> None:
    memory = Memory(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "iso" / "SLUS_205.65")
    # the files of this split only: those of older ones may still lie in asm/
    linked = set(re.findall(r"build/(asm/[^\s()]+)\.o\(", (ROOT / "linker_scripts" / "SLUS_205.65.ld").read_text()))
    paths = [ROOT / f"{x}.s" for x in sorted(linked)]
    files = {p: p.read_text(errors="surrogateescape").split("\n") for p in paths if p.exists()}
    names = Names(files, ROOT / "config" / "symbol_addrs.txt", memory)
    wanted = {}
    for first, last, kind in read_list(LIST):
        for a in range(first, last + 4, 4):
            value = memory.word(a)
            if is_address(value):
                wanted[a] = names.of(value) if kind == "pointer" else f"0x{value:08X}"
    found = set()
    for path, lines in files.items():
        new, done = fix_file(lines, wanted, memory)
        if path.parent.parent.name != "data":  # code that takes $gp's value: a variable happens to stand at the same address
            new = [re.sub(r"%(hi|lo)\(D_004879F0\)", r"%\1(_gp)", line) for line in new]
        found |= done
        if new != lines:
            path.write_text("\n".join(new), errors="surrogateescape")
    print(f"data words corrected: {len(found)}")
    if missing := sorted(wanted.keys() - found):
        raise SystemExit(f"{len(missing)} words of config/data_words.txt are not in asm/: {', '.join(f'{a:08X}' for a in missing[:8])}")


if __name__ == "__main__":
    main()
