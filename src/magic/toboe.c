//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern u_long D_801B089C[];
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0760(s32 target, s32 callbackArg);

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
} Hari1000Data; // size:0x20

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[4];
    /* 0x18 */ s16 TargetIndex;
    /* 0x1A */ char pad1A[6];
} OnpaTargetData; // size:0x20

extern u8 D_801B15B0[2][0xC000];
extern void* D_801C95B0;
extern u8 D_801B1568;
extern u8 D_801B1569;
extern u8 D_801B156A;
extern Hari1000Data g_BattleEffectSlots[];
// The colour, tpage and clut of a model descriptor. Its first 10 bytes end D_801B1580.
extern s16 D_801B1592[3];
extern SVECTOR D_801B1598;
extern SVECTOR D_801B1580;
extern ModelRenderDesc D_801B1570;
void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* matrix);
MATRIX* MulMatrix0(MATRIX* first, MATRIX* second, MATRIX* result);

void func_801B0484(void);
void func_801B0194(void);

void func_801B0820(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0820(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801C95B0 = D_801B15B0[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B008C(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;
    u8* colourSlot;
    s16 frame;
    s8 colour;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, (s32)effect->Scale, 0);
    colour = -0x80 - (effect->AnimationFrame * 0xA);
    colourSlot = &D_801B1568;
    desc = (SpriteRenderDesc*)(colourSlot - 4);
    D_801B156A = colour;
    D_801B1569 = colour;
    *colourSlot = colour;
    D_801C95B0 = func_800D4D90(desc, (u32**)g_cDb->unk70, 0xC, D_801C95B0);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0xC) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0194(void) {
    MATRIX matrix;
    MATRIX view;
    MATRIX direction;
    VECTOR scale;
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleMatrixFromDirection(&effect->Velocity, &direction);
    RotMatrixYXZ(&D_801B1580, &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    D_801C95B0 = func_800D29D4(&D_801B1570, g_cDb->unk70, 12, D_801C95B0);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Scale += 400;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B030C(void) {
    MATRIX matrix;
    MATRIX rotation;
    s32 flag;
    Hari1000Data* effect;
    ModelRenderDesc* desc;
    s32 fade;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = effect->AnimationFrame * 600 + 0x800;
    RotMatrixYXZ(&D_801B1598, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    fade = effect->AnimationFrame << 8;
    D_801B1592[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801B1592 - 10);
    D_801C95B0 = func_800D29D4(desc, g_cDb->unk70, 12, D_801C95B0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 15) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0484(void) {
    MATRIX matrix;
    char pad[8]; // Original stack reservation.
    SVECTOR rotation;
    SVECTOR velocity;
    s32 flag;
    Hari1000Data* particle;
    OnpaTargetData* effect;
    s16 i;

    effect = (OnpaTargetData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 10) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0194)];
            particle->Pos.vx = effect->SourcePos.vx;
            particle->Pos.vy = effect->SourcePos.vy;
            particle->Pos.vz = effect->SourcePos.vz;
            particle->Velocity.vx = (effect->Pos.vx - effect->SourcePos.vx) / 20;
            particle->Velocity.vy = (effect->Pos.vy - effect->SourcePos.vy) / 20;
            particle->Velocity.vz = (effect->Pos.vz - effect->SourcePos.vz) / 20;
            particle->Scale = 0x800;
        }
        if (effect->AnimationFrame == 20) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B030C)];
            particle->Pos.vx = effect->Pos.vx;
            particle->Pos.vy = effect->Pos.vy;
            particle->Pos.vz = effect->Pos.vz;
        }
        if ((u32)((u16)effect->AnimationFrame - 20) < 8) {
            for (i = 0; i < 2; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                particle->Pos.vx = effect->Pos.vx;
                particle->Pos.vy = effect->Pos.vy;
                particle->Pos.vz = effect->Pos.vz;
                velocity.vx = 0;
                velocity.vy = 0;
                velocity.vz = 160;
                rotation.vx = rand() % 4096;
                rotation.vy = rand() % 4096;
                rotation.vz = 0;
                RotMatrixYXZ(&rotation, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&velocity, &particle->Velocity, &flag);
                particle->Scale = (rand() % 4 << 10) + 0x1000;
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 40) {
            *BattleEventQueuePush(4) = effect->TargetIndex;
            effect->StartFrame = -1;
        }
    }
}

void func_801B0760(s32 target, s32 callbackArg) {
    char pad[8];
    OnpaTargetData* effect;

    effect = (OnpaTargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0484)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B0820(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B089C, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0760);
    func_800BBA84(0x60, callbackArg, 0x40);
}
