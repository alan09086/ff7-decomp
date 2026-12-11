# Sector tables resolved against sectors.tsv

Written 2026-10-13 by a read-only pass over the tree at `f50b3f3`. It is the follow-up that `docs/ASSETS.md` section 4.4 asks for.
Inputs: `docs/ASSETS.md` sections 3, 4 and 6.3, `disks/manifests/sectors.tsv`, `disks/manifests/inventory.tsv`, the split data files under `asm/us/`, the C under `src/`, `disks/us/INIT/YAMADA.BIN` and `disks/us/MINT/MOVIE_ID.BIN`.
The scripts, TSVs and extracts of this pass are not in this repository. Every count below comes from a run of `analyze.py`, `movie_yamada.py`, `scan_all.py` and `build_report.py`.

## How to read this file

- A sector is 2,048 bytes. `sector` is the first sector of a file in `sectors.tsv`. `len` is the byte length in the table.
- A value resolves when it equals the first sector of a file. When the table has a length, the length must equal the file size, or the size rounded up to 2,048. The report names which.
- The entry layout is `Yamada { s32 loc; s32 len; }` (`include/game.h:138` to `141`) wherever the C declares it. Where only assembly reads a table, the report cites the assembly lines and says so.
- "Discs" says whether the same file starts at that sector on discs 1, 2 and 3. `all` means yes on all three.
- Tables are listed in the order of section 4.4 of `docs/ASSETS.md`. Tables that section 4.4 does not list are marked NEW.
- A scan of every `asm/us/**/data/*.s` file (`scan_all.py`) for aligned word pairs that match a file start and a length found 11 runs. Nine are covered below. The other two are the `main` tables `yama_*` (`110B8.data.s`) and `D_80048F60` with `D_80048FE8` (`48F60.data.s`), which section 4.2 of the doc already resolves by file name.

## Summary

| Table | Entries | Resolve | Length rule | Discs | Values | Open point |
|---|---|---|---|---|---|---|
| `D_800E7D50` battle camera files | 9 | 9 of 9 | rounded up | all | full | source of the index `D_800FA6D0` |
| `D_800E7D98` battle stages (includes the `D_800E8050` label) | 90 | 90 of 90 | rounded up | all | full | none |
| `D_800E8068` battle player and enemy model files | 389 | 389 of 389 | rounded up | all | full | which model id selects which entry; entries 387, 388 repeat 368, 369 |
| `D_800E8C90` battle effect LZS files (NEW) | 45 | 45 of 45 | rounded up | 29 all, 16 disc 3 only | full | which scripts emit the index |
| `D_800EEBB8` battle effect overlays | 319 | 319 of 319 | rounded up | 318 all, 1 disc 3 only | full | readers of the 29 LZS entries and of entry 318 |
| `D_800EEA48` battle transform models (NEW) | 7 | 7 of 7 | rounded up | all | full | one of the two index sources |
| `D_800C73E4` world map data | 13 | 13 of 13 | exact | all | full | none |
| `D_800C744C` world map data, resume | 11 | 11 of 11 | exact | all | full | none |
| `D_800C74A4` world BOT terrain (NEW) | 4 | 4 of 4 | exact | all | full | none |
| `D_800C74C4` world models 0 to 2 | 3 | 3 of 3 | exact | all | full | none |
| `D_800C74DC`, `D_800C74E0` world model 3 | 1 | 1 of 1 | exact | all | full | none |
| `D_800C74E4` world MAP, EV, FIELD.TBL | 9 | 9 of 9 | exact | all | full | readers of entries 4 to 8 (EV, FIELD.TBL) |
| `D_800BE7D8` Fort Condor | 7 | 7 of 7 | exact | all | full | readers of entries 3 and 6 |
| `D_800AD330` submarine | 10 | 10 of 10 | exact | all | full | source of the `INITDAT` index |
| `D_800BFD74` to `D_800BFD88` snowboard 1 | 3 | 3 of 3 | exact | all | full | none |
| `D_800B8260` to `D_800B8274` snowboard 2 | 3 | 3 of 3 | exact | all | full | none |
| `D_800A1580` disc change screens (NEW) | 12 | 12 of 12 | exact | all | full | none |
| `INIT/YAMADA.BIN` | 10 | 10 of 10 | exact 9, entry 0 is 0 | all | full | none |
| `MINT/MOVIE_ID.BIN` (3 versions) | 54 / 61 / 30 | 145 of 145 | size, or sectors x 2336 for MOV | differs per disc by design | full | fields 0x08 and 0x0A; source of the movie id |
| scene pack sector (`batini`) | 33 packs | 33 of 33 by arithmetic | pack is 4 sectors | all | full | none |

Section 4.4 has 13 rows. By the rule above (every value is a file start and the length agrees) all 13 are resolved fully. None is resolved partly or not at all. Two rows keep an open index meaning: the model table (`D_800E8050`, `D_800E8068`) and the movie table (`MOVIE_ID.BIN`). Four tables are NEW: `D_800E8C90`, `D_800EEA48`, `D_800C74A4`, `D_800A1580`.

Byte check (`verify_bytes.py`). For each table entry and each `YAMADA.BIN` entry that names a file, the bytes at the table sector were read from the disc image (read only), cut to the file size from `sectors.tsv`, and hashed. The SHA-1 equals the `inventory.tsv` hash of the named file in 945 of 945 cases. In the `MOVIE_ID.BIN` tables, 66 of 66 `.BIN`, `.HTM` and `.STR` records match the same way. The `.MOV` records were not byte-checked.

## 1. `D_800E7D50` battle camera files

- Symbol: `D_800E7D50`. Values: `asm/us/battle/data/47A38.data.s:415` (values on lines 416 to 433).
- Layout: 9 pairs of `Yamada { loc, len }`. Evidence: C. `src/battle/battle1.c:241` declares `Yamada D_800E7D50[]`. `battle1.c:248` reads `D_800E7D50[D_800FA6D0]` with `SysCdromLoadLzs` to `0x801A0000`.
- Entry count: 9. The next symbol, `D_800E7D98`, starts 0x48 bytes later.
- Entries: 9. Start sector is the first sector of a file: 9 of 9 (disc 1: 9). Length equals the file size: 0; equals the size rounded up to 2,048: 9; other: 0. Same file at that sector on discs 1, 2 and 3: 9 of 9.

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 0 | 17912 | 24576 (0x6000) | STAGE1/CAMDAT0.LZS | 23847 | size rounded up | all |
| 1 | 17912 | 24576 (0x6000) | STAGE1/CAMDAT0.LZS | 23847 | size rounded up | all |
| 2 | 17924 | 20480 (0x5000) | STAGE1/CAMDAT1.LZS | 19801 | size rounded up | all |
| 3 | 17934 | 20480 (0x5000) | STAGE1/CAMDAT2.LZS | 19939 | size rounded up | all |
| 4 | 17934 | 20480 (0x5000) | STAGE1/CAMDAT2.LZS | 19939 | size rounded up | all |
| 5 | 17934 | 20480 (0x5000) | STAGE1/CAMDAT2.LZS | 19939 | size rounded up | all |
| 6 | 17934 | 20480 (0x5000) | STAGE1/CAMDAT2.LZS | 19939 | size rounded up | all |
| 7 | 17934 | 20480 (0x5000) | STAGE1/CAMDAT2.LZS | 19939 | size rounded up | all |
| 8 | 17912 | 24576 (0x6000) | STAGE1/CAMDAT0.LZS | 23847 | size rounded up | all |

Files hit: `STAGE1/CAMDAT0.LZS` at indexes 0, 1, 8. `STAGE1/CAMDAT1.LZS` at index 2. `STAGE1/CAMDAT2.LZS` at indexes 3 to 7.

## 2. `D_800E7D98` battle stages (and the `D_800E8050` label)

- Symbol: `D_800E7D98`. Values: `asm/us/battle/data/47A38.data.s:436` (values on lines 437 to 619). The file has a second label, `D_800E8050`, at `asm/us/battle/data/47A38.data.s:613`. It sits at entry 87 of this run.
- Layout: pairs of `Yamada { loc, len }`. Evidence: C. `battle1.c:249` and `250` read `D_800E7D98[g_BattleData.activeEncounter.setup.stageID]` by `SysCdromLoadLzs` to `0x801B0000`.
- Entry count: 90. The run is 0x2D0 bytes, from `0x800E7D98` to `D_800E8068`.
- Entries: 90. Start sector is the first sector of a file: 90 of 90 (disc 1: 90). Length equals the file size: 0; equals the size rounded up to 2,048: 90; other: 0. Same file at that sector on discs 1, 2 and 3: 90 of 90.
- Rule for all 90 entries: entry i is `STAGE1/STAGE<ii>.LZS` for i below 50 and `STAGE2/STAGE<ii>.LZS` for 50 and up, with a two digit number. Checked: 90 of 90.

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 0 | 17944 | 2048 (0x800) | STAGE1/STAGE00.LZS | 247 | size rounded up | all |
| 1 | 17945 | 180224 (0x2c000) | STAGE1/STAGE01.LZS | 178908 | size rounded up | all |
| 2 | 18033 | 200704 (0x31000) | STAGE1/STAGE02.LZS | 199465 | size rounded up | all |
| 3 | 18131 | 196608 (0x30000) | STAGE1/STAGE03.LZS | 196365 | size rounded up | all |
| 4 | 18227 | 174080 (0x2a800) | STAGE1/STAGE04.LZS | 173487 | size rounded up | all |
| 5 | 18312 | 190464 (0x2e800) | STAGE1/STAGE05.LZS | 189821 | size rounded up | all |
| 6 | 18405 | 112640 (0x1b800) | STAGE1/STAGE06.LZS | 111446 | size rounded up | all |
| 7 | 18460 | 194560 (0x2f800) | STAGE1/STAGE07.LZS | 193073 | size rounded up | all |
| 8 | 18555 | 174080 (0x2a800) | STAGE1/STAGE08.LZS | 172995 | size rounded up | all |
| 9 | 18640 | 167936 (0x29000) | STAGE1/STAGE09.LZS | 167248 | size rounded up | all |

Last 5:

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 85 | 24504 | 151552 (0x25000) | STAGE2/STAGE85.LZS | 149936 | size rounded up | all |
| 86 | 24578 | 147456 (0x24000) | STAGE2/STAGE86.LZS | 145761 | size rounded up | all |
| 87 | 24650 | 208896 (0x33000) | STAGE2/STAGE87.LZS | 208101 | size rounded up | all |
| 88 | 24752 | 188416 (0x2e000) | STAGE2/STAGE88.LZS | 186919 | size rounded up | all |
| 89 | 24844 | 192512 (0x2f000) | STAGE2/STAGE89.LZS | 192389 | size rounded up | all |

Full list: `D_800E7D98.tsv` of the pass (not in this repository).

## 3. `D_800E8068` battle player and enemy model files (and the `D_800E8050` base)

