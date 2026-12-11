# FF7 decomp: subsystem map

First version. Written 2026-10-13 from the tree at `main` = `a17044d`. `src/` is
the same at `a0cb891`.

Purpose: tell a Rust programmer which code belongs to which subsystem, where each
subsystem starts, what it loops on, what state it keeps, and what it calls.

## How to read this file

- Every identifier and path in backticks is in the tree. Paths are relative to
  the repository root. A name with `NN`, `XX`, `*` or `<Name>` in it stands
  for a family of functions with that prefix.
- "asm" means the function is an `INCLUDE_ASM(...)` line. Its body is assembly and
  was not read for this map. Its job is then taken from its name, its callers and
  source comments.
- "inferred" means a conclusion from a body, a name, a comment or an address match.
  It is a guess with evidence. Check it before you build on it.
- "unknown" means the source read for this map does not say.
- Sources read: `src/`, `include/`, `config/us.yaml`, `config/symbols.*.txt`,
  `CMakeLists.txt`, `docs/`. Nothing under `asm/`, `build/`, `expected/` or `disks/`
  was read. No build was run.
- Function counts are a regex scan of `src/` (section 4). They are close, and they
  are a scan, so treat them as approximate.

Memory layout facts used through the whole file:

| Address | Use |
|---|---|
| `0x80010000` | `main` executable (`SCUS_941.63`). Resident for the whole run. |
| `0x800A0000` | The one "mode" overlay: field, battle, world, a minigame, `ENDING.X`, `DSCHANGE.X`, `BROM.X`. One at a time. |
| `0x80180000` | Staging buffer. A gzip-packed overlay is read here, then unpacked to `0x800A0000`. |
| `0x801B0000` | Shared buffer. At boot: kernel data files and `SOUND/EFFECT.ALL`. Then the staging buffer for `BATTLE.X`, the link address of `BATINI.X`, `BATRES.X` and every `MAGIC/*.BIN`, and the LZS load buffer for battle models. One user at a time. |
| `0x801C0000` | Preload buffer. During a battle the kernel reads `FIELD.BIN` or `WORLD.BIN` here so the return is fast. Battle scene packs and the boot window texture also pass through here. |
| `0x800F0000`, `0x801BC800` | `SOUND/INSTR.ALL` and `SOUND/INSTR.DAT` at boot (`AkaoInit`). |
| `0x801D0000` | The one menu overlay (`MENU/*.MNU`). Address is held in `D_80062DEC`. |
| `0x1F800000` | PS1 scratchpad. Battle maps `g_CurrentAction` there. |

Files are loaded by disc sector. `Yamada {s32 loc; s32 len;}` (`include/game.h`) is a
sector plus a byte length. Known sectors are in `enum Lba` (`include/game.h`,
37 entries with the file name in a comment). No code opens a file by name, except
`\MINT\DISKINFO.CNF;1` and `\MINT\MOVIE_ID.BIN;1`.

---

## 1. Overview table

Every entry of `config/us.yaml` as of 03:00 on 2026-10-13 (41; 16 MAGIC files
were added after this table was written). `.dec` in the disc path marks a file that is
gzip-packed on the disc and unpacked before the split. Source paths are under `src/`.

| Name | Disc file | `vram_start` | Source folder and C files | Role |
|---|---|---|---|---|
| `main` | `SCUS_941.63` | `0x80010000` | `main/`: `110B8.c`, `swirl.c`, `144D8.c`, `btlinit.c`, `btlrand.c`, `14C70.c`, `15B44.c`, `unzip.c`, `17238.c`, `1C0EC.c`, `input.c`, `1CDA4.c`, `1F6B4.c`, `menutable.c`, `26B70.c`, `akao_init.c`, `akao.c`, `cd.c`, `lzss.s` (hand assembly), `34F3C.c`, `48F60.c` (data), `ovl.c` (data). PSX SDK libraries are linked as assembly segments. | Kernel: boot, mode switch, CD, decompression, input, sound driver, menu drawing, save map, stats. |
| `batini` | `BATTLE/BATINI.X.dec` | `0x801B0000` | `battle/batini.c` | Battle setup: scene data, units, formation, party, ATB. |
| `batres` | `BATTLE/BATRES.X.dec` | `0x801B0000` | `battle/batres.c` | Battle results: EXP, level growth, write back to the save map. |
| `battle` | `BATTLE/BATTLE.X.dec` | `0x800A0000` | `battle/`: `battle.c`, `battle1.c`, `battle2.c`, `battle3.c` | Battle engine. |
| `brom` | `BATTLE/BROM.X.dec` | `0x800A0000` | `brom/brom.c` | Debug battle scene picker (`ScenePickerInit`, `ScenePickerMain`). |
| `dschange` | `FIELD/DSCHANGE.X` | `0x800A0000` | `dschange/dschange.c` | Disc change wait (`DSCHANGE_WaitDiskLoop`). Also `func_800A0C58`, called on game over (role inferred). Both asm. |
| `ending` | `FIELD/ENDING.X` | `0x800A0000` | `ending/ending.c` | `ENDING_SceaLoop` at boot, `ENDING_Loop(0)` before the title, `ENDING_Loop(1)` for the ending. |
| `field` | `FIELD/FIELD.BIN.dec` | `0x800A0000` | `field/`: `field_main.c`, `field_loop.c`, `field_bg.c`, `field_entity.c`, `field_camera.c`, `field_rain.c`, `field_battle.c`, `field_arrow.c`, `field_model.c`, `field_kawai_char_model.c`, `field_event.c`, `field_opcodes.c`, `field_dialog.c`, `field_debug.c`, `field_fileInfo.c` (data), `field_rand.c` (data) | Field engine. |
| `bginmenu` | `MENU/BGINMENU.MNU` | `0x801D0000` | `menu/bginmenu.c` | Party select screen plus three service calls. |
| `cnfgmenu` | `MENU/CNFGMENU.MNU` | `0x801D0000` | `menu/cnfgmenu.c` | Config menu. |
| `savemenu` | `MENU/SAVEMENU.MNU` | `0x801D0000` | `menu/savemenu.c`, `menu/title.c` | Save and load, memory card, title screen. |
| `itemmenu` | `MENU/ITEMMENU.MNU` | `0x801D0000` | `menu/itemmenu.c` | Item menu plus materia service calls. |
| `chngmenu` | `MENU/CHNGMENU.MNU` | `0x801D0000` | `menu/chngmenu.c` | Small party-menu page (role inferred: "Order"). |
| `eqipmenu` | `MENU/EQIPMENU.MNU` | `0x801D0000` | `menu/eqipmenu.c` | Equip and Materia pages. |
| `formmenu` | `MENU/FORMMENU.MNU` | `0x801D0000` | `menu/formmenu.c` | Party formation (PHS) and the scripted party select. |
| `limtmenu` | `MENU/LIMTMENU.MNU` | `0x801D0000` | `menu/limtmenu.c` | Limit page. |
| `mgicmenu` | `MENU/MGICMENU.MNU` | `0x801D0000` | `menu/mgicmenu.c` | Magic page. |
| `namemenu` | `MENU/NAMEMENU.MNU` | `0x801D0000` | `menu/namemenu.c`, `menu/namemenu2.c` | Character name entry. |
| `patymenu` | `MENU/PATYMENU.MNU` | `0x801D0000` | `menu/patymenu.c` | Party-menu page (role unknown; id 11 `YAMA_PATYMENU`). |
| `shopmenu` | `MENU/SHOPMENU.MNU` | `0x801D0000` | `menu/shopmenu.c` | Shop. |
| `statmenu` | `MENU/STATMENU.MNU` | `0x801D0000` | `menu/statmenu.c` | Status page. |
| `snobo` | `MINI/SNOBO.BIN.dec` | `0x800A0000` | `mini/snobo/snobo.c` | Snowboard minigame 1 (`GAMESTATE_SNOWBOARD1`). |
| `snobo2` | `MINI/SNOBO2.BIN.dec` | `0x800A0000` | `mini/snobo2/snobo2.c` | Snowboard minigame 2 (`GAMESTATE_SNOWBOARD2`). |
| `submar` | `MINI/SUBMAR.BIN.dec` | `0x800A0000` | `mini/submar/submar.c` | Submarine minigame (`GAMESTATE_SUBMARIME`). |
| `world` | `WORLD/WORLD.BIN.dec` | `0x800A0000` | `world/world.c`, `world/world2.c` | World map. |
| `chocobo` | `MINI/CHOCOBO.BIN.dec` | `0x800A0000` | `mini/chocobo/`: `chocobo.c`, `ch_init.c`, `ch_track.c`, `ch_racer.c`, `ch_camera.c`, `ch_angle.c`, `ch_hud.c`, `ch_bet.c`, `chocobo_model.c`, `ch_data.c` | Chocobo race. |
| `jet` | `MINI/JET.BIN.dec` | `0x800A0000` | `mini/jet/`: `jet.c`, `jet_object.c`, `jet_collide.c`, `jet_model.c`, `jet_buffer.c`, `jet_node.c`, `jet_gte.s` (hand assembly) | "Jet" minigame (`GAMESTATE_JET`). Returns a score. |
| `condor` | `MINI/CONDOR.BIN.dec` | `0x800A0000` | `mini/condor/condor.c` | Fort Condor minigame (`GAMESTATE_FORTCONDOR`). |
| `highway` | `MINI/HIGHWAY.BIN.dec` | `0x800A0000` | `mini/highway/`: `highway.c`, `highway_node.c`, `highway_track.c`, `highway_rider.c`, `highway_collide.c`, `highway_race.c`, `highway_hud.c`, `highway_draw.c`, `highway_object.c`, `highway_model.c`, `highway_model_gte.c`, `highway_model2.c` | Highway minigame (`GAMESTATE_HIGHWAY`). |
| `barrier` | `MAGIC/BARRIER.BIN` | `0x801B0000` | `magic/barrier.c` | Effect `MAGIC_Barrier`. |
| `brizad` | `MAGIC/BRIZAD.BIN` | `0x801B0000` | `magic/brizad.c` | Effect `MAGIC_Brizad`. |
| `lv5deth` | `MAGIC/LV5DETH.BIN` | `0x801B0000` | `magic/lv5deth.c` | Effect `MAGIC_Lv5Death`. |
| `thunder` | `MAGIC/THUNDER.BIN` | `0x801B0000` | `magic/thunder.c` | Effect `MAGIC_Thunder` ("Bolt" in the `us.yaml` comment). |
| `mabaria` | `MAGIC/MABARIA.BIN` | `0x801B0000` | `magic/mabaria.c` | Effect `MAGIC_MBarrier`. |
| `refrec` | `MAGIC/REFREC.BIN` | `0x801B0000` | `magic/refrec.c` | Effect `MAGIC_Refrec` ("Reflect"). |
| `fire` | `MAGIC/FIRE.BIN` | `0x801B0000` | `magic/fire.c` | Effect `MAGIC_Fire`. |
| `faira` | `MAGIC/FAIRA.BIN` | `0x801B0000` | `magic/faira.c` | Effect `MAGIC_Faira` ("Fire2"). |
| `brizara` | `MAGIC/BRIZARA.BIN` | `0x801B0000` | `magic/brizara.c` | Effect `MAGIC_Brizara` ("Ice2"). |
| `choco0` | `MAGIC/CHOCO0.BIN` | `0x801B0000` | `magic/choco0.c`, `magic/choco0_frames.c` | Summon effect `MAGIC_Choco0` ("Choco/Mog"). |
| `thundera` | `MAGIC/THUNDERA.BIN` | `0x801B0000` | `magic/thundera.c` | Effect `MAGIC_Thundera` ("Bolt2"). |
| `sennkoku` | `MAGIC/SENNKOKU.BIN` | `0x801B0000` | `magic/sennkoku.c` | Effects `MAGIC_DeathSentence` and `MAGIC_Roulette`. |

Not configured: 277 more files in `MAGIC/` and `SNOVA/LASBOSS3.BIN` (Disc 3). Source:
`docs/DISC_INVENTORY.md` and the port readiness report of 2026-10-13 (since removed).

---

## 2. Subsystems

### 2.1 Kernel and system code (`src/main`)

13,317 lines of C in 21 files. `akao.c` is 5,110 of them (section 2.8).
Private header: `src/main/main_private.h`. Shared types: `include/game.h`.

#### Files

| File | Content |
|---|---|
| `110B8.c` | `main`, the mode switch, `VSyncCallbackFunc`, `HandleField`, new game and save-map-to-mode init, the screen fade code ("Start of field_fade.c" comment at line 646). |
| `swirl.c` | Battle transition: `SysBattleSwirlInit`, `SysBattleSwirlUpdate`, `SysBattleSwirlRender`. |
| `144D8.c` | Kernel file table `D_80048D84`, battle overlay loader `func_800146A4`, kernel section unpack `func_80014750`, window texture load `func_80014804`. |
| `btlinit.c` | Boot kernel load `func_800148B4`, new game party `func_80014934`, `SysLoadUncompressImg`, `SysMemCopy32`, bit helpers. |
| `btlrand.c` | Random number table: `SysGetRandomByteFromTable`, `SysGetRandomByteRange`, `SysRandomTwoBytes`, `SysInitRndTablePos`, `SysIncSeedForRandom`. Table `g_KernRndTable[256]`. |
| `14C70.c` | Kernel text: `SysGetKernTextPtr`, `SysKernGetString`, `SysGetKernBattleTextById`, `SysExpandBattleString`. |
| `15B44.c` | Gzip section packs: `SysGzipBinDecompress`, `SysGzipPackDecompressById`, and four helpers. |
| `unzip.c` | `Unzip(u8* src, u8* dst)`: inflate, with a bump allocator `inflate_malloc`. |
| `17238.c` | Character stats from equipment and materia. 68 C functions, 10 asm. |
| `1C0EC.c` | Two asm functions: `SysSortMagicInUnitStructure`, `func_8001C3CC`. |
| `input.c` | Pads and the tutorial input player. |
| `1CDA4.c` | Menu windows, cursor, avatar, dialog text drawing. |
| `1F6B4.c` | Menu overlay loader, `Handle*` menu calls, party menu shell, inventory and party helpers, battle result screen. |
| `menutable.c` | Cursor tables: `SysMenuSetCursorMovement`, `SysMenuHandleButtons`. |
| `26B70.c` | Menu text, digits, bars, scrollbars, textured rectangles. |
| `akao_init.c`, `akao.c` | Sound driver (section 2.8). |
| `cd.c` | CD state machine, blocking and async loads, LZS, disc number, `SysSavemapReset`. |
| `lzss.s` | Streaming LZS extractor in hand assembly. |
| `34F3C.c` | Movie playback. |
| `48F60.c` | Data: menu overlay file table `D_80048F60[17]`, table `D_80048FE8[15]` (purpose unknown). |
| `ovl.c` | Data: party menu dispatch tables `D_800493A8[21]`, `D_800493FC[21]`, and menu data tables. |

