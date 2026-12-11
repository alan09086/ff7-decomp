//! PSYQ=3.3 CC1=2.6.3

// This effect reads the volatile pause flag.
#define FF7_PAUSE_FLAG_VOLATILE
#include "common.h"
#include "../battle/battle.h"
#include <psxsdk/inline_c.h>

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 Scale;
    /* 0x0E */ char pad0E[0x6];
    /* 0x14 */ s16 unk14;
    /* 0x16 */ char pad16[0xA];
} Lv4JibakData;
extern u16 D_801B888C[2];
extern Lv4JibakData g_BattleEffectSlots[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ char pad10[0x10];
} Lv5DeathData; // size:0x20

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ long interp; // RotTransPers p
    /* 0x8 */ long otz;
    /* 0xC */ long flag;
} Lv4JibakLineWork;

extern void* D_801DC890;
extern char D_801B8890[];
extern char D_801CA890[];
extern Lv5DeathData* D_801DC894;

typedef struct {
    /* 0x00 */ s32 Active;
    /* 0x04 */ s32 Speed;
    /* 0x08 */ s32 Amplitude;
    /* 0x0C */ s32 Acceleration;
    /* 0x10 */ s32 Growth;
    /* 0x14 */ s32 PreviousDistance;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ char pad1C[8];
    /* 0x24 */ SVECTOR SourcePos;
    /* 0x2C */ SVECTOR Pos;
    /* 0x34 */ SVECTOR TargetPos;
    /* 0x3C */ VECTOR Normal;
    /* 0x4C */ VECTOR Tangent;
    /* 0x5C */ VECTOR Direction; // pad holds the angular acceleration
    /* 0x6C */ s32 RadiusSquared;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ s32 unk74;
    /* 0x78 */ SVECTOR Trail[6];
    /* 0xA8 */ char padA8[0x30];
} MatraSegment; // size:0xD8

extern MatraSegment D_801DC8BC[28];
extern s32 D_801DC8A0;
extern s16 D_801DC8B4;
extern s16 D_801DC8B8;
extern s32 D_801DE0F0;
extern VECTOR D_801B8864;
extern u_long D_801B20D4[];

typedef struct {
    /* 0x00 */ s32 Actor;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s32 Count;
    /* 0x10 */ s32 unk10;
} MatraTarget; // size:0x14

extern MatraTarget D_801DE05C[];
extern s32 D_801DE0D4[6];
extern s32 D_801DE0EC;

extern s32 D_801DC898;
extern SVECTOR D_801DC8A4;
void func_801B0574(void);

void func_801B1F38(s32 targetMask, s32 callbackArg);

static void func_801B001C(void) {
    D_801DC890 = g_dbIndex == 0 ? D_801B8890 : D_801CA890;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801DC894 = -1;
    }
}

static void func_801B0070(s32 targetMask, s32 callbackArg) { func_801B1F38(targetMask, callbackArg); }

