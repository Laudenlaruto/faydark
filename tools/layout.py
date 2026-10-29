#!/usr/bin/env python3
"""Check a class's declared layout against how retail code uses it.

    .venv/bin/python tools/layout.py Creature src/main/creature.h [--also Cyclops,Orc] [--all]

Retail side: every method of the class (and of --also classes, which derive from
it) is disassembled from the retail executable, and `this` is followed through
register copies, stack spills and field pointers (`addiu r, this, off`). Every
load and store through it gives an offset and an access kind: a byte, halfword
(signed or not), word, doubleword, quadword, or a float (lwc1/swc1).

Header side: the compiler itself gives each named field's offset and size (a
probe compiled with the real ee-gcc), and the declared type gives its kind.

Reported (all fields with --all):
  unnamed   retail uses bytes the header only has as padding: a field is missing
  type      retail reads/writes a float where the header has an integer, or the reverse
  width     the access size differs from the field's (a short read as a word, ...)
  signed    lh/lb against an unsigned field, lhu/lbu against a signed one
Fields inside an aggregate (a struct member, an array) are checked only for gaps.
A wrong type or width changes the instructions of every function that touches
the field, so one fix here can move several drafts.
"""

from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from eecc import GCC  # noqa: E402
from match import ORIG, disasm  # noqa: E402

OUT = ROOT / "build" / "layout"
LOADS = {"lb": (1, "s"), "lbu": (1, "u"), "lh": (2, "s"), "lhu": (2, "u"), "lw": (4, "i"), "lwu": (4, "u"),
         "ld": (8, "i"), "lq": (16, "i"), "lwc1": (4, "f"), "ldl": (8, "i"), "ldr": (8, "i"),
         "lwl": (4, "i"), "lwr": (4, "i")}
STORES = {"sb": (1, ""), "sh": (2, ""), "sw": (4, "i"), "sd": (8, "i"), "sq": (16, "i"), "swc1": (4, "f"),
          "sdl": (8, "i"), "sdr": (8, "i"), "swl": (4, "i"), "swr": (4, "i")}
# first operand is not a destination
NO_DEST = {"mtc1", "ctc1", "mthi", "mtlo", "mthi1", "mtlo1", "mtsa", "teq", "tne", "tge", "tlt", "cache",
           "sync", "nop", "c.eq.s", "c.lt.s", "c.le.s", "c.olt.s", "c.ole.s", "qmtc2", "ctc2"}
WRITES_S = {"sll", "srl", "sra", "sllv", "srlv", "srav", "slt", "sltu", "slti", "sltiu", "sub", "subu",
            "dsll", "dsrl", "dsra", "dsll32", "dsrl32", "dsra32", "dsub", "dsubu", "sqrt.s", "sub.s"}
CALLER_SAVED = {"at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
                "t8", "t9", "ra"}


# ---- retail accesses

def methods(classes: list[str]) -> list[dict]:
    smap = json.loads((ROOT / "build" / "symbol_map.json").read_text())
    # the length prefix makes `__8Creature` exact; the argument types follow without a separator
    pats = [re.compile(rf"__C?{len(c)}{c}|^_\$_{len(c)}{c}") for c in classes]
    seen, out = set(), []
    for f in smap["files"]:
        for fn in f["functions"]:
            n = fn["name"]
            if n not in seen and any(p.search(n) for p in pats) and not n.startswith(("__tf", "__ti", "_GLOBAL_")):
                seen.add(n)
                out.append(fn)
    return out


def accesses(fn: dict) -> list[tuple[int, str, int, str]]:
    """(offset, op, size, kind) of every access through `this` in one retail function."""
    this = {"a0": 0}          # register -> offset it points at, from the start of the object
    spill = {}                # stack slot -> offset
    out, clobber_next = [], False
    for ins in disasm(ORIG, fn["addr"], fn["size"]):
        parts = ins.split(None, 1)
        op, args = parts[0], (parts[1].split(",") if len(parts) > 1 else [])
        args = [a.strip() for a in args]
        mem = re.match(r"(-?\d+)\((\w+)\)$", args[1]) if len(args) == 2 else None
        if (op in LOADS or op in STORES) and mem:
            off, base = int(mem.group(1)), mem.group(2)
            if base == "sp":
                if op in STORES and args[0] in this:
                    spill[off] = this[args[0]]
                elif op in LOADS:
                    this.pop(args[0], None)
                    if off in spill and op in ("lw", "ld", "lq"):
                        this[args[0]] = spill[off]
            elif base in this:
                size, kind = (LOADS | STORES)[op]
                out.append((this[base] + off, op, size, kind))
                if op in LOADS:
                    this.pop(args[0], None)
            elif op in LOADS:
                this.pop(args[0], None)
        elif op == "move" and len(args) == 2:
            if args[1] in this:
                this[args[0]] = this[args[1]]
            else:
                this.pop(args[0], None)
        elif op in ("daddu", "addu", "or") and len(args) == 3 and "zero" in args[1:]:
            src = args[1] if args[2] == "zero" else args[2]
            if src in this:
                this[args[0]] = this[src]
            else:
                this.pop(args[0], None)
        elif op in ("addiu", "daddiu") and len(args) == 3 and args[1] in this and args[1] != "sp":
            this[args[0]] = this[args[1]] + int(args[2], 0)
        elif args and op not in NO_DEST and not (op.startswith(("b", "j", "s")) and op not in WRITES_S):
            this.pop(args[0], None)   # any other write to the register
        if clobber_next:
            for r in CALLER_SAVED:
                this.pop(r, None)
            clobber_next = False
        if op in ("jal", "jalr"):
            clobber_next = True       # after the delay slot
    return out


