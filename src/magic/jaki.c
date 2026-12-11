//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ MATRIX* Matrix;
    /* 0x18 */ s16 Scale;
    /* 0x1A */ char pad1A[2];
} MovingEffectData;

extern SpriteRenderDesc D_801B2430;

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    s16 unk14;
    s16 unk16;
    s16 Scale;
    char pad1A[6];
} JakiParticleData;

typedef union {
    JakiParticleData particle;
    MovingEffectData moving;
} JakiSpawnData;

extern s32 D_801D3744;
extern s32 D_801D3748;
extern MATRIX D_801B243C;
extern MATRIX D_801B2480[150];
extern s32 D_801B0C2C;

extern u8 D_801B2428;
extern u8 D_801B2429;
extern u8 D_801B242A;
extern u16 D_801B242C;

extern s32 D_801D4A0C[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Rot;
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ char pad1A[6];
} BarrierData; // size:0x20

typedef struct {
    u8 bytes[8];
} BarrierBlock; // size:0x8

typedef struct {
    /* 0x00 */ s16 TargetIndex;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0x14];
} TearsData; // size:0x20

typedef struct {
    /* 0x00 */ s16 TargetIndex;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[0x18];
} MagicSlot; // size:0x1C

extern BarrierData g_BattleEffectSlots[];
extern EffectModel D_801B1828;
extern u8 D_801B3740[2][0x10000];
extern void* D_801D3740;

void func_801B08A8(void);
void func_801B0B40(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B0B40(targetMask, callbackArg);
    return &D_801B1828;
}

static void func_801B0028(void) {
    s32 i;
    s32* slot;

    for (i = 149, slot = D_801D4A0C; i >= 0; i--, slot--) {
        *slot = 0;
    }
}

typedef void (*MagicSlotCallback)(MagicSlot* slot);
extern MagicSlot D_801D3750[];
extern MagicSlotCallback D_801D47B8[];
extern s32 D_801D374C;

MagicSlot* func_801B004C(MagicSlotCallback ownerId) {
    s32 i;
    MagicSlot* slot;
    s32 offset;
    MagicSlotCallback* owner;

    i = 0;
    slot = D_801D3750;
    offset = 0;
    owner = D_801D47B8;
    for (; i < 0x96; slot++, offset += sizeof(MagicSlot), i++, owner++) {
        if (*owner == 0) {
            *owner = ownerId;
            *(s16*)((u8*)D_801D3750 + offset) = 0;
            *(s16*)((u8*)&D_801D3750[0].AnimationFrame + offset) = 0;
            return slot;
        }
    }
    return NULL;
}

