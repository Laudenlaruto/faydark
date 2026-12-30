"""Checks for the GS VRAM model and the GCC 2 demangler. Run: python -m pytest tests"""
import sys
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "assets"))

import gs  # noqa: E402
from gcc2_demangle import demangle  # noqa: E402
from gen_config import apply_decompiled, name_pieces  # noqa: E402


def test_tables_are_permutations():
    assert sorted(gs.COLUMN32.ravel()) == list(range(64))
    assert sorted(gs.COLUMN8.ravel()) == list(range(256))
    assert sorted(gs.BLOCK32.ravel()) == list(range(32))


def test_psmt8_read_matches_reference_unswizzle():
    rng = np.random.default_rng(1)
    for w, h in [(64, 64), (128, 64), (256, 128), (256, 256)]:
        data = rng.integers(0, 256, size=w * h, dtype=np.uint8).tobytes()
        mem = gs.GSMem()
        mem.write32(0, max(1, (w // 2) // 64), 0, 0, w // 2, h // 2, data)
        got = mem.read8(0, max(2, w // 64), w, h)
        assert np.array_equal(got, gs.unswizzle8_reference(data, w, h)), (w, h)


def test_demangle():
    cases = {
        "Add__10VIMatrix44RC10VIMatrix44T1": "VIMatrix44::Add(VIMatrix44 const &, VIMatrix44 const &)",
        "__3NPCG6Point3sPcN33ifPPc": "NPC::NPC(Point3, short, char *, char *, char *, char *, int, float, char **)",
        "_$_10VILauncher": "VILauncher::~VILauncher()",
        "Length__C7VILList": "VILList::Length() const",
        "__opPv__C3ios": "ios::operator void *() const",
        "_vt$Q212RealmService14ReqGetUserInfo": "vtable for RealmService::ReqGetUserInfo",
        "_4item$picList": "item::picList",
        "swap__H1Zi_RX01T0_v": "swap(int &, int &)",
        "X509_NAME_ENTRY_free": "X509_NAME_ENTRY_free",
    }
    for raw, want in cases.items():
        assert demangle(raw).pretty == want, raw


def test_piece_names_are_case_insensitively_unique():
    syms = [
        {"type": "STT_FUNC", "addr": 0, "name": "Creature"},
        {"type": "STT_FUNC", "addr": 16, "name": "creature"},
    ]
    pieces = [(0, "code"), (16, "code")]

    named = name_pieces(syms, pieces, 32, set())

    assert [piece[2] for piece in named] == ["Creature", "creature_2"]


def test_decompiled_run_removes_intervening_segment_boundaries():
    pieces = [(0, "code"), (12, "code"), (16, "code"), (24, "code")]
    runs = [(8, 16, "decomp/example", "src/example.cpp", ["example"], 8)]

    assert apply_decompiled(pieces, runs) == [
        (0, "code"),
        (8, "cpp"),
        (16, "code"),
        (24, "code"),
    ]
