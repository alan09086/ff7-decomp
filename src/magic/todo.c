//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ char pad12[2];
    /* 0x14 */ s16 unk14;
    /* 0x16 */ char pad16[2];
    /* 0x18 */ s16 unk18;
    /* 0x1A */ char pad1A[6];
} MinimamFlipData;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 scale;
} TodoParticle;

extern TodoParticle D_801CE9A0[];
extern u_long D_801B058C[];
extern s32 D_801CE99C;
void func_801B03F4(s32 target, s32 arg1);
extern MinimamFlipData g_BattleEffectSlots[];

extern void* D_801CE994;
extern char D_801B6994[];
extern char D_801C2994[];
extern s32* D_801CE998;

void func_801B04E8(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801CE994 = g_dbIndex == 0 ? D_801B6994 : D_801C2994;
    if (g_BattleEffectCount < 2) {
        *D_801CE998 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B04E8(targetMask, callbackArg); }

extern SpriteRenderDesc D_801B6988;

void func_801B0074(void) {
    MinimamFlipData* effect;
    SVECTOR* pos;
    s32 offset;
    s32 count;
    u16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801B6988.frameIndex = effect->unk02;
    count = 0;
    offset = effect->unk18 * 8;
    do {
        pos = (SVECTOR*)(offset + (u8*)D_801CE9A0);
        scale = ((TodoParticle*)((u8*)D_801CE9A0 + offset))->scale;
        offset += 8;
        BattleSetBillboardMatrix(pos, (s16)scale, -((s16)scale >> 2));
        D_801CE994 = func_800D4D90(&D_801B6988, (u32**)g_cDb->unk70, 0xC, D_801CE994);
        if (offset >= 0xDE0) {
            offset = 0;
        }
        count += 1;
    } while (count < 4);
    if ((s16)effect->unk02 >= 0xB) {
        effect->unk00 = -1;
    }
    if (D_80062D98 == 0) {
        effect->unk02 = (u16)(effect->unk02 + 1);
    }
}

void func_801B0190(void) {
    MinimamFlipData* effect;
    MinimamFlipData* particle;
    s32 spread;
    s32 scale;
    s32 index;
    s32 count;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if ((u32)(effect->unk02 - 2) < 0x1AU) {
            index = D_801CE99C;
            count = 0;
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
            particle->unk18 = index;
            do {
                scale = rand() % 4096 + 2048;
                spread = rand() % (s16)effect->unkE;
                D_801CE9A0[index].x = (s16)(((u16)effect->Pos.vx + spread) - (u16)effect->unkC);
                D_801CE9A0[index].y = (s16)-(rand() % (s16)effect->unk10);
                D_801CE9A0[index].z = ((u16)effect->Pos.vz + (rand() % (s16)effect->unkE)) - (u16)effect->unkC;
                D_801CE9A0[index].scale = (s16)((s32)(effect->unk14 * scale) >> 0xC);
                index += 1;
                if (index >= 0x1BC) {
                    index = 0;
                }
                count += 1;
            } while (count < 4);
            D_801CE99C = index;
        }
        if ((s16)effect->unk02 == 0xC) {
            func_800D5774((u32)effect->unk18);
        }
        if ((s16)effect->unk02 >= 0x28) {
            effect->unk00 = -1;
        }
        effect->unk02 += 1;
    }
}

void func_801B0190(void);

void func_801B03F4(s32 target, s32 arg1) {
    MinimamFlipData* effect;
    s32 size;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0190)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    size = g_BattleModels[target].collisionRadius + 0xE0;
    if (size >= 0x4F3) {
        size = 0x4F2;
    }
    effect->unkC = size;
    effect->unkE = size * 2;
    effect->unk18 = (s16)target;
    effect->unk10 = -((u16)effect->Pos.vy * 2);
    effect->unk14 = (size << 0xC) / 450;
}

void func_801B04E8(s32 targetMask, s32 callbackArg) {
    D_801CE998 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B058C, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 1, func_801B03F4);
    D_801CE99C = 0;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targetMask), 0x134);
}