static s32 func_801B0090(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B016C(s32 angle, MATRIX* matrix, VECTOR* axis) {
    s32 sin;
    s32 cos;
    s32 x;
    s32 y;
    s32 z;
    s32 xx;
    s32 yy;
    s32 zz;
    s32 versine;

    sin = rsin(angle);
    cos = rcos(angle);
    versine = 0x1000 - cos;
    x = axis->vx;
    y = axis->vy;
    z = axis->vz;
    xx = (x * x) >> 12;
    yy = (y * y) >> 12;
    zz = (z * z) >> 12;
    matrix->m[0][0] = xx + (((0x1000 - xx) * cos) >> 12);
    matrix->m[0][1] = ((((x * y) >> 12) * versine) >> 12) - ((z * sin) >> 12);
    matrix->m[0][2] = ((((x * z) >> 12) * versine) >> 12) + ((y * sin) >> 12);
    matrix->m[1][0] = ((((x * y) >> 12) * versine) >> 12) + ((z * sin) >> 12);
    matrix->m[1][1] = yy + (((0x1000 - yy) * cos) >> 12);
    matrix->m[1][2] = ((((y * z) >> 12) * versine) >> 12) - ((x * sin) >> 12);
    matrix->m[2][0] = ((((x * z) >> 12) * versine) >> 12) - ((y * sin) >> 12);
    matrix->m[2][1] = ((((y * z) >> 12) * versine) >> 12) + ((x * sin) >> 12);
    matrix->m[2][2] = zz + (((0x1000 - zz) * cos) >> 12);
}

static void func_801B02E8(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
    VECTOR delta;
    s32 projection;

    delta.vx = point->vx - origin->vx;
    delta.vy = point->vy - origin->vy;
    delta.vz = point->vz - origin->vz;
    projection = (normal->vx * delta.vx + normal->vy * delta.vy + normal->vz * delta.vz) >> 12;
    point->vx -= (projection * normal->vx) >> 12;
    point->vy -= (projection * normal->vy) >> 12;
    point->vz -= (projection * normal->vz) >> 12;
}

static s16 func_801B03C4(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
    VECTOR down;
    s32 pointDot;
    s32 originDot;
    s32 downDot;

    down.vx = 0;
    down.vy = -0x1000;
    down.vz = 0;
    pointDot = point->vx * normal->vx + point->vy * normal->vy + point->vz * normal->vz;
    originDot = origin->vx * normal->vx + origin->vy * normal->vy + origin->vz * normal->vz;
    downDot = (normal->vx * down.vx + normal->vy * down.vy + normal->vz * down.vz) >> 12;
    return (originDot - pointDot) / downDot;
}

static void func_801B04A8(void) {
    Lv4JibakData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801B888C[0] = effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, -(effect->Scale >> 3));
    desc = (SpriteRenderDesc*)((u8*)D_801B888C - 8);
    D_801DC890 = func_800D4D90(desc, g_cDb->unk70, 12, D_801DC890);
    if (effect->AnimationFrame >= 11) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

// Scratchpad work area (0x1F800000) of one ring segment.
typedef struct {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 Depth;
    /* 0x0C */ char pad0C[4];
    /* 0x10 */ SVECTOR Corner0;
    /* 0x18 */ SVECTOR Corner1;
    /* 0x20 */ SVECTOR Corner2;
    /* 0x28 */ SVECTOR Corner3;
    /* 0x30 */ SVECTOR From;
    /* 0x38 */ SVECTOR To;
    /* 0x40 */ s32 Inner[4];
    /* 0x50 */ s32 Outer[4];
    /* 0x60 */ s32 DepthBias;
    /* 0x64 */ s32 BaseColor;
    /* 0x68 */ s32 InnerColor;
    /* 0x6C */ s32 OuterColor;
    /* 0x70 */ char pad70[0x10];
    /* 0x80 */ MATRIX Local;
    /* 0xA0 */ MATRIX Screen;
    /* 0xC0 */ VECTOR Dir;
    /* 0xD0 */ char padD0[0xC];
    /* 0xDC */ s32 Length;
    /* 0xE0 */ VECTOR Axis;
} MatraRingWork;

void func_801B0EE0(MatraRingWork* work, s32 elapsed, s32 duration, s32 reverse);
void func_801B107C(MatraRingWork* work, s32 size, s32 advance);
void func_801B12B8(Unk800A8D04* arg0);
extern s16 D_801DC8AC;

void func_801B0574(void) {
    SVECTOR velocity;
    s32 velocityPad[2];
    SVECTOR point;
    s32 pointPad[2];
    VECTOR direction;
    s32 unused[4];
    MATRIX matrix;
    Lv4JibakData* effect;
    MatraSegment* segment;
    MatraRingWork* work;
    Lv4JibakData* spawned;
    s16 frame;
    s16 state;
    s32 index;
    s32 value;
    s32 i;
    s32 pointIndex;
    s32 count;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    work = (MatraRingWork*)0x1F800000;
    segment = &D_801DC8BC[effect->Pos.vx];
    frame = effect->AnimationFrame;
    if (D_80062D98 != 0) {
        state = 99;
    } else {
        state = segment->Active;
    }
    count = 0;
    switch (state) {
    case 0:
        segment->Active = 1;
        segment->Amplitude = D_801DC8AC + (D_801DC8AC >> 1);
        segment->Speed = (s16)(D_801DC8AC / 10);
        // fallthrough
    case 1:
        velocity.vx = (segment->Speed * segment->Tangent.vx) >> 12;
        velocity.vy = (segment->Speed * segment->Tangent.vy) >> 12;
        velocity.vz = (segment->Speed * segment->Tangent.vz) >> 12;
        segment->SourcePos.vx += velocity.vx;
        segment->SourcePos.vy += velocity.vy;
        segment->SourcePos.vz += velocity.vz;
        value = (rsin((frame + 1) * 170) * segment->Amplitude) >> 12;
        point.vx = segment->SourcePos.vx + ((value * -segment->Normal.vx) >> 12);
        point.vy = segment->SourcePos.vy + ((value * -segment->Normal.vy) >> 12);
        point.vz = segment->SourcePos.vz + ((value * -segment->Normal.vz) >> 12);
        count = 1;
        if (frame == 11) {
            segment->Active = 2;
        }
        break;
    case 2:
        segment->Active = 3;
        segment->Speed = 603;
        segment->Acceleration = rand() % 14 + 16;
        segment->Growth = rand() % 12 + 12;
        segment->unk18 = 0;
        segment->Direction.vx = segment->Pos.vx - segment->SourcePos.vx;
        segment->Direction.vy = segment->Pos.vy - segment->SourcePos.vy;
        segment->Direction.vz = segment->Pos.vz - segment->SourcePos.vz;
        segment->PreviousDistance =
            ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&segment->Direction, &segment->Direction);
        index = func_801B0090(&segment->Normal, &segment->Direction, &direction);
        func_801B016C(index, &matrix, &direction);
        ApplyMatrixLV(&matrix, &segment->Tangent, &segment->Tangent);
        segment->Amplitude = (index << 1) + (index >> 1);
        segment->Normal.pad = segment->Tangent.pad = 4096 / (rand() % 8 + 10);
        segment->Direction.pad = rand() % 8 + 6;
        // fallthrough
    case 3:
        velocity.vx = (segment->Speed * segment->Direction.vx) >> 12;
        velocity.vy = (segment->Speed * segment->Direction.vy) >> 12;
        velocity.vz = (segment->Speed * segment->Direction.vz) >> 12;
        segment->SourcePos.vx += velocity.vx;
        segment->SourcePos.vy += velocity.vy;
        segment->SourcePos.vz += velocity.vz;
        value = (rsin(segment->Normal.pad) * segment->Amplitude) >> 12;
        point.vx = segment->SourcePos.vx + ((value * segment->Tangent.vx) >> 12);
        point.vy = segment->SourcePos.vy + ((value * segment->Tangent.vy) >> 12);
        point.vz = segment->SourcePos.vz + ((value * segment->Tangent.vz) >> 12);
        count = 1;
        segment->Speed += segment->Acceleration;
        segment->Amplitude += segment->Growth;
        segment->Normal.pad += segment->Tangent.pad;
        segment->Tangent.pad -= segment->Direction.pad;
        direction.vx = segment->Pos.vx - segment->SourcePos.vx;
        direction.vy = segment->Pos.vy - segment->SourcePos.vy;
        direction.vz = segment->Pos.vz - segment->SourcePos.vz;
        index = ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&direction, &direction);
        if (index < segment->RadiusSquared || segment->PreviousDistance < index) {
            segment->Active = 4;
            segment->TargetPos = point;
        }
        segment->PreviousDistance = index;
        break;
    case 4:
        segment->Active = 5;
        segment->Speed = frame;
        spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B04A8)];
        if (effect->Pos.vy != 0) {
            BattleAkaoCommand(0x29, BattlePositionToStereoPan(&spawned->Pos), 0xFA);
        }
        spawned->Pos = segment->TargetPos;
        spawned->Scale = (segment->Pos.pad << 12) / 300;
        // fallthrough
    case 5:
        value = segment->unk74;
        segment->Trail[value].pad = 0;
        value++;
        if (value >= 6) {
            value = 0;
        }
        if (value == segment->unk70) {
            segment->Active = 6;
        }
        segment->unk74 = value;
        break;
    case 6:
        effect->StartFrame = -1;
        segment->Active = -1;
        break;
    }
    if (count) {
        index = segment->unk70;
        value = segment->unk74;
        segment->Trail[index] = point;
        segment->Trail[index].pad = 1;
        index++;
        if (index >= 6) {
            index = 0;
        }
        if (index == value) {
            segment->Trail[index].pad = 0;
            value = index + 1;
            if (value >= 6) {
                value = 0;
            }
        }
        segment->unk70 = index;
        segment->unk74 = value;
    }
    pointIndex = segment->unk74;
    work->To = segment->Trail[pointIndex];
    work->From = work->To;
    work->BaseColor = work->InnerColor = 0xC0C0C;
    work->From.vx -= 100;
    work->From.vy -= 100;
    work->From.vz -= 100;
    func_801B107C(work, 12, 0);
    count = 0;
    index = pointIndex;
    do {
        if (index >= 6) {
            index = 0;
        }
        value = index + 1;
        if (value >= 6) {
            value = 0;
        }
        if (!segment->Trail[value].pad) {
            break;
        }
        count++;
        index++;
    } while (1);
    index = pointIndex;
    pointIndex = 1;
    while (1) {
        if (index >= 6) {
            index = 0;
        }
        value = index + 1;
        if (value >= 6) {
            value = 0;
        }
        if (!segment->Trail[value].pad) {
            break;
        }
        work->From = segment->Trail[index];
        work->To = segment->Trail[value];
        for (i = 0; i < 4; i++) {
            work->Outer[i] = work->Inner[i];
        }
        work->DepthBias = work->Depth;
        work->OuterColor = work->InnerColor;
        func_801B107C(work, 48, 0);
        func_801B0EE0(work, pointIndex, count, 0);
        if (pointIndex == count && segment->Active < 4) {
            func_801B12B8((Unk800A8D04*)work);
        }
        index++;
        pointIndex++;
    }
    if (frame >= 55) {
        effect->StartFrame = -1;
        segment->Active = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B0EE0(MatraRingWork* work, s32 elapsed, s32 duration, s32 reverse) {
    s32 innerColor;
    s32 outerColor;
    s32 otIndex;
    s32 i;
    s32 next;
    POLY_G4* poly;

    if (reverse != 0) {
        innerColor = work->OuterColor;
        outerColor = work->InnerColor;
    } else {
        gte_SetFarColor(0x60, 0x60, 0x60);
        // i holds the depth cue before it counts the four quads.
        i = (0x1000 / duration) * elapsed;
        gte_ldrgb(&work->BaseColor);
        gte_lddp(i);
        gte_dpcs();
        gte_strgb(&work->InnerColor);
        innerColor = work->InnerColor;
        outerColor = work->OuterColor;
    }
    poly = D_801DC890;
    otIndex = (work->DepthBias + work->Depth) >> 3;
    i = 0;
    do {
        next = (i + 1) & 3;
        *(s32*)&poly->x0 = work->Inner[i];
        *(s32*)&poly->x1 = work->Inner[next];
        *(s32*)&poly->x2 = work->Outer[i];
        *(s32*)&poly->x3 = work->Outer[next];
        *(s32*)&poly->r0 = innerColor;
        *(s32*)&poly->r1 = innerColor;
        *(s32*)&poly->r2 = outerColor;
        *(s32*)&poly->r3 = outerColor;
        setlen(poly, 8);
        setcode(poly, 0x3A);
        addPrim(&g_cDb->unk70[otIndex], poly);
        poly++;
        i++;
    } while (i < 4);
    D_801DC890 = poly;
}

extern VECTOR D_801B8854;

void func_801B107C(MatraRingWork* work, s32 size, s32 advance) {
    s32 length;

    if (advance != 0) {
        length = SquareRoot0(work->Length) >> 2;
        work->Local.t[0] += (length * work->Dir.vx) >> 12;
        work->Local.t[1] += (length * work->Dir.vy) >> 12;
        work->Local.t[2] += (length * work->Dir.vz) >> 12;
    } else {
        work->Dir.vx = work->To.vx - work->From.vx;
        work->Dir.vy = work->To.vy - work->From.vy;
        work->Dir.vz = work->To.vz - work->From.vz;
        length = ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&work->Dir, &work->Dir);
        work->Length = length;
        func_801B016C(func_801B0090(&D_801B8854, &work->Dir, &work->Axis), &work->Local, &work->Axis);
        work->Local.t[0] = work->To.vx;
        work->Local.t[1] = work->To.vy;
        work->Local.t[2] = work->To.vz;
    }
    work->Corner0.vx = 0;
    work->Corner0.vy = -size;
    work->Corner0.vz = 0;
    work->Corner1.vx = size;
    work->Corner1.vy = 0;
    work->Corner1.vz = 0;
    work->Corner2.vx = 0;
    work->Corner2.vy = size;
    work->Corner2.vz = 0;
    work->Corner3.vx = -size;
    work->Corner3.vy = 0;
    work->Corner3.vz = 0;
    CompMatrix(&g_BattleWorldView.m, &work->Local, &work->Screen);
    gte_SetRotMatrix(&work->Screen);
    gte_SetTransMatrix(&work->Screen);
    gte_ldv3(&work->Corner0, &work->Corner1, &work->Corner2);
    gte_rtpt();
    gte_stsxy3(&work->Inner[0], &work->Inner[1], &work->Inner[2]);
    gte_ldv0(&work->Corner3);
    gte_rtps();
    gte_stsxy(&work->Inner[3]);
    gte_avsz4();
    gte_stotz(&work->Depth);
}

