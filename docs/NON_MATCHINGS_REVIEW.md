# NON_MATCHINGS review: C bodies against the assembly

Commit: I read the bodies at `f50b3f3`. `main` moved to `ab9caa5` while I worked.
This report is for `ab9caa5`. Line numbers are those of `ab9caa5`.

What changed between the two commits, and what I did about it:

- Only `src/mini/snobo2/snobo2.c` and `src/mini/submar/submar.c` changed under `src/` and `include/`.
- The seven guarded bodies in those two files are the same text at both commits. Their line numbers moved.
- The declarations those bodies use did not change. One prototype was added (`func_800A7258`).

Method: I read each C body against its `.s` file, one instruction at a time.
For nine bodies I also wrote the assembly and the C as two Python functions and compared them on random inputs.
Those runs test my reading. They do not run the game code. Nothing was compiled.

## The list and the tree differ

The task lists 35 functions. The tree at `ab9caa5` has 33 guards.
`grep NON_MATCHINGS src` gives 34 lines: 33 guards and one comment (`src/battle/battle3.c:1727`).

Two guards are gone. Merge `f28d3fb` matched both functions with cc1 2.7.2:

- `func_800A6384` (`src/mini/submar/submar.c:846`)
- `func_800A7060` (`src/mini/submar/submar.c:953`)

The build now checks both. I read their guarded bodies at `f50b3f3` and found SAME for both.
They are in the table for the record. They are not in the counts.

## Counts

| Verdict | N | H | Total |
|---|---|---|---|
| SAME | 19 | 14 | 33 |
| DIFFERS | 0 | 0 | 0 |
| NOT VERIFIED | 0 | 0 | 0 |

Six of the SAME verdicts hold under a condition (five conditions; two functions share condition 5).
The section "SAME with a condition" gives the evidence.
In each case the assembly and the C differ on an input or state that I found no way to reach.
A stricter reader can count those six as DIFFERS.

## Table

Class N is a near match of compiled code. Class H is a body for handwritten assembly.
"Instructions" counts instruction lines in the `.s` file, delay slots and `nop` lines included.

| File (guard line) | Function | Class | Instructions | Verdict |
|---|---|---|---|---|
| src/battle/battle.c:293 | func_800A2BF4 | N | 52 | SAME |
| src/battle/battle1.c:489 | BattlePlayerSetDefaultRot | N | 56 | SAME |
| src/battle/battle1.c:809 | BattleInitModelsAnimAndColor | N | 117 | SAME |
| src/battle/battle1.c:1444 | BattleUnitInitBonesAndMatrixes | N | 81 | SAME |
| src/battle/battle1.c:2330 | func_800C2704 | N | 88 | SAME |
| src/battle/battle2.c:2115 | func_800D3354 | H | 49 | SAME |
| src/battle/battle2.c:3038 | BattleEffectSpriteAdd | H | 77 | SAME (condition 1) |
| src/battle/battle2.c:3580 | func_800D83A4 | H | 49 | SAME |
| src/battle/battle3.c:133 | func_800D9BF4 | N | 126 | SAME |
| src/battle/battle3.c:1556 | BattleMenuDrawSlotNameList | N | 73 | SAME |
| src/battle/battle3.c:1721 | BattleMenuIsMateriaColorBanned | N | 25 | SAME |
| src/field/field_kawai_char_model.c:758 | KawaiFadeModelColor | N | 190 | SAME |
| src/field/field_model.c:884 | FieldModelPrepareRender | H | 168 | SAME |
| src/field/field_model.c:935 | FieldModelAddToRender | H | 594 | SAME |
| src/field/field_model.c:1133 | FieldModelAnimCalcMtrxs | H | 562 | SAME (condition 4) |
| src/main/34F3C.c:250 | func_80036190 | N | 43 | SAME |
| src/main/34F3C.c:268 | func_80036244 | N | 21 | SAME (condition 3) |
| src/menu/statmenu.c:215 | func_801D14E0 | N | 103 | SAME |
| src/mini/condor/condor.c:820 | func_800A6430 | N | 99 | SAME |
| src/mini/condor/condor.c:1775 | func_800AFED4 | N | 136 | SAME |
| src/mini/snobo2/snobo2.c:1373 | func_800A66D0 | N | 97 | SAME |
| src/mini/snobo2/snobo2.c:1466 | func_800A7258 | N | 77 | SAME |
| src/mini/snobo2/snobo2.c:2605 | func_800AC42C | N | 85 | SAME |
| src/mini/submar/submar.c:614 | func_800A3534 | H | 48 | SAME (condition 5) |
| src/mini/submar/submar.c:669 | func_800A35F4 | H | 64 | SAME |
| src/mini/submar/submar.c:1003 | func_800A9914 | H | 48 | SAME (condition 5) |
| src/mini/submar/submar.c:1010 | func_800A99D4 | H | 64 | SAME |
| src/world/world.c:3086 | func_800AA304 | N | 159 | SAME |
| src/world/world.c:5239 | func_800B39B4 | H (see note) | 163 | SAME |
| src/world/world.c:7867 | WmUiMapCreate | N | 149 | SAME |
| src/world/world.c:7946 | func_800BCA78 | H | 45 | SAME (condition 2) |
| src/world/world.c:7985 | func_800BCB2C | H | 47 | SAME |
| src/world/world.c:8031 | func_800BCECC | H | 150 | SAME |
| src/mini/submar/submar.c (guard gone) | func_800A6384 | N | 24 | SAME at f50b3f3, now matched |
| src/mini/submar/submar.c (guard gone) | func_800A7060 | N | 85 | SAME at f50b3f3, now matched |

