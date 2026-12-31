"""tools/fakematch.py: equal branches behind macros, and a store written again further down."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))
import fakematch  # noqa: E402

MACROS = "#define A(x) foo(x)\n#define B(y) %s(y)\nvoid f() {\n    if (c) { A(1); } else { B(1); }\n}\n"


def body(*lines):
    return fakematch.check_text("void f() {\n" + "".join(f"    {x}\n" for x in lines) + "}\n")


def test_branches_equal_after_macros():
    assert len(fakematch.check_text(MACROS % "foo")) == 1
    assert not fakematch.check_text(MACROS % "bar")


def test_store_written_again():
    assert len(body("a = 0;", "b = 0;", "a = 0;")) == 1


def test_stores_that_count():
    assert not body("a = 0;", "g();", "a = 0;")            # a call may read it
    assert not body("a = 0;", "b = a;", "a = 0;")          # read between
    assert not body("p = p * x;", "q = p;", "p = p * x;")  # does something each time
    assert not body("a = n;", "n = 2;", "a = n;")          # another value
