#!/usr/bin/env python3
"""Search the statement order of a near miss, several moves at a time, at 100+ compiles a second.

    tools/order_search.py [-j 12] [-t 50] [--write] <src/main/file.cpp> <Class::function(>

tools/stmt_moves.py tries every single move and stops when none helps; an order that needs two or three moves at once is
out of its reach. This one preprocesses the file once, compiles only up to the function, compares the unlinked code with
retail (addresses left out), and random-walks over the same independent moves from a pool of the best orders seen.
The result is a candidate: check it with tools/match.py (literal values are not compared here), and keep it only if it
reads naturally.
"""
import argparse, os, random, re, shlex, shutil, subprocess, sys, tempfile, time
from concurrent.futures import ThreadPoolExecutor
from difflib import SequenceMatcher
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import eecc, match                                                                              # noqa: E402
from stmt_moves import moves                                                                    # noqa: E402
def norm(l):
    l = re.sub(r"\s+", " ", l.strip())
    l = re.sub(r"-?\w+\(gp\)", "(gp)", l); l = re.sub(r"^(jal|j|b\w*)( .*?)?(?:0x)?[0-9a-f]+ <.*>$", r"\1\2", l)
    l = re.sub(r"^lui (?!at)(\w+),.*", r"lui \1", l)
    return re.sub(r"^addiu (\w+),\1,.*", r"addiu \1,\1", l)
