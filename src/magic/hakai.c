//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern u_long D_801B04C4[];

typedef struct {
    char pad[0x1C];
    s16 TargetIndex;
    s16 CallbackArg;
} HakaiDirectorData;
void func_801B0180(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Scale;
    /* 0x16 */ s16 DepthBias;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 Rotation;
    /* 0x1C */ s16 FrameIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000Data; // size:0x20

extern u8 D_801B6768[2][0xC000];
extern void* D_801CE768;
extern Hari1000Data g_BattleEffectSlots[];

void func_801B0448(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0448(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801CE768 = D_801B6768[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

extern SpriteRenderDesc D_801B6754;
extern SpriteAnim* D_801B6760[];

void func_801B008C(void) {
    Hari1000Data* effect;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->unk18, effect->Scale);
    D_801B6754.frames = D_801B6760[effect->DepthBias];
    D_801B6754.frameIndex = effect->AnimationFrame;
    D_801CE768 = func_800D4D90(&D_801B6754, g_cDb->unk70, 0xC, D_801CE768);
    if (D_80062D98 == 0) {
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == D_801B6760[effect->DepthBias]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

s32 func_800C4FC8(s32 arg0, s32 arg1, s16 arg2);
extern s32 D_80163C74;

void func_801B0180(void) {
    Hari1000Data* effect;
    Hari1000Data* spawn;
    s16 animFrame;
    s16 radius;
    u16 maxDelay;
    s32 span;
    s32 jitter;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_80163C74 = func_800C4FC8(0, 0, (effect->AnimationFrame % 2) * 0x20 + 0x20);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x16) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
            BattleGetPartPosition(
                effect->FrameIndex, rand() % g_BattleModels[effect->FrameIndex].numBones, &spawn->Pos);
            spawn->Scale = -g_BattleModels[effect->FrameIndex].collisionRadius;
            radius = g_BattleModels[effect->FrameIndex].collisionRadius;
            maxDelay = g_BattleModels[effect->FrameIndex].collisionRadius;
            if (radius >= 0xAAB) {
                maxDelay = 0xAAA;
            }
            jitter = rand();
            span = (s16)maxDelay * 6;
            spawn->unk18 = span + jitter % span;
            spawn->DepthBias = rand() % 2;
        }
        animFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0x1E) {
            func_800D5774(effect->FrameIndex);
            effect->StartFrame = -1;
        }
    }
}

void func_801B03F4(s32 target, s32 callbackArg) {
    HakaiDirectorData* effect;

    effect = (HakaiDirectorData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0180)];
    effect->TargetIndex = target;
    effect->CallbackArg = callbackArg;
}

void func_801B0448(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B04C4, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B03F4);
    func_800BBA84(0x186, callbackArg, 0);
}
