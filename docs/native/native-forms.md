# Native forms

A matched function builds the PS1 bytes, and the SHA-1 check proves that. The
same C also builds the native game, where it can do something else. The
condor `func_800B9668` match of 2026-10-24 counted an ordering-table slot from
the start of its draw buffer with the PS1 offset of the table. PSY-Z's
`DRAWENV` is one word larger, so the native slot was one word low. The
difftest found it, but only rows with a difftest case get that check.

`tools/native/native-forms.py` looks for such forms in every C file. This page
lists what it looks for, what the sweep of 2026-10-27 found and fixed, and
what stays open for phase 2.

## Why layouts differ

PSY-Z gives a primitive tag 8 bytes (`addr` and `len` as two `u_long`, with
`__psyz` defined, which the PSY-Z target exports to the game). The PS1 tag is
one word. So every GPU primitive is 4 bytes larger natively, and so is every
struct that holds one: `DR_ENV` is 0x44 (PS1 0x40), `DRAWENV` 0x60 (PS1
0x5C), `POLY_GT3` 44 (PS1 40), and a struct of draw buffers grows by 4 bytes
for each primitive in it. Pointers and `long` are 4 bytes in the 32-bit
build, so other structs keep their PS1 layout.

The native build has no `-O` flag. At `-O0` there is no strict-aliasing
risk, and static arrays keep their declaration order.

## Running it

    python3 tools/native/native-forms.py ~/.cache/ff7-decomp/native-forms/all.tsv
    python3 tools/native/native-forms.py ~/.cache/ff7-decomp/native-forms/native.tsv --native

It runs on the host (libclang from the Arch `clang` package) and takes about
one second a file. It writes one TSV row per hit: file, line, kind, type,
note, source line. `--native` keeps the files in `CMakeLists.txt`. In a unit
clone it reads the PSY-Z headers from the main tree (`tools/psyz` is a
submodule only the main tree checks out). It prints a line for any file
whose parse stops, because a stopped parse gives partial layouts.

| Kind | Form | Example |
|---|---|---|
| A | A pointer to a differing record cast to a raw pointer or integer | `(u_long*)D_80129F34 + 0xF0 / 4` |
| B | A computed address cast to a pointer to a differing record | `(LINE_F4*)((u8*)zone + 0x9800)` |
| C | A raw pointer moved by the PS1 size of a differing record | `p = (u8*)p + 0x40` after a `DR_ENV` |
| X | A multiply or shift by such a size in address arithmetic | `count * 0x28` for `POLY_GT3` |
| M | `memcpy`, `memset` or `bcopy` with such a size | |
| L | A pointer cut to 24 bits for an ordering-table link | `(u32)prim & 0xFFFFFF` |
| U | A local read before it is set | the default arm of a switch |
| F | A call with fewer arguments than the definition in the same file takes | `func_801B0E38()` for `func_801B0E38(s32 targetMask)` |

A hit is a lead. Most C and X hits step through model or script data, whose
format is fixed, and many A hits store a packet pointer in an integer field.
A fix keeps the PS1 bytes: `sizeof`, `&array[i]`, a typed member, or a
`PLATFORM_PSYZ` branch (`field_rain.c` and `battle2.c` had such branches
before this sweep). Every fix needs fdiff MATCH and 319 OK.

## The sweep of 2026-10-27

Run on the tree with the fixes below: 390 files, 631 hits (A 178, B 31,
C 350, X 56, M 1, L 2, U 13). The 69 native files hold 279 of them. The
native parse stops in 18 files that do not build natively (highway 9, jet 6,
snobo, snobo2, eqipmenu), so their hits are incomplete.

### Fixed

All keep the PS1 bytes: fdiff MATCH on each function and 319 OK.

| File and function | Form | Native effect | Fix |
|---|---|---|---|
| `src/mini/condor/condor.c` `func_800B9668` | A: `(u_long*)D_80129F34` plus 0xF0 / 4 | The map-mark slot one word low | Count from `unk0070` (`412a94a2`) |
| `src/main/26B70.c` `SysMenuSetDrawenv` | C: the packet pointer plus 0x40, the PS1 `DR_ENV` | The next packet overwrote the last word of each `DR_ENV`, in every native menu frame | `sizeof(DR_ENV)` |
| `src/world/world.c` `AllocPrims` | X: `count * 0x28` per `POLY_GT3` | Each node's packets overlapped the next node's by 4 bytes a triangle | `sizeof(POLY_GT3)` |
| `src/menu/itemmenu.c` `ITEMMENU_Main` | A: `D_800706A4` stepped by 0x5C, the PS1 `DRAWENV` | Buffer 1's draw environment read 4 bytes early | `&D_800706A4[i]` |
| `src/battle/battle2.c` `func_800D6F78` | U: `palette` read unset | On the PS1 it is the caller's s1; natively stack contents, which can make a negative palette index | 0 under `PLATFORM_PSYZ` |
| `src/menu/itemmenu.c` `ITEMMENU_Main` | U: the Elixir case reads Savemap at `charStructOffset`, which only the Tranquilizer case sets | The read is dead, but natively it can leave mapped memory | 0 under `PLATFORM_PSYZ` |

The item menu joined the native executable on 2026-10-27 and the world
map on 2026-10-28 (see "The world map" below).

### Reviewed and left

- A hits in the native files: packet helpers in `battle1.c` that step by
  elements (`(SPRT*)(drMode + 20)`), a second struct view of the same buffer
  (`ChocoboPrimBuffer` over `GpuBuffer`), packet pointers kept in integer
  fields, and offsets built from `sizeof` (`FieldSplashEntry`, the world
  draw modes). Each stays right when the packet sizes change.