- Symbol: `D_800E8068`. Values: `asm/us/battle/data/47A38.data.s:622` (values on lines 623 to 1400).
- Layout: pairs of `Yamada { loc, len }`. Evidence: C. `battle1.c:260`, `285`, `303` read `D_800E8050[modelIds[n]]` for enemies. `battle1.c:322`, `343`, `370`, `371` read `D_800E8068[D_800FA9C4[n].file]` for players. All by `SysCdromStartLoadLzs` to `0x801B0000`.
- `D_800E8050` is 0x18 bytes below `D_800E8068`. So `D_800E8050[i]` is `D_800E8068[i - 3]`, and `D_800E8050[0]` to `[2]` are the last three stage entries of section 2 (STAGE87 to STAGE89).
- Entry count: 389. The run is 0xC28 bytes, from `D_800E8068` to `D_800E8C90` (section 4).
- Entries: 389. Start sector is the first sector of a file: 389 of 389 (disc 1: 389). Length equals the file size: 0; equals the size rounded up to 2,048: 389; other: 0. Same file at that sector on discs 1, 2 and 3: 389 of 389.
- Rule: entries 0 to 16 are 17 named `ENEMY6` files (list below). Entries 17 to 386 are `ENEMY000.LZS` to `ENEMY369.LZS` in order: entry 17+n is `ENEMY<nnn>.LZS` for n = 0 to 369, in `ENEMY1` for n below 60, then 60 per directory to `ENEMY5`, and `ENEMY6` for n = 300 to 369. Checked: 370 of 370. Entries 387 and 388 repeat `ENEMY368.LZS` and `ENEMY369.LZS`.

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 0 | 30067 | 67584 (0x10800) | ENEMY6/CLOUD.LZS | 66694 | size rounded up | all |
| 1 | 30100 | 71680 (0x11800) | ENEMY6/BARRETT.LZS | 70484 | size rounded up | all |
| 2 | 30135 | 71680 (0x11800) | ENEMY6/TIFA.LZS | 70611 | size rounded up | all |
| 3 | 30170 | 67584 (0x10800) | ENEMY6/EARITH.LZS | 65930 | size rounded up | all |
| 4 | 30203 | 55296 (0xd800) | ENEMY6/RED13.LZS | 53708 | size rounded up | all |
| 5 | 30230 | 73728 (0x12000) | ENEMY6/YUFI.LZS | 72586 | size rounded up | all |
| 6 | 30266 | 59392 (0xe800) | ENEMY6/KETCY.LZS | 58829 | size rounded up | all |
| 7 | 30295 | 69632 (0x11000) | ENEMY6/VINSENT.LZS | 68735 | size rounded up | all |
| 8 | 30329 | 69632 (0x11000) | ENEMY6/CID.LZS | 68714 | size rounded up | all |
| 9 | 30067 | 67584 (0x10800) | ENEMY6/CLOUD.LZS | 66694 | size rounded up | all |
| 10 | 30363 | 45056 (0xb000) | ENEMY6/SEFIROS.LZS | 43264 | size rounded up | all |
| 11 | 30385 | 69632 (0x11000) | ENEMY6/BARRETT2.LZS | 68966 | size rounded up | all |
| 12 | 30419 | 69632 (0x11000) | ENEMY6/BARRETT3.LZS | 68399 | size rounded up | all |
| 13 | 30453 | 69632 (0x11000) | ENEMY6/BARRETT4.LZS | 68464 | size rounded up | all |
| 14 | 30487 | 69632 (0x11000) | ENEMY6/VINSENT2.LZS | 69093 | size rounded up | all |
| 15 | 30521 | 69632 (0x11000) | ENEMY6/VINSENT3.LZS | 69366 | size rounded up | all |
| 16 | 30645 | 100352 (0x18800) | ENEMY6/HICLOUD.LZS | 99118 | size rounded up | all |

Entries 17 to 26 and the last 5:

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 17 | 24940 | 2048 (0x800) | ENEMY1/ENEMY000.LZS | 515 | size rounded up | all |
| 18 | 24941 | 2048 (0x800) | ENEMY1/ENEMY001.LZS | 515 | size rounded up | all |
| 19 | 24942 | 2048 (0x800) | ENEMY1/ENEMY002.LZS | 515 | size rounded up | all |
| 20 | 24943 | 2048 (0x800) | ENEMY1/ENEMY003.LZS | 515 | size rounded up | all |
| 21 | 24944 | 2048 (0x800) | ENEMY1/ENEMY004.LZS | 515 | size rounded up | all |
| 22 | 24945 | 2048 (0x800) | ENEMY1/ENEMY005.LZS | 515 | size rounded up | all |
| 23 | 24946 | 2048 (0x800) | ENEMY1/ENEMY006.LZS | 515 | size rounded up | all |
| 24 | 24947 | 2048 (0x800) | ENEMY1/ENEMY007.LZS | 515 | size rounded up | all |
| 25 | 24948 | 2048 (0x800) | ENEMY1/ENEMY008.LZS | 515 | size rounded up | all |
| 26 | 24949 | 2048 (0x800) | ENEMY1/ENEMY009.LZS | 515 | size rounded up | all |
| 384 | 30010 | 24576 (0x6000) | ENEMY6/ENEMY367.LZS | 24160 | size rounded up | all |
| 385 | 30022 | 24576 (0x6000) | ENEMY6/ENEMY368.LZS | 24160 | size rounded up | all |
| 386 | 30034 | 24576 (0x6000) | ENEMY6/ENEMY369.LZS | 24160 | size rounded up | all |
| 387 | 30022 | 24576 (0x6000) | ENEMY6/ENEMY368.LZS | 24160 | size rounded up | all |
| 388 | 30034 | 24576 (0x6000) | ENEMY6/ENEMY369.LZS | 24160 | size rounded up | all |

Full list: `D_800E8068.tsv` of the pass (not in this repository).

## 4. `D_800E8C90` battle effect LZS files (NEW, not in section 4.4)

- Symbol: `D_800E8C90` (`D_800E8C94` is its length half). Values: `asm/us/battle/data/47A38.data.s:1403` (values on lines 1404 to 1496).
- Layout: pairs of `Yamada { loc, len }`. Evidence: assembly. `asm/us/battle/nonmatchings/battle1/func_800B8B48.s:201` loads a signed 16 bit operand from offset 0x10 of a record (the pointer is saved at `0x10($sp)`; offset 0xC of the record is the destination). Lines 204 to 211 add operand times 8 to `D_800E8C90` and `D_800E8C94`. Line 212 calls `SysCdromStartLoadLzs`. Line 214 calls `BattleCdromReadChain`. The case is entry 6 of `jtbl_800A0634`.
- Entry count: 45. A different table starts at `D_800E8DF8`, 0x168 bytes later. The scan found no run of file starts in it.
- Entries: 45. Start sector is the first sector of a file: 45 of 45 (disc 1: 29). Length equals the file size: 0; equals the size rounded up to 2,048: 45; other: 0. Same file at that sector on discs 1, 2 and 3: 29 of 45.
- Rule: entries 0 to 28 are the 29 `MAGIC/*.LZS` files. Entries 29 to 44 are `SNOVA/SNOVA0.LZS` to `SNOVA15.LZS`. The SNOVA files exist on disc 3 only. On discs 1 and 2 the sectors 126,961 to 127,999 hold no file (the last file before is `MINT/DISKINFO.CNF`, the next is `MOVIE/OVER.LZS` at 128,000), so those 16 values are not a file start and fall inside no file on discs 1 and 2.

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 0 | 51087 | 57344 (0xe000) | MAGIC/VAHAMUT1.LZS | 55624 | size rounded up | all |
| 1 | 45707 | 55296 (0xd800) | MAGIC/ALEX1.LZS | 55130 | size rounded up | all |
| 2 | 50919 | 83968 (0x14800) | MAGIC/ODIN1.LZS | 82832 | size rounded up | all |
| 3 | 47644 | 28672 (0x7000) | MAGIC/TUPON1.LZS | 27915 | size rounded up | all |
| 4 | 45863 | 43008 (0xa800) | MAGIC/KUJATA1.LZS | 42917 | size rounded up | all |
| 5 | 51336 | 49152 (0xc000) | MAGIC/VAHA2_1.LZS | 48038 | size rounded up | all |
| 6 | 51360 | 45056 (0xb000) | MAGIC/VAHA2_2.LZS | 44629 | size rounded up | all |
| 7 | 51537 | 32768 (0x8000) | MAGIC/VAHA0_1.LZS | 31539 | size rounded up | all |
| 8 | 51553 | 90112 (0x16000) | MAGIC/VAHA0_2.LZS | 89833 | size rounded up | all |
| 9 | 51597 | 88064 (0x15800) | MAGIC/VAHA0_3.LZS | 87002 | size rounded up | all |
| 10 | 51640 | 51200 (0xc800) | MAGIC/VAHA0_4.LZS | 50400 | size rounded up | all |
| 11 | 51802 | 77824 (0x13000) | MAGIC/KNIGHT1.LZS | 76471 | size rounded up | all |
| 12 | 51840 | 43008 (0xa800) | MAGIC/KNIGHT2.LZS | 41441 | size rounded up | all |
| 13 | 51861 | 36864 (0x9000) | MAGIC/KNIGHT3.LZS | 36616 | size rounded up | all |
| 14 | 51879 | 34816 (0x8800) | MAGIC/KNIGHT4.LZS | 33477 | size rounded up | all |
| 15 | 51896 | 32768 (0x8000) | MAGIC/KNIGHT5.LZS | 31923 | size rounded up | all |
| 16 | 51912 | 38912 (0x9800) | MAGIC/KNIGHT6.LZS | 37870 | size rounded up | all |
| 17 | 51931 | 34816 (0x8800) | MAGIC/KNIGHT7.LZS | 33390 | size rounded up | all |
| 18 | 51948 | 34816 (0x8800) | MAGIC/KNIGHT8.LZS | 34298 | size rounded up | all |
| 19 | 51965 | 32768 (0x8000) | MAGIC/KNIGHT9.LZS | 31495 | size rounded up | all |
| 20 | 51981 | 32768 (0x8000) | MAGIC/KNIGHT10.LZS | 32653 | size rounded up | all |
| 21 | 51997 | 38912 (0x9800) | MAGIC/KNIGHT11.LZS | 36947 | size rounded up | all |
| 22 | 52016 | 34816 (0x8800) | MAGIC/KNIGHT12.LZS | 33955 | size rounded up | all |
| 23 | 52033 | 38912 (0x9800) | MAGIC/KNIGHT13.LZS | 37177 | size rounded up | all |
| 24 | 52052 | 47104 (0xb800) | MAGIC/KNIGHT14.LZS | 46617 | size rounded up | all |
| 25 | 52075 | 43008 (0xa800) | MAGIC/KNIGHT15.LZS | 41859 | size rounded up | all |
| 26 | 46962 | 24576 (0x6000) | MAGIC/TIFATIFA.LZS | 22846 | size rounded up | all |
| 27 | 52574 | 34816 (0x8800) | MAGIC/LASTBOSS.LZS | 33447 | size rounded up | all |
| 28 | 51665 | 28672 (0x7000) | MAGIC/VAHA0_5.LZS | 27915 | size rounded up | all |
| 29 | 127254 | 79872 (0x13800) | SNOVA/SNOVA0.LZS | 77932 | size rounded up | disc 3 only |
| 30 | 127293 | 55296 (0xd800) | SNOVA/SNOVA1.LZS | 54383 | size rounded up | disc 3 only |
| 31 | 127320 | 69632 (0x11000) | SNOVA/SNOVA2.LZS | 68397 | size rounded up | disc 3 only |
| 32 | 127354 | 38912 (0x9800) | SNOVA/SNOVA3.LZS | 37665 | size rounded up | disc 3 only |
| 33 | 127373 | 43008 (0xa800) | SNOVA/SNOVA4.LZS | 42777 | size rounded up | disc 3 only |
| 34 | 127394 | 73728 (0x12000) | SNOVA/SNOVA5.LZS | 72705 | size rounded up | disc 3 only |
| 35 | 127430 | 24576 (0x6000) | SNOVA/SNOVA6.LZS | 23087 | size rounded up | disc 3 only |
| 36 | 127442 | 45056 (0xb000) | SNOVA/SNOVA7.LZS | 44578 | size rounded up | disc 3 only |
| 37 | 127464 | 79872 (0x13800) | SNOVA/SNOVA8.LZS | 79002 | size rounded up | disc 3 only |
| 38 | 127503 | 83968 (0x14800) | SNOVA/SNOVA9.LZS | 82542 | size rounded up | disc 3 only |
| 39 | 127544 | 22528 (0x5800) | SNOVA/SNOVA10.LZS | 21889 | size rounded up | disc 3 only |
| 40 | 127555 | 14336 (0x3800) | SNOVA/SNOVA11.LZS | 14186 | size rounded up | disc 3 only |
| 41 | 127562 | 18432 (0x4800) | SNOVA/SNOVA12.LZS | 17788 | size rounded up | disc 3 only |
| 42 | 127571 | 96256 (0x17800) | SNOVA/SNOVA13.LZS | 95218 | size rounded up | disc 3 only |
| 43 | 127618 | 63488 (0xf800) | SNOVA/SNOVA14.LZS | 62180 | size rounded up | disc 3 only |
| 44 | 127649 | 43008 (0xa800) | SNOVA/SNOVA15.LZS | 41862 | size rounded up | disc 3 only |

