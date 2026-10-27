import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools" / "worker"))

import local_ollama_candidates  # noqa: E402


def test_benchmark_sample_persists_and_reloads_exact_function_ids(tmp_path):
    sample_path = tmp_path / "benchmark-sample.json"
    functions = ["foo__3Bar", "baz__3Bar"]

    assert local_ollama_candidates.load_benchmark_sample(sample_path) is None
    local_ollama_candidates.write_json_atomic(sample_path, {"functions": functions})

    assert local_ollama_candidates.load_benchmark_sample(sample_path) == functions


@pytest.mark.parametrize("payload", [
    {},
    {"functions": []},
    {"functions": ["foo", "foo"]},
    {"functions": ["foo", 1]},
])
def test_benchmark_sample_rejects_invalid_function_lists(tmp_path, payload):
    sample_path = tmp_path / "benchmark-sample.json"
    sample_path.write_text(local_ollama_candidates.json.dumps(payload))

    with pytest.raises(ValueError, match="must contain unique function IDs"):
        local_ollama_candidates.load_benchmark_sample(sample_path)
