#!/usr/bin/env python3
"""Reduce a permuter match to the smallest change that still matches, and say
whether that change is plain code or a fake match.

    tools/minimize_perm.py <src file> <mangled> [build/permute/<mangled>/output-N]

The permuter's winners are full of noise (renamed temporaries, `x++; x--;`,
redundant copies). This takes a winner (score 0), checks it with the real build
flags (the permuter compiles with -fpermissive, the build doesn't), then undoes
its edits one hunk at a time against the starting draft, keeping an undo whenever
the function still matches. What remains is the edit the match needs.

Without a score-0 output it reduces the best one instead, keeping its aligned score
(tools/match.py): an improvement, not a match (status improved-clean / improved-fake).

Writes build/permute/<mangled>/MINIMAL.cpp (the function) and MINIMAL.json:
  status  clean       the minimal change is plain code: apply it
          fake        it needs a fake-match construct (tools/fakematch.py says which)
          permissive  the winner only compiles with the permuter's -fpermissive
          lost        the winner doesn't match in the real build at all
"""

from __future__ import annotations

import difflib
import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import permute_cxx  # noqa: E402
from fakematch import check_text  # noqa: E402
from gcc2_demangle import demangle  # noqa: E402
from permute import extract_function  # noqa: E402

PY = str(ROOT / ".venv" / "bin" / "python")


def func_name(perm_dir: Path) -> str:
    m = re.search(r'func_name\s*=\s*"([^"]+)"', (perm_dir / "settings.toml").read_text())
    return m.group(1)


def body_end(text: str, open_brace: int) -> int:
    """Index just after the `}` matching text[open_brace] (skips strings, chars and
    comments), plus its newline; works for one-line functions too."""
    depth, i, n = 0, open_brace, len(text)
    while i < n:
        c = text[i]
        if c in "\"'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            i = j
        elif text.startswith("//", i):
            i = text.find("\n", i)
            i = n if i < 0 else i
            continue
        elif text.startswith("/*", i):
            i = text.find("*/", i) + 1 or n
        elif c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return i + 2 if text[i + 1:i + 2] == "\n" else i + 1
        i += 1
    return n


def extract(text: str, cname: str) -> str | None:
    """The function definition named cname (permuter C spelling) from a permuter source."""
    m = re.search(rf"^[\w:*&<> \t]*\b{re.escape(cname)}\s*\([^;{{]*\)\s*\{{", text, re.M)
    if not m:
        return None
    return text[m.start():body_end(text, m.end() - 1)].rstrip("\n")


CONST_METHOD = None  # `Class::name` of a const method: tools/permute.py drops its `) const` for the C parser


def to_cpp(c: str) -> str:
    c = permute_cxx.to_cpp(c)
    return permute_cxx.restore_const(c, CONST_METHOD) if CONST_METHOD else c


TOKEN = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_]\w*|0[xX][0-9a-fA-F]+[uUlL]*|\d+\.?\d*(?:[eE][+-]?\d+)?[fFuUlL]*'
                   r'|->|\+\+|--|<<=?|>>=?|[<>=!]=|&&|\|\||[-+*/%&|^]=|::|\S')


def normalize(code: str) -> list[str]:
    """One statement per line, tokens single-spaced: the draft and the permuter's
    reformatted output become comparable statement by statement."""
    code = re.sub(r"//[^\n]*|/\*.*?\*/", " ", code, flags=re.S)
    lines, cur, depth = [], [], 0
    for tok in TOKEN.findall(code):
        cur.append(tok)
        if tok == "(":
            depth += 1
        elif tok == ")":
            depth -= 1
        elif depth == 0 and tok in (";", "{", "}"):
            lines.append(" ".join(cur))
            cur = []
    if cur:
        lines.append(" ".join(cur))
    return lines


def best_output(perm_dir: Path) -> tuple[Path | None, int | None]:
    """(output dir, score) with the lowest permuter score."""
    best, best_score = None, None
    for s in perm_dir.glob("output-*/score.txt"):
        try:
            score = int(s.read_text().split()[0])
        except (ValueError, IndexError):
            continue
        if best_score is None or score < best_score:
            best, best_score = s.parent, score
    return best, best_score


class Checker:
    """Puts a function body into the real source file and asks tools/match.py."""

    def __init__(self, src: Path, mangled: str, qual: str):
        self.src, self.mangled = src, mangled
        text = src.read_text(errors="replace")
        text = re.sub(r'#include "([^"]+)"', lambda m: f'#include "{(src.parent / m.group(1)).resolve()}"', text)
        # the definition tools/permute.py took (const methods; among overloads, the one with the symbol's arguments)
        self.original = extract_function(text, qual, getattr(demangle(mangled), "args", None))
        start = text.index(self.original)
        self.before, self.after = text[:start], text[start + len(self.original):]
        self.work = ROOT / "build" / "minimize"
        self.work.mkdir(parents=True, exist_ok=True)
        self.calls = 0

    def score(self, body: str) -> tuple[int, int] | None:
        """(aligned, total) of the function with this body; (1, 1) when it matches; None if it doesn't compile."""
        self.calls += 1
        path = self.work / f"{self.src.stem}__min{self.src.suffix}"
        path.write_text(self.before + body.rstrip() + "\n" + self.after)
        r = subprocess.run([PY, "tools/match.py", str(path), self.mangled], cwd=ROOT, capture_output=True, text=True,
                           env=dict(os.environ, EE_FLAGS_FOR=str(self.src.resolve())))
        if re.search(r"^OK ", r.stdout, re.M):
            return (1, 1)
        m = re.search(r"aligned (\d+)/(\d+)", r.stdout)
        return (int(m.group(1)), int(m.group(2))) if m else None

    def matches(self, body: str) -> bool:
        return self.score(body) == (1, 1)


