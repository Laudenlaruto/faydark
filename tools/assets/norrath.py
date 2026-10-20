#!/usr/bin/env python3
"""Champions of Norrath asset tool.

    norrath.py info    iso/BG/DATA/BARREL.LMP          # list an archive
    norrath.py extract iso/BG/DATA/BARREL.LMP -o out/  # unpack + convert
    norrath.py extract-all iso -o extracted_assets/    # whole disc
    norrath.py extract-all iso -o extracted_assets/ --vat   # + split dialog/ambient banks

Conversions: .tex -> .png, .vag -> .wav, .csf -> .esf, level .vat -> .wav per
dialog line (using the level's ntsc_dialog.bin directory). Unknown members are
written raw. Formats are documented in docs/asset-formats.md.
"""

from __future__ import annotations

import argparse
import io
import struct
import sys
import wave
import zlib
from dataclasses import dataclass
from pathlib import Path
from typing import Iterator, List, Optional, Tuple

sys.path.insert(0, str(Path(__file__).parent))

# --- containers --------------------------------------------------------------------


@dataclass
class Entry:
    name: str
    offset: int
    size: int


def read_lmp(data: bytes) -> List[Entry]:
    """LMP: u16 count, u16 pad, count * {u32 name_off, u32 data_off, u32 size},
    then a sorted, NUL-separated name table; member data is 0x80-aligned.
    Identical members are stored once and shared by several entries."""
    (count,) = struct.unpack_from("<H", data, 0)
    out = []
    for i in range(count):
        no, do, sz = struct.unpack_from("<III", data, 4 + 12 * i)
        name = data[no:data.index(b"\0", no)].decode("latin1")
        out.append(Entry(name, do, sz))
    return out


def is_lmp(data: bytes) -> bool:
    if len(data) < 16:
        return False
    (count,) = struct.unpack_from("<H", data, 0)
    if count == 0 or 4 + 12 * count > len(data):
        return False
    try:
        for e in read_lmp(data):
            if e.offset + e.size > len(data) or not e.name.isprintable():
                return False
    except (ValueError, struct.error, UnicodeDecodeError):
        return False
    return True


def read_gob(data: bytes) -> List[Entry]:
    """GOB: 40-byte entries {char name[32]; u32 offset; u32 size} ended by an
    empty name; members (LMPs) are 0x800 (sector) aligned."""
    out = []
    i = 0
    while i + 40 <= len(data) and data[i]:
        name = data[i:i + 32].split(b"\0")[0].decode("latin1")
        off, size = struct.unpack_from("<II", data, i + 32)
        out.append(Entry(name, off, size))
        i += 40
    return out


def read_csf(data: bytes) -> bytes:
    """CSF: 'CESF', u32 chunk count, u32 ?, u32 0, u32 uncompressed size, ...
    then `count` zlib streams, each inflating to <= 256 KB of the ESF."""
    magic, nchunks, _, _, usize = struct.unpack_from("<4sIIII", data, 0)
    if magic != b"CESF":
        raise ValueError("not a CSF file")
    out = bytearray()
    p = data.find(b"\x78\xda", 0x14)
    for i in range(nchunks):
        d = zlib.decompressobj()
        out += d.decompress(data[p:])
        p = len(data) - len(d.unused_data)
        if i + 1 < nchunks:
            p = data.find(b"\x78\xda", p)
    if len(out) != usize:
        raise ValueError(f"CSF size mismatch: {len(out)} != {usize}")
    return bytes(out)


# --- audio -------------------------------------------------------------------------

_COEF = ((0, 0), (60, 0), (115, -52), (98, -55), (122, -60))


def decode_adpcm(data: bytes, start: int = 0, end: Optional[int] = None, stop_on_end: bool = True) -> bytes:
    """Sony PS-ADPCM (SPU) -> 16-bit PCM little endian."""
    end = len(data) if end is None else end
    out = bytearray()
    s1 = s2 = 0
    p = start
    pack = struct.Struct("<h").pack
    while p + 16 <= end:
        hdr, flags = data[p], data[p + 1]
        shift = hdr & 0xF
        f0, f1 = _COEF[min(hdr >> 4, 4)]
        if shift > 12:
            shift = 9
        for b in data[p + 2:p + 16]:
            for nib in (b & 0xF, b >> 4):
                v = (nib << 28) - ((nib & 8) << 29)  # sign-extend into the top bits
                v = (v >> (16 + shift)) + ((s1 * f0 + s2 * f1 + 32) >> 6)
                v = -32768 if v < -32768 else 32767 if v > 32767 else v
                s2, s1 = s1, v
                out += pack(v)
        p += 16
        if stop_on_end and (flags & 1) and p > start + 16:
            break
    return bytes(out)


def wav_bytes(pcm: bytes, rate: int, channels: int = 1) -> bytes:
    buf = io.BytesIO()
    with wave.open(buf, "wb") as w:
        w.setnchannels(channels)
        w.setsampwidth(2)
        w.setframerate(rate)
        w.writeframes(pcm)
    return buf.getvalue()


def vag_to_wav(data: bytes) -> bytes:
    """VAGp: 48-byte big-endian header (size @0x0C, sample rate @0x10)."""
    if data[:4] != b"VAGp":
        raise ValueError("not a VAG file")
    size, rate = struct.unpack_from(">II", data, 0x0C)
    return wav_bytes(decode_adpcm(data, 0x30, min(len(data), 0x30 + size)), rate or 22050)


