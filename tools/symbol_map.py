#!/usr/bin/env python3
"""Build an organised map of the game's code from the retail symbol table.

Outputs
  build/symbol_map.json   everything below, machine-readable
  docs/symbol-map.md      human-readable overview

Recovered
  * translation units (same pieces as the splat config) with their functions
  * a subsystem label per unit (game, Snowblind engine, SCE SDK, network, ...)
  * C++ classes: methods, ctors/dtors, static members
  * class hierarchy, from the GCC 2 RTTI functions: `__tf<Derived>` calls
    `__tf<Base>` for each base class before registering itself
  * virtual tables: slot order and which slots each class overrides

    tools/symbol_map.py iso/SLUS_205.65
"""

from __future__ import annotations

import argparse
import bisect
import json
import re
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

from elftools.elf.elffile import ELFFile

sys.path.insert(0, str(Path(__file__).parent))
import gen_config  # noqa: E402
from gcc2_demangle import demangle  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent

# --- subsystem classification ---------------------------------------------------

SUBSYSTEM_RULES = [
    # (label, regex on raw symbol name, regex on demangled class)
    ("SCE SDK (Sony runtime libraries)", r"^_*[sS]ce|^_*sce_|^isce|^_?sif|^Sif|^DmaSync|^_?Init(TLB|_)|^(Create|Delete|Start|Exit|Sleep|Wakeup|Signal|Wait|Poll|Refer|Change|Rotate|Release|Suspend|Resume|iSignal|iWakeup|iRelease)[A-Z]\w*(Thread|Sema|Event|Alarm|Intc|Dmac)|^(Add|Remove|Enable|Disable)(Intc|Dmac)|^_?(Flush|Reset|Sync)(Cache|EE)|^GsPutIMR|^SetGsCrt|^_?InitHeap|^Deci2|^_?Exec(PS2|OSD)|^LoadExecPS2|^GetMemorySize|^(i?)Set(Syscall|VTLBRefillHandler|VCommonHandler|Alarm|Osd)|^_?ps2|DNAS|^_?dnas", None),
    ("Video playback (SCE libmpeg / PSS)", r"^_?(motionComp|getAllRefs|getRef|type2id|id2type|initSeq|lastFrame|clearOnce|doCSC|ch3dma|playPss|videoCallback|nodataCallback|sceMpeg|sceIpu|_?ipu|mpeg|Mpeg|pss|Pss)", None),
    ("Crypto (RSA BSAFE / OpenSSL)", r"^(mp_|rijndael|crypto_|pk_|dsa_|rsa_|ssl|SSL|tls|BER|DER|OP_|AH[A-Z]|X509|EVP|ASN1|d2i|i2d|BN|RSA|DSA|DH|PEM|PKCS\d*|SSL|TLS|ERR|BIO|OBJ|CRYPTO|HMAC|SHA\d*|MD[245]|DES|RC[245]|A_|B_|ALG_|AIT_|AM_|AHChoose|KIT_|T_|ITEM_|_A_|_ASN|DER_|BER_|bsafe|R_|CMP_)", None),
    ("libxml2", r"^(xml|html|xmlXPath|xmlSAX|_xml|xpath|nanohttp|nanoftp|UTF8(?!_)|UTF16(?!_)|isolat|asciiTo|externalSubset|internalSubset|startElement|endElement|startDocument|endDocument|attributeDecl|elementDecl|entityDecl|notationDecl|unparsedEntityDecl|ignorableWhitespace|processingInstruction|cdataBlock|characters$|attribute$|reference$|comment$|getEntity|getParameterEntity|resolveEntity|isStandalone|hasInternalSubset|hasExternalSubset|setDocumentLocator)", None),
    ("zlib", r"^(adler32|crc32|deflate|inflate|_tr_|zcalloc|zcfree|zError|zlib|compress|uncompress|get_crc_table|gz|huft_|pqdownheap|gen_bitlen|build_tree|gen_codes|send_tree|scan_tree|compress_block|bi_|longest_match|fill_window|lm_init|check_header|destroy$|getLong|putLong)", None),
    ("Network stack (inet/ppp/sockets)", r"^(inet_|sceInsock|socket|connect$|bind$|listen$|accept$|recv|send$|sendto|select$|gethostby|getaddrinfo|ppp|PPP|lcp|ipcp|chap|pap|dhcp|dns_|tcp_|udp_|ip_|netbuf|my_malloc|my_free|mem_alloc|mem_free|thread_enter|thread_leave|block$|unblock$|socket_info|connection_|peer|nat_|stun_|drdp_|endpoint_|route_|vtree_|buffer_|usocket_|queue_|timer_|packet_|channel_|session_)", r"^(TcpConnection|TcpManager|UdpConnection|UdpManager)\b"),
    ("Online services (RealmService / GenericAPI)", None, r"^(RealmService|GenericAPI|Base|Plat_Unicode)\b"),
    ("Pawn scripting (AMX)", r"^amx|^_amx|^AMX", None),
    ("C/C++ runtime (newlib, libstdc++, RTTI, EH)", r"^_*(mem(cpy|set|move|cmp|chr)|str\w+|ato[if]|ato[l]|strto\w+|f?printf|s?n?printf|v\w*printf|scanf|sscanf|vfscanf|_?malloc|free$|calloc|realloc|_?_?sbrk|abort|exit|_exit|atexit|qsort|bsearch|s?rand|time|clock|is(alpha|digit|space|upper|lower|xdigit|alnum|print|punct|cntrl)|to(lower|upper)|__?sf\w*|_?_?s?fp\w*|_?(f|s|d)?(open|close|read|write|seek|tell|flush)\w*|_?_?swbuf|_?_?srefill|_?_?smakebuf|_?_?sinit|_?_?swsetup|_?_?dtoa\w*|_?_?ultoa|_?_?ltoa|_?_?itoa|_?_?[a-z]+_r$|lib_|__(builtin|rtti|throw|eh|cp|pure_virtual|terminate|default_terminate|unexpected|start_cp|cplus|sjthrow|sjpopnthrow|register_frame|deregister_frame|frame_state|get_eh|empty|do_global|main|gcc|negdi|udivdi|divdi|umoddi|moddi|fix\w+|float\w+|cmpdi|ucmpdi|ashldi|ashrdi|lshrdi|muldi|pack_|unpack_|ad\w+f3|sub\w+f3|mul\w+f3|div\w+f3|neg\w+f2|eq\w+f2|ne\w+f2|gt\w+f2|ge\w+f2|lt\w+f2|le\w+f2|fp_cmp|thenan|make_|_?fpcmp)|terminate|set_terminate|set_unexpected|unexpected|fde_|frame_|init_object|search_object|find_fde|uw_|_IO_|_?_?errno|_?impure|setjmp|longjmp|_?_?ieee\w*|frexp|ldexp|modf|fabs|floor|ceil|fmod|sqrt\w*|sin\w*|cos\w*|tan\w*|atan\w*|asin|acos|exp\w*|log\w*|pow\w*|__kernel\w*|__ieee754\w*|scalbn|copysign|finite|isnan|isinf|rint\w*|matherr|nan|_?_?mprec\w*|_?_?[bB]alloc|_?_?Bfree|_?_?multadd|_?_?s2b|_?_?hi0bits|_?_?lo0bits|_?_?i2b|_?_?multiply|_?_?pow5mult|_?_?lshift|_?_?mcmp|_?_?mdiff|_?_?ulp|_?_?b2d|_?_?d2b|_?_?ratio|_?_?tens|_?_?bigtens|_?_?tinytens|zerobss|_start|_root|ENTRYPOINT)",
     r"^(basic_string|string_char_traits|__default_alloc_template|__malloc_alloc_template|vector|_Rb_tree|_Rb_tree_base_iterator|map|pair|allocator|list|deque|ios|istream|ostream|iostream|streambuf|filebuf|stdiobuf|strstreambuf|istrstream|ostrstream|strstream|istdiostream|ostdiostream|_IO_\w+|_ios_fields|exception|bad_\w+|type_info|__\w+_type_info|__user_type_info|__si_type_info|__class_type_info|__pointer_type_info|__func_type_info|__ptmf_type_info|__ptmd_type_info|__array_type_info|__builtin_type_info|__attr_type_info|__false_type|__true_type|logic_error|runtime_error|domain_error|invalid_argument|length_error|out_of_range|range_error|overflow_error|underflow_error|__eh_\w+|ostream_withassign|istream_withassign|fstreambase|ifstream|ofstream|fstream|stdiostream|parsebuf|indirectbuf|edit_\w+|SimpleList|__alloc)\b"),
    ("Snowblind engine (VI* classes)", r"^_*VI[A-Z_]|^vi[A-Z]", r"^VI[A-Z_]"),
    ("Sound", r"^(lgAud|lgSnd|snd|Snd|sound|Sound|audio|Audio|vag|Vag|midi|Midi|stream[A-Z])", None),
]
SUBSYSTEM_RE = [(label, re.compile(r) if r else None, re.compile(c) if c else None) for label, r, c in SUBSYSTEM_RULES]
GAME = "Game code (Champions of Norrath)"
SDK = "SCE SDK (Sony runtime libraries)"
# Sony's libraries, sceGsResetGraph's to libnet's, stand together here: a unit whose names say nothing (`Copy`, `setup`, `DIntr`) is theirs too
SDK_RANGE = (0x2D0FF8, 0x2E63D0)


