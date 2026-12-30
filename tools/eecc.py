#!/usr/bin/env python3
"""Compile a C++ file with ee-gcc 2.96 into ONE OBJECT PER FUNCTION.

    tools/eecc.py src/main/creature.cpp build/src/main/creature   [extra cflags...]

Why: retail data that belongs to a function (switch jump tables in .rodata,
float constants the assembler puts in .lit4, short strings in .sdata) must end
up at that function's retail data addresses. One object per function gives each
function its own data sections, which tools/place_data.py then places exactly.
Functions that don't match are simply not linked, so neighbours can stay asm.

Steps:
  1. ee-gcc -S (with the matching flags) -> assembly text
  2. split it into one .s per function (a function's preceding .sdata/.rdata
     blocks and its jump tables go with it)
  3. per chunk: make the function and its $LC labels global (callers may live in
     other chunks), and rewrite `trunc.w.s` to `cvt.w.s`: the R5900 has no TRUNC,
     its CVT.W.S always truncates, and the retail binary uses CVT.W.S
  4. assemble every chunk with the toolchain's own assembler (ee-as: same
     delay-slot filling and macro expansion as the original build)

Flags: EE_CFLAGS (default: the retail build's), plus the file's line in
config/cflags.txt (for a copy, EE_FLAGS_FOR names the original), plus any given
on the command line.

Writes <outdir>/<mangled>.o for each function and <outdir>/index.json.
"""

from __future__ import annotations

import fnmatch
import hashlib
import json
import os
import re
import shlex
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CC_NAME = os.environ.get("EE_CC_VERSION", "ee-gcc2.96")
GCC = ROOT / "tools" / "compilers" / CC_NAME / "bin" / "ee-gcc"
AS = ROOT / "tools" / "compilers" / CC_NAME / "ee" / "bin" / "as"
# The retail build: -O2, default -G8, -ffast-math (bare sqrt.s, no errno fallback),
# -mno-check-zero-division (no game-code div/divu is followed by a `break 7` check),
# -fno-exceptions (retail's exception data covers only the GCC runtime). RTTI stays on.
DEFAULT_CFLAGS = "-O2 -G8 -ffast-math -mno-check-zero-division -fno-exceptions"


def retail_symbols() -> set[str]:
    """Names in config/symbol_addrs.txt (the retail symbol table)."""
    path = ROOT / "config" / "symbol_addrs.txt"
    if not path.exists():
        return set()
    extra = ROOT / "config" / "extra.ld"  # and the file-static names it gives (SSLeay, libxml2)
    named = re.findall(r"(?m)^PROVIDE\((\w+) =", extra.read_text()) if extra.exists() else []
    return set(named) | set(re.findall(r"(?m)^\s*([^\s=/]+)\s*=", path.read_text()))


def retail_addresses() -> dict[str, int]:
    """{name: address} from config/symbol_addrs.txt."""
    path = ROOT / "config" / "symbol_addrs.txt"
    if not path.exists():
        return {}
    return {m.group(1): int(m.group(2), 16)
            for m in re.finditer(r"(?m)^\s*([^\s=/]+)\s*=\s*0x([0-9A-Fa-f]+);", path.read_text())}


