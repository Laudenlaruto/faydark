#!/usr/bin/env python3
"""Fast matching loop for one C++ file (no re-split, no full link).

    tools/match.py src/main/lump.cpp            # every function in the file
    tools/match.py src/main/lump.cpp lumpLoad   # only functions containing "lumpLoad"
    tools/match.py src/main/lump.cpp --cflag=-fwritable-strings   # try a flag (config/cflags.txt decides the build)
    tools/match.py src/main/lump.cpp lumpLoad --full   # every instruction of the diff, not just the differing parts

A miss shows the differing instructions with 3 lines of context (runs of identical ones are folded); with no
name filter and several misses, only their summary lines (name one to see its diff).

Compiles exactly like the build (tools/eecc.py: ee-gcc 2.96, the retail flags,
one object per function; NONMATCHING drafts from a second compile), then links each function
alone at its retail address, with its own data (jump tables, literals) placed
like the build does it (tools/place_data.py) and every other symbol resolved to
its real address. Compares byte-for-byte with retail and shows a side-by-side diff.

The full `ninja` check stays the authority; this is for iterating quickly.
"""

from __future__ import annotations

import difflib
import atexit
import json
import os
import re
import struct
import signal
import subprocess
import sys
import tempfile
from pathlib import Path

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from gcc2_demangle import demangle  # noqa: E402

BIN = ROOT / "tools" / "binutils" / "bin" / "mips64r5900el-ps2-elf-"
ORIG = ROOT / "iso" / "SLUS_205.65"
BUILT = ROOT / "build" / "SLUS_205.65.elf"
# FAYDARK_MATCH_OUT: another output directory, for matchers running in parallel on the same file name
OUT = Path(os.environ["FAYDARK_MATCH_OUT"]) if os.environ.get("FAYDARK_MATCH_OUT") else ROOT / "build" / "match"
GP = 0x004879F0
from place_data import Retail, placements  # noqa: E402


def elf_syms(path: Path):
    e = ELFFile(open(path, "rb"))
    out = {}
    for s in e.get_section_by_name(".symtab").iter_symbols():
        if s.name and s["st_info"]["type"] in ("STT_FUNC", "STT_OBJECT", "STT_NOTYPE") and s["st_shndx"] != "SHN_UNDEF":
            out.setdefault(s.name, (s["st_value"], s["st_size"], s["st_info"]["type"]))
            # duplicate statics are spelled name_<ADDR> (config/symbol_addrs.txt, tools/eecc.py renames them)
            out.setdefault(f"{s.name}_{s['st_value']:08X}", (s["st_value"], s["st_size"], s["st_info"]["type"]))
    if path == ORIG:  # the linker kept another instance's size for a few templates: config/symbol_addrs.txt has the real one
        for m in re.finditer(r"(?m)^(\S+) = 0x\w+; // type:func size:0x(\w+)", (ROOT / "config" / "symbol_addrs.txt").read_text()):
            if m[1] in out:
                out[m[1]] = (out[m[1]][0], int(m[2], 16), out[m[1]][2])
    return out


def read_at(path: Path, addr: int, size: int) -> bytes:
    e = ELFFile(open(path, "rb"))
    for s in e.iter_sections():
        if s["sh_flags"] & 2 and s["sh_type"] == "SHT_PROGBITS" and s["sh_addr"] <= addr < s["sh_addr"] + s["sh_size"]:
            o = addr - s["sh_addr"]
            return s.data()[o:o + size]
    return b""


def syms_ld(defined: set = frozenset(), path: Path = OUT / "syms.ld") -> Path:
    """PROVIDE() every symbol of the current build at its real address
    (PROVIDE only applies where the linked object doesn't define the symbol)."""
    src = BUILT if BUILT.exists() else ORIG
    lines = [f"_gp = 0x{GP:08X};  /* assigned, not PROVIDEd: ld would otherwise compute its own */"]
    # aliases the matching build defines (e.g. `_4item$picGroup` = _fbss)
    lines += [l.strip() for l in (ROOT / "config" / "extra.ld").read_text().splitlines() if l.strip().startswith("PROVIDE(")]
    for name, (addr, _, _) in elf_syms(src).items():
        if name in defined or name == "_gp" or not name.replace("_", "a").replace("$", "a").replace(".", "a").isalnum():
            continue
        lines.append(f'PROVIDE("{name}" = 0x{addr:08X});')
    path.write_text("\n".join(lines) + "\n")
    return path


