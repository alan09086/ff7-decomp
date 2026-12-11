# NON_MATCHINGS review 2: 17 bodies outside the first review

Date: 2026-10-13.
Commit: I read the bodies at `291d2fd`. `main` moved twice while I worked: to `22946e6`, then to `6c10211`.
This report is for `6c10211`. The line numbers are those of `6c10211`.

What changed from `291d2fd` to `6c10211`, and what I did about it:

- The text of the 17 bodies did not change. Seven of the eight C files did not change at all. `CMakeLists.txt` did not change.
- `src/mini/submar/submar.c` changed at `6c10211`. Three functions became C: `func_800A1814`, `func_800A1BE8` and `func_800A7FC4`.
  One new guarded body came in: `func_800ACA40`. The guard of `func_800A9FD0` moved from line 1426 to line 1541. The task list has 1426.
  I compared the body of `func_800A9FD0` at `22946e6` and at `6c10211`. The text is the same.
- `include/psxsdk/inline_c.h` changed at `6c10211`. It got register-level GTE macros with new names. No body here uses one of them.
  `gte_SetTransMatrix`, which `WmUpdateModelPacket2` uses, got a line break in its assembly text. It loads the same registers.
- `include/game.h` changed in one line at `22946e6` (`AccessoryRecord.equipMask`). No body here uses it.
- A build wrote the `asm/us` files again at 06:31, after I had read them. The split config of these overlays did not change.
  I counted the instructions again after that and compared sample lines. They agree with what I read.
  At the end of the work the 17 `.s` files still held the same instruction words as after that build.

Method: the method of the first review (`docs/NON_MATCHINGS_REVIEW.md`).
I read each C body against its `.s` file, one instruction at a time. Then I read each C statement back to the assembly.
For 11 bodies I also wrote the assembly and the C as two Python functions and compared them on random inputs.
Those runs test my reading. They do not run the game code. Nothing was compiled.

## The list and the tree

The task lists 17 functions. All 17 guards are in the tree. 16 are at the lines the task gives.
`func_800A9FD0` is at submar.c:1541 since `6c10211`.
The tree at `6c10211` has 48 guards: these 17, 30 of the 33 of the first review, and one new one.
The new one is `func_800ACA40` at submar.c:1715. It came in at `6c10211`. It is not in the task list and I did not read it.
`BattleMenuIsMateriaColorBanned`, `func_800D9BF4` and `func_801D14E0` of the first review have no guard any more.

## Counts

| Verdict | N | H | Total |
|---|---|---|---|
| SAME | 14 | 1 | 15 |
| SAME UNDER A CONDITION | 0 | 2 | 2 |
| DIFFERS | 0 | 0 | 0 |
| NOT FINISHED | 0 | 0 | 0 |

"SAME (condition N)" in the table is SAME UNDER A CONDITION. The numbers go on from the first review, which has conditions 1 to 5.
In both cases the assembly and the C differ on an input or a state that no code in the tree produces.
A stricter reader can count those two as DIFFERS.

## Which build compiles each body

| Build | Files | Bodies |
|---|---|---|
| Native executable (`ff7`) | `battle.c`, `battle1.c`, `1C0EC.c` | 4 |
| Native library only (`ff7_lib`) | `world2.c` | 1 |
| No build | `condor.c`, `snobo.c`, `snobo2.c`, `submar.c` | 12 |

`CMakeLists.txt` lists none of the four mini-game files, and the PS1 build does not define `NON_MATCHINGS`.
So no compiler sees those 12 bodies. A mistake in one of them shows up nowhere.

## Table

Class N is a near match of compiled code. Class H is a body for handwritten assembly.
"Instructions" counts instruction lines in the `.s` file, delay slots and `nop` lines included. The total is 1997.

