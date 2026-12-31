#!/usr/bin/env python3
"""Flag "fake matches": code that exists only to steer the compiler.

    tools/fakematch.py [files...]        # default: every src/**/*.cpp and .h
    tools/fakematch.py --new-since REV   # only the constructs src/ has gained since commit REV (exit 1 if any)

A match must come from source a programmer would plausibly have written. This
looks for the usual tricks outside `#ifdef NONMATCHING` blocks and exits 1 if
it finds any. It can't see every trick (see docs/decompiling.md, "Fake
matches"); it catches the mechanical ones:

  - identity / no-op inline helpers (`inline float same(float f) { return f; }`)
  - `do { ... } while (0)` wrappers, `if (0)` / `if (1)` blocks, and the same thing under a name: a block whose
    condition is a constant defined as 0 or false in the file (it never runs, but it reserves stack space)
  - `volatile` or `register` used to steer register allocation. `volatile` is accepted where it is what the
    original meant: a `(volatile T *)` cast to a hardware address (0x10000000..0x12FFFFFF: EE I/O, VU, GS)
    anywhere; any `(volatile T *)` cast in the Sony SDK (src/lib/sce: register structs, eeregs.h style); and
    the declaration of a global listed in config/volatile_globals.txt (shared with an interrupt handler or a
    thread, with the evidence there). A volatile local, or volatile on anything else, is still rejected.
  - self-assignments (`x = x;`)
  - `if (c) { X } else { X }` with identical branches, also when they are equal only after the file's own macros are
    written out
  - a store without effect: replaced or repeated by the next one, or written again further down the same straight
    line of code (no call, no jump, nothing it depends on written between)
  - `extern [const] float/double D_xxxxxxxx` for a literal-pool constant (.lit4/.lit8, 0x47FA00..0x48319C):
    it was a literal in the source (docs/decompiling.md, "Float constants are literals")
  - asm("...") / __asm__("...") symbol labels, except for retail names with no C++ spelling yet:
    compiler-local statics (`vatname.844`) and unnamed data (`trail_00780B00`)

  - `min.s` / `max.s` written as inline assembly: only in the functions the owner accepted one by one

The few constructs that retail's own instructions show were in the original are listed, with that evidence, in
tools/fakematch_exceptions.txt.
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

CHECKS = [
    (re.compile(r"\binline\b[^;{()]*\b\w+\s*\(\s*[^,()]*?\b(\w+)\s*\)\s*\{\s*return\s+(?:\(\s*\w[\w\s*&]*\)\s*)?\1\s*;\s*\}", re.S),
     "identity inline helper (exists only to change code generation)"),
    (re.compile(r"\bwhile\s*\(\s*0\s*\)"), "`while (0)` wrapper"),
    (re.compile(r"\bif\s*\(\s*[01]\s*\)"), "`if (0)` / `if (1)` block"),
    (re.compile(r"\bvolatile\b"), "`volatile` (steers code generation)"),
    (re.compile(r"\bregister\b"), "`register` (steers register allocation)"),
    (re.compile(r"\bnew_var\d*\b"), "a variable of the permuter (write the function as a person would)"),
    (re.compile(r"[+\-|^]=\s*0\s*;"), "an assignment that changes nothing"),
    # the target must start a statement, so `a.size = size;` is not `size = size;`
    (re.compile(r"(?:^|[;{}]|\belse\b|\)(?=\s))[ \t]*([A-Za-z_][\w.\[\]]*(?:->[\w.\[\]]+)*)\s*=\s*\1\s*;", re.M),
     "self-assignment"),
    # `n++; n--;` back to back (the permuter's way to shift a live range)
    # (a statement after `;`/`{`/`}`: not `while (...) p--;` followed by `p++;`)
    (re.compile(r"[;{}]\s*(?:([A-Za-z_]\w*)\s*(\+\+|--)|(\+\+|--)\s*([A-Za-z_]\w*))\s*;\s*"
                r"(?:(?:\1|\4)\s*(?!\2|\3)(?:\+\+|--)|(?!\2|\3)(?:\+\+|--)\s*(?:\1|\4))\s*;", re.M),
     "increment and decrement that cancel out"),
]
ASM_LABEL = re.compile(r'\b(?:__)?asm(?:__)?\s*\(\s*"([^"]+)"\s*\)')
# Hardware registers are volatile in the original: the Sony SDK libraries (src/lib/sce) reach them through
# `*(volatile u_int *)0x1000E000`-style casts (eeregs.h's DGET_/DPUT_ macros) or a register struct's field
# (`*(volatile u_int *)&d->chcr`). There a `volatile` inside a pointer cast is allowed; a volatile variable or
# global is still rejected.
ASM_MINMAX = re.compile(r'\b(?:__)?asm(?:__)?\s*(?:volatile\s*)?\(\s*"\s*(?:min|max)\.s\b')
# a local variable tied to a processor register by name: `register int i asm("$25");`
NAMED_REGISTER = re.compile(r'^\s*register\s+[\w\s*]+?\b\w+\s+(?:__)?asm(?:__)?\s*\(\s*"\$\d+"\s*\)\s*;')
HARDWARE_DIRS = ["src/lib/sce"]
VOLATILE_CAST = re.compile(r"\(\s*volatile\s+[\w\s]+\*\s*\)")
# a volatile cast to a fixed hardware address: EE I/O (0x1000xxxx), VU memory (0x11xxxxxx), GS privileged (0x12xxxxxx)
# (DEVICE(...): the same place, where another machine has it: src/ptrint.h)
HARDWARE_CAST = re.compile(r"\(\s*volatile\s+[\w\s]+\*\s*\)\s*\(?\s*(?:DEVICE\()?0x1[0-2][0-9A-Fa-f]{6}\b")
VOLATILE_GLOBALS = ROOT / "config" / "volatile_globals.txt"
EXCEPTIONS = ROOT / "tools" / "fakematch_exceptions.txt"


def exceptions(path: str) -> list[tuple[str, str]]:
    """(kind, source line) of the constructs in file `path` that retail shows were in the original."""
    if not EXCEPTIONS.exists():
        return []
    rows = [[x.strip() for x in line.split(" | ", 3)] for line in EXCEPTIONS.read_text().splitlines()
            if line.strip() and not line.startswith("#")]
    return [(r[1], r[2]) for r in rows if r[0] == path]


def volatile_globals() -> set[str]:
    """Globals the original declared volatile (config/volatile_globals.txt: `name  evidence`)."""
    if not VOLATILE_GLOBALS.exists():
        return set()
    return {line.split()[0] for line in VOLATILE_GLOBALS.read_text().splitlines()
            if line.strip() and not line.lstrip().startswith("#")}


def volatile_declarations(code: str, names: set[str]) -> list[tuple[int, int]]:
    """Spans of the declarations (no parentheses: not functions) that declare one of `names`."""
    spans = []
    if not names:
        return spans
    for m in re.finditer(r"(?m)^[ \t]*(?:extern\s+|static\s+)?[^;(){}#]*\bvolatile\b[^;(){}]*;", code):
        declared = set(re.findall(r"\b(\w+)\s*(?:\[[^\]]*\]\s*)*(?:=[^,;]*)?(?=[,;])", m.group(0)))
        if declared and declared <= names:
            spans.append(m.span())
    return spans
LIT_EXTERN = re.compile(r"\bextern\s+(?:const\s+)?(?:float|double)\s+D_([0-9A-Fa-f]{8})\b")
LIT_POOL = (0x47FA00, 0x48319D)
ALLOWED_LABEL = re.compile(r"(\.\d+(_[0-9A-Fa-f]{8})?|_[0-9A-Fa-f]{8})$")  # local static / unnamed data


def strip_comments(text: str) -> str:
    """Comments and strings blanked out, line numbers kept."""
    def blank(m):
        return re.sub(r"[^\n]", " ", m.group(0))
    text = re.sub(r"/\*.*?\*/", blank, text, flags=re.S)
    text = re.sub(r"//[^\n]*", blank, text)
    return text


def active_code(text: str) -> str:
    """The code outside #ifdef NONMATCHING ... #endif (blanked, line numbers kept)."""
    out, depth = [], 0
    for line in text.split("\n"):
        st = line.strip()
        if depth == 0 and re.match(r"#\s*ifdef\s+NONMATCHING\b", st):
            depth = 1
            out.append("")
            continue
        if depth:
            if re.match(r"#\s*if", st):
                depth += 1
            elif re.match(r"#\s*endif", st):
                depth -= 1
            out.append("")
            continue
        out.append(line)
    return "\n".join(out)


