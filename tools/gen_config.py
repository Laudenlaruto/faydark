#!/usr/bin/env python3
"""Generate the splat config and symbol list from the original SLUS_205.65 ELF.

The retail ELF ships with its full symbol table, so we can recover:
  * every function/object name, address and size  -> config/symbol_addrs.txt
  * translation-unit boundaries via the `gcc2_compiled.` marker GCC 2.x emits
    at the start of every object's .text           -> one asm file per TU

splat input ("packed" image): the ELF's loadable memory with the large zero
holes (bss etc.) removed. Each region keeps its exact memory layout:

    R1  0x00100000-0x004867DE  .text .vutext .ctors .dtors .reginfo .data
                               .eh_frame .rodata .gcc_except_table .lit4 .sdata
    R2  0x008EAB1C-0x008EAB74  .srsctors .srsdtors
    R3  0x01000000-0x013590AC  .srs   (second code region)
    R4  0x01E00000-0x01F18200  .loadScreenSection

Usage: tools/gen_config.py iso/SLUS_205.65
"""

from __future__ import annotations

import argparse
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

from elftools.elf.elffile import ELFFile

sys.path.insert(0, str(Path(__file__).parent))
from gcc2_demangle import demangle  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
BASENAME = "SLUS_205.65"
ELF_SHA1 = "89fc400cf533d3eacca4264c8c315ad30d9fd735"

SKIP_NAMES = {"gcc2_compiled.", "__gnu_compiled_c", "__gnu_compiled_cplusplus", "force_to_data"}


def load(elf_path: Path):
    f = ELFFile(open(elf_path, "rb"))
    secs = {s.name: s for s in f.iter_sections()}
    idx = {i: s.name for i, s in enumerate(f.iter_sections())}
    syms = []
    for order, s in enumerate(f.get_section_by_name(".symtab").iter_symbols()):
        if not s.name or not isinstance(s["st_shndx"], int):
            continue
        syms.append(dict(
            name=s.name, addr=s["st_value"], size=s["st_size"],
            type=s["st_info"]["type"], bind=s["st_info"]["bind"],
            sec=idx.get(s["st_shndx"], "?"), order=order,
        ))
    files = [(order, s.name) for order, s in enumerate(f.get_section_by_name(".symtab").iter_symbols())
             if s["st_info"]["type"] == "STT_FILE"]
    syms += static_funcs(len(syms))
    sizes = {l.split()[0]: l.split()[1:] for l in (ROOT / "config" / "symbol_sizes.txt").read_text().splitlines()
             if l.strip() and not l.startswith("#")}
    for s in syms:
        if s["name"] in sizes:
            old, new = (int(x, 16) for x in sizes[s["name"]])
            assert s["size"] == old, f"config/symbol_sizes.txt: {s['name']} has the size 0x{s['size']:X}"
            s["size"] = new
    return f, secs, syms, files


def static_funcs(order: int) -> list[dict]:
    """config/static_funcs.txt: file-static functions the ELF has no symbol for (`<name> <addr> <size>` per line).
    Without a name the split counts one as part of the function before it, so that function could not be decompiled
    without dropping it from the link."""
    path = ROOT / "config" / "static_funcs.txt"
    out = []
    for line in (path.read_text().splitlines() if path.exists() else []):
        fields = line.split("#", 1)[0].split()
        if fields:
            addr = int(fields[1], 16)  # unk_<ADDR>: a table without a name, not code
            out.append(dict(name=fields[0], addr=addr, size=int(fields[2], 16),
                            type="STT_OBJECT" if fields[0].startswith("unk_") else "STT_FUNC", bind="STB_LOCAL",
                            sec=".srs" if addr >= 0x01000000 else ".text", order=order + len(out)))
    return out


def sanitize(name: str) -> str:
    name = re.sub(r"<.*", "", name)          # drop template args
    name = name.replace("::", "_")
    name = re.sub(r"[^A-Za-z0-9_]", "_", name)
    name = re.sub(r"_+", "_", name).strip("_")
    return name[:48] or "unk"


def _inside_fn(syms, section):
    import bisect
    spans = sorted((s["addr"], s["addr"] + s["size"]) for s in syms if s["type"] == "STT_FUNC" and s["sec"] == section)
    keys = [x for x, _ in spans]

    def inside(addr):
        i = bisect.bisect_left(keys, addr) - 1
        return i >= 0 and spans[i][0] < addr < spans[i][1]
    return inside


