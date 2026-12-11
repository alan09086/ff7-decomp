//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic_private.h"
#include "../battle/battle.h"

extern CVECTOR D_801CCC70;
extern u16 D_801CCC74[2];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 CallbackArg;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ s16 Scale;
    /* 0x12 */ s16 Rise; // taken from Pos.vy each frame
    /* 0x14 */ char pad14[0xC];
} BioBubbleData;
extern s16 D_801CCC68[];

void func_801B0A94(s32 targetMask, s32 callbackArg);
extern u_long biora_texture_tim[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 TargetIndex;
    /* 0x0E */ u16 Scale;
    /* 0x10 */ s16 ScaleStep;
    /* 0x12 */ u16 Flags; // two mirror bits and a sprite-set bit, seeded at random
    /* 0x14 */ s16 DepthBias;
    /* 0x16 */ char pad16[0xA];
} ThunderaData; // size:0x20

extern ThunderaData g_BattleEffectSlots[];
extern void* D_801ECC78;
extern u8 D_801CCC78[2][MAGIC_PAGE_SIZE];

extern ModelRenderDesc D_801CCC10;
extern s32* D_801CCC20[4];
extern s32* D_801CCC30[4];
extern MATRIX D_801CCC40;
void func_801B0350(void);
void func_801B0588(void);

void func_801B0B90(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0B90(targetMask, callbackArg); }

