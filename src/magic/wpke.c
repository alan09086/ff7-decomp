//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern void* D_801CC9FC;
extern char D_801B49FC[];
extern char D_801C09FC[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ char pad1E[2];
} WpbaData;
extern SVECTOR D_801CCA10;
extern SVECTOR D_801CCA18;
extern VECTOR D_801CCA30;
extern VECTOR D_801CCA20;
extern VECTOR D_801B49EC;
void func_801B0744(void);
extern s32* D_801CCA00;
extern s32 D_801CCA04;
extern s32 D_801CCA08;
extern s32 D_801CCA0C;
void func_801B0C88(void);
extern WpbaData g_BattleEffectSlots[];
void func_801B0000(void);

extern s32 D_801B3D08[];

extern s32 D_801B3184[];

extern s32 D_801B2740[];

extern s32 D_801B1BD8[];

extern s32 D_801B1A34[];

extern s32 D_801B16EC[];

extern s32 D_801B1548[];

extern s32 D_801B13A4[];

extern s32 D_801B0EB8[];

extern s32 D_801B259C[];

extern s32 D_801B1890[];

extern s32 D_801B1200[];

extern s32 D_801B105C[];
extern s32* D_801CCA40;
extern s32 D_801CCA44;
void func_801B0E04(s32 targetMask, s32 callbackArg);

void func_801B0000(void) {
    D_801CC9FC = g_dbIndex == 0 ? D_801B49FC : D_801C09FC;
    if (g_BattleEffectCount < 2) {
        *D_801CCA00 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) {
    D_801CCA40 = D_801B0EB8;
    D_801CCA44 = 0;
    func_801B0E04(targetMask, callbackArg);
}

static void func_801B008C(s32 targetMask, s32 callbackArg) {
    D_801CCA40 = D_801B105C;
    D_801CCA44 = 0;
    func_801B0E04(targetMask, callbackArg);
}

static void func_801B00C4(s32 targetMask, s32 callbackArg) {
    D_801CCA40 = D_801B1200;
    D_801CCA44 = 0;
    func_801B0E04(targetMask, callbackArg);
}

static void func_801B00FC(s32 targetMask, s32 callbackArg) {
    D_801CCA40 = D_801B13A4;
    D_801CCA44 = 0;
    func_801B0E04(targetMask, callbackArg);
}

static void func_801B0134(s32 targetMask, s32 callbackArg) {
    D_801CCA40 = D_801B1548;
    D_801CCA44 = 0;
    func_801B0E04(targetMask, callbackArg);
}

static void func_801B016C(s32 targetMask, s32 callbackArg) {
    D_801CCA40 = D_801B16EC;
    D_801CCA44 = 0;
    func_801B0E04(targetMask, callbackArg);
}

static void func_801B01A4(s32 targetMask, s32 callbackArg) {
    D_801CCA40 = D_801B1890;
    D_801CCA44 = 0;
    func_801B0E04(targetMask, callbackArg);
}

static void func_801B01DC(s32 targetMask, s32 callbackArg) {
    D_801CCA40 = D_801B1A34;
    D_801CCA44 = 0;
    func_801B0E04(targetMask, callbackArg);
}

static void func_801B0214(s32 targetMask, s32 callbackArg) {
    D_801CCA40 = D_801B1BD8;
    D_801CCA44 = 0;
    func_801B0E04(targetMask, callbackArg);
}

static void func_801B024C(s32 targetMask, s32 callbackArg) {
    D_801CCA40 = D_801B259C;
    D_801CCA44 = 0;
    func_801B0E04(targetMask, callbackArg);
}

static void func_801B0284(s32 targetMask, s32 callbackArg) {
    D_801CCA40 = D_801B2740;
    D_801CCA44 = 0;
    func_801B0E04(targetMask, callbackArg);
}

static void func_801B02BC(s32 targetMask, s32 callbackArg) {
    D_801CCA40 = D_801B3184;
    D_801CCA44 = 0;
    func_801B0E04(targetMask, callbackArg);
}

static void func_801B02F4(s32 targetMask, s32 callbackArg) {
    D_801CCA40 = D_801B3D08;
    D_801CCA44 = 0;
    func_801B0E04(targetMask, callbackArg);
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
    SVECTOR angles;
    MATRIX matrix;
    s32 unused[8]; // 32 bytes of frame that the function never uses
    VECTOR offset;
    VECTOR axis;
    WpbaData* slot;
    ModelRenderDesc* desc;
    s32 scale;
    s32 yOffset;
    s16 frame;
    s32 fadeFrame;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale = (func_801B032C(&D_801CCA20, &D_801CCA30, &axis) / 190) + 1;
    yOffset = ((-(rsin(slot->Pos.pad) * 0x2BC)) >> 0xC) * scale;
    angles.vx = slot->unk14;
    angles.vy = 0;
    angles.vz = slot->unk18;
    RotMatrix(&angles, &matrix);
    matrix.t[0] = slot->Pos.vx;
    matrix.t[1] = slot->Pos.vy + yOffset;
    matrix.t[2] = slot->Pos.vz;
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
    desc = (ModelRenderDesc*)0x1F800000;
    desc->flags = 0x80;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    desc->model = D_801CCA40;
    if (slot->AnimationFrame >= 0x1A) {
        desc->flags = 0x88;
        fadeFrame = slot->AnimationFrame;
        desc->color = (fadeFrame - 0x1A) << 0xA;
    }
    SetFarColor(0, 0, 0);
    D_801CC9FC = func_800D29D4(desc, (u_long**)g_cDb->unk70, 0xC, D_801CC9FC);
    if (slot->AnimationFrame >= 0x1E) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        slot->Pos.vx = (u16)slot->Pos.vx + slot->Velocity.vx;
        slot->Pos.vy = (u16)slot->Pos.vy + slot->Velocity.vy;
        slot->Pos.vz = (u16)slot->Pos.vz + slot->Velocity.vz;
        slot->Pos.pad = (u16)slot->Pos.pad + slot->Velocity.pad;
        if (slot->AnimationFrame == 0x14) {
            slot->Pos.pad = 0;
        }
        frame = (u16)slot->AnimationFrame + 1;
        slot->unk14 += slot->unk16;
        slot->unk18 += slot->unk1A;
        slot->AnimationFrame = frame;
    }
}

