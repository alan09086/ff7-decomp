//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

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
extern s16 D_801C18DC;
extern SVECTOR g_BattleCameraTarget;
void* func_800C4FC8(s32 r, s32 g, s32 b);

extern SVECTOR D_801C18C4;
extern s16 D_801C18D6[1];
void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* matrix);

extern s16 D_801C18A6[3];
extern VECTOR D_801C18E0;

void func_801B09B0(void);
extern SVECTOR D_801D98F4;

extern u_long D_801B1100[];
void func_801B0FD0(s32 targetMask, s32 callbackArg);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern s32 D_801C17C4;
extern u16 D_801C18B4[2];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[0x1C];
} ScopeData;
extern u8 D_801C18F0[2][0xC000];
extern void* D_801D98F0;
extern ScopeData g_BattleEffectSlots[];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0xA];
    /* 0x16 */ s16 SpriteIndex;
    /* 0x18 */ char pad18[8];
} SeijaSpriteData;
extern SpriteRenderDesc D_801C1888;
extern SpriteAnim* D_801C1894[];
extern void* D_80163C74;
extern JinraiData g_BattleDetachedSlots[];
extern s16 g_BattleDetachedCursor;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Rotation;
    /* 0x16 */ union {
        s16 FrameIndex;
        s16 RotationY;
    } u;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} Jibaku2ParticleData;
typedef struct {
    CVECTOR color;
    u16 frameIndex;
    s16 clutBias;
} SpriteRenderState;
extern SpriteRenderState D_801C18BC;

void func_801B1094(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B1094(targetMask, callbackArg); }