def split_code_section(syms, section: str, start: int, end: int, data: bytes, classify: bool,
                       data_after: int | None = None):
    """Split a code section into pieces: [(addr, kind)] with kind 'code' or 'data'.

    Pieces start at every `gcc2_compiled.` marker (one per object file GCC
    compiled). With `classify`, code/data transitions also start pieces:
    function symbols (and asm NOTYPE labels) are code, object symbols are data,
    and non-zero bytes after a function's end that no symbol covers are data
    (string literals, constants of linkonce sections, ...).
    """
    inside = _inside_fn(syms, section)
    markers = {s["addr"] for s in syms if s["name"] == "gcc2_compiled." and s["sec"] == section}
    markers = {m for m in markers if start <= m < end and not inside(m)} | {start}
    if not classify:
        return [(m, "code") for m in sorted(markers)]

    items = []
    for s in syms:
        if s["sec"] != section or s["name"] in SKIP_NAMES or s["name"].startswith("$L"):
            continue
        if s["type"] == "STT_FUNC":
            # DNAS2 (SCE's disc authentication library) ships these functions
            # encrypted; they are decrypted at runtime, so keep them as raw bytes.
            kind = "blob" if re.match(r"_+sce_dnas2_symbol", s["name"]) else "code"
            items.append((s["addr"], s["size"], kind))
        elif s["type"] == "STT_OBJECT":
            items.append((s["addr"], s["size"], "data"))
        elif s["type"] == "STT_NOTYPE":
            name = s["name"]
            if re.match(r"\.vu|\.dma|\.vif|_\$", name):
                # VU microcode and DMA/VIF packets assembled by dvp-as: not EE code
                kind = "bloblabel"
            elif re.match(r"__(EH_)?FRAME_|__CTOR_|__DTOR_", name) or (data_after is not None and s["addr"] >= data_after):
                # exception-frame tables, and file-static data in the data tail
                kind = "datalabel"
            else:
                kind = "label"  # hand-written asm code
            items.append((s["addr"], 0, kind))
    items.sort()

    pieces = []  # (addr, kind)

    def put(addr, kind):
        if not pieces or pieces[-1][1] != kind:
            pieces.append((addr, kind))

    cur = start
    last = "code"
    for addr, size, kind in items + [(end, 0, "end")]:
        if addr > cur:
            gap = data[cur - start:addr - start]
            if last == "label" or (last == "code" and not any(gap)):
                put(cur, "code")
            elif last in ("blob", "bloblabel"):
                put(cur, "blob")
            else:
                put(cur, "data")
        if kind == "end":
            break
        k = {"label": "code", "datalabel": "data", "bloblabel": "blob"}.get(kind, kind)
        if addr >= cur:
            put(addr, k)
        cur = max(cur, addr + size)
        last = kind

    # Re-split code pieces at object-file markers.
    out = []
    bounds = [p[0] for p in pieces] + [end]
    for i, (a, kind) in enumerate(pieces):
        out.append((a, kind))
        if kind == "code":
            for m in sorted(markers):
                if a < m < bounds[i + 1]:
                    out.append((m, "code"))
    out.sort()
    # drop zero-length pieces
    res = []
    for i, p in enumerate(out):
        nxt = out[i + 1][0] if i + 1 < len(out) else end
        if nxt > p[0]:
            res.append(p)
    return res


