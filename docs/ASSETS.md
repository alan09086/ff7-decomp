# FF7 decomp: asset list, data half

First version. Written 2026-10-13. The tree was read at `main` = `bd411c4`, where `src/`,
`include/` and `config/` were the same as at `a17044d`. The names and line numbers were
checked again at `146c3f3`. Between the two commits only `src/mini/snobo/snobo.c` and
`src/mini/snobo2/snobo2.c` changed. Units merge into `main` during a round, so a line
number here can be stale; search for the function name.

Purpose: the port readiness report asked for "an asset list: which disc files are code,
which are data, and the format of each data kind". `docs/DISC_INVENTORY.md` holds the
code half. This file holds the data half: what data is on the discs, which code reads
it, which C types describe it, and how the code finds it.

## How to read this file

- Paths in backticks are relative to the repository root. Disc paths
  (`FIELD/MD1STIN.DAT`) are written as in the inventory.
- "TSV" means `disks/manifests/inventory.tsv`. It has 3,458 rows, one per distinct path
  and content. Its columns are `discs`, `path`, `size`, `sha1`, `kind`, `functions`,
  `detail`. It has no sector column. `disks/manifests/sectors.tsv` has the
  sectors (columns `disc`, `path`, `sector`, `size`; 10,131 rows). It was added
  after the first version of this file, by `tools/disc/disc-sectors.py`.
  Sections 4.3 and 6.3 say what it settled.
- `docs/ASSETS_SECTOR_TABLES.md` (2026-10-13) reads the sector tables of section
  4.4 from the assembly data and ties every entry to a file: 945 of 945. Where a
  statement in section 3 says "inferred" or "unknown" about which files a table
  holds, that file's part "What this settles" has the answer and replaces it.
- "C" means the function has a C body in `src/`. "asm" means the function is an
  `INCLUDE_ASM(...)` line; its body was not read.
- "inferred" means a conclusion from evidence that is named in the same sentence. Check
  it before you build on it. "unknown" means the sources do not say.
- A sector is 2,048 bytes. "Sectors of a file" means its size divided by 2,048, rounded up.
- Sources read: the TSV, `docs/DISC_INVENTORY.md`, `docs/SUBSYSTEM_MAP.md`,
  the port readiness report of 2026-10-13 (since removed), `include/`, `src/`, `config/us.yaml`, `config/symbols.*.txt`.
- Not read: `asm/`, `build/`, `expected/`, the disc images and the extracted disc files.
  No build was run. Several sector tables are in assembly data segments. Their values are
  absent from this file for that reason.
- Some structs in the tree carry comments that cite outside references (a wiki, Q-Gears,
  ff7-scarlet). This file reports the types as the tree has them. It does not use those
  references.
- Field counts ("34 members, 1 unknown") come from a regex scan of the struct bodies.
  Treat them as approximate.

---

## 1. Disc layout

### 1.1 Totals

| | Paths | Rows | Bytes (sum of file sizes) |
|---|---|---|---|
| All three discs together | 3,451 | 3,458 | 1,230,659,960 |
| Disc 1 | 3,377 | 3,377 | 643,280,813 |
| Disc 2 | 3,384 | 3,384 | 630,401,435 |
| Disc 3 | 3,370 | 3,370 | 567,909,827 |

The TSV `discs` column: 3,333 rows are on all three discs, 39 on disc 1 only, 49 on
disc 2 only, 30 on disc 3 only, 5 on discs 1 and 3, 2 on discs 2 and 3.

Code against data, by path: 3 executable names, 318 overlay files, 3,130 data files.
By row: 3,137 data rows, because 4 data paths have more than one content.

The TSV `kind` column has five values: `data` 418 rows, `lzs` 2,725, `code` 299,
`code-gz` 13, `psx-exe` 3. Six rows with kind `data` are code. `docs/DISC_INVENTORY.md`
lists them by hand: `FIELD/DSCHANGE.X`, `MAGIC/GATTAI.BIN`, `MAGIC/SLOW.BIN`,
`MAGIC/W_WIND.BIN`, `MENU/CHNGMENU.MNU`, `MENU/PATYMENU.MNU`. A row of kind `lzs` has
`inflated=<bytes>` in `detail`: the inventory script unpacked it as LZS (section 2.4).

### 1.2 Directories

"Files" counts distinct paths. "Bytes" sums the rows, so a path with two contents
counts twice. "Code" counts overlay and executable paths.

| Directory | Files | Code | Bytes | Extensions | Same on all three discs |
|---|---|---|---|---|---|
| (root) | 4 | 3 | 1,192,140 | `63` 1, `64` 1, `65` 1, `CNF` 1 | no (1.3) |
| `BATTLE` | 7 | 4 | 429,692 | `X` 4, `BIN` 3 | yes |
| `ENEMY1` | 60 | 0 | 1,169,953 | `LZS` 60 | yes |
| `ENEMY2` | 60 | 0 | 1,576,304 | `LZS` 60 | yes |
| `ENEMY3` | 60 | 0 | 1,415,774 | `LZS` 60 | yes |
| `ENEMY4` | 60 | 0 | 1,707,190 | `LZS` 60 | yes |
| `ENEMY5` | 60 | 0 | 1,528,844 | `LZS` 60 | yes |
| `ENEMY6` | 93 | 0 | 3,976,451 | `LZS` 91, `SND` 2 | yes |
| `FIELD` | 2,374 | 3 | 145,177,025 | `DAT` 787, `MIM` 787, `BSX` 787, `BCX` 9, `X` 2, `BIN` 1, `TDB` 1 | one file differs (1.3) |
| `INIT` | 3 | 0 | 35,722 | `BIN` 3 | yes |
| `MAGIC` | 318 | 289 | 47,271,467 | `BIN` 289, `LZS` 29 | yes |
| `MENU` | 26 | 13 | 521,000 | `MNU` 13, `TIM` 13 | yes |
| `MINI` | 38 | 7 | 4,403,596 | `BIN` 22, `LZS` 11, `SND` 2, `TIZ` 2, `DAT` 1 | yes |
| `MINT` | 2 | 0 | 3,460 | `CNF` 1, `BIN` 1 | no (1.3) |
| `MOVIE` | 127 | 0 | 973,700,145 | `MOV` 67, `STR` 30, `LZS` 13, `BIN` 10, `HTM` 5, `DAT` 1, `SND` 1 | no (1.3) |
| `SNOVA` | 17 | 1 | 1,149,307 | `LZS` 16, `BIN` 1 | disc 3 only |
| `SOUND` | 5 | 0 | 801,936 | `ALL` 3, `DAT` 2 | yes |
| `STAGE1` | 53 | 0 | 8,224,235 | `LZS` 53 | yes |
| `STAGE2` | 40 | 0 | 6,066,227 | `LZS` 40 | yes |
| `STARTUP` | 1 | 0 | 74,275 | `LZS` 1 | yes |
| `WORLD` | 43 | 1 | 30,235,217 | `TXZ` 24, `BOT` 4, `BSZ` 4, `EV` 4, `MAP` 4, `BIN` 1, `PRE` 1, `TBL` 1 | yes |

On one disc `FIELD` holds 145,090,878 bytes and the root holds 397,380 bytes.

### 1.3 What differs per disc

| Place | Disc 1 | Disc 2 | Disc 3 |
|---|---|---|---|
| Executable | `SCUS_941.63` | `SCUS_941.64` | `SCUS_941.65` |
| | The three names hold the same 397,312 bytes (one hash). | | |
| `SYSTEM.CNF` | 68 bytes | 68 bytes | 68 bytes |
| | Three different contents. | | |
| `MINT/DISKINFO.CNF` | 270 bytes | 145 bytes | 145 bytes |
| | Three different contents. | | |
| `MINT/MOVIE_ID.BIN` | 1,080 bytes | 1,220 bytes | 600 bytes |
| | Three different contents. | | |
| `FIELD/TUNNEL_6.MIM` | 86,147 bytes, kind `data` | 86,147 bytes, kind `lzs`, `inflated=234012` | same as disc 2 |
| `MOVIE` files | 72 | 79 | 48 |
| `MOVIE` bytes | 388,353,322 | 375,473,929 | 311,833,634 |
| `SNOVA` | absent | absent | 17 files |

`MOVIE` in detail: 33 files are on all three discs, 34 on disc 1 only, 45 on disc 2
only, 9 on disc 3 only, 5 on discs 1 and 3 (`GOLD2.MOV`, `GOLD3.MOV`, `GOLD4.MOV`,
`GOLD5.STR`, `GOLD6.MOV`), 1 on discs 2 and 3 (`WHITE2.BIN`).

The disc 1 copy of `FIELD/TUNNEL_6.MIM` did not pass the inventory script's LZS test.
Whether it is a damaged file or another format is unknown.

Every other file has one content on every disc that holds it.

### 1.4 Placeholder and duplicate files

- 232 files in `FIELD` are 2,048 bytes and are not `lzs`: 84 `DAT`, 73 `MIM`, 75 `BSX`.
  192 of them (`WM0` to `WM63`, three files each) share one hash. Field map ids 1 to 64
  carry these names in `g_FieldFileInfo`. `FIELD_Main` sets `GAMESTATE_WORLD` when the
  next map id is 1 to 64 (`src/field/field_main.c:271`). Inferred: they are placeholders.