Notes on class:

- `func_800B39B4`: the source comment and spimdisasm call it handwritten. The assembly reads like compiler output
  with inline GTE macros (`lwc2 $0`, `lwc2 $1`, `mvmva 1,0,0,0,0`, `swc2 $25` to `$27` at 800B3A54 to 800B3A78,
  around normal `jal` calls). I kept class H because the C body uses `ApplyMatrix` and is written for the native build.
- `func_80036244`: class N. The source comment says the assembly is most likely hand-edited.
- `func_800A3534` and `func_800A9914`: class H. Hand-edited compiler output: no divide check, a `nop` between `div` and `mflo`.
- `func_800A9914` and `func_800A99D4` have the same instruction words as `func_800A3534` and `func_800A35F4`,
  except the relocated `j` targets. Their C bodies call the first copies.
- `func_800D83A4` has the same instructions as `func_800D3354`.

## DIFFERS

None.

## NOT VERIFIED

None. Every body was read to its last instruction. The limits of that reading are in "What I did not check".

## SAME with a condition

### Condition 1: BattleEffectSpriteAdd (src/battle/battle2.c:3038)

The assembly clears the top byte of the ordering-table entry. The C keeps it.

Assembly:

    /* 800D62D8 */ lui  $v0, (0xFFFFFF >> 16)
    /* 800D62DC */ ori  $v0, $v0, (0xFFFFFF & 0xFFFF)
    /* 800D62F0 */ and  $v0, $a3, $v0
    /* 800D62F4 */ sw   $v0, 0x0($a1)

C, line 3071:

    addPrim(&ot[z >> (16 - otLen)], poly);

`addPrim` (`include/psxsdk/libgpu.h:96`) writes the 24-bit `addr` field only. The `len` byte of the entry stays.

The results differ when the entry has a top byte that is not zero. I found no such state:

- The three C callers pass `g_cDb->unk70` (battle2.c:2266, 2292) and `&g_cDb->unk4080[1]` (choco0.c:484).
- `ClearOTagR` clears both tables (battle1.c:938, 939). A cleared entry has a zero top byte.
- `grep` found no `jal BattleEffectSpriteAdd` in `asm/us`. Overlays that are not split yet were not searched.

The rest of the body is equal: the packed corner sums, the three `rtpt` points and the `rtps` point,
the two one-pixel widenings (800D6304 to 800D6320, C lines 3074 to 3079), the packed uv sums, and the return value.
A Python cross-check of the packed sums ran 400000 cases with 0 differences.

