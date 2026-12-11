//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern s16 D_801B176E;
extern s16 D_801031EA[];
extern s32 D_80163C74;
s32 func_800C4FC8(s32 r, s32 g, s32 b);

extern VECTOR D_801B0000;
extern SVECTOR D_801B1770;
extern ModelRenderDesc D_801B1778;
extern s32* D_801B1788[];

void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
static void func_801B0074(void);
void func_801B07EC(s32 target, s32 callbackArg);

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
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} ShieldData; // size:0x20

extern u8 D_801B1790[2][0xC000];
extern void* D_801C9790;
extern Hari1000Data g_BattleEffectSlots[];

void func_801B0490(void);
void func_801B00E0(void);
void BattleSpawnFloatingIconAt(SVECTOR* pos, s32 icon, s32 arg);
void BattleSpawnFloatingIconAtPart(s32 actor, s32 icon, s32 scale);

extern s16 D_801C9794;
extern s16 D_801B176C;

void func_801B0880(s32 targetMask, s32 callbackArg);

void func_801B0010(s32 targetMask, s32 callbackArg) {
    D_801C9794 = 6;
    D_801B176C = 1;
    func_801B0880(targetMask, callbackArg);
}

void func_801B0048(s32 targetMask, s32 callbackArg) {
    D_801C9794 = 6;
    func_801B0880(targetMask, callbackArg);
}

static void func_801B0074(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801C9790 = D_801B1790[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B00E0(void) {
    Hari1000Data* effect;
    s16 frame;
    s32 framesLeft;
    s32 step;
    s16 parity;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_80163C74 = func_800C4FC8(D_801B176E * 0x10, 0, 0);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        framesLeft = 4 - frame;
        parity = frame % 2;
        step = (1 - parity * 2) * 0x14;
        D_801031EA[0] += framesLeft * step;
        D_801B176E -= 2;
        if (++effect->AnimationFrame == 4) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B01D8(void) {
    MATRIX direction;
    MATRIX matrix;
    MATRIX viewMatrix;
    char pad[8]; // The original reserves an unused vector-sized local.
    VECTOR scale = D_801B0000;
    Hari1000Data* effect;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleMatrixFromDirection(&effect->Velocity, &direction);
    RotMatrixYXZ(&D_801B1770, &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    SetFarColor(0, 0, 0);
    D_801B1778.flags = 0x80;
    D_801B1778.flags = effect->AnimationFrame != 0 ? 0x88 : 0x80;
    D_801B1778.color = effect->AnimationFrame * 0x300;
    D_801B1778.model = D_801B1788[effect->DepthBias];
    D_801C9790 = func_800D29D4(&D_801B1778, (u32**)g_cDb->unk70, 12, D_801C9790);
    if (D_80062D98 == 0) {
        animFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 4) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B01D8(void);

void func_801B0388(void) {
    Hari1000Data* effect;
    Hari1000Data* spawned;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B01D8)];
        spawned->Pos.vx = effect->Pos.vx;
        spawned->Pos.vy = effect->Pos.vy;
        spawned->Pos.vz = effect->Pos.vz;
        spawned->Velocity.vx = effect->Velocity.vx;
        spawned->Velocity.vy = effect->Velocity.vy;
        spawned->Velocity.vz = effect->Velocity.vz;
        spawned->DepthBias = effect->DepthBias;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801C9794) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0490(void) {
    char pad[0x28]; // The original reserves 40 bytes of unused locals.
    ShieldData* effect;
    Hari1000Data* spawned;
    s16 animFrame;

    effect = (ShieldData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0388)];
            BattleGetPartPosition(
                effect->CallbackArg, g_BattleModels[effect->CallbackArg].boneIndices[6], &spawned->Pos);
            spawned->Velocity.vx = (effect->Pos.vx - spawned->Pos.vx) / D_801C9794;
            spawned->Velocity.vy = (effect->Pos.vy - spawned->Pos.vy) / D_801C9794;
            spawned->Velocity.vz = (effect->Pos.vz - spawned->Pos.vz) / D_801C9794;
            spawned->DepthBias = 0;
            BattleSpawnFloatingIconAt(&spawned->Pos, 0x27, 0);
            if (D_801B176C == 1) {
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0388)];
                BattleGetPartPosition(
                    effect->CallbackArg, g_BattleModels[effect->CallbackArg].boneIndices[7], &spawned->Pos);
                spawned->Velocity.vx = (effect->Pos.vx - spawned->Pos.vx) / D_801C9794;
                spawned->Velocity.vy = (effect->Pos.vy - spawned->Pos.vy) / D_801C9794;
                spawned->Velocity.vz = (effect->Pos.vz - spawned->Pos.vz) / D_801C9794;
                spawned->DepthBias = 1;
                BattleSpawnFloatingIconAt(&spawned->Pos, 0x27, 0);
            }
        }
        if (effect->AnimationFrame == D_801C9794) {
            BattleEffectRegister(func_801B00E0);
            BattleSpawnFloatingIconAtPart(effect->TargetIndex, 0x3A, 0x1000);
            func_800D5774(effect->TargetIndex);
            func_800BBA84(0x14, effect->TargetIndex, 0);
        }
        animFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B07EC(s32 target, s32 callbackArg) {
    ShieldData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0490)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->CallbackArg = callbackArg;
    effect->TargetIndex = target;
}

void func_801B0880(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0074);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B07EC);
    func_800BBA84(0x163, callbackArg, 0);
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/punch", D_801B0000);