- `WORLD/WM1.MAP` and `WORLD/WM1.BOT` are 2 bytes each, with one hash.
- `MOVIE/GDUMMY0.HTM` to `GDUMMY4.HTM` are 3 bytes each, with one hash (disc 2 only).
- 83 contents appear under more than one path. Examples: `ENEMY6/SEFFECT.LZS` and
  `MAGIC/KNIGHT15.LZS`; `ENEMY6/OVER2.SND` and `MOVIE/OVER2.SND`; `MAGIC/TUPON1.LZS`
  and `MAGIC/VAHA0_5.LZS`; `ENEMY6/ENEMY339.LZS` to `ENEMY352.LZS` (14 paths).

---

## 2. Containers and packing

Seven low-level forms repeat across the data kinds. A Rust reader needs each one once.

### 2.1 Gzip code overlay

- Shape: `GzHeader { s32 len; s32 unk4; }` (`src/main/main_private.h`), then a gzip stream.
- Unpack: `SysGzipBinDecompress(GzHeader* src, u8* dst)` in `src/main/15B44.c`, C. It
  calls `Unzip` (`src/main/unzip.c`, C), then writes `unk4 >> 2` zero words after the
  unpacked data. Inferred from that loop: `unk4` is the size of the zero-filled data
  that follows the code.
- Used by the 13 `code-gz` files. This form holds code, so it is outside this file
  except as a container.

### 2.2 Gzip section pack

- Shape: a list of sections. Each has a 6 byte header: `u16` packed size, `u16` unpacked
  size, `u16` type. A gzip stream follows. A packed size of 0 ends the list.
- Code, all C, in `src/main/15B44.c`: `SysGzipSetDataBlock`, `SysGzipGetType` (returns
  `0xFFFF` at the end), `SysGzipGetSize`, `SysGzipPackDecompressNextBlock`,
  `SysGzipPackDecompressById(src, dst, type)`.
- Used by `INIT/KERNEL.BIN` and `INIT/WINDOW.BIN`.

### 2.3 Bare gzip stream

`Unzip(u8* src, u8* dst)` is called on data with no header: on the whole of
`BATTLE/TITLE.BIN` (`src/brom/brom.c`) and on each scene inside `BATTLE/SCENE.BIN`
(`src/battle/batini.c`).

### 2.4 LZS

- Shape: a `u32` that holds the byte count of the packed stream, then the stream. The
  unpacked size is absent from the header. The TSV `detail` column gives it for every
  `lzs` row.
- Stream, from `SystemLzsDecompress(u8* src, u8* dst)` in `src/main/cd.c` (C): a flag
  byte is read low bit first. Bit 1 copies one literal byte. Bit 0 reads two bytes: a
  12-bit window position (the first byte, plus the high nibble of the second as bits 8
  to 11) and a length (low nibble of the second byte, plus 3). The window is 4,096
  bytes and positions start at `0xFEE` (the macros `N` 4096, `F` 18, `THRESHOLD` 2). A
  reference to a position before the start of the output gives zero bytes.
- Three implementations: `SystemLzsDecompress` (C); the streaming form in
  `src/main/lzss.s` (hand assembly: `SysCdromSetLzsExtract`, `SysCdromLzsExtract`,
  `func_80034D5C`), with a C version for the native build in `src/pc/lzs.c`; and
  `WmLzsDecompress` in `src/world/world.c` (C). The world copy ends at header value
  plus 3 bytes where the kernel copy ends at header value plus 4.
- Read calls: `SysCdromStartLoadLzs(sector, size, dst, cb)` and `SysCdromLoadLzs`
  (`src/main/cd.c`, C) read and unpack. `size` is not always the file size. The chocobo
  reads pass round values (`0x20000`, `0x30000`, `0x7D000`) and their sector ranges
  overlap. The `SEFFECT.LZS` read passes `0xA800`, the file size rounded up to a sector.
- 2,725 TSV rows are `lzs`.

### 2.5 Offset pack

- Form A: a table of `s32` byte offsets from the start of the pack.
  `SysCdromGetPackPointer(ptr, idx)` returns `ptr + ((s32*)ptr)[idx]` (`src/main/lzss.s`;
  the native body is in `src/pc/main.c`). Used on the `MOVIE/STAFF.BIN` family.
- Form B: `{ u32 numOffsets; u32 offsets[]; }`, offsets in bytes from the start. Types:
  `EffectModelHeader` (`src/magic/magic.h`), `BattleEnemyOffsets` and
  `BattleModelFileHeader` (`src/battle/battle1.c`), `BattlePlayerModelOffsets`
  (`src/battle/battle2.c`). Used by battle models, stages and effect models.

### 2.6 TIM images

The PlayStation SDK image format. Most code reads it through the SDK calls `OpenTIM`
and `ReadTIM` (`MENU_LoadTim` in `src/main/1F6B4.c`, battle, jet, highway, snobo2).
`SysLoadUncompressImg` in `src/main/btlinit.c` reads the header by hand: bit 3 of the
word at offset 4 marks a palette block, the word at offset 8 is that block's length,
a `RECT` is at offset `0xC` and pixels are at offset `0x14`.

### 2.7 Image block list

A `u32` block size, a `RECT`, then pixels; repeated, and ended by a block size of 0. The
world map walks it with `LoadImage((RECT*)(src + 1), src + 3); src += *src >> 2`
(`src/world/world.c`). The three blocks of a field `MIM` have the same header.

### 2.8 Addresses stored in files

Several files hold PS1 addresses that the code uses in place. A reader must know the
load address to turn them into offsets.

| File kind | Stored value | Evidence |
|---|---|---|
| Field `DAT` | 7 absolute pointers at the start | `FieldDatHeader`; `g_FieldTriggers = *g_FieldTriggersP` with no relocation (`field_main.c`). The file loads at `FIELD_DAT - 0x1C` = `0x80114FE4`. |
| Field `BSX`, `BCX` | `0x80000000` plus a file offset | The loaders add `(u32)file - 0x80000000` to `FieldModelPart.data`, `FieldModelAnimation.data` and `FieldModelEntry.modelData` (`field_model.c`). |
| Battle model | `BattleModelFileHeader.settingsAddress` | Cast to a pointer and read (`battle1.c:540`, `:617`). What relocates it, if anything, is unknown. |
| `MINI/TEXADR.BIN`, `MINI/XBINADR.BIN` | absolute pointers | Loaded straight into `g_JetTexAdr[10]` and `JetXbinAdr` (`jet.c`). The targets load at `0x800F0000`. |
| World model pack | `WmPackModels.models` | A `FieldModelEntry*` member read from the loaded file (`world.h`, `world.c:5712`). |

the port readiness report of 2026-10-13 (since removed) states the consequence: the native build must be 32-bit.

---

## 3. Data kinds

Each kind lists: the files, the code that loads or parses them, the C types, the
packing, and what is unknown.

### 3.1 Field scene files (`FIELD/*.DAT`)

- Files: 787. 703 are `lzs`; 84 are 2,048-byte placeholders (1.4). 9,908,545 bytes on
  disc, 19,547,916 unpacked. Examples: `FIELD/MD1STIN.DAT` (17,330; map id 116, the
  new-game map `0x74`), `FIELD/STARTMAP.DAT` (3,645), `FIELD/DUMMY.DAT` (7,169; id 0).
- Loader: `FieldLoadMimDatFiles` (`src/field/field_main.c:32`, C). It calls
  `SysCdromStartLoadLzs(g_FieldFileInfo[map * 6 + 0], g_FieldFileInfo[map * 6 + 1], FIELD_DAT_HEADER, NULL)`.
- Packing: LZS, whole file.
- Types: the file starts with `FieldDatHeader` (`src/field/field_private.h`, size
  `0x1C`): seven pointers, all named.

| Pointer | Section type | Where | State |
|---|---|---|---|
| `scripts` | `FieldScriptHeader`, then entity names (8 bytes each), `u32` offsets of the extra blocks, `u16` script offsets (32 per entity) | `include/game.h` | 10 members, 1 padding. The body layout is a comment in the struct. |
| `walkmesh` | `FieldWalkmesh`: `u16 triangleCount`, then `SVECTOR[count][3]`, then `FieldWalkmeshAccess[count]` | `field_private.h` | complete |
| `tilemap` | `FieldTilemap`: four `u32` offsets, then tile data. Tile records `FieldBgTile16`, `FieldBgTile`, `FieldBgAnimatedTile16` | `field_private.h`, `src/field/field_bg.c` | all members named |
| `camera` | `FieldCamera` (size `0x28`) | `field_private.h` | 4 members, 1 unknown |
| `triggers` | `FieldTriggers` (size `0x2E4`): 12 `FieldGateway`, 12 `FieldBgTrigger`, 12 `FieldArrow` | `include/game.h` | 23 members, 2 unknown byte runs |
| `encounters` | `FieldEncounters`: `enabled`, 6 standard, 4 special | `field_private.h` | complete. A comment in `FieldState` says a map has two sets. |
| `modelLoader` | `FieldModelLoaderHeader`, then `FieldModelLoaderData[]` (size 8 each) | `include/game.h` | The header is marked "Incomplete struct": 2 unknown bytes and `modelCount`. |

- Inside the scripts section: dialog text at `stringOffset`; AKAO music blocks and
  tutorials as the "extras" (`numExtras`; `GetAkaoBlockOffset` in
  `src/field/field_opcodes.c`).
- Script code: the interpreter is C (`src/field/field_event.c`, and 256 handlers in
  `g_FieldOpcodes`, `src/field/field_opcodes.c`). The handlers define the bytecode. No
  table of opcode lengths exists as data.
- Unknown: the number of `FieldCamera` records per map; the two unknown runs of
  `FieldTriggers`; the full `FieldModelLoaderHeader`; the text encoding of dialog
  strings (not read for this file).

### 3.2 Field background images (`FIELD/*.MIM`)