- C and X hits in the native files: strides through model, script and
  sound data (`polygons += 0x18`, `rgb += 12`), whose format is fixed.
- U hits in the native files: `result` in three field compare opcodes
  (only an unknown operator reaches it), `type` in `OpcodeFuncKawai` (only
  an entity with no model), `ret` in `AllocPrims` (only after the overflow
  error). Game data takes none of these paths.
- L: `field_rain.c` and `battle3.c` already have `PLATFORM_PSYZ` branches;
  the tool skips the PS1 branch.
- Two packet buffers sit at fixed PS1 addresses: battle (`D_80163C74`,
  0x80168000 and 0x80184000) and world (0x801BD800 and 0x801DE000). Their
  sizes are PS1 bytes, and native packets are larger. The battle pair is not
  measured; the world pair has native storage since 2026-10-28.

### Open for phase 2

The minigame files are not in the native executable. The MAGIC files are,
since 2026-10-28 (`tools/native/native-magic.py`). Their triage of 2026-10-28
(193 hits, then 96 more of form O):

- Fixed: the packet cursor moved by a PS1 size in antlion, blaver, dethfo,
  iyashi, laser2, meikyo, mizu and lasboss3 (`(u8*)(prim + 1)`,
  `sizeof(DR_MODE)`, `&tile->x0`); the 24-bit links in sdust, brizag2 and
  korosi (`addPrim` under `PLATFORM_PSYZ`); 95 ordering-table entries
  reached through a pointer to words (form O, `OT_ENTRY`), and the same
  fault in the two battle sprite bodies `func_800D4D90` and
  `BattleEffectSpriteAdd`, which every MAGIC file with sprites calls.
- Fixed, found outside the tool: 207 tags written as one PS1 word
  (`*(u32*)&poly->tag = 0x09000000`). PSY-Z keeps the length in its own
  word and copies that many words per packet, so the length stayed garbage
  and `DispatchPackets` read past the packet. LASER.BIN crashed the drive in
  field 122 this way. `PSYZ_TAG_WORD(p, word)` after each write sets both
  parts natively.
- Left as leads: about 140 hits that store a pointer as an integer (fine in
  the 32-bit build), step through file data (C) or matrices (X).
- Fixed in a second pass, found by running the effects
  (`tools/native/native-effects.sh`): 13 primitive structs that the C
  declares itself with a one-word tag get `PRIM_TAG(name)`, two words
  natively, and three writes of the PS1 length byte alone get
  `PSYZ_TAG_LEN`. FAIGA2.BIN (Fire2) crashed `DrawOTag` without them. 19
  more tag writes through a member (`poly.tag = 0x09000000`) set only the
  link word natively; they get `PSYZ_TAG_WORD`.
- Primitives in PS1 layout that the code does not build: the summon frame
  code in alex, knights, sting, tupon, vahamut2 and catastro adds a
  primitive that split symbols name field by field, and odin1 adds two that
  the file's bytes hold. `PS1_PRIM(p)` (`src/pc/ps1prim.c`) hands `AddPrim`
  a PSY-Z copy.
- Natively larger names in the file's bytes: 19 primitives (`TILE`,
  `POLY_FT4`, `DR_ENV` and others in satan, tifa, titan, vahamut2, knights,
  phoenix and odin1) that the file builds with code and colour in PS1
  layout. The wrappers define them natively, so they were zero and drew
  nothing. `native-magic.py` now writes `MAGIC_<overlay>_init`, which
  copies them into the native layout before the file's first function
  runs, and it fails on a type with several primitives there.
- Larger buffers at PS1 addresses: Knights of the Round's two ordering
  tables (after its fragment buffer, 4096 entries each) and kujata's wave
  buffer (its pointer starts inside the file's bytes) get native storage.
  Structs and unions that hold a primitive (phoenix, catastro, timedmg,
  odin1) are defined natively by the generator.
- Open: the 13 locals read before they are set (U) stay as the PS1 has
  them; the minigame files.

| Area | Hits | Typical form |
|---|---|---|
| chocobo | A 18, C 32, X 2 | Reviewed: typed packet slots or file data |
| condor | U 1, X 3 | The U is behind a native full-pool guard; X is file data |
| highway | A 4, C 32 | Reviewed: typed cursors and model-file data |
| jet | 0 | Both unset locals now have native values |
| snobo | A 6, C 7 | Reviewed: typed packet cursors or coordinate arrays |
| snobo2 | A 4, C 7, U 2, X 2 | Reviewed: packet cursors, coordinates, file data and bounded states |
| submar | A 15, C 2, X 1 | Reviewed: typed packet cursors, TIM data and grid indices |

## Summons, 2026-10-28

The 36 summon actions (`tools/native/native-effects.sh`, command 3) crashed
in every chunk of 12 on `e811a3cd`. `FF7_OT_CHECK=1` finds most such faults
in one run: `src/pc/otcheck.c` wraps `DrawOTag` (the executable links with
`--wrap=DrawOTag`), walks each ordering table first, and logs every packet
whose length is above 16 words or whose link leaves PS1 RAM, the
scratchpad and the executable's data. It drops the packet and goes on, so
later packets get logged too. The logged words tell the form: a length of
0x6xxxxxxx is a PS1 colour and code word where PSY-Z keeps the length.

| Form | Where | Fix |
|---|---|---|
| An ordering table held as pointers (`u_long** ot`): `&ot[z]` steps 4 bytes in the 32-bit build | 78 sites in 17 MAGIC files | `OT_ENTRY`; form O now counts pointer tables |
| `addPrim(ot[z], p)` with `u_long** ot`: the original loads the entry and adds after the packet it names | battle status icon, digits and `func_800C5ADC`; siva | `OT_ENTRY_LINK(ot, z)` (`include/game.h`) |
| An ordering table declared as words (`u_long D_801EFDF0[2][256]`): no native storage, and `ClearOTagR` of 8-byte entries ran over the next table and data | alex, vahamut2; tupon's over its texture | `OT_TYPE` in the extern (the generator then defines it natively); tupon a native pair |
| An unsized array the generator defines natively (`OT_TYPE D_801F1E20[]` has one element natively) | odin2 | The extern gets its size; `native-magic.py` refuses an unsized array |
| A TILE in the file's bytes, reached from its size field (`(u8*)&w - 0xC`) or as bytes | odin2, kujata, antlion, vahamut0 | `PS1_PRIM((TILE*)...)` |
| A TILE built at PS1 offsets in the packet buffer | siva `func_801B27AC` (snow) | `TILE*` members |
| `&tile.w - 0xC` on a natively defined TILE | titan | `offsetof(TILE, w)` under `PLATFORM_PSYZ` |
| `SetDrawMove` with FF7's one-argument form (PSY-Z's takes four) | ifleet, timedmg, odin2 | `SET_DRAW_MOVE_PS1`, `SET_DRAW_MOVE_PS1_BYTES` |
| A union of primitives in a struct | ifleet, timedmg | `native-magic.py` counts it as one primitive |

