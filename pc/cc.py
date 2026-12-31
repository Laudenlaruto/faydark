#!/usr/bin/env python3
"""Compile a file of the game with the numbers it had.

    pc/cc.py clang++ FLAGS... -c FILE -o OBJECT

The old compiler cut decimal constants off (0.465994f is the next float below it), today's round them: of the constants in src/main where that matters, 324 are in the
original cut off and none rounded. So the preprocessed text gets every decimal constant replaced by one that means the original's value here.

Then the calculations. The PS2 cuts results off, in single precision (the processor) and in double precision (the C library, which does it without the processor's help;
tried with pc/ee: of 40,000 results where it matters none is rounded). PS2Numbers in platform/platform.h switches this machine to that. Only divisions and square roots of
single precision are rounded, as PCSX2 has it: they become calls of ps2_fdiv and ps2_sqrtf in platform/numbers.cpp, in the compiler's own intermediate code."""
import re
import struct
import subprocess
import sys
from fractions import Fraction
from functools import lru_cache

# texts and characters, or a decimal constant with its f
TOKEN = re.compile(r'"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'|(?<![\w.])((?:\d+\.\d*|\.\d+)(?:[eE][-+]?\d+)?|\d+[eE][-+]?\d+)([fF]?)(?![\w.])')


# The library's functions of single precision write "float L1 = 6.0000002384e-01;". The original has these cut off as well; cut off as a double, today's compiler would round it up again.
SINGLE = re.compile(r"/libm/\w+/[eskw]f_\w+\.c$")

DIVISION = re.compile(r"(?m)^(\s*%\S+ = )fdiv float ([^,\s]+), ([^,\s]+)(?=,|$)")
VECTOR = re.compile(r"(?m)^\s*%\S+ = fdiv <\d+ x float>.*")


def divisions(ir: str) -> str:
    """divisions and square roots of single precision as calls, in LLVM's text"""
    if m := VECTOR.search(ir):
        raise ValueError("several at once: " + m[0].strip())
    ir, n = DIVISION.subn(r"\1call float @ps2_fdiv(float \2, float \3)", ir)
    if n:
        ir += "\ndeclare float @ps2_fdiv(float, float)\n"
    if "@llvm.sqrt.v" in ir:
        raise ValueError("several square roots at once")
    return ir.replace("@llvm.sqrt.f32(", "@ps2_sqrtf(")       # this machine's instruction would cut it off with the rest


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
    p = run(*flags[1:], "-fno-vectorize", "-fno-slp-vectorize", "-x", language, "-S", "-emit-llvm", "-", "-o", "-", text=constants(r.stdout, SINGLE.search(source)))
    if p.returncode:
        return p.returncode, p.stderr
    try:
        ir = divisions(p.stdout)
    except ValueError as e:
        return 1, f"{source}: {e}"
    p = run("-O1", "-Wno-everything", "-x", "ir", "-c", "-", "-o", target, text=ir)
    return p.returncode, p.stderr


if __name__ == "__main__":
    code, messages = compile(sys.argv[1:])
    sys.stderr.write(messages)
    sys.exit(code)
