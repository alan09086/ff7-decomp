//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

extern VECTOR D_801B78C0;
extern VECTOR D_801CF904;
extern void* D_801CF8D0;
extern char D_801B78D0[];
extern char D_801C38D0[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ char pad12[2];
    /* 0x14 */ s16 unk14; // inferred
    /* 0x16 */ s16 unk16; // inferred
    /* 0x18 */ char pad18[4];
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ char pad1E[2];
} WpbaData; // size = 0x20

// An SVECTOR copied byte-wise: the source is 2-byte aligned.
typedef struct {
    u8 bytes[8];
} PackedSVECTOR;
extern s32* D_801CF8D4;
extern s32 D_801CF8D8;
extern s32 D_801CF8DC;
extern s32 D_801CF8E0;
void func_801B11E8(void);
extern WpbaData g_BattleEffectSlots[];
void func_801B0000(void);

extern s32 D_801B6D8C[];

extern s32 D_801B6310[];

extern s32 D_801B58CC[];

extern s32 D_801B4E1C[];

extern s32 D_801B4458[];

extern s32 D_801B3C04[];

extern s32 D_801B3308[];

extern s32 D_801B2A74[];

extern s32 D_801B19FC[];

extern s32 D_801B2310[];

extern s32 D_801B1438[];
extern s32* D_801CF914;
extern s32 D_801CF918;
extern VECTOR D_801CF8F4;

void func_801B1384(s32 targetMask, s32 callbackArg);