- Files: 787 paths. 714 rows are `lzs`; 73 are placeholders; one more row is the disc 1
  copy of `TUNNEL_6.MIM` (1.3). 115,890,807 bytes on disc, 201,706,504 unpacked.
  Examples: `FIELD/MD1STIN.MIM` (191,890), `FIELD/4SBWY_1.MIM` (31,634). The largest is
  432,954 bytes.
- Loader: `FieldLoadMimDatFiles` reads it by LZS to `FIELD_TEXTURE_BUFFER`
  (`0x80128000`). When the map was preloaded, `PreloadNextFieldMap` has read the packed
  file to `FIELD_LOAD_BUFFER` (`0x801B0000`) and `SystemLzsDecompress` unpacks it.
  `PreloadNextFieldMap` skips a map whose `MIM` size is 319,488 bytes or more.
- Parser: `FieldLoadMimToVram` (`src/field/field_loop.c:227`, C).
- Format, from that function: three blocks, each a `u32` block size, `u16` x, `u16` y,
  `u16` w, `u16` h, then data. The next block starts at the block size, counted from
  its own size word. Block 1 is the palette; it goes to VRAM at `(0, 480, 256, 16)`.
  Block 2 is image 1; its stored width is doubled, and it loads through
  `LoadTPage(data, 1, 0, x, y, w, h)`. Block 3 is image 2, read the same way; the
  upload is skipped when its block size is 0.
- Types: none. The function reads words into globals (`g_MimPaletteBlockSize`,
  `g_MimImage1X`, and so on).
- Unknown: nothing in the load path.

### 3.3 Field map models (`FIELD/*.BSX`)

- Files: 787. 712 are `lzs`; 75 are placeholders. 19,141,878 bytes on disc, 34,523,856
  unpacked. Sizes run from 90 to 117,418 bytes. Examples: `FIELD/MD1STIN.BSX` (38,922),
  `FIELD/4SBWY_2.BSX` (1,395).
- Loader: `FieldModelLoadAndInit` (`src/field/field_camera.c:21`, C) reads it by LZS to
  `FIELD_LOAD_BUFFER`. `LoadLocalFieldModelAndInitAll` (`src/field/field_model.c:126`,
  C) parses it.
- Types, all private to `field_model.c`:
  - `FieldBsxFile { u32 size; u32 sectionOffset; }`.
  - `FieldBsxSection { unk0, modelCount, texturesOffset, workspaceEndOffset }`.
  - `FieldBsxModel[modelCount]` after the section header: `0x30` bytes each, 34 members
    (id, scale, data offset, ambient colour, three lights, bone, part and animation
    ranges), 1 unknown.
  - `FieldBsxTextures { size, textureCount, tdbOffsetHigh, tdbOffsetLow }`, then
    `FieldBsxTexture { width, height, x, y, dataOffset }` per texture
    (`FieldModelLoadBsxTexToVram`).
  - `FieldTdbHeader` and `FieldTdbEntry`: a patch list that `FieldModelBsxTdbModify`
    applies. Entry types 0 to 3: copy to an address, replace a face texture (512
    bytes), replace a face palette (32 bytes), load an image to a `RECT`.
  - Per model, at `model + dataOffset`: `boneCount` records of 4 bytes
    (`FieldModelBone`), `partCount` records of `0x20` bytes (`FieldModelPart`),
    `animationCount` records of `0x10` bytes (`FieldModelAnimation`). The three types
    are in `include/game.h`, with all members named.
- Polygon data: `FieldModelCreatePktsForPart` (C) turns it into GPU packets, with one
  loop per primitive kind (`polyGT4Count` to `polyG4Count`).
- Animation data: `FieldModelAnimCalcMtrxs` is assembly on PS1 and has a C body under
  `NON_MATCHINGS`. `FieldModelBoneAnim` describes one bone record. The same holds for
  `FieldModelPrepareRender` and `FieldModelAddToRender`.
- Packing: LZS, whole file. Offsets inside are relative to the section or to the
  record that holds them; two pointer fields use the `0x80000000` form (2.8).
- Unknown: `FieldBsxSection.unk0`, `FieldBsxModel.unkB`, `FieldTdbHeader.unk4`. The
  three C bodies under `NON_MATCHINGS` have no byte proof.

### 3.4 Field shared character models (`FIELD/*.BCX`)

- Files: 9: `BALLET`, `CID`, `CLOUD`, `EARITH`, `KETCY`, `RED`, `TIFA`, `VINCENT`,
  `YUFI`. 68,241 bytes on disc, 111,704 unpacked. All `lzs`.
- Loader: `FieldModelLoadGlobalModels` and `FieldModelLoadBcx`
  (`src/field/field_model.c:722`, `:742`, C). The file comes from
  `global_model_files[9]` (`src/field/field_camera.c:8`), picked by
  `FieldModelLoaderData.globalModelId` 1 to 9.
- Order of the table, inferred from the nine sizes and the sector chain (section 4.3):
  `CLOUD`, `EARITH`, `BALLET`, `TIFA`, `RED`, `CID`, `YUFI`, `KETCY`, `VINCENT`.
- Types: the file starts with `FieldBsxFile`. At `sectionOffset` is a
  `FieldModelEntry` (`include/game.h`, size `0x24`), then bones, parts and animations as
  in 3.3. `modelData` uses the `0x80000000` form.
- Packing: LZS.
- Unknown: nothing in the load path.

### 3.5 Field face textures (`FIELD/FIELD.TDB`)

- Files: 1 (13,631 bytes, 66,128 unpacked).
- Loader: `FieldModelLoadGlobalModels` reads it by LZS from `face_texture_file`
  (`{126879, 13631}`, `field_camera.c:13`) to `g_FieldFaceTextureData`.
- Types: `FieldFaceTextureHeader { size, textureCount, paletteCount, texturesOffset, palettesOffset }`
  (`field_private.h`), complete. A texture is 512 bytes and uploads as an 8 by 32
  rectangle (`KawaiLoadEyesMouthTexToVram`). A palette is 32 bytes and uploads as 16 by 1.
- Index tables `g_FieldEyeTextureIndices[34][7]` and `g_FieldMouthTextureIndices[34][3]`
  are data in the field overlay (`src/field/field_kawai_char_model.c`).
- The file name comes from the size match only: inferred.

### 3.6 Kernel data (`INIT/KERNEL.BIN`)

- Files: 1 (22,376 bytes).
- Loader: `func_800148B4` (`src/main/btlinit.c`, C) loads kernel file 2 (`INIT_KERNEL`)
  to `0x801B0000`. The callback `func_80014750` (`src/main/144D8.c`, C) unpacks the
  sections. `func_80014934` reads the file again and unpacks section `KERNEL_INIT` to
  `&Savemap.party`. `main` calls it when `HandleTitle()` returns 1, before
  `SysInitNewGame` (`src/main/110B8.c:323`).
- Packing: gzip section pack (2.2).
- Section types, from `D_80048DD4[]` in `144D8.c` and `enum KernelID` in
  `src/main/main_private.h`:

| Type | `KernelID` | Destination | C type |
|---|---|---|---|
| 0 | `KERNEL_COMMAND` | `D_800707C4` | `BattleCommandData[32]`, size 8, 1 unknown member |
| 1 | `KERNEL_ATTACK` | `0x800708C4` | `AttackData D_800708C4[]`, size `0x1C`, all named but one padding byte |
| 2 | `KERNEL_GROWTH` | `0x80082268` | none for the section. `KernelLimitRecord D_80082290[]`, `D_80083184[0x40]` and `D_800831C4[]` sit at higher addresses; inferred to be parts of this section |
| 3 | `KERNEL_INIT` | `0x8009C738` (`Savemap.party`) | `SavePartyMember` (size `0x84`); the section length is unknown |
| 4 | `KERNEL_ITEM` | `0x800722CC` | declared as `AttackData D_800722CC[]` |
| 5 | `KERNEL_WEAPON` | `g_WeaponTable` | `WeaponRecord`, size `0x2C`, 23 members, 2 unknown |
| 6 | `KERNEL_ARMOR` | `g_ArmorTable` | `ArmorRecord`, size `0x24`, 18 members, 5 unknown |
| 7 | `KERNEL_ACCESSORY` | `g_AccessoryTable` | `AccessoryRecord`, size `0x10`, all named |
| 8 | `KERNEL_MATERIA` | `g_MateriaData` | `MateriaData[100]`, size `0x14`, all named |
| 9 | text | `g_KernelTextBuffer`, through `func_80014C80` | none |

- Text: `func_80014C80` gives each type 9 section the next index in
  `g_KernelTextBlockOffsets`. `enum KernelTextBlockID` names 18 blocks. A block is a
  table of `u16` offsets, then strings that end with `0xFF` (`SysGetKernTextPtr`,
  `SysAppendString` in `src/main/14C70.c`, C). `SysDecompKernStringWithF9` is asm.
- Unknown: the layout of the type 2 section past the three named tables;
  `KernelLimitRecord.rest[0x28]`; the string coding that `SysDecompKernStringWithF9`
  handles.
- Conflict in the tree: `include/game.h` comments `D_800722CC` as "magic/summon/skill
  table", and `D_80048DD4[4]` makes it the destination of the item section.
- Inferred: all 18 text sections carry type 9 in the file. `func_80014750` stores text
  only for type 9, and `D_80048DD4` has nine entries. The enum values 10 to 26 of
  `KernelID` would index past that table.

### 3.7 Window and font data (`INIT/WINDOW.BIN`)

- Files: 1 (13,266 bytes).
- Loader: `func_800148B4` loads kernel file 1 (`INIT_WINDOW`); the callback
  `func_80014804` (`144D8.c`, C) unpacks it.
