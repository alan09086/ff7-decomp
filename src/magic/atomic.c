//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

void func_801B18B8(s32 targetMask, s32 callbackArg);
void func_801B1050(void);

extern u_long D_801B19F4[];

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
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Rot;
    /* 0x14 */ s16 Rotation;
    /* 0x16 */ s16 SpriteIndex;
    /* 0x18 */ char pad18[8];
} TbreathData;

extern CVECTOR D_800F5B70;
extern Hari1000Data* D_801D6AA0;
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
void BattleMatrixFromDirection(SVECTOR* direction, MATRIX* matrix);
void func_800BBA84(u16 value, s32 actor, s32 arg2);
void func_801B03AC(void);
void func_801B0548(void);
void func_801B0B44(void);

extern s32 D_801D6A48;
extern VECTOR D_801D6A4C;
extern ModelRenderDesc D_801D6924;
extern s32 D_801D4418[];
extern s32 D_801D46BC[];
extern s32 D_801D4890[];
extern SpriteRenderDesc D_801D6934;
extern SpriteRenderDesc D_801D6910;
extern SpriteAnim* D_801D691C[];
extern SpriteRenderDesc D_801D6878;
extern SpriteAnim* D_801D6884[];
extern u8 D_801D6AA4[2][0xC000];
extern void* D_801EEAA4;
extern u16 D_801D6948[2];
extern u16 D_801D6954[];
extern SpriteAnim* D_801D694C[];
extern Hari1000Data g_BattleEffectSlots[];
extern s16 D_801D6996;
extern VECTOR D_801D6A5C;
extern CVECTOR D_801D6908;
extern s16 D_801D699C;
extern s16 D_801D699E;
extern VECTOR D_801D69A0;
extern VECTOR D_801D69B0;
extern s16 D_801D69CA;
extern s16 D_801D69DA;
extern s32* D_801D69E0[];
extern s16 D_801D69F4[];
extern s32 D_801D4AD4[];
extern s32 D_801D5278[];
extern s32 D_801D1E60[];

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EEAA4 = D_801D6AA4[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B008C(SVECTOR* pos, SVECTOR* rotation, s16 scale) {
    MATRIX rotMatrix;
    MATRIX scaleMatrix;
    s32 unused[4]; // 16 bytes of frame that the function never uses
    s32 flag;
    s16 i;

    for (i = 0; i < 3; i++) {
        scaleMatrix.m[2][i] = 0;
        scaleMatrix.m[1][i] = 0;
        scaleMatrix.m[0][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(pos, (VECTOR*)scaleMatrix.t, &flag);
    scaleMatrix.m[2][2] = scale;
    scaleMatrix.m[1][1] = scale;
    scaleMatrix.m[0][0] = scale;
    RotMatrixYXZ(rotation, &rotMatrix);
    MulMatrix(&scaleMatrix, &rotMatrix);
    SetRotMatrix(&scaleMatrix);
    SetTransMatrix(&scaleMatrix);
}

void func_801B0168(void) {
    Hari1000Data* effect;
    s32 scale = 0x2000;
    s16 frame;
    SVECTOR* pos;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    pos = &effect->Pos;
    if (effect->DepthBias == 4) {
        scale = 0x4000;
    }
    BattleSetBillboardMatrix(pos, scale, 0);
    D_801D6878.frameIndex = effect->AnimationFrame;
    D_801D6878.frames = D_801D6884[effect->DepthBias];
    D_801EEAA4 = func_800D4D90(&D_801D6878, g_cDb->unk70, 12, D_801EEAA4);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == D_801D6884[effect->DepthBias]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);
extern void* D_80163C74;
extern u16 D_801D68A0;
extern u16 D_801D68A4[];
extern MATRIX D_801D6A80;

void func_801B0268(void) {
    Hari1000Data* effect;
    VECTOR scale;
    s32 unused[4]; // 16 bytes of frame that the function never uses
    MATRIX rotMatrix;
    s32 unused2[8]; // 32 bytes of frame that the function never uses
    MATRIX combined;
    u16* frameSlot;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&effect->Velocity, &rotMatrix);
    MulMatrix0(&D_801D6A80, &rotMatrix, &rotMatrix);
    scale.vy = effect->unk18;
    scale.vz = 0x2000;
    scale.vx = 0x2000;
    ScaleMatrix(&rotMatrix, &scale);
    rotMatrix.t[0] = effect->Pos.vx;
    rotMatrix.t[1] = effect->Pos.vy;
    rotMatrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotMatrix, &combined);
    SetRotMatrix(&combined);
    SetTransMatrix(&combined);
    frameSlot = &D_801D68A0;
    *frameSlot = D_801D68A4[effect->AnimationFrame];
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0x30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B03AC(void) {
    SVECTOR offset;
    s32 unused[4]; // 16 bytes of frame that the function never uses
    MATRIX matrix;
    s32 flag;
    Hari1000Data* effect;
    SpriteRenderDesc* desc;
    CVECTOR* fadeSlot;
    s16 animFrame;
    s16 fade;
    s8 fadeByte;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    fade = 8;
    if (effect->AnimationFrame >= 0x16) {
        fade = 0x1E - effect->AnimationFrame;
    }
    offset.vx = (s16)((u32)(rcos(effect->Scale) * 0x19) >> 7);
    offset.vz = (s16)((u32)(rsin(effect->Scale) * 0x19) >> 7);
    offset.vy = 0;
    RotMatrixYXZ(&effect->Velocity, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&offset, &offset, &flag);
    BattleSetBillboardMatrix(&offset, effect->unk18, 0);
    fadeByte = fade << 4;
    fadeSlot = &D_801D6908;
    desc = (SpriteRenderDesc*)(fadeSlot - 1);
    D_801D6908.b = fadeByte;
    D_801D6908.g = fadeByte;
    fadeSlot->r = fadeByte;
    D_801EEAA4 = func_800D4D90(desc, g_cDb->unk70, 0xC, D_801EEAA4);
    if (D_80062D98 == 0) {
        effect->Scale = (u16)effect->Scale + 0x100;
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0548(void) {
    Hari1000Data* effect;
    s16 frame;
    s32 scale;
    s32 pulse;
    SVECTOR* pos;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    pos = &effect->Pos;
    frame = effect->AnimationFrame;
    pulse = (s16)(frame % 2) * 0x400;
    scale = effect->DepthBias == 0 ? pulse + 0x1000 : pulse + 0x2000;
    BattleSetBillboardMatrix(pos, (s16)scale, -0x320);
    D_801D6910.frames = D_801D691C[effect->DepthBias];
    D_801EEAA4 = func_800D4D90(&D_801D6910, g_cDb->unk70, 12, D_801EEAA4);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0654(void) {
    MATRIX rotMatrix;
    MATRIX combined;
    SVECTOR rotation;
    Hari1000Data* effect;
    ModelRenderDesc* desc;
    s32* frameSlot;
    s16 animFrame;
    s16 nextFrame;
    s32 scale;
    s32 scaleStep;
    void* packet;
    void* packetB;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    animFrame = effect->AnimationFrame;
    if (animFrame >= 0x14) {
        scale = 0x1C - animFrame;
    } else {
        scale = 8;
    }
    rotation.vz = 0;
    rotation.vx = 0;
    D_801D6A48 = scale;
    rotation.vy = (u16)effect->AnimationFrame << 6;
    RotMatrixYXZ(&rotation, &rotMatrix);
    scaleStep = effect->AnimationFrame * 0x190;
    D_801D6A4C.vx = D_801D6A4C.vy = D_801D6A4C.vz = scaleStep;
    ScaleMatrix(&rotMatrix, &D_801D6A4C);
    rotMatrix.t[0] = (s32)effect->Pos.vx;
    rotMatrix.t[1] = (s32)effect->Pos.vy;
    rotMatrix.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotMatrix, &combined);
    SetRotMatrix(&combined);
    SetTransMatrix(&combined);
    frameSlot = &D_801D6924.flags;
    desc = (ModelRenderDesc*)((u8*)frameSlot - 4);
    desc->flags = 8;
    desc->model = D_801D4418;
    D_801D6924.color = D_801D6A48 * 0x10;
    packet = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801EEAA4);
    D_801EEAA4 = packet;
    desc->model = D_801D46BC;
    packetB = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, packet);
    desc->flags = 0x88;
    desc->model = D_801D4890;
    D_801EEAA4 = packetB;
    D_801D6924.color = 0x1000 - D_801D6A48 * 512;
    D_801EEAA4 = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, packetB);
    BattleSetBillboardMatrix(&effect->Pos, (s16)(0x1000 + (effect->AnimationFrame % 2) * 1024), 0);
    D_801EEAA4 = func_800D4D90(&D_801D6934, (u32**)g_cDb->unk70, 0xC, D_801EEAA4);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x1C) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B08E4(void) {
    TbreathData* effect;
    SpriteRenderDesc* desc;

    effect = (TbreathData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x1800, 0);
    D_801D6948[0] = D_801D6954[effect->AnimationFrame];
    desc = (SpriteRenderDesc*)((u8*)D_801D6948 - 8);
    desc->frames = D_801D694C[effect->SpriteIndex];
    D_801EEAA4 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EEAA4);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 28) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B09C8(void) {
    MATRIX combined;
    MATRIX rotMatrix;
    SVECTOR rotation;
    Hari1000Data* effect;
    s32 scale;
    s16 animFrame;
    s16* frameSlot;

    rotation.vz = 0;
    rotation.vx = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vy = (u16)effect->AnimationFrame << 6;
    RotMatrixYXZ(&rotation, &rotMatrix);
    scale = (effect->AnimationFrame * 0xFA) + 0x800;
    D_801D6A5C.vx = D_801D6A5C.vz = scale;
    D_801D6A5C.vy = 0x4000 - (effect->AnimationFrame * 0x320);
    ScaleMatrix(&rotMatrix, &D_801D6A5C);
    rotMatrix.t[0] = (s32)effect->Pos.vx;
    rotMatrix.t[1] = (s32)effect->Pos.vy;
    rotMatrix.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotMatrix, &combined);
    SetRotMatrix(&combined);
    SetTransMatrix(&combined);
    frameSlot = &D_801D6996;
    *frameSlot = 0x80 - (effect->AnimationFrame * 4);
    D_801EEAA4 = func_800D29D4((ModelRenderDesc*)(frameSlot - 5), (u32**)g_cDb->unk70, 0xC, D_801EEAA4);
    if (D_80062D98 == 0) {
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0B44(void) {
    SVECTOR rotation;
    MATRIX combined;
    MATRIX rotMatrix;
    Hari1000Data* effect;
    ModelRenderDesc* firstDesc;
    ModelRenderDesc* desc;
    s16* firstColor;
    s16* color;
    s16 nextFrame;
    s32 shade;
    s32 angle;
    void* packet;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = rotation.vy = rotation.vz = 0;
    RotMatrixYXZ(&rotation, &rotMatrix);
    ScaleMatrix(&rotMatrix, &D_801D69A0);
    rotMatrix.t[0] = effect->Pos.vx;
    rotMatrix.t[1] = effect->Pos.vy;
    rotMatrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotMatrix, &combined);
    SetRotMatrix(&combined);
    SetTransMatrix(&combined);
    firstColor = &D_801D69CA;
    shade = 8;
    packet = D_801EEAA4;
    *firstColor = (shade - D_801D699C) << 4;
    firstDesc = (ModelRenderDesc*)((u8*)firstColor - 0xA);
    firstDesc->model = D_801D69E0[D_801D69F4[D_801D699E]];
    D_801EEAA4 = func_800D29D4(firstDesc, (u32**)g_cDb->unk70, 12, packet);
    SetFarColor(0, 0, 0);
    color = &D_801D69DA;
    desc = (ModelRenderDesc*)((u8*)color - 0xA);
    packet = D_801EEAA4;
    desc->model = D_801D4AD4;
    shade = D_801D699C << 9;
    *color = shade;
    D_801EEAA4 = func_800D29D4(desc, (u32**)g_cDb->unk70, 12, packet);
    desc->model = D_801D5278;
    D_801EEAA4 = func_800D29D4(desc, (u32**)g_cDb->unk70, 12, D_801EEAA4);
    rotation.vx = 0;
    angle = effect->AnimationFrame << 6;
    rotation.vz = angle;
    rotation.vy = angle;
    RotMatrixYXZ(&rotation, &rotMatrix);
    ScaleMatrix(&rotMatrix, &D_801D69B0);
    rotMatrix.t[0] = effect->Pos.vx;
    rotMatrix.t[1] = effect->Pos.vy;
    rotMatrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotMatrix, &combined);
    SetRotMatrix(&combined);
    SetTransMatrix(&combined);
    desc->model = D_801D1E60;
    D_801EEAA4 = func_800D29D4(desc, (u32**)g_cDb->unk70, 12, D_801EEAA4);
    if (D_80062D98 == 0) {
        if (effect->Velocity.vy < 0) {
            effect->Pos.vy += effect->Velocity.vy;
            effect->Velocity.vy += 10;
        }
        if (effect->Velocity.vy == 0) {
            D_801D699E = D_801D699E != 32 ? D_801D699E + 1 : 1;
        }
        if (effect->AnimationFrame >= 73) {
            D_801D699C++;
        }
        effect->DepthBias = D_801D699C;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 80) {
            effect->StartFrame = -1;
        }
    }
}