## 5. `D_800EEBB8` battle effect overlays

- Symbol: `D_800EEBB8`. Values: `asm/us/battle/data/47A38.data.s:8441` (values on lines 8442 to 9118).
- Layout: pairs of `Yamada { loc, len }`. Evidence: C. `src/battle/battle2.c:24` declares `Yamada D_800EEBB8[]`. `BattleLoadOverlaySector(loc, len)` (`battle2.c:1762`) does a raw `SystemLoadFileBySector` to `0x801B0000`. Callers are at `battle2.c:1953` to `2005`.
- Entry count: 319. It is the room up to the C array `D_800EF5B0`, and all 319 values are file starts.
- Entries: 319. Start sector is the first sector of a file: 319 of 319 (disc 1: 318). Length equals the file size: 0; equals the size rounded up to 2,048: 319; other: 0. Same file at that sector on discs 1, 2 and 3: 318 of 319.
- Rule: entries 0 to 317 are the 318 files of `MAGIC/` (289 `.BIN`, 29 `.LZS`), each once, in ascending first sector. Two entries swap places: entry 301 is `MAGIC/SPARK.BIN` and entry 302 is `MAGIC/NIGHT.BIN`, the reverse of sector order. Entry 318 is `SNOVA/LASBOSS3.BIN`, which exists on disc 3 only (the sector is empty on discs 1 and 2, as in section 4).
- The `.LZS` files are at indexes 192, 194, 207, 214, 256, 258, 263, 264, 266, 267, 268, 269, 270, 272, 273, 274, 275, 276, 277, 278, 279, 280, 281, 282, 283, 284, 285, 286, 294. The same 29 files are in section 4.
- Cross-check with the C: `battle2.c` has 524 lines of the form `<id>, // <slot> <NAME>.BIN` in seven id arrays. 524 of 524 name the same file that this table gives for that id. 284 distinct ids occur in them. The 35 ids that no array names are the 29 `.LZS` entries plus indexes 26, 82, 149, 253, 293, 318.

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 0 | 30707 | 6144 (0x1800) | MAGIC/CAREL.BIN | 4402 | size rounded up | all |
| 1 | 30710 | 67584 (0x10800) | MAGIC/FIRE.BIN | 67076 | size rounded up | all |
| 2 | 30743 | 55296 (0xd800) | MAGIC/FAIRA.BIN | 55240 | size rounded up | all |
| 3 | 30770 | 69632 (0x11000) | MAGIC/THUNDER.BIN | 69236 | size rounded up | all |
| 4 | 30804 | 104448 (0x19800) | MAGIC/THUNDERA.BIN | 102632 | size rounded up | all |
| 5 | 30855 | 147456 (0x24000) | MAGIC/THUNDG1.BIN | 146576 | size rounded up | all |
| 6 | 30927 | 139264 (0x22000) | MAGIC/THUNDG2.BIN | 138880 | size rounded up | all |
| 7 | 30995 | 6144 (0x1800) | MAGIC/BRIZAD.BIN | 4116 | size rounded up | all |
| 8 | 30998 | 36864 (0x9000) | MAGIC/BRIZARA.BIN | 36760 | size rounded up | all |
| 9 | 31016 | 135168 (0x21000) | MAGIC/GRAVIDE.BIN | 133732 | size rounded up | all |

Last 5:

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 314 | 53481 | 245760 (0x3c000) | MAGIC/WEP3.BIN | 244584 | size rounded up | all |
| 315 | 53601 | 196608 (0x30000) | MAGIC/BEAM.BIN | 195128 | size rounded up | all |
| 316 | 53697 | 260096 (0x3f800) | MAGIC/WEP4.BIN | 259556 | size rounded up | all |
| 317 | 53824 | 258048 (0x3f000) | MAGIC/DIA.BIN | 256944 | size rounded up | all |
| 318 | 127101 | 313344 (0x4c800) | SNOVA/LASBOSS3.BIN | 313116 | size rounded up | disc 3 only |

Full list: `D_800EEBB8.tsv` of the pass (not in this repository).

## 6. `D_800EEA48` battle transform models (NEW, not in section 4.4)

- Symbol: `D_800EEA48`. Values: `asm/us/battle/data/47A38.data.s:8254` (values on lines 8255 to 8268).
- Layout: pairs of `Yamada { loc, len }`. Evidence: assembly. `asm/us/battle/nonmatchings/battle2/BattleExecuteUnitAnimScript.s:5358` to `5377` loads `loc` and `len` at index times 8 and calls `SysCdromStartLoadLzs` to `0x801B0000`. One path takes the index from a party member byte: the value `& 0xF0` gives 5 for 0x10, 6 for 0x20 and 4 otherwise. Another path (line 5369) takes an index in a register.
- Entry count: 7. The words after entry 6 are not file starts.
- Entries: 7. Start sector is the first sector of a file: 7 of 7 (disc 1: 7). Length equals the file size: 0; equals the size rounded up to 2,048: 7; other: 0. Same file at that sector on discs 1, 2 and 3: 7 of 7.

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 0 | 30555 | 51200 (0xc800) | ENEMY6/GALL.LZS | 49725 | size rounded up | all |
| 1 | 30580 | 45056 (0xb000) | ENEMY6/DEATHGIG.LZS | 43206 | size rounded up | all |
| 2 | 30602 | 51200 (0xc800) | ENEMY6/HELLMASK.LZS | 49620 | size rounded up | all |
| 3 | 30627 | 36864 (0x9000) | ENEMY6/CHAOS.LZS | 35599 | size rounded up | all |
| 4 | 30295 | 69632 (0x11000) | ENEMY6/VINSENT.LZS | 68735 | size rounded up | all |
| 5 | 30487 | 69632 (0x11000) | ENEMY6/VINSENT2.LZS | 69093 | size rounded up | all |
| 6 | 30521 | 69632 (0x11000) | ENEMY6/VINSENT3.LZS | 69366 | size rounded up | all |

These are the four named `ENEMY6` files that `D_800E8068` lacks (`GALL`, `DEATHGIG`, `HELLMASK`, `CHAOS`) plus `VINSENT`, `VINSENT2`, `VINSENT3`. With sections 3 and 6 all 20 named `ENEMY6` files have an entry.

## 7. `D_800C73E4` and `D_800C744C` world map data

- Symbols: `D_800C73E4` `asm/us/world/data/world.data.s:3410` (values on lines 3411 to 3436) and `D_800C744C` `asm/us/world/data/world.data.s:3439` (values on lines 3440 to 3461).
- Layout: pairs of `Yamada { loc, len }`. Evidence: C. `src/world/world.h:521` and `522` declare them. `src/world/world.c:265` reads `D_800C73E4[mapId]` to `0x8013A7CC`. `world.c:250` reads `D_800C744C[mapId]` to `0x80190000` on a resume. Both go through `WmLoadTxzFile`, an LZS read.
- Entry counts: 13 and 11. Each ends where the next label starts.
- `D_800C73E4`: Entries: 13. Start sector is the first sector of a file: 13 of 13 (disc 1: 13). Length equals the file size: 13; equals the size rounded up to 2,048: 0; other: 0. Same file at that sector on discs 1, 2 and 3: 13 of 13.
- `D_800C744C`: Entries: 11. Start sector is the first sector of a file: 11 of 11 (disc 1: 11). Length equals the file size: 11; equals the size rounded up to 2,048: 0; other: 0. Same file at that sector on discs 1, 2 and 3: 11 of 11.
- Rule: `D_800C73E4[i]` is `WORLD/WM<i>.TXZ` with i written in hex (0 to 9, A, B, C). `D_800C744C[i]` is `WORLD/WM<i>S.TXZ` for i = 0 to 10 (0 to 9, A).

`D_800C73E4`:

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 0 | 3070 | 448253 (0x6d6fd) | WORLD/WM0.TXZ | 448253 | size | all |
| 1 | 3289 | 456657 (0x6f7d1) | WORLD/WM1.TXZ | 456657 | size | all |
| 2 | 3512 | 457379 (0x6faa3) | WORLD/WM2.TXZ | 457379 | size | all |
| 3 | 3736 | 457563 (0x6fb5b) | WORLD/WM3.TXZ | 457563 | size | all |
| 4 | 3960 | 458281 (0x6fe29) | WORLD/WM4.TXZ | 458281 | size | all |
| 5 | 4184 | 459752 (0x703e8) | WORLD/WM5.TXZ | 459752 | size | all |
| 6 | 4409 | 460662 (0x70776) | WORLD/WM6.TXZ | 460662 | size | all |
| 7 | 4634 | 457448 (0x6fae8) | WORLD/WM7.TXZ | 457448 | size | all |
| 8 | 4858 | 458348 (0x6fe6c) | WORLD/WM8.TXZ | 458348 | size | all |
| 9 | 5082 | 417870 (0x6604e) | WORLD/WM9.TXZ | 417870 | size | all |
| 10 | 5287 | 417973 (0x660b5) | WORLD/WMA.TXZ | 417973 | size | all |
| 11 | 5492 | 147163 (0x23edb) | WORLD/WMB.TXZ | 147163 | size | all |
| 12 | 5564 | 44764 (0xaedc) | WORLD/WMC.TXZ | 44764 | size | all |

