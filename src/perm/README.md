# Permuter hints

`<mangled name>.cpp`: one draft function, as in its unit, with
[decomp-permuter](https://github.com/simonlindholm/decomp-permuter) `PERM_` macros
(`PERM_LINESWAP`, `PERM_GENERAL`, `PERM_RANDOMIZE`, `PERM_INT`, `PERM_TERNARY`, ...)
around the spots worth searching. `tools/permute.py` uses it in place of the
function's text from the unit, and the permuter farm tries drafts with hints first.
These files are never compiled into the build.

There are none now: every function that had one matches. The 36 old ones are in the git history (up to commit 871fe6f7).
