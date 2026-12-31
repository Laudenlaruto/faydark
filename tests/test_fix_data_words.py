"""tools/fix_data_words.py: the words change, the bytes do not."""
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))
import fix_data_words as F  # noqa: E402


class Memory:
    sections = {".ctors": (0x200000, 8)}

    def __init__(self, at, data):
        self.at, self.data = at, data

    def read(self, at, size):
        return self.data[at - self.at:at - self.at + size]

    def word(self, at):
        return struct.unpack("<I", self.read(at, 4))[0]


def test_text_that_is_an_address():
    data = b"\x78\x1a\x47\x00\x00\x00\x00\x00"
    lines = ['    /* 0 0042CE60 */ .ascii "x"', '', '    /* 1 0042CE61 */ .asciz "?G"', "    /* 4 0042CE64 00000000 */ .word 0x00000000"]
    out, done = F.fix_file(lines, {0x42CE60: "D_00471A78"}, Memory(0x42CE60, data))
    assert done == {0x42CE60}
    assert [x for x in out if x] == ["    /* 0042CE60 */ .word D_00471A78", lines[3]]


def test_word_inside_a_longer_text():
    data = b"abcdaxe\0"
    out, _ = F.fix_file(['    /* 0 00300000 */ .asciz "abcdaxe"', "    /* 8 00300008 */ .word 0"], {0x300004: "0x00657861"}, Memory(0x300000, data))
    assert out[:2] == ["    .byte 0x61, 0x62, 0x63, 0x64", "    /* 00300004 */ .word 0x00657861"]


def test_raw_section():
    data = struct.pack("<II", 0xFFFFFFFF, 0x113CC0)
    out, done = F.fix_file(['.section .ctors, "wa"', '.incbin "x.bin"'], {0x200004: "start_up"}, Memory(0x200000, data), lambda name: data + bytes(4))
    assert out[1:] == ["    .word 0xFFFFFFFF", "    .word start_up", "    .word 0x00000000"] and done == {0x200004}


def test_list_is_well_formed():
    rows = F.read_list(F.LIST)
    assert rows == sorted(rows) and all(a[1] < b[0] for a, b in zip(rows, rows[1:]))


def test_rest_of_a_line_goes_with_it():
    data = b"\x78\x1a\x47\x00\x05\x00\x00\x00"
    lines = [chr(32) * 4 + "/* 0 0042CE60 */ .ascii \"x\"", "    .byte 0x1A", "    .asciz \"G\"", "", "    /* 4 0042CE64 05000000 */ .word 0x00000005"]
    out, _ = F.fix_file(lines, {0x42CE60: "D_00471A78"}, Memory(0x42CE60, data))
    assert out == ["    /* 0042CE60 */ .word D_00471A78", "", lines[4]]