def minimize(base: list[str], win: list[str], ok) -> list[str]:
    """Undo differing hunks of `win` back to `base` while `ok` holds: single hunks
    first, then pairs (a wrapper's opening and closing lines only go together)."""
    cur = list(win)

    def hunks():
        sm = difflib.SequenceMatcher(None, base, cur, autojunk=False)
        return [op for op in sm.get_opcodes() if op[0] != "equal"]

    def undo(selected):
        out, pos = [], 0
        for tag, i1, i2, j1, j2 in sorted(selected, key=lambda h: h[3]):
            out += cur[pos:j1] + base[i1:i2]
            pos = j2
        return out + cur[pos:]

    while True:
        hs = hunks()
        trial = next((t for h in hs for t in [undo([h])] if ok("\n".join(t))), None)
        if trial is None and len(hs) <= 24:
            trial = next((t for x in range(len(hs)) for y in range(x + 1, len(hs))
                          for t in [undo([hs[x], hs[y]])] if ok("\n".join(t))), None)
        if trial is None:
            return cur
        cur = trial


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    src, mangled = Path(sys.argv[1]), sys.argv[2]
    perm = ROOT / "build" / "permute" / mangled
    out, perm_score = (Path(sys.argv[3]), None) if len(sys.argv) > 3 else best_output(perm)
    if out is None:
        sys.exit("no permuter output in " + str(perm))
    cname = func_name(perm)
    base = extract((perm / "base.c").read_text(), cname)
    win = extract((out / "source.c").read_text(), cname)
    if not base or not win:
        sys.exit("could not find the function in base.c / the output")
    d = demangle(mangled)
    global CONST_METHOD
    CONST_METHOD = f"{d.cls}::{d.name}" if getattr(d, "const", False) else None
    checker = Checker(src, mangled, permute_cxx.to_cpp(cname))
    # base.c of a draft with PERM_ hints (src/perm/) holds the macros, which do not compile: start from the draft itself
    base = checker.original if "PERM_" in base else to_cpp(base)
    win = to_cpp(win)
    base_lines, win_lines = normalize(base), normalize(win)

    result = {"function": mangled, "output": str(out.relative_to(ROOT)), "status": None}
    if perm_score not in (0, None):
        # an improvement, not a match: keep the winner's aligned score while undoing edits
        start, target = checker.score("\n".join(base_lines)), checker.score("\n".join(win_lines))
        if not target or not start or target[0] / target[1] <= start[0] / start[1]:
            result["status"] = "no_gain"
            result["detail"] = f"draft {start}, permuter best {target} in the real build"
        else:
            keep = lambda body: (lambda s: s is not None and s[0] / s[1] >= target[0] / target[1])(checker.score(body))
            minimal = minimize(base_lines, win_lines, keep)
            body = "\n".join(minimal)
            fakes = check_text(body, "line ")
            result.update(status="improved-fake" if fakes else "improved-clean", fake_constructs=fakes,
                          before=f"{start[0]}/{start[1]}", after=f"{target[0]}/{target[1]}",
                          diff="\n".join(difflib.unified_diff(base_lines, minimal, "draft", "minimal",
                                                               lineterm="", n=1)))
            (perm / "MINIMAL.cpp").write_text(body + "\n")
    elif not checker.matches(win):
        # does it only compile with the permuter's -fpermissive?
        path = checker.work / f"{src.stem}__min{src.suffix}"
        r = subprocess.run([PY, "tools/match.py", str(path), mangled], cwd=ROOT, capture_output=True, text=True,
                           env=dict(os.environ, EE_FLAGS_FOR=str(src.resolve())))
        result["status"] = "permissive" if r.returncode != 0 else "lost"
        errs = [l for l in r.stderr.splitlines() if "error" in l.lower() or ": " in l]
        result["detail"] = " | ".join(errs[-2:])[:300]
    else:
        minimal = minimize(base_lines, win_lines, checker.matches)
        body = "\n".join(minimal)
        fakes = check_text(body, "line ")
        result["status"] = "fake" if fakes else "clean"
        result["fake_constructs"] = fakes
        result["diff"] = "\n".join(difflib.unified_diff(base_lines, minimal, "draft", "minimal", lineterm="", n=1))
        (perm / "MINIMAL.cpp").write_text(body + "\n")
    result["compiles"] = checker.calls
    (perm / "MINIMAL.json").write_text(json.dumps(result, indent=1))
    print(f"{mangled}: {result['status']} ({checker.calls} compiles)"
          + (f", aligned {result['before']} -> {result['after']}" if result.get("before") else ""))
    if result.get("diff"):
        print(result["diff"])
    for f in result.get("fake_constructs", []):
        print("  fake:", f)
    if result.get("detail"):
        print("  ", result["detail"])


if __name__ == "__main__":
    main()
