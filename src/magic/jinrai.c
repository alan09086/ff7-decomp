//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

extern u_long D_801B0310[];

void func_801B01E4(s32 target, s32 callbackArg);
void func_801B00E0(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData; // size:0x20

extern JinraiData g_BattleEffectSlots[];
extern s32 D_801B3354;
// The descriptor prefix ends the model object; these frame fields follow it.
extern u16 D_801B5228[2];
extern void* D_80163C74;
extern EffectModel D_801B3470;

void func_801B02B0(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B02B0(targetMask, callbackArg);
    return &D_801B3470;
}

static void func_801B0028(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x3000, 0);
    D_801B5228[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801B5228 - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801B3354) {
            effect->StartFrame = -1;
        }
    }
}

void func_800BBA84(u16 sound, s32 callbackArg, s32 flags);

void func_801B00E0(void) {
    JinraiData* effect;
    JinraiData* spawn;
    s16 nextFrame;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        animFrame = effect->AnimationFrame;
        if ((animFrame == 0x16) || (animFrame == 0x37)) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0028)];
            spawn->SourcePos.vx = effect->Pos.vx;
            spawn->SourcePos.vy = effect->Pos.vy;
            spawn->SourcePos.vz = effect->Pos.vz;
            func_800BBA84(0x155, effect->CallbackArg, 0);
        }
        if (effect->AnimationFrame == 0x1E) {
            func_800BBA84(0x30, effect->CallbackArg, 0);
        }
        if (effect->AnimationFrame == 0x37) {
            func_800D5774(effect->TargetIndex);
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x46) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B01E4(s32 target, s32 callbackArg) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B00E0)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
    effect->CallbackArg = callbackArg;
}

void func_801B02B0(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B0310, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B01E4);
}