### Condition 2: func_800BCA78 (src/world/world.c:7946)

On the first pass the assembly can use an unset register and can write below the scratchpad. The C skips that pass.

Assembly, first pass. `$t4` starts at 0. `$t6` is never set before the loop:

    /* 800BCA8C */ ori   $t4, $zero, 0x0
    /* 800BCAB0 */ subu  $t4, $t4, $a1
    /* 800BCAB4 */ addiu $t0, $t0, 0x8
    /* 800BCAB8 */ blez  $t4, .L800BCB14
    /* 800BCAC0 */ sll   $t6, $t6, 16
    /* 800BCAFC */ lh    $t5, -0xE($t0)
    /* 800BCB10 */ sh    $t5, -0xE($t0)

On the first pass `$t0` is 0x1F800008, so the `lh` and `sh` address is 0x1F7FFFFA.
That is 6 bytes below the scratchpad. It is in the expansion region, where no RAM is.
The branch at 800BCAB8 is not taken on the first pass when `nearDepth` (`$a1`) is negative.

C, lines 7965 and 7966:

    depth -= nearDepth;
    if (depth > 0 && i != 0) {

The results differ only on the first pass with a negative `nearDepth`: the assembly then reads the caller's `$t6`
and does a 16-bit store to 0x1F7FFFFA. The C does nothing. No scratchpad or RAM byte differs.
I expect the store to have no effect on a console with nothing on the parallel port. I did not confirm that on hardware.
`nearDepth` comes from `func_800A32F4()`, which returns `D_800E5678`. The sign of that value is unknown to me.

From the second pass on, the two are equal: 122 vertices are copied, and pass i lowers vertex i - 1
with the depth and screen x of vertex i - 1. The last vertex is never lowered.

### Condition 3: func_80036244 (src/main/34F3C.c:268)

The assembly uses all 32 bits of the frame argument. The C takes `u16 frame`.

Assembly:

    /* 80036248 */ sll  $v0, $a1, 3

C, lines 271 and 276:

    s32 func_80036244(void* anim, u16 frame) {
        hdr = (u8*)(frame * 8 + ((s16*)anim)[1] * 4);

The results differ when the caller passes a frame of 0x10000 or more. Both callers are C (`src/ending/ending.c:1830, 1847`)
and pass `spr->frame` through the `u16` prototype in `include/game.h:1470`. No assembly caller exists in `asm/us`.

### Condition 4: FieldModelAnimCalcMtrxs (src/field/field_model.c:1133)

The assembly cuts two partial products to 16 bits before it uses them again. The C keeps them as `s32`.

Assembly, model branch (the bone branch repeats the pattern):

    /* 800AEFD4 */ gpf   1
    /* 800AEFDC */ mfc2  $t1, $25
    /* 800AEFE4 */ andi  $t1, $t1, 0xFFFF
    /* 800AEFE8 */ mfc2  $t2, $26
    /* 800AEFF0 */ andi  $t2, $t2, 0xFFFF
    /* 800AEFF8 */ mtc2  $t1, $9
    /* 800AF000 */ mtc2  $t2, $11

IR1 and IR3 are 16-bit signed registers, so the two products go back in as 16-bit values.

C, lines 1145 and 1146:

    s32 sinXsinY = (sinX * sinY) >> 12;
    s32 sinXcosY = (sinX * cosY) >> 12;

The results differ when a product needs more than 16 signed bits. That needs a table value above 4096 in size.
The table `D_800DF120` holds values from -4096 to 4096 (`src/field/field_kawai_char_model.c:88`, 256 pairs).
Python cross-check: 0 differences in 1186432 triples of real table entries, and 0 in 200000 random cases
inside that range. With free 16-bit values, 152957 of 200000 cases differ.
So the C is right for this table and wrong as a general formula.

### Condition 5: func_800A3534 and func_800A9914 (src/mini/submar/submar.c:614, 1003)

One input pair divides by zero: y = 0 and x = 0x80000000.

Assembly. `negu` leaves 0x80000000 as it is. The swap then puts 0 in the divisor. The divide does not trap:

    /* 800A3548 */ negu  $v1, $a1
    /* 800A3550 */ slt   $v0, $a2, $v1
    /* 800A356C */ addu  $a3, $v1, $zero
    /* 800A3570 */ addu  $v1, $a2, $zero
    /* 800A3594 */ sll   $a2, $a2, 10
    /* 800A359C */ div   $zero, $a2, $v1
    /* 800A35A4 */ mflo  $v1
    /* 800A35A8 */ andi  $v1, $v1, 0x3FF

An R3000 divide of 0 by 0 gives a quotient of 0xFFFFFFFF. The function then returns `0x400 + ratan_tbl[0x3FF]`.

C, lines 629 and 649:

    absX = -absX;
    angle = LIBGTE_RATAN_ratan_tbl[(absY / absX) & 0x3FF];

In C the negation of 0x80000000 and the division by zero are both undefined. A native build traps on the divide.
`func_800A9914` calls `func_800A3534`, so it has the same case.

I found no way to reach that input from `func_800A32C8`. Its first call passes a length that is 0 or more
(800A34C4 to 800A34D4: `lhu`, `sllv`, `sra 12`). Its second call passes two components of a vector
that `func_800A35F4` has just scaled to length 0x1000 (800A34E0, 800A34E4).
`func_800A96C8` calls `func_800A9914` twice (800A98B4, 800A98CC). I did not read how it builds the arguments.

For every other input the two are equal. Python cross-check: 300000 random cases, 0 differences.

## Port notes

General:

1. Signed overflow wraps in the original. A Rust port needs wrapping operations at these places:
   the negations in `func_800A3534` (submar.c:626, 629), the sum of squares in `func_800A35F4` (submar.c:678),
   `drop * drop` in `func_800BCA78` (world.c:7971, 7972), and the products in `func_800BCECC`.
2. Many bodies read or write the PS1 scratchpad at fixed addresses (0x1F800000 and up). The port needs one shared buffer for it.
3. Several bodies cast pointers through `s32` or lay prims out with 4-byte pointers. Named below per function.

src/battle/battle1.c:

4. `BattleUnitInitBonesAndMatrixes`, lines 1448 to 1451: `data += *(s32*)data; if (data[-4] == 2)`.
   The word at `D_801590E8` is an offset relative to its own address, inside a loaded file. The test reads the byte 4 before the target.
5. Same function, lines 1453 to 1460: `(BattleModelSub*)&g_BattleModels[actor].stageMatrix`.
   The call writes the parent matrix pointer through another struct type. The write lands at model + 0x170 (`pCameraMatrix`).
6. `func_800C2704`, line 2338: `sprt = (SPRT*)(drMode + 20)`. That is 0xF0 bytes only when `sizeof(DR_MODE)` is 12.

src/battle/battle2.c:

7. `func_800D3354` and `func_800D83A4`: the original takes the four packed points in `$t0` to `$t3` and leaves through
   `jr $at` on a reject (800D3390, 800D3408). The C takes four arguments and returns 1 for that exit.
   The callers `func_800D29D4` and `func_800D7D3C` are still assembly, so nothing calls the C bodies yet.
   The view is 320 by 166: reject when all four x are below 0, or all at 320 or more, or all y below 0, or all at 166 or more.
8. `BattleEffectSpriteAdd`: the table index `z >> (16 - otLen)` has no upper bound. `z` is the TRZ of the current matrix.
   Callers use `otLen` 12 with a table of 0x1000 entries, and `otLen` 0 with `&unk4080[1]`.
9. Same function: x and y are added as one packed word, so a carry out of x reaches y (lines 3053 to 3056). Keep that.
10. Same function: the original uses `add` and `sub`, which trap on signed overflow (800D6290 to 800D6298, 800D6358 to 800D6368).
    The C wraps. A trap needs a y from 0 to 4095 with y plus h at about 4096 or more. I did not check if any sprite reaches that.
11. Same function: when TRZ is 0 or less it returns `prim` unchanged, but `rtpt` has already run. The GTE state has changed.

src/field/field_kawai_char_model.c:

12. `KawaiFadeModelColor`, line 762: `D_800DFE3C[params[1]]` has 16 slots and no bound check.

src/field/field_model.c:

13. `FieldModelAddToRender` uses `gte_ldsz3`, `gte_avsz3` and `gte_stotz` (lines 944 to 946). The PS1 branch of
    `include/psxsdk/inline_c.h` does not define them. PSY-Z does. The body compiles for the native build only.
14. `FieldModelPrepareRender`, line 905: the bone matrix offset is `((boneIndex << 8) | flags) >> 3`.
    The flags byte is part of the offset. The assembly does the same (`(word & 0xFFFF) >> 3`).
15. `FieldModelAddToRender`, line 957: screen vertices sit in the scratchpad from 0x1F800008, 8 bytes each.
    Vertex indices are 8 bits (line 938). An index above 126 is past the 1024-byte scratchpad. Both do the same.
16. Same function, line 994: the polygon list starts where the vertex list ends. `polygonsOffset` is not used.
17. Same function, lines 968 and 986: vertices go through `rtpt` in groups of three, then the rest one at a time with `rtps`.
18. Same function: the assembly reads one polygon word past the last triangle and does not use it. The C does not read it.
19. Same function: a back-facing polygon keeps its packet but gets `tag &= 0xFF000000`. Quad depth is the signed sum
    of four `sz` divided by 16. Triangle depth is the `avsz3` OTZ, so it depends on ZSF3 set elsewhere.
20. `FieldModelAnimCalcMtrxs`, line 1181: `u8 animationId`. The assembly does not mask `$a2`.
21. Same function: `FieldModelAnimScratch` (lines 91 to 94) holds two pointers at 0x0C and 0x10 and `matrices` at 0x20.
    That layout needs 4-byte pointers.
22. Same function, line 1203: `gte_ldlv0(&model->translationX)` reads three `s32` fields as a `VECTOR` and takes 16 bits of each.
23. Same function: the model rotation and the bone rotation use the same three column vectors in a different order,
    and the model one negates a column (lines 1152 to 1165). I checked both branches against the assembly.
24. Same function: the original leaves IR, MAC, FLAG and the colour FIFO changed by `gpf` and `gpl`. The C does not run those commands.

src/main/34F3C.c:

25. `func_80036244`, lines 276 to 281: pointer sums through `(s32)anim`. The native build uses its own copy (`src/pc/main.c:54`).
    `D_8003623C` and `D_80036240` are data words inside `.text`, right before the function.

src/menu/statmenu.c:

26. `func_801D14E0`, line 250: `((s16*)&D_801D1D7C[1])[numColumns - 1]` indexes across `MenuRect` elements.
    `numColumns` 0 reads `D_801D1D7C[0].h`.

src/mini/condor/condor.c:

27. `func_800AFED4` is declared `s32` and has no return statement. The only caller I found (800B019C in `func_800B00F4`) ignores `$v0`.

src/mini/submar/submar.c:

28. `func_800A3534`, line 649: `& 0x3FF` wraps index 1024 to 0. An exact diagonal (|y| equals |x|, not zero) returns 0x400,
    where the true angle is 0x200. The original does the same.
29. Same function: the divisor is zero for one input pair only (y = 0, x = 0x80000000). See condition 5.
    For all other inputs the swap at line 638 makes `absX` the larger one, and line 645 shifts it only when it is above 0x1FFFFF.
30. `func_800A35F4`, lines 673, 674, 699, 703: `D_800AD40C` and `D_800AD58C` are table bases 0x80 bytes before the first real entry.
    Real entries start at 0x800AD48C (square roots) and 0x800AD60C (inverse square roots).
31. Same function: a zero vector reads index 0 of both bases, which is other data (`D_800AD58C[0]` is 0x1BB6, `D_800AD40C[0]` is 0x0080).
    The result is still a zero vector and length 0.
32. Same function: a squared length of 2^31 or more makes `sum` negative and the index negative. Both then read before the bases.
    That needs components near the 16-bit limit.
33. Same function: only the low 16 bits of each component are used (lines 675 to 677).
34. Same function: the original changes IR0 to IR3, MAC1 to MAC3, LZCS and LZCR. The C does not touch the GTE.
35. `src/mini/submar/submar.c:171` calls `D_800AD40C` an arctangent table. It is the square-root base of note 30.
36. `func_800A7060` (now matched, line 953): `unk12` and `unk16` are not masked on the `unk0 != 0` path before they index `rcossin_tbl`.

src/mini/snobo2/snobo2.c:

37. `func_800AC42C`, lines 2609 to 2633: `prim` is a `u_long*`. Each sprite takes 5 words and the `DR_MODE` takes 3.
    That holds only with a 4-byte `u_long` and a 12-byte `DR_MODE`.
38. Same function, line 2620: a character code below 0x10 indexes before `D_800DF7C4`.

src/world/world.c:

39. `func_800B39B4`, lines 5271 to 5285: reads the scratchpad at 0x1F800000 (`VECTOR` position), 0x1F800010 and 0x1F800018
    (`SVECTOR`), and 0x1F800020 (`u16`). The caller must set them.
40. Same function: the assembly runs `rt` with the translation set to zero by `SetTransMatrix`. The C calls `ApplyMatrix`,
    which adds no translation. The results are equal. The GTE translation stays zero after either one.
41. `func_800BCA78`: see condition 2. Give the first pass no adjustment.
42. `func_800BCB2C`, line 8005: 42 triples are projected in place, 126 entries. `func_800BCA78` copies 122.
    The last 4 entries hold whatever was in the scratchpad.
43. Same function, lines 8008 to 8014: the inside flags of a triple are set one pass late. The last triple keeps zeros.
44. `func_800BCECC`, lines 8054 to 8056: vertex indices are masked to 7 bits and index the scratchpad table.
    The caller `func_800A19FC` puts `point` at 0x1F8003F8, which is entry 127 of that table.
45. Same function, line 8083: `(long long)numerator / normalY` gives the MIPS result for INT_MIN / -1. Rust needs `wrapping_div`.
46. Same function: the reject path of the assembly jumps to `func_800BD124`, which returns 0. The C returns 0 (line 8066).
47. Same function: the original overwrites RT11, RT12, RT22, RT23, RT33, IR1 to IR3 and MAC1 to MAC3. The C leaves the GTE alone.

Comments that disagree with the files:

48. Instruction counts in source comments differ from the `.s` files: `BattlePlayerSetDefaultRot` 76 against 56,
    `func_801D14E0` 116 against 103, `KawaiFadeModelColor` 212 and 211 against 190, `BattleMenuIsMateriaColorBanned` 31 against 25,
    `func_800AFED4` 155 and 156 against 136. I did not find the reason. The verdicts do not depend on it.
49. The guards of `func_800A6384` and `func_800A7060` are gone from `f28d3fb` on.

## What I did not check

- Nothing was compiled or run. No build, no docker, no emulator.
- The Python cross-checks compare my transcription of the assembly with my transcription of the C.
  An error that I made the same way in both would pass.
- PSY-Z internals. I read the wrapper functions for the GTE macros that the handwritten bodies use.
  I did not read the PSY-Z bodies of `mat_vec`, NCLIP, AVSZ3, RTPS, RTPT, `ApplyMatrix` or `SetRotMatrix`.
- Struct layouts. I took field offsets from the offset comments in the headers and from the assembly. No build confirmed them.
- Callers. I read only the call sites named in this report. Overlays that are not split to `asm/us` were not searched.
  `func_800A96C8` (the caller of `func_800A9914`) was not read past its two call lines.
- The effect of a 64-bit build on layouts. I only noted where a body needs 4-byte pointers or a 4-byte `u_long`.
- Hardware behaviour of a write to 0x1F7FFFFA (condition 2).
- The runtime ranges of inputs: `nearDepth`, sprite positions, vertex counts, vector lengths.
- The two functions matched in `f28d3fb` were not read again at `ab9caa5`. The build checks them now.
- Values of `LIBGTE_RATAN_ratan_tbl[0]` and other library tables were taken as the standard libgte values.
