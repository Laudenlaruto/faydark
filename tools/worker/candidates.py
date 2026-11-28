#!/usr/bin/env python3
"""Candidate service: lets any AI model try to decompile functions, and checks
its answers with the real compiler and matcher. Driven by the n8n workflow in
tools/worker/n8n-candidates.json, so models from any provider can be compared.

    .venv/bin/python tools/worker/candidates.py [--port 8770]

Runs in the faydark-worker image on the Docker network n8n is on (see
tools/worker/candidates.sh); it is not published on the host. It only compiles
code (never runs it) and only writes under build/candidates/ and build/match/.

  GET  /tasks?mode=todo|benchmark&n=10&min_size=8&max_size=256&model=X&seed=1&easy=1
       todo/upstream tasks come from units with a local source file (their declarations are the
       compile scope); unscoped=1 lifts that
       functions to try, each with a ready prompt: `system` and `prompt`.
       todo: not decompiled yet (queue order), skipping ones this model already
       finished; by default also ones that already have a NONMATCHING draft
       (skip_drafts=0 to include them) and the unit the agent is working on
       (skip_current=0), so models work ahead of the agent; benchmark: already matched functions (their source withheld),
       a fixed sample per seed, to compare models on solvable functions.
       easy=1 ranks small functions with matched upstream references and local
       declarations, excluding constructors, destructors and operators.
  POST /try {"function", "output" (raw model reply), "model", "mode", "attempt", "max_attempts"}
       -> {"status": match|mismatch|compile_error|wrong_signature|incomplete_code|no_code|rejected,
           "score", "total", "detail", "done", and when not done the next attempt:
           "function", "mode", "attempt", "system", "prompt"}
       Every attempt is logged to build/candidates/results.jsonl; matched todo
       functions are saved to build/candidates/matched/<mangled>.cpp for the agent.
  GET  /stats   per model and mode: functions, matched, rate, attempts
  GET  /health
"""

from __future__ import annotations

import argparse
import difflib
import hashlib
import json
import os
import re
import subprocess
import sys
import threading
import time
import uuid
from collections import defaultdict
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import parse_qs, urlparse

ROOT = Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from gcc2_demangle import demangle  # noqa: E402
from match import ORIG, disasm  # noqa: E402
from fakematch import check_text as fake_constructs  # noqa: E402
from permute import extract_function, file_scope_declarations  # noqa: E402
from unit import nonmatching_names  # noqa: E402

PY = str(ROOT / ".venv" / "bin" / "python")
OUT = ROOT / "build" / "candidates"
WORK = OUT / "work"
MATCHED = OUT / "matched"
PERMUTER_QUEUE = OUT / "permuter-queue"
RESULTS = OUT / "results.jsonl"
DIRECT_MODEL = "upstream/direct-import"
LOCK = threading.Lock()  # one compile at a time
MAX_DECLS = 20000
MAX_UPSTREAM_SOURCE = 24000
UPSTREAM_METADATA = ROOT / "build" / "upstream" / "decompdecomp.json"
_UPSTREAM_INDEX = None
_UPSTREAM_MTIME = None
_UPSTREAM_SOURCES = {}
_SCOPE_CACHE = {}

SYSTEM = """You are decompiling the PS2 game Champions of Norrath back to C++.
The C++ must compile, with Sony's ee-gcc 2.96 at -O2 -G8 -ffast-math -mno-check-zero-division -fno-exceptions (GCC 2 C++ ABI, MIPS R5900),
to exactly the same machine code as the original function: same instructions, same registers,
same order. Write natural C++ a 2003 game programmer would have written: no fake matches,
i.e. no code that exists only to steer the compiler (identity/no-op helpers or casts,
do { } while (0) or if (1) wrappers, volatile or register, dummy variables, self-assignments).
Those answers are rejected even if they match.

Reply with exactly one ```cpp code block containing the requested function definition.
Include only declarations genuinely required by the function and absent from the provided
scope. Never repeat declarations already in scope or add unrelated helper definitions.
No #include, inline asm, or asm("...") labels. Keep the exact signature, so that the
mangled name is the one given."""


def load_json(p: Path, default):
    try:
        return json.loads(p.read_text())
    except (OSError, ValueError):
        return default


class Repo:
    """What the service knows about the functions; reloaded when the files change."""

    def __init__(self):
        self.stamp = None

    def refresh(self):
        files = [ROOT / "build" / "symbol_map.json", ROOT / "config" / "decompiled.txt",
                 ROOT / "config" / "decomp_queue.txt"]
        stamp = tuple(f.stat().st_mtime if f.exists() else 0 for f in files)
        if stamp == self.stamp:
            return
        self.stamp = stamp
        smap = load_json(files[0], {"files": []})
        self.funcs = {}  # mangled -> info
        seen = defaultdict(int)
        for f in smap["files"]:
            for fn in f["functions"]:
                seen[fn["name"]] += 1
                self.funcs.setdefault(fn["name"], {"unit": f["file"], "pretty": fn["pretty"],
                                                   "addr": fn["addr"], "size": fn["size"]})
        # names that exist in several units (file-local statics, compiler-generated
        # __static_initialization_and_destruction_0...) can't be told apart by name
        self.ambiguous = {n for n, c in seen.items() if c > 1}
        self.done = {}
        for line in files[1].read_text().splitlines():
            parts = line.split()
            if parts and not parts[0].startswith("#"):
                self.done[parts[0]] = parts[1] if len(parts) > 1 else ""
        # the source file of a unit: where most of its matched functions live
        votes = defaultdict(lambda: defaultdict(int))
        for name, src in self.done.items():
            if name in self.funcs and src:
                votes[self.funcs[name]["unit"]][src] += 1
        self.unit_src = {u: max(v, key=v.get) for u, v in votes.items()}
        self.queue = []
        self.current = set()  # files of the unit the agent works on (first wip, else first todo)
        entries = [l.split()[:2] for l in files[2].read_text().splitlines() if l.strip() and not l.startswith("#")]
        cur = next((u for st, u in entries if st == "wip"), None) or next((u for st, u in entries if st == "todo"), None)
        for status, unit in entries:
            region, rest = unit.split("/", 1)
            parts = [f"{region}/{part}" for part in rest.split("+")]
            self.queue += parts
            if unit == cur:
                self.current = set(parts)
        notes = (ROOT / "docs" / "matching-notes.md").read_text()
        i = notes.find("## Matching notes")
        self.notes = notes[i:i + 6000] if i >= 0 else ""


