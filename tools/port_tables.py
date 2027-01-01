#!/usr/bin/env python3
"""Describe the game's data for the port: which variables the C code uses without defining them, where the PS2 executable has them, and what they are made of.

    tools/port_tables.py KELETHIN [--jobs N]            # needs g++, pyelftools, iso/SLUS_205.65, asm/ and build/SLUS_205.65.elf (a finished PS2 build)

Writes port/data/tables.inc in KELETHIN, the folder of the port's repository, and build/pcdata/report.txt. tables.inc holds names, addresses and layouts, never contents: the port reads those from the
player's own executable (data.cpp).

How: every source file is compiled for a 64-bit machine with debug information. That gives the type of every variable, with each member's place. The PS2's
place of each member follows from the same list with the PS2's sizes (4-byte pointers and bools, the table of virtual functions behind the members of the
first class that has one). The same rules with 64-bit sizes must give what the compiler wrote; a class where they do not is reported.
"""
from __future__ import annotations

import bisect
import fcntl
import json
import os
import re
import shlex
import shutil
import struct
import subprocess
import sys
from collections import Counter, defaultdict
from fnmatch import fnmatch
from multiprocessing import Pool
from pathlib import Path

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parent.parent
WORK = ROOT / "build" / "pcdata"
TABLES = Path(sys.argv[1] if len(sys.argv) > 1 else "") / "port" / "data" / "tables.inc"
RETAIL, BUILT = ROOT / "iso" / "SLUS_205.65", ROOT / "build" / "SLUS_205.65.elf"
# marks of the linker and of code, no variables
# the programs of the vector units: data.cpp takes them whole
PROGRAMS = {"loadVU0Program", "loadVU1Program", "vu1floorstart", "vu1floorend", "vu1mapend", "vu1swooshend"}
# needed by constructors that run before the tables are filled: data.cpp has them with their values
EARLY = {"lifeTimes"}
# names of places inside another variable (ramSlot, the pictures of the notice): data.cpp puts them there
INSIDE = {"ntsc_legallineTex", "ntsc_legallinebottomTex", "D_00839850", "D_00839AD8"}
MARKS = PROGRAMS | EARLY | INSIDE | {"_srsctorsstart", "_srsctorsend", "VIRInit", "VIBbInit", "VIRFan", "VIBbRender", "VIRMaterial", "VIRStrip", "VIRStrip2", "VIRStrip3", "VIRStrip4", "VIRStrip5", "VIRStrip6", "_gp", "_start", "_srsstart", "_srsend", "_end", "_fbss", "_edata", "_ftext", "_etext", "_fdata", "__dso_handle", "_stack", "_stack_size", "_heap_size"}
# the C and C++ library's own (every machine brings its own), and the data of the original's login, which the port does not have
LIBRARY = {"_impure_ptr", "_ctype_", "cerr", "auth_dat", "kdm_rpccall_end"}
# variables that need more room than their type says: src/main/mem.cpp makes the blocks for the game's objects twice as large
ROOM = {"dataBlock": 2}
FLAGS = [row.split(None, 1) for row in (ROOT / "config" / "cflags.txt").read_text().splitlines() if row.strip() and row[0] != "#"]
CXX = ["-m64", "-std=gnu++98", "-fpermissive", "-fno-builtin", "-D__builtin_stdarg_start=__builtin_va_start", "-include", "typeinfo", "-w", "-fno-exceptions", "-O0", "-g",
       "-fno-eliminate-unused-debug-types"]
C = ["-m64", "-w", "-O0", "-g", "-fno-builtin"]


# ---------------------------------------------------------------- compile

def flags(f: str, libs: bool) -> list[str]:
    out = []
    for pattern, *rest in FLAGS:
        if f == pattern or fnmatch(f, pattern):
            t = shlex.split(rest[0]) if rest else []
            for i, x in enumerate(t):
                if x == "-include":
                    out += t[i:i + 2]
                elif x.startswith(("-I", "-D")) and (libs or not x.startswith("-Isrc/lib/")):
                    out.append(x)
    return out


