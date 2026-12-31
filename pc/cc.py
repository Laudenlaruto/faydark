#!/usr/bin/env python3
"""Compile a file of the game with the numbers it had.

    pc/cc.py clang++ FLAGS... -c FILE -o OBJECT

The old compiler cut decimal constants off (0.465994f is the next float below it), today's round them: of the constants in src/main where that matters, 324 are in the
original cut off and none rounded. So the preprocessed text gets every decimal constant replaced by one that means the original's value here.

Then the calculations. The PS2 cuts results off, in single precision (the processor) and in double precision (the C library, which does it without the processor's help;
tried with pc/ee: of 40,000 results where it matters none is rounded). PS2Numbers in platform/platform.h switches this machine to that. Only divisions and square roots of
single precision are rounded, as PCSX2 has it: they become calls of ps2_fdiv and ps2_sqrtf in platform/numbers.cpp, in the compiler's own intermediate code.

Only the processor rounds, though: what the old compiler could work out itself, 1.0f / 60.0f for one, it cut off, divisions too (116 times 3c888888 in the executable, never 3c888889). Today's
compiler leaves such calculations alone with -frounding-math, and known() does them. It also put the steps of a calculation into another order (oldfold.py)."""
import os
import re
import struct
import subprocess
import sys
from fractions import Fraction
from functools import lru_cache
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import oldfold  # noqa: E402

