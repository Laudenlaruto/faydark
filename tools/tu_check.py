#!/usr/bin/env python3
"""The original translation units of the retail binary, and what they say about
the build: file boundaries, language, exceptions, division checks.

    tools/tu_check.py              # summary; details in build/tu_check.json

GCC 2.x starts every object's code with a local `gcc2_compiled.` label and a
`__gnu_compiled_c` / `__gnu_compiled_cplusplus` one, so the symbol table still
lists the original source files (one per marker, up to the next marker). For each
of them this records:

  - language          C or C++ (the marker)
  - exceptions        whether .eh_frame FDEs cover its functions (with exceptions on,
                      ee-gcc 2.96 gives every function that makes a call an FDE)
  - division check    whether its div/divu are followed by `break 7` (only when it
                      has divisions)

Inline functions (defined in class bodies or headers) have no file of their own:
GCC 2.96 emits them in linkonce sections that the linker gathers at the end of the
code, inside the range of whatever file comes last. A C++ function found in a C
file's range is one of those; they are counted apart, not as evidence.

and checks them against

  - the unit split    (build/symbol_map.json, the same pieces as the splat config):
                      units that span several original files, files cut across units
  - the build flags   for every decompiled source file, the flags tools/eecc.py
                      gives it (global + config/cflags.txt) against the evidence of
                      the original files its functions come from.
"""

from __future__ import annotations

import bisect
import collections
import json
import re
import struct
import subprocess
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from eecc import DEFAULT_CFLAGS, file_flags  # noqa: E402
from gcc2_demangle import demangle  # noqa: E402

ORIG = ROOT / "iso" / "SLUS_205.65"
OBJDUMP = ROOT / "tools" / "binutils" / "bin" / "mips64r5900el-ps2-elf-objdump"
CODE = [(0x100000, 0x31B510), (0x01000000, 0x0118E53C)]


def markers(elf):
    """[(addr, language)] of every original object, sorted."""
    syms = collections.defaultdict(set)
    for s in elf.get_section_by_name(".symtab").iter_symbols():
        if s.name in ("gcc2_compiled.", "__gnu_compiled_c", "__gnu_compiled_cplusplus"):
            syms[s["st_value"]].add(s.name)
    out = []
    for addr, names in sorted(syms.items()):
        if not any(lo <= addr < hi for lo, hi in CODE):
            continue
        lang = "C++" if "__gnu_compiled_cplusplus" in names else "C" if "__gnu_compiled_c" in names else "?"
        out.append((addr, lang))
    return out


def fde_ranges(elf):
    """[(pc_begin, pc_end)] of every FDE: the .eh_frame section, and the
    frame tables that the .srs module keeps right after each object's code."""
    out = []

    def parse(data, base):
        i = 0
        while i + 8 <= len(data):
            length, cie_id = struct.unpack_from("<II", data, i)
            if length == 0 or length > 0x10000 or i + 4 + length > len(data):
                break
            if cie_id != 0:  # an FDE: CIE pointer, then pc_begin, pc_range (absolute, 32-bit)
                pc, rng = struct.unpack_from("<II", data, i + 8)
                out.append((pc, pc + rng))
            i += 4 + length

    for sec in elf.iter_sections():
        if sec.name == ".eh_frame":
            parse(sec.data(), sec["sh_addr"])
        elif sec["sh_flags"] & 4 and sec["sh_size"]:  # code sections: embedded frame tables
            data = sec.data()
            for m in re.finditer(rb"\x00\x00\x00\x00\x01eh\x00", data):
                start = m.start() - 4
                if start >= 0:
                    parse(data[start:], sec["sh_addr"] + start)
    return sorted(set(out))


def disasm_counts():
    """{addr: 'div' | 'trap' | 'call'} for divisions, `break 7`, and calls (jal/jalr)."""
    out = {}
    for lo, hi in CODE:
        r = subprocess.run([str(OBJDUMP), "-d", "-m", "mips:5900", f"--start-address={lo:#x}",
                            f"--stop-address={hi:#x}", str(ORIG)], capture_output=True, text=True)
        for line in r.stdout.splitlines():
            m = re.match(r"\s*([0-9a-f]+):\s+[0-9a-f]{8}\s+(\S+)\s*(.*)", line)
            if not m:
                continue
            op, args = m.group(2), m.group(3).strip()
            a = int(m.group(1), 16)
            if op in ("div", "divu", "div1", "divu1"):
                out[a] = "div"
            elif op == "break" and args == "0x0,0x7":
                out[a] = "trap"
            elif op in ("jal", "jalr"):
                out[a] = "call"
    return out


def flag_state(flags: list[str], positive: str, negative: str, default: bool) -> bool:
    state = default
    for f in flags:
        if f == positive:
            state = True
        elif f == negative:
            state = False
    return state


