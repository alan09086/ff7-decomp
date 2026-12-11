//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData; // size:0x20
void func_801B03DC(void);
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[0x1C];
} ScopeData;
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
extern s32 D_801C0940;
extern SpriteRenderDesc D_801C0D28;
extern SpriteRenderDesc D_801C0D14;
extern SpriteAnim* D_801C0D20[];
extern u8 D_801C0D34[2][0xC000];
extern void* D_801D8D34;
extern ScopeData g_BattleEffectSlots[];
void func_801B01A8(void);

void func_801B0840(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0840(targetMask, callbackArg); }

static void func_801B0020(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D8D34 = D_801C0D34[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B008C(void) {
    Hari1000Data* effect;
    s16 animFrame;
    u8 brightness;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801C0D14.frameIndex = effect->AnimationFrame;
    brightness = effect->Rotation == 4 ? 0x40 : 0x60;
    D_801C0D14.color.r = D_801C0D14.color.g = D_801C0D14.color.b = brightness;
    D_801C0D14.frames = D_801C0D20[effect->Rotation];
    D_801D8D34 = func_800D4D90(&D_801C0D14, (u32**)g_cDb->unk70, 0xC, D_801D8D34);
    if (D_80062D98 == 0) {
        animFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == D_801C0D20[effect->Rotation]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B01A8(void) {
    Hari1000Data* effect;
    u16* frameSlot;
    VECTOR scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale.vx = effect->unk18;
    scale.vy = scale.vz = 0x4000;
    BattleSetBillboardMatrix(&effect->Pos, 0x1800, 0);
    frameSlot = &D_801C0D28.frameIndex;
    *frameSlot = effect->Rotation;
    D_801D8D34 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)g_cDb->unk70, 12, D_801D8D34);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >> 1 == D_801C0940) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B02A4(void) {
    SVECTOR rotation;
    SVECTOR velocity;
    MATRIX matrix;
    Hari1000Data* effect;
    Hari1000Data* particle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B01A8)];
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

void func_801B03DC(void) {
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
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B02A4)];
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
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
            BattleGetPartPosition(
                effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &particle->Pos);
            particle->Pos.vx += (rcos(angle) * 800) >> 12;
            particle->Pos.vy += (rsin(angle) * 800) >> 12;
            particle->Rotation = 1;
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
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

void func_801B0780(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B03DC)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

extern u_long D_801B08DC[];

void func_801B0840(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B08DC, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0780);
    g_AkaoCmd.opcode = 0x28;
    g_AkaoCmd.params[0] = 0x40;
    g_AkaoCmd.params[1] = 0xB2;
    AkaoExec();
    BattleEffectRegister(func_801B0020);
}
