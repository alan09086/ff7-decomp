//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern SVECTOR D_801D3648;
extern SVECTOR D_801D3650;
extern VECTOR D_801D3658;
extern VECTOR D_801D3668;
extern VECTOR D_801BB624;
void func_801B0E6C(void);
void func_801B10B0(void);

extern s32 D_801BA9A0[];

extern s32 D_801B9540[];

extern s32 D_801B8B04[];

extern s32 D_801B8280[];

extern s32 D_801B78AC[];

extern s32 D_801B6E88[];

extern s32 D_801B5710[];

extern s32 D_801B4B54[];

extern s32 D_801B36EC[];

extern s32 D_801B2BD8[];

extern s32 D_801B9E94[];

extern s32 D_801B6444[];

extern s32 D_801B3FF0[];

extern void* D_801D3634;
extern char D_801BB634[];
extern char D_801C7634[];
extern s32* D_801D3638;

typedef struct {
    u8 bytes[8];
} Block;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ Block unk4; // copy of D_801D3650, 0x04-0x0B
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} WpbaData; // size:0x20

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    char pad14[0xC];
} WpbaSpawnData;

extern SVECTOR D_801D3680;
void func_801B07D8(void);
extern WpbaData g_BattleEffectSlots[];
extern s32 D_801B158C[];
extern s32 D_801B21BC[];
extern s32 D_801D363C;
extern s32 D_801D3640;
extern s32 D_801D3644;
extern s32* D_801D3678;
extern s32 D_801D367C;