extern MATRIX D_801B0000;
extern s16 D_801D6A36;
extern s16 D_801D6A42;
extern VECTOR D_801D6A6C;

void func_801B0E88(void) {
    MATRIX world;
    MATRIX local;
    VECTOR* scale;
    s16* frameSlot;
    Hari1000Data* effect;
    s16 nextFrame;
    s16 animFrame;
    s32 scaleValue;
    s32* ptrVy;
    s32* ptrVz;
    s32 frame;

    local = D_801B0000;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale = &D_801D6A6C;
    ptrVy = &scale->vy;
    animFrame = effect->AnimationFrame;
    ptrVz = &scale->vz;
    if (animFrame < 8) {
        scaleValue = animFrame * 0x600;
    } else {
        scaleValue = 0x3000;
    }
    *ptrVz = scaleValue;
    *ptrVy = scaleValue;
    scale->vx = scaleValue;
    ScaleMatrix((MATRIX*)&local, &D_801D6A6C);
    local.t[0] = effect->Pos.vx;
    local.t[1] = effect->Pos.vy;
    local.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, (MATRIX*)&local, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801D6A42;
    frame = D_801D6A36;
    *frameSlot = frame << 9;
    D_801EEAA4 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801EEAA4);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 0x5D) {
            D_801D6A36 = (u16)D_801D6A36 + 1;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x64) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1050(void) {
    SVECTOR delta;
    SVECTOR direction;
    s32 unused[10]; // The target reserves 40 bytes between the vectors and the GTE flag.
    long flag;
    Hari1000TargetData* effect;
    Hari1000Data* particle;
    Hari1000Data* second;
    s16 i;
    s16 frame;
    s16 coordinateX, coordinateY, coordinateZ;
    s16 beamZ, endZ, shardZ;
    s32 initialRandom;
    s32 randomX, randomY, randomZ;
    s32 finalRandomX, finalRandomY, finalRandomZ;
    s16 finalCoordinateX, finalCoordinateY, finalCoordinateZ;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0E88)];
            particle->Pos.vx = 0;
            particle->Pos.vy = 0;
            particle->Pos.vz = 0;
            D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
            BattleFixedPointRampUpdateInit(0x1000, 20);
        }
        if (effect->AnimationFrame == 20) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B44)];
            particle->Pos.vy = -400;
            D_801D6AA0 = particle;
            particle->Pos.vx = 0;
            particle->Pos.vz = 0;
            particle->Velocity.vy = -140;
        }
        frame = effect->AnimationFrame;
        if ((u32)((u16)frame - 10) < 20 && (s16)(frame % 5) == 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B09C8)];
            particle->Pos.vx = 0;
            particle->Pos.vy = 0;
            particle->Pos.vz = 0;
        }
        if ((u32)((u16)effect->AnimationFrame - 30) < 8) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B08E4)];
            initialRandom = rand();
            particle->Pos.vy = 0;
            particle->Pos.vx = initialRandom % 4000 - 2000;
            particle->Pos.vz = rand() % 4000 - 2000;
            particle->DepthBias = rand() % 2;
            second = &g_BattleEffectSlots[BattleEffectRegister(func_801B0654)];
            second->Pos.vx = particle->Pos.vx;
            second->Pos.vy = 0;
            second->Pos.vz = particle->Pos.vz;
        }
        if (effect->AnimationFrame == 30) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0548)];
            direction.vx = effect->Pos.vx - D_801D6AA0->Pos.vx;
            direction.vy = effect->Pos.vy - D_801D6AA0->Pos.vy;
            direction.vz = effect->Pos.vz - D_801D6AA0->Pos.vz;
            BattleMatrixFromDirection(&direction, &D_801D6A80);
            D_801D6A80.t[0] = D_801D6AA0->Pos.vx;
            D_801D6A80.t[1] = D_801D6AA0->Pos.vy;
            D_801D6A80.t[2] = D_801D6AA0->Pos.vz;
            SetRotMatrix(&D_801D6A80);
            SetTransMatrix(&D_801D6A80);
            direction.vx = 0;
            direction.vy = 0;
            direction.vz = 600;
            RotTransSV(&direction, &particle->Pos, &flag);
            particle->DepthBias = 0;
            second = &g_BattleEffectSlots[BattleEffectRegister(func_801B0268)];
            delta.vx = effect->Pos.vx - particle->Pos.vx;
            delta.vy = effect->Pos.vy - particle->Pos.vy;
            delta.vz = effect->Pos.vz - particle->Pos.vz;
            second->unk18 =
                ((s16)SquareRoot0(delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz) << 12) / 900;
            second->Pos.vx = particle->Pos.vx;
            second->Pos.vy = particle->Pos.vy;
            beamZ = particle->Pos.vz;
            second->Velocity.vy = -1024;
            second->Velocity.vx = 0;
            second->Velocity.vz = 1024;
            second->Pos.vz = beamZ;
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0548)];
            particle->Pos.vx = effect->Pos.vx;
            particle->Pos.vy = effect->Pos.vy;
            endZ = effect->Pos.vz;
            particle->DepthBias = 1;
            particle->Pos.vz = endZ;
        }
        if (effect->AnimationFrame == 50) {
            for (i = 0; i < 6; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B03AC)];
                particle->Pos.vx = effect->Pos.vx;
                particle->Pos.vy = effect->Pos.vy;
                shardZ = effect->Pos.vz;
                particle->Velocity.vy = 0;
                particle->Velocity.vx = 0;
                particle->Velocity.vz = i * 170 - 512;
                particle->Pos.vz = shardZ;
                particle->Scale = rand() % 4096;
                particle->unk18 = ((rand() % 4) << 9) + 0x1800;
            }
        }
        if ((u32)((u16)effect->AnimationFrame - 51) < 29) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0168)];
            BattleGetPartPosition(
                effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &particle->Pos);
            randomX = rand();
            coordinateX = particle->Pos.vx - 500;
            coordinateX += randomX % 1000;
            particle->Pos.vx = coordinateX;
            randomY = rand();
            coordinateY = particle->Pos.vy - 500;
            coordinateY += randomY % 1000;
            particle->Pos.vy = coordinateY;
            randomZ = rand();
            coordinateZ = particle->Pos.vz - 500;
            coordinateZ += randomZ % 1000;
            particle->Pos.vz = coordinateZ;
            particle->DepthBias = rand() % 4;
        }
        if ((u32)((u16)effect->AnimationFrame - 87) < 7) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0168)];
            BattleGetPartPosition(
                effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &particle->Pos);
            finalRandomX = rand();
            finalCoordinateX = particle->Pos.vx - 500;
            finalCoordinateX += finalRandomX % 1000;
            particle->Pos.vx = finalCoordinateX;
            finalRandomY = rand();
            finalCoordinateY = particle->Pos.vy - 500;
            finalCoordinateY += finalRandomY % 1000;
            particle->Pos.vy = finalCoordinateY;
            finalRandomZ = rand();
            finalCoordinateZ = particle->Pos.vz - 500;
            finalCoordinateZ += finalRandomZ % 1000;
            particle->Pos.vz = finalCoordinateZ;
            particle->DepthBias = 4;
        }
        if (effect->AnimationFrame == 90) {
            func_800D5774(effect->TargetIndex);
            func_800BBA84(250, effect->TargetIndex, 0);
            BattleFixedPointRampUpdateInit(0, 20);
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 100) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B18B8(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1050)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B1978(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B19F4, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B18B8);
    func_800BBA84(0xCF, callbackArg, 0);
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/atomic", D_801B0000);