`D_800C744C`:

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 0 | 5586 | 165271 (0x28597) | WORLD/WM0S.TXZ | 165271 | size | all |
| 1 | 5667 | 173658 (0x2a65a) | WORLD/WM1S.TXZ | 173658 | size | all |
| 2 | 5752 | 174386 (0x2a932) | WORLD/WM2S.TXZ | 174386 | size | all |
| 3 | 5838 | 174564 (0x2a9e4) | WORLD/WM3S.TXZ | 174564 | size | all |
| 4 | 5924 | 175288 (0x2acb8) | WORLD/WM4S.TXZ | 175288 | size | all |
| 5 | 6010 | 176759 (0x2b277) | WORLD/WM5S.TXZ | 176759 | size | all |
| 6 | 6097 | 177671 (0x2b607) | WORLD/WM6S.TXZ | 177671 | size | all |
| 7 | 6184 | 174433 (0x2a961) | WORLD/WM7S.TXZ | 174433 | size | all |
| 8 | 6270 | 175333 (0x2ace5) | WORLD/WM8S.TXZ | 175333 | size | all |
| 9 | 6356 | 134871 (0x20ed7) | WORLD/WM9S.TXZ | 134871 | size | all |
| 10 | 6422 | 134975 (0x20f3f) | WORLD/WMAS.TXZ | 134975 | size | all |

## 8. `D_800C74A4` world BOT terrain (NEW, not in section 4.4)

- Symbol: `D_800C74A4`. Values: `asm/us/world/data/world.data.s:3464` (values on lines 3465 to 3472).
- Layout: pairs of `Yamada { loc, len }`. Evidence: assembly. `asm/us/world/nonmatchings/world/func_800A835C.s:124` to `130` adds an index (register `$s2`) times 8 to `D_800C74A4`, adds a counter times 92 sectors to `loc`, and passes length `0x2E000` (4 blocks of 23 sectors) to `SystemLoadFileBySector`. The destination is `D_800E5714`.
- Entry count: 4. The next symbol, `D_800C74C4`, is 0x20 bytes later.
- Entries: 4. Start sector is the first sector of a file: 4 of 4 (disc 1: 4). Length equals the file size: 4; equals the size rounded up to 2,048: 0; other: 0. Same file at that sector on discs 1, 2 and 3: 4 of 4.

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 0 | 6488 | 15638528 (0xeea000) | WORLD/WM0.BOT | 15638528 | size | all |
| 1 | 14124 | 2 (0x2) | WORLD/WM1.BOT | 2 | size | all |
| 2 | 14125 | 2260992 (0x228000) | WORLD/WM2.BOT | 2260992 | size | all |
| 3 | 15229 | 753664 (0xb8000) | WORLD/WM3.BOT | 753664 | size | all |

`WM1.BOT` and `WM1.MAP` are 2 byte files, so the table keeps a 2 byte entry for file index 1.

## 9. `D_800C74C4`, `D_800C74DC` and `D_800C74E0` world models

- `D_800C74C4`: `asm/us/world/data/world.data.s:3475` (values on lines 3476 to 3481). Layout: pairs of `loc`, `len`. Evidence: assembly. `asm/us/world/nonmatchings/world/WmLoadPcCharModelFile.s:19` to `30` loads the pair at `D_800C74C4 + modelId * 8` and calls `SysCdromStartLoadLzs` to `0x8014A600`. The model id is a signed 16 bit argument. 3 entries (the next label, `D_800C74DC`, is 0x18 bytes later).
- `D_800C74DC` (sector) and `D_800C74E0` (length): `asm/us/world/data/world.data.s:3484` (values on lines 3485 to 3489). Layout: one pair. Evidence: C. `src/world/world.c:5629` calls `SysCdromStartLoadLzs(D_800C74DC, D_800C74E0, ...)`.
- `D_800C74C4`: Entries: 3. Start sector is the first sector of a file: 3 of 3 (disc 1: 3). Length equals the file size: 3; equals the size rounded up to 2,048: 0; other: 0. Same file at that sector on discs 1, 2 and 3: 3 of 3.
- `D_800C74DC`: Entries: 1. Start sector is the first sector of a file: 1 of 1 (disc 1: 1). Length equals the file size: 1; equals the size rounded up to 2,048: 0; other: 0. Same file at that sector on discs 1, 2 and 3: 1 of 1.

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 0 | 15597 | 12435 (0x3093) | WORLD/WM0.BSZ | 12435 | size | all |
| 1 | 15604 | 13227 (0x33ab) | WORLD/WM1.BSZ | 13227 | size | all |
| 2 | 15611 | 12623 (0x314f) | WORLD/WM2.BSZ | 12623 | size | all |
| 0 (`D_800C74DC`) | 15618 | 103565 (0x1948d) | WORLD/WM3.BSZ | 103565 | size | all |

## 10. `D_800C74E4` world MAP, EV and FIELD.TBL

- Symbol: `D_800C74E4`. Values: `asm/us/world/data/world.data.s:3492` (values on lines 3493 to 3510).
- Layout: pairs of `loc`, `len`. Evidence: assembly. `asm/us/world/nonmatchings/world/WmStartLoadingMapFileBlock.s:183` to `193` adds an index (argument `$a2`) times 8 to `D_800C74E4`, adds the block number times 23 sectors, and passes length `0xB800` (23 sectors) to `SystemLoadFileBySector`. The destination is `D_800E5714` plus a halfword from the block record (offset 6) times `0xB800`. `src/world/world.h:325` declares it as `s32 D_800C74E4[][2]`.
- Entry count: 9. The next symbol, `D_800C752C`, is a byte variable.
- Entries: 9. Start sector is the first sector of a file: 9 of 9 (disc 1: 9). Length equals the file size: 9; equals the size rounded up to 2,048: 0; other: 0. Same file at that sector on discs 1, 2 and 3: 9 of 9.
- Rule: entries 0 to 3 are `WM0.MAP` to `WM3.MAP`. Entries 4 to 7 are `WM0.EV` to `WM3.EV`. Entry 8 is `FIELD.TBL`.

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 0 | 15669 | 3250176 (0x319800) | WORLD/WM0.MAP | 3250176 | size | all |
| 1 | 17256 | 2 (0x2) | WORLD/WM1.MAP | 2 | size | all |
| 2 | 17257 | 565248 (0x8a000) | WORLD/WM2.MAP | 565248 | size | all |
| 3 | 17533 | 188416 (0x2e000) | WORLD/WM3.MAP | 188416 | size | all |
| 4 | 17625 | 30720 (0x7800) | WORLD/WM0.EV | 30720 | size | all |
| 5 | 17640 | 16384 (0x4000) | WORLD/WM1.EV | 16384 | size | all |
| 6 | 17648 | 30720 (0x7800) | WORLD/WM2.EV | 30720 | size | all |
| 7 | 17663 | 30720 (0x7800) | WORLD/WM3.EV | 30720 | size | all |
| 8 | 17678 | 1536 (0x600) | WORLD/FIELD.TBL | 1536 | size | all |

## 11. `D_800BE7D8` Fort Condor

- Symbol: `D_800BE7D8`. Values: `asm/us/mini/condor/data/condor.data.s:7` (values on lines 8 to 21).
- Layout: `s32` pairs read as `D_800BE7D8[index * 2]` and `[index * 2 + 1]`. Evidence: C. `src/mini/condor/condor.c:2124` to `2133` (`CondorLoadFile` raw, `CondorLoadFileLzs`).
- Entry count: 7 (14 words, the whole data file).
- Entries: 7. Start sector is the first sector of a file: 7 of 7 (disc 1: 7). Length equals the file size: 7; equals the size rounded up to 2,048: 0; other: 0. Same file at that sector on discs 1, 2 and 3: 7 of 7.
- Index use: C calls `CondorLoadFile(4, ...)` (raw) and `CondorLoadFileLzs` with 0, 1, 2 and 5 (`condor.c:2042` to `2114`). Assembly callers pass 0 and 3 (`func_800B2520.s`) and 1, 2 and 5 (`func_800B2A70.s`) to the LZS loader. Every LZS index lands on a `.LZS` file, and the raw index lands on `DATA.BIN`. Index 6 (`CDREND.BIN`) has no caller that I found.

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 0 | 1605 | 155364 (0x25ee4) | MINI/CONDOR0.LZS | 155364 | size | all |
| 1 | 1681 | 137818 (0x21a5a) | MINI/CONDOR1.LZS | 137818 | size | all |
| 2 | 1749 | 186068 (0x2d6d4) | MINI/CONDOR2.LZS | 186068 | size | all |
| 3 | 1840 | 54947 (0xd6a3) | MINI/CONDOR3.LZS | 54947 | size | all |
| 4 | 1867 | 5252 (0x1484) | MINI/DATA.BIN | 5252 | size | all |
| 5 | 1870 | 51414 (0xc8d6) | MINI/CONDOR4.LZS | 51414 | size | all |
| 6 | 1896 | 40 (0x28) | MINI/CDREND.BIN | 40 | size | all |

## 12. `D_800AD330` submarine

- Symbol: `D_800AD330`. Values: `asm/us/mini/submar/data/D330.data.s:7` (values on lines 8 to 51).
- Layout: pairs of `SubmarFile { s32 sector; s32 size; }` (`src/mini/submar/submar.c:43`). The C declares `D_800AD330[4]` (`submar.c:101`). The data run holds 10 pairs. Entries 0 and 1 are raw reads (`submar.c:211`, `214`). Entries 2 and 3 are LZS reads (`submar.c:245`, `249`). Entries 4 to 9 start at the label `D_800AD350`. Evidence for them: assembly. `asm/us/mini/submar/nonmatchings/submar/func_800A16BC.s:4` to `19` reads `D_800AD350 + index * 8` for an unsigned index below 6 with `SystemLoadFileBySector` to `D_800B0E5C`.
- Entry count: 10. The words from `D_800AD380` on are not file starts.
- Entries: 10. Start sector is the first sector of a file: 10 of 10 (disc 1: 10). Length equals the file size: 10; equals the size rounded up to 2,048: 0; other: 0. Same file at that sector on discs 1, 2 and 3: 10 of 10.

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 0 | 1920 | 5972 (0x1754) | MINI/ASERI2.SND | 5972 | size | all |
| 1 | 1923 | 60 (0x3c) | MINI/SENSUI.SND | 60 | size | all |
| 2 | 1924 | 7515 (0x1d5b) | MINI/SEN013E.TIZ | 7515 | size | all |
| 3 | 1928 | 6770 (0x1a72) | MINI/SEN003E.TIZ | 6770 | size | all |
| 4 | 1932 | 10240 (0x2800) | MINI/INITDAT0.BIN | 10240 | size | all |
| 5 | 1937 | 10240 (0x2800) | MINI/INITDAT1.BIN | 10240 | size | all |
| 6 | 1942 | 10240 (0x2800) | MINI/INITDAT2.BIN | 10240 | size | all |
| 7 | 1947 | 10240 (0x2800) | MINI/INITDAT3.BIN | 10240 | size | all |
| 8 | 1952 | 10240 (0x2800) | MINI/INITDAT4.BIN | 10240 | size | all |
| 9 | 1957 | 10240 (0x2800) | MINI/INITDAT5.BIN | 10240 | size | all |

