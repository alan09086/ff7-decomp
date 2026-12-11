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

extern SpriteRenderDesc D_801D24DC;
extern SpriteAnim* D_801D24E8[];
extern SpriteRenderState D_801D2514;
extern SpriteRenderState D_801D2508;
extern VECTOR D_801D2538;
extern s16 D_801D2532[3];
extern CVECTOR D_801D2520;
extern Jibaku2ParticleData g_BattleDetachedSlots[];
extern s16 g_BattleDetachedCursor;
extern void* D_80163C74;
extern u8 D_801D2548[2][0xC000];
extern void* D_801EA548;
extern Hari1000Data g_BattleEffectSlots[];
extern u_long D_801B16D8[];

void func_800BBA84(u16 effectId, s32 callbackArg, s32 flags);
void func_801B04C8(void);
void func_801B15B8(s32 targetMask, s32 callbackArg);

void func_801B164C(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B164C(targetMask, callbackArg); }

static void func_801B0020(s16 targetMask, SVECTOR* center) {
    VECTOR sum;
    SVECTOR pos;
    s16 i;
    s16 count;

    count = 0;
    sum.vx = sum.vy = sum.vz = 0;
    for (i = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &pos);
            count++;
            sum.vx += pos.vx;
            sum.vy += pos.vy;
            sum.vz += pos.vz;
        }
    }
    center->vx = sum.vx / count;
    center->vy = sum.vy / count;
    center->vz = sum.vz / count;
}

static void func_801B01CC(s32 base, s16 range, SVECTOR* out) {
    SVECTOR offset;
    SVECTOR rot;
    MATRIX matrix;

    offset.vx = offset.vz = 0;
    offset.vy = base + ((rand() % range) * 2 - range);
    rot.vy = 0;
    rot.vx = rand() % 800 - 400;
    rot.vz = rand() % 800 - 400;
    RotMatrix(&rot, &matrix);
    ApplyMatrixSV(&matrix, &offset, out);
}

static void func_801B02FC(SVECTOR* pos, SVECTOR* rot, s16 scale, s32 depthBias) {
    MATRIX matrix;
    MATRIX rotation;
    VECTOR normal;
    s32 flag;
    s16 i;

    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(pos, (VECTOR*)matrix.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)matrix.t, &normal);
        matrix.t[0] = ((depthBias * normal.vx) >> 12) + matrix.t[0];
        matrix.t[1] = ((depthBias * normal.vy) >> 12) + matrix.t[1];
        matrix.t[2] = ((depthBias * normal.vz) >> 12) + matrix.t[2];
    }
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = scale;
    RotMatrixYXZ(rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
}

