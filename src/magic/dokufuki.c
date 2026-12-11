//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

void BattleAddDrawModePrim(u_long* ot, u16 tpage);
extern s32 D_801C8AA4;
extern SpriteRenderDesc D_801C8E7C;
extern SpriteAnim* D_801C8E88[];
extern u16 D_801C8E98;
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
extern u8 D_801C8E9C[2][0xC000];
extern void* D_801E0E9C;
extern Hari1000Data g_BattleEffectSlots[];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData;
void func_801B006C(void);

static void func_801B0000(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E0E9C = D_801C8E9C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B006C(void) {
    Hari1000Data* effect;
    SVECTOR* pos;
    MATRIX* matrix;
    SpriteRenderDesc* desc;
    u16* frameSlot;
    s32 value;
    s32 depth;
    u16 frameIndex;

    value = 0x3000;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    pos = &effect->Pos;
    if (effect->Rotation == 0) {
        value = 0x2000;
    }
    matrix = BattleSetBillboardMatrix(pos, value, 0);
    frameSlot = &D_801C8E7C.frameIndex;
    *frameSlot = effect->AnimationFrame;
    value = 0x60;
    if (effect->Rotation == 4) {
        value = 0x40;
    }
    D_801C8E7C.color.b = value;
    D_801C8E7C.color.g = value;
    D_801C8E7C.color.r = value;
    desc = &D_801C8E7C;
    desc->frames = D_801C8E88[effect->Rotation];
    if (effect->Rotation == 0) {
        depth = matrix->t[2];
        if (depth > 0) {
            BattleAddDrawModePrim((u_long*)OT_LINK(g_cDb->unk70[depth >> 4]), 0x20);
        }
    }
    // Identical draw arms preserve the original descriptor scheduling.
    if (desc != NULL) {
        D_801E0E9C = func_800D4D90(&D_801C8E7C, g_cDb->unk70, 0xC, D_801E0E9C);
    } else {
        D_801E0E9C = func_800D4D90(&D_801C8E7C, g_cDb->unk70, 0xC, D_801E0E9C);
    }
    if (D_80062D98 == 0) {
        frameIndex = effect->AnimationFrame + 1;
        effect->AnimationFrame = frameIndex;
        if ((s16)frameIndex == D_801C8E88[effect->Rotation]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B01E8(void) {
    VECTOR scale; // Initialized by the original code, but never passed to the billboard helper.
    Hari1000Data* effect;
    MATRIX* matrix;
    u16* rotationSlot;
    s32 depth;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale.vx = effect->unk18;
    scale.vy = scale.vz = 0x4000;
    matrix = BattleSetBillboardMatrix(&effect->Pos, 0x1800, 0);
    rotationSlot = &D_801C8E98;
    *rotationSlot = (u16)effect->Rotation;
    depth = matrix->t[2];
    if (depth > 0) {
        BattleAddDrawModePrim((u_long*)OT_LINK(g_cDb->unk70[depth >> 4]), 0x20);
        D_801E0E9C = func_800D4D90((SpriteRenderDesc*)((u8*)rotationSlot - 8), g_cDb->unk70, 0xC, D_801E0E9C);
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        frame = ++effect->AnimationFrame;
        if ((frame >> 1) == D_801C8AA4) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B01E8(void);

static void func_801B031C(void) {
    SVECTOR rotation;
    SVECTOR velocity;
    MATRIX matrix;
    Hari1000Data* effect;
    Hari1000Data* particle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B01E8)];
        particle->Pos.vx = effect->Pos.vx;
        particle->Pos.vy = effect->Pos.vy;
        particle->Pos.vz = effect->Pos.vz;
        particle->Rotation = effect->AnimationFrame >> 1;
        velocity.vx = 0;
        velocity.vy = 0;
        velocity.vz = effect->unk18;
        rotation.vx = 0;
        rotation.vy = -rsin(effect->AnimationFrame * 136) / 16;
        rotation.vz = 0x200;
        RotMatrixZYX(&rotation, &matrix);
        RotMatrixY(effect->Scale, &matrix);
        ApplyMatrixSV(&matrix, &velocity, &particle->Velocity);
        if (++effect->AnimationFrame == 32) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0454(void) {
    SVECTOR rotation;
    SVECTOR delta;
    MATRIX matrix;
    Hari1000TargetData* effect;
    Hari1000Data* particle;
    s16 angle;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B031C)];
            particle->Scale = ratan2(effect->Pos.vx - effect->SourcePos.vx, effect->Pos.vz - effect->SourcePos.vz);
            particle->Pos.vx = effect->SourcePos.vx;
            particle->Pos.vy = effect->SourcePos.vy;
            particle->Pos.vz = effect->SourcePos.vz;
            delta.vx = effect->Pos.vx - particle->Pos.vx;
            delta.vz = effect->Pos.vz - particle->Pos.vz;
            particle->unk18 = SquareRoot0(delta.vx * delta.vx + delta.vz * delta.vz) / 24;
        }
        if (effect->AnimationFrame == 50) {
            func_800D5774(effect->TargetIndex);
            g_AkaoCmd.opcode = 0x29;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0x95;
            AkaoExec();
        }
        frame = effect->AnimationFrame;
        if ((u32)((u16)frame - 41) < 7) {
            angle = frame * 512 - 21504;
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B006C)];
            BattleGetPartPosition(
                effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &particle->Pos);
            particle->Pos.vx += (rcos(angle) * 800) >> 12;
            particle->Pos.vy += (rsin(angle) * 800) >> 12;
            particle->Rotation = 1;
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B006C)];
            BattleGetPartPosition(
                effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &particle->Pos);
            particle->Pos.vx += -300 + rand() % 600;
            particle->Pos.vy += -300 + rand() % 600;
            particle->Pos.vz += -300 + rand() % 600;
            particle->Rotation = 0;
        }
        if (++effect->AnimationFrame == 60) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0454(void);
extern s16 D_801C8E78;

void func_801B07F8(s32 targetMask, s32 callbackArg) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0454)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[D_801C8E78], &effect->Pos);
    BattleGetPartPosition(targetMask, g_BattleModels[targetMask].boneIndices[0], &effect->Velocity);
    effect->FrameIndex = targetMask;
}

void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B07F8(s32 targetMask, s32 callbackArg);
extern u_long D_801B0A20[];

void func_801B08C4(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0000);
    BattleSetLoadTimToVram(D_801B0A20, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B07F8);
    func_800BBA84(0x6B, callbackArg, 0);
    g_AkaoCmd.opcode = 0x28;
    g_AkaoCmd.params[0] = 0x40;
    g_AkaoCmd.params[1] = 0xB2;
    AkaoExec();
}

void func_801B096C(s32 targetMask, s32 callbackArg) {
    D_801C8E78 = 8;
    BattleEffectRegister(func_801B0000);
    BattleSetLoadTimToVram(D_801B0A20, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B07F8);
    func_800BBA84(0x6B, callbackArg, 0);
    g_AkaoCmd.opcode = 0x28;
    g_AkaoCmd.params[0] = 0x40;
    g_AkaoCmd.params[1] = 0xB2;
    AkaoExec();
}
