//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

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

typedef struct {
    /* 0x00 */ s16 TargetIndex;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 Scale;
    /* 0x0E */ char pad0E[0x12];
} BreakMagicData; // size:0x20

extern u_long break_magic_texture_tim[];
extern ThunderaData g_BattleEffectSlots[];
extern void* D_801ED328;
extern u8 D_801CD328[2][MAGIC_PAGE_SIZE];

void func_801B0758(s32 target, s32 callbackArg);
void func_801B05E0(void);

extern SVECTOR D_801CD2B0;
extern ModelRenderDesc D_801CD2B8;
extern MATRIX D_801CD2F8;
extern ModelRenderDesc D_801CD318;

void func_801B0000(void) {
    ThunderaData* effect;
    MATRIX* matrix;
    s32* scale;
    s16 phase;
    s32 scaleX;
    s32 scaleY;
    s32 subPhase;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = (MATRIX*)0x1F800000;
    scale = (s32*)0x1F800020;
    scaleX = (s32)((((effect->AnimationFrame * 0x350) / 25) + 0x100) * effect->TargetIndex) >> 0xC;
    ((s32*)matrix)[10] = scaleX;
    scale[0] = scaleX;
    scaleY = (s32)(((effect->AnimationFrame * 0x380) / 25) * effect->TargetIndex) >> 0xC;
    scale[1] = scaleY;
    if (scaleX > 0x7FFF) {
        *(s32*)0x1F800028 = 0x7FFF;
    }
    if (scaleY > 0x7FFF) {
        scale[1] = 0x7FFF;
    }
    phase = effect->AnimationFrame;
    if (phase < 0xF) {
        D_801CD2B8.color = 0x80;
    } else {
        subPhase = phase - 0xF;
        if (subPhase < 0xA) {
            D_801CD2B8.color = (-(subPhase << 7) / 10) + 0x80;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    RotMatrixYXZ(&D_801CD2B0, matrix);
    matrix->t[0] = effect->Pos.vx;
    matrix->t[1] = effect->Pos.vy;
    matrix->t[2] = effect->Pos.vz;
    ScaleMatrix(matrix, (VECTOR*)scale);
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801ED328 = func_800D29D4(&D_801CD2B8, g_cDb->unk70, 0xC, D_801ED328);
    if (D_80062D98 == 0) {
        D_801CD2B0.vy = (u16)D_801CD2B0.vy - 0xC0;
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

// Shrunk to the 4 bytes before D_801CD2CC: ModelRenderDesc at its uses.
extern s32 D_801CD2C8;
extern s32 D_801CD2CC;
extern s16 D_801CD2D2;
extern s32 D_801CD2EC;
extern s32 D_801CD2F4;

void func_801B024C(void) {
    ThunderaData* effect;
    MATRIX* matrix;
    VECTOR* scale;
    s32* translateX;
    s32 phase;
    s32 scaleValue;

    scale = (VECTOR*)0x1F800020;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = (MATRIX*)0x1F800000;
    phase = effect->AnimationFrame;
    if (phase < 5) {
        D_801CD2CC = 0x88;
        D_801CD2D2 = (-(phase << 0xC) / 5) + 0x1000;
    } else {
        phase -= 5;
        if (phase < 0xF) {
            D_801CD2CC = 0x80;
            D_801CD2D2 = 0;
        } else {
            phase -= 0xF;
            if (phase < 0xA) {
                D_801CD2CC = 0x88;
                D_801CD2D2 = (phase << 0xC) / 10;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    scaleValue = (s32)(effect->TargetIndex * 3) >> 4;
    if (scaleValue > 0x7FFF) {
        scaleValue = 0x7FFF;
    }
    translateX = &D_801CD2EC;
    scale->vx = scale->vy = scale->vz = scaleValue;
    *translateX = (s32)effect->Pos.vx;
    D_801CD2F4 = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, (MATRIX*)((u8*)translateX - 0x14), matrix);
    ScaleMatrix(matrix, scale);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801ED328 = func_800D29D4((ModelRenderDesc*)&D_801CD2C8, (u_long**)g_cDb->unk70, 0xC, D_801ED328);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0440(void);

void func_801B0440(void) {
    ThunderaData* effect;
    s16 frame;
    s32 scale;
    MATRIX* scratch;

    scratch = (MATRIX*)0x1F800000;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale = (s32)((((effect->AnimationFrame * 0x1100) / 20) + 0x400) * effect->TargetIndex) >> 0xC;
    if (scale > 0x7FFF) {
        scale = 0x7FFF;
    }
    D_801CD2F8.m[0][0] = D_801CD2F8.m[2][2] = scale;
    D_801CD2F8.t[0] = (s32)effect->Pos.vx;
    D_801CD2F8.t[2] = (s32)effect->Pos.vz;
    frame = effect->AnimationFrame;
    if (frame < 0) {
        D_801CD318.color = 0;
    } else if (frame < 0x14) {
        D_801CD318.color = (frame << 0xC) / 20;
    } else {
        effect->StartFrame = -1;
        return;
    }
    SetFarColor(0, 0, 0);
    CompMatrix(&g_BattleWorldView.m, &D_801CD2F8, scratch);
    SetRotMatrix(scratch);
    SetTransMatrix(scratch);
    D_801ED328 = func_800D29D4(&D_801CD318, (u32**)g_cDb->unk70, 0xC, D_801ED328);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B05E0(void) {
    ThunderaData* effect;
    ThunderaData* spawn;
    s32 slot;
    s16 frame;
    s16 lastFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            slot = BattleEffectRegister(func_801B0000);
            spawn = &g_BattleEffectSlots[slot];
            spawn->Pos.vx = effect->Pos.vx;
            spawn->Pos.vy = 0;
            spawn->Pos.vz = effect->Pos.vz;
            spawn->TargetIndex = effect->TargetIndex;
        }
        if (effect->AnimationFrame == 0xF) {
            slot = BattleEffectRegister(func_801B024C);
            spawn = &g_BattleEffectSlots[slot];
            spawn->Pos.vx = effect->Pos.vx;
            spawn->Pos.vy = 0;
            spawn->Pos.vz = effect->Pos.vz;
            spawn->TargetIndex = effect->TargetIndex;
        }
        frame = effect->AnimationFrame;
        if (frame == 0x14) {
            slot = BattleEffectRegister(func_801B0440);
            spawn = &g_BattleEffectSlots[slot];
            spawn->Pos.vx = effect->Pos.vx;
            spawn->Pos.vy = 0;
            spawn->Pos.vz = effect->Pos.vz;
            spawn->TargetIndex = effect->TargetIndex;
            lastFrame = effect->AnimationFrame;
            if (lastFrame == frame) {
                func_800D5774(effect->StartFrame);
                if (effect->AnimationFrame == lastFrame) {
                    effect->StartFrame = -1;
                }
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0758(s32 target, s32 callbackArg) {
    BreakMagicData* effect;

    effect = (BreakMagicData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B05E0)];
    effect->TargetIndex = target;
    effect->Scale = func_800D55A4(target) / 2;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
}

static void func_801B07F4(void) {
    ThunderaData* data;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801ED328 = D_801CD328[data->AnimationFrame];
    data->AnimationFrame = data->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        data->StartFrame = -1;
    }
}

static void func_801B0854(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(break_magic_texture_tim, 0, 0, 0);
    BattleEffectRegister(func_801B07F4);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B0758);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targetMask), 0x55);
}