#### CD-ROM and file loading (`cd.c`, `144D8.c`)

- Model: a request sets a state. A caller then polls `u32 SystemCdromReadChain(void)`
  until it returns 0. The state is `D_80071A60`, of `enum CdOp` (`CDOP_IDLE`,
  `CDOP_SEEK`, `CDOP_READ`, `CDOP_MOVIE_PLAY`, `CDOP_LZS_READ`, `CDOP_CALLBACK`,
  `CDOP_COMPLETE`, `CDOP_PAUSE` and others; 21 values). Handlers are in the table
  `cd_op_handlers`.
- Async raw read: `SystemLoadFileBySector(sectorNo, size, dst, cb)`.
- Async LZS read and unpack: `SysCdromStartLoadLzs(sector, size, dst, cb)`.
- Blocking forms: `SysCdromLoadFile`, `SysCdromLoadLzs`.
- Wait with a per-step callback: `SystemCdWaitCallback(cb)` (`144D8.c`).
- Others: `SysCdromInit`, `func_80033DAC` (seek), `SystemCdromAbortLoading`,
  `func_80033BE0` (abort and reset; called before every return to the title),
  `func_80034150` (drive recovery, inferred), `ReadDiskNo` and `SYS_GetDiskNo`
  (read `\MINT\DISKINFO.CNF;1`).
- State: `D_800698F0[0x4800]` disc buffer, `D_80071A64` disc number, `D_80071A68`
  `CdlLOC`, `D_80071A6C` sector count, `D_80071A80` destination, `D_80071A84` callback.
- Kernel file table: `static Yamada D_80048D84[YAMADA_FILE_NUM]` in `144D8.c`, indexed
  by `enum YamadaFile` (`include/game.h`): `INIT_YAMADA`, `INIT_WINDOW`, `INIT_KERNEL`,
  `BATTLE_BROM`, `BATTLE_TITLE`, `BATTLE_BATTLE`, `BATTLE_BATINI`, `BATTTLE_SCENE`
  (spelled so), `BATTLE_BATRES`, `BATTLE_CO`. The values in the source are
  placeholders. `func_80014610` replaces them at boot with the content of
  `INIT/YAMADA.BIN` (`LBA_INIT_YAMADA`). Accessors: `SystemGetFileLBA(fileNo)`,
  `func_80014578(fileNo, dst, cb)`.
- Other file tables in `main`: `yama_*` statics at the top of `110B8.c` (sound banks,
  `FIELD.BIN`, `WORLD.BIN`, `DSCHANGE.X`, `ENDING.X`, the seven minigames) and
  `D_80048F60[17]` (menus).

#### Decompression

Two formats.

1. Gzip. `SysGzipBinDecompress(GzHeader* src, u8* dst)` unpacks a code overlay.
   Kernel data files are packs of sections with a 6 byte header (zipped size,
   unzipped size, type): `SysGzipSetDataBlock`, `SysGzipGetType`, `SysGzipGetSize`,
   `SysGzipPackDecompressNextBlock`, `SysGzipPackDecompressById(src, dst, type)`.
   All call `Unzip` (`unzip.c`).
2. LZS. `SystemLzsDecompress(u8* src, u8* dst)` in `cd.c`: a 4 byte length header,
   then LZSS with a 4096 byte window, match length up to 18, threshold 2. The
   streaming form used during CD reads is `lzss.s`: `SysCdromGetPackPointer`,
   `SysCdromSetLzsExtract`, `SysCdromLzsExtract`, `func_80034D5C`, state at
   `D_80034CF0`.

#### Memory

- No general heap allocator was found in `src/main`. Buffers are fixed addresses
  (table at the top of this file). `main` calls `SetMem(8)` first.
- `inflate_malloc` in `unzip.c` is a bump allocator private to `Unzip`.
- Copy helper: `SysMemCopy32` (`btlinit.c`).

#### Kernel data (`144D8.c`, `btlinit.c`, `14C70.c`)

- `func_800148B4` (boot) runs in this order: `func_800148A0()`, sets
  `g_CurrentAction = 0x1F800000`, `func_80014610()` (file table from
  `INIT/YAMADA.BIN`), `func_80014C70()`, loads file 1 (`INIT_WINDOW`) to `0x801B0000`
  with the callback `func_80014804`, loads file 2 (`INIT_KERNEL`) to `0x801B0000`
  with the callback `func_80014750`.
- `func_80014750` unpacks the kernel sections. Section types 0 to 8 go to the
  destinations in `D_80048DD4[]`: `D_800707C4`, `0x800708C4`, `0x80082268`,
  `0x8009C738`, `D_800722CC`, `g_WeaponTable`, `g_ArmorTable`, `g_AccessoryTable`,
  `g_MateriaData`. Section type 9 goes to the buffer that `func_80014C80(size)`
  returns (kernel text, inferred). Type `0xFFFF` ends the pack.
- `func_80014804` handles `INIT_WINDOW`: section 0 is a TIM, unpacked to `0x801C0000`
  and sent to VRAM by `SysLoadUncompressImg`. Section 1 goes to `D_80063048`.
- `func_80014934` fills `Savemap.party` from the kernel init section for a new game.
- Record types in `include/game.h`: `WeaponRecord`, `ArmorRecord`, `AccessoryRecord`,
  `MateriaData`, `AttackData`, `BattleCommandData`.
- Text: `KernelID` and `KernelTextBlockID` enums in `main_private.h`. Buffers
  `g_KernelTextBuffer`, `g_KernelTextBlockOffsets`. `14C70.c` includes
  `../battle/battle.h` and reads battle globals for battle strings.
- asm in this area: `SysDecompKernStringWithF9`, `func_800155B0`, `func_80015668`,
  `func_800159B0`, `SysGetLimitCmdId`.

#### Save map

- `SaveWork Savemap` (address `0x8009C6E4`, size `0x10F4`), `SaveHeader`,
  `SavePartyMember` (size `0x84`): `include/game.h`.
- Script variables are `Savemap.memory_bank_1` to `memory_bank_5`. The mode switch
  reads and writes fixed bytes of `memory_bank_1` (disc number at `[768]`, battle
  counters at `[24..27]`, minigame results at `[354..355]` and `[862..863]`).
- `SysSavemapReset` is in `cd.c`. `SysInitNewGame` is in `110B8.c`: it sets
  `Savemap.current_module = 1` and `Savemap.current_location_id = 0x74`.
- Checksum and memory card code is in the menu overlay: `SaveCalcChecksum`,
  `LoadSaveFile`, `WriteSaveFile` in `src/menu/savemenu.c`.
- `VSyncCallbackFunc` advances `Savemap.time` and the countdown timer, unless
  `D_80062D98` or `g_SavemapBusy` is set.

#### Character stats, inventory, party (`17238.c`, `1F6B4.c`)

- `SysInitPlayerStatFromEquip(charId)`, `SysInitPlayerStatFromMateria(charId)`,
  `SysCalcTotalLureGilPreempVal`, `SysGiveApToEquippedMateria`, the `SysAddPair*` and
  `SysAddMateria*` families.
- Output: `ActiveCharacterData g_ActiveCharacters[9]` (size `0x440` each).
- Inventory: `SysMenuAddItem`, `SysMenuRemoveItem`, `SysMenuSearchItem`,
  `SysMenuAddMateria`. Gold and HP/MP helpers: `SystemMenuAddPartyGold` and others.
- Battle and the menus both call these.

#### Pad input (`input.c`)

- `InputInit`, `InputReadPad0Raw`, `InputReadPadsRaw` (pad 0 in the low 16 bits, pad 1
  in the high 16), `InputReadPads` (applies `Savemap.button_config`).
- `InputUpdateKeyStates`: once per frame. Fills `g_Pad0Keys`, `g_Pad0KeysPressed`,
  `g_Pad0KeysRepeat`. Repeat starts after 20 frames, then every 4.
- `InputUpdateBattleKeyStates`: the battle form.
- Tutorial player: `TutorialInit`, `TutorialDoNextEvent`. It can replace pad 0.
- `enum PadButtons` in `include/game.h`. Buffers `s_PadBuffers[2][34]`.

#### Menu drawing primitives (`26B70.c`, `1CDA4.c`, `menutable.c`)

Field dialogs, the battle menu, the world map and every menu overlay draw through
these.

- Setup: `SysMenuSetPoly`, `SysMenuSetOtag`, `SysMenuSetDrawMode`, `SysMenuSetDrawenv`.
- Text: `SysGetSingleStringWidth`, `SysMenuDrawSingleLetter`, `SysMenuDrawString`,
  `SysMenuDrawSingleFontLetter`, `SysMenuDraw8widthFont`. Digits (asm):
  `SysMenuDrawDigitsWithoutLeadingZeroes`, `SysMenuDrawDigitsWithLeadingZeroes`.
- Widgets: `SysMenuDrawHpMpBar`, `MENU_OutlineRect`, `SysMenuDrawScrollbar*`,
  `SysMenuDrawProgressBar`, `SysMenuDrawTexturedRect`, `SysMenuDrawAvatar`,
  `SysMenuDrawWindow(MenuRect*)`, `SysMenuSetWindowRect`, `SysMenuDrawCursor`,
  `MENU_SetWindowColors`.
- Dialog: `SysMenuDrawDialogString`; asm `SysMenuDrawDialogTimer` and
  `SystemMenuDrawDialog`. Field calls `SystemMenuDrawDialog(g_WindowData, 4, ot, buffer)`.
- Cursor tables: `SysMenuSetCursorMovement(MenuTable*, ...)`,
  `SysMenuHandleButtons(MenuTable*)`.
- Types in `include/game.h`: `MenuTable` (size `0x12`), `MenuScrollbar`, `MenuHpMpBar`,
  `MenuRect`, the `Gpu` union, `g_PolyPtr`, `g_CurrentOT`.

#### Movie playback (`34F3C.c`)

- `SysMovieLoadMovieSettings` reads `\MINT\MOVIE_ID.BIN;1` into `D_8009A1F4`.
- `SysMoviePlay(void* ptr, s16)` is asm. `CdOpMoviePlay` (a CD state handler) is asm.
  `func_800354CC` is asm.
- C: `CdOpMovieBuffer` (a CD state handler), `SysMovieAbortPlay`, `func_80035DC8`,
  `func_80035F14`, `func_80036038`,
  `func_80036100`, `func_80036190`. State `MovieDecEnv D_80095D88`. Uses libpress
  (`DecDCTvlc`, `DecDCTout`) and `StGetNext`.
- `func_80036244(void* anim, u16 frame)` is in this file and is an animation frame
  lookup (inferred from its body), outside the movie code.
- `func_80036190` and `func_80036244` are assembly on PS1 and have a C body under
  `NON_MATCHINGS`.

#### Screen fade (`110B8.c` from line 646)

`SysFadeSetDrawMode`, `SysFadeInitPoly`, `SysFadeCopyScreen`, `SysFadeStepsDec`,
`SysFadeStepsInc`, `SysFadeColorInterpolate`, `SysFadeBgUpdate`, `SysBgFadeRender`.
asm: `SysFadeSetPolyMonochrome`, `SysFadeSetPolyRgbGradual`, `SysFadeSetPolyRgbDirect`,
`SysFadeSetPolyRgbInterpolate`, `SysFadeUpdate`.

#### Main loop and mode switch

`void main(void)` at `src/main/110B8.c:291`. Section 3 has the full walk.

Key state:

| Symbol | Type and place | Use |
|---|---|---|
| `g_GameState` | `volatile s16`; values `enum GameState` in `include/game.h` | Mode to run next. |
| `g_PrevGameState` | same | Mode that ran last. |
| `g_FieldState` | `FieldState` (size `0x134`), `include/game.h` | `.eventCmd` (`enum FieldEventCmd`) and `.eventCmdParam` carry requests from the field script to `main`. |
| `D_80095DD4` | word | Selects the VSync callback body: 0 none, 1 `SysBgFadeRender`, 2 `func_800D8D78` (battle), 3 `SysBattleSwirlRender`, 4 `SysMenuDrawBattleResult`. |
| `D_800707BC` | struct with `.sceneId`, `.mode` | Battle request and result flags. |
| `D_80071E28`, `D_800730CC`, `D_80095DDC` | words | World map exit action, field id, battle flags. Passed to `WORLD_Main`. |
| `D_800722C8`, `D_80071744`, `D_80095DD8` | pointer, sector, length | Preload request used by `func_80014540` during battle. |

Calls out: `main` calls the entry of every overlay. Nothing in an overlay calls
`main()` back; overlays return.

---

### 2.2 Field (`src/field`)

15,975 lines, 423 C functions, all named. 20 asm functions are left: 16 in
`field_kawai_char_model.c`, 3 in `field_model.c`, 1 in `field_debug.c`.
`field_opcodes.c` is 7,311 lines.

#### Entry points