def retail_static_names(chunks, addrs: dict[str, int]) -> dict[str, str]:
    """{our name: retail name} for static functions the retail symbol table only has with an address suffix
    (several files have a static of that name: libxml2's two areBlanks are areBlanks_0107EB78 and
    areBlanks_010DEA50). The one inside the address range of this file's other functions, or else the nearest
    to it, is ours."""
    known = [addrs[n] for n, _ in chunks if n in addrs]
    if not known:
        return {}
    renames = {}
    # A file that runs constructors before main: its __static_initialization_and_destruction_0 is the last one before its own
    # _GLOBAL_$I$<first global> (the range of the other functions is no help: a type_info function lies far away from its class).
    init = "__static_initialization_and_destruction_0"
    key = next((n for n, _ in chunks if n.startswith("_GLOBAL_$I$") and n in addrs), None)
    if key and any(n == init for n, _ in chunks):
        before = [(a, s) for s, a in addrs.items() if s.startswith(init + "_") and a < addrs[key]]
        if before:
            renames[init] = max(before)[1]
    while True:  # one that is found extends the range for the others (vfprintf.c: __sprint stands before __sbprintf)
        lo, hi = min(known), max(known)
        before = len(renames)
        for name, _ in chunks:
            if name in addrs or name in renames:
                continue
            named = [(s, a) for s, a in addrs.items() if re.fullmatch(re.escape(name) + r"_[0-9A-F]{8}", s)]
            cands = [s for s, a in named if lo <= a <= hi]
            if not cands:
                # or right next to the range, with no other symbol in between (newlib dtoa.c: quorem is just before
                # _dtoa_r, the file's only other function; libio's vfscanf: __sccl is just after)
                cands = [s for s, a in named if not any(min(a, lo) < b < max(a, lo) and min(a, hi) < b < max(a, hi)
                                                        for b in addrs.values())]
            if len(cands) == 1:
                renames[name] = cands[0]
        known += [addrs[r] for r in renames.values()]
        if len(renames) == before:
            return renames


def drop_retail_data(lines: list[str], retail: set[str]) -> list[str]:
    """Remove the definitions of named data objects the retail binary has (zlib's _dist_code,
    z_errmsg...): the disassembled data defines them at their real addresses, and references
    resolve there. Functions, jump tables and $LC literals are kept (tools/place_data.py places
    the data that goes with a function)."""
    funcs = {m.group(1) for l in lines if (m := re.match(r"\s*\.ent\s+(\S+)", l))}
    labels = {m.group(1) for l in lines if (m := re.match(r"([A-Za-z_.][\w.$]*):", l.strip()))}
    drop = (labels - funcs) & retail
    # common blocks too (libxml2's xmlInputCallbackTable): the retail definition is the one to use
    common = re.compile(r"\s*\.(l?comm)\s+([^\s,]+)(?:\s*,\s*(\d+))?")
    # the assembler still needs to know the size of what is dropped, to address the small ones (-G8) through $gp
    sizes = [f"\t.extern\t{m.group(2)}, {m.group(3)}" for l in lines
             if (m := common.match(l)) and m.group(2) in retail and m.group(3)]
    lines = [l for l in lines if not ((m := common.match(l)) and m.group(2) in retail)]
    for i, l in enumerate(lines):
        if (m := re.match(r"([A-Za-z_][\w.$]*):\s*$", l)) and m.group(1) in drop:
            size, j = 0, i + 1
            unit = {"space": 1, "skip": 1, "byte": 1, "half": 2, "word": 4, "float": 4, "dword": 8}
            while j < len(lines) and (d := re.match(r"\s*\.(space|skip|byte|half|word|float|dword)\s+(.+)$", lines[j])):
                size += int(d.group(2)) if d.group(1) in ("space", "skip") else unit[d.group(1)] * len(d.group(2).split(","))
                j += 1
            if 0 < size <= 8:
                sizes.append(f"\t.extern\t{m.group(1)}, {size}")
    lines += sizes
    if not drop:
        return lines
    out, skipping = [], False
    for line in lines:
        s = line.strip()
        m = re.match(r"([A-Za-z_.$][\w.$]*):", s)
        if m:
            skipping = m.group(1) in drop
        elif re.match(r"\.(section|text|data|rdata|sdata|bss|sbss|globl|type|ent|align)\b", s):
            skipping = False
        d = re.match(r"\.(globl|type|size)\s+([^\s,]+)", s)
        if skipping or (d and d.group(2) in drop):
            continue
        out.append(line)
    return out


SECTION = r"\s*(\.rdata|\.sdata|\.data|\.section\s+\.(rodata|sdata|data|lit[48])\S*)"