| File (guard line) | Function | Class | Instructions | Verdict | Reason |
|---|---|---|---|---|---|
| src/battle/battle.c:3221 | func_800AD0FC | N | 138 | SAME | Every load, store, branch and call has its C statement. The two limit-bar divides are unsigned in both. |
| src/battle/battle1.c:2935 | func_800C4DC8 | N | 128 | SAME | Offsets 0x90, 0x360 and 0x384, 12 colour bytes, 8 coordinates and the three links, in the same order. |
| src/battle/battle1.c:3328 | func_800C62F4 | N | 110 | SAME | Same loads, GTE moves and stores. The C reads the mask signed, the assembly unsigned; the 16 bits stored are equal. |
| src/main/1C0EC.c:17 | func_8001C3CC | H | 26 | SAME (condition 6) | The assembly loads four words, then stores four. The C copies word by word. They differ when `dst` starts 1 to 15 bytes after `src`. |
| src/mini/condor/condor.c:849 | func_800A2FD4 | N | 163 | SAME | Both copy loops, the two digit bytes, `kind / 6` and `kind % 6`, and the RECT stores agree. |
| src/mini/condor/condor.c:1671 | func_800A7E20 | N | 121 | SAME | Six calls in the same order, a 16-bit store after each, and the arc test branch for branch. |
| src/mini/condor/condor.c:2078 | func_800AC1A8 | N | 188 | SAME | The path lookup, both slope branches with signed divides, and every store agree. |
| src/mini/snobo/snobo.c:924 | func_800A45AC | N | 95 | SAME | Same table offsets (0x374 a section, 0x4E + 8 * n), same angle sums, same nine matrix stores, same return. |
| src/mini/snobo/snobo.c:1048 | func_800A56C4 | N | 97 | SAME | Six 16-bit stores, two calls, three 32-bit stores and the 32-byte copy agree. |
| src/mini/snobo/snobo.c:2220 | func_800AC86C | N | 57 | SAME | Both paths agree. `unk0` is cleared before the call in both. |
| src/mini/snobo/snobo.c:2341 | func_800ACCFC | N | 58 | SAME | Same stores before and after the call, same signed compare. |
| src/mini/snobo/snobo.c:2391 | func_800ACE88 | N | 62 | SAME | Same remainder by 6. `0xFFFF < distance` in the assembly is `distance >= 0x10000` in the C. |
| src/mini/snobo2/snobo2.c:773 | func_800A19C4 | N | 162 | SAME | Eight calls with the same arguments. Both take the section address before the two middle calls. |
| src/mini/snobo2/snobo2.c:3047 | func_800ABF3C | N | 163 | SAME | Both loops, the divide by 10, the word store and the three text calls agree. |
| src/mini/snobo2/snobo2.c:4831 | func_800B0FE4 | N | 153 | SAME | All four paths agree. The slope formula and the unsigned range test give equal results. |
| src/mini/submar/submar.c:1541 | func_800A9FD0 | H | 108 | SAME (condition 7) | The six values stored to the object are equal. The assembly also leaves rows 1 and 2 of the GTE light matrix changed; the C does not touch the GTE. |
| src/world/world2.c:50 | WmUpdateModelPacket2 | H | 168 | SAME | Same matrix loads, three column products, the translation and the call. The C text is that of `FieldModelPrepareRender`, with another callee. |

Notes on class:

- `func_800C62F4`: spimdisasm calls it handwritten. It is compiler output with inline GTE macros
  (`lwc2 $6`, `mtc2 $8`, `dpcs`, `swc2 $22` at 800C63E8 to 800C6408). Class N.
- `func_8001C3CC`: class H. The entry branch of the byte loop has the loop head `lb` in its delay slot.
- `func_800A9FD0`: class H. No stack frame, the argument copied to `$t0`, GTE moves in a fixed order.
- `WmUpdateModelPacket2`: class H. The frame is 0x3C bytes.
- The `.s` file of `func_800ABF3C` starts with a rodata block of six strings. Its 12 lines are not in the count.

## DIFFERS

None.

## NOT FINISHED

None. Every body was read to its last instruction. The limits of that reading are in "Not checked".

## SAME with a condition

### Condition 6: func_8001C3CC (src/main/1C0EC.c:17)

The assembly loads 16 bytes before it stores them. The C stores each word before it loads the next.

