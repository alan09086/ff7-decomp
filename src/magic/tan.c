//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern u8 D_800FA6D4;
extern u_long D_801B06E8[];
extern u_long D_801B0FF0[];
void func_800BBA84(u16 sound, s32 callbackArg, s32 flags);
void func_801B04F8(s32 target, s32 callbackArg);
void func_801B0210(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern s32 D_801B0F2C;
extern u16 D_801B2038[2];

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

extern u8 D_801B2054[2][0xC000];
extern void* D_801CA054;
extern Hari1000Data g_BattleEffectSlots[];

static void func_801B0000(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801CA054 = D_801B2054[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B006C(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1C00, 0);
    D_801B2038[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801B2038 - 8);
    D_801CA054 = func_800D4D90(desc, g_cDb->unk70, 12, D_801CA054);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801B0F2C) {
            effect->StartFrame = -1;
        }
    }
}

extern SpriteRenderDesc D_801B203C;
extern s16 D_801B2048[];

void func_801B0124(void) {
    Hari1000Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, D_801B2048[effect->Scale], 0);
    D_801CA054 = func_800D4D90(&D_801B203C, g_cDb->unk70, 12, D_801CA054);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0xC) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0210(void) {
    Hari1000Data* effect;
    Hari1000Data* spawn;
    s16 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 3) {
            for (i = 0; i < 2; i++) {
                spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0124)];
                spawn->Pos.vx = (u16)effect->Pos.vx - i * (effect->Velocity.vx / 2);
                spawn->Pos.vy = (u16)effect->Pos.vy - i * (effect->Velocity.vy / 2);
                spawn->Pos.vz = (u16)effect->Pos.vz - i * (effect->Velocity.vz / 2);
                spawn->Velocity.vx = effect->Velocity.vx;
                spawn->Velocity.vy = effect->Velocity.vy;
                spawn->Velocity.vz = effect->Velocity.vz;
                spawn->Scale = i + effect->AnimationFrame * 2;
            }
        }
        if (effect->AnimationFrame == 12) {
            func_800D5774(effect->unk18);
        }
        if ((u32)((u16)effect->AnimationFrame - 11) < 9) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B006C)];
            BattleGetPartPosition(effect->unk18, g_BattleModels[D_800FA6D4].boneIndices[0], &spawn->Pos);
            spawn->Pos.vx = (s16)(spawn->Pos.vx - 400) + rand() % 800;
            spawn->Pos.vy = (s16)(spawn->Pos.vy - 400) + rand() % 800;
            spawn->Pos.vz = (s16)(spawn->Pos.vz - 400) + rand() % 800;
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 40) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B04F8(s32 target, s32 callbackArg) {
    SVECTOR targetPos;
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0210)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->Pos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &targetPos);
    effect->Velocity.vx = (targetPos.vx - effect->Pos.vx) / 12;
    effect->Velocity.vy = (targetPos.vy - effect->Pos.vy) / 12;
    effect->Velocity.vz = (targetPos.vz - effect->Pos.vz) / 12;
    effect->unk18 = (s16)target;
}

void func_801B0634(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0000);
    BattleSetLoadTimToVram(D_801B06E8, 0, 0, 0);
    BattleSetLoadTimToVram(D_801B0FF0, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B04F8);
    func_800BBA84(0x66, callbackArg, 0x40);
}