# ---- header layout

def class_body(text: str, name: str) -> tuple[str, str | None] | None:
    m = re.search(rf"^(?:class|struct)\s+{name}\b\s*(?::\s*(?:public\s+)?(\w+))?\s*\{{", text, re.M)
    if not m:
        return None
    depth, i = 1, m.end()
    while depth and i < len(text):
        depth += {"{": 1, "}": -1}.get(text[i], 0)
        i += 1
    return text[m.end():i - 1], m.group(1)


def fields(body: str) -> list[tuple[str, str]]:
    """(type, name) of the data members declared directly in a class body."""
    body = re.sub(r"/\*.*?\*/", "", body, flags=re.S)
    out, depth, function = [], 0, False
    flat = ""
    for c in body:            # drop nested bodies: inline methods end there, nested types keep their declarators
        if c == "{":
            if depth == 0:
                function = "(" in flat[flat.rfind(";") + 1:]
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                flat += ";" if function else " "
        elif depth == 0:
            flat += c
    for stmt in flat.split(";"):
        stmt = re.sub(r"//[^\n]*", "", stmt).strip()
        stmt = re.sub(r"^(public|private|protected)\s*:\s*", "", stmt)
        if (not stmt or "(" in stmt or "=" in stmt or "operator" in stmt
                or re.match(r"(typedef|static|friend|enum|virtual|using|class|struct\s+\w+\s*$)", stmt)):
            continue
        m = re.match(r"(.*?)([\w\s\*&]*?)\b(\w+)\s*((?:\[[^\]]*\])*)$", stmt, re.S)
        if not m:
            continue
        typ = (m.group(1) + m.group(2)).strip()
        if typ:
            out.append((" ".join(typ.split()) + (" []" if m.group(4) else ""), m.group(3)))
    return out


def kind_of(typ: str) -> tuple[str, int | None]:
    t = typ.replace("const ", "").replace("volatile ", "")
    if "[]" in t:
        return "aggregate", None
    if "*" in t or "&" in t:
        return "i", 4
    if re.fullmatch(r"(float|double)", t):
        return "f", 4 if t == "float" else 8
    if "long long" in t:
        return ("u" if "unsigned" in t else "s"), 8
    if re.search(r"\bchar\b", t):
        return ("u" if "unsigned" in t else "s"), 1
    if re.search(r"\bshort\b", t):
        return ("u" if "unsigned" in t else "s"), 2
    if re.search(r"\b(int|long|unsigned|signed|bool)\b", t):
        return ("u" if "unsigned" in t else "s"), 4
    return "aggregate", None


def layout(cls: str, headers: list[Path]) -> list[dict]:
    """Named fields of cls and its bases, with the compiler's offsets and sizes."""
    texts = [h.read_text(errors="replace") for h in headers]
    chain, name = [], cls
    while name:
        found = next((r for t in texts if (r := class_body(t, name))), None)
        if not found:
            break
        chain.append((name, found[0]))
        name = found[1]
    decl = [(owner, typ, n) for owner, body in reversed(chain) for typ, n in fields(body)]
    # g++ 2.x puts the vtable pointer after the fields of the first class that has virtuals
    first_virtual = next((owner for owner, body in reversed(chain) if re.search(r"\bvirtual\b", body)), None)
    OUT.mkdir(parents=True, exist_ok=True)
    probe = OUT / f"{cls}.cpp"
    lines = [f'#include "{h.resolve()}"' for h in headers]
    for i, (_, _, n) in enumerate(decl):
        lines.append(f"int layout_off_{i} = (int)&((({cls} *)16)->{n}) - 16;")
        lines.append(f"int layout_size_{i} = sizeof((({cls} *)16)->{n});")
    probe.write_text("\n".join(lines) + "\n")
    asm = OUT / f"{cls}.s"
    r = subprocess.run([str(ROOT / "tools" / "ee-run"), str(GCC), "-O2", "-G0", "-fno-exceptions", "-w", "-S",
                        str(probe), "-o", str(asm)], cwd=ROOT, capture_output=True, text=True)
    if r.returncode != 0:
        sys.exit(f"layout probe did not compile:\n{r.stderr[-2000:]}")
    values = dict(re.findall(r"^(layout_\w+):\s*\n\s*\.word\s+(-?\d+)", asm.read_text(), re.M))
    out = []
    for i, (owner, typ, n) in enumerate(decl):
        if f"layout_off_{i}" in values:
            kind, _ = kind_of(typ)
            out.append({"owner": owner, "type": typ, "name": n, "off": int(values[f"layout_off_{i}"]),
                        "size": int(values[f"layout_size_{i}"]), "kind": kind})
    if first_virtual:
        own = [f for f in out if f["owner"] == first_virtual]
        end = max((f["off"] + f["size"] for f in own), default=0)
        out.append({"owner": first_virtual, "type": "vtable *", "name": "_vptr", "off": (end + 3) & ~3,
                    "size": 4, "kind": "i"})
    return sorted(out, key=lambda f: f["off"])


