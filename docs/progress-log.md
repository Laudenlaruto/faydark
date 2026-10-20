# Decompilation progress log

Newest first. One entry per working session / scheduled run.

## 2026-10-20: resource/lump loader (src/main/resource.cpp)
- 33 functions matching (lump table, lump lookup, CD/DVD reads, streaming, ResourceMap).
- NONMATCHING: `lumpFindByPrefix` (75/76, one swapped `addu` operand), `lumpUnload`,
  `loadDirectory`, `cdDirectoryLookup` (drafts).
- Not started: `initFile`, `initLump`, `cdProcess`, `lumpLoadAsync`, `lumpPartialLoad`,
  `lumpLoad`, `lumpLoadGlob`.
