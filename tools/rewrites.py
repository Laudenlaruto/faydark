#!/usr/bin/env python3
"""Try the usual rewrites on a near miss, one at a time, and keep what brings it closer to retail.

    tools/rewrites.py [-t 40] <src/main/file.cpp> <Class::function(>

Each rewrite turns a habit of our drafts into what the original source tends to have, or back: a Point3 filled in field by
field -> its constructor or operator+; a loop that counts down -> up; do/while -> for; `?:` <-> if/else; a temporary used
once -> its expression; `x = x + y` <-> `x += y`; the operands of + and * the other way round; then single statement moves.
Prints the result: check it with tools/match.py, and keep it only if it reads naturally.
"""
import itertools, argparse, os, random, re, shlex, shutil, subprocess, sys, tempfile, time
from difflib import SequenceMatcher
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import eecc, match                                                                              # noqa: E402
from gcc2_demangle import demangle                                                              # noqa: E402
from stmt_moves import moves                                                                    # noqa: E402
VEC = "".join(l for l in (ROOT / "src/main/vec.h").read_text().splitlines(True) if l.startswith("inline"))
MORE = """inline Point3 &operator-=(Point3 &a, const Point3 &b) { a.x -= b.x; a.y -= b.y; a.z -= b.z; return a; }
inline Point3 operator*(float s, const Point3 &a) { return Point3(s * a.x, s * a.y, s * a.z); }
inline float dot(const Point3 &a, const Point3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float lengthSq(const Point3 &a) { return a.x * a.x + a.y * a.y + a.z * a.z; }
inline int maxInt(int a, int b) { return a > b ? a : b; }
inline int minInt(int a, int b) { return a < b ? a : b; }
"""
ROOTS = "inline float length3(const Point3 &a) { return sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }\n"
GP = 0x4879F0
class Ins(str):
    """an instruction without the parts of addresses; `at` is the address it uses (a global, a table, a callee), when known;
    `to` is the instruction of the function a branch goes to"""
    at = to = None
def ins(l, at=None): i = Ins(l); i.at = at; i.to = getattr(l, "to", None); return i
def norm(l):
    m = re.search(r"^(?:b\w*|j) .*?(?:0x)?([0-9a-f]+) <([^>+]+)(?:\+0x([0-9a-f]+))?>$", re.sub(r"\s+", " ", l.strip())); i = Ins(plain(l))
    if m: i.to = int(m[3], 16) // 4 if m[3] else int(m[1], 16) // 4 if int(m[1], 16) < 0x20000 else 0
    return i
def plain(l):
    l = re.sub(r"\s+", " ", l.strip()); l = re.sub(r"-?\w+\(gp\)", "(gp)", l); l = re.sub(r"^addiu (\w+),gp,.*", r"addiu \1,(gp)", l)
    l = re.sub(r"^lui (\w+),0x([1-4][0-9a-f])$", r"lui \1,%", l)                     # the upper half of an address (or a flag: the same on both sides)
    return re.sub(r"^(jal|j|b\w*)( .*?)?(?:0x)?[0-9a-f]+ <.*>$", r"\1\2", l)
def mask(l): return re.sub(r"-?(?:0x)?[0-9a-f]+(\(\w+\))?$", r"%\1", l)
def number(l): m = re.search(r"(-?(?:0x)?[0-9a-f]+)(?:\(\w+\))?$", l); return int(m[1], 0) if m else 0
def low(v): v &= 0xFFFF; return v - 0x10000 if v & 0x8000 else v
def retail_code(lines):
    """retail's instructions with the parts of addresses left out: the `lui` of an address, and what is added to it"""
    R = [re.sub(r"\s+", " ", l.strip()) for l in lines]; L = [norm(l) for l in lines]; hi = {}; out = [ins(l) for l in L]
    for i, l in enumerate(L):
        r = R[i]; op = r.split(" ")[0]; m = re.match(r"(\w+) (?:(\$?\w+),)?(?:(\w+),)?(-?\w+)?(?:\((\w+)\))?$", r)
        if op == "jal": t = re.match(r"jal (?:0x)?([0-9a-f]+)", r); out[i].at = int(t[1], 16) if t else None
        if "(gp)" in l: g = re.search(r"(-?\d+)\(gp\)$|gp,(-?\d+)$", r); out[i].at = GP + int(g[1] or g[2]) if g else None
        if op == "lui":
            d, v = r[4:].split(","); hi.pop(d, None)
            if 0x10 <= int(v, 0) <= 0x200: hi[d] = (i, int(v, 0))
            continue
        base = m and (m[5] or (m[3] if op == "addiu" else None))
        if base in hi and op != "ori":
            k, v = hi[base]; out[i] = ins(mask(l), (v << 16) + number(r)); out[k] = ins(mask(L[k]))
        q = re.match(r"addu (\w+),(\w+),(\w+)$", r)
        if q and (q[2] in hi or q[3] in hi): hi[q[1]] = hi.get(q[2]) or hi[q[3]]; continue
        d = re.match(r"(?!s[bhwdq]|swc1|b|j|mult|div)\w[\w.]* (\w+),", l)
        if d: hi.pop(d[1], None)
    return out
def addresses():
    """name -> address in retail; None for a name that several statics share"""
    if not addresses.table:
        from elftools.elf.elffile import ELFFile
        for y in ELFFile(open(match.ORIG, "rb")).get_section_by_name(".symtab").iter_symbols():
            if y.name and y["st_shndx"] != "SHN_UNDEF": addresses.table[y.name] = None if addresses.table.get(y.name, y["st_value"]) != y["st_value"] else y["st_value"]
    return addresses.table
