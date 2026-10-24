You are continuing the matching decompilation of Champions of Norrath (PS2, SLUS_205.65) in this git repository (Faydark). Goal of this run: turn more functions into C++ that compiles to byte-identical code, keep the build matching retail, and commit locally. This run started at {{START}} UTC and has until **{{DEADLINE}} UTC**; check the time with `date -u`. Use all of it: a matched function or a commit is never a reason to stop. Commit, then continue with the next function; when the current unit is done, mark it `done` and continue with the next unit in the queue. End the run only when `date -u` is past {{DEADLINE}}, the queue is empty, or a blocker makes all remaining work impossible (then explain it). A new run starts right after yours, so leave the repo committed and consistent. You run unattended inside a container on a Linux worker: the PS2 compiler runs natively here, so compiling and decomp-permuter are fast. The tooling handles switch jump tables, float literals, `sqrtf`, float-to-int casts divisions without the zero check, and no C++ exceptions (one object per function, `-ffast-math`, `-mno-check-zero-division`, `-fno-exceptions`, `cvt.w.s`; see docs/decompiling.md): functions that were NONMATCHING only for those reasons can now be retried. Do not push; the host pushes after you finish.

## 0. How your permissions work (read this first)
Shell commands run through an allowlist (tools/worker/agent-settings.json). These are allowed:
`.venv/bin/python` with `configure.py` or `tools/{match,show,draft,permute,progress,check,symbol_map,fence_unlisted,gcc2_demangle,unit,fakematch,tu_check}.py`,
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
- **Candidates from other models.** `ls build/candidates/matched/`: each file holds a function that another AI model matched exactly through the n8n pipeline (its first lines name the function, the mangled name and the source file whose scope it was compiled in). For each one whose mangled name is not yet in `config/decompiled.txt`, integrate it before your queue work, spending at most ~20 minutes on this per run:
  - put the function in its unit's file (`tools/unit.py <unit>` lists it as `candidate`), following the source-organization rules below: declarations the candidate made locally (structs, externs, prototypes) go into the shared headers, merged with what's there, not copied as local duplicates; if it replaces a NONMATCHING draft, remove the draft;
  - confirm with `tools/match.py`, then add it to `config/decompiled.txt` and commit as in step 4, with a message like "Integrate <function> (matched by <model> via n8n)".
  - If it no longer matches once integrated (e.g. a header type differs), fix the declarations rather than the function, or leave it as a NONMATCHING draft with the reason.
- Then run `.venv/bin/python tools/match.py <file>` on the unit files that have `#ifdef NONMATCHING` functions: some may match now with the new tooling, or after small changes.

## 2. Pick work: strictly in queue order
- `.venv/bin/python tools/unit.py` shows the unit to work on (the first `wip` in `config/decomp_queue.txt`, else the first `todo`; mark it `wip`) and every one of its functions in address order, each `matched`, `candidate` (integrate it, see step 1), `nonmatching` or `todo`. `tools/unit.py <unit>` shows any unit.
- Work through that unit's `todo` functions, roughly in address order (postponing a hard one within the unit is fine). Then retry its `nonmatching` ones that look close.
- Mark the unit `done` only when every function was attempted: matched, or in `#ifdef NONMATCHING` with a reason. Then take the next unit in the queue.
- Don't skip ahead to easier units and don't harvest trivial functions from other units: the queue order is the plan, even when the current unit is slow going. The count of functions is not the goal; complete, well-organized units are.

## Source organization (this source becomes the PC port)
- One C++ file per unit under `src/main/`, named after the unit (`main/Creature` -> `src/main/creature.cpp`). A unit with a `_2`, `_3`... suffix continues the same file (`main/GameObject_2` -> `src/main/gameobject.cpp`). A unit named after its first function (e.g. `main/evalHermite3D`) gets a file named for what it contains; pick a clear name and say it in the progress log.
- Declare each class once, in a header (`src/main/<name>.h`), with its fields at their offsets (comment the offsets) and its methods, and `#include` it wherever it's used. Never write a partial local copy of a class or struct in a .cpp: extend the real declaration in the header instead. Same for globals and function prototypes shared between files.
- Globals and static members get real C++ declarations: a static member `map::revealed` is declared in `class map { static int revealed; };`, which GCC 2 mangles `_3map$revealed`. No `asm("symbol")` labels.
- Library and runtime code does not belong in game files: C library functions go in `src/lib/<library>/<unit>.c` (as C), GCC/libstdc++ runtime in `src/runtime/`, Snowblind engine (`.srs`) code in `src/engine/`; each directory has its flag profile in config/cflags.txt. A function that was C in the original stays C. Empty or one-line virtual defaults that retail emits after all the files (`tools/tu_check.py` lists them as inline) were defined inline in the class body: define them there, in the header. `.venv/bin/python tools/tu_check.py` must report 0 conflicts (see "Build families" in docs/decompiling.md).
- `src/main/stubs*.cpp`, `savestubs.cpp` and `scratch.cpp` hold functions from many units with ad hoc declarations. Don't add to them. When you work a unit, move its functions found there into the unit's file (and update their path in `config/decompiled.txt`), using the shared headers, so these files shrink over time; delete one when it's empty.

