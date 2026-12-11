//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR* unkC;
    /* 0x10 */ SVECTOR Rot;
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ char pad1A[6];
} BarrierData; // size:0x20

extern CVECTOR D_801B66C0;
extern void* D_801D6AB0;
extern u8 D_801B6AB0[2][MAGIC_PAGE_SIZE];
extern BarrierData g_BattleEffectSlots[];
extern EffectModel D_801B4DFC;
extern u_long D_801B0BBC[];
extern s32 D_801B6AA8;
extern s32 D_801B6AAC;
extern u8 D_801B4C00[];
extern u16 D_801B66E0[2];

typedef struct {
    SVECTOR vec;
    MATRIX matrix;
} ClimbTransform;

typedef union {
    BattleModelSub bone;
    MATRIX matrices[2];
} ClimbModelTransform;

typedef struct {
    SVECTOR previous[2];
    SVECTOR interpolated[2];
    SVECTOR offset;
    VECTOR current[2];
    MATRIX matrix;
    s32 flags;
} ClimbTrailTransform;

extern SVECTOR D_801B66C4[2];
extern ClimbTrailTransform* D_801B66D4;
extern SVECTOR D_801B66E8[][2];

extern ClimbTransform* D_801B66E4;
extern ClimbModelTransform D_800FA6E0[];
void BattleComputeRelativeMatrix(BattleWorldView* view, BattleModelSub* bone, MATRIX* out);
void func_801B0304(void);
void func_801B08B4(void);

void func_801B0B44(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B0B44(targetMask, callbackArg);
    return &D_801B4DFC;
}

void func_801B0028(SVECTOR* from, SVECTOR* to, s32 distance, SVECTOR* out) {
    VECTOR delta;

    delta.vx = to->vx - from->vx;
    delta.vy = to->vy - from->vy;
    delta.vz = to->vz - from->vz;
    VectorNormal(&delta, &delta);
    out->vx = from->vx + ((distance * delta.vx) >> 12) - to->vx;
    out->vy = from->vy + ((distance * delta.vy) >> 12) - to->vy;
    out->vz = from->vz + ((distance * delta.vz) >> 12) - to->vz;
}

void func_801B0124(void) {
    s32 avgZ;
    s32 flags;
    BarrierData* barrier;
    SVECTOR* vertices;
    s16 frame;
    s16 nextFrame;
    s32 depthNext;
    s32 depthCur;
    s32 otZ;
    s32 code;
    s32 rgb;
    POLY_G4* quad;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = barrier->AnimationFrame;
    depthNext = ((frame + 1) << 0xC) / 40;
    depthCur = (frame << 0xC) / 40;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    vertices = barrier->unkC;
    quad = D_801D6AB0;
    otZ = RotAverage4(vertices - 2, vertices - 1, barrier->unkC, vertices + 1, (s32*)&quad->x0, (s32*)&quad->x1,
                      (s32*)&quad->x2, (s32*)&quad->x3, &avgZ, &flags);
    if (!(flags & 0x60000)) {
        quad->tag = 0x08000000;
        PSYZ_TAG_WORD(quad, 0x08000000);
        DpqColor(&D_801B66C0, depthNext, (CVECTOR*)&rgb);
        code = rgb | 0x3A000000;
        *(s32*)&quad->r1 = code;
        *(s32*)&quad->r0 = code;
        DpqColor(&D_801B66C0, depthCur, (CVECTOR*)&rgb);
        *(s32*)&quad->r3 = rgb;
        *(s32*)&quad->r2 = rgb;
        AddPrim(&g_cDb->unk70[otZ >> 2], quad);
        D_801D6AB0 = quad + 1;
    }
    if (D_80062D98 == 0) {
        nextFrame = (u16)barrier->AnimationFrame + 4;
        barrier->AnimationFrame = nextFrame;
        if (nextFrame >= 0x28) {
            barrier->StartFrame = -1;
        }
    }
}

