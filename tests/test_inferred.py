"""config/inferred.txt: every function in it is built from src/ and marked INFERRED there."""
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def rows(name):
    return [l.split(None, 1) for l in (ROOT / "config" / name).read_text(errors="replace").splitlines() if l.strip() and l[0] != "#"]


def test_inferred_functions_are_marked():
    source = {r[0]: r[1].split()[0] for r in rows("decompiled.txt")}
    for name, _ in rows("inferred.txt"):
        assert "INFERRED (config/inferred.txt)" in (ROOT / source[name]).read_text(errors="replace"), name