Assembly:

    /* 8001C3D8 */ lw    $t0, 0x0($a1)
    /* 8001C3DC */ lw    $t1, 0x4($a1)
    /* 8001C3E0 */ lw    $t2, 0x8($a1)
    /* 8001C3E4 */ lw    $t3, 0xC($a1)
    /* 8001C3EC */ sw    $t0, 0x0($a0)
    /* 8001C3F0 */ sw    $t1, 0x4($a0)
    /* 8001C3F4 */ sw    $t2, 0x8($a0)
    /* 8001C3F8 */ sw    $t3, 0xC($a0)

C, lines 27 to 30:

    dstWord[0] = srcWord[0];
    dstWord[1] = srcWord[1];
    dstWord[2] = srcWord[2];
    dstWord[3] = srcWord[3];

The results differ when `dst` starts 1 to 15 bytes after `src` and `size` is 16 or more.
The first C store then changes source bytes that the C has not loaded yet.
For every other layout the two are equal. That includes `dst` below `src`, and `dst` 16 or more bytes above it.
Python cross-check: 7732 layouts inside that window, all differ. 52268 layouts outside it, 0 differences.

A second point on the same inputs: `lw` and `sw` stop an R3000 with an address error when the address is not a multiple of 4.
The C copies such input on a PC. So with `size` 16 or more, retail needs both pointers aligned.

No caller breaks either point. There are six call sites:

- `src/battle/battle1.c:252`: to `D_801590E4` from 0x801B0000, 0x8D04 bytes.
- `src/battle/battle1.c:728`: to `D_80103200 + actor * 0xF000` from 0x801B0000.
- `src/battle/battle1.c:731`: to `D_80163F34[actor]` (rows of 0x100C bytes) from 0x801B0000 plus a file offset, 0x1000 bytes.
- `src/battle/battle1.c:737`: to `D_800F8384[slot + 3]` from 0x801B0000. Those pointers start at `D_80130200` and grow by file sizes (lines 282, 296, 300).
- `asm/us/battle/nonmatchings/battle1/func_800BA598.s` at 800BAACC and 800BACB4: 0x34 bytes between 0x1F800254 and `D_80151A24 + actor * 0xB9C`, one call each way.

In all six, `dst` is far from `src`. In the four C calls `dst` is below `src`. Every fixed address is a multiple of 4.
The offset at line 731 and the sizes behind line 737 come from the loaded file. I did not check that they are multiples of 4.
Retail would stop with an address error if they were not.

### Condition 7: func_800A9FD0 (src/mini/submar/submar.c:1541)

The assembly leaves the direction in the GTE light matrix. The C does not write any GTE register.

Assembly. X, Y and Z are the direction, 16 bits each:

    /* 800AA108 */ ctc2  $v1, $8     # L11 = X,  L12 = Y
    /* 800AA11C */ ctc2  $v1, $9     # L13 = Z,  L21 = -X
    /* 800AA134 */ ctc2  $v1, $10    # L22 = -Y, L23 = -Z
    /* 800AA150 */ mvmva 1, 1, 0, 3, 0
    /* 800AA164 */ mfc2  $v0, $25
    /* 800AA168 */ mvmva 1, 1, 1, 3, 0

C, lines 1579 and 1580:

    obj->unk60 = (x * D_800AE8D0.unk2C.vx + y * D_800AE8D0.unk2C.vy + z * D_800AE8D0.unk2C.vz) >> 12;
    obj->unk5C = (x * D_800AE8D0.unk1C.vx + y * D_800AE8D0.unk1C.vy + z * D_800AE8D0.unk1C.vz) >> 12;

What the function stores to the object is equal: `unk50` (three 16-bit parts), `unk58`, `unk60` and `unk5C`.
Python cross-check with the tables from `asm/us/mini/submar/data/D330.data.s`: 800000 random cases, 0 differences.

The results differ in the state left behind. After the assembly, rows 1 and 2 of the light matrix hold the direction and its negative.
IR0 to IR3, MAC1 to MAC3, V0, V1, LZCS, LZCR, FLAG and the colour FIFO are changed too. After the C, the GTE is as it was.
That matters when later code reads light matrix rows 1 or 2 before it sets them. I found no such code in SUBMAR:

