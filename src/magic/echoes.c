//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic_private.h"
#include "../battle/battle.h"

extern u_long D_801B0474[];
extern u8 D_801B64B8[];
extern u16 D_801B6878;
void func_801B02BC(s32 target, s32 callbackArg);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ s16 BillboardScale;
    /* 0x12 */ s16 BillboardDepth;
    /* 0x14 */ char pad14[4];
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ char pad1A[6];
} BarrierData; // size:0x20

typedef struct {
    u8 bytes[8];
} BarrierBlock; // copied with lwl/lwr pairs at offsets 0x04..0x0B

extern void* D_801D687C;
extern u8 D_801B687C[2][MAGIC_PAGE_SIZE];
extern BarrierData g_BattleEffectSlots[];

void func_801B0404(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0404(targetMask, callbackArg); }

void func_801B0020(void) {
    BarrierData* barrier;
    MATRIX* matrix;
    u16* frameSlot;
    s32 nextFrame;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = BattleSetBillboardMatrix(
        (SVECTOR*)&barrier->TargetIndex, (s32)barrier->BillboardScale, (s16)barrier->BillboardDepth);
    matrix->t[0] += barrier->Pos.vz;
    matrix->t[1] = barrier->Pos.pad + matrix->t[1];
    SetTransMatrix(matrix);
    frameSlot = &D_801B6878;
    *frameSlot = (u16)barrier->AnimationFrame;
    D_801D687C = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)g_cDb->unk70, 0xC, D_801D687C);
    if (D_80062D98 == 0) {
        nextFrame = (u16)barrier->AnimationFrame + 1;
        barrier->AnimationFrame = nextFrame;
        if ((s16)nextFrame >= (s32)D_801B64B8[0]) {
            barrier->StartFrame = -1;
        }
    }
}

void func_801B0020();
s32 rand();

void func_801B0108(void) {
    BarrierData* barrier;
    BarrierData* newBarrier;
    s32 angle;
    s32 angle2;
    s32 sinScale;
    s32 sinScale2;
    s32 randVal;
    s32 randMasked;
    s32 count;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        count = 0;
        if (barrier->AnimationFrame < 0xF) {
            do {
                newBarrier = &g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
                *(BarrierBlock*)&newBarrier->TargetIndex = *(BarrierBlock*)&barrier->TargetIndex;
                angle = rand() & 0x7FF;
                if (angle < 0x400) {
                    sinScale = rsin(angle) - 0x1000;
                } else {
                    sinScale = 0x1000 - rsin(angle);
                }
                newBarrier->Pos.vz = (s16)((s32)(barrier->Pos.vz * sinScale) >> 0xC);
                angle2 = rand() & 0x7FF;
                if (angle2 < 0x400) {
                    sinScale2 = rsin(angle2) - 0x1000;
                } else {
                    sinScale2 = 0x1000 - rsin(angle2);
                }
                newBarrier->Pos.pad = (s16)((s32)(barrier->Pos.pad * sinScale2) >> 0xC);
                randVal = rand();
                randMasked = randVal;
                if (randVal < 0) {
                    randMasked = randVal + 0xFFF;
                }
                count += 1;
                newBarrier->BillboardScale = (randVal - ((randMasked >> 0xC) << 0xC)) + 0x2000;
                newBarrier->BillboardDepth = (s16)(u16)barrier->BillboardDepth;
            } while (count < 7);
        } else {
            func_800D5774((u32)barrier->StartFrame);
            barrier->StartFrame = -1;
        }
        barrier->AnimationFrame = (u16)barrier->AnimationFrame + 1;
    }
}

void func_801B02BC(s32 target, s32 callbackArg) {
    BarrierData* barrier;
    u32 radius;
    s32 depth;

    barrier = &g_BattleEffectSlots[BattleEffectRegister(func_801B0108)];
    barrier->StartFrame = (s16)target;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], (SVECTOR*)&barrier->TargetIndex);
    radius = (u32)(g_BattleModels[target].collisionRadius * 3) >> 1;
    barrier->Pos.pad = (s16)radius;
    barrier->Pos.vz = (s16)radius;
    depth = g_BattleModels[target].collisionRadius;
    barrier->BillboardDepth = -depth;
    BattleAkaoCommand(0x20, BattlePositionToStereoPan((SVECTOR*)&barrier->TargetIndex), 0x134);
}

static void func_801B03A4(void) {
    BarrierData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D687C = D_801B687C[barrier->AnimationFrame];
    barrier->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        barrier->StartFrame = -1;
    }
}

void func_801B0404(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B0474, 0, 0, 0);
    BattleEffectRegister(func_801B03A4);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B02BC);
}
