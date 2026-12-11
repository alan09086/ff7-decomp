//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

extern s16 g_BattleDetachedCursor;
extern SpriteRenderDesc D_801D6008;
extern SpriteAnim* D_801D6014[];
extern s32 D_80163C74;

extern SVECTOR D_801D60BC;
extern VECTOR D_801D60E4;
extern ModelRenderDesc D_801D60AC;
extern s32 D_801D12EC[];
extern s32 D_801D14E0[];

extern s16 D_801D608A[1];
extern s32* D_801D6090[];
extern VECTOR D_801D60D4;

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
extern u8 D_801D60F4[2][0xC000];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern void* D_801EE0F4;
extern s32 D_801D5DA4;
extern s16 D_801EE0F8;
extern u16 D_801D607C[2];
extern JinraiData g_BattleEffectSlots[];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Rot;
    /* 0x14 */ s16 Rotation;
    /* 0x16 */ s16 SpriteIndex;
    /* 0x18 */ char pad18[8];
} TbreathData;
extern u16 D_801D60A8[2];
extern u8 D_801D60A4;
extern u8 D_801D60A5;
extern u8 D_801D60A6;

s32 BattleDetachedRegister(void (*callback)(void));
void func_801B008C(void);
extern Hari1000Data g_BattleDetachedSlots[];
extern u16 D_801031EA;
extern s32 D_801D16D4[];
extern ModelRenderDesc D_801D6034[];
extern s32* D_801D6044[];
extern s8 D_801D6068;
extern s8 D_801D6069;
extern s8 D_801D606A;
extern s16 D_801D6070;
extern VECTOR D_801D60C4;

void func_801B10A8(s32 targetMask, s32 actor);