REPO = Repo()


def declarations(src_rel: str | None) -> str:
    """What's in scope for a candidate: the unit file's headers and its file-scope declarations."""
    if not src_rel:
        return ""
    src = ROOT / src_rel
    if not src.exists():
        return ""
    text = src.read_text(errors="replace")
    out = []
    for h in re.findall(r'#include "([^"]+)"', text):
        p = (src.parent / h).resolve()
        if p.exists():
            out.append(f"// ---- {p.relative_to(ROOT)}\n" + p.read_text(errors="replace"))
    out.append(f"// ---- declarations of {src_rel}\n" + file_scope_declarations(text))
    return "\n".join(out)


def has_local_scope(src_rel: str) -> bool:
    """Whether the matched unit has any non-comment local declarations or headers."""
    return scope_has_declarations(declarations(src_rel))


def scope_has_declarations(scope: str) -> bool:
    """Whether an assembled local scope contains declarations, not just comments."""
    return bool(without_comments(scope).strip())


def without_comments(scope: str) -> str:
    return re.sub(r"/\*.*?\*/|//[^\n]*", "", scope, flags=re.S)


def class_declares_method(scope: str, owner: str, method: str) -> bool:
    """Whether an owner class body declares the requested member function."""
    declaration = re.compile(rf"(?<![\w~]){re.escape(method)}\s*\(")
    class_start = re.compile(
        rf"\b(?:class|struct)\s+{re.escape(owner)}\b[^;{{}}]*\{{"
    )
    for match in class_start.finditer(scope):
        depth = 1
        end = match.end()
        while end < len(scope) and depth:
            if scope[end] == "{":
                depth += 1
            elif scope[end] == "}":
                depth -= 1
            end += 1
        if depth:
            continue

        body = scope[match.end():end - 1]
        depth = 0
        for index, character in enumerate(body):
            if character == "{":
                depth += 1
            elif character == "}":
                depth -= 1
            elif depth == 0:
                candidate = declaration.match(body, index)
                if candidate:
                    return True
    return False


def prelude(src_rel: str | None) -> str:
    """The same scope as code: includes by absolute path, then the file-scope declarations."""
    if not src_rel or not (ROOT / src_rel).exists():
        return ""
    src = ROOT / src_rel
    text = src.read_text(errors="replace")
    inc = "".join(f'#include "{(src.parent / h).resolve()}"\n' for h in re.findall(r'#include "([^"]+)"', text))
    return inc + file_scope_declarations(text, inline_bodies=True)


def asm_for(name: str, info: dict) -> str:
    """Disassembly of the retail function, call targets demangled."""
    lines = disasm(ORIG, info["addr"], info["size"])

    def nice(m):
        sym = m.group(1)
        try:
            return f"<{demangle(sym).pretty}>"
        except Exception:
            return m.group(0)
    return "\n".join(re.sub(r"<([^>+]+)>", nice, l) for l in lines)


def m2c_draft(name: str) -> str:
    r = subprocess.run([PY, "tools/draft.py", name], cwd=ROOT, capture_output=True, text=True, timeout=60)
    return r.stdout.strip()[:6000] if r.returncode == 0 else ""


def upstream_reference(name: str):
    """Return matched upstream source for this local address, when available."""
    global _UPSTREAM_INDEX, _UPSTREAM_MTIME, _UPSTREAM_SOURCES
    if not UPSTREAM_METADATA.is_file():
        return None
    mtime = UPSTREAM_METADATA.stat().st_mtime_ns
    if _UPSTREAM_MTIME != mtime:
        metadata = json.loads(UPSTREAM_METADATA.read_text())
        _UPSTREAM_INDEX = {
            status["vram"]: upstream_name
            for upstream_name, status in metadata["functions"].items()
            if status.get("matched_by") and isinstance(status.get("vram"), int)
        }
        _UPSTREAM_MTIME = mtime
        _UPSTREAM_SOURCES = {}

    addr = REPO.funcs[name]["addr"]
    upstream_name = _UPSTREAM_INDEX.get(addr)
    if not upstream_name:
        return None
    path = ROOT / "build" / "upstream" / "src" / f"{upstream_name}.c"
    if not path.is_file():
        return None
    if addr not in _UPSTREAM_SOURCES:
        _UPSTREAM_SOURCES[addr] = path.read_text()[:MAX_UPSTREAM_SOURCE]
    return upstream_name, _UPSTREAM_SOURCES[addr]


def is_generated_metadata_function(name: str, pretty: str = "") -> bool:
    """Exclude GCC-generated RTTI helpers that have no ordinary source body."""
    return name.startswith("__tf") or "type_info function for " in pretty