def classify_name(name: str):
    d = demangle(name)
    target = d.name if d.kind == "c" else (d.name or name)
    for label, rx, crx in SUBSYSTEM_RE:
        if crx is not None and d.cls and crx.search(d.cls):
            return label
        if rx is not None and (rx.search(name) or (target and rx.search(target))):
            return label
    return None


# --- ELF helpers -------------------------------------------------------------------

class Elf:
    def __init__(self, path: Path):
        self.f = ELFFile(open(path, "rb"))
        self.idx = {i: s.name for i, s in enumerate(self.f.iter_sections())}
        self.secs = [s for s in self.f.iter_sections()
                     if s["sh_flags"] & 2 and s["sh_type"] == "SHT_PROGBITS" and s["sh_size"]]
        self.cache = {s.name: s.data() for s in self.secs}
        self.syms = []
        for order, s in enumerate(self.f.get_section_by_name(".symtab").iter_symbols()):
            if not s.name or not isinstance(s["st_shndx"], int):
                continue
            self.syms.append(dict(name=s.name, addr=s["st_value"], size=s["st_size"],
                                  type=s["st_info"]["type"], bind=s["st_info"]["bind"],
                                  sec=self.idx.get(s["st_shndx"], "?"), order=order))
        self.by_addr = {}
        for s in sorted(self.syms, key=lambda s: ({"STT_FUNC": 0, "STT_OBJECT": 1}.get(s["type"], 2), s["bind"] != "STB_GLOBAL")):
            if s["type"] in ("STT_FUNC", "STT_OBJECT"):
                self.by_addr.setdefault(s["addr"], s["name"])
        self.by_name = {}
        for s in self.syms:
            if s["type"] in ("STT_FUNC", "STT_OBJECT"):
                self.by_name.setdefault(s["name"], s)

    def read(self, addr: int, n: int):
        for s in self.secs:
            if s["sh_addr"] <= addr < s["sh_addr"] + s["sh_size"]:
                o = addr - s["sh_addr"]
                return self.cache[s.name][o:o + n]
        return None


