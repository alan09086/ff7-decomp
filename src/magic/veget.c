//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic_private.h"
#include "../battle/battle.h"

extern s32 D_801C36AC[];

extern s32 D_801C2050[];

extern s32 D_801C06A4[];

extern s32 D_801BF240[];

extern s32 D_801BC99C[];

extern s32 D_801BAF38[];

extern s32 D_801B94D4[];

extern u_long D_801B09B0[];
extern s32 D_801B6A50[];
extern s32* D_801C4618;
void func_801B0180(void);
void func_801B0940(s32 targetMask, s32 callbackArg);
void func_801B06C4(s32 target, s32 callbackArg);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR unk0C;
    /* 0x14 */ s16 TargetIndex;
    /* 0x16 */ s16 Scale;     // 0x1000 == 1.0
    /* 0x18 */ u16 ScaleStep; // seeded 0x200
    /* 0x1A */ u16 Flags;
    /* 0x1C */ s16 DepthBias;
    /* 0x1E */ char pad1E[2];
} ThunderData; // size:0x20

// Eight bytes copied with lwl/lwr pairs: alignment 1, so no halfword or word loads.
typedef struct {
    u8 bytes[8];
} PartPosBytes;

// Buffer that BattleGetPartPosition fills, with three scratch halfwords after the position.
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad06;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} PartPosBuffer;

extern ThunderData g_BattleEffectSlots[];
extern void* D_801E461C;
extern u8 D_801C461C[2][MAGIC_PAGE_SIZE];

typedef struct {
    SVECTOR pos;
    MATRIX matrix;
} EffectTransform;
extern EffectTransform* D_801C4610;
extern MATRIX D_801C45F0;
extern ModelRenderDesc D_801C45D0;
extern ModelRenderDesc D_801C45E0;

void func_801B0000(s32 targetMask, s32 callbackArg) {
    D_801C4618 = D_801B6A50;
    func_801B0940(targetMask, callbackArg);
}

void func_801B0030(s32 targetMask, s32 callbackArg) {
    D_801C4618 = D_801B94D4;
    func_801B0940(targetMask, callbackArg);
}

void func_801B0060(s32 targetMask, s32 callbackArg) {
    D_801C4618 = D_801BAF38;
    func_801B0940(targetMask, callbackArg);
}

void func_801B0090(s32 targetMask, s32 callbackArg) {
    D_801C4618 = D_801BC99C;
    func_801B0940(targetMask, callbackArg);
}

void func_801B00C0(s32 targetMask, s32 callbackArg) {
    D_801C4618 = D_801BF240;
    func_801B0940(targetMask, callbackArg);
}

void func_801B00F0(s32 targetMask, s32 callbackArg) {
    D_801C4618 = D_801C06A4;
    func_801B0940(targetMask, callbackArg);
}

void func_801B0120(s32 targetMask, s32 callbackArg) {
    D_801C4618 = D_801C2050;
    func_801B0940(targetMask, callbackArg);
}

void func_801B0150(s32 targetMask, s32 callbackArg) {
    D_801C4618 = D_801C36AC;
    func_801B0940(targetMask, callbackArg);
}

