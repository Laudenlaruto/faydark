import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools" / "worker"))

import candidates  # noqa: E402


def test_target_definition_rejects_class_prototype_only():
    assert not candidates.has_target_definition(
        "class ShockProjectile { public: GameObject *clone(); };",
        "ShockProjectile::clone()",
    )
    assert not candidates.has_target_definition(
        "GameObject *ShockProjectile::clone();",
        "ShockProjectile::clone()",
    )


def test_target_definition_accepts_qualified_definition_and_qualifiers():
    assert candidates.has_target_definition(
        "int Widget::read(int key) const { return key; }",
        "Widget::read(int)",
    )


def test_compile_errors_keep_first_actionable_diagnostics():
    detail = "\n".join([
        "                 from candidate:-46:",
        "candidate:12: `Thing' was not declared in this scope",
        "candidate:18: parse error before `}' token",
        "candidate:21: `other' undeclared (first use this function)",
        "candidate:22: syntax error",
        "candidate:23: later diagnostic",
    ])

    concise = candidates.concise_compile_errors(detail)

    assert "from candidate" not in concise
    assert "candidate:12:" in concise
    assert "candidate:21:" in concise
    assert "candidate:23:" not in concise
    assert candidates.concise_compile_errors("undefined reference to `missing'") == (
        "undefined reference to `missing'"
    )
    fallback = candidates.concise_compile_errors(
        "In file included from unit.h:10,\n  from candidate:12:\nunknown compiler note"
    )
    assert fallback.startswith("No recognized compiler error diagnostic; compiler output:")
    assert "from candidate:12:" in fallback
    assert "unknown compiler note" in fallback
    assert candidates.concise_compile_errors("") == "compiler failed without diagnostics"


def test_compile_errors_report_legacy_member_diagnostic_over_warning_noise():
    detail = "\n".join([
        "unit.h: warning: assignment of negative value to unsigned char",
        "candidate:7: no `void Widget::read ()'",
        "member function declared in class `Widget'",
    ])

    concise = candidates.concise_compile_errors(detail)

    assert "warning:" not in concise
    assert "member function declared in class" in concise
    assert candidates.concise_compile_errors(
        "unit.h: warning: assignment of negative value"
    ).startswith("No recognized compiler error diagnostic; compiler output:")


def test_class_method_filter_requires_member_declaration():
    scope = """
    class Widget {
    public:
        int read(int key);
        struct Nested { int write(); };
        void inlineMethod() { read(1); }
    };
    """

    assert candidates.class_declares_method(scope, "Widget", "read")
    assert not candidates.class_declares_method(scope, "Widget", "write")
    assert candidates.class_declares_method(scope, "Widget", "inlineMethod")


def test_generated_type_info_functions_are_not_eligible():
    assert candidates.is_generated_metadata_function("__tf17VehicleBodySphere")
    assert candidates.is_generated_metadata_function(
        "some_symbol", "type_info function for VehicleBodySphere"
    )
    assert not candidates.is_generated_metadata_function(
        "VehicleBodySphere__7", "VehicleBodySphere::msg_run()"
    )


def test_task_selection_skips_generated_type_info_functions(monkeypatch):
    generated = "__tf17VehicleBodySphere"
    normal = "ordinaryFunction__Fv"
    functions = {
        generated: {"pretty": "type_info function for VehicleBodySphere", "unit": "main/a", "size": 20, "addr": 1},
        normal: {"pretty": "ordinaryFunction()", "unit": "main/a", "size": 20, "addr": 2},
    }
    monkeypatch.setattr(candidates.REPO, "refresh", lambda: None)
    monkeypatch.setattr(candidates.REPO, "funcs", functions, raising=False)
    monkeypatch.setattr(candidates.REPO, "done", {}, raising=False)
    monkeypatch.setattr(candidates.REPO, "unit_src", {"main/a": "src/a.cpp"}, raising=False)
    monkeypatch.setattr(candidates.REPO, "queue", [], raising=False)
    monkeypatch.setattr(candidates.REPO, "current", set(), raising=False)
    monkeypatch.setattr(candidates.REPO, "ambiguous", set(), raising=False)
    monkeypatch.setattr(candidates, "results", lambda: [])
    monkeypatch.setattr(candidates, "in_scope", lambda name: True)
    monkeypatch.setattr(
        candidates, "task_for",
        lambda name, *_: {"function": name},
    )

    todo_tasks = candidates.tasks({"mode": "todo", "n": "10", "easy": "0"})
    assert [task["function"] for task in todo_tasks] == [normal]

    monkeypatch.setattr(candidates.REPO, "done", {
        generated: "src/a.cpp",
        normal: "src/a.cpp",
    }, raising=False)
    benchmark_tasks = candidates.tasks({"mode": "benchmark", "n": "10"})
    assert [task["function"] for task in benchmark_tasks] == [normal]