- Packing: gzip section pack. Section type 0 is a TIM: it unpacks to `0x801C0000` and
  `SysLoadUncompressImg` sends it to VRAM. Section type 1 unpacks to `D_80063048`
  (`0x518` bytes, `src/main/common.s`).
- Types: none.
- Inferred: section 1 is a table of glyph spacing. `func_800148B4` sets the pointer
  `D_800707C0` to `D_80063048`. `src/main/26B70.c` and `src/main/1CDA4.c` read
  `D_800707C0[character + base]` and add its high 3 bits and its low 5 bits to the x
  position. `1CDA4.c` names the base `windowBinOffset`.

### 3.8 Kernel sector table (`INIT/YAMADA.BIN`)

- Files: 1 (80 bytes).
- Loader: `func_80014610` (`144D8.c`, C) reads one sector at `LBA_INIT_YAMADA` and
  copies `sizeof(Yamada) * YAMADA_FILE_NUM` bytes over `D_80048D84`.
- Types: `Yamada { s32 loc; s32 len; }` (`include/game.h`), 10 entries, named by
  `enum YamadaFile`. 80 bytes is exactly 10 entries.
- Packing: none.
- Unknown: the ten values. They are on the disc, and the source holds placeholders.

### 3.9 Battle scenes (`BATTLE/SCENE.BIN`)

- Files: 1 (270,336 bytes, which is 33 packs of `0x2000` bytes).
- Loader: `BattleInitLoadSceneData` (`src/battle/batini.c:1053`, C). It reads `0x2000`
  bytes at sector `SystemGetFileLBA(BATTTLE_SCENE) + scenePackID * 4` to `0x801C0000`.
  `BattleGetScenePackId` finds the pack in `D_80083184[0x40]`, which holds the first
  scene chunk id of each pack.
- Packing: a pack starts with `s32` entries; entry `n` is the position of scene `n`,
  counted in 4-byte words. Each scene is a bare gzip stream (2.3).
- Types (`src/battle/battle.h`): `SceneContainer` (size `0x1E80`), all 10 members named:
  `enemyModelIDs[4]`, `BattleSetup setup[4]`, `CameraPlacement camera[4][4]`,
  `FormationEntry formation[4][6]`, `SceneEnemy enemy[3]`, `AttackData attacks[0x20]`,
  `attackIDs[0x20]`, `attackNames[0x20][0x20]`, `FormationAIScripts formationAI`,
  `script[0x1000]`. `SceneEnemy` (size `0xB8`): 28 members, 1 unknown, 2 padding.
  `BattleSetup` (size `0x14`): 8 members, 2 with address names.
- A scene id is `chunk * 4 + formation`: the loader divides by 4 and uses the rest as
  the formation index.
- Unknown: the bytecode in `script` and `formationAI`. The interpreter
  `BattleOpcodeCycle` is asm.

### 3.10 Battle models (`ENEMY1` to `ENEMY6`)

- Files: 390 `lzs`. 370 are `ENEMY000.LZS` to `ENEMY369.LZS`, 60 per directory and 70
  in `ENEMY6` (10,067,174 bytes on disc, 14,579,660 unpacked). 20 are named files in
  `ENEMY6`: `BARRETT`, `BARRETT2`, `BARRETT3`, `BARRETT4`, `CHAOS`, `CID`, `CLOUD`,
  `DEATHGIG`, `EARITH`, `GALL`, `HELLMASK`, `HICLOUD`, `KETCY`, `RED13`, `SEFIROS`,
  `TIFA`, `VINSENT`, `VINSENT2`, `VINSENT3`, `YUFI`. `ENEMY6/SEFFECT.LZS` is in 3.12.
- Loader: `src/battle/battle1.c`. Enemy files come from `D_800E8050[]`, player files
  from `D_800E8068[]`, by `SysCdromStartLoadLzs` to `0x801B0000`, chained through
  `BattleLoadFirstEnemy`, `BattleLoadSecondEnemy`, `BattleLoadThirdEnemy`,
  `BattleLoadEnemyFinish`, `BattleLoadFirstPlayer`, `BattleLoadSecondPlayer`,
  `BattleLoadThirdPlayer`, `BattleLoadPlayerFinish` (all C). The copy and texture steps
  are C: `BattleLoadEnemyModel`, `BattleLoadEnemyTexture`, `BattleLoadPlayerModel`,
  `BattleLoadPlayerTexture`. Their copy helper `func_8001C3CC` is asm
  (`src/main/1C0EC.c`).
- Which file is chosen: `BattleParseEnemyModels` and `BattleSelectPlayerModelFiles` are
  asm. They fill `D_800F7DF4.modelIds[3]` and `D_800FA9C4[3].file`. A player file index
  of `0xC8` means "none".
- Types: `BattleModelFileHeader { numOffsets, skeletonOffset, settingsAddress }`
  (`battle1.c`). The file is an offset pack of form B (2.5). An enemy file: the last
  offset points at a TIM, and its value is also the byte count that is copied. A player
  file: offset `numOffsets - 16` points at the TIM and gives the copy size; the 16
  offsets after it are weapon models, picked by `WeaponRecord.weaponModel & 0xF`.
  `BattleModelSettings` and `BattleEnemyModelSettings` (`battle1.c`) describe the
  settings block: 15 members, about 6 with a meaning in the name (`animDescOffset`,
  `deathType`, `collisionRadius`, `height`, `boneIndices[16]`, `dataOffsets[8]`).
- Skeleton and animation: `BattleUnitInitBonesAndMatrixes`, `BattleModelReadAnimStream`
  and `BattleExecuteUnitAnimScript` are asm. `BattleModelAnimReadBitStream` is C.
- Packing: LZS.
- Unknown: the skeleton record, the animation stream, the part geometry; how
  `settingsAddress` becomes valid after the copy; the map from model id to file.

### 3.11 Battle stages and camera data (`STAGE1`, `STAGE2`)

- Files: 90 stages, `STAGE1/STAGE00.LZS` to `STAGE1/STAGE49.LZS` and
  `STAGE2/STAGE50.LZS` to `STAGE2/STAGE89.LZS` (14,226,875 bytes on disc, 19,079,380
  unpacked; 247 to 221,425 bytes each). 3 more: `STAGE1/CAMDAT0.LZS`, `CAMDAT1.LZS`,
  `CAMDAT2.LZS` (63,587 bytes on disc, 134,356 unpacked).
- Loader: `func_800B383C` (`battle1.c:243`, C, comment "Load stage files"). It reads
  `D_800E7D50[D_800FA6D0]` by LZS to `0x801A0000`, then
  `D_800E7D98[g_BattleData.activeEncounter.setup.stageID]` by LZS to `0x801B0000`. Then
  `func_800BB4F8` sends the TIM at the last offset to VRAM, and `func_8001C3CC` copies
  `0x8D04` bytes to `D_801590E4`.
- Types: the stage buffer is an offset pack of form B: `battle1.c:1204` reads it as
  `BattleEnemyOffsets`. No type for the geometry.
- Parser: `func_800B3FFC` is asm.
- Packing: LZS.
- Inferred: `D_800E7D98` is the stage table. The comment on `BattleSetup.stageID` says
  "load STAGE/ files", and the space up to `D_800E8068` is `0x2D0` bytes, which is 90
  entries.
- Inferred, weak: `D_800E7D50` holds the `CAMDAT` files. They are the only other files
  in `STAGE1`, and the read is in the stage load function. The table has room for 9
  entries up to `D_800E7D98`; there are 3 files.
- Unknown: the stage geometry format; the content and format of the data at
  `0x801A0000`; the values of both tables.

### 3.12 Battle effect data (`MAGIC`, `SNOVA`, `ENEMY6/SEFFECT.LZS`)

- Files: 29 `MAGIC/*.LZS` (1,286,256 bytes on disc, 2,239,476 unpacked): `KNIGHT1` to
  `KNIGHT15`, `VAHA0_1` to `VAHA0_5`, `VAHA2_1`, `VAHA2_2`, `ALEX1`, `KUJATA1`,
  `LASTBOSS`, `ODIN1`, `TIFATIFA`, `TUPON1`, `VAHAMUT1`. 16 `SNOVA/SNOVA0.LZS` to
  `SNOVA15.LZS` (disc 3; 836,191 bytes on disc, 1,464,576 unpacked).
  `ENEMY6/SEFFECT.LZS` (41,859; 99,200 unpacked).
- Data inside code files: the 289 `MAGIC/*.BIN` overlays hold their own models and
  textures. Example: `config/us.yaml` splits `MAGIC/FIRE.BIN` (67,076 bytes) into
  `0x39C` bytes of code and a data segment `fire_model`; `g_FireTexture` at
  `0x801B039C` is a TIM (`src/magic/fire.c`).
- Loader for the overlays: `BattleLoadOverlaySector` (`src/battle/battle2.c:1732`, C)
  from `Yamada D_800EEBB8[]`, raw, to `0x801B0000`.
- Loader for the `LZS` files: none found in C. No file in `src/magic` calls a disc read
  function. Inferred from the names: the unconfigured overlays `KNIGHTS.BIN`,
  `VAHAMUT0.BIN`, `VAHAMUT2.BIN` and others load them.
- `SEFFECT.LZS`: `BattleLoadSeffects` (`battle1.c`, C) reads it by LZS at
  `LBA_ENEMY6_SEFFECT` with a length of `0xA800`. The callback `BattleLoadFirstPlayer`
  passes the buffer to `BattleSetLoadTimToVram`. Inferred: it is one TIM.
- Types: `EffectModel` and `EffectModelHeader` (`src/magic/magic.h`): an offset pack of
  form B, with `EFFECT_MODEL_SKELETON` = offset 0. No type for what the offsets point at.