The 55 form O hits in the minigame files (condor, snobo, snobo2, submar)
are left to the minigame unit.

## The MAGIC sweep, 2026-10-28

Every MAGIC file on disc 1 was run in a boot battle with
`tools/native/native-effects.sh` and `FF7_OT_CHECK=1`.
Spells, summons, items, throws and coins ran as party actions. Enemy attack
effects ran as the first enemy's own attack with the effect id replaced
(`32:-1=<effect>@4`). Limits ran per character and limit level
(`FF7_BOOT_PARTY`, `FF7_LIMIT_LEVEL`, `20:s<slot>@<actor>`).
288 of the 289 files ran with no crash and no `FF7_OT_CHECK` line: the 71
of earlier runs and 217 of the 218 left. LASBOSS2.BIN is the one left (see
below). LASBOSS3.BIN (Super Nova) is on disc 3 only and joined the native
table on 2026-10-29: a disc 3 boot battle ran effect 143 with no crash and
no `FF7_OT_CHECK` line, and drew only a flash. Safer's own Super Nova
(attack 0x3BE, formation 924) did not start it in two runs: the attack
record carries effect 255, and Safer's AI cast Wall and Shadow Flare
before the party fell. The full sequence is not checked. The contact sheets are in
`~/.cache/ff7-decomp/native/effects-sw-*/sheet-*.png`.

| Form | Where | Fix |
|---|---|---|
| An entry function calls the effect's start function with no arguments. The start function reads the target mask, which the PS1 leaves in a0 from the battle's call | 13 files: daisenp, gesui, hado, hakugek2, ho_den, kaen2, nadare, napalm, osen, quasar, rmissile, wep3, wep4. Bird Wing (DAISENP) hit no target, and the battle waited for it for good | The entries take the two values and pass them on (form F) |
| A particle pool returns NULL when every slot is taken, and the caller writes the particle with no test. The PS1 writes it at address 0 | 20 calls in 11 files (alex, flame, fullcare, gospel, jaki, meikyo, odin1, rollfire, siva, tupon, vahamut0). Seal Evil (JAKI) fills its 150 slots in a few frames | `PS1_NULL_SLOT(call)` (`include/game.h`): natively a static block |
| A primitive built at raw PS1 offsets in the packet buffer | angermax (Ungarmax sparks, TILE), odin1 `func_801B47E0` (POLY_G4) | TILE and POLY_G4 members, `sizeof` |
| A coloured triangle linked by hand: a 24-bit address through a table stepped by words | odin1 `func_801B01C0` | `addPrim(OT_ENTRY(...))` under `PLATFORM_PSYZ` |
| A primitive in PS1 layout, in the file's bytes or reached through a raw pointer, handed to AddPrim | antlion, debucho, s_beam, tupon, gaisei (an untyped `s32` extern) | `PS1_PRIM` |
| A VECTOR (16 bytes) copied whole into `matrix.t` (12 bytes): the pad word lands on the next local | satan `func_801B4F68` (Chaos, effect 69): natively the stack guard, `stack smashing detected` | Three word copies under `PLATFORM_PSYZ` |
| Two packet buffers sized in PS1 bytes, with the cursor and a slot pointer right after them | brizag2 (Ice Crystal): 0x956C native bytes in a frame, buffers of 0x8800 | Native buffers half as large again |

Not native faults:

- STING.BIN (enemy attack effects 150 and 151, Ruby Weapon) raises actors
  5 and 6, Ruby's tentacles. Battle 323 has no actor 6, so the effect drew
  a model from an empty record and crashed.
  In battle 982 (Ruby Weapon and two tentacles) both ran with no fault, as
  a party action with the effect replaced (`2:0=32.150@0`).
- Tifa's limits load TIFA.BIN only after the slot reels of the battle
  menu, and a queued action has no reels. TIFA.BIN ran as effect 21 on
  Cloud's Braver (`20:s0=21@0`). Cait Sith's Slots runs the outcome its
  reels pick. With no reels it is Game Over (DEATH.BIN), and the other
  outcomes ran with their effect ids on his Slots action (`20:s3=57@0`).