def test_upstream_task_selection_uses_only_locally_verifiable_upstream_matches(
    tmp_path, monkeypatch
):
    source = tmp_path / "unit.cpp"
    source.write_text("int existing_scope;\n")
    functions = {
        "upstream__Fv": {
            "pretty": "upstream()", "unit": "main/a", "size": 20, "addr": 2,
        },
        "missing_upstream__Fv": {
            "pretty": "missing_upstream()", "unit": "main/a", "size": 20, "addr": 1,
        },
    }
    monkeypatch.setattr(candidates.REPO, "refresh", lambda: None)
    monkeypatch.setattr(candidates.REPO, "funcs", functions, raising=False)
    monkeypatch.setattr(candidates.REPO, "done", {}, raising=False)
    monkeypatch.setattr(
        candidates.REPO, "unit_src", {"main/a": "unit.cpp"}, raising=False
    )
    monkeypatch.setattr(candidates.REPO, "queue", [], raising=False)
    monkeypatch.setattr(candidates.REPO, "current", set(), raising=False)
    monkeypatch.setattr(candidates.REPO, "ambiguous", set(), raising=False)
    monkeypatch.setattr(candidates, "ROOT", tmp_path)
    monkeypatch.setattr(candidates, "_SCOPE_CACHE", {})
    monkeypatch.setattr(
        candidates, "declarations", lambda _: "int existing_scope;"
    )
    monkeypatch.setattr(
        candidates,
        "upstream_reference",
        lambda name: ("source", "void upstream() {}") if name == "upstream__Fv" else None,
    )
    monkeypatch.setattr(candidates, "results", lambda: [])
    monkeypatch.setattr(
        candidates, "try_direct_upstream",
        lambda _: {
            "status": "compile_error",
            "detail": "unknown upstream declaration",
        },
    )
    monkeypatch.setattr(
        candidates, "task_for",
        lambda name, mode, include_upstream: {
            "function": name, "mode": mode, "include_upstream": include_upstream,
            "prompt": "",
        },
    )

    tasks = candidates.tasks({"mode": "upstream", "n": "10"})

    assert tasks == [{
        "function": "upstream__Fv",
        "mode": "upstream",
        "include_upstream": True,
        "prompt": (
            "\n\n## Direct upstream import check\n"
            "The upstream function was tested in Faydark's local compile scope "
            "and returned `compile_error`. Use this evidence to adapt it; "
            "do not assume upstream match status guarantees a Faydark match.\n"
            "unknown upstream declaration"
        ),
    }]


def test_direct_upstream_body_is_compiled_cached_and_staged(tmp_path, monkeypatch):
    source_path = tmp_path / "unit.cpp"
    source_path.write_text("int scope_value;\n")
    common_header = tmp_path / "build" / "upstream" / "include" / "common.h"
    common_header.parent.mkdir(parents=True)
    common_header.write_text("typedef signed int s32;\n")
    monkeypatch.setattr(candidates, "ROOT", tmp_path)
    monkeypatch.setattr(candidates, "RESULTS", tmp_path / "results.jsonl")
    monkeypatch.setattr(candidates, "MATCHED", tmp_path / "matched")
    monkeypatch.setattr(candidates.REPO, "funcs", {
        "target__Fv": {
            "pretty": "target()",
            "unit": "main/a",
            "size": 20,
            "addr": 0x1234,
        },
    }, raising=False)
    monkeypatch.setattr(
        candidates.REPO, "unit_src", {"main/a": "unit.cpp"}, raising=False
    )
    monkeypatch.setattr(
        candidates, "upstream_reference",
        lambda _: ("func_001234", "s32 func_001234(void) { return 7; }"),
    )
    checked = []
    monkeypatch.setattr(
        candidates, "check",
        lambda name, code, src: checked.append((name, code, src))
        or {"status": "match", "score": 1, "total": 1, "detail": ""},
    )

    result = candidates.try_direct_upstream("target__Fv")
    cached = candidates.try_direct_upstream("target__Fv")

    assert result["status"] == "match"
    assert cached == result
    assert checked == [(
        "target__Fv",
        "typedef signed int s32;\ns32 target(void) { return 7; }",
        "unit.cpp",
    )]
    staged, = (tmp_path / "matched").glob("*.cpp")
    assert "s32 target(void) { return 7; }" in staged.read_text()
    assert len((tmp_path / "results.jsonl").read_text().splitlines()) == 1


