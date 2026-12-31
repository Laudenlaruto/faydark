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
    src/**/*.cpp    --eecc------>   build/src/**/<file>/<function>.o (one object per function)
                    --place----->   build/data_place.ld (their data at retail addresses)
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
from eecc import object_name, outdir_for  # noqa: E402

BINUTILS = os.environ.get("BINUTILS", str(ROOT / "tools" / "binutils" / "bin" / "mips64r5900el-ps2-elf-"))

ASFLAGS = "-EL -march=r5900 -mabi=eabi -G0 -no-pad-sections -Iinclude"
# -n with 4-byte pages: every data section tools/place_data.py places gets a load segment of its own.
# With the default 64 KB pages ld merges two placed sections near each other into one segment and fills
# the gap with zeros, which overwrite the retail data under it (Cat::msg_run and Cat::setState, 2026-10-29).
LDFLAGS = "-EL -m elf32lr5900 --no-check-sections -nostdlib -n -z max-page-size=0x4 -z common-page-size=0x4"

# Compiler for decompiled C/C++. The original was built with SCE's ee-gcc 2.9x;
# see docs/compiler.md for how to obtain one. Not needed for the asm-only build.
# Matches the retail build: Sony ee-gcc 2.96 (2.96-ee-001003-1), -O2, default -G8.
CC = os.environ.get("EE_CC", str(ROOT / "tools" / "ee-cc"))
# -ffast-math: retail uses a bare sqrt.s (no errno fallback call).
# -mno-check-zero-division: no game-code div/divu has the `break 7` zero check.
# -fno-exceptions: retail's .eh_frame / exception tables cover only the GCC runtime.
CFLAGS = os.environ.get("EE_CFLAGS", "-O2 -G8 -ffast-math -mno-check-zero-division -fno-exceptions")


def run_split(force: bool):
    need = force or not PRISTINE_LD.exists() or not (ROOT / "asm").exists()
    if not need:
        return
    elf = ROOT / "iso" / BASENAME
    if not elf.exists():
        sys.exit(f"missing {elf}: run `python3 tools/extract_iso.py <path to your ISO>` first")
    subprocess.check_call([PY, str(ROOT / "tools" / "gen_config.py"), str(elf)], cwd=ROOT)
    subprocess.check_call([PY, str(ROOT / "tools" / "run_splat.py"), "split", str(YAML)], cwd=ROOT)
    subprocess.check_call([PY, str(ROOT / "tools" / "fix_data_words.py"), str(elf)], cwd=ROOT)
    PRISTINE_LD.write_text(LD_SCRIPT.read_text())


def decompiled():
    path = ROOT / "build" / "decompiled.json"
    return json.loads(path.read_text()) if path.exists() else {}


def func_object(src: str, sym: str) -> str:
    """Object of one decompiled function (tools/eecc.py: one object per function)."""
    return f"{outdir_for(src)}/{object_name(sym)}.o"


def fix_ld_script():
    """Post-process the splat linker script.

    * splat gives every output section `AT(<packed rom offset>)`, which would
      make the ELF's load addresses the packed-file offsets. The retail ELF loads
      every segment at its virtual address, so drop the AT() clauses.
    * Decompiled runs are placeholders (build/src/decomp/*.o). Each is replaced by
      the objects of its functions (tools/eecc.py), each 8-byte aligned like
      ee-gcc emits them. Their data sections are placed separately, at their
      retail addresses (build/data_place.ld, tools/place_data.py).
    """
    # splat's output is kept as *.splat.ld and the real script regenerated from
    # it every time, so this step is repeatable.
    text = PRISTINE_LD.read_text()
    text = re.sub(r" AT\(\w+_ROM_START\)", "", text)
    runs = decompiled()

    def repl(m):
        indent, run, sect = m.group(1), m.group(2), m.group(3)
        info = runs.get(run)
        if info is None:
            return m.group(0)
        if sect != ".text":
            return ""  # data goes through build/data_place.ld
        lines = [f"{indent}. = ALIGN(8);\n{indent}{func_object(info['src'], sym)}(.text*);" for sym in info["symbols"]]
        if info["end"] % 8 == 0:
            # the next function (asm, linked with SUBALIGN(4)) starts on an 8-byte boundary
            lines.append(f"{indent}. = ALIGN(8);")
        return "\n".join(lines)

    text = re.sub(r"^(\s*)build/src/(decomp/[^\s(]+)\.o\((\.[a-z0-9_]+)\*\);$", repl, text, flags=re.M)
    text = re.sub(r"^(\s*)build/src/(decomp/[^\s(]+)\.o\((\.sbss COMMON \.scommon|\.bss COMMON \.scommon)\);$",
                  lambda m: "" if m.group(2) in runs else m.group(0), text, flags=re.M)
    # data that begins right behind a function, at an address that is not 8-aligned (istream::gets: its exception data)
    text = re.sub(r"\n\s*\. = ALIGN\(8\);(\n\s*build/asm/data/[^\s(]+_([0-9A-F]{8})\.data\.o\()",
                  lambda m: m.group(1) if int(m.group(2), 16) % 8 else m.group(0), text)
    LD_SCRIPT.write_text(text)