- Big Brawl (RANTO.BIN) comes after Dragon Dive in Cid's level 3 slots,
  and Dragon Dive won the battle first. It ran as effect 33 on Highwind
  (`20:s9=33@1`).
- Vincent's beasts act on their own after the change. Enemy actions
  (`32:-1@4`) keep the battle going until they have.
- LASBOSS2.BIN (file 293) is named by no effect table, and no battle code
  loads it.
- A limit or item that ends the battle (Smoke Bomb, Exit, Finishing Touch,
  Game Over) leaves the actions after it to the next battle of the run.

Open: in battle 982 an enemy action that the drive queues (`32:-1@4`,
`32:0x3D0@4`) stops the battle with engine error 32, and battle 323 does
not. The cause is not known. A lead: the drive takes the enemy record
from `combatant[actor].actorId`, which may not be the record the battle
checks (`enemy[g_CurrentAction->unk8]`).

`src/pc/otcheck.c` logs the most native packet bytes a battle frame puts in
the battle buffer (`battle packets: ...`, a warning past its 0x1C000 bytes)
and in the MAGIC area (`magic packets: ...`, per file). `src/main/14C70.c`
logs each engine error code natively (the "Data Error" screen).

## Reads at address 0

The PS1 maps address 0: the first 64 KB are kernel RAM. A NULL pointer read
there returns whatever bytes the kernel keeps, and the game goes on. The
native build cannot map address 0 (Linux keeps the first 64 KB unmapped), so
the same read faults.

The first one, found on 2026-10-27 by the traced drive (a random battle in
field 118): `FMUSC` sets `g_FieldState.nextFieldMusic` to 0 while the music
lock is set, and `FIELD_Main` plays it on the return from every battle.
`AkaoExec` then reads the four signature bytes at address 0. On the PS1
they are not "AKAO" and it returns -1; natively the game stopped with
SIGSEGV. `AkaoExec` now returns -1 for a NULL pointer under `PLATFORM_PSYZ`
(fdiff MATCH, 319 OK).

A write at address 0 faults the same way. No code sets the battle pointers
`D_800F4B04` and `D_800F4B08`, so `BattleAddStatusIconToRender` and
`BattleAddStatusDigitsToRender` write their vectors to address 0 on the
PS1. Natively each writes to a static vector (2026-10-28, found by the
summon and enemy skill actions).

A full particle pool is the same form; `PS1_NULL_SLOT` covers it (see "The
MAGIC sweep, 2026-10-28").

`native-forms.py` does not look for this form: a NULL pointer comes from
data, not from the source. Each one shows as a SIGSEGV with a fault address
below 0x10000 (`coredumpctl info` gives the stack).

## Module memory between loads (2026-10-29)

On the PS1 the field, world and battle modules share the memory from
0x800A0000. Main loads each one with `SysGzipBinDecompress`
(`src/main/15B44.c`): the file's bytes, then zero for the length its
header gives, the module's bss. So each load starts from the file's data
and a zero bss. The gzip headers give these ranges:

| File | Data ends (bss starts) | Bss ends |
|---|---|---|
| `FIELD/FIELD.BIN` | 0x800E0748 | 0x80114524 |
| `WORLD/WORLD.BIN` | 0x800C80C0 | 0x80116514 |
| `BATTLE/BATTLE.X` | 0x800F38AC | 0x80167A84 |
| `BATTLE/BATINI.X` | 0x801B27B4 | 0x801B27B4 |

Natively most of a module's data is bound to its PS1 address (`AT_PS1`), and
the decompression sets it as on the PS1. The objects the native build
defines itself are not in PS1 memory: the ones that hold a primitive, and
the battle structs that main reads (`g_BattleState`, `g_BattleWork`,
`g_BattleSceneContext`, `g_BattleData`, defined in `src/pc/stubs.c`). They
kept their values from one load to the next.

The fault it gave: in field 137 the walker answered the soldiers with
"Fight them!" (run p2-walk63). The party was Cloud alone (`party 00 ff ff`),
and the battle line read `players 1 present 73`: unit 1 counted as present.
`BatInitMain` (`src/battle/batini.c:85`) ORs each unit whose `actorId` is
set into `presentMask` through `pCombatantBase - 0x32` and never clears it;
the PS1 relies on the zero bss. Barret's bit from the reactor battles
stayed set, the battle held a queued action for Cloud that never ran, and
no command menu opened (18 minutes in run p2-walk61). A boot battle of the same scene ends
in 36 s: it is the first battle of its run.

`NativeOverlayReset` (`src/pc/overlay_reset.c`) runs after each
decompression. At a module's first load it looks up the module's names in
the executable's own symbol table (`/proc/self/exe`, so the sizes are the
native ones), saves the data objects, and from then on copies them back
and sets the bss objects to zero at each load. The names come from
`tools/native/native-overlay-reset.py`: a name of the module's PS1 ELF inside
its range that the 32-bit game defines as an object. On 2026-10-29 the
table held 83 bss objects of the field (286,768 native bytes), 18 of the
world, 23 of the battle and 4 of BROM, and 30, 6, 24 and 3 data objects.

The first version crashed at the second BATTLE.X load (run p2-walk64, a
random battle in field 118). Two battle names, `g_BattleHitFormulaJmpTbl`
and `g_BattleRndMasterJmpTbl`, are const tables of function pointers. A
position-independent executable keeps them in `.data.rel.ro`: the section
is writable in the file, and the loader makes it read-only after
relocation (`PT_GNU_RELRO`). The first load only reads them; the copy back
at the second load faulted in `memcpy`. The reset now skips every object
inside the RELRO segment: such an object never changes, so it needs no
copy.