def dead_blocks(code: str) -> list[int]:
    """Offsets of `if (NAME)` / `if (NAME && ...)` / `while (NAME)` where the file defines NAME as a constant 0 or false."""
    zero = r"(?:0[uUlL]*|0x0+|0?\.0*f?|false)"
    names = set(re.findall(rf"\bconst\s+(?:\w+\s+)*?(\w+)\s*=\s*{zero}\s*;", code))
    names |= set(re.findall(rf"(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+\(?{zero}\)?[ \t]*$", code))
    names |= {n for body in re.findall(r"\benum\b[^{;]*\{([^}]*)\}", code) for n in re.findall(rf"\b(\w+)\s*=\s*{zero}\s*(?=,|$)", body)}
    return [m.start() for m in re.finditer(r"\b(?:if|while)\s*\(\s*(\w+)\s*(?=\)|&&)", code) if m.group(1) in names]


def identical_branches(code: str) -> list[int]:
    """Offsets of `if (...) {A} else {B}` where A and B are the same code."""
    found = []
    for m in re.finditer(r"\bif\s*\(", code):
        i, depth = m.end(), 1
        while i < len(code) and depth:  # skip the condition
            depth += {"(": 1, ")": -1}.get(code[i], 0)
            i += 1
        bodies, j = [], i
        for _ in range(2):
            k = len(code[j:]) - len(code[j:].lstrip())
            j += k
            if bodies and not code.startswith("else", j):
                break
            if bodies:
                j += 4
                j += len(code[j:]) - len(code[j:].lstrip())
            if j < len(code) and code[j] != "{":  # a single statement without braces
                m2 = re.compile(r"(?!if\b|for\b|while\b|do\b|switch\b|else\b)[^;{}]*;").match(code, j)
                if not m2:
                    break
                bodies.append(re.sub(r"\s+", "", m2.group(0)))
                j = m2.end()
                continue
            if j >= len(code):
                break
            d, s = 0, j
            while j < len(code):
                d += {"{": 1, "}": -1}.get(code[j], 0)
                j += 1
                if d == 0:
                    break
            bodies.append(re.sub(r"\s+", "", code[s + 1:j - 1]))
        if len(bodies) == 2 and bodies[0] == bodies[1] and bodies[0]:
            found.append(m.start())
    return found


