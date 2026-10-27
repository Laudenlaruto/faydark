#!/usr/bin/env python3
"""Use a local Ollama model to draft Faydark functions and verify on Nyx.

    python3 tools/worker/local_ollama_candidates.py --tasks 1 --max-attempts 2

The script opens an SSH tunnel to Nyx's private candidate service. Exact matches
are saved there for the unattended agent to review; this script never edits
tracked source files or commits.
"""

from __future__ import annotations

import argparse
import http.client
import json
import os
import re
import socket
import subprocess
import time
from contextlib import closing
from pathlib import Path
from urllib.error import HTTPError, URLError
from urllib.parse import urlencode
from urllib.request import Request, urlopen


def json_request(url: str, payload: dict | None = None, timeout: int = 600) -> dict:
    data = json.dumps(payload).encode() if payload is not None else None
    request = Request(
        url,
        data=data,
        headers={"Content-Type": "application/json"} if data is not None else {},
    )
    try:
        with urlopen(request, timeout=timeout) as response:
            return json.load(response)
    except HTTPError as error:
        detail = error.read().decode(errors="replace")
        raise RuntimeError(f"HTTP {error.code} from {url}: {detail}") from error
    except (URLError, http.client.HTTPException, TimeoutError) as error:
        raise RuntimeError(f"Request to {url} failed: {error}") from error


def tunnel_port() -> int:
    with closing(socket.socket()) as sock:
        sock.bind(("127.0.0.1", 0))
        return sock.getsockname()[1]


def start_tunnel(host: str) -> tuple[subprocess.Popen, str]:
    result = subprocess.run(
        ["ssh", "-o", "BatchMode=yes", host,
         "docker inspect -f '{{json .NetworkSettings.Networks}}' faydark-candidates"],
        check=True,
        capture_output=True,
        text=True,
        timeout=15,
    )
    networks = json.loads(result.stdout)
    addresses = [network["IPAddress"] for network in networks.values()
                 if network.get("IPAddress")]
    if not addresses:
        raise RuntimeError("Nyx's faydark-candidates container has no reachable Docker IP")

    port = tunnel_port()
    process = subprocess.Popen(
        ["ssh", "-o", "BatchMode=yes", "-o", "ExitOnForwardFailure=yes",
         "-N", "-L", f"127.0.0.1:{port}:{addresses[0]}:8770", host],
        stdout=subprocess.DEVNULL,
        stderr=subprocess.PIPE,
        text=True,
    )
    service = f"http://127.0.0.1:{port}"
    deadline = time.monotonic() + 15
    last_error = "no health response"
    while time.monotonic() < deadline:
        if process.poll() is not None:
            detail = process.stderr.read() if process.stderr else ""
            raise RuntimeError(f"SSH tunnel exited with code {process.returncode}: {detail}")
        try:
            if json_request(f"{service}/health", timeout=2).get("ok"):
                return process, service
        except RuntimeError as error:
            last_error = str(error)
            time.sleep(0.25)
    process.terminate()
    process.wait(timeout=5)
    raise RuntimeError(
        f"Timed out connecting to Nyx's candidate service through SSH: {last_error}"
    )


def generate(
    ollama: str, model: str, system: str, prompt: str, context: int, max_tokens: int
) -> str:
    response = json_request(
        f"{ollama.rstrip('/')}/api/chat",
        {
            "model": model,
            "messages": [
                {"role": "system", "content": system},
                {"role": "user", "content": prompt},
            ],
            "stream": False,
            "options": {
                "temperature": 0.2,
                "num_ctx": context,
                "num_predict": max_tokens,
            },
            "keep_alive": "5m",
        },
    )
    return response["message"]["content"]


def model_instructions(task: dict) -> str:
    instructions = (
        task["system"]
        + f"\nImplement this exact C++ function signature: {task['pretty']}. "
        "The mangled name in the prompt is metadata only; never use it as a C++ identifier. "
    )
    if task.get("mode") == "upstream":
        return instructions + (
            "Adapt the upstream implementation to Faydark. Include only the minimal missing "
            "declarations required by the function, including justified struct/class layouts, globals, or "
            "prototypes. Preserve relevant upstream field offsets and behavior. Do not output "
            "unrelated helper function bodies, headers, or duplicate declarations already in "
            "scope. Faydark's compiler and exact matcher will verify the result."
        )
    return instructions + (
        "Return exactly one complete definition of that function, with no class or struct "
        "definitions, prototypes, unrelated helpers, or headers. The declarations in the "
        "prompt are already in scope; do not repeat or redefine them. Do not write include "
        "guards; the surrounding Faydark source is the compilation scope."
    )