Not covered: the menu overlays and the MAGIC files load with a plain read
(no bss is set), and the minigame wrappers rename their names. Their data
bound to PS1 addresses is reloaded with the file; their native objects keep
their values.

## Arrays the PS1 keeps side by side

The PS1 link puts some arrays next to each other, and the game reaches one
from the other: `g_AkaoSavedChannels1 - AKAO_NUM_VOICES` is
`g_AkaoSavedChannels0` there. Natively each array is its own object, and
the same index lands in other data.

Found on 2026-10-27 by the traced drive (a random battle in field 122).
`AkaoMusicRestoreChannelsAndConfig(0)` copied the field music state back
from that index, so instrument records landed in `g_Channels`. The next
sound update read a pan LFO wave pointer of 0x00015760 and faulted. That
address is a mirror of main RAM on the PS1, so it does not fault there.
The fix names `g_AkaoSavedChannels0` under `PLATFORM_PSYZ` (fdiff MATCH,
319 OK). A gdb watchpoint found the writer:
`FF7_GDB=<script> tools/native/run-native.sh` runs the game under gdb.

To find more: an index or a pointer step below the start of a global
array, or past its end. `native-forms.py` does not look for it yet.

## Narrow returns declared wider

A function defined to return `s16` or `u16` and declared `s32` in another
file builds the same PS1 bytes as the true declaration only when the
caller does not extend the value again. cc1 trusts the callee: its `lh`
or `andi` already left a clean 32-bit value in v0, so the `s32`
declaration is often the only form that matches. Natively (clang, x86)
the callee leaves the upper half of the return register as it was.

Found on 2026-10-28 by the traced drive: field 125 drew black. Its smooth
camera scroll (SCRLA mode 3) runs `FieldCalcEaseInOut`, which reads a
sine table through `FieldEntityGetDirVectorY`; `field_bg.c` declared it
`s32`, so every negative value came back 65536 too high and the scroll
jumped 1400 pixels for its first 64 steps. The fix declares `s16` under
`PLATFORM_PSYZ` and keeps `s32` for the PS1 (fdiff MATCH, 319 OK; the
`s16` declaration alone adds an `sll`/`sra` pair). A sweep of every
declaration against its definition found two more pairs in native files:
`SysMenuSearchItem` and `SysMenuGetInventoryRestrictionMask` return `u16`
and are declared `s32` in `itemmenu.c` and `shopmenu.c`; both now have
the native `u16` declaration. The other hits were MAGIC files, which are
separate overlays, and calls that drop the result.

The same field showed a PSY-Z fault: its GPU backend wrapped a negative
drawing offset into VRAM, so the frame buffer whose Y offset went below
zero stayed black. `tools/psyz` carries a local patch for it (README, "PSY-Z").

## Two native faults the menu check had hidden

The menu check pressed triangle during the opening dialog, so its menu
shots showed the field, and it passed. With the dialog closed first, two
faults showed:

1. The movie lock came too late. A new game clears it in
   `SysSavemapReset`, and the field's first PMVIE ran before the next VSync
   set it again. That PMVIE left a movie load pending for good, and
   `g_FieldMoviePlayed` stayed 1, which keeps the party menu shut. The lock
   now starts set natively (`src/pc/stubs.c`), and `SysSavemapReset` and
   the MVLCK opcode keep it set under `PLATFORM_PSYZ`.
2. The menu hung. `GameMain` waits for the fade with `while (D_80095DD4) {}`;
   on the PS1 the VSync interrupt runs the fade and clears the flag during
   the wait. PSY-Z raises VBLANK only inside `VSync()`, so the native loop
   never ended. The six such waits (`110B8.c`, `field_main.c`, `brom.c`,
   `world.c`) now call `WAIT_VSYNC_CALLBACK()` (`include/game.h`), which is
   `VSync(0)` natively and nothing on the PS1.

The native party menu now opens and draws, and the check fails with
`MENU NOT OPEN` when it does not (`shot_diff.py`). The battle check fails
with `BATTLE NOT DRAWN` when its battle shot is missing.

## The world map

`world.c` and `world2.c` joined the native executable on 2026-10-28.
`src/pc/stubs_world.c` binds the 295 names the world code takes from
assembly to their PS1 addresses: the file's data, its bss (0x800C80C0 to
0x800E5A38) and the RAM areas above the bss up to 0x80116510. A name whose
type holds a primitive cannot stay there, because its native size runs into
the next name. Those got native storage. The table lists what else depends
on the PS1 sizes. Only the first row was seen in a run (the second run, a
crash); the others were read from the source and fixed before the first run.

