# What's left

Shown on the dashboard (tools/worker/dashboard.py reads the table below; the
"Drafts" column there is counted live from `#ifdef NONMATCHING` blocks under the
row's paths, comma-separated). Keep one row per area; update it when an area's state changes.

| Area | Path | What's left | Next step | Status |
|------|------|-------------|-----------|--------|
| Game code | src/main | about 83% of the code bytes: the units in config/decomp_queue.txt, plus the drafts here | the agent works the queue top to bottom; the permuter farm retries drafts | in progress |
| Sony SDK libraries | src/lib/sce, src/lib/lgcodec | the libraries without a source release; matched by hand like game code | through the queue, as for game code | in progress |
| libxml2 2.3.6 | src/lib/libxml2 | 4 of 865 functions: xmlParseSystemLiteral, xmlParsePI, xmlParseCDSect, htmlParseTryOrFinish | no layout pad fixes them; likely a local source patch by the developers | blocked |
| newlib 1.9.0 (libc) | src/lib/newlib-1.9.0, src/lib/newlib | _vfprintf_r, _strtod_r, _fdopen_r, the malloc wrappers, and the hand-written leftovers in src/lib/newlib | compare against the retail code for a source or flag difference | todo |
| newlib libm (fdlibm) | src/lib/libm | 12 files written by hand so far; the original libm/math sources not swept yet (the first sweep picked libm/mathfp) | sweep libm/math with the libc flags, then retire the hand-written copies | todo |
| libgcc / libstdc++ | — | the compiler runtime: not started | needs the GCC 2.96-ee sources (a download to approve) | needs approval |
| zlib 1.1.4 | src/lib/zlib | nothing: 86/86 matched | — | done |