addresses.table = {}
def our_code(obj):
    """an unlinked object's instructions, the same way: whatever has a relocation loses its immediate"""
    r = subprocess.run([f"{match.BIN}objdump", "-dr", "-z", "-m", "mips:5900", "--no-show-raw-insn", str(obj)], capture_output=True, text=True); out = []; raw = ""; his = {}; A = addresses()
    for l in r.stdout.splitlines():
        m = re.search(r"R_MIPS_(\w+)\s+(\S+)", l)
        if m:
            t, y = m.groups(); q = re.fullmatch(r"(?:\w*_)?([0-9A-F]{8})", y); at = int(q[1], 16) if q else A.get(y)
            if t == "HI16": his[y] = number(raw); out[-1] = ins(mask(out[-1]))
            elif t == "LO16": out[-1] = ins(mask(out[-1]), None if at is None else at + (his.get(y, 0) << 16) + low(number(raw)))
            elif t == "GPREL16" and at is not None: g = re.search(r"(-?\d+)\(gp\)$|gp,(-?\d+)$", raw); out[-1].at = at + int(g[1] or g[2]) if g else None
            elif t == "26": out[-1].at = at
        elif ":\t" in l: raw = re.sub(r"\s+", " ", l.split(":\t", 1)[1].strip()); out.append(ins(norm(raw)))
    return out
def misdirected(w, got):
    """branches (index in retail's code, in ours) that are the same instruction but go to different places"""
    B = SequenceMatcher(None, w, got, autojunk=False).get_matching_blocks(); M = {b.a + k: b.b + k for b in B for k in range(b.size)}
    return [(i, j) for i, j in M.items() if w[i].to is not None and got[j].to is not None and w[i].to in M and M[w[i].to] != got[j].to]
def rate(w, got):
    if got is None: return -1
    w = [ins(y, x.at) if x != y and "%" in y and mask(x) == y else x for x, y in zip(w, got)] + w[len(got):]; B = SequenceMatcher(None, w, got, autojunk=False).get_matching_blocks()
    wrong = sum(w[b.a + k].at != got[b.b + k].at for b in B for k in range(b.size) if w[b.a + k].at is not None and got[b.b + k].at is not None)
    return sum(b.size for b in B) + 0.5 * sum(x == y for x, y in zip(w, got)) - abs(len(w) - len(got)) - 0.5 * wrong - 0.5 * len(misdirected(w, got))
class Fn:
    """one function of a file, compiled by itself and scored against retail"""
    def __init__(self, file, name):
        self.src = Path(file); self.text = text = self.src.read_text(errors="surrogateescape"); short = name.split("(")[0]
        self.tmp = Path(tempfile.mkdtemp(prefix="order", dir=ROOT / "build")); self.flags = shlex.split(eecc.DEFAULT_CFLAGS); self.n = 0; self.err = ""
        for self.k, d in enumerate(re.finditer(rf"(?m)^(?:[\w:*& ]+[ *&])?{re.escape(short)}\([^;{{]*?\)[^;{{]*\n\{{\n", text)):
            if self.setup(d, name): return
        self.close(); raise ValueError(self.err or "definition not found")
    def close(self): shutil.rmtree(self.tmp, ignore_errors=True)
    def setup(self, d, name):
        text = self.text; self.a, self.e = d.end(), text.index("\n}\n", d.end() - 1); guard = text.rfind("#ifdef NONMATCHING", 0, d.start()) > text.rfind("#endif", 0, d.start())
        self.start = text[self.a:self.e]; p = self.tmp / self.src.name; m = "int rewrites_body;"
        p.write_text(text[:d.end()] + m + "\n}\n" + ("#endif\n" if guard else ""), errors="surrogateescape")
        r = subprocess.run([eecc.GCC, "-E", *self.flags, "-I", str(self.src.parent), *(["-DNONMATCHING"] if guard else []), str(p)], capture_output=True, text=True, errors="surrogateescape").stdout
        if m not in r: self.err = "does not preprocess"; return False
        self.head, self.tail = r.split(m)
        i = self.head.rindex("{"); k = self.head.rfind("\n\n", 0, i); k = max(k, self.head.rfind("\n}", 0, i) + 2, self.head.rfind(";\n", 0, self.head.rfind(name.split("(")[0], 0, i)) + 1)
        s = self.asm(self.start)
        if s is None and "end of input" in self.err: self.tail += "}\n"; s = self.asm(self.start)
        if s is None: return False
        mine = [n for n in re.findall(r"(?m)^\s*\.ent\s+(\S+)", s) if demangle(n).pretty.startswith(name)]
        if not mine: self.err = "another overload"; return False
        self.fn = mine[-1]; o = match.elf_syms(match.ORIG).get(self.fn)
        if not o: self.err = "not in retail"; return False
        self.want = retail_code(match.disasm(match.ORIG, o[0], o[1])); self.top = 1.5 * len(self.want)
        if re.search(r"\bPoint3\b", self.head):                    # vec.h and the helpers, for the rewrites that need them
            h = self.head; base = self.rate(self.code(s)); have = lambda l: re.search(re.escape(re.match(r"inline [^(]*\([^)]*\)", l)[0]) if l.startswith("inline") else "$^", h)
            for add in (VEC + MORE + ROOTS, VEC + MORE, VEC):
                self.head = h[:k] + "\n" + "".join(l for l in add.splitlines(True) if not have(l)) + h[k:]
                if self.asm(self.start) is not None and self.score(self.start) == base: self.vec = True; break
            else: self.head = h
        return True
    vec = False
    def asm(self, body):
        b = self.tmp / "c"; Path(f"{b}.ii").write_text(self.head + "\n".join(re.sub(r"//.*", "", l) for l in body.split("\n")) + self.tail, errors="surrogateescape")
        r = subprocess.run([eecc.GCC, "-S", *self.flags, "-ffunction-sections", "-o", f"{b}.s", f"{b}.ii"], capture_output=True, text=True, errors="replace")
        if r.returncode: self.err = r.stderr; return None
        return Path(f"{b}.s").read_text(errors="surrogateescape").replace("trunc.w.s", "cvt.w.s")
    def code(self, s):
        s = re.sub(r"(?m)^\s*\.section\s+\.text\.\S+.*$", "\t.text", s)         # after a jump table the code goes on in the function's own section
        fn = self.fn; x = s.index(f".ent\t{fn}\n"); y = s.index(f".end\t{fn}\n", x); q = self.tmp / "f"
        Path(f"{q}.s").write_text("\t.text\n\t.set noat\n\t.set at\n\t.globl\t" + fn + "\n\t" + s[x:y] + f".end\t{fn}\n" + "\n".join(re.findall(r"(?m)^\s*\.extern\b.*$", s)) + "\n", errors="surrogateescape")
        if subprocess.run([eecc.AS, "-EL", "-G8", "-o", f"{q}.o", f"{q}.s"], capture_output=True).returncode: return None
        return our_code(f"{q}.o")
    def rate(self, got): return rate(self.want, got)
    def score(self, body):
        self.n += 1; s = self.asm(body)
        try: return self.rate(self.code(s)) if s else -1
        except ValueError: return -1
