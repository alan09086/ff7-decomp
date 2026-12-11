//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0xC];
    /* 0x18 */ s16 Kind;
    /* 0x1A */ char pad1A[6];
} SunaData;
extern u8 D_800FA6D4;
void BattleSpawnFloatingIconAtPart(s32 actor, s32 icon, s32 scale);

extern u16 D_801D12FC[2];
extern SpriteAnim* D_801D1300[];

extern s32 D_801D0F38;
extern u16 D_801D131C[2];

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
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData; // size:0x20
void func_801B046C(void);

extern u_long D_801B0A50[];
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0914(s32 target, s32 callbackArg);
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
extern u8 D_801D1330[2][0xC000];
extern void* D_801E9330;
extern Hari1000Data g_BattleEffectSlots[];

static void func_801B0010(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E9330 = D_801D1330[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B007C(void) {
    SunaData* effect;
    SpriteRenderDesc* desc;

    effect = (SunaData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x3000, 0);
    D_801D12FC[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D12FC - 8);
    desc->frames = D_801D1300[effect->Kind];
    D_801E9330 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E9330);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D1300[effect->Kind]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0170(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1600, 0);
    D_801D131C[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D131C - 8);
    D_801E9330 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E9330);
    if (D_80062D98 == 0) {
        effect->SourcePos.vy -= 50;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D0F38) {
            effect->StartFrame = -1;
        }
    }
}

#ifndef PLATFORM_PSYZ // PSY-Z declares it in libgte.h
s32 RotTransSV(SVECTOR* v0, SVECTOR* v1, s32* flag);
#endif
extern ModelRenderDesc D_801B0000;
extern VECTOR D_801D1320;

void func_801B0238(void) {
    MATRIX matrix;
    MATRIX compMatrix;
    ModelRenderDesc desc;
    SVECTOR angles;
    SVECTOR offset;
    s32 flag;
    Hari1000Data* effect;
    s16 frame;

    desc = D_801B0000;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    offset.vx = (s16)((s32)(rsin(((effect->DepthBias << 0xC) / 35) + 0x800) * effect->Rotation) >> 0xC);
    offset.vz = (s16)((s32)(rcos(((effect->DepthBias << 0xC) / 35) + 0x800) * effect->Rotation) >> 0xC);
    offset.vy = 0;
    RotMatrixYXZ(&effect->Velocity, &matrix);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&offset, &offset, &flag);
    angles.vx = 0;
    angles.vy = (u16)effect->AnimationFrame << 0xA;
    angles.vz = (u16)effect->Velocity.vz;
    RotMatrixZYX(&angles, &matrix);
    RotMatrixY((s32)effect->Velocity.vy, &matrix);
    ScaleMatrix(&matrix, &D_801D1320);
    matrix.t[0] = (s32)offset.vx;
    matrix.t[1] = (s32)offset.vy;
    matrix.t[2] = (s32)offset.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &compMatrix);
    SetRotMatrix(&compMatrix);
    SetTransMatrix(&compMatrix);
    D_801E9330 = func_800D29D4(&desc, (u32**)g_cDb->unk70, 0xC, D_801E9330);
    if (D_80062D98 == 0) {
        effect->DepthBias = (u16)effect->DepthBias + (u16)effect->unk18;
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x23) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B046C(void) {
    u8 unused[0x18]; // Preserve the original local storage around delta.
    SVECTOR delta;
    u8 unusedAfter[0x20];
    Hari1000TargetData* effect;
    Hari1000Data* spawned;
    s16 i;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            for (i = 0; i < 6; i++) {
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0170)];
                spawned->Pos.vx = effect->SourcePos.vx + rand() % 800 - 400;
                spawned->Pos.vy = effect->SourcePos.vy + rand() % 800 - 400;
                spawned->Pos.vz = effect->SourcePos.vz + rand() % 800 - 400;
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0238)];
                spawned->Pos.vx = (effect->SourcePos.vx + effect->Pos.vx) / 2;
                spawned->Pos.vy = (effect->SourcePos.vy + effect->Pos.vy) / 2;
                spawned->Pos.vz = (effect->SourcePos.vz + effect->Pos.vz) / 2;
                spawned->Velocity.vx = 0;
                spawned->Velocity.vy =
                    ratan2(effect->Pos.vx - effect->SourcePos.vx, effect->Pos.vz - effect->SourcePos.vz);
                spawned->Velocity.vz = rand() % 1024;
                delta.vx = effect->Pos.vx - effect->SourcePos.vx;
                delta.vy = effect->Pos.vy - effect->SourcePos.vy;
                delta.vz = effect->Pos.vz - effect->SourcePos.vz;
                spawned->Rotation = SquareRoot0(delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz) >> 1;
                spawned->DepthBias = 0;
                if (!(i & 1)) {
                    spawned->unk18 = 1;
                } else {
                    spawned->unk18 = -1;
                }
            }
        }
        if (effect->AnimationFrame == 17) {
            BattleSpawnFloatingIconAtPart(D_800FA6D4, 9, 0x1800);
            func_800D5774(effect->TargetIndex);
        }
        if ((u32)((u16)effect->AnimationFrame - 14) < 3) {
            for (i = 0; i < 2; i++) {
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B007C)];
                BattleGetPartPosition(effect->TargetIndex, g_BattleModels[D_800FA6D4].boneIndices[0], &spawned->Pos);
                spawned->Pos.vx += rand() % 1000 - 500;
                spawned->Pos.vy += rand() % 1000 - 500;
                spawned->Pos.vz += rand() % 1000 - 500;
                spawned->unk18 = rand() % 5;
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 40) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0914(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B046C)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[6], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B09D4(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0010);
    BattleSetLoadTimToVram(D_801B0A50, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0914);
    func_800BBA84(0x83, callbackArg, 0x40);
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/kama2", D_801B0000);