- One caller: `func_800AA1D0` (800AA37C). It writes the rotation matrix and the translation only (800AA6B8 to 800AA6EC).
- Four functions in `asm/us/mini/submar` read the light matrix (`mvmva` with the light matrix, or `nccs`):
  `func_800A9FD0`, `func_800A36F4`, `func_800A9CB0` and `func_800A1F9C`.
- `func_800A36F4` writes `$8`, `$9` and `$10` first (800A3D80, 800A3D94, 800A3DAC).
- `func_800A9CB0` writes `$8` and `$9` first (800A9EFC, 800A9F00) and reads MAC1 only (800A9F1C). MAC1 needs row 1 only.
- `func_800A1F9C` writes `$8` and `$9` first (800A2460, 800A2464; 800A2B68, 800A2B6C). Its two `mvmva` read MAC1 only (800A2504, 800A2CA0).
- The two `nccs` of `func_800A1F9C` (800A2618, 800A2DB8) do read row 2. L22 and L23 are then what `func_800A36F4` or `func_800A9FD0` left.
  Row 2 gives the intensity of light 2. Light 2 has no colour at that point:
  the function writes `$16`, `$17` and `$19` with LR2, LR3 and LB2 zero (800A2604 to 800A260C, 800A2DA4 to 800A2DAC),
  and `$18` and `$20` (LG2, LG3, LB3) are written only in `func_800A1814` (800A1AA4, 800A1AAC), from `D_800AD3EC`.
  `func_800A1814` is C since `6c10211`. That write is `gte_SetColorMatrix(&D_800AD3EC)` at submar.c:521.
  `D_800AD3EC` is eight zero words in the data file. Only `func_800A1814` names it, and it only reads it (submar.c:517 to 521).
  So row 2 changes no colour. It can change FLAG, which nothing reads before the next GTE command.
- I searched the assembly files of `291d2fd`. The three functions that became C at `6c10211` were assembly then, so the search covers them.

One thing I checked and found no condition in: the GTE adds the three products of a dot product in 44 bits, the C in 32.
The direction has a length of 4093 to 4129. With a squared length of 2^31 or more it is longer, about 10000 at most (see note 93).
A 16-bit vector has a length of 56756 at most. So a sum stays under 2^30 and fits 32 bits for every input.

## Port notes

The numbers go on from the first review, which ends at 49.

General:

50. Signed overflow wraps in the original. C leaves it undefined, and the native build has no `-fwrapv`. A Rust port needs wrapping operations at these places:
    `tmpDamage * 300` and `gain * mult` in `func_800AD0FC` (battle.c:3254, 3260), the sum of squares in `func_800A9FD0` (submar.c:1549),
    and the product in `SNOBO_SLOPE` (snobo2.c:3915, used at line 4887). That product passes 32 bits when `z >> 12` is more than about 94900 away from 45122.
51. Fixed addresses. Scratchpad: 0x1F800000 (the view of `func_800A56C4` and `func_800A19C4`, the work area of `func_800ABF3C` and `func_800B0FE4`,
    the matrix of `WmUpdateModelPacket2`) and 0x1F800020 to 0x1F80002F (`func_800C62F4`). Loaded files: 0x80180000, 0x80190040, 0x80198080 and 0x80199040 (condor), 0x801B0000 (battle).
52. `SnoboObject` keeps numbers in pointer fields: `unk3C` is a table index in `func_800AC86C`, an angle step in `func_800B0FE4` and a position in `func_800ACE88`;
    `unk44` is a count in `func_800ACE88`. The struct layouts in the four mini-game files hold only with 4-byte pointers.

src/battle/battle.c:

53. `func_800AD0FC`, limit bar: the gain is `tmpDamage * 300 / maxHP`, then `gain * mult / limitBreakHPDivisor` is added to the bar.
    Both divides are unsigned (`divu` at 800AD288 and 800AD2D8). `mult` is 8.8 fixed point: 0x100, or 0x200 with Fury, or 0x80 with Sadness.
    The bar stops at 0xFF. That compare is signed (line 3261).
