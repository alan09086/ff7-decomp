//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

void func_801B0568(s32 targetMask, s32 callbackArg);
extern u_long gravide_texture_tim[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 CallbackArg;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ char pad12[2];
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ char pad1A[6];
} BerserkData; // size:0x20

extern u8 D_801D0A64[2][0xF000];
extern void* D_801EEA64;
extern BerserkData g_BattleEffectSlots[];

void BattleAddDrawModePrim(u_long* ot, u16 tpage);
extern u16 D_801D0A48;

void func_801B0000(void) {
    BerserkData* effect;
    SpriteRenderDesc* desc;
    u16* frameSlot;
    s32 depth;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = &D_801D0A48;
    *frameSlot = (u16)effect->AnimationFrame;
    depth = BattleSetBillboardMatrix((SVECTOR*)&effect->TargetIndex, 0x800, 0)->t[2];
    if (depth > 0) {
        // The original passes the table entry, not its address.
        BattleAddDrawModePrim((u_long*)OT_LINK(g_cDb->unk70[depth >> 4]), 0x20);
        desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
        D_801EEA64 = func_800D4D90(desc, g_cDb->unk70, 0xC, D_801EEA64);
    }
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 3;
        effect->AnimationFrame = frame;
        if (frame >= 5) {
            effect->StartFrame = -1;
        }
    }
}

extern SpriteRenderDesc D_801D0A4C;

void func_801B00F0(void) {
    BerserkData* effect;
    s16 frame;
    s32 depth;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    depth =
        BattleSetBillboardMatrix((SVECTOR*)&effect->TargetIndex, (s16)effect->unk14, -((s16)effect->unk14 >> 4))->t[2];
    if (depth > 0) {
        BattleAddDrawModePrim((u_long*)OT_LINK(g_cDb->unk70[depth >> 4]), 0x20);
        D_801EEA64 = func_800D4D90(&D_801D0A4C, g_cDb->unk70, 0xC, D_801EEA64);
    }
    if (D_80062D98 == 0) {
        effect->unk14 += effect->unk16;
        effect->unk16 -= 0x28;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x24) {
            effect->StartFrame = -1;
        }
    }
}

extern s16 D_801D0A60;

void func_801B01F4(void) {
    BerserkData* effect;
    s16* frameSlot;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = &D_801D0A60;
    *frameSlot = effect->AnimationFrame % 12;
    BattleSetBillboardMatrix((SVECTOR*)&effect->TargetIndex, 0x1000, -0xC8);
    D_801EEA64 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801EEA64);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x24) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B02E8(void);

// Alignment 1 preserves the original unaligned copy of the position block.
typedef struct {
    u8 bytes[8];
} Block;

void func_801B02E8(void) {
    BerserkData* effect;
    BerserkData* spawned;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
        *(Block*)&spawned->TargetIndex = *(Block*)&effect->TargetIndex;
        spawned->AnimationFrame = 2;
        effect->TargetIndex = (u16)effect->TargetIndex + (u16)effect->Pos.vz;
        effect->CallbackArg = (u16)effect->CallbackArg + (u16)effect->Pos.pad;
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->unk10;
        spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
        *(Block*)&spawned->TargetIndex = *(Block*)&effect->TargetIndex;
        spawned->AnimationFrame = 1;
        effect->TargetIndex = (u16)effect->TargetIndex + (u16)effect->Pos.vz;
        effect->CallbackArg = (u16)effect->CallbackArg + (u16)effect->Pos.pad;
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->unk10;
        spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
        *(Block*)&spawned->TargetIndex = *(Block*)&effect->TargetIndex;
        effect->TargetIndex = (u16)effect->TargetIndex + (u16)effect->Pos.vz;
        effect->CallbackArg = (u16)effect->CallbackArg + (u16)effect->Pos.pad;
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->unk10;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 8) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B01F4)];
            *(Block*)&spawned->TargetIndex = *(Block*)&effect->TargetIndex;
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B00F0)];
            *(Block*)&spawned->TargetIndex = *(Block*)&effect->TargetIndex;
            spawned->unk14 = 0x200;
            spawned->unk16 = 0x2D0;
            func_800D5774((u32)effect->unk18);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&g_BattleModels[effect->unk18].rootTrans), 0x1E);
            effect->StartFrame = -1;
        }
    }
}

void func_801B0568(s32 targetMask, s32 callbackArg) {
    BerserkData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B02E8)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], (SVECTOR*)&effect->TargetIndex);
    BattleGetPartPosition(targetMask, g_BattleModels[targetMask].boneIndices[0], (SVECTOR*)&effect->Pos.vz);
    effect->unk18 = (s16)targetMask;
    effect->Pos.vz = (effect->Pos.vz - effect->TargetIndex) / 24;
    effect->Pos.pad = (effect->Pos.pad - effect->CallbackArg) / 24;
    effect->unk10 = (effect->unk10 - effect->Pos.vx) / 24;
    BattleAkaoCommand(0x20, BattlePositionToStereoPan(&g_BattleModels[callbackArg].rootTrans), 0x50);
}

static void func_801B06C4(void) {
    BerserkData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EEA64 = D_801D0A64[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B0730(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(gravide_texture_tim, 0, 0, 0);
    BattleEffectRegister(func_801B06C4);
    MagicAnimationRegister(targetMask, callbackArg, 8, func_801B0568);
}