def upstream_candidate_key(name: str) -> tuple | None:
    """Rank unmatched functions whose upstream implementation is locally available."""
    info = REPO.funcs[name]
    if info["size"] > 128 or info["unit"] not in REPO.unit_src:
        return None
    if re.search(r"__H\d", name) or is_generated_metadata_function(name, info["pretty"]):
        return None
    src_rel = REPO.unit_src[info["unit"]]
    src_path = ROOT / src_rel
    if not src_path.is_file():
        return None
    reference = upstream_reference(name)
    if not reference:
        return None

    src_mtime = src_path.stat().st_mtime_ns
    cached_scope = _SCOPE_CACHE.get(src_rel)
    if cached_scope is None or cached_scope[0] != src_mtime:
        cached_scope = (src_mtime, declarations(src_rel))
        _SCOPE_CACHE[src_rel] = cached_scope
    scope = without_comments(cached_scope[1])
    if not scope.strip():
        return None

    qualified = info["pretty"].split("(", 1)[0].strip()
    class_name, separator, method_name = qualified.rpartition("::")
    if separator:
        owner = class_name.rsplit("::", 1)[-1]
        if not class_declares_method(scope, owner, method_name):
            return None

    source = reference[1]
    branch_count = len(re.findall(r"\b(?:if|for|while|switch|goto)\b", source))
    call_count = len(re.findall(r"\b[A-Za-z_]\w*\s*\(", source))
    complexity = branch_count * 100 + call_count * 15 + source.count("\n") * 3 + len(source) // 20
    return complexity, info["size"], info["addr"]


def in_scope(name: str) -> bool:
    """The unit has a local source file and, for a method, its class declares the method there:
    otherwise the model has no declarations to write against and its code doesn't compile."""
    info = REPO.funcs[name]
    src_rel = REPO.unit_src.get(info["unit"])
    if not src_rel or not (ROOT / src_rel).is_file():
        return False
    qualified = info["pretty"].split("(", 1)[0].strip()
    class_name, separator, method_name = qualified.rpartition("::")
    if not separator:
        return True
    src_mtime = (ROOT / src_rel).stat().st_mtime_ns
    cached_scope = _SCOPE_CACHE.get(src_rel)
    if cached_scope is None or cached_scope[0] != src_mtime:
        cached_scope = (src_mtime, declarations(src_rel))
        _SCOPE_CACHE[src_rel] = cached_scope
    return class_declares_method(without_comments(cached_scope[1]), class_name.rsplit("::", 1)[-1], method_name)


def easy_candidate_key(name: str) -> tuple | None:
    """Rank small, upstream-backed tasks that have an existing local C++ scope."""
    info = REPO.funcs[name]
    if info["size"] > 128 or info["unit"] not in REPO.unit_src:
        return None
    if re.search(r"__H\d", name) or is_generated_metadata_function(name, info["pretty"]):
        return None
    reference = upstream_reference(name)
    src_rel = REPO.unit_src.get(info["unit"])
    if not reference or not src_rel or not (ROOT / src_rel).is_file():
        return None
    src_path = ROOT / src_rel
    src_mtime = src_path.stat().st_mtime_ns
    cached_scope = _SCOPE_CACHE.get(src_rel)
    if cached_scope is None or cached_scope[0] != src_mtime:
        cached_scope = (src_mtime, declarations(src_rel))
        _SCOPE_CACHE[src_rel] = cached_scope
    scope = without_comments(cached_scope[1])
    if not scope.strip():
        return None
    qualified = info["pretty"].split("(", 1)[0].strip()
    class_name, separator, method_name = qualified.rpartition("::")
    if separator and (
        method_name == class_name.rsplit("::", 1)[-1]
        or method_name.startswith("~")
        or method_name.startswith("operator")
    ):
        return None
    if separator:
        owner = class_name.rsplit("::", 1)[-1]
        if not class_declares_method(scope, owner, method_name):
            return None

    upstream_source = reference[1]
    if len(upstream_source) > 4000:
        return None
    branch_count = len(re.findall(r"\b(?:if|for|while|switch|goto)\b", upstream_source))
    call_count = len(re.findall(r"\b[A-Za-z_]\w*\s*\(", upstream_source))
    line_count = upstream_source.count("\n") + 1
    complexity = branch_count * 100 + call_count * 15 + line_count * 3 + len(upstream_source) // 20
    return complexity, info["size"], info["addr"]