54. Same function, order: HP changes first. Then the death bit is set when HP went from not zero to 0 (line 3241).
    Then `func_800A2DB0()` runs when `unk90 & 0x2000`. The limit code reads `g_CurrentAction` again after that call.
55. Same function: the MP path stores 16 bits (line 3236) and ends. An MP hit sets no death bit and fills no limit bar.
56. Same function: a `maxHP` of 0 stops retail with `break 7` (800AD294). A `limitBreakHPDivisor` of 0 sets error 0x22 and leaves the bar (line 3252).
57. `SysAddSubWithMaxMinBound` has no prototype in any header. `src/main/btlinit.c:100` defines it. battle.c calls it as an implicit `int` function.
    All four arguments and the result are 32 bits, so the call works. A prototype would remove the risk.

src/battle/battle1.c:

58. `func_800C4DC8`, lines 2947, 2949 and 2975: `drMode + 12`, `drMode + 72` and `poly + 1` are 0x90, 0x360 and 0x384 bytes
    only with a 12-byte `DR_MODE` and a 36-byte `POLY_G4`. The native headers give the tag two words (`O_TAG` under `__psyz`), so the offsets differ there.
    The three primitives do not overlap in either layout. Each band takes 0x384 bytes of the buffer for 60 bytes of primitives.
59. Same function: the link order into `g_cDb->unk40EC[0]` is second draw mode, quad, first draw mode (lines 2972 to 2974).
    The GPU then gets them the other way round: draw mode 0x40, the quad, draw mode 0x20.
60. Same function: only the low 16 bits of x, y, w and h are used. `colors` is read as bytes: byte 0 for the top edge, byte 1 for the bottom edge.
61. `func_800C62F4`: a 5-bit colour goes to 8 bits by `<< 3`, through GTE DPCS toward the far colour with IR0 = `blendAlpha`, and back by `>> 3`.
    Bit 15 is set on every colour written. Colour 0 of each of the three palettes is not written.
62. Same function, line 3345: `&D_80158D0C[arg0 * 0x18]` is 0x60 bytes a model only with a 4-byte `u_long`.
63. Same function: the code byte of the input colour (0x1F800023) is never set. DPCS copies it to the output (0x1F800027), which is not read.

src/main/1C0EC.c:

64. `func_8001C3CC` copies forward: 16 bytes a pass while 16 or more remain, then single bytes. See condition 6 for overlap and alignment.
65. The assembly reads one byte that it does not copy when the byte loop has nothing to do (`lb` at 8001C410, in the delay slot of the `beqz` at 8001C40C).
    That happens for a size of 0 or a multiple of 16. The byte is the one after the source. Nothing is stored. The C does not read it.

src/mini/condor/condor.c:

66. `func_800A2FD4` reads the image file at fixed addresses: 0x80190040 + 0x7000 (the empty panel), 0x80199040 (the pictures) and 0x80198080 (the digits).
    A row is 0x80 bytes. A picture is at column `kind / 6` (32 bytes a column) and row `kind % 6` (0x800 bytes a row).
    The body holds the addresses in `s32` (lines 860, 894, 895). That needs 32-bit pointers.
67. Same function: the panel is 11 words by 16 rows. A row is 8 picture words, two digit words and one zero word. It loads to the rectangle (0x3AA, 3, 0x16, 0x10).
68. Same function: both digits are 0xB when `index` is -1. A first digit of 0xFF becomes 0 (line 888).
    When `index` is not -1 the function writes `D_8012C53C` and `D_8012C430`, the inputs of `func_800A3260`.
69. Same function: `D_800BE8C0[index]` and `D_8012BA68[kind]` have no bound check. The second is read only when `D_8012C3EC` is 7.
70. `func_800A7E20`: angles are 0x1000 to the full turn and are compared as `s16` with no wrap. The third angle gets + 8 in the first test only (line 1682).
    The function writes `D_8012C5A4`, `D_8012C5A8` and `D_8012C5AC`. It calls `func_800A7BF4` three times, and three more times only when the first test says inside.
    Each call writes the eight globals `D_8012C544` to `D_8012C568`. The return value 1 means outside.