def disasm(path: Path, start: int, size: int) -> list[str]:
    r = subprocess.run([f"{BIN}objdump", "-d", "-m", "mips:5900", "--no-show-raw-insn", "-z", f"--start-address=0x{start:x}",
                        f"--stop-address=0x{start + size:x}", str(path)], capture_output=True, text=True)
    out = []
    for line in r.stdout.splitlines():
        if ":\t" in line and line.strip()[:1].isalnum() and not line.endswith(">:"):
            out.append(line.split(":\t", 1)[1].replace("\t", " "))
    return out


def aligned(name: str, want: list[str], got: list[str]) -> int:
    """Retail instructions found in the candidate in the same order (a text-diff
    alignment, so one extra or missing instruction costs one, not everything after it).
    Branch targets inside the function are normalized, since they move with the code."""
    base = re.sub(r"_[0-9A-F]{8}$", "", name)  # a duplicate static spelled name_<ADDR>: retail labels it name

    def norm(ins):
        return re.sub(r"\b[0-9a-f]{5,8} <([^>+]+)(?:\+0x[0-9a-f]+)?>",
                      lambda m: "<L>" if m.group(1) in (name, base) else f"<{m.group(1)}>", ins)
    sm = difflib.SequenceMatcher(None, [norm(i) for i in want], [norm(i) for i in got], autojunk=False)
    return sum(b.size for b in sm.get_matching_blocks())


def diff_lines(a: list[str], b: list[str], full: bool, context: int = 3) -> list[str]:
    """Retail | ours, one instruction per line, `!=` where they differ; unless full, only the differing ones and
    `context` lines around them, with each run of identical lines left out counted."""
    n = max(len(a), len(b))
    rows = [(i, a[i] if i < len(a) else "", b[i] if i < len(b) else "") for i in range(n)]
    show = [full] * n
    if not full:
        for i, x, y in rows:
            if x != y:
                for j in range(max(0, i - context), min(n, i + context + 1)):
                    show[j] = True
    out, hidden = [], 0
    for (i, x, y), s in zip(rows, show):
        if not s:
            hidden += 1
            continue
        if hidden:
            out.append(f"   ... {hidden} identical")
            hidden = 0
        out.append(f"   {i * 4:4x} {'  ' if x == y else '!='} {x:44.44} | {y}")
    if hidden:
        out.append(f"   ... {hidden} identical")
    return out


