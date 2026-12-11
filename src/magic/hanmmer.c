//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern void* D_801C9BF0;
extern char D_801B1BF0[];
extern char D_801BDBF0[];
extern s32* D_801C9BF4;

void func_801B0810(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801C9BF0 = g_dbIndex == 0 ? D_801B1BF0 : D_801BDBF0;
    if (g_BattleEffectCount < 2) {
        *D_801C9BF4 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B0810(targetMask, callbackArg); }

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR unk4;
    /* 0x0C */ u16 unkC;  // inferred
    /* 0x0E */ s16 unkE;  // angular velocity
    /* 0x10 */ u16 unk10; // inferred
    /* 0x12 */ s16 unk12;
    /* 0x14 */ u16 unk14; // inferred
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ s16 unk1A;     // inferred
    /* 0x1C */ char pad1C[4]; // maybe part of unk1A[3]?
} HanmmerData;                // size = 0x20

extern HanmmerData g_BattleEffectSlots[];
MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);
extern s32 D_801B087C;

void func_801B0074(void) {
    SVECTOR rot;
    SVECTOR tilt;
    SVECTOR offset;
    MATRIX rotMatrix;
    MATRIX tiltMatrix;
    VECTOR scaleVec;
    HanmmerData* effect;
    s16 scale;

    rot.vx = 0;
    rot.vy = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vz = effect->unkC;
    RotMatrix(&rot, &rotMatrix);
    offset.vx = effect->unk16;
    offset.vy = 0;
    offset.vz = 0;
    tilt.vx = 0;
    tilt.vy = effect->unk10 + 0x400;
    tilt.vz = 0;
    RotMatrix(&tilt, &tiltMatrix);
    MulMatrix0(&tiltMatrix, &rotMatrix, &rotMatrix);
    ApplyMatrix(&tiltMatrix, &offset, (VECTOR*)&rotMatrix.t[0]);
    rotMatrix.t[0] += effect->unk4.vx;
    rotMatrix.t[1] += effect->unk4.vy - (s16)effect->unk18;
    rotMatrix.t[2] += effect->unk4.vz;
    scale = effect->unk12;
    scaleVec.vz = scale;
    scaleVec.vy = scale;
    scaleVec.vx = scale;
    ScaleMatrix(&rotMatrix, &scaleVec);
    CompMatrix(&g_BattleWorldView.m, &rotMatrix, &rotMatrix);
    SetRotMatrix(&rotMatrix);
    SetTransMatrix(&rotMatrix);
    *(s32**)0x1F800000 = &D_801B087C;
    *(s32*)0x1F800004 = 0x80;
    *(s16*)0x1F800008 = 0;
    *(s16*)0x1F80000A = 0;
    *(s16*)0x1F80000C = 0;
    *(s16*)0x1F80000E = 0;
    D_801C9BF0 = func_800D29D4((ModelRenderDesc*)0x1F800000, (u32**)g_cDb->unk70, 0xC, D_801C9BF0);
    if (effect->AnimationFrame >= 0x1A) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0x10) {
            func_800D5774((u32)effect->unk1A);
        }
        if ((u32)((u16)effect->AnimationFrame - 0xA) < 4U) {
            effect->unkC += effect->unkE;
        }
        if (effect->AnimationFrame < 8) {
            effect->unk12 = (u16)effect->unk12 + effect->unk14;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern s8 D_801B1BE4;

void func_801B02B8(void) {
    HanmmerData* effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    s8* frameByte = &D_801B1BE4;
    s32 frameOffset = effect->AnimationFrame << 5;

    *frameByte = frameOffset;
    BattleSetBillboardMatrix(&effect->unk4, (s32)effect->unk12, 0);
    D_801C9BF0 = BattleEffectSpriteAdd((BattleSpriteDesc*)(frameByte - 4), g_cDb->unk70, 0xC, D_801C9BF0);
    if (effect->AnimationFrame >= 7) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        u16 nextFrame = (u16)effect->AnimationFrame + 1;

        effect->unk4.vx = (u16)effect->unk4.vx + effect->unk16;
        effect->unk4.vz = (u16)effect->unk4.vz + effect->unk18;
        effect->AnimationFrame = nextFrame;
    }
}

s32 rand();

void func_801B0398(void) {
    HanmmerData* effect;
    HanmmerData* spawn;
    s32 dir[3];
    s32 i;
    s32 spread;
    s32 offset;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if ((u32)((u16)effect->AnimationFrame - 0xE) < 4U) {
            i = 0;
            do {
                spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B02B8)];
                dir[0] = rand() % 1200 - 600;
                dir[1] = 0;
                dir[2] = rand() % 1200 - 600;
                VectorNormal((VECTOR*)dir, (VECTOR*)dir);
                spread = ((s16)effect->unkC - (s16)effect->unkE) + rand() % ((s16)effect->unkE * 2);
                spawn->unk4.vx = (u16)effect->unk4.vx + ((spread * dir[0]) >> 12);
                spawn->unk4.vy = (s16)(u16)effect->unk4.vy;
                spawn->unk4.vz = (u16)effect->unk4.vz + ((spread * dir[2]) >> 12);
                spawn->unk12 = (s16)(u16)effect->unk12;
                offset = (s16)effect->unk14 + rand() % 32;
                spawn->unk16 = (u16)((offset * dir[0]) >> 12);
                i += 1;
                spawn->unk18 = (u16)((offset * dir[2]) >> 12);
            } while (i < 9);
        }
        if (effect->AnimationFrame >= 0x1A) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B05E0(s32 targetIndex, s32 callbackArg) {
    HanmmerData* effect;
    HanmmerData* nextEffect;
    SVECTOR* position;
    s32 clampedValue;
    s32 halfValue;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
    position = &effect->unk4;
    BattleGetPartPosition(targetIndex, g_BattleModels[targetIndex].boneIndices[10], position);
    clampedValue = g_BattleModels[targetIndex].collisionRadius + 0x120;
    if (clampedValue >= 0x76D) {
        clampedValue = 0x76C;
    }
    effect->unkC = 0;
    effect->unkE = -0x100;
    effect->unk10 = (u16)g_BattleModels[targetIndex].rootRot.vy;
    effect->unk14 = (clampedValue << 0xC) / 6000;
    effect->unk12 = 0;
    effect->unk1A = (s16)targetIndex;
    effect->unk16 = (clampedValue * 0x2EE) / 650;
    effect->unk18 = (clampedValue * 0x2EE) / 900;
    nextEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0398)];
    if (clampedValue >= 0x4F3) {
        clampedValue = 0x4F2;
    }
    nextEffect->unk4 = effect->unk4;
    halfValue = clampedValue / 2;
    nextEffect->unkC = (s16)halfValue;
    nextEffect->unkE = (s16)((s16)halfValue / 2);
    nextEffect->unk12 = (clampedValue << 0xC) / 350;
    nextEffect->unk14 = clampedValue / 12;
    BattleAkaoCommand(0x20, BattlePositionToStereoPan(position), 0xA4);
}

void func_801B05E0(s32 targetIndex, s32 callbackArg);

void func_801B0810(s32 targetMask, s32 callbackArg) {
    D_801C9BF4 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    MagicAnimationRegister(targetMask, callbackArg, 5, func_801B05E0);
}
