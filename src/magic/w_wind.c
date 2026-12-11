//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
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
} Block8; // alignment 1: copied with lwl/lwr pairs

extern u_long D_801B061C[];
extern BarrierData g_BattleEffectSlots[];
extern void* D_801D4854;
extern u8 D_801B4854[2][MAGIC_PAGE_SIZE];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[4];
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Rotation;
    /* 0x18 */ s16 Speed;
    /* 0x1A */ s16 Scale;
    /* 0x1C */ s16 RotationStep;
    /* 0x1E */ s16 pad1E;
} WWindSparkData; // size:0x20

extern BattleSpriteDesc D_801B0000;

void func_801B0010(void) {
    BattleSpriteDesc sprite;
    s32 unused[2]; // Reserved local storage in the original frame.
    WWindSparkData* effect;
    s16 speed;
    s32 decayShift = 3;
    s32 angle;
    s32 shade;
    s32 frame;
    SVECTOR* scratch;
    MATRIX* matrix;

    sprite = D_801B0000;
    scratch = (SVECTOR*)0x1F800000;
    matrix = (MATRIX*)0x1F800008;
    effect = (WWindSparkData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 13) {
        sprite.b = 0x80;
        sprite.g = 0x80;
        sprite.r = 0x80;
    } else {
        frame -= 13;
        if (frame < 4) {
            shade = (-(frame << 7)) / 4 - 0x80;
            sprite.b = shade;
            sprite.g = shade;
            sprite.r = shade;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, 0);
    D_801D4854 = BattleEffectSpriteAdd(&sprite, (u_long**)g_cDb->unk70, 0xC, D_801D4854);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        scratch->vx = effect->Speed;
        scratch->vy = 0;
        scratch->vz = 0;
        RotMatrixYXZ(&effect->Rotation, matrix);
        ApplyMatrixSV(matrix, scratch, scratch);
        effect->Pos.vx += scratch->vx >> 4;
        effect->Pos.vy += scratch->vy >> 4;
        effect->Pos.vz += scratch->vz >> 4;
        speed = effect->Speed;
        effect->Speed = speed - (speed >> decayShift);
        angle = effect->Rotation.vz;
        effect->Rotation.vz = angle + ((-0x400 - angle) >> 3);
        effect->Rotation.vx += effect->RotationStep;
    }
}

void func_801B0010(void);
s32 rand();
extern u16 D_801B483E;
extern s32 D_801B484C;
extern s32 D_801B4850;

void func_801B0208(void) {
    BarrierData* barrier;
    BarrierData* spawn;
    Block8* seed;
    u16* seedWord;
    s32 unused[2]; // 8 bytes of frame that the function never uses
    s32 i;
    s32 rnd;
    s32 rndFace;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        i = 0;
        if (barrier->AnimationFrame < 0xA) {
            s32 seedValue = rand();
            seedWord = &D_801B483E;
            *seedWord = seedValue & 0xFFF;
            if (D_801B484C > 0) {
                seed = (Block8*)((u8*)seedWord - 2);
                do {
                    i += 1;
                    spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0010)];
                    *(Block8*)&spawn->Pos = *(Block8*)&barrier->Pos;
                    rnd = rand();
                    spawn->unk1A = (rnd % 3072) + 0x400;
                    *(Block8*)&spawn->Rot = *seed;
                    rndFace = rand(rnd / 3072);
                    spawn->FaceIndex = ((rndFace % 600) + 0xC8) * 0x10;
                    spawn->unk1C = (rand((rndFace / 600) * 5) % 100) - 0x32;
                    *(u16*)((u8*)seed + 2) += 0x1000 / D_801B484C;
                } while (i < D_801B484C);
            }
        } else {
            do {
                if (((s32)D_801B4850 >> i) & 1) {
                    func_800D5774((u32)i);
                }
                i += 1;
            } while (i < 0xA);
            barrier->StartFrame = -1;
        }
        barrier->AnimationFrame = (u16)barrier->AnimationFrame + 1;
    }
}

static void func_801B0460(void) {
    BarrierData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D4854 = D_801B4854[barrier->AnimationFrame];
    barrier->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        barrier->StartFrame = -1;
    }
}

void func_801B04C0(s32 targetMask, s32 arg1) {
    BarrierData* barrier;
    s32 targetIndex;
    s32 bitCount;
    s32 bit;

    BattleSetLoadTimToVram(D_801B061C, 0, 0, 0);
    BattleEffectRegister(func_801B0460);
    bitCount = BattleCountSetBits(targetMask);
    D_801B484C = (bitCount == 1) ? 6 : 3;
    D_801B4850 = targetMask;
    if ((targetMask >> arg1) & 1) {
        targetIndex = arg1;
    } else {
        bitCount = (bitCount - 1) / 2;
        bit = 0;
        while (bit < 10) {
            if ((targetMask >> bit) & 1) {
                if (bitCount == 0) {
                    targetIndex = bit;
                    break;
                }
                bitCount--;
            }
            bit++;
        }
    }
    barrier = &g_BattleEffectSlots[BattleEffectRegister(func_801B0208)];
    barrier->TargetIndex = targetIndex;
    BattleGetPartPosition(targetIndex, g_BattleModels[targetIndex].boneIndices[0], &barrier->Pos);
    barrier->Pos.vy = 0;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x81);
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/w_wind", D_801B0000);
