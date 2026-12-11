//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

void func_801B0370(void);
s32 rand(void);
void BattleComputeRelativeMatrix(BattleWorldView* view, MATRIX* model, MATRIX* result);
void BattleFixedPointRampReconfigure(s32 frames);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ union {
        SVECTOR Pos;
        struct {
            s16 TargetIndex;
            s16 CallbackArg;
            char pad08[4];
        } director;
    } u;
    /* 0x0C */ SVECTOR unk0C;
    /* 0x14 */ s16 TargetIndex;
    /* 0x16 */ s16 Scale;     // 0x1000 == 1.0
    /* 0x18 */ u16 ScaleStep; // seeded 0x200
    /* 0x1A */ u16 Flags;
    /* 0x1C */ s16 DepthBias;
    /* 0x1E */ char pad1E[2];
} ThunderData;
void func_801B04E8(void);

extern u_long D_801B1430[];
void func_801B09A0(s32 target, s32 callbackArg);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Rot;
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ char pad1A[6];
} BarrierData; // size:0x20

extern CVECTOR D_801B596C;
extern CVECTOR D_801B5978;
extern u16 D_801B597C;
extern u16 D_801B5970;
extern void* D_801D5FE0;
extern u8 D_801B5FE0[2][MAGIC_PAGE_SIZE];
extern BarrierData g_BattleEffectSlots[];
extern EffectModel D_801B0AC4;

void func_801B0A54(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B0A54(targetMask, callbackArg);
    return &D_801B0AC4;
}

void func_800D5138(s32 arg0);
extern u8 D_800FA6E0[];
extern MATRIX D_801B5914;
extern s32 D_801B5938;
extern s16 D_801B5944[2];
extern u16 D_801B5948;
extern s16 D_801B594C[2];
extern u16 D_801B5950;
extern VECTOR D_801B5958;

void func_801B0028(void) {
    VECTOR scaleVec;
    MATRIX matrix;
    BarrierData* barrier;
    ModelRenderDesc* desc;
    s32* flags;
    u16* firstRotZ;
    u16* secondRotZ;
    s16 frame;
    s32 unused[6]; // 24 bytes of frame that the function never uses

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = barrier->AnimationFrame;
    if (frame < 0x16) {
        scaleVec.vx = scaleVec.vy = scaleVec.vz = ((frame * 0x1C0) / 22) + 0x40;
        if (D_80062D98 == 0) {
            firstRotZ = &D_801B5948;
            secondRotZ = &D_801B5950;
            *firstRotZ += 0x280;
            *secondRotZ -= 0x1C0;
        }
        RotMatrixYXZ((SVECTOR*)D_801B5944, &D_801B5914);
        ScaleMatrix(&D_801B5914, &scaleVec);
        CompMatrix((MATRIX*)(D_800FA6E0 + (barrier->unk6 << 6)), &D_801B5914, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        flags = &D_801B5938;
        desc = (ModelRenderDesc*)((u8*)flags - 4);
        *flags = 0;
        D_801D5FE0 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 0xC, D_801D5FE0);
        RotMatrixYXZ((SVECTOR*)D_801B594C, &D_801B5914);
        ScaleMatrix(&D_801B5914, &scaleVec);
        CompMatrix((MATRIX*)(D_800FA6E0 + (barrier->unk6 << 6)), &D_801B5914, &matrix);
        ScaleMatrix(&matrix, &D_801B5958);
        SetRotMatrix(&matrix);
        *flags = 8;
        D_801D5FE0 = func_800D29D4(desc, (u_long**)&g_cDb->disp.disp.w, 0xC, D_801D5FE0);
        if (frame == 0x15) {
            func_800D5138(1);
            barrier->StartFrame = -1;
        }
    } else {
        barrier->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        barrier->AnimationFrame = (u16)barrier->AnimationFrame + 1;
    }
}

void func_801B0258(void) {
    BarrierData* barrier;
    s32 frame;
    u8 level;
    u16* frameIndex;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = barrier->AnimationFrame;
    if (frame < 4) {
        level = frame << 5;
        D_801B596C.r = D_801B596C.g = D_801B596C.b = level;
    } else if ((frame -= 4) < 4) {
        level = 0x80;
        D_801B596C.r = D_801B596C.g = D_801B596C.b = level;
    } else {
        barrier->StartFrame = -1;
        return;
    }
    BattleSetBillboardMatrix(&barrier->Pos, (s16)barrier->FaceIndex, 0);
    frameIndex = &D_801B5970;
    *frameIndex = (u16)barrier->StartFrame;
    D_801D5FE0 = func_800D4D90((SpriteRenderDesc*)((u8*)frameIndex - 8), g_cDb->unk70, 0xC, D_801D5FE0);
    if (D_80062D98 == 0) {
        barrier->AnimationFrame = (u16)barrier->AnimationFrame + 1;
        barrier->Pos.vx = (u16)barrier->Pos.vx + (u16)barrier->Rot.vx;
        barrier->Pos.vy = (u16)barrier->Pos.vy + (u16)barrier->Rot.vy;
        barrier->Pos.vz = (u16)barrier->Pos.vz + (u16)barrier->Rot.vz;
    }
}