extern s32 D_801B84D0;
extern s16 D_801DC8B0;

void func_801B12B8(Unk800A8D04* arg0) {
    VECTOR scale;
    MATRIX* matrix;
    ModelRenderDesc* desc;
    s32 magnitude;

    matrix = (MATRIX*)&arg0->unk80;
    magnitude = SquareRoot0(arg0->unkDC) >> 2;
    arg0->unk94 = (((magnitude * arg0->unkC0) >> 0xC) + arg0->unk94);
    arg0->unk98 = (((magnitude * arg0->unkC4) >> 0xC) + arg0->unk98);
    arg0->unk9C = (((magnitude * arg0->attackerStatus) >> 0xC) + arg0->unk9C);
    scale.vz = D_801DC8B0;
    scale.vy = D_801DC8B0;
    scale.vx = D_801DC8B0;
    ScaleMatrix(matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, matrix, (MATRIX*)&arg0->unkA0);
    gte_SetRotMatrix((MATRIX*)&arg0->unkA0);
    gte_SetTransMatrix((MATRIX*)&arg0->unkA0);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801B84D0;
    desc->flags = MODEL_DEPTH_CUE;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    D_801DC890 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801DC890);
}

static void func_801B1428(Lv4JibakLineWork* work, SVECTOR* from, SVECTOR* to, s32 color) {
    LINE_G2* line;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    line = D_801DC890;
    work->otz = RotTransPers(from, (long*)&line->x0, &work->interp, &work->flag);
    RotTransPers(to, (long*)&line->x1, &work->interp, &work->flag);
    *(s32*)&line->r0 = color;
    *(s32*)&line->r1 = color;
    setlen(line, 4);
    setcode(line, 0x52);
    addPrim(&g_cDb->unk70[work->otz >> 2], line);
    line++;
    D_801DC890 = line;
}