def name_pieces(syms, pieces, end, used: set[str]):
    funcs = sorted((s for s in syms if s["type"] == "STT_FUNC"), key=lambda s: s["addr"])
    objs = sorted((s for s in syms if s["type"] == "STT_OBJECT"), key=lambda s: s["addr"])
    fkeys = [f["addr"] for f in funcs]
    okeys = [o["addr"] for o in objs]
    import bisect
    out = []
    for i, (a, kind) in enumerate(pieces):
        b = pieces[i + 1][0] if i + 1 < len(pieces) else end
        if kind == "blob":
            members = funcs[bisect.bisect_left(fkeys, a):bisect.bisect_left(fkeys, b)]
            guess = "blob_" + (members[0]["name"] if members else f"{a:08X}")
            count = len(members)
        elif kind == "code":
            members = funcs[bisect.bisect_left(fkeys, a):bisect.bisect_left(fkeys, b)]
            classes = Counter()
            gctor = None
            for m in members:
                d = demangle(m["name"])
                if d.kind in ("global_ctor", "global_dtor"):
                    gctor = d
                elif d.cls and d.kind in ("method", "ctor", "dtor", "operator") and "<" not in d.cls:
                    classes[d.cls] += 1
            if classes:
                guess = classes.most_common(1)[0][0]
            elif gctor is not None and (gctor.cls or gctor.name):
                guess = gctor.cls or gctor.name
            elif members:
                d = demangle(members[0]["name"])
                guess = d.name or d.raw
            else:
                guess = f"unk_{a:08X}"
            count = len(members)
        else:
            members = objs[bisect.bisect_left(okeys, a):bisect.bisect_left(okeys, b)]
            guess = "data_" + (demangle(members[0]["name"]).pretty if members else f"{a:08X}")
            count = len(members)
        base = sanitize(guess)
        name = base
        suffix = 2
        # Generated paths must also be unique on case-insensitive filesystems.
        while name.casefold() in used:
            name = f"{base}_{suffix}"
            suffix += 1
        used.add(name.casefold())
        out.append((a, kind, name, count))
    return out


def write_symbols(syms, path: Path):
    """symbol_addrs.txt: one unique name per address, unique names overall."""
    prio = {"STT_FUNC": 0, "STT_OBJECT": 1, "STT_NOTYPE": 2}
    bindp = {"STB_GLOBAL": 0, "STB_WEAK": 1, "STB_LOCAL": 2}
    cand = [s for s in syms
            if s["name"] not in SKIP_NAMES
            and not s["name"].startswith("$L")
            and s["sec"] not in ("SHN_ABS", "?")
            and not s["sec"].startswith(".DVP")
            and s["type"] in prio]
    name_count = Counter(s["name"] for s in cand)
    by_addr = defaultdict(list)
    for s in cand:
        by_addr[s["addr"]].append(s)

    lines = [
        "// Generated by tools/gen_config.py from the retail ELF symbol table.",
        "// Names are the original GCC 2.x mangled names (demangle with tools/gcc2_demangle.py).",
        "// Duplicate local names (file-static symbols) get an _<ADDR> suffix.",
        "",
    ]
    seen = set()
    for addr in sorted(by_addr):
        group = sorted(by_addr[addr], key=lambda s: (prio[s["type"]], bindp[s["bind"]], -s["size"], s["name"]))
        s = group[0]
        name = s["name"]
        if name_count[name] > 1 or name in seen:
            name = f"{name}_{addr:08X}"
        seen.add(name)
        attrs = []
        if s["type"] == "STT_FUNC":
            attrs.append("type:func")
        if s["size"]:
            attrs.append(f"size:0x{s['size']:X}")
        if len(name) > 200 or re.search(r'[<>:"/\\|?*]', name):
            attrs.append(f"filename:{name[:120]}_{addr:08X}")
        aliases = sorted({g["name"] for g in group[1:]} - {s["name"]})
        if aliases:
            # splat parses everything after `//` as attributes, so aliases get their own line
            lines.append(f"// 0x{addr:08X} also named: " + ", ".join(aliases))
        line = f"{name} = 0x{addr:08X};"
        if attrs:
            line += " // " + " ".join(attrs)
        lines.append(line)
    path.write_text("\n".join(lines) + "\n")
    return len(by_addr)


def load_decompiled():
    """config/decompiled.txt: one matched function per line, `<mangled name> <source>`:

        lumpInitNames__FPv   src/main/resource.cpp

    Returns [(symbol, source)] in file order."""
    out = []
    path = ROOT / "config" / "decompiled.txt"
    if path.exists():
        for line in path.read_text().splitlines():
            line = line.split("#")[0].strip()
            if line:
                sym, src = line.split()
                out.append((sym, src))
    return out