71. `func_800AC1A8`: `unk24` holds the path number in the high byte and the step in the low byte. `unk24++` (line 2106) carries from step 255 into the path number.
    Word 2 of the file at 0x80180000 is the byte offset of a list of 16-bit byte offsets, one for each path. A path is a list of 16-bit points.
    The low byte of a point is x / 16. The high byte is (0x400 - y) / 16. A low byte of 0xFF ends the path: `unk34` = 0x800 and bit 0 of `unk04` is cleared.
72. Same function: the direction is a slope pair in 8.8 fixed point: 0x100 on the longer axis and `(shorter << 8) / longer` on the other, 1 in place of 0, then the signs.
    The divide is signed and cuts toward zero. `unk58` and `unk5A` keep 16 bits. The eight globals of note 70 keep the values.
73. Same function: a unit with `unk06` under 16 has no path. It gets the direction (0, 0x100) and zero in `unk24`, `unk26` and `unk28`.

src/mini/snobo/snobo.c:

74. `func_800A45AC`: angles have 12 bits. The course angle is taken modulo 0x800, half a turn. The turn is `((0x800 - (angle - course)) * 2) & 0xFFF`.
    The speed vector, with 32-bit parts, is turned in place about Y by `ApplyMatrixLV` and a 4.12 matrix from `rcossin_tbl`. `ratan2` takes `vx` first, then `vz`.
75. Same function, line 940: `unk8[(s16)(D_801027C8 / 6) + 8]` has no bound check. The array has 49 entries, so `D_801027C8 / 6` must stay under 41.
    The value read is the `pad` word of that point.
76. `func_800A56C4`: positions are 20.12. The code shifts by 12 and stores 16 bits, so a difference outside 16 bits wraps.
    The Y angle is cut to 12 bits (line 1056). The X and Z angles are not. The view is the scratchpad at 0x1F800000 (caller at line 417). The matrix is copied to `D_801027F4`.
77. `func_800AC86C`, line 2231: `obj->unk3C` is read as a number and indexes `D_800DBD20` with no bound check. `D_801027C0` has 16 bits and wraps.
    `rsin(frame << 5) << 1` is added to `unk2C` each frame. `frame` is the 16-bit counter `unk84`.
78. `func_800ACCFC`, order: `unk1`, `unk70`, `unk6C` and `unk74` are stored before the sound call (line 2350). `unk4`, `unk6` and `D_80101190` are stored after it.
    `unk2C > unk34` is a signed compare. It ends the object (`unk0` = 0) before the position update.
79. `func_800ACE88`, line 2409: `(animation >> 1) % 6` keeps the sign of `animation`. A negative `unk48` would index before `D_800DBDBC`. `unk48` only goes up in this function.
    The absolute value of 0x80000000 stays negative and passes the `< 0x10000` test, in both.

src/mini/snobo2/snobo2.c:

80. `func_800A19C4`: the section address is taken before `func_800A2560()` and `func_800A2794(0)` (line 787). `D_801069CC` is read again after them (line 790).
    Keep that order if one of the two calls can change `D_801069CC`.
81. Same function: `D_800E1930` points at entries 42 to 48 of the section before (line 792), or at entries 0 to 6 of this one.
    A corner number under 7 gets its height from that row, less the height of the row's first point (line 800). Other corners keep the section's height.
82. Same function: `unk18 = (height + unk1C[D_801069CC].vy) << 12` is 20.12. `func_800AA048` gets `D_801069CC` as a second argument that its prototype does not have (line 805).
    When `unk12` is 9 or more, `func_800A5A9C` does not run and `unk60` and `unk5C` are 0.
83. `func_800ABF3C` writes into the text buffers that `D_800DF760[i]` point to: bytes 0 to 2, or the word 0x2F303031 for 100 points or more (line 3072).
    That word is "100/" in little-endian order. It needs a buffer at a multiple of 4 on the PS1. Byte 3 changes on that path only. '@' (0x40) is the blank.
84. Same function, line 3067: `D_80106AF4[D_80106A28 - 1]` reads `D_80106AF3` when `D_80106A28` is 0.
    Line 3069 reads four 16-bit words from `D_80105390` on. The fourth is `D_80105396`.