void func_801B0304(void) {
    BarrierData* barrier;
    BarrierData* spawned;
    s32 step;
    s32 blend;
    s32 inverseBlend;
    s16 nextFrame;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        BattleComputeRelativeMatrix(&g_BattleWorldView, &D_800FA6E0[D_801B6AAC].bone, &D_801B66D4->matrix);
        SetRotMatrix(&D_801B66D4->matrix);
        SetTransMatrix(&D_801B66D4->matrix);
        RotTrans(&D_801B66C4[0], &D_801B66D4->current[0], &D_801B66D4->flags);
        RotTrans(&D_801B66C4[1], &D_801B66D4->current[1], &D_801B66D4->flags);
        if (barrier->StartFrame != 0) {
            D_801B66D4->previous[0] = D_801B66E8[barrier->StartFrame - 1][0];
            D_801B66D4->previous[1] = D_801B66E8[barrier->StartFrame - 1][1];
            for (step = 1; step < 5; step++) {
                blend = (step << 12) / 4;
                inverseBlend = 0x1000 - blend;
                D_801B66D4->interpolated[0].vx =
                    (blend * D_801B66D4->current[0].vx + D_801B66D4->previous[0].vx * inverseBlend) >> 12;
                D_801B66D4->interpolated[0].vy =
                    (blend * D_801B66D4->current[0].vy + D_801B66D4->previous[0].vy * inverseBlend) >> 12;
                D_801B66D4->interpolated[0].vz =
                    (blend * D_801B66D4->current[0].vz + D_801B66D4->previous[0].vz * inverseBlend) >> 12;
                D_801B66D4->interpolated[1].vx =
                    (blend * D_801B66D4->current[1].vx + D_801B66D4->previous[1].vx * inverseBlend) >> 12;
                D_801B66D4->interpolated[1].vy =
                    (blend * D_801B66D4->current[1].vy + D_801B66D4->previous[1].vy * inverseBlend) >> 12;
                D_801B66D4->interpolated[1].vz =
                    (blend * D_801B66D4->current[1].vz + D_801B66D4->previous[1].vz * inverseBlend) >> 12;
                func_801B0028(&D_801B66D4->interpolated[0], &D_801B66D4->interpolated[1], 1000, &D_801B66D4->offset);
                D_801B66E8[barrier->StartFrame][0].vx =
                    (u16)D_801B66D4->interpolated[0].vx + (u16)D_801B66D4->offset.vx;
                D_801B66E8[barrier->StartFrame][0].vy =
                    (u16)D_801B66D4->interpolated[0].vy + (u16)D_801B66D4->offset.vy;
                D_801B66E8[barrier->StartFrame][0].vz =
                    (u16)D_801B66D4->interpolated[0].vz + (u16)D_801B66D4->offset.vz;
                D_801B66E8[barrier->StartFrame][1].vx = (u16)D_801B66D4->interpolated[1].vx + D_801B66D4->offset.vx * 2;
                D_801B66E8[barrier->StartFrame][1].vy = (u16)D_801B66D4->interpolated[1].vy + D_801B66D4->offset.vy * 2;
                D_801B66E8[barrier->StartFrame][1].vz = (u16)D_801B66D4->interpolated[1].vz + D_801B66D4->offset.vz * 2;
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0124)];
                spawned->StartFrame = barrier->AnimationFrame * 4 + step - 1;
                spawned->AnimationFrame = 4 - step;
                spawned->unkC = D_801B66E8[barrier->StartFrame];
                barrier->StartFrame = (u16)barrier->StartFrame + 1;
            }
        } else {
            D_801B66E8[0][0].vx = D_801B66D4->current[0].vx;
            D_801B66E8[barrier->StartFrame][0].vy = D_801B66D4->current[0].vy;
            D_801B66E8[barrier->StartFrame][0].vz = D_801B66D4->current[0].vz;
            D_801B66E8[barrier->StartFrame][1].vx = D_801B66D4->current[1].vx;
            D_801B66E8[barrier->StartFrame][1].vy = D_801B66D4->current[1].vy;
            D_801B66E8[barrier->StartFrame][1].vz = D_801B66D4->current[1].vz;
            barrier->StartFrame = (u16)barrier->StartFrame + 1;
        }
        nextFrame = (u16)barrier->AnimationFrame + 1;
        barrier->AnimationFrame = nextFrame;
        if (nextFrame >= 15) {
            barrier->StartFrame = -1;
        }
    }
}

