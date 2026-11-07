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
    return set(re.findall(r"(?m)^\s*([^\s=/]+)\s*=", path.read_text()))


def drop_retail_data(lines: list[str], retail: set[str]) -> list[str]:
    """Remove the definitions of named data objects the retail binary has (zlib's _dist_code,
    z_errmsg...): the disassembled data defines them at their real addresses, and references
    resolve there. Functions, jump tables and $LC literals are kept (tools/place_data.py places
    the data that goes with a function)."""
    funcs = {m.group(1) for l in lines if (m := re.match(r"\s*\.ent\s+(\S+)", l))}
    labels = {m.group(1) for l in lines if (m := re.match(r"([A-Za-z_.][\w.$]*):", l.strip()))}
    drop = (labels - funcs) & retail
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
    """A literal GCC emitted ahead of one function but that only another uses (gzdopen's "<fd:%d>", put
    before check_header) goes with the function that uses it: tools/place_data.py places a chunk's data by
    that chunk's own references, so it would otherwise not be linked at all."""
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
        if ci in users or len(users) != 1:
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
        block = [section] + body[start:end]
        del body[start:end]
        target = chunks[users[0]][1]
        k = next(k for k, l in enumerate(target) if re.match(r"\s*\.section\s+\.text\.", l))
        target[k:k] = block


def split_functions(asm: str, stem: str):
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
        globls = {name} | set(re.findall(rf"^(__lc_{stem}_\d+):", text, re.M))
        head = ("\n".join(preamble) + "\n" + "\n".join(externs) + "\n"
                + "".join(f"\t.globl\t{g}\n" for g in sorted(globls)))
        out.append((name, head + text + "\n"))
    return out


def object_name(func: str) -> str:
    """File name (without .o) of a function's object; no `$` (ninja syntax)."""
    return re.sub(r"[^\w.]", "_", func)[:120]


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


def ee_run(cmd: list[str]):
    return subprocess.run([str(ROOT / "tools" / "ee-run"), *cmd], capture_output=True, text=True, cwd=ROOT)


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
    r = ee_run([str(GCC), *cflags, "-ffunction-sections", "-S", str(src), "-o", str(s_file)])
    if r.returncode != 0:
        sys.stderr.write(r.stderr)
        sys.exit(r.returncode)

    chunks = split_functions(s_file.read_text(errors="replace"), stem)
    index = {}
    script = []
    for name, text in chunks:
        safe = object_name(name)
        cs = outdir / f"{safe}.s"
        co = outdir / f"{safe}.o"
        cs.write_text(text)
        index[name] = str(co.relative_to(ROOT)) if co.is_absolute() and ROOT in co.parents else str(co)
        script.append(f'"{AS}" -EL -O2 -mabi=eabi -o "{co}" "{cs}" || exit 1')
    sh = outdir / "assemble.sh"
    sh.write_text("set -e\n" + "\n".join(script) + "\n")
    r = ee_run(["sh", str(sh)])
    if r.returncode != 0:
        sys.stderr.write(r.stderr)
        sys.exit(r.returncode)
    (outdir / "index.json").write_text(json.dumps(index, indent=1))


if __name__ == "__main__":
    main()
