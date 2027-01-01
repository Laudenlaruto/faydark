#!/usr/bin/env python3
"""The renderer's shaders for Vulkan: pc/render/shaders/*.vert and *.frag, compiled, as numbers in pc/render/shaders_spirv.h. Needed again only when one of them changes.

shaders.py           writes the header (needs glslangValidator; with spirv-val the result is checked, too)
shaders.py -         prints it instead, for a compiler on another machine
shaders.py --check   says whether the header belongs to the shaders as they are now; needs no compiler"""
import hashlib
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
HEADER = HERE / "shaders_spirv.h"
NAMES = ["draw.vert", "draw.frag", "show.vert", "show.frag"]


def mark() -> str:
    h = hashlib.sha256()
    for n in NAMES:
        h.update(n.encode() + b"\0" + (HERE / "shaders" / n).read_bytes() + b"\0")
    return h.hexdigest()[:16]


def compiled(name: str) -> tuple:
    with tempfile.TemporaryDirectory() as d:
        out = Path(d) / "out.spv"
        p = subprocess.run(["glslangValidator", "-V", "--target-env", "vulkan1.0", "-g0", "-o", str(out), str(HERE / "shaders" / name)], capture_output=True, text=True)
        if p.returncode:
            sys.exit(p.stdout + p.stderr)
        if shutil.which("spirv-val"):
            p = subprocess.run(["spirv-val", "--target-env", "vulkan1.0", str(out)], capture_output=True, text=True)
            if p.returncode:
                sys.exit(f"{name}: {p.stdout}{p.stderr}")
        b = out.read_bytes()
    return struct.unpack(f"<{len(b) // 4}I", b)


def header() -> str:
    text = ["// The renderer's shaders for Vulkan (SPIR-V), made by shaders.py from shaders/*.vert and *.frag: not to be changed by hand.", f"// From the text {mark()}", "#pragma once", "#include <cstdint>"]
    for n in NAMES:
        words = compiled(n)
        text.append(f"static const uint32_t {n.replace('.', '_').upper()}_SPIRV[] = {{")
        text += ["    " + " ".join(f"0x{w:x}," for w in words[i:i + 16]) for i in range(0, len(words), 16)]
        text.append("};")
    return "\n".join(text) + "\n"


if __name__ == "__main__":
    if sys.argv[1:] == ["--check"]:
        if not HEADER.exists() or f"// From the text {mark()}\n" not in HEADER.read_text():
            sys.exit("shaders_spirv.h is older than the shaders: run pc/render/shaders.py")
        print("shaders_spirv.h belongs to the shaders")
    elif sys.argv[1:] == ["-"]:
        sys.stdout.write(header())
    else:
        HEADER.write_text(header())