def read_dialog_dir(data: bytes) -> List[Tuple[str, int, int, int]]:
    """ntsc_dialog.bin / pal_dialog.bin: 0x50-byte entries
    {char name[0x40]; u32 vat_offset; u32 sample_rate; u16 channels; s16 language; u32 ?}
    (language == -1/0 means all languages; see soundFindDialog__FPc)."""
    out = []
    for i in range(0, len(data) - 0x4F, 0x50):
        if not data[i]:
            break
        name = data[i:i + 0x40].split(b"\0")[0].decode("latin1")
        off, rate, chans = struct.unpack_from("<IIH", data, i + 0x40)
        out.append((name, off, rate, chans))
    return out


# --- textures ----------------------------------------------------------------------

def tex_to_png(data: bytes, alpha: bool = False) -> bytes:
    import tex as T
    from PIL import Image

    img = T.decode(T.parse(data))
    buf = io.BytesIO()
    if alpha:
        Image.fromarray(img, "RGBA").save(buf, "PNG")
    else:
        # Most textures use alpha for blending effects, not coverage.
        Image.fromarray(img[..., :3].copy(), "RGB").save(buf, "PNG")
    return buf.getvalue()


# --- extraction --------------------------------------------------------------------

def convert(name: str, data: bytes, opts) -> Iterator[Tuple[str, bytes]]:
    """Yield (filename, bytes) to write for one file/member, recursing into archives."""
    low = name.lower()
    try:
        if low.endswith(".tex") and len(data) >= 0x80 and struct.unpack_from("<I", data, 0x10)[0] == 0x80:
            yield name + ".png", tex_to_png(data, opts.alpha)
            if opts.raw:
                yield name, data
            return
        if low.endswith(".vag") and data[:4] == b"VAGp":
            yield name[:-4] + ".wav", vag_to_wav(data)
            if opts.raw:
                yield name, data
            return
        if low.endswith(".csf"):
            yield name[:-4] + ".esf", read_csf(data)
            return
        if low.endswith(".gob"):
            for e in read_gob(data):
                yield from ((f"{name}/{n}", b) for n, b in convert(e.name, data[e.offset:e.offset + e.size], opts))
            return
        if low.endswith(".lmp") and is_lmp(data):
            for e in read_lmp(data):
                yield from ((f"{name}/{n}", b) for n, b in convert(e.name, data[e.offset:e.offset + e.size], opts))
            return
    except Exception as exc:  # keep going; write the raw member instead
        print(f"  ! {name}: {exc}", file=sys.stderr)
    yield name, data


def extract_vat(vat: Path, gob: Path, outdir: Path) -> int:
    """Split a level's .vat bank into one .wav per dialog/ambient line."""
    g = gob.read_bytes()
    entries = None
    for e in read_gob(g):
        lmp = g[e.offset:e.offset + e.size]
        if not is_lmp(lmp):
            continue
        for m in read_lmp(lmp):
            if m.name == "ntsc_dialog.bin":
                entries = read_dialog_dir(lmp[m.offset:m.offset + m.size])
    if not entries:
        return 0
    data = vat.read_bytes()
    offs = sorted({o for _, o, _, _ in entries} | {len(data)})
    outdir.mkdir(parents=True, exist_ok=True)
    n = 0
    for name, off, rate, chans in entries:
        end = offs[offs.index(off) + 1]
        pcm = decode_adpcm(data, off, end)
        (outdir / (Path(name).stem + ".wav")).write_bytes(wav_bytes(pcm, rate or 24000, 1))
        n += 1
    return n


def cmd_info(args):
    data = Path(args.file).read_bytes()
    low = args.file.lower()
    if low.endswith(".gob"):
        ents = read_gob(data)
    elif low.endswith(".csf"):
        print(f"CSF -> {len(read_csf(data)):,} bytes of ESF")
        return
    else:
        ents = read_lmp(data)
    for e in ents:
        print(f"{e.offset:#10x} {e.size:10,}  {e.name}")
    print(f"{len(ents)} entries")


def write_all(items, outdir: Path):
    n = 0
    for name, blob in items:
        p = outdir / name
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_bytes(blob)
        n += 1
    return n


def cmd_extract(args):
    out = Path(args.output)
    for f in args.files:
        p = Path(f)
        n = write_all(convert(p.name, p.read_bytes(), args), out)
        print(f"{p}: {n} files")


def cmd_extract_all(args):
    root = Path(args.iso)
    out = Path(args.output)
    exts = {".lmp", ".gob", ".csf", ".vag", ".tex"}
    total = 0
    for p in sorted(root.rglob("*")):
        if not p.is_file():
            continue
        rel = p.relative_to(root)
        if p.suffix.lower() == ".tex" and p.stat().st_size > 1_000_000:
            continue  # level texture streams: custom VQ compression, not decoded yet
        if p.suffix.lower() in exts:
            n = write_all(((str(rel.parent / name), blob) for name, blob in convert(p.name, p.read_bytes(), args)), out)
            total += n
            print(f"{rel}: {n}")
        elif p.suffix.lower() == ".vat" and args.vat:
            gob = p.with_suffix(".GOB")
            if gob.exists():
                n = extract_vat(p, gob, out / rel.parent / (p.name + "_lines"))
                total += n
                print(f"{rel}: {n} lines")
    print(f"wrote {total} files to {out}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    a = sub.add_parser("info")
    a.add_argument("file")
    a.set_defaults(func=cmd_info)
    for name, fn in (("extract", cmd_extract), ("extract-all", cmd_extract_all)):
        a = sub.add_parser(name)
        if name == "extract":
            a.add_argument("files", nargs="+")
        else:
            a.add_argument("iso", help="the extracted disc (iso/)")
            a.add_argument("--vat", action="store_true", help="also split .vat audio banks (slow)")
        a.add_argument("-o", "--output", default="extracted_assets")
        a.add_argument("--alpha", action="store_true", help="keep texture alpha in PNGs")
        a.add_argument("--raw", action="store_true", help="also keep the original .tex/.vag")
        a.set_defaults(func=fn)
    args = ap.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()