## 13. `D_800BFD74` to `D_800BFD88` snowboard 1

- Symbols: `D_800BFD74` (sector 0), `D_800BFD78` (len 0), `D_800BFD7C`, `D_800BFD80`, `D_800BFD84`, `D_800BFD88`. Values: `asm/us/mini/snobo/data/1FD74.data.s:7` (values on lines 8 to 28).
- Layout: three consecutive `s32` pairs. Evidence: C for pair 0 (`src/mini/snobo/snobo.c:304`, `SysCdromStartLoadLzs(D_800BFD74, D_800BFD78, 0x801FC000)`). Assembly for pairs 1 and 2: `asm/us/mini/snobo/nonmatchings/snobo/func_800A155C.s:7` to `10` reads `D_800BFD7C` and `D_800BFD80`. `func_800A1624.s:7` to `10` reads `D_800BFD84` and `D_800BFD88`.
- Entry count: 3. A different structure starts at `D_800BFD8C`.
- Entries: 3. Start sector is the first sector of a file: 3 of 3 (disc 1: 3). Length equals the file size: 3; equals the size rounded up to 2,048: 0; other: 0. Same file at that sector on discs 1, 2 and 3: 3 of 3.

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 0 | 1271 | 490 (0x1ea) | MINI/BGM.LZS | 490 | size | all |
| 1 | 1272 | 35025 (0x88d1) | MINI/TIM.LZS | 35025 | size | all |
| 2 | 1290 | 197959 (0x30547) | MINI/TMD.LZS | 197959 | size | all |

## 14. `D_800B8260` to `D_800B8274` snowboard 2

- Symbols: `D_800B8260`, `D_800B8264`, `D_800B8268`, `D_800B826C`, `D_800B8270`, `D_800B8274`. Values: `asm/us/mini/snobo2/data/18260.data.s:7` (values on lines 8 to 28).
- Layout: three consecutive `s32` pairs. Evidence: C. `src/mini/snobo2/snobo2.c:303`, `312`, `325` call `SysCdromStartLoadLzs(sector, len, dst)` for each pair.
- Entry count: 3.
- Entries: 3. Start sector is the first sector of a file: 3 of 3 (disc 1: 3). Length equals the file size: 3; equals the size rounded up to 2,048: 0; other: 0. Same file at that sector on discs 1, 2 and 3: 3 of 3.

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 0 | 1436 | 2598 (0xa26) | MINI/BGM2.LZS | 2598 | size | all |
| 1 | 1438 | 49830 (0xc2a6) | MINI/TIM2.LZS | 49830 | size | all |
| 2 | 1463 | 217607 (0x35207) | MINI/TMD2.LZS | 217607 | size | all |

The second read goes to `0x80120000`, where the C loops over 18 TIM images (`snobo2.c:312` to `320`). The file is `MINI/TIM2.LZS`, 49,830 bytes.

## 15. `INIT/YAMADA.BIN`

- File: `disks/us/INIT/YAMADA.BIN`, 80 bytes, SHA-1 `bcf24dee1d8504ed53b7bc1d5ce8b8cc8427745e`. The inventory lists one hash for all three discs. A read of the file out of the disc 1 image gives the same SHA-1.
- Layout: 10 pairs of little endian `s32 loc, s32 len`, in `enum YamadaFile` order. Evidence: C. `src/main/144D8.c:51` to `55` (`func_80014610`) reads one sector at `LBA_INIT_YAMADA` and copies `sizeof(Yamada) * YAMADA_FILE_NUM` bytes over `D_80048D84`. `include/game.h:125` to `136` has the enum.
- Entries: 10. Start sector is a file start: 10 of 10. Length equals file size: 9 of 10. Same on all three discs: 10 of 10.
- Entry 0 (`INIT_YAMADA`) has length 0 and sector 614. The file at 614 is `INIT/YAMADA.BIN` (80 bytes). `func_80014610` reads that sector by the constant `LBA_INIT_YAMADA` and does not use this length.

| idx | enum | sector | len bytes | file | file bytes | len equals |
|---|---|---|---|---|---|---|
| 0 | INIT_YAMADA | 614 | 0 (0x0) | INIT/YAMADA.BIN | 80 | entry is 0 |
| 1 | INIT_WINDOW | 615 | 13266 (0x33d2) | INIT/WINDOW.BIN | 13266 | size |
| 2 | INIT_KERNEL | 622 | 22376 (0x5768) | INIT/KERNEL.BIN | 22376 | size |
| 3 | BATTLE_BROM | 17691 | 1142 (0x476) | BATTLE/BROM.X | 1142 | size |
| 4 | BATTLE_TITLE | 17692 | 12886 (0x3256) | BATTLE/TITLE.BIN | 12886 | size |
| 5 | BATTLE_BATTLE | 17699 | 130322 (0x1fd12) | BATTLE/BATTLE.X | 130322 | size |
| 6 | BATTLE_BATINI | 17763 | 5696 (0x1640) | BATTLE/BATINI.X | 5696 | size |
| 7 | BATTTLE_SCENE | 17766 | 270336 (0x42000) | BATTLE/SCENE.BIN | 270336 | size |
| 8 | BATTLE_BATRES | 17898 | 3614 (0xe1e) | BATTLE/BATRES.X | 3614 | size |
| 9 | BATTLE_CO | 17900 | 5696 (0x1640) | BATTLE/CO.BIN | 5696 | size |

The placeholders in `src/main/144D8.c:7` to `18` (501, 502, 522, 10001 and so on) are replaced by these values at boot.

## 16. `MINT/MOVIE_ID.BIN`

- Files: one per disc. Disc 1: `disks/us/MINT/MOVIE_ID.BIN` (1,080 bytes, SHA-1 `c0c2f592...cb85`). Discs 2 and 3 were read out of the `.bin` images (raw 2,352 byte sectors, user data at offset 24) at the sectors in `sectors.tsv`. The SHA-1 of each (1,080, 1,220 and 600 bytes) equals `inventory.tsv`. Extracts: `MOVIE_ID.disc1.bin` to `disc3.bin` in the scratch folder.
- Layout: 20 byte records. Evidence: assembly, `asm/us/main/nonmatchings/34F3C/SysMoviePlay.s`. The record offset is `id * 20`. The code reads:

| offset | size | read at (lines of SysMoviePlay.s) | use |
|---|---|---|---|
| 0x00 | s32 | 170, 267 | sector. Passed to `func_80033DAC` (type 0) or `SystemLoadFileBySector` (types 2, 3) |
| 0x04 | s32 | 233, 271 | length in bytes. Used by the in memory path (types 2, 3) only |
| 0x08 | u16 | 115, 198 | copied to `D_80095D88` (first field of `MovieDecEnv`). 0 in all 145 records |
| 0x0A | u16 | 122, 205 | copied to `D_80095D8C`. 0 except 8 (`OPENMV.BIN`) and 40 (`ENDING2E.MOV`, `ENDING3E.MOV`) |
| 0x0C | u16 | 179, 219 | type 0: first argument of `func_80033C20` (`CdMix`, volume). Types 2, 3: width (320) |
| 0x0E | u16 | 183, 226 | type 0: third argument of `func_80033C20`. Types 2, 3: height (128 or 224) |
| 0x10 | u16 | 129, 212 | copied to `D_80095D98`, which is `MovieDecEnv.unk10`. `src/main/34F3C.c:162` compares it with `StHEADER.frameCount`. Inferred: the frame count of the movie |
| 0x12 | u16 | 62 | movie type, stored in `D_80095DC4`. 0 = CD stream, 1 = no play, 2 or 3 = load the whole file to memory |

- Entry count: 54 on disc 1, 61 on disc 2, 30 on disc 3. Each size is the count times 20.
- Resolve: 145 of 145 records start at a file on their own disc. Types: disc 1 type 0: 51, type 2: 2, type 3: 1; disc 2 type 0: 57, type 2: 3, type 3: 1; disc 3 type 0: 23, type 2: 6, type 3: 1.
- Length rule, disc 1: BIN files: len equals size in 3; MOV files: len equals sectors x 2336 in 28; STR files: len equals size in 23.
- Length rule, disc 2: BIN files: len equals size in 4; HTM files: len equals size in 5; MOV files: len equals sectors x 2336 in 38; STR files: len equals size in 14.
- Length rule, disc 3: BIN files: len equals size in 7; MOV files: len equals sectors x 2336 in 13; STR files: len equals size in 10.
- The record id is the index in the table. Each table is in ascending sector order. Ids 0 to 5 and 11 to 19 name the same file on all three discs. Ids 6 to 10 differ (disc 1: `GOLD2.MOV`, `GOLD3.MOV`, `GOLD4.MOV`, `GOLD6.MOV`, `GOLD5.STR`; disc 2: `GDUMMY0.HTM`, `GDUMMY1.HTM`, `GDUMMY2.HTM`, `GDUMMY3.HTM`, `GDUMMY4.HTM`; disc 3: `GOLD2.MOV`, `GOLD3.MOV`, `GOLD4.MOV`, `GOLD6.MOV`, `GOLD5.STR`). From id 20 on the names differ by disc (table below).
- Coverage: the `MOVIE/` directories hold 127 distinct files over the three discs. 109 of them have a record in some disc's table: every `.MOV` and `.STR`, plus `FSHIP2.BIN`, `FSHIP2N.BIN`, `OPENMV.BIN`, `WHITE2.BIN`, `LAST4_2.BIN`, `LAST4_3.BIN`, `LASTMAP.BIN` and `GDUMMY0.HTM` to `GDUMMY4.HTM`.

Disc 1, all 54 records:

| id | sector | len bytes | file | file bytes | len equals | type | frames (0x10) | 0x0C | 0x0E |
|---|---|---|---|---|---|---|---|---|---|
| 0 | 129252 | 267224 (0x413d8) | MOVIE/FSHIP2.BIN | 267224 | size | 2 | 44 | 320 | 128 |
| 1 | 129383 | 272004 (0x42684) | MOVIE/FSHIP2N.BIN | 272004 | size | 2 | 44 | 320 | 128 |
| 2 | 129516 | 4221152 (0x4068e0) | MOVIE/D_ROPEGO.MOV | 3700736 | sectors x 2336 | 0 | 134 | 255 | 255 |
| 3 | 131323 | 5136864 (0x4e61e0) | MOVIE/D_ROPEIN.MOV | 4503552 | sectors x 2336 | 0 | 160 | 255 | 255 |
| 4 | 133522 | 3959520 (0x3c6ae0) | MOVIE/U_ROPEIN.MOV | 3471360 | sectors x 2336 | 0 | 145 | 255 | 255 |
| 5 | 135217 | 3380192 (0x3393e0) | MOVIE/U_ROPEGO.MOV | 2963456 | sectors x 2336 | 0 | 136 | 255 | 255 |
| 6 | 136664 | 5043424 (0x4cf4e0) | MOVIE/GOLD2.MOV | 4421632 | sectors x 2336 | 0 | 195 | 255 | 255 |
| 7 | 138823 | 4482784 (0x4466e0) | MOVIE/GOLD3.MOV | 3930112 | sectors x 2336 | 0 | 165 | 204 | 204 |
| 8 | 140742 | 12929760 (0xc54ae0) | MOVIE/GOLD4.MOV | 11335680 | sectors x 2336 | 0 | 479 | 169 | 169 |
| 9 | 146277 | 4408032 (0x4342e0) | MOVIE/GOLD6.MOV | 3864576 | sectors x 2336 | 0 | 149 | 246 | 246 |
| 10 | 148164 | 3051520 (0x2e9000) | MOVIE/GOLD5.STR | 3051520 | size | 0 | 146 | 0 | 0 |
| 11 | 149654 | 1269760 (0x136000) | MOVIE/BOOGUP.STR | 1269760 | size | 0 | 59 | 0 | 0 |
| 12 | 150274 | 1269760 (0x136000) | MOVIE/BOOGDOWN.STR | 1269760 | size | 0 | 59 | 0 | 0 |
| 13 | 150894 | 1310720 (0x140000) | MOVIE/JUNAIRU.STR | 1310720 | size | 0 | 61 | 0 | 0 |
| 14 | 151534 | 1310720 (0x140000) | MOVIE/JUNAIRD.STR | 1310720 | size | 0 | 61 | 0 | 0 |
| 15 | 152174 | 1966080 (0x1e0000) | MOVIE/JUNELEIN.STR | 1966080 | size | 0 | 93 | 0 | 0 |
| 16 | 153134 | 1966080 (0x1e0000) | MOVIE/JUNELEGO.STR | 1966080 | size | 0 | 93 | 0 | 0 |
| 17 | 154094 | 2273280 (0x22b000) | MOVIE/JUNIN_IN.STR | 2273280 | size | 0 | 108 | 0 | 0 |
| 18 | 155204 | 2273280 (0x22b000) | MOVIE/JUNIN_GO.STR | 2273280 | size | 0 | 108 | 0 | 0 |
| 19 | 156314 | 189260 (0x2e34c) | MOVIE/OPENMV.BIN | 189260 | size | 3 | 29 | 320 | 224 |
| 20 | 156407 | 2764800 (0x2a3000) | MOVIE/MKUP.STR | 2764800 | size | 0 | 132 | 0 | 0 |
| 21 | 157757 | 5734880 (0x5781e0) | MOVIE/NORTHMK.MOV | 5027840 | sectors x 2336 | 0 | 199 | 160 | 160 |
| 22 | 160212 | 1064960 (0x104000) | MOVIE/MK8.STR | 1064960 | size | 0 | 50 | 0 | 0 |
| 23 | 160732 | 4520160 (0x44f8e0) | MOVIE/ONTRAIN.MOV | 3962880 | sectors x 2336 | 0 | 189 | 246 | 246 |
| 24 | 162667 | 5510624 (0x5415e0) | MOVIE/MAINPLR.MOV | 4831232 | sectors x 2336 | 0 | 195 | 234 | 234 |
| 25 | 165026 | 589824 (0x90000) | MOVIE/SMK.STR | 589824 | size | 0 | 35 | 0 | 0 |
| 26 | 165314 | 6762720 (0x6730e0) | MOVIE/SOUTHMK.MOV | 5928960 | sectors x 2336 | 0 | 240 | 162 | 162 |
| 27 | 168209 | 5847008 (0x5937e0) | MOVIE/PLREXP.MOV | 5126144 | sectors x 2336 | 0 | 228 | 255 | 255 |
| 28 | 170712 | 19115488 (0x123ade0) | MOVIE/FALLPL.MOV | 16758784 | sectors x 2336 | 0 | 797 | 255 | 255 |
| 29 | 178895 | 2314240 (0x235000) | MOVIE/MONITOR.STR | 2314240 | size | 0 | 113 | 320 | 224 |
| 30 | 180025 | 18311904 (0x1176ae0) | MOVIE/BIKEGET.MOV | 16054272 | sectors x 2336 | 0 | 748 | 255 | 255 |
| 31 | 187864 | 6184960 (0x5e6000) | MOVIE/MTNVL.STR | 6184960 | size | 0 | 299 | 0 | 0 |
| 32 | 190884 | 3543040 (0x361000) | MOVIE/MTNVL2.STR | 3543040 | size | 0 | 170 | 0 | 0 |
| 33 | 192614 | 5080800 (0x4d86e0) | MOVIE/BRGNVL.MOV | 4454400 | sectors x 2336 | 0 | 199 | 255 | 255 |
| 34 | 194789 | 8313824 (0x7edbe0) | MOVIE/NVLMK.MOV | 7288832 | sectors x 2336 | 0 | 316 | 249 | 249 |
| 35 | 198348 | 9322976 (0x8e41e0) | MOVIE/NIVLSFS.MOV | 8173568 | sectors x 2336 | 0 | 299 | 255 | 255 |
| 36 | 202339 | 16744448 (0xff8000) | MOVIE/JENOVA_E.MOV | 14680064 | sectors x 2336 | 0 | 639 | 227 | 227 |
| 37 | 209507 | 9871360 (0x96a000) | MOVIE/JUNON.STR | 9871360 | size | 0 | 480 | 0 | 0 |
| 38 | 214327 | 7005664 (0x6ae5e0) | MOVIE/HIWIND0.MOV | 6141952 | sectors x 2336 | 0 | 282 | 255 | 255 |
| 39 | 217326 | 1269760 (0x136000) | MOVIE/MTCRL.STR | 1269760 | size | 0 | 58 | 0 | 0 |
| 40 | 217946 | 16816864 (0x1009ae0) | MOVIE/GOLD1.MOV | 14743552 | sectors x 2336 | 0 | 675 | 255 | 255 |
| 41 | 225145 | 2867200 (0x2bc000) | MOVIE/BISKDEAD.STR | 2867200 | size | 0 | 137 | 0 | 0 |
| 42 | 226545 | 10076160 (0x99c000) | MOVIE/BOOGDEMO.STR | 10076160 | size | 0 | 488 | 0 | 0 |
| 43 | 231465 | 25661440 (0x1879000) | MOVIE/BOOGSTAR.STR | 25661440 | size | 0 | 1170 | 0 | 0 |
| 44 | 243995 | 2949120 (0x2d0000) | MOVIE/SETO.STR | 2949120 | size | 0 | 142 | 0 | 0 |
| 45 | 245435 | 15004128 (0xe4f1e0) | MOVIE/RCKTFAIL.MOV | 13154304 | sectors x 2336 | 0 | 510 | 200 | 200 |
| 46 | 251858 | 15247072 (0xe8a6e0) | MOVIE/JAIROFLY.MOV | 13367296 | sectors x 2336 | 0 | 614 | 255 | 255 |
| 47 | 258385 | 5361120 (0x51cde0) | MOVIE/JAIROFAL.MOV | 4700160 | sectors x 2336 | 0 | 227 | 246 | 246 |
| 48 | 260680 | 8482016 (0x816ce0) | MOVIE/GOLD7.MOV | 7436288 | sectors x 2336 | 0 | 288 | 255 | 255 |
| 49 | 264311 | 9790176 (0x9562e0) | MOVIE/GOLD7_2.MOV | 8583168 | sectors x 2336 | 0 | 344 | 255 | 255 |
| 50 | 268502 | 25488096 (0x184eae0) | MOVIE/EARITHDD.MOV | 22345728 | sectors x 2336 | 0 | 1041 | 188 | 188 |
| 51 | 279413 | 11100160 (0xa96000) | MOVIE/FUNERAL.STR | 11100160 | size | 0 | 539 | 0 | 0 |
| 52 | 284833 | 21975040 (0x14f5000) | MOVIE/CAR_1209.STR | 21975040 | size | 0 | 1072 | 255 | 255 |
| 53 | 295563 | 44720384 (0x2aa6100) | MOVIE/OPENINGE.MOV | 39206912 | sectors x 2336 | 0 | 1789 | 152 | 152 |

All three discs by id (file name, `MOVIE/` omitted):

| id | disc 1 (sector) | disc 2 (sector) | disc 3 (sector) |
|---|---|---|---|
| 0 | FSHIP2.BIN (129252) | FSHIP2.BIN (129252) | FSHIP2.BIN (129252) |
| 1 | FSHIP2N.BIN (129383) | FSHIP2N.BIN (129383) | FSHIP2N.BIN (129383) |
| 2 | D_ROPEGO.MOV (129516) | D_ROPEGO.MOV (129516) | D_ROPEGO.MOV (129516) |
| 3 | D_ROPEIN.MOV (131323) | D_ROPEIN.MOV (131323) | D_ROPEIN.MOV (131323) |
| 4 | U_ROPEIN.MOV (133522) | U_ROPEIN.MOV (133522) | U_ROPEIN.MOV (133522) |
| 5 | U_ROPEGO.MOV (135217) | U_ROPEGO.MOV (135217) | U_ROPEGO.MOV (135217) |
| 6 | GOLD2.MOV (136664) | GDUMMY0.HTM (136664) | GOLD2.MOV (136664) |
| 7 | GOLD3.MOV (138823) | GDUMMY1.HTM (136665) | GOLD3.MOV (138823) |
| 8 | GOLD4.MOV (140742) | GDUMMY2.HTM (136666) | GOLD4.MOV (140742) |
| 9 | GOLD6.MOV (146277) | GDUMMY3.HTM (136667) | GOLD6.MOV (146277) |
| 10 | GOLD5.STR (148164) | GDUMMY4.HTM (136668) | GOLD5.STR (148164) |
| 11 | BOOGUP.STR (149654) | BOOGUP.STR (136669) | BOOGUP.STR (149654) |
| 12 | BOOGDOWN.STR (150274) | BOOGDOWN.STR (137289) | BOOGDOWN.STR (150274) |
| 13 | JUNAIRU.STR (150894) | JUNAIRU.STR (137909) | JUNAIRU.STR (150894) |
| 14 | JUNAIRD.STR (151534) | JUNAIRD.STR (138549) | JUNAIRD.STR (151534) |
| 15 | JUNELEIN.STR (152174) | JUNELEIN.STR (139189) | JUNELEIN.STR (152174) |
| 16 | JUNELEGO.STR (153134) | JUNELEGO.STR (140149) | JUNELEGO.STR (153134) |
| 17 | JUNIN_IN.STR (154094) | JUNIN_IN.STR (141109) | JUNIN_IN.STR (154094) |
| 18 | JUNIN_GO.STR (155204) | JUNIN_GO.STR (142219) | JUNIN_GO.STR (155204) |
| 19 | OPENMV.BIN (156314) | OPENMV.BIN (143329) | OPENMV.BIN (156314) |
| 20 | MKUP.STR (156407) | GREATPIT.MOV (143422) | LAST4_2.BIN (156407) |
| 21 | NORTHMK.MOV (157757) | C_SCENE1.MOV (149117) | LAST4_3.BIN (156506) |
| 22 | MK8.STR (160212) | C_SCENE2.MOV (151820) | LAST4_4.MOV (156629) |
| 23 | ONTRAIN.MOV (160732) | C_SCENE3.MOV (154187) | LASTMAP.BIN (161972) |
| 24 | MAINPLR.MOV (162667) | FF_DAIKU.MOV (156682) | LASTFLOR.MOV (162081) |
| 25 | SMK.STR (165026) | METEOSKY.MOV (168362) | ENDING01.MOV (163608) |
| 26 | SOUTHMK.MOV (165314) | WEAPON0.MOV (171849) | ENDING3E.MOV (172631) |
| 27 | PLREXP.MOV (168209) | WEAPON1.MOV (176608) | FCAR.STR (186367) |
| 28 | FALLPL.MOV (170712) | WEAPON2.MOV (180367) | WHITE2.BIN (197117) |
| 29 | MONITOR.STR (178895) | WEAPON3.MOV (184742) | ENDING2E.MOV (197242) |
| 30 | BIKEGET.MOV (180025) | WEAPON4.MOV (189869) |  |
| 31 | MTNVL.STR (187864) | WEAPON5.MOV (192236) |  |
| 32 | MTNVL2.STR (190884) | HWINDFLY.MOV (199491) |  |
| 33 | BRGNVL.MOV (192614) | PHOENIX.MOV (207770) |  |
| 34 | NVLMK.MOV (194789) | NRCRL.MOV (212009) |  |
| 35 | NIVLSFS.MOV (198348) | NRCRLB.MOV (214842) |  |
| 36 | JENOVA_E.MOV (202339) | DUMCRUSH.MOV (216897) |  |
| 37 | JUNON.STR (209507) | ZMIND11.STR (221016) |  |
| 38 | HIWIND0.MOV (214327) | ZMIND21.STR (222366) |  |
| 39 | MTCRL.STR (217326) | ZMIND31.STR (223716) |  |
| 40 | GOLD1.MOV (217946) | GELNICA.MOV (225966) |  |
| 41 | BISKDEAD.STR (225145) | RCKTOFF.MOV (229093) |  |
| 42 | BOOGDEMO.STR (226545) | WHITE2.BIN (237812) |  |
| 43 | BOOGSTAR.STR (231465) | JUNSEA.STR (237937) |  |
| 44 | SETO.STR (243995) | RCKTHIT.MOV (238557) |  |
| 45 | RCKTFAIL.MOV (245435) | RCKTHIT2.MOV (241476) |  |
| 46 | JAIROFLY.MOV (251858) | METEOFIX.MOV (246203) |  |
| 47 | JAIROFAL.MOV (258385) | CANONON.MOV (250450) |  |
| 48 | GOLD7.MOV (260680) | FEELWIN0.MOV (257809) |  |
| 49 | GOLD7_2.MOV (264311) | FEELWIN1.MOV (261336) |  |
| 50 | EARITHDD.MOV (268502) | CANONHT1.MOV (263535) |  |
| 51 | FUNERAL.STR (279413) | CANONHT2.MOV (268006) |  |
| 52 | CAR_1209.STR (284833) | CANONH3F.MOV (270565) |  |
| 53 | OPENINGE.MOV (295563) | PARASHOT.MOV (273948) |  |
| 54 |  | HWINDJET.MOV (279067) |  |
| 55 |  | CANONHT0.MOV (281908) |  |
| 56 |  | WH2E2.STR (284739) |  |
| 57 |  | LOSLAKE1.MOV (291219) |  |
| 58 |  | LSLMV.STR (294178) |  |
| 59 |  | CANONH1P.MOV (295066) |  |
| 60 |  | CANON.MOV (296545) |  |

