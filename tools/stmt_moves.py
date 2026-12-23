#!/usr/bin/env python3
"""Move independent statements of a near-miss draft and keep what brings it closer to retail.

    tools/stmt_moves.py [-j 12] [-t 50] <src/main/file.cpp> <demangled name, or its start> [--write]

GCC's scheduler breaks ties by source order, so a draft whose only difference is the order of a few stores is often one
or two statements away. Every simple statement (`a = b;`) is tried at every place of its own straight-line run that it
can reach without crossing a call or a statement that reads or writes what it does; the best move is kept and the search
starts again. The result is the same program in another order: read it, and keep it only if it still reads naturally.
"""
import argparse, os, re, shutil, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent if Path(__file__).resolve().parent.name == "tools" else Path.cwd()
SIMPLE = re.compile(r"^(?:\w[\w:]*(?: \*?|\* ?))?([\w.\->\[\]*()& ]+?) ([|&+\-*/]?=) ([^=].*);\s*(?://.*)?$")
def names(s): return set(re.findall(r"[A-Za-z_]\w*(?:(?:->|\.)\w+)*(?:\[\w+\])?", s))
def info(line):
    """(reads, writes, is a barrier) of one statement line."""
    s = re.sub(r"//.*", "", line).strip()
    if not s or re.match(r"(if|for|while|do|switch|case|default|return|else|goto|break|continue|#|\}|\{)", s) or not s.endswith(";"): return None
    m = SIMPLE.match(s); call = re.search(r"\b(?!sizeof|int|float|short|char|unsigned)[A-Za-z_]\w*\s*\(", re.sub(r"\([\w ]+\*?\)", "", s))
    if not m or call: return (names(s), names(s), True)
    w = re.sub(r"^\w[\w ]*\*? ", "", m[1]) if re.match(r"^\w+ \**\w+$", m[1]) else m[1]
    return (names(m[3]) | (names(m[1]) if m[2] != "=" else set()), {w.strip("* ")}, False)
def clash(a, b):
    if a[2] or b[2]: return True
    root = lambda x: re.split(r"->|\.|\[", x)[0]
    for x in a[1]:
        if any(x == y or y.startswith((x + ".", x + "->", x + "[")) or x.startswith((y + ".", y + "->", y + "[")) for y in b[0] | b[1]): return True
        if re.fullmatch(r"\w+", x) and any(root(y) == x for y in b[0] | b[1]): return True
    return any(x == y or x.startswith((y + ".", y + "->", y + "[")) or y.startswith((x + ".", x + "->")) for y in b[1] for x in a[0])
def moves(lines):
    I = [info(l) for l in lines]
    for i, a in enumerate(I):
        if a is None or a[2]: continue
        ind = len(lines[i]) - len(lines[i].lstrip())
        for step in (-1, 1):
            j = i + step
            while 0 <= j < len(lines) and I[j] is not None and len(lines[j]) - len(lines[j].lstrip()) == ind and not clash(a, I[j]):
                if not (step == 1 and j == i + 1):           # the same swap is found from the other statement
                    new = lines[:i] + lines[i + 1:]; new.insert(j, lines[i]); yield new
                j += step
def main():
    ap = argparse.ArgumentParser(); ap.add_argument("-j", type=int, default=12); ap.add_argument("-t", type=float, default=50)
    ap.add_argument("file"); ap.add_argument("name"); ap.add_argument("--write", action="store_true"); a = ap.parse_args()
    src = Path(a.file); text = src.read_text(errors="surrogateescape"); short = a.name.split("(")[0]
    d = re.search(rf"(?m)^(?:[\w:*& ]+[ *&])?{re.escape(short)}\([^;{{]*?\)[^;{{]*\n\{{\n", text)
    ds = [m for m in re.finditer(rf"(?m)^(?:[\w:*& ]+[ *&])?{re.escape(short)}\([^;{{]*?\)[^;{{]*\n\{{\n", text)]
    k = int(os.environ.get("NTH", "0")); d = ds[k]; e = text.index("\n}\n", d.end() - 1); best = text[d.end():e].split("\n"); n = 0; t0 = time.time(); seen = set()
    # nothing after the function can change its code: leave it out, to compile faster
    tail = "\n}\n" + ("#endif\n" if text.rfind("#ifdef NONMATCHING", 0, d.start()) > text.rfind("#endif", 0, d.start()) else "")
    def score(body):
        nonlocal n
        n += 1; stem = src.stem[:-3] + "%03d" % (n % 1000); p = src.with_name(stem + src.suffix)
        p.write_text(text[:d.end()] + "\n".join(body) + tail, errors="surrogateescape")
        try: r = subprocess.run([sys.executable, str(ROOT / "tools/match.py"), str(p)], capture_output=True, text=True, cwd=ROOT).stdout
        finally:
            p.unlink(missing_ok=True)
            for q in (ROOT / "build/match").glob(stem + "*"): shutil.rmtree(q) if q.is_dir() else q.unlink()
        if any(l.startswith("OK " + a.name) for l in r.splitlines()): return (10**6, 0)
        for l in r.splitlines():
            if l.startswith("-- " + a.name):
                if "code identical" in l: return (10**5, 0)
                i, g = re.search(r"(\d+)/\d+ instructions identical", l), re.search(r"aligned (\d+)/", l)
                return (int(g[1]) if g else 0, int(i[1]) if i else 0)
        return (-1, 0)
    top = score(best); print(a.name, "start: aligned %d, identical %d" % top, flush=True)
    with ThreadPoolExecutor(a.j) as ex:
        while top[0] < 10**5 and time.time() - t0 < a.t:
            c = [m for m in moves(best) if tuple(m) not in seen]; seen.update(map(tuple, c))
            if not c: break
            def timed(b): return score(b) if time.time() - t0 < a.t else (-1, 0)
            r = list(ex.map(timed, c)); i = max(range(len(c)), key=lambda x: r[x])
            if r[i] <= top: break
            top, best = r[i], c[i]; print("  -> aligned %d, identical %d" % top if top[0] < 10**5 else "  -> MATCH" if top[0] == 10**6 else "  -> code identical, data differs", flush=True)
    print(f"{n} tries, {time.time() - t0:.0f} s"); 
    if top[0] >= 10**5 or a.write:
        if a.write: src.write_text(text[:d.end()] + "\n".join(best) + text[e:], errors="surrogateescape")
        old = text[d.end():e].split("\n"); print("\n".join(("  * " if i < len(old) and l != old[i] else "    ") + l for i, l in enumerate(best)))
    return top[0] < 10**6
if __name__ == "__main__": sys.exit(main())
