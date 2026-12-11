//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0xA];
    /* 0x16 */ s16 SpriteIndex;
    /* 0x18 */ char pad18[8];
} SeijaSpriteData;
extern SpriteRenderDesc D_801D2174;
extern SpriteAnim* D_801D2180[];

extern s16 D_801D21EA[3];
extern VECTOR D_801D21FC;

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
extern void* D_80163C74;
extern CVECTOR D_801D21AC;
extern s16 g_BattleDetachedCursor;
extern Jibaku2ParticleData g_BattleDetachedSlots[];

typedef struct {
    CVECTOR color;
    u16 frameIndex;
    s16 clutBias;
} SpriteRenderState;
extern SpriteRenderState D_801D2194;

extern SVECTOR D_801D21C0;
extern SVECTOR D_801D21C8;
extern SpriteRenderState D_801D21B8;
extern s16 D_801D21DA;
void BattleMatrixFromDirection(SVECTOR* direction, MATRIX* matrix);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;

void func_801B0D44(void);
extern SVECTOR D_801EA210;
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
extern u8 D_801D220C[2][0xC000];
extern void* D_801EA20C;
extern Hari1000Data g_BattleEffectSlots[];
extern SpriteRenderState D_801D21A0;

void func_801B147C(s32 targetMask, s32 callbackArg);
void func_801B06A8(void);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B147C(targetMask, callbackArg); }

void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EA20C = D_801D220C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        BattleFixedPointRampUpdateInit(0, 10);
        effect->StartFrame = -1;
    }
}

