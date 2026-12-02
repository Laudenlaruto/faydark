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
import json
import os
import re
import subprocess
import sys
import sysconfig
from collections import defaultdict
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
    for src in sources:
        result = subprocess.run(
            [sys.executable, "tools/match.py", str(src)],
            cwd=ROOT,
            text=True,
            capture_output=True,
            env=PYTHON_ENV,
        )
        index_path = ROOT / "build" / "match" / src.stem / "index.json"
        if result.returncode or not index_path.is_file():
            # one draft that doesn't compile must not hold back every other unit's imports
            errors = [l for l in (result.stdout + result.stderr).splitlines() if "error" in l or ": no " in l or "undeclared" in l]
            print(f"skipping {src.relative_to(ROOT)}: the matcher failed" + "".join(f"\n  {l}" for l in errors[:5]), file=sys.stderr)
            continue
        index = json.loads(index_path.read_text())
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

    snapshots = {
        path: path.read_text()
        for path in [*promotable, decompiled_path, ROOT / "config" / "SLUS_205.65.yaml",
                     ROOT / "README.md"]
    }
    try:
        promoted: list[tuple[str, str]] = []
        for src, ranges in promotable.items():
            text = remove_guards(src.read_text(), ranges)
            src.write_text(text)
            promoted.extend(
                (symbol, str(src.relative_to(ROOT)))
                for _, _, symbols in ranges
                for symbol in symbols
            )
        promoted.extend((symbol, str(src.relative_to(ROOT))) for symbol, src in listable.items())
        if not decompiled_path.read_text().endswith("\n"):
            decompiled_path.write_text(decompiled_path.read_text() + "\n")
        with decompiled_path.open("a") as f:
            for symbol, src in sorted(promoted):
                f.write(f"{symbol:<48} {src}\n")
        configure = subprocess.run(
            [sys.executable, "configure.py", "--split"], cwd=ROOT, text=True, capture_output=True,
            env=PYTHON_ENV,
        )
        if configure.returncode:
            raise RuntimeError(configure.stdout + configure.stderr)
        build = subprocess.run(
            [str(ROOT / ".venv" / "bin" / "ninja")], cwd=ROOT, text=True, capture_output=True,
            env=PYTHON_ENV,
        )
        if build.returncode:
            raise RuntimeError("\n".join((build.stdout + build.stderr).splitlines()[-80:]))
        readme = ROOT / "README.md"
        text = readme.read_text()
        text, count = re.subn(
            r"(\*\*Status:\*\*.*?\b)\d+( functions are decompiled)",
            lambda m: f"{m.group(1)}{len(decompiled) + len(promoted)}{m.group(2)}",
            text,
            count=1,
            flags=re.S,
        )
        if count:
            readme.write_text(text)
        print(build.stdout[-2000:])
        print(f"Promoted {len(promoted)} function(s); full build and retail check passed.")
    except (OSError, RuntimeError) as error:
        for path, text in snapshots.items():
            path.write_text(text)
        restored = subprocess.run(
            [sys.executable, "configure.py", "--split"], cwd=ROOT, text=True, capture_output=True,
            env=PYTHON_ENV,
        )
        if restored.returncode:
            print("Could not regenerate restored configuration:\n" + restored.stderr, file=sys.stderr)
        else:
            restore_build = subprocess.run(
                [str(ROOT / ".venv" / "bin" / "ninja")], cwd=ROOT, text=True, capture_output=True,
                env=PYTHON_ENV,
            )
            if restore_build.returncode:
                detail = "\n".join((restore_build.stdout + restore_build.stderr).splitlines()[-80:])
                print("Could not rebuild the restored source state:\n" + detail, file=sys.stderr)
        print(f"Import rolled back: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
