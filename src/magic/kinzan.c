//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    MATRIX rotMatrix;
    MATRIX matrix;
} KinzanTransform;

extern SpriteRenderDesc D_801B109C;

extern u_long D_801B06F4[];
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B02B0(void);
void func_801B05B4(s32 target, s32 callbackArg);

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
} Hari1000Data; // size:0x20

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[8];
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[4];
    /* 0x18 */ s16 TargetIndex;
    /* 0x1A */ char pad1A[6];
} ChikasuiTargetData; // size:0x20

extern u8 D_801B10B4[2][0xC000];
extern void* D_801C90B4;
extern SVECTOR D_801B10AC;
extern Hari1000Data g_BattleEffectSlots[];
extern s16 D_801B10A8;
extern void* D_80163C74;
void func_801B008C(void);
void* func_800C4FC8(s16 r, s16 g, s16 b);

void func_801B0678(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0678(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801C90B4 = D_801B10B4[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B008C(void) {
    KinzanTransform transform;
    SVECTOR angles;
    Hari1000Data* effect;
    int flag;
    s16 i;
    s16 fade;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 3; i++) {
        transform.matrix.m[2][i] = 0;
        transform.matrix.m[1][i] = 0;
        transform.matrix.m[0][i] = 0;
    }
    fade = 8;
    if (effect->AnimationFrame >= 0x16) {
        fade = 0x1E - effect->AnimationFrame;
    }
    angles.vx = (u16)effect->Scale;
    angles.vy = (s16)((s32)((u16)effect->Scale << 0x10) >> 0x11);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)transform.matrix.t, &flag);
    transform.matrix.m[2][2] = 0x1000;
    transform.matrix.m[1][1] = 0x1000;
    transform.matrix.m[0][0] = 0x1000;
    RotMatrixYXZ(&angles, &transform.rotMatrix);
    MulMatrix(&transform.matrix, &transform.rotMatrix);
    SetRotMatrix(&transform.matrix);
    SetTransMatrix(&transform.matrix);
    animFrame = effect->DepthBias;
    D_801B109C.color.b = fade << 4;
    D_801B109C.color.g = fade << 4;
    D_801B109C.color.r = fade << 4;
    D_801B109C.frameIndex = (u16)animFrame;
    if (fade == 8) {
        D_801B109C.color.cd = 0x2C;
    } else {
        D_801B109C.color.cd = 0x2E;
    }
    D_801C90B4 = func_800D4D90(&D_801B109C, (u32**)g_cDb->unk70, 0xC, D_801C90B4);
    if (D_80062D98 == 0) {
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Velocity.vz;
        if (effect->Pos.vy > 0) {
            effect->Pos.vy = 0;
            effect->Velocity.vy *= -1;
        }
        effect->Velocity.vy = (u16)effect->Velocity.vy + 0x14;
        effect->Scale = (u16)effect->Scale + 0x100;
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B02B0(void) {
    ChikasuiTargetData* effect;
    Hari1000Data* particle;
    s16 phase;
    s16 brightness;
    s16 angle;
    s16 radius;
    s16 i;
    s16 frame;

    effect = (ChikasuiTargetData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    phase = effect->AnimationFrame % 2;
    brightness = (D_801B10A8 * (phase + 3)) >> 2;
    D_80163C74 = func_800C4FC8(brightness, brightness, brightness >> 1);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 16) {
            D_801B10A8 += 4;
        }
        if (effect->AnimationFrame >= 55) {
            D_801B10A8 -= 4;
        }
        if (effect->AnimationFrame < 38) {
            for (i = 0; i < 3; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                particle->Pos.vx = D_801B10AC.vx;
                particle->Pos.vy = D_801B10AC.vy;
                particle->Pos.vz = D_801B10AC.vz;
                angle = rand() % 4096;
                radius = rand() % 200;
                particle->Velocity.vx = (rsin(angle) * radius) >> 12;
                particle->Velocity.vz = (rcos(angle) * radius) >> 12;
                particle->Velocity.vy = -200 - rand() % 200;
                particle->DepthBias = rand() % 4;
                particle->Scale = rand() % 4096;
            }
        }
        if (effect->AnimationFrame == 60) {
            func_800D5774(effect->TargetIndex);
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 70) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B05B4(s32 target, s32 callbackArg) {
    ChikasuiTargetData* effect;

    effect = (ChikasuiTargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B02B0)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &D_801B10AC);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B0678(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B06F4, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B05B4);
    func_800BBA84(0x11E, callbackArg, 0x40);
}