def prepare() -> list[str]:
    """A copy of the sources that a modern compiler reads: without the PS2's assembly and the old operators. Only types are taken from it."""
    shutil.rmtree(WORK, ignore_errors=True)
    (WORK / "obj").mkdir(parents=True)
    shutil.copytree(ROOT / "src", WORK / "src")
    (WORK / "include").symlink_to(ROOT / "include")
    asm = re.compile(r"\b(?:__asm__|__asm|asm)\s*(?:volatile|__volatile__)?\s*\(")
    for p in [*WORK.glob("src/main/**/*"), *WORK.glob("src/engine/**/*"), *WORK.glob("src/runtime/**/*")]:
        if p.suffix not in (".cpp", ".c", ".h", ".inc"):
            continue
        t = s = p.read_text(errors="surrogateescape")
        t = re.sub(r"(?<=[\w)\] ])[<>]\?(?==)", "+", t)
        t = re.sub(r"(?<=[\w)\] ])[<>]\?(?=[ \w(])", "+", t)
        t = re.sub(r"\bmalloc\(unsigned(?: int)?\b", "malloc(__SIZE_TYPE__", t)
        out, i = "", 0
        while m := asm.search(t, i):
            j, depth, quoted = m.end(), 1, False
            while depth and j < len(t):
                c = t[j]
                if quoted:
                    j += c == "\\"
                    quoted = c != '"'
                elif c == '"':
                    quoted = True
                else:
                    depth += (c == "(") - (c == ")")
                j += 1
            before = t[:m.start()].rstrip()[-1:]
            label = re.fullmatch(r'\w+\s*\(\s*"[\w.$ ]+"\s*\)', t[m.start():j]) and before not in "{};:/"
            out += t[i:m.start()] + (t[m.start():j] if label else "((void)0)")
            i = j
        t = out + t[i:]
        if t != s:
            p.write_text(t, errors="surrogateescape")
    return sorted(str(p.relative_to(WORK)) for d in ("main", "engine", "runtime") for p in (WORK / "src" / d).rglob("*") if p.suffix in (".cpp", ".c"))


def compile_one(f: str):
    obj = WORK / "obj" / (f.replace("/", "__") + ".o")
    cpp = f.endswith(".cpp")
    error = ""
    for libs, pc in ((False, True), (True, True), (True, False)):
        r = subprocess.run(["g++" if cpp else "gcc", *(CXX if cpp else C), *(["-DFAYDARK_PC"] if pc else []), *flags(f, libs), "-I" + os.path.dirname(f), "-c", f, "-o", str(obj)],
                           cwd=WORK, capture_output=True, text=True, errors="replace")
        if r.returncode == 0:
            return f, "", read(obj)
        error = error or next((x for x in r.stderr.splitlines() if "error" in x), "?")
    return f, error, None


# ---------------------------------------------------------------- types
# a type is ["n", size] a number, ["b"] a bool, ["i"] a number that can hold an address (ptrint), ["p", type] a pointer, ["f"] a function, ["v"] nothing, ["a", count, type] (count 0: not given),
# ["s", key] a class or union, ["?", why] something this cannot describe

def read(obj: Path):
    with open(obj, "rb") as h:
        e = ELFFile(h)
        undefined, defined = set(), set()
        for s in e.get_section_by_name(".symtab").iter_symbols():
            if s.name:
                (undefined if s["st_shndx"] == "SHN_UNDEF" else defined).add(s.name)
        classes, seen, found = {}, {}, {}

        def attr(d, n):
            a = d.attributes.get("DW_AT_" + n)
            return a.value if a else None

        def sub(d):
            return d.get_DIE_from_attribute("DW_AT_type") if "DW_AT_type" in d.attributes else None

        def full(d):
            """the definition of a class that is only declared here"""
            return d

        def ty(d):
            if d is None:
                return ["v"]
            t = d.tag[7:]
            if t == "typedef" and attr(d, "name") in (b"ptrint", b"uptrint"):
                return ["i"]
            if t in ("const_type", "volatile_type", "typedef", "restrict_type"):
                return ty(sub(d))
            if t == "base_type":
                return ["b"] if attr(d, "encoding") == 2 else ["n", attr(d, "byte_size")]
            if t == "enumeration_type":
                return ["n", 4]
            if t in ("pointer_type", "reference_type"):
                s = sub(d)
                while s is not None and s.tag in ("DW_TAG_const_type", "DW_TAG_volatile_type", "DW_TAG_typedef"):
                    s = sub(s)
                return ["p", ["f"] if s is not None and s.tag == "DW_TAG_subroutine_type" else ty(s)]
            if t == "subroutine_type":
                return ["f"]
            if t == "array_type":
                counts = []
                for x in d.iter_children():
                    if x.tag == "DW_TAG_subrange_type":
                        u, c = attr(x, "upper_bound"), attr(x, "count")
                        counts.append(u + 1 if isinstance(u, int) and u < 1 << 31 else c if isinstance(c, int) else 0)
                r = ty(sub(d))
                for c in reversed(counts):
                    r = ["a", c, r]
                return r
            if t in ("structure_type", "class_type", "union_type"):
                return ["s", cls(d)]
            return ["?", t]

        def cls(d):
            if d.offset in seen:
                return seen[d.offset]
            name, p = attr(d, "name"), d.get_parent()
            name = name.decode() if name else f"(unnamed {d.offset:x})"
            while p is not None and p.tag in ("DW_TAG_structure_type", "DW_TAG_class_type", "DW_TAG_namespace", "DW_TAG_union_type"):
                n = attr(p, "name")
                name, p = (n.decode() if n else "?") + "::" + name, p.get_parent()
            key = seen[d.offset] = f"{name}@{len(seen)}"
            c = classes[key] = {"name": name, "size": attr(d, "byte_size"), "union": d.tag.endswith("union_type"), "align": attr(d, "alignment"), "members": [],
                                "declared": bool(attr(d, "declaration"))}
            for m in d.iter_children():
                if m.tag == "DW_TAG_inheritance":
                    c["members"].append({"name": "(base)", "at": attr(m, "data_member_location") or 0, "type": ty(sub(m)), "base": True})
                elif m.tag == "DW_TAG_member" and not attr(m, "external") and not attr(m, "declaration"):
                    n = attr(m, "name")
                    n = n.decode() if n else ""
                    x = {"name": n, "at": attr(m, "data_member_location") or 0, "type": ty(sub(m)), "align": attr(m, "alignment")}
                    if n.startswith("_vptr"):
                        x["vptr"] = True
                    if attr(m, "bit_size"):
                        x["bits"] = [attr(m, "data_bit_offset") or 0, attr(m, "bit_size")]
                    c["members"].append(x)
            return key

        for cu in e.get_dwarf_info().iter_CUs():
            for d in cu.iter_DIEs():
                if d.tag in ("DW_TAG_variable", "DW_TAG_member") and "DW_AT_external" in d.attributes:
                    n = attr(d, "linkage_name") or attr(d, "name")
                    p = d.get_parent()
                    if n and not attr(d, "linkage_name") and p.tag in ("DW_TAG_class_type", "DW_TAG_structure_type") and attr(p, "name"):
                        c = attr(p, "name").decode()        # a static member that is only declared has no linkage name
                        n = f"_ZN{len(c)}{c}{len(n)}{n.decode()}E".encode()
                    if n and n.decode() in undefined:
                        found[n.decode()] = ty(sub(d))
                elif d.tag in ("DW_TAG_structure_type", "DW_TAG_class_type") and attr(d, "byte_size") and attr(d, "name"):
                    cls(d)                                  # another file may only announce it
        return {"undefined": sorted(undefined), "defined": sorted(defined), "variables": found, "classes": classes}


