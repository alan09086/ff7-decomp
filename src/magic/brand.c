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
    /* 0x1A */ char pad1A[6];
} BarrierData; // size:0x20

typedef struct {
    /* 0x00 */ union {
        s16 StartFrame;
        s16 TargetIndex;
    } u;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 DepthBias;
    /* 0x16 */ char pad16[0xA];
} BrandData; // size:0x20

extern SpriteRenderDesc D_801B6DB0;
extern SpriteAnim D_801B5080;
extern SpriteAnim D_801B4FB8;
extern BarrierData g_BattleEffectSlots[];
extern ModelRenderDesc D_801B6DCC;
extern MATRIX D_801B6DDC;
extern u_long D_801B0CD0[];
extern void* D_801D6DFC;
extern u8 D_801B6DFC[2][MAGIC_PAGE_SIZE];
extern EffectModel D_801B5148;

void func_801B0C38(s32 targetMask, s32 callbackArg);
void func_801B0A8C(s32 target, s32 callbackArg);
void func_801B0B2C(void);
void func_801B06C4(void);

EffectModel* func_801B0020(s32 targetMask, s32 callbackArg) {
    func_801B0C38(targetMask, callbackArg);
    return &D_801B5148;
}

MATRIX* BattleSetMatrixPosition(SVECTOR* pos, s32 depthBias, MATRIX* m);

extern u8 D_801B6D98[4];
extern u16 D_801B6D9C;
extern VECTOR D_801B6DA0;

void func_801B0048(void) {
    BarrierData* slot;
    MATRIX* scratch;
    s32 frame;
    s8 fade;
    u16* frameSlot;

    scratch = (MATRIX*)0x1F800000;
    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = slot->AnimationFrame;
    if (frame < 5) {
        *(s32*)D_801B6D98 = 0x2E808080;
    } else if (frame - 5 < 5) {
        frame -= 5;
        D_801B6D98[3] = 0x2E;
        fade = (-(frame << 7) / 5) - 0x80;
        D_801B6D98[2] = fade;
        D_801B6D98[1] = fade;
        D_801B6D98[0] = fade;
    } else {
        slot->StartFrame = -1;
        return;
    }

    RotMatrixYXZ((SVECTOR*)&slot->Pos.vz, scratch);
    ScaleMatrix(scratch, &D_801B6DA0);
    BattleSetMatrixPosition((SVECTOR*)&slot->TargetIndex, slot->Rot.vz, scratch);
    SetRotMatrix(scratch);
    SetTransMatrix(scratch);
    frameSlot = &D_801B6D9C;
    *frameSlot = (u16)slot->StartFrame;
    D_801D6DFC = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801D6DFC);
    if (D_80062D98 == 0) {
        slot->AnimationFrame += 1;
    }
}

void func_801B01B0(void) {
    BarrierData* barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    SpriteRenderDesc* desc = &D_801B6DB0;
    SpriteAnim* frames = &D_801B5080;
    s16 nextFrame;

    if (barrier->StartFrame == 0) {
        frames = &D_801B4FB8;
    }
    desc->frames = frames;
    desc->frameIndex = (u16)barrier->AnimationFrame;
    BattleSetBillboardMatrix((SVECTOR*)&barrier->TargetIndex, 0x1800, (s32)barrier->Rot.vz);
    D_801D6DFC = func_800D4D90(desc, g_cDb->unk70, 0xC, D_801D6DFC);
    if (D_80062D98 == 0) {
        barrier->unk6 = (u16)barrier->unk6 + (u16)barrier->Pos.pad;
        nextFrame = (u16)barrier->AnimationFrame + 1;
        barrier->AnimationFrame = nextFrame;
        if (nextFrame >= (s32)*(u8*)&D_801B4FB8.frameCount) {
            barrier->StartFrame = -1;
        }
    }
}

extern MATRIX D_801B0000;
extern s16 D_801B6DC6;

