"""Minimal model of PS2 Graphics Synthesizer local memory (4 MB VRAM).

Textures in Champions of Norrath are stored as the GIF packets the game DMAs
to the GS: palette and pixel data are uploaded as PSMCT32 rectangles, but the
texture is later *sampled* as PSMT8/PSMT4. Because each pixel format lays out
VRAM differently (pages -> blocks -> columns), decoding means replaying the
uploads into a VRAM model and reading them back in the sampled format.

Swizzle tables follow the GS User's Manual (as also used by PCSX2/GSdx).
PSMT4 is not modelled: this game uploads 4-bit textures *as* PSMT4, so the
write and read swizzles cancel out and the data is effectively linear.
"""

from __future__ import annotations

import numpy as np

BLOCK32 = np.array([
    [0, 1, 4, 5, 16, 17, 20, 21],
    [2, 3, 6, 7, 18, 19, 22, 23],
    [8, 9, 12, 13, 24, 25, 28, 29],
    [10, 11, 14, 15, 26, 27, 30, 31],
])
COLUMN32 = np.array([
    [0, 1, 4, 5, 8, 9, 12, 13],
    [2, 3, 6, 7, 10, 11, 14, 15],
    [16, 17, 20, 21, 24, 25, 28, 29],
    [18, 19, 22, 23, 26, 27, 30, 31],
    [32, 33, 36, 37, 40, 41, 44, 45],
    [34, 35, 38, 39, 42, 43, 46, 47],
    [48, 49, 52, 53, 56, 57, 60, 61],
    [50, 51, 54, 55, 58, 59, 62, 63],
])
BLOCK8 = BLOCK32
COLUMN8 = np.array([
    [0, 4, 16, 20, 32, 36, 48, 52, 2, 6, 18, 22, 34, 38, 50, 54],
    [8, 12, 24, 28, 40, 44, 56, 60, 10, 14, 26, 30, 42, 46, 58, 62],
    [33, 37, 49, 53, 1, 5, 17, 21, 35, 39, 51, 55, 3, 7, 19, 23],
    [41, 45, 57, 61, 9, 13, 25, 29, 43, 47, 59, 63, 11, 15, 27, 31],
    [96, 100, 112, 116, 64, 68, 80, 84, 98, 102, 114, 118, 66, 70, 82, 86],
    [104, 108, 120, 124, 72, 76, 88, 92, 106, 110, 122, 126, 74, 78, 90, 94],
    [65, 69, 81, 85, 97, 101, 113, 117, 67, 71, 83, 87, 99, 103, 115, 119],
    [73, 77, 89, 93, 105, 109, 121, 125, 75, 79, 91, 95, 107, 111, 123, 127],
    [128, 132, 144, 148, 160, 164, 176, 180, 130, 134, 146, 150, 162, 166, 178, 182],
    [136, 140, 152, 156, 168, 172, 184, 188, 138, 142, 154, 158, 170, 174, 186, 190],
    [161, 165, 177, 181, 129, 133, 145, 149, 163, 167, 179, 183, 131, 135, 147, 151],
    [169, 173, 185, 189, 137, 141, 153, 157, 171, 175, 187, 191, 139, 143, 155, 159],
    [224, 228, 240, 244, 192, 196, 208, 212, 226, 230, 242, 246, 194, 198, 210, 214],
    [232, 236, 248, 252, 200, 204, 216, 220, 234, 238, 250, 254, 202, 206, 218, 222],
    [193, 197, 209, 213, 225, 229, 241, 245, 195, 199, 211, 215, 227, 231, 243, 247],
    [201, 205, 217, 221, 233, 237, 249, 253, 203, 207, 219, 223, 235, 239, 251, 255],
])
class GSMem:
    def __init__(self):
        self.words = np.zeros(1 << 20, dtype=np.uint32)  # 4 MB

    # --- address computation (vectorised) ---------------------------------
    @staticmethod
    def addr32(bp, bw, x, y):
        page = (y >> 5) * bw + (x >> 6)
        block = BLOCK32[(y >> 3) & 3, (x >> 3) & 7]
        word = COLUMN32[y & 7, x & 7]
        return bp * 64 + page * 2048 + block * 64 + word

    @staticmethod
    def addr8(bp, bw, x, y):
        """byte address of a PSMT8 pixel (bw in 64-pixel units, even)."""
        page = (y >> 6) * (bw >> 1) + (x >> 7)
        block = BLOCK8[(y >> 4) & 3, (x >> 4) & 7]
        byte = COLUMN8[y & 15, x & 15]
        return (bp * 64 + page * 2048 + block * 64) * 4 + byte

    # --- transfers ---------------------------------------------------------
    def write32(self, bp, bw, dx, dy, w, h, data: bytes):
        px = np.frombuffer(data[: w * h * 4], dtype="<u4").reshape(h, w)
        ys, xs = np.mgrid[dy:dy + h, dx:dx + w]
        self.words[self.addr32(bp, bw, xs, ys) & 0xFFFFF] = px

    def read32(self, bp, bw, w, h):
        ys, xs = np.mgrid[0:h, 0:w]
        return self.words[self.addr32(bp, bw, xs, ys) & 0xFFFFF]

    def read8(self, bp, bw, w, h):
        ys, xs = np.mgrid[0:h, 0:w]
        mem = self.words.view(np.uint8)
        return mem[self.addr8(bp, bw, xs, ys) & 0x3FFFFF]


def unswizzle8_reference(buf: bytes, w: int, h: int) -> np.ndarray:
    """Independent, widely used PSMT8-uploaded-as-PSMCT32 unswizzle formula,
    used only to cross-check the VRAM model (tests/test_gs.py)."""
    out = np.zeros((h, w), dtype=np.uint8)
    for y in range(h):
        for x in range(w):
            block_location = (y & ~0xF) * w + (x & ~0xF) * 2
            swap_selector = (((y + 2) >> 2) & 1) * 4
            pos_y = (((y & ~3) >> 1) + (y & 1)) & 7
            column_location = pos_y * w * 2 + ((x + swap_selector) & 7) * 4
            byte_num = ((y >> 1) & 1) + ((x >> 2) & 2)
            out[y, x] = buf[block_location + column_location + byte_num]
    return out
