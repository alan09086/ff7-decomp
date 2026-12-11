//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic_private.h"
#include "../battle/battle.h"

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
    /* 0x1E */ char pad1E[2];
} BarrierData; // size:0x20

typedef struct {
    u8 bytes[8];
} Block;

typedef struct {
    u16 angleX;
    u16 angleY;
    u16 angleZ;
    u16 pad;
} BarrierRot;

void func_801B0020(void);
extern u16 D_801B059A;
extern u8 D_801B0578;
extern u8 D_801B0584[];
extern s32 D_801B05A8;

extern void* D_801D05AC;
extern u8 D_801B05AC[2][MAGIC_PAGE_SIZE];
extern BarrierData g_BattleEffectSlots[];

void func_801B04E8(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B04E8(targetMask, callbackArg); }

void func_801B0020(void) {
    BarrierData* barrier;
    u8* frameSlot;
    u16* scratch;
    s16 frame;
    u16 faceIndex;
    s16 rotZ;
    s16 deltaX;
    s16 deltaY;
    s16 deltaZ;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = &D_801B0578;
    *frameSlot = D_801B0584[barrier->AnimationFrame];
    BattleSetBillboardMatrix(&barrier->Pos, (s32)barrier->unk1A, 0);
    D_801D05AC = BattleEffectSpriteAdd((BattleSpriteDesc*)(frameSlot - 4), (u32**)g_cDb->unk70, 0xC, D_801D05AC);
    scratch = (u16*)0x1F800000;
    if (D_80062D98 == 0) {
        frame = (u16)barrier->AnimationFrame + 1;
        barrier->AnimationFrame = frame;
        if (frame >= 0x11) {
            barrier->StartFrame = -1;
            return;
        }
        scratch[0] = barrier->FaceIndex;
        scratch[1] = 0;
        scratch[2] = 0;
        RotMatrixYXZ(&barrier->Rot, (MATRIX*)0x1F800008);
        ApplyMatrixSV((MATRIX*)0x1F800008, (SVECTOR*)0x1F800000, (SVECTOR*)0x1F800000);
        deltaX = scratch[0];
        barrier->Pos.vx += deltaX >> 4;
        deltaY = scratch[1];
        barrier->Pos.vy += deltaY >> 4;
        deltaZ = scratch[2];
        barrier->Pos.vz += deltaZ >> 4;
        faceIndex = barrier->FaceIndex;
        barrier->FaceIndex = faceIndex - ((s32)(faceIndex << 0x10) >> 0x13);
        rotZ = barrier->Rot.vz;
        barrier->Rot.vz = rotZ + ((s32)(-0x400 - rotZ) >> 2);
        barrier->Rot.vx = (u16)barrier->Rot.vx + barrier->unk1C;
    }
}

void func_801B01C0(void) {
    s32 spawned;
    BarrierData* current;
    BarrierData* barrier;
    BarrierRot* angles;
    u16* angleY;
    s32 roll;
    s32 seedValue;

    current = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (current->AnimationFrame < 0xA) {
            spawned = 0;
            seedValue = rand();
            angleY = &D_801B059A;
            *angleY = seedValue & 0xFFF;
            if (spawned < D_801B05A8) {
                angles = (BarrierRot*)((u8*)angleY - 2);
                do {
                    barrier = &g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
                    *(Block*)&barrier->Pos = *(Block*)&current->Pos;
                    barrier->unk1A = (rand() % 0x2000) + 0x1000;
                    *(Block*)&barrier->Rot = *(Block*)angles;
                    roll = rand();
                    barrier->FaceIndex = ((roll % 400) + 0x64) * 0x10;
                    barrier->unk1C = (rand() % 100) - 0x32;
                    angles->angleY = (u16)(angles->angleY + (0x1000 / D_801B05A8));
                    spawned++;
                } while (spawned < D_801B05A8);
            }
        } else {
            func_800D5774((u32)current->TargetIndex);
            current->StartFrame = -1;
        }
        current->AnimationFrame = (u16)current->AnimationFrame + 1;
    }
}

void func_801B01C0(void);

void func_801B03E4(s32 targetMask, s32 callbackArg) {
    BarrierData* barrier;
    SVECTOR* pos;

    barrier = &g_BattleEffectSlots[BattleEffectRegister(func_801B01C0)];
    pos = &barrier->Pos;
    barrier->TargetIndex = (s16)targetMask;
    BattleGetPartPosition(targetMask, g_BattleModels[targetMask].boneIndices[0], pos);
    barrier->Pos.vy = 0;
    BattleAkaoCommand(0x20, BattlePositionToStereoPan(pos), 0x8B);
}

static void func_801B0488(void) {
    BarrierData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D05AC = D_801B05AC[barrier->AnimationFrame];
    barrier->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        barrier->StartFrame = -1;
    }
}

s32 BattleCountSetBits(s32 mask);
void func_801B03E4(s32 targetMask, s32 callbackArg);
extern s16 D_800F836C;
extern s32 D_801B05A8;

void func_801B04E8(s32 targetMask, s32 callbackArg) {
    s32 targetCount;

    BattleEffectRegister(func_801B0488);
    targetCount = BattleCountSetBits(targetMask);
    D_801B05A8 = (targetCount == 1) ? 6 : 3;
    MagicAnimationRegister(targetMask, callbackArg, (targetCount >= 4) ? 0xA : 0, func_801B03E4);
    D_800F836C = 0;
}