def test_upstream_shared_declarations_are_minimal_and_respect_local_scope(
    tmp_path, monkeypatch
):
    header = tmp_path / "build" / "upstream" / "include" / "common.h"
    header.parent.mkdir(parents=True)
    header.write_text(
        "typedef unsigned short u16;\n"
        "typedef signed int s32;\n"
        "typedef unsigned int u32;\n"
        "s32 D_00481234;\n"
        "s32 func_001234(s32);\n"
        "s32 unused_global;\n"
        "#define TRUE 1\n"
        "#define UNUSED_MACRO 0\n"
    )
    monkeypatch.setattr(candidates, "ROOT", tmp_path)

    declarations = candidates.upstream_shared_declarations(
        "void target(s32 count) { u16 value; D_00481234 = func_001234(count); if (TRUE) {} }",
        "typedef unsigned short u16;",
    )

    assert declarations == (
        "typedef signed int s32;\n"
        "s32 D_00481234;\n"
        "s32 func_001234(s32);\n"
        "#define TRUE 1\n"
    )


def test_upstream_task_prompt_allows_only_minimal_missing_declarations(monkeypatch):
    name = "initTrails__Fv"
    monkeypatch.setattr(candidates.REPO, "funcs", {
        name: {
            "pretty": "initTrails()",
            "unit": "main/trails",
            "size": 20,
            "addr": 0x1234,
        },
    }, raising=False)
    monkeypatch.setattr(candidates.REPO, "done", {}, raising=False)
    monkeypatch.setattr(
        candidates.REPO, "unit_src", {"main/trails": "src/main/trails.cpp"},
        raising=False,
    )
    monkeypatch.setattr(candidates.REPO, "notes", "", raising=False)
    monkeypatch.setattr(candidates, "declarations", lambda _: "int existing_global;")
    monkeypatch.setattr(candidates, "asm_for", lambda *_: "jr ra")
    monkeypatch.setattr(
        candidates, "upstream_reference",
        lambda _: ("func_001234", "typedef struct { int value; } Entry;\\nvoid f() {}"),
    )

    upstream_task = candidates.task_for(name, "upstream", include_upstream=True)
    todo_task = candidates.task_for(name, "todo", include_upstream=False)

    assert "minimal missing declarations" in upstream_task["prompt"]
    assert "struct/class layouts" in upstream_task["system"]
    assert "typedef struct { int value; } Entry;" in upstream_task["prompt"]
    assert "only the requested function definition" not in upstream_task["prompt"]
    assert "Do not output class or struct definitions" in todo_task["prompt"]
    assert "struct/class layouts" not in todo_task["system"]


def test_retry_guidance_focuses_on_instruction_differences():
    guidance = candidates.retry_guidance("compile_error", "")
    assert "first reported diagnostic" in guidance
    assert "do not invent externs" in guidance
    assert "method is declared in the class" in guidance
    assert "`-` lines" in candidates.retry_guidance("mismatch", "")
    assert "complete definition" in candidates.retry_guidance("incomplete_code", "")


def test_repeated_failure_stops_only_when_failure_and_mismatch_are_unchanged():
    first = {"status": "mismatch", "score": 8, "total": 10, "detail": "same diff"}
    repeated = {"status": "mismatch", "score": 8, "total": 10, "detail": " same   diff "}
    assert candidates.repeated_failure([first, repeated]) == (
        "same mismatch (8/10) repeated; moving on"
    )
    assert candidates.repeated_failure([
        first, {**repeated, "score": 9},
    ]) is None
    assert candidates.repeated_failure([
        first, {**repeated, "total": 20},
    ]) is None
    assert candidates.repeated_failure([
        first, {**repeated, "detail": "different diff"},
    ]) is None
    assert candidates.repeated_failure([
        {"status": "compile_error", "detail": "same error"},
        {"status": "compile_error", "detail": "same error"},
    ]) == "same compile_error failure repeated; moving on"