def main():
    ap = argparse.ArgumentParser(); ap.add_argument("-j", type=int, default=12); ap.add_argument("-t", type=float, default=50)
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--shuffle", action="store_true", help="every worker anneals from its own random order"); ap.add_argument("file"); ap.add_argument("name"); a = ap.parse_args()
    src = Path(a.file); text = src.read_text(errors="surrogateescape"); short = a.name.split("(")[0]
    d = re.search(rf"(?m)^(?:[\w:*& ]+[ *&])?{re.escape(short)}\([^;{{]*?\)[^;{{]*\n\{{\n", text); e = text.index("\n}\n", d.end() - 1)
    guard = text.rfind("#ifdef NONMATCHING", 0, d.start()) > text.rfind("#endif", 0, d.start()); start = text[d.end():e].split("\n")
    tmp = Path(tempfile.mkdtemp(prefix="order", dir=ROOT / "build")); flags = shlex.split(eecc.DEFAULT_CFLAGS)
    m1, m2 = "int order_search_begin;", "int order_search_end;"
    p = src.with_name(f"zz_{os.urandom(4).hex()}{src.suffix}")
    try:
        p.write_text(text[:d.end()] + m1 + "\n" + m2 + "\n}\n" + ("#endif\n" if guard else ""), errors="surrogateescape")
        r = subprocess.run([eecc.GCC, "-E", *flags, *(["-DNONMATCHING"] if guard else []), str(p)], capture_output=True, text=True, errors="surrogateescape")
    finally: p.unlink(missing_ok=True)
    if m1 not in r.stdout: sys.exit(r.stderr[-800:])
    head, tail = r.stdout.split(m1)[0], r.stdout.split(m2)[1]
    # macros in the body are not expanded here: only plain statements are supported
    def build(body, k):
        b = tmp / f"c{k}"; (b.with_suffix(".ii")).write_text(head + "\n".join(re.sub(r"//.*", "", l) for l in body) + tail, errors="surrogateescape")
        r = subprocess.run([eecc.GCC, "-S", *flags, "-ffunction-sections", "-o", f"{b}.s", f"{b}.ii"], capture_output=True, text=True)
        if r.returncode: return None, r.stderr
        s = Path(f"{b}.s").read_text(errors="surrogateescape").replace("trunc.w.s", "cvt.w.s"); return s, ""
    s, err = build(start, "start")
    if s is None and "end of input" in err: tail += "}\n"; s, err = build(start, "start")          # inside extern "C" { }
    if s is None: sys.exit(err[-800:])
    from gcc2_demangle import demangle
    names = re.findall(r"(?m)^\s*\.ent\s+(\S+)", s); mine = [n for n in names if demangle(n).pretty.startswith(a.name)]
    if len(mine) != 1: sys.exit(f"function not found once: {mine} in {names[-6:]}")
    fn = mine[0]; addr, size, _ = match.elf_syms(match.ORIG)[fn]; want = [norm(l) for l in match.disasm(match.ORIG, addr, size)]
    def code(s, k):
        x = s.index(f".ent\t{fn}"); y = s.index(f".end\t{fn}", x); q = tmp / f"f{k}"
        Path(f"{q}.s").write_text("\t.text\n\t.set noat\n\t.set at\n\t.globl\t" + fn + "\n\t" + s[x:y] + f".end\t{fn}\n" + "\n".join(re.findall(r"(?m)^\s*\.extern\b.*$", s)) + "\n", errors="surrogateescape")   # the sizes: what is gp-relative
        r = subprocess.run([eecc.AS, "-EL", "-G8", "-o", f"{q}.o", f"{q}.s"], capture_output=True, text=True)
        if r.returncode: return None
        r = subprocess.run([f"{match.BIN}objdump", "-d", "-m", "mips:5900", "--no-show-raw-insn", f"{q}.o"], capture_output=True, text=True)
        return [norm(l.split(":\t", 1)[1].replace("\t", " ")) for l in r.stdout.splitlines() if ":\t" in l]
    def score(got):
        if got is None: return -1
        al = sum(b.size for b in SequenceMatcher(None, want, got, autojunk=False).get_matching_blocks()); same = sum(x == y for x, y in zip(want, got))
        return al + 0.5 * same - abs(len(want) - len(got))
    top = 1.5 * len(want); got = code(s, "start"); sc = score(got)
    if got is None: sys.exit("does not assemble")
    print(f"{short}: start {sc:.1f} of {top:.1f}", flush=True)
    if sc >= top: shutil.rmtree(tmp, ignore_errors=True); print("ALL INSTRUCTIONS already"); return 0
    if not any(True for _ in moves(start)): shutil.rmtree(tmp, ignore_errors=True); print("no statement can move"); return 1
    pool = [(sc, start)]; seen = {tuple(start)}; n = 0; t0 = time.time()
    last = [t0]
    def worker(w):
        nonlocal pool, n
        rng = random.Random(time.time_ns() + w); cur, cv, still = start, sc, 10**9
        while a.shuffle and time.time() - t0 < a.t and pool[0][0] < top:
            if still > 160:                                      # a new start
                cur, cv, still = start, -1, 0
                for _ in range(60):
                    m = list(moves(cur)); cur = rng.choice(m) if m else cur
            c = cur
            for _ in range(rng.choice((1, 1, 1, 2, 2, 3))):
                m = list(moves(c)); c = rng.choice(m) if m else c
            s, _ = build(c, w); v = score(code(s, w)) if s else -1; n += 1; still += 1
            if v > pool[0][0]: print(f"  {time.time() - t0:4.0f} s  {v:.1f}", flush=True); pool = [(v, c)] + pool[:23]
            if v > cv: still = 0
            if v >= cv or rng.random() < 2.718 ** ((v - cv) / 0.8): cur, cv = c, v
        while time.time() - t0 < a.t and time.time() - last[0] < a.t / 2 and pool[0][0] < top:
            c = pool[min(int(rng.expovariate(0.35)), len(pool) - 1)][1]
            for _ in range(rng.choice((1, 1, 2, 2, 3, 4))):
                m = list(moves(c))
                if m: c = rng.choice(m)
            if tuple(c) in seen: time.sleep(0.002); continue
            seen.add(tuple(c)); s, _ = build(c, w)
            v = score(code(s, w)) if s else -1; n += 1
            if v > pool[0][0]: last[0] = time.time(); print(f"  {time.time() - t0:4.0f} s  {v:.1f}", flush=True)
            if v >= pool[-1][0] or len(pool) < 24: pool = sorted(pool + [(v, c)], key=lambda q: -q[0])[:24]
    try:
        with ThreadPoolExecutor(a.j) as ex: list(ex.map(worker, range(a.j)))
    finally: shutil.rmtree(tmp, ignore_errors=True)
    v, best = pool[0]; print(f"{n} orders in {time.time() - t0:.0f} s: {'ALL INSTRUCTIONS' if v >= top else f'best {v:.1f}'}")
    print("\n".join(("  * " if l != (start[i] if i < len(start) else None) else "    ") + l for i, l in enumerate(best)))
    if a.write and v > sc: src.write_text(text[:d.end()] + "\n".join(best) + text[e:], errors="surrogateescape")
    return v < top
if __name__ == "__main__": sys.exit(main())
