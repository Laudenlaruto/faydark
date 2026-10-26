import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

from upstream_candidates import candidate_rows, render_manifest  # noqa: E402


def test_candidate_rows_filters_unmatched_non_main_and_completed_functions(tmp_path):
    upstream = tmp_path / "upstream"
    (upstream / "src").mkdir(parents=True)
    (upstream / "src" / "func_00100010.c").write_text("int candidate(void) { return 1; }\n")
    (upstream / "src" / "func_00100020.c").write_text("int done(void) { return 2; }\n")
    functions = {
        "func_00100010": {"vram": 0x100010, "matched_by": "upstream"},
        "func_00100020": {"vram": 0x100020, "matched_by": "upstream"},
        "func_00100030": {"vram": 0x100030},
        "func_01000010": {"vram": 0x1000010, "matched_by": "upstream"},
    }
    symbol_map = {
        "files": [
            {
                "file": "main/example",
                "region": "main",
                "kind": "code",
                "functions": [
                    {"name": "candidate__Fv", "pretty": "candidate()", "addr": 0x100010, "size": 24},
                    {"name": "done__Fv", "pretty": "done()", "addr": 0x100020, "size": 8},
                ],
            },
            {
                "file": "srs/example",
                "region": "srs",
                "kind": "code",
                "functions": [
                    {"name": "srsCandidate__Fv", "pretty": "srsCandidate()", "addr": 0x1000010, "size": 8},
                ],
            },
        ]
    }

    rows, total = candidate_rows(upstream, functions, symbol_map, {"done__Fv"}, 10)

    assert total == 1
    assert rows[0]["name"] == "candidate__Fv"
    assert rows[0]["source"] == str(upstream / "src" / "func_00100010.c")


def test_candidate_manifest_names_upstream_as_reference_only():
    row = {
        "addr": 0x100010,
        "size": 24,
        "name": "candidate__Fv",
        "pretty": "candidate()",
        "unit": "main/example",
        "source": "build/upstream/src/func_00100010.c",
    }

    output = render_manifest([row], 1, "abcdef123456", 100)

    assert "reference only" in output
    assert "tools/match.py" in output
    assert "`candidate__Fv`" in output