# ---- the rewrites: each yields (label, new body)
ID = r"[A-Za-z_]\w*"; OP = r"(?:\([\w ]+\*?\))?[A-Za-z_][\w.\->]*(?:\[[\w ]+\])?(?:\([^()]*\))?|-?\d[\w.]*"
def split_args(s):
    out, d, cur = [], 0, ""
    for c in s:
        d += c in "([{"; d -= c in ")]}"
        if c == "," and d == 0: out.append(cur.strip()); cur = ""
        else: cur += c
    return out + [cur.strip()]
def uses(v, t): return len(re.findall(rf"(?<![\w.>]){re.escape(v)}\b", t))
PRIM = rf"{ID}(?:(?:\.|->){ID}|\[[^\]\n]*\])*"
def whole(parts):
    """x, y and z written out -> the Point3 expression they came from (`p.x * s + at.x`, ... -> `p * s + at`)"""
    n = [re.sub(rf"(\.|->){c}\b(?!\s*\()", r"\1@", p.strip()) for c, p in zip("xyz", parts)]; real = [q for q in n if q not in ("0", "0.0f", "0.0", "0.f")]
    if len(real) < 2: return []
    if len(set(real)) > 1:                                           # `off.y + at.y` beside `at.x + off.x`
        k = [" + ".join(sorted(q.split(" + "))) if q.count("(") == q.count(")") else q for q in real]
        if len(set(k)) > 1: return []
    if "@" not in real[0] or re.search(r"[<>=?,]", re.sub(r"->", "", real[0])): return []
    out = []
    for q in dict.fromkeys(real):
        t = re.sub(rf"({PRIM})->@", r"(*\1)", q); t = re.sub(rf"({PRIM})\.@", r"\1", t)
        if "@" in t: continue
        out.append(t); w = t.split(" + ")
        if len(w) == 2 and all(x.count("(") == x.count(")") for x in w): out.append(f"{w[1]} + {w[0]}")
    return list(dict.fromkeys(re.sub(r"^\((\*[\w.\->]+)\)$", r"\1", t) for t in out))
