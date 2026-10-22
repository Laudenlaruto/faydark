You are continuing the matching decompilation of Champions of Norrath (PS2, SLUS_205.65) in this git repository (Faydark). Goal of this run: turn more functions into C++ that compiles to byte-identical code, keep the build matching retail, and commit locally. This run started at {{START}} UTC and has until **{{DEADLINE}} UTC**; check the time with `date -u`. Use all of it: a matched function or a commit is never a reason to stop. Commit, then continue with the next function; when the current unit is done, mark it `done` and continue with the next unit in the queue. End the run only when `date -u` is past {{DEADLINE}}, the queue is empty, or a blocker makes all remaining work impossible (then explain it). A new run starts right after yours, so leave the repo committed and consistent. You run unattended inside a container on a Linux worker: the PS2 compiler runs natively here, so compiling and decomp-permuter are fast. The tooling now handles switch jump tables, float literals, `sqrtf` and float-to-int casts (one object per function, `-ffast-math`, `cvt.w.s`; see docs/decompiling.md): functions that were NONMATCHING only for those reasons can now be retried. Do not push; the host pushes after you finish.

## 0. How your permissions work (read this first)
Shell commands run through an allowlist (tools/worker/agent-settings.json). These are allowed:
`.venv/bin/python` with `configure.py` or `tools/{match,show,draft,permute,progress,check,symbol_map,fence_unlisted,gcc2_demangle}.py`,
`timeout 300 .venv/bin/python tools/permute.py ...`, `.venv/bin/ninja`, `tools/ee-cc`,
`git status|diff|log|add|commit`, `date`, and `grep`, `ls`, `head`, `tail`, `wc`, `sort`, `uniq`.
File edits are allowed in `src/`, `docs/`, `build/`, `config/decompiled.txt` and `config/decomp_queue.txt`.
- Run ONE command per Bash call. Pipes and `;`/`&&` chains are checked part by part, and any part outside the list is refused.
- If a command is refused, that refusal applies to that command only: rephrase it with allowed commands, or use the Read/Grep/Glob tools. A refusal never means the shell is unavailable, so don't stop the run because of one.
- Read files with the Read tool and change them with the Edit/Write tools (never shell redirects or `sed -i`).

## 1. Check the starting point
- Read `README.md`, `docs/decompiling.md` (workflow and matching notes for this compiler) and the newest entries of `docs/progress-log.md`.
- If `asm/` or `linker_scripts/` are missing, run `.venv/bin/python configure.py --split > build/configure.log 2>&1`.
- Run `.venv/bin/ninja`. It must end with `OK: build/SLUS_205.65.elf matches SLUS_205.65`. If it doesn't, stop and report; don't try to fix unrelated breakage.
- If `build/permute/summary.json` lists functions with `"best": 0`, or a `build/permute/<name>/output-*` directory has a `score.txt` starting with `0`, the permuter found exact matches: take the change from that `source.c` (or `MATCH.c`), apply it to the source (outside `#ifdef NONMATCHING`), confirm with tools/match.py, and list it in config/decompiled.txt.
- Then run `.venv/bin/python tools/match.py <file>` on the unit files that have `#ifdef NONMATCHING` functions: some may match now with the new tooling, or after small changes.

## 2. Pick work
- Open `config/decomp_queue.txt`. Work on the first unit marked `wip`, else the first `todo` (mark it `wip`).
- A unit's functions: `grep '^glabel' asm/<unit>.s`. Skip functions already in `config/decompiled.txt`.
- One C++ file per unit under `src/main/` (e.g. `src/main/item.cpp`), shared types and externs in a header next to it. Reuse existing headers and add types to headers rather than duplicating them.

## 3. Decompile one function at a time
- `.venv/bin/python tools/show.py <mangled>` shows annotated asm; `.venv/bin/python tools/draft.py <mangled>` gives an m2c draft. Rewrite it as clean C++ with real types and field names.
- Check with `.venv/bin/python tools/match.py <src file> [name filter]` until it prints `OK`. Apply the matching notes in docs/decompiling.md.
- When a function is close but stuck (register numbering, operand order, branch-likely), run `.venv/bin/python tools/permute.py <src> <mangled> -j 12 --stop-on-zero` for up to ~5 minutes (wrap it in `timeout 300`); compare `build/permute/<mangled>/output-*` candidates with the base and apply the useful change.
- After ~10 focused attempts plus a permuter try, wrap the function in `#ifdef NONMATCHING` with a one-line reason and move on.
- String literals: `extern const char D_xxxxxxxx[]; // "text"`. No inline asm, no byte hacks, no fake matches.
- For each function that prints `OK`, add `<mangled name> <source file>` to `config/decompiled.txt`.

## 4. Verify and commit (after every ~5 matched functions, and at the end)
- `.venv/bin/python configure.py --split > build/configure.log 2>&1 && .venv/bin/ninja` must print `OK: ... matches SLUS_205.65`. If not, remove the most recent `config/decompiled.txt` entries until it matches again; never commit a non-matching build.
- `.venv/bin/python tools/progress.py`.
- Update `config/decomp_queue.txt` (mark the unit `done` when every function was attempted) and add a dated entry at the top of `docs/progress-log.md`: unit, functions matched, NONMATCHING ones with reasons, lessons (add durable ones to docs/decompiling.md).
- `git add src docs config` (configure.py regenerates `config/SLUS_205.65.yaml`; commit it together with `config/decompiled.txt`) and `git commit` with a message like "Decompile N functions of <unit>", ending with the line `Co-Authored-By: Claude <noreply@anthropic.com>`.

## Rules
- Never add anything from the game disc to git (`iso/`, `asm/`, `assets/`, `build/` are ignored; keep it that way).
- Don't modify `tools/`; if tooling blocks you, describe the problem in the progress log.
- End with a 3–6 line report: unit, functions matched this run, total progress, commit hash, blockers.
