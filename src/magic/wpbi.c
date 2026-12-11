//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern s32 D_801D09B4;

extern s32 D_801B7FB8[];

extern s32 D_801B7564[];

extern s32 D_801B6BA4[];

extern s32 D_801B62D0[];

extern s32 D_801B598C[];

extern s32 D_801B4F74[];

extern s32 D_801B45C0[];

extern s32 D_801B3C0C[];

extern s32 D_801B28B4[];

extern s32 D_801B1E10[];

extern s32 D_801B1494[];

extern s32 D_801B0E90[];

extern s32 D_801B3188[];
extern s32* D_801D09F0;
void func_801B0DDC(s32 targetMask, s32 callbackArg);

extern void* D_801D09AC;
extern char D_801B89AC[];
extern char D_801C49AC[];
extern s32* D_801D09B0;

typedef struct {
    u8 bytes[8];
} Block;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ char pad1E[2];
} WpbiData; // size:0x20

extern WpbiData g_BattleEffectSlots[];
extern VECTOR D_801B899C;
extern s32 D_801D09B8;
extern s32 D_801D09BC;
extern SVECTOR D_801D09C0;
extern SVECTOR D_801D09C8; // pad holds the facing angle of actor D_801D09BC
extern VECTOR D_801D09D0;
extern VECTOR D_801D09E0;
extern s32 D_801D09F4;

void func_801B09F4(void);

