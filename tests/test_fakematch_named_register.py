"""tools/fakematch.py: a named register passes only when its exact line is listed."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import fakematch  # noqa: E402

NAMED = 'void f(void)\n{\n    register int i asm("$25");\n}\n'


def check(monkeypatch, text, listed):
    monkeypatch.setattr(fakematch, "exceptions", lambda path: [("named register", line) for line in listed])
    return fakematch.check_text(text, "x.c:")


def test_listed_line_passes(monkeypatch):
    assert check(monkeypatch, NAMED, ['register int i asm("$25");']) == []


def test_unlisted_line_is_refused(monkeypatch):
    assert len(check(monkeypatch, NAMED, [])) == 2


def test_plain_register_is_refused_even_if_listed(monkeypatch):
    assert check(monkeypatch, "void f(void)\n{\n    register int i;\n}\n", ["register int i;"])


def test_one_entry_allows_one_line(monkeypatch):
    assert check(monkeypatch, NAMED + NAMED, ['register int i asm("$25");'])