def move_literals(chunks):
    """Each function gets its own copy of the literals it uses. GCC emits a literal once, ahead of the first
    function that uses it (or, gzdopen's "<fd:%d>", ahead of another one), but a function's chunk is linked
    only if it is decompiled, and tools/place_data.py places a chunk's data by that chunk's own references:
    a shared literal must be in every chunk that uses it. Each copy gets a section of its own (placed by itself,
    at the same retail address as the others); the chunk that has it keeps it only if it uses it too."""
    defs = {}
    for ci, (_, body) in enumerate(chunks):
        for line in body:
            m = re.match(r"(\$LC\d+):", line.strip())
            if m:
                defs[m.group(1)] = ci
    for lab, ci in defs.items():
        use = re.compile(rf"{re.escape(lab)}\b")
        users = [cj for cj, (_, b) in enumerate(chunks)
                 if any(use.search(l) and not l.strip().startswith(lab + ":") for l in b)]
        if users == [ci] or not users:
            continue
        body = chunks[ci][1]
        i = next(k for k, l in enumerate(body) if l.strip() == lab + ":")
        start = i
        while start > 0 and re.match(r"\s*\.(p2)?align\b", body[start - 1]):
            start -= 1
        end = i + 1
        while end < len(body) and re.match(r"\s*\.(ascii|asciz|string|byte|half|word|dword|space|float|double)\b",
                                           body[end]):
            end += 1
        section = next((l for l in reversed(body[:start]) if re.match(SECTION, l)), "\t.rdata")
        kind = "sdata" if "sdata" in section else "data" if re.match(r"\s*\.(data|section\s+\.data)", section) else "rodata"
        # a section of its own, so that it is placed by itself (the owner's sections keep their retail layout)
        flags = '"a"' if kind == "rodata" else '"aw"'
        block = [f"\t.section .{kind}.{lab.lstrip('$')},{flags},@progbits"] + body[start:end]
        if ci not in users:  # copied to its users: left here, it would be placed with data it has no part in
            del body[start:end]
        for cj in users:
            if cj == ci:
                continue
            target = chunks[cj][1]
            k = next(k for k, l in enumerate(target) if re.match(r"\s*\.section\s+\.text\.", l))
            target[k:k] = block


def move_statics(chunks):
    """Uninitialised statics of functions (`static char text[32];`: text.15 in .bss) go to the functions that use them.
    With -finline-functions GCC holds the small functions back to the end of the file, but writes their statics
    where the functions stood: ahead of the first function that is written."""
    label = re.compile(r"([A-Za-z_]\w*\.\d+):\s*$")
    done = set()
    for ci in range(len(chunks)):
        body, i = chunks[ci][1], 0
        while i + 1 < len(body):
            m = label.match(body[i + 1])
            if not (m and m.group(1) not in done and re.match(r"\s*\.section\s+\.s?bss\s*$", body[i])):
                i += 1
                continue
            end = i + 2
            while re.match(r"\s*\.((p2)?align|space|previous)\b", body[end]):
                end += 1
                if body[end - 1].strip() == ".previous":
                    break
            use = re.compile(rf"(?<![\w$.]){re.escape(m.group(1))}(?![\w$])")
            users = [cj for cj, (_, b) in enumerate(chunks)
                     if any(use.search(l) and not label.match(l) for l in b)]
            done.add(m.group(1))
            if users == [ci] or not users:
                i = end
                continue
            block = body[i:end]
            if ci in users:
                i = end
            else:
                del body[i:end]
            for cj in users:
                if cj != ci:
                    target = chunks[cj][1]
                    k = next(k for k, l in enumerate(target) if re.match(r"\s*\.section\s+\.text\.", l))
                    target[k:k] = block
    # and the guard word of a static object with a constructor (`static Camera c;`: _$tmp_0.12 in .sdata)
    guard = re.compile(r"\s*(_\$tmp_\d+\.\d+):\s*$")
    for ci in range(len(chunks)):
        body, i = chunks[ci][1], 0
        while i < len(body):
            if not re.match(r"\s*\.sdata\s*$", body[i]):
                i += 1
                continue
            end = i + 1
            while end < len(body) and (guard.match(body[end]) or re.match(r"\s*\.(align|p2align|type|size|space|word)\b", body[end])):
                end += 1
            names = [m[1] for l in body[i:end] if (m := guard.match(l))]
            use = re.compile(re.escape(names[0]) + r"(?!\d)") if len(names) == 1 else None
            users = [cj for cj, (_, b) in enumerate(chunks)
                     if any(use.search(l) for k, l in enumerate(b) if not (cj == ci and i <= k < end))] if use else []
            if len(users) != 1 or users == [ci]:
                i = end
                continue
            block = body[i:end]
            del body[i:end]
            target = chunks[users[0]][1]
            k = next(k for k, l in enumerate(target) if re.match(r"\s*\.section\s+\.text\.", l))
            target[k:k] = block


