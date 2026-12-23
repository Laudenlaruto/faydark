#!/usr/bin/env python3
"""tools/chainsearch.py [-j N] [-t secs] <file> <Class::func(args)> [body file]

For a function whose stores of constants are in the wrong order: takes each run of `x = 1; y = z = 0;` statements apart and
puts it together again at random, the stores of one value as chains (x = y = z = 0) in the order retail has them, separately
or mixed; prints the body when retail's code comes out."""
import argparse, random, re, sys, time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import rewrites as rw                                                                           # noqa: E402
LINE = re.compile(rf"^( *)((?:{rw.LV} = )+)(-?[\d.]+f?|0x[0-9A-Fa-f]+|[a-z]\w*);$")
PLAIN = re.compile(r"^ *[A-Za-z_][\w.\->\[\]]* (?:[-+|&*]?=) [^;()]+;$")
def runs(L):
    """[start, end) of the stretches of plain assignments with two or more stores of constants in them"""
    i = 0
    while i < len(L):
        j = i
        while j < len(L) and PLAIN.match(L[j]): j += 1
        if sum(len(re.findall(" = ", L[k])) for k in range(i, j) if LINE.match(L[k])) >= 2: yield i, j
        i = max(j, i) + 1
def rebuild(S, rank, r):
    """one stretch, put together again"""
    g, other = {}, []
    for l in S:
        m = LINE.match(l)
        if m: g.setdefault((m[1], m[3]), []).extend(m[2].split(" = ")[:-1])
        else: other.append(l)
    out = other[:]
    for (ind, v), names in g.items():
        names = list(dict.fromkeys(names)); q = sorted(names, key=lambda x: rank.get(re.sub(r"\W.*", "", x), 99)) if r.random() < .6 else random.Random(r.random()).sample(names, len(names))
        c, parts = r.choice((1, 2, 3, 99, 99)), []
        while q: k = r.randint(1, max(c, 1)) if c < 99 else 99; parts.append(ind + " = ".join(q[:k][::-1]) + f" = {v};"); q = q[k:]
        at = 0
        for p in parts: at = r.randint(at, len(out)); out.insert(at, p); at += 1
    return out
def search(f, n, body=None, t=40, j=8):
    names = {v: k for k, v in rw.addresses().items() if v}; end = time.time() + t; stop = []
    def job(k):
        F = rw.Fn(f, n); r = random.Random(k); b = body or F.start; rank = {}
        for x in F.want:
            if x.startswith("s") and x.at in names: rank.setdefault(names[x.at], len(rank))
        best = (F.score(b), b); first = best[0]; L0 = b.split("\n"); c = 0
        while time.time() < end and not stop and best[0] < F.top:
            L = (best[1] if r.random() < .6 else b).split("\n"); R = list(runs(L))
            if not R: break
            for i, e in reversed(r.sample(R, 1) if r.random() < .7 else R): L[i:e] = rebuild(L[i:e], rank, r)
            x = "\n".join(L); v = F.score(x); c += 1
            if v > best[0]: best = (v, x)
        if best[0] >= F.top: stop.append(1)
        top, d = F.top, F.k; F.close(); return best[0], first, top, best[1], c, d
    with ThreadPoolExecutor(j) as ex: R = sorted(ex.map(job, range(j)), key=lambda r: -r[0])
    return R[0][:4] + (sum(r[4] for r in R), R[0][5])
def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); ap.add_argument("-j", type=int, default=8); ap.add_argument("-t", type=float, default=40); ap.add_argument("file"); ap.add_argument("name"); ap.add_argument("body", nargs="?"); a = ap.parse_args(); b = None
    if a.body: L = Path(a.body).read_text(errors="surrogateescape").split("\n"); b = "\n".join(L[next(i for i, l in enumerate(L) if " tries" in l) + 1:]).rstrip("\n")
    v, first, top, x, n, d = search(a.file, a.name, b, a.t, a.j); print(f"{a.name} {first:.1f} -> {v:.1f} of {top:.1f}, {n} tries{': ALL INSTRUCTIONS' if v >= top else ''} def {d}"); print(x)
if __name__ == "__main__": main()
