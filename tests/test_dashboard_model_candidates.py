import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools" / "worker"))

import dashboard  # noqa: E402


def test_dashboard_reports_model_candidate_lifecycle(tmp_path, monkeypatch):
    queue = tmp_path / "build" / "candidates" / "permuter-queue"
    queue.mkdir(parents=True)
    (queue / "candidate.json").write_text(json.dumps({
        "id": "candidate",
        "function": "read__5Widget",
        "pretty": "Widget::read()",
        "model": "ollama/test",
        "farm_status": "improved",
        "farm_detail": "requeued for another farm round",
        "farm_aligned": "9/10",
        "farm_updated_at": 123,
        "farm_history": [{"status": "processing"}],
    }))
    monkeypatch.setattr(dashboard, "ROOT", tmp_path)
    dashboard._cache.clear()

    result = dashboard.model_candidates()

    assert result["counts"] == {"improved": 1}
    assert result["records"][0]["function"] == "read__5Widget"
    assert result["records"][0]["aligned"] == "9/10"
    assert result["records"][0]["history"] == [{"status": "processing"}]