def shared_guards(chunks, addrs: dict[str, int]):
    """The guard word of a function's static object (`_$tmp_0.721`) that several functions use (an inline function with a static in
    it: ByteStream's constructors): retail has it once, under a number of its own (it counts the names of the unit's headers) and
    with its address behind it when several files have that number. It is the guard whose address the function's retail code builds."""
    name = re.compile(r"(?<![\w$.])(_\$tmp_\d+\.\d+)(?![\w$.])")
    users: dict[str, set[int]] = {}
    for ci, (_, body) in enumerate(chunks):
        for l in body:
            for n in name.findall(l):
                users.setdefault(n, set()).add(ci)
    shared = {n for n, u in users.items() if len(u) > 1 and n not in addrs}
    known = [s for s in addrs if re.fullmatch(r"_\$tmp_\d+\.\d+(_[0-9A-F]{8})?", s)]
    elf = ROOT / "iso" / "SLUS_205.65"
    if not shared or not elf.exists():
        return
    sys.path.insert(0, str(ROOT / "tools"))
    from place_data import Retail
    retail, order = Retail(elf), sorted(set(addrs.values()))
    for ci, (func, body) in enumerate(chunks):
        mine = [n for n in users if ci in users[n]]  # with two of them the code alone does not tell which is which
        if len(mine) != 1 or mine[0] not in shared or func not in addrs:
            continue
        start = addrs[func]
        end = next((a for a in order if a > start), start + 0x4000)
        high, built = {}, set()
        for a in range(start, end, 4):
            w = retail.word(a)
            op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w & 0xFFFF) - ((w & 0x8000) << 1)
            if op == 15:
                high[rt] = (w & 0xFFFF) << 16
            elif op in (9, 35, 43) and rs in high:  # addiu, lw, sw
                built.add((high[rs] + imm) & 0xFFFFFFFF)
        for n in mine:
            hit = [s for s in known if addrs[s] in built]
            if len(hit) != 1:
                continue
            out, skip = [], False
            for l in body:
                if re.match(rf"\s*{re.escape(n)}:\s*$", l) or re.match(rf"\s*\.(type|size)\s+{re.escape(n)}\b", l):
                    skip = l.strip().endswith(":")  # the definition goes: retail's own is used
                    continue
                if skip and re.match(r"\s*\.(word|space|half|byte)\b", l):
                    continue
                skip = False
                out.append(name.sub(lambda m: hit[0] if m.group(1) == n else m.group(1), l))
            body[:] = out


def move_eh_entries(chunks, leftovers):
    """Each function gets a copy of the exception-table entries its code refers to (-fexceptions: a cleanup
    calls __rethrow with the address of its entry, `lui/addiu $LRTHn`: libio's constructors, operator new).
    GCC writes the file's table (.gcc_except_table) after the last function, and that is not linked; an
    entry is four words (start and end of the region, the handler, the type), all labels of the function
    itself. In a section of its own it is placed at its retail address through the code's reference
    (tools/place_data.py), on top of the disassembled table, which must then hold the same words."""
    entries, labels, cur, inside = {}, [], None, False
    for line in leftovers:
        st = line.strip()
        if re.match(r"\.section\b", st):
            inside = ".gcc_except_table" in st
            labels, cur = [], None
            continue
        if not inside:
            continue
        m = re.match(r"(\$LRTH\d+):", st)
        if m:
            if cur is not None:
                labels, cur = [], None
            labels.append(m.group(1))
        elif st.startswith(".word") and labels:
            if cur is None:
                cur = []
                for lab in labels:
                    entries[lab] = cur
            cur.append(line)
        elif st:
            labels, cur = [], None
    if not entries:
        return
    for _, body in chunks:
        used = sorted({m for l in body for m in re.findall(r"\$LRTH\d+", l)} & set(entries))
        if not used:
            continue
        k = next(k for k, l in enumerate(body) if re.match(r"\s*\.section\s+\.text\.", l))
        block = []
        for lab in used:
            block += [f'\t.section .gcc_except_table.{lab.lstrip("$")},"aw",@progbits', "\t.align\t2", f"{lab}:"] + entries[lab]
        body[k:k] = block


