#!/usr/bin/env python3
"""Generate build.ninja for the Champions of Norrath decompilation.

    python3 configure.py            # write build.ninja (runs splat if needed)
    python3 configure.py --split    # force re-running splat
    ninja                           # build + verify the executable matches

Pipeline:
    iso/SLUS_205.65 --gen_config--> config/*.yaml, config/symbol_addrs.txt,
                                    build/SLUS_205.65.packed
                    --splat------>  asm/, assets/, linker_scripts/
    asm/**/*.s      --as-------->   build/asm/**/*.o
    src/**/*.c(pp)  --cc-------->   build/src/**/*.o   (once functions are decompiled)
    *.o             --ld-------->   build/SLUS_205.65.elf
                    --check----->   byte-for-byte compare of every loaded byte
"""

from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
BASENAME = "SLUS_205.65"
YAML = ROOT / "config" / f"{BASENAME}.yaml"
LD_SCRIPT = ROOT / "linker_scripts" / f"{BASENAME}.ld"
PRISTINE_LD = LD_SCRIPT.with_suffix(".splat.ld")  # splat's output; LD_SCRIPT is regenerated from it
PY = sys.executable

sys.path.insert(0, str(ROOT / "tools"))
import ninja_syntax  # noqa: E402  (vendored, from the ninja project)

BINUTILS = os.environ.get("BINUTILS", str(ROOT / "tools" / "binutils" / "bin" / "mips64r5900el-ps2-elf-"))

ASFLAGS = "-EL -march=r5900 -mabi=eabi -G0 -no-pad-sections -Iinclude"
LDFLAGS = "-EL -m elf32lr5900 --no-check-sections -nostdlib"

# Compiler for decompiled C/C++. The original was built with SCE's ee-gcc 2.9x;
# see docs/compiler.md for how to obtain one. Not needed for the asm-only build.
# Matches the retail build: Sony ee-gcc 2.96 (2.96-ee-001003-1), -O2, default -G8.
CC = os.environ.get("EE_CC", str(ROOT / "tools" / "ee-cc"))
CFLAGS = os.environ.get("EE_CFLAGS", "-O2 -G8")


def run_split(force: bool):
    need = force or not PRISTINE_LD.exists() or not (ROOT / "asm").exists()
    if not need:
        return
    elf = ROOT / "iso" / BASENAME
    if not elf.exists():
        sys.exit(f"missing {elf}: run `python3 tools/extract_iso.py <path to your ISO>` first")
    subprocess.check_call([PY, str(ROOT / "tools" / "gen_config.py"), str(elf)], cwd=ROOT)
    subprocess.check_call([PY, str(ROOT / "tools" / "run_splat.py"), "split", str(YAML)], cwd=ROOT)
    PRISTINE_LD.write_text(LD_SCRIPT.read_text())


def decompiled():
    path = ROOT / "build" / "decompiled.json"
    return json.loads(path.read_text()) if path.exists() else {}


def src_object(src: str) -> str:
    return "build/" + str(Path(src).with_suffix(".o"))


def fix_ld_script():
    """Post-process the splat linker script.

    * splat gives every output section `AT(<packed rom offset>)`, which would
      make the ELF's load addresses the packed-file offsets. The retail ELF loads
      every segment at its virtual address, so drop the AT() clauses.
    * Decompiled runs are placeholders (build/src/decomp/*.o). Each is replaced by
      the functions' own sections (`-ffunction-sections`) of the real object,
      each 8-byte aligned like ee-gcc emits them, so matched functions sit exactly
      where they were while unmatched neighbours stay in asm.
    """
    # splat's output is kept as *.splat.ld and the real script regenerated from
    # it every time, so this step is repeatable.
    text = PRISTINE_LD.read_text()
    text = re.sub(r" AT\(\w+_ROM_START\)", "", text)
    runs = decompiled()
    placed_data = set()

    def repl(m):
        indent, run, sect = m.group(1), m.group(2), m.group(3)
        info = runs.get(run)
        if info is None:
            return m.group(0)
        obj = src_object(info["src"])
        if sect == ".text":
            lines = [f"{indent}. = ALIGN(8);\n{indent}{obj}(.text.{sym});" for sym in info["symbols"]]
            if info["end"] % 8 == 0:
                # the next function (asm, linked with SUBALIGN(4)) starts on an 8-byte boundary
                lines.append(f"{indent}. = ALIGN(8);")
            return "\n".join(lines)
        # data-like sections of the object go in once, at its first run
        key = (obj, sect)
        if key in placed_data:
            return ""
        placed_data.add(key)
        return f"{indent}{obj}({sect}*);"

    text = re.sub(r"^(\s*)build/src/(decomp/[^\s(]+)\.o\((\.[a-z0-9]+)\*\);$", repl, text, flags=re.M)
    text = re.sub(r"^(\s*)build/src/(decomp/[^\s(]+)\.o\((\.sbss COMMON \.scommon|\.bss COMMON \.scommon)\);$",
                  lambda m: "" if m.group(2) in runs else m.group(0), text, flags=re.M)
    LD_SCRIPT.write_text(text)