def ops(b):
    L = b.split("\n"); A = []
    for l in L:                                                       # v.c = v.c + e is v.c += e
        q = re.fullmatch(rf"( *)({PRIM}(?:\.|->))([xyz]) ([-+*/]?=) ([^;]+);.*", l); q = list(q.groups()) if q else None
        if q and q[3] == "=":
            r = re.fullmatch(rf"{re.escape(q[1] + q[2])} ([-+*/]) (.+)", q[4]); t = re.fullmatch(rf"([^+]+) ([+*]) {re.escape(q[1] + q[2])}", q[4])
            if r and (r[1] in "+-" and not re.search(r" [+-] ", r[2]) or r[1] in "*/" and " " not in r[2]): q += [r[1] + "=", r[2]]
            elif t: q += [t[2] + "=", t[1]]
        A.append(q)
    for i in range(len(L) - 2):
        q = A[i:i + 3]
        if not all(q) or len({(x[0], x[1]) for x in q}) != 1 or {x[2] for x in q} != set("xyz"): continue
        ind, v = q[0][:2]; lhs = v[:-1] if v.endswith(".") else "*" + v[:-2]; pre = "".join(l + "\n" for l in L[:i]); rest = "\n".join(L[i + 3:])
        for form in (3, 5):
            p = {x[2]: (x[form], x[form + 1]) if len(x) > form else (x[3], x[4]) for x in q}; op = {x[0] for x in p.values()}; d = [p[c][1] for c in "xyz"]
            if len(op) != 1: continue
            op = op.pop()
            if op in ("*=", "/=") and len(set(d)) == 1: yield f"{lhs} {op} {d[0]}", pre + f"{ind}{lhs} {op} {d[0]};\n" + rest
            elif op in ("+=", "-=", "="):
                for t in whole(d):
                    yield f"{lhs} {op} {t}", pre + f"{ind}{lhs} {op} {t};\n" + rest
                    w = v[:-1]; h = re.search(rf"(?m)^ *Point3 {re.escape(w)};[^\n]*\n", pre) if op == "=" and v.endswith(".") and re.fullmatch(ID, w) else None
                    if h and not uses(w, pre[h.end():]): yield f"Point3 {w} = {t}", pre[:h.start()] + pre[h.end():] + f"{ind}Point3 {w} = {t};\n" + rest
    for m in re.finditer(r"\bPoint3( \w+)?\(", b):                    # Point3(..) or Point3 v(..) of three like parts
        k = m.end(); depth = 1
        while k < len(b) and depth: depth += (b[k] == "(") - (b[k] == ")"); k += 1
        a = split_args(b[m.end():k - 1])
        if len(a) != 3: continue
        for t in whole(a): yield f"{(m[1] or '').strip()} {t}", b[:m.start()] + (f"Point3{m[1]} = {t}" if m[1] else t) + b[k:]
    for m in re.finditer(rf"({PRIM}(?:\.|->))x \* ({PRIM}(?:\.|->))x \+ \1y \* \2y \+ \1z \* \2z", b):
        p = [x[:-1] if x.endswith(".") else "*" + x[:-2] for x in (m[1], m[2])]
        for x in ([f"lengthSq({p[0]})"] if p[0] == p[1] else []) + [f"dot({p[0]}, {p[1]})", f"dot({p[1]}, {p[0]})"]: yield x, b[:m.start()] + x + b[m.end():]
        if p[0] == p[1] and b[:m.start()].endswith("sqrtf(") and b[m.end():].startswith(")"): yield f"length3({p[0]})", b[:m.start() - 6] + f"length3({p[0]})" + b[m.end() + 1:]
    for m in re.finditer(rf"({PRIM}|\w+) (<=?|>=?) ({PRIM}|\w+) \? (\1|\3) : (\1|\3)(?![\w.\[(])", b):
        if m[4] == m[5]: continue
        f = "minInt" if (m[2][0] == "<") == (m[4] == m[1]) else "maxInt"
        for x in (f"{f}({m[1]}, {m[3]})", f"{f}({m[3]}, {m[1]})"): yield x, b[:m.start()] + x + b[m.end():]
    for m in re.finditer(rf"(?m)^( *)if \(({PRIM}) (<=?|>=?) ({PRIM}|-?[\w.]+)\)\n? *\2 = \4;\n", b):
        f = "maxInt" if m[3][0] == "<" else "minInt"
        for x in (f"{f}({m[2]}, {m[4]})", f"{f}({m[4]}, {m[2]})"): yield x, b[:m.start()] + f"{m[1]}{m[2]} = {x};\n" + b[m.end():]
def points(b):
    for m in re.finditer(rf"(?m)^( *)({ID})(\.|->)([xyz]) = ([^;\n]+);\n(?:\1\2\3([xyz]) = ([^;\n]+);\n)(?:\1\2\3([xyz]) = ([^;\n]+);\n)", b):
        g = {m[4]: m[5], m[6]: m[7], m[8]: m[9]}
        if len(g) != 3: continue
        v, ind = m[2], m[1]; args = [g["x"], g["y"], g["z"]]; exprs = [f"Point3({', '.join(args)})"]
        r = [re.fullmatch(r"([\w.\->]+)([.]|->)" + c + r"(?: ([+\-*]) (.+))?", a) for c, a in zip("xyz", args)]
        if all(r) and len({q[1] + q[2] for q in r}) == 1:
            base = r[0][1] if r[0][2] == "." else "*" + r[0][1]; ops = {q[3] for q in r if q[3]}
            if ops <= {"+"}: exprs.append(f"{base} + Point3({', '.join(q[4] or '0.0f' for q in r)})")
            if ops <= {"-"} and ops: exprs.append(f"{base} - Point3({', '.join(q[4] or '0.0f' for q in r)})")
            if ops == {"*"} and len({q[4] for q in r}) == 1: exprs.append(f"{base} * {r[0][4]}")
            o = [re.fullmatch(r"([\w.\->]+)([.]|->)" + c, q[4] or "") for c, q in zip("xyz", r)]
            if ops and len(ops) == 1 and all(o) and len({q[1] for q in o}) == 1: exprs.append(f"{base} {next(iter(ops))} {'' if o[0][2] == '.' else '*'}{o[0][1]}")
        d = re.search(rf"(?m)^ *Point3 {v};[^\n]*\n", b[:m.start()])
        for x in exprs:
            lhs = v if m[3] == "." else "*" + v; rest = b[m.end():]
            yield f"{v} = {x[:40]}", b[:m.start()] + f"{ind}{lhs} = {x};\n" + rest
            if d and m[3] == ".":
                pre = b[:d.start()] + b[d.end():m.start()]
                if uses(v, pre[d.start():]): continue
                yield f"Point3 {v} = {x[:40]}", pre + f"{ind}Point3 {v} = {x};\n" + rest
                if x == exprs[0]: yield f"Point3 {v}(..)", pre + f"{ind}Point3 {v}({', '.join(args)});\n" + rest
                if uses(v, rest) == 1:
                    n = re.sub(rf"(?<![\w.>&]){v}\b(?![.\w])", lambda _: x, rest, count=1)
                    if n != rest: yield f"{v} in place", pre + n
