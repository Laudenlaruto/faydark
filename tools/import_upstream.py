#!/usr/bin/env python3
"""Promote local drafts that are both upstream-confirmed and retail-exact.

    tools/import_upstream.py /path/to/champions-of-norrath
    tools/import_upstream.py /path/to/champions-of-norrath --apply

Upstream C source is not copied automatically: its types and declarations do
not map directly to Faydark's C++ units. This tool finds existing guarded
Faydark drafts whose retail addresses are marked matched upstream, checks them
with the local matcher, and optionally promotes only exact matches. Matched
functions the build's compile already emits outside any guard (compiler-made
destructors and type-info functions) are promoted by listing them.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
import sysconfig
import time
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

SITE_PACKAGES = str(Path(sysconfig.get_paths()["purelib"]))
if SITE_PACKAGES not in sys.path:
    sys.path.append(SITE_PACKAGES)

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from gcc2_demangle import demangle  # noqa: E402
from permute import extract_function  # noqa: E402

PYTHON_ENV = os.environ.copy()
PYTHON_ENV["PYTHONPATH"] = os.pathsep.join(
    value for value in (SITE_PACKAGES, PYTHON_ENV.get("PYTHONPATH", "")) if value
)

FAILED = ROOT / "build" / "import-failed.json"
RETRY_AFTER = 24 * 3600
# build output that says nothing about a failure: finished steps and compiler warnings
NOISE = re.compile(r"^\[\d+/\d+\]|warning:|^In file included|^\s+from |^`unsigned char'$")


def upstream_matched_addresses(path: Path) -> set[int]:
    metadata = json.loads(path.read_text())
    return {
        entry["vram"]
        for entry in metadata["functions"].values()
        if entry.get("matched_by") and isinstance(entry.get("vram"), int)
    }


def guarded_source_blocks(text: str) -> list[tuple[int, int, str]]:
    """Return (opening-line, closing-line, body) for NONMATCHING guards."""
    lines = text.splitlines(keepends=True)
    blocks = []
    stack = []
    for i, line in enumerate(lines):
        directive = re.match(r"\s*#\s*(if|ifdef|ifndef|endif)\b", line)
        if not directive:
            continue
        kind = directive.group(1)
        if kind in ("if", "ifdef", "ifndef"):
            stack.append(i)
        elif stack:
            opening = stack.pop()
            nested_nonmatching = any(
                re.match(r"\s*#\s*ifdef\s+NONMATCHING\b", lines[parent])
                for parent in stack
            )
            if (not nested_nonmatching
                    and re.match(r"\s*#\s*ifdef\s+NONMATCHING\b", lines[opening])):
                blocks.append((opening, i, "".join(lines[opening + 1:i])))
    return blocks


def source_name(mangled: str) -> str | None:
    parsed = demangle(mangled)
    if not parsed.is_mangled or not parsed.name:
        return None
    if not re.fullmatch(r"[A-Za-z_]\w*", parsed.name):
        return None
    return f"{parsed.cls}::{parsed.name}" if parsed.cls else parsed.name


def promotable_blocks(
    text: str, symbols: set[str], verified: set[str]
) -> list[tuple[int, int, set[str]]]:
    """Select guards containing only verified definitions from this source."""
    names = {symbol: source_name(symbol) for symbol in symbols}
    names = {symbol: name for symbol, name in names.items() if name}
    reverse: dict[str, list[str]] = defaultdict(list)
    for symbol, name in names.items():
        reverse[name].append(symbol)
    selected = []
    for opening, closing, body in guarded_source_blocks(text):
        if re.search(r"(?m)^\s*#\s*(?:else|elif|ifdef\s+NONMATCHING)\b", body):
            continue
        found = set()
        ambiguous = False
        for name, mangled in reverse.items():
            try:
                extract_function(body, name)
            except SystemExit:
                continue
            if len(mangled) != 1:
                ambiguous = True
                break
            found.add(mangled[0])
        if found and not ambiguous and found <= verified:
            selected.append((opening, closing, found))
    return selected


def remove_guards(text: str, ranges: list[tuple[int, int, set[str]]]) -> str:
    lines = text.splitlines(keepends=True)
    for opening, closing, _ in reversed(ranges):
        del lines[closing]
        del lines[opening]
    return "".join(lines)


def match_sources(sources: list[Path]) -> list[tuple[Path, subprocess.CompletedProcess, str | None]]:
    """tools/match.py on every source, in parallel (one by one it took 15 minutes), results in the sources' order.
    Sources with the same stem share build/match/<stem>, so those run one after the other."""
    by_stem: dict[str, list[Path]] = defaultdict(list)
    for src in sources:
        by_stem[src.stem].append(src)

    def run(group: list[Path]):
        out = []
        for src in group:
            index_path = ROOT / "build" / "match" / src.stem / "index.json"
            index_path.unlink(missing_ok=True)
            result = subprocess.run([sys.executable, "tools/match.py", str(src)], cwd=ROOT, text=True,
                                    capture_output=True, env=PYTHON_ENV)
            out.append((src, result, index_path.read_text() if index_path.is_file() else None))
        return out

    with ThreadPoolExecutor(int(os.environ.get("IMPORT_JOBS", "10"))) as pool:
        done = {src: (result, text) for group in pool.map(run, by_stem.values()) for src, result, text in group}
    return [(src, *done[src]) for src in sources]


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("upstream", type=Path, help="upstream checkout containing decompdecomp.json")
    parser.add_argument("--apply", action="store_true", help="promote exact local matches and verify the full build")
    args = parser.parse_args()

    upstream = args.upstream.resolve()
    metadata_path = upstream / "decompdecomp.json"
    if not metadata_path.is_file():
        parser.error(f"{metadata_path} does not exist")

    # Match.py's per-source index lists function names. Use the retail ELF
    # symbol table to restrict upstream status to the exact local VRAMs.
    matched_addrs = upstream_matched_addresses(metadata_path)
    retail = ROOT / "iso" / "SLUS_205.65"
    with retail.open("rb") as f:
        elf = ELFFile(f)
        retail_functions = {
            s.name: s["st_value"]
            for s in elf.get_section_by_name(".symtab").iter_symbols()
            if s.name and s["st_info"]["type"] == "STT_FUNC"
        }
    decompiled_path = ROOT / "config" / "decompiled.txt"
    decompiled = {
        fields[0]
        for line in decompiled_path.read_text().splitlines()
        if (fields := line.split()) and not fields[0].startswith("#")
    }

    proposals: list[tuple[Path, str]] = []
    # Matched symbols the build's own compile (no -DNONMATCHING) already emits: compiler-generated functions (a
    # class's destructor `_$_X`, its type-info function `__tfX`) come out with the vtable, outside any guard, so
    # promoting them only takes listing them. Several sources can emit the same one: the first source wins.
    unguarded: set[tuple[Path, str]] = set()
    symbols_by_source: dict[Path, set[str]] = defaultdict(set)
    verified_by_source: dict[Path, set[str]] = defaultdict(set)
    sources = sorted(
        p for p in (ROOT / "src").rglob("*")
        if p.suffix in (".c", ".cc", ".cpp")
        and "#ifdef NONMATCHING" in p.read_text(errors="replace")
    )
    for src, result, index_text in match_sources(sources):
        if result.returncode or index_text is None:
            # one draft that doesn't compile must not hold back every other unit's imports
            errors = [l for l in (result.stdout + result.stderr).splitlines() if "error" in l or ": no " in l or "undeclared" in l]
            print(f"skipping {src.relative_to(ROOT)}: the matcher failed" + "".join(f"\n  {l}" for l in errors[:5]), file=sys.stderr)
            continue
        index = json.loads(index_text)
        symbols_by_source[src].update(index)
        ok_pretty = {
            line[3:].strip()
            for line in result.stdout.splitlines()
            if line.startswith("OK ")
        }
        for symbol in index:
            if symbol in decompiled or symbol not in retail_functions:
                continue
            if retail_functions[symbol] not in matched_addrs:
                continue
            if demangle(symbol).pretty in ok_pretty:
                proposals.append((src, symbol))
                verified_by_source[src].add(symbol)
                if "/drafts/" not in index[symbol]:
                    unguarded.add((src, symbol))

    promotable: dict[Path, list[tuple[int, int, set[str]]]] = {}
    for src, symbols in symbols_by_source.items():
        ranges = promotable_blocks(src.read_text(), symbols, verified_by_source[src])
        if ranges:
            promotable[src] = ranges

    promotable_symbols = {
        (src, symbol)
        for src, ranges in promotable.items()
        for _, _, symbols in ranges
        for symbol in symbols
    }
    guarded_names = {symbol for _, symbol in promotable_symbols}
    listable: dict[str, Path] = {}
    for src, symbol in proposals:
        if (src, symbol) in unguarded and symbol not in guarded_names:
            listable.setdefault(symbol, src)
    for src, symbol in proposals:
        if (src, symbol) in promotable_symbols:
            state = "PROMOTABLE"
        elif listable.get(symbol) == src:
            state = "LISTABLE (built unguarded)"
        elif symbol in listable or symbol in guarded_names:
            state = "ALSO EMITTED BY ANOTHER SOURCE"
        else:
            state = "MATCHED, GUARD NEEDS MANUAL REVIEW"
        print(f"{state:34s} {symbol}  ({src.relative_to(ROOT)})")
    print(f"{len(proposals)} upstream-confirmed local draft(s) match; "
          f"{len(promotable_symbols)} function(s) in {sum(len(r) for r in promotable.values())} "
          f"guard block(s) are safe to promote, {len(listable)} more only need listing.")

    if not args.apply or not (promotable or listable):
        return 0

    # One draft that doesn't build used to undo the whole batch: when the batch fails, every source is tried alone,
    # and one that fails alone is left out for a day unless its file changes.
    sources = sorted({*promotable, *listable.values()})
    failed = load_failed()
    known = [src for src in sources if failed.get(source_key(src), 0) > time.time() - RETRY_AFTER]
    for src in known:
        print(f"Skipped {src.relative_to(ROOT)}: it failed to build less than a day ago (see {FAILED.relative_to(ROOT)})")
    sources = [src for src in sources if src not in known]
    if not sources:
        return 0

    def promote(batch: list[Path]) -> str | None:
        return try_promotion(
            {src: promotable[src] for src in batch if src in promotable},
            {symbol: src for symbol, src in listable.items() if src in batch},
            decompiled_path,
        )

    error = promote(sources)
    if error is None:
        return 0
    print(f"Import of {len(sources)} source(s) rolled back: {error}", file=sys.stderr)
    bad = sources
    if len(sources) > 1:
        bad = []
        for src in sources:
            error = promote([src])
            if error is not None:
                bad.append(src)
                print(f"Import of {src.relative_to(ROOT)} rolled back: {error}", file=sys.stderr)
    failed.update({source_key(src): time.time() for src in bad})
    FAILED.write_text(json.dumps(failed, indent=1))
    if not bad:
        return 0
    # the last attempt may have been undone: leave a build that fits the restored sources
    error = build_error()
    if error:
        print("Could not rebuild the restored source state:\n" + error, file=sys.stderr)
    return 1


def source_key(src: Path) -> str:
    return f"{src.relative_to(ROOT)}:{hashlib.sha1(src.read_bytes()).hexdigest()}"


def load_failed() -> dict[str, float]:
    try:
        entries = json.loads(FAILED.read_text())
    except (OSError, ValueError):
        return {}
    return {key: when for key, when in entries.items() if when > time.time() - RETRY_AFTER}


def build_error() -> str | None:
    """Regenerate the configuration and build; None when the image matches retail."""
    for command in ([sys.executable, "configure.py", "--split"], [str(ROOT / ".venv" / "bin" / "ninja")]):
        result = subprocess.run(command, cwd=ROOT, text=True, capture_output=True, env=PYTHON_ENV)
        if result.returncode:
            lines = [line for line in (result.stdout + result.stderr).splitlines() if not NOISE.search(line)]
            return "\n".join(lines[-80:])
    return None


def try_promotion(
    promotable: dict[Path, list[tuple[int, int, set[str]]]], listable: dict[str, Path], decompiled_path: Path
) -> str | None:
    """Promote these functions and build. On failure the files are put back (not rebuilt) and the error returned."""
    readme = ROOT / "README.md"
    snapshots = {
        path: path.read_text()
        for path in [*promotable, decompiled_path, ROOT / "config" / "SLUS_205.65.yaml", readme]
    }
    try:
        promoted: list[tuple[str, str]] = []
        for src, ranges in promotable.items():
            src.write_text(remove_guards(src.read_text(), ranges))
            promoted.extend((symbol, str(src.relative_to(ROOT))) for _, _, symbols in ranges for symbol in symbols)
        promoted.extend((symbol, str(src.relative_to(ROOT))) for symbol, src in listable.items())
        text = snapshots[decompiled_path]
        listed = sum(1 for line in text.splitlines() if line.strip() and not line.startswith("#"))
        decompiled_path.write_text(
            text.rstrip("\n") + "\n" + "".join(f"{symbol:<48} {src}\n" for symbol, src in sorted(promoted)))
        error = build_error()
        if error is None:
            text, count = re.subn(
                r"(\*\*Status:\*\*.*?\b)\d+( functions are decompiled)",
                lambda m: f"{m.group(1)}{listed + len(promoted)}{m.group(2)}",
                snapshots[readme],
                count=1,
                flags=re.S,
            )
            if count:
                readme.write_text(text)
            print(f"Promoted {len(promoted)} function(s); full build and retail check passed: "
                  + ", ".join(symbol for symbol, _ in sorted(promoted)))
            return None
    except OSError as problem:
        error = str(problem)
    for path, text in snapshots.items():
        path.write_text(text)
    return error


if __name__ == "__main__":
    raise SystemExit(main())