void func_801B00C4(void) {
    s32 activeCount;
    s32 i;
    BarrierData* effect;

    activeCount = 0;
    i = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (; i < 150; i++) {
        if (D_801D47B8[i] != NULL) {
            D_801D47B8[i](&D_801D3750[i]);
            switch (D_801D3750[i].TargetIndex) {
            case -1:
                D_801D47B8[i] = NULL;
                break;
            default:
                activeCount++;
                break;
            }
        }
    }
    if (activeCount == 0 && g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B01BC(JakiParticleData* effect) {
    s32 frame;
    s8 brightness;
    u16* frameSlot;

    frame = effect->AnimationFrame;
    if (frame < 2) {
        brightness = frame << 6;
        D_801B242A = brightness;
        D_801B2429 = brightness;
        D_801B2428 = brightness;
    } else {
        frame -= 2;
        if (frame < 3) {
            brightness = -(frame << 7) / 2 - 0x80;
            D_801B242A = brightness;
            D_801B2429 = brightness;
            D_801B2428 = brightness;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, 0);
    frameSlot = &D_801B242C;
    *frameSlot = effect->StartFrame;
    D_801D3740 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)g_cDb->unk70, 0xC, D_801D3740);
    effect->AnimationFrame++;
    effect->Pos.vx += effect->Velocity.vx;
    effect->Pos.vy += effect->Velocity.vy;
    effect->Pos.vz += effect->Velocity.vz;
}

void func_801B02C4(MovingEffectData* effect) {
    MATRIX* matrix = (MATRIX*)0x1F800000;
    VECTOR* scale = (VECTOR*)0x1F800020;
    s32 frame;
    s8 fade;

    frame = effect->AnimationFrame;
    if (frame < 2) {
        fade = frame << 6;
        D_801B2430.color.r = D_801B2430.color.g = D_801B2430.color.b = fade;
    } else {
        frame -= 2;
        if (frame < 3) {
            fade = (-(frame << 7)) / 3 - 0x80;
            D_801B2430.color.r = D_801B2430.color.g = D_801B2430.color.b = fade;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }

    effect->Matrix->t[0] = effect->Pos.vx;
    effect->Matrix->t[1] = effect->Pos.vy;
    effect->Matrix->t[2] = effect->Pos.vz;

    CompMatrix(&g_BattleWorldView.m, effect->Matrix, matrix);
    BattleMatrixOrthonormalize(matrix);
    scale->vx = scale->vy = scale->vz = effect->Scale;
    ScaleMatrix(matrix, scale);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);

    D_801D3740 = func_800D4D90(&D_801B2430, g_cDb->unk70, 0xC, D_801D3740);

    effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
    effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
    effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Velocity.vz;
}

void func_801B0454(void) {
    MATRIX* matrix = (MATRIX*)0x1F800008;
    SVECTOR* direction;
    TearsData* effect;
    JakiSpawnData* spawned;
    s32 i;
    s16 frame;

    i = 0;
    effect = (TearsData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    direction = (SVECTOR*)0x1F800000;
    for (; i < D_801D3744; i++) {
        spawned = PS1_NULL_SLOT((JakiSpawnData*)func_801B004C((MagicSlotCallback)func_801B01BC));
        direction->vx = 0;
        direction->vy = rand() & 0xFFF;
        direction->vz = -(rand() & 0x7FF);
        RotMatrixYXZ(direction, matrix);
        direction->vx = rand() % 500 + 500;
        direction->vz = direction->vy = 0;
        ApplyMatrixSV(matrix, direction, direction);
        spawned->particle.Pos.vx = (u16)effect->Pos.vx + direction->vx * 5;
        spawned->particle.Pos.vy = (u16)effect->Pos.vy + (s16)(u16)direction->vy * 5;
        spawned->particle.Pos.vz = (u16)effect->Pos.vz + (s16)(u16)direction->vz * 5;
        spawned->particle.Velocity.vx = -direction->vx;
        spawned->particle.Velocity.vy = -direction->vy;
        spawned->particle.Velocity.vz = -direction->vz;
        spawned->particle.Scale = rand() % 0x1000 + 0x1000;
        spawned->particle.StartFrame = rand() % 3;
    }
    for (i = 0; i < D_801D3748; i++) {
        spawned = PS1_NULL_SLOT((JakiSpawnData*)func_801B004C((MagicSlotCallback)func_801B02C4));
        direction->vx = 0;
        direction->vy = rand() & 0xFFF;
        direction->vz = -(rand() & 0x7FF);
        RotMatrixYXZ(direction, matrix);
        direction->vx = rand() % 500 + 500;
        direction->vz = direction->vy = 0;
        ApplyMatrixSV(matrix, direction, direction);
        spawned->moving.Pos.vx = (u16)effect->Pos.vx + direction->vx * 5;
        spawned->moving.Pos.vy = (u16)effect->Pos.vy + (s16)(u16)direction->vy * 5;
        spawned->moving.Pos.vz = (u16)effect->Pos.vz + (s16)(u16)direction->vz * 5;
        spawned->moving.Velocity.vx = -direction->vx;
        spawned->moving.Velocity.vy = -direction->vy;
        spawned->moving.Velocity.vz = -direction->vz;
        spawned->moving.Scale = rand() % 0x1000 + 0x1000;
        spawned->moving.StartFrame = rand() % 3;
        BattleMatrixFromDirection(direction, matrix);
        MulMatrix0(matrix, &D_801B243C, &D_801B2480[D_801B0C2C]);
        spawned->moving.Matrix = &D_801B2480[D_801B0C2C];
        D_801B0C2C = (D_801B0C2C + 1) % 150;
    }
    frame = effect->AnimationFrame + 1;
    effect->AnimationFrame = frame;
    if (frame >= 15) {
        effect->TargetIndex = -1;
    }
}

void func_801B0454(void);

void func_801B08A8(void) {
    BarrierData* effect;
    BarrierData* nextEffect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 0) {
        nextEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0454)];
        *(BarrierBlock*)&nextEffect->TargetIndex = *(BarrierBlock*)&effect->TargetIndex;
    }
    if (effect->AnimationFrame == 0xF) {
        func_800D5774((u32)effect->StartFrame);
    }
    if (effect->AnimationFrame == 0x23) {
        effect->StartFrame = -1;
    }
    effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
}

static void func_801B0970(s32 target, s32 callbackArg) {
    TearsData* effect;

    effect = (TearsData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B08A8)];
    effect->TargetIndex = target;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
}

void BattleFixedPointRampReconfigure(s32 steps);
void func_800D5138(s32 arg0);

void func_801B09F0(void) {
    BarrierData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801D374C), 0x241);
        }
        if (effect->AnimationFrame == 25) {
            func_800D5138(1);
            BattleAkaoCommand(0x20, 0x40, 0x189);
        } else if (effect->AnimationFrame == 26) {
            BattleFixedPointRampReconfigure(5);
        } else if (effect->AnimationFrame == 30) {
            func_800D5138(1);
            BattleAkaoCommand(0x20, 0x40, 0x189);
        } else if (effect->AnimationFrame == 31) {
            BattleFixedPointRampReconfigure(10);
        }
        if (effect->AnimationFrame == 0x23) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B0AE0(void) {
    BarrierData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D3740 = D_801B3740[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 3) {
        effect->StartFrame = -1;
    }
}

s32 BattleCountSetBits(s32 targetMask);
void func_801B00C4(void);
void func_801B09F0(void);
extern u_long D_801B0C30[];

void func_801B0B40(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B0C30, 0, 0, 0);
    D_801D374C = targetMask;
    D_801D3744 = D_801D3748 = 0xE / BattleCountSetBits(targetMask);
    func_801B0028();
    BattleEffectRegister(func_801B0AE0);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B0970);
    BattleEffectRegister(func_801B00C4);
    BattleEffectRegister(func_801B09F0);
}
