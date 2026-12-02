#!/usr/bin/env python3
"""Print a function's disassembly compactly, with string literals inlined.

    tools/show.py [--addr] lumpLoad__FPc [more names or demangled substrings...]

Branch targets are printed as labels, so instruction addresses are left out
unless --addr is given.
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from gcc2_demangle import demangle  # noqa: E402

_strings = None


def strings():
    """label -> string, from the disassembled data files."""
    global _strings
    if _strings is None:
        _strings = {}
        for f in (ROOT / "asm" / "data").rglob("*.s"):
            label = None
            for line in f.read_text(errors="replace").splitlines():
                m = re.match(r"dlabel (\S+)", line)
                if m:
                    label = m.group(1)
                    continue
                m = re.search(r'\.asciz "(.*)"$', line)
                if m and label and label not in _strings:
                    _strings[label] = m.group(1)
    return _strings


def find(name: str):
    for f in sorted((ROOT / "asm").rglob("*.s")):
        text = f.read_text(errors="replace")
        m = re.search(rf"^glabel ({re.escape(name)}\S*)\n(.*?)^endlabel \1$", text, re.M | re.S)
        if m:
            return f, m.group(1), m.group(2)
    return None


def main():
    args = sys.argv[1:]
    addr = "--addr" in args
    for name in (a for a in args if a != "--addr"):
        hit = find(name)
        if not hit:
            print(f"{name}: not found")
            continue
        f, sym, body = hit
        print(f"// {demangle(sym).pretty}    [{sym}]  {f.relative_to(ROOT)}")
        s = strings()
        for line in body.splitlines():
            line = re.sub(r"/\* [0-9A-F]+ ([0-9A-F]+) [0-9A-F]+ \*/\s*", r"\1 ", line)
            line = re.sub(r"^\s+", "", line)
            # opcodes the disassembler only knows as data: keep the decoded instruction
            line = re.sub(r"\.word\s+0x[0-9A-Fa-f]+\s+# (.*?) # [0-9A-F]+ <InstrIdType: [^>]*>", r"\1", line)
            if not addr:
                line = re.sub(r"^[0-9A-F]{8} ", "", line)
            line = re.sub(r"(?<=\S) {2,}(?=\S)", " ", line)
            if not line or line.startswith(".align"):
                continue
            notes = [f'"{s[l]}"' for l in re.findall(r"\b(D_[0-9A-F]{8})\b", line) if l in s]
            for target in re.findall(r"jal\s+(\S+)", line):
                d = demangle(target)
                if d.kind != "c":
                    notes.append(d.pretty)
            print(line + (("    # " + " ".join(notes)) if notes else ""))
        print()


if __name__ == "__main__":
    main()