def file_macros(code: str) -> dict[str, tuple[list[str] | None, str]]:
    """The macros a file defines: name -> (parameters or None, body on one line)."""
    out = {}
    for m in re.finditer(r"(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)(\(([^)]*)\))?[ \t]*((?:[^\n\\]|\\\n|\\.)*)$", code):
        params = [a.strip() for a in m[3].split(",") if a.strip()] if m[2] else None
        out[m[1]] = (params, re.sub(r"\\\n|\n", " ", m[4]).strip())
    return out


def macro_arguments(code: str, at: int) -> tuple[list[str], int] | None:
    """The arguments of a macro call whose `(` is at `at`, and the offset behind its `)`."""
    args, depth, start = [], 0, at + 1
    for j in range(at, len(code)):
        c = code[j]
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
            if depth == 0:
                return args + [code[start:j]], j + 1
        elif c == "," and depth == 1:
            args.append(code[start:j])
            start = j + 1
    return None


def expand_macros(code: str) -> str:
    """`code` with the file's own macros written out. Line numbers are kept (arguments over several lines aside)."""
    macros = file_macros(code)
    if not macros:
        return code
    code = re.sub(r"(?m)^[ \t]*#[ \t]*define(?:[^\n\\]|\\\n|\\.)*$", lambda m: re.sub(r"[^\n]", " ", m[0]), code)
    for _ in range(6):  # macros in macros
        out, i, changed = [], 0, False
        while m := re.compile(r"\b[A-Za-z_]\w*\b").search(code, i):
            out.append(code[i:m.start()])
            i = m.end()
            params, body = macros.get(m[0], (None, m[0]))
            if m[0] in macros and params is not None:
                at = i + len(code[i:]) - len(code[i:].lstrip(" \t"))
                call = macro_arguments(code, at) if code.startswith("(", at) else None
                if call is None:
                    out.append(m[0])
                    continue
                values = dict(zip(params, (a.strip() for a in call[0])))
                body = re.sub(r"\b\w+\b", lambda w: values.get(w[0], w[0]), body)
                i = call[1]
            changed |= m[0] in macros
            out.append(body)
        code = "".join(out) + code[i:]
        if not changed:
            break
    return code


STORE = re.compile(r"^\s*([A-Za-z_]\w*(?:(?:->|\.)\w+|\[\w+\])*) = ([^=;][^;]*);\s*$")


