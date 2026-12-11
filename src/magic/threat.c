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

extern ThunderData g_BattleEffectSlots[];
extern void* D_801D8554;
extern u8 D_801B8554[2][MAGIC_PAGE_SIZE];

void func_801B0364(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0364(targetMask, callbackArg); }

extern s32 D_801B8454;
extern u16 D_801B8550;

void func_801B0020(void) {
    ThunderData* data;
    s16 frame;
    u16* frameSlot;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&data->Pos, (s32)data->TargetIndex, 0);
    frameSlot = &D_801B8550;
    *frameSlot = (u16)data->AnimationFrame;
    D_801D8554 = func_800D4D90((SpriteRenderDesc*)(frameSlot - 4), (u32**)g_cDb->unk70, 0xC, D_801D8554);
    if (D_80062D98 == 0) {
        frame = (u16)data->AnimationFrame + 1;
        data->AnimationFrame = frame;
        if (frame >= D_801B8454) {
            data->StartFrame = -1;
        }
    }
}

void BattleSpawnFloatingIcon(s32 actor, s32 arg1);

void func_801B00DC(void) {
    ThunderData* effect;
    ThunderData* spawn;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->unk0C.vx;
        effect->Pos.vy += effect->unk0C.vy;
        effect->Pos.vz += effect->unk0C.vz;
        spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
        spawn->Pos = effect->Pos;
        spawn->TargetIndex = 0x2000;
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x10) {
            BattleSpawnFloatingIcon(effect->Scale, 0x32);
            func_800D5774(effect->Scale);
            effect->StartFrame = -1;
        }
    }
}

void func_801B01D8(s32 arg0, s32 arg1) {
    SVECTOR partPos;
    ThunderData* effect;
    s32 deltaX;
    s32 deltaY;
    s32 deltaZ;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B00DC)];
    BattleGetPartPosition(arg1, g_BattleModels[arg1].boneIndices[8], &effect->Pos);
    BattleGetPartPosition(arg0, g_BattleModels[arg0].boneIndices[0], &partPos);
    deltaX = partPos.vx - effect->Pos.vx;
    if (deltaX < 0) {
        deltaX += 0xF;
    }
    effect->unk0C.vx = (s16)(deltaX >> 4);
    deltaY = partPos.vy - effect->Pos.vy;
    if (deltaY < 0) {
        deltaY += 0xF;
    }
    effect->unk0C.vy = (s16)(deltaY >> 4);
    deltaZ = partPos.vz - effect->Pos.vz;
    if (deltaZ < 0) {
        deltaZ += 0xF;
    }
    effect->unk0C.vz = (s16)(deltaZ >> 4);
    effect->Scale = arg0;
}

static void func_801B0304(void) {
    ThunderData* data;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D8554 = D_801B8554[data->AnimationFrame];
    data->AnimationFrame = data->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        data->StartFrame = -1;
    }
}

void func_801B01D8(s32 arg0, s32 arg1);
extern u_long D_801B0410[];

void func_801B0364(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B0410, 0, 0, 0);
    BattleEffectRegister(func_801B0304);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B01D8);
    BattleAkaoCommand(0x20, BattlePositionToStereoPan(&g_BattleModels[callbackArg].rootTrans), 0x31);
}