def jal_targets(elf: Elf, addr: int, size: int):
    code = elf.read(addr, size) or b""
    out = []
    for i in range(0, len(code) - 3, 4):
        w = struct.unpack_from("<I", code, i)[0]
        if w >> 26 == 3:  # jal
            out.append(((addr + i) & 0xF0000000) | ((w & 0x03FFFFFF) << 2))
    return out


# --- analysis ----------------------------------------------------------------------

def class_hierarchy(elf: Elf):
    """base classes per class, from __tf<Class> -> __tf<Base> calls."""
    bases = {}
    for s in elf.syms:
        if s["type"] != "STT_FUNC" or not s["name"].startswith("__tf"):
            continue
        d = demangle(s["name"])
        if d.kind != "typeinfo_fn":
            continue
        cls = d.cls
        found = []
        for t in jal_targets(elf, s["addr"], s["size"]):
            tn = elf.by_addr.get(t)
            if tn and tn.startswith("__tf") and tn != s["name"]:
                td = demangle(tn)
                if td.kind == "typeinfo_fn" and td.cls not in found:
                    found.append(td.cls)
        # builtin/pointer type_infos are not classes
        if re.match(r"^(int|char|short|long|float|double|bool|void|unsigned|signed|wchar_t)\b", cls) or cls.endswith(("*", "&")):
            continue
        bases[cls] = found
    return bases