void func_801B07F4(void) {
    BarrierData* barrier;
    u16* frameSlot;
    SpriteRenderDesc* desc;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&barrier->Pos, 0x1800, barrier->Rot.vy);
    frameSlot = D_801B66E0;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    desc->frameIndex = barrier->AnimationFrame;
    D_801D6AB0 = func_800D4D90(desc, g_cDb->unk70, 12, D_801D6AB0);
    if (D_80062D98 == 0) {
        barrier->AnimationFrame = (u16)barrier->AnimationFrame + 1;
        if (barrier->AnimationFrame >= D_801B4C00[0]) {
            barrier->StartFrame = -1;
        }
    }
}

void func_801B08B4(void) {
    BarrierData* barrier;
    BarrierData* spawned;
    BarrierData* slots;
    s32 slotIndex;
    u32 targetIndex;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    slots = g_BattleEffectSlots;
    if (D_80062D98 == 0) {
        if (barrier->AnimationFrame == 0x24) {
            func_800D5138(1);
        }
        if (barrier->AnimationFrame == 0x25) {
            slotIndex = BattleEffectRegister(func_801B07F4);
            spawned = &slots[slotIndex];
            BattleComputeRelativeMatrix(&g_BattleWorldView, &D_800FA6E0[D_801B6AAC].bone, &D_801B66E4->matrix);
            D_801B66E4->vec.vx = 0;
            D_801B66E4->vec.vy = 0;
            D_801B66E4->vec.vz = -0x1F4;
            ApplyMatrixSV(&D_801B66E4->matrix, &D_801B66E4->vec, &D_801B66E4->vec);
            spawned->Pos.vx = (u16)D_801B66E4->vec.vx + D_801B66E4->matrix.t[0];
            spawned->Pos.vy = (u16)D_801B66E4->vec.vy + D_801B66E4->matrix.t[1];
            spawned->Pos.vz = (u16)D_801B66E4->vec.vz + D_801B66E4->matrix.t[2];
            spawned->Rot.vy = -0x3E8;
            BattleFixedPointRampReconfigure(5);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&spawned->Pos), 0x12);
        }
        if (barrier->AnimationFrame == 0x38) {
            slotIndex = BattleEffectRegister(func_801B0304);
            spawned = &slots[slotIndex];
            spawned->StartFrame = 0;
        }
        if (barrier->AnimationFrame == 0x3B) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&g_BattleModels[D_801B6AAC].rootTrans), 0x1B);
        }
        if (barrier->AnimationFrame == 0x4F) {
            targetIndex = 0;
            do {
                if (((s32)D_801B6AA8 >> targetIndex) & 1) {
                    func_800D5774(targetIndex);
                }
                targetIndex += 1;
            } while ((s32)targetIndex < 0xA);
            barrier->StartFrame = -1;
        }
        barrier->AnimationFrame = (u16)barrier->AnimationFrame + 1;
    }
}

static void func_801B0AE4(void) {
    BarrierData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D6AB0 = D_801B6AB0[barrier->AnimationFrame];
    barrier->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        barrier->StartFrame = -1;
    }
}

void func_801B0B44(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B0BBC, 0, 0, 0);
    D_801B6AA8 = targetMask;
    D_801B6AAC = callbackArg;
    BattleEffectRegister(func_801B0AE4);
    BattleEffectRegister(func_801B08B4);
}
