//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

void func_801B0174(void);
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern u8 D_801B1748[2][0x8000];
extern void* D_801C1748;
extern JinraiData g_BattleEffectSlots[];
extern u_long D_801B04B4[];

void func_801B0448(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0448(targetMask, callbackArg); }

static void func_801B0020(void) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801C1748 = D_801B1748[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

extern s16 D_801B1730;
extern SpriteRenderDesc D_801B1734;

void func_801B0080(void) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x200, 0);
    D_801C1748 = func_800D4D90(&D_801B1734, g_cDb->unk70, 0xC, D_801C1748);
    if (D_80062D98 == 0) {
        effect->Pos.vy += 3;
        effect->SourcePos.vx += effect->Pos.vx;
        effect->SourcePos.vy += effect->Pos.vy;
        effect->SourcePos.vz += effect->Pos.vz;
        if ((effect->SourcePos.vy > 0) || (D_801B1730 == 1)) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

extern SVECTOR D_801B1740;

void func_801B0174(void) {
    SVECTOR rotation;
    MATRIX matrix;
    s32 flags;
    JinraiData* particle;
    JinraiData* effect;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 != 0) {
        return;
    }
    if (effect->AnimationFrame < 56) {
        particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0080)];
        BattleGetPartPosition(
            effect->CallbackArg, g_BattleModels[effect->CallbackArg].boneIndices[0], &particle->SourcePos);
        particle->SourcePos.vx += rand() % 200 - 100;
        particle->SourcePos.vy += rand() % 200 - 100;
        particle->SourcePos.vz += rand() % 200 - 100;
        rotation.vx = rand() % 500 + 350;
        rotation.vy = rand() % 500 - 250;
        rotation.vz = 0;
        RotMatrixYXZ(&rotation, &matrix);
        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransSV(&D_801B1740, &particle->Pos, &flags);
    }
    effect->AnimationFrame++;
    if (effect->AnimationFrame == 56) {
        func_800D5774(effect->TargetIndex);
        D_801B1730 = 1;
        effect->StartFrame = -1;
    }
}

void func_801B03F4(s32 target, s32 callbackArg) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0174)];
    effect->TargetIndex = target;
    effect->CallbackArg = callbackArg;
}

void func_801B0448(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B04B4, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B03F4);
}