def write_json_atomic(path: Path, data: dict) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = path.with_name(f".{path.name}.{os.getpid()}.tmp")
    temporary.write_text(json.dumps(data, indent=2) + "\n")
    temporary.replace(path)


def load_benchmark_sample(path: Path) -> list[str] | None:
    if not path.exists():
        return None
    try:
        payload = json.loads(path.read_text())
    except (OSError, ValueError) as error:
        raise ValueError(f"cannot read benchmark sample {path}: {error}") from error
    functions = payload.get("functions") if isinstance(payload, dict) else None
    if (not isinstance(functions, list) or not functions
            or any(not isinstance(function, str) or not function for function in functions)
            or len(functions) != len(set(functions))):
        raise ValueError(f"benchmark sample {path} must contain unique function IDs")
    return functions


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--model", default="qwen3-coder:30b", help="local Ollama model tag")
    parser.add_argument("--ollama", default="http://127.0.0.1:11434", help="Ollama API URL")
    parser.add_argument("--nyx", default="nyx", help="SSH host alias for Nyx")
    parser.add_argument(
        "--mode", choices=("todo", "upstream", "benchmark"), default="todo",
        help="todo queue, upstream-confirmed import candidates, or benchmark",
    )
    parser.add_argument("--tasks", type=int, default=1, help="number of functions to attempt (1-10)")
    parser.add_argument("--max-attempts", type=int, default=2, help="model attempts per function (1-10)")
    parser.add_argument("--min-size", type=int, default=16)
    parser.add_argument("--max-size", type=int, default=128)
    parser.add_argument("--seed", default="1", help="benchmark sample seed")
    parser.add_argument("--model-label", help="label recorded by Nyx (defaults to ollama/<model>)")
    parser.add_argument(
        "--benchmark-sample", type=Path, default=Path("build/candidates/benchmark-sample.json"),
        help="persist/reuse the exact benchmark function IDs",
    )
    parser.add_argument(
        "--benchmark-results", type=Path,
        help="write this benchmark run's sample and per-attempt outcomes to the given JSON file",
    )
    parser.add_argument("--context", type=int, default=16384, help="Ollama context size")
    parser.add_argument("--max-tokens", type=int, default=2048, help="maximum generated tokens")
    parser.add_argument(
        "--continuous", action="store_true",
        help="keep requesting tasks; wait and retry when Nyx has no eligible tasks",
    )
    parser.add_argument(
        "--poll-interval", type=int, default=300,
        help="seconds to wait between empty-queue checks in continuous mode",
    )
    parser.add_argument(
        "--all-candidates", action="store_true",
        help="disable easy-task filtering and use the normal queue order",
    )
    args = parser.parse_args()
    if not 1 <= args.tasks <= 10:
        parser.error("--tasks must be between 1 and 10")
    if not 1 <= args.max_attempts <= 10:
        parser.error("--max-attempts must be between 1 and 10")
    if args.min_size < 1 or args.max_size < args.min_size:
        parser.error("require 1 <= --min-size <= --max-size")
    if args.context < 1 or args.max_tokens < 1:
        parser.error("--context and --max-tokens must be positive")
    if args.poll_interval < 1:
        parser.error("--poll-interval must be positive")
    if args.continuous and args.mode not in ("todo", "upstream"):
        parser.error("--continuous is only supported with todo or upstream mode")
    if args.benchmark_results and args.mode != "benchmark":
        parser.error("--benchmark-results requires --mode benchmark")

    model_label = args.model_label or f"ollama/{args.model}"
    if not model_label.strip():
        parser.error("--model-label must not be empty")
    sample = load_benchmark_sample(args.benchmark_sample) if args.mode == "benchmark" else None
    benchmark_run = None
    benchmark_results = None
    if args.mode == "benchmark":
        slug = re.sub(r"[^A-Za-z0-9._-]+", "_", model_label).strip("_")[:80] or "model"
        started = time.strftime("%Y%m%d-%H%M%S", time.gmtime()) + f"-{time.time_ns() % 1_000_000_000:09d}"
        benchmark_results = args.benchmark_results or Path(
            "build/candidates/benchmarks"
        ) / f"{started}-{slug}.json"
        benchmark_run = {
            "model": args.model,
            "model_label": model_label,
            "mode": "benchmark",
            "seed": args.seed,
            "tasks_requested": args.tasks,
            "sample_file": str(args.benchmark_sample),
            "sample_functions": sample or [],
            "selected_functions": [],
            "started_at": time.time(),
            "attempts": [],
        }
        write_json_atomic(benchmark_results, benchmark_run)

    tunnel, service = start_tunnel(args.nyx)
    try:
        print(f"Using {args.model} locally; Nyx will compile and check candidates.")
        while True:
            query_params = {
                "mode": args.mode,
                "n": args.tasks,
                "min_size": args.min_size,
                "max_size": args.max_size,
                "model": model_label,
                "seed": args.seed,
                "include_upstream": "1" if args.mode in ("todo", "upstream") else "0",
                "easy": "1" if args.mode == "todo" and not args.all_candidates else "0",
            }
            if sample is not None:
                query_params["functions"] = ",".join(sample)
            query = urlencode(query_params)
            tasks = json_request(f"{service}/tasks?{query}")["tasks"]
            if benchmark_run is not None:
                benchmark_run["selected_functions"] = [
                    task["function"] for task in tasks
                ]
                write_json_atomic(benchmark_results, benchmark_run)
            if args.mode == "benchmark" and sample is None and tasks:
                sample = [task["function"] for task in tasks]
                write_json_atomic(args.benchmark_sample, {"functions": sample})
                benchmark_run["sample_functions"] = sample
                write_json_atomic(benchmark_results, benchmark_run)
            if not tasks:
                if not args.continuous:
                    print("No eligible tasks.")
                    if benchmark_run is not None:
                        benchmark_run["completed_at"] = time.time()
                        write_json_atomic(benchmark_results, benchmark_run)
                    return 0
                print(
                    f"No eligible tasks; checking again in {args.poll_interval}s. "
                    "Press Ctrl-C to stop.",
                    flush=True,
                )
                time.sleep(args.poll_interval)
                continue

            if args.mode == "benchmark":
                print(
                    f"Benchmark sample (seed {args.seed}): "
                    + ", ".join(task["function"] for task in tasks),
                    flush=True,
                )
            for task in tasks:
                attempt = 1
                prompt = task["prompt"]
                system = task["system"]
                while True:
                    print(
                        f"{task['function']}: generating attempt "
                        f"{attempt}/{args.max_attempts}...",
                        flush=True,
                    )
                    instructions = model_instructions({
                        **task, "system": system,
                    })
                    output = generate(
                        args.ollama, args.model, instructions, prompt,
                        args.context, args.max_tokens,
                    )
                    result = json_request(
                        f"{service}/try",
                        {
                            "function": task["function"],
                            "output": output,
                            "model": model_label,
                            "mode": args.mode,
                            "attempt": attempt,
                            "max_attempts": args.max_attempts,
                            "include_upstream": args.mode in ("todo", "upstream"),
                        },
                    )
                    if benchmark_run is not None:
                        benchmark_run["attempts"].append({
                            "function": task["function"],
                            "attempt": attempt,
                            "status": result["status"],
                            "score": result.get("score", 0),
                            "total": result.get("total", 0),
                            "done": result.get("done", False),
                            "detail": result.get("detail", "")[:1200],
                            "recorded_at": time.time(),
                        })
                        write_json_atomic(benchmark_results, benchmark_run)
                    score = f"{result.get('score', 0)}/{result.get('total', 0)}"
                    print(f"  {result['status']}: {score}", flush=True)
                    if result.get("detail"):
                        print(f"  {result['detail'].splitlines()[0]}", flush=True)
                    if result.get("done"):
                        break
                    attempt = result["attempt"]
                    prompt = result["prompt"]
                    system = result["system"]
            if not args.continuous:
                if benchmark_run is not None:
                    benchmark_run["completed_at"] = time.time()
                    write_json_atomic(benchmark_results, benchmark_run)
                    print(f"Benchmark results saved to {benchmark_results}.", flush=True)
                return 0
    finally:
        tunnel.terminate()
        tunnel.wait(timeout=5)


if __name__ == "__main__":
    raise SystemExit(main())
