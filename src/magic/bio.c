//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic_private.h"
#include "../battle/battle.h"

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

extern u_long bio_texture_tim[];
extern void* D_801D7888;
extern u8 D_801B7888[2][MAGIC_PAGE_SIZE];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ s16 Scale;
    /* 0x12 */ s16 Rise; // taken from Pos.vy each frame
    /* 0x14 */ char pad14[0xC];
} BioBubbleData; // size:0x20

extern BarrierData g_BattleEffectSlots[];
// The colour and the frame fields of a sprite descriptor. Its pointer field is the 4 bytes before.
extern CVECTOR D_801B7874;
extern u16 D_801B7878[2];

extern s16 D_801B7884[];
void func_801B0238(void);
void func_801B0554(s32 target, s32 callbackArg);

static void func_801B0000(void) {
    BioBubbleData* effect;
    SpriteRenderDesc* desc;
    s32 frame;

    effect = (BioBubbleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 10) {
        *(s32*)&D_801B7874 = 0x2C808080;
    } else {
        frame -= 10;
        if (frame < 10) {
            D_801B7874.cd = 0x2E;
            D_801B7874.r = D_801B7874.g = D_801B7874.b = (frame * -0x80) / 10 + 0x80;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    D_801B7878[0] = effect->AnimationFrame % 7;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, 0);
    desc = (SpriteRenderDesc*)((u8*)D_801B7878 - 8);
    D_801D7888 = func_800D4D90(desc, g_cDb->unk70, 12, D_801D7888);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        effect->Pos.vy -= effect->Rise;
    }
}

void func_801B0178(void) {
    BioBubbleData* effect;
    s16* frame;

    effect = (BioBubbleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = D_801B7884;
    *frame = effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, 0);
    D_801D7888 = func_800D4D90((SpriteRenderDesc*)((u8*)frame - 8), g_cDb->unk70, 12, D_801D7888);
    if (D_80062D98 == 0) {
        if (++effect->AnimationFrame >= 6) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0238(void) {
    BioBubbleData* effect;
    BioBubbleData* child;

    effect = (BioBubbleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if ((u16)effect->AnimationFrame < 15) {
            if ((effect->AnimationFrame & 3) == 0) {
                child = (BioBubbleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
                child->Pos.vx = effect->Pos.vx + (rand() % 1000 - 500);
                child->Pos.vy = 0;
                child->Pos.vz = effect->Pos.vz + (rand() % 1000 - 500);
                child->Scale = rand() % 1280 + 0x1000;
                child->Rise = rand() % 90 + 60;
            }
        }
        if ((u16)effect->AnimationFrame < 15) {
            if ((effect->AnimationFrame & 1) == 0) {
                child = (BioBubbleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0178)];
                child->Pos.vx = effect->Pos.vx + rand() % 800 - 400;
                child->Pos.vy = effect->Pos.vy + rand() % 800 - 400;
                child->Pos.vz = effect->Pos.vz + rand() % 800 - 400;
                child->Scale = rand() % 2304 + 0x700;
            }
        }
        if (effect->AnimationFrame == 15) {
            func_800D5774(effect->TargetIndex);
            if (effect->AnimationFrame == 15) {
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B0554(s32 target, s32 callbackArg) {
    BarrierData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0238)];
    effect->TargetIndex = target;
    effect->unk6 = callbackArg;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
}

static void func_801B05E0(void) {
    BarrierData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D7888 = D_801B7888[barrier->AnimationFrame];
    barrier->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        barrier->StartFrame = -1;
    }
}

static void func_801B0640(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(bio_texture_tim, 0, 0, 0);
    BattleEffectRegister(func_801B05E0);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B0554);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targetMask), 0x3F);
}