| Function | File | Use |
|---|---|---|
| `FIELD_Init()` | `field_opcodes.c:5724` | Syncs the party from the save map to bank 2 (`PartyCompare`, `PartyRemove`, `PartyAdd`). Called by `HandleField` and after every menu. |
| `FIELD_Main()` | `field_main.c:111` | Outer loop: one pass per map. Returns to `main` when the mode changes. |
| `s32 FieldMainLoop(void)` | `field_loop.c:54` | Per-frame loop for one map. Returns when a map change or mode change is requested. |

`HandleField` (`110B8.c:195`) loads `FIELD/FIELD.BIN` (`yama_field_field`) to
`0x80180000`, unpacks it to `0x800A0000`, then calls `FIELD_Init` and `FIELD_Main`.
It skips the load on return from a menu. After a battle it unpacks the copy that was
preloaded at `0x801C0000`.

#### Map load (in `FIELD_Main`)

1. `FieldLoadMimDatFiles()`: LZS loads from `g_FieldFileInfo[map * 6 + 0..5]`. The six
   values are sector and size for the map's DAT, MIM and BSX files. The table
   `g_FieldFileInfo[787 * 6]` is in `field_fileInfo.c`; comments give the map names
   ("0, FIELD/DUMMY", "1, FIELD/WM0").
2. Pointers are set into the DAT through `FieldDatHeader` (`FIELD_DAT_HEADER`,
   `FIELD_DAT` = `0x80115000`): scripts, walkmesh, tilemap, camera, triggers,
   encounters, model loader.
3. `FieldEventInit(&g_FieldState, g_FieldEntity, *D_8007EB64)`,
   `FieldEntityBgTriggerInit`, `FieldEnablePartyModels`, `FieldArrowsInit`,
   `FieldLoadMimToVram(0, FIELD_TEXTURE_BUFFER)`.
4. After a battle: AKAO state restore.
5. `FieldMainLoop()`.

#### Per-frame order (`FieldMainLoop`)

`FieldCameraAssign`, `FieldButtonsUpdate`, `FieldEventUpdate(&renderData->otUi)`,
`FieldBGScrollInit`, `FieldBGScrollUpdate`, `FieldBGShakeUpdate` (twice),
`FieldBGUpdateDrawenv`, `PreloadNextFieldMap`, the event command checks (mode
switch), `FieldEntityMovementUpdate(g_FieldKeyState)`, `FieldEntityLineInteract`,
`FieldEntityCheckTalk`, `AddBackgroundToRender`, `HandleKawaiDataInModel`,
`FieldRainUpdate`, `FieldRainAddToRender`, `FieldArrowsAddToRender`, `SysFadeUpdate`,
`VSync(2)` (`VSync(3)` during a movie), `PutDispEnv`, `PutDrawEnv`,
`FieldUpdateMovieStream`, `DrawOTag`.

`VSync(2)` waits two vertical blanks, so the PS1 field rate is 30 frames per second
(inferred from the call; the native run reports 60 fps). Soft reset is
START+SELECT+L1+L2+R1+R2; it sets `EVTCMD_TITLE_SCREEN`.

#### Script interpreter (`field_event.c`, `field_opcodes.c`)

- `FieldEventInit` checks versions (`eventDataVersion` 2, `eventVersion` 5; else
  `SystemError('K', n)`), then `FieldEventRunInit` (static) runs the init script of
  each entity until opcode 0 (`OpcodeFuncRet`).
- `FieldEventUpdate` calls `FieldEventOpcodeCycle` (static) once per frame. Each
  entity runs up to 8 opcodes. A handler returns 1 to yield.
- Opcode table: `s32 (*g_FieldOpcodes[256])(void)` at `field_opcodes.c:7255`.
  Handlers are named `OpcodeFunc<Mnemonic>`: `OpcodeFuncRet`, `OpcodeFuncReq`,
  `OpcodeFuncMjump`, `OpcodeFuncMgame`, `OpcodeFuncBatle`, `OpcodeFuncKawai`,
  `OpcodeFuncPmvie`, `OpcodeFuncMovie`, `OpcodeFuncMusic`, `OpcodeFuncAkao`,
  `OpcodeFuncMenu`, `OpcodeFuncTutor`, `OpcodeFuncGmovr` and the rest.
- Parameter macros: `GET_PARAM_U8`, `PC_INC`.
- `FieldEventRequestRun(entityId, priority, scriptId)` starts a script on an entity.
  Script ids used by the engine: 1 talk, 2 push, 3 across line, 4 touch, 5 touch on,
  6 touch off.
- State: `g_FieldScripts` (`FieldScriptHeader`), `g_FieldScriptPC[48]`,
  `g_FieldScriptPriority[48]`, `g_SavedFieldScriptPC[48][8]`,
  `g_FieldScriptSyncState[48][8]`, `g_FieldWaitCounter[48]`, `g_CurrentEntity`,
  `g_FieldCurrentOpcode`, `g_FieldMapVars[256]`, `g_EntityToModel[48]`,
  `g_CharIdToEntity[9]`, `g_FieldState` and `g_pFieldState`.
- A script leaves the field by writing `g_FieldState.eventCmd`. The loop then sets
  `g_GameState` and returns (section 3).

#### Entities and walkmesh (`field_entity.c`)

- `FieldEntityInitPos`, `FieldEntityMovementUpdate`, `FieldEntityMove`,
  `FieldEntityWalkmeshCross`, `FieldEntityCalculateZ`, `FieldEntityCollisionCheck`,
  `FieldEntityLineCheck`, `FieldEntityLineInteract`, `FieldEntityCheckTalk`,
  `FieldEntityGatewayCheck`, `FieldEntityTriggerCheck`, `FieldEntityBgTriggerActivate`.
- Types in `include/game.h`: `FieldEntity` (size `0x84`; `g_FieldEntity[]`),
  `FieldLine` (`g_FieldLines[32]`), `FieldTriggers` (size `0x2E4`: 12 gateways,
  12 triggers, 12 arrows), `FieldGateway`, `FieldBgTrigger`, `FieldWalkmesh`,
  `FieldWalkmeshAccess` (`g_WalkmeshTriangles`, `g_WalkmeshAccesses`).
- Random encounters: `FieldEntityMovementUpdate` calls `FieldBattleCheck()`
  (`field_entity.c:251`, body in `field_battle.c`). It reads `FieldEncounters`
  (6 standard, 4 special) and sets `EVTCMD_ENTERING_BATTLE` with the scene id in
  `eventCmdParam`.

#### Models (`field_model.c`, `field_camera.c`)

- Load: `FieldModelLoadAndInit` reads the map's BSX by LZS from
  `g_FieldFileInfo[map * 6 + 4..5]`. Shared files come from `global_model_files[9]`
  and `face_texture_file`, by sector. Also `FieldModelStructInit`,
  `FieldModelLoadGlobalModels`, `FieldModelLoadBcx`, `LoadLocalFieldModelAndInitAll`,
  `FieldModelScaleModel`.
- Render: `FieldModelCreatePktsAndScale`, `FieldModelAnimCalcMtrxs`,
  `FieldModelPrepareRender`, `FieldModelAddToRender`. The last three are assembly on
  PS1 and have a C body under `NON_MATCHINGS` for the native build.
- Types in `include/game.h`: `FieldModelData`, `FieldModelEntry` (size `0x24`),
  `FieldModelPart`, `FieldModelBone`, `FieldModelAnimation`, `FieldModelLoaderData`.
  Private to `field_model.c`: `FieldBsxFile`, `FieldBsxSection`, `FieldBsxModel`,
  `FieldTdbEntry`.
- The world map and the highway minigame reuse `FieldModelEntry`.

#### Background and camera (`field_bg.c`, `field_loop.c`)

- `FieldBackgroundInitPackets`, `AddBackgroundToRender`, `FieldBGScrollInit`,
  `FieldBGScrollUpdate`, `FieldBGShakeUpdate`, `FieldBGUpdateDrawenv`,
  `FieldCalcWorldToScreenPos`.
- Texture upload: `FieldLoadMimToVram` (`field_loop.c`).
- Types: `FieldTilemap`, `FieldCamera`, `FieldRenderData g_FieldRenderData[2]`
  (double buffer).

#### Kawai lighting effects (`field_kawai_char_model.c`)

- The script opcode `OpcodeFuncKawai` stores its parameters in
  `FieldEntity.KawaiDataOffset`.
- Each frame `HandleKawaiDataInModel` (`field_camera.c`) calls
  `KawaiExecute(model, params, modelId, matrix)` (asm).
- Handler table `g_FieldKawaiHandlerTable[14]`: `KawaiLoadEyesMouthTexToVram`,
  `KawaiSetModelTransparency`, `KawaiSetColorToModelPkts`,
  `KawaiSetCustomLightToModelPkts`, `KawaiSetColorToPktsBelowLvl`,
  `KawaiSetLightingToModelPkts`, `KawaiFadeModelColor`, `KawaiSetCustomLighting`,
  `KawaiColorFadeBelowLvl`, `KawaiSetSplashToPktsBelowLvl`, `KawaiSetPartAttribute`,
  `KawaiDirectionalColorGradient`, `KawaiApplyBoneTransform`, `KawaiAnimatedPointLight`.
- Seven of the 14 handlers are asm: `KawaiSetCustomLightToModelPkts`,
  `KawaiSetCustomLighting`, `KawaiColorFadeBelowLvl`, `KawaiSetSplashToPktsBelowLvl`,
  `KawaiDirectionalColorGradient`, `KawaiApplyBoneTransform`,
  `KawaiAnimatedPointLight`.
- `KawaiFadeModelColor` is assembly on PS1 with a C body under `NON_MATCHINGS`.
- 10 functions are C, 16 are asm, including `KawaiExecute` and
  `KawaiLightingApplyToModel` (the default lighting pass).

#### Dialog windows (`field_dialog.c`)

`FieldDialogMessageUpdateStates`, `FieldDialogAskUpdateStates`, `FieldWindowReset*`,
`FieldDialogSetSize`. State `WindowData g_WindowData[4]`, `enum WindowState`.
Drawing is in `main` (`SystemMenuDrawDialog`, asm).

#### Movie playback from the field

`OpcodeFuncPmvie` sets `EVTCMD_LOAD_MOVIE`. `OpcodeFuncMovie` sets `EVTCMD_PLAY_MOVIE`.
`FieldUpdateMovieStream` (`field_camera.c`) calls
`SysMoviePlay(buffer, g_FieldState.eventCmdParam)` and `func_800354CC()`. State:
`g_FieldMovieJustStarted`, `g_FieldMoviePlayed`, `g_MovieCamera`,
`g_FieldState.movieCommandState` (`enum MovieCommandState`: `MOVCMD_IDLE`,
`MOVCMD_ACTIVE`, `MOVCMD_DONE`). The decoder is in `main` (`34F3C.c`).

#### Other files

`field_rain.c` (`FieldRainUpdate`, `FieldRainAddToRender`), `field_arrow.c`
(`FieldArrowsInit`, `FieldArrowsAddToRender`), `field_debug.c` (debug pages),
`field_rand.c` (data).

#### Calls out

- `main`: CD and LZS, `g_AkaoCmd` plus `AkaoExec`, input, dialog and menu drawing,
  fade, movie.
- Battle, world, menus, minigames: only through `g_FieldState.eventCmd` and the
  return to `main`.

#### Disc data named in the code

`FIELD/FIELD.BIN` (the overlay). Per map: DAT, MIM and BSX by sector from
`g_FieldFileInfo`, with map names in comments. Sectors of `global_model_files` and
`face_texture_file` carry no file name.

---

### 2.3 Battle (`src/battle`)

14,979 lines. 690 C functions (224 `func_`), 148 asm. Headers: `src/battle/battle.h`
(public types), `src/battle/battle_private.h`.

| File | Lines | C | asm | Content |
|---|---|---|---|---|
| `battle.c` | 4,980 | 268 | 31 | Action queue, command and damage code, AI script VM, timers, end of battle. |
| `battle1.c` | 3,088 | 149 | 56 | Start sequence, model and stage loading, per-frame render, callback slot pools, camera, effect dispatch for summons. |
| `battle2.c` | 3,525 | 125 | 25 | Animation scripts, effect and sprite drawing, image queue, magic overlay load and dispatch, AKAO calls. |
| `battle3.c` | 1,887 | 110 | 33 | Battle menu, double buffer flip, VSync path. |
| `batini.c` | 1,139 | 22 | 0 | Overlay `batini`: setup. |
| `batres.c` | 360 | 16 | 3 | Overlay `batres`: results. |

#### Entry points

| Function | File | State |
|---|---|---|
| `BATTLE_Main` | `battle.c:30` | asm. Called by `func_80014658(BATTLE_BATTLE, BATTLE_Main)` in `src/main/144D8.c`. |
| `BatInitMain(s32 sceneID)` | `batini.c:28` | C, comment "entrypoint". Address `0x801B0050`. No C caller in `src/`. The caller is in assembly (inferred: `BATTLE_Main`). |
| `func_801B0000` | `batres.c:40` | asm. Entry of `batres` (inferred from the address). |
| `BattleRunFrame()` | `battle.c:414` | C. Runs `func_800155B0()`, `BattleQueue1Execute()`, `BattleActionQueueReset()`. Passed as the wait callback during loads. |
| `BattleUpdateRender()` | `battle1.c:862` | C, static. One rendered frame (below). |

How `main` reaches battle: `func_800111E4` (`110B8.c`) saves the AKAO state, plays the
swirl sound, sets `D_800707BC.sceneId = g_FieldState.eventCmdParam` and
`D_800707BC.mode`, then calls `func_800146A4` (`144D8.c`). That function loops on
`g_GameState`: `GAMESTATE_BATTLE` runs `SysBattleSwirlInit()` then loads `BATTLE.X` to
`0x801B0000`, unpacks to `0x800A0000` and calls `BATTLE_Main`. `GAMESTATE_BROM` does
the same with `BROM_Main`.