static void func_801B045C(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EA548 = D_801D2548[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;

void func_801B04C8(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 0) {
        D_800F5B72 = 0;
        D_800F5B71 = 0;
        D_800F5B70 = 0;
        BattleFixedPointRampUpdateInit(0x1000, 0x14);
    }
    effect->AnimationFrame++;
    if (effect->AnimationFrame == 0x28) {
        BattleFixedPointRampUpdateInit(0, 0x14);
        effect->StartFrame = -1;
    }
}

void func_801B0560(void) {
    Hari1000Data* effect;
    s16 frame;
    SVECTOR* pos;
    s32 scale;

    scale = 0x2000;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];

    pos = &effect->Pos;
    if (effect->DepthBias == 5) {
        scale = 0x3000;
    }
    BattleSetBillboardMatrix(pos, scale, 0);
    D_801D24DC.frames = D_801D24E8[effect->DepthBias];
    D_801D24DC.frameIndex = (u16)effect->AnimationFrame;
    D_801EA548 = func_800D4D90(&D_801D24DC, g_cDb->unk70, 0xC, D_801EA548);
    if (D_80062D98 == 0) {
        if (effect->DepthBias == 5) {
            effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
            effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
            effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Velocity.vz;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == D_801D24E8[effect->DepthBias]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B06B0(void) {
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
    frameIndex = &D_801D2508.frameIndex;
    desc = (SpriteRenderDesc*)((u8*)frameIndex - 8);
    *frameIndex = frame;
    brightness = 0x60 - (effect->AnimationFrame << 2);
    D_801D2508.color.r = D_801D2508.color.g = D_801D2508.color.b = brightness;
    D_801EA548 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EA548);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 24) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B07C4(void) {
    MATRIX rotation;
    MATRIX matrix;
    SVECTOR rot;
    s32 flag;
    Jibaku2ParticleData* effect;
    SpriteRenderDesc* desc;
    s16 brightness;
    s16 i;

    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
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
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = effect->u.FrameIndex < 4 ? 0x2000 : 0x2800;
    RotMatrixYXZ(&rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D2514.frameIndex = effect->u.FrameIndex;
    D_801D2514.color.cd = brightness == 8 ? 0x2C : 0x2E;
    D_801D2514.color.r = D_801D2514.color.g = D_801D2514.color.b = brightness << 4;
    desc = (SpriteRenderDesc*)((u8*)&D_801D2514 - 4);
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

static void func_801B09F4(void) {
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
    D_801D2520.r = D_801D2520.g = D_801D2520.b = brightness;
    desc = (SpriteRenderDesc*)((u8*)&D_801D2520 - 4);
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

static void func_801B0BB4(void) {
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
    D_801D2538.vx = D_801D2538.vz = (effect->AnimationFrame << 8) + 0x3000;
    D_801D2538.vy = (effect->AnimationFrame << 8) + 0x2000;
    ScaleMatrix(&matrix, &D_801D2538);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    fade = 0x80 - (effect->AnimationFrame << 2);
    D_801D2532[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801D2532 - 10);
    D_801EA548 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EA548);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0D10(void) {
    SVECTOR velocity;
    SVECTOR rotation;
    MATRIX matrix;
    s32 flag;
    Hari1000Data* effect;
    Hari1000Data* particle;
    s16 i;
    s16 angle;
    s16 frame;
    s32 ringAngle;
    u16 animationFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 15) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0560)];
            particle->Pos.vx = (u16)effect->Velocity.vx + rand() % 1200 - 600;
            particle->Pos.vy = (u16)effect->Velocity.vy + rand() % 1200 - 600;
            particle->Pos.vz = (u16)effect->Velocity.vz + rand() % 1200 - 600;
            particle->DepthBias = rand() % 4;
        }
        if (effect->AnimationFrame == 15) {
            for (i = 0; i < 12; i++) {
                particle = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B07C4)];
                particle->Pos.vx = (u16)effect->Velocity.vx + rand() % 400 - 200;
                particle->Pos.vz = (u16)effect->Velocity.vz + rand() % 400 - 200;
                particle->Pos.vy = 0;
                func_801B01CC(-300, 100, &particle->Velocity);
                particle->DepthBias = rand() % 20;
            }
            for (i = 0; i < 12; i++) {
                particle = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B09F4)];
                particle->Pos.vx = effect->Velocity.vx;
                particle->Pos.vy = 0;
                particle->Pos.vz = effect->Velocity.vz;
                angle = -rand() % 1024;
                particle->Scale = angle;
                velocity.vx = (u32)(rcos(angle) * 25) >> 9;
                velocity.vy = (u32)(rsin(angle) * 25) >> 9;
                velocity.vz = 0;
                rotation.vz = 0;
                rotation.vx = 0;
                particle->DepthBias = rotation.vy = (u32)(i << 16) >> 8;
                RotMatrixYXZ(&rotation, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&velocity, &particle->Velocity, &flag);
            }
            func_800BBA84(0x98, effect->unk1E, 0);
        }
        animationFrame = effect->AnimationFrame;
        if ((u32)(animationFrame - 15) < 12 && effect->AnimationFrame % 4 == 0) {
            i = ((s16)animationFrame - 15) >> 2;
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0BB4)];
            ringAngle = i * 0x555;
            particle->Pos.vx = (u16)effect->Velocity.vx + ((rsin(ringAngle) * 1200) >> 12);
            particle->Pos.vy = 0;
            particle->Pos.vz = (u16)effect->Velocity.vz + ((rcos(ringAngle) * 1200) >> 12);
        }
        if ((u32)((u16)effect->AnimationFrame - 16) < 5) {
            for (i = 0; i < 4; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B06B0)];
                particle->Pos.vx = (u16)effect->Velocity.vx + rand() % 1600 - 800;
                particle->Pos.vy = -rand() % 1200;
                particle->Pos.vz = (u16)effect->Velocity.vz + rand() % 1600 - 800;
            }
            for (i = 0; i < 8; i++) {
                angle = rand() % 4096;
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0560)];
                particle->Pos.vx = effect->Velocity.vx;
                particle->Pos.vy = -200;
                particle->Pos.vz = effect->Velocity.vz;
                particle->Velocity.vx = (u32)(rsin(angle) * 15) >> 10;
                particle->Velocity.vz = (u32)(rcos(angle) * 15) >> 10;
                particle->Velocity.vy = -rand() % 40 - 120;
                particle->DepthBias = 5;
            }
        }
        if ((u32)((u16)effect->AnimationFrame - 33) < 11) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0560)];
            particle->Pos.vx = (u16)effect->Velocity.vx + rand() % 1200 - 600;
            particle->Pos.vy = (u16)effect->Velocity.vy + rand() % 1200 - 600;
            particle->Pos.vz = (u16)effect->Velocity.vz + rand() % 1200 - 600;
            particle->DepthBias = 4;
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0560)];
            particle->Pos.vx = (u16)effect->Velocity.vx + rand() % 1200 - 600;
            particle->Pos.vy = (u16)effect->Velocity.vy + rand() % 1200 - 600;
            particle->Pos.vz = (u16)effect->Velocity.vz + rand() % 1200 - 600;
            particle->DepthBias = 6;
        }
        if (effect->AnimationFrame == 40) {
            func_800D5774(effect->FrameIndex);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 50) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0D10(void);

void func_801B15B8(s32 targetMask, s32 callbackArg) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0D10)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &effect->Velocity);
    effect->FrameIndex = targetMask;
    effect->unk1E = callbackArg;
}

void func_801B164C(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B045C);
    BattleSetLoadTimToVram(D_801B16D8, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B15B8);
    func_800BBA84(0x13E, callbackArg, 0);
    BattleEffectRegister(func_801B04C8);
}
