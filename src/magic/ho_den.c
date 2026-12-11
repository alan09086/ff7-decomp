//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "../battle/battle.h"

extern CVECTOR D_801D6C6C;
extern u16 D_801D6C70;
extern SVECTOR D_801D6D58;
extern SVECTOR D_801D6D10;
extern VECTOR D_801D6CE4;
extern ModelRenderDesc D_801D6CF4;
extern SpriteRenderDesc D_801D6D04;
extern s16 D_801D6CE0;
extern s32 D_801D4A10[];
extern s32 D_801D59B4[];
extern s32 D_801D6958[];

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
} Hari1000Data;
extern u8 D_801D6D84[2][0xC000];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR unk04;
    /* 0x0C */ SVECTOR unk0C;
    /* 0x14 */ char pad14[2];
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18; // inferred
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} ScopeData; // size = 0x20
extern s32 D_801D6AD8;
extern u16 D_801D6C64[2];
extern void* D_801EED84;
extern ScopeData g_BattleEffectSlots[];
extern CVECTOR D_800F5B70;
extern MATRIX D_801D6D64;
extern u_long D_801B111C[];

void func_801B0F70(s32 targetMask, s32 callbackArg);
void func_801B0B10(void);
void func_801B0148(void);
void func_801B06C4(void);
void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* m);
void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_800BBA84(u16 sound, s32 callbackArg, s32 flags);
void func_801B10B0();

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B10B0(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EED84 = D_801D6D84[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801D6C64[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D6C64 - 8);
    D_801EED84 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EED84);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D6AD8) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0148(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;
    s16 level;
    u8 shade;
    s16 frame;
    s16 animFrame;
    void* prim;
    u16* frameSlot;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    level = (s16)frame < 0x1C ? 8 : 0x24 - frame;
    BattleSetBillboardMatrix(&effect->SourcePos, (s16)(effect->AnimationFrame * 0xC8 + 0x2000), 0);
    prim = D_801EED84;
    animFrame = effect->AnimationFrame;
    frameSlot = &D_801D6C70;
    *frameSlot = animFrame % 2;
    shade = level << 4;
    D_801D6C6C.r = D_801D6C6C.g = D_801D6C6C.b = shade;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    D_801EED84 = func_800D4D90(desc, g_cDb->unk70, 12, prim);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x24) {
            effect->StartFrame = -1;
        }
    }
}

extern s16 D_801D6C7E;
extern s32 D_801D6D48;
extern s32 D_801D6D4C;
extern s32 D_801D6D50;

void func_801B027C(void) {
    MATRIX matrix;
    MATRIX viewMatrix;
    SVECTOR rotation;
    VECTOR* scaleVector;
    ScopeData* effect;
    ModelRenderDesc* desc;
    s16* slot;
    s32 scale;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = (u16)effect->AnimationFrame << 6;
    rotation.vy = (u16)effect->AnimationFrame << 7;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    scaleVector = (VECTOR*)&D_801D6D48;
    scale = 0x2000 - (effect->AnimationFrame * 0x199);
    D_801D6D50 = scale;
    D_801D6D4C = scale;
    scaleVector->vx = scale;
    ScaleMatrix(&matrix, scaleVector);
    matrix.t[0] = effect->unk04.vx;
    matrix.t[1] = effect->unk04.vy;
    matrix.t[2] = effect->unk04.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    slot = &D_801D6C7E;
    *slot = effect->AnimationFrame * 6;
    desc = (ModelRenderDesc*)((u8*)slot - 0xA);
    D_801EED84 = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801EED84);

    rotation.vx = (u16)effect->AnimationFrame << 6;
    rotation.vy = -(s32)(u16)effect->AnimationFrame << 7;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    scale = 0x1800 - (effect->AnimationFrame * 0x133);
    D_801D6D50 = scale;
    D_801D6D4C = scale;
    scaleVector->vx = scale;
    ScaleMatrix(&matrix, scaleVector);
    matrix.t[0] = effect->unk04.vx;
    matrix.t[1] = effect->unk04.vy;
    matrix.t[2] = effect->unk04.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    D_801EED84 = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801EED84);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