void func_801B1558(void) {
    VECTOR normal;
    VECTOR tangent;
    MATRIX matrix;
    Lv4JibakData* effect;
    Lv4JibakData* child;
    MatraSegment* segment;
    s32 i;
    s32 count;
    s32 slotIndex;
    s32 index;
    s32 value;
    s32 j;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (D_801DE0F0 == 1) {
            switch (D_801DC898) {
            case 0:
                break;
            case 1:
                D_801DE0D4[0] = 0;
                break;
            case 2:
                i = rand() % 2;
                D_801DE0D4[0] = i;
                D_801DE0D4[1] = (i + 1) & 1;
                break;
            default:
                for (i = 0; i < D_801DC898; i++) {
                    D_801DE0D4[i] = i;
                }
                for (i = 0; i < D_801DC898; i++) {
                    count = D_801DC898 - i;
                    if (count < 2) {
                        break;
                    }
                    j = rand() % count + i;
                    slotIndex = D_801DE0D4[i];
                    D_801DE0D4[i] = D_801DE0D4[j];
                    D_801DE0D4[j] = slotIndex;
                }
                break;
            }
            D_801DE0F0 = 0;
            D_801DE0EC = 0;
        }
        if (D_801DE0F0 == 0) {
            if (D_801DC8BC[effect->unk14].Active == -1) {
                slotIndex = effect->unk14++;
                if (effect->unk14 >= 28) {
                    effect->unk14 = 0;
                }
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0574)];
                child->Pos.vx = slotIndex;
                index = D_801DE0D4[D_801DE0EC];
                count = D_801DE05C[index].Pos.pad; // Target radius.
                value = count >> 1;
                D_801DE05C[index].Count++;
                value *= value;
                j = count * 2; // Random offsets span the target diameter.
                if (D_801DE05C[index].Count == 1 || D_801DE05C[index].Count == 4) {
                    child->Pos.vy = 1;
                } else {
                    child->Pos.vy = 0;
                }
                D_801DC8BC[slotIndex].Active = 0;
                D_801DC8BC[slotIndex].SourcePos = D_801DC8A4;
                segment = &D_801DC8BC[slotIndex];
                segment->TargetPos = D_801DE05C[index].Pos;
                D_801DC8BC[slotIndex].Pos = segment->TargetPos;
                D_801DC8BC[slotIndex].Pos.vx += rand() % j - count;
                D_801DC8BC[slotIndex].Pos.vy += rand() % j - count;
                D_801DC8BC[slotIndex].Pos.vz += rand() % j - count;
                D_801DC8BC[slotIndex].Pos.pad = count;
                D_801DC8BC[slotIndex].RadiusSquared = value;
                D_801DC8BC[slotIndex].unk70 = 0;
                D_801DC8BC[slotIndex].unk74 = 0;
                value = rand() % 4096;
                normal.vx = D_801DC8BC[slotIndex].Pos.vx - D_801DC8A4.vx;
                normal.vy = D_801DC8BC[slotIndex].Pos.vy - D_801DC8A4.vy;
                normal.vz = D_801DC8BC[slotIndex].Pos.vz - D_801DC8A4.vz;
                tangent.vx = -normal.vy - normal.vz;
                tangent.vy = normal.vx - normal.vz;
                tangent.vz = normal.vx + normal.vy;
                VectorNormal(&normal, &normal);
                VectorNormal(&tangent, &tangent);
                func_801B016C(value, &matrix, &normal);
                ApplyMatrixLV(&matrix, &tangent, &tangent);
                D_801DC8BC[slotIndex].Normal = normal;
                D_801DC8BC[slotIndex].Tangent = tangent;
                for (value = 5; value >= 0; value--) {
                    D_801DC8BC[slotIndex].Trail[value].pad = 0;
                }
                D_801DE0EC++;
                count = 0;
                if (D_801DE0EC >= D_801DC898) {
                    for (i = 0; i < D_801DC898; i++) {
                        if (D_801DE05C[i].Count >= 8) {
                            count++;
                        }
                    }
                    if (count < D_801DC898) {
                        D_801DE0F0 = 1;
                    } else {
                        D_801DE0F0 = 2;
                    }
                }
            }
        }
        if (D_801DE0F0 == 2) {
            if (D_801DC8A0 == 15) {
                for (i = 0; i < D_801DC898; i++) {
                    func_800D5774(D_801DE05C[i].Actor);
                }
            }
            D_801DC8A0++;
        }
        if (D_801DC8A0 >= 20) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