void func_801B09FC(void) {
    VECTOR unused; // The original frame reserves an unused vector.
    WpbaData* particle;
    WpbaData* effect;
    s32 speed;
    s16 size;
    s16 height;
    s32 zSpeed;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (!D_80062D98) {
        if (effect->AnimationFrame == 0) {
            D_801CCA30.vx = D_801CCA10.vx - D_801CCA18.vx;
            D_801CCA30.vy = D_801CCA10.vy - D_801CCA18.vy;
            D_801CCA30.vz = D_801CCA10.vz - D_801CCA18.vz;
            speed = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&D_801CCA30, &D_801CCA30)) / 20;
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0744)];
            particle->Pos = D_801CCA18;
            particle->Velocity.vx = (speed * D_801CCA30.vx) >> 12;
            particle->Velocity.vy = (speed * D_801CCA30.vy) >> 12;
            zSpeed = speed * D_801CCA30.vz;
            particle->Velocity.pad = 0x66;
            particle->Pos.pad = 0x66;
            particle->Velocity.vz = zSpeed >> 12;
            size = rand() % 200 + 180;
            particle->unk16 = size;
            particle->unk14 = size;
            height = rand() % 150 + 160;
            particle->unk1A = height;
            particle->unk18 = height;
        }
        if (effect->AnimationFrame == 21) {
            func_800D5774(D_801CCA08);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801CCA10), 0xE1);
        }
        if (effect->AnimationFrame >= 30) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0C88(void) {
    SVECTOR rotation;
    MATRIX matrix;
    WpbaData* effect;
    u16 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleGetPartPosition(D_801CCA08, g_BattleModels[D_801CCA08].boneIndices[0], &D_801CCA10);
    BattleGetPartPosition(D_801CCA0C, g_BattleModels[D_801CCA0C].boneIndices[0], &D_801CCA18);
    angle = g_BattleModels[D_801CCA0C].rootRot.vy;
    rotation.vx = 0;
    rotation.vz = 0;
    rotation.vy = D_801CCA18.pad = angle;
    RotMatrix(&rotation, &matrix);
    ApplyMatrixLV(&matrix, &D_801B49EC, &D_801CCA20);
    if (D_801CCA44 == 0) {
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B09FC)];
    }
    effect->unk1C = 0;
}

void func_801B0E04(s32 targetMask, s32 callbackArg) {
    s32 i;
    s32 count;

    D_801CCA00 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    D_801CCA04 = targetMask;
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801CCA08 = i;
            }
        }
    }
    D_801CCA0C = callbackArg;
    BattleEffectRegister(func_801B0C88);
}