Full lists with all fields: `MOVIE_ID.disc1.tsv`, `MOVIE_ID.disc2.tsv`, `MOVIE_ID.disc3.tsv`.

## 17. Scene pack sector (`batini`)

- Evidence: C. `src/battle/batini.c:1068` to `1070`: `SystemLoadFileBySector(SystemGetFileLBA(BATTTLE_SCENE) + scenePackID * 4, 0x800 * 4, ...)`.
- Base: `YAMADA.BIN` entry 7 = sector 17766, length 270336 = `BATTLE/SCENE.BIN`. 270336 / 8,192 = 33 packs of 4 sectors.
- Pack k is at sector 17766 + 4k for k = 0 to 32. The last pack starts at 17894 and the file ends at sector 17898, which is the sector of `BATTLE/BATRES.X` (entry 8 = 17898). The end of `SCENE.BIN` equals the start of `BATRES.X`: yes.

## 18. `D_800A1580` disc change screens (NEW, not in section 4.4)

- Symbol: `D_800A1580`. Values: `asm/us/dschange/data/1580.data.s:7` (values on lines 8 to 31).
- Layout: pairs of `loc`, `len`. Evidence: assembly. `asm/us/dschange/nonmatchings/dschange/DSCHANGE_WaitDiskLoop.s:11` to `27` loads entry `diskNo - 1` with `SysCdromLoadLzs`. Lines 29 to 52 take `VSync(-1)` mod 9, add 3, and load that entry with `SysCdromStartLoadLzs`.
- Entry count: 12 (the whole data file).
- Entries: 12. Start sector is the first sector of a file: 12 of 12 (disc 1: 12). Length equals the file size: 12; equals the size rounded up to 2,048: 0; other: 0. Same file at that sector on discs 1, 2 and 3: 12 of 12.
- Rule: entries 0 to 2 are `MOVIE/DISK1.LZS` to `DISK3.LZS`. Entries 3 to 11 are `MOVIE/CHANGE0.LZS` to `CHANGE8.LZS`.

| idx | sector | len bytes | file | file bytes | len equals | discs |
|---|---|---|---|---|---|---|
| 0 | 128129 | 28051 (0x6d93) | MOVIE/DISK1.LZS | 28051 | size | all |
| 1 | 128143 | 28391 (0x6ee7) | MOVIE/DISK2.LZS | 28391 | size | all |
| 2 | 128157 | 28477 (0x6f3d) | MOVIE/DISK3.LZS | 28477 | size | all |
| 3 | 128171 | 145964 (0x23a2c) | MOVIE/CHANGE0.LZS | 145964 | size | all |
| 4 | 128243 | 160255 (0x271ff) | MOVIE/CHANGE1.LZS | 160255 | size | all |
| 5 | 128322 | 112987 (0x1b95b) | MOVIE/CHANGE2.LZS | 112987 | size | all |
| 6 | 128378 | 134482 (0x20d52) | MOVIE/CHANGE3.LZS | 134482 | size | all |
| 7 | 128444 | 141402 (0x2285a) | MOVIE/CHANGE4.LZS | 141402 | size | all |
| 8 | 128514 | 192713 (0x2f0c9) | MOVIE/CHANGE5.LZS | 192713 | size | all |
| 9 | 128609 | 154508 (0x25b8c) | MOVIE/CHANGE6.LZS | 154508 | size | all |
| 10 | 128685 | 133281 (0x208a1) | MOVIE/CHANGE7.LZS | 133281 | size | all |
| 11 | 128751 | 150725 (0x24cc5) | MOVIE/CHANGE8.LZS | 150725 | size | all |

## What this settles

Each line names the claim in `docs/ASSETS.md`, then the data.

