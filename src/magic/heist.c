//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 OrbitAngle;
    /* 0x0E */ s16 PivotAngle;
    /* 0x10 */ s16 Phase;
    /* 0x12 */ s16 Roll;
    /* 0x14 */ s16 Pitch;
    /* 0x16 */ s16 Radius;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ s16 Facing;
    /* 0x1E */ char pad1E[2];
} HeistScopeData; // size:0x20

extern HeistScopeData g_BattleEffectSlots[];
extern u_long D_801B1208[];
extern s32 D_801D2FB0;
void func_801B0E88(void);
void func_801B048C(void);

extern void* D_801D2FA8;
extern char D_801BAFA8[];
extern char D_801C6FA8[];
extern s32* D_801D2FAC;

void func_801B1170(s32 targetMask);

static void func_801B0000(void) {
    D_801D2FA8 = g_dbIndex == 0 ? D_801BAFA8 : D_801C6FA8;
    if (g_BattleEffectCount < 2) {
        *D_801D2FAC = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B1170(targetMask); }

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

extern SVECTOR g_BattleCameraTarget;
extern SVECTOR g_BattleCameraPos;
extern s32 D_801B92D4[];
extern s32 D_801B9288[];

void func_801B048C(void) {
    SVECTOR rotation;
    SVECTOR offsetRotation;
    SVECTOR offset;
    MATRIX first;
    MATRIX matrix;
    MATRIX second;
    VECTOR scale;
    VECTOR direction;
    VECTOR cameraDirection;
    VECTOR axis;
    HeistScopeData* effect;
    s32 angle;
    s32 frames;
    s32 distance;
    s32 yaw;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = effect->Pitch;
    yaw = (u16)effect->Phase - 0x400;
    rotation.vy = effect->OrbitAngle + yaw;
    rotation.vz = 0;
    RotMatrix(&rotation, &first);
    rotation.vz = effect->Roll;
    RotMatrix(&rotation, &second);
    offsetRotation.vx = 0;
    offsetRotation.vy = effect->PivotAngle + effect->Phase;
    offsetRotation.vz = 0;
    RotMatrix(&offsetRotation, &matrix);
    offset.vx = effect->Radius;
    offset.vy = 0;
    offset.vz = 0;
    ApplyMatrix(&matrix, &offset, (VECTOR*)first.t);
    angle = effect->unk2 * 3;
    distance = angle;
    if (distance > 60) {
        distance = 60;
    }
    offset.vx += distance;
    ApplyMatrix(&matrix, &offset, (VECTOR*)second.t);
    first.t[0] += effect->Pos.vx;
    first.t[1] += effect->Pos.vy;
    first.t[2] += effect->Pos.vz;
    second.t[0] += effect->Pos.vx;
    second.t[1] += effect->Pos.vy;
    second.t[2] += effect->Pos.vz;
    if (effect->Facing == 0) {
        if (effect->unk2 >= 20) {
            direction.vx = effect->Pos.vx - first.t[0];
            direction.vy = 0;
            direction.vz = effect->Pos.vz - first.t[2];
            cameraDirection.vx = g_BattleCameraTarget.vx - g_BattleCameraPos.vx;
            cameraDirection.vy = 0;
            cameraDirection.vz = g_BattleCameraTarget.vz - g_BattleCameraPos.vz;
            VectorNormal(&direction, &direction);
            VectorNormal(&cameraDirection, &cameraDirection);
            angle = func_801B0074(&cameraDirection, &direction, &axis);
            if (angle < 0x81) {
                effect->Facing = 4;
            }
            if ((u32)(angle - 0x780) < 0x101) {
                effect->Facing = 2;
            }
            if ((u32)(angle - 0x380) < 0x101) {
                if (axis.vy > 0) {
                    effect->Facing = 3;
                } else {
                    effect->Facing = 1;
                }
            }
        }
    }
    if (effect->Facing != 0) {
        switch (effect->Facing) {
        case 2:
            frames = 16;
            offsetRotation.vx = 64;
            offsetRotation.vy = -80;
            offsetRotation.vz = 0;
            break;
        case 3:
            frames = 12;
            offsetRotation.vx = 32;
            offsetRotation.vy = 64;
            offsetRotation.vz = 0;
            break;
        case 4:
            frames = 10;
            offsetRotation.vx = -64;
            offsetRotation.vy = -96;
            offsetRotation.vz = 0;
            break;
        case 1:
            frames = 21;
            offsetRotation.vx = -80;
            offsetRotation.vy = 96;
            offsetRotation.vz = 0;
            break;
        }
        RotMatrix(&offsetRotation, &matrix);
        offset.vx = g_BattleCameraPos.vx - g_BattleCameraTarget.vx;
        offset.vy = g_BattleCameraPos.vy - g_BattleCameraTarget.vy;
        offset.vz = g_BattleCameraPos.vz - g_BattleCameraTarget.vz;
        ApplyMatrixSV(&g_BattleWorldView.m, &offset, &offset);
        ApplyMatrixSV(&matrix, &offset, &offset);
        TransposeMatrix(&g_BattleWorldView.m, &matrix);
        ApplyMatrixSV(&matrix, &offset, &offset);
        offset.vx += g_BattleCameraTarget.vx;
        offset.vy += g_BattleCameraTarget.vy;
        offset.vz += g_BattleCameraTarget.vz;
        angle = effect->unk2 - 20;
        first.t[0] += ((offset.vx - first.t[0]) / frames) * angle;
        first.t[1] += ((offset.vy - first.t[1]) / frames) * angle;
        first.t[2] += ((offset.vz - first.t[2]) / frames) * angle;
        second.t[0] += ((offset.vx - second.t[0]) / frames) * angle;
        second.t[1] += ((offset.vy - second.t[1]) / frames) * angle;
        second.t[2] += ((offset.vz - second.t[2]) / frames) * angle;
    }
    scale.vx = scale.vy = scale.vz = effect->unk18;
    CompMatrix(&g_BattleWorldView.m, &first, &matrix);
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    ((ModelRenderDesc*)0x1F800000)->model = D_801B92D4;
    ((ModelRenderDesc*)0x1F800000)->flags = 0x80;
    ((ModelRenderDesc*)0x1F800000)->uvOffset = 0;
    ((ModelRenderDesc*)0x1F800000)->color = 0;
    ((ModelRenderDesc*)0x1F800000)->tpage = 0;
    ((ModelRenderDesc*)0x1F800000)->clut = 0;
    D_801D2FA8 = func_800D29D4((ModelRenderDesc*)0x1F800000, g_cDb->unk70, 12, D_801D2FA8);
    CompMatrix(&g_BattleWorldView.m, &second, &matrix);
    matrix.t[2] -= effect->unk2 * 2;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    ((ModelRenderDesc*)0x1F800000)->model = D_801B9288;
    D_801D2FA8 = func_800D29D4((ModelRenderDesc*)0x1F800000, g_cDb->unk70, 12, D_801D2FA8);
    if (effect->unk2 >= 41) {
        effect->unk0 = -1;
    }
    if (D_80062D98 == 0) {
        effect->OrbitAngle -= 0x100;
        effect->Roll += 0x180;
        if (effect->Facing != 0) {
            effect->OrbitAngle += 0x180;
            effect->Pitch += 0x40;
        }
        if (effect->Facing == 0) {
            effect->PivotAngle -= 0x100;
        }
        if (effect->unk2 < 20) {
            effect->unk18 += effect->unk1A;
        }
        if (effect->unk2 < 20 || effect->Facing != 0) {
            effect->unk2++;
        }
    }
}

typedef struct {
    u8 bytes[8];
} HeistBlock; // size:0x8
extern HeistBlock D_801B92D8[0x82];

void func_801B0C5C(HeistBlock* src) {
    s32 i;

    for (i = 0; i < 0x82; i++) {
        D_801B92D8[i] = src[i];
    }
}

typedef struct {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ u16 unk4;
    /* 0x6 */ u16 unk6;
} HeistRecord; // size:0x8

void func_801B0CA8(HeistRecord* from, HeistRecord* to, HeistRecord* delta) {
    s32 i;

    for (i = 0; i < 0x82; i++) {
        delta[i].unk0 = to[i].unk0 - from[i].unk0;
        delta[i].unk2 = to[i].unk2 - from[i].unk2;
        delta[i].unk4 = to[i].unk4 - from[i].unk4;
    }
}

void gteMIMefunc(HeistBlock* arg0, HeistRecord* arg1, s32 arg2, s16 arg3);
extern HeistRecord D_801BA378;
extern HeistRecord D_801BA788;
extern HeistRecord D_801BAB98;
extern HeistRecord D_801D2FB4;

void func_801B0D00(void) {
    HeistRecord* source;
    HeistScopeData* slot;
    s16 sum;
    u32 i;

    if (D_80062D98 == 0) {
        slot = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (slot->unk2 < 7) {
            if (slot->unk2 == 1) {
                slot->unk18 = 0;
                slot->unk1A = 0x2AA;
                func_801B0CA8(&D_801BA378, &D_801BA788, &D_801D2FB4);
            }
            source = &D_801BA378;
        } else {
            if (slot->unk2 == 7) {
                slot->unk18 = 0;
                slot->unk1A = 0x333;
                func_801B0CA8(&D_801BA788, &D_801BAB98, &D_801D2FB4);
            }
            source = &D_801BA788;
        }
        func_801B0C5C((HeistBlock*)source);
        gteMIMefunc(D_801B92D8, &D_801D2FB4, 0x82, slot->unk18);
        if (slot->unk2 == 0x14) {
            i = 0;
            do {
                if ((1 << i) & D_801D2FB0) {
                    func_800D5774(i);
                }
                i += 1;
            } while ((s32)i < 0xA);
            slot->unk0 = -1;
        }
        sum = (u16)slot->unk18 + slot->unk1A;
        slot->unk18 = sum;
        if (sum >= 0x1001) {
            slot->unk18 = 0x1000;
        }
        slot->unk2 = (s16)((u16)slot->unk2 + 1);
    }
}

void func_801B0E88(void) {
    s32 i;
    s32 count;
    s32 target;
    s32 slotIndex;
    HeistScopeData* slots;
    HeistScopeData* first;
    HeistScopeData* effect;

    i = 0;
    count = 0;
    do {
        if ((1 << i) & D_801D2FB0) {
            count++;
            if (count == 1) {
                target = i;
            }
        }
        i++;
    } while (i < 10);
    g_BattleEffectSlots[g_BattleEffectCursor].unk0 = -1;
    BattleEffectRegister(func_801B0D00);
    slotIndex = BattleEffectRegister(func_801B048C);
    slots = g_BattleEffectSlots;
    first = &slots[slotIndex];
    if (count == 1) {
        BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &first->Pos);
        first->Radius = g_BattleModels[target].collisionRadius + 224;
        if (first->Radius >= 1901) {
            first->Radius = 1900;
        }
    } else {
        BattleEntityGetCenter(D_801D2FB0, &first->Pos);
        first->Pos.vy = -896;
        first->Radius = 1344;
    }
    first->Phase = first->OrbitAngle = first->PivotAngle = first->Roll = first->Pitch = 0;
    first->unk18 = 0x400;
    first->unk1A = 0x100;
    first->Facing = 0;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B048C)];
    effect->Pos = first->Pos;
    effect->OrbitAngle = effect->PivotAngle = effect->Roll = effect->Pitch = 0;
    effect->Phase = 0x400;
    effect->Radius = first->Radius;
    effect->unk18 = first->unk18;
    effect->unk1A = first->unk1A;
    effect->Facing = 0;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B048C)];
    effect->Pos = first->Pos;
    effect->OrbitAngle = effect->PivotAngle = effect->Roll = effect->Pitch = 0;
    effect->Phase = 0x800;
    effect->Radius = first->Radius;
    effect->unk18 = first->unk18;
    effect->unk1A = first->unk1A;
    effect->Facing = 0;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B048C)];
    effect->Pos = first->Pos;
    effect->OrbitAngle = effect->PivotAngle = effect->Roll = effect->Pitch = 0;
    effect->Phase = 0xC00;
    effect->Radius = first->Radius;
    effect->unk18 = first->unk18;
    effect->unk1A = first->unk1A;
    effect->Facing = 0;
    func_801B0C5C((HeistBlock*)&D_801BA378);
}

void func_801B1170(s32 targetMask) {
    D_801D2FAC = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B1208, 0, 0, 0);
    BattleEffectRegister(func_801B0E88);
    D_801D2FB0 = targetMask;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x53);
}