| Where | Form | Native effect | Fix |
|---|---|---|---|
| `WmLoadPcCharModelIntoMemory` | Packets at a fixed PS1 address (0x8014FC00), room for PS1 primitives up to the map buffers at 0x80156000 | The player's packets ended at 0x801567D0 and broke the header of the first map block; the next block load crashed in `WmLzsDecompress` | Native buffers of 5/4 the PS1 room for these packets and for the set models' (0x80117000) |
| `WmCreatePacketForModelPart` | The second packet buffer starts at the file's `packetBufferSize`, a PS1 size | Each part's two buffers would overlap | The native size, as in `field_model.c` |
| `WmLoadTxzDataAndInit`, `AllocPrims` | Terrain primitives at 0x801BD800 and 0x801DE000, 0x20800 bytes each | Buffer 0 would run into buffer 1 after 3025 triangles | Native storage, the limit as `WM_TERRAIN_PRIMS * sizeof(POLY_GT3)` |
| `InitEffectPool` | The sprite free list linked by 0x74, the PS1 `WorldSprite` | Each sprite's primitives would overwrite the next one's link | `sizeof(WorldSprite)`; the 32 sprites are one native array |
| `WmInitAllEntityStructs` | The free actor list linked by stepping back from `D_8010AC54`, which follows `D_80109F34[14]` | The step would leave the object | The 18 actors are one native array, the names bound into it |
| `D_800C6648`, `D_800C6770`, `D_800C67B8`, `D_800C7314`, `D_800C7364`, `D_800C738C` | Primitives that the file initialises in PS1 layout | Natively zero, and the code sets only some of their fields | `NativeWorldInit` copies them at `WORLD_Main` entry |
| `D_8010B068`, `D_800E56DC` | `DR_MODE` arrays reached by `i * sizeof(DR_MODE)` from a `u8` name | Two native `DR_MODE` would overrun the PS1 room | Native storage |

The pack models (vehicles, ids 32 to 42) keep their PS1 place: their
packets follow the pack file in map buffer 2 up to 0x801BD7FF, and the
native build warns when they pass it. No run has loaded them yet.

## The world entry sweep (2026-10-29)

Each world entry id from 1 to 64 ran once after NEW GAME:
`FF7_OT_CHECK=1 tools/native/native-world.sh we-<id> main <id> 18`, with no
input after the event. All 64 ran to the time limit with exit 0, no
`FF7_OT_CHECK` line and no engine error. The shots after the first measure
0.62 to 0.97 lit, except four ids under the sea (0.20). Each id puts the
player at its own place, and the first-visit save tutorial opens on each.

The sweep's state is NEW GAME's, so the story bits and the vehicles do not
match the field that leads to an id. Field gateways lead to 35 ids (read
from the field sweep traces), and map jumps in the field scripts lead to
some of the others (a byte scan of the scripts for opcode 0x60, which can
also match other bytes):

| Ids | What the world map did | Notes |
|---|---|---|
| 32 to 35, 45, 50 to 53, 59 | The player starts at the world origin, on the sea. | No field gateway leads to them. SICHI jumps to 32, YOUGAN2 to 33, YOUGAN to 34 and the Highwind's bridge (FSHIP_23 to FSHIP_25) to 45, each with position 0, 0. The world map then likely takes the place from the save data, which NEW GAME leaves at zero; this is read from the jumps, not checked. |
| 30, 31, 42, 56 | Cloud starts on foot under the sea, at (143996, -3000, 94815). With input he sinks to y -4084 (mountains are near +3000, the sea near 0), below the drawn sea floor, and the view goes black. | The submarine's rooms jump to 42 and 56 (SUBIN_1A, SUBIN_1B), so in the game the submarine is boarded there. The submarine itself dives and moves natively (`FF7_WORLD_VEHICLE=13`). What the PS1 shows with Cloud on foot there is unknown. |
| 36 to 39 | The player starts aboard a ship at sea, which moves. | The Junon dock, the ship and Costa del Sol jump to them. |
| 8, 11, 17 | Cloud stands in forest and is hidden. | Entry 8 (the Temple of the Ancients) was run again with input: he walks out onto the grass and shows. |
| 4 | A scene starts at once (the impaled serpent near the marsh). | |
| 63, 64 | The snow field opens with Cloud's line about the snow. | |

The first pass lost entries 51 to 62: a probe run of entry 8 built the
same `main` slot at the same time, and `dk.sh` refused the second
container name. `dk.sh` now waits on a per-slot lock (`9e35bc22`), and the
twelve ran again.

## Minigames (2026-10-28)

The seven minigame overlays joined the native build through
`tools/native/native-mini.py`. Their runs found
these forms besides the ones above:

1. A load into a small object (jet). `CdRead` fills whole sectors, so a
   0x44-byte file overwrites the 1980 bytes after its target. On the PS1
   those bytes are variables that the code sets later; natively other
   variables sit there (the world matrix pointer after `g_JetXbinAdr`). A
   small file now goes through a sector buffer natively.
2. A pointer that only the previous overlay set (condor). `D_800BE8BC`
   and `D_8012C75C` lie past the end of the file, and nothing in condor
   writes them: the PS1 reads what the overlay before it left there (after
   a field, field code). Natively that memory is zero; the entry points
   them at objects of its own.
3. A pointer that is NULL until a rider joins (highway): the PS1 reads
   kernel RAM after address 0 ("Reads at address 0").