85. Same function: when it becomes C, the rodata block `D_800A0418` of its `.s` file goes away. The block also holds "5TH." to "1ST." (0x800A0420 to 0x800A0440), which `D_800DF7A8` points to.
86. Same function: the rows shown are `((time - 0x10) >> 4) + 1`, 5 at most. Row 3 blinks: the frame counter and 0x1F, folded at 0x10, times 2, plus 0x60, as a grey.
    The frame height is `time << 4`, 0x100 at most. A height of 0 makes no call. A negative `time` passes a negative height to `func_800AC580`, in both.
87. `func_800B0FE4`, line 4868: `obj->unk3C` is read as a number, the angle step. The step vector is (0, old value, -0xC00): `work->unk3A4.vy` is not set.
    With a rotation about Y it reaches `t[1]` only, which is not read.
88. Same function: `t[0] << 4` and `t[2] << 4` are added to the 20.12 position. `SNOBO_SLOPE` divides by 84531 and cuts toward zero.
    The range test is unsigned on `unk28 >> 12`: 0xEFDA0 to 0xF0900 is inside.
89. Same function, lines 4889 to 4894: `unk4 = 0xE3` and `unk6 = 0xE4` are overwritten at once by `unk4 = 0xC9` and the result of `func_800B1588`.
    Retail does the same (800B1204 to 800B122C). Only `unk86 = 1` lasts.

src/mini/submar/submar.c:

90. `func_800A9FD0`: the offset from `D_800AE8D0.unk0` to the object is shifted by 12 and then cut to 16 bits, as the GTE IR registers do.
    An object more than 32767 units away on an axis wraps. `unk50` gets the same 16 bits.
91. Same function: the tables are those of notes 30 to 32 of the first review. The index is the top 8 bits of the squared length after an even shift, 0x40 to 0xFF.
92. Same function: a squared length of 0 reads index 0 of both bases, with a shift of 0. The direction is then 0.
    The length is the low 16 bits of the word at `D_800AD40C`, shifted right by 12 (`lhu` at 800AA0D0, `sra` at 800AA0DC; line 1574).
    That word is not table data. It is 0x80 in the data file, and the game writes it at run time:
    `func_800A7FC4` (submar.c:1481 and 1490) and `func_800A93B4` (`sw` at 800A94E8). The length is 0 while those 16 bits are under 0x1000.
    The assembly and the C read the same 16 bits, so they agree for any value of the word.
93. Same function: a squared length of 2^31 or more is negative as `s32`. The index is then -128 to -64.
    `D_800AD58C` at those indexes is the square-root table (0x1000 to 0x16A0), so the direction is longer than 0x1000, about 10000 at most.
    `D_800AD40C` at those indexes is memory before the table, and before the data file for the lowest ones. `unk58` is then not a length.
    That needs all three parts near the 16-bit limit.
94. Same function: `unk60` uses `D_800AE8D0.unk2C` and `unk5C` uses `unk1C`. Both vectors are read as 16-bit parts.
95. Same function: see condition 7 for the GTE state. A port with a GTE model must write L11 to L23 here. A port with plain math must keep every reader of the light matrix in view.

src/world/world2.c:

96. `WmUpdateModelPacket2`, line 71: the bone offset is `((boneIndex << 8) | flags) >> 3`, flags byte included, as in note 14 of the first review.
    The other path (`kawaiType` is -1) uses `boneIndex * 32`.
97. Same function: the composed matrix is built at 0x1F800000. Its bytes 0x12 and 0x13 are not written.
    `WmUpdatePacketForModelPartWithoutMatrixes` then writes the scratchpad from 0x1F800008 on, so the matrix does not last past the call. The GTE registers hold it.
98. Same function: the assembly reads the first word of the model once (800C08D4: flags, `kawaiType`, `partCount`) and the first word of each part once (800C0910).
    The C reads those fields again in each pass. The assembly also loads a bone column before it stores the product of the column before; the C stores first.
    The two are equal while the callee leaves those two words alone and `partMatrices` does not point into 0x1F800000 to 0x1F80001F.
    `partMatrices` is the packet buffer (line 17). The callee gets the part only and stores to the scratchpad and to packet memory.
    `FieldModelPrepareRender` of the first review has the same C text and the same point.