- Unknown: the effect model body; every `LZS` file of this kind; the 277 unconfigured
  overlays.

### 3.13 Other `BATTLE` files

- `BATTLE/TITLE.BIN` (12,886 bytes): `ScenePickerMain` in `src/brom/brom.c` (C) loads
  kernel file 4 (`BATTLE_TITLE`) to `0x801B0000`. `func_800A015C` calls `Unzip` on it
  (a bare gzip stream) and passes the result as `BromStruct { u16 magic[4]; u16 unk8; u16 unkA; u16 colors[1]; }`.
  Inferred from the parameter name `img`: an image for the debug scene picker.
- `BATTLE/CO.BIN` (5,696 bytes): `enum YamadaFile` has `BATTLE_CO`. No C code loads it.
  Format unknown.

### 3.14 World map data (`WORLD/*.TXZ`, `WORLD/WM.PRE`)

- Files: 24 `TXZ` (6,979,322 bytes on disc, 11,770,048 unpacked). 13 have plain names:
  `WM0` to `WM9`, `WMA`, `WMB`, `WMC`. 11 have an `S` suffix: `WM0S` to `WM9S`, `WMAS`.
  `WORLD/WM.PRE` (280,222 bytes, 404,520 unpacked).
- Loader: `WmLoadTxzDataAndInit(mapId)` (`src/world/world.c:218`, C) calls
  `WmLoadTxzFile(sector, size, dst, 1)`, which reads by LZS. A normal entry reads
  `D_800C73E4[mapId]` to `0x8013A7CC`. A resume reads `D_800C744C[mapId]` to
  `0x80190000`; map ids 11 and up never resume.
- Types: `WmDataHeader` (`src/world/world.h`), at 4 bytes into the unpacked file. The
  first 4 bytes are unknown. Members are byte offsets from the header start:

| Member | Target | Reader |
|---|---|---|
| `resumeData` | only used in the resume copy | copied to `0x8013A800` |
| `textures` | `WorldTextureBlock`: a count, then `WorldTexture { w, h, x, y, dataOffset }` | `WmLoadTexturesToVram` (`src/world/world2.c`, C) |
| `unk8` | `0x800` bytes copied to `D_800BD148[0x200]`, then an image block list (2.7) | `WmLoadTxzDataAndInit` |
| `unkC` | `0xE000` bytes copied to `D_800D75EC[0x3800]` | same |
| `scripts` | `0x7000` bytes copied to `WorldScriptData` (`bst[0x100]` of 4 bytes, `scr[0x3600]` of `u16`) | same; the script VM is `WmScript*` |
| `music[7]` | start of tracks 1 to 7 | `WmInitMusicData` (C) |

- Inferred from addresses: the header is `0x30` bytes and loads at `0x8013A7D0`, so the
  model count `D_8013A800` and `FieldModelEntry D_8013A804[]` follow it in the file.
- `WM.PRE`: the field engine preloads it raw (`g_WmPreSector` 2903, `g_WmPreSize`
  280,222 in `src/field/field_main.c`) when the next map id is under 65. `main` passes
  the buffer to `WORLD_Main` as the resume argument. `WmLoadTxzDataAndInit` unpacks it
  by `WmLzsDecompress` to `0x80117000` and loads it as an image block list. The file
  name is inferred from the variable names and the size match.
- Inferred from table spacing: `D_800C73E4` has room for 13 entries up to
  `D_800C744C`, the count of plain `TXZ` files. The `S` files are then the resume
  copies in `D_800C744C`: 11 files, and 11 map ids that can resume.
- Unknown: the values of both tables; the meaning of `unk8` and `unkC`; the world
  script opcodes (`WmScriptOpcode300Handle` is asm).

### 3.15 World terrain (`WORLD/*.MAP`, `WORLD/*.BOT`)

- Files: 4 `MAP` (4,003,842 bytes) and 4 `BOT` (18,653,186 bytes), kind `data`.

| File | Bytes | Blocks of `0xB800` bytes |
|---|---|---|
| `WM0.MAP` | 3,250,176 | 69 |
| `WM2.MAP` | 565,248 | 12 |
| `WM3.MAP` | 188,416 | 4 |
| `WM0.BOT` | 15,638,528 | 332 |
| `WM2.BOT` | 2,260,992 | 48 |
| `WM3.BOT` | 753,664 | 16 |
| `WM1.MAP`, `WM1.BOT` | 2 each | none |

- Loader: `WmStartLoadingMapFileBlock` is asm. Around it, in C: `WmQueueBlocksAroundPos`,
  `WmLoadClosestMapFileBlock`, `UpdateRegionLoad`, `WmMapLoadFinishedCallback`.
- Parser: `WmLoadChunkGeometry` (`world.c:1633`, C). A block buffer slot is `0xB800`
  bytes (`D_800E5714` = `0x80156000`). A block starts with 16 `u32` byte offsets, one
  per chunk, indexed by `(z & 3) * 4` plus `(x & 3)`. Each chunk is LZS
  (`WmLzsDecompress`). An unpacked chunk is `u16` triangle count, `s16` vertex count,
  `WorldTriangle[]` (12 bytes each), `SVECTOR` vertices (8 bytes each), then `SVECTOR`
  normals.
- Types (`world.h`): `WorldTriangle` (size `0xC`), complete: three vertex indexes,
  packed walkability and script id, three UV pairs, packed texture, area and flags.
- Block ids: `WmGetBlockIdByXZForPlanet` gives `x + z * 9` on a 9 by 7 grid.
- Inferred: `0xB800` is the block size on disc, because every file size above is an
  exact multiple.
- Unknown: which file a read uses (`MAP` or `BOT`) and when; why `WM0.MAP` has 69
  blocks for a 63 block grid; the tables `D_800C74C4` and `D_800C74E4`, which no C code
  reads.

### 3.16 World models (`WORLD/*.BSZ`)

- Files: 4, all `lzs`: `WM0.BSZ` (12,435), `WM1.BSZ` (13,227), `WM2.BSZ` (12,623),
  `WM3.BSZ` (103,565). 233,992 bytes unpacked.
- Loader: `StartStreamRead` (`world.c:5620`, C) reads one "pack model" file by LZS from
  `D_800C74DC` and `D_800C74E0`. `WmLoadPackModelsIntoMemory` uses it for model ids 32
  to 42. `WmLoadPcCharModelFile` reads the file for model ids 0 to 2; it is asm.
- Types: `WmPackModels` (`world.h`): 5 members, 3 unknown. The models are
  `FieldModelEntry` (3.3). Texture blocks are `WorldTextureBlock`.
- Packing: LZS.
- Inferred, weak: these four files are the world model files. The evidence is the LZS
  kind, the directory, and the count (three files for three player model ids, one
  larger file for the pack). No sector or size in C names them.

### 3.17 Other `WORLD` files

- `WM0.EV`, `WM2.EV`, `WM3.EV` (30,720 bytes each) and `WM1.EV` (16,384): no loader
  found in C. Format unknown.
- `WORLD/FIELD.TBL` (1,536 bytes): no loader found in C. `WmSetFieldToLoad`
  (`world.c:5909`) reads 12-byte records from `D_800BF5F0`, a table inside the overlay:
  x, y, triangle, field id, direction. 1,536 is 128 records of 12 bytes. Whether the
  file is the source of that table is unknown.

### 3.18 Menu portraits (`MENU/*.TIM`)

- Files: 13, each 2,848 bytes: `BARRE`, `BINS`, `CHOCO`, `CIDO`, `CLOUD`, `EARITH`,
  `KALI`, `KETC`, `PCEFI`, `PCLOUD`, `RED`, `TIFA`, `YUFI`.
- Loader: `SysMenuLoadAvatars` (`src/main/1F6B4.c:1116`, C). It reads the first
  `NUM_CHARACTERS` (9) entries of `Yamada D_80048FE8[15]` (`src/main/48F60.c`), `0x1000`
  bytes each, and passes each to `MENU_LoadTim`.
- Types: SDK TIM (2.6).
- Packing: none.
- Inferred: `D_80048FE8` lists these files. It has 13 distinct sectors, 53,951 to
  53,975 in steps of 2. Thirteen files of 2 sectors each end at 53,977, which is
  `LBA_MENU_ITEMMENU`.
- Unknown: which file is at which index (all sizes are equal); who reads entries 9 to 12.

### 3.19 Movies (`MOVIE/*.MOV`, `MOVIE/*.STR`, `MINT/MOVIE_ID.BIN`)

- Files: 67 `MOV` (796,061,696 bytes) and 30 `STR` (167,436,288 bytes). Disc 1 has 51,
  disc 2 has 52, disc 3 has 23. Examples: `MOVIE/OPENINGE.MOV` (39,206,912; disc 1),
  `MOVIE/ENDING2E.MOV` (164,052,992; disc 3), `MOVIE/JUNON.STR` (9,871,360; disc 1).
- Code: `src/main/34F3C.c`. `SysMoviePlay(void* ptr, s16 id)`, `CdOpMoviePlay` and
  `func_800354CC` are asm. C: `CdOpMovieBuffer`, `SysMovieAbortPlay`, `func_80035CF0`,
  `func_80035D64`, `func_80035DC8`, `func_80035F14`, `func_80036038`, `func_80036100`.
  `func_80036190` and `func_80036244` are asm on PS1 and have a C body under
  `NON_MATCHINGS`.