def task_for(name: str, mode: str, include_upstream: bool = False) -> dict:
    info = REPO.funcs[name]
    src = REPO.done.get(name) if mode == "benchmark" else REPO.unit_src.get(info["unit"])
    decls = declarations(src)
    if len(decls) > MAX_DECLS:
        decls = decls[:MAX_DECLS] + "\n// ... (truncated)"
    draft = m2c_draft(name) if mode == "todo" else ""
    prompt = f"""# Function to decompile
{info['pretty']}
mangled name: {name}
unit: {info['unit']}, {info['size']} bytes

## Original machine code (MIPS R5900, objdump)
```
{asm_for(name, info)}
```
"""
    if draft:
        prompt += f"\n## Mechanical first draft from m2c (not matching, raw offsets: use it as a hint)\n```c\n{draft}\n```\n"
    prompt += ("\n## Declarations already in scope\n```cpp\n" + decls + "\n```\n") if decls else \
        "\n## Declarations already in scope\nNone: declare any types, globals and prototypes you need.\n"
    if REPO.notes:
        prompt += f"\n## Notes on matching this compiler\n{REPO.notes}\n"
    if include_upstream and mode in ("todo", "upstream"):
        upstream = upstream_reference(name)
        if upstream:
            upstream_name, source = upstream
            if mode == "upstream":
                prompt += (
                    f"\n## Authorized upstream implementation to adapt ({upstream_name})\n"
                    "Translate this implementation into Faydark's local C++ declarations. "
                    "Preserve its logic and control flow, but adapt names, types, and calling "
                    "conventions to the declarations and target signature above. The source "
                    "is a strong reference, not proof of a local match: Faydark's compiler "
                    "and retail matcher still decide whether the result is accepted.\n"
                )
            else:
                prompt += (
                    f"\n## Upstream C reference only ({upstream_name})\n"
                    "Adapt the logic to Faydark's declarations and style; do not copy it "
                    "as-is or treat upstream match status as proof of a local match.\n"
                )
            prompt += f"```c\n{source}\n```\n"
    if mode == "upstream":
        prompt += (
            "\nReply with exactly one ```cpp block. Include the requested function "
            "definition and only the minimal missing declarations it needs. You may "
            "adapt required struct/class layouts, globals, and prototypes from the "
            "upstream reference when they are not already in scope; preserve relevant "
            "field offsets and do not invent unrelated declarations or helper bodies. "
            "Do not repeat or redefine declarations already shown above."
        )
        system = SYSTEM + (
            "\n\nUpstream adaptation mode: the reference may rely on file-local types, "
            "globals, and prototypes not present in Faydark's scope. You may add the "
            "minimal declarations needed to translate the target function, including "
            "struct/class layouts when justified by the reference. Do not reproduce "
            "unrelated upstream functions; Faydark's compiler and exact matcher are "
            "the acceptance gate."
        )
    else:
        prompt += (
            "\nReply with exactly one ```cpp block containing the requested function "
            "definition. Do not output class or struct definitions, prototypes, unrelated "
            "helper functions, or headers. The declarations above are already in scope; "
            "do not repeat or redefine them."
        )
        system = SYSTEM
    return {"function": name, "pretty": info["pretty"], "unit": info["unit"], "size": info["size"],
            "mode": mode, "src": src, "system": system, "prompt": prompt}


def results():
    out = []
    if RESULTS.exists():
        for line in RESULTS.read_text().splitlines():
            try:
                out.append(json.loads(line))
            except ValueError:
                pass
    return out


def tasks(q) -> list:
    REPO.refresh()
    mode = q.get("mode", "todo")
    n = int(q.get("n", 10))
    lo, hi = int(q.get("min_size", 8)), int(q.get("max_size", 256))
    model = q.get("model", "")
    finished = {r["function"] for r in results() if r.get("done") and r.get("model") == model and r.get("mode") == mode}
    matched_any = {r["function"] for r in results() if r.get("status") == "match"}
    if mode == "benchmark":
        seed = q.get("seed", "1")
        fixed_sample = [f for f in q.get("functions", "").split(",") if f]
        if fixed_sample:
            if len(fixed_sample) != len(set(fixed_sample)):
                raise ValueError("benchmark functions must be unique")
            invalid = [
                f for f in fixed_sample
                if f not in REPO.done
                or f not in REPO.funcs
                or not lo <= REPO.funcs[f]["size"] <= hi
                or f in REPO.ambiguous
                or is_generated_metadata_function(f, REPO.funcs[f]["pretty"])
            ]
            if invalid:
                raise ValueError(
                    "benchmark sample contains functions that are not currently "
                    f"eligible: {', '.join(invalid)}"
                )
            pool = fixed_sample
        else:
            pool = [f for f in REPO.done if f in REPO.funcs and lo <= REPO.funcs[f]["size"] <= hi
                    and f not in REPO.ambiguous
                    and not is_generated_metadata_function(f, REPO.funcs[f]["pretty"])]
            pool.sort(key=lambda f: hashlib.sha1(f"{seed}:{f}".encode()).hexdigest())
        pool = [f for f in pool if f not in finished]
    else:
        order = {u: i for i, u in enumerate(REPO.queue)}
        drafts = nonmatching_names() if q.get("skip_drafts", "1") != "0" else set()
        skip_units = REPO.current if q.get("skip_current", "1") != "0" else set()
        pool = [f for f, i in REPO.funcs.items()
                if f not in REPO.done and f not in matched_any and f not in finished
                and not is_generated_metadata_function(f, i["pretty"])
                and i["pretty"].split("(")[0] not in drafts and i["unit"] not in skip_units
                and lo <= i["size"] <= hi and f not in REPO.ambiguous
                and not f.startswith(("_GLOBAL_", "__static_initialization"))]
        # without the declarations a function needs, models invent types and prototypes and
        # almost never compile (2026-10-29: 0 matches in 931 attempts outside that scope)
        if q.get("unscoped") not in (True, "1", "true"):
            pool = [f for f in pool if in_scope(f)]
        if mode == "upstream":
            ranked = [
                (key, f)
                for f in pool
                if (key := upstream_candidate_key(f)) is not None
            ]
            pool = [f for _, f in sorted(ranked)]
        else:
            pool.sort(key=lambda f: (order.get(REPO.funcs[f]["unit"], 10**6), REPO.funcs[f]["addr"]))
        if mode == "todo" and q.get("easy") in (True, "1", "true"):
            ranked = [
                (key, f)
                for f in pool
                if (key := easy_candidate_key(f)) is not None
            ]
            pool = [f for _, f in sorted(ranked)]
    include_upstream = (
        mode == "upstream"
        or q.get("include_upstream") in (True, "1", "true")
    )
    if mode != "upstream":
        return [task_for(f, mode, include_upstream) for f in pool[:n]]

    selected = []
    for name in pool:
        task = task_for(name, mode, include_upstream)
        direct = try_direct_upstream(name)
        if direct and direct["status"] == "match":
            continue
        if direct:
            task["prompt"] += (
                "\n\n## Direct upstream import check\n"
                "The upstream function was tested in Faydark's local compile scope "
                f"and returned `{direct['status']}`. Use this evidence to adapt it; "
                "do not assume upstream match status guarantees a Faydark match.\n"
                f"{direct.get('detail', '')}"
            )
        selected.append(task)
        if len(selected) >= n:
            break
    return selected