4. Tables in the file's bytes that hold the PS1 address of a primitive
   that is larger natively (submar's panel tables). The generator finds
   each such word and the entry points it at the native object
   (`MiniPs1Fix`, `src/pc/mini_native.c`).
5. An ordering table spread over struct members (condor's draw buffer:
   one `u_long`, 0x3FF4 bytes, then `ot[2]`) and pointers that step it by
   words or bytes. The members are `OT_TYPE` arrays natively, and the
   pointers `OT_TYPE*` (the same type on the PS1).
6. Primitives written as PS1 words (snobo, snobo2: `prim[1] = ...;
   prim += 5;`). `SNOBO_W(n)` and `SNOBO_N(n)` give the native word and
   length, `SNOBO_TAG` the two native tag words. A typed `->tag =` write
   needs `PSYZ_TAG_WORD` after it, or the native length stays unset.
7. A pointer stepped by PS1 words beside a primitive pointer (submar's
   `coordinates += 6` with `packet++`): `sizeof(POLY_F4) / sizeof(u32)`.
8. GTE stores at PS1 offsets: the native `gte_stsxy3_f3`, `gte_stsxy0_g3`
   and `gte_stsxy12_g3` in `include/psxsdk/inline_c.h` stored at the PS1
   word offsets; they store by member now.
9. A pointer local that the matched C never sets (condor's `baseMatrix`
   and `matrix`: the PS1 passes whatever the caller left in the register
   to `RotMatrix`). Natively the stack slot pointed into the sprite runs,
   and `RotMatrix` wrote a matrix over a draw mode tag; a gdb watchpoint
   found the writer. Natively the pointer gets a local `MATRIX`.
   `native-forms.py` lists these as form U.
10. A `DRAWENV` or `DISPENV` that the file's bytes set up (snobo,
    snobo2: no `SetDefDrawEnv` call). `DISPENV` has the same size
    natively and stays at its PS1 address; a `DRAWENV` is defined in the
    wrapper, and the entry copies its fields before `dr_env`
    (`MiniPs1MapDrawEnv`). The primitive copy shifted them by 4 bytes,
    and the game drew a 40-pixel strip of its first frame.
11. Callbacks in structs that the file's bytes build (snobo and snobo2:
    the object templates `SnoboObjectInit`, copied into an object whose
    `unk38` the frame calls). The words hold PS1 code addresses; the
    generator finds each word in the file's data that holds the address
    of one of the overlay's C functions, and the init of that function's
    file writes the native address there ("code words" in its output).
12. A natively larger object whose type is a tagged struct defined apart
    from its typedef (`struct HighwayBuffer {...};`). The generator read
    only `typedef struct {...} Name;`, so it bound `g_HighwayBuffers` at
    its PS1 address, and the larger native buffers ran over the variables
    after them: `g_HighwayCameraMatrices` held a screen coordinate, and
    `SetRotMatrix` read through it. It reads tagged definitions now.
13. A call with no argument whose callee reads a0 as the caller's caller
    set it (snobo2: `func_800A4870` passes the scratchpad unit to
    `func_800A56B8`, which calls `func_800A5744()`). Natively the call
    passes the unit.
14. A call with no argument whose a0 holds a stack address that a callee
    of the caller left (snobo2: `func_800B1F34` calls `func_800B2110()`
    and `func_800B2260()` after `func_800A1C4C`, whose `AkaoExec` sets
    a0 to its own sp plus 16 for `AkaoGetCommandQueue`). The startup
    code sets sp to 0x80200000, and the frames from `main` down to
    `AkaoExec` give 0x801FFEC8 in the play frame function. The id is the
    low half of it. Natively the calls pass that id.
15. Not a form of the C: a PSY-Z gap (chocobo's HUD and bet windows drew
    striped). On the PS1 the texpage of a textured polygon also becomes
    the current texpage (GP0(E1h) bits 0-8), and a sprite after it uses
    that page. `ch_bet.c` draws a `POLY_FT3` with the page it wants, then
    the `SPRT` windows. PSY-Z kept the page of the last `DR_TPAGE` or
    `DRAWENV`, so the sprites read another page. The fourth PSY-Z patch
    sets the current texpage from each textured polygon, in the GPU, GL
    and software backends.
16. A unit-movement call with no argument (condor `func_800B46D4`): the PS1
    passes the unit on in a0. The native call passes it explicitly. A full
    defender pool also left `unit` unset in `func_800AE0D0`; natively it
    reports the failed placement and closes the placement menu.
17. A packet-link test in the chocobo and highway model lighting paths
    (`func_800B01B0` and `func_800B2F2C`) shifted away the top byte of a
    PS1 tag. Native links are full pointers. The native test reads the full
    link so an address with zero low 24 bits still counts as linked.
18. Highway object allocation returned an unset index when its pool was
    full. Natively it returns -1, and the rider effect skips the failed
    spawn. Four other unset values were unused: the highway rider endpoint
    difference and two jet values. They are set to zero natively.

The follow-up scan covers 33 minigame C files and reports 138 hits: A 47,
C 80, U 3 and X 8. It reports no stopped parses. The native parses of
condor, submar and submar2 still report conflicting declarations, so their
coverage may be incomplete. All 138 leads were reviewed. Condor's guarded
full-pool case still appears as U, as does the bounded snobo2 state.
The PS1 raw zone offsets and the ordering-table forms in the earlier table
are already guarded or use `OT_TYPE` on this tree.

## The field sweep (2026-10-29)

`tools/native/native-fields.sh all 0 786 8` ran every field id after NEW
GAME, the world map ids left out (`summary.txt` in
`~/.cache/ff7-decomp/native/fields-all/`). Of 723 rows, 706 maps loaded,
no map raised an engine error, 28 runs crashed, three maps logged
`FF7_OT_CHECK` lines and three stopped the sweep. Each fault was then run
alone (`fields-probe*`). The PS1 behaviour in the "PS1" notes is read from
the code: no emulator runs here.