static void func_801B0020(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D98F0 = D_801C18F0[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    SeijaSpriteData* effect;

    effect = (SeijaSpriteData*)&g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801C1888.frames = D_801C1894[effect->SpriteIndex];
    D_801C1888.frameIndex = effect->AnimationFrame;
    D_80163C74 = func_800D4D90(&D_801C1888, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801C1894[effect->SpriteIndex]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0180(void) {
    SVECTOR rot;
    MATRIX view;
    MATRIX matrix;
    Hari1000Data* effect;
    ModelRenderDesc* desc;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = effect->AnimationFrame << 6;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &matrix);
    D_801C18E0.vx = D_801C18E0.vz = (effect->AnimationFrame << 8) + 0x3000;
    D_801C18E0.vy = (effect->AnimationFrame << 8) + 0x2000;
    ScaleMatrix(&matrix, &D_801C18E0);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    fade = 0x80 - (effect->AnimationFrame << 2);
    D_801C18A6[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801C18A6 - 10);
    D_801D98F0 = func_800D29D4(desc, g_cDb->unk70, 12, D_801D98F0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B02DC(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801C18B4[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801C18B4 - 8);
    D_801D98F0 = func_800D4D90(desc, g_cDb->unk70, 12, D_801D98F0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801C17C4) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0394(void) {
    MATRIX rotation;
    MATRIX matrix;
    SVECTOR rot;
    s32 flag;
    Jibaku2ParticleData* effect;
    SpriteRenderDesc* desc;
    s16 brightness;
    s16 i;

    effect = (Jibaku2ParticleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    brightness = 8;
    if (effect->AnimationFrame >= 7) {
        brightness = 15 - effect->AnimationFrame;
    }
    rot.vx = rot.vy = 0;
    rot.vz = effect->Rotation;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = effect->u.FrameIndex < 4 ? 0x1400 : 0x2000;
    RotMatrixYXZ(&rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801C18BC.frameIndex = effect->u.FrameIndex;
    D_801C18BC.color.cd = brightness == 8 ? 0x2C : 0x2E;
    D_801C18BC.color.r = D_801C18BC.color.g = D_801C18BC.color.b = brightness << 4;
    desc = (SpriteRenderDesc*)((u8*)&D_801C18BC - 4);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        if (effect->Pos.vy > 0) {
            effect->Pos.vy = 0;
            effect->Velocity.vy *= -1;
        }
        effect->Velocity.vy += 20;
        effect->Rotation += 0x200;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 15) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B05C4(void) {
    MATRIX direction;
    MATRIX rotation;
    MATRIX view;
    SVECTOR delta;
    VECTOR scale;
    Hari1000Data* effect;
    ModelRenderDesc* desc;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    delta.vx = effect->Velocity.vx - D_801D98F4.vx;
    delta.vy = 0;
    delta.vz = effect->Velocity.vz - D_801D98F4.vz;
    BattleMatrixFromDirection(&delta, &direction);
    RotMatrixYXZ(&D_801C18C4, &rotation);
    MulMatrix0(&direction, &rotation, &rotation);
    scale.vx = scale.vy = scale.vz = effect->DepthBias * 384 + 0xE00;
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = effect->Velocity.vx;
    rotation.t[1] = 0;
    rotation.t[2] = effect->Velocity.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    D_801C18D6[0] = 0x60 - effect->AnimationFrame * 24;
    desc = (ModelRenderDesc*)((u8*)D_801C18D6 - 10);
    D_801D98F0 = func_800D29D4(desc, g_cDb->unk70, 12, D_801D98F0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 4) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0748(void) {
    Hari1000Data* effect;
    Hari1000Data* particle;
    s16 angle;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        particle = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B05C4)];
        particle->Velocity.vx = effect->Pos.vx;
        particle->Velocity.vz = effect->Pos.vz;
        particle->Velocity.vy = 0;
        particle->DepthBias = effect->AnimationFrame;
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vz += effect->Velocity.vz;
        particle = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0394)];
        particle->Pos.vx = effect->Pos.vx;
        particle->Pos.vz = effect->Pos.vz;
        particle->Pos.vy = 0;
        angle = rand() % 0x1000;
        particle->Velocity.vx = (rcos(angle) * 100) >> 12;
        particle->Velocity.vz = (rsin(angle) * 100) >> 12;
        particle->Velocity.vy = -rand() % 200 - 100;
        particle->DepthBias = rand() % 16 + 4;
        particle = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B02DC)];
        particle->Pos.vx = effect->Pos.vx + rand() % 600 - 300;
        particle->Pos.vz = effect->Pos.vz + rand() % 600 - 300;
        particle->Pos.vy = 0;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 12) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B09B0(void) {
    char pad[0x30]; // Original stack reservation.
    s16 angle;
    s16 i;
    Hari1000Data* particle;
    JinraiData* effect;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    D_80163C74 = func_800C4FC8(D_801C18DC, 0, 0);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 16) {
            D_801C18DC += 4;
        }
        if (effect->AnimationFrame >= 15) {
            D_801C18DC -= 4;
        }
        if (effect->AnimationFrame == 0) {
            particle = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0748)];
            particle->Pos.vx = D_801D98F4.vx;
            particle->Pos.vy = 0;
            particle->Pos.vz = D_801D98F4.vz;
            particle->Velocity.vx = (effect->Pos.vx - D_801D98F4.vx) / 10;
            particle->Velocity.vz = (effect->Pos.vz - D_801D98F4.vz) / 10;
            particle->Velocity.vy = 0;
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0x173;
            AkaoExec();
        }
        if (effect->AnimationFrame == 10) {
            for (i = 0; i < 8; i++) {
                particle = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0394)];
                particle->Pos.vx = effect->Pos.vx + rand() % 400 - 200;
                particle->Pos.vz = effect->Pos.vz + rand() % 400 - 200;
                particle->Pos.vy = 0;
                angle = rand() % 4096;
                particle->Velocity.vx = (u32)(rcos(angle) * 25) >> 10;
                particle->Velocity.vz = (u32)(rsin(angle) * 25) >> 10;
                particle->Velocity.vy = -rand() % 200 - 100;
                particle->DepthBias = rand() % 20;
            }
            particle = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0180)];
            particle->Pos.vx = effect->Pos.vx;
            particle->Pos.vy = 0;
            particle->Pos.vz = effect->Pos.vz;
            g_AkaoCmd.opcode = 0x29;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 250;
            AkaoExec();
        }
        if ((u16)effect->AnimationFrame - 7U < 7) {
            particle = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B008C)];
            particle->Pos.vx = effect->Pos.vx + rand() % 1200 - 600;
            particle->Pos.vy = effect->Pos.vy + rand() % 1200 - 600;
            particle->Pos.vz = effect->Pos.vz + rand() % 1200 - 600;
            particle->DepthBias = 0;
            particle = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B008C)];
            particle->Pos.vx = effect->Pos.vx + rand() % 1600 - 800;
            particle->Pos.vy = effect->Pos.vy + rand() % 1600 - 800;
            particle->Pos.vz = effect->Pos.vz + rand() % 1600 - 800;
            particle->DepthBias = 1;
            g_BattleCameraTarget.vy += 32 - ((s16)(effect->AnimationFrame % 2) * 64);
        }
        if (effect->AnimationFrame == 12) {
            func_800D5774(effect->TargetIndex);
        }
        if (++effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0FD0(s32 target, s32 callbackArg) {
    JinraiData* effect;

    effect = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B09B0)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &D_801D98F4);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B1094(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B1100, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0FD0);
}