def write_jtbl_labels():
    """Jump tables in the disassembled data point at `.Lxxxxxxxx` labels inside
    functions. When such a function is decompiled its asm (and the labels) is
    gone, so define every one at its address (the name is the address)."""
    labels = set()
    for f in (ROOT / "asm").rglob("*.s"):
        labels.update(re.findall(r"\.word\s+(\.L[0-9A-F]{8})\b", f.read_text(errors="replace")))
    lines = [f'PROVIDE("{l}" = 0x{l[2:]});' for l in sorted(labels)]
    (ROOT / "linker_scripts" / "jtbl_labels.ld").write_text("\n".join(lines) + "\n")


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
    write_jtbl_labels()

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
    n.rule("eecc", f"EE_CFLAGS='{CFLAGS}' $python tools/eecc.py $in $outdir", description="EECC $in")
    # the pairs go through a response file: one shell argument is limited to 128 KB
    n.rule("place", "$python tools/place_data.py @$out.rsp > $out", rspfile="$out.rsp", rspfile_content="$pairs",
           description="PLACE data of decompiled functions")
    n.rule("ld", "$ld $ldflags -T build/data_place.ld -T linker_scripts/jtbl_labels.ld -T $ldscript "
                 "-T linker_scripts/undefined_syms_auto.txt -T linker_scripts/undefined_funcs_auto.txt "
                 "-T config/extra.ld -Map $mapfile -o $out", description="LD $out")
    n.rule("check", "$python tools/check.py $in && touch $out", description="CHECK $in")
    n.newline()

    # decompiled functions: one eecc invocation per source file
    by_src = {}
    for info in decompiled().values():
        by_src.setdefault(info["src"], []).extend(info["symbols"])
    pairs, func_objs = [], []
    for src, syms in sorted(by_src.items()):
        outs = [func_object(src, s) for s in syms]
        hdrs = [str(h.relative_to(ROOT)) for h in (ROOT / src).parent.glob("*.h")]
        n.build(outs, "eecc", src, implicit=hdrs + ["tools/eecc.py", "config/cflags.txt"],
                variables={"outdir": outdir_for(src)})
        pairs += [f"{s}={func_object(src, s)}" for s in syms]
        func_objs += outs
    n.build("build/data_place.ld", "place", func_objs, implicit=["tools/place_data.py"],
            variables={"pairs": " ".join(ninja_syntax.escape(p) for p in pairs)})

    objs = [o for o in objects_from_ld_script() if not o.startswith("build/src/")]
    for o in objs:
        src = source_for(o)
        text = (ROOT / src).read_text(errors="replace")[:4096]
        implicit = re.findall(r'\.incbin "([^"]+)"', text)
        n.build(o, "as", str(src), implicit=["include/macro.inc"] + implicit)
    objs += func_objs

    elf = f"build/{BASENAME}.elf"
    n.build(elf, "ld", [], implicit=objs + [str(LD_SCRIPT.relative_to(ROOT)), "config/extra.ld",
                                          "build/data_place.ld", "linker_scripts/jtbl_labels.ld"],
            variables={"ldscript": str(LD_SCRIPT.relative_to(ROOT)), "mapfile": f"build/{BASENAME}.map"})
    n.build(f"build/{BASENAME}.ok", "check", elf, implicit=["tools/check.py", f"iso/{BASENAME}"])
    n.default(f"build/{BASENAME}.ok")
    out.close()
    print(f"wrote build.ninja ({len(objs)} objects)")


if __name__ == "__main__":
    main()
