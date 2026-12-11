//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "../battle/battle.h"

extern VECTOR D_801D620C;
extern ModelRenderDesc D_801D6160;
extern s32 D_801D1070[];
extern s32* D_801D6170[10];
extern s16 D_801D61A4;
extern CVECTOR D_801D619C;
extern u16 D_801031EA;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Rot;
    /* 0x14 */ s16 Rotation;
    /* 0x16 */ s16 SpriteIndex;
    /* 0x18 */ char pad18[8];
} TbreathData;
extern u8 D_801D61E8;
extern u8 D_801D61E9;
extern u8 D_801D61EA;
extern u16 D_801D61EC[2];
extern u16 D_801D61FA[3];
extern CVECTOR D_801D6204;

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
extern u8 D_801D621C[2][0xC000];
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
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Center;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ char pad18[8];
} ScopeData; // size:0x20
extern s32 D_801D601C;
extern u16 D_801D61B0[2];
extern void* D_801EE21C;
extern ScopeData g_BattleEffectSlots[];

void func_801B0D0C(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0D0C(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EE21C = D_801D621C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

u_long* func_800C4FC8(s16 r, u8 g, u8 b);
extern s32 D_80163C74;
extern s16 D_801D615C;

void func_801B008C(void) {
    ScopeData* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_80163C74 = func_800C4FC8(D_801D615C, 0, 0);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x10) {
            D_801D615C = (u16)D_801D615C + 0xF;
        }
        if (effect->AnimationFrame >= 0x11) {
            D_801D615C = (u16)D_801D615C - 0xF;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B016C(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rotation;
    ScopeData* effect;
    ModelRenderDesc* model;
    SpriteRenderDesc* sprite;
    s32 shade;
    s32 depthCue;
    s32 modelShade;
    u8* red;
    u16* camera;
    s32 cameraAngle;
    s32 cameraOffset;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vz = 0;
    rotation.vx = 0;
    rotation.vy = 0;
    RotMatrix(&rotation, &matrix);
    D_801D620C.vx = D_801D620C.vy = D_801D620C.vz = effect->AnimationFrame << 10;
    ScaleMatrix(&matrix, &D_801D620C);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    model = &D_801D6160;
    model->model = D_801D1070;
    model->flags = MODEL_DEPTH_CUE | MODEL_NO_CULL | MODEL_SEMI_TRANS;
    depthCue = 0x1000 - (D_801D61A4 << 7);
    model->color = depthCue;
    D_801EE21C = func_800D29D4(model, g_cDb->unk70, 12, D_801EE21C);
    model->model = D_801D6170[(s16)(effect->AnimationFrame % 10)];
    model->flags = MODEL_NO_CULL | MODEL_SEMI_TRANS;
    modelShade = D_801D61A4 << 3;
    model->color = modelShade;
    D_801EE21C = func_800D29D4(model, g_cDb->unk70, 12, D_801EE21C);
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    red = &D_801D619C.r;
    sprite = (SpriteRenderDesc*)(red - 4);
    shade = D_801D61A4 << 3;
    *red = D_801D619C.g = D_801D619C.b = shade;
    D_801EE21C = func_800D4D90(sprite, g_cDb->unk70, 12, D_801EE21C);
    if (D_80062D98 == 0) {
        camera = &D_801031EA;
        cameraAngle = *camera + 0x20;
        cameraOffset = (s16)(effect->AnimationFrame % 2) << 6;
        *camera = cameraAngle - cameraOffset;
        if (effect->AnimationFrame >= 15) {
            D_801D61A4--;
        }
        if (++effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0430(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801D61B0[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D61B0 - 8);
    D_801EE21C = func_800D4D90(desc, g_cDb->unk70, 12, D_801EE21C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D601C) {
            effect->StartFrame = -1;
        }
    }
}

extern VECTOR D_801D61B4;
extern s16 D_801D61CE[3];
extern s32 D_801D61D4[];

void func_801B04EC(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rot;
    ModelRenderDesc* desc;
    ScopeData* effect;
    s16 frame;
    s32 shade;

    rot.vy = 0;
    rot.vx = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vz = effect->unk14;
    RotMatrix(&rot, &matrix);
    ScaleMatrix(&matrix, &D_801D61B4);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    shade = effect->AnimationFrame;
    D_801D61CE[0] = 0x80 - (shade << 3);
    desc = (ModelRenderDesc*)((u8*)D_801D61CE - 10);
    desc->model = (s32*)D_801D61D4[effect->unk16];
    D_801EE21C = func_800D29D4(desc, g_cDb->unk70, 12, D_801EE21C);
    if (D_80062D98 == 0) {
        effect->Pos.vy = (u16)effect->Pos.vy - 0x64;
        effect->unk14 += 0x100;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0644(void) {
    TbreathData* effect;
    SpriteRenderDesc* desc;
    s32 shade;

    effect = (TbreathData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801D61EC[0] = effect->SpriteIndex;
    desc = (SpriteRenderDesc*)((u8*)D_801D61EC - 8);
    shade = -0x80 - (effect->AnimationFrame << 3);
    D_801D61E8 = D_801D61E9 = D_801D61EA = shade;
    D_801EE21C = func_800D4D90(desc, g_cDb->unk70, 12, D_801EE21C);
    if (D_80062D98 == 0) {
        effect->Pos.vy -= 300;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 15) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B072C(void) {
    VECTOR scale;
    SVECTOR angles;
    MATRIX view;
    MATRIX rotation;
    ScopeData* effect;
    ScopeData* particle;
    ModelRenderDesc* model;
    SpriteRenderDesc* sprite;
    s16 i;
    s16 angle;
    s16 radius;
    s32 shade;
    u8* red;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    angles.vx = 0;
    angles.vy = effect->AnimationFrame << 6;
    angles.vz = 0;
    RotMatrixYXZ(&angles, &rotation);
    scale.vx = scale.vy = scale.vz = effect->AnimationFrame * 2000;
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    D_801D61FA[0] = 0x80 - effect->AnimationFrame * 6;
    model = (ModelRenderDesc*)((u8*)D_801D61FA - 10);
    D_801EE21C = func_800D29D4(model, g_cDb->unk70, 12, D_801EE21C);
    angles.vy = 0;
    angles.vz = 0;
    angles.vx = 0x400;
    RotMatrix(&angles, &rotation);
    scale.vx = scale.vy = scale.vz = effect->AnimationFrame * 800;
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = 0;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    red = &D_801D6204.r;
    sprite = (SpriteRenderDesc*)(red - 4);
    shade = -0x80 - effect->AnimationFrame * 6;
    *red = D_801D6204.g = D_801D6204.b = shade;
    D_801EE21C = func_800D4D90(sprite, g_cDb->unk70, 12, D_801EE21C);
    if (D_80062D98 == 0) {
        radius = effect->AnimationFrame * 240;
        for (i = 0; i < 2; i++) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0644)];
            angle = rand() % 0x1000;
            particle->Pos.vx = (rcos(angle) * radius) >> 12;
            particle->Pos.vz = (rsin(angle) * radius) >> 12;
            particle->Pos.vy = 0;
            particle->unk16 = rand() % 16;
        }
        particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B04EC)];
        angle = rand() % 0x1000;
        particle->Pos.vx = (rcos(angle) * radius) >> 12;
        particle->Pos.vz = (rsin(angle) * radius) >> 12;
        particle->Pos.vy = 0;
        particle->unk16 = rand() % 4;
        particle->unk14 = rand() % 0x1000;
        for (i = 0; i < 4; i++) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0430)];
            angle = rand() % 0x1000;
            particle->Pos.vx = (rcos(angle) * radius) >> 12;
            particle->Pos.vz = (rsin(angle) * radius) >> 12;
            particle->Pos.vy = 0;
        }
        if (++effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
void func_801B016C(void);
void func_801B072C(void);
extern s16 D_801EE220;

void func_801B0BB0(void) {
    s32 unused[12]; // 48 bytes of frame that the function never uses
    ScopeData* effect;
    ScopeData* newEffect;
    s16 frame;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B016C)];
            newEffect->Pos.vx = 0;
            newEffect->Pos.vy = -0x4B0;
            newEffect->Pos.vz = 0;
            newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B072C)];
            newEffect->Pos.vx = 0;
            newEffect->Pos.vy = -0x4B0;
            newEffect->Pos.vz = 0;
        }
        if (effect->AnimationFrame == 0xC) {
            BattleEffectRegister(func_801B008C);
        }
        if (effect->AnimationFrame == 0x1C) {
            BattleFixedPointRampUpdateInit(0, 0x10);
        }
        if (effect->AnimationFrame == 0x23) {
            for (i = 0; i < 0xA; i++) {
                if (((s16)D_801EE220 >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x32) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0BB0(void);
extern u_long D_801B0DCC[];

void func_801B0D0C(s32 targetMask, s32 callbackArg) {
    ScopeData* effect;

    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B0DCC, 0, 0, 0);
    D_801EE220 = (s16)targetMask;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0BB0)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->Pos);
    BattleEntityGetCenter(targetMask, &effect->Center);
}