void func_801B02A8(void) {
    MATRIX matrix;
    BarrierData* barrier;
    s16* frameSlot;
    s32 animFrame;
    u16 scale;
    u16 nextFrame;

    matrix = D_801B0000;
    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = &D_801B6DC6;
    animFrame = barrier->AnimationFrame;
    *frameSlot = animFrame << 9;
    scale = barrier->Rot.pad;
    matrix.m[2][2] = scale;
    matrix.m[1][1] = scale;
    matrix.m[0][0] = scale;
    matrix.t[0] = barrier->TargetIndex;
    matrix.t[1] = barrier->unk6;
    matrix.t[2] = barrier->Pos.vx;
    CompMatrix(&g_BattleWorldView.m, &matrix, (MATRIX*)0x1F800000);
    SetRotMatrix((MATRIX*)0x1F800000);
    SetTransMatrix((MATRIX*)0x1F800000);
    SetFarColor(0, 0, 0);
    D_801D6DFC = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), g_cDb->unk70, 0xC, D_801D6DFC);
    if (D_80062D98 == 0) {
        nextFrame = (u16)barrier->AnimationFrame + 1;
        barrier->AnimationFrame = nextFrame;
        if ((s16)nextFrame >= 8) {
            barrier->StartFrame = -1;
        }
    }
}

void func_801B02A8(void);

void func_801B0404(void) {
    BarrierData* barrier;
    BarrierData* spawn;
    s16 nextFrame;
    s32 angle;
    s32 phase;
    s32 i;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        i = 0;
        do {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B02A8)];
            phase = ((barrier->AnimationFrame * 2) + i) << 0xB;
            spawn->TargetIndex = (s16)(u16)barrier->TargetIndex;
            i += 1;
            angle = phase / 30;
            spawn->unk6 = (s16)-((s32)((0x1000 - rcos(angle)) * 0x1F4) >> 0xC);
            spawn->Pos.vx = (s16)(u16)barrier->Pos.vx;
            spawn->Rot.pad = (s16)((u32)(rsin(angle) * 3) >> 4);
        } while (i < 2);
        nextFrame = (u16)barrier->AnimationFrame + 1;
        barrier->AnimationFrame = nextFrame;
        if (nextFrame >= 0xF) {
            barrier->StartFrame = -1;
        }
    }
}

void func_801B0540(void) {
    BarrierData* barrier;
    MATRIX* scratch;
    MATRIX* modelMatrix;
    s32 frame;
    s16 scale;

    scratch = (MATRIX*)0x1F800000;
    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = barrier->AnimationFrame;
    if (frame < 5) {
        D_801B6DCC.color = 0;
    } else if (frame - 5 < 10) {
        D_801B6DCC.color = ((frame - 5) << 12) / 10;
    } else {
        barrier->StartFrame = -1;
        return;
    }

    scale = (barrier->AnimationFrame << 12) / 15;
    modelMatrix = &D_801B6DDC;
    modelMatrix->m[0][0] = modelMatrix->m[1][1] = modelMatrix->m[2][2] = scale;
    D_801B6DDC.t[0] = barrier->TargetIndex;
    D_801B6DDC.t[2] = barrier->Pos.vx;
    CompMatrix(&g_BattleWorldView.m, modelMatrix, scratch);
    SetRotMatrix(scratch);
    SetTransMatrix(scratch);
    SetFarColor(0, 0, 0);
    D_801D6DFC = func_800D29D4(&D_801B6DCC, g_cDb->unk70, 0xC, D_801D6DFC);
    if (D_80062D98 == 0) {
        barrier->AnimationFrame += 1;
    }
}

void func_801B01B0(void);
void func_800D5138(s32 divisor);
void BattleFixedPointRampReconfigure(s32 divisor);