def upstream_shared_declarations(code: str, local_scope: str) -> str:
    """Select referenced shared typedefs/macros absent from the local unit scope."""
    header = ROOT / "build" / "upstream" / "include" / "common.h"
    if not header.is_file():
        return ""
    source = header.read_text(errors="replace")
    local_names = set(re.findall(r"\b[A-Za-z_]\w*\b", without_comments(local_scope)))
    typedefs = {
        name: (declaration, type_text)
        for declaration, type_text, name in re.findall(
            r"(?m)^\s*(typedef\s+(.+?)\s+([A-Za-z_]\w*)\s*;)\s*$",
            source,
        )
    }
    shared_declarations = file_scope_declarations(source)
    needed = {
        name for name in typedefs
        if re.search(rf"\b{re.escape(name)}\b", code)
    }
    selected = set()
    while needed:
        name = needed.pop()
        if name in selected or name in local_names or name not in typedefs:
            continue
        selected.add(name)
        _, type_text = typedefs[name]
        needed.update(
            dependency for dependency in typedefs
            if re.search(rf"\b{re.escape(dependency)}\b", type_text)
        )
    declarations = [
        typedefs[name][0]
        for name in typedefs
        if name in selected
    ]
    statements = []
    statement = ""
    brace_depth = 0
    for character in shared_declarations:
        statement += character
        if character == "{":
            brace_depth += 1
        elif character == "}":
            brace_depth -= 1
        elif character == ";" and brace_depth == 0:
            if statement.strip():
                statements.append(statement.strip())
            statement = ""
    code_names = set(re.findall(r"\b[A-Za-z_]\w*\b", code))
    for statement in statements:
        declared_names = set(
            re.findall(r"\b(?:D_[0-9A-Fa-f]+|func_[0-9A-Fa-f]+)\b", statement)
        )
        type_match = re.match(
            r"\s*(?:struct|class|union)\s+([A-Za-z_]\w*)", statement
        )
        if type_match:
            declared_names.add(type_match.group(1))
        if statement.startswith("typedef "):
            typedef_match = re.search(r"\b([A-Za-z_]\w*)\s*;\s*$", statement)
            if typedef_match:
                declared_names.add(typedef_match.group(1))
        if (declared_names & code_names
                and not (declared_names & local_names)
                and statement not in declarations):
            declarations.append(statement)
    for macro, value in re.findall(
        r"(?m)^\s*#define\s+([A-Za-z_]\w*)([^\n]*)", source
    ):
        if macro not in local_names and re.search(rf"\b{re.escape(macro)}\b", code):
            declarations.append(f"#define {macro}{value}")
    return "\n".join(declarations) + ("\n" if declarations else "")


def try_direct_upstream(name: str) -> dict | None:
    """Compile the upstream body unchanged in Faydark's scope before asking a model."""
    reference = upstream_reference(name)
    if not reference:
        return None
    upstream_name, source = reference
    upstream_path = ROOT / "build" / "upstream" / "src" / f"{upstream_name}.c"
    if upstream_path.is_file():
        source = upstream_path.read_text(errors="replace")
    info = REPO.funcs[name]
    src_rel = REPO.unit_src.get(info["unit"])
    target = info["pretty"].split("(", 1)[0].strip()
    local_scope = prelude(src_rel)
    common_header = ROOT / "build" / "upstream" / "include" / "common.h"
    common_source = (
        common_header.read_text(errors="replace") if common_header.is_file() else ""
    )
    fingerprint = hashlib.sha256(
        "\0".join((name, upstream_name, target, source, local_scope, common_source)).encode()
    ).hexdigest()
    for record in reversed(results()):
        if (record.get("model") == DIRECT_MODEL
                and record.get("function") == name
                and record.get("fingerprint") == fingerprint):
            return record

    try:
        code = extract_function(source, upstream_name)
        code, replacements = re.subn(
            rf"(?<![\w~]){re.escape(upstream_name)}(?=\s*\()",
            target,
            code,
            count=1,
        )
        if replacements != 1:
            raise ValueError(f"could not rename upstream function {upstream_name}")
        code = upstream_shared_declarations(code, local_scope) + code
        result = check(name, code, src_rel)
    except (IndexError, SystemExit, ValueError) as error:
        code = ""
        result = {"status": "source_extract_error", "detail": str(error)}

    record = {
        "t": time.time(),
        "model": DIRECT_MODEL,
        "mode": "upstream",
        "function": name,
        "size": info["size"],
        "attempt": 1,
        "status": result["status"],
        "score": result.get("score", 0),
        "total": result.get("total", 0),
        "done": True,
        "code": code,
        "detail": result.get("detail", "")[:4000],
        "fingerprint": fingerprint,
        "upstream_name": upstream_name,
    }
    OUT.mkdir(parents=True, exist_ok=True)
    with RESULTS.open("a") as output:
        output.write(json.dumps(record) + "\n")
    if record["status"] == "match":
        stage_match(name, code, DIRECT_MODEL, 1, src_rel)
    return record


def extract_code(output: str) -> str:
    output = re.sub(r"<think>.*?</think>", "", output, flags=re.S)
    blocks = re.findall(r"```(?:cpp|c\+\+|c|cc)?[ \t]*\n(.*?)```", output, flags=re.S)
    if blocks:
        return max(blocks, key=len).strip()
    return output.strip() if "{" in output and "}" in output else ""