99. Same function: the body uses `gte_ldclmv`, `gte_stclmv`, `gte_ldlv0` and `gte_stlvl`. `include/psxsdk/inline_c.h` does not define them. `inline_o.h` and PSY-Z do.
    So the body compiles for the native build only. The columns keep 16 bits. The translation takes the low 16 bits of each `t` of the bone and stores a 32-bit result.

Comments that disagree with the files:

100. Instruction counts in source comments differ from the `.s` files: `func_800C62F4` 123 against 110, `func_800A2FD4` 195 against 163,
     `func_800A7E20` 151 against 121, `func_800A45AC` 111 against 95, `func_800A56C4` 137 against 97, `func_800A19C4` 222 against 162,
     `func_800ABF3C` 189 against 163, `func_800B0FE4` 165 against 153. `func_800C4DC8` (128) and `func_800AC1A8` (188) agree.
     I did not find the reason. The verdicts do not depend on it.
101. The project notes said battle sources are built into the library only. `CMakeLists.txt` at `6c10211` has them in the executable.

## Not checked

- Nothing was compiled or run. No build, no docker, no emulator.
- The Python cross-checks compare my transcription of the assembly with my transcription of the C. An error that I made the same way in both would pass.
  The scripts were temporary files and are not kept.
- The cross-checks cover the arithmetic of 11 bodies: all of `func_800AD0FC` and `func_800A9FD0`, the copy order of `func_8001C3CC`,
  and the divides, shifts, masks and compares of `func_800A2FD4`, `func_800A7E20`, `func_800AC1A8`, `func_800A45AC`, `func_800ACE88`,
  `func_800ABF3C`, `func_800B0FE4` and `func_800C62F4`. The other six bodies were read only.
- In the check of `func_800B0FE4` I let the C product of `SNOBO_SLOPE` wrap at 32 bits. C does not promise that (note 50).
- Whether the 12 bodies in the mini-game files compile. No build compiles them.
- PSY-Z internals. I read the PS1 forms of the GTE macros. I did not read the `Psyz_Gte*` functions, `SetRotMatrix`, `ApplyMatrix`, `ApplyMatrixLV`, `ApplyMatrixSV`, `RotMatrix`, `ratan2`, `rsin` or `SetDrawMode`.
- Struct layouts. I took field offsets from the offset comments in the sources and from the assembly. No build confirmed them.
- Callers. I read only the call sites named in this report. Overlays that are not split to `asm/us` were not searched.
  `func_800BA598` and `func_800AA1D0` were read only around their calls. `func_800A1F9C` was read in its two lighting blocks only.
- Condition 7: I searched for readers of the light matrix in `asm/us/mini/submar` only. Code of the main executable that SUBMAR calls was not searched.
  That `D_800AD3EC` stays zero rests on a text search for its name. A write through another symbol plus an offset would not show up.
  The retail addresses given for `func_800A1814` come from its `.s` file of the 06:31 build. The function is C now, and a later split may remove that file.
- `func_800ACA40` (submar.c:1715), the guarded body that came in at `6c10211`, was not read. Nor were the three functions that became C at that commit; the build proves those.
- The cross-check of `func_800A9FD0` used the word at `D_800AD40C` as the data file has it (0x80). For other values of that word I have the reading of note 92 only.
- Condition 6: the file offset at battle1.c:731 and the file sizes behind battle1.c:737. The address error on an unaligned `lw` is the documented R3000 behaviour; I did not test it.
- The effect of a 64-bit build on layouts. I only noted where a body needs 4-byte pointers, a 4-byte `u_long` or a 12-byte `DR_MODE`.
- The ranges of inputs at run time: `D_801027C8`, `D_80106A28`, `unk48`, `kind`, `index`, object distances, damage values.
- The `asm/us` files as they were before 06:31 are gone, so I could not diff them against the new ones.
  I compared the instruction counts of all 17 files and sample lines of three.
- The 30 bodies of the first review that still have a guard were not read again.
