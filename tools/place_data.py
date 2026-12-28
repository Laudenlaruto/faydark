#!/usr/bin/env python3
"""Place each decompiled function's own data where the retail build had it.

    tools/place_data.py <mangled>=<object> [...] > build/data_place.ld

tools/eecc.py gives every function its own object, so its jump tables
(.rodata), assembler literals (.lit4/.lit8) and small strings (.sdata) are in
sections of their own. For every such section this finds the retail address it
must sit at: each code reference to it is decoded twice, in the object (gives
the offset inside the section) and at the same spot in the retail function
(gives the absolute address), and base = retail address - offset.

The sections are linked at those addresses on top of the disassembled data,
which holds the same bytes when the function matches (the link uses
--no-check-sections). If the references disagree, the function doesn't match;
the section is placed by majority and the matching check reports the rest.
"""

from __future__ import annotations

import sys
from collections import Counter, defaultdict
from pathlib import Path

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

ROOT = Path(__file__).resolve().parent.parent
ORIG = ROOT / "iso" / "SLUS_205.65"
GP = 0x004879F0
R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16, R_MIPS_LITERAL = 5, 6, 7, 8
SKIP = (".text", ".reginfo", ".mdebug", ".pdr", ".comment", ".eh_frame", ".gnu", ".note", ".MIPS", ".rel", ".rela")


def sext16(v):
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


class Retail:
    def __init__(self, path: Path = ORIG):
        e = ELFFile(open(path, "rb"))
        self.secs = [(s["sh_addr"], s["sh_size"], s.data()) for s in e.iter_sections()
                     if s["sh_flags"] & 2 and s["sh_type"] == "SHT_PROGBITS"]
        self.syms = {}
        for s in e.get_section_by_name(".symtab").iter_symbols():
            if s.name and s["st_info"]["type"] == "STT_FUNC":
                self.syms.setdefault(s.name, s["st_value"])
                # duplicate statics are spelled name_<ADDR> (config/symbol_addrs.txt, tools/eecc.py)
                self.syms.setdefault(f"{s.name}_{s['st_value']:08X}", s["st_value"])
        # file-static functions retail has no symbol for: name and address from config/static_funcs.txt
        for line in (ROOT / "config" / "static_funcs.txt").read_text().splitlines():
            if line.strip() and not line.startswith(("#", "unk_")):
                name, addr = line.split()[:2]
                self.syms.setdefault(name, int(addr, 16))

    def word(self, addr: int) -> int:
        for a, n, d in self.secs:
            if a <= addr < a + n:
                return int.from_bytes(d[addr - a:addr - a + 4], "little")
        raise ValueError(hex(addr))


def placements(obj_path: Path, func: str, retail: Retail):
    """{data section name: retail base address} for one function object."""
    if func not in retail.syms:
        return {}
    fbase = retail.syms[func]
    e = ELFFile(open(obj_path, "rb"))
    sections = list(e.iter_sections())
    symtab = e.get_section_by_name(".symtab")
    # undefined, absolute and common symbols are in no section (0xff03, MIPS' small common, is a plain number to elftools)
    in_section = lambda sym: isinstance(sym["st_shndx"], int) and sym["st_shndx"] < len(sections)  # noqa: E731
    text = next((s for s in sections if s.name.startswith(".text") and s["sh_size"]), None)
    if text is None:
        return {}
    tdata = text.data()
    word = lambda off: int.from_bytes(tdata[off:off + 4], "little")  # noqa: E731
    # A gp-relative reference to a local section (a float literal in .lit4: R_MIPS_LITERAL) holds its offset relative
    # to the object's own gp value (.reginfo's ri_gp_value; the assembler uses 0x4000): offset = immediate + gp0.
    reginfo = e.get_section_by_name(".reginfo")
    gp0 = int.from_bytes(reginfo.data()[20:24], "little", signed=True) if reginfo is not None and reginfo["sh_size"] >= 24 else 0
    votes = defaultdict(Counter)
    for rs in sections:
        if not isinstance(rs, RelocationSection) or sections[rs["sh_info"]] is not text:
            continue
        # A LO16 goes with the nearest HI16 of the same symbol before it in the code. The assembler can write
        # the records out of order (a lui moved up by scheduling comes after the LO16s: xmlXPathAddValues).
        his = defaultdict(list)
        relocs = list(rs.iter_relocations())
        for r in relocs:
            if r["r_info_type"] == R_MIPS_HI16:
                his[r["r_info_sym"]].append(r["r_offset"])
        for r in relocs:
            sym = symtab.get_symbol(r["r_info_sym"])
            if not in_section(sym):
                continue
            target_sec = sections[sym["st_shndx"]]
            name = target_sec.name
            if name.startswith(SKIP) or not (target_sec["sh_flags"] & 2):
                continue
            t, off = r["r_info_type"], r["r_offset"]
            if t == R_MIPS_LO16 and his.get(r["r_info_sym"]):
                before = [h for h in his[r["r_info_sym"]] if h < off]
                hoff = max(before) if before else min(his[r["r_info_sym"]])
                inner = sym["st_value"] + ((word(hoff) & 0xFFFF) << 16) + sext16(word(off))
                real = ((retail.word(fbase + hoff) & 0xFFFF) << 16) + sext16(retail.word(fbase + off))
                votes[name][real - inner] += 1
            elif t in (R_MIPS_GPREL16, R_MIPS_LITERAL):
                inner = sym["st_value"] + sext16(word(off)) + gp0
                real = GP + sext16(retail.word(fbase + off))
                votes[name][real - inner] += 1
    placed = {name: v.most_common(1)[0][0] for name, v in votes.items()}
    # Data only other data refers to (the strings of a local `char *names[] = {...}` table) is placed through the
    # pointers in a placed section: retail's word at the same spot is the target's real address.
    R_MIPS_32 = 2
    while True:
        more = defaultdict(Counter)
        for rs in sections:
            if not isinstance(rs, RelocationSection):
                continue
            src = sections[rs["sh_info"]]
            if src.name not in placed:
                continue
            data = src.data()
            for r in rs.iter_relocations():
                if r["r_info_type"] != R_MIPS_32:
                    continue
                sym = symtab.get_symbol(r["r_info_sym"])
                if not in_section(sym):
                    continue
                target = sections[sym["st_shndx"]]
                if target.name in placed or target.name.startswith(SKIP) or not (target["sh_flags"] & 2):
                    continue
                off = r["r_offset"]
                inner = sym["st_value"] + int.from_bytes(data[off:off + 4], "little")
                real = retail.word(placed[src.name] + off)
                more[target.name][real - inner] += 1
        if not more:
            return placed
        placed.update({name: v.most_common(1)[0][0] for name, v in more.items()})


def main():
    retail = Retail()
    out = ["/* Generated by tools/place_data.py: data sections of decompiled functions */", "SECTIONS {"]
    n = 0
    args = sys.argv[1:]
    if len(args) == 1 and args[0].startswith("@"):  # a response file (configure.py: too many pairs for one argument)
        args = Path(args[0][1:]).read_text().split()
    for arg in args:
        func, obj = arg.split("=", 1)
        for sec, base in sorted(placements(Path(obj), func, retail).items()):
            out.append(f"  .fdata{n} 0x{base:08X} : {{ {obj}({sec}) }}  /* {func} */")
            n += 1
    out.append("}")
    print("\n".join(out))


if __name__ == "__main__":
    main()