void func_801B06C4(void) {
    BrandData* effect;
    BrandData* spawn;
    s32 angle;
    s32 i;

    effect = (BrandData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 55) {
            spawn = (BrandData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0048)];
            spawn->u.StartFrame = 0;
            spawn->Pos.vx = effect->Pos.vx;
            spawn->Pos.vy = 0;
            spawn->Pos.vz = effect->Pos.vz;
            spawn->Velocity.vx = 0;
            spawn->Velocity.vy = 0;
            spawn->Velocity.vz = -0x100;
            spawn->DepthBias = effect->DepthBias;
            func_800D5138(1);
        }
        if (effect->AnimationFrame == 56) {
            BattleFixedPointRampReconfigure(1);
        }
        if (effect->AnimationFrame == 57) {
            spawn = (BrandData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0048)];
            spawn->u.StartFrame = 0;
            spawn->Pos.vx = effect->Pos.vx;
            spawn->Pos.vy = 0;
            spawn->Pos.vz = effect->Pos.vz;
            spawn->Velocity.vx = 0;
            spawn->Velocity.vy = 0;
            spawn->Velocity.vz = 0x100;
            spawn->DepthBias = effect->DepthBias;
            func_800D5138(1);
        }
        if (effect->AnimationFrame == 58) {
            BattleFixedPointRampReconfigure(1);
        }
        if (effect->AnimationFrame == 59) {
            spawn = (BrandData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0048)];
            spawn->u.StartFrame = 1;
            spawn->Pos.vx = effect->Pos.vx;
            spawn->Pos.vy = 0;
            spawn->Pos.vz = effect->Pos.vz;
            spawn->Velocity.vx = 0;
            spawn->Velocity.vy = 0;
            spawn->Velocity.vz = 0;
            spawn->DepthBias = effect->DepthBias;
            func_800D5138(1);
        }
        if (effect->AnimationFrame == 60) {
            BattleFixedPointRampReconfigure(1);
        }
        if ((u32)((u16)effect->AnimationFrame - 65) < 5) {
            for (i = 0; i < 3; i++) {
                spawn = (BrandData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B01B0)];
                spawn->u.StartFrame = rand() & 1;
                angle = rand() & 0xFFF;
                spawn->Pos.vx = effect->Pos.vx + ((rsin(angle) * 400) >> 12);
                spawn->Pos.vy = -(rand() % 1000);
                spawn->Pos.vz = effect->Pos.vz + ((rcos(angle) * 400) >> 12);
                spawn->Velocity.vy = -(rand() % 50 + 50);
                spawn->DepthBias = 0;
            }
        }
        if (effect->AnimationFrame == 75) {
            spawn = (BrandData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0404)];
            spawn->Pos = effect->Pos;
        }
        if (effect->AnimationFrame == 75) {
            spawn = (BrandData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0540)];
            spawn->Pos.vx = effect->Pos.vx;
            spawn->Pos.vz = effect->Pos.vz;
        }
        if (effect->AnimationFrame == 85) {
            func_800D5774(effect->u.TargetIndex);
        }
        if (effect->AnimationFrame == 85) {
            effect->u.StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0A8C(s32 target, s32 callbackArg) {
    BrandData* effect;

    effect = (BrandData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B06C4)];
    effect->u.TargetIndex = target;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->DepthBias = -g_BattleModels[target].collisionRadius;
}

void func_801B0B2C(void) {
    BrandData* effect;

    effect = (BrandData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 55) {
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->Pos), 0x13A);
        } else if (effect->AnimationFrame == 75) {
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->Pos), 0x174);
            effect->u.StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B0BD8(void) {
    BarrierData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D6DFC = D_801B6DFC[barrier->AnimationFrame];
    barrier->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        barrier->StartFrame = -1;
    }
}

void func_801B0C38(s32 targetMask, s32 callbackArg) {
    BrandData* effect;

    BattleSetLoadTimToVram(D_801B0CD0, 0, 0, 0);
    BattleEffectRegister(func_801B0BD8);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B0A8C);
    effect = (BrandData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0B2C)];
    BattleEntityGetCenter(targetMask, &effect->Pos);
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/brand", D_801B0000);
