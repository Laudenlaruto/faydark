"""Champions of Norrath `.tex` textures (members of .lmp archives).

Layout (all little-endian), confirmed against textureInitTexture__FP8_texture:

    0x00 u16  width  (of the image actually used)
    0x02 u16  height
    0x04 u16  ?      (0x06 u16 ?: runtime fills in VRAM size)
    0x08 u16  flags  (bit0: already initialised, bit8: has relocation list)
    0x0C u32  ?      (TEX0 bits the game ORs into the draw state)
    0x10 u32  offset of the GIF packet stream (relative to the header)
    0x1C u32  runtime "initialised" marker
    0x80 ...  GIF packets: for each upload a PACKED A+D tag setting
              BITBLTBUF/TRXPOS/TRXREG/TRXDIR, then an IMAGE tag with pixels.

The first upload is the palette (PSMCT32 16x16 = 256 colours -> PSMT8 image,
or 8x2 = 16 colours -> PSMT4). The remaining uploads are the image, written as
PSMCT32 rectangles covering only the used area of a buffer 2*DBW*64 texels
wide. Single-upload textures are plain PSMCT32 (true colour).
"""

from __future__ import annotations

import struct
from dataclasses import dataclass, field
from typing import List, Tuple

import numpy as np

from gs import GSMem

PSM_NAMES = {0x00: "PSMCT32", 0x01: "PSMCT24", 0x02: "PSMCT16", 0x0A: "PSMCT16S",
             0x13: "PSMT8", 0x14: "PSMT4", 0x1B: "PSMT8H", 0x24: "PSMT4HL", 0x2C: "PSMT4HH"}


@dataclass
class Upload:
    dbp: int
    dbw: int
    dpsm: int
    x: int
    y: int
    w: int
    h: int
    data: bytes


@dataclass
class Texture:
    width: int
    height: int
    header: Tuple[int, ...]
    uploads: List[Upload] = field(default_factory=list)

    @property
    def kind(self) -> str:
        if len(self.uploads) >= 2 and (self.uploads[0].w, self.uploads[0].h) == (16, 16):
            return "PSMT8"
        if len(self.uploads) >= 2 and (self.uploads[0].w, self.uploads[0].h) == (8, 2):
            return "PSMT4"
        return "PSMCT32"


def parse(t: bytes) -> Texture:
    w, h = struct.unpack_from("<HH", t, 0)
    header = struct.unpack_from("<8H4I", t, 0)
    tex = Texture(w, h, header)
    p = struct.unpack_from("<I", t, 0x10)[0]
    regs = {}
    while p + 16 <= len(t):
        lo, hi = struct.unpack_from("<QQ", t, p)
        nloop = lo & 0x7FFF
        flg = (lo >> 58) & 3
        nreg = ((lo >> 60) & 0xF) or 16
        p += 16
        if flg == 0:  # PACKED, A+D
            for _ in range(nloop * nreg):
                data, addr = struct.unpack_from("<QQ", t, p)
                p += 16
                regs[addr & 0xFF] = data
        elif flg == 2:  # IMAGE
            bb, pos, trx = regs.get(0x50, 0), regs.get(0x51, 0), regs.get(0x52, 0)
            tex.uploads.append(Upload(
                dbp=(bb >> 32) & 0x3FFF, dbw=(bb >> 48) & 0x3F, dpsm=(bb >> 56) & 0x3F,
                x=(pos >> 32) & 0x7FF, y=(pos >> 48) & 0x7FF,
                w=trx & 0xFFF, h=(trx >> 32) & 0xFFF,
                data=t[p:p + nloop * 16]))
            p += nloop * 16
        else:
            break
    return tex


def _rgba(words: np.ndarray) -> np.ndarray:
    """PSMCT32 words -> RGBA8888, with PS2 alpha (0x80 == opaque) expanded."""
    px = words.astype("<u4").view(np.uint8).reshape(words.shape + (4,)).copy()
    a = px[..., 3].astype(np.uint16) * 2
    px[..., 3] = np.minimum(a, 255).astype(np.uint8)
    return px


def _palette(up: Upload) -> np.ndarray:
    pal = np.frombuffer(up.data[: up.w * up.h * 4], dtype="<u4")
    if len(pal) == 256:
        # CSM1: entries 8-15 and 16-23 of every 32 are swapped
        i = np.arange(256)
        pal = pal[(i & ~0x18) | ((i & 0x08) << 1) | ((i & 0x10) >> 1)]
    return _rgba(pal)


def decode(tex: Texture) -> np.ndarray:
    """Return an (h, w, 4) RGBA image."""
    if not tex.uploads:
        raise ValueError("texture has no image data")
    w, h = tex.width or tex.uploads[-1].w, tex.height or tex.uploads[-1].h
    kind = tex.kind
    mem = GSMem()
    if kind == "PSMCT32" and len(tex.uploads) == 1 and (tex.uploads[0].w, tex.uploads[0].h) == (16, 16) and not (tex.width and tex.height):
        # palette-only texture (used for palette swaps): show the 256 colours
        return _palette(tex.uploads[0]).reshape(16, 16, 4)
    if kind == "PSMCT32":
        up = tex.uploads[-1]
        bw = max(up.dbw, 1)
        mem.write32(0, bw, up.x, up.y, up.w, up.h, up.data)
        return _rgba(mem.read32(0, bw, min(w, bw * 64), h))
    pal = _palette(tex.uploads[0])
    image = tex.uploads[1:]
    bw = max(image[0].dbw, 1)
    if kind == "PSMT4":
        # uploaded as PSMT4 and sampled as PSMT4: linear 4bpp, low nibble first
        canvas = np.zeros((max(u.y + u.h for u in image), bw * 64), dtype=np.uint8)
        for up in image:
            raw = np.frombuffer(up.data[: up.w * up.h // 2], dtype=np.uint8)
            nib = np.empty(raw.size * 2, dtype=np.uint8)
            nib[0::2], nib[1::2] = raw & 0xF, raw >> 4
            canvas[up.y:up.y + up.h, up.x:up.x + up.w] = nib.reshape(up.h, up.w)
        return pal[canvas[:h, :w]]
    for up in image:
        mem.write32(0, bw, up.x, up.y, up.w, up.h, up.data)
    idx = mem.read8(0, bw * 2, w, h)
    return pal[idx]