def wrong_data(linked: Path, placed: list) -> list[str]:
    """The words of the function's own data (float literals, jump tables, strings) that differ from retail's at the
    same address. The code can be identical with a wrong constant: it only holds the constant's address."""
    secs = {s.name: s for s in ELFFile(open(linked, "rb")).iter_sections()}
    out = []
    for i, (sec, base) in enumerate(placed):
        s = secs.get(f".fdata{i}")
        if s is None or s["sh_type"] != "SHT_PROGBITS":
            continue
        got = s.data()
        want = read_at(ORIG, base, len(got))
        for o in range(0, len(got), 4):
            a, b = want[o:o + 4], got[o:o + 4]
            if a == b:
                continue
            line = f"{sec}+{o:#x} (0x{base + o:08X}): retail {a[::-1].hex()}, ours {b[::-1].hex()}"
            if sec.startswith(".lit4") and len(a) == len(b) == 4:
                line += f"  (retail {struct.unpack('<f', a)[0]:.9g}f, ours {struct.unpack('<f', b)[0]:.9g}f)"
            out.append(line)
    return out


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    src = Path(sys.argv[1]).resolve()
    json_output = "--json" in sys.argv[2:]
    # --cflag=-fwritable-strings: try a flag on this file (the build's flags stay those of config/cflags.txt)
    extra = [arg.split("=", 1)[1] for arg in sys.argv[2:] if arg.startswith("--cflag=")]
    full = "--full" in sys.argv[2:]
    only = [arg for arg in sys.argv[2:] if arg not in ("--json", "--full") and not arg.startswith("--cflag=")]
    OUT.mkdir(parents=True, exist_ok=True)
    outdir = OUT / src.stem
    # Functions outside NONMATCHING blocks come from a compile without -DNONMATCHING, exactly the build's: GCC's
    # CSE hashes symbols by the address of their name, so the text before a function (drafts included) can change
    # its code (compareStatePackets, 2026-10-30). Drafts come from a second compile with -DNONMATCHING. The path
    # is the build's too (relative, as in build.ninja): GCC keeps it in the same memory.
    rel = src.relative_to(ROOT) if ROOT in src.parents else src
    index = {}
    flavours = [(outdir, [])]
    if "NONMATCHING" in src.read_text(errors="replace"):
        flavours.append((outdir / "drafts", ["-DNONMATCHING"]))
    for d, flags in flavours:
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "eecc.py"), str(rel), str(d), *flags, *extra],
                           capture_output=True, text=True, cwd=ROOT)
        if r.returncode != 0:
            sys.stderr.write(r.stderr)
            sys.exit(1)
        for name, obj in json.loads((d / "index.json").read_text()).items():
            index.setdefault(name, obj)
    (outdir / "index.json").write_text(json.dumps(index, indent=1))  # both, for permute_farm and import_upstream

    orig = elf_syms(ORIG)
    retail = Retail(ORIG)
    # per-file paths: several matchers (agent, candidate service) may run at once
    # 8 MB each, so removed at the end, also when a timeout stops the run (12,514 of them had filled the disk, 2026-12-25)
    fd, name = tempfile.mkstemp(prefix=f"{src.stem}.", suffix=".syms.ld", dir=OUT)
    os.close(fd)
    syms = Path(name)
    atexit.register(syms.unlink, missing_ok=True)
    signal.signal(signal.SIGTERM, lambda *_: sys.exit(1))
    syms_ld(path=syms)
    linked = OUT / (src.stem + ".elf")
    script = OUT / f"{src.stem}.ld"

    total = ok = 0
    results = {}
    listings = []  # (summary line, diff lines) of the misses
    for name, obj in index.items():
        obj = ROOT / obj if not Path(obj).is_absolute() else Path(obj)
        pretty = name if os.environ.get("FAYDARK_MATCH_MANGLED") else demangle(name).pretty  # mangled names for scripts
        if only and not any(k in name or k in pretty for k in only):
            continue
        total += 1
        if name not in orig:
            print(f"?? {pretty}: not in retail (wrong name/signature: {name})")
            results[name] = False
            continue
        oaddr, osize, _ = orig[name]
        e = ELFFile(open(obj, "rb"))
        text = next((x for x in e.iter_sections() if x.name.startswith(".text") and x["sh_size"]), None)
        size = text["sh_size"] if text is not None else 0
        sections = [f"  .text 0x{oaddr:08X} : {{ {obj}(.text*) }}"]
        placed = sorted(placements(obj, name, retail).items())
        for i, (sec, base) in enumerate(placed):
            sections.append(f"  .fdata{i} 0x{base:08X} : {{ {obj}({sec}) }}")
        script.write_text(f"""INCLUDE {syms}
SECTIONS {{
{chr(10).join(sections)}
  /DISCARD/ : {{ *(.reginfo) *(.mdebug*) *(.pdr) *(.comment) *(.gnu.attributes) *(.MIPS.abiflags) *(.eh_frame) }}
}}
""")
        Path(linked).unlink(missing_ok=True)  # a link that fails must not leave the function compared before
        r = subprocess.run([f"{BIN}ld", "-EL", "-m", "elf32lr5900", "-nostdlib", "--no-check-sections", "-e", "0",
                            "--noinhibit-exec", "-T", str(script), "-o", str(linked), str(obj)],
                           capture_output=True, text=True)
        for l in sorted({l for l in r.stderr.splitlines() if "undefined reference" in l})[:5]:
            print("  ! " + l.split(": ", 1)[-1])
        if not Path(linked).exists():
            print(f"-- {pretty}: the link failed: " + " | ".join(r.stderr.splitlines()[:3]))
            results[name] = False
            continue
        got = read_at(linked, oaddr, size)
        want = read_at(ORIG, oaddr, osize)
        wrong = wrong_data(linked, placed) if got == want else []
        if wrong:
            results[name] = False
            print(f"-- {pretty}: code identical, but {len(wrong)} word(s) of its data differ from retail's:")
            print("\n".join(f"   {l}" for l in wrong[:12]))
            continue
        if got == want:
            ok += 1
            results[name] = True
            print(f"OK {pretty}")
            continue
        results[name] = False
        a, b = disasm(ORIG, oaddr, osize), disasm(linked, oaddr, size)
        n_same = sum(1 for x, y in zip(a, b) if x == y)
        summary = (f"-- {pretty}: {n_same}/{len(a)} instructions identical, size {size:#x} vs {osize:#x}, "
                   f"aligned {aligned(name, a, b)}/{max(len(a), len(b))}")
        listings.append((summary, diff_lines(a, b, full)))
    # several misses and no name filter: their summaries only (the diffs would fill an agent's context)
    brief = not only and not full and len(listings) > 1
    for summary, lines in listings:
        print(summary)
        if not brief:
            print("\n".join(lines))
    if brief:
        print("   (several misses: pass a name filter to see a diff, --full for every instruction)")
    print(f"{ok}/{total} functions match")
    if json_output:
        print("MATCH_JSON " + json.dumps(results, sort_keys=True))


if __name__ == "__main__":
    main()
