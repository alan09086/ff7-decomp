//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 TargetIndex;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0x14];
} TearsData; // size:0x20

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

extern BarrierData g_BattleEffectSlots[];
extern void* D_801D0460;
extern u8 D_801B0460[2][MAGIC_PAGE_SIZE];

void func_801B0158(void);
void func_801B03E4(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B03E4(targetMask, callbackArg); }

extern CVECTOR D_801B0458;
extern s8 D_801B0454;

void func_801B0020(void) {
    BarrierData* barrier;
    s8* spriteU;
    s8 fade;
    s32 frame;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (barrier->AnimationFrame < 5) {
        fade = (barrier->AnimationFrame << 7) / 5;
        D_801B0458.b = fade;
        D_801B0458.g = fade;
        D_801B0458.r = fade;
    } else {
        *(s32*)&D_801B0458 = 0x2E808080;
    }
    BattleSetBillboardMatrix((SVECTOR*)&barrier->TargetIndex, barrier->Rot.vz, 0);
    frame = barrier->AnimationFrame + barrier->StartFrame;
    spriteU = &D_801B0454;
    *spriteU = (frame & 7) << 5;
    D_801D0460 = BattleEffectSpriteAdd((BattleSpriteDesc*)(spriteU - 4), g_cDb->unk70, 0xC, D_801D0460);
    if (D_80062D98 == 0) {
        barrier->unk6 = (u16)barrier->unk6 + (u16)barrier->Pos.pad;
        barrier->AnimationFrame = (u16)barrier->AnimationFrame + 1;
        // The target reloads and stores this field: original code.
        barrier->Pos.pad += 0;
        if (barrier->unk6 > 0) {
            barrier->StartFrame = -1;
        }
    }
}

void func_801B0020();
s32 rand();

void func_801B0158(void) {
    BarrierData* particle;
    BarrierData* effect;
    s32 offsetX;
    s32 angle;
    s32 radius;
    s32 i;
    u16 basePosX;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        i = 0;
        if (effect->AnimationFrame < 0x1E) {
            do {
                i += 1;
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
                angle = rand() & 0xFFF;
                radius = rand() % 1000;
                particle->TargetIndex = (u16)effect->TargetIndex + ((s32)(rsin(angle) * radius) >> 0xC);
                particle->unk6 = (rand() % 100) - 0x834;
                offsetX = rcos(angle) * radius;
                basePosX = effect->Pos.vx;
                particle->Pos.pad = 0x64;
                particle->Rot.vz = 0x1000;
                particle->Pos.vx = basePosX + (offsetX >> 0xC);
                particle->StartFrame = rand() & 7;
            } while (i < 3);
        } else {
            func_800D5774((u32)effect->StartFrame);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

static void func_801B0304(s32 target, s32 callbackArg) {
    TearsData* effect;

    effect = (TearsData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0158)];
    effect->TargetIndex = target;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
}

static void func_801B0384(void) {
    BarrierData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D0460 = D_801B0460[barrier->AnimationFrame];
    barrier->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        barrier->StartFrame = -1;
    }
}

void func_801B03E4(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0384);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B0304);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targetMask), 0x11E);
}
