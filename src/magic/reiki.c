//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "../battle/battle.h"

extern VECTOR D_801D6284;
extern s16 D_801D6252[3];
extern CVECTOR D_801D625C;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Rot;
    /* 0x14 */ s16 Rotation;
    /* 0x16 */ s16 SpriteIndex;
    /* 0x18 */ char pad18[8];
} TbreathData;
extern VECTOR D_801D6264;
extern VECTOR D_801D6274;
extern s16 D_801D6226[3];
extern s32* D_801D622C[];
extern ModelRenderDesc D_801D61C8;
extern s32 D_801D10D8[];
extern s32* D_801D61D8[];
extern s16 D_801D620C;
extern CVECTOR D_801D6204;
extern SVECTOR g_BattleCameraTarget;

extern u8 D_801D6240;
extern u8 D_801D6241;
extern u8 D_801D6242;
extern u16 D_801D6244[2];

extern void* D_80163C74;
extern s16 D_801D61C4;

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
extern u8 D_801D6294[2][0xC000];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[0x1C];
} ScopeData;
extern s32 D_801D6084;
extern u16 D_801D6218[2];
extern void* D_801EE294;
extern ScopeData g_BattleEffectSlots[];

void func_801B0D5C(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0D5C(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EE294 = D_801D6294[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_80163C74 = (void*)func_800C4FC8(0, 0, D_801D61C4);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 16) {
            D_801D61C4 += 15;
        }
        if (effect->AnimationFrame > 16) {
            D_801D61C4 -= 15;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 32) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B016C(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rot;
    Hari1000Data* effect;
    ModelRenderDesc* desc;
    SpriteRenderDesc* sprite;
    s16 frameIndex;
    s32 cameraHeight;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vz = 0;
    rot.vx = 0;
    rot.vy = 0;
    RotMatrix(&rot, &matrix);
    D_801D6264.vx = D_801D6264.vy = D_801D6264.vz = effect->AnimationFrame << 10;
    ScaleMatrix(&matrix, &D_801D6264);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    desc = &D_801D61C8;
    desc->model = D_801D10D8;
    desc->flags = 0xA8;
    desc->color = 0x1000 - (D_801D620C * 128);
    D_801EE294 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EE294);
    frameIndex = effect->AnimationFrame % 10;
    desc->model = D_801D61D8[frameIndex];
    desc->flags = 0x28;
    desc->color = D_801D620C * 8;
    D_801EE294 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EE294);
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801D6204.r = D_801D6204.g = D_801D6204.b = D_801D620C * 8;
    sprite = (SpriteRenderDesc*)((u8*)&D_801D6204 - 4);
    D_801EE294 = func_800D4D90(sprite, g_cDb->unk70, 12, D_801EE294);
    if (D_80062D98 == 0) {
        cameraHeight = (u16)g_BattleCameraTarget.vy + 32;
        cameraHeight -= (s16)(effect->AnimationFrame % 2) * 64;
        g_BattleCameraTarget.vy = cameraHeight;
        if (effect->AnimationFrame >= 15) {
            D_801D620C--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0430(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801D6218[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D6218 - 8);
    D_801EE294 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EE294);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D6084) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B04EC(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rotation;
    TbreathData* effect;
    ModelRenderDesc* desc;
    s32 shade;

    effect = (TbreathData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vy = 0;
    rotation.vx = 0;
    rotation.vz = effect->Rotation;
    RotMatrix(&rotation, &matrix);
    D_801D6274.vx = D_801D6274.vy = D_801D6274.vz = 0x1000;
    ScaleMatrix(&matrix, &D_801D6274);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    shade = 0x80 - (effect->AnimationFrame << 3);
    D_801D6226[0] = shade;
    desc = (ModelRenderDesc*)((u8*)D_801D6226 - 10);
    desc->model = D_801D622C[effect->SpriteIndex];
    D_801EE294 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EE294);
    if (D_80062D98 == 0) {
        effect->Pos.vy -= 100;
        effect->Rotation += 0x100;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 15) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B065C(void) {
    TbreathData* effect;
    SpriteRenderDesc* desc;
    s32 shade;

    effect = (TbreathData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801D6244[0] = effect->SpriteIndex;
    desc = (SpriteRenderDesc*)((u8*)D_801D6244 - 8);
    shade = -0x80 - (effect->AnimationFrame << 3);
    D_801D6240 = D_801D6241 = D_801D6242 = shade;
    D_801EE294 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EE294);
    if (D_80062D98 == 0) {
        effect->Pos.vy -= 300;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 15) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0744(void) {
    SVECTOR rotation;
    MATRIX view;
    MATRIX matrix;
    Hari1000Data* effect;
    TbreathData* particle;
    s16 radius;
    s16 angle;
    s16 i;
    ModelRenderDesc* model;
    SpriteRenderDesc* sprite;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = effect->AnimationFrame << 6;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    D_801D6284.vx = D_801D6284.vy = D_801D6284.vz = effect->AnimationFrame * 2000;
    ScaleMatrix(&matrix, &D_801D6284);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    D_801D6252[0] = 128 - effect->AnimationFrame * 6;
    model = (ModelRenderDesc*)((u8*)D_801D6252 - 10);
    D_801EE294 = func_800D29D4(model, g_cDb->unk70, 12, D_801EE294);
    rotation.vy = 0;
    rotation.vz = 0;
    rotation.vx = 0x400;
    RotMatrix(&rotation, &matrix);
    D_801D6284.vx = D_801D6284.vy = D_801D6284.vz = effect->AnimationFrame * 800;
    ScaleMatrix(&matrix, &D_801D6284);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = 0;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    D_801D625C.r = D_801D625C.g = D_801D625C.b = -128 - effect->AnimationFrame * 6;
    sprite = (SpriteRenderDesc*)((u8*)&D_801D625C - 4);
    D_80163C74 = func_800D4D90(sprite, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        radius = effect->AnimationFrame * 240;
        particle = (TbreathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B065C)];
        for (i = 0; i < 2; i++) {
            angle = rand() % 4096;
            particle->Pos.vx = (rcos(angle) * radius) >> 12;
            particle->Pos.vz = (rsin(angle) * radius) >> 12;
            particle->Pos.vy = 0;
            particle->SpriteIndex = rand() % 16;
        }
        particle = (TbreathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B04EC)];
        angle = rand() % 4096;
        particle->Pos.vx = (rcos(angle) * radius) >> 12;
        particle->Pos.vz = (rsin(angle) * radius) >> 12;
        particle->Pos.vy = 0;
        particle->SpriteIndex = rand() % 4;
        particle->Rotation = rand() % 4096;
        for (i = 0; i < 4; i++) {
            particle = (TbreathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0430)];
            angle = rand() % 4096;
            particle->Pos.vx = (rcos(angle) * radius) >> 12;
            particle->Pos.vz = (rsin(angle) * radius) >> 12;
            particle->Pos.vy = 0;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern s16 D_801EE298;
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
void func_801B0744(void);

void func_801B0BDC(void) {
    ScopeData* effect;
    Hari1000Data* hari;
    s16 i;
    s32 unused[12]; // 48 bytes of frame that the function never uses

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            hari = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B016C)];
            hari->Pos.vx = 0;
            hari->Pos.vy = -0x4B0;
            hari->Pos.vz = 0;
            hari = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0744)];
            hari->Pos.vx = 0;
            hari->Pos.vy = -0x4B0;
            hari->Pos.vz = 0;
            D_800F5B72 = 0;
            D_800F5B71 = 0;
            D_800F5B70 = 0;
            BattleFixedPointRampUpdateInit(0x1000, 0x10);
        }
        if (effect->AnimationFrame == 0xC) {
            BattleEffectRegister(func_801B008C);
        }
        if (effect->AnimationFrame == 0x1C) {
            BattleFixedPointRampUpdateInit(0, 0x10);
        }
        if (effect->AnimationFrame == 0x23) {
            for (i = 0; i < 0xA; i++) {
                if ((D_801EE298 >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x32) {
            effect->StartFrame = -1;
        }
    }
}

void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0BDC(void);
extern u_long D_801B0E34[];

void func_801B0D5C(s32 targetMask, s32 callbackArg) {
    JinraiData* effect;

    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B0E34, 0, 0, 0);
    D_801EE298 = (s16)targetMask;
    effect = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0BDC)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->SourcePos);
    BattleEntityGetCenter(targetMask, &effect->Pos);
    func_800BBA84(0x164, callbackArg, 0);
}