How `batini` and `batres` get loaded: unknown from C. `BATTLE_BATINI` and
`BATTLE_BATRES` appear only in the `D_80048D84` table. The loads are in assembly.

#### Setup (`batini.c`)

`BatInitMain` runs: `SysInitRndTablePos(VSync(-1))`, `SysInitPlayerStatFromEquip` and
`SysInitPlayerStatFromMateria` for each party slot, `SysCalcTotalLureGilPreempVal`,
`BattleActionQueueReset`, `BattleCmdScriptInitTbl`, `BattleHitFormulaInit`, then
`BattleInitSetup(sceneID)`:

- `BattleInitLoadSceneData(sceneID, BattleRunFrame)`: reads a scene pack of `0x2000`
  bytes from sector `SystemGetFileLBA(BATTTLE_SCENE) + scenePackID * 4` to
  `0x801C0000`. The pack index comes from `D_80083184`. It unpacks one scene into a
  `SceneContainer` (size `0x1E80`) and copies it into `g_BattleData.activeEncounter`
  and `g_BattleSceneContext`.
- `BattleInitEnemyUnits`, `BattleInitFormation`, `BattleInitEnemyAI`,
  `BattleInitPartyFromSavemap`, `BattleInitPlayer`, `BattleInitCharCmdMenu`,
  `BattleInitItemList`, `BattleInitATBTimers`, `BattleInitLimits`.

#### Key state and types

| Symbol | Type (in `src/battle/battle.h` unless noted) | Content |
|---|---|---|
| `g_BattleState` | `BattleState` (size `0x444`) | `BattleUnit combatant[10]` (size `0x68` each). |
| `g_BattleData` | `BattleData` (size `0x178`) | `ActiveEncounterData`, `BattleActor actors[10]`. |
| `g_BattleSceneContext` | `BattleSceneContext` (size `0x1E9C`) | Enemies, attacks, `BattleActionEntry currentAction`, `actionQueue[64]`, `subActionSlots[10]`, `formationAI`, `aiScriptBuffer[0x1000]`. |
| `g_BattleWork` | `BattleWork` | `BattleTurnWork turn[10]`, `BattlePartyWork party[3]`. |
| `g_BattleModels[10]` | `BattleModel` (size `0xB9C`) | One model per actor. |
| `g_CurrentAction` | `struct Unk800A8D04*` (size `0x264`) | Fixed at `0x1F800000` (scratchpad). |
| `g_db[2]`, `g_cDb`, `g_dbIndex` | `DB` | Double buffer. |
| scene types | `SceneEnemy`, `BattleSetup`, `FormationEntry`, `CameraPlacement`, `SceneContainer` | Scene file layout. |

Constants: `NUM_BATTLE_ACTOR` 10, `START_ENEMY` 4, `EFFECT_MODEL_SLOT` 3. Commands:
`enum BattleCommand` in `battle_private.h` (`CMD_ATTACK` = 1 to
`CMD_ENEMY_ATTACK` = `0x20`).

#### Action queue (`battle.c`)

A comment in `battle_private.h` describes three stages. Two of the functions that
connect the stages are asm, so the chain below is from that comment plus the C parts.

1. Request ring: `D_800F3958`, 16 entries. Filled by
   `func_800A4350(actorId, cmdIndex, attackIndex, targetMask)`.
2. Priority queue: `g_BattleSceneContext.actionQueue[64]` of `BattleActionEntry`.
   `func_800A3ED0` (asm) drains the ring through
   `BattleCopyBattleActionToBattleQueue`. Priority tiers are 0 to 6. Order inside a
   tier is first in, first out (`nextOrderToExecute`, `nextOrderToAssign`).
3. Execution: `BattleBattleActionQueueExecute(numPriorities)` moves the next entry to
   `currentAction` and calls `BattleCmdScriptDispatch` (asm). That runs the opcode
   stream `g_BattleCmdOpcodeStream` (records end with `0x1F`) through
   `g_BattleCmdOpcodeJmpTbl`. Handlers: `BattleActionTypeNN`,
   `BattleResolve*ActionIndex`, `BattleLoadActionAttackData`,
   `BattleQueueCurrentActionEffect`.

Damage: `BattleMainDmgCalculation`, `BattleDmgFormulaRun`, `BattleSetFormulaAndBaseDmg`
(asm), `BattleSetTmpDmgAsPhysical`, `BattleSetTmpDmgAsMagical`, `BattleRollPhysicalHit`,
`BattleRollMagicalHit`, `BattleCalcAffinityFlags`, `BattleLowerFuncNN`,
`BattleUpperFuncNN`, stream `g_BattleHitFormulaOpcodeStream`.

A second queue carries display events (animations, damage numbers; inferred from
field names): `g_BattleActionQueue[0x40]` of `BattleActionQueueEntry` (size `0xC`),
`BattleActionQueueAlloc`, `BattleActionQueueReset`, targets `g_BattleQueueTargets[0x80]`.
`BattleQueue1Execute` (`battle1.c`, asm) drains it.

A third small queue: `BattleQueueEvent`, `BattleEventQueueInit`, `BattleEventQueuePush`,
`BattleEventQueuePop`.

#### Script and AI VM (`battle.c`)

- `BattleRunUnitScript(actorId, scriptType, priority)`. Script types seen: 0 battle
  start, 1 main, 3 KO.
- `GetEnemyAiScriptOffs`, `BattleExecFormationAIScripts`.
- `BattleOpcodeCycle(actorId, scriptOffset, presetIdx)` is the interpreter loop. It
  is asm.
- C helpers: `BattleInitScriptContext`, `BattleOpcodeReadVal`, `BattleOpcodeWriteVal`,
  `BattleOpcodePushToStack`, `BattleOpcodePopFromStack`, `BattleOpcodeMakeMath`,
  `BattleScriptCompare`.
- State: variable bank `D_800F87F0[10][32]`, player character script table
  `D_80082884`, script bytes in `g_BattleSceneContext.aiScriptBuffer`.

#### Timers

`BattleAdvanceTimers` runs on the VSync interrupt side. `BattleProcessTimers` runs on
the main side and consumes what the interrupt filled (comments in `battle_private.h`
and at `battle.c:3896`: "Called from BATTLE_Main"). The two share a double-buffered
set. No C code calls `BattleAdvanceTimers`; its caller is assembly. Also
`BattleUnitCalcSpeed`; ATB values in `BattleTurnWork`; accumulators
`g_BattleGlobalTimerAccum`, `g_BattleVarTimerAccum`, `g_BattleConstTimerAccum`.

The VSync path in battle is `func_800D8D78` (`battle3.c:92`, asm), selected by
`D_80095DD4 == 2`. A comment at `battle3.c:187` says it selects the ordering table
of the frame through the double-buffer index `D_800F1994`.

Pad input: the only C call of `InputUpdateBattleKeyStates` in battle is in
`func_800D91DC(w, h, z, r, g, b)` (`battle3.c:94`), a display setup function called
once from `battle1.c:227`. The per-frame pad poll is in assembly (inferred:
`func_800D8D78`).

#### Start sequence, stage and models (`battle1.c`)

- `BattleNormalStartSeq` is a state machine on `D_80163C7C`: 0 `BattleLoadFirstEnemy`;
  1 `BattleLoadSeffects` and `BattleParseEnemyModels` (asm); 6 `BattleEnemyInitBonesAndAnims`;
  2 `BattlePlayersInitBonesAndAnims`; 3; 4. `BattleNextStartSeq` is asm.
- `func_800B383C` (comment "Load stage files") loads the stage by LZS from
  `D_800E7D50[]` and `D_800E7D98[stageID]`.
- Enemy models come from `D_800E8050[]`, player models from `D_800E8068[]`. All are
  read by `SysCdromStartLoadLzs` to `0x801B0000`, chained by callbacks
  (`BattleLoadSecondEnemy`, `BattleLoadThirdEnemy`, `BattleLoadEnemyFinish`,
  `BattleLoadFirstPlayer`, `BattleLoadThirdPlayer`, `BattleLoadPlayerFinish`).
- Named files: `LBA_ENEMY6_SEFFECT` (`ENEMY6/SEFFECT.LZS`), `LBA_ENEMY6_FAN2`
  (`ENEMY6/FAN2.SND`), `LBA_ENEMY6_OVER2` (`ENEMY6/OVER2.SND`).
- `BattleLoadPlayerModel`, `BattleLoadEnemyModel`, `BattleLoadEnemyTexture`,
  `BattlePlayerInitModelWithSettings`, `BattleEnemyInitModelWithSettings`,
  `BattleUpdateModelMatrixesWithSelfAndParent` (asm), `BattleModelStartFades`.

#### Per frame

`BattleUpdateRender()` (`battle1.c:862`): `BattleCdromReadChain`, clear the ordering
tables, `func_800A3ED0()`, `BattleFlushImageQueue`, `BattleFlipDoubleBuffer()`.
`BattleFlipDoubleBuffer` (`battle3.c`) does `DrawSync(0); VSync(D_800F19A4)` and swaps
`g_cDb`.

Which function calls `BattleUpdateRender` each frame, and in what order with
`BattleRunFrame` and `BattleProcessTimers`, is in `BATTLE_Main` (asm): unknown.

Callback slot pools (`battle1.c`). Effects, movements and cameras are functions
registered into a slot and called each frame until they free the slot.

| Register function | Slots | Callback array | Data array | Runner (static, `battle1.c`) |
|---|---|---|---|---|
| `BattleEffectRegister` | 100 | `g_BattleEffectCallbacks` | `g_BattleEffectSlots` | `BattleEffectUpdate` |
| `BattleMovementRegister` | 10 | `g_BattleMovementCallbacks` | `g_BattleMovementSlots` | `BattleMovementUpdate` |
| `BattleDetachedRegister` | 60 | `g_BattleDetachedCallbacks` | `g_BattleDetachedSlots` | `BattleDetachedUpdate` |
| `BattleCameraRegister` | 16 | `g_BattleCameraCallbacks` | `g_BattleCameraSlots` | `BattleCameraUpdate` |

A running callback finds its own data slot through a cursor (`g_BattleEffectCursor`,
`g_BattleDetachedCursor`, `g_BattleCameraCursor`).

#### Camera

`BattleQueue1CameraInit`, `CopyCameraStartEndFromBattleSetup` (`battle1.c`),
`BattleSetViewMatrix`, `BattleLookAt` (`battle2.c`). State `g_BattleCameraPos`,
`g_BattleCameraTarget`, `BattleWorldView g_BattleWorldView`. Type
`BattleQueue1CamTrack` (size `0xE`, `battle_private.h`) with `D_80151844[4]` (camera
position tracks) and `D_801518A4[4]` (camera target tracks). Camera scripts for
summons use the opcodes in `src/magic/magic_private.h` (`CamOpcode`, `CAM_EYE`,
`CAM_TARGET`).

#### Animation and effects (`battle2.c`)

- `BattleExecuteUnitAnimScript` (asm), `BattleModelReadAnimStream` (asm),
  `BattleModelAnimReadBitStream`, `BattleAnimationUpdate`.
- `MagicAnimationRegister(targetMask, callbackArg, frameStep, func)`.
- `BattleGetPartPosition`, `BattleSetBillboardMatrix`, `BattleEffectSpriteAdd` (asm),
  `func_800D29D4` (asm; draws a model, per a source comment), `func_800D4D90` (asm;
  sprite quads, inferred).
- Image queue: `BattleEnqueueLoadImage`, `BattleEnqueueClearImage`,
  `BattleSetLoadTimToVram`, `BattleFlushImageQueue`.
- Sound: `BattleAkaoCommand(cmdId, ...)`.
- Magic overlays: section 2.7.

#### Battle menu (`battle3.c`)

`BattleMenuInit`, `BattleMenuUpdate` (static), `BattleMenuWidgetOpen(x, y, id)`,
`BattleMenuInputStateNN`, `BattleMenuDrawActiveWidgets`, `BattleMenuUpdateHpMpBars`,
`BattleDrawPauseOverlay`. Types `BattleMenuWidget`, `BattleMenuSlot`,
`BattleMenuFrame`. Drawing uses the `SysMenu*` primitives of `main`.

#### End of battle and results

- `BattleRunToResultScreen` and `BattleRunEscapeSequence` (static, `battle.c`) spin
  `BattleRunFrame`.
- `batres.c`: `CommitBattleResults`, `GiveSharedExp`, `GiveExp`, `CalcTotalExp`,
  `RollGrowthRank`, `CalcStatGrowth`, `CalcHpGrowth`, `CalcMpGrowth`, `GrowStat`,
  `GrowMaxHp`, `GrowMaxMp`, `LearnEnemySkills`, `LoadResultsRow`, `StoreResultsRow`,
  `InitResultsRow`, `ResetBattleResults`. Row type `BatresRow` (size `0x84`).
  asm: `func_801B0000`, `func_801B0EF8`, `func_801B17CC`.
- The result screen drawing is in `main`: `SysMenuDrawBattleResult` (`1F6B4.c`, asm),
  run from the VSync callback when `D_80095DD4 == 4`. State `g_BattleItemsEarned[4]`,
  `g_CharacterLevelData[3]`, `g_RewardMenuState`.
- Result flags go back to `main` in `D_800707BC.mode` (bit 0 leads to game over,
  bit 3 increments a counter in the save map). How `g_GameState` leaves
  `GAMESTATE_BATTLE` so that `func_800146A4` exits is in assembly: unknown.

#### Calls out

`main`: kernel tables and text, random numbers, stats, CD and LZS, AKAO, input, menu
drawing. `batini`, `batres` and the magic overlays are called by address at
`0x801B0000` and up.

---

### 2.4 World map (`src/world`)

8,059 lines. `world.c` holds 405 C functions (165 `func_`) and 38 asm. `world2.c`
holds 7 C and 13 asm (model code). A segment `world_unk` is assembly. Header:
`src/world/world.h`.

