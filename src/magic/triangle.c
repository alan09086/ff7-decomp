//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

extern CVECTOR D_800F5B70;
void func_801B0320(void);
void func_801B091C(void);

extern u16 D_801D30C8[2];
extern SpriteAnim* D_801D30CC[];
extern CVECTOR D_801D30C4;
extern s16 D_801D30EA[3];
extern SVECTOR D_801D30F0;
extern u16 D_801D30F8;
extern u16 D_801D3106[3];
extern u16 D_801D3116[3];
extern void* D_801D311C[];
extern u16 D_801D313E[3];

void func_801B1280(s32 targetMask, s32 callbackArg);

extern u_long D_801B13BC[];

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
} Hari1000TargetData; // size:0x20

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Rotation;
    /* 0x14 */ s16 SpriteIndex;
    /* 0x16 */ char pad16[0xA];
} TriangleDetachedData; // size:0x20

s32 BattleDetachedRegister(void (*callback)(void));
s32 rand();
void func_801B07A0(void);
extern s16 D_801D3194;
extern s16 D_801D3198[];
extern TriangleDetachedData g_BattleDetachedSlots[];
extern s16 g_BattleDetachedCursor;
extern u16 D_801D314C[2];
extern SpriteAnim* D_801D3150[];
extern void* D_80163C74;

extern u8 D_801D31C0[2][0xC000];
extern void* D_801EB1C0;
extern Hari1000Data g_BattleEffectSlots[];

