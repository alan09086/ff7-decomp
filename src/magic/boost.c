//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData; // size:0x20

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ char pad14[0xC];
} BoostSpriteData;
extern u16 D_801BA278[2];
extern s32 D_801B8530;
extern u_long D_801B04CC[];
extern JinraiData g_BattleEffectSlots[];
extern void* D_80163C74;
extern s32 D_801B85F8;
extern u16 D_801BA26C[2];
extern EffectModel D_801B868C;

void func_801B01C8(void);
void func_801B03D8(s32 target, s32 callbackArg);
void func_801B046C(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B046C(targetMask, callbackArg);
    return &D_801B868C;
}

static void func_801B0028(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801BA26C[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801BA26C - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801B85F8) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B00E0(void) {
    BoostSpriteData* effect;
    SpriteRenderDesc* desc;

    effect = (BoostSpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801BA278[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801BA278 - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801B8530) {
            effect->StartFrame = -1;
        }
    }
}

void BattleSpawnFloatingIconAtPart(s32 actor, s32 icon, s32 scale);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
s32 rand();

void func_801B01C8(void) {
    JinraiData* effect;
    JinraiData* newEffect;
    s16 i;
    s32 angle;
    s16 next;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0x20) {
            func_800BBA84(0x30, effect->CallbackArg, 0);
        }
        if (effect->AnimationFrame == 0x3A) {
            i = 0;
            do {
                newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B00E0)];
                angle = (s32)(i << 0x10) >> 8;
                newEffect->SourcePos.vx = (s16)(u16)effect->Pos.vx;
                newEffect->SourcePos.vy = 0;
                newEffect->SourcePos.vz = (s16)(u16)effect->Pos.vz;
                newEffect->Pos.vx = (s16)((u32)(rsin(angle) * 0x19) >> 9);
                newEffect->Pos.vz = (s16)((u32)(rcos(angle) * 0x19) >> 9);
                next = i + 1;
                i = next;
                newEffect->Pos.vy = -rand() % 200;
            } while (next < 0x10);
            BattleSpawnFloatingIconAtPart(effect->TargetIndex, 0x21, 0x1000);
            func_800BBA84(0x15A, effect->CallbackArg, 0);
        }
        if (effect->AnimationFrame == 0x44) {
            newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0028)];
            newEffect->SourcePos.vx = (s16)(u16)effect->Pos.vx;
            newEffect->SourcePos.vy = (s16)(u16)effect->Pos.vy;
            newEffect->SourcePos.vz = (s16)(u16)effect->Pos.vz;
            func_800D5774((u32)effect->TargetIndex);
            func_800BBA84(0x141, effect->CallbackArg, 0);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x64) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B03D8(s32 target, s32 callbackArg) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B01C8)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
    effect->CallbackArg = callbackArg;
}

void func_801B046C(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B04CC, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B03D8);
}