def has_target_definition(code: str, pretty: str) -> bool:
    """Reject prototype/header-only replies before starting a compiler process."""
    qualified = pretty.split("(", 1)[0].strip()
    target = qualified.rsplit("::", 1)[-1]
    if target.startswith("operator"):
        return True
    pattern = re.compile(rf"(?<![\w~]){re.escape(target)}\s*\(")
    for match in pattern.finditer(code):
        open_paren = code.find("(", match.start())
        depth = 0
        close_paren = None
        for index in range(open_paren, len(code)):
            if code[index] == "(":
                depth += 1
            elif code[index] == ")":
                depth -= 1
                if depth == 0:
                    close_paren = index
                    break
        if close_paren is None:
            continue
        suffix = code[close_paren + 1:].lstrip()
        while True:
            qualifier = re.match(
                r"(?:\b(?:const|volatile|override|final|noexcept)\b|&&|&)\s*", suffix
            )
            if not qualifier:
                break
            suffix = suffix[qualifier.end():]
        if suffix.startswith("{"):
            return True
    return False


def concise_compile_errors(detail: str, limit: int = 4) -> str:
    """Keep actionable compiler errors and drop noisy include/context cascades."""
    patterns = (
        "error:", "fatal error:", "undefined type", "undeclared",
        "parse error", "syntax error", "invalid use", "not declared",
        "no matching", "cannot convert", "incomplete type",
        "undefined reference", "multiple definition", "collect2:",
        "previous declaration", "redefinition", "conflicts with",
        "no such file", "cannot open",
        "member function declared in class",
    )
    lines = []
    for line in detail.splitlines():
        stripped = line.strip()
        lower = stripped.lower()
        if stripped and any(pattern in lower for pattern in patterns) and stripped not in lines:
            lines.append(stripped)
        if len(lines) == limit:
            break
    if lines:
        return "\n".join(lines)
    output = [line.strip()[:300] for line in detail.splitlines() if line.strip()]
    if output:
        return "No recognized compiler error diagnostic; compiler output:\n" + "\n".join(
            output[:limit]
        )
    return "compiler failed without diagnostics"


def retry_guidance(status: str, detail: str) -> str:
    if status == "compile_error":
        return (
            "The local compiler rejected this attempt. Fix the first reported "
            "diagnostic only. Use names and declarations from the supplied scope; "
            "do not invent externs, duplicate class definitions, or define a class "
            "method unless that method is declared in the class. Keep the requested "
            "function signature unchanged."
        )
    if status == "mismatch":
        return (
            "The code compiles, but its instructions differ. Use the `-` lines as "
            "retail instructions and `+` lines as your instructions at the shown "
            "offsets. Change only the source construct responsible for those "
            "differences; preserve already-matching logic and instruction order."
        )
    return "Return a complete definition of the requested function using the exact signature."


def repeated_failure(records: list[dict]) -> str | None:
    """Return a stop reason when two consecutive attempts repeat the same failure."""
    if len(records) < 2:
        return None
    previous, current = records[-2:]
    if current.get("status") != previous.get("status") or current.get("status") == "match":
        return None
    status = current.get("status")
    previous_detail = " ".join(previous.get("detail", "").split())
    current_detail = " ".join(current.get("detail", "").split())
    if status == "mismatch":
        if (previous.get("score") != current.get("score")
                or previous.get("total") != current.get("total")
                or previous_detail != current_detail):
            return None
        return f"same mismatch ({current.get('score', 0)}/{current.get('total', 0)}) repeated; moving on"
    if previous_detail and previous_detail == current_detail:
        return f"same {status} failure repeated; moving on"
    return None


def queue_permuter_candidate(name: str, model: str, src_rel: str | None,
                             attempt_record: dict, max_attempt: int) -> None:
    """Queue the best compiling mismatch after a model run exhausts its retries."""
    if not src_rel or attempt_record.get("status") != "mismatch":
        return
    PERMUTER_QUEUE.mkdir(parents=True, exist_ok=True)
    candidate_id = hashlib.sha1(f"{model}\0{name}".encode()).hexdigest()
    path = PERMUTER_QUEUE / f"{candidate_id}.json"
    if path.is_file():
        try:
            previous = json.loads(path.read_text())
        except ValueError as error:
            raise ValueError(f"invalid queued permuter candidate {path}: {error}") from error
        if previous.get("score", 0) * attempt_record["total"] >= (
            attempt_record["score"] * previous.get("total", 1)
        ):
            return
    payload = {
        "id": candidate_id,
        "function": name,
        "pretty": REPO.funcs[name]["pretty"],
        "unit": REPO.funcs[name]["unit"],
        "src": src_rel,
        "model": model,
        "attempt": attempt_record["attempt"],
        "max_attempts": max_attempt,
        "score": attempt_record["score"],
        "total": attempt_record["total"],
        "code": attempt_record["code"],
        "detail": attempt_record.get("detail", "")[:4000],
        "queued_at": time.time(),
        "farm_status": "queued",
        "farm_updated_at": time.time(),
        "farm_history": [],
    }
    if path.is_file():
        payload["farm_history"] = previous.get("farm_history", []) + [{
            "status": previous.get("farm_status", "queued"),
            "at": previous.get("farm_updated_at", previous.get("queued_at")),
            "score": previous.get("score"),
            "detail": previous.get("farm_detail", ""),
        }]
    temporary = path.with_suffix(".json.tmp")
    temporary.write_text(json.dumps(payload))
    temporary.replace(path)


def _norm(ins: str, name: str) -> str:
    """An instruction without what moves when code shifts: branch targets inside the
    function become <L>, other targets keep only their symbol."""
    def target(m):
        return "<L>" if m.group(1) == name else f"<{m.group(1)}>"
    return re.sub(r"\b[0-9a-f]{5,8} <([^>+]+)(?:\+0x[0-9a-f]+)?>", target, ins)