void func_801B0000(void) {
    D_801CF8D0 = g_dbIndex == 0 ? D_801B78D0 : D_801C38D0;
    if (g_BattleEffectCount < 2) {
        *D_801CF8D4 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) {
    D_801CF914 = D_801B1438;
    D_801CF918 = rand() % 2;
    func_801B1384(targetMask, callbackArg);
}

static void func_801B00C0(s32 targetMask, s32 callbackArg) {
    D_801CF914 = D_801B19FC;
    D_801CF918 = rand() % 2;
    func_801B1384(targetMask, callbackArg);
}

static void func_801B012C(s32 targetMask, s32 callbackArg) {
    D_801CF914 = D_801B2310;
    D_801CF918 = rand() % 2;
    func_801B1384(targetMask, callbackArg);
}

static void func_801B0198(s32 targetMask, s32 callbackArg) {
    D_801CF914 = D_801B2A74;
    D_801CF918 = rand() % 2;
    func_801B1384(targetMask, callbackArg);
}

static void func_801B0204(s32 targetMask, s32 callbackArg) {
    D_801CF914 = D_801B3308;
    D_801CF918 = rand() % 2;
    func_801B1384(targetMask, callbackArg);
}

static void func_801B0270(s32 targetMask, s32 callbackArg) {
    D_801CF914 = D_801B3C04;
    D_801CF918 = rand() % 2;
    func_801B1384(targetMask, callbackArg);
}

static void func_801B02DC(s32 targetMask, s32 callbackArg) {
    D_801CF914 = D_801B4458;
    D_801CF918 = rand() % 2;
    func_801B1384(targetMask, callbackArg);
}

static void func_801B0348(s32 targetMask, s32 callbackArg) {
    D_801CF914 = D_801B4E1C;
    D_801CF918 = rand() % 2;
    func_801B1384(targetMask, callbackArg);
}

static void func_801B03B4(s32 targetMask, s32 callbackArg) {
    D_801CF914 = D_801B58CC;
    D_801CF918 = rand() % 2;
    func_801B1384(targetMask, callbackArg);
}

static void func_801B0420(s32 targetMask, s32 callbackArg) {
    D_801CF914 = D_801B6310;
    D_801CF918 = rand() % 2;
    func_801B1384(targetMask, callbackArg);
}

static void func_801B048C(s32 targetMask, s32 callbackArg) {
    D_801CF914 = D_801B6D8C;
    D_801CF918 = rand() % 2;
    func_801B1384(targetMask, callbackArg);
}

static s32 func_801B04F8(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B05D4(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

static void func_801B0750(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static s16 func_801B082C(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

void func_801B0910(void) {
    SVECTOR angle;
    MATRIX matrix;
    MATRIX rotation;
    VECTOR offset;
    VECTOR axis;
    WpbaData* effect;
    s32* model;

    angle.vx = 0;
    angle.vy = 0;
    angle.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&angle, &matrix);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    func_801B05D4(func_801B04F8(&D_801B78C0, &D_801CF904, &axis), &rotation, &axis);
    MulMatrix2(&rotation, &matrix);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 0x17C;
    ApplyMatrixLV(&matrix, &offset, &offset);
    matrix.t[0] += offset.vx;
    matrix.t[1] += offset.vy;
    matrix.t[2] += offset.vz;
    SetTransMatrix(&matrix);
    model = D_801CF914;
    ((ModelRenderDesc*)0x1F800000)->flags = 0x80;
    ((ModelRenderDesc*)0x1F800000)->uvOffset = 0;
    ((ModelRenderDesc*)0x1F800000)->color = 0;
    ((ModelRenderDesc*)0x1F800000)->tpage = 0;
    ((ModelRenderDesc*)0x1F800000)->clut = 0;
    ((ModelRenderDesc*)0x1F800000)->model = model;
    if (effect->AnimationFrame >= 0x16) {
        ((ModelRenderDesc*)0x1F800000)->flags = 0x88;
        ((ModelRenderDesc*)0x1F800000)->color = (effect->AnimationFrame - 0x16) * 0x200;
    }
    SetFarColor(0, 0, 0);
    D_801CF8D0 = func_800D29D4((ModelRenderDesc*)0x1F800000, (u_long**)g_cDb->unk70, 0xC, D_801CF8D0);
    if (effect->AnimationFrame >= 0x1E) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 6) {
            effect->Pos.vx = (u16)effect->Pos.vx + effect->unkC;
            effect->Pos.vy = (u16)effect->Pos.vy + effect->unkE;
            effect->Pos.vz = (u16)effect->Pos.vz + effect->unk10;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0B68(void) {
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX axisMatrix;
    VECTOR offset;
    VECTOR axis;
    WpbaData* effect;
    s32* model;

    rotation.vx = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vy = effect->unk14;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    func_801B05D4(func_801B04F8(&D_801B78C0, &D_801CF904, &axis), &axisMatrix, &axis);
    MulMatrix2(&axisMatrix, &matrix);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 0;
    ApplyMatrixLV(&matrix, &offset, &offset);
    matrix.t[0] += offset.vx;
    matrix.t[1] += offset.vy;
    matrix.t[2] += offset.vz;
    SetTransMatrix(&matrix);
    model = D_801CF914;
    ((ModelRenderDesc*)0x1F800000)->flags = 0x80;
    ((ModelRenderDesc*)0x1F800000)->uvOffset = 0;
    ((ModelRenderDesc*)0x1F800000)->color = 0;
    ((ModelRenderDesc*)0x1F800000)->tpage = 0;
    ((ModelRenderDesc*)0x1F800000)->clut = 0;
    ((ModelRenderDesc*)0x1F800000)->model = model;
    if (effect->AnimationFrame >= 6) {
        ((ModelRenderDesc*)0x1F800000)->flags = 0x88;
        ((ModelRenderDesc*)0x1F800000)->color = (effect->AnimationFrame - 6) * 0xAA;
    }
    SetFarColor(0, 0, 0);
    D_801CF8D0 = func_800D29D4((ModelRenderDesc*)0x1F800000, (u_long**)g_cDb->unk70, 0xC, D_801CF8D0);
    if (effect->AnimationFrame >= 0x1E) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->unkC;
        effect->Pos.vy += effect->unkE;
        effect->Pos.vz += effect->unk10;
        if (effect->AnimationFrame >= 5) {
            effect->Pos.vy += effect->Pos.pad;
            effect->Pos.pad += effect->Pos.pad >> 1;
        }
        effect->unk14 += effect->unk16;
        effect->AnimationFrame++;
    }
}

void func_801B0910();
extern SVECTOR D_801CF8E4;
extern SVECTOR D_801CF8EC;

void func_801B0DF8(void) {
    s32 unused[4]; // 16 bytes of frame that the function never uses
    WpbaData* effect;
    WpbaData* slot;
    s32 step;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801CF904.vx = D_801CF8E4.vx - D_801CF8EC.vx;
            D_801CF904.vy = D_801CF8E4.vy - D_801CF8EC.vy;
            D_801CF904.vz = D_801CF8E4.vz - D_801CF8EC.vz;
            step = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&D_801CF904, &D_801CF904)) / 6;
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0910)];
            *(PackedSVECTOR*)&slot->Pos = *(PackedSVECTOR*)&D_801CF8EC;
            slot->unkC = (s16)((s32)(step * D_801CF904.vx) >> 0xC);
            slot->unkE = (s16)((s32)(step * D_801CF904.vy) >> 0xC);
            slot->unk10 = (s16)((s32)(step * D_801CF904.vz) >> 0xC);
        }
        if (effect->AnimationFrame == 6) {
            func_800D5774((u32)D_801CF8DC);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801CF8E4), 0x32);
        }
        if (effect->AnimationFrame >= 0x1E) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0B68();
