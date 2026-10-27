import sys
from types import SimpleNamespace
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "worker"))

import permute_farm  # noqa: E402


def test_candidate_source_reuses_unit_headers_and_declarations(tmp_path, monkeypatch):
    source_dir = tmp_path / "src"
    source_dir.mkdir()
    header = source_dir / "Widget.h"
    header.write_text("struct Widget { int value; };\n")
    unit_source = source_dir / "Widget.cpp"
    unit_source.write_text(
        '#include "Widget.h"\n'
        "extern int widget_state;\n"
        "int helper() { return 0; }\n"
    )
    candidate_id = "a" * 40
    monkeypatch.setattr(permute_farm, "ROOT", tmp_path)
    monkeypatch.setattr(permute_farm, "MODEL_SOURCES", tmp_path / "candidate-sources")
    record = {
        "id": candidate_id,
        "src": "src/Widget.cpp",
        "code": "int Widget::read() { return widget_state; }",
    }

    generated = permute_farm.candidate_source(record).read_text()

    assert f'#include "{header.resolve()}"' in generated
    assert "extern int widget_state;" in generated
    assert "int Widget::read() { return widget_state; }" in generated


def test_candidate_function_span_handles_nested_arguments_and_const():
    code = (
        "extern int state;\n"
        "int Widget::read(int key, Pair<int, int> value) const {\n"
        "    return state + key;\n"
        "}\n"
    )

    start, end = permute_farm.candidate_function_span(code, "Widget::read(int, Pair<int, int>)")

    assert code[start:end].startswith("int Widget::read")
    assert code[start:end].rstrip().endswith("}")
    assert code[:start] == "extern int state;\n"


def test_model_candidate_score_reads_target_function_alignment(monkeypatch, tmp_path):
    source = tmp_path / "candidate.cpp"
    monkeypatch.setattr(permute_farm.subprocess, "run", lambda *_args, **_kwargs: SimpleNamespace(
        returncode=0,
        stdout=(
            "-- Widget::read(): 8/10 instructions identical, size 0x28 vs 0x28, "
            "aligned 9/10\n"
        ),
        stderr="",
    ))

    score = permute_farm.score_model_candidate(source, {
        "function": "read__5Widget",
        "pretty": "Widget::read()",
    })

    assert score == {"exact": False, "same_size": True, "aligned": 9, "total": 10}


def test_model_candidate_lifecycle_persists_status_transitions(tmp_path, monkeypatch):
    queue = tmp_path / "permuter-queue"
    monkeypatch.setattr(permute_farm, "MODEL_QUEUE", queue)
    record = {
        "id": "b" * 40,
        "function": "read__5Widget",
        "score": 8,
        "queued_at": 1,
        "farm_status": "queued",
        "farm_updated_at": 1,
        "farm_history": [],
    }
    descriptor = queue / f"{record['id']}.json"
    descriptor.parent.mkdir(parents=True)
    descriptor.write_text(permute_farm.json.dumps(record))

    permute_farm.update_model_candidate(record, "processing", farm_detail="running")
    permute_farm.update_model_candidate(record, "no_gain", farm_detail="no better result")

    saved = permute_farm.json.loads(descriptor.read_text())
    assert saved["farm_status"] == "no_gain"
    assert saved["farm_detail"] == "no better result"
    assert [item["status"] for item in saved["farm_history"]] == ["queued", "processing"]
