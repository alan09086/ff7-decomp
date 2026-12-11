//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic_private.h"
#include "../battle/battle.h"

void func_801B01E0(void);
extern s32 D_801B4838;
extern s32 D_801B4834;
extern u_long D_801B05F4[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Rot;
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} BarrierData; // size:0x20

typedef struct {
    u8 bytes[8];
} Block;

extern u16 D_801B4826;

extern void* D_801D483C;
extern u8 D_801B483C[2][MAGIC_PAGE_SIZE];
extern BarrierData g_BattleEffectSlots[];
extern u8 D_801B481C;
extern u8 D_801B481D;
extern u8 D_801B481E;

void func_801B051C(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B051C(targetMask, callbackArg); }

void func_801B0020(void) {
    BarrierData* effect;
    MATRIX* matrix;
    SVECTOR* offset;
    s32 frame;
    u16 speed;
    s16 rotation;

    matrix = (MATRIX*)0x1F800008;
    offset = (SVECTOR*)0x1F800000;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0xD) {
        D_801B481C = D_801B481D = D_801B481E = 0x80;
    } else {
        frame -= 0xD;
        if (frame < 4) {
            D_801B481C = D_801B481D = D_801B481E = (-(frame << 7) / 4) - 0x80;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    BattleSetBillboardMatrix(&effect->Pos, effect->unk1A, 0);
    D_801D483C = BattleEffectSpriteAdd((BattleSpriteDesc*)((u8*)&D_801B481C - 8), g_cDb->unk70, 0xC, D_801D483C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        offset->vx = effect->FaceIndex;
        offset->vy = 0;
        offset->vz = 0;
        RotMatrixYXZ(&effect->Rot, matrix);
        ApplyMatrixSV(matrix, offset, offset);
        speed = effect->FaceIndex;
        effect->Pos.vx = (u16)effect->Pos.vx + (offset->vx >> 4);
        effect->Pos.vy = (u16)effect->Pos.vy + (offset->vy >> 4);
        effect->Pos.vz = (u16)effect->Pos.vz + (offset->vz >> 4);
        effect->FaceIndex = speed - ((s32)(speed << 16) >> 19);
        rotation = effect->Rot.vz;
        effect->Rot.vz = rotation + ((-0x400 - rotation) >> 2);
        effect->Rot.vx = (u16)effect->Rot.vx + effect->unk1C;
    }
}

void func_801B01E0(void) {
    BarrierData* current;
    BarrierData* barrier;
    Block* angles;
    u16* angleY;
    s32 spawned;
    s32 roll;
    s32 seedValue;

    current = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (current->AnimationFrame < 0xA) {
            spawned = 0;
            seedValue = rand();
            angleY = &D_801B4826;
            *angleY = seedValue & 0xFFF;
            if (spawned < D_801B4834) {
                angles = (Block*)((u8*)angleY - 2);
                do {
                    barrier = &g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
                    *(Block*)&barrier->Pos = *(Block*)&current->Pos;
                    barrier->unk1A = (rand() % 0x800) + 0x800;
                    *(Block*)&barrier->Rot = *(Block*)angles;
                    spawned += 1;
                    roll = rand();
                    barrier->FaceIndex = ((roll % 400) + 0x64) * 0x10;
                    barrier->unk1C = (rand() % 100) - 0x32;
                    *(u16*)((u8*)angles + 2) += 0x1000 / D_801B4834;
                } while (spawned < D_801B4834);
            }
        } else {
            func_800D5774((u32)current->TargetIndex);
            current->StartFrame = -1;
        }
        current->AnimationFrame = (u16)current->AnimationFrame + 1;
    }
}

static void func_801B0404(s32 target, s32 source) {
    BarrierData* effect;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B01E0)];
    effect->TargetIndex = target;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->Pos.vy = 0;
    if (D_801B4838 >= 4) {
        BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x8B);
    }
}

static void func_801B04BC(void) {
    BarrierData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D483C = D_801B483C[barrier->AnimationFrame];
    barrier->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        barrier->StartFrame = -1;
    }
}

void func_801B051C(s32 targetMask, s32 callbackArg) {
    s32 count;
    s32 spawnCount;
    s32 delay;

    BattleSetLoadTimToVram(D_801B05F4, 0, 0, 0);
    BattleEffectRegister(func_801B04BC);
    count = BattleCountSetBits(targetMask);
    D_801B4838 = count;
    spawnCount = (count == 1) ? 6 : 3;
    delay = count >= 4 ? 10 : 0;
    D_801B4834 = spawnCount;
    MagicAnimationRegister(targetMask, callbackArg, delay, func_801B0404);
    if (D_801B4838 < 4) {
        BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x8B);
    }
}
