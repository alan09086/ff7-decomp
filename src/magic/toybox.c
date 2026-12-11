//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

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
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ union {
        s16 Angle;
        s16 OuterRadius;
    } u;
    /* 0x0E */ s16 InnerRadius;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 Scale;
    /* 0x14 */ s16 Speed;
    /* 0x16 */ s16 Height;
    /* 0x18 */ s16 VerticalSpeed;
    /* 0x1A */ char pad1A[6];
} ToyboxData;

typedef struct {
    u8 bytes[8];
} Block;

extern ToyboxData g_BattleEffectSlots[];
extern s32 D_801D9A38;
extern s32 D_801D9A3C;
extern s32 D_801BBDB8[];
extern s32 D_801BCA6C[];
extern s32 D_801C00E0[];
extern s32* D_801D9A48;
extern void* D_801D9A30;
extern char D_801C1A30[];
extern char D_801CDA30[];
extern Lv5DeathData* D_801D9A34;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR unk4; // inferred
    /* 0x0C */ char padC[6];
    /* 0x12 */ s16 unk12; // inferred
    /* 0x14 */ char pad14[2];
    /* 0x16 */ u16 unk16;     // inferred
    /* 0x18 */ u16 unk18;     // inferred
    /* 0x1A */ char pad1A[6]; // maybe part of unk18[4]?
} HanmmerData;
extern s8 D_801C1A18;
extern SpriteRenderDesc D_801C1A24;

void func_801B075C(void);
void func_801B0D30(void);
void func_801B1530(s32 actor, s32 callbackArg, s32 variant);

static void func_801B0000(void) {
    D_801D9A30 = g_dbIndex == 0 ? D_801C1A30 : D_801CDA30;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801D9A34 = -1;
    }
}

void func_801B0054(s32 arg0, s32 arg1) { func_801B1530(arg0, arg1, 0); }

static void func_801B0074(s32 actor, s32 arg1) { func_801B1530(actor, arg1, 1); }

static void func_801B0094(s32 actor, s32 arg1) { func_801B1530(actor, arg1, 2); }

static void func_801B00B4(s32 actor, s32 arg1) { func_801B1530(actor, arg1, 3); }

