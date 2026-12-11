//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    u8 bytes[8];
} Bioga2Block;

extern ModelRenderDesc D_801E37A0;
extern MATRIX D_801E37B0;
extern Bioga2Block D_801C7CD4[];
extern Bioga2Block* D_801E361C[];

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    char pad04[0x1C];
} Bioga1Data;
extern u8 D_801B0B50[];
extern u8 D_801E37F4[];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Rot;
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ char pad1A[6];
} BarrierData;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[4];
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ s16 Scale;
    /* 0x12 */ s16 Rise; // taken from Pos.vy each frame
    /* 0x14 */ char pad14[0xC];
} BioBubbleData;
extern s16 D_801E37E4[];
extern void* D_801EF7F4;
extern BarrierData g_BattleEffectSlots[];

void func_801B0AB8(s32 targetMask);

static void func_801B0000(s32 targetMask) { func_801B0AB8(targetMask); }

void func_801B0020(void) {
    BarrierData* effect;
    MATRIX* matrix;
    Bioga2Block* source;
    Bioga2Block* destination;
    s32 i;
    s32 frame;
    s16 color;
    s16* colorPtr;
    s32 sine;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    sine = rsin(((s16)(effect->AnimationFrame % 5) << 12) / 5);
    colorPtr = &D_801E37A0.color;
    color = ((sine + 4096) * 159 >> 13) + 96;
    *colorPtr = color;
    D_801E37B0.m[0][0] = effect->AnimationFrame * 9472 / 30 + 2816;
    D_801E37B0.m[1][1] = effect->AnimationFrame * 6656 / 30 + 2816;
    D_801E37B0.m[2][2] = effect->AnimationFrame * 9472 / 30 + 2816;
    frame = effect->AnimationFrame;
    matrix = (MATRIX*)0x1F800000;
    if (frame >= 20) {
        frame -= 20;
        if (frame < 10) {
            *colorPtr = color * (10 - frame) / 10;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    source = D_801E361C[(s16)(effect->AnimationFrame % 15)];
    destination = D_801C7CD4;
    for (i = 0; i < 0x2EA; i++) {
        *destination++ = *source++;
    }
    D_801E37B0.t[0] = effect->Pos.vx;
    D_801E37B0.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801E37B0, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801EF7F4 = func_800D29D4(&D_801E37A0, g_cDb->unk70, 12, D_801EF7F4);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

extern s8 D_801E37D4[4];
extern s16 D_801E37D8;

void func_801B0328(void) {
    BarrierData* effect;
    s16* frame;
    s32 frameOffset;
    s8 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 0xA) {
        *(s32*)D_801E37D4 = 0x2C808080;
    } else {
        frameOffset = effect->AnimationFrame - 0xA;
        if (frameOffset < 0xF) {
            D_801E37D4[3] = 0x2E;
            fade = (-(frameOffset << 7) / 15) - 0x80;
            D_801E37D4[2] = fade;
            D_801E37D4[1] = fade;
            D_801E37D4[0] = fade;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    frame = &D_801E37D8;
    *frame = effect->AnimationFrame % 7;
    BattleSetBillboardMatrix(&effect->Pos, effect->Rot.vx, 0);
    D_801EF7F4 = func_800D4D90((SpriteRenderDesc*)((u8*)frame - 8), g_cDb->unk70, 0xC, D_801EF7F4);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->Pos.vy = (u16)effect->Pos.vy - (u16)effect->Rot.vy;
    }
}

void func_801B04A4(void) {
    BioBubbleData* effect;
    s16* frame;

    effect = (BioBubbleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = D_801E37E4;
    *frame = effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, 0);
    D_801EF7F4 = func_800D4D90((SpriteRenderDesc*)((u8*)frame - 8), g_cDb->unk70, 12, D_801EF7F4);
    if (D_80062D98 == 0) {
        if (++effect->AnimationFrame >= 6) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0564(void) {
    BarrierData* particle;
    BarrierData* effect;
    s32 frame;
    s16 actor;
    s32 randomX, randomY, randomZ;
    s32 offsetX, offsetY, offsetZ;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 25) {
            if (!(frame & 1)) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B04A4)];
                actor = effect->TargetIndex;
                BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[0], &particle->Pos);
                randomX = rand();
                offsetX = (u16)particle->Pos.vx - 500;
                offsetX += randomX % 1000;
                particle->Pos.vx = offsetX;
                randomY = rand();
                offsetY = (u16)particle->Pos.vy - 500;
                offsetY += randomY % 1000;
                particle->Pos.vy = offsetY;
                randomZ = rand();
                offsetZ = (u16)particle->Pos.vz - 500;
                offsetZ += randomZ % 1000;
                particle->Pos.vz = offsetZ;
                particle->Rot.vx = rand() % 4096 + 4096;
            }
        } else {
            effect->StartFrame = -1;
            return;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern SVECTOR D_801E37E8;
extern s32 D_801E37F0;
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
void BattleFixedPointRampUpdateInit(s32 rampIndex, s32 rampFrames);

void func_801B0734(void) {
    BarrierData* effect;
    BarrierData* particle;
    s32 frame;
    s32 i;
    s32 randomX, randomZ;
    s32 offsetX, offsetZ;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            BattleFixedPointRampUpdateInit(0x800, 5);
            D_800F5B70 = 0;
            D_800F5B71 = 80;
            D_800F5B72 = 0;
        }
        if ((frame = effect->AnimationFrame - 5) == 0) {
            BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801E37F0), 0x52);
        }
        if (frame == 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
            *(Bioga2Block*)&particle->Pos = *(Bioga2Block*)&D_801E37E8;
        }
        if ((u32)frame < 15) {
            if (!(frame & 1)) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0328)];
                randomX = rand();
                offsetX = (u16)D_801E37E8.vx - 2000;
                particle->Pos.vy = 0;
                offsetX += randomX % 4000;
                particle->Pos.vx = offsetX;
                randomZ = rand();
                offsetZ = (u16)D_801E37E8.vz - 2000;
                offsetZ += randomZ % 4000;
                particle->Pos.vz = offsetZ;
                particle->Rot.vx = rand() % 6912 + 5376;
                particle->Rot.vy = rand() % 50 + 50;
            }
        }
        if (frame == 0) {
            for (i = 0; i < 10; i++) {
                if ((D_801E37F0 >> i) & 1) {
                    particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0564)];
                    particle->TargetIndex = i;
                }
            }
        }
        if (frame == 20) {
            for (i = 0; i < 10; i++) {
                if ((D_801E37F0 >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        if (frame == 30) {
            BattleFixedPointRampUpdateInit(0, 5);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0A50(void) {
    Bioga1Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EF7F4 = effect->AnimationFrame == 0 ? D_801E37F4 : D_801B0B50;
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B0734(void);
extern u8 D_801517BC;
extern u_long D_801B7BB0[];

void func_801B0AB8(s32 targetMask) {
    if (D_801517BC == 0) {
        BattleSetLoadTimToVram((u_long*)D_801B0B50, 0, 0, 0);
        BattleSetLoadTimToVram(D_801B7BB0, 0, 0, 0);
    }
    BattleEffectRegister(func_801B0A50);
    D_801E37F0 = targetMask;
    BattleEntityGetCenter(targetMask, &D_801E37E8);
    BattleEffectRegister(func_801B0734);
}