class Layout:
    """Sizes and places of the classes of one file, on the PS2 (4-byte pointers) and here."""

    def __init__(self, classes: dict):
        self.c, self.memo, self.why, self.pack = classes, {}, {}, {}

    def size(self, t, ps2: bool):
        k = t[0]
        if k == "n":
            return t[1], t[1]
        if k == "b":
            return (4, 4) if ps2 else (1, 1)
        if k in "pi":
            return (4, 4) if ps2 else (8, 8)
        if k == "a":
            s, a = self.size(t[2], ps2)
            return s * t[1], a
        if k == "s":
            s = self.place(t[1], ps2)
            return s["size"], s["align"]
        return 0, 1

    def place(self, key: str, ps2: bool):
        if (key, ps2) in self.memo:
            return self.memo[key, ps2]
        if key not in self.pack:
            self.pack[key] = 16
            for pack in (16, 4, 2, 1):
                self.pack[key] = pack
                self.memo.pop((key, False), None)
                self.why.pop(key, None)
                self.place(key, False)
                if key not in self.why:
                    break
            else:
                self.pack[key] = 16
                self.memo.pop((key, False), None)
        return self.rules(key, ps2)

    def rules(self, key: str, ps2: bool):
        if (key, ps2) in self.memo:
            return self.memo[key, ps2]
        c = self.c[key]
        self.memo[key, ps2] = r = {"size": 0, "align": 1, "at": []}
        at, align, bit = 0, 1, None                          # bit: the next free bit after a bit field
        members = c["members"]
        if ps2 and any(m.get("vptr") for m in members):      # behind the members of this class
            members = [m for m in members if not m.get("vptr")] + [m for m in members if m.get("vptr")]
        for m in members:
            s, a = self.size(m["type"], ps2)
            a = max(min(a, self.pack[key]), m.get("align") or 1)
            align = max(align, a)
            if c["union"]:
                r["at"].append(0)
                at = max(at, s)
            elif "bits" in m:
                n, bit = m["bits"][1], at * 8 if bit is None else bit
                if bit // (s * 8) != (bit + n - 1) // (s * 8):
                    bit = (bit + a * 8 - 1) // (a * 8) * a * 8
                r["at"].append(bit // (s * 8) * s)
                bit += n
                at = (bit + 7) // 8
            else:
                bit = None
                at = (at + a - 1) // a * a
                r["at"].append(at)
                at += s
        align = max(align, c["align"] or 1)
        r["size"], r["align"] = max((at + align - 1) // align * align, 1), align
        if not ps2 and not c["declared"]:
            want = [m["at"] for m in members]
            if any(x != y for x, y, m in zip(r["at"], want, members) if "bits" not in m) or r["size"] != c["size"]:
                self.why[key] = f"{c['name']}: by the rules size {r['size']:#x}, the compiler has {c['size']:#x}" if c["size"] else c["name"]
        if not ps2 and c["size"]:                            # here the compiler's word counts (it also uses the end of a base class for members)
            r["at"], r["size"] = [m["at"] if "bits" not in m else x for m, x in zip(members, r["at"])], c["size"]
        r["members"] = members
        return r


# ---------------------------------------------------------------- the executable

class Game:
    def __init__(self):
        self.e = ELFFile(open(RETAIL, "rb"))
        self.parts = [(s["p_vaddr"], s["p_filesz"], s["p_memsz"], s.data()) for s in self.e.iter_segments() if s["p_type"] == "PT_LOAD"]
        self.sym, self.functions, self.exact, names = {}, {}, {}, set()
        for e in (self.e, ELFFile(open(BUILT, "rb"))):
            for s in e.get_section_by_name(".symtab").iter_symbols():
                if s.name and s["st_shndx"] != "SHN_UNDEF" and s["st_info"]["type"] not in ("STT_FILE", "STT_SECTION"):
                    self.sym.setdefault(s.name, s["st_value"])
                    if e is self.e and s["st_info"]["type"] in ("STT_OBJECT", "STT_NOTYPE") and not s.name.startswith((".L", "$L", "gcc2_")):
                        names.add(s["st_value"])
                        self.exact[s["st_value"]] = max(s["st_size"], self.exact.get(s["st_value"], 0))
                    if s["st_info"]["type"] == "STT_FUNC":
                        self.functions.setdefault(s["st_value"], s.name)
        self.pointers, labels = set(), set()                 # words that are addresses, and labels: from the corrected disassembly
        for p in (ROOT / "asm" / "data").rglob("*.s"):
            pending = False
            for line in open(p, errors="replace"):
                if m := re.match(r"\s*[dg]label \S+", line):
                    pending = True
                elif m := re.match(r"\s*/\* (?:[0-9A-F]+ )?([0-9A-F]{8})(?: [0-9A-F]+)? \*/\s+\.(\w+)\s+(\S+)", line):
                    a = int(m[1], 16)
                    if pending:
                        labels.add(a)
                        pending = False
                    if m[2] == "word" and re.match(r"[A-Za-z_.$]", m[3]) and self.inside(self.word(a)):
                        self.pointers.add(a)
        ends = {v + n for v, f, m, _ in self.parts for n in (f, m)} | {s["sh_addr"] + s["sh_size"] for s in self.e.iter_sections() if s["sh_addr"]}
        self.pointer_list = sorted(self.pointers)
        self.names, self.labels = sorted(names | ends), sorted(labels | names | ends)

    def inside(self, w: int) -> bool:
        return any(v <= w < v + m for v, f, m, _ in self.parts)

    def gap(self, a: int) -> int:
        """the room a variable has: its size in retail's symbol table, else up to the next name retail has (the splitter's own labels can stand inside an
        array), or for a place without a name up to the next label"""
        if self.exact.get(a):
            return self.exact[a]
        rows = self.names if a in self.exact else self.labels
        i = bisect.bisect_right(rows, a)
        return rows[i] - a if i < len(rows) else 0

    def bytes(self, a: int, n: int):
        for v, f, m, d in self.parts:
            if v <= a and a + n <= v + m:
                return (d[a - v:a - v + n] + bytes(n))[:n]
        return None

    def word(self, a: int) -> int:
        return struct.unpack("<I", self.bytes(a, 4))[0]

    def address(self, name: str):
        """of a variable by the name a modern compiler gives it"""
        if name in self.sym:
            return self.sym[name]
        if name.startswith("_ZN") and name.endswith("E"):
            parts, s = [], name[3:-1]
            while m := re.match(r"\d+", s):
                n = int(m[0])
                parts.append(s[len(m[0]):len(m[0]) + n])
                s = s[len(m[0]) + n:]
            if not s and len(parts) > 1:
                q = "".join(f"{len(p)}{p}" for p in parts[:-1])
                old = (f"_{q}${parts[-1]}" if len(parts) == 2 else f"_Q{len(parts) - 1}{q}${parts[-1]}")
                return self.sym.get(old)
        if m := re.search(r"_([0-9A-F]{8})$", name):
            return int(m[1], 16)
        return None


# ---------------------------------------------------------------- the description

class Describe:
    def __init__(self, game: Game):
        self.g, self.types, self.index, self.tables, self.report = game, [], {}, {}, defaultdict(list)
        self.strings, self.fn = {}, {}
        self.mine, self.own = {}, {}                          # variables that the C code defines itself: all with an address, and those that tables point to

    def fields(self, lay: Layout, t, ps2=0, here=0, out=None):
        """a type as a flat list: (kind, place on the PS2, place here, count, size or type)"""
        out = [] if out is None else out
        k = t[0]
        if k == "n":
            out.append(["N", ps2, here, 1, t[1]])
        elif k == "b":
            out.append(["B", ps2, here, 1, 0])
        elif k == "i":
            out.append(["I", ps2, here, 1, 0])
        elif k == "p":
            out.append(["P", ps2, here, 1, t[1]])
        elif k == "a":
            if t[2][0] == "n":
                out.append(["N", ps2, here, t[1], t[2][1]])
            else:
                a, b = lay.size(t[2], True)[0], lay.size(t[2], False)[0]
                for i in range(t[1]):
                    self.fields(lay, t[2], ps2 + i * a, here + i * b, out)
        elif k == "s":
            a, b, c = lay.place(t[1], True), lay.place(t[1], False), lay.c[t[1]]
            home = {id(m): x for m, x in zip(b["members"], b["at"])}
            if c["union"]:
                # one member stands for all: the one with a pointer, or the largest
                best = max(range(len(a["members"])), key=lambda i: (self.pointer(lay, a["members"][i]["type"]), lay.size(a["members"][i]["type"], True)[0]), default=None)
                if best is not None:
                    self.fields(lay, a["members"][best]["type"], ps2, here, out)
            else:
                last = None
                for m, x in zip(a["members"], a["at"]):
                    if m.get("vptr"):
                        out.append(["V", ps2 + x, here + home[id(m)], 1, 0])
                    elif "bits" in m:
                        if last != x:
                            out.append(["N", ps2 + x, here + home[id(m)], 1, lay.size(m["type"], True)[0]])
                        last = x
                    else:
                        self.fields(lay, m["type"], ps2 + x, here + home[id(m)], out)
        elif k == "?":
            out.append(["?", ps2, here, 1, t[1]])
        return out

    def pointer(self, lay, t) -> bool:
        return t[0] == "p" or t[0] == "a" and self.pointer(lay, t[2]) or t[0] == "s" and any(self.pointer(lay, m["type"]) for m in lay.c[t[1]]["members"])

    def name(self, lay, t) -> str:
        return {"n": lambda: f"number{t[1] * 8}", "b": lambda: "bool", "i": lambda: "ptrint", "p": lambda: self.name(lay, t[1]) + "*", "a": lambda: f"{self.name(lay, t[2])}[{t[1] or ''}]", "f": lambda: "function",
                "v": lambda: "void", "s": lambda: lay.c[t[1]]["name"], "?": lambda: t[1]}[t[0]]()

    def type(self, lay: Layout, t) -> int:
        """the number of an element type; pointer targets are numbered on the way"""
        f, (a, _), (b, _) = self.fields(lay, t), lay.size(t, True), lay.size(t, False)
        # neighbouring numbers that keep their distance are one run of bytes
        runs = []
        for x in sorted(f, key=lambda x: x[1]):
            if x[0] == "N":
                n = x[3] * x[4]
                if runs and runs[-1][0] == "N" and runs[-1][1] + runs[-1][3] == x[1] and runs[-1][2] + runs[-1][3] == x[2]:
                    runs[-1][3] += n
                elif n:
                    runs.append(["N", x[1], x[2], n, None])
            else:
                runs.append([x[0], x[1], x[2], 1, x[4]])
        key = json.dumps([a, b, [[x[0], x[1], x[2], x[3], self.name(lay, x[4]) if x[0] == "P" else 0] for x in runs]])
        if key not in self.index:
            self.index[key] = len(self.types)
            self.types.append({"name": self.name(lay, t), "ps2": a, "here": b, "runs": runs, "lay": lay})
        return self.index[key]

    def add(self, label: str, addr: int, lay: Layout, t, extra=0, users=()):
        g = self.g
        count, element = 1, t
        if t[0] == "a":
            count, element = t[1], t[2]
        ps2 = lay.size(element, True)[0]
        gap = g.gap(addr)
        if t[0] == "a" and not count and ps2:
            count = gap // ps2
            tail = g.bytes(addr + count * ps2, gap - count * ps2)
            if tail and any(tail):
                self.report["a rest that is not empty"].append(f"{label} at {addr:#x}: {gap:#x} bytes to the next name, elements of {ps2:#x}, the last {len(tail)} bytes are {tail.hex()}")
        if not ps2 or not count:
            self.report["no size"].append(f"{label} at {addr:#x}: {self.name(lay, t)}")
            return
        if count * ps2 > gap:
            self.report["larger than the room to the next name"].append(f"{label} at {addr:#x}: {self.name(lay, t)} has {count * ps2:#x} bytes, room {gap:#x}")
        data = g.bytes(addr, count * ps2)
        if data is None:
            self.report["not in the executable"].append(f"{label} at {addr:#x}: {self.name(lay, t)}  {' '.join(users[:3])}")
            return
        n = self.type(lay, element)
        self.tables[addr] = e = {"name": label, "addr": addr, "type": n, "count": count, "here": max(extra, count * lay.size(element, False)[0]), "full": any(data), "anonymous": not label}
        if e["full"]:
            self.walk(e)

    def walk(self, e):
        g, t = self.g, self.types[e["type"]]
        lay, known = t["lay"], set()
        for i in range(e["count"]):
            base = e["addr"] + i * t["ps2"]
            for kind, at, _, n, target in t["runs"]:
                a = base + at
                if kind == "I":
                    known.add(a)
                    if g.word(a) and a in g.pointers:
                        self.report["addresses in ptrint"].append(f"{e['name'] or hex(e['addr'])}[{i}]+{at:#x} ({t['name']}): {g.word(a):#x}")
                elif kind == "V":
                    known.add(a)
                    self.report["a table of virtual functions"].append(f"{e['name']} ({t['name']})")
                elif kind == "?":
                    self.report["not described"].append(f"{e['name']} ({t['name']}): {target}")
                elif kind == "P":
                    w = g.word(a)
                    known.add(a)
                    if not w:
                        continue
                    if not g.inside(w):
                        self.report["numbers in pointers"].append(f"{e['name'] or hex(e['addr'])}[{i}]+{at:#x} ({t['name']}): {w:#x}")
                        continue
                    if a not in g.pointers:
                        self.report["addresses the splitter reads as numbers"].append(f"{a:08X} {e['name'] or hex(e['addr'])}[{i}]+{at:#x} ({t['name']}): {w:#x}")
                    self.follow(w, lay, target, f"{e['name'] or hex(e['addr'])}[{i}]+{at:#x}")

        end = e["addr"] + e["count"] * t["ps2"]
        i = bisect.bisect_left(g.pointer_list, e["addr"])
        hidden = [w for w in g.pointer_list[i:bisect.bisect_left(g.pointer_list, end)] if w not in known]
        if hidden:
            self.report["addresses in numbers"].append(f"{e['name'] or hex(e['addr'])} ({t['name']}[{e['count']}]): {len(hidden)} words, the first at +{hidden[0] - e['addr']:#x} is {g.word(hidden[0]):#x}")

    def follow(self, w: int, lay, target, where: str):
        g = self.g
        if w in g.functions:
            self.fn[w] = g.functions[w]
            return
        if target[0] == "f":
            self.report["a function without a name"].append(f"{where}: {w:#x}")
            return
        if any(a <= w < a + e["count"] * self.types[e["type"]]["ps2"] for a, e in self.near(w)):
            return
        if w in self.mine:
            self.own[w] = self.mine[w]
            return
        if target == ["n", 1]:
            self.strings[w] = where
            return
        if unknown(lay, target) and lay.c[target[1]]["name"] in self.whole:
            lay, k = self.whole[lay.c[target[1]]["name"]]
            target = ["s", k]
        if target[0] == "v" or unknown(lay, target):
            self.report["points to something of unknown type"].append(f"{where}: {w:#x} ({self.name(lay, target)})")
            return
        self.pending.append((w, lay, target))

    def near(self, w: int):
        i = bisect.bisect_right(self.starts, w) - 1
        return [(self.starts[i], self.tables[self.starts[i]])] if i >= 0 and self.starts[i] in self.tables else []


def unknown(lay: Layout, t) -> bool:
    """a class that the file only announces"""
    t = t[2] if t[0] == "a" else t
    return t[0] == "s" and lay.c[t[1]]["declared"]


def rank(lay: Layout, t, users: int):
    """which of several declarations of one variable to believe: the most detailed"""
    inner = t[2] if t[0] == "a" else t
    return not unknown(lay, t), inner[0] == "s", inner[0] == "p", bool(t[0] == "a" and t[1]), lay.size(inner, True)[0] > 1, users


def main():
    if not TABLES.is_file():
        sys.exit("tools/port_tables.py KELETHIN [--jobs N]: the folder of the port's repository comes first")
    jobs = int(sys.argv[sys.argv.index("--jobs") + 1]) if "--jobs" in sys.argv else os.cpu_count() or 4
    lock = open(ROOT / "build" / "pcdata.lock", "w")
    try:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)       # two runs would take each other's files away
    except OSError:
        sys.exit("gen.py is already running here")
    files = prepare()
    with Pool(jobs) as pool:
        results = pool.map(compile_one, files, chunksize=4)
    failed = [(f, e) for f, e, r in results if r is None]
    if len(failed) > len(files) // 20:
        sys.exit(f"{len(failed)} of {len(files)} files could not be read, tables.inc is left as it was; the first: {failed[0]}")
    defined = {x for _, _, r in results if r for x in r["defined"]}
    uses, broken = defaultdict(list), {}
    for f, _, r in results:
        if r:
            lay = Layout(r["classes"])
            for x, t in r["variables"].items():
                if x not in defined and x not in MARKS and x not in LIBRARY:
                    lay.size(t, False)
                    uses[x].append((f, lay, t))
            broken.update({lay.c[k]["name"]: v for k, v in lay.why.items()})
    whole = {}                                              # classes by name, from the files that define them
    for f, _, r in results:
        if r:
            lay = Layout(r["classes"])
            for k, c in r["classes"].items():
                if not c["declared"] and c["size"] and not c["name"].startswith("("):
                    whole.setdefault(c["name"], (lay, k))
    game = Game()
    d = Describe(game)
    d.whole = whole
    d.mine = {a: x for x in defined if (a := game.sym.get(x)) and a not in game.functions}
    chosen, conflicts = [], []
    for x, u in sorted(uses.items()):
        kinds = defaultdict(list)
        for f, lay, t in u:
            kinds[d.name(lay, t)].append((f, lay, t))
        best = max(kinds.values(), key=lambda v: rank(v[0][1], v[0][2], len(v)))
        if len(kinds) > 1:
            conflicts.append(f"{x}: " + "; ".join(f"{k} in {len(v)} ({v[0][0].split('/')[-1]})" for k, v in kinds.items()))
        a = game.address(x)
        if a is None:
            d.report["no address"].append(f"{x}: {d.name(best[0][1], best[0][2])}  {best[0][0]}")
            continue
        if unknown(best[0][1], best[0][2]):
            f, lay, t = best[0]
            name = lay.c[(t[2] if t[0] == "a" else t)[1]]["name"]
            if name in whole:
                lay, k = whole[name]
                best = [(f, lay, ["a", t[1], ["s", k]] if t[0] == "a" else ["s", k])]
                u.append(best[0])
        if unknown(best[0][1], best[0][2]):
            d.report["the class is only announced"].append(f"{x}: {d.name(best[0][1], best[0][2])}, {game.gap(a):#x} bytes  {best[0][0]}")
        room = max(lay.size(t, False)[0] for _, lay, t in u)
        if unknown(best[0][1], best[0][2]):
            room = max(room, game.gap(a) * 4)              # pointers may double it; this is safe until its class is known
        chosen.append((a, x, best[0][1], best[0][2], room, [f for f, _, _ in u]))
    # two names for one address: the second becomes an alias
    chosen.sort(key=lambda c: (c[0], -c[2].size(c[3], True)[0]))
    d.starts, d.pending, aliases = sorted({c[0] for c in chosen}), [], []
    seen = {}
    for i, (a, x, lay, t, room, users) in enumerate(chosen):
        s = lay.size(t, True)[0]
        if t[0] == "s" and s and game.exact.get(a, 0) >= 2 * s and game.exact[a] % s == 0:
            d.report["one variable in C, several in the executable"].append(f"{x}: {d.name(lay, t)}, {game.exact[a] // s} of them")
            chosen[i] = (a, x, lay, ["a", game.exact[a] // s, t], room, users)
    for a, x, lay, t, room, users in chosen:
        if a in seen:
            aliases.append((x, seen[a]))
            continue
        seen[a] = x
    # sizes first, so that a pointer into a later table finds it
    for a, x, lay, t, room, users in chosen:
        if seen[a] == x:
            element, count = (t[2], t[1]) if t[0] == "a" else (t, 1)
            s = lay.size(element, True)[0]
            d.tables[a] = {"count": count or (game.gap(a) // s if s else 0), "type": d.type(lay, element), "name": x, "addr": a, "full": False, "here": 0, "anonymous": False}
    for a, x, lay, t, room, users in chosen:
        if seen[a] == x:
            del d.tables[a]
            d.add(x, a, lay, t, room * ROOM[x] if x in ROOM and room > 1 else ROOM.get(x, 0) * game.gap(a) or room, users)
    named = len(d.tables)
    while d.pending:                                        # what the tables point to and has no name of its own in C
        w, lay, target = d.pending.pop()
        if w in d.tables or any(a <= w < a + e["count"] * d.types[e["type"]]["ps2"] for a, e in d.near(w)):
            continue
        s = lay.size(target, True)[0]
        if not s:
            d.report["no size"].append(f"{w:#x}: {d.name(lay, target)}")
            continue
        bisect.insort(d.starts, w)
        d.add("", w, lay, ["a", max(game.gap(w) // s, 1), target])
    write(d, aliases, new_names(d.fn, defined))
    out = [f"source files {len(files)}, read {len(files) - len(failed)}", f"variables with a name {named}, {sum(e['full'] for e in d.tables.values())} tables with contents, "
           f"{len(d.tables) - named} without a name; strings {len(d.strings)}; functions {len(d.fn)}; aliases {len(aliases)}; types {len(d.types)}", ""]
    for title, rows in [("files that could not be read", [f"{f}: {e}" for f, e in failed]), ("classes whose layout the rules do not explain", sorted(broken.values())),
                        ("variables declared with several types", conflicts), *sorted(d.report.items()), ("functions in tables", [f"{a:#x} {n}" for a, n in sorted(d.fn.items())])]:
        rows = list(dict.fromkeys(rows))
        out += [f"## {title}: {len(rows)}", *("  " + r for r in rows), ""]
    (WORK / "report.txt").write_text("\n".join(out))
    print("\n".join(x for x in out if x and not x.startswith("  ")))


def new_names(functions: dict, defined: set) -> dict:
    """retail's names of functions (GCC 2) as today's compilers write them, found by comparing both in plain text"""
    sys.path.insert(0, str(ROOT / "tools"))
    from gcc2_demangle import demangle
    names = sorted(defined)
    plain = subprocess.run(["c++filt"], input="\n".join(names), capture_output=True, text=True).stdout.split("\n")
    squeeze = lambda s: re.sub(r"\bstruct |\bclass |\bvoid(?=\))|\s", "", s)  # noqa: E731
    table = {squeeze(p): n for n, p in zip(names, plain)}
    out = {}
    for a, n in functions.items():
        old = demangle(n)
        out[a] = n if n in defined else table.get(squeeze(old.pretty) if old else n, "missingFunction")
    return out


def overlaps(d: Describe):
    """Variables that lie inside others would be separate, empty ones in the port: data.cpp has to name them as places (INSIDE)."""
    end, last = 0, None
    for a, e in sorted(d.tables.items()):
        if a < end:
            sys.exit(f"{e['name'] or hex(a)} lies inside {last}")
        size = d.types[e["type"]]["ps2"] * e["count"]
        if a + size > end:
            end, last = a + size, e["name"] or hex(a)


def write(d: Describe, aliases, new):
    overlaps(d)
    out = ["// Written by tools/port_tables.py of the decompilation project. Where the PS2 executable has the game's variables, and what they are made of. No contents.", "",
           "// RUN(kind, place on the PS2, place here, bytes): N numbers, P a pointer, B a bool, I a number that can hold an address, V a table of virtual functions", "#ifdef TYPE"]
    for i, t in enumerate(d.types):
        runs = " ".join(f"RUN({'N' if r[0] == '?' else r[0]}, {r[1]:#x}, {r[2]:#x}, {r[3] if r[0] in 'N?' else 0:#x})" for r in t["runs"])
        out.append(f"TYPE({i}, {t['ps2']:#x}, {t['here']:#x}, {runs})   // {t['name']}")
    out += ["#endif", "", "// address, type, elements, bytes here, has contents, the compiler's name; PLACE: only reached through a pointer, without a name", "#ifdef TABLE"]
    labels = sorted(set(d.g.names) | set(d.tables) | set(d.own))
    for a, e in sorted(d.tables.items()):
        # at least the distance to the next variable, as on the PS2: some arrays are declared with one element
        i = bisect.bisect_right(labels, a)
        ps2, one = d.types[e["type"]]["ps2"], d.types[e["type"]]["here"]
        spare = labels[i] - a - ps2 * e["count"] if i < len(labels) else 0
        if e["name"] and not e["name"].startswith("D_") and spare > 15:
            e["here"] = max(e["here"], e["here"] + spare * max(1, -(-one // max(ps2, 1))))
        row = f"({a:#010x}, {e['type']}, {e['count']}, {max(e['here'], 1):#x}, {int(e['full'])}"
        out.append(f'TABLE{row}, "{e["name"]}")' if e["name"] else f"PLACE{row})")
    out += ["#endif", "", "// a second name for the same address", "#ifdef ALIAS"]
    out += [f'ALIAS("{x}", "{y}")' for x, y in aliases]
    given = {x for p in (ROOT / "src").rglob("*") if p.suffix in (".cpp", ".c", ".h") for x in re.findall(r'asm(?:__)?\s*\("([^"]+)"\)', p.read_text(errors="replace"))}
    out += ["#endif", "", "// variables that the C code defines itself, and that tables point to", "#ifdef OWN"]
    out += [f'OWN({a:#010x}, "{x}")' for a, x in sorted(d.own.items())]
    out += ["#endif", "", "// variables whose name the code gives itself, with asm(...)", "#ifdef GIVEN"]
    out += [f'GIVEN("{e["name"]}")' for _, e in sorted(d.tables.items()) if e["name"] in given]
    out += ["#endif", "", "// functions that tables point to: address, the old compiler's name, today's (missingFunction: not in the C code read)", "#ifdef FUNCTION"]
    out += [f'FUNCTION({a:#010x}, "{n}", "{new[a]}")' for a, n in sorted(d.fn.items())]
    out += ["#endif", ""]
    TABLES.write_text("\n".join(out))


if __name__ == "__main__":
    main()