def objects_from_ld_script():
    """Every object the linker script references, in link order."""
    objs = []
    seen = set()
    for m in re.finditer(r"(build/[^\s()]+\.o)\(", LD_SCRIPT.read_text()):
        o = m.group(1)
        if o not in seen:
            seen.add(o)
            objs.append(o)
    return objs


def source_for(obj: str) -> Path:
    """build/asm/<x>.o -> asm/<x>.s"""
    cand = ROOT / (obj[len("build/"):-len(".o")] + ".s")
    if not cand.exists():
        raise FileNotFoundError(obj)
    return cand.relative_to(ROOT)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--split", action="store_true", help="re-run gen_config + splat")
    args = ap.parse_args()

    run_split(args.split)
    fix_ld_script()

    out = open(ROOT / "build.ninja", "w")
    n = ninja_syntax.Writer(out, width=120)
    n.comment("Generated by configure.py -- do not edit")
    n.variable("ninja_required_version", "1.3")
    n.variable("as", f"{BINUTILS}as")
    n.variable("ld", f"{BINUTILS}ld")
    n.variable("objcopy", f"{BINUTILS}objcopy")
    n.variable("asflags", ASFLAGS)
    n.variable("ldflags", LDFLAGS)
    n.variable("python", PY)
    n.newline()

    n.rule("as", "$as $asflags -o $out $in", description="AS $in")
    if CC:
        n.rule("cc", f"{CC} {CFLAGS} -ffunction-sections -c -o $out $in", description="CC $in")
    n.rule("ld", "$ld $ldflags -T $ldscript -T linker_scripts/undefined_syms_auto.txt "
                 "-T linker_scripts/undefined_funcs_auto.txt -T config/extra.ld "
                 "-Map $mapfile -o $out", description="LD $out")
    n.rule("check", "$python tools/check.py $in && touch $out", description="CHECK $in")
    n.newline()

    objs = objects_from_ld_script()
    srcs = {src_object(info["src"]): info["src"] for info in decompiled().values()}
    for o in objs:
        if o in srcs:
            if not CC:
                sys.exit(f"{srcs[o]} needs a compiler: set EE_CC (see docs/decompiling.md)")
            hdrs = [str(h.relative_to(ROOT)) for h in (ROOT / srcs[o]).parent.glob("*.h")]
            n.build(o, "cc", srcs[o], implicit=hdrs)
            continue
        src = source_for(o)
        text = (ROOT / src).read_text(errors="replace")[:4096]
        implicit = re.findall(r'\.incbin "([^"]+)"', text)
        n.build(o, "as", str(src), implicit=["include/macro.inc"] + implicit)

    elf = f"build/{BASENAME}.elf"
    n.build(elf, "ld", [], implicit=objs + [str(LD_SCRIPT.relative_to(ROOT)), "config/extra.ld"],
            variables={"ldscript": str(LD_SCRIPT.relative_to(ROOT)), "mapfile": f"build/{BASENAME}.map"})
    n.build(f"build/{BASENAME}.ok", "check", elf, implicit=["tools/check.py", f"iso/{BASENAME}"])
    n.default(f"build/{BASENAME}.ok")
    out.close()
    print(f"wrote build.ninja ({len(objs)} objects)")


if __name__ == "__main__":
    main()