void func_801B133C(void);
void func_801B14D8(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801D3634 = g_dbIndex == 0 ? D_801BB634 : D_801C7634;
    if (g_BattleEffectCount < 2) {
        *D_801D3638 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) {
    D_801D3678 = D_801B158C;
    D_801D367C = 0;
    func_801B14D8(targetMask, callbackArg);
}

static void func_801B008C(s32 targetMask, s32 callbackArg) {
    D_801D3678 = D_801B21BC;
    D_801D367C = 1;
    func_801B14D8(targetMask, callbackArg);
}

static void func_801B00C8(s32 targetMask, s32 callbackArg) {
    D_801D3678 = D_801B2BD8;
    D_801D367C = 0;
    func_801B14D8(targetMask, callbackArg);
}

static void func_801B0100(s32 targetMask, s32 callbackArg) {
    D_801D3678 = D_801B36EC;
    D_801D367C = 1;
    func_801B14D8(targetMask, callbackArg);
}

static void func_801B013C(s32 targetMask, s32 callbackArg) {
    D_801D3678 = D_801B3FF0;
    D_801D367C = 0;
    func_801B14D8(targetMask, callbackArg);
}

static void func_801B0174(s32 targetMask, s32 callbackArg) {
    D_801D3678 = D_801B4B54;
    D_801D367C = 1;
    func_801B14D8(targetMask, callbackArg);
}

static void func_801B01B0(s32 targetMask, s32 callbackArg) {
    D_801D3678 = D_801B5710;
    D_801D367C = 1;
    func_801B14D8(targetMask, callbackArg);
}

static void func_801B01EC(s32 targetMask, s32 callbackArg) {
    D_801D3678 = D_801B6444;
    D_801D367C = 1;
    func_801B14D8(targetMask, callbackArg);
}

static void func_801B0228(s32 targetMask, s32 callbackArg) {
    D_801D3678 = D_801B6E88;
    D_801D367C = 0;
    func_801B14D8(targetMask, callbackArg);
}

static void func_801B0260(s32 targetMask, s32 callbackArg) {
    D_801D3678 = D_801B78AC;
    D_801D367C = 1;
    func_801B14D8(targetMask, callbackArg);
}

static void func_801B029C(s32 targetMask, s32 callbackArg) {
    D_801D3678 = D_801B8280;
    D_801D367C = 0;
    func_801B14D8(targetMask, callbackArg);
}

static void func_801B02D4(s32 targetMask, s32 callbackArg) {
    D_801D3678 = D_801B8B04;
    D_801D367C = 1;
    func_801B14D8(targetMask, callbackArg);
}

static void func_801B0310(s32 targetMask, s32 callbackArg) {
    D_801D3678 = D_801B9540;
    D_801D367C = 0;
    func_801B14D8(targetMask, callbackArg);
}

static void func_801B0348(s32 targetMask, s32 callbackArg) {
    D_801D3678 = D_801B9E94;
    D_801D367C = 1;
    func_801B14D8(targetMask, callbackArg);
}

static void func_801B0384(s32 targetMask, s32 callbackArg) {
    D_801D3678 = D_801BA9A0;
    D_801D367C = 1;
    func_801B14D8(targetMask, callbackArg);
}

static s32 func_801B03C0(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B049C(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

static void func_801B0618(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static s16 func_801B06F4(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

void func_801B07D8(void) {
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX turn;
    VECTOR direction;
    VECTOR axis;
    WpbaSpawnData* effect;
    ModelRenderDesc* desc;
    s32 height;
    s32 scale;
    s32 angle;

    effect = (WpbaSpawnData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 12) {
        scale = func_801B03C0(&D_801D3658, &D_801D3668, &axis) / 190 + 1;
        height = (-(rsin(effect->Pos.pad) * 400) >> 12) * scale;
    } else {
        height = effect->Pos.pad;
    }
    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy + height;
    matrix.t[2] = effect->Pos.vz;
    direction.vx = matrix.t[0] - D_801D3680.vx;
    direction.vy = matrix.t[1] - D_801D3680.vy;
    direction.vz = matrix.t[2] - D_801D3680.vz;
    VectorNormal(&direction, &direction);
    angle = func_801B03C0(&D_801BB624, &direction, &axis);
    func_801B049C(angle, &turn, &axis);
    MulMatrix2(&turn, &matrix);
    if (D_80062D98 == 0) {
        D_801D3680.vx = matrix.t[0];
        D_801D3680.vy = matrix.t[1];
        D_801D3680.vz = matrix.t[2];
    }
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    direction.vx = 0;
    direction.vy = 0;
    direction.vz = 0x50;
    ApplyMatrixLV(&matrix, &direction, &direction);
    matrix.t[0] += direction.vx;
    matrix.t[1] += direction.vy;
    matrix.t[2] += direction.vz;
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->flags = 0x80;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    desc->model = D_801D3678;
    if (effect->AnimationFrame >= 24) {
        desc->flags = 0x88;
        desc->color = (effect->AnimationFrame - 24) * 0x2AA;
    }
    SetFarColor(0, 0, 0);
    D_801D3634 = func_800D29D4(desc, g_cDb->unk70, 12, D_801D3634);
    if (effect->AnimationFrame >= 30) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Pos.pad += effect->Velocity.pad;
        if (effect->AnimationFrame == 12) {
            effect->Pos.pad = 0;
            effect->Velocity.pad = -(rand() % 30 + 60);
        }
        effect->AnimationFrame++;
    }
}

void func_801B0BA0(void) {
    SVECTOR angle;
    MATRIX matrix;
    s32 unused[8]; // 32 bytes of frame that the function never uses
    VECTOR offset;
    VECTOR pos;
    ModelRenderDesc* desc;
    WpbaData* effect;
    s32 height;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale = (func_801B03C0(&D_801D3658, &D_801D3668, &pos) / 190) + 1;
    height = ((s32)-(rsin((s32)*(s16*)&effect->unk4.bytes[6]) * 0x258) >> 0xC) * scale;
    angle.vx = effect->unk14;
    angle.vy = 0;
    angle.vz = effect->unk18;
    RotMatrix(&angle, &matrix);
    matrix.t[0] = (s32)*(s16*)&effect->unk4.bytes[0];
    matrix.t[1] = *(s16*)&effect->unk4.bytes[2] + height;
    matrix.t[2] = (s32)*(s16*)&effect->unk4.bytes[4];
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 0x50;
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
    desc->model = D_801D3678;
    if (effect->AnimationFrame >= 0x18) {
        desc->flags = 0x88;
        desc->color = (s16)((effect->AnimationFrame - 0x18) * 0x2AA);
    }
    SetFarColor(0, 0, 0);
    D_801D3634 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 0xC, D_801D3634);
    if (effect->AnimationFrame >= 0x1E) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        u16 nextFrame;
        u16 nextUnk14;
        u16 nextUnk18;

        *(s16*)&effect->unk4.bytes[0] = (s16)((u16)*(s16*)&effect->unk4.bytes[0] + (u16)effect->unkC);
        *(s16*)&effect->unk4.bytes[2] = (s16)((u16)*(s16*)&effect->unk4.bytes[2] + (u16)effect->unkE);
        *(s16*)&effect->unk4.bytes[4] = (s16)((u16)*(s16*)&effect->unk4.bytes[4] + (u16)effect->unk10);
        *(s16*)&effect->unk4.bytes[6] = (s16)((u16)*(s16*)&effect->unk4.bytes[6] + (u16)effect->unk12);
        if (effect->AnimationFrame == 0x12) {
            *(s16*)&effect->unk4.bytes[6] = 0;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        nextUnk14 = (u16)effect->unk14 + (u16)effect->unk16;
        nextUnk18 = (u16)effect->unk18 + (u16)effect->unk1A;
        effect->unk14 = nextUnk14;
        effect->unk18 = nextUnk18;
        effect->AnimationFrame = nextFrame;
    }
}

void func_801B0E6C(void) {
    s32 unused[4]; // The original frame reserves an unused vector.
    WpbaData* effect;
    WpbaSpawnData* spawn;
    s32 scale;
    s16 offsetX;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801D3668.vx = D_801D3648.vx - D_801D3650.vx;
            D_801D3668.vy = D_801D3648.vy - D_801D3650.vy;
            D_801D3668.vz = D_801D3648.vz - D_801D3650.vz;
            // VectorNormal also returns the squared length.
            scale = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&D_801D3668, &D_801D3668)) / 12;
            spawn = (WpbaSpawnData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B07D8)];
            *(Block*)&spawn->Pos = *(Block*)&D_801D3650;
            spawn->Velocity.vx = (scale * D_801D3668.vx) >> 12;
            spawn->Velocity.vy = (scale * D_801D3668.vy) >> 12;
            offsetX = (u16)spawn->Pos.vx - (u16)spawn->Velocity.vx;
            spawn->Velocity.vz = (scale * D_801D3668.vz) >> 12;
            spawn->Velocity.pad = 0xAA;
            spawn->Pos.pad = 0xAA;
            D_801D3680.vx = offsetX;
            D_801D3680.vy = (u16)spawn->Pos.vy - (u16)spawn->Velocity.vy;
            D_801D3680.vz = (u16)spawn->Pos.vz - (u16)spawn->Velocity.vz;
        }
        if (effect->AnimationFrame == 13) {
            func_800D5774(D_801D3640);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801D3648), 0x1E4);
        }
        if (effect->AnimationFrame >= 30) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0BA0();