void func_801B0370(void) {
    BarrierData* barrier;
    s32 fade;
    s32 fadeStep;
    u16* frameSlot;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (barrier->AnimationFrame >= 5) {
        fadeStep = barrier->AnimationFrame - 5;
        if (fadeStep >= 0xA) {
            barrier->StartFrame = -1;
            return;
        }
        fade = (-(fadeStep << 7) / 10) - 0x80;
        D_801B5978.r = D_801B5978.g = D_801B5978.b = fade;
    } else {
        fade = 0x80;
        D_801B5978.r = D_801B5978.g = D_801B5978.b = fade;
    }
    BattleSetBillboardMatrix(&barrier->Pos, (s32)(s16)barrier->FaceIndex, 0);
    frameSlot = &D_801B597C;
    *frameSlot = barrier->StartFrame;
    D_801D5FE0 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)g_cDb->unk70, 0xC, D_801D5FE0);
    if (D_80062D98 == 0) {
        barrier->AnimationFrame++;
        barrier->Pos.vx += barrier->Rot.vx;
        barrier->Pos.vy += barrier->Rot.vy;
        barrier->Pos.vz += barrier->Rot.vz;
        barrier->Rot.vx = (barrier->Rot.vx * 0xF) >> 4;
        barrier->Rot.vy = (barrier->Rot.vy * 0xF) >> 4;
        barrier->Rot.vz = (barrier->Rot.vz * 0xF) >> 4;
        if (barrier->Pos.vy > 0) {
            barrier->StartFrame = -1;
        }
    }
}

void func_801B04E8(void) {
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX relative;
    VECTOR position;
    s32 flags;
    BarrierData* effect;
    BarrierData* child;
    s32 frame;
    s32 i;
    s32 random;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame >= 0) {
            if (frame < 22) {
                if (frame == 0) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0028)];
                    child->TargetIndex = effect->TargetIndex;
                    child->unk6 = effect->unk6;
                    BattleAkaoCommand(0x20, BattlePositionToStereoPan(&g_BattleModels[effect->unk6].rootTrans), 0x28);
                }
                if (frame < 14) {
                    BattleComputeRelativeMatrix(
                        &g_BattleWorldView, (MATRIX*)(D_800FA6E0 + (effect->unk6 << 6)), &relative);
                    for (i = 0; i < 2; i++) {
                        child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0258)];
                        offset.vx = offset.vy = 0;
                        offset.vz = -(rand() % 1000 + 1000);
                        rotation.vx = (rand() & 0x3FF) - 0x200;
                        rotation.vy = (rand() & 0x3FF) - 0x200;
                        rotation.vz = 0;
                        RotMatrixYXZ(&rotation, &matrix);
                        matrix.t[0] = matrix.t[1] = matrix.t[2] = -180;
                        CompMatrix(&relative, &matrix, &matrix);
                        SetRotMatrix(&matrix);
                        SetTransMatrix(&matrix);
                        RotTrans(&offset, &position, &flags);
                        child->Pos.vx = position.vx;
                        child->Pos.vy = position.vy;
                        child->Pos.vz = position.vz;
                        child->Rot.vx = (matrix.t[0] - position.vx) / 8;
                        child->Rot.vy = (matrix.t[1] - position.vy) / 8;
                        child->Rot.vz = (matrix.t[2] - position.vz) / 8;
                        random = rand();
                        child->FaceIndex = 0x1000;
                        child->StartFrame = random % 3;
                    }
                }
            } else if ((frame -= 22) < 7) {
                if (frame == 0) {
                    BattleFixedPointRampReconfigure(2);
                    func_800D5774(effect->TargetIndex);
                }
                if (frame < 3) {
                    for (i = 0; i < 20; i++) {
                        child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0370)];
                        BattleGetPartPosition(
                            effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &child->Pos);
                        offset.vx = offset.vy = 0;
                        offset.vz = -300 - rand() % 500;
                        rotation.vx = (rand() & 0x3FF) - 0x200;
                        rotation.vy = g_BattleModels[effect->unk6].rootRot.vy + (rand() & 0x3FF) - 0x200;
                        rotation.vz = 0;
                        RotMatrixYXZ(&rotation, &matrix);
                        ApplyMatrixSV(&matrix, &offset, &child->Rot);
                        child->FaceIndex = rand() % 0x800 + 0x800;
                        child->StartFrame = rand() % 3;
                    }
                }
            } else if ((frame -= 7) >= 15) {
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B09A0(s32 target, s32 callbackArg) {
    ThunderData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B04E8)];
    effect->u.director.TargetIndex = target;
    effect->u.director.CallbackArg = callbackArg;
}

static void func_801B09F4(void) {
    BarrierData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D5FE0 = D_801B5FE0[barrier->AnimationFrame];
    barrier->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        barrier->StartFrame = -1;
    }
}

void func_801B0A54(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B1430, 0, 0, 0);
    BattleEffectRegister(func_801B09F4);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B09A0);
}