def decompiled_runs(syms, section=".text", end_of_text=0x31B510, first=0):
    """Group the decompiled functions of one code section into runs of adjacent functions.

    Each function covers [address, next function's address), so alignment
    padding goes with it. Returns [(start, end, run_name, src, [symbols])];
    run names are numbered from `first`."""
    funcs = sorted({(s["addr"], s["name"]) for s in syms if s["type"] == "STT_FUNC" and s["sec"] == section})
    # a function ends where the next symbol starts, data objects included: newlib's p_environ sits between
    # _getenv_r and strcspn in .srs, and a run that swallowed it lost its definition
    addrs = sorted({s["addr"] for s in syms if s["type"] in ("STT_FUNC", "STT_OBJECT") and s["sec"] == section})
    by_name = {n: a for a, n in funcs}
    code = {s["name"] for s in syms if s["type"] == "STT_FUNC" and s["sec"] in (".text", ".srs")}
    import bisect
    items = []
    by_addr_name = {(n, a) for a, n in funcs}
    for sym, src in load_decompiled():
        m = re.fullmatch(r"(.+)_([0-9A-F]{8})", sym)
        if m and (m.group(1), int(m.group(2), 16)) in by_addr_name:
            a = int(m.group(2), 16)  # a duplicate static, spelled name_<ADDR> as in config/symbol_addrs.txt
        elif sym in by_name:
            a = by_name[sym]
        elif sym in code or (m and any(s["name"] == m.group(1) for s in syms)):
            continue  # a function of the other code section
        else:
            raise SystemExit(f"config/decompiled.txt: {sym} is not a .text or .srs function")
        i = bisect.bisect_right(addrs, a)
        end = addrs[i] if i < len(addrs) else end_of_text
        items.append((a, end, sym, src))
    items.sort()
    runs = []
    for a, end, sym, src in items:
        if runs and runs[-1][1] == a and runs[-1][3] == src:
            runs[-1][1] = end
            runs[-1][4].append(sym)
            runs[-1][5] = a
        else:
            runs.append([a, end, None, src, [sym], a])
    for i, r in enumerate(runs, first):
        r[2] = f"decomp/{Path(r[3]).stem}_{i:03d}"
    return [tuple(r) for r in runs]


def apply_decompiled(pieces, runs, zeros=lambda a, b: True):
    """Cut decompiled runs out of the surrounding asm pieces. zeros(a, b): is retail zero from a to b?"""
    pts = dict(pieces)
    for start, end, _name, _src, _syms, last in runs:
        for addr in list(pts):
            # data after the run's last function stays (libio's _IO_outfloat: its jump table follows it in .srs,
            # without a symbol; the function's own copy is placed on top of it by tools/place_data.py)
            if start < addr < end and not (addr > last and pts[addr] == "data"):
                del pts[addr]
            elif start < addr < end and addr % 8 and zeros(addr, (addr + 7) & ~7):
                # the function's object is padded to 8 bytes: the data piece starts after the padding (not istream::gets:
                # its exception data, aligned to 4, begins right behind it; configure.py leaves the ALIGN(8) out there)
                del pts[addr]
                pts[(addr + 7) & ~7] = "data"
        pts[start] = "cpp"
        pts.setdefault(end, "code")
    return sorted(pts.items())


REGIONS = [
    # (vram_start, vram_end). Ends are padded (with bytes that are zero in the
    # original memory image) so that every region starts 16-byte aligned in the
    # packed file: R1 .sdata really ends at 0x004867DE, R3 .srs at 0x013590AC.
    (0x00100000, 0x004867E8),
    (0x008EAB1C, 0x008EAB74),
    (0x01000000, 0x013590B0),
    (0x01E00000, 0x01F18200),
]


def rom_of(vram: int) -> int:
    off = 0
    for a, b in REGIONS:
        if a <= vram <= b:
            return off + (vram - a)
        off += b - a
    raise ValueError(hex(vram))