void func_801B10B0(void) {
    s32 unused[4]; // 16 bytes of frame that the function never uses
    WpbaData* effect;
    WpbaData* spark;
    s32 scale;
    s16 lifetime;
    s16 drift;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801D3668.vx = D_801D3648.vx - D_801D3650.vx;
            D_801D3668.vy = D_801D3648.vy - D_801D3650.vy;
            D_801D3668.vz = D_801D3648.vz - D_801D3650.vz;
            // libgte.h declares VectorNormal as void. The library returns the squared length.
            scale = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&D_801D3668, &D_801D3668)) / 18;
            spark = &g_BattleEffectSlots[BattleEffectRegister(func_801B0BA0)];
            spark->unk4 = *(Block*)&D_801D3650;
            spark->unkC = (s16)((scale * D_801D3668.vx) >> 12);
            spark->unkE = (s16)((scale * D_801D3668.vy) >> 12);
            spark->unk10 = (s16)((scale * D_801D3668.vz) >> 12);
            spark->unk12 = 0x71;
            *(s16*)&spark->unk4.bytes[6] = 0x71; // unkA: written after the copy, inside unk4
            lifetime = (rand() % 200) + 0xB4;
            spark->unk16 = lifetime;
            spark->unk14 = lifetime;
            drift = (rand() % 150) + 0xA0;
            spark->unk1A = drift;
            spark->unk18 = drift;
        }
        if (effect->AnimationFrame == 0x12) {
            func_800D5774((u32)D_801D3640);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801D3648), 0x1E4);
        }
        if (effect->AnimationFrame >= 0x1E) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B133C(void) {
    SVECTOR rotation;
    MATRIX matrix;
    WpbaData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleGetPartPosition(D_801D3640, g_BattleModels[D_801D3640].boneIndices[0], &D_801D3648);
    BattleGetPartPosition(D_801D3644, g_BattleModels[D_801D3644].boneIndices[0], &D_801D3650);
    rotation.vy = D_801D3650.pad = g_BattleModels[D_801D3644].rootRot.vy;
    rotation.vx = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    ApplyMatrixLV(&matrix, &D_801BB624, &D_801D3658);
    switch (D_801D367C) {
    case 0:
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0E6C)];
        break;
    case 1:
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B10B0)];
        break;
    }
    effect->unk1C = 0;
}

void func_801B14D8(s32 targetMask, s32 callbackArg) {
    s32 i;
    s32 count;

    D_801D3638 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    D_801D363C = targetMask;
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801D3640 = i;
            }
        }
    }
    D_801D3644 = callbackArg;
    BattleEffectRegister(func_801B133C);
}
