//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern SpriteRenderDesc D_801B48A0;
extern SVECTOR D_801CC8B8[];

extern void* D_801CC8AC;
extern char D_801B48AC[];
extern char D_801C08AC[];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR unk4; // inferred
    /* 0x0C */ s16 unkC;     // inferred
    /* 0x0E */ s16 unkE;     // inferred
    /* 0x10 */ s16 unk10;    // inferred
    /* 0x12 */ s16 unk12;    // inferred
    /* 0x14 */ s16 unk14;    // inferred
    /* 0x16 */ char pad16[2];
    /* 0x18 */ s16 unk18;     // inferred
    /* 0x1A */ char pad1A[6]; // maybe part of unk18[4]?
} MinimamFlipData;            // size = 0x20

extern MinimamFlipData* D_801CC8B0;
extern MinimamFlipData g_BattleEffectSlots[];
extern u_long D_801B05B8[];
extern s32 D_801CC8B4;

void func_801B0414(s32 target, s32 callbackArg);

void func_801B0514(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801CC8AC = g_dbIndex == 0 ? D_801B48AC : D_801C08AC;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801CC8B0 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B0514(targetMask, callbackArg); }

void func_801B0074(void) {
    MinimamFlipData* effect;
    SVECTOR* pos;
    s32 offset;
    s32 i;
    u16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801B48A0.frameIndex = effect->AnimationFrame;
    offset = effect->unk18 * sizeof(SVECTOR);
    for (i = 0; i < 3; i++) {
        pos = (SVECTOR*)((u8*)D_801CC8B8 + offset);
        scale = *(u16*)((u8*)&D_801CC8B8[0].pad + offset);
        offset += sizeof(SVECTOR);
        BattleSetBillboardMatrix(pos, (s16)scale, -((s16)scale >> 2));
        D_801CC8AC = func_800D4D90(&D_801B48A0, g_cDb->unk70, 12, D_801CC8AC);
        if (offset >= 3552) {
            offset = 0;
        }
    }
    if (effect->AnimationFrame >= 7) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B0190(void) {
    MinimamFlipData* slots;
    MinimamFlipData* effect;
    s32 index;
    s32 offset;
    s32 count;
    s32 frac;
    s32 spreadX;
    s32 spreadY;

    if (D_80062D98 == 0) {
        slots = g_BattleEffectSlots;
        effect = &slots[g_BattleEffectCursor];
        if ((u32)((u16)effect->AnimationFrame - 2) < 0x1AU) {
            index = D_801CC8B4;
            count = 0;
            offset = index * sizeof(SVECTOR);
            slots[BattleEffectRegister(func_801B0074)].unk18 = (s16)index;
            do {
                frac = (rand() % 0x1000) + 0x800;
                spreadX = rand() % (s16)effect->unkE;
                *(s16*)((u8*)D_801CC8B8 + offset) = ((u16)effect->unk4.vx + spreadX) - (u16)effect->unkC;
                index += 1;
                spreadY = rand() % (s16)effect->unk12;
                *(s16*)((u8*)&D_801CC8B8[0].vy + offset) = ((u16)effect->unk4.vy - spreadY) + (u16)effect->unk10;
                *(s16*)((u8*)&D_801CC8B8[0].vz + offset) =
                    ((u16)effect->unk4.vz + (rand() % (s16)effect->unkE)) - (u16)effect->unkC;
                *(s16*)((u8*)&D_801CC8B8[0].pad + offset) = (s16)(((s32)effect->unk14 * frac) >> 12);
                offset += sizeof(SVECTOR);
                if (index >= 0x1BC) {
                    offset = 0;
                    index = 0;
                }
                count += 1;
            } while (count < 3);
            D_801CC8B4 = index;
        }
        if (effect->AnimationFrame == 0x1C) {
            func_800D5774((u32)effect->unk18);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->unk4), 0xB1);
        }
        if (effect->AnimationFrame >= 0x23) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0190(void);

void func_801B0414(s32 target, s32 callbackArg) {
    MinimamFlipData* effect;
    s32 radius;
    s32 pitch;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0190)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->unk4);
    radius = g_BattleModels[target].collisionRadius + 0xE0;
    if (radius >= 0x4F3) {
        radius = 0x4F2;
    }
    effect->unkC = radius;
    effect->unkE = radius * 2;
    effect->unk18 = (s16)target;
    pitch = (s32)((u16)effect->unk4.vy << 0x10) >> 0x11;
    pitch = -pitch;
    effect->unk10 = (s16)pitch;
    effect->unk12 = pitch * 4;
    effect->unk14 = (radius << 0xC) / 540;
}

void func_801B0514(s32 targetMask, s32 callbackArg) {
    D_801CC8B0 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B05B8, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 1, func_801B0414);
    D_801CC8B4 = 0;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targetMask), 0x134);
}