def stored_again(lines: list[str], i: int, target: str, value: str) -> bool:
    """Whether the store of line i is written again below it, with only plain stores to other places between."""
    names = set(re.findall(r"[A-Za-z_]\w*", f"{target} {value}"))
    if re.search(r"(?<![\w.>])" + re.escape(target) + r"(?!\w)", value):  # `p = p * x;` does something each time
        return False
    for line in lines[i + 1:]:
        if not line.strip():
            continue
        if line.strip() == lines[i].strip():
            return True
        n = STORE.match(line)
        if not n or "(" in n[2] or n[1] in names:
            return False
        if re.search(r"(?<![\w.>])" + re.escape(target) + r"(?!\w)", n[2]):  # read between
            return False
    return False


def repeated_stores(code: str) -> list[int]:
    """Lines (from 0) of a store without effect, a leftover of a search: `x = 1; x = 0;` in a row, or a store and the
    same one again as the first statement of the `if` block behind it."""
    lines = code.split("\n")
    out = []
    for i, line in enumerate(lines[:-2]):
        m = STORE.match(line)
        if not m or "(" in m[2] or m[1].isupper():
            continue
        before = next((x.strip() for x in reversed(lines[:i]) if x.strip()), "")
        if before and before[-1] not in ";{}:":  # the only statement of an `if` or a loop
            continue
        n = STORE.match(lines[i + 1])
        if n and n[1] == m[1] and "(" not in n[2] and not re.search(r"(?<![\w.>])" + re.escape(m[1]) + r"(?!\w)", n[2]):
            out.append(i)
        elif re.match(r"\s*if \(.*\{\s*$", lines[i + 1]) and lines[i + 2].strip() == line.strip():
            out.append(i)
        elif stored_again(lines, i, m[1], m[2]):
            out.append(i)
    return out


def check_text(text: str, label: str = "", hardware: bool = False) -> list[str]:
    raw = text
    code = active_code(strip_comments(text))
    allowed = exceptions(label.rstrip(":"))

    def excepted(kind: str, line: int) -> bool:
        """Whether this construct is listed in tools/fakematch_exceptions.txt (each entry is good for one)."""
        entry = (kind, raw.splitlines()[line - 1].strip())
        if entry not in allowed:
            return False
        allowed.remove(entry)
        return True

    named = set()       # lines whose named register is listed: one entry covers the word `register` and the asm("$n") behind it
    found = []
    casts = [m.span() for m in VOLATILE_CAST.finditer(code)] if hardware else []
    casts += [m.span() for m in HARDWARE_CAST.finditer(code)]
    casts += volatile_declarations(code, volatile_globals())
    for rx, why in CHECKS:
        for m in rx.finditer(code):
            if why.startswith("`volatile`") and any(a <= m.start() < b for a, b in casts):
                continue
            line = code.count("\n", 0, m.start()) + 1
            if why.startswith("`volatile`") and excepted("volatile", line):
                continue
            if why.startswith("`while (0)`") and excepted("while (0)", line):
                continue
            if why.startswith("identity inline") and excepted("identity inline", line):
                continue
            if why.startswith("`register`") and NAMED_REGISTER.match(raw.splitlines()[line - 1]) and excepted("named register", line):
                named.add(line)
                continue
            found.append(f"{label}{line}: {why}: {raw.splitlines()[line - 1].strip()[:100]}")
    for m in LIT_EXTERN.finditer(code):
        if LIT_POOL[0] <= int(m.group(1), 16) < LIT_POOL[1]:
            line = code.count("\n", 0, m.start()) + 1
            found.append(f"{label}{line}: literal-pool constant declared as a variable (write the literal): "
                         f"{raw.splitlines()[line - 1].strip()[:100]}")
    expanded = expand_macros(code)
    branch_lines = {c.count("\n", 0, pos) + 1 for c in (code, expanded) for pos in identical_branches(c)}
    for line in sorted(branch_lines):
        if excepted("identical branches", line):
            continue
        found.append(f"{label}{line}: if/else with identical branches: {raw.splitlines()[line - 1].strip()[:100]}")
    for at in repeated_stores(code):
        if not excepted("repeated store", at + 1):
            found.append(f"{label}{at + 1}: store without effect (the next one replaces or repeats it): {raw.splitlines()[at].strip()[:100]}")
    for pos in dead_blocks(code):
        line = code.count("\n", 0, pos) + 1
        if excepted("dead block", line):
            continue
        found.append(f"{label}{line}: block under a constant that is always false: {raw.splitlines()[line - 1].strip()[:100]}")
    no_comments = active_code(re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group(0)), raw, flags=re.S))
    for m in ASM_MINMAX.finditer(no_comments):
        line = no_comments.count("\n", 0, m.start()) + 1
        if not excepted("asm min/max", line):
            found.append(f"{label}{line}: min.s/max.s as inline assembly (needs the owner's agreement for each function): "
                         f"{raw.splitlines()[line - 1].strip()[:100]}")
    for m in ASM_LABEL.finditer(no_comments):  # (the label is a string, so it's searched before strings are blanked)
        if not ALLOWED_LABEL.search(m.group(1)) and not m.group(1).startswith("."):  # .set: an assembler directive
            line = no_comments.count("\n", 0, m.start()) + 1
            if line in named:
                continue
            found.append(f"{label}{line}: asm(\"{m.group(1)}\") label for a symbol that has a C++ spelling "
                         "(class static member, method...): declare it properly")
    return found


