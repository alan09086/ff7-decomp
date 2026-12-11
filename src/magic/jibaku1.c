//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ s16 TargetMask;
    /* 0x16 */ char pad16[6];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern u_long D_801B03B4[];
void func_801B02B0(s32 targetMask, s32 callbackArg);
void func_801B0128(void);
extern s32 D_801B83F8;
extern u16 D_801B8584[2];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[0x1C];
} ScopeData; // size:0x20

extern u8 D_801B8588[2][0xC000];
extern void* D_801D0588;
extern ScopeData g_BattleEffectSlots[];

static void func_801B0000(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D0588 = D_801B8588[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B006C(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801B8584[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801B8584 - 8);
    D_801D0588 = func_800D4D90(desc, g_cDb->unk70, 12, D_801D0588);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801B83F8) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0128(void) {
    JinraiData* effect;
    JinraiData* jitter;
    s16 frame;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if ((u16)effect->AnimationFrame < 10) {
            jitter = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B006C)];
            jitter->SourcePos.vx = effect->SourcePos.vx + rand() % 1000 - 500;
            jitter->SourcePos.vy = effect->SourcePos.vy + rand() % 1000 - 500;
            jitter->SourcePos.vz = effect->SourcePos.vz + rand() % 1000 - 500;
        }
        if (effect->AnimationFrame == 0) {
            func_800D5774(effect->TargetMask);
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B02B0(s32 targetMask, s32 callbackArg) {
    JinraiData* effect;

    effect = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0128)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &effect->SourcePos);
    effect->TargetMask = targetMask;
}

void func_801B0338(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0000);
    BattleSetLoadTimToVram(D_801B03B4, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B02B0);
    func_800BBA84(0x7C, callbackArg, 0);
}