static void func_801B0000(s32 targetMask, s32 actor) { func_801B10A8(targetMask, actor); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EE0F4 = D_801D60F4[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B008C(void) {
    Hari1000Data* effect;
    MATRIX matrix;
    MATRIX rotMatrix;
    SVECTOR rot;
    long flag;
    s16 row;
    s16 tint;
    u16 frame;

    rot.vy = 0;
    rot.vx = 0;
    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    rot.vz = effect->AnimationFrame << 8;
    row = 0;
    do {
        matrix.m[row][2] = 0;
        matrix.m[row][1] = 0;
        matrix.m[row][0] = 0;
        row++;
    } while (row < 3);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[2][2] = 0x1400;
    matrix.m[1][1] = 0x1400;
    matrix.m[0][0] = 0x1400;
    RotMatrixYXZ(&rot, &rotMatrix);
    MulMatrix(&matrix, &rotMatrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    tint = effect->AnimationFrame;
    tint = tint >= 4 ? 0xC - tint : 8;
    tint <<= 4;
    D_801D6008.frames = D_801D6014[effect->DepthBias];
    D_801D6008.color.b = tint;
    D_801D6008.color.g = tint;
    D_801D6008.color.r = tint;
    D_80163C74 = (s32)func_800D4D90(&D_801D6008, g_cDb->unk70, 0xC, (void*)D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if ((s16)frame == 0xC) {
            effect->StartFrame = -1;
        }
    }
}

s32 func_800C4FC8(s16 arg0, s32 arg1, s32 arg2);
extern u16 D_801D6030;

void func_801B0274(void) {
    JinraiData* effect;
    s16 nextFrame;
    s32 fixed;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    fixed = D_801D6030 << 0x10;
    D_80163C74 = func_800C4FC8((s16)(fixed >> 0x10), fixed >> 0x12, 0);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x10) {
            D_801D6030 += 0xF;
        }
        if (effect->AnimationFrame >= 0x11) {
            D_801D6030 -= 0xF;
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B035C(void) {
    MATRIX matrix;
    MATRIX composed;
    SVECTOR rotation;
    SVECTOR velocity;
    long flag;
    JinraiData* effect;
    Hari1000Data* child;
    s16 i;
    s16 index;
    s16 frame;
    s8 shade;
    s8* levels;
    void* buffer;
    s32 shadeLevel;
    s16* offset;
    s16 parity;
    s32 nextOffset;
    s32* model;
    s16* color;

    rotation.vz = 0;
    rotation.vx = 0;
    rotation.vy = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rotation, &matrix);
    D_801D60C4.vx = D_801D60C4.vy = D_801D60C4.vz = effect->AnimationFrame << 10;
    ScaleMatrix(&matrix, &D_801D60C4);
    matrix.t[0] = effect->SourcePos.vx;
    matrix.t[1] = effect->SourcePos.vy;
    matrix.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    SetFarColor(0, 0, 0);
    D_801D6034[0].model = D_801D16D4;
    D_801D6034[0].flags = 0xA8;
    color = &D_801D6034[0].color;
    shadeLevel = 0x1000 - (D_801D6070 << 7);
    *color = shadeLevel;
    buffer = func_800D29D4(D_801D6034, g_cDb->unk70, 12, D_801EE0F4);
    D_801EE0F4 = buffer;
    index = effect->AnimationFrame % 8;
    model = D_801D6044[index];
    D_801D6034[0].flags = 0x28;
    D_801D6034[0].model = model;
    *color = D_801D6070 * 8;
    D_801EE0F4 = func_800D29D4(D_801D6034, g_cDb->unk70, 12, buffer);
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    levels = &D_801D6068;
    shade = D_801D6070 * 8;
    D_801D606A = shade;
    D_801D6069 = shade;
    *levels = shade;
    D_801EE0F4 = func_800D4D90((SpriteRenderDesc*)(levels - 4), g_cDb->unk70, 12, D_801EE0F4);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 12) {
            for (i = 0; i < 4; i++) {
                child = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B008C)];
                child->Pos.vx = effect->SourcePos.vx;
                child->Pos.vy = effect->SourcePos.vy;
                child->Pos.vz = effect->SourcePos.vz;
                velocity.vy = 400;
                velocity.vz = 0;
                velocity.vx = 0;
                rotation.vx = rand() % 4096;
                rotation.vz = rand() % 4096;
                rotation.vy = 0;
                RotMatrixYXZ(&rotation, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&velocity, &child->Velocity, &flag);
                child->DepthBias = rand() % 7;
            }
        }
        offset = (s16*)&D_801031EA;
        nextOffset = (u16)*offset + 32;
        parity = effect->AnimationFrame % 2;
        *offset = nextOffset - parity * 64;
        if (effect->AnimationFrame >= 15) {
            D_801D6070--;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 30) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0758(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x3000, 0);
    D_801D607C[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D607C - 8);
    D_801EE0F4 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EE0F4);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D5DA4) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0810(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rot;
    TbreathData* effect;
    ModelRenderDesc* desc;
    s32 shade;

    effect = (TbreathData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = rot.vy = 0;
    rot.vz = effect->Rotation;
    RotMatrix(&rot, &matrix);
    D_801D60D4.vx = D_801D60D4.vy = D_801D60D4.vz = 0x1000;
    ScaleMatrix(&matrix, &D_801D60D4);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    shade = 0x80 - (effect->AnimationFrame << 3);
    D_801D608A[0] = shade;
    desc = (ModelRenderDesc*)((u8*)D_801D608A - 0xA);
    desc->model = D_801D6090[effect->SpriteIndex];
    D_801EE0F4 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EE0F4);
    if (D_80062D98 == 0) {
        effect->Pos.vy -= 400;
        effect->Rotation += 0x100;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 15) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0980(void) {
    TbreathData* effect;
    SpriteRenderDesc* desc;
    s32 shade;

    effect = (TbreathData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801D60A8[0] = effect->SpriteIndex;
    desc = (SpriteRenderDesc*)((u8*)D_801D60A8 - 8);
    shade = -0x80 - (effect->AnimationFrame << 3);
    D_801D60A4 = D_801D60A5 = D_801D60A6 = shade;
    D_801EE0F4 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EE0F4);
    if (D_80062D98 == 0) {
        effect->Pos.vy -= 300;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 15) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0A68(void) {
    MATRIX view;
    MATRIX matrix;
    JinraiData* effect;
    TbreathData* child;
    ModelRenderDesc* desc;
    s16* color;
    s32 shade;
    s32 frame;
    void* buffer;
    s16 radius;
    s16 angle;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D60BC.vx = 0;
    D_801D60BC.vy = effect->AnimationFrame << 6;
    D_801D60BC.vz = 0;
    RotMatrixYXZ(&D_801D60BC, &matrix);
    D_801D60E4.vx = D_801D60E4.vy = D_801D60E4.vz = effect->AnimationFrame * 2000;
    ScaleMatrix(&matrix, &D_801D60E4);
    matrix.t[0] = effect->SourcePos.vx;
    matrix.t[1] = effect->SourcePos.vy;
    matrix.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    color = &D_801D60AC.color;
    desc = (ModelRenderDesc*)((u8*)color - 10);
    buffer = D_801EE0F4;
    frame = effect->AnimationFrame;
    desc->model = D_801D12EC;
    shade = 0x80;
    *color = shade - frame * 6;
    D_801EE0F4 = func_800D29D4(desc, g_cDb->unk70, 12, buffer);
    RotMatrix(&D_801D60BC, &matrix);
    D_801D60E4.vx = D_801D60E4.vy = D_801D60E4.vz = effect->AnimationFrame * 800;
    ScaleMatrix(&matrix, &D_801D60E4);
    matrix.t[0] = effect->SourcePos.vx;
    matrix.t[1] = 0;
    matrix.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    buffer = D_801EE0F4;
    frame = effect->AnimationFrame;
    desc->model = D_801D14E0;
    *color = shade - frame * 6;
    D_801EE0F4 = func_800D29D4(desc, g_cDb->unk70, 12, buffer);
    if (D_80062D98 == 0) {
        radius = effect->AnimationFrame * 240;
        child = (TbreathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0980)];
        for (i = 0; i < 2; i++) {
            angle = rand() % 4096;
            child->Pos.vx = (rcos(angle) * radius) >> 12;
            child->Pos.vz = (rsin(angle) * radius) >> 12;
            child->Pos.vy = 0;
            child->SpriteIndex = rand() % 16;
        }
        if (!(effect->AnimationFrame & 1)) {
            child = (TbreathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0810)];
            angle = rand() % 4096;
            child->Pos.vx = (rcos(angle) * radius) >> 12;
            child->Pos.vz = (rsin(angle) * radius) >> 12;
            child->Pos.vy = 0;
            child->SpriteIndex = rand() % 4;
            child->Rotation = rand() % 4096;
        }
        for (i = 0; i < 3; i++) {
            child = (TbreathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0758)];
            angle = rand() % 4096;
            child->Pos.vx = (rcos(angle) * radius) >> 12;
            child->Pos.vz = (rsin(angle) * radius) >> 12;
            child->Pos.vy = 0;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B035C(void);
void func_801B0A68(void);
void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);

void func_801B0F3C(void) {
    s32 unused[12]; // 48 bytes of frame that the function never uses
    JinraiData* effect;
    JinraiData* slot;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B035C)];
            slot->SourcePos.vx = 0;
            slot->SourcePos.vy = -0x4B0;
            slot->SourcePos.vz = 0;
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0A68)];
            slot->SourcePos.vx = 0;
            slot->SourcePos.vy = -0x4B0;
            slot->SourcePos.vz = 0;
            func_800BBA84(0x164, -1, 0x40);
        }
        if (effect->AnimationFrame == 0xC) {
            BattleEffectRegister(func_801B0274);
        }
        if (effect->AnimationFrame == 0x1C) {
            BattleFixedPointRampUpdateInit(0, 0x10);
        }
        if (effect->AnimationFrame == 0x28) {
            for (i = 0; i < 10; i++) {
                if ((D_801EE0F8 >> i) & 1) {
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

void func_801B0F3C(void);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B118C[];

void func_801B10A8(s32 targetMask, s32 actor) {
    JinraiData* effect;

    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B118C, 0, 0, 0);
    D_801EE0F8 = targetMask;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0F3C)];
    BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[9], &effect->SourcePos);
    BattleEntityGetCenter(targetMask, &effect->Pos);
    D_800F5B72 = 0;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    BattleFixedPointRampUpdateInit(0x1000, 0x10);
}