def main():
    elf = ELFFile(open(ORIG, "rb"))
    tus = markers(elf)
    starts = [a for a, _ in tus]
    ends = starts[1:] + [None]
    for i, (a, _) in enumerate(tus):  # the last one of each code range ends with the range
        hi = next(h for lo, h in CODE if lo <= a < h)
        if ends[i] is None or ends[i] > hi:
            ends[i] = hi

    def tu_of(addr):
        i = bisect.bisect_right(starts, addr) - 1
        return i if i >= 0 and addr < ends[i] else None

    def is_cxx(name):
        try:
            return demangle(name).pretty.split("(")[0] != name
        except Exception:
            return False

    inline_funcs = set()

    smap = json.load(open(ROOT / "build" / "symbol_map.json"))
    funcs = [(fn["addr"], fn["size"], fn["name"], f["file"]) for f in smap["files"] for fn in f["functions"]]

    info = [{"start": a, "end": ends[i], "lang": lang, "units": collections.Counter(),
             "functions": 0, "callers": 0, "covered": 0, "divs": 0, "traps": 0}
            for i, (a, lang) in enumerate(tus)]
    fdes = fde_ranges(elf)
    fde_starts = [s for s, _ in fdes]
    ops = disasm_counts()
    op_addrs = sorted(ops)

    for addr, size, name, unit in funcs:
        t = tu_of(addr)
        if t is None:
            continue
        if info[t]["lang"] == "C" and is_cxx(name):
            inline_funcs.add(name)   # linkonce inline function, not part of this file
            continue
        d = info[t]
        d["units"][unit] += 1
        d["functions"] += 1
        lo = bisect.bisect_left(op_addrs, addr)
        hi = bisect.bisect_left(op_addrs, addr + size)
        kinds = collections.Counter(ops[op_addrs[k]] for k in range(lo, hi))
        d["divs"] += kinds["div"]
        d["traps"] += kinds["trap"]
        if kinds["call"]:
            d["callers"] += 1
            j = bisect.bisect_right(fde_starts, addr) - 1
            if j >= 0 and fdes[j][0] <= addr < fdes[j][1]:
                d["covered"] += 1

    for d in info:
        d["exceptions"] = (None if not d["callers"] else
                           True if d["covered"] >= max(1, d["callers"] // 2) else
                           False if d["covered"] == 0 else "mixed")
        d["div_check"] = None if not d["divs"] else (d["traps"] > 0)

    # 1. the unit split against the original files
    unit_tus = collections.defaultdict(set)
    for i, d in enumerate(info):
        for u in d["units"]:
            unit_tus[u].add(i)
    merged = {u: sorted(t) for u, t in unit_tus.items() if len(t) > 1}
    cut = [i for i, d in enumerate(info) if len(d["units"]) > 1]

    # 2. decompiled source files against the evidence of their original files
    by_name = {name: (addr, unit) for addr, size, name, unit in funcs}
    src_tus = collections.defaultdict(set)
    for line in (ROOT / "config" / "decompiled.txt").read_text().splitlines():
        parts = line.split()
        if len(parts) >= 2 and not parts[0].startswith("#") and parts[0] in by_name and parts[0] not in inline_funcs:
            t = tu_of(by_name[parts[0]][0])
            if t is not None:
                src_tus[parts[1]].add(t)
    conflicts = []
    for src, ts in sorted(src_tus.items()):
        flags = DEFAULT_CFLAGS.split() + file_flags(ROOT / src)
        exc = flag_state(flags, "-fexceptions", "-fno-exceptions", src.endswith((".cpp", ".cc")))
        chk = flag_state(flags, "-mcheck-zero-division", "-mno-check-zero-division", True)
        for t in sorted(ts):
            d = info[t]
            why = []
            if d["exceptions"] in (True, False) and d["exceptions"] != exc:
                why.append(f"exceptions: original {'on' if d['exceptions'] else 'off'}, ours {'on' if exc else 'off'}")
            if d["div_check"] is not None and d["div_check"] != chk:
                why.append(f"division check: original {'on' if d['div_check'] else 'off'}, ours {'on' if chk else 'off'}")
            lang_ours = "C++" if src.endswith((".cpp", ".cc")) else "C"
            if d["lang"] in ("C", "C++") and d["lang"] != lang_ours:
                why.append(f"language: original {d['lang']}, ours {lang_ours}")
            if why:
                conflicts.append({"src": src, "tu": hex(d["start"]), "units": sorted(d["units"]), "why": why})

    out = {"original_files": [{**d, "start": hex(d["start"]), "end": hex(d["end"]), "units": dict(d["units"])}
                              for d in info],
           "units_spanning_several_files": merged, "files_cut_across_units": [hex(info[i]["start"]) for i in cut],
           "flag_conflicts": conflicts, "inline_functions": sorted(inline_funcs)}
    (ROOT / "build" / "tu_check.json").write_text(json.dumps(out, indent=1))

    langs = collections.Counter(d["lang"] for d in info)
    exc = collections.Counter(str(d["exceptions"]) for d in info)
    chk = collections.Counter(str(d["div_check"]) for d in info)
    print(f"{len(info)} original files ({dict(langs)}); FDEs: {len(fdes)}")
    print(f"  exceptions on/off/mixed/unknown: {exc['True']}/{exc['False']}/{exc['mixed']}/{exc['None']}")
    print(f"  division check on/off/no divisions: {chk['True']}/{chk['False']}/{chk['None']}")
    print(f"unit split: {len(merged)} units span several original files, {len(cut)} files are cut across units")
    print(f"inline (linkonce) functions, placed after the files: {len(inline_funcs)}")
    game = [u for u in merged if u.startswith("main/")]
    for u in sorted(game, key=lambda u: -len(merged[u]))[:12]:
        print(f"  {u}: {len(merged[u])} files ({', '.join(info[i]['lang'] for i in merged[u])})")
    print(f"decompiled source files checked: {len(src_tus)}; flag/language conflicts: {len(conflicts)}")
    for c in conflicts[:20]:
        print(f"  {c['src']} (original file at {c['tu']}, units {', '.join(c['units'])}): {'; '.join(c['why'])}")
    print("details: build/tu_check.json")


if __name__ == "__main__":
    main()
