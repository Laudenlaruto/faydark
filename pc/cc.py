#!/usr/bin/env python3
"""Compile a file of the game with the numbers it had.

    pc/cc.py clang++ FLAGS... -c FILE -o OBJECT

The old compiler cut decimal constants off (0.465994f is the next float below it), today's round them: of the constants in src/main where that matters, 324 are in the
original cut off and none rounded. So the preprocessed text gets every decimal constant replaced by one that means the original's value here."""
import re
import struct
import subprocess
import sys
from fractions import Fraction
from functools import lru_cache

# texts and characters, or a decimal constant with its f
TOKEN = re.compile(r'"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'|(?<![\w.])((?:\d+\.\d*|\.\d+)(?:[eE][-+]?\d+)?|\d+[eE][-+]?\d+)([fF]?)(?![\w.])')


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


def constants(text: str) -> str:
    return TOKEN.sub(lambda m: m[0] if not m[1] else cut(m[1], bool(m[2])) + m[2], text)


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
    p = subprocess.run([*flags, "-x", language, "-c", "-", "-o", target], cwd=cwd, input=constants(r.stdout), capture_output=True, text=True, errors="surrogateescape")
    return p.returncode, p.stderr


if __name__ == "__main__":
    code, messages = compile(sys.argv[1:])
    sys.stderr.write(messages)
    sys.exit(code)