void func_801B0180(void) {
    ThunderData* effect;
    s32 frame;
    s32 i;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 0) {
        D_801C45D0.flags = 0x180;
        D_801C45D0.color = 0;
        D_801C45E0.color = 0;
        D_801C45D0.model = D_801C4618;
    }
    RotMatrix((SVECTOR*)&effect->TargetIndex, &D_801C4610->matrix);
    D_801C4610->matrix.t[0] = D_801C45F0.t[0] = effect->Pos.vx;
    D_801C4610->matrix.t[1] = effect->Pos.vy;
    D_801C4610->matrix.t[2] = D_801C45F0.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801C4610->matrix, &D_801C4610->matrix);
    SetRotMatrix(&D_801C4610->matrix);
    SetTransMatrix(&D_801C4610->matrix);
    SetFarColor(0, 0, 0);
    D_801E461C = func_800D29D4(&D_801C45D0, g_cDb->unk70, 12, D_801E461C);
    D_801C45F0.t[1] = 0;
    CompMatrix(&g_BattleWorldView.m, &D_801C45F0, &D_801C4610->matrix);
    SetRotMatrix(&D_801C4610->matrix);
    SetTransMatrix(&D_801C4610->matrix);
    D_801E461C = func_800D29D4(&D_801C45E0, g_cDb->unk4078, 0, D_801E461C);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 15) {
            effect->Pos.vx += effect->unk0C.vx;
            effect->Pos.vy += effect->unk0C.vy;
            effect->Pos.vz += effect->unk0C.vz;
            effect->unk0C.vy += effect->DepthBias;
        } else if ((frame -= 15) < 4) {
            if (frame == 0) {
                effect->unk0C.vx /= 4;
                effect->unk0C.vy = -60;
                effect->unk0C.vz /= 4;
                for (i = 0; i < 5; i++) {
                    angle = i * 0x1000 / 5 + rand() % 819;
                    D_801C4610->pos.vx = effect->Pos.vx + ((rsin(angle) * 100) >> 12);
                    D_801C4610->pos.vy = 0;
                    D_801C4610->pos.vz = effect->Pos.vz + ((rcos(angle) * 100) >> 12);
                    BattleSpawnSparkleEffect(&D_801C4610->pos, 0x1000, 0x1000);
                }
                BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0xCC);
            }
            effect->Pos.vx += effect->unk0C.vx;
            effect->Pos.vy += effect->unk0C.vy;
            effect->Pos.vz += effect->unk0C.vz;
            effect->unk0C.vy += 30;
        } else if ((frame -= 4) < 10) {
            if (frame == 0) {
                for (i = 0; i < 5; i++) {
                    angle = i * 0x1000 / 5 + rand() % 819;
                    D_801C4610->pos.vx = effect->Pos.vx + ((rsin(angle) * 100) >> 12);
                    D_801C4610->pos.vy = 0;
                    D_801C4610->pos.vz = effect->Pos.vz + ((rcos(angle) * 100) >> 12);
                    BattleSpawnSparkleEffect(&D_801C4610->pos, 0x1000, 0x1000);
                }
                effect->Pos.vy = 0;
            }
        } else if ((frame -= 10) < 10) {
            if (frame == 0) {
                D_801C45D0.flags |= 8;
            }
            D_801C45D0.color = D_801C45E0.color = frame * 0x1000 / 10;
        } else {
            func_800D5774(effect->StartFrame);
            effect->StartFrame = -1;
            return;
        }
        effect->AnimationFrame++;
    }
}

extern PartPosBuffer* D_801C4614;

void func_801B06C4(s32 target, s32 callbackArg) {
    ThunderData* effect;
    s32 rootX;
    s32 sinOffset;
    s32 cosOffset;
    s32 dx;
    s32 dz;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0180)];
    effect->StartFrame = (s16)target;
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], (SVECTOR*)D_801C4614);
    *(PartPosBytes*)&effect->Pos = *(PartPosBytes*)D_801C4614;
    sinOffset = rsin(g_BattleModels[target].rootRot.vy) * (g_BattleModels[target].collisionRadius + 0x12C);
    rootX = (u16)g_BattleModels[target].rootTrans.vx;
    D_801C4614->unkA = 0;
    D_801C4614->unk8 = (s16)(rootX - (sinOffset >> 0xC));
    cosOffset = rcos(g_BattleModels[target].rootRot.vy) * (g_BattleModels[target].collisionRadius + 0x12C);
    D_801C4614->unkC = (s16)((u16)g_BattleModels[target].rootTrans.vz - (cosOffset >> 0xC));
    dx = D_801C4614->unk8 - D_801C4614->vx;
    if (dx < 0) {
        dx += 0xF;
    }
    effect->unk0C.vx = (s16)(dx >> 4);
    effect->unk0C.vy = -0xC8;
    dz = D_801C4614->unkC - D_801C4614->vz;
    if (dz < 0) {
        dz += 0xF;
    }
    effect->unk0C.vz = (s16)(dz >> 4);
    effect->DepthBias = (0xAF0 - D_801C4614->vy) / 98;
    effect->ScaleStep = 0;
    effect->Scale = 0;
    effect->TargetIndex = 0;
}

static void func_801B08E0(void) {
    ThunderData* data;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E461C = D_801C461C[data->AnimationFrame];
    data->AnimationFrame = data->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        data->StartFrame = -1;
    }
}

void func_801B0940(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B09B0, 0, 0, 0);
    BattleEffectRegister(func_801B08E0);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B06C4);
}