def points2(b):
    for m in re.finditer(rf"(?m)^( *)Point3 ({ID})\((.*)\);\n", b):
        v = m[2]; rest = b[m.end():]; a = split_args(m[3])
        if len(a) == 3:
            if uses(v, rest) == 1:
                n = re.sub(rf"(?<![\w.>&]){v}\b(?![.\w])", lambda _: f"Point3({m[3]})", rest, count=1)
                if n != rest: yield f"{v} in place", b[:m.start()] + n
            yield f"{v} = Point3()", b[:m.start()] + f"{m[1]}Point3 {v} = Point3({m[3]});\n" + rest
            yield f"{v} by field", b[:m.start()] + f"{m[1]}Point3 {v};\n" + "".join(f"{m[1]}{v}.{c} = {x};\n" for c, x in zip("xyz", a)) + rest
    for m in re.finditer(rf"(?m)^( *)Point3 ({ID}) = ([^;\n]+);\n", b):
        rest = b[m.end():]
        if uses(m[2], rest) == 1:
            n = re.sub(rf"(?<![\w.>&]){m[2]}\b(?![.\w])", lambda _: m[3], rest, count=1)
            if n != rest: yield f"{m[2]} in place", b[:m.start()] + n
        yield f"{m[2]} declared first", b[:m.start()] + f"{m[1]}Point3 {m[2]};\n{m[1]}{m[2]} = {m[3]};\n" + rest
def block(b, i):
    """end of the brace block that opens at b[i]"""
    d = 0
    for k in range(i, len(b)):
        d += b[k] == "{"; d -= b[k] == "}"
        if d == 0: return k + 1
    return -1
def loops(b):
    for m in re.finditer(rf"for \((int )?({ID}) = ([\w \-]+); \2 (>=|>) (-?\d+); \2--\)", b):
        v = m[2]; j = b.find("{", m.end()); one = b[m.end():m.end() + 3].strip() != "{"
        body = b[m.end():b.find(";", m.end())] if one else b[j:block(b, j)]
        if uses(v, body): continue
        try: n = int(m[3], 0) - int(m[5], 0) + (m[4] == ">=")
        except ValueError: n = re.sub(r" - 1$", "", m[3]) if m[4] == ">=" and m[3].endswith(" - 1") else m[3] if m[4] == ">" else None
        if n is not None: yield f"count {v} up", b[:m.start()] + f"for ({m[1] or ''}{v} = 0; {v} < {n}; {v}++)" + b[m.end():]
    for m in re.finditer(rf"(?m)^( *)(?:int )?({ID}) = (\d+);\n\1do \{{\n", b):
        j = block(b, m.end() - 2); w = re.match(rf" while \((?:(?:\+\+{m[2]}|{m[2]}) (?:<|!=) ([\w.\->]+)|--{m[2]}(?: (?:>|!=) 0)?)\);\n", b[j:])
        if not w: continue
        body = b[m.end():j - 1]; ind = m[1]; dec = f"int {m[2]}" if "int " in m[0] else m[2]
        if w[1]:
            if f"++{m[2]}" not in w[0]:
                nb = re.sub(rf"(?m)^ *(?:{m[2]}\+\+|\+\+{m[2]}|{m[2]} \+= 1);\n", "", body, count=1)
                if nb == body: continue
                body = nb
            yield f"do {m[2]} -> for", b[:m.start()] + f"{ind}for ({dec} = {m[3]}; {m[2]} < {w[1]}; {m[2]}++) {{\n" + body.rstrip(" ") + f"{ind}}}\n" + b[j + w.end():]
        elif not uses(m[2], body): yield f"do --{m[2]} -> for", b[:m.start()] + f"{ind}for ({dec} = 0; {m[2]} < {m[3]}; {m[2]}++) {{\n" + body.rstrip(" ") + f"{ind}}}\n" + b[j + w.end():]
def ternaries(b):
    for m in re.finditer(r"(?m)^( *)([\w.\->\[\]*]+) = ([^?;\n=]+(?:[=!<>]=[^?;\n=]+)?) \? ([^:;\n]+) : ([^;\n]+);\n", b):
        i, l, c, x, y = m.groups(); c = c[1:-1] if c.startswith("(") and c.endswith(")") and c.count("(") == 1 else c
        yield f"if/else for {l}", b[:m.start()] + f"{i}if ({c})\n{i}    {l} = {x};\n{i}else\n{i}    {l} = {y};\n" + b[m.end():]
        yield f"default first for {l}", b[:m.start()] + f"{i}{l} = {y};\n{i}if ({c})\n{i}    {l} = {x};\n" + b[m.end():]
    for m in re.finditer(r"(?m)^( *)if \((.+)\)\n +([\w.\->\[\]*]+) = ([^;\n]+);\n\1else\n +\3 = ([^;\n]+);\n", b):
        yield f"?: for {m[3]}", b[:m.start()] + f"{m[1]}{m[3]} = {m[2]} ? {m[4]} : {m[5]};\n" + b[m.end():]
def temps(b):
    for m in re.finditer(rf"(?m)^( *)(?:const )?(?:unsigned )?({ID}(?: \*+| )) ?({ID}) = ([^;\n]+);\n", b):
        v, x = m[3], m[4]; rest = b[m.end():]; k = uses(v, rest)
        if m[2].strip() in ("return", "delete", "goto") or k == 0 or k > 4: continue
        if re.search(rf"(?<![\w.>])(?:{v} [-+*/|&]?= |{v}\+\+|{v}--|\+\+{v}|--{v}|&{v}\b)", rest): continue
        if k > 1 and "(" in re.sub(r"\([\w ]+\*?\)", "", x): continue
        e = x if re.fullmatch(OP, x) else f"({x})"
        if x.startswith("&") and re.fullmatch(r"&[\w.\->\[\] +]+", x): rest = re.sub(rf"(?<![\w.>]){v}->", lambda _: x[1:] + ".", rest)      # d = &w->doors[i]: d->flags
        yield f"{v} in place", b[:m.start()] + re.sub(rf"(?<![\w.>]){v}\b", lambda _: e, rest)
