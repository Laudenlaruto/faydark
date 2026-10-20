# Champions of Norrath asset formats

What is known about the files on the disc, how it was established, and what
`tools/assets/norrath.py` can already convert. All values are little-endian
unless noted. Function names refer to the retail executable's symbols (see
[symbol-map.md](symbol-map.md)); their disassembly is in `asm/`.

Status key: **decoded** = converted by the tool and verified; **parsed** =
structure understood, contents passed through raw; **identified** = we know
what it is and which code reads it, layout not yet worked out.

## Disc layout

| Path | What |
|---|---|
| `SLUS_205.65` | main executable (the one the decomp rebuilds) |
| `BG/DATA/` | all game data: 376 `.LMP`, 25 levels × (`.GOB` + `.TEX` + `.VAT`), caches |
| `BG/0MOD/`, `MODULES*/` | IOP modules (`.IRX`) and the DNAS image |
| `DATA/`, `DATA2/` | front-end / online UI (`.ESF` and compressed `.CSF`), loading screens (`.16`), text (`.WAD`) |
| `NETGUI/`, `NTGUI2.ELF` | network-setup GUI (a separate SCE executable) and its art |
| `CONF/` | network configuration, memory-card icon |

## Containers

### LMP — lump archive (decoded)

Most game data. Loaded with `lumpLoad__FPc`; members are looked up by a binary
search with `strcmp` in `lumpFind__FPvPc`, so names are stored **sorted**.

```
0x00  u16  count
0x02  u16  0
0x04  count × { u32 name_offset; u32 data_offset; u32 size }   // lumpInitNames__FPv turns name_offset into a pointer
....  NUL-separated names
....  member data, each 0x80-aligned
```

Identical members are stored once and shared (e.g. `barrel.tex` and
`barrel_explode.tex` point at the same bytes). Member types across all LMPs:

| Ext | Count | What | Status |
|---|---:|---|---|
| `.anm` | 3,680 | skeletal animation | identified |
| `.vag` | 3,641 | sound effect, standard Sony `VAGp` | **decoded** → WAV |
| `.tex` | 2,175 | texture (GS upload packets) | **decoded** → PNG |
| `.vif` | 1,617 | model: VIF/DMA packets for the VU1 renderer | identified |
| `.fnt` / `.uni` / `.etex` / `.bin` / `.m2v` | few | fonts, UTF-16 text, effect textures, misc, MPEG-2 video | identified |

### GOB — level archive (decoded)

One per level (`BATTLE1.GOB`, …), read by `gameLoadWorld__FPc` via `"%s.gob"`.

```
N × { char name[32]; u32 offset; u32 size }   // terminated by an empty name
....  members (LMPs), 0x800 (sector) aligned
```

A level GOB holds `<level>.lmp` plus environment LMPs (`env.lmp`, `waterenv.lmp`).
The level LMP contains:

| Member | What |
|---|---|
| `<level>.world` | level geometry, collision, doors, water, routes (`worldInitWorld__FP12_worldHeader` and the `world*` functions) |
| `objects.ob` | object placements |
| `script.scr` | compiled Pawn (AMX) level script. Public functions like `byeScript`, `checkForPut` are visible; natives are the `amx*__FP5__amxPi` functions in the executable |
| `*.cut` | cutscenes (`findCutDialog__Fv`, `executeAction__FP6Action`) |
| `ambient.bin` | plain-text ambient sound config |
| `ntsc_dialog.bin`, `pal_dialog.bin` | directory of the level's `.vat` audio bank (below) |
| `*.dbin`, `*.dlg.uni` | dialogue trees / UTF-16 dialogue text |

## Textures — `.tex` (decoded)

Each `.tex` is a 0x80-byte header plus the exact GIF packets the game DMAs to
the Graphics Synthesizer (`textureInitTexture__FP8_texture` relocates it).

```
0x00 u16 width        0x02 u16 height       (of the used image area)
0x08 u16 flags        (bit0 initialised, bit8 has relocation list)
0x10 u32 offset of the GIF packet stream (0x80)
0x80 GIF packets: per upload, a PACKED A+D tag (BITBLTBUF, TRXPOS, TRXREG, TRXDIR) then an IMAGE tag
```

Three kinds, all decoded by `tools/assets/tex.py`:

| Kind | Count | Palette upload | Image upload |
|---|---:|---|---|
| 8-bit indexed | 1,719 | PSMCT32 16×16 (256 colours, CSM1 order) | **PSMCT32 rectangles** of a PSMT8 image, covering only the used area of a `DBW*128`-texel-wide buffer |
| 4-bit indexed | 416 | PSMCT32 8×2 (16 colours) | PSMT4, effectively linear |
| true colour | 38 | — | PSMCT32 (5 of these are palette-only: the 16×16 palette is exported) |

The 8-bit case needs real GS memory emulation: the image is written to VRAM
as PSMCT32 and sampled as PSMT8, which swizzle differently. `tools/assets/gs.py`
models VRAM pages/blocks/columns. Its PSMT8 path is checked against an
independent, widely used unswizzle formula on random data (`tests/test_gs.py`), and
decoded textures were inspected visually (barrel staves and iron bands, dialog
box frames, ant body parts).

**Alpha:** most textures carry alpha that is *not* coverage (the barrel has
alpha ramps across a fully solid texture), so PNGs are RGB by default;
`--alpha` keeps it. PS2 alpha 0x80 = 1.0 and is rescaled to 0–255.

2 textures (`blank.tex`, `bigblank.tex` in `ENGINE.LMP`) have no image data by design.

## Audio

### `.vag` (decoded)

Standard Sony `VAGp`: 48-byte **big-endian** header (data size at 0x0C, sample
rate at 0x10), then SPU ADPCM. Rates seen: 8–22.05 kHz (362 files claim
1000 Hz, which is likely a placeholder in the header; check by ear).

### Level `.VAT` banks (decoded)

Raw SPU ADPCM, no header: a level's music, ambience and dialogue concatenated.
Indexed by `ntsc_dialog.bin` / `pal_dialog.bin` in the level LMP, read by
`soundFindDialog__FPc`:

```
N × 0x50-byte entries, terminated by an empty name:
0x00 char name[0x40]     e.g. "mx_theme_act2_l.vag"
0x40 u32  byte offset into the .vat
0x44 u32  sample rate    (24000)
0x48 u16  channels       (1)
0x4A s16  language       (matched against `language`; selects localised lines)
```

Stereo music is stored as separate `_l`/`_r` mono entries. Played through
`soundStartStream__FiPciiiiii` (`runAmbient__Fv`, the dialog functions).
`norrath.py extract-all --vat` splits every bank into named WAVs.

ADPCM decoding was sanity-checked statistically (no clipping; normalised
sample-to-sample difference 0.03–0.06 for music and 0.2–0.6 for effects,
against 1.13 for white noise).

### `.HD` / `.BD` (identified)

Sony standard sound bank (`IECSsreV` header + sample data), used by the
network GUI.

## Level texture streams — `<level>.TEX` (identified)

Hundreds of MB per level: `u32 0`, then `{u32 texture_id; u32 offset; u32 size}`
entries (560 for BATTLE1), with data on 0x2000 boundaries. Each blob is
compressed with the engine's own codec: see `vqDecompress__FP8_texture`
(vector quantisation), `texDecompressThread__FPv`, `texProcessDecompress__Fv`
and `CDecompress::analDecompress`. **Next step:** decompile those to unpack
the world textures; once unpacked they are ordinary `.tex` data.

## UI — `.ESF` / `.CSF` (CSF decoded, ESF identified)

`ESF` (magic `FJBO`) is the Snowblind engine's scene/UI format, parsed by
`VIESFParse` (with `VIESFParse::Convert4/8/16/24/32` for its images and
`AdpcmToPcm` for its sounds). `CSF` is a compressed ESF (`VICSFFile`):

```
0x00 'CESF'   0x04 u32 chunk count   0x10 u32 uncompressed size
0x30 zlib streams, each inflating to ≤ 256 KB, concatenated = the ESF
```

Verified: 7 CSFs in `DATA2/` decompress byte-identical to the ESFs shipped in
`DATA/` (`CONUI` differs only because the `DATA/` copy is an older build).

## Other

| File | What |
|---|---|
| `*.16` (`DATA2/LOADING*.16`, `ERROR*.16`) | raw 640×448 16-bit images (573,440 bytes) |
| `NETGUI/*.RGB` | raw 640×448 24-bit RGB |
| `*.WAD` (`WORDS.WAD`, `EULA.WAD`) | `WADF` string tables |
| `EQCACHE*`, `PICCACHE`, `WCACHE` `.HDR`/`.DAT` | precomputed equipment / picture / world caches streamed at runtime (`cacheClear__Fv`, `texDecompressThread__FPv`) |
| `*.IRX` | IOP modules (Sony + the game's `SNDDRV.IRX`) |
| `DNAS280.IMG` | DNAS disc-authentication image |