- Format: the C parts call the SDK stream functions (`StGetNext`, `StRingStatus`,
  `StHEADER` with `frameCount`, `width`, `height`) and the SDK image decoder
  (`DecDCTvlc`, `DecDCTout`). Inferred: the files are SDK movie streams. The read mode
  in `func_80035CF0` includes `CdlModeRT`; inferred: the stream carries interleaved
  audio sectors.
- Types: `MovieDecEnv` (15 members, 10 unknown) and `MovieFrameHead` (`34F3C.c`).
- `MINT/MOVIE_ID.BIN`: `SysMovieLoadMovieSettings` (C) finds it by name and reads one
  sector into `D_8009A1F4`. Only asm reads that buffer. Its layout is unknown. The
  three sizes (1,080, 1,220, 600) are not a whole multiple of the movie counts
  (51, 52, 23).
- Unknown: how a movie id becomes a sector; any difference between `MOV` and `STR`;
  how `g_MovieCamera` is filled during a field movie.

### 3.20 Credits and opening packs (`MOVIE/STAFF.BIN`, `STAFF2.BIN`, `OPENING.BIN`)

- Files: 3 (430,188; 291,036; 149,372 bytes), kind `data`, on all three discs.
- Loader: `g_endingFiles[3]` in `src/ending/ending.c`, with sectors from `enum Lba`.
  `EndingOpLoadFile` reads a file raw to `0x800D0000`; `EndingOpLoadFileLzsAsync` reads
  by LZS. Both are C.
- Packing: offset pack of form A (2.5). The ending script asks for an entry by index:
  a TIM (`EndingOpLoadTim`), an LZS-packed TIM (`EndingOpLoadTimLzs`, through
  `SysCdromSetLzsExtract`), a sprite animation (`g_endingSprites[id].anim`), or an AKAO
  block (`EndingOpPlayMusic`).
- Types: the sprite and node structs of `ending.c`; none for the pack itself.
- Unknown: the entry list of each pack. The script in the overlay data decides the
  kind of each entry.

### 3.21 Other `MOVIE` files

27 files with no loader found in C.

| Files | Size | Note |
|---|---|---|
| `CHANGE0.LZS` to `CHANGE8.LZS` | `inflated=240000` each | on all discs |
| `DISK1.LZS`, `DISK2.LZS`, `DISK3.LZS` | `inflated=96000` each | on all discs |
| `OVER.LZS` | `inflated=479232` | on all discs |
| `OVER2.SND` | 1,952 | same content as `ENEMY6/OVER2.SND` |
| `OPENMV.BIN`, `FSHIP2.BIN`, `FSHIP2N.BIN` | 189,260; 267,224; 272,004 | on all discs |
| `LAST4_2.BIN`, `LAST4_3.BIN`, `LASTMAP.BIN` | 202,140; 249,972; 223,000 | disc 3 |
| `WHITE2.BIN` | 254,416 | discs 2 and 3 |
| `NULL1MIN.DAT` | 6,000,000 | on all discs |
| `GDUMMY0.HTM` to `GDUMMY4.HTM` | 3 each | disc 2 |

The `dschange` overlay (disc change and game over) is two asm functions. Inferred from
the names only: it uses the `CHANGE`, `DISK` and `OVER` files. All formats are unknown.

### 3.22 Startup image (`STARTUP/SCEAP.LZS`)

- Files: 1 (74,275 bytes, 614,400 unpacked).
- Loader: `ENDING_SceaLoop` (`src/ending/ending.c`, C) finds it by name with
  `CdSearchFile`, reads it to `0x80180000` and unpacks it with `SystemLzsDecompress` to
  `0x80100000`.
- Format: the code uploads it row by row, 640 pixels wide, to 480 rows. 614,400 bytes
  is 640 by 480 at 2 bytes per pixel. Inferred: a raw 16-bit image.

### 3.23 Sound banks (`SOUND/`)

| File | Bytes | Loader (C) | Layout the code shows |
|---|---|---|---|
| `INSTR.ALL` | 483,232 | `AkaoInit` (`src/main/110B8.c:223`), then `AkaoLoadInstr` (`src/main/akao_init.c:156`) | `u32` SPU start address, `u32` byte count, two skipped words, then sample data sent to the SPU |
| `INSTR.DAT` | 8,192 | same | `AkaoInstrument[0x80]`, size `0x40` each (`src/main/akao_private.h`), all members named |
| `INSTR2.ALL` | 251,120 | `func_80011274` (`110B8.c:62`), then `AkaoLoadInstr2` | as `INSTR.ALL` |
| `INSTR2.DAT` | 8,192 | same | `AkaoInstrument` records for instruments `0x35` to `0x7F`; the code copies 4,800 bytes |
| `EFFECT.ALL` | 51,200 | `AkaoInit`, then `AkaoLoadEffect` | copied to `g_AkaoEffectsBuffer[0xC800]`. `AkaoSoundGetSequence`: two `u16` offsets per effect id in the first `0x1000` bytes, `0xFFFF` for none; sequences start at `0x1000` |

- Packing: none. The three table lengths in `110B8.c` equal the TSV sizes.
- Unknown: the sample data format inside `INSTR.ALL` (the SPU plays it; the code does
  not parse it).

### 3.24 Music sequences (`*.SND` and embedded blocks)

- Files: 5 `SND`: `ENEMY6/FAN2.SND` (2,420), `ENEMY6/OVER2.SND` (1,952),
  `MOVIE/OVER2.SND` (same content), `MINI/ASERI2.SND` (5,972), `MINI/SENSUI.SND` (60).
- Most music is inside other files: field `DAT` extras (3.1), world `TXZ` tracks
  (3.14), minigame files (3.25), credits packs (3.20).
- Loader for `FAN2.SND` and `OVER2.SND`: `func_800BB804` and `func_800BB864`
  (`battle1.c`, C) read them raw to `0x801D0000`; the callback `func_800BB89C` sends
  the address with `AKAO_PLAY_MUSIC`.
- Header, from `AkaoExec` (`src/main/akao.c:2528`, C): the bytes `AKAO`, `u16` music id,
  `u16` data size, `u16` reverb mode, 6 more bytes, then the data. The data starts with
  a `u32` channel mask (24 bits used), then one `u16` offset per set bit
  (`AkaoMusicChannelsInit`), then the sequences.
- Sequence opcodes: `g_AkaoOpcodeHandler[96]` in `akao.c`, all C.
- Inferred: an `SND` file is one AKAO block. The two `ENEMY6` files reach `AkaoExec`
  unchanged.
- Unknown: who loads `MINI/ASERI2.SND` and `MINI/SENSUI.SND`; the 6 skipped header bytes.

### 3.25 Minigame data (`MINI/`)

31 data files (4,096,413 bytes).

| Game | Files | Loader | Types | Notes |
|---|---|---|---|---|
| Jet | `TEXADR.BIN` (40), `TEX.BIN` (19,944), `XBINADR.BIN` (68), `XBIN2.BIN` (686,424; LZS, 1,112,172 unpacked) | `JetLoadAssets` (`src/mini/jet/jet.c`, C), from `g_JetAssetFiles[4]` with `enum JetLba` | `g_JetTexAdr[10]` (TIM pointers), `JetXbinAdr` (size `0x44`, 17 pointers, all named), `JetModelInfo`, `JetTriangle`, `JetObjectSpawn` (`jet_private.h`, `jet_model.h`) | `JetQuad` is 10 unknown words. |
| Highway | `H_TEX.BIN` (446,464), `H_KAWAI.BIN` (94,996), `H_XBIN.BIN` (509,044) | `HighwayLoadAssets` (`src/mini/highway/highway_race.c`, C), from `g_HighwayAssetFiles[3]` with `enum HighwayLba` | `HighwayKawaiHeader { count, FieldModelEntry* models }`, `HighwayModelInfo`; TIM addresses in `g_HighwayTimAddr[52]` | Parts of `H_XBIN.BIN` are found through fixed addresses in `highway.c` (`0x80120000`, `0x8012200C`, `0x80123104`). Raw, no packing. |
| Chocobo race | `CHOCOBO.DAT` (1,163,264), inferred | `ChocoboLoadTrackData`, `ChocoboLoadTextures` (`src/mini/chocobo/ch_init.c`, C): 14 LZS reads at literal sectors `0x293` to `0x4CA` | `ChocoboTrack`, `ChocoboTrackSegment` (`chocobo_private.h`) | See below. |
| Fort Condor | `CONDOR0.LZS` to `CONDOR4.LZS`, by name | `CondorLoadFile`, `CondorLoadFileLzs` (`src/mini/condor/condor.c`, C), from `D_800BE7D8[]` | none for files | Two calls in C: index 4 raw, index 0 by LZS. |
| Snowboard 1 and 2 | `BGM.LZS`, `TIM.LZS`, `TMD.LZS`, `BGM2.LZS`, `TIM2.LZS`, `TMD2.LZS`, by name | `func_800A1514` (`snobo.c`); `func_800A1F58`, `func_800A1FA0`, `func_800A2050` (`snobo2.c`), C | none | The second read of `snobo2` holds 18 TIM images. |
| Submarine | unknown | `func_800A12EC` (2 raw reads), `func_800A162C` (2 LZS reads) (`src/mini/submar/submar.c`, C), from `SubmarFile D_800AD330[4]` | `SubmarFile` | |
| Not tied to a game | `ASERI2.SND`, `CDREND.BIN` (40), `DATA.BIN` (5,252), `INITDAT0.BIN` to `INITDAT5.BIN` (10,240 each), `SEN003E.TIZ`, `SEN013E.TIZ` (LZS), `SENSUI.SND` | none found | none | 12 files. |