def arith(b):
    for m in re.finditer(r"(?m)^( *)([\w.\->\[\]]+) = \2 ([-+*|&]) ([^;\n]+);", b):
        # `x = x * a + b` is not `x *= a + b`: only a lone operand, or a sum added to x, can move to the right of `op=`
        if re.search(r" (?:[&|^?<>]|<<|>>|[=!<>]=|&&|\|\|) " if m[3] == "+" else r" [-+*/%&|^?<>=!]", re.sub(r"\([^()]*(?:\([^()]*\)[^()]*)*\)", "()", m[4])): continue
        yield f"{m[2]} {m[3]}=", b[:m.start()] + f"{m[1]}{m[2]} {m[3]}= {m[4]};" + b[m.end():]
    for m in re.finditer(r"(?m)^( *)([\w.\->\[\]]+) ([-+*|&])= ([^;\n]+);", b):
        e = m[4] if re.fullmatch(OP, m[4]) or m[3] == "+" and not re.search(r" (?:[&|^?<>]|<<|>>|[=!<>]=|&&|\|\|) ", m[4]) else f"({m[4]})"
        yield f"{m[2]} = .. {m[3]}", b[:m.start()] + f"{m[1]}{m[2]} = {m[2]} {m[3]} {e};" + b[m.end():]
        if m[3] in "+*" and re.fullmatch(OP, m[4]): yield f"{m[2]} = y {m[3]} x", b[:m.start()] + f"{m[1]}{m[2]} = {m[4]} {m[3]} {m[2]};" + b[m.end():]
    for m in re.finditer(rf"(?<![\w.>)*/%-] )(?<![\w.>)])({OP}) ([+*]) ({OP})(?![\w(.\[]| [*/%]|->)", b): yield f"{m[3]} {m[2]} {m[1]}"[:50], b[:m.start()] + f"{m[3]} {m[2]} {m[1]}" + b[m.end():]
def tests(b):
    for m in re.finditer(r"(?m)^( *)if \((.+?) && (.+)\) \{\n", b):
        if m[2].count("(") != m[2].count(")"): continue
        j = block(b, m.end() - 2)
        if j > 0 and not b[j:].startswith(" else"): yield "nested if", b[:m.start()] + f"{m[1]}if ({m[2]}) {{\n{m[1]}if ({m[3]}) {{\n" + b[m.end():j] + f"\n{m[1]}}}" + b[j:]
    for m in re.finditer(rf"\(({OP}) (<|>|<=|>=) ({OP})\)", b): yield f"flip {m[2]}", b[:m.start()] + f"({m[3]} {dict(zip('< > <= >='.split(), '> < >= <='.split()))[m[2]]} {m[1]})" + b[m.end():]
def types(b):
    for m in re.finditer(rf"(?m)^( *)(int|short|unsigned int|float|char|unsigned short|unsigned char|signed char) ({ID}) = ", b):
        for t in ("int", "short", "unsigned int") if m[2] != "float" else (): 
            if t != m[2]: yield f"{t} {m[3]}", b[:m.start()] + f"{m[1]}{t} {m[3]} = " + b[m.end():]
def order(b):
    for l in moves(b.split("\n")): yield "move", "\n".join(l)
def swaps(b):
    """two stores of constants change places"""
    L = b.split("\n"); pat = re.compile(rf"^ *{LV} = -?(?:\([\w ]+\*?\))?[\w.\->\[\]]+;$")
    for i, l in enumerate(L):
        if not pat.match(l): continue
        for j in range(i + 1, min(i + 40, len(L))):
            if re.search(r"[{}(]", L[j]): break
            if j > i + 1 and pat.match(L[j]): M = L[:]; M[i], M[j] = L[j], L[i]; yield "swap", "\n".join(M)
LV = r"[A-Za-z_][\w.\->\[\]]*"
def chains(b):
    """x = 0; y = 0;  ->  x = y = 0;  the stores of one constant close to each other, in any order"""
    L = b.split("\n"); pat = re.compile(rf"^( *)({LV}) = (-?[\d.]+f?|0x[0-9A-Fa-f]+);$")
    for i, l in enumerate(L):
        m = pat.match(l)
        if not m: continue
        g = [i]
        for j in range(i + 1, min(i + 9, len(L))):
            if "{" in L[j] or "}" in L[j] or not L[j].startswith(m[1]): break
            n = pat.match(L[j])
            if n and n[3] == m[3]: g.append(j)
        for z in range(2, min(len(g), 5) + 1):
            v = [pat.match(L[k])[2] for k in g[:z]]; orders = list(itertools.permutations(v)) if z <= 3 else [v, v[::-1]]
            for o in orders:
                t = f"{m[1]}{' = '.join(o)} = {m[3]};"; keep = set(g[:z])
                yield f"chain {z}", "\n".join(t if k == g[0] else x for k, x in enumerate(L) if k == g[0] or k not in keep)
                if g[z - 1] != g[0] + z - 1: yield f"chain {z} late", "\n".join(t if k == g[z - 1] else x for k, x in enumerate(L) if k == g[z - 1] or k not in keep)
def members(b):
    """int n = 0; ... n++ ... count = n;  ->  the member itself"""
    for m in re.finditer(rf"(?m)^( *)(?:unsigned )?(?:int|short|char|float|long) ({ID}) = ([^;\n]+);\n", b):
        v = m[2]; rest = b[m.end():]
        for t in {x[1] for x in re.finditer(rf"(?m)^ *({LV}) = {v};\n", rest)}:
            if uses(v, t): continue
            n = re.sub(rf"(?m)^ *{re.escape(t)} = {v};\n", "", rest); n = b[:m.start()] + f"{m[1]}{t} = {m[3]};\n" + re.sub(rf"(?<![\w.>]){v}\b", lambda _: t, n); yield f"{v} is {t}", n
            for l, w in whiles(n): yield f"{v} is {t}, {l}", w
