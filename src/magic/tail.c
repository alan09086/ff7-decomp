//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

extern s16 D_801EAC90;
extern s32 D_801D22B4;
extern u16 D_801D2C70[2];
extern ModelRenderDesc D_801D2C74;
void func_801B09E8(void);
extern SVECTOR D_801EAC88;
extern SVECTOR D_801D2C38;
extern s32 D_801D2C2C;
extern s16 D_801D2C22;

extern VECTOR D_801D2C50;
extern SVECTOR D_801D2C60;
extern s16 D_801D2C4A;

extern CVECTOR D_800F5B70;
void BattleFixedPointRampUpdateInit(s32 value, s32 duration);
void func_801B0FA4(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0xA];
    /* 0x16 */ s16 SpriteIndex;
    /* 0x18 */ char pad18[8];
} SeijaSpriteData;
extern SpriteRenderDesc D_801D2BD0;
extern SpriteAnim* D_801D2BDC[];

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
extern CVECTOR D_801D2C10;
extern s16 g_BattleDetachedCursor;
extern Jibaku2ParticleData g_BattleDetachedSlots[];

typedef struct {
    CVECTOR color;
    u16 frameIndex;
    s16 clutBias;
} SpriteRenderState;
extern SpriteRenderState D_801D2BF8;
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
extern u8 D_801D2C84[2][0xC000];
extern void* D_801EAC84;
extern Hari1000Data g_BattleEffectSlots[];
extern SpriteRenderState D_801D2C04;

void func_801B1568(s32 targetMask, s32 actor);

