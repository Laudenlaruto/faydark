import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

from import_upstream import guarded_source_blocks, promotable_blocks, remove_guards  # noqa: E402


def test_guarded_source_blocks_tracks_nested_preprocessor_blocks():
    text = (
        "#ifdef NONMATCHING\n"
        "#if defined(DEBUG)\n"
        "int commandQueueEmpty() { return 1; }\n"
        "#endif\n"
        "#endif\n"
    )

    blocks = guarded_source_blocks(text)

    assert len(blocks) == 1
    assert "int commandQueueEmpty()" in blocks[0][2]


def test_guarded_source_blocks_does_not_return_overlapping_nested_guards():
    text = (
        "#ifdef NONMATCHING\n"
        "#ifdef NONMATCHING\n"
        "int commandQueueEmpty() { return 1; }\n"
        "#endif\n"
        "#endif\n"
    )

    blocks = guarded_source_blocks(text)

    assert len(blocks) == 1
    assert blocks[0][:2] == (0, 4)
    assert promotable_blocks(
        text, {"commandQueueEmpty__Fv"}, {"commandQueueEmpty__Fv"}
    ) == []


def test_only_unwraps_a_guard_when_every_function_is_verified():
    text = (
        "#ifdef NONMATCHING\n"
        "int commandQueueEmpty() { return 1; }\n"
        "int DLG_Active() { return 1; }\n"
        "#endif\n"
    )
    symbols = {"commandQueueEmpty__Fv", "DLG_Active__Fv"}

    assert promotable_blocks(text, symbols, {"commandQueueEmpty__Fv"}) == []

    ranges = promotable_blocks(text, symbols, symbols)

    assert ranges == [(0, 3, symbols)]
    assert remove_guards(text, ranges) == (
        "int commandQueueEmpty() { return 1; }\n"
        "int DLG_Active() { return 1; }\n"
    )


def test_does_not_unwrap_a_guard_with_alternate_preprocessor_branch():
    text = (
        "#ifdef NONMATCHING\n"
        "int commandQueueEmpty() { return 1; }\n"
        "#else\n"
        "int commandQueueEmpty() { return 0; }\n"
        "#endif\n"
    )

    assert promotable_blocks(text, {"commandQueueEmpty__Fv"}, {"commandQueueEmpty__Fv"}) == []
