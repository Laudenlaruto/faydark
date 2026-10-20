# Decompilation progress log

Newest first. One entry per working session / scheduled run.

## 2026-10-20 (later): resource unit continued, tooling
- Matched: `initFile` (34 functions in src/main/resource.cpp now in the build).
- NONMATCHING drafts: `cdProcess` (108/109 after a decomp-permuter find; one `beqz` vs `beqzl` left), `lumpLoad`
  (87/163, inlined lumpQuery loop), plus the four from before.
- Not started: `initLump`, `lumpLoadAsync`, `lumpPartialLoad`, `lumpLoadGlob`.
- New tools: `tools/draft.py` (m2c drafts), `tools/permute.py` (decomp-permuter
  for C++), `tools/ee-cc-daemon` (persistent compiler container).

## 2026-10-20: resource/lump loader (src/main/resource.cpp)
- 33 functions matching (lump table, lump lookup, CD/DVD reads, streaming, ResourceMap).
- NONMATCHING: `lumpFindByPrefix` (75/76, one swapped `addu` operand), `lumpUnload`,
  `loadDirectory`, `cdDirectoryLookup` (drafts).
- Not started: `initFile`, `initLump`, `cdProcess`, `lumpLoadAsync`, `lumpPartialLoad`,
  `lumpLoad`, `lumpLoadGlob`.