def test_repeated_mismatch_ends_attempt_series_and_queues_best(tmp_path, monkeypatch):
    name = "read__5Widget"
    previous = {
        "attempt": 1, "status": "mismatch", "score": 8, "total": 10,
        "detail": "same diff", "code": "int Widget::read() { return 1; }",
        "model": "ollama/test", "mode": "todo", "function": name,
    }
    monkeypatch.setattr(candidates.REPO, "refresh", lambda: None)
    monkeypatch.setattr(candidates.REPO, "funcs", {
        name: {
            "pretty": "Widget::read()",
            "unit": "main/Widget",
            "size": 20,
        },
    }, raising=False)
    monkeypatch.setattr(candidates.REPO, "unit_src", {"main/Widget": "src/Widget.cpp"}, raising=False)
    monkeypatch.setattr(candidates, "OUT", tmp_path / "candidates")
    monkeypatch.setattr(candidates, "RESULTS", tmp_path / "candidates" / "results.jsonl")
    monkeypatch.setattr(candidates, "results", lambda: [previous])
    monkeypatch.setattr(candidates, "has_target_definition", lambda *_: True)
    monkeypatch.setattr(candidates, "check", lambda *_: {
        "status": "mismatch", "score": 8, "total": 10, "detail": " same diff ",
    })
    queued = []
    monkeypatch.setattr(
        candidates, "queue_permuter_candidate",
        lambda *args: queued.append(args),
    )

    response = candidates.attempt({
        "function": name,
        "output": "```cpp\nint Widget::read() { return 1; }\n```",
        "model": "ollama/test",
        "mode": "todo",
        "attempt": 2,
        "max_attempts": 10,
    })

    assert response["done"]
    assert response["stop_reason"] == "same mismatch (8/10) repeated; moving on"
    assert len(queued) == 1
    assert queued[0][3]["attempt"] == 1


def test_permuter_queue_only_stages_exhausted_compiling_mismatch(tmp_path, monkeypatch):
    monkeypatch.setattr(candidates, "PERMUTER_QUEUE", tmp_path)
    monkeypatch.setattr(candidates.REPO, "funcs", {
        "read__5Widget": {
            "pretty": "Widget::read()",
            "unit": "main/Widget",
        },
    }, raising=False)
    attempt = {
        "status": "mismatch",
        "attempt": 2,
        "score": 8,
        "total": 10,
        "code": "int Widget::read() { return 1; }",
        "detail": "two instructions differ",
    }

    candidates.queue_permuter_candidate(
        "read__5Widget", "ollama/test", "src/main/Widget.cpp", attempt, 2
    )

    queued, = tmp_path.glob("*.json")
    record = candidates.json.loads(queued.read_text())
    assert record["function"] == "read__5Widget"
    assert record["src"] == "src/main/Widget.cpp"
    assert record["code"] == attempt["code"]

    weaker_attempt = {**attempt, "score": 5, "code": "int Widget::read() { return 2; }"}
    candidates.queue_permuter_candidate(
        "read__5Widget", "ollama/test", "src/main/Widget.cpp", weaker_attempt, 2
    )
    assert candidates.json.loads(queued.read_text())["code"] == attempt["code"]


def test_exhausted_attempt_queues_best_mismatch(tmp_path, monkeypatch):
    name = "read__5Widget"
    monkeypatch.setattr(candidates.REPO, "refresh", lambda: None)
    monkeypatch.setattr(candidates.REPO, "funcs", {
        name: {
            "pretty": "Widget::read()",
            "unit": "main/Widget",
            "size": 20,
        },
    }, raising=False)
    monkeypatch.setattr(candidates.REPO, "unit_src", {"main/Widget": "src/Widget.cpp"}, raising=False)
    monkeypatch.setattr(candidates, "OUT", tmp_path / "candidates")
    monkeypatch.setattr(candidates, "PERMUTER_QUEUE", tmp_path / "candidates" / "permuter-queue")
    monkeypatch.setattr(candidates, "RESULTS", tmp_path / "candidates" / "results.jsonl")
    monkeypatch.setattr(candidates, "MATCHED", tmp_path / "candidates" / "matched")
    monkeypatch.setattr(candidates, "results", lambda: [])
    monkeypatch.setattr(candidates, "has_target_definition", lambda *_: True)
    monkeypatch.setattr(candidates, "check", lambda *_: {
        "status": "mismatch", "score": 8, "total": 10, "detail": "instruction diff",
    })

    response = candidates.attempt({
        "function": name,
        "output": "```cpp\nint Widget::read() { return 1; }\n```",
        "model": "ollama/test",
        "mode": "todo",
        "attempt": 2,
        "max_attempts": 2,
    })

    assert response["done"]
    queued, = (tmp_path / "candidates" / "permuter-queue").glob("*.json")
    assert candidates.json.loads(queued.read_text())["code"] == (
        "int Widget::read() { return 1; }"
    )