void func_801B0020(void) {
    BioBubbleData* effect;
    SVECTOR* dst;
    SVECTOR* src;
    s32* modelA;
    s32* modelB;
    s32 count;
    s32 i;
    s32 frame;
    s32 y;

    effect = (BioBubbleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    D_801CCC40.m[0][0] = (rsin((effect->AnimationFrame + effect->StartFrame * 3) * 273) * 80 >> 12) + 0x1000;
    D_801CCC40.m[1][1] = (rsin((effect->AnimationFrame + effect->StartFrame * 3) * 409) * 80 >> 12) + 0x1000;
    frame = effect->AnimationFrame;
    if (frame < 5) {
        D_801CCC40.m[0][0] = D_801CCC40.m[0][0] * frame / 5;
        D_801CCC40.m[1][1] = D_801CCC40.m[1][1] * effect->AnimationFrame / 5;
    } else {
        frame -= 5;
        if (frame >= 20) {
            frame -= 20;
            if (frame < 5) {
                D_801CCC40.m[0][0] = D_801CCC40.m[0][0] * (5 - frame) / 5;
                D_801CCC40.m[1][1] = D_801CCC40.m[1][1] * (5 - frame) / 5;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    modelA = D_801CCC20[effect->StartFrame];
    modelB = D_801CCC30[effect->StartFrame];
    dst = (SVECTOR*)(modelA + 1);
    src = (SVECTOR*)(modelB + 1);
    count = *modelA / 8;
    for (i = 0; i < count; i++) {
        dst[i].vx = src[i].vx + (rsin(i * 500 + effect->AnimationFrame * 75 * 4) * 50 >> 12);
        rcos(0);
        y = src[i].vy;
        dst[i].vy = y;
    }
    BattleSetMatrixPosition(&effect->Pos, 0, &D_801CCC40);
    SetRotMatrix(&D_801CCC40);
    SetTransMatrix(&D_801CCC40);
    D_801CCC10.model = D_801CCC20[effect->StartFrame];
    D_801ECC78 = func_800D29D4(&D_801CCC10, g_cDb->unk70, 12, D_801ECC78);
    if (!D_80062D98) {
        effect->AnimationFrame++;
    }
}

void func_801B0350(void) {
    BioBubbleData* effect;
    s16* frame;

    effect = (BioBubbleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = D_801CCC68;
    *frame = effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, 0);
    D_801ECC78 = func_800D4D90((SpriteRenderDesc*)((u8*)frame - 8), g_cDb->unk70, 12, D_801ECC78);
    if (D_80062D98 == 0) {
        if (++effect->AnimationFrame >= 6) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0410(void) {
    BioBubbleData* effect;
    SpriteRenderDesc* desc;
    s32 frame;

    effect = (BioBubbleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 10) {
        *(s32*)&D_801CCC70 = 0x2C808080;
    } else {
        frame -= 10;
        if (frame < 10) {
            D_801CCC70.cd = 0x2E;
            D_801CCC70.r = D_801CCC70.g = D_801CCC70.b = (frame * -0x80) / 10 + 0x80;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    D_801CCC74[0] = effect->AnimationFrame % 7;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, 0);
    desc = (SpriteRenderDesc*)((u8*)D_801CCC74 - 8);
    D_801ECC78 = func_800D4D90(desc, g_cDb->unk70, 12, D_801ECC78);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        effect->Pos.vy -= effect->Rise;
    }
}

void func_801B0588(void) {
    ThunderaData* effect;
    ThunderaData* source;
    s16 newVz;
    s16 newTargetIndex;
    s16 nextFrame;
    s32 scaleRand;
    s32 posRand;
    u16 sourceVz;

    source = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (!((u16)source->AnimationFrame & 3)) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0410)];
            posRand = rand();
            sourceVz = source->Pos.vz;
            effect->Pos.pad = 0;
            newVz = (sourceVz + (posRand % 2000)) - 0x3E8;
            effect->Pos.vz = newVz;
            newTargetIndex = ((u16)source->TargetIndex + (rand() % 2000)) - 0x3E8;
            effect->TargetIndex = newTargetIndex;
            scaleRand = rand();
            effect->ScaleStep = (scaleRand % 1280) + 0x1000;
            effect->Flags = (rand() % 50) + 0x32;
        }
        nextFrame = (u16)source->AnimationFrame + 1;
        source->AnimationFrame = nextFrame;
        if (nextFrame >= 0x14) {
            source->StartFrame = -1;
        }
    }
}

void func_801B0734(void) {
    char pad[8]; // match: stack pad keeps the original frame size
    BioBubbleData* effect;
    BioBubbleData* child;

    effect = (BioBubbleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (!D_80062D98) {
        if ((u16)effect->AnimationFrame < 8) {
            if ((effect->AnimationFrame & 1) == 0) {
                child = (BioBubbleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
                child->StartFrame = effect->AnimationFrame / 2;
                child->Pos.vx = effect->Pos.vx + rand() % 1600 - 800;
                child->Pos.vy = effect->Pos.vy + rand() % 1600 - 800;
                child->Pos.vz = effect->Pos.vz + rand() % 1600 - 800;
            }
        }
        if ((u16)effect->AnimationFrame < 20) {
            if ((effect->AnimationFrame & 1) == 0) {
                child = (BioBubbleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0350)];
                child->Pos.vx = effect->Pos.vx + rand() % 1200 - 600;
                child->Pos.vy = effect->Pos.vy + rand() % 1200 - 600;
                child->Pos.vz = effect->Pos.vz + rand() % 1200 - 600;
                child->Scale = rand() % 0x1000 + 0x1000;
            }
        }
        if (!effect->AnimationFrame) {
            ((BioBubbleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0588)])->Pos = effect->Pos;
        }
        if (effect->AnimationFrame == 20) {
            func_800D5774(effect->TargetIndex);
            if (effect->AnimationFrame == 20) {
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B0734(void);

void func_801B0A94(s32 targetMask, s32 callbackArg) {
    BioBubbleData* effect;

    effect = (BioBubbleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0734)];
    effect->TargetIndex = targetMask;
    effect->CallbackArg = callbackArg;
    BattleGetPartPosition(targetMask, g_BattleModels[targetMask].boneIndices[0], &effect->Pos);
    BattleAkaoCommand(0x20, 0x40, 0x5A);
}

static void func_801B0B30(void) {
    ThunderaData* data;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801ECC78 = D_801CCC78[data->AnimationFrame];
    data->AnimationFrame = data->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        data->StartFrame = -1;
    }
}

void func_801B0B90(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(biora_texture_tim, 0, 0, 0);
    BattleEffectRegister(func_801B0B30);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0A94);
}