extern u8 D_801518F6;
extern u8 D_8015190F;
extern s32 D_801DC89C;

void func_801B1D54(void) {
    s32 unused[2]; // 8 bytes of frame that the function never uses
    s16 nextValue;
    s32 clampedValue;
    s32 partIndex;
    s32 modelOffset;
    s32 entryOffset;
    s32 entryCount;
    u16 radius;

    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    entryCount = 0;
    if (D_801DC898 > 0) {
        entryOffset = 0;
        do {
            partIndex = *(s32*)((u8*)&D_801DE05C + entryOffset);
            modelOffset = partIndex * 0xB9C;
            BattleGetPartPosition(
                partIndex, *(&D_8015190F + modelOffset), (SVECTOR*)((u8*)&D_801DE05C[0].Pos + entryOffset));
            clampedValue = *(s16*)(&D_801518F6 + modelOffset) + 0x8C;
            entryCount += 1;
            if (clampedValue >= 0x4F3) {
                clampedValue = 0x4F2;
            }
            *(s16*)((u8*)&D_801DE05C[0].Pos.pad + entryOffset) = clampedValue;
            *(s32*)((u8*)&D_801DE05C[0].Count + entryOffset) = 0;
            entryOffset += 0x14;
        } while (entryCount < D_801DC898);
    }
    g_BattleEffectSlots[BattleEffectRegister(func_801B1558)].unk14 = 0;
    BattleGetPartPosition(D_801DC89C, *(&D_8015190F + (D_801DC89C * 0xB9C)), &D_801DC8A4);
    radius = *(u16*)(&D_801518F6 + (D_801DC89C * 0xB9C));
    D_801DC8A4.pad = radius;
    nextValue = radius + 0x1F4;
    D_801DC8AC = nextValue;
    if (nextValue >= 0x76D) {
        D_801DC8AC = 0x76C;
    }
}

