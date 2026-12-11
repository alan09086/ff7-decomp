//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 CallbackArg;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Velocity;
    /* 0x18 */ s16 unk18;     // inferred
    /* 0x1A */ char pad1A[6]; // maybe part of unk18[4]?
} BerserkData;                // size:0x20

// 8 bytes with alignment 1: a copy of one compiles to lwl/lwr pairs
typedef struct {
    u8 bytes[8];
} Block;

extern BerserkData g_BattleEffectSlots[];
extern void* D_801EF334;
extern SpriteAnim D_801D11C4;
extern SpriteAnim D_801D106C;
extern u8 D_801D1334[2][0xF000];

extern u_long D_801B0858[];

s32 BattleCountSetBits(s32 targetMask);
void func_801B0454(void);
void func_801B06B0(s32 target, s32 callbackArg);
void func_801B07D0(s32 targetMask, s32 callbackArg);

static void func_801B0018(s32 targetMask, s32 callbackArg) { func_801B07D0(targetMask, callbackArg); }

extern ModelRenderDesc D_801D131C;
extern SVECTOR D_801D132C;

void func_801B0038(void) {
    MATRIX matrix;
    VECTOR scale;
    s32 unused[12];
    BerserkData* effect;
    u32 tile;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    tile = (u16)effect->AnimationFrame & 3;
    D_801D131C.uvOffset = (tile & 1) << 7;
    D_801D131C.tpage = (tile >> 1) | 0x20;
    D_801D132C.vy = (effect->AnimationFrame * 80) & 0xFFF;
    if (effect->AnimationFrame < 0) {
        scale.vx = scale.vy = scale.vz = DIV_BY_ZERO(effect->AnimationFrame << 12);
    } else {
        scale.vx = scale.vy = scale.vz = 0x1000;
    }
    frame = effect->AnimationFrame;
    if (frame < 12) {
        D_801D131C.color = 0x80;
    } else {
        D_801D131C.color = 0x80 - (((frame - 12) << 7) / 10);
    }
    SetFarColor(0, 0, 0);
    RotMatrixYXZ(&D_801D132C, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801EF334 = func_800D29D4(&D_801D131C, g_cDb->unk70, 12, D_801EF334);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 22) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0228(void) {
    SpriteRenderDesc desc = {&D_801D106C, {0x80, 0x80, 0x80, 0x2E}, 0, 0};
    BerserkData* effect;
    s32 animFrame;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    desc.frameIndex = (u16)effect->AnimationFrame & 3;
    animFrame = effect->AnimationFrame;
    if (animFrame < 0xC) {
        desc.color.r = desc.color.g = desc.color.b = 0x80;
    } else {
        desc.color.r = desc.color.g = desc.color.b = -0x80 - (((animFrame - 0xC) << 7) / 5);
    }
    BattleSetBillboardMatrix(&effect->Pos, 0x2500, effect->unk18);
    D_801EF334 = func_800D4D90(&desc, g_cDb->unk70, 0xC, D_801EF334);
    if (D_80062D98 == 0) {
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0x11) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B034C(void) {
    SpriteRenderDesc desc = {&D_801D11C4, {0x80, 0x80, 0x80, 0x2E}, 0, 0};
    BerserkData* effect;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    desc.frameIndex = (u16)effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, 0x1500, 0);
    D_801EF334 = func_800D4D90(&desc, g_cDb->unk70, 0xC, D_801EF334);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Velocity.vy -= 8;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0xE) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0228(void);
void func_801B034C(void);
s32 rand();

void func_801B0454(void) {
    BerserkData* spawned;
    BerserkData* effect;
    s32 angle;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0038)];
            *(Block*)&spawned->Pos = *(Block*)&effect->Pos;
            spawned->Pos.vy = 0;
            if (effect->AnimationFrame == 0) {
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0228)];
                *(Block*)&spawned->Pos = *(Block*)&effect->Pos;
                spawned->unk18 = -(u16)g_BattleModels[effect->TargetIndex].collisionRadius;
            }
        }
        if ((u16)effect->AnimationFrame < 8U) {
            i = 0;
            do {
                i += 1;
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B034C)];
                *(Block*)&spawned->Pos = *(Block*)&effect->Pos;
                spawned->Pos.vy = 0;
                angle = rand() & 0xFFF;
                spawned->Pos.vx = (u16)spawned->Pos.vx + ((s32)(rsin(angle) * 0xFA) >> 0xC);
                spawned->Pos.vz = (u16)spawned->Pos.vz + ((s32)(rcos(angle) * 0xFA) >> 0xC);
                spawned->Velocity.vx = (s16)((u32)(rsin(angle) * 0x23) >> 0xB);
                spawned->Velocity.vz = (s16)((u32)(rcos(angle) * 0x23) >> 0xB);
                spawned->Velocity.vy = 0;
            } while (i < 3);
        }
        if (effect->AnimationFrame == 8) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B06B0(s32 target, s32 callbackArg) {
    BerserkData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0454)];
    effect->CallbackArg = callbackArg;
    effect->TargetIndex = target;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    func_800D5774(target);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_BattleModels[target].rootTrans), 0x42);
}

static void func_801B0764(void) {
    BerserkData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EF334 = D_801D1334[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B07D0(s32 targetMask, s32 callbackArg) {
    s32 frameStep;

    frameStep = (BattleCountSetBits(targetMask) >= 4) * 8;
    BattleSetLoadTimToVram(D_801B0858, 0, 0, 0);
    BattleEffectRegister(func_801B0764);
    MagicAnimationRegister(targetMask, callbackArg, frameStep, func_801B06B0);
}