#### Entry point

`s32 WORLD_Main(s32* arg0, s32* arg1, s32* arg2, s32 arg3)` at `world.c:990`. `main`
calls it from `func_800112E8` as
`WORLD_Main(&D_80071E28, &D_800730CC, &D_80095DDC, resume)`: exit action, field id,
battle flags, and a resume value that is 0 or `0x801B0000`. The return value is
`WmGetCurrRenderBufferId()`.

`func_800112E8` loads `WORLD/WORLD.BIN` (`yama_world_world`, `LBA_WORLD_WORLD`) to
`0x80180000` and unpacks to `0x800A0000`. After a battle it uses the copy preloaded
at `0x801C0000`.

#### Loops

- State word: `D_800E566C`. Outer loop `while (D_800E566C < 9)`. Inner per-frame loop
  `while (D_800E566C < 6)`. The meaning of each value is unnamed: unknown.
- Init per pass: `WmLoadTxzDataAndInit(mapId)`, `WmUiMapCreate`, `InitWorldState`,
  `WmReadSavemap`, `WmFadeInit` (asm), `WmDialogsInit`, `InitEffectPool`,
  `WmScriptInitVariables(&D_800D05EC)`, `WmScriptRunAll`.
- Per frame: `WmPrepareForRender`, `WmPrepareEntities`, `WmHandleButtons` (asm),
  `WmUpdateLightingFromPoints` (asm), `WmScriptRunAll`, `WmCalcViewMatrix(D_800E560C)`,
  `WmUpdateStreamingAndCamera(D_800E560C, 1)`, `UpdateSurfaceEffect`,
  `WmUpdateWorldState`, `WmDialogUpdate`, `WmUpdateAmbientSoundTimers`,
  `WmUpdateSkyboxOverlayVertexes`, `UpdateFadeOverlay`, `WmFadeRender` (asm),
  `WmUiMapUpdate` (asm), `UpdateWorldMode`, `WmUpdateEffects`, `WmUpdateZolom`,
  `WmRenderAll` (asm).
- Exit: `GetSavedParams(arg0, arg1, arg2)`.
- The party menu opens from inside the world loop: `WmUpdateWorldState` state 2 calls
  `SysMenuShow(0)`. The world map does not go through `GAMESTATE_MENU`.

#### Chunk streaming

- Functions: `WmInitLoadMapFileStruct`, `WmQueueBlocksAroundPos`,
  `WmGetBlockIdByXZForPlanet`, `WmLoadClosestMapFileBlock`, `WmStartLoadingMapFileBlock`
  (asm), `UpdateRegionLoad`, `WmMapLoadFinishedCallback`, `WmLzsDecompress`,
  `WmLoadChunkGeometry`, `RegisterChunksForNode`, `ExpireChunks`, `InitChunkPool`,
  `AllocChunk`, `WmRequestVisibleChunks`, `WmReserveMapBuffer`, `WmAbortMapLoading`,
  `WmLoadTxzFile`.
- Types (`world.h`): `WorldChunkHeader` (size `0x18`; pool `D_80109A38[0x20]`),
  `WorldChunkNode` (`D_800E582C[0x40]`), `WorldListNode`, `WorldTriangle` (size `0xC`),
  `WorldTriangleRef`, `WorldMapPos`, `WmDb D_800C84F4[2]` (double buffer).
- Start here for the streaming logic: `WmUpdateStreamingAndCamera`, then
  `WmQueueBlocksAroundPos` and `UpdateRegionLoad`.

#### Entities and models

- `WorldActor` (size `0xE0`): player `D_80109D74`, pool `D_80109F34[15]`, active
  `D_8010AD3C`, player pointer `D_8010AD40`.
- `WmInitAllEntityStructs`, `WmLinkPcToActiveEntity`, `WmMoveActorByDistance`,
  `FindCollidingActor`, `WmIsTerrainPassableByModel` (asm).
- Models reuse the field type `FieldModelEntry`. `world2.c`:
  `WmLoadModelPacketAndScale`, `WmCalculateBoneMatrixes` (asm), `WmUpdateModelPacket`
  (asm), lighting functions. `world.c`: `WmLoadPcCharModelFile` (asm),
  `WmLoadPackModelsIntoMemory`, `WmGetModelDataByModelId`, `WmPackModels`.

#### Script

- Data: `WorldScriptData` (`bst[0x100]`, `scr[0x3600]`) at `D_800D05EC`.
- `WmScriptRunAll`, `WmScriptRunOne(WorldActor*)`, `WmScriptRunFunction`,
  `WmScriptPopStack`, `WmScriptWriteBank`.
- Opcode groups: `WmScriptOpcode000Handle`, `WmScriptOpcode100Handle`,
  `WmScriptOpcode200Handle`, `WmScriptOpcode300Handle` (asm). The meaning of single
  opcodes was not read: unknown.

#### UI, encounters, sound, save

- Dialog: the `WmDialog*` family (uses `FieldScriptHeader`). Minimap: `WmUiMapCreate`
  (assembly on PS1, C body under `NON_MATCHINGS`), `WmUiMapUpdate` (asm).
- Encounters: `WmEncounterSet D_800BD9E8[16][4]`, `WmYuffieEncounter`,
  `WmChocoboRating`.
- Music: `WmInitMusicData`, `PlayMusicTrack`.
- Save map: `WmReadSavemap`, `WmWriteSavemap`, `WmSetFieldToLoad`.

#### Disc data

`WORLD/WORLD.BIN` (the overlay). Data files come from `Yamada D_800C73E4[]` (comment
"WORLD map data files") and `D_800C744C[]` (comment "used when resuming"), header
type `WmDataHeader`. The tables hold sectors; no file names.

#### Calls out

`main`: CD and LZS, AKAO, input, `SysMenu*` drawing, `SysMenuShow`, fade.

---

### 2.5 Menus (`src/menu`)

6,301 lines in 15 files. 193 C functions (117 `func_`), 51 asm.

#### How a menu overlay is loaded

- `static void LoadMenuOvl(s32 yamaOvlId)` (`src/main/1F6B4.c:446`) reads
  `D_80048F60[yamaOvlId]` (`src/main/48F60.c`) to the address in `D_80062DEC`
  (`0x801D0000`).
- `void SysMenuLoadMenuFileById(s32 yamaOvlId)` keeps the current id in `D_80062DD4`
  and the previous id in `D_80062DD0`. It skips the read when both ids are 3 or 4
  (same file, `EQIPMENU.MNU`) and when the id is 0.
- Ids: `enum YamadaOvl` in `1F6B4.c`: `YAMA_NONE` 0, `YAMA_ITEMMENU` 1,
  `YAMA_MGICMENU` 2, `YAMA_EQIPMENU_MATERIA` 3, `YAMA_EQIPMENU_EQUIP` 4,
  `YAMA_STATMENU` 5, `YAMA_CHNGMENU` 6, `YAMA_LIMTMENU` 7, `YAMA_CNFGMENU` 8,
  `YAMA_FORMMENU` 9, `YAMA_SAVEMENU` 10, `YAMA_PATYMENU` 11, `YAMA_BGINMENU` 12,
  `YAMA_NAMEMENU` 13, `YAMA_FORMMENU_EVENT` 14, `YAMA_SHOPMENU` 15,
  `YAMA_SAVEMENU_TITLE` 16. The source comment says ids 1 to 10 follow the order of
  the main menu entries.

#### Call style 1: the party menu and its pages

- Shell: `SysMenuShow(u8* tutorial)` in `1F6B4.c`. It is asm. It holds the party menu
  loop and state machine.
- Related: `SysMenuDrawMainMenu` (asm), `SysMenuDrawMenuList` (asm),
  `SysMenuInitInput`, `SysMenuSetMenuListAnimation(state, menuId)`,
  `SysMenuGetMenuListState`, `SysMenuClose()` (sets `D_80062FC0 = 2`),
  `SysMenuDrawAddWindow`, `g_PartyMenuTables[3]` (`MenuTable`),
  `g_MenuRenderBufferIndex`.
- Page dispatch: two tables in `src/main/ovl.c`, 21 entries each. `D_800493A8` holds
  init functions. `D_800493FC` holds per-frame functions. No C code reads them, so
  the reader is assembly (inferred: `SysMenuShow`).
- A page is two functions: an init with no arguments and a per-frame function. A page
  leaves with `SysMenuSetMenuListAnimation(5, 0); SysMenuLoadMenuFileById(0);`
  (seen in `chngmenu.c`).

Table index against `YamadaOvl` id. Indexes 0 to 12 match by address: inferred.

| Index | Init (`D_800493A8`) | Per frame (`D_800493FC`) | Overlay |
|---|---|---|---|
| 0 | `SysMenuInitInput` | `SysMenuDrawMainMenu` | none (main menu, in `main`) |
| 1 | `ITEMMENU_Init` | `0x801D0E80` = `ITEMMENU_Main` | `itemmenu` |
| 2 | `0x801D0164` | `0x801D0490` | `mgicmenu` |
| 3 | `0x801D3CB0` | `0x801D6C2C` | `eqipmenu` (materia) |
| 4 | `0x801D0574` | `0x801D0BD0` | `eqipmenu` (equip) |
| 5 | `0x801D0040` | `0x801D167C` | `statmenu` |
| 6 | `func_801D0000` | `func_801D00C4` | `chngmenu` |
| 7 | `0x801D006C` | `0x801D042C` | `limtmenu` |
| 8 | `func_801D069C` | `func_801D080C` | `cnfgmenu` |
| 9 | `0x801D0C1C` | `0x801D0E94` | `formmenu` |
| 10 | `func_801D05C0` | `SAVEMENU_HandleSave` | `savemenu` |
| 11 | `0x801D0198` | `0x801D0250` | `patymenu` |
| 12 | `func_801D0000` | `func_801D00C4` | `bginmenu` |
| 13 to 20 | `0x801D006C`, `ITEMMENU_Init`, `0x801D0574`, then `ITEMMENU_Init` | `0x801D0E80`, `0x801D0E80`, `0x801D0BD0`, then `0x801D0E80` | Do not line up with ids 13 to 16: unknown. |

#### Call style 2: standalone menus

Called from `Handle*` functions in `1F6B4.c`. Each loads the overlay, polls
`SystemCdromReadChain()` until 0, then calls one entry that holds its own loop.

| Caller in `main` | Overlay id | Entry in the overlay |
|---|---|---|
| `HandleTitle` | `YAMA_SAVEMENU_TITLE` | `SAVEMENU_Title()` (`title.c`) |
| `HandleSaveMenu` | `YAMA_SAVEMENU` | `SAVEMENU_Main()` |
| `HandleNameMenu(arg0)` | `YAMA_NAMEMENU` | `NAMEMENU_Main(arg0)` after `VSync(30)` |
| `HandlePartySelectMenu(arg0)` | `YAMA_FORMMENU_EVENT` | `FORMMENU_Main(arg0)` |
| `HandleShopMenu(arg0)` | `YAMA_SHOPMENU` | `SHOPMENU_Main(arg0)` |
| `HandleStealAllMateria`, `HandleReturnStolenMateria`, `HandleUnequipCharacterMateria`, `HandleBackupCharacterMateria`, `HandleRestoreCharacterMateria`, `HandleLoadCoinTexture` | `YAMA_ITEMMENU` | `ITEMMENU_StealAllMateria`, `ITEMMENU_ReturnStolenMateria`, `ITEMMENU_UnequipCharacterMateria`, `ITEMMENU_BackupCharacterMateria`, `ITEMMENU_RestoreCharacterMateria`, `ITEMMENU_LoadCoinTexture` |
| `HandleScalePartyHp`, `HandleMasterMateriaCheck`, `HandleAddMasterMateria` | `YAMA_BGINMENU` | `BGINMENU_ScalePartyHp`, `BGINMENU_CheckMasterMateria`, `BGINMENU_AddMasterMateria` |
| `func_80026090` | `YAMA_LIMTMENU` | `func_801D11A8()`, then `D_80062F90 = 0` |

The item and begin-menu "service calls" have no screen. The overlay is used as a
code library.

Loop shape of a standalone menu (`SAVEMENU_Main`, `SAVEMENU_Title`):
`InputUpdateKeyStates()`, `SysMenuSetPoly(D_80077F64[buf])`, `ClearOTag`,
`SysMenuSetOtag`, `SysMenuDrawAddWindow()`, the menu's update, `DrawSync(0)`,
`VSync(0)`, `PutDispEnv`, `PutDrawEnv`, `DrawOTag`, `buf ^= 1`.

A debug entry `func_80025174` in `1F6B4.c` opens a menu chosen by the pad buttons
held.

#### One line per file

| File | Lines | C (`func_`) | asm | Content |
|---|---|---|---|---|
| `bginmenu.c` | 268 | 12 (3) | 0 | Party-menu page 12 (init and per-frame), plus `BGINMENU_ScalePartyHp`, `BGINMENU_CheckMasterMateria`, `BGINMENU_AddMasterMateria`. |
| `chngmenu.c` | 37 | 3 (3) | 0 | Page 6. Two cursor tables, two windows. Role inferred: "Order". |
| `cnfgmenu.c` | 257 | 7 (7) | 1 | Page 8: config. Its per-frame function `func_801D080C` is the asm one. |
| `eqipmenu.c` | 256 | 24 (24) | 29 | Pages 3 and 4: materia and equip. Mostly assembly. |
| `formmenu.c` | 404 | 12 (11) | 1 | Page 9 and `FORMMENU_Main` (party select from a script). |
| `itemmenu.c` | 1,841 | 36 (0) | 0 | Page 1: `ITEMMENU_Init`, `ITEMMENU_Main(frameCount)`, `ArrangeItems`, and the materia service calls. Fully named. |
| `limtmenu.c` | 30 | 3 (3) | 3 | Page 7: limit. Also `func_801D11A8` (asm), called by `main` through `func_80026090`. |
| `mgicmenu.c` | 36 | 5 (5) | 2 | Page 2: magic. |
| `namemenu.c` | 312 | 12 (11) | 1 | `NAMEMENU_Main`: name entry. |
| `namemenu2.c` | 301 | 13 (13) | 0 | Second object of `namemenu`: level growth functions like those of `batres.c`, type `GrowthRow`. |
| `patymenu.c` | 31 | 2 (2) | 1 | Page 11. Role unknown. |
| `savemenu.c` | 966 | 23 (10) | 0 | `SAVEMENU_Main`, `SAVEMENU_HandleSave` (page 10), `SaveCalcChecksum`, `LoadSaveFile`, `WriteSaveFile`. Card file names "BASCUS-94163FF7-S01" to "S15". |
| `title.c` | 882 | 16 (0) | 0 | `SAVEMENU_Title`, `TitleInit`, `TitleUpdate`, memory card status functions. Fully named. |
| `shopmenu.c` | 342 | 15 (15) | 9 | Shop. `SHOPMENU_Main` is asm (`func_801D4118`). |
| `statmenu.c` | 338 | 10 (10) | 4 | Page 5: status. |