def build_packed(elf, out: Path):
    """Packed splat input built from the ELF's allocatable sections."""
    data = bytearray()
    for a, b in REGIONS:
        region = bytearray(b - a)
        for s in elf.iter_sections():
            if not (s["sh_flags"] & 2) or s["sh_type"] == "SHT_NOBITS" or s["sh_size"] == 0:
                continue
            sa = s["sh_addr"]
            if a <= sa < b:
                d = s.data()
                region[sa - a:sa - a + len(d)] = d
        data += region
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(bytes(data))
    return data


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("elf", type=Path)
    args = ap.parse_args()

    import hashlib
    raw = args.elf.read_bytes()
    if hashlib.sha1(raw).hexdigest() != ELF_SHA1:
        sys.exit(f"{args.elf}: unexpected sha1 (want {ELF_SHA1})")

    elf, secs, syms, _files = load(args.elf)
    packed = build_packed(elf, ROOT / "build" / f"{BASENAME}.packed")
    packed_sha1 = hashlib.sha1(packed).hexdigest()

    nsyms = write_symbols(syms, ROOT / "config" / "symbol_addrs.txt")

    used = set()
    text = secs[".text"]
    t_pieces = split_code_section(syms, ".text", text["sh_addr"], 0x31B510, b"", classify=False)
    runs = decompiled_runs(syms)
    t_pieces = apply_decompiled(t_pieces, runs)
    text_tus = name_pieces([s for s in syms if s["sec"] == ".text"], t_pieces, 0x31B510, used)
    run_name = {r[0]: r[2] for r in runs}
    text_tus = [(a, k, run_name[a] if a in run_name else n, c) for a, k, n, c in text_tus]
    srs = secs[".srs"]
    s_pieces = split_code_section(syms, ".srs", srs["sh_addr"], 0x013590B0, srs.data() + b"\0" * 4, classify=True,
                                  data_after=0x0118E53C)  # end of the contiguous .srs code block
    # decompiled .srs functions (zlib...): same as .text, numbered after its runs
    srs_runs = decompiled_runs(syms, ".srs", 0x0118E53C, first=len(runs))
    s_pieces = apply_decompiled(s_pieces, srs_runs, lambda a, b: not any(srs.data()[a - srs["sh_addr"]:b - srs["sh_addr"]]))
    srs_tus = name_pieces([s for s in syms if s["sec"] == ".srs"], s_pieces, 0x013590B0, used)
    run_name.update({r[0]: r[2] for r in srs_runs})
    srs_tus = [(a, k, run_name[a] if a in run_name else n, c) for a, k, n, c in srs_tus]
    import json
    (ROOT / "build").mkdir(exist_ok=True)
    (ROOT / "build" / "decompiled.json").write_text(json.dumps(
        {r[2]: {"src": r[3], "symbols": r[4], "start": r[0], "end": r[1]} for r in runs + srs_runs}, indent=1))

    def sub(vram, kind, name, extra=""):
        return f"      - [0x{rom_of(vram):06X}, {kind}, {name}]{extra}\n"

    y = []
    y.append(f"""\
name: Champions of Norrath (USA)
# sha1 of the packed splat input (see tools/gen_config.py), not of the ELF itself.
sha1: {packed_sha1}
options:
  basename: {BASENAME}
  target_path: build/{BASENAME}.packed
  elf_path: build/{BASENAME}.elf
  base_path: ..
  platform: ps2
  compiler: EEGCC

  gp_value: 0x004879F0
  ld_gp_expression: main_LIT4_START + 0x7FF0

  asm_path: asm
  src_path: src
  build_path: build
  ld_script_path: linker_scripts/{BASENAME}.ld
  ld_dependencies: False
  ld_wildcard_sections: True
  ld_bss_contains_common: True
  subalign: 4

  create_asm_dependencies: False
  find_file_boundaries: False
  pair_rodata_to_text: False
  migrate_rodata_to_functions: False
  o_as_suffix: True

  symbol_addrs_path:
    - config/symbol_addrs.txt
  undefined_funcs_auto_path: linker_scripts/undefined_funcs_auto.txt
  undefined_syms_auto_path: linker_scripts/undefined_syms_auto.txt

  string_encoding: ASCII
  data_string_encoding: ASCII
  rodata_string_guesser_level: 2
  data_string_guesser_level: 2
  named_regs_for_c_funcs: False
  create_c_files: False
  disasm_unknown: True

  section_order:
    - .text
    - .vutext
    - .ctors
    - .dtors
    - .reginfo
    - .data
    - .eh_frame
    - .rodata
    - .gcc_except_table
    - .lit4
    - .sdata
    - .sbss
    - .bss

  auto_link_sections:
    - .data
    - .rodata
    - .sdata
    - .sbss
    - .bss

segments:
  - name: main
    type: code
    start: 0x{rom_of(0x100000):06X}
    vram: 0x00100000
    subsegments:
""")
    for a, kind, name, n in text_tus:
        if kind == "cpp":
            y.append(sub(a, "cpp", name, "  # decompiled, see config/decompiled.txt"))
        else:
            y.append(sub(a, "asm", f"main/{name}", f"  # {n} funcs"))
    y.append(f"      - {{ start: 0x{rom_of(0x31B510):06X}, type: textbin, name: main/vutext, linker_section: .vutext }}\n")
    y.append(f"      - {{ start: 0x{rom_of(0x31F250):06X}, type: databin, name: main/ctors, linker_section: .ctors }}\n")
    y.append(f"      - {{ start: 0x{rom_of(0x31F3EC):06X}, type: databin, name: main/dtors, linker_section: .dtors }}\n")
    y.append(f"      - {{ start: 0x{rom_of(0x31F420):06X}, type: databin, name: main/reginfo, linker_section: .reginfo_data }}\n")
    y.append(sub(0x31F480, "data", "main/data"))
    y.append(f"      - {{ start: 0x{rom_of(0x453970):06X}, type: databin, name: main/eh_frame, linker_section: .eh_frame }}\n")
    y.append(sub(0x454300, "rodata", "main/rodata"))
    y.append(f"      - {{ start: 0x{rom_of(0x47F800):06X}, type: databin, name: main/gcc_except_table, linker_section: .gcc_except_table, linker_section_order: .gcc_except_table }}\n")
    y.append(sub(0x47FA00, "lit4", "main/lit4"))
    y.append(sub(0x483200, "sdata", "main/sdata"))

    r1_end = rom_of(0x004867E8)
    y.append(f"""
  - name: sbss
    type: code
    start: 0x{r1_end:06X}
    vram: 0x00486800
    bss_size: 0x600
    subsegments:
      - {{ type: sbss, vram: 0x00486800, name: main/sbss }}

  - name: bss
    type: code
    start: 0x{r1_end:06X}
    vram: 0x00486E00
    bss_size: 0x463D1C
    subsegments:
      - {{ type: bss, vram: 0x00486E00, name: main/bss }}

  - name: srsctors
    type: code
    start: 0x{rom_of(0x8EAB1C):06X}
    vram: 0x008EAB1C
    subsegments:
      - {{ start: 0x{rom_of(0x8EAB1C):06X}, type: databin, name: srs/srsctors, linker_section: .srsctors }}
      - {{ start: 0x{rom_of(0x8EAB58):06X}, type: databin, name: srs/srsdtors, linker_section: .srsdtors }}

  - name: COMMON
    type: code
    start: 0x{rom_of(0x8EAB74):06X}
    vram: 0x008EAB78
    bss_size: 0x1DA4
    subsegments:
      - {{ type: bss, vram: 0x008EAB78, name: main/common }}

  - name: srs
    type: code
    start: 0x{rom_of(0x1000000):06X}
    vram: 0x01000000
    subsegments:
""")
    for a, kind, name, n in srs_tus:
        if kind == "cpp":
            y.append(sub(a, "cpp", name, "  # decompiled, see config/decompiled.txt"))
        elif kind == "code":
            y.append(sub(a, "asm", f"srs/{name}", f"  # {n} funcs"))
        elif kind == "blob":
            y.append(f"      - {{ start: 0x{rom_of(a):06X}, type: textbin, name: srs/{name}, linker_section_order: .text }}  # {n} encrypted funcs\n")
        else:
            y.append(f"      - {{ start: 0x{rom_of(a):06X}, type: data, name: srs/{name}, linker_section_order: .text }}  # {n} objects\n")
    y.append(f"""
  - name: loadScreenSection
    type: code
    start: 0x{rom_of(0x1E00000):06X}
    vram: 0x01E00000
    subsegments:
      - {{ start: 0x{rom_of(0x1E00000):06X}, type: databin, name: loadscreen/loadScreenSection, linker_section: .loadScreenSection }}

  - [0x{len(packed):X}]
""")
    (ROOT / "config" / f"{BASENAME}.yaml").write_text("".join(y))
    print(f"packed image: {len(packed):#x} bytes, sha1 {packed_sha1}")
    print(f"symbols: {nsyms}")
    k = Counter(p[1] for p in srs_tus)
    print(f"pieces: {len(text_tus)} code in .text; {k['code']} code + {k['data']} data + {k['blob']} blob in .srs")


if __name__ == "__main__":
    main()