void func_801B1340(s32 targetMask, s32 callbackArg);
void func_801B0DC4(void);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B1340(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EB1C0 = D_801D31C0[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B008C(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;
    s32 brightness;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801D30C8[0] = effect->AnimationFrame;
    if (effect->Scale == 4) {
        brightness = 0x40;
    } else {
        brightness = 0x60;
    }
    D_801D30C4.b = brightness;
    D_801D30C4.g = brightness;
    D_801D30C4.r = brightness;
    desc = (SpriteRenderDesc*)((u8*)D_801D30C8 - 8);
    desc->frames = D_801D30CC[effect->Scale];
    D_801EB1C0 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EB1C0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D30CC[effect->Scale]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B01A8(void) {
    MATRIX matrix;
    MATRIX rotation;
    s32 flag;
    Hari1000Data* effect;
    ModelRenderDesc* desc;
    s32 fade;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = effect->AnimationFrame * 600 + 0x800;
    RotMatrixYXZ(&D_801D30F0, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    fade = effect->AnimationFrame << 8;
    D_801D30EA[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801D30EA - 10);
    D_801EB1C0 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EB1C0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 16) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0320(void) {
    MATRIX rotation;
    MATRIX view;
    MATRIX matrix;
    MATRIX unused;
    VECTOR scale;
    SVECTOR angles;
    SVECTOR partAngles;
    Hari1000Data* effect;
    s16 frame;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame >= 15 || (u16)effect->AnimationFrame % 2 == 0) {
        angles.vx = effect->DepthBias;
        angles.vy = effect->DepthBias + 0x800;
        angles.vz = 0;
        RotMatrixYXZ(&angles, &rotation);
        scale.vx = scale.vy = scale.vz = effect->unk18;
        ScaleMatrix(&rotation, &scale);
        rotation.t[0] = effect->Pos.vx;
        rotation.t[1] = effect->Pos.vy;
        rotation.t[2] = effect->Pos.vz;
        CompMatrix(&g_BattleWorldView.m, &rotation, &view);
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        SetFarColor(0, 0, 0);
        D_801D3106[0] = D_801D30F8;
        frame = effect->AnimationFrame % 6;
        i = 0;
        ((ModelRenderDesc*)((u8*)D_801D3106 - 10))->model = D_801D311C[frame];
        D_801EB1C0 = func_800D29D4((ModelRenderDesc*)((u8*)D_801D3106 - 10), g_cDb->unk70, 12, D_801EB1C0);
        D_801D3116[0] = 0x1000 - (D_801D30F8 << 5);
        D_801EB1C0 = func_800D29D4((ModelRenderDesc*)((u8*)D_801D3116 - 10), g_cDb->unk70, 12, D_801EB1C0);
        D_801D313E[0] = 0x1000 - (D_801D30F8 << 5);
        D_801EB1C0 = func_800D29D4((ModelRenderDesc*)((u8*)D_801D313E - 10), g_cDb->unk70, 12, D_801EB1C0);
        angles.vx = effect->DepthBias;
        angles.vy = effect->DepthBias + 0x800;
        angles.vz = 0;
        RotMatrixYXZ(&angles, &rotation);
        for (; i < 3; i++) {
            partAngles.vx = 0x4D8;
            partAngles.vy = i * 0x555;
            partAngles.vz = 0;
            RotMatrixYXZ(&partAngles, &view);
            MulMatrix0(&rotation, &view, &matrix);
            ScaleMatrix(&matrix, &scale);
            matrix.t[0] = effect->Pos.vx;
            matrix.t[1] = effect->Pos.vy;
            matrix.t[2] = effect->Pos.vz;
            CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            D_801D313E[0] = 0x1000 - (D_801D30F8 << 5);
            D_801EB1C0 = func_800D29D4((ModelRenderDesc*)((u8*)D_801D313E - 10), g_cDb->unk70, 12, D_801EB1C0);
        }
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 15) {
            D_801D30F8 += 8;
        }
        if ((u32)((u16)effect->AnimationFrame - 15) < 5) {
            effect->Pos.vx += effect->Velocity.vx;
            effect->Pos.vy += effect->Velocity.vy;
            effect->Pos.vz += effect->Velocity.vz;
            effect->DepthBias += 0x80;
        }
        if ((u32)((u16)effect->AnimationFrame - 20) < 5) {
            effect->DepthBias += 0x80;
        }
        if (effect->AnimationFrame >= 25) {
            effect->DepthBias += 0x100;
            effect->unk18 -= 2000;
            effect->Pos.vy += 80;
            D_801D30F8 -= 4;
        }
        if (++effect->AnimationFrame == 40) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B07A0(void) {
    MATRIX rotation;
    MATRIX matrix;
    s32 flag;
    char unused[8]; // Original stack reservation.
    TriangleDetachedData* effect;
    SpriteRenderDesc* desc;
    s16 i;

    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x3000;
    RotMatrixYXZ(&effect->Rotation, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D314C[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D314C - 8);
    desc->frames = D_801D3150[effect->SpriteIndex];
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D3150[effect->SpriteIndex]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

extern s16 D_801D3158;
extern VECTOR D_801D315C;
extern s16 D_801D3176[3];
extern s32* D_801D317C[];

void func_801B091C(void) {
    MATRIX matrix;
    SVECTOR rotation;
    Hari1000Data* effect;
    ModelRenderDesc* desc;
    s16* color;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vy = effect->AnimationFrame << 6;
    rotation.vx = rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    D_801D315C.vx = D_801D315C.vz = 0x1800;
    ScaleMatrix(&matrix, &D_801D315C);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = 0;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    color = D_801D3176;
    *color = D_801D3158 * 6;
    desc = (ModelRenderDesc*)((u8*)color - 10);
    frame = effect->AnimationFrame % 4;
    desc->model = D_801D317C[frame];
    D_801EB1C0 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EB1C0);
    rotation.vy = -effect->AnimationFrame << 6;
    rotation.vx = rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    D_801D315C.vx = D_801D315C.vz = 0x2800;
    ScaleMatrix(&matrix, &D_801D315C);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = 0;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc->model = D_801D317C[(effect->AnimationFrame + 2) % 4];
    D_801EB1C0 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EB1C0);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 8) {
            D_801D3158++;
        }
        if (effect->AnimationFrame >= 13) {
            D_801D3158--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0BDC(void) {
    Hari1000Data* effect;
    TriangleDetachedData* slot;
    s16 nextFrame;
    s32 roll;
    s32 unk10Value;
    s16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, (s32)(s16)(rsin(effect->AnimationFrame * 0x66) * 4), 0);
    frameSlot = &D_801D3194;
    *frameSlot = effect->AnimationFrame % 2;
    D_801EB1C0 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801EB1C0);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0xC) {
            slot = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B07A0)];
            slot->Pos.vx = (u16)effect->Pos.vx;
            slot->Pos.vy = (u16)effect->Pos.vy;
            slot->Pos.vz = (u16)effect->Pos.vz;
            slot->Rotation.vy = 0;
            slot->Rotation.vx = 0;
            roll = rand();
            unk10Value = D_801D3198[effect->AnimationFrame] * 0x154;
            unk10Value += roll % 200;
            unk10Value -= 0x64;
            slot->Rotation.vz = unk10Value;
            slot->SpriteIndex = rand(roll / 200, unk10Value) % 2;
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0DC4(void) {
    s32 unused[12]; // The original stack frame reserves 48 unused bytes.
    Hari1000Data* effect;
    Hari1000Data* child;
    s16 i;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0320)];
            child->Pos.vy = -600;
            child->Pos.vx = 0;
            child->Pos.vz = -1700;
            child->Velocity.vx = (effect->Velocity.vx - child->Pos.vx) / 5;
            child->Velocity.vy = (-2000 - child->Pos.vy) / 5;
            child->Velocity.vz = (effect->Velocity.vz - child->Pos.vz) / 5;
            child->DepthBias = 0;
            child->unk18 = 0x6000;
            D_800F5B70.r = 0x20;
            D_800F5B70.g = D_800F5B70.b = 8;
            BattleFixedPointRampUpdateInit(0x1000, 20);
        }
        if (effect->AnimationFrame == 38) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B091C)];
            child->Pos.vx = effect->Velocity.vx;
            child->Pos.vy = effect->Velocity.vy;
            child->Pos.vz = effect->Velocity.vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0BDC)];
            child->Pos.vx = effect->Velocity.vx;
            child->Pos.vy = effect->Velocity.vy;
            child->Pos.vz = effect->Velocity.vz;
        }
        if (effect->AnimationFrame == 60) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B01A8)];
            child->Pos.vx = effect->Velocity.vx;
            child->Pos.vy = effect->Velocity.vy;
            child->Pos.vz = effect->Velocity.vz;
        }
        if (effect->AnimationFrame == 63) {
            func_800D5774(effect->FrameIndex);
            func_800BBA84(0x95, effect->FrameIndex, 0);
        }
        if ((u16)effect->AnimationFrame - 59U < 4) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
            child->Pos.vx = effect->Velocity.vx;
            child->Pos.vy = effect->Velocity.vy;
            child->Pos.vz = effect->Velocity.vz;
            child->Pos.vx += rand() % 600 - 300;
            child->Pos.vy += rand() % 600 - 300;
            child->Pos.vz += rand() % 600 - 300;
            child->Scale = rand() % 4;
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                child->Pos.vx = effect->Velocity.vx;
                child->Pos.vy = effect->Velocity.vy;
                child->Pos.vz = effect->Velocity.vz;
                child->Pos.vx += rand() % 1600 - 800;
                child->Pos.vy += rand() % 1600 - 800;
                child->Pos.vz += rand() % 1600 - 800;
                child->Scale = 4;
            }
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 80) {
            BattleFixedPointRampUpdateInit(0, 10);
            effect->StartFrame = -1;
        }
    }
}

void func_801B1280(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0DC4)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B1340(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B13BC, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B1280);
    func_800BBA84(0xFF, callbackArg, 0);
}