- 3.11 and 6.3 item 4, `D_800E7D50` holds the three `CAMDAT` files (inferred, weak): Yes. 9 entries, only `STAGE1/CAMDAT0.LZS` (indexes 0, 1, 8), `CAMDAT1.LZS` (2) and `CAMDAT2.LZS` (3 to 7). Sectors 17,912, 17,924, 17,934 are their first sectors. Lengths are the sizes rounded up, 9 of 9. Section 1.
- 3.11, `D_800E7D98` is the stage table (inferred): Yes. 90 entries, entry i is STAGE<ii>.LZS, 90 of 90. Section 2.
- 4.4, `D_800E8050` and `D_800E8068` two tables or one table with two bases (unknown): Neither. `D_800E8050` is inside the stage table, at entry 87 (`STAGE87.LZS`, then 88 and 89). `D_800E8068` is the first entry after the 90th stage entry and starts the model table. The C reads enemies at `D_800E8050[modelId]`, so model id k with k at least 3 reads `D_800E8068[k - 3]`. Sections 2 and 3.
- 3.10, map from model id to file (unknown): Partly. The table side is known: `D_800E8068` entries 0 to 16 are 17 named `ENEMY6` files, entries 17 to 386 are `ENEMY000` to `ENEMY369` in order (370 of 370), entries 387 and 388 repeat `ENEMY368` and `ENEMY369`. So an enemy file `ENEMY<n>` is reached by `D_800E8050[20 + n]`. The values that `modelIds` and `D_800FA9C4[].file` hold come from asm that I did not trace. Section 3.
- 3.10, the 20 named `ENEMY6` files: 16 distinct ones are in `D_800E8068` (`CLOUD` twice). `GALL`, `DEATHGIG`, `HELLMASK`, `CHAOS` are in the NEW table `D_800EEA48`, with `VINSENT`, `VINSENT2`, `VINSENT3`. Sections 3 and 6.
- 3.12 and 4.4, which files `D_800EEBB8` lists and in what order: All 318 files of `MAGIC/` once each (289 `.BIN`, 29 `.LZS`), in ascending first sector with entries 301 and 302 swapped (`SPARK.BIN`, `NIGHT.BIN`), then `SNOVA/LASBOSS3.BIN` as entry 318. 319 entries, 319 resolve. The 318 versus 319 count in 4.4 is explained by `LASBOSS3.BIN`. Section 5.
- 3.12, no loader for the `MAGIC/*.LZS` and `SNOVA/*.LZS` files; "inferred: unconfigured overlays load them": A loader and a table exist. `func_800B8B48` (battle, asm) reads `D_800E8C90[operand]` by LZS. The table has 45 entries: the 29 `MAGIC/*.LZS` files, then `SNOVA0` to `SNOVA15`. The reader is in the battle overlay. Section 4.
- 3.12, the SNOVA files (disc 3 only): `BATTLE/BATTLE.X` has one hash on all three discs (`discs` = 123 in `inventory.tsv`), so the tables on discs 1 and 2 hold the 17 disc 3 sectors. On those discs the range 126,961 to 127,999 holds no file.
- 3.14, `D_800C73E4` has room for 13 entries, `D_800C744C` holds the 11 `S` files (inferred from spacing): Confirmed. `D_800C73E4[i]` is `WM<i>.TXZ` for i = 0 to 9, A, B, C (13 of 13). `D_800C744C[i]` is `WM<i>S.TXZ` for i = 0 to 9, A (11 of 11). Lengths equal the file sizes exactly. Section 7.
- 3.16 and 6.3 item 9, `D_800C74DC` points at `WM3.BSZ` and `D_800C74C4` lists `WM0.BSZ` to `WM2.BSZ`: Confirmed on both. `D_800C74DC`, `D_800C74E0` = sector 15,618, length 103,565 = `WORLD/WM3.BSZ`. `D_800C74C4[0..2]` = `WM0.BSZ`, `WM1.BSZ`, `WM2.BSZ`, read by `WmLoadPcCharModelFile` (asm) with the model id as index. Section 9.
- 3.15 and 4.4, `D_800C74C4` and `D_800C74E4` as (inferred) terrain files: `D_800C74E4` holds terrain: `WM0.MAP` to `WM3.MAP` at 0 to 3. It also holds `WM0.EV` to `WM3.EV` (4 to 7) and `FIELD.TBL` (8). `D_800C74C4` holds the `BSZ` model files. The BOT files are in `D_800C74A4`, which section 4.4 does not list. MAP blocks are read 23 sectors (0xB800) at a time from `D_800C74E4[file]`. BOT is read 92 sectors (0x2E000) at a time from `D_800C74A4[file]`. Both use file index 0 to 3. Sections 8 and 10.
- 3.17 and 6.1, `WORLD/*.EV` and `FIELD.TBL` have no loader: Table entries for them exist (`D_800C74E4[4..8]`). I found no reader that uses those entries. Whether `FIELD.TBL` is the source of the in-overlay table `D_800BF5F0` stays open.
- 3.25, Fort Condor files tied by name only: `D_800BE7D8` = `CONDOR0.LZS`, `CONDOR1.LZS`, `CONDOR2.LZS`, `CONDOR3.LZS`, `MINI/DATA.BIN`, `CONDOR4.LZS`, `MINI/CDREND.BIN` (indexes 0 to 6, 7 of 7). Index 4 is `DATA.BIN` and index 5 is `CONDOR4.LZS`. Section 11.
- 3.25, submarine files unknown: `D_800AD330` has 10 pairs: `ASERI2.SND`, `SENSUI.SND`, `SEN013E.TIZ`, `SEN003E.TIZ`, then `INITDAT0.BIN` to `INITDAT5.BIN`. The C declares 4. Section 12.
- 3.25 and 6.3 item 11, the 12 `MINI` files "not tied to a game": All 12 are tied. 10 belong to the submarine table (`ASERI2.SND`, `SENSUI.SND`, `SEN003E.TIZ`, `SEN013E.TIZ`, `INITDAT0` to `INITDAT5`). 2 belong to Fort Condor (`DATA.BIN`, `CDREND.BIN`).
- 3.25, snowboard files tied by name only: `D_800BFD74` to `D_800BFD88` = `BGM.LZS`, `TIM.LZS`, `TMD.LZS`. `D_800B8260` to `D_800B8274` = `BGM2.LZS`, `TIM2.LZS`, `TMD2.LZS`. Sections 13 and 14.
- 3.8, the ten `YAMADA.BIN` values (unknown): All ten read and resolved. Nine lengths equal the file sizes exactly. Entry 0 has length 0. Section 15.
- 3.13, `BATTLE/CO.BIN` has no loader: Its sector is known: `YAMADA.BIN` entry 9 = sector 17,900, length 5,696. Still no loader found.
- 3.19 and 4.4, how a movie id becomes a sector, and the `MOVIE_ID.BIN` layout (unknown): 20 byte records indexed by movie id: sector, byte length, six `u16` fields (section 16). The record count is the `.MOV` and `.STR` count of that disc plus the `.BIN` and `.HTM` entries: disc 1: 51 + 3 = 54; disc 2: 52 + 9 = 61; disc 3: 23 + 7 = 30. The three file sizes are 54, 61 and 30 times 20.
- 3.19, a `.MOV` versus `.STR` difference (unknown): The record length for a `.MOV` is the file's sector count times 2,336. For a `.STR`, `.BIN` and `.HTM` it equals the byte size. 79 of 79 `.MOV` records follow the 2,336 rule. The type field is 0 for every `.MOV`, `.STR` and `.HTM` record, and 2 or 3 for every `.BIN` record.
- 6.1 and 6.3 item 11, 27 `MOVIE` files with no reader (`CHANGE*`, `DISK*`, `OVER*`, `OPENMV`, `FSHIP2*`, `LAST*`, `WHITE2`, `NULL1MIN`, `GDUMMY*`): 24 of the 27 now have a table entry: 12 in `D_800A1580` (`DISK1` to `DISK3`, `CHANGE0` to `CHANGE8`) and 12 in `MOVIE_ID.BIN` (`OPENMV`, `FSHIP2`, `FSHIP2N`, `WHITE2`, `LAST4_2`, `LAST4_3`, `LASTMAP`, `GDUMMY0` to `GDUMMY4`). 3 have none: `MOVIE/NULL1MIN.DAT`, `MOVIE/OVER.LZS`, `MOVIE/OVER2.SND`.
- 4.4, scene pack sector (computed): Base is `YAMADA.BIN` entry 7 = sector 17,766. `SCENE.BIN` is 270,336 bytes = 33 packs of 4 sectors. The file ends at sector 17,898, which is `BATRES.X`. Section 17.
- 4.3, sector constants are the same on every disc outside `MOVIE`: Holds for all 945 table entries read here (the ten `YAMADA.BIN` entries included): 928 name the same file on all three discs. The other 17 name a file that exists on disc 3 only. No entry names different files on different discs.
- Length unit: The battle tables (`D_800E7D50`, `D_800E7D98`, `D_800E8068`, `D_800E8C90`, `D_800EEBB8`, `D_800EEA48`) store the file size rounded up to 2,048, with 0 exact matches in 859 entries. The world, minigame, `YAMADA.BIN`, dschange and `MOVIE_ID.BIN` (non-MOV) tables store the exact byte size.

File coverage by the 18 tables and the sections above (files of the directory that appear in some table):

| Directory | Files | Not in any table |
|---|---|---|
| `STAGE1/` | 53 | 0 |
| `STAGE2/` | 40 | 0 |
| `ENEMY1/` | 60 | 0 |
| `ENEMY2/` | 60 | 0 |
| `ENEMY3/` | 60 | 0 |
| `ENEMY4/` | 60 | 0 |
| `ENEMY5/` | 60 | 0 |
| `ENEMY6/` | 93 | 3: `ENEMY6/FAN2.SND`, `ENEMY6/OVER2.SND`, `ENEMY6/SEFFECT.LZS` |
| `MAGIC/` | 318 | 0 |
| `SNOVA/` | 17 | 0 |
| `WORLD/` | 43 | 2: `WORLD/WM.PRE`, `WORLD/WORLD.BIN` |

## Not resolved

- `modelIds[3]` and `D_800FA9C4[n].file` values: the code that fills them (`BattleParseEnemyModels`, `BattleSelectPlayerModelFiles`, `func_800B3FFC`) is asm and I did not trace it. The table side is settled; which id selects which entry is not. Whether an enemy id below 3 can occur is unknown.
- `D_800E8068` entries 387 and 388 repeat `ENEMY368.LZS` and `ENEMY369.LZS`. No reason found. No reader seen for them.
- `D_800FA6D0`, the index into `D_800E7D50` (9 entries): the value comes from asm outside what I read.
- `D_800EEBB8`: 35 of the 319 ids occur in none of the seven C id arrays. They are the 29 `.LZS` entries, `ODIN1.BIN` (253), `LASBOSS2.BIN` (293), `GRAVIGA2.BIN` (26), `NANNTOKA.BIN` (82), `SEALD.BIN` (149), `SNOVA/LASBOSS3.BIN` (318). Index 26 is used by a fixed index at `battle2.c:1963`. I found no reader for the others.
- `D_800E8C90` index source: the halfword at offset 0x10 of the record in `func_800B8B48`. Which scripts or overlays emit it is unknown.
- `D_800EEA48` index source on the path at `BattleExecuteUnitAnimScript.s:5369`.
- `D_800C74E4[4..8]` (`WM0.EV` to `WM3.EV`, `FIELD.TBL`): no reader found. Only `WmStartLoadingMapFileBlock` references the table base, with a file selector whose range I did not check.
- `D_800BE7D8[6]` (`MINI/CDREND.BIN`): no caller found. `D_800BE7D8[3]` (`CONDOR3.LZS`) is reached from asm only.
- `D_800AD350` index source in `func_800A16BC` (submarine `INITDAT0` to `INITDAT5`): not traced.
- The 17 values that are file starts on disc 3 only (`D_800E8C90[29..44]`, `D_800EEBB8[318]`): not a file start and inside no file on discs 1 and 2. Whether any code path reads them on those discs is unknown.
- `MOVIE_ID.BIN` field 0x0A (0, 8 or 40) and the exact role of fields 0x0C and 0x0E for type 0 (volume is my reading of the call to `func_80033C20`, which calls `CdMix`). The source of the movie id that the field scripts pass: not traced.
- Files in the checked directories with no table entry: `MOVIE/NULL1MIN.DAT`, `MOVIE/OVER.LZS`, `MOVIE/OVER2.SND`, `ENEMY6/FAN2.SND`, `ENEMY6/OVER2.SND`. `ENEMY6/SEFFECT.LZS` and `WORLD/WM.PRE` are read through C constants (sections 3.12 and 3.14 of the doc).

## Not checked

- Nothing was run: no build, no emulator, no native build, no docker, no network. Code and assembly were read, not executed. The only disc reads are the byte check and the two extra `MOVIE_ID.BIN` extracts.
- Only `asm/us/**/data/*.s` was scanned for tables. The 289 `MAGIC/*.BIN` overlays, the `FIELD` and `MENU` overlays that are not split, and the `.BIN` files on disc were not searched for embedded sector tables.
- Single sector literals with no length (the 14 `ch_init.c` literals, `LBA_*` constants) were not re-checked. `docs/ASSETS.md` 4.3 covers them.
- The asm readers were read for the address arithmetic only. Index ranges at the call sites were not traced, except where the report quotes a bound (`func_800A16BC` below 6, `DSCHANGE_WaitDiskLoop` modulo 9).
- The `MOVIE_ID.BIN` type values were read from the asm branches (`slti` and `beq` on `D_80095DC4`). I did not run a movie.
- The byte check read each entry from the lowest numbered disc that holds the file (disc 1, or disc 3 for the 17 disc 3 only values). Copies on the other discs were not re-hashed; the inventory hash covers them. The `YAMADA.BIN` copies on discs 2 and 3 are covered the same way (one hash for all three discs in the inventory).
- The names in the C comments of `battle2.c` were used as a cross-check and they come from earlier work in the tree. They are not independent of the project.
- `sectors.tsv` itself was taken as given. `docs/ASSETS.md` 4.3 records its checks (10,131 of 10,131 against the inventory, 600 of 600 file reads).

## Files

The scripts and lists of the pass (not in this repository):

- `lib.py`: `sectors.tsv` lookup, file containment test, asm word reader, `classify`.
- `analyze.py`: reads the 17 `asm` tables, writes one TSV per table and `results.json`.
- `movie_yamada.py`, `extract_movie_id.py`: `YAMADA.BIN` and the three `MOVIE_ID.BIN` files.
- `scan_all.py`, `scan_all.txt`: pair scan of all `asm/us` data files.
- `verify_bytes.py`: reads the file bytes at each table sector from the disc images and compares SHA-1 with the inventory.
- `build_report.py`: writes this report.
- TSVs: `D_800E7D50.tsv`, `D_800E7D98.tsv`, `D_800E8068.tsv`, `D_800E8C90.tsv`, `D_800EEBB8.tsv`, `D_800EEA48.tsv`, `D_800C73E4.tsv`, `D_800C744C.tsv`, `D_800C74A4.tsv`, `D_800C74C4.tsv`, `D_800C74DC.tsv`, `D_800C74E4.tsv`, `D_800BE7D8.tsv`, `D_800AD330.tsv`, `D_800BFD74.tsv`, `D_800B8260.tsv`, `D_800A1580.tsv`, `YAMADA.tsv`, `MOVIE_ID.disc1.tsv`, `MOVIE_ID.disc2.tsv`, `MOVIE_ID.disc3.tsv`.