| Map | Fault | Result |
|---|---|---|
| 20 ids | The DAT is a placeholder that holds its name (`q_5` and others), or it unpacks to 36 bytes with no pointer table (BLACKBGA, BLACKBGF, BLACKBGG, WHITEBG1). The LZS decoder (`func_80034D5C`) wrote past RAM, or `FIELD_Main` read the triggers at address 0. The PS1 cannot load them either. | Skipped: `tools/native/field-unloadable.py` (92, 102, 107, 108, 113, 114, 215, 217, 221, 265, 346, 357, 403, 410, 571, 685, 743, 769, 770, 776). |
| 93 BLACKBG1 | An init script runs KAWAI before `FieldModelStructInit`, while the model data still holds the MIM bytes at 0x80138250. For this map `modelEntries` is 0, and `OpcodeFuncKawai` writes the type at address 1: kernel RAM on the PS1, a fault natively. | `PLATFORM_PSYZ` NULL test. Loads and draws. |
| 155 MDS7PB_2 | Its script changes to 154. There Cloud's ladder entry asks entity `pinball` (model 8) to climb to (-35, 322, 0), the point its init put it on. Zero steps: `FieldCalcLinearStep` divided 0 by 0 (SIGFPE). The PS1 code runs `break 7` there; what the PS1 does after it is unknown. | Natively a move of zero steps ends at its target (`FieldCalcLinearStep`, `FieldCalcEaseInOut`). 155 and 154 run. |
| 355 CONVIL_1, 436 SHIP_1 | The native models took 505,936 and 485,208 bytes, against a PS1 room of 481,628 and 480,956 (from the end of the model structures to `FIELD_LOAD_BUFFER`, 0x801B0000). The next map's preload loads at 0x801B0000 and overwrote the packets past it. | The field models are built natively in their own area (`NativeFieldModelArea`, `src/pc/stubs_field.c`). 0 OT lines. |
| 606 KURO_3 | KAWAI op 7 (`KawaiSetCustomLighting`) lights each packet in `KawaiSetVertexColorFromLighting`, which writes the colours from `&packets[4]`, the PS1 offset of `r0`. Natively that is the tag's length word. `tools/native/native-forms.py` does not list a byte index into a `u8*`. | `&((P_TAG*)packets)->r0` and a two-word tag test, as in the world map's copy (`src/world/world2.c`). 0 OT lines. |
| 98 BLACKBG6 | Found by the confirming sweep (`fields-all2`), after maps 0 to 97 ran in one process; map 66 (FSHIP_1) then 98 is enough. FSHIP_1 sets the party to Tifa alone. BLACKBG6 then loads no model for loader 0 (Cloud, global model 1), and the loaders after it get entry indexes one lower. `FieldModelLoadBcx` copies a repeated global model from `modelEntries[i]`, where i is the loader index of its first copy: that is now the entry after the first copy, a model not loaded yet or the model itself. The parts and animations of four models kept NULL data pointers, and `FieldModelScalePartVrtxs` faulted. PS1: the same copy reads and scales through address 0 (kernel RAM). | `NativeFieldModelNullData` (`src/pc/stubs_field.c`) gives each NULL pointer a 64 KB zero page and logs one warning line per model (`cfd58dc1`). 66 then 98: global models 2, 3, 6 and 8 copied with 18 or 19 NULL pointers each; the map runs and draws its other models. |
| 396 to 398 JUNBIN1, JUNBIN12, JUNBIN21 | The init of entity `ba` sets the player's idle, walk and run animations to 3, 4 and 5 after a test of bank 2 word 0 against 1008 that the sweep passes. With Cloud as leader the player model has 3 animations, and `HandleKawaiDataInModel` read animation 3 past the table. | Sweep party: with `FF7_BOOT_MAPS_PARTY=1,0,2` (Barret leads) the three maps run. No change. |
| 604, 608, 610 KURO_1, KURO_5, KURO_7 | `FieldEnablePartyModels` loads only the models of the party at load time, Cloud alone. A script sets the party to Cloud and Aeris (PRTYE), then SPLIT moves Aeris, whose model was not loaded (`g_EntityToModel` 0xFF). | Sweep party: with `FF7_BOOT_MAPS_PARTY=0,3,1` the three maps run. No change. |
| 106, 502 | A circle press or the map's script started a battle, and the sweep does not fight. | Loaded and drew. |
| 539 | Circle opened a shop menu, which the sweep does not leave. | Loaded and drew. |
| 348 | The script of 347 held the event command, so the sweep never asked for 348. | Alone: loads and draws. |
| 186, 240, 312, 360, 482, 747 | The map before changed to them by its script. | Alone: each loads and draws. |

The confirming sweep (`fields-all2`, 11:31 to 13:21) ran 93, 155, 355,
436 and 606 with no fault and stopped at the classed maps as before. It
found the BLACKBG6 fault. The last sweep (`fields-all3`, after `cfd58dc1`)
ran in four shards (`FF7_FIELDS_SHARDS=4`), each from NEW GAME, in 30
minutes. Of 723 rows, 697 maps loaded, 20 were skipped, and no map logged an
`FF7_OT_CHECK` line or an engine error. It stopped only at the classed maps
of the table. Shard 1 ran 66 and 98 in one process, and three maps took the
`NativeFieldModelNullData` path: 96 (global model 7, 3 pointers), 98, and
160 (global model 1, 2 pointers). The classed maps were run again on the
same build: the six maps reached by a script each load alone, and 396 to
398 and 604 to 610 run with their party.

The JUNBIN and KURO faults come from the sweep's party, not from a native
form: the C reads past the same tables on the PS1. With a party that the
maps' scripts expect, all six run natively.

With `FF7_TRACE=1` a model whose animation id is past its table logs a
`field anim` line once per map (`NativeTraceFieldAnim`, called from
`HandleKawaiDataInModel`); it found the JUNBIN fault.

An `FF7_OT_CHECK` line names the native object before the bad packet
(`NativeObjectAt`, `src/pc/overlay_reset.c`): `g_FieldRenderData+0x1230` is
an entry of the field's ordering table.