#### State and types

`MenuTable`, `MenuRect`, `MenuScrollbar` (`include/game.h`); `Savemap`;
`g_ActiveCharacters`; `g_Pad0KeysRepeat` and the other pad words; `D_80077F64[2]`
(primitive buffers, inferred).

#### Calls out

`main` only: drawing primitives, input, CD, inventory and stat helpers, AKAO sound
effects, the memory card library (`libcard`).

---

### 2.6 Minigames (`src/mini`)

`main` loads each minigame the same way (`110B8.c:536-609`): read the file to
`0x80180000`, poll `SystemCdromReadChain()`, `SysGzipBinDecompress` to `0x800A0000`,
call one entry function, then set `g_GameState = GAMESTATE_FIELD` and
`g_FieldState.eventCmd = EVTCMD_FIELD_MAP_CHANGE`. The entry holds the whole
minigame and returns when it ends.

**Chocobo race (`src/mini/chocobo`, 1,510 lines).** Entry `MINI_Chocobo()` at
`chocobo.c:34`. Init: `ChocoboRaceInit`, `ChocoboInitMusic`, `ChocoboLoadTrackData`,
`ChocoboLoadTextures`. The loop is inside `MINI_Chocobo`, with a double buffer
`D_800B7A68`: `ChocoboDrawTrackTris`, `ChocoboUpdateCamera`, `ChocoboUpdateRanking`,
`ChocoboUpdateRacer` (asm). Betting and prizes: `ChocoboSetPrizeTable` and `ch_bet.c`.
29 C functions (1 `func_`), 23 asm. It is the only minigame in the native library
list.

**Jet (`src/mini/jet`, 3,145 lines).** Entry `u16 MINI_Jet()`; the return value is
`g_JetScore`, which `main` stores in `Savemap.memory_bank_1[354..355]`. Loop:
`JetInputUpdate`, `JetCameraUpdate`, `JetTrackListsAdvance`, `JetDrawTrack`,
`JetObjectsUpdate`, `JetAudioUpdateVolumes`, `VSync(0)`. Assets: `JetLoadAssets` from
`g_JetAssetFiles[4]` (sectors, no names). Scene graph types `JetNode`, `JetObject`,
`JetModel`. 76 C functions (1 `func_`), 0 asm in C files; `jet_gte.s` is hand
assembly. Which in-game event this is: not stated in the source read.

**Highway (`src/mini/highway`, 5,876 lines).** Entry `func_800A00D0()` at
`highway.c:96` (comment "Main loop"). Init: `HighwayLoadAssets`, `HighwayInit`. Loop:
`HighwayInputUpdate`, `HighwayEventsUpdate`, `HighwayTrackAdvance`,
`HighwayRidersUpdate`, `HighwayDrawRoad`, `HighwayObjectsUpdate`,
`HighwayCameraUpdate`, `VSync(2)`. Reads and writes `Savemap.memory_bank_2[0x73]`,
`memory_bank_3[0x6B..0x6E]`, `memory_bank_1[0x174..]`. Reuses the `JetNode` types and
the field type `FieldModelEntry` (`HighwayKawaiModelsInit`). 126 C functions
(7 `func_`), 3 asm. The best-named minigame after jet.

**Fort Condor (`src/mini/condor`, 2,287 lines).** Entry `func_800B6B58` (asm). 70 C
functions (49 `func_`), 89 asm. A unit record struct is defined in `condor.c`. The
loop and the state machine are in assembly: unknown.

**Snowboard 1 (`src/mini/snobo`, 1,182 lines).** Entry `func_800A0390` (asm). 43 C
functions, all `func_`, 311 asm. No structure can be read from the C yet: unknown.

**Snowboard 2 (`src/mini/snobo2`, 2,853 lines).** Entry `func_800A0448` (asm). 234 C
functions, all `func_`, 247 asm. It shares most of its code with `snobo`
(functions of one shape in the two files were matched once and copied).
Structure: unknown.

**Submarine (`src/mini/submar`, 683 lines).** Entry `func_800A00BC(arg)` (asm).
`main` passes `Savemap.memory_bank_1[861]` and stores the 16-bit result in
`[862..863]`. 17 C functions, all `func_`, 52 asm. Types `SubmarObject`, `SubmarCell`
(a 64 by 64 grid; "sea floor" is inferred), `SubmarFile D_800AD330[4]` (asset files
by sector).

Calls out, all minigames: `main` for CD, gzip and LZS, AKAO, input, and in some the
`SysMenu*` text drawing. No minigame calls field, battle or world code. `highway`
and `jet` share type definitions.

---

### 2.7 Magic and summon effects (`src/magic`)

2,758 lines, 88 C functions (1 `func_`), 0 asm. 12 of 289 `MAGIC/` files are
configured. Headers: `src/magic/magic.h`, `src/magic/magic_private.h`, `choco0.h`,
`sennkoku.h`.

#### Model

- Every effect overlay links at `0x801B0000`. One is resident at a time.
- Battle loads one with `BattleLoadOverlaySector(loc, len)` (`battle2.c:1732`) from
  the file table `Yamada D_800EEBB8[]`. The load is in
  `BattleDispatchModelLoadImage`. Index tables by command kind: `D_800EF63C` magic,
  `D_800EF6D8` summon, `D_800EF6A8` enemy skill, `D_800EF838` limit, `D_800EF8D8`
  throw, `D_800EF5B0` item, `D_800EF6FC` enemy attack. Coin uses index 221. Some
  cases load fixed indexes (77, 32, 26, 255, 6).
- Battle then calls the entry by address through tables in `func_800D0C80` and
  `BattleDispatchModelRunScript`: `D_800EFAF0` magic, `D_800EFBC8` enemy skill,
  `D_800EFEA0` limit, `D_800EFC28` enemy attack, `D_800EF9D8` item, `D_800EFFE0`
  throw. Summons: `func_800D0C80` calls `func_800C64AC` (`battle1.c:2689`), which
  registers `func_800C679C` as an effect callback. `func_800C679C` (`battle1.c:2735`)
  has a switch on `SUMMON_*` values that calls the overlay by address:
  `func_801B0040_N`, `func_801B0050`, `func_801B0060`.
- Entry signature: `typedef void (*MagicEntry)(s32 targetMask, s32 callbackArg)`
  (`magic.h`). The entry is not always at offset 0: `BRIZAD.BIN` and `BRIZARA.BIN`
  start with a render function (`config/symbols.magic-brizad.us.txt`).

#### Shape of one effect (`fire.c`)

1. The entry (`MAGIC_Fire`) calls `BattleSetLoadTimToVram` for its textures.
2. It registers callbacks:
   `MagicAnimationRegister(targetMask, callbackArg, 0, FireAttachToTarget)` and
   `BattleEffectRegister(FireDoubleBufferFlip)`.
3. It plays a sound: `BattleAkaoCommand(AKAO_PLAY_SOUND, pan, SFX_FIRE)`.
4. It returns. The battle loop then calls the registered callbacks each frame. A
   callback reads its state from `g_BattleEffectSlots[g_BattleEffectCursor]` and
   frees the slot when done.

Several files have a static `<Name>MainSetup` (`FairaMainSetup`, `BarrierMainSetup`).
Type `EffectModel` is in `magic.h`. Summon camera scripts use `CamOpcode`
(`CAM_EYE`, `CAM_TARGET`) from `magic_private.h`.

#### Calls out

Battle only: the slot pools, the image queue, model and billboard helpers,
`BattleAkaoCommand`. An effect overlay does not call `main` for loads.

#### Disc data

`D_800EEBB8[]` holds sectors and lengths for the effect files. No file names in the
code.

---

### 2.8 Sound (AKAO)

The sequencer is in this tree, in C, in the kernel: `src/main/akao.c` (5,110 lines,
221 functions, all named, no asm) and `src/main/akao_init.c` (235 lines,
11 functions).

Headers: `include/akao.h` (public: `enum AkaoCommands`, `AkaoChannelConfig`,
`AkaoSoundConfig`, `g_AkaoBgmLanes[2]`, `g_AkaoSfxLanes[1]`),
`src/main/akao_private.h` (`AkaoChannel`, `AkaoInstrument`, `AkaoVoiceAttr`;
24 voices), `include/sfx.h`, `include/bgm.h`.

#### Command interface (what every other subsystem uses)

- The caller fills `AkaoCmd g_AkaoCmd` (`opcode`, `params[8]`; `include/game.h`) and
  calls `s32 AkaoExec(void)`.
- Commands go to `g_AkaoCommandQueue[32]`. `AkaoExecuteCommandsQueue` and
  `AkaoDispatchCommand` run them through `g_AkaoCommandHandler[0x100]`. Handlers are
  named `AkaoCmd_NN_<Name>` (`AkaoCmd_10_PlayMusic`).
- Wrappers: `AkaoPlaySoundEffect(u16 soundId)` (`110B8.c:40`),
  `BattleAkaoCommand` (battle), the field opcodes `OpcodeFuncMusic`, `OpcodeFuncAkao`.

#### Sequencer

- `AkaoStart(instrAll, instrDat)` opens an event on `RCntCNT2` (root counter 2,
  target `0x43D1`) with the handler `AkaoMain`. The sequencer runs on that timer
  interrupt, outside the frame loop.
- `AkaoMain` calls `AkaoMainUpdate`. One tick: `AkaoUpdateKeysOn`,
  `AkaoExecuteSequence(channel, config, mask)` for each active channel, slides,
  `AkaoUpdateKeysOff`.
- Sequence opcodes: table `g_AkaoOpcodeHandler[96]`, handlers named
  `AkaoOp_XX_<Name>` (`AkaoOp_A0_FinishChannel` to `AkaoOp_FE_MeasureNumber`). Notes:
  `AkaoGetNextNote`.
- SPU output: `AkaoUpdateChannelParamsToSpu`. Streaming: `AkaoStreamInit` and IRQ
  callbacks.
- Init and load: `AkaoInitData`, `AkaoLoadInstr`, `AkaoLoadInstr2`, `AkaoLoadEffect`,
  `AkaoDeinit`.

#### Boot and data files

`AkaoInit` (static, `110B8.c:223`) loads `SOUND/INSTR.ALL` to `0x800F0000`,
`SOUND/EFFECT.ALL` to `0x801B0000` and `SOUND/INSTR.DAT` to `0x801BC800`, then calls
`AkaoStart(0x800F0000, 0x801BC800)` and `AkaoLoadEffect(0x801B0000)`.
`func_80011274` loads `SOUND/INSTR2.DAT` to `0x800E0000` and `SOUND/INSTR2.ALL` to
`0x800A0000`, then calls `AkaoLoadInstr2` (`GAMESTATE_LOAD_INSTR2`; the enum comment
names One-Winged Angel). That load overwrites the field overlay, so `HandleField`
reads `FIELD.BIN` again afterwards.

Music sequence data is not loaded by the driver. Callers pass a pointer: field
scripts hold AKAO blocks (`GetAkaoBlockOffset` in `field_opcodes.c`), the world map
uses `WmInitMusicData`, minigames load their own files.

#### Native state

`akao.c` and `akao_init.c` are in the native `FF7_MAIN` list. `src/pc/stubs_akao.c`
supplies storage for AKAO data that is assembly data on PS1, plus
`SpuSetVoiceVolumeAttr` and `SpuSetTransferCallback`. `SystemAkaoExecute` is a
`NOT_IMPLEMENTED` stub in `src/pc/stubs.c`. Whether sound is audible in the native
run was not tested for this map: unknown.

---

### 2.9 The native layer (`src/pc`)

931 lines in 7 files. It is the glue between the game C and PSY-Z
(`tools/psyz/psyz`), which replaces the PlayStation libraries with SDL and OpenGL.

#### What it replaces

| File | Replaces |
|---|---|
| `main.c` | The PS1 entry. `main()` calls `Psyz_DebugServer(8081)`, `ReservePsxRam()` (maps `0x80010000` for `0x1F0000` bytes and `0x1F800000` for `0x400` bytes, so fixed addresses work), `Psyz_CdSetDiskPath("disks/Final Fantasy VII (USA) (Disc 1).cue")`, `Psyz_AudioInit()`, then `GameMain()`. `110B8.c` has `#define main GameMain` under `PLATFORM_PSYZ`. Also: pad publishing callback `PublishPadsAfterVSyncCb`, native `SysCdromGetPackPointer`, native `func_80036244`. |
| `unzip.c` | `src/main/unzip.c`. Uses zlib (`inflateInit2(16 + 15)`). |
| `lzs.c` | `src/main/lzss.s`. C versions of `SysCdromSetLzsExtract` and `func_80034D5C`. |
| `gte_native.c` | GTE helpers `GteNativeLdcv`, `GteNativeSetBackColorRaw`. The GTE macros are in `include/psxsdk/inline_c.h`. |
| `stubs_akao.c` | AKAO data storage and two SPU functions. |
| `stubs.c` | 103 `NOT_IMPLEMENTED` stubs, plus storage for globals that are assembly data on PS1. |
| `stubs_field.c` | 14 `NOT_IMPLEMENTED` stubs for field. |