extern u16 D_801D6C84;
extern s32 D_801D6C8C;
extern s16 D_801D6CA2;
extern SVECTOR D_801D6CA8;
extern s32 D_801D6CB8[];

void func_801B04E4(void) {
    MATRIX matrix;
    MATRIX viewMatrix;
    ScopeData* effect;
    ModelRenderDesc* desc;
    s32* scale;
    s16* slot;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D6CA8, &matrix);
    MulMatrix0(&D_801D6D64, &matrix, &matrix);
    scale = &D_801D6C8C;
    *scale = (effect->unk18 * effect->AnimationFrame) / 10;
    ScaleMatrix(&matrix, (VECTOR*)((u8*)scale - 4));
    matrix.t[0] = effect->unk04.vx;
    matrix.t[1] = effect->unk04.vy;
    matrix.t[2] = effect->unk04.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    slot = &D_801D6CA2;
    *slot = (s16)(D_801D6C84 * 0x10);
    desc = (ModelRenderDesc*)((u8*)slot - 0xA);
    desc->model = (s32*)D_801D6CB8[effect->AnimationFrame % 7];
    D_801EED84 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 12, D_801EED84);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 9) {
            D_801D6C84 -= 1;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x10) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B06C4(void) {
    MATRIX matrix;
    MATRIX viewMatrix;
    s32 flag;
    ScopeData* effect;
    SVECTOR* position;
    MATRIX* sourceMatrix;
    s16* color;
    ModelRenderDesc* desc;
    CVECTOR* spriteColor;
    SpriteRenderDesc* sprite;
    s16 frame;
    u8 shade;

    position = &D_801D6D58;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    position->vx = 0;
    position->vy = 0;
    position->vz = effect->unk18 * effect->AnimationFrame / 10;
    D_801D6D64.t[0] = effect->unk04.vx;
    sourceMatrix = &D_801D6D64;
    D_801D6D64.t[1] = effect->unk04.vy;
    D_801D6D64.t[2] = effect->unk04.vz;
    SetRotMatrix(sourceMatrix);
    SetTransMatrix(sourceMatrix);
    RotTransSV(position, position, &flag);
    RotMatrixYXZ(&D_801D6D10, &matrix);
    MulMatrix0(sourceMatrix, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801D6CE4);
    matrix.t[0] = position->vx;
    matrix.t[1] = position->vy;
    matrix.t[2] = position->vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    color = &D_801D6CF4.color;
    desc = (ModelRenderDesc*)((u8*)color - 10);
    desc->model = D_801D4A10;
    *color = (u16)D_801D6CE0 << 4;
    D_801EED84 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EED84);
    desc->model = D_801D59B4;
    D_801EED84 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EED84);
    desc->model = D_801D6958;
    D_801EED84 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EED84);
    BattleSetBillboardMatrix(position, 0x3000, 0);
    spriteColor = &D_801D6D04.color;
    sprite = (SpriteRenderDesc*)((u8*)spriteColor - 4);
    shade = D_801D6CE0 * 20;
    spriteColor->b = shade;
    spriteColor->g = shade;
    spriteColor->r = shade;
    sprite->frameIndex = effect->AnimationFrame % 2;
    D_801EED84 = func_800D4D90(sprite, g_cDb->unk70, 12, D_801EED84);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 9) {
            D_801D6CE0--;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 16) {
            effect->StartFrame = -1;
        }
    }
}

extern VECTOR D_801D6D18;
extern s16 D_801D6D32[];
extern s32* D_801D6D38[];

MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);

