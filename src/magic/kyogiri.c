//! PSYQ=3.3 CC1=2.6.3

// Retain both pause reads with the per-file volatile flag.
#define FF7_PAUSE_FLAG_VOLATILE
#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ char pad06[2];
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ char pad10[4];
    /* 0x14 */ s16 DepthBias;
    /* 0x16 */ char pad16[0xA];
} KyogiriAttachData; // size:0x20

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SpriteAnim* frames;
    /* 0x14 */ s16 DepthBias;
    /* 0x16 */ char pad16[2];
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ char pad1A[6];
} BarrierData; // size:0x20

// 8 bytes with alignment 1: a copy of one compiles to lwl/lwr pairs
typedef struct {
    u8 bytes[8];
} Block;

extern void* D_801D3620;
extern u8 D_801B3620[2][MAGIC_PAGE_SIZE];
extern BarrierData g_BattleEffectSlots[];

void func_801B0348(void);

MATRIX* BattleSetMatrixPosition(SVECTOR* pos, s32 depthBias, MATRIX* m);

void func_801B0000(void) {
    SpriteRenderDesc desc;
    VECTOR scale;
    MATRIX matrix;
    SVECTOR rot;
    BarrierData* barrier;
    s8 colour;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    desc.frames = barrier->frames;
    desc.frameIndex = 0;
    colour = (-(barrier->AnimationFrame << 7) / 8) - 0x80;
    desc.color.b = colour;
    desc.color.g = colour;
    desc.color.r = colour;
    desc.color.cd = 0x2E;
    scale.vx = scale.vy = scale.vz = (barrier->StartFrame * 0x6FFF) / 8 + 0x1000;
    rot.vy = 0;
    rot.vx = 0;
    rot.vz = barrier->StartFrame * 256;
    RotMatrixYXZ(&rot, &matrix);
    ScaleMatrix(&matrix, &scale);
    BattleSetMatrixPosition(&barrier->Pos, barrier->DepthBias, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D3620 = func_800D4D90(&desc, (u32**)g_cDb->unk70, 0xC, D_801D3620);
    if (D_80062D98 == 0) {
        barrier->AnimationFrame = (u16)barrier->AnimationFrame + 1;
        if (barrier->AnimationFrame >= 8) {
            barrier->StartFrame = -1;
        }
    }
}

void func_801B0168(void) {
    SpriteRenderDesc desc;
    VECTOR unusedScale;
    MATRIX unusedMatrix;
    SVECTOR unusedRotation;
    BarrierData* barrier;
    BarrierData* spawn;
    u8 paused;
    s32 frame;
    s8 colour;
    s16 scale;
    s32 spawnFrame;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    desc.frames = barrier->frames;
    desc.frameIndex = 0;
    frame = barrier->AnimationFrame;
    if (frame < 4) {
        colour = frame << 5;
        desc.color.b = colour;
        desc.color.g = colour;
        desc.color.r = colour;
        desc.color.cd = 0x2E;
        scale = -(barrier->AnimationFrame * 0x3000) / 4 + 0x4000;
        BattleSetBillboardMatrix(&barrier->Pos, (s16)scale, barrier->DepthBias);
        D_801D3620 = func_800D4D90(&desc, (u32**)g_cDb->unk70, 0xC, D_801D3620);
    } else if ((spawnFrame = frame + barrier->StartFrame) < 0x25) {
        desc.color.b = 0x80;
        desc.color.g = 0x80;
        desc.color.r = 0x80;
        desc.color.cd = 0x2E;
        BattleSetBillboardMatrix(&barrier->Pos, 0x1000, barrier->DepthBias);
        D_801D3620 = func_800D4D90(&desc, (u32**)g_cDb->unk70, 0xC, D_801D3620);
    } else if ((spawnFrame -= 0x25) < 8) {
        paused = D_80062D98;
        if (paused == 0) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
            spawn->AnimationFrame = spawnFrame * 3 / 4;
            *(Block*)&spawn->Pos = *(Block*)&barrier->Pos;
            {
                SpriteAnim* frames = barrier->frames;
                spawn->StartFrame = spawnFrame;
                spawn->frames = frames;
            }
            spawn->DepthBias = (u16)barrier->DepthBias;
        }
    } else {
        barrier->StartFrame = -1;
        return;
    }
    if (D_80062D98 == 0) {
        barrier->AnimationFrame = (u16)barrier->AnimationFrame + 1;
    }
}

void func_801B0168(void);
extern SpriteAnim D_801B350C;
extern SpriteAnim D_801B352C;
extern SpriteAnim D_801B3588;

void func_801B0348(void) {
    BarrierData* effect;
    BarrierData* spawn;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 5) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0168)];
            spawn->frames = &D_801B350C;
            spawn->StartFrame = (s16)(u16)effect->AnimationFrame;
            *(Block*)&spawn->Pos = *(Block*)&effect->Pos;
            spawn->DepthBias = (s16)(u16)effect->DepthBias;
        }
        if (effect->AnimationFrame == 9) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x12);
        }
        if (effect->AnimationFrame == 0xF) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0168)];
            spawn->frames = &D_801B352C;
            spawn->StartFrame = (s16)(u16)effect->AnimationFrame;
            *(Block*)&spawn->Pos = *(Block*)&effect->Pos;
            spawn->DepthBias = (s16)(u16)effect->DepthBias;
        }
        if (effect->AnimationFrame == 0x13) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x12);
        }
        if (effect->AnimationFrame == 0x1A) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0168)];
            spawn->frames = &D_801B3588;
            spawn->StartFrame = (s16)(u16)effect->AnimationFrame;
            *(Block*)&spawn->Pos = *(Block*)&effect->Pos;
            spawn->DepthBias = (s16)(u16)effect->DepthBias;
        }
        if (effect->AnimationFrame == 0x1E) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x1B);
        }
        if (effect->AnimationFrame == 0x25) {
            func_800D5774((u32)effect->TargetIndex);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x21);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B059C(s32 target, s32 callbackArg) {
    KyogiriAttachData* effect;

    effect = (KyogiriAttachData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0348)];
    effect->TargetIndex = target;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->DepthBias = -g_BattleModels[target].collisionRadius;
}

static void func_801B063C(void) {
    BarrierData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D3620 = D_801B3620[barrier->AnimationFrame];
    barrier->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        barrier->StartFrame = -1;
    }
}

extern EffectModel D_801B0714;
extern u_long D_801B14CC;

EffectModel* func_801B069C(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(&D_801B14CC, 0, 0, 0);
    BattleEffectRegister(func_801B063C);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B059C);
    return &D_801B0714;
}
