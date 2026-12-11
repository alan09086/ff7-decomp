//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

static void func_801B0854(void);
extern u16 D_801031EA;
extern SVECTOR D_801D54D0;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern s32 D_801BD3C4;
extern u16 D_801BD4A4[2];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[0x1C];
} ScopeData; // size:0x20

extern u8 D_801BD4CC[2][0xC000];
extern void* D_801D54CC;
extern ScopeData g_BattleEffectSlots[];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0xA];
    /* 0x16 */ s16 SpriteIndex;
    /* 0x18 */ char pad18[8];
} SeijaSpriteData;
extern void* D_80163C74;
extern SpriteRenderDesc D_801BD488;
extern SpriteAnim* D_801BD494[];
extern s16 g_BattleDetachedCursor;
extern JinraiData g_BattleDetachedSlots[];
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
extern SpriteRenderState D_801BD4AC;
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
void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* matrix);
extern SVECTOR D_801BD4B4;
extern s16 D_801BD4C6[1];
static void func_801B0468(void);

void func_801B0E5C(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0E5C(targetMask, callbackArg); }

static void func_801B0020(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D54CC = D_801BD4CC[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    SeijaSpriteData* effect;

    effect = (SeijaSpriteData*)&g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801BD488.frames = D_801BD494[effect->SpriteIndex];
    D_801BD488.frameIndex = effect->AnimationFrame;
    D_80163C74 = func_800D4D90(&D_801BD488, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801BD494[effect->SpriteIndex]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0180(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801BD4A4[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801BD4A4 - 8);
    D_801D54CC = func_800D4D90(desc, g_cDb->unk70, 12, D_801D54CC);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801BD3C4) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0238(void) {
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
    D_801BD4AC.frameIndex = effect->u.FrameIndex;
    D_801BD4AC.color.cd = brightness == 8 ? 0x2C : 0x2E;
    D_801BD4AC.color.r = D_801BD4AC.color.g = D_801BD4AC.color.b = brightness << 4;
    desc = (SpriteRenderDesc*)((u8*)&D_801BD4AC - 4);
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

static void func_801B0468(void) {
    MATRIX direction;
    MATRIX rotation;
    MATRIX view;
    SVECTOR delta;
    VECTOR scale;
    Hari1000Data* effect;
    ModelRenderDesc* desc;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    delta.vx = effect->Velocity.vx - D_801D54D0.vx;
    delta.vy = 0;
    delta.vz = effect->Velocity.vz - D_801D54D0.vz;
    BattleMatrixFromDirection(&delta, &direction);
    RotMatrixYXZ(&D_801BD4B4, &rotation);
    MulMatrix0(&direction, &rotation, &rotation);
    scale.vx = scale.vy = scale.vz = effect->DepthBias * 384 + 0xE00;
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = effect->Velocity.vx;
    rotation.t[1] = 0;
    rotation.t[2] = effect->Velocity.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    D_801BD4C6[0] = 0x60 - effect->AnimationFrame * 24;
    desc = (ModelRenderDesc*)((u8*)D_801BD4C6 - 10);
    D_801D54CC = func_800D29D4(desc, g_cDb->unk70, 12, D_801D54CC);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 4) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B05EC(void) {
    Hari1000Data* effect;
    Hari1000Data* particle;
    s16 angle;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        particle = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0468)];
        particle->Velocity.vx = effect->Pos.vx;
        particle->Velocity.vz = effect->Pos.vz;
        particle->Velocity.vy = 0;
        particle->DepthBias = effect->AnimationFrame;
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vz += effect->Velocity.vz;
        particle = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0238)];
        particle->Pos.vx = effect->Pos.vx;
        particle->Pos.vz = effect->Pos.vz;
        particle->Pos.vy = 0;
        angle = rand() % 0x1000;
        particle->Velocity.vx = (rcos(angle) * 100) >> 12;
        particle->Velocity.vz = (rsin(angle) * 100) >> 12;
        particle->Velocity.vy = -rand() % 200 - 100;
        particle->DepthBias = rand() % 16 + 4;
        particle = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0180)];
        particle->Pos.vx = effect->Pos.vx + rand() % 600 - 300;
        particle->Pos.vz = effect->Pos.vz + rand() % 600 - 300;
        particle->Pos.vy = 0;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 12) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0854(void) {
    SVECTOR scratch[6]; // Original stack reservation.
    JinraiData* effect;
    Hari1000Data* particle;
    s16 i;
    s16 angle;
    u16* camera;
    s32 offset;
    u16 cameraHeight;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            particle = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B05EC)];
            particle->Pos.vx = D_801D54D0.vx;
            particle->Pos.vy = 0;
            particle->Pos.vz = D_801D54D0.vz;
            particle->Velocity.vx = (effect->Pos.vx - D_801D54D0.vx) / 10;
            particle->Velocity.vz = (effect->Pos.vz - D_801D54D0.vz) / 10;
            particle->Velocity.vy = 0;
        }
        if (effect->AnimationFrame == 10) {
            for (i = 0; i < 8; i++) {
                particle = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0238)];
                particle->Pos.vx = effect->Pos.vx + rand() % 400 - 200;
                particle->Pos.vz = effect->Pos.vz + rand() % 400 - 200;
                particle->Pos.vy = 0;
                angle = rand() % 0x1000;
                particle->Velocity.vx = (rcos(angle) * 100) >> 12;
                particle->Velocity.vz = (rsin(angle) * 100) >> 12;
                particle->Velocity.vy = -rand() % 200 - 100;
                particle->DepthBias = rand() % 20;
            }
            g_AkaoCmd.opcode = 0x29;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0x14;
            AkaoExec();
        }
        if ((u32)((u16)effect->AnimationFrame - 7) < 7) {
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
            camera = &D_801031EA;
            cameraHeight = *camera + 32;
            offset = (s16)(effect->AnimationFrame % 2) * 64;
            *camera = cameraHeight - offset;
        }
        if (effect->AnimationFrame == 12) {
            func_800D5774(effect->TargetIndex);
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 35) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0D98(s32 target, s32 callbackArg) {
    JinraiData* effect;

    effect = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0854)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &D_801D54D0);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

extern u_long D_801B0EF4[];

void func_801B0E5C(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B0EF4, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0D98);
    g_AkaoCmd.opcode = 0x28;
    g_AkaoCmd.params[0] = 0x40;
    g_AkaoCmd.params[1] = 0x173;
    AkaoExec();
}