static void func_801B00B0(void) {
    SeijaSpriteData* effect;

    effect = (SeijaSpriteData*)&g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801D2174.frames = D_801D2180[effect->SpriteIndex];
    D_801D2174.frameIndex = effect->AnimationFrame;
    D_80163C74 = func_800D4D90(&D_801D2174, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D2180[effect->SpriteIndex]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B01A4(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;
    s32 frame;
    s32 brightness;
    u16* frameIndex;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame >= 8) {
        frame = 7;
    }
    BattleSetBillboardMatrix(&effect->Pos, (s16)(effect->AnimationFrame * 192 + 0x2000), 0);
    frameIndex = &D_801D2194.frameIndex;
    desc = (SpriteRenderDesc*)((u8*)frameIndex - 8);
    *frameIndex = frame;
    brightness = 0x60 - (effect->AnimationFrame << 2);
    D_801D2194.color.r = D_801D2194.color.g = D_801D2194.color.b = brightness;
    D_801EA20C = func_800D4D90(desc, g_cDb->unk70, 12, D_801EA20C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 24) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B02B8(void) {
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
    D_801D21A0.frameIndex = effect->u.FrameIndex;
    D_801D21A0.color.cd = brightness == 8 ? 0x2C : 0x2E;
    D_801D21A0.color.r = D_801D21A0.color.g = D_801D21A0.color.b = brightness << 4;
    desc = (SpriteRenderDesc*)((u8*)&D_801D21A0 - 4);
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

static void func_801B04E8(void) {
    MATRIX rotation;
    MATRIX matrix;
    SVECTOR rot;
    s32 flag;
    Jibaku2ParticleData* effect;
    SpriteRenderDesc* desc;
    s32 brightness;
    s16 i;

    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    rot.vz = effect->Rotation + 0x400;
    rot.vx = 0;
    rot.vy = effect->u.RotationY;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x6000;
    MulMatrix(&matrix, &g_BattleWorldView.m);
    RotMatrixYXZ(&rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    brightness = -0x80 - (effect->AnimationFrame << 4);
    D_801D21AC.r = D_801D21AC.g = D_801D21AC.b = brightness;
    desc = (SpriteRenderDesc*)((u8*)&D_801D21AC - 4);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 8) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B06A8(void) {
    MATRIX direction;
    MATRIX matrix;
    MATRIX view;
    SVECTOR delta;
    VECTOR scale;
    Hari1000Data* effect;
    SpriteRenderDesc* sprite;
    ModelRenderDesc* model;
    s16 length;
    s32 brightness;
    s16* modelColor;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    delta.vx = effect->Velocity.vx - D_801EA210.vx;
    delta.vy = effect->Velocity.vy - D_801EA210.vy;
    delta.vz = effect->Velocity.vz - D_801EA210.vz;
    length = SquareRoot0(delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz);
    BattleMatrixFromDirection(&delta, &direction);
    RotMatrix(&D_801D21C0, &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    scale.vy = scale.vz = 0x2000;
    scale.vx = (length << 12) / 2000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = D_801EA210.vx;
    matrix.t[1] = D_801EA210.vy;
    matrix.t[2] = D_801EA210.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    brightness = -0x80 - (effect->AnimationFrame << 5);
    D_801D21B8.color.r = D_801D21B8.color.g = D_801D21B8.color.b = brightness;
    D_801D21B8.frameIndex = effect->DepthBias;
    sprite = (SpriteRenderDesc*)((u8*)&D_801D21B8 - 4);
    D_80163C74 = func_800D4D90(sprite, g_cDb->unk70, 12, D_80163C74);
    delta.vx = effect->Velocity.vx - D_801EA210.vx;
    delta.vy = 0;
    delta.vz = effect->Velocity.vz - D_801EA210.vz;
    BattleMatrixFromDirection(&delta, &direction);
    RotMatrixYXZ(&D_801D21C8, &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    scale.vx = scale.vy = scale.vz = 0x1000 - (effect->AnimationFrame << 9);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Velocity.vx;
    matrix.t[1] = 0;
    matrix.t[2] = effect->Velocity.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    modelColor = &D_801D21DA;
    *modelColor = 0x60 - effect->AnimationFrame * 24;
    model = (ModelRenderDesc*)((u8*)modelColor - 10);
    D_801EA20C = func_800D29D4(model, g_cDb->unk70, 12, D_801EA20C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 4) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B09F4(void) {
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
    D_801D21FC.vx = D_801D21FC.vz = (effect->AnimationFrame << 8) + 0x3000;
    D_801D21FC.vy = (effect->AnimationFrame << 8) + 0x2000;
    ScaleMatrix(&matrix, &D_801D21FC);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    fade = 0x80 - (effect->AnimationFrame << 2);
    D_801D21EA[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801D21EA - 10);
    D_801EA20C = func_800D29D4(desc, g_cDb->unk70, 12, D_801EA20C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0B50(void) {
    Hari1000Data* effect;
    Hari1000Data* particle;
    s16 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B06A8)];
        particle->Velocity.vx = effect->Pos.vx;
        particle->Velocity.vz = effect->Pos.vz;
        particle->Velocity.vy = 0;
        particle->DepthBias = effect->AnimationFrame % 4 + 3;
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vz += effect->Velocity.vz;
        if (!(effect->AnimationFrame & 1)) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B02B8)];
            particle->Pos.vx = effect->Pos.vx;
            particle->Pos.vz = effect->Pos.vz;
            particle->Pos.vy = 0;
            angle = rand() % 0x1000;
            particle->Velocity.vx = (u32)(rcos(angle) * 25) >> 10;
            particle->Velocity.vz = (u32)(rsin(angle) * 25) >> 10;
            particle->Velocity.vy = -rand() % 200 - 100;
            particle->DepthBias = rand() % 16 + 4;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0D44(void) {
    SVECTOR velocity;
    SVECTOR rotation;
    MATRIX matrix;
    s32 flag;
    JinraiData* effect;
    Jibaku2ParticleData* child;
    s16 i;
    s16 angle;
    u16 firstX;
    u16 particleX;
    u16 ringX;
    s32 velocityZ;
    s32 phase;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            child = (Jibaku2ParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0B50)];
            firstX = D_801EA210.vx;
            child->Pos.vy = 0;
            child->Pos.vx = firstX;
            child->Pos.vz = D_801EA210.vz;
            child->Velocity.vx = (effect->Pos.vx - D_801EA210.vx) / 10;
            velocityZ = (effect->Pos.vz - D_801EA210.vz) / 10;
            child->Velocity.vy = 0;
            child->Velocity.vz = velocityZ;
        }
        if (effect->AnimationFrame == 10) {
            for (i = 0; i < 12; i++) {
                child = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B04E8)];
                particleX = effect->Pos.vx;
                child->Pos.vy = 0;
                child->Pos.vx = particleX;
                child->Pos.vz = effect->Pos.vz;
                angle = -rand() % 1024;
                child->Rotation = angle;
                velocity.vx = (u32)(rcos(angle) * 5) >> 7;
                velocity.vy = (u32)(rsin(angle) * 5) >> 7;
                velocity.vz = 0;
                rotation.vz = 0;
                rotation.vx = 0;
                child->u.RotationY = rotation.vy = (u32)(i << 16) >> 8;
                RotMatrixYXZ(&rotation, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&velocity, &child->Velocity, &flag);
            }
        }
        i = effect->AnimationFrame;
        if ((u32)((u16)i - 10) < 12 && effect->AnimationFrame % 4 == 0) {
            i = (i - 10) >> 2;
            child = (Jibaku2ParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B09F4)];
            phase = i * 1365;
            ringX = (u16)effect->Pos.vx + ((rsin(phase) * 600) >> 12);
            child->Pos.vy = 0;
            child->Pos.vx = ringX;
            child->Pos.vz = effect->Pos.vz + ((rcos(phase) * 600) >> 12);
        }
        if ((u32)((u16)effect->AnimationFrame - 11) < 3) {
            for (i = 0; i < 2; i++) {
                child = (Jibaku2ParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B01A4)];
                child->Pos.vx = effect->Pos.vx + rand() % 1600 - 800;
                child->Pos.vy = -rand() % 500;
                child->Pos.vz = effect->Pos.vz + rand() % 1600 - 800;
            }
            func_800BBA84(0x7C, effect->TargetIndex, 0);
        }
        if ((u32)((u16)effect->AnimationFrame - 27) < 7) {
            child = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B00B0)];
            child->Pos.vx = effect->Pos.vx + rand() % 1200 - 600;
            child->Pos.vy = effect->Pos.vy + -rand() % 500 - 200;
            child->Pos.vz = effect->Pos.vz + rand() % 1200 - 600;
            child->u.FrameIndex = rand() % 2 + 2;
            child = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B00B0)];
            child->Pos.vx = effect->Pos.vx + rand() % 1200 - 600;
            child->Pos.vy = effect->Pos.vy + -rand() % 500 - 200;
            child->Pos.vz = effect->Pos.vz + rand() % 1200 - 600;
            child->u.FrameIndex = rand() % 2;
        }
        if (effect->AnimationFrame == 30) {
            func_800D5774(effect->TargetIndex);
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 60) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B13B8(s32 target, s32 callbackArg) {
    JinraiData* effect;

    effect = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0D44)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &D_801EA210);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_800BBA84(u16 effectId, s32 callbackArg, s32 flags);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B151C[];

void func_801B147C(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B151C, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B13B8);
    func_800BBA84(0x119, callbackArg, 0);
    D_800F5B72 = 0;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    BattleFixedPointRampUpdateInit(0xC00, 0xA);
}
