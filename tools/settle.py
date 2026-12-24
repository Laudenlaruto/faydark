#!/usr/bin/env python3
"""tools/settle.py <file of src/main> <mangled function> [jobs]: a matched function whose code depends on the text before a name (tools/fragile.py) came out
different; move the declaration of one of the globals it uses to a spot where it matches in every layout tried. Prints the spots, best first."""
import sys, re, subprocess, shlex, os, tempfile, shutil; sys.path.insert(0, str(__import__("pathlib").Path(__file__).resolve().parent)); import rewrites as rw, eecc, match; from gcc2_demangle import demangle; from pathlib import Path; from multiprocessing import Pool
f, FN = sys.argv[1:3]; t0 = Path("src/main/" + f).read_text(errors="surrogateescape"); nm = demangle(FN).pretty.split("(")[0]
m = [x for x in re.finditer(rf"(?m)^(?:[\w:*& ]+[ *&])?{re.escape(nm)}\([^;{{]*\)[^;{{]*\n\{{\n", t0)][-1]; body = t0[m.start():t0.index("\n}\n", m.start())]
D = [d for d in re.finditer(r"(?m)^extern (?!\")[^\n;(]*?\b(\w+)(?:\[[^\n;]*\])*(?: asm\([^)]*\))?;[^\n]*\n", t0) if d.start() < m.start() and re.search(rf"\b{d[1]}\b", body)]
S = [("as it is", t0)]
for d in D:
    t = t0[:d.start()] + t0[d.end():]; u = re.search(rf"\b{d[1]}\b", t); u = u.start() if u else m.start(); n = 0
    for s in re.finditer(r"(?m)^(?:#include [^\n]*|\})\n", t[:u]):
        if t[s.end():s.end() + 6] == "#endif" or t.rfind("#ifdef", 0, s.start()) > t.rfind("#endif", 0, s.start()): continue
        S.append((f"{d[1]} after line {t.count(chr(10), 0, s.end())}: {s[0].strip()[:30]}", t[:s.end()] + d[0] + t[s.end():])); n += 1
        if n > 14: break
I = [x for x in re.finditer(r"(?m)^#include [^\n]*\n", t0) if x.start() < t0.index("\n{\n")]; B = [x[0] for x in I]
if len(B) > 1 and t0[I[0].start():I[-1].end()].count("#") == len(B):
    for i in range(len(B)):
        for j in range(len(B)):
            if i != j and (j == 0 or j == len(B) - 1 or abs(i - j) == 1): L = B[:]; x = L.pop(i); L.insert(j, x); S.append((f"{x.strip()} at place {j + 1}", t0[:I[0].start()] + "".join(L) + t0[I[-1].end():]))
def one(j):
    k, n = j; d = Path(tempfile.mkdtemp(prefix="p", dir="build")); w = d / "src/main"; w.mkdir(parents=True)
    for h in Path("src/main").glob("*.h"): os.symlink(h.resolve(), w / h.name)
    (w / f).write_text(S[k][1], errors="surrogateescape"); F = rw.Fn.__new__(rw.Fn); F.tmp = d; F.fn = FN; pad = ["-include", str((Path("build/settle") / f"pad{n}.h").resolve())] if n else []
    r = subprocess.run([str(eecc.GCC), *shlex.split(eecc.DEFAULT_CFLAGS), *pad, "-ffunction-sections", "-S", f"src/main/{f}", "-o", "x.s"], capture_output=True, text=True, errors="replace", cwd=d)
    try:
        if r.returncode: return k, n, None
        o = match.elf_syms(match.ORIG)[FN]; q = rw.retail_code(match.disasm(match.ORIG, o[0], o[1])); return k, n, rw.rate(q, F.code((d / "x.s").read_text(errors="surrogateescape").replace("trunc.w.s", "cvt.w.s"))) - 1.5 * len(q)
    finally: shutil.rmtree(d, ignore_errors=True)
if __name__ == "__main__":
    P = [0, 1, 3, 5, 8]; Path("build/settle").mkdir(parents=True, exist_ok=True)
    for n in P[1:]: (Path("build/settle") / f"pad{n}.h").write_text("".join(f"extern int fragile_pad_{i}_{'x' * (5 * n)};\n" for i in range(n * n)))
    print("globals", [d[1] for d in D], "spots", len(S))
    with Pool(int(sys.argv[3]) if len(sys.argv) > 3 else 9) as p: R = p.map(one, [(k, n) for k in range(len(S)) for n in P], chunksize=1)
    G = sorted(range(len(S)), key=lambda k: (-sum(x[2] is not None and x[2] >= -0.01 for x in R if x[0] == k), k))
    for k in G[:8]: print([x[2] for x in R if x[0] == k], S[k][0])
    b = G[0]; v = [x[2] for x in R if x[0] == b]
    if b and v[0] is not None and v[0] >= -0.01: Path("build/settle/settled.cpp").write_text(S[b][1], errors="surrogateescape"); print("written build/settle/settled.cpp:", S[b][0])