- Jet and highway: the seven table lengths equal the TSV sizes.
- Chocobo, inferred: the 14 literal start sectors run from 659 to 1,226.
  `MINI/CHOCOBO.DAT` is exactly 568 sectors. A file of 568 sectors that starts at 659
  ends at 1,226. So the reads address LZS streams inside that one file, and the file
  has no directory of its own in the code. The sector list in `ch_init.c` is the
  directory. The read lengths there are upper limits: their ranges overlap, and the
  read at sector 1,180 has a length of 96 sectors.
- Condor and snowboard: the file names are tied by name pattern only. The tables
  (`D_800BE7D8`, `D_800BFD74`, `D_800B8260` to `D_800B8274`, `D_800AD330`) are in
  assembly data.
- A large part of these overlays is asm. `INCLUDE_ASM` lines at `146c3f3`: `snobo` 298,
  `snobo2` 142, `condor` 90, `submar` 52, `chocobo` 23, `highway` 3, `jet` 0. More
  loads can exist in those functions.

### 3.26 Disc identity files

- `MINT/DISKINFO.CNF`: `ReadDiskNo` (`src/main/cd.c`, C) finds it by name, reads one
  sector and returns the byte at offset 7 minus `'0'`. The source comment gives the
  start as `DISK0001`. The rest of the file is unknown.
- `SYSTEM.CNF`: 68 bytes, one content per disc. The code only seeks to its sector
  (`LBA_SYSTEM_CNF` in `cd.c`). Inferred: it names the executable of the disc, because
  the executable name is the other thing that differs per disc.

---

## 4. How files are found

### 4.1 The model

The game reads by sector. `Yamada { s32 loc; s32 len; }` (`include/game.h`) is a sector
and a byte length. The read calls are `SystemLoadFileBySector`, `SysCdromLoadFile`
(raw) and `SysCdromStartLoadLzs`, `SysCdromLoadLzs` (LZS), all in `src/main/cd.c`.

Three files are opened by name, through the SDK call `CdSearchFile`:

| Name | Where |
|---|---|
| `\MINT\DISKINFO.CNF;1` | `ReadDiskNo`, `src/main/cd.c` |
| `\MINT\MOVIE_ID.BIN;1` | `SysMovieLoadMovieSettings`, `src/main/34F3C.c` |
| `\STARTUP\SCEAP.LZS;1` | `ENDING_SceaLoop`, `src/ending/ending.c` |

`docs/SUBSYSTEM_MAP.md` lists the first two only.

### 4.2 Sector tables with a file name

| Table | Place | Entries | Name source |
|---|---|---|---|
| `enum Lba` | `include/game.h` | 37 | a comment on each of the 37 entries |
| `enum JetLba` | `src/mini/jet/jet.c` | 4 | a comment on each |
| `enum HighwayLba` | `src/mini/highway/highway.c` | 3 | a comment on each |
| `g_FieldFileInfo[787 * 6]` | `src/field/field_fileInfo.c` | 787 rows, 2,361 sector and size pairs | a comment on each row gives the map id and `FIELD/<name>`; the columns are `DAT`, `MIM`, `BSX` |
| `enum YamadaFile` and `D_80048D84` | `include/game.h`, `src/main/144D8.c` | 10 | the enum names (`INIT_WINDOW`, `BATTLE_BATINI`, and so on). The sectors come from `INIT/YAMADA.BIN` at boot. |
| `yama_*` statics | `src/main/110B8.c` | 16 | they use `enum Lba` |
| `D_80048F60[17]` | `src/main/48F60.c` | 17 (13 distinct files) | uses `enum Lba` |
| `g_endingFiles[3]` | `src/ending/ending.c` | 3 | uses `enum Lba`, plus comments |
| `g_JetAssetFiles[4]`, `g_HighwayAssetFiles[3]` | `jet.c`, `highway.c` | 7 | use the two local enums |

`docs/SUBSYSTEM_MAP.md` lists the jet table without names. The tree has them.

### 4.3 Can the tables be checked against the TSV

The TSV has no sector column. The first version of this section checked sizes and
sector steps only. `disks/manifests/sectors.tsv` now gives the start sector of every
file on each disc, read from the ISO 9660 directories of the three images, so a
sector constant resolves by lookup. Checks against it, run on 2026-10-13:

| Check | Result |
|---|---|
| Every (disc, path, size) of the sector list against the TSV | 10,131 of 10,131 |
| `Lba` values against the sector of the file each comment names | 37 of 37, the same on all three discs |
| `JetLba` and `HighwayLba` values | 4 of 4 and 3 of 3, the same on all three discs |
| `g_FieldFileInfo` sector and size pairs | 2,361 of 2,361, the same on all three discs |
| Files that sit at another sector on another disc | 11 of 3,343, all in `MOVIE` |
| File bytes read at the listed sector, SHA-1 against the TSV (200 small files per disc) | 600 of 600 |

So a file that the code reaches through a constant sits at the same sector on every
disc, with the movies as the one exception; the kernel reads movie sectors from
`MINT/MOVIE_ID.BIN`, which differs per disc.

The earlier checks, by size and sector step:

| Check | Result |
|---|---|
| Every path in the three enums exists in the TSV | 44 of 44 |
| `yama_*` length equals the TSV size | 16 of 16 |
| `D_80048F60` length equals the TSV size rounded up to 2,048 | 13 of 13 |
| `g_endingFiles`, `g_JetAssetFiles`, `g_HighwayAssetFiles` length equals the TSV size | 10 of 10 |
| `g_FieldFileInfo` size equals the TSV size of `FIELD/<name>.DAT`, `.MIM`, `.BSX` | 2,361 of 2,361 |
| `g_FieldFileInfo` names against the TSV | 787 names on both sides, no extra on either |
| `g_FieldFileInfo` sectors: each file starts where the one before ends | 2,360 of 2,360 steps, from sector 55,045 to 126,841 |
| Adjacent pairs of the 44 named sectors where the next sector equals sector plus sectors of the file | 25 of 43 |

Tables with no name that these checks resolve. The first four rows were inferred
from sizes; the sector list confirms each one by lookup (`FIELD/CLOUD.BCX` is at
sector 126,841 and the nine `BCX` files run to 126,879; `FIELD/FIELD.TDB` is at
126,879; `WORLD/WM.PRE` is at 2,903; `MINI/CHOCOBO.DAT` is at 659):

| Table | Resolved to | Evidence |
|---|---|---|
| `global_model_files[9]` (`field_camera.c`) | the 9 `FIELD/*.BCX` files (order in 3.4) | Each length equals one `BCX` size. The first sector is 126,841, the end of the last field map. The chain has no gap. The length 7,366 also equals `FIELD/NIVGATE.DAT`; the chain settles it. |
| `face_texture_file` (`field_camera.c`) | `FIELD/FIELD.TDB` | Length 13,631 is unique in the TSV. Sector 126,879 follows the last `BCX`. Its end, 126,886, is `LBA_FIELD_DSCHANGE`. |
| `g_WmPreSector`, `g_WmPreSize` (`field_main.c`) | `WORLD/WM.PRE` | Length 280,222 is unique. Sector 2,903 is the end of `WORLD/WORLD.BIN`. |
| `D_80048FE8[15]` (`48F60.c`) | the 13 `MENU/*.TIM` files, as a group | 3.18 |
| the 14 literal sectors in `ch_init.c` | streams inside `MINI/CHOCOBO.DAT` | 3.25 |

The sector constants are compiled into files that have one hash for all three discs
(the executable and every overlay in the TSV). The sector list confirms what that
implies: outside `MOVIE`, every shared file has one sector on all discs.

### 4.4 Loads that cannot be tied to a file name from the tree

| Table or value | Place | Used for | Why not resolved |
|---|---|---|---|
| `D_800E7D50[]` | battle | read to `0x801A0000` before the stage | values in the assembly data segment `[0x47A38, data]` of `battle` |
| `D_800E7D98[]` | battle | stage by `stageID` | same |
| `D_800E8050[]`, `D_800E8068[]` | battle | enemy and player model files | same. `D_800E8050` is `0x18` bytes below `D_800E8068`; whether they are two tables or one table with two bases is unknown |
| `D_800EEBB8[]` | battle | effect overlays | same. Up to the next symbol (`D_800EF5B0`) there is room for 319 entries; `MAGIC` holds 318 files |
| `D_800C73E4[]`, `D_800C744C[]` | world | map data files | values in the segment `[0x265EC, data, world]` |
| `D_800C74C4[][2]`, `D_800C74DC`, `D_800C74E0`, `D_800C74E4[][2]` | world | model files and (inferred) terrain files | same. No C code reads `D_800C74C4` or `D_800C74E4` |
| `D_800BE7D8[]` | condor | all condor files | assembly data |
| `D_800AD330[4]` | submarine | 4 files | assembly data |
| `D_800BFD74`, `D_800BFD78` | snowboard 1 | 1 file in C | assembly data |
| `D_800B8260` to `D_800B8274` | snowboard 2 | 3 files in C | assembly data |
| the ten `YamadaFile` sectors | kernel | `WINDOW.BIN`, `KERNEL.BIN`, `BROM.X`, `TITLE.BIN`, `BATTLE.X`, `BATINI.X`, `SCENE.BIN`, `BATRES.X`, `CO.BIN` | the values are in `INIT/YAMADA.BIN`; the names are known |
| movie sectors | `main` | every `MOV` and `STR` | the values are in `MINT/MOVIE_ID.BIN`, layout unknown |
| scene pack sector | `batini` | `SCENE.BIN` packs | computed: base plus 4 sectors per pack |

Resolved on 2026-10-13: `docs/ASSETS_SECTOR_TABLES.md` reads each table from the
data segments and looks every value up in `disks/manifests/sectors.tsv`. All 13 rows
tie to files, and four more tables turned up (`D_800E8C90`, `D_800EEA48`,
`D_800C74A4`, `D_800A1580`). In short:

- `D_800E7D50` is the three `STAGE1/CAMDAT*.LZS` files; `D_800E7D98` is the 90 stage
  files, and `D_800E8050` is entry 87 of it. `D_800E8068` starts right after: 17
  named `ENEMY6` files, then `ENEMY000` to `ENEMY369`.
- `D_800EEBB8` lists all 318 files of `MAGIC/` in sector order, then
  `SNOVA/LASBOSS3.BIN`. `D_800E8C90` is the 29 `MAGIC/*.LZS` files and the 16
  `SNOVA` files; a loader for them exists in battle (`func_800B8B48`, assembly).
- World: `D_800C73E4` and `D_800C744C` are the `TXZ` files, `D_800C74C4` and
  `D_800C74DC` the four `BSZ` files, `D_800C74E4` the `MAP` and `EV` files and
  `FIELD.TBL`, `D_800C74A4` the `BOT` files.
- Every `MINI` file has a table entry now. The submarine table has 10 entries.
- `INIT/YAMADA.BIN` and the record layout of `MINT/MOVIE_ID.BIN` are read.

Still open there: which model id selects which entry of `D_800E8068`, and the index
sources that only assembly computes.

---

## 5. Table for the port

- "Loader in C": yes = every function found on the load path is C. partly = part of the
  load or parse is asm, or a table that picks the file is filled by asm. no = no C
  code reads the file.
- "Types exist": yes = C types cover the layout the code reads. partly = some parts
  have types. no = none.
- **"Work for a Rust reader" is a guess.** It covers reading the file into typed data.
  It does not cover the engine that uses the data (script VM, sequencer, renderer).

| Kind | Files | Loader in C | Types exist | Work for a Rust reader (guess) |
|---|---|---|---|---|
| Field scene, `DAT` (3.1) | 787 | yes | partly | large: seven sections, absolute pointers, bytecode defined by 256 handlers |
| Field background, `MIM` (3.2) | 787 | yes | no | small: three blocks with one header shape |
| Field map models, `BSX` (3.3) | 787 | yes | yes | large: nested offsets, pointer fixups, patch list, eight primitive kinds |
| Field shared models, `BCX` (3.4) | 9 | yes | yes | small: reuses the `BSX` records |
| Field face textures, `FIELD.TDB` (3.5) | 1 | yes | yes | small: one header and two arrays |
| Kernel data, `KERNEL.BIN` (3.6) | 1 | partly | partly | medium: nine binary tables and text; one section has no type |
| Window and font, `WINDOW.BIN` (3.7) | 1 | yes | no | small: one TIM and one byte table |
| Kernel sector table, `YAMADA.BIN` (3.8) | 1 | yes | yes | small: ten pairs |
| Battle scenes, `SCENE.BIN` (3.9) | 1 | yes | yes | medium: fixed packs, gzip, one large typed struct |
| Battle models (3.10) | 390 | partly | partly | large: skeleton and animation readers are asm |
| Battle stages (3.11) | 90 | partly | no | large: the parser is asm |
| Battle camera data, `CAMDAT` (3.11) | 3 | partly | no | large: nothing known past the read |
| Effect data, `MAGIC` and `SNOVA` `LZS` (3.12) | 45 | no | partly | large: the loaders are in 277 unconfigured overlays |
| `ENEMY6/SEFFECT.LZS` (3.12) | 1 | yes | yes (TIM) | small: one TIM |
| `BATTLE/TITLE.BIN`, `CO.BIN` (3.13) | 2 | partly | partly | small for `TITLE.BIN`; no basis for `CO.BIN` |
| World map data, `TXZ` (3.14) | 24 | yes | partly | medium: one header, six sections, two untyped |
| World preload, `WM.PRE` (3.14) | 1 | yes | no | small: an image block list |
| World terrain, `MAP` and `BOT` (3.15) | 8 | partly | yes | medium: the chunk is typed; the file choice is asm |
| World models, `BSZ` (3.16) | 4 | partly | partly | medium: field model records in an untyped pack |
| `WORLD/*.EV`, `FIELD.TBL` (3.17) | 5 | no | no | small if `FIELD.TBL` is 12-byte records; no basis for `EV` |
| Menu portraits, `TIM` (3.18) | 13 | yes | yes (TIM) | small: standard TIM |
| Movies, `MOV` and `STR` (3.19) | 97 | partly | partly | medium: an SDK stream format; the id table is unknown |
| Credits packs (3.20) | 3 | yes | partly | medium: the entry kinds come from a script |
| Other `MOVIE` files (3.21) | 27 | no | no | no basis: no reader found |
| Startup image (3.22) | 1 | yes | no | small: LZS, then raw pixels |
| Sound banks (3.23) | 5 | yes | yes | small: two headers and one record array |
| Music, `SND` and embedded (3.24) | 5 | yes | partly | small: a 16 byte header and an offset list |
| Minigame: jet (3.25) | 4 | yes | yes | medium: 17 pointer streams |
| Minigame: highway (3.25) | 3 | yes | partly | medium: fixed addresses stand in for a header |
| Minigame: chocobo (3.25) | 1 | yes | partly | medium: 14 streams, the directory is in code |
| Minigame: condor, snowboard, submarine (3.25) | 11 by name | partly | no | large: no file types, and the parsers found are asm |
| `MINI` files not tied to a game (3.25) | 12 | no | no | no basis: no reader found |
| Disc identity (3.26) | 2 | yes | no | small: one byte is used |

---

## 6. Open points

### 6.1 Looked for and not found

| Looked for | Result |
|---|---|
| A sector column in the TSV | Absent. |
| C code that loads `BATTLE/CO.BIN` | None. `BATTLE_CO` appears in the enum and a table comment only. |
| C code that loads a `MAGIC/*.LZS` or `SNOVA/*.LZS` file | None. No file in `src/magic` calls a read function. |
| C code that loads `WORLD/*.EV` or `WORLD/FIELD.TBL` | None. |
| C code that loads `MOVIE/CHANGE*.LZS`, `DISK*.LZS`, `OVER.LZS`, `OPENMV.BIN`, `FSHIP2*.BIN`, `LAST*.BIN`, `WHITE2.BIN`, `NULL1MIN.DAT` | None. |
| C code that reads `D_8009A1F4` (the `MOVIE_ID.BIN` buffer) | None past the load. |
| C code that reads `D_800C74C4` or `D_800C74E4` | None. Only the declarations in `src/world/world.h`. |
| A C reader of `D_80048FE8` entries 9 to 14 | None. `SysMenuLoadAvatars` reads entries 0 to 8. |
| A struct for the `MIM` blocks | None. |
| A struct for battle stage geometry or the battle skeleton | None. |
| The values of the battle, world, condor, snowboard and submarine sector tables | In assembly data, not read. |
| Loads in `dschange`, and in the asm parts of `snobo`, `snobo2`, `condor`, `submar` | Not visible in C. |

### 6.2 Differences from `docs/SUBSYSTEM_MAP.md`

1. Three files are opened by name. The map lists two; `\STARTUP\SCEAP.LZS;1` is the third.
2. `g_JetAssetFiles` has file names (`enum JetLba`). The map says it has none.
   `g_HighwayAssetFiles` has them too (`enum HighwayLba`).
3. `D_80048FE8[15]` has a known use: `SysMenuLoadAvatars` reads it as portrait TIM
   files. The map says "purpose unknown".
4. `global_model_files` and `face_texture_file` resolve to the `BCX` files and
   `FIELD.TDB` by size (4.3). The map lists them as sectors with no name.

### 6.3 What a later reader should check first

1. Done on 2026-10-13: the sectors are in `disks/manifests/sectors.tsv`, the
   inferred rows of 4.3 are confirmed, and the tables of 4.4 are resolved in
   `docs/ASSETS_SECTOR_TABLES.md`. Items 2, 4, 9 and 10 of this list are answered
   there; item 3 is answered for the table side.
2. Read `INIT/YAMADA.BIN` (80 bytes) and `MINT/MOVIE_ID.BIN` (three versions). They are
   the two on-disc tables that the kernel needs.
3. Battle model tables: `D_800E8050` against `D_800E8068`. Decide if they are one table.
   Then map enemy model ids and player file indexes to the 390 files.
4. `D_800E7D50`: confirm that it holds `CAMDAT0` to `CAMDAT2`, and find the code that
   reads `0x801A0000`.
5. `KERNEL.BIN`: confirm the type value of the 18 text sections, and find the length
   of the `KERNEL_INIT` and `KERNEL_GROWTH` sections. Settle the comment on
   `D_800722CC`.
6. `BattleModelFileHeader.settingsAddress`: find what makes it valid after the model
   is copied to its slot.
7. `FIELD/TUNNEL_6.MIM` on disc 1: test if the game can unpack it.
8. World terrain: read `WmStartLoadingMapFileBlock` once it is C, for the `MAP` and
   `BOT` choice and the 69 against 63 block count.
9. `WORLD/*.BSZ`: confirm that `D_800C74DC` points at `WM3.BSZ` and that `D_800C74C4`
   lists `WM0.BSZ` to `WM2.BSZ`.
10. `MINI/CHOCOBO.DAT` starts at sector 659: confirmed by the sector list.
11. The 12 `MINI` files and the 27 `MOVIE` files with no reader: the readers are in asm
    (`submar`, `snobo`, `condor`, `dschange`) or do not exist.
12. Unpacked sizes: the LZS header has no unpacked length. A Rust reader must grow its
    buffer or take the size from the TSV.