Build facts from `CMakeLists.txt`:

- Defines: `SKIP_ASM=1 NON_MATCHINGS FF7_STR PLATFORM_PSYZ`. Every source passes
  through `tools/str.c` first.
- Executable `ff7` = `FF7_PSYZ` + `FF7_MAIN` + `FF7_MENU` (`bginmenu.c`, `cnfgmenu.c`,
  `savemenu.c`, `title.c`) + `FF7_MISC` (`brom.c`, `dschange.c`, `ending.c`) +
  `FF7_FIELD` (all 16 field files).
- Library `ff7_lib` (`libff7.a`) adds `FF7_BATTLE` (6 files), `FF7_WORLD` (2 files),
  `FF7_MINI` (chocobo, 10 files), `FF7_MAGIC` (`barrier.c`, `brizad.c`, `lv5deth.c`,
  `mabaria.c`, `sennkoku.c`, `thunder.c`). These compile and do not link into the
  executable.
- Left out of `FF7_MAIN`: `swirl.c`, `unzip.c`, `34F3C.c`, `lzss.s`.
- No overlay loading happens natively in the PS1 sense: the code of the linked
  overlays is in the executable. The load calls still run and read the disc image.

#### What is stubbed

A stub body is the macro `NOT_IMPLEMENTED`, which is `LOG_ONCE("not implemented")`
(`tools/psyz/psyz/include/psyz/log.h`), and then it returns. Five listed below return
a constant with no log: `DSCHANGE_WaitDiskLoop`, `MulMatrix2`, `SysBattleSwirlRender`,
`SysDecompKernStringWithF9`, `SysMenuDrawBattleResult`. Groups:

| Group | Stubs |
|---|---|
| Mode entries | `BATTLE_Main`, `WORLD_Main`, `MINI_Chocobo`, `MINI_Jet`, `func_800A00D0`, `func_800A0390`, `func_800A0448`, `func_800B6B58`, `func_800A00BC`, `DSCHANGE_WaitDiskLoop` (returns 0), `func_800A0C58` |
| Party menu and menus | `SysMenuShow`, `SysMenuDrawMainMenu`, `SysMenuDrawMenuList`, `SysMenuDrawBattleResult`, `NAMEMENU_Main`, `FORMMENU_Main`, `SHOPMENU_Main`, `ITEMMENU_Init` and the `ITEMMENU_*` service calls |
| Transitions and fade | `SysBattleSwirlInit`, `SysBattleSwirlRender`, `SysFadeSetPolyMonochrome`, `SysFadeUpdate` (clears the ordering table only) |
| Movie | `SysMoviePlay`, `SysMovieAbortPlay`, `CdOpMovieBuffer`, `CdOpMoviePlay`, `func_800354CC` |
| Dialog | `SystemMenuDrawDialog` |
| Field | ten Kawai functions including `KawaiExecute` and `KawaiLightingApplyToModel`, `FieldDebugRenderPage` |
| Kernel | `SetMem`, several `SysAddMateria*`, `SysGetLimitCmdId`, `SysSortMagicInUnitStructure`, `SysDecompKernStringWithF9`, `SystemAkaoExecute` |
| SDK gaps | `BreakDraw`, `IsIdleGPU`, `MulMatrix2` |

Consequences for a reader of the native run:

- New game works up to the first field. The party menu (`SysMenuShow`) does nothing,
  because the shell is assembly.
- A battle request returns at once from the `BATTLE_Main` stub.
- Field dialog windows do not draw (`SystemMenuDrawDialog`).

Run facts (the port readiness report of 2026-10-13 (since removed)): the 64-bit build is a link check. The build
that runs is 32-bit (`tools/native/native32.sh`), because data files hold 32-bit
pointers used in place. Traps found by running: a PS1 primitive is 4 bytes smaller
than a native one; ordering table tags pack a pointer into 24 bits; scratchpad and
load addresses are constants in the code.

---

### 2.10 Small overlays (`src/ending`, `src/dschange`, `src/brom`)

- `ending.c` (1,931 lines, 62 C functions, all named). Entries `ENDING_SceaLoop`,
  `ENDING_Loop(arg)`. It contains a script VM (`EndingExecuteScript`, handlers
  `EndingOp*`). Files named in `enum Lba`: `MOVIE/STAFF.BIN`, `MOVIE/STAFF2.BIN`,
  `MOVIE/OPENING.BIN`. `ENDING_Loop(0)` runs before the title (inferred: logos and
  opening credits). `ENDING_Loop(1)` runs on `EVTCMD_PLAY_ENDING_FMV`.
- `dschange.c` (5 lines, 2 asm functions): `DSCHANGE_WaitDiskLoop(diskNo)` returns 1
  to go back to the title (`main` tests `== 1`); `func_800A0C58` runs on
  `EVTCMD_GAME_OVER`.
- `brom.c` (254 lines, 7 C functions): `BROM_Main` is a debug scene picker. It loads
  file 4 (`BATTLE_TITLE`) to `0x801B0000` and sets `g_GameState` to
  `GAMESTATE_BATTLE` or `GAMESTATE_FIELD`. `include/game.h` marks `GAMESTATE_BROM`
  "Unused?".

---

## 3. How control moves between subsystems

All of this is `void main(void)` in `src/main/110B8.c:291-644`, plus the field side
in `src/field/field_main.c` and `src/field/field_loop.c`.

### 3.1 Shape of `main`

```
main()
  SetMem(8); SysInitBase(); SysCdromInit();
  load FIELD/ENDING.X -> 0x800A0000; ENDING_SceaLoop()        (PS1 only)
  func_800148B4()                                             (kernel data)
  loop A:                                                     (one pass per visit to the title)
    func_800148A0(); AkaoInit(); InputInit();
    load FIELD/ENDING.X; ENDING_Loop(0);
    func_80026258(); func_80011920(); SysSavemapReset();
    if (HandleTitle() == 1) {                                 (new game)
        func_80014934(); func_80026258(); SysSavemapReset(); SysInitNewGame();
    }
    func_80026090();                                          (LIMTMENU.MNU: func_801D11A8)
    loop B:
      if (Savemap.memory_bank_1[768] != SYS_GetDiskNo())
          load FIELD/DSCHANGE.X; DSCHANGE_WaitDiskLoop(...)   (1 -> break to loop A)
      SysInitDispenvDrawenv(); InitFieldFromSavemap(); g_PrevGameState = 0;
      loop C: do { switch (g_GameState) { ... } }
              while (eventCmd is none of EVTCMD_PLAY_ENDING_FMV,
                     EVTCMD_GAME_OVER, EVTCMD_TITLE_SCREEN);
      EVTCMD_PLAY_ENDING_FMV: load ENDING.X; ENDING_Loop(1)
      EVTCMD_GAME_OVER:       load DSCHANGE.X; func_800A0C58()
      EVTCMD_TITLE_SCREEN:    (nothing more)
      each: func_80033BE0(); AkaoDeinit(); break to loop A
```

Every exit of loop C ends in a `break`, so loop B runs one pass per game session.

`InitFieldFromSavemap` sets `g_GameState = Savemap.current_module`,
`D_80071E28 = Savemap.worldmap_exit_action`, `g_FieldCurrentMap` and the player
position. A new game starts with `current_module = 1` (`GAMESTATE_FIELD`) and
`current_location_id = 0x74`.

`HandleTitle` is declared `int` and has no `return` statement. `main` tests
`HandleTitle() == 1`. The value is what `SAVEMENU_Title()` left in the return
register. A port must return it explicitly.

`InitWorldFromSavemap` (`110B8.c:237`) writes to the save map: `current_module`,
`worldmap_exit_action`, `current_location_id`, and the player position from
`g_FieldEntity[g_PlayerModelId]`. Its body does the reverse of its name. `main` calls
it before the world map and before every menu, so a save made in the menu holds the
current position.

The play clock is in `VSyncCallbackFunc`: `Savemap.game_timer_fraction += 1092` per
vertical blank, and one second per overflow of 16 bits.

### 3.2 Loop C: one case per `GameState`

`enum GameState` is in `include/game.h:81-95`.

| `g_GameState` | Value | What `main` does | Next state |
|---|---|---|---|
| `GAMESTATE_FIELD` | 1 | `HandleField()`: load and unpack `FIELD.BIN` (see 2.2), `FIELD_Init()`, `FIELD_Main()` | Set by the field before it returns. |
| `GAMESTATE_BATTLE` | 2 | From field (`g_PrevGameState == GAMESTATE_FIELD`): unless `g_BattleLock`, play `g_FieldState.nextBattleMusic`, request preload of `FIELD.BIN` at `0x801C0000`, `func_800111E4()`. `D_800707BC.mode & 1` with `battleMode1 == 0` sets `EVTCMD_GAME_OVER`. | `GAMESTATE_FIELD` |
| | | From world: build flags from `D_80095DDC` (`0x80000000` pre-emptive, `0x20000000` countdown timer, `0x40000000` Yuffie battle), request preload of `WORLD.BIN`, `func_800111E4()`. Lost battle or timer at zero sets `EVTCMD_GAME_OVER`. | `GAMESTATE_WORLD`, or `GAMESTATE_FIELD` for the Yuffie battle |
| `GAMESTATE_WORLD` | 3 | `InitWorldFromSavemap()`, `func_800112E8()` (load, unpack, `WORLD_Main`) | From `D_80071E28`: 0 `GAMESTATE_FIELD`, 1 `GAMESTATE_BATTLE`, 2 `EVTCMD_TITLE_SCREEN` |
| `GAMESTATE_BROM` | 4 | Same case as battle. `func_800146A4` runs `BROM_Main`. | as battle |
| `GAMESTATE_MENU` | 5 | Wait for `D_80095DD4 == 0` and `DrawSync`, then switch on `g_FieldState.eventCmd` (table 3.4), then `FIELD_Init()` | `GAMESTATE_FIELD` |
| `GAMESTATE_HIGHWAY` | 6 | Load `MINI/HIGHWAY.BIN`, `func_800A00D0()` | `GAMESTATE_FIELD` + `EVTCMD_FIELD_MAP_CHANGE` |
| `GAMESTATE_CHOCOBO` | 7 | Load `MINI/CHOCOBO.BIN`, `MINI_Chocobo()` | same |
| `GAMESTATE_SNOWBOARD1` | 8 | Load `MINI/SNOBO.BIN`, `func_800A0390()` | same |
| `GAMESTATE_FORTCONDOR` | 9 | Load `MINI/CONDOR.BIN`, `func_800B6B58()` | same |
| `GAMESTATE_SUBMARIME` | 10 | Load `MINI/SUBMAR.BIN`, `func_800A00BC(Savemap.memory_bank_1[861])`, result to `[862..863]` | same |
| `GAMESTATE_JET` | 11 | Load `MINI/JET.BIN`, `MINI_Jet()`, result to `[354..355]` | same |
| `GAMESTATE_CHANGE_DISK` | 12 | Disc check, `DSCHANGE_WaitDiskLoop` (1 sets `EVTCMD_TITLE_SCREEN`) | `GAMESTATE_FIELD` |
| `GAMESTATE_MENU_COMMANND` | 13 | Switch on `eventCmd` (table 3.4), then `FIELD_Init()` unless `EVTCMD_UNK19` | `GAMESTATE_FIELD` |
| `GAMESTATE_SNOWBOARD2` | 14 | Load `MINI/SNOBO2.BIN`, `func_800A0448()` | `GAMESTATE_FIELD` + `EVTCMD_FIELD_MAP_CHANGE` |
| `GAMESTATE_LOAD_INSTR2` | 16 | `func_80011274()` (second instrument bank) | `GAMESTATE_FIELD` |

Value 15 is not in the enum.

### 3.3 How battle is entered and left

1. Field: `FieldBattleCheck` or the opcode `OpcodeFuncBatle` sets
   `EVTCMD_ENTERING_BATTLE` and the scene id. `FieldMainLoop` sets
   `g_GameState = GAMESTATE_BATTLE` and returns. World: `WORLD_Main` returns with
   `D_80071E28 == 1` and flags in `D_80095DDC`.
2. `main` calls `func_800111E4()`: AKAO save state, swirl sound,
   `D_800707BC.sceneId`, `D_800707BC.mode`, then `func_800146A4()`.
3. `func_800146A4` (`144D8.c`): `SysBattleSwirlInit()`, then
   `func_80014658(BATTLE_BATTLE, BATTLE_Main)`. It loops while `g_GameState` is
   `GAMESTATE_BATTLE` or `GAMESTATE_BROM`.
4. During the battle the VSync callback runs `func_800D8D78` (`D_80095DD4 == 2`), and
   `func_80014540` preloads the overlay to return to.
5. On return `main` reads `D_800707BC.mode` and sets the next state.

### 3.4 Field event commands that leave the field

`FieldMainLoop` maps `g_FieldState.eventCmd` to a game state and returns.