def whiles(b):
    for m in re.finditer(r"(?m)^( *)if \(([^\n]+)\) \{\n((?: *[\w *]+ = [^;\n]+;\n)?)( *)do \{\n", b):
        j = block(b, b.index("{", m.start())); k = block(b, m.end() - 2); w = re.match(r" while \(([^\n]+)\);\n *\}$", b[k:j])
        if not w: continue
        body = b[m.end():b.rfind("\n", 0, k) + 1]; d = re.match(rf" *(.+?)({ID}) = ([^;]+);\n$", m[3]) if m[3] else None
        if w[1] == m[2] or (d and w[1] == d[2] and d[3] == m[2]): yield "while", b[:m.start()] + (f"{m[1]}{m[3].strip()}\n" if m[3] else "") + f"{m[1]}while ({w[1]}) {{\n{body}{m[1]}}}" + b[j:]
        yield "do without if", b[:m.start()] + m[3] + b[m.start(4):k] + b[k:k + b[k:].index(";\n") + 1] + b[j:]
    for m in re.finditer(rf"(?m)^( *)if \((?:([\w.\->]+) > 0|0 < ([\w.\->]+))\) \{{\n( *for \((?:int )?({ID}) = 0; \5 < ([\w.\->]+);)", b):
        j = block(b, b.index("{", m.start()))
        if (m[2] or m[3]) == m[6]: yield "for without if", b[:m.start()] + b[m.start(4):b.rfind("\n", 0, j - 1)] + b[j:]
def index(b):
    """T *p = a; for (i = 0; ..; i++, p++) p->x  ->  a[i].x"""
    for m in re.finditer(rf"(?m)^( *)(?:const )?(?:struct )?\w+ \*({ID}) = ([^;\n]+);\n", b):
        p, x = m[2], m[3]; rest = b[m.end():]; f = re.search(rf"for \((?:int |short )?({ID}) = 0; [^;\n]+; [^)\n]*\)", rest)
        if not f: continue
        i = f[1]; e = x if re.fullmatch(LV, x) else f"({x})"; n = rest.replace(f"{f[0]}", re.sub(rf", (?:{p}\+\+|\+\+{p})", "", f[0]), 1)
        n = re.sub(rf"(?m)^ *(?:{p}\+\+|\+\+{p}|{p} \+= 1);\n", "", n, count=1)
        if n == rest: continue
        n = re.sub(rf"(?<![\w.>]){p}->", f"{e}[{i}].", n); n = re.sub(rf"(?<![\w.>)])\*{p}\b", f"{e}[{i}]", n); n = re.sub(rf"(?<![\w.>]){p}\[0\]", f"{e}[{i}]", n)
        yield f"{p} by index", b[:m.start()] + re.sub(rf"(?<![\w.>]){p}\b", f"&{e}[{i}]", n)
def branches(b):
    NEG = {"==": "!=", "!=": "==", "<": ">=", ">=": "<", ">": "<=", "<=": ">"}
    def neg(c):
        q = re.fullmatch(r"([^&|<>=!]+) (==|!=|<|>|<=|>=) ([^&|<>=!]+)", c)
        if q: return f"{q[1]} {NEG[q[2]]} {q[3]}"
        if re.fullmatch(r"!(\w[\w.\->\[\]]*|\([^()]*\))", c): return c[1:]
        return f"!{c}" if re.fullmatch(r"\w[\w.\->\[\]]*", c) else f"!({c})"
    for m in re.finditer(r"(?m)^( *)if \(([^\n]+)\) \{\n", b):
        j = block(b, m.end() - 2); x = b[m.end():j - 1]; w = re.match(r" else \{\n", b[j:])
        if w:
            k = block(b, j + w.end() - 2); yield "swap if/else", b[:m.start()] + f"{m[1]}if ({neg(m[2])}) {{\n" + b[j + w.end():k - 1] + "} else {\n" + x + "}" + b[k:]
        elif not b[j:].strip() and not m[1][4:]: yield "early return", b[:m.start()] + f"{m[1]}if ({neg(m[2])})\n{m[1]}    return;\n" + x.rstrip(" ").rstrip("\n") + b[j:]
    for m in re.finditer(r"(?m)^( *)if \(([^\n]+)\)\n( *(?:return[^;\n]*|continue|break);\n)", b):           # one test for each reason to leave
        q = m[2].split(" || ")
        if len(q) > 1 and " && " not in m[2] and all(x.count("(") == x.count(")") for x in q): yield "separate ifs", b[:m.start()] + "".join(f"{m[1]}if ({x})\n{m[3]}" for x in q) + b[m.end():]
    m = re.search(r"(?m)^    return ([^;\n]+ && [^;\n]+);$", b)
    if m and not b[m.end():].strip():
        q = m[1].split(" && ")
        if all(x.count("(") == x.count(")") for x in q): yield "return by ifs", b[:m.start()] + "".join(f"    if ({neg(x)})\n        return 0;\n" for x in q) + "    return 1;"
    m = re.search(r"(?m)^    return !\(([^;\n()]+)\);$", b)
    if m and not b[m.end():].strip(): yield "return by if", b[:m.start()] + f"    if ({m[1]})\n        return 0;\n    return 1;"
    def negs(c):
        q = [x for x in re.split(r" && ", c)]
        return " || ".join(neg(x) for x in q) if len(q) > 1 and " || " not in c and all(x.count("(") == x.count(")") for x in q) else neg(c)
    for m in re.finditer(r"(?m)^( *)(?:for|while) \([^\n]*\) \{\n", b):                    # the last `if` of a loop as a filter: if (!x) continue;
        j = block(b, m.end() - 2); e = b.rfind("\n", 0, j - 1) + 1; ind = m[1] + "    "
        for q in re.finditer(rf"(?m)^{ind}if \(([^\n]+)\)( \{{)?\n", b[m.end():e]):
            a, z = m.end() + q.start(), m.end() + q.end()
            if q[2]:
                k = block(b, z - 2)
                if b[k:e].strip(): continue
                x = b[z:b.rfind("\n", 0, k - 1) + 1]
            else:
                x = b[z:e]
                if re.search(rf"(?m)^{ind}(?! )", x): continue
            x = re.sub(r"(?m)^    ", "", x)
            yield "continue", b[:a] + f"{ind}if ({negs(q[1])})\n{ind}    continue;\n" + x + b[e:]
            c = [p for p in q[1].split(" && ")]
            if len(c) == 2 and all(p.count("(") == p.count(")") for p in c) and " || " not in q[1]: yield "2 continues", b[:a] + "".join(f"{ind}if ({neg(p)})\n{ind}    continue;\n" for p in c) + x + b[e:]
    for m in re.finditer(r"(?m)^    if \(([^\n]+)\)\n        return;\n", b):
        if not re.search(r"(?m)^    return\b", b[m.end():]): yield "if around", b[:m.start()] + f"    if ({neg(m[1])}) {{\n" + b[m.end():].rstrip("\n") + "\n    }"