static void func_801B0000(s32 targetMask, s32 actor) { func_801B1568(targetMask, actor); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EAC84 = D_801D2C84[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    SeijaSpriteData* effect;

    effect = (SeijaSpriteData*)&g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801D2BD0.frames = D_801D2BDC[effect->SpriteIndex];
    D_801D2BD0.frameIndex = effect->AnimationFrame;
    D_80163C74 = func_800D4D90(&D_801D2BD0, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D2BDC[effect->SpriteIndex]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0180(void) {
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
    frameIndex = &D_801D2BF8.frameIndex;
    desc = (SpriteRenderDesc*)((u8*)frameIndex - 8);
    *frameIndex = frame;
    brightness = 0x60 - (effect->AnimationFrame << 2);
    D_801D2BF8.color.r = D_801D2BF8.color.g = D_801D2BF8.color.b = brightness;
    D_801EAC84 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EAC84);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 24) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0294(void) {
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
    D_801D2C04.frameIndex = effect->u.FrameIndex;
    D_801D2C04.color.cd = brightness == 8 ? 0x2C : 0x2E;
    D_801D2C04.color.r = D_801D2C04.color.g = D_801D2C04.color.b = brightness << 4;
    desc = (SpriteRenderDesc*)((u8*)&D_801D2C04 - 4);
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

static void func_801B04C4(void) {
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
    D_801D2C10.r = D_801D2C10.g = D_801D2C10.b = brightness;
    desc = (SpriteRenderDesc*)((u8*)&D_801D2C10 - 4);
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

void func_801B0684(void) {
    MATRIX dirMatrix;
    MATRIX matrix;
    MATRIX viewMatrix;
    SVECTOR direction;
    Hari1000Data* effect;
    s16 dx;
    s16 dy;
    s16 dz;
    s16 distance;
    s32 quotient;
    s32* scale;
    s16 frame;
    s16* frameSlot;
    s32 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D2C38, &matrix);
    dx = (u16)effect->Velocity.vx - (u16)D_801EAC88.vx;
    direction.vx = dx;
    dy = (u16)effect->Velocity.vy - (u16)D_801EAC88.vy;
    direction.vy = dy;
    dz = (u16)effect->Velocity.vz - (u16)D_801EAC88.vz;
    direction.vz = dz;
    distance = SquareRoot0((dx * dx) + (dy * dy) + (dz * dz));
    BattleMatrixFromDirection(&direction, &dirMatrix);
    MulMatrix0(&dirMatrix, &matrix, &matrix);
    scale = &D_801D2C2C;
    quotient = distance << 12;
    *scale = quotient / 2600;
    ScaleMatrix(&matrix, (VECTOR*)((u8*)scale - 4));
    matrix.t[0] = D_801EAC88.vx;
    matrix.t[1] = D_801EAC88.vy;
    matrix.t[2] = D_801EAC88.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801D2C22;
    animFrame = effect->AnimationFrame;
    *frameSlot = animFrame << 0xA;
    D_801EAC84 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801EAC84);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 4) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0894(void) {
    MATRIX view;
    MATRIX matrix;
    Hari1000Data* effect;
    s32 scale;
    s16 frame;
    s32 color;
    s16* colorSlot = &D_801D2C4A;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D2C60, &matrix);
    scale = ((rsin(effect->AnimationFrame * 34) << 13) >> 12) + 0x2000;
    D_801D2C50.vx = D_801D2C50.vz = scale;
    ScaleMatrix(&matrix, &D_801D2C50);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    desc = (ModelRenderDesc*)((u8*)colorSlot - 10);
    color = (u32)rcos(effect->AnimationFrame * 34) >> 5;
    desc->color = color;
    D_801EAC84 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EAC84);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B09E8(void) {
    MATRIX rotation;
    SVECTOR angles;
    SVECTOR velocity;
    Jibaku2ParticleData* effect;
    Jibaku2ParticleData* spawn;
    s16 i;
    s16 angle;
    s16 radius;
    s16 frame;

    effect = (Jibaku2ParticleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            for (i = 0; i < 12; i++) {
                spawn = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B04C4)];
                spawn->Pos.vx = effect->Velocity.vx;
                spawn->Pos.vy = 0;
                spawn->Pos.vz = effect->Velocity.vz;
                angle = -rand() % 0x400;
                spawn->Rotation = angle;
                velocity.vx = (u32)(rcos(angle) * 5) >> 7;
                velocity.vy = (u32)(rsin(angle) * 5) >> 7;
                velocity.vz = 0;
                angles.vx = angles.vz = 0;
                spawn->u.RotationY = angles.vy = (u32)(i << 16) >> 8;
                RotMatrixYXZ(&angles, &rotation);
                ApplyMatrixSV(&rotation, &velocity, &spawn->Velocity);
            }
        }
        frame = effect->AnimationFrame;
        if (frame < 12 && effect->AnimationFrame % 4 == 0) {
            radius = g_BattleModels[effect->unk1C].collisionRadius;
            i = frame >> 2;
            spawn = (Jibaku2ParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0894)];
            spawn->Pos.vx = effect->Velocity.vx + ((rsin(i * 1365) * radius) >> 12);
            spawn->Pos.vy = 0;
            spawn->Pos.vz = effect->Velocity.vz + ((rcos(i * 1365) * radius) >> 12);
        }
        if (effect->AnimationFrame < 6) {
            for (i = 0; i < 2; i++) {
                spawn = (Jibaku2ParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0180)];
                spawn->Pos.vx = effect->Velocity.vx + rand() % 1600 - 800;
                spawn->Pos.vy = -rand() % 500;
                spawn->Pos.vz = effect->Velocity.vz + rand() % 1600 - 800;
            }
        }
        if ((u32)((u16)effect->AnimationFrame - 19) < 11) {
            spawn = (Jibaku2ParticleData*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B008C)];
            spawn->Pos.vx = effect->Velocity.vx + rand() % 1200 - 600;
            spawn->Pos.vy = effect->Velocity.vy + -rand() % 500 - 200;
            spawn->Pos.vz = effect->Velocity.vz + rand() % 1200 - 600;
            spawn->u.FrameIndex = rand() % 2 + 2;
            spawn = (Jibaku2ParticleData*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B008C)];
            spawn->Pos.vx = effect->Velocity.vx + rand() % 1200 - 600;
            spawn->Pos.vy = effect->Velocity.vy + -rand() % 500 - 200;
            spawn->Pos.vz = effect->Velocity.vz + rand() % 1200 - 600;
            spawn->u.FrameIndex = rand() % 2;
        }
        if (effect->AnimationFrame == 20) {
            func_800D5774(effect->unk1C);
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0FA4(void) {
    SVECTOR targetPos;
    Hari1000Data* effect;
    Hari1000Data* spawned;
    SpriteRenderDesc* desc;
    s16 angle;
    s16 i;
    s32 distance;
    AkaoCmd* sound;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&D_801EAC88, 0x3000, 0);
    D_801D2C70[0] = effect->AnimationFrame % D_801D22B4;
    desc = (SpriteRenderDesc*)((u8*)D_801D2C70 - 8);
    D_801EAC84 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EAC84);
    BattleSetBillboardMatrix(&D_801EAC88, 0x1000, 0);
    SetFarColor(0, 0, 0);
    D_801EAC84 = func_800D29D4(&D_801D2C74, g_cDb->unk70, 12, D_801EAC84);
    if (D_80062D98 == 0) {
        spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0684)];
        spawned->Velocity.vx = effect->Pos.vx;
        spawned->Velocity.vz = effect->Pos.vz;
        spawned->Velocity.vy = 0;
        spawned->DepthBias = effect->AnimationFrame % 2 + 3;
        effect->Pos.vx += effect->Velocity.vx;
        if (!(effect->AnimationFrame & 1)) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0294)];
            spawned->Pos.vx = effect->Pos.vx;
            spawned->Pos.vz = effect->Pos.vz;
            spawned->Pos.vy = 0;
            angle = rand() % 4096;
            spawned->Velocity.vx = (u32)(rcos(angle) * 25) >> 10;
            spawned->Velocity.vz = (u32)(rsin(angle) * 25) >> 10;
            spawned->Velocity.vy = -rand() % 200 - 100;
            spawned->DepthBias = rand() % 16 + 4;
        }
        spawned = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B008C)];
        spawned->Pos.vx = effect->Pos.vx + rand() % 200 - 100;
        spawned->Pos.vz = effect->Pos.vz + rand() % 200 - 100;
        spawned->Pos.vy = 0;
        spawned->DepthBias = 5;
        for (i = 0; i < 10; i++) {
            if ((D_801EAC90 >> i) & 1) {
                BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &targetPos);
                distance = targetPos.vx - effect->Pos.vx;
                if (distance < 0) {
                    distance = -distance;
                }
                if (distance < 600) {
                    spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B09E8)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &spawned->Velocity);
                    spawned->FrameIndex = i;
                    sound = &g_AkaoCmd;
                    sound->opcode = 0x29;
                    sound->params[0] = 0x40;
                    sound->params[1] = 0x176;
                    D_801EAC90 ^= 1 << i;
                    AkaoExec();
                }
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 15) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B144C(void) {
    s32 unused[12]; // The original stack frame reserves 48 unused bytes.
    Hari1000Data* effect;
    Hari1000Data* spawned;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0FA4)];
            spawned->Pos.vx = (u16)effect->Pos.vx + 0x1000;
            spawned->Pos.vy = 0;
            spawned->Pos.vz = (u16)effect->Pos.vz;
            spawned->Velocity.vx = -0x222;
            spawned->Velocity.vz = 0;
            spawned->Velocity.vy = 0;
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0x173;
            AkaoExec();
            D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
            BattleFixedPointRampUpdateInit(0xC00, 10);
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 45) {
            effect->StartFrame = -1;
            BattleFixedPointRampUpdateInit(0, 10);
        }
    }
}

void func_801B144C(void);
extern u_long D_801B1634[];
extern s16 D_801EAC90;

void func_801B1568(s32 targetMask, s32 actor) {
    Hari1000Data* effect;

    BattleEffectRegister(func_801B0020);
    D_801EAC90 = targetMask;
    BattleSetLoadTimToVram(D_801B1634, 0, 0, 0);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B144C)];
    effect->unk1E = actor;
    BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[15], &D_801EAC88);
    BattleEntityGetCenter(targetMask, &effect->Pos);
}