DATA_ITEM = re.compile(r"\s*\.(ascii|asciz|string|byte|half|word|dword|space|float|double|gpword)\b")


def own_sections(body: list[str]) -> list[str]:
    """Every jump table and every string of a function in a section of its own, so that tools/place_data.py
    places each at its own retail address (through code references, or through the pointers of a placed
    table). In one section, the linker rounds the section's address up to the largest alignment inside it
    (xmlDumpEntityDecl's strings start 8 bytes past a 16-byte boundary in retail, and the jump table after them
    made them all 8 bytes late), strings the original file had in different places (libxml2 HTMLparser's
    areBlanks) cannot all be placed, and the assembler appends its own constant pool to .rodata (binutils
    2.9-ee's 64-bit immediates: xmlXPathFormatNumber's doubles came after two unused strings)."""
    out, kind, pending = [], None, []
    for line in body:
        s = line.strip()
        m = re.match(SECTION, line)
        if m or re.match(r"\.(text|section)\b", s):
            kind = None
            if m:
                kind = "sdata" if "sdata" in s else "rodata" if ("rdata" in s or "rodata" in s) else "data"
            out += pending
            pending = []
            out.append(line)
            continue
        # `.align 2`, `.type x,@object`, `.size x,4`, `x:`: all of it belongs to x, not to the section of the variable before it (a char
        # before an int was aligned to 4: reloadDMA's readBuffer)
        if kind and (re.match(r"\.(p2)?align\b", s) or (pending and re.match(r"\.(type|size|globl)\b", s))):
            pending.append(line)
            continue
        # named objects too (fdlibm's `static const double bp[]` tables): in the file's own .rodata they would be
        # placed with the assembler's constant pool, whose distance to them is not the original file's once the
        # $LC literals have left (e_pow.c: 32 bytes)
        lab = re.match(r"(\$L\d+|\$LC\d+|[A-Za-z_][\w.]*):", s)
        if kind and lab:
            flags = '"a"' if kind == "rodata" else '"aw"'
            out.append(f"\t.section .{kind}.{lab.group(1).lstrip('$')},{flags},@progbits")
        out += pending
        pending = []
        out.append(line)
    return out + pending