def news(b):
    """T *w = blockAlloc(sizeof(T)); if (w) new (w) T(..);  ->  new (blockAlloc(sizeof(T))) T(..)"""
    for m in re.finditer(rf"(?m)^( *)(\w+) \*({ID}) = (?:\(\2 \*\))?((?:blockAlloc|memAlloc)\([^;\n]*\));\n\1if \(\3(?: != 0)?\)(?: \{{)?\n *new \(\3\) (\2\([^;]*\));\n(\1\}}\n)?", b):
        e = f"new ({m[4]}) {m[5]}"; rest = b[m.end():]; n = b[:m.start()] + f"{m[1]}{m[2]} *{m[3]} = {e};\n" + rest; yield "new", n
        if uses(m[3], rest) == 1: yield "new in place", b[:m.start()] + re.sub(rf"(?<![\w.>]){m[3]}\b", lambda _: e, rest)
def locals_(b):
    """T *p = &x; p->a  ->  x.a, and what the other rules make of it"""
    for m in re.finditer(rf"(?m)^ *(?:const )?\w+ \*({ID}) = &({LV});\n", b):
        p, x = m[1], m[2]; rest = b[m.end():]
        if re.search(rf"(?<![\w.>])(?:{p} [-+]?= |{p}\+\+|{p}--)", rest): continue
        n = re.sub(rf"(?<![\w.>]){p}->", f"{x}.", rest); n = re.sub(rf"(?<![\w.>)])\*{p}\b", x, n); n = b[:m.start()] + re.sub(rf"(?<![\w.>]){p}\b", f"&{x}", n); yield f"{p} is &{x}", n
        for l, z in points(n): yield f"{p} is &{x}, {l}", z
STRUCT = (ops, points, points2, loops, ternaries, temps, tests, chains, members, whiles, index, branches, news, locals_)
FAMILIES = (STRUCT, (arith, types), (swaps,), (order,))
def improve(f, limit, log=print):
    t0 = time.time(); best = f.start; top = f.score(best); first = top; done = []; seen = {best}
    while top < f.top and time.time() - t0 < limit:
        found = None
        for fam in FAMILIES:                                 # the best single rewrite
            c = [(l, n) for g in fam for l, n in g(best) if n not in seen]; random.shuffle(c)
            for l, n in c:
                if time.time() - t0 > limit: break
                seen.add(n); v = f.score(n)
                if v > top and (found is None or v > found[0]): found = (v, l, n)
                if v >= f.top: break
            if found: break
        while not found and time.time() - t0 < limit:        # none helps: two or three at once
            n, l = best, []
            for _ in range(random.choice((2, 2, 3))):
                fam = random.choice((STRUCT, STRUCT, STRUCT, FAMILIES[1], FAMILIES[3])); c = [x for g in random.sample(fam, min(len(fam), 3)) for x in itertools.islice(g(n), 200)]
                if c: k, n = random.choice(c); l.append(k)
            if n in seen: seen.add(len(seen)); continue
            seen.add(n); v = f.score(n)
            if v > top: found = (v, " + ".join(l), n)
        if not found: break
        top, l, best = found; done.append(l); log(f"  {time.time() - t0:4.0f} s  {top:.1f}  {l}")
    return first, top, best, done
def main():
    ap = argparse.ArgumentParser(); ap.add_argument("-t", type=float, default=40); ap.add_argument("file"); ap.add_argument("name"); a = ap.parse_args(); f = Fn(a.file, a.name)
    try:
        first, top, best, done = improve(f, a.t); print(f"{a.name} {first:.1f} -> {top:.1f} of {f.top:.1f}, {f.n} tries{': ALL INSTRUCTIONS' if top >= f.top else ''}{' (with vec.h)' if f.vec else ''} def {f.k}"); print(best)
        return top < f.top
    finally: f.close()
if __name__ == "__main__": sys.exit(main())