def compare(name: str, want: list[str], got: list[str]) -> dict:
    """Align retail and candidate instructions (like a text diff), so one extra or
    missing instruction counts once instead of shifting everything after it."""
    sm = difflib.SequenceMatcher(None, [_norm(i, name) for i in want], [_norm(i, name) for i in got], autojunk=False)
    same = sum(b.size for b in sm.get_matching_blocks())
    lines, changed, missing, extra = [], 0, 0, 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            if i2 - i1 > 2:
                lines.append(f"  ... {i2 - i1} identical instructions (retail 0x{i1 * 4:x}-0x{(i2 - 1) * 4:x}) ...")
            else:
                lines += [f"  0x{(i1 + k) * 4:03x}  {want[i1 + k]}" for k in range(i2 - i1)]
            continue
        changed += min(i2 - i1, j2 - j1)
        missing += max(0, (i2 - i1) - (j2 - j1))
        extra += max(0, (j2 - j1) - (i2 - i1))
        lines += [f"- 0x{k * 4:03x}  {want[k]}    <- retail has this" for k in range(i1, i2)]
        lines += [f"+ 0x{k * 4:03x}  {got[k]}    <- yours has this" for k in range(j1, j2)]
    summary = (f"{same} of {len(want)} retail instructions are in your code in the same order; "
               f"{changed} differ, {missing} missing, {extra} extra "
               f"(retail {len(want) * 4} bytes, yours {len(got) * 4} bytes).")
    body = "\n".join(lines)
    if len(body) > 6000:
        body = body[:6000] + "\n  ... (truncated)"
    return {"score": same, "total": max(len(want), len(got)), "detail": summary + "\nDifferences (- retail, + yours):\n" + body}


def check(name: str, code: str, src_rel: str | None):
    """Compile `code` in the unit's scope and compare `name` with retail."""
    code = re.sub(r"^\s*#\s*include\b.*$", "", code, flags=re.M)  # models add them; the scope is given
    if re.search(r"\basm\s*\(|__asm__", code):
        return {"status": "rejected", "detail": "no inline asm or asm() labels allowed"}
    fakes = fake_constructs(code, "line ")
    if fakes:
        return {"status": "rejected", "detail": "fake-match constructs are not allowed (write plain code):\n" + "\n".join(fakes)}
    pre = prelude(src_rel)
    stem = "cand_" + uuid.uuid4().hex[:10]
    WORK.mkdir(parents=True, exist_ok=True)
    path = WORK / f"{stem}.cpp"
    path.write_text(pre + "\n// ---- candidate\n" + code + "\n")
    offset = (pre + "\n// ---- candidate\n").count("\n")
    try:
        with LOCK:
            env = dict(os.environ, EE_FLAGS_FOR=str(ROOT / src_rel)) if src_rel else None
            r = subprocess.run([PY, "tools/match.py", str(path), name], cwd=ROOT, env=env,
                               capture_output=True, text=True, timeout=180)
        out = r.stdout
        if r.returncode != 0:
            err = re.sub(rf"{re.escape(str(path))}:(\d+)",
                         lambda m: f"candidate:{int(m.group(1)) - offset}", r.stderr)
            return {"status": "compile_error", "detail": concise_compile_errors(err)}
        if re.search(r"^OK ", out, re.M):
            return {"status": "match", "score": 1, "total": 1, "detail": ""}
        m = re.search(r"^-- .*?instructions identical, size (0x[0-9a-f]+) vs (0x[0-9a-f]+)", out, re.M)
        if m:
            info = REPO.funcs[name]
            want = disasm(ORIG, info["addr"], info["size"])
            got = disasm(ROOT / "build" / "match" / f"{stem}.elf", info["addr"], int(m.group(1), 16))
            return {"status": "mismatch", **compare(name, want, got)}
        index = load_json(ROOT / "build" / "match" / stem / "index.json", {})
        defined = ", ".join(f"{demangle(k).pretty} [{k}]" for k in index) or "nothing"
        return {"status": "wrong_signature",
                "detail": f"the code must define {REPO.funcs[name]['pretty']} with mangled name {name}; it defines: {defined}"}
    except subprocess.TimeoutExpired:
        return {"status": "compile_error", "detail": "timed out"}
    finally:
        path.unlink(missing_ok=True)
        subprocess.run(["rm", "-rf", str(ROOT / "build" / "match" / stem)])
        for suffix in (".elf", ".ld", ".syms.ld"):
            (ROOT / "build" / "match" / f"{stem}{suffix}").unlink(missing_ok=True)


def stage_match(name: str, code: str, model: str, attempt_number: int, src: str | None) -> None:
    MATCHED.mkdir(parents=True, exist_ok=True)
    (MATCHED / f"{re.sub(r'[^\w.]', '_', name)[:120]}.cpp").write_text(
        f"// {REPO.funcs[name]['pretty']} [{name}]\n// unit {REPO.funcs[name]['unit']}, scope of {src}\n"
        f"// matched by {model}, attempt {attempt_number}, {time.strftime('%Y-%m-%d %H:%M')} (tools/worker/candidates.py)\n\n"
        + code + "\n")


