//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"
#include "magic.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos; // Pos.pad is the height of the first model
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Angle;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 Scale;
    /* 0x1A */ char pad1A[6];
} Heart1Data;
extern s32 D_801CDBB4;
extern s32 D_801CDBB8;
void func_801B04EC(void);
extern Heart1Data g_BattleEffectSlots[];

extern void* D_801CDBAC;
extern char D_801B5BAC[];
extern char D_801C1BAC[];
extern s32* D_801CDBB0;

extern EffectModel D_801B0760;
extern SVECTOR D_80153D20;
extern s8 D_801B5B50;
extern s32 D_801B5BA0[3];
extern s32 D_801B5B5C[6];
extern s32 D_801B5B74[6];
extern MATRIX D_801CDBCC;
extern SVECTOR D_801CDBC4;
extern SVECTOR D_801CDBBC;
extern MATRIX D_801CDBEC;
void func_801B007C(void);

typedef struct {
    u8 bytes[8];
} Heart1Block;

typedef struct {
    char pad00[4];
    Heart1Block pos;
    char pad0C[4];
    u16 unk10;
} Heart1QueueEvent;

void func_801B06EC(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801CDBAC = g_dbIndex == 0 ? D_801B5BAC : D_801C1BAC;
    if (g_BattleEffectCount < 2) {
        *D_801CDBB0 = -1;
    }
}

EffectModel* func_801B0054(s32 targetMask, s32 callbackArg) {
    func_801B06EC(targetMask, callbackArg);
    return &D_801B0760;
}

void func_801B007C(void) {
    MATRIX combined;
    Heart1Data* effect;
    s8* spriteU;
    s32* translation;
    MATRIX* matrix;
    s32 i;
    s32* state;
    s32* states;
    s32 roll;

    effect = g_BattleEffectSlots + g_BattleEffectCursor;
    CompMatrix(&g_BattleWorldView.m, &D_801CDBCC, &D_801CDBEC);
    i = 0;
    spriteU = &D_801B5B50;
    translation = D_801B5BA0;
    matrix = (MATRIX*)((u8*)translation - 0x14);
    for (; i < 6; i++) {
        states = D_801B5B5C;
        state = states + i;
        if (*state != 0) {
            if (*state == 1) {
                roll = rand();
                if ((roll != (roll / 2) * 2) || (effect->AnimationFrame >= 3)) {
                    *state = ((rand() % 6) + 1) << 5;
                }
            } else {
                *spriteU = (u8)*state & 0xF0;
                translation[0] = D_801B5B74[i];
                translation[1] = -0x32;
                translation[2] = -0x6E;
                CompMatrix(&D_801CDBEC, matrix, &combined);
                SetRotMatrix(matrix);
                SetTransMatrix(&combined);
                D_801CDBAC =
                    BattleEffectSpriteAdd((BattleSpriteDesc*)(spriteU - 4), (u32**)g_cDb->unk70, 0xC, D_801CDBAC);
                if (D_80062D98 == 0) {
                    *state += 1;
                }
                if ((*state & 0xF) >= 2) {
                    *state = 0;
                }
            }
        }
    }
    if (effect->AnimationFrame >= 4) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B02AC(void) {
    Heart1Data* effect;
    Heart1QueueEvent* event;
    s16 newVx;
    s16 frame;
    u16 newVz;
    u32 targetIndex;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 4) {
            event = (Heart1QueueEvent*)BattleEventQueuePush(1);
            event->pos = *(Heart1Block*)&effect->Pos;
            event->unk10 = (u16)effect->Pos.pad;
        }
        if ((u32)((u16)effect->AnimationFrame - 0x1A) < 0xDU) {
            newVx = (u16)D_80153D20.vx + (u16)effect->Velocity.vx;
            D_80153D20.vx = newVx;
            newVz = (u16)D_80153D20.vz + (u16)effect->Velocity.vz;
            D_801CDBCC.t[0] = newVx;
            D_801CDBCC.t[1] = 0;
            D_80153D20.vz = newVz;
            D_801CDBCC.t[2] = (s32)(s16)newVz;
        }
        frame = effect->AnimationFrame;
        if ((frame == 0x1C) || (frame == 0x21) || (frame == 0x26)) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_80153D20), 0xCC);
        }
        if (effect->AnimationFrame == 0x3A) {
            BattleEffectRegister(func_801B007C);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_80153D20), 0x1C6);
        }
        if (effect->AnimationFrame == 0x46) {
            BattleEventQueuePush(2);
        }
        if (effect->AnimationFrame == 0x3C) {
            targetIndex = 0;
            do {
                if ((1 << targetIndex) & D_801CDBB4) {
                    func_800D5774(targetIndex);
                    BattleSpawnFloatingIcon(targetIndex, ((rand() % 2) << 8) | 0x29);
                }
                targetIndex += 1;
            } while ((s32)targetIndex < 0xA);
        }
        if (effect->AnimationFrame >= 0x4B) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B04EC(void) {
    SVECTOR rotation;
    VECTOR scale;
    MATRIX* matrix;
    Heart1Data* slot;
    SVECTOR* partPos;
    SVECTOR* center;
    s32 angle;
    s32 invAngle;
    s32 sinOffset;
    s32 cosOffset;

    partPos = &D_801CDBC4;
    center = &D_801CDBBC;
    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    slot->StartFrame = -1;
    BattleGetPartPosition(D_801CDBB8, g_BattleModels[D_801CDBB8].boneIndices[0], partPos);
    BattleEntityGetCenter(D_801CDBB4, center);
    angle = ratan2(partPos->vx - center->vx, D_801CDBC4.vz - D_801CDBBC.vz);
    angle = 0x800 - angle;
    slot = g_BattleEffectSlots;
    slot += BattleEffectRegister(func_801B02AC);
    slot->Pos = *partPos;
    sinOffset = (s32)(rsin(angle) * 0x14A) >> 0xC;
    slot->Pos.vy = 0;
    slot->Pos.vx = (u16)slot->Pos.vx - sinOffset;
    invAngle = 0x800 - angle;
    cosOffset = (s32)(rcos(angle) * 0x14A) >> 0xC;
    slot->Pos.pad = invAngle;
    slot->Pos.vz = (u16)slot->Pos.vz + cosOffset;
    slot->Velocity.vx = (s16)-((s32)(rsin(angle) * 0x2D) >> 0xC);
    slot->Velocity.vz = (s16)((s32)(rcos(angle) * 0x2D) >> 0xC);
    rotation.vx = 0;
    rotation.vy = invAngle;
    rotation.vz = 0;
    matrix = &D_801CDBCC;
    RotMatrix(&rotation, matrix);
    scale.vz = 0x4000;
    scale.vy = 0x4000;
    scale.vx = 0x4000;
    ScaleMatrix(matrix, &scale);
}

void func_801B06EC(s32 targetMask, s32 callbackArg) {
    D_801CDBB0 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleEffectRegister(func_801B04EC);
    D_801CDBB4 = targetMask;
    D_801CDBB8 = callbackArg;
}