static void func_801B0000(void) {
    D_801D09AC = g_dbIndex == 0 ? D_801B89AC : D_801C49AC;
    if (g_BattleEffectCount < 2) {
        *D_801D09B0 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) {
    D_801D09F0 = D_801B0E90;
    D_801D09F4 = 0;
    func_801B0DDC(targetMask, callbackArg);
}

static void func_801B008C(s32 targetMask, s32 callbackArg) {
    D_801D09F0 = D_801B1494;
    D_801D09F4 = 0;
    func_801B0DDC(targetMask, callbackArg);
}

static void func_801B00C4(s32 targetMask, s32 callbackArg) {
    D_801D09F0 = D_801B1E10;
    D_801D09F4 = 0;
    func_801B0DDC(targetMask, callbackArg);
}

static void func_801B00FC(s32 targetMask, s32 callbackArg) {
    D_801D09F0 = D_801B28B4;
    D_801D09F4 = 0;
    func_801B0DDC(targetMask, callbackArg);
}

static void func_801B0134(s32 targetMask, s32 callbackArg) {
    D_801D09F0 = D_801B3188;
    D_801D09F4 = 0;
    func_801B0DDC(targetMask, callbackArg);
}

static void func_801B016C(s32 targetMask, s32 callbackArg) {
    D_801D09F0 = D_801B3C0C;
    D_801D09F4 = 0;
    func_801B0DDC(targetMask, callbackArg);
}

static void func_801B01A4(s32 targetMask, s32 callbackArg) {
    D_801D09F0 = D_801B45C0;
    D_801D09F4 = 0;
    func_801B0DDC(targetMask, callbackArg);
}

static void func_801B01DC(s32 targetMask, s32 callbackArg) {
    D_801D09F0 = D_801B4F74;
    D_801D09F4 = 0;
    func_801B0DDC(targetMask, callbackArg);
}

static void func_801B0214(s32 targetMask, s32 callbackArg) {
    D_801D09F0 = D_801B598C;
    D_801D09F4 = 0;
    func_801B0DDC(targetMask, callbackArg);
}

static void func_801B024C(s32 targetMask, s32 callbackArg) {
    D_801D09F0 = D_801B62D0;
    D_801D09F4 = 0;
    func_801B0DDC(targetMask, callbackArg);
}

static void func_801B0284(s32 targetMask, s32 callbackArg) {
    D_801D09F0 = D_801B6BA4;
    D_801D09F4 = 0;
    func_801B0DDC(targetMask, callbackArg);
}

static void func_801B02BC(s32 targetMask, s32 callbackArg) {
    D_801D09F0 = D_801B7564;
    D_801D09F4 = 0;
    func_801B0DDC(targetMask, callbackArg);
}

static void func_801B02F4(s32 targetMask, s32 callbackArg) {
    D_801D09F0 = D_801B7FB8;
    D_801D09F4 = 0;
    func_801B0DDC(targetMask, callbackArg);
}

static s32 func_801B032C(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B0408(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

static void func_801B0584(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static s16 func_801B0660(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

void func_801B0744(void) {
    SVECTOR rotation;
    MATRIX matrix;
    s32 unused[8]; // unused matrix workspace in the original frame
    VECTOR offset;
    VECTOR axis;
    WpbiData* effect;
    s32 heightOffset;
    s32 scale;
    s32* model;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale = (func_801B032C(&D_801D09D0, &D_801D09E0, &axis) / 190) + 1;
    heightOffset = ((s32)-(rsin((s32)effect->unkA) * 0x1F4) >> 0xC) * scale;
    rotation.vx = effect->unk14;
    rotation.vy = 0;
    rotation.vz = (s16)effect->unk18;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = (s32)effect->unk4;
    matrix.t[1] = effect->unk6 + heightOffset;
    matrix.t[2] = (s32)effect->unk8;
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
    model = D_801D09F0;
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
    D_801D09AC = func_800D29D4((ModelRenderDesc*)0x1F800000, (u_long**)g_cDb->unk70, 0xC, D_801D09AC);
    if (effect->AnimationFrame >= 0x1E) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->unk4 = (s16)((u16)effect->unk4 + (u16)effect->unkC);
        effect->unk6 = (s16)((u16)effect->unk6 + (u16)effect->unkE);
        effect->unk8 = (s16)((u16)effect->unk8 + (u16)effect->unk10);
        effect->unkA = (u16)effect->unkA + (u16)effect->unk12;
        if (effect->AnimationFrame == 0x10) {
            effect->unkA = 0;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->unk14 = (u16)effect->unk14 + (u16)effect->unk16;
        effect->unk18 = (u16)effect->unk18 + (u16)effect->unk1A;
        effect->AnimationFrame = nextFrame;
    }
}

void func_801B0744(void);

void func_801B09F4(void) {
    s32 unused[4]; // 16 bytes of frame that the function never uses
    WpbiData* effect;
    WpbiData* newEffect;
    s32 length;
    s32 scale;
    s16 randomA;
    s16 randomB;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801D09E0.vx = D_801D09C0.vx - D_801D09C8.vx;
            D_801D09E0.vy = D_801D09C0.vy - D_801D09C8.vy;
            D_801D09E0.vz = D_801D09C0.vz - D_801D09C8.vz;
            length = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&D_801D09E0, &D_801D09E0));
            if (length < 0) {
                length += 0xF;
            }
            scale = length >> 4;
            newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0744)];
            *(Block*)&newEffect->unk4 = *(Block*)&D_801D09C8;
            newEffect->unkC = (s16)((s32)(scale * D_801D09E0.vx) >> 0xC);
            newEffect->unkE = (s16)((s32)(scale * D_801D09E0.vy) >> 0xC);
            newEffect->unk10 = (s16)((s32)(scale * D_801D09E0.vz) >> 0xC);
            newEffect->unk12 = 0x80;
            newEffect->unkA = 0x80;
            randomA = (rand() % 200) + 0xB4;
            newEffect->unk16 = randomA;
            newEffect->unk14 = randomA;
            randomB = (rand() % 150) + 0xA0;
            newEffect->unk1A = randomB;
            newEffect->unk18 = randomB;
        }
        if (effect->AnimationFrame == 0x11) {
            func_800D5774((u32)D_801D09B8);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801D09C0), 0x112);
        }
        if (effect->AnimationFrame >= 0x1E) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

static void func_801B0C60(void) {
    SVECTOR rot;
    MATRIX matrix;
    WpbiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleGetPartPosition(D_801D09B8, g_BattleModels[D_801D09B8].boneIndices[0], &D_801D09C0);
    BattleGetPartPosition(D_801D09BC, g_BattleModels[D_801D09BC].boneIndices[0], &D_801D09C8);
    D_801D09C8.pad = g_BattleModels[D_801D09BC].rootRot.vy;
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = D_801D09C8.pad;
    RotMatrix(&rot, &matrix);
    ApplyMatrixLV(&matrix, &D_801B899C, &D_801D09D0);
    if (D_801D09F4 == 0) {
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B09F4)];
    }
    effect->unk1C = 0;
}

void func_801B0DDC(s32 targetMask, s32 callbackArg) {
    s32 i;
    s32 count;

    D_801D09B0 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    D_801D09B4 = targetMask;
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801D09B8 = i;
            }
        }
    }
    D_801D09BC = callbackArg;
    BattleEffectRegister(func_801B0C60);
}