void func_801B09CC(void) {
    MATRIX matrix;
    MATRIX viewMatrix;
    ScopeData* effect;
    ModelRenderDesc* desc;
    s16 frame;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&effect->unk0C, &matrix);
    MulMatrix0(&D_801D6D64, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801D6D18);
    matrix.t[0] = effect->unk04.vx;
    matrix.t[1] = effect->unk04.vy;
    matrix.t[2] = effect->unk04.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    fade = 0x80 - (effect->AnimationFrame << 5);
    D_801D6D32[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801D6D32 - 0xA);
    desc->model = D_801D6D38[effect->unk16];
    D_801EED84 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EED84);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 4) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0B10(void) {
    SVECTOR delta;
    VECTOR direction; // Original stack reservation.
    ScopeData* effect;
    ScopeData* child;
    s16 distance;
    s16 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0148)];
            child->unk04.vx = effect->unk04.vx;
            child->unk04.vy = effect->unk04.vy;
            child->unk04.vz = effect->unk04.vz;
        }
        if (effect->AnimationFrame < 12 && effect->AnimationFrame % 4 == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B027C)];
            child->unk04.vx = effect->unk04.vx;
            child->unk04.vy = effect->unk04.vy;
            child->unk04.vz = effect->unk04.vz;
        }
        if ((u32)((u16)effect->AnimationFrame - 20) < 8) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B09CC)];
            child->unk04.vx = effect->unk04.vx;
            child->unk04.vy = effect->unk04.vy;
            child->unk04.vz = effect->unk04.vz;
            child->unk16 = rand() % 4;
            child->unk0C.vx = -0x400;
            child->unk0C.vz = 0;
            child->unk0C.vy = rand() % 0x1000;
        }
        if (effect->AnimationFrame == 20) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B04E4)];
            child->unk04.vx = effect->unk04.vx;
            child->unk04.vy = effect->unk04.vy;
            child->unk04.vz = effect->unk04.vz;
            delta.vx = effect->unk0C.vx - child->unk04.vx;
            delta.vy = effect->unk0C.vy - child->unk04.vy;
            delta.vz = effect->unk0C.vz - child->unk04.vz;
            distance = SquareRoot0(delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz);
            child->unk18 = (distance * 0x1200) / 3000;
            child->unk1A = 0;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B06C4)];
            child->unk04.vx = effect->unk04.vx;
            child->unk04.vy = effect->unk04.vy;
            child->unk04.vz = effect->unk04.vz;
            child->unk18 = distance;
            child->unk1A = 0;
        }
        if ((u32)((u16)effect->AnimationFrame - 28) < 15) {
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                child->unk04.vx = effect->unk0C.vx + rand() % 1200 - 600;
                child->unk04.vy = effect->unk0C.vy + rand() % 1200 - 600;
                child->unk04.vz = effect->unk0C.vz + rand() % 1200 - 600;
            }
        }
        if (effect->AnimationFrame == 35) {
            func_800D5774(effect->TargetIndex);
            func_800BBA84(0xFA, effect->TargetIndex, 0x40);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 45) {
            BattleFixedPointRampUpdateInit(0, 10);
            effect->StartFrame = -1;
        }
    }
}

void func_801B0F70(s32 targetMask, s32 callbackArg) {
    SVECTOR delta;
    JinraiData* effect;

    effect = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0B10)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->SourcePos);
    BattleGetPartPosition(targetMask, g_BattleModels[targetMask].boneIndices[0], &effect->Pos);
    delta.vx = effect->Pos.vx - effect->SourcePos.vx;
    delta.vy = effect->Pos.vy - effect->SourcePos.vy;
    delta.vz = effect->Pos.vz - effect->SourcePos.vz;
    BattleMatrixFromDirection(&delta, &D_801D6D64);
    effect->TargetIndex = targetMask;
    D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
    BattleFixedPointRampUpdateInit(0x1000, 20);
    func_800BBA84(0x1C8, callbackArg, 0x40);
}

void func_801B10B0(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B111C, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0F70);
}