| `eventCmd` | Game state set | Handler in `main` |
|---|---|---|
| `EVTCMD_ENTERING_BATTLE` | `GAMESTATE_BATTLE` | `func_800111E4` |
| `EVTCMD_CHAR_NAME_ENTRY` | `GAMESTATE_MENU` | `HandleNameMenu(eventCmdParam)` |
| `EVTCMD_PARTY_SELECT` | `GAMESTATE_MENU` | `HandlePartySelectMenu(eventCmdParam)` |
| `EVTCMD_SHOP` | `GAMESTATE_MENU` | `HandleShopMenu(eventCmdParam)` |
| `EVTCMD_PARTY_MENU` (also `PAD_TRIANGLE` when the menu is enabled) | `GAMESTATE_MENU` | `SysMenuShow(g_MenuTutorial)` when the parameter is 1, else `SysMenuShow(NULL)` |
| `EVTCMD_SAVE_SCREEN` | `GAMESTATE_MENU` | `HandleSaveMenu()` |
| `EVTCMD_UNK12` | `GAMESTATE_MENU` | `HandleBackupCharacterMateria(eventCmdParam)` |
| `EVTCMD_UNK13` | `GAMESTATE_MENU` | `HandleRestoreCharacterMateria(eventCmdParam)` |
| `EVTCMD_YUFFIE_STEALS_MATERIA` | `GAMESTATE_MENU_COMMANND` | `HandleStealAllMateria()` |
| `EVTCMD_YUFFIE_RETURNS_MATERIA` | `GAMESTATE_MENU_COMMANND` | `HandleReturnStolenMateria()` |
| `EVTCMD_REMOVE_CHARS_MATERIA_ACCESSORY` | `GAMESTATE_MENU_COMMANND` | `HandleUnequipCharacterMateria(eventCmdParam)` |
| `EVTCMD_UNK15` | `GAMESTATE_MENU_COMMANND` | `HandleScalePartyHp()` |
| `EVTCMD_MASTER_MATERIA_CHECK` | `GAMESTATE_MENU_COMMANND` | `HandleMasterMateriaCheck(eventCmdParam)` |
| `EVTCMD_ADD_MASTER_MATERIA` | `GAMESTATE_MENU_COMMANND` | `HandleAddMasterMateria(eventCmdParam)` |
| `EVTCMD_JENOVA_SYNTH_COPY_LEVELS` | `GAMESTATE_MENU_COMMANND` | `SnapshotPartyLevels()` |
| `EVTCMD_UNK19` | `GAMESTATE_LOAD_INSTR2` | `func_80011274()` |
| `EVTCMD_CD_CHANGE` | `GAMESTATE_CHANGE_DISK` | `DSCHANGE_WaitDiskLoop` |
| `EVTCMD_FIELD_MAP_CHANGE` | handled in `FIELD_Main`: map ids 1 to 64 set `GAMESTATE_WORLD`; other ids load the next field map | |
| `EVTCMD_LOAD_MINIGAME` | handled in `FIELD_Main`: switch on `g_FieldState.backgroundLayerVisibility[0]`, which `OpcodeFuncMgame` fills with the minigame id: 0 highway, 1 chocobo, 2 snowboard 1, 3 condor, 4 submarine, 5 jet, 6 snowboard 2 | |
| `EVTCMD_LOAD_MOVIE`, `EVTCMD_PLAY_MOVIE` | stays in the field | `FieldUpdateMovieStream` |
| `EVTCMD_PLAY_ENDING_FMV`, `EVTCMD_GAME_OVER`, `EVTCMD_TITLE_SCREEN` | ends loop C | see 3.1 |

`EVTCMD_UNKB` and `EVTCMD_UNK14` have no case in `main`.

### 3.5 Interrupt-side code

Three things run outside the frame loops. A port must give each a home.

| Source | Function | Work |
|---|---|---|
| VSync | `VSyncCallbackFunc` (`110B8.c:130`) | Dispatch on `D_80095DD4`; play clock and countdown timer; sets `D_8007E768 = 1`. |
| VSync, in battle | `func_800D8D78` (`battle3.c`, asm) | Selects the ordering table of the frame (source comment). Battle timers (`BattleAdvanceTimers`) and the pad poll: inferred, no C caller exists. |
| Root counter 2 | `AkaoMain` (`akao.c`) | Sound sequencer tick. |

### 3.6 Who calls whom

| Caller | Calls into |
|---|---|
| `main` | every overlay entry |
| field | `main` |
| battle | `main`, `batini`, `batres`, the magic overlays |
| `batini`, `batres`, magic | battle, `main` |
| world | `main` (including `SysMenuShow` directly) |
| menus | `main` |
| minigames | `main` |

Field, battle, world, menus and minigames never call each other. They share state
through `Savemap`, `g_FieldState`, `g_ActiveCharacters` and the words listed in 2.1.
Two type reuses cross the boundary: the world map and `highway` use `FieldModelEntry`,
and `highway` uses the `JetNode` types.

---

## 4. Naming state

Method: a Python regex scan of `src/` at `a17044d`. Comments and string literals are
removed first. "C" counts function definitions that start at column 0, static ones
included. "`func_`" counts names of the form `func_XXXXXXXX` (with optional prefix or
suffix). "asm" counts `INCLUDE_ASM` lines. "both" counts names that have an
`INCLUDE_ASM` line and a C body in the same file (the `NON_MATCHINGS` pattern).

| Folder | C | C `func_` | C named | asm `func_` | asm named | both |
|---|---|---|---|---|---|---|
| `src/main` | 576 | 74 | 502 | 12 | 31 | 2 |
| `src/field` | 423 | 0 | 423 | 0 | 20 | 4 |
| `src/battle` | 690 | 224 | 466 | 109 | 39 | 7 |
| `src/world` | 412 | 165 | 247 | 27 | 24 | 4 |
| `src/menu` | 193 | 117 | 76 | 51 | 0 | 1 |
| `src/mini/chocobo` | 29 | 1 | 28 | 22 | 1 | 0 |
| `src/mini/condor` | 70 | 49 | 21 | 89 | 0 | 2 |
| `src/mini/highway` | 126 | 7 | 119 | 3 | 0 | 0 |
| `src/mini/jet` | 76 | 1 | 75 | 0 | 0 | 0 |
| `src/mini/snobo` | 43 | 43 | 0 | 311 | 0 | 0 |
| `src/mini/snobo2` | 234 | 234 | 0 | 247 | 0 | 0 |
| `src/mini/submar` | 17 | 17 | 0 | 52 | 0 | 5 |
| `src/magic` | 88 | 1 | 87 | 0 | 0 | 0 |
| `src/brom` | 7 | 3 | 4 | 0 | 0 | 0 |
| `src/dschange` | 0 | 0 | 0 | 1 | 1 | 0 |
| `src/ending` | 62 | 0 | 62 | 0 | 0 | 0 |
| `src/pc` | 157 | 73 | 84 | 0 | 0 | 0 |
| **total** | 3,203 | 1,009 | 2,194 | 924 | 116 | 25 |

Notes:

- the port readiness report of 2026-10-13 (since removed) (at `9a406b9`) reports 692 `func_` among 2,873 C
  definitions. This scan includes `src/pc` and static functions, and the tree has
  moved since. `snobo2` alone gained 200 C functions, all `func_`.
- `src/pc` `func_` names are stubs for assembly functions. They are not game logic.
- A named asm function still tells you its job. `src/main` and `src/field` have more
  named asm functions than unnamed ones.

Per file, for the four large folders:

| File | C | C `func_` | asm |
|---|---|---|---|
| `main/110B8.c` | 22 | 4 | 5 |
| `main/144D8.c` | 12 | 10 | 0 |
| `main/14C70.c` | 13 | 4 | 5 |
| `main/17238.c` | 68 | 2 | 10 |
| `main/1CDA4.c` | 18 | 5 | 2 |
| `main/1F6B4.c` | 90 | 22 | 11 |
| `main/26B70.c` | 22 | 3 | 3 |
| `main/34F3C.c` | 12 | 9 | 5 |
| `main/akao.c` | 221 | 0 | 0 |
| `main/cd.c` | 38 | 10 | 0 |
| `main/input.c` | 11 | 0 | 0 |
| `field/field_opcodes.c` | 273 | 0 | 0 |
| `field/field_kawai_char_model.c` | 10 | 0 | 16 |
| `field/field_model.c` | 18 | 0 | 3 |
| `field/` other 13 files | 122 | 0 | 1 |
| `battle/battle.c` | 268 | 97 | 31 |
| `battle/battle1.c` | 149 | 96 | 56 |
| `battle/battle2.c` | 125 | 16 | 25 |
| `battle/battle3.c` | 110 | 15 | 33 |
| `battle/batini.c` | 22 | 0 | 0 |
| `battle/batres.c` | 16 | 0 | 3 |
| `world/world.c` | 405 | 165 | 38 |
| `world/world2.c` | 7 | 0 | 13 |

Facts that bear on port order, one row per subsystem:

| Subsystem | Lines of C | Share of C definitions named | asm left | In the native executable | Central loop is C |
|---|---|---|---|---|---|
| Kernel (`main`) without AKAO | 7,972 | 78% | 43 | yes (4 files out) | yes (`main`) |
| AKAO | 5,345 | 100% | 0 | yes | yes (`AkaoMain`) |
| Field | 15,975 | 100% | 20 | yes | yes (`FieldMainLoop`) |
| Battle | 14,979 | 68% | 148 | library only | no (`BATTLE_Main` asm) |
| World | 8,059 | 60% | 51 | library only | yes (`WORLD_Main`) |
| Menus | 6,301 | 39% | 51 | 4 of 15 files | party shell no (`SysMenuShow` asm); save and title yes |
| Magic (12 files) | 2,758 | 99% | 0 | library, 6 files | n/a (callbacks) |
| Jet | 3,145 | 99% | 0 | no | yes (`MINI_Jet`) |
| Highway | 5,876 | 94% | 3 | no | yes (`func_800A00D0`) |
| Chocobo | 1,510 | 97% | 23 | library only | yes (`MINI_Chocobo`) |
| Condor | 2,287 | 30% | 89 | no | no |
| Snowboard 1, 2 | 4,035 | 0% | 558 | no | no |
| Submarine | 683 | 0% | 52 | no | no |

---

## 5. Open points

### 5.1 Looked for and not found

| Looked for | Result |
|---|---|
| A general heap allocator in `src/main` | None. Only `inflate_malloc` inside `Unzip`. |
| A C caller of `BatInitMain` | None in `src/`. The call is in assembly. |
| C code that loads `BATINI.X` or `BATRES.X` | None. `BATTLE_BATINI` and `BATTLE_BATRES` appear only as table comments in `src/main/144D8.c`. |
| C code that reads `D_800493A8` or `D_800493FC` | None. Only the definitions in `src/main/ovl.c` and a comment in `src/menu/itemmenu.c`. |
| A C definition of `SHOPMENU_Main` | None. The symbol is `func_801D4118`, asm. |
| `ff7-re/reference/BATTLE_COMMAND_QUEUE.md` | Cited in a battle comment. It is outside this repository. |
| File names for the sector tables | Absent for: `D_800E7D50`, `D_800E7D98` (battle stages), `D_800E8050` (enemy models), `D_800E8068` (player models), `D_800EEBB8` (effect overlays), `D_800C73E4`, `D_800C744C` (world data), `global_model_files`, `face_texture_file` (field), `g_JetAssetFiles`, `D_800AD330` (submarine), `D_80048FE8[15]` (kernel; purpose unknown). The asset list that the port readiness report of 2026-10-13 (since removed) asks for must resolve these sectors against the disc. |
| A case for `EVTCMD_UNKB` and `EVTCMD_UNK14` in `main` | None. |

### 5.2 Guesses to check

1. Battle main loop. `BATTLE_Main` is assembly. The per-frame order of
   `BattleUpdateRender`, `BattleRunFrame`, `BattleProcessTimers`, the call of
   `BatInitMain`, the load of `batres`, and the write of `g_GameState` at the end are
   not read from C. Section 2.3 rests on comments and names there.
2. Battle action queue. The three-stage chain comes from a comment in
   `battle_private.h`. `func_800A3ED0`, `BattleCmdScriptDispatch`,
   `BattleQueue1Execute` and `BattleOpcodeCycle` are assembly. The role of the second
   queue (`g_BattleActionQueue`, "display events") is inferred from field names.
3. Party menu dispatch. `SysMenuShow` is assembly. That it reads `D_800493A8` and
   `D_800493FC`, and that table index equals `YamadaOvl` id for 0 to 12, are inferred
   from address matches. Indexes 13 to 20 do not match ids 13 to 16.
4. Roles taken from names or enum labels only: `condor`, `snobo`, `snobo2`, `submar`
   (entries are assembly); `chngmenu` ("Order"); `patymenu` (unknown);
   `func_800A0C58` in `dschange` (game over screen); `ENDING_Loop(0)` (logos and
   opening credits); `func_80034150` (drive recovery); `func_8001C3CC` (called by
   battle with a destination, a source at `0x801B0000` and a length).
5. `g_FieldState.backgroundLayerVisibility[0]` holds the minigame id. A comment in
   `OpcodeFuncMgame` says so. The field name is then wrong for that use.
6. Symbol name mismatch: `config/symbols.batini.txt` names `0x801B0050`
   `BattleInitMain`; `src/battle/batini.c` defines `BatInitMain` at that entry. One
   of the two names is stale.
7. `0x801B0000` is shared. Battle uses it as the LZS load buffer for stages and
   models, `main` uses it for `SOUND/EFFECT.ALL` at boot and for `BATTLE.X` staging,
   and `batini`, `batres` and every magic overlay link there. The order in which
   these uses replace each other during one battle is not read from C.
8. World state word `D_800E566C` (loop bounds 6 and 9) and `D_800E5634`: values are
   unnamed. World script opcodes: semantics not read.
9. `GAMESTATE_BROM` reachability. `main` handles it in the battle case, and
   `include/game.h` marks it "Unused?". No C code that sets it was found outside
   `brom.c` paths.
10. `docs/DISC_INVENTORY.md` has a "configured overlays" table that lists 28 entries.
    `config/us.yaml` configured 41 when this was written and 57 since `a5d3043`.
    The inventory file is older than the config.
11. Native sound. `akao.c` links natively and `SystemAkaoExecute` is a stub. Whether
    the native run plays sound was not tested here.
12. The counts in section 4 come from a regex. A definition whose return type is on
    the line above its name is missed. The total matches
    the port readiness report of 2026-10-13 (since removed) in order of size, and no per-file check was made against
    a compiler.
