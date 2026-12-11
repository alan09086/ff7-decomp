//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR unk0C;
    /* 0x14 */ s16 TargetIndex;
    /* 0x16 */ s16 Scale;     // 0x1000 == 1.0
    /* 0x18 */ u16 ScaleStep; // seeded 0x200
    /* 0x1A */ u16 Flags;
    /* 0x1C */ s16 DepthBias;
    /* 0x1E */ char pad1E[2];
} ThunderData; // size:0x20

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
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[4];
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Rotation;
    /* 0x18 */ s16 Speed;
    /* 0x1A */ s16 Scale;
    /* 0x1C */ s16 RotationStep;
    /* 0x1E */ s16 pad1E;
} ResistSparkData; // size:0x20

extern u16 D_801C075E[3];
extern s32 D_801C076C;
extern BattleSpriteDesc D_801B0000;
extern void* D_80163C74;

extern ThunderData g_BattleEffectSlots[];
extern void* D_801E0770;
extern u8 D_801C0770[2][MAGIC_PAGE_SIZE];
extern s32 D_801E0774;

void func_801B0218(void);

void func_801B0010(void) {
    BattleSpriteDesc sprite;
    s32 unused[4]; // Reserved local storage in the original frame.
    ResistSparkData* effect;
    s32 speed;
    s32 angle;
    s32 shade;
    s32 frame;
    SVECTOR* scratch;
    MATRIX* matrix;

    sprite = D_801B0000;
    scratch = (SVECTOR*)0x1F800000;
    matrix = (MATRIX*)0x1F800008;
    effect = (ResistSparkData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 13) {
        sprite.b = 0x80;
        sprite.g = 0x80;
        sprite.r = 0x80;
    } else {
        frame -= 13;
        if (frame < 4) {
            shade = (-(frame << 7)) / 4 - 0x80;
            sprite.b = shade;
            sprite.g = shade;
            sprite.r = shade;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, 0);
    D_80163C74 = BattleEffectSpriteAdd(&sprite, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        scratch->vx = effect->Speed;
        scratch->vy = 0;
        scratch->vz = 0;
        RotMatrixYXZ(&effect->Rotation, matrix);
        ApplyMatrixSV(matrix, scratch, scratch);
        effect->Pos.vx += scratch->vx >> 4;
        effect->Pos.vy += scratch->vy >> 4;
        effect->Pos.vz += scratch->vz >> 4;
        speed = effect->Speed;
        effect->Speed = speed - ((speed * 3) >> 4);
        angle = effect->Rotation.vz;
        effect->Rotation.vz = angle + (((-0x400 - angle) * 3) >> 4);
        effect->Rotation.vx += effect->RotationStep;
    }
}

void func_801B0218(void) {
    s32 i;
    s32 angle;
    BarrierData* effect;
    ResistSparkData* spark;
    SVECTOR* rotation;
    u16* angleSlot;

    effect = (BarrierData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 10) {
            i = 0;
            angle = rand();
            angleSlot = D_801C075E;
            *angleSlot = angle & 0xFFF;
            if (i < D_801C076C) {
                rotation = (SVECTOR*)((u8*)angleSlot - 2);
                do {
                    spark = (ResistSparkData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0010)];
                    spark->Pos = effect->Pos;
                    spark->Scale = rand() % 768 + 0x100;
                    spark->Rotation = *rotation;
                    spark->Speed = (rand() % 400 + 100) * 16;
                    spark->RotationStep = rand() % 100 - 50;
                    rotation->vy += 0x1000 / D_801C076C;
                    i++;
                } while (i < D_801C076C);
            }
        } else {
            func_800D5774(effect->TargetIndex);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B044C(s32 target, s32 source) {
    BarrierData* effect;

    effect = (BarrierData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0218)];
    effect->TargetIndex = target;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->Pos.vy = 0;
    if (D_801E0774 >= 4) {
        BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x80);
    }
}

static void func_801B0504(void) {
    ThunderData* data;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E0770 = D_801C0770[data->AnimationFrame];
    data->AnimationFrame = data->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        data->StartFrame = -1;
    }
}

s32 BattleCountSetBits(s32 targetMask);
extern u_long D_801B063C[];

void func_801B0564(s32 targetMask, s32 callbackArg) {
    s32 bitCount;
    s32 animParam;

    BattleSetLoadTimToVram(D_801B063C, 0, 0, 0);
    BattleEffectRegister(func_801B0504);
    bitCount = BattleCountSetBits(targetMask);
    D_801E0774 = bitCount;
    animParam = 3;
    if (bitCount == 1) {
        animParam = 6;
    }
    D_801C076C = animParam;
    MagicAnimationRegister(targetMask, callbackArg, -(bitCount >= 4) & 0xA, func_801B044C);
    if (D_801E0774 < 4) {
        BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x80);
    }
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/resist", D_801B0000);