static s32 func_801B00D4(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B01B0(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

static void func_801B032C(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static s16 func_801B0408(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);
extern s32 D_801BAA54;

void func_801B04EC(void) {
    SVECTOR rotation;
    SVECTOR tilt;
    SVECTOR heightOffset;
    MATRIX transform;
    MATRIX tiltMatrix;
    VECTOR scale;
    ToyboxData* effect;
    s16 scaleValue;
    u16 angle;
    s32 slot;

    rotation.vx = 0;
    rotation.vy = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    angle = (u16)effect->u.Angle;
    rotation.vz = angle;
    RotMatrix(&rotation, &transform);
    heightOffset.vx = (u16)effect->Height;
    heightOffset.vy = 0;
    heightOffset.vz = 0;
    tilt.vx = 0;
    tilt.vy = (u16)effect->unk10 + 0x400;
    tilt.vz = 0;
    RotMatrix(&tilt, &tiltMatrix);
    MulMatrix0(&tiltMatrix, &transform, &transform);
    ApplyMatrix(&tiltMatrix, &heightOffset, (VECTOR*)&transform.t[0]);
    transform.t[0] += effect->Pos.vx;
    transform.t[1] += effect->Pos.vy - effect->VerticalSpeed;
    transform.t[2] += effect->Pos.vz;
    scaleValue = effect->Scale;
    scale.vx = scale.vy = scale.vz = scaleValue;
    ScaleMatrix(&transform, &scale);
    CompMatrix(&g_BattleWorldView.m, &transform, &transform);
    SetRotMatrix(&transform);
    SetTransMatrix(&transform);
    *(s32**)0x1F800000 = &D_801BAA54;
    *(s32*)0x1F800004 = 0x80;
    *(s16*)0x1F800008 = 0;
    *(s16*)0x1F80000A = 0;
    *(s16*)0x1F80000C = 0;
    *(s16*)0x1F80000E = 0;
    D_801D9A30 = func_800D29D4((ModelRenderDesc*)0x1F800000, (u32**)g_cDb->unk70, 0xC, D_801D9A30);
    if (effect->AnimationFrame >= 0x1A) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0x10) {
            slot = 0;
            do {
                if ((1 << slot) & D_801D9A38) {
                    func_800D5774(slot);
                }
                slot += 1;
            } while (slot < 0xA);
        }
        if ((u16)effect->AnimationFrame - 0xA < 4U) {
            effect->u.Angle = (u16)effect->u.Angle + (u16)effect->InnerRadius;
        }
        if (effect->AnimationFrame < 8) {
            effect->Scale = (u16)effect->Scale + (u16)effect->Speed;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B075C(void) {
    SVECTOR rotation;
    MATRIX transform;
    VECTOR scale;
    ToyboxData* effect;
    s16 scaleValue;
    u16 angle;
    u32 slot;

    rotation.vx = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    angle = (u16)effect->u.Angle;
    rotation.vz = 0;
    rotation.vy = angle;
    RotMatrix(&rotation, &transform);
    transform.t[0] = (s32)effect->Pos.vx;
    transform.t[1] = effect->Pos.vy + effect->Height;
    transform.t[2] = (s32)effect->Pos.vz;
    scaleValue = effect->Scale;
    scale.vx = scale.vy = scale.vz = scaleValue;
    ScaleMatrix(&transform, &scale);
    CompMatrix(&g_BattleWorldView.m, &transform, &transform);
    SetRotMatrix(&transform);
    SetTransMatrix(&transform);
    *(s32*)0x1F800004 = 0x180;
    *(s16*)0x1F800008 = 0;
    *(s16*)0x1F80000A = 0;
    *(s16*)0x1F80000C = 0;
    *(s16*)0x1F80000E = 0;
    *(s32**)0x1F800000 = D_801D9A48;
    D_801D9A30 = func_800D29D4((ModelRenderDesc*)0x1F800000, (u32**)g_cDb->unk70, 0xC, D_801D9A30);
    if (effect->AnimationFrame >= 0x1A) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0x10) {
            slot = 0;
            do {
                if ((1 << slot) & D_801D9A38) {
                    func_800D5774(slot);
                }
                slot += 1;
            } while ((s32)slot < 0xA);
        }
        if (effect->AnimationFrame < 6) {
            effect->Height = (u16)effect->Height + (u16)effect->VerticalSpeed;
        }
        if (effect->AnimationFrame == 6) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0xA6);
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0960(void) {
    HanmmerData* effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    s8* frameByte = &D_801C1A18;
    s32 frameOffset = effect->AnimationFrame << 5;

    *frameByte = frameOffset;
    BattleSetBillboardMatrix(&effect->unk4, (s32)effect->unk12, 0);
    D_801D9A30 = BattleEffectSpriteAdd((BattleSpriteDesc*)(frameByte - 4), g_cDb->unk70, 0xC, D_801D9A30);
    if (effect->AnimationFrame >= 7) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        u16 nextFrame = (u16)effect->AnimationFrame + 1;

        effect->unk4.vx = (u16)effect->unk4.vx + effect->unk16;
        effect->unk4.vz = (u16)effect->unk4.vz + effect->unk18;
        effect->AnimationFrame = nextFrame;
    }
}

void func_801B0A40(void) {
    ToyboxData* effect;
    u16* frame;
    u16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = &D_801C1A24.frameIndex;
    *frame = effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, 0);
    D_801D9A30 = func_800D4D90(&D_801C1A24, g_cDb->unk70, 12, D_801D9A30);
    if (effect->AnimationFrame >= 11) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        nextFrame = effect->AnimationFrame + 1;
        effect->Pos.vx = (u16)effect->Pos.vx + effect->Height;
        effect->Pos.vz = (u16)effect->Pos.vz + effect->VerticalSpeed;
        effect->AnimationFrame = nextFrame;
    }
}

void func_801B0B1C(void) {
    ToyboxData* slot;
    ToyboxData* particle;
    VECTOR dir;
    s32 i;
    s32 radius;
    s32 speed;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if ((u32)((u16)slot->AnimationFrame - 0xE) < 4U) {
            for (i = 0; i < 12; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0960)];
                dir.vx = rand() % 0x1000 - 0x800;
                dir.vy = 0;
                dir.vz = rand() % 0x1000 - 0x800;
                VectorNormal(&dir, &dir);
                radius = (slot->u.Angle - slot->InnerRadius) + rand() % (slot->InnerRadius * 2);
                particle->Pos.vx = (u16)slot->Pos.vx + ((radius * dir.vx) >> 12);
                particle->Pos.vy = (u16)slot->Pos.vy;
                particle->Pos.vz = (u16)slot->Pos.vz + ((radius * dir.vz) >> 12);
                particle->Scale = slot->Scale;
                speed = slot->Speed + rand() % 0x20;
                particle->Height = (speed * dir.vx) >> 12;
                particle->VerticalSpeed = (speed * dir.vz) >> 12;
            }
        }
        if (slot->AnimationFrame >= 0x1A) {
            slot->StartFrame = -1;
        }
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

void func_801B0A40(void);
s32 rand(void);

void func_801B0D30(void) {
    ToyboxData* slot;
    ToyboxData* particle;
    VECTOR dir;
    s32 i;
    s32 radius;
    s32 speed;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if ((u32)((u16)slot->AnimationFrame - 6) < 4U) {
            for (i = 0; i < 12; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0A40)];
                dir.vx = rand() % 0x1000 - 0x800;
                dir.vy = 0;
                dir.vz = rand() % 0x1000 - 0x800;
                VectorNormal(&dir, &dir);
                radius = slot->InnerRadius + rand() % (slot->u.Angle - slot->InnerRadius + 0x64);
                particle->Pos.vx = (u16)slot->Pos.vx + ((radius * dir.vx) >> 12);
                particle->Pos.vy = (u16)slot->Pos.vy;
                particle->Pos.vz = (u16)slot->Pos.vz + ((radius * dir.vz) >> 12);
                particle->Scale = slot->Scale;
                speed = slot->Speed + rand() % 0x20;
                particle->Height = (speed * dir.vx) >> 12;
                particle->VerticalSpeed = (speed * dir.vz) >> 12;
            }
        }
        if (slot->AnimationFrame >= 0x1A) {
            slot->StartFrame = -1;
        }
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

