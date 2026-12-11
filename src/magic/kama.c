//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern u8 D_800FA6D4;
void BattleSpawnFloatingIconAtPart(s32 actor, s32 icon, s32 scale);

extern s32 D_801C8EC8;
extern u16 D_801C92AC[2];
extern u16 D_801C928C[2];
extern SpriteAnim* D_801C9290[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;

extern u_long D_801B0A40[];
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0904(s32 target, s32 callbackArg);

extern u8 D_801C92C0[2][0xC000];
extern void* D_801E12C0;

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
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData; // size:0x20

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0xC];
    /* 0x18 */ s16 Kind;
    /* 0x1A */ char pad1A[6];
} SunaData;

extern Hari1000Data g_BattleEffectSlots[];

void func_801B09C4(s32 targetMask, s32 callbackArg);
void func_801B049C(void);

static void func_801B0010(s32 targetMask, s32 callbackArg) { func_801B09C4(targetMask, callbackArg); }

static void func_801B0030(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E12C0 = D_801C92C0[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B009C(void) {
    SunaData* effect;
    SpriteRenderDesc* desc;

    effect = (SunaData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x3000, 0);
    D_801C928C[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801C928C - 8);
    desc->frames = D_801C9290[effect->Kind];
    D_801E12C0 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E12C0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801C9290[effect->Kind]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0190(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1600, 0);
    D_801C92AC[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801C92AC - 8);
    D_801E12C0 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E12C0);
    if (D_80062D98 == 0) {
        effect->SourcePos.vy -= 50;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801C8EC8) {
            effect->StartFrame = -1;
        }
    }
}

#ifndef PLATFORM_PSYZ // PSY-Z declares it in libgte.h
s32 RotTransSV(SVECTOR* v0, SVECTOR* v1, s32* flag);
#endif
extern ModelRenderDesc D_801B0000;
extern VECTOR D_801C92B0;

void func_801B0258(void) {
    MATRIX matrix;
    MATRIX matrix2;
    ModelRenderDesc renderDesc;
    SVECTOR angle;
    SVECTOR pos;
    s32 flag;
    Hari1000Data* effect;
    s16 nextFrame;

    renderDesc = D_801B0000;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    pos.vx = (s16)((s32)(rsin(((effect->DepthBias << 0xC) / 35) + 0x800) * effect->Rotation) >> 0xC);
    pos.vz = (s16)(rcos(((effect->DepthBias << 0xC) / 35) + 0x800) * effect->Rotation >> 0xC);
    pos.vy = 0;
    RotMatrixYXZ(&effect->Velocity, &matrix);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&pos, &pos, &flag);
    angle.vx = 0;
    angle.vy = (u16)effect->AnimationFrame << 0xA;
    angle.vz = (u16)effect->Velocity.vz;
    RotMatrixZYX(&angle, &matrix);
    RotMatrixY((s32)effect->Velocity.vy, &matrix);
    ScaleMatrix(&matrix, &D_801C92B0);
    matrix.t[0] = (s32)pos.vx;
    matrix.t[1] = (s32)pos.vy;
    matrix.t[2] = (s32)pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix2);
    SetRotMatrix(&matrix2);
    SetTransMatrix(&matrix2);
    SetFarColor(0, 0, 0);
    D_801E12C0 = func_800D29D4(&renderDesc, (u32**)g_cDb->unk70, 0xC, D_801E12C0);
    if (D_80062D98 == 0) {
        effect->DepthBias = (u16)effect->DepthBias + (u16)effect->unk18;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x23) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B049C(void) {
    char unused[0x18]; // Unused storage in the original stack frame.
    SVECTOR delta;
    char unusedAfter[0x20]; // Unused storage after the position difference.
    Hari1000TargetData* effect;
    Hari1000Data* child;
    s16 i;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0190)];
            child->Pos.vx = (u16)effect->SourcePos.vx + rand() % 800 - 400;
            child->Pos.vy = (u16)effect->SourcePos.vy + rand() % 800 - 400;
            child->Pos.vz = (u16)effect->SourcePos.vz + rand() % 800 - 400;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0258)];
            child->Pos.vx = (effect->SourcePos.vx + effect->Pos.vx) / 2;
            child->Pos.vy = (effect->SourcePos.vy + effect->Pos.vy) / 2;
            child->Pos.vz = (effect->SourcePos.vz + effect->Pos.vz) / 2;
            child->Velocity.vx = 0;
            child->Velocity.vy = ratan2(effect->Pos.vx - effect->SourcePos.vx, effect->Pos.vz - effect->SourcePos.vz);
            child->Velocity.vz = rand() % 1024;
            delta.vx = (u16)effect->Pos.vx - (u16)effect->SourcePos.vx;
            delta.vy = (u16)effect->Pos.vy - (u16)effect->SourcePos.vy;
            delta.vz = (u16)effect->Pos.vz - (u16)effect->SourcePos.vz;
            child->Rotation = SquareRoot0(delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz) >> 1;
            child->DepthBias = 0;
            child->unk18 = 1;
        }
        if (effect->AnimationFrame == 17) {
            BattleSpawnFloatingIconAtPart(D_800FA6D4, 9, 0x1000);
            func_800D5774(effect->TargetIndex);
        }
        if ((u32)((u16)effect->AnimationFrame - 14) < 3) {
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B009C)];
                BattleGetPartPosition(effect->TargetIndex, g_BattleModels[D_800FA6D4].boneIndices[0], &child->Pos);
                child->Pos.vx = (s16)(child->Pos.vx - 500) + rand() % 1000;
                child->Pos.vy = (s16)(child->Pos.vy - 500) + rand() % 1000;
                child->Pos.vz = (s16)(child->Pos.vz - 500) + rand() % 1000;
                child->unk18 = rand() % 5;
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 40) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0904(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B049C)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B09C4(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0030);
    BattleSetLoadTimToVram(D_801B0A40, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0904);
    func_800BBA84(0x83, callbackArg, 0x40);
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/kama", D_801B0000);