def attempt(body: dict) -> dict:
    REPO.refresh()
    name = body["function"]
    if name not in REPO.funcs:
        return {"status": "error", "detail": f"unknown function {name}"}
    mode = body.get("mode", "todo")
    include_upstream = body.get("include_upstream", False) is True
    model = body.get("model", "unknown")
    n = int(body.get("attempt", 1))
    max_n = int(body.get("max_attempts", 3))
    src = REPO.done.get(name) if mode == "benchmark" else REPO.unit_src.get(REPO.funcs[name]["unit"])
    code = extract_code(body.get("output", ""))
    if not code:
        res = {"status": "no_code", "detail": "no ```cpp block in the reply"}
    elif not has_target_definition(code, REPO.funcs[name]["pretty"]):
        res = {
            "status": "incomplete_code",
            "detail": (
                f"reply must define {REPO.funcs[name]['pretty']}; a class, prototype, "
                "or header declaration is not the requested function body"
            ),
        }
    else:
        res = check(name, code, src)
    res.setdefault("score", 0)
    res.setdefault("total", 0)
    res["done"] = res["status"] == "match" or n >= max_n
    rec = {"t": time.time(), "model": model, "mode": mode, "function": name, "size": REPO.funcs[name]["size"],
           "attempt": n, "status": res["status"], "score": res["score"], "total": res["total"], "done": res["done"],
           "code": code, "detail": res.get("detail", "")[:4000]}
    # this series of attempts (since its attempt 1), to retry from the best one rather than the last
    series = []
    for r in results():
        if r.get("model") == model and r.get("mode") == mode and r.get("function") == name:
            series = [] if r.get("attempt") == 1 else series
            series.append(r)
    series = ([] if n == 1 else series) + [rec]
    stop_reason = None if res["status"] == "match" else repeated_failure(series)
    if stop_reason:
        res["done"] = True
        res["stop_reason"] = stop_reason
    rec["done"] = res["done"]
    if stop_reason:
        rec["stop_reason"] = stop_reason
    best_mismatch = max(
        (r for r in series if r.get("status") == "mismatch" and r.get("code")),
        key=lambda r: r["score"],
        default=None,
    )
    OUT.mkdir(parents=True, exist_ok=True)
    with open(RESULTS, "a") as f:
        f.write(json.dumps(rec) + "\n")
    if res["status"] == "match" and mode in ("todo", "upstream"):
        stage_match(name, code, model, n, src)
    elif res["done"] and mode in ("todo", "upstream") and best_mismatch:
        queue_permuter_candidate(name, model, src, best_mismatch, max_n)
    # what the next attempt needs, so the workflow can feed this reply straight back to the model
    res.update({"function": name, "mode": mode, "model": model, "max_attempts": max_n})
    if not res["done"]:
        task = task_for(name, mode, include_upstream)
        base = task["prompt"]
        best = best_mismatch
        if best:
            # Keep the strongest compiling attempt as the base, even after a later
            # compile failure or incomplete response.
            res["prompt"] = (base + f"\n\n## Your best attempt so far (attempt {best['attempt']}: {best['score']} of {best['total']} instructions)\n"
                             f"```cpp\n{best['code']}\n```\n\n## Its differences\n{best.get('detail', '')}\n\n"
                             f"## Latest attempt ({n}) result: {res['status']}\n"
                             f"{res.get('detail', '')}\n\n"
                             f"{retry_guidance(res['status'], res.get('detail', ''))} "
                             "Reply with the complete corrected ```cpp block.")
        else:
            res["prompt"] = (base + f"\n\n## Your previous attempt ({n} of {max_n})\n```cpp\n{code}\n```\n"
                             f"\n## Result: {res['status']}\n{res.get('detail', '')}\n\n"
                             + retry_guidance(res["status"], res.get("detail", ""))
                             + " Reply with the complete corrected ```cpp block.")
        res["system"] = task["system"]
        res["attempt"] = n + 1
    return res


def stats() -> dict:
    agg = defaultdict(lambda: {"functions": set(), "matched": set(), "attempts": 0, "attempts_to_match": []})
    for r in results():
        a = agg[(r.get("model"), r.get("mode"))]
        a["functions"].add(r["function"])
        a["attempts"] += 1
        if r["status"] == "match":
            a["matched"].add(r["function"])
            a["attempts_to_match"].append(r["attempt"])
    out = []
    for (model, mode), a in sorted(agg.items(), key=lambda kv: (str(kv[0][0]), str(kv[0][1]))):
        nf = len(a["functions"])
        out.append({"model": model, "mode": mode, "functions": nf, "matched": len(a["matched"]),
                    "rate": round(len(a["matched"]) / nf, 3) if nf else 0, "attempts": a["attempts"],
                    "avg_attempts_to_match": round(sum(a["attempts_to_match"]) / len(a["attempts_to_match"]), 2)
                    if a["attempts_to_match"] else None})
    return {"stats": out}


class Handler(BaseHTTPRequestHandler):
    def reply(self, code, obj):
        body = json.dumps(obj).encode()
        self.send_response(code)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        u = urlparse(self.path)
        q = {k: v[0] for k, v in parse_qs(u.query).items()}
        try:
            if u.path == "/health":
                self.reply(200, {"ok": True})
            elif u.path == "/tasks":
                self.reply(200, {"tasks": tasks(q)})
            elif u.path == "/stats":
                self.reply(200, stats())
            else:
                self.reply(404, {"error": "not found"})
        except Exception as e:
            self.reply(500, {"error": f"{type(e).__name__}: {e}"})

    def do_POST(self):
        try:
            n = int(self.headers.get("Content-Length", 0))
            body = json.loads(self.rfile.read(n) or b"{}")
            if urlparse(self.path).path == "/try":
                self.reply(200, attempt(body))
            else:
                self.reply(404, {"error": "not found"})
        except Exception as e:
            self.reply(500, {"error": f"{type(e).__name__}: {e}"})

    def log_message(self, *a):
        pass


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--host", default="0.0.0.0")
    ap.add_argument("--port", type=int, default=8770)
    a = ap.parse_args()
    print(f"candidate service on {a.host}:{a.port}", flush=True)
    ThreadingHTTPServer((a.host, a.port), Handler).serve_forever()


if __name__ == "__main__":
    main()