def split_functions(asm: str, stem: str, externs_behind: bool = False):
    """[(function name, assembly text)] for every function in GCC's output."""
    lines = asm.splitlines()
    preamble, i = [], 0
    while i < len(lines):
        preamble.append(lines[i])
        if lines[i].strip() in ("__gnu_compiled_cplusplus:", "__gnu_compiled_c:"):
            i += 1
            break
        i += 1
    else:
        preamble, i = [], 0

    chunks = []
    pending: list[str] = []
    cur = None
    body: list[str] = []
    retail = retail_symbols()
    lines = lines[:i] + drop_retail_data(lines[i:], retail)
    for line in lines[i:]:
        m = re.match(r"\s*\.section\s+\.text\.([^,\s]+)", line)
        if cur is None and m:
            cur = m.group(1)
            body = pending + [line]
            pending = []
            continue
        if cur is not None:
            body.append(line)
            if re.match(rf"\s*\.end\s+{re.escape(cur)}\s*$", line):
                chunks.append((cur, body))
                cur, body = None, []
            continue
        pending.append(line)
    # leftovers (eh_frame, vtables, statics of the file) are not linked: the
    # retail versions in the disassembled data are used instead
    move_literals(chunks)
    move_statics(chunks)
    shared_guards(chunks, retail_addresses())
    move_eh_entries(chunks, pending)
    chunks = [(name, own_sections(body)) for name, body in chunks]
    renames = retail_static_names(chunks, retail_addresses())
    if renames:
        word = re.compile(r"(?<![\w$.])(" + "|".join(map(re.escape, renames)) + r")(?![\w$])")
        chunks = [(renames.get(name, name), [word.sub(lambda m: renames[m.group(1)], l) for l in body])
                  for name, body in chunks]

    # The compiler declares the size of every external it uses (`.extern x,4`),
    # mostly at the end of the file. The assembler needs them in each chunk to
    # make small (-G8) globals gp-relative, as the retail build does.
    externs = [l for l in lines if re.match(r"\s*\.(extern|comm|lcomm)\b", l)]

    out = []
    for name, body in chunks:
        text = "\n".join(body)
        text = re.sub(r"\$LC(\d+)", rf"__lc_{stem}_\1", text)
        text = re.sub(r"(?m)^(\s*)trunc\.w\.s\b", r"\1cvt.w.s", text)
        # debug info (-g: stabs in .mdebug) is not linked, and its lines name other chunks' symbols; what -g
        # changes in the code itself (register allocation, scheduling: src/lib/zlib) stays
        text = re.sub(r"(?m)^\s*\.stab[snd]\b.*\n", "", text)
        globls = {name}  # literals are local: every chunk has its own copies (move_literals)
        if externs_behind:  # where the compiler writes them: the assembler does not know the sizes yet
            head, text = "\n".join(preamble) + "\n" + "".join(f"\t.globl\t{g}\n" for g in sorted(globls)), text + "\n" + "\n".join(externs)
            out.append((name, head + text + "\n"))
            continue
        head = ("\n".join(preamble) + "\n" + "\n".join(externs) + "\n"
                + "".join(f"\t.globl\t{g}\n" for g in sorted(globls)))
        out.append((name, head + text + "\n"))
    return out


def object_name(func: str) -> str:
    """File name (without .o) of a function's object; no `$` (ninja syntax)."""
    n = re.sub(r"[^\w.]", "_", func)
    # overloads of a template's long name can agree in their first 120 characters: a checksum keeps their objects apart
    return n if len(n) <= 120 else f"{n[:111]}_{hashlib.sha1(func.encode()).hexdigest()[:8]}"


def outdir_for(src: str) -> str:
    """build/src/main/creature for src/main/creature.cpp"""
    return "build/" + str(Path(src).with_suffix(""))


def file_flags(src: Path) -> list[str]:
    """Extra flags for one source file, from config/cflags.txt: every line whose path
    pattern matches (fnmatch, so `src/engine/*` covers subdirectories too), in order."""
    cfg = ROOT / "config" / "cflags.txt"
    if not cfg.exists():
        return []
    try:
        rel = src.resolve().relative_to(ROOT).as_posix()
    except ValueError:
        return []
    flags = []
    for line in cfg.read_text().splitlines():
        parts = shlex.split(line, comments=True)
        if parts and fnmatch.fnmatchcase(rel, parts[0]):
            flags += parts[1:]
    return flags


def old_malloc() -> Path:
    """The preload library of tools/oldmalloc, built once into build/ (nothing binary is in git)."""
    so = ROOT / "build" / "oldmalloc.so"
    source = [ROOT / "src/lib/newlib-1.9.0/libc/stdlib/mallocr.c", ROOT / "tools/oldmalloc/oldmalloc.c", ROOT / "tools/oldmalloc/build.sh"]
    if not so.exists() or so.stat().st_mtime < max(p.stat().st_mtime for p in source):
        so.parent.mkdir(exist_ok=True)
        new = so.with_name(f"oldmalloc.{os.getpid()}.so")    # several compilers may start at once
        subprocess.run(["sh", str(source[2]), str(source[0]), str(new)], check=True)
        new.replace(so)
    return so


def ee_run(cmd: list[str], cwd: Path = ROOT):
    env = dict(os.environ, PWD=str(cwd))  # tools/ee-run gives docker -w "$PWD"
    return subprocess.run([str(ROOT / "tools" / "ee-run"), *cmd], capture_output=True, text=True, cwd=cwd, env=env)