def vtables(elf: Elf):
    out = {}
    for s in elf.syms:
        if s["type"] != "STT_OBJECT":
            continue
        d = demangle(s["name"])
        if d.kind != "vtable" or not s["size"]:
            continue
        raw = elf.read(s["addr"], s["size"])
        if not raw:
            continue
        words = struct.unpack("<%dI" % (len(raw) // 4), raw[: len(raw) // 4 * 4])
        slots = []
        for i in range(1, len(words), 2):
            target = words[i]
            name = elf.by_addr.get(target)
            slots.append(dict(addr=target, name=name, pretty=demangle(name).pretty if name else None))
        key = d.pretty[len("vtable for "):]
        out[key] = dict(symbol=s["name"], addr=s["addr"], cls=d.cls, slots=slots)
    return out


def pieces_with_members(elf: Elf):
    syms = elf.syms
    secs = {s.name: s for s in elf.f.iter_sections()}
    used = set()   # gen_config.name_pieces: casefolded names already taken
    text = secs[".text"]
    tp = gen_config.split_code_section(syms, ".text", text["sh_addr"], 0x31B510, b"", classify=False)
    tt = gen_config.name_pieces([s for s in syms if s["sec"] == ".text"], tp, 0x31B510, used)
    srs = secs[".srs"]
    sp = gen_config.split_code_section(syms, ".srs", srs["sh_addr"], 0x013590B0, srs.data() + b"\0" * 4,
                                       classify=True, data_after=0x0118E53C)
    st = gen_config.name_pieces([s for s in syms if s["sec"] == ".srs"], sp, 0x013590B0, used)

    out = []
    for region, lst, end in (("main", tt, 0x31B510), ("srs", st, 0x013590B0)):
        sec = ".text" if region == "main" else ".srs"
        funcs = sorted((s for s in syms if s["sec"] == sec and s["type"] == "STT_FUNC"), key=lambda s: s["addr"])
        keys = [f["addr"] for f in funcs]
        for i, (a, kind, name, _n) in enumerate(lst):
            b = lst[i + 1][0] if i + 1 < len(lst) else end
            members = funcs[bisect.bisect_left(keys, a):bisect.bisect_left(keys, b)]
            out.append(dict(file=f"{region}/{name}", region=region, kind=kind, start=a, end=b,
                            functions=[dict(name=m["name"], pretty=demangle(m["name"]).pretty,
                                            addr=m["addr"], size=m["size"], bind=m["bind"][4:].lower())
                                       for m in members]))
    return out


def label_piece(p):
    """Library if recognised library functions cover >= 25% of the unit's bytes.

    Third-party code is full of unrecognisable static helpers (`_rix_000`, ...),
    so unrecognised names must not outvote the recognised ones."""
    if p["kind"] == "blob":
        return "SCE SDK (Sony runtime libraries)"
    if not p["functions"]:
        return "Data" if p["kind"] == "data" else GAME
    votes = Counter()
    total = 0
    lab = classify_name(p["file"].split("/", 1)[1])
    for f in p["functions"]:
        size = max(f["size"], 4)
        total += size
        c = classify_name(f["name"])
        if c:
            votes[c] += size
    if lab:
        votes[lab] += total // 4
    if votes:
        best, n = votes.most_common(1)[0]
        if n * 4 >= total:
            return best
    return SDK if SDK_RANGE[0] <= p["start"] < SDK_RANGE[1] else GAME


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("elf", type=Path)
    args = ap.parse_args()
    elf = Elf(args.elf)

    pieces = pieces_with_members(elf)
    for p in pieces:
        p["subsystem"] = label_piece(p)
    func_file = {}
    for p in pieces:
        for f in p["functions"]:
            func_file[f["addr"]] = p["file"]

    # classes
    classes = defaultdict(lambda: dict(methods=[], statics=[], vtable=None, bases=[], derived=[], files=Counter()))
    for s in elf.syms:
        if s["type"] not in ("STT_FUNC", "STT_OBJECT"):
            continue
        d = demangle(s["name"])
        if d.kind in ("method", "ctor", "dtor", "operator", "thunk") and d.cls:
            c = classes[d.cls]
            c["methods"].append(dict(name=s["name"], pretty=d.pretty, kind=d.kind, addr=s["addr"],
                                     size=s["size"], file=func_file.get(s["addr"])))
            if func_file.get(s["addr"]):
                c["files"][func_file[s["addr"]]] += 1
        elif d.kind == "static_member" and d.cls:
            classes[d.cls]["statics"].append(dict(name=s["name"], member=d.name, addr=s["addr"], size=s["size"]))
    hier = class_hierarchy(elf)
    for cls, bs in hier.items():
        classes[cls]["bases"] = bs
        for b in bs:
            classes[b]["derived"].append(cls)
    vts = vtables(elf)
    for key, vt in vts.items():
        cls = vt["cls"]
        # primary vtable has the class's own name; secondary ones ("A in B") are kept on the derived class
        target = key.split(" in ")[-1]
        c = classes[target]
        if c["vtable"] is None or " in " not in key:
            c["vtable"] = dict(symbol=vt["symbol"], addr=vt["addr"], slots=vt["slots"])

    def subsystem_of_class(name):
        c = classes[name]
        if c["files"]:
            f = c["files"].most_common(1)[0][0]
            for p in pieces:
                if p["file"] == f:
                    return p["subsystem"]
        lab = classify_name("x__" + str(len(name)) + name) if "::" not in name and "<" not in name else None
        return lab or GAME

    class_out = {}
    for name in sorted(classes):
        c = classes[name]
        c["methods"].sort(key=lambda m: m["addr"])
        class_out[name] = dict(
            subsystem=subsystem_of_class(name),
            bases=c["bases"], derived=sorted(set(c["derived"])),
            methods=c["methods"], statics=c["statics"], vtable=c["vtable"],
            files=[f for f, _ in c["files"].most_common()],
        )

    # mark overrides: a slot is overridden by this class if the slot target is its own method
    for name, c in class_out.items():
        if c["vtable"]:
            for slot in c["vtable"]["slots"]:
                d = demangle(slot["name"]) if slot["name"] else None
                slot["own"] = bool(d and d.cls == name)

    stats = dict(
        functions=sum(len(p["functions"]) for p in pieces),
        files=sum(1 for p in pieces if p["kind"] == "code"),
        classes=len(class_out),
        with_vtable=sum(1 for c in class_out.values() if c["vtable"]),
        by_subsystem={},
    )
    sub_bytes = Counter()
    sub_funcs = Counter()
    sub_files = Counter()
    for p in pieces:
        sub_bytes[p["subsystem"]] += p["end"] - p["start"]
        sub_funcs[p["subsystem"]] += len(p["functions"])
        sub_files[p["subsystem"]] += 1
    for k in sub_bytes:
        stats["by_subsystem"][k] = dict(bytes=sub_bytes[k], functions=sub_funcs[k], files=sub_files[k])

    data = dict(stats=stats, files=pieces, classes=class_out)
    out = ROOT / "build" / "symbol_map.json"
    out.parent.mkdir(exist_ok=True)
    out.write_text(json.dumps(data, indent=None, separators=(",", ":")))
    write_markdown(data, ROOT / "docs" / "symbol-map.md")
    print(f"wrote {out} and docs/symbol-map.md")
    print(json.dumps(stats, indent=2))


def write_markdown(data, path: Path):
    st = data["stats"]
    cls = data["classes"]
    L = []
    L.append("# Champions of Norrath — code map\n")
    L.append("Generated by `tools/symbol_map.py` from the retail `SLUS_205.65` symbol table "
             "(the shipped executable is not stripped). Regenerate any time; nothing here is hand-edited.\n")
    L.append(f"- **{st['functions']:,}** named functions in **{st['files']:,}** code units "
             f"(one per original object file, split on GCC's `gcc2_compiled.` markers)")
    L.append(f"- **{st['classes']:,}** C++ classes, **{st['with_vtable']:,}** with virtual tables\n")
    L.append("## Subsystems\n")
    L.append("| Subsystem | Code+data | Functions | Units |")
    L.append("|---|---:|---:|---:|")
    for k, v in sorted(st["by_subsystem"].items(), key=lambda kv: -kv[1]["bytes"]):
        L.append(f"| {k} | {v['bytes'] / 1024:,.0f} KB | {v['functions']:,} | {v['files']:,} |")
    L.append("")

    # game class hierarchy (roots that have game descendants)
    L.append("## Game class hierarchy\n")
    L.append("Recovered from RTTI: each `__tf<Class>()` calls its base classes' `__tf` first.\n")
    game = {n for n, c in cls.items() if c["subsystem"] == GAME}

    def tree(n, depth, seen):
        if n in seen or depth > 8:
            return
        seen.add(n)
        c = cls.get(n, {})
        nm = len(c.get("methods", []))
        L.append("  " * depth + f"- `{n}` ({nm} methods)")
        for d in sorted(c.get("derived", [])):
            tree(d, depth + 1, seen)

    roots = sorted(n for n in game if not cls[n]["bases"] and cls[n]["derived"])
    seen = set()
    for r in sorted(roots, key=lambda r: -len(cls[r]["derived"])):
        tree(r, 0, seen)
    L.append("")

    L.append("## Largest game classes\n")
    L.append("| Class | Base | Methods | Virtual slots | Units |")
    L.append("|---|---|---:|---:|---|")
    big = sorted(game, key=lambda n: (-len(cls[n]["methods"]), n))[:60]
    for n in big:
        c = cls[n]
        vt = len(c["vtable"]["slots"]) if c["vtable"] else 0
        L.append(f"| `{n}` | {', '.join(f'`{b}`' for b in c['bases']) or '—'} | {len(c['methods'])} | {vt} | "
                 f"{', '.join(f'`{f}`' for f in c['files'][:3])} |")
    L.append("")

    L.append("## Engine classes (Snowblind `VI*`)\n")
    eng = sorted((n for n, c in cls.items() if c["subsystem"].startswith("Snowblind")), key=lambda n: (-len(cls[n]["methods"]), n))
    L.append(", ".join(f"`{n}` ({len(cls[n]['methods'])})" for n in eng[:150]))
    L.append("")

    L.append("## Units by subsystem\n")
    by = defaultdict(list)
    for p in data["files"]:
        by[p["subsystem"]].append(p)
    for k in sorted(by, key=lambda k: -st["by_subsystem"][k]["bytes"]):
        L.append(f"<details><summary><b>{k}</b> — {len(by[k])} units</summary>\n")
        L.append("| Unit | Address | Size | Functions | First function |")
        L.append("|---|---|---:|---:|---|")
        for p in by[k]:
            first = p["functions"][0]["pretty"] if p["functions"] else "—"
            first = first.replace("|", "\\|")
            if len(first) > 70:
                first = first[:67] + "..."
            L.append(f"| `{p['file']}` | `{p['start']:08X}` | {p['end'] - p['start']:,} | {len(p['functions'])} | `{first}` |")
        L.append("\n</details>\n")
    path.parent.mkdir(exist_ok=True)
    path.write_text("\n".join(L) + "\n")


if __name__ == "__main__":
    main()