void func_801B0FE4(void) {
    s32 unused[4]; // 16 bytes of frame that the function never uses
    WpbaData* effect;
    WpbaData* slot;
    s32 step;
    s32 zVelocity;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801CF904.vx = D_801CF8E4.vx - D_801CF8EC.vx;
            D_801CF904.vy = D_801CF8E4.vy - D_801CF8EC.vy;
            D_801CF904.vz = D_801CF8E4.vz - D_801CF8EC.vz;
            step = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&D_801CF904, &D_801CF904)) / 5;
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B68)];
            *(PackedSVECTOR*)&slot->Pos = *(PackedSVECTOR*)&D_801CF8EC;
            slot->Pos.pad = -0xC;
            slot->unkC = (s16)((s32)(step * D_801CF904.vx) >> 0xC);
            slot->unkE = (s16)((s32)(step * D_801CF904.vy) >> 0xC);
            zVelocity = step * D_801CF904.vz;
            slot->unk14 = 0;
            slot->unk16 = 0x320;
            slot->unk10 = (s16)((s32)zVelocity >> 0xC);
        }
        if (effect->AnimationFrame == 5) {
            func_800D5774((u32)D_801CF8DC);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801CF8E4), 0x32);
        }
        if (effect->AnimationFrame >= 0x1E) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B11E8(void) {
    SVECTOR rotation;
    MATRIX matrix;
    WpbaData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleGetPartPosition(D_801CF8DC, g_BattleModels[D_801CF8DC].boneIndices[0], &D_801CF8E4);
    BattleGetPartPosition(D_801CF8E0, g_BattleModels[D_801CF8E0].boneIndices[0], &D_801CF8EC);
    rotation.vy = D_801CF8EC.pad = g_BattleModels[D_801CF8E0].rootRot.vy;
    rotation.vx = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    ApplyMatrixLV(&matrix, &D_801B78C0, &D_801CF8F4);
    switch (D_801CF918) {
    case 0:
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0DF8)];
        break;
    case 1:
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0FE4)];
        break;
    }
    effect->unk1C = 0;
}

void func_801B1384(s32 targetMask, s32 callbackArg) {
    s32 i;
    s32 count;

    D_801CF8D4 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    D_801CF8D8 = targetMask;
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801CF8DC = i;
            }
        }
    }
    D_801CF8E0 = callbackArg;
    BattleEffectRegister(func_801B11E8);
}
