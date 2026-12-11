//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern SpriteRenderDesc D_801BD268;
extern SVECTOR D_801D52A0[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ char pad1A[6];
} Lv5DeathData; // size:0x20
extern Lv5DeathData g_BattleEffectSlots[];

extern char D_801BD290[];
extern char D_801C9290[];
extern void* D_801D5290;
extern s32* D_801D5294;

extern s32 D_801D5298;
extern s32 D_801D529C;

void func_801B0D08(s32 targetMask);

static void func_801B0000(void) {
    D_801D5290 = g_dbIndex == 0 ? D_801BD290 : D_801C9290;
    if (g_BattleEffectCount < 2) {
        *D_801D5294 = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B0D08(targetMask); }

static s32 func_801B0074(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B0150(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

static void func_801B02CC(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static s16 func_801B03A8(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

void func_801B048C(void) {
    Lv5DeathData* effect;
    SVECTOR* pos;
    s32 offset;
    s32 i;
    u16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801BD268.frameIndex = effect->AnimationFrame;
    offset = effect->unk18 * sizeof(SVECTOR);
    for (i = 0; i < 4; i++) {
        pos = (SVECTOR*)((u8*)D_801D52A0 + offset);
        scale = *(u16*)((u8*)&D_801D52A0[0].pad + offset);
        offset += sizeof(SVECTOR);
        BattleSetBillboardMatrix(pos, (s16)scale, -((s16)scale >> 2));
        D_801D5290 = func_800D4D90(&D_801BD268, g_cDb->unk70, 12, D_801D5290);
        if (offset >= 1776) {
            offset = 0;
        }
    }
    if (effect->AnimationFrame >= 11) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B05A8(void) {
    Lv5DeathData* effect;
    Lv5DeathData* next;
    s32 i;
    s32 n;
    s32 scale;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if ((u32)((u16)effect->AnimationFrame - 0x12) < 0x24) {
            n = D_801D529C;
            next = &g_BattleEffectSlots[BattleEffectRegister(func_801B048C)];
            next->unk18 = n;
            for (i = 0; i < 4; i++) {
                scale = rand() % 0x1000 + 0x800;
                D_801D52A0[n].vx = effect->Pos.vx + rand() % effect->u.TargetIndex - effect->Scale;
                D_801D52A0[n].vy = -(rand() % effect->unk10);
                D_801D52A0[n].vz = effect->Pos.vz + rand() % effect->u.TargetIndex - effect->Scale;
                D_801D52A0[n].pad = effect->unk14 * scale >> 12;
                n++;
                if (n >= 222) {
                    n = 0;
                }
            }
            D_801D529C = n;
        }
        if (effect->AnimationFrame == 0x11) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x134);
        }
        if (effect->AnimationFrame == 0x1E) {
            func_800D5774(D_801D5298);
        }
        if (effect->AnimationFrame >= 0x3C) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

extern SpriteRenderDesc D_801BD274;
extern MATRIX D_801D5990;

void func_801B0838(void) {
    SVECTOR rotation;
    SVECTOR position;
    MATRIX matrix;
    Lv5DeathData* effect;
    s32 fade;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = effect->unk10;
    position.vx = 0;
    position.vy = -effect->unk14;
    position.vz = 0;
    RotMatrix(&rotation, &matrix);
    ApplyMatrixSV(&matrix, &position, &position);
    ApplyMatrixSV(&D_801D5990, &position, &position);
    position.vx += effect->Pos.vx;
    position.vy += effect->Pos.vy;
    position.vz += effect->Pos.vz;
    if (effect->AnimationFrame >= 8) {
        fade = -0x80 - ((effect->AnimationFrame - 8) << 5);
        D_801BD274.color.b = fade;
        D_801BD274.color.g = fade;
        D_801BD274.color.r = fade;
    }
    scale = effect->Scale;
    BattleSetBillboardMatrix(&position, (s32)(s16)scale, -((s32)(scale << 0x10) >> 0x12));
    D_801D5290 = func_800D4D90(&D_801BD274, g_cDb->unk70, 0xC, D_801D5290);
    if (effect->AnimationFrame >= 0xC) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->unk10 += effect->unk12;
        effect->unk14 += effect->unk16;
        effect->AnimationFrame++;
    }
}

extern s16 D_80158D04;
extern VECTOR D_801BD280;
extern s16 g_BattleCameraPos;

void func_801B0838(void);

void func_801B09E8(void) {
    VECTOR toCamera;
    VECTOR cameraDir;
    VECTOR axis;
    Lv5DeathData* effect;
    Lv5DeathData* spawn;
    s32 targetIndex;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    toCamera.vx = g_BattleCameraPos - effect->Pos.vx;
    toCamera.vy = 0;
    toCamera.vz = D_80158D04 - effect->Pos.vz;
    VectorNormal(&toCamera, &cameraDir);
    angle = func_801B0074(&D_801BD280, &cameraDir, &axis);
    func_801B0150(angle, &D_801D5990, &axis);
    if (D_80062D98 == 0) {
        if ((u32)((u16)effect->AnimationFrame - 1) < 0x14U) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0838)];
            spawn->Pos = effect->Pos;
            spawn->Scale = effect->Scale;
            spawn->unk10 = (7 - ((u16)effect->AnimationFrame & 7)) << 9;
            spawn->unk12 = 0x60;
            targetIndex = (s32)((u16)effect->u.TargetIndex << 0x10) >> 0x12;
            spawn->unk16 = (s16)targetIndex;
            spawn->unk14 = (s16)targetIndex;
        }
        if (effect->AnimationFrame >= 0x15) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0B68(void) {
    Lv5DeathData* effect;
    Lv5DeathData* next;
    s32 radius;
    Lv5DeathData* slots;

    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    slots = g_BattleEffectSlots;
    effect = &slots[BattleEffectRegister(func_801B05A8)];
    BattleGetPartPosition(D_801D5298, g_BattleModels[D_801D5298].boneIndices[0], &effect->Pos);
    radius = g_BattleModels[D_801D5298].collisionRadius + 0xE0;
    if (radius > 0x4F2) {
        radius = 0x4F2;
    }
    effect->Scale = radius;
    effect->u.TargetIndex = radius << 1;
    effect->unk10 = -((u16)effect->Pos.vy << 1);
    effect->unk14 = (radius << 12) / 450;
    next = &slots[BattleEffectRegister(func_801B09E8)];
    next->Pos = effect->Pos;
    next->u.TargetIndex = radius;
    next->Scale = (radius << 12) / 1500;
}

extern u_long D_801B0DDC[];

void func_801B0D08(s32 targetMask) {
    s32 count;
    s32 i;

    D_801D5294 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0DDC, 0, 0, 0);
    i = 0;
    count = 0;
    do {
        if ((targetMask >> i) & 1) {
            count += 1;
            if (count == 1) {
                D_801D5298 = i;
            }
        }
        i += 1;
    } while (i < 0xA);
    BattleEffectRegister(func_801B0B68);
    D_801D529C = 0;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x9B);
}