# ---- comparison

def retail_size(cls: str) -> int | None:
    """The size clone() passes to blockAlloc (`li a0,N` in the jal's delay slot)."""
    fn = next((f for f in methods([cls]) if f["name"] == f"clone__{len(cls)}{cls}"), None)
    if not fn:
        return None
    lines = disasm(ORIG, fn["addr"], min(fn["size"], 64))
    for i, ins in enumerate(lines[:-1]):
        if ins.startswith("jal") and "blockAlloc" in ins:
            m = re.match(r"li a0,(\d+)", lines[i + 1])
            return int(m.group(1)) if m else None
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cls")
    ap.add_argument("headers", nargs="+", type=Path)
    ap.add_argument("--also", default="", help="comma-separated derived classes whose methods to scan too")
    ap.add_argument("--all", action="store_true", help="list every accessed offset, not only the findings")
    a = ap.parse_args()

    flds = layout(a.cls, a.headers)
    size = max((f["off"] + f["size"] for f in flds), default=0)
    fns = methods([a.cls] + [c for c in a.also.split(",") if c])
    seen = defaultdict(lambda: defaultdict(set))       # offset -> op -> functions
    sizes = {}
    for fn in fns:
        copying = re.search(r"clone|operator=|RC\d", fn["name"]) is not None
        for off, op, sz, kind in accesses(fn):
            if op in ("ldl", "ldr", "sdl", "sdr", "lwl", "lwr", "swl", "swr"):
                continue      # unaligned block copies of an aggregate
            if copying:
                kind = "f" if kind == "f" else ""   # copies load every small field unsigned
            if 0 <= off < max(size, 1) + 0x1000:
                seen[off][op].add(fn["pretty"].split("(")[0])
                sizes[(off, op)] = (sz, kind)

    def field_at(off):
        return next((f for f in flds if f["off"] <= off < f["off"] + max(f["size"], 1)
                     and not re.match(r"pad|unk", f["name"])), None)

    def padding_at(off):
        return next((f for f in flds if f["off"] <= off < f["off"] + f["size"] and re.match(r"pad|unk", f["name"])), None)

    findings = 0
    print(f"{a.cls}: {len(flds)} declared fields (size {size:#x}), {len(fns)} retail methods scanned")
    alloc = retail_size(a.cls)
    if alloc and alloc != size:
        print(f"  size: retail allocates {alloc:#x} bytes for a {a.cls} (clone), the header's fields end at {size:#x}")
        findings += 1
    for off in sorted(seen):
        ops = seen[off]
        f = field_at(off)
        users = sorted({u for s in ops.values() for u in s})
        desc = ", ".join(f"{op}x{len(s)}" for op, s in sorted(ops.items()))
        problems = []
        if f is None:
            pad = padding_at(off)
            problems.append("unnamed" + (f" (in {pad['name']})" if pad else " (beyond the declared fields)"))
        elif f["kind"] != "aggregate" and off == f["off"]:
            floats = [op for op in ops if sizes[(off, op)][1] == "f"]
            if floats and f["kind"] != "f":
                problems.append(f"type: {'/'.join(floats)} on {f['type']}")
            elif f["kind"] == "f" and not floats and any(op in LOADS for op in ops):
                # gcc copies floats through integer registers, so only loads with no float use count
                problems.append(f"type: only integer accesses on {f['type']}")
            for op in ops:
                sz, kind = sizes[(off, op)]
                if kind == "f":
                    continue
                if sz > f["size"]:
                    covered = [g["name"] for g in flds if off <= g["off"] < off + sz]
                    problems.append(f"block: {op} ({sz} bytes) copies {', '.join(covered)} at once: one aggregate?")
                elif sz < f["size"]:
                    problems.append(f"width: {op} ({sz} bytes) on {f['type']} ({f['size']})")
                elif kind in ("s", "u") and f["kind"] in ("s", "u") and kind != f["kind"] and sz < 4:
                    problems.append(f"signed: {op} on {f['type']}")
        elif f["kind"] != "aggregate" and off != f["off"]:
            problems.append(f"width: access at +{off - f['off']:#x} inside {f['type']} {f['name']}")
        problems = sorted(set(problems))
        if problems or a.all:
            where = f"{f['name']} ({f['type']}, {f['owner']})" if f else "-"
            print(f"  {off:#06x}  {desc:28s} {where:40s} {'; '.join(problems)}")
            if problems:
                print(f"          used by: {', '.join(users[:6])}{' ...' if len(users) > 6 else ''}")
            findings += bool(problems)
    print(f"{findings} offset(s) to look at")


if __name__ == "__main__":
    main()