def test_upstream_exact_match_is_staged_for_normal_integration(tmp_path, monkeypatch):
    name = "read__5Widget"
    monkeypatch.setattr(candidates.REPO, "refresh", lambda: None)
    monkeypatch.setattr(candidates.REPO, "funcs", {
        name: {
            "pretty": "Widget::read()",
            "unit": "main/Widget",
            "size": 20,
        },
    }, raising=False)
    monkeypatch.setattr(candidates.REPO, "unit_src", {
        "main/Widget": "src/main/Widget.cpp",
    }, raising=False)
    monkeypatch.setattr(candidates, "OUT", tmp_path / "candidates")
    monkeypatch.setattr(candidates, "MATCHED", tmp_path / "candidates" / "matched")
    monkeypatch.setattr(candidates, "RESULTS", tmp_path / "candidates" / "results.jsonl")
    monkeypatch.setattr(candidates, "results", lambda: [])
    monkeypatch.setattr(candidates, "has_target_definition", lambda *_: True)
    monkeypatch.setattr(candidates, "check", lambda *_: {
        "status": "match", "score": 1, "total": 1, "detail": "",
    })

    response = candidates.attempt({
        "function": name,
        "output": "```cpp\nint Widget::read() { return 1; }\n```",
        "model": "ollama/upstream-test",
        "mode": "upstream",
        "include_upstream": True,
        "attempt": 1,
        "max_attempts": 10,
    })

    assert response["status"] == "match"
    assert response["done"]
    staged, = (tmp_path / "candidates" / "matched").glob("*.cpp")
    assert "int Widget::read() { return 1; }" in staged.read_text()


def test_local_scope_requires_more_than_generated_comments(tmp_path, monkeypatch):
    source = tmp_path / "empty.cpp"
    source.write_text("// no declarations\n")
    monkeypatch.setattr(candidates, "ROOT", tmp_path)

    assert not candidates.has_local_scope("empty.cpp")


def test_easy_candidate_filter_requires_small_upstream_backed_existing_scope(tmp_path, monkeypatch):
    source = tmp_path / "unit.cpp"
    source.write_text("int existing_scope;\n")
    monkeypatch.setattr(candidates, "ROOT", tmp_path)
    monkeypatch.setattr(
        candidates, "declarations",
        lambda _: "struct Widget { int read(); int field; };",
    )
    monkeypatch.setattr(
        candidates,
        "upstream_reference",
        lambda name: ("func", "int read() { return 0; }") if name != "large" else None,
    )
    monkeypatch.setattr(candidates, "_SCOPE_CACHE", {})
    monkeypatch.setattr(candidates.REPO, "funcs", {
        "simple": {"size": 24, "unit": "main/Widget", "pretty": "Widget::read()", "addr": 1},
        "large": {"size": 200, "unit": "main/Widget", "pretty": "Widget::write()", "addr": 2},
        "constructor": {"size": 24, "unit": "main/Widget", "pretty": "Widget::Widget()", "addr": 3},
        "swap__H1Z9Widget_RX01T0_v": {
            "size": 24, "unit": "main/Widget", "pretty": "Widget::swap(Widget&)", "addr": 4,
        },
        "missing_owner": {"size": 24, "unit": "main/Widget", "pretty": "Other::read()", "addr": 5},
        "missing_method": {
            "size": 24, "unit": "main/Widget", "pretty": "Widget::write()", "addr": 6,
        },
    }, raising=False)
    monkeypatch.setattr(
        candidates.REPO, "unit_src", {"main/Widget": "unit.cpp"}, raising=False
    )

    assert candidates.easy_candidate_key("simple") is not None
    assert candidates.easy_candidate_key("large") is None
    assert candidates.easy_candidate_key("constructor") is None
    assert candidates.easy_candidate_key("swap__H1Z9Widget_RX01T0_v") is None
    assert candidates.easy_candidate_key("missing_owner") is None
    assert candidates.easy_candidate_key("missing_method") is None

    monkeypatch.setattr(candidates, "declarations", lambda _: "// struct Widget { int field; };")
    candidates._SCOPE_CACHE.clear()
    assert candidates.easy_candidate_key("simple") is None