void func_801B04EC();
void func_801B0B1C();
extern VECTOR D_801C1A04;
extern SVECTOR D_801D9A40;

void func_801B0F40(void) {
    SVECTOR center;
    VECTOR dir;
    VECTOR outVec;
    s32 angle;
    ToyboxData* slots = g_BattleEffectSlots;
    ToyboxData* effect;

    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    BattleEntityGetCenter(D_801D9A38, &center);
    center.vy = 0;
    BattleGetPartPosition(D_801D9A3C, g_BattleModels[D_801D9A3C].boneIndices[0], &D_801D9A40);
    dir.vy = 0;
    dir.vx = D_801D9A40.vx - center.vx;
    dir.vz = D_801D9A40.vz - center.vz;
    VectorNormal(&dir, &dir);
    angle = func_801B00D4(&D_801C1A04, &dir, &outVec);
    if (outVec.vy < 0) {
        angle = -angle;
    }
    effect = &slots[BattleEffectRegister(func_801B04EC)];
    *(Block*)&effect->Pos = *(Block*)&center;
    effect->InnerRadius = -0x100;
    effect->Speed = 0x49B;
    effect->Height = 0x7C9;
    effect->u.Angle = 0;
    effect->unk10 = angle;
    effect->Scale = 0;
    effect->VerticalSpeed = 0x5A0;
    effect = &slots[BattleEffectRegister(func_801B0B1C)];
    *(Block*)&effect->Pos = *(Block*)&center;
    effect->u.Angle = 0x279;
    effect->InnerRadius = 0x13C;
    effect->Scale = 0x39DF;
    effect->Speed = 0x74;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801D9A38), 0xA4);
}

static void func_801B111C(void) {
    SVECTOR pos;
    ToyboxData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleEntityGetCenter(D_801D9A38, &pos);
    pos.vy = 0;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B075C)];
    effect->Pos = pos;
    effect->u.Angle = rand() % 0x1000;
    effect->Scale = 0x19E7;
    effect->Height = -0xDAC;
    effect->VerticalSpeed = 0x247;
    D_801D9A48 = D_801BBDB8;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0D30)];
    effect->Pos = pos;
    effect->u.OuterRadius = 0xA28;
    effect->InnerRadius = 0x6A4;
    effect->Scale = 0x39DF;
    effect->Speed = 0xD3;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801D9A38), 0x85);
}

static void func_801B1278(void) {
    SVECTOR pos;
    ToyboxData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleEntityGetCenter(D_801D9A38, &pos);
    pos.vy = 0;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B075C)];
    effect->Pos = pos;
    effect->u.Angle = rand() % 0x1000;
    effect->Scale = 0x1124;
    effect->Height = -0xDAC;
    effect->VerticalSpeed = 0x247;
    D_801D9A48 = D_801BCA6C;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0D30)];
    effect->Pos = pos;
    effect->u.OuterRadius = 0x8FC;
    effect->InnerRadius = 0x578;
    effect->Scale = 0x39DF;
    effect->Speed = 0xD3;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801D9A38), 0x85);
}

void func_801B13D4(void) {
    SVECTOR pos;
    ToyboxData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleEntityGetCenter(D_801D9A38, &pos);
    pos.vy = 0;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B075C)];
    effect->Pos = pos;
    effect->u.Angle = rand() % 0x1000;
    effect->Scale = 0x1200;
    effect->Height = -0xDAC;
    effect->VerticalSpeed = 0x247;
    D_801D9A48 = D_801C00E0;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0D30)];
    effect->Pos = pos;
    effect->u.OuterRadius = 0x578;
    effect->InnerRadius = 0x384;
    effect->Scale = 0x2924;
    effect->Speed = 0x96;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801D9A38), 0x85);
}

void func_801B0F40(void);
void func_801B13D4(void);
extern u_long D_801B1638[];

void func_801B1530(s32 actor, s32 callbackArg, s32 variant) {
    D_801D9A34 = (Lv5DeathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B1638, 0, 0, 0);
    D_801D9A38 = actor;
    D_801D9A3C = callbackArg;
    switch (variant) {
    case 0:
        BattleEffectRegister(func_801B0F40);
        break;
    case 1:
        BattleEffectRegister(func_801B111C);
        break;
    case 2:
        BattleEffectRegister(func_801B1278);
        break;
    case 3:
        BattleEffectRegister(func_801B13D4);
        break;
    }
}