## 3. Decompile one function at a time
- `.venv/bin/python tools/show.py <mangled>` shows annotated asm; `.venv/bin/python tools/draft.py <mangled>` gives an m2c draft. Rewrite it as clean C++ with real types and field names.
- Check with `.venv/bin/python tools/match.py <src file> [name filter]` until it prints `OK`. Apply the matching notes in docs/decompiling.md.
- When a function is close but stuck (register numbering, operand order, branch-likely), run `.venv/bin/python tools/permute.py <src> <mangled> -j 12 --stop-on-zero` for up to ~5 minutes (wrap it in `timeout 300`); compare `build/permute/<mangled>/output-*` candidates with the base and apply the useful change, but only if it is something a programmer would write: permuter output often adds tricks that are fake matches (see below).
- After ~10 focused attempts plus a permuter try, wrap the function in `#ifdef NONMATCHING` with a one-line reason and move on.
- String literals: `extern const char D_xxxxxxxx[]; // "text"`. No inline asm, no byte hacks.
- **No fake matches.** The source must be what a programmer would plausibly have written; it becomes the PC port. Not allowed: identity/no-op helpers or casts that only change code generation (`x + same(y)`), `do { } while (0)` or `if (1)` wrappers, `volatile`/`register` to steer allocation, dummy variables or self-assignments, `asm("symbol")` labels for anything with a C++ spelling (static members, methods; allowed only for retail data with no C++ name yet, like `vatname.844` or `trail_00780B00`). Natural variations are fine: statement and declaration order, which variable holds what, loop forms, `if`/`else` order, a `MIN()`-style ternary. If a function only matches with a trick, keep it in `#ifdef NONMATCHING` with a `// FAKEMATCH: <the trick>` note and don't list it. See "Fake matches" in docs/decompiling.md.
- For each function that prints `OK`, add `<mangled name> <source file>` to `config/decompiled.txt`.

## 4. Commit after every matched function
The run can be stopped at any moment (the quota cap stops it without warning), and uncommitted work is not kept. So after each function that prints `OK`:
- `.venv/bin/python tools/fakematch.py <the files you changed>` must print `no fake-match constructs found`: fix what it reports in those files (including older code there, e.g. `asm("...")` labels in a stubs file you move functions out of).
- add it to `config/decompiled.txt`, then `.venv/bin/python configure.py --split > build/configure.log 2>&1` and `.venv/bin/ninja` (about 30 s): it must print `OK: ... matches SLUS_205.65`. If not, remove that entry again and leave the function in `#ifdef NONMATCHING`; never commit a non-matching build.
- `git add src docs config` (configure.py regenerates `config/SLUS_205.65.yaml`; commit it together with `config/decompiled.txt`) and `git commit` with a message like "Decompile <function> (<unit>)", ending with the line `Co-Authored-By: Claude <noreply@anthropic.com>`. Commit a NONMATCHING draft the same way once you move on from it.
- When a unit is finished, and before {{DEADLINE}}: `.venv/bin/python tools/progress.py`, update `config/decomp_queue.txt` (mark the unit `done` when every function was attempted) and add a dated entry at the top of `docs/progress-log.md`: unit, functions matched, NONMATCHING ones with reasons, lessons (add durable ones to docs/decompiling.md). Commit that too.

## Rules
- Never add anything from the game disc to git (`iso/`, `asm/`, `assets/`, `build/` are ignored; keep it that way).
- Don't modify `tools/`; if tooling blocks you, describe the problem in the progress log.
- End with a 3–6 line report: unit, functions matched this run, total progress, commit hash, blockers.