# texts and characters, or a decimal constant with its f
TOKEN = re.compile(r'"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'|(?<![\w.])((?:\d+\.\d*|\.\d+)(?:[eE][-+]?\d+)?|\d+[eE][-+]?\d+)([fF]?)(?![\w.])')


# The library's functions of single precision write "float L1 = 6.0000002384e-01;". The original has these cut off as well; cut off as a double, today's compiler would round it up again.
SINGLE = re.compile(r"/libm/\w+/[eskw]f_\w+\.c$")

# In LLVM's text (-frounding-math) every calculation is a call that says so, and what is not exact stays there even when all of it is known.
NUMBER = r"(?:[-+]?\d+\.\d+e[-+]\d+|0x[0-9A-F]{1,16}|-?\d+)"
KNOWN = re.compile(r"(?m)^(\s*%\S+ = )(?:tail |notail |musttail )?call (float|double) @llvm\.experimental\.constrained\.(fadd|fsub|fmul|fdiv|fptrunc|sitofp|uitofp)\.[\w.]+\("
                   r"(?:float|double|i\d+) (" + NUMBER + r")(?:, (?:float|double) (" + NUMBER + r"))?, metadata [^)]*\)[^,\n]*")
CALL = r"@llvm\.experimental\.constrained\.%s\.f32\(((?:[^(),]|\([^()]*\))+)%s, metadata [^)]*\)"


def number(text: str, whole: bool) -> Fraction:
    if whole:
        return Fraction(int(text))
    if text.startswith("0x"):
        v = struct.unpack("<d", struct.pack("<Q", int(text, 16)))[0]
        if v != v or abs(v) == float("inf"):
            raise ValueError("not a number")
        return Fraction(v)
    return Fraction(text)


def known(m) -> str:
    """a calculation with known numbers, done as the old compiler did it: cut off, whatever it is"""
    kind, operation = m[2], m[3]
    try:
        a = number(m[4], operation in ("sitofp", "uitofp"))
        b = number(m[5], False) if m[5] else None
    except ValueError:
        return m[0]
    if operation == "fdiv" and not b:
        return m[0]                             # left to the processor
    if kind == "double" and operation in ("fadd", "fsub") and a and b:
        # The PS2 adds doubles with a function of its library, which leaves a number out that is 2^64 times smaller; sqrt() finds out with 1.0 - 1e-300 how this machine rounds.
        if abs(a) >= abs(b) * 2 ** 64:
            b = Fraction(0)
        elif abs(b) >= abs(a) * 2 ** 64:
            a = Fraction(0)
    v = {"fadd": lambda: a + b, "fsub": lambda: a - b, "fmul": lambda: a * b, "fdiv": lambda: a / b}.get(operation, lambda: a)()
    code, bits, most = ("<f", "<I", 0x7F7FFFFF) if kind == "float" else ("<d", "<Q", 0x7FEFFFFFFFFFFFFF)
    value = lambda n: struct.unpack(code, struct.pack(bits, n))[0]  # noqa: E731
    size = abs(v)
    try:
        n = min(struct.unpack(bits, struct.pack(code, float(size)))[0], most)
    except OverflowError:
        n = most
    while n and Fraction(value(n)) > size:
        n -= 1
    if n < (1 << 23 if kind == "float" else 1 << 52):
        n = 0
    result = struct.unpack("<Q", struct.pack("<d", -value(n) if v < 0 else value(n)))[0]
    return f"{m[1]}bitcast {kind} 0x{result:016X} to {kind}"


STEP = re.compile(r"^(\s*)(%\S+) = (?:tail |notail |musttail )?call (float|double) @llvm\.experimental\.constrained\.(fadd|fsub|fmul|fdiv)\.f(?:32|64)\((?:float|double) ([^,]+), (?:float|double) ([^,]+), "
                  r"(metadata [^)]*)\)(.*)$")
NEGATIVE = re.compile(r"^(\s*)(%\S+) = fneg (float|double) ([^,\s]+)(.*)$")
SIGN = {"fadd": "+", "fsub": "-", "fmul": "*", "fdiv": "/"}
NAME = {v: k for k, v in SIGN.items()}


def cutter(kind: str):
    single = kind == "float"
    code, bits, most, least = ("<f", "<I", 0x7F7FFFFF, 1 << 23) if single else ("<d", "<Q", 0x7FEFFFFFFFFFFFFF, 1 << 52)
    value = lambda n: Fraction(struct.unpack(code, struct.pack(bits, n))[0])  # noqa: E731

    def f(v: Fraction) -> Fraction:
        size = abs(v)
        try:
            n = min(struct.unpack(bits, struct.pack(code, float(size)))[0], most)
        except OverflowError:
            n = most
        while n and value(n) > size:
            n -= 1
        r = value(n) if n >= least else Fraction(0)
        return -r if v < 0 else r
    return f


CUT = {"float": cutter("float"), "double": cutter("double")}


def constant(v: Fraction) -> str:
    return "0x%016X" % struct.unpack("<Q", struct.pack("<d", float(v)))[0]


def arranged(ir: str, tell=None) -> str:
    """The calculations of every expression in the order that the old compiler gave them (oldfold.py). `ir` is the code as it was written, before anything is made faster: what one step
    of an expression hands to the next has a name of its own, used once; what goes through a variable is stored and loaded."""
    out = []
    for part in re.split(r"(?m)(^define [^\n]*\{\n.*?^\}\n)", ir, flags=re.S):
        out.append(function(part, tell) if part.startswith("define ") else part)
    return "".join(out)


def function(text: str, tell) -> str:
    lines = text.split("\n")
    uses, steps = {}, {}
    for i, line in enumerate(lines):
        for n in re.findall(r"%[\w.$-]+", line.split(", !dbg")[0]):
            uses[n] = uses.get(n, 0) + 1            # its own line counts, too
        if m := STEP.match(line):
            steps[m[2]] = (i, m[3], SIGN[m[4]], m[5], m[6], m[1], m[7], m[8])
        elif m := NEGATIVE.match(line):
            steps[m[2]] = (i, m[3], "neg", m[4], None, m[1], "", m[5])
    if not steps:
        return text
    formula = {}

    def operand(x: str, kind: str):
        if x.startswith("%"):
            s = steps.get(x)
            return formula[x] if s and s[1] == kind and uses[x] == 2 and x in formula else x
        try:
            return number(x, False)
        except ValueError:
            return x

    plain = {}                                      # the same formulas as they were written
    inner = set()
    for name, (i, kind, op, a, b, *_) in steps.items():
        x, y = operand(a, kind), None if b is None else operand(b, kind)
        for z in (a, b):
            if z in formula and uses[z] == 2:
                inner.add(z)
        formula[name] = oldfold.fold(op, x, y, CUT[kind])
        p, q = plain.get(a, x) if a in inner else x, plain.get(b, y) if b in inner else y
        plain[name] = (op, p, q)
    more = {}
    for name, (i, kind, op, a, b, space, meta, rest) in steps.items():
        if name in inner or formula[name] == plain[name]:
            continue
        if tell and factors(formula[name]) > 4:
            tell(f"{factors(formula[name])} factors: {rest.strip()}")
        note = re.sub(r"^\s*#\d+", "", rest)          # for what is no call
        new, count = [], [0]
        meta = meta or 'metadata !"round.dynamic", metadata !"fpexcept.ignore"'

        def write(x, to=None):
            if isinstance(x, Fraction):
                return constant(x) if to is None else new.append(f"{space}{to} = bitcast {kind} {constant(x)} to {kind}{note}")
            if not isinstance(x, tuple):
                return x if to is None else new.append(f"{space}{to} = bitcast {kind} {x} to {kind}{note}")
            if x[0] == "2":
                x = ("*", x[1], Fraction(2))
            parts = [write(y) for y in x[1:] if y is not None]
            if to is None:
                count[0] += 1
                to = f"%old{name[1:]}.{count[0]}"
            if x[0] == "neg":
                new.append(f"{space}{to} = fneg {kind} {parts[0]}{note}")
            else:
                new.append(f"{space}{to} = call {kind} @llvm.experimental.constrained.{NAME[x[0]]}.f{32 if kind == 'float' else 64}({kind} {parts[0]}, {kind} {parts[1]}, {meta}){rest}")
            return to
        write(formula[name], name)
        more[i] = "\n".join(new)
    return "\n".join(more.get(i, line) for i, line in enumerate(lines))


def factors(x) -> int:
    return factors(x[1]) + factors(x[2]) if oldfold.is_op(x, "*") else 1


def divisions(ir: str) -> str:
    """the divisions and square roots of single precision that are left as calls of ours"""
    if re.search(r"constrained\.\w+\.v\d", ir):
        raise ValueError("several numbers at once")
    ir, n = re.subn(CALL % ("fdiv", r"((?:[^(),]|\([^()]*\))+)".join([", ", ""])), r"@ps2_fdiv(\1, \2)", ir)
    ir, k = re.subn(CALL % ("sqrt", ""), r"@ps2_sqrtf(\1)", ir)
    return ir + ("\ndeclare float @ps2_fdiv(float, float)\n" if n and "@ps2_fdiv(float noundef" not in ir else "") + ("\ndeclare float @ps2_sqrtf(float)\n" if k and not re.search(r"(declare|define)[^\n]* @ps2_sqrtf\(", ir) else "")


@lru_cache(None)
def cut(number: str, single: bool) -> str:
    kind, bits, digits = ("<f", "<I", 9) if single else ("<d", "<Q", 17)
    want = Fraction(number)
    try:
        b = struct.unpack(bits, struct.pack(kind, float(number)))[0]
    except OverflowError:
        return number
    value = lambda b: struct.unpack(kind, struct.pack(bits, b))[0]  # noqa: E731
    infinity = 0x7F800000 if single else 0x7FF << 52
    if 0 < b <= infinity:
        b = min(b, infinity - 1)
        while Fraction(value(b)) > want:
            b -= 1
        while b + 1 < infinity and Fraction(value(b + 1)) <= want:
            b += 1
    text = f"{value(b):.{digits}g}"
    return text if re.search(r"[.e]", text) else text + ".0"


def constants(text: str, single=False) -> str:
    """`single`: a constant without an f is one of single precision, too"""
    return TOKEN.sub(lambda m: m[0] if not m[1] else cut(m[1], single or bool(m[2])) + m[2], text)


def compile(command: list, cwd=None):
    """like subprocess.run(command): (return code, messages)"""
    i, o = command.index("-c"), command.index("-o")
    source, target = command[i + 1], command[o + 1]
    rest = [x for k, x in enumerate(command) if k not in (i, i + 1, o, o + 1)]
    r = subprocess.run([*rest, "-E", source], cwd=cwd, capture_output=True, text=True, errors="surrogateescape")
    if r.returncode:
        return r.returncode, r.stderr
    flags, skip = [], False
    for x in rest:                      # what only the preprocessor wants
        if skip or x in ("-MF", "-include"):
            skip = not skip
        elif not x.startswith(("-I", "-D", "-MMD", "-nostdinc")):
            flags.append(x)
    language = "cpp-output" if source.endswith(".c") else "c++-cpp-output"
    run = lambda *c, text: subprocess.run([flags[0], *c], cwd=cwd, input=text, capture_output=True, text=True, errors="surrogateescape")  # noqa: E731
    p = run(*flags[1:], "-frounding-math", "-Xclang", "-disable-llvm-passes", "-fno-vectorize", "-fno-slp-vectorize", "-x", language, "-S", "-emit-llvm", "-", "-o", "-", text=constants(r.stdout, SINGLE.search(source)))
    if p.returncode:
        return p.returncode, p.stderr
    first = p.stdout
    if not re.search(r"/libm/|/libc/", source):         # the C library was made without -ffast-math
        first = arranged(first, (lambda s: sys.stderr.write(f"{source}: {s}\n")) if os.environ.get("ARRANGED") else None)
    missing = [f"declare {k} @llvm.experimental.constrained.{o}.f{b}({k}, {k}, metadata, metadata)" for k, b in (("float", 32), ("double", 64)) for o in SIGN if f"constrained.{o}.f{b}(" in first
               and f"declare {k} @llvm.experimental.constrained.{o}.f{b}(" not in first]
    p = run("-O1", "-fno-vectorize", "-fno-slp-vectorize", "-Wno-everything", "-x", "ir", "-S", "-emit-llvm", "-", "-o", "-", text=first + "\n" + "\n".join(missing) + "\n")
    if p.returncode:
        return p.returncode, p.stderr
    try:
        for _ in range(20):                     # what was known gives something else that is known
            ir, n = KNOWN.subn(known, p.stdout)
            if not n or ir == p.stdout:
                break
            p = run("-O1", "-fno-vectorize", "-fno-slp-vectorize", "-Wno-everything", "-x", "ir", "-S", "-emit-llvm", "-", "-o", "-", text=ir)
            if p.returncode:
                return p.returncode, p.stderr
        ir = divisions(ir)
    except ValueError as e:
        return 1, f"{source}: {e}"
    p = run("-O1", "-Wno-everything", "-x", "ir", "-c", "-", "-o", target, text=ir)
    return p.returncode, p.stderr


if __name__ == "__main__":
    code, messages = compile(sys.argv[1:])
    sys.stderr.write(messages)
    sys.exit(code)