def source_path(src: Path, cflags: list[str]):
    """(flags, directory to compile in, name to give the compiler) for a `--source-path=<prefix>` in the flags
    (config/cflags.txt): the file is compiled as <prefix><file name>, from a directory where that path leads
    to it, so __FILE__ is the original build's ("../ui/libxml/encoding.c" in the game's libxml2) and so is what
    the compiler allocates for the name. Relative -I/-include paths are made absolute."""
    prefixes = [f.split("=", 1)[1] for f in cflags if f.startswith("--source-path=")]
    flags = [f for f in cflags if not f.startswith("--source-path=")]
    if not prefixes:
        return flags, ROOT, str(src)
    prefix = prefixes[-1]
    want = (ROOT / src).resolve().parent if not src.is_absolute() else src.resolve().parent
    # one directory per prefix and source directory: an experimental copy can't repoint the build's link
    key = hashlib.sha1(str(want).encode()).hexdigest()[:8]
    base = ROOT / "build" / "source-path" / (re.sub(r"\W", "_", prefix) + key)
    # as deep as the prefix climbs ("../../../../../../src/newlib/libc/stdio/"); one level is plain "cc", which
    # libxml2's "../ui/libxml/" was matched with (with -g the directory is part of what the compiler allocates)
    ups = len(re.match(r"(?:\.\./)*", prefix).group(0)) // 3
    cwd = base / "cc"
    for i in range(1, ups):
        cwd = cwd / f"d{i}"
    link = Path(os.path.normpath(cwd / prefix))
    cwd.mkdir(parents=True, exist_ok=True)
    link.parent.mkdir(parents=True, exist_ok=True)
    if not (link.is_symlink() and Path(os.readlink(link)) == want):
        tmp = link.with_name(f"{link.name}.{os.urandom(6).hex()}")  # not the pid: containers share pid numbers
        tmp.symlink_to(want)
        os.replace(tmp, link)  # atomic: parallel compiles of the same directory agree
    out, absolute = [], False
    for f in flags:
        if absolute and not Path(f).is_absolute():
            f, absolute = str(ROOT / f), False
        elif f == "-include":
            absolute = True
        elif f.startswith("-I") and not Path(f[2:]).is_absolute():
            f = "-I" + str(ROOT / f[2:])
        out.append(f)
    return out, cwd, prefix + src.name


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    src, outdir = Path(sys.argv[1]), Path(sys.argv[2])
    extra = sys.argv[3:]
    # a copy of a source file (candidate service, flag audit) gets the original's flags
    flags_src = Path(os.environ["EE_FLAGS_FOR"]) if os.environ.get("EE_FLAGS_FOR") else src
    cflags = shlex.split(os.environ.get("EE_CFLAGS", DEFAULT_CFLAGS)) + file_flags(flags_src) + extra
    if os.environ.get("FAYDARK_RA"):  # register-allocation hooks (tools/regalloc): cc1plus runs under gdb
        cflags = [f"-B{ROOT}/tools/regalloc/bin/"] + cflags
    outdir.mkdir(parents=True, exist_ok=True)
    stem = re.sub(r"\W", "_", src.stem)

    s_file = outdir / f"{stem}.full.s"
    # --assembler=<compiler package>: assemble with that package's ee-as (libxml2: binutils 2.9-ee, which leaves a
    # call's delay slot empty after an instruction that uses a register loaded just before it)
    # --compiler=<compiler package>: compile with that package's ee-gcc, and assemble with its ee-as unless
    # --assembler= says otherwise (the Sony SDK libraries: ee-gcc 2.9-ee-991111, the egcs-based EE compiler)
    compilers = [f.split("=", 1)[1] for f in cflags if f.startswith("--compiler=")]
    assemblers = [f.split("=", 1)[1] for f in cflags if f.startswith("--assembler=")] or compilers[-1:]
    # --externs-behind: the sizes of the externals stand behind each function, where the compiler writes them, not in
    # front of it. An address of an unknown size is left to the linker and never put into the delay slot of a call.
    behind = "--externs-behind" in cflags
    # --old-malloc: run the compiler with an allocator that aligns to 8 bytes, as glibc's did then (tools/oldmalloc)
    preload = ["env", f"LD_PRELOAD={old_malloc()}"] if "--old-malloc" in cflags else []
    cflags = [f for f in cflags if not f.startswith(("--assembler=", "--compiler=", "--externs-behind", "--old-malloc"))]
    gcc = ROOT / "tools" / "compilers" / compilers[-1] / "bin" / "ee-gcc" if compilers else GCC
    if not gcc.exists():
        sys.exit(f"{gcc}: missing (tools/get_compiler.sh {compilers[-1]})")
    assembler = ROOT / "tools" / "compilers" / assemblers[-1] / "ee" / "bin" / "as" if assemblers else AS
    if not assembler.exists():
        sys.exit(f"{assembler}: missing (tools/get_compiler.sh {assemblers[-1]})")
    # -Wa,<option>,...: for the assembler, as gcc's own (the engine: -mips4)
    asflags = "".join(f" {o}" for f in cflags if f.startswith("-Wa,") for o in f[4:].split(","))
    cflags = [f for f in cflags if not f.startswith("-Wa,")]
    cflags, cwd, name = source_path(src, cflags)
    r = ee_run([*preload, str(gcc), *cflags, "-ffunction-sections", "-S", name, "-o", str(s_file.resolve())], cwd)
    if r.returncode != 0:
        sys.stderr.write(r.stderr)
        sys.exit(r.returncode)

    # A template instantiation or an inline function emitted out of line is in a link-once section
    # (.gnu.linkonce.t.<name>) instead of -ffunction-sections' .text.<name>: the same thing for the split.
    asm = re.sub(r"(?m)^(\s*\.section\s+)\.gnu\.linkonce\.t\.", r"\1.text.", s_file.read_text(errors="replace"))
    chunks = split_functions(asm, stem, behind)
    # gcc gives its -G to the assembler: at -G0 a float constant is built in a register (lui/ori/mtc1), not
    # loaded from .lit4 through gp (newlib's float fdlibm). The default (-G8) is the assembler's own.
    gs = [f for f in cflags if re.fullmatch(r"-G\d+", f)]
    gflag = f" -G {gs[-1][2:]}" if gs and gs[-1] != "-G8" else ""
    # objects of an earlier compile must not outlive their function: a listed function that a later edit moved,
    # renamed, deleted or fenced would otherwise keep linking from its old object (checked below)
    for old in list(outdir.glob("*.o")) + [f for f in outdir.glob("*.s") if f != s_file]:
        old.unlink()
    index = {}
    script = []
    for name, text in chunks:
        safe = object_name(name)
        cs = outdir / f"{safe}.s"
        co = outdir / f"{safe}.o"
        cs.write_text(text)
        index[name] = str(co.relative_to(ROOT)) if co.is_absolute() and ROOT in co.parents else str(co)
        script.append(f'"{assembler}" -EL -O2 -mabi=eabi{gflag}{asflags} -o "{co}" "{cs}" || exit 1')
    sh = outdir / "assemble.sh"
    sh.write_text("set -e\n" + "\n".join(script) + "\n")
    r = ee_run(["sh", str(sh)])
    if r.returncode != 0:
        sys.stderr.write(r.stderr)
        sys.exit(r.returncode)
    (outdir / "index.json").write_text(json.dumps(index, indent=1))
    lost = sorted(set(listed_from(src)) - set(index))
    # the drafts' compile (tools/match.py) declares more members, which can move a class's key function elsewhere
    if lost and "-DNONMATCHING" not in sys.argv:
        sys.exit(f"{src}: listed in config/decompiled.txt but not compiled from this file: {', '.join(lost)}\n"
                 "(moved, renamed, deleted, or inside #ifdef NONMATCHING; a class's _$_X / __tfX are emitted only where "
                 "its first non-inline virtual function is defined: see docs/decompiling.md)")


def listed_from(src: Path) -> list[str]:
    """The functions config/decompiled.txt says src compiles (none for a copy outside the tree)."""
    try:
        rel = src.resolve().relative_to(ROOT).as_posix()
    except ValueError:
        return []
    out = []
    for line in (ROOT / "config" / "decompiled.txt").read_text().splitlines():
        fields = line.split()
        if len(fields) >= 2 and not fields[0].startswith("#") and fields[1] == rel:
            out.append(fields[0])
    return out


if __name__ == "__main__":
    main()