void func_801B1F38(s32 targetMask, s32 callbackArg) {
    SVECTOR rotation;
    MATRIX matrix;
    s32 i;
    s32 targetCount;
    s32 targetOffset;
    s32 segmentOffset;
    s32 inactive;

    D_801DC894 = (Lv5DeathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B001C)];
    BattleSetLoadTimToVram(D_801B20D4, 0, 0, 0);
    inactive = -1;
    segmentOffset = 27 * (s32)sizeof(MatraSegment);
    do {
        ((MatraSegment*)((u8*)D_801DC8BC + segmentOffset))->Active = inactive;
        segmentOffset -= (s32)sizeof(MatraSegment);
    } while (segmentOffset >= 0);
    targetCount = 0;
    i = 0;
    targetOffset = 0;
    do {
        if ((targetMask >> i) & 1) {
            *(s32*)((u8*)&D_801DE05C + targetOffset) = i;
            targetOffset += 0x14;
            targetCount++;
        }
        i++;
    } while (i < 10);
    D_801DC8B0 = 0x400;
    rotation.vx = 0;
    rotation.vy = g_BattleModels[callbackArg].rootRot.vy;
    D_801DC898 = targetCount;
    D_801DC89C = callbackArg;
    D_801DC8A0 = 0;
    D_801DC8B4 = 0;
    D_801DC8B8 = 0;
    D_801DE0F0 = 1;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    ApplyMatrixLV(&matrix, &D_801B8864, &D_801B8864);
    BattleEffectRegister(func_801B1D54);
    BattleAkaoCommand(0x28, BattleEntityGetStereoPan(targetMask), 0x82);
}