VENDORED = ["src/lib/zlib", "src/lib/libtomcrypt-old", "src/lib/gsm-1.0", "src/lib/libtomcrypt-0.75", "src/lib/ssleay-0.9.1b", "src/lib/libxml2", "src/lib/newlib-1.9.0", "src/lib/newlib-1.8.2", "src/lib/newlib-1.10.0", "src/lib/newlib-2000-10", "src/lib/libio-2.95.3", "src/lib/libstdc++-2.95.3", "src/lib/gcc-20001003"]  # unmodified upstream library sources (see their README.md)


def without_line(hit: str) -> str:
    """`path:12: why: code` -> `path: why: code`, to compare hits across revisions."""
    return re.sub(r"^([^:]+):\d+:", r"\1:", hit)


def new_since(rev: str) -> None:
    """Constructs that src/ has now and did not have at `rev` (moved lines don't count, added copies do)."""
    import subprocess
    from collections import Counter
    now, before = Counter(), Counter()
    for f in source_files([]):
        rel = f.resolve().relative_to(ROOT)
        hardware = any(f.resolve().is_relative_to(ROOT / d) for d in HARDWARE_DIRS)
        now.update(without_line(h) for h in check_text(f.read_text(errors="replace"), f"{rel}:", hardware))
        old = subprocess.run(["git", "show", f"{rev}:{rel}"], cwd=ROOT, capture_output=True, text=True, errors="replace")
        if old.returncode == 0:
            before.update(without_line(h) for h in check_text(old.stdout, f"{rel}:", hardware))
    added = now - before
    for hit in sorted(added.elements()):
        print(hit)
    if added:
        print(f"{sum(added.values())} new fake-match construct(s) since {rev}: rewrite them as plain code, or put the "
              "function back in #ifdef NONMATCHING with a `// FAKEMATCH: ...` note and take it out of "
              "config/decompiled.txt (see docs/decompiling.md).")
        sys.exit(1)
    print(f"no new fake-match constructs since {rev}")


def source_files(args):
    files = [Path(a) for a in args] or sorted(p for p in (ROOT / "src").rglob("*") if p.suffix in (".cpp", ".h", ".c")
                                                  and "perm" not in p.relative_to(ROOT / "src").parts)  # src/perm: permuter hints
    # vendored library sources are the original authors' code, not decompiled: their `register` and the like are
    # what the original build compiled
    return [f for f in files if not any(f.resolve().is_relative_to(ROOT / v) for v in VENDORED)]


def main():
    if len(sys.argv) == 3 and sys.argv[1] == "--new-since":
        new_since(sys.argv[2])
        return
    files = source_files(sys.argv[1:])
    found = []
    for f in files:
        rel = f.resolve().relative_to(ROOT) if f.resolve().is_relative_to(ROOT) else f
        hardware = any(f.resolve().is_relative_to(ROOT / d) for d in HARDWARE_DIRS)
        found += check_text(f.read_text(errors="replace"), f"{rel}:", hardware)
    for x in found:
        print(x)
    if found:
        print(f"{len(found)} fake-match construct(s): rewrite them as plain code, or keep the function in "
              "#ifdef NONMATCHING with a `// FAKEMATCH: ...` note (see docs/decompiling.md).")
        sys.exit(1)
    print("no fake-match constructs found")


if __name__ == "__main__":
    main()
