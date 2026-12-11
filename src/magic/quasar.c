//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x0 */ s32 flags;
} QuasarModelFlags;

typedef struct {
    /* 0x0 */ s16 color;
    /* 0x2 */ s16 tpage;
    /* 0x4 */ s16 clut;
} QuasarModelColor;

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
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Scale;
    /* 0x16 */ s16 DepthBias;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 Rotation;
    /* 0x1C */ s16 FrameIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000Data;
extern s32 D_801D7344;
extern u16 D_801D7410[2];
extern void* D_801EF54C;
extern Hari1000Data g_BattleEffectSlots[];
extern u8 D_801D754C[2][0xC000];
extern u8 D_801D747C[4];
extern VECTOR D_801D7518;
extern s16 D_801D748E[];
extern u_long D_801B1540[];
extern s16 D_801EF550;
extern SVECTOR D_801EF554;
extern u8 D_80151918[];
extern MATRIX D_801EF55C;
extern SpriteRenderDesc D_801D7414;
extern VECTOR D_801D7424;
extern SpriteAnim D_801D70F0;
extern SpriteAnim D_801D7278;
extern u16* D_801D7470[];
extern void* D_80163C74;
extern s32 D_801D1680[];
extern s32 D_801D5EAC[];
extern s16 D_801D74BC;
extern QuasarModelFlags D_801D74C4;
extern s16 D_801D74CA;
extern s32* D_801D74D0[];
extern VECTOR D_801D7538;
extern s16 D_801EF57C;
void func_801B1318(void);
void func_801B1470();
void func_801B0F74(void);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B1470(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EF54C = D_801D754C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801D7410[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D7410 - 8);
    D_801EF54C = func_800D4D90(desc, g_cDb->unk70, 12, D_801EF54C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D7344) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0144(void) {
    // These locals retain the original stack frame around the two matrices.
    VECTOR pad0;
    MATRIX matrix;
    MATRIX pad1;
    MATRIX composed;
    Hari1000Data* effect;
    VECTOR* scale;
    s32* scaleY;
    s16 fade;
    s16 limit;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    fade = 8;
    if (effect->AnimationFrame >= 47) {
        fade = 55 - effect->AnimationFrame;
    }
    RotMatrix(&effect->Velocity, &matrix);
    MulMatrix0(&D_801EF55C, &matrix, &matrix);
    scaleY = &D_801D7424.vx;
    scale = (VECTOR*)(scaleY - 1);
    *scaleY = effect->unk18;
    D_801D7424.vy = 0x2000;
    scale->vx = 0x2000;
    ScaleMatrix(&matrix, scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    D_801D7414.frames = effect->DepthBias == 0 ? &D_801D70F0 : &D_801D7278;
    D_801D7414.frameIndex = D_801D7470[effect->DepthBias][effect->Scale];
    D_801D7414.color.r = D_801D7414.color.g = D_801D7414.color.b = ((u32)fade << 16) >> 12;
    D_80163C74 = func_800D4D90(&D_801D7414, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        limit = 12;
        if (effect->DepthBias == 0) {
            limit = 20;
        }
        if (++effect->Scale == limit) {
            effect->Scale -= 4;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 55) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0340(void) {
    s16 level;
    u8 fade;
    Hari1000Data* effect;
    s16 nextFrame;
    CVECTOR* color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    level = effect->AnimationFrame < 7 ? 8 : 0xF - effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, effect->unk18, 0);
    color = (CVECTOR*)&D_801D747C;
    fade = level << 4;
    D_801D747C[2] = fade;
    D_801D747C[1] = fade;
    color->r = fade;
    D_801EF54C = func_800D4D90((SpriteRenderDesc*)((u8*)color - 4), g_cDb->unk70, 12, D_801EF54C);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B045C(void) {
    SVECTOR rot;
    MATRIX view;
    MATRIX matrix;
    Hari1000Data* effect;
    ModelRenderDesc* desc;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = effect->AnimationFrame << 8;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &matrix);
    D_801D7518.vx = D_801D7518.vy = D_801D7518.vz = (effect->AnimationFrame << 8) + 0x1000;
    ScaleMatrix(&matrix, &D_801D7518);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    fade = 0x80 - (effect->AnimationFrame * 6);
    D_801D748E[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801D748E - 10);
    D_801EF54C = func_800D29D4(desc, g_cDb->unk70, 12, D_801EF54C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801D7494;
extern s32* D_801D74A4[];
extern VECTOR D_801D7528;

void func_801B05B0(void) {
    SVECTOR rotation;
    MATRIX composed;
    MATRIX matrix;
    VECTOR* scale;
    Hari1000Data* effect;
    Hari1000Data* child;
    s16 frame;
    s16 scaleValue;
    s16 childX;
    s16 fade;
    s16 fadeFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    fadeFrame = effect->AnimationFrame;
    fade = fadeFrame < 12 ? 8 : 20 - fadeFrame;
    rotation.vx = 0;
    rotation.vy = (u16)effect->AnimationFrame << 9;
    rotation.vz = (u16)effect->AnimationFrame << 8;
    RotMatrixYXZ(&rotation, &matrix);
    scaleValue = effect->unk18;
    scale = &D_801D7528;
    D_801D7528.vz = scaleValue;
    D_801D7528.vy = scaleValue;
    scale->vx = scaleValue;
    ScaleMatrix(&matrix, scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    D_801D7494.model = D_801D74A4[effect->DepthBias];
    D_801D7494.color = fade << 4;
    D_801EF54C = func_800D29D4(&D_801D7494, g_cDb->unk70, 12, D_801EF54C);
    if (D_80062D98 != 0) {
        return;
    }
    {
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Velocity.vz;
        effect->unk18 = (u16)effect->unk18 + 0x80;
        if (effect->Pos.vy >= -99) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B045C)];
            childX = effect->Pos.vx;
            child->Pos.vy = 0;
            child->Pos.vx = childX;
            child->Pos.vz = effect->Pos.vz;
            effect->StartFrame = -1;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B07BC(void) {
    SVECTOR rotation;
    SVECTOR velocity;
    MATRIX composed;
    MATRIX matrix;
    s32 flag;
    Hari1000Data* effect;
    Hari1000Data* child;
    QuasarModelFlags* flags;
    ModelRenderDesc* desc;
    s16 modelIndex;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = rotation.vy = rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    D_801D7538.vx = D_801D7538.vy = D_801D7538.vz = 0x1000;
    ScaleMatrix(&matrix, &D_801D7538);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    flags = &D_801D74C4;
    flags->flags = MODEL_SEMI_TRANS;
    // The descriptor tail field preserves the original color store order.
    ((QuasarModelColor*)&D_801D74CA)->color = (u16)D_801D74BC << 4;
    desc = (ModelRenderDesc*)((u8*)flags - 4);
    modelIndex = effect->AnimationFrame % 10;
    desc->model = D_801D74D0[modelIndex];
    D_801EF54C = func_800D29D4(desc, g_cDb->unk70, 12, D_801EF54C);

    rotation.vx = 0;
    rotation.vy = (u16)effect->AnimationFrame << 9;
    rotation.vz = (u16)effect->AnimationFrame << 8;
    RotMatrixYXZ(&rotation, &matrix);
    D_801D7538.vx = D_801D7538.vy = D_801D7538.vz = 0x1000;
    ScaleMatrix(&matrix, &D_801D7538);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    desc->model = D_801D5EAC;
    D_801D74CA = ((rand() % 64 + 64) * D_801D74BC) / 8;
    D_801EF54C = func_800D29D4(desc, g_cDb->unk70, 12, D_801EF54C);

    rotation.vx = 0;
    rotation.vy = (u16)effect->AnimationFrame << 6;
    rotation.vz = (u16)effect->AnimationFrame << 6;
    RotMatrixYXZ(&rotation, &matrix);
    D_801D7538.vx = D_801D7538.vy = D_801D7538.vz = 0x1000;
    ScaleMatrix(&matrix, &D_801D7538);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    SetFarColor(0, 0, 0);
    flags->flags = MODEL_DEPTH_CUE;
    desc->model = D_801D1680;
    D_801D74CA = 0x1000 - (D_801D74BC * 0x200);
    D_801EF54C = func_800D29D4(desc, g_cDb->unk70, 12, D_801EF54C);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 8) {
            D_801D74BC = (u16)D_801D74BC + 1;
        }
        if (effect->AnimationFrame >= 43) {
            D_801D74BC = (u16)D_801D74BC - 1;
        }
        if (!((u16)effect->AnimationFrame & 1)) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0340)];
            child->Pos.vx = (u16)effect->Pos.vx;
            child->Pos.vy = (u16)effect->Pos.vy;
            child->Pos.vz = (u16)effect->Pos.vz;
            child->unk18 = rand() % 0x800 + 0x800;
            rotation.vx = rand() % 0x400 - 0x200;
            rotation.vy = rand() % 0x400 - 0x200;
            rotation.vz = 0;
            RotMatrix(&rotation, &matrix);
            MulMatrix(&matrix, &D_801EF55C);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            velocity.vx = 0;
            velocity.vy = 0;
            velocity.vz = D_801EF57C / 15;
            RotTransSV(&velocity, &child->Velocity, &flag);
        }
        frame = effect->AnimationFrame % 3;
        if (frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B05B0)];
            child->Pos.vx = (u16)effect->Pos.vx;
            child->Pos.vy = (u16)effect->Pos.vy;
            child->Pos.vz = (u16)effect->Pos.vz;
            modelIndex = rand() % 6;
            child->unk18 = 0x800;
            child->DepthBias = modelIndex;
            rotation.vx = rand() % 0x200 - 0x100;
            rotation.vy = rand() % 0x200 - 0x100;
            rotation.vz = 0;
            RotMatrix(&rotation, &matrix);
            MulMatrix(&matrix, &D_801EF55C);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            velocity.vx = 0;
            velocity.vy = 0;
            velocity.vz = D_801EF57C / 15;
            RotTransSV(&velocity, &child->Velocity, &flag);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 50) {
            effect->StartFrame = -1;
        }
    }
}

extern u8 D_801D74FC[];
extern s16 D_801D7504;

void func_801B0E88(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;
    s16 frame;
    s16 fade;
    s16 remaining;
    s16 delta;
    CVECTOR* color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->unk18, 0);
    fade = D_801D7504 * 8;
    color = (CVECTOR*)&D_801D74FC;
    desc = (SpriteRenderDesc*)((u8*)color - 4);
    D_801D74FC[2] = fade;
    D_801D74FC[1] = fade;
    color->r = fade;
    D_801EF54C = func_800D4D90(desc, g_cDb->unk70, 12, D_801EF54C);
    if (D_80062D98 == 0) {
        remaining = D_801D7504;
        delta = effect->AnimationFrame;
        frame = effect->unk18;
        remaining--;
        frame += 0x800;
        delta++;
        effect->AnimationFrame = delta;
        effect->unk18 = frame;
        D_801D7504 = remaining;
        if (delta == 0x10) {
            effect->StartFrame = -1;
        }
    }
}

void BattleMatrixFromDirection(SVECTOR* direction, MATRIX* matrix);
void func_801B07BC(void);
extern u8 D_801D750C[4];
extern u16 D_801D7510;
extern u16 D_801D7514;
extern s16 D_801D7516;

void func_801B0F74(void) {
    SVECTOR direction;
    Hari1000Data* effect;
    Hari1000Data* child;
    SpriteRenderDesc* desc;
    CVECTOR* color;
    u16* frameSlot;
    s16 scale;
    s16 frame;
    s16 i;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale = ((rsin(effect->AnimationFrame * 0x300) << 11) >> 12) + 0x3000;
    BattleSetBillboardMatrix(&effect->Pos, scale, 0);
    frameSlot = &D_801D7510;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    color = (CVECTOR*)D_801D750C;
    fade = D_801D7516;
    fade <<= 3;
    *frameSlot = D_801D7514;
    D_801D750C[2] = fade;
    D_801D750C[1] = fade;
    color->r = fade;
    D_801EF54C = func_800D4D90(desc, g_cDb->unk70, 12, D_801EF54C);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 15) {
            effect->Pos.vy = (u16)effect->Pos.vy - 100;
        }
        if (effect->AnimationFrame == 15) {
            D_801D7514 += 1;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0E88)];
            child->Pos.vx = (u16)effect->Pos.vx;
            child->Pos.vy = (u16)effect->Pos.vy;
            child->Pos.vz = (u16)effect->Pos.vz;
            child->unk18 = 0x800;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B07BC)];
            child->Pos.vx = (u16)effect->Pos.vx;
            child->Pos.vy = (u16)effect->Pos.vy;
            child->Pos.vz = (u16)effect->Pos.vz;
            direction.vx = (u16)D_801EF554.vx - (u16)effect->Pos.vx;
            direction.vy = (u16)D_801EF554.vy - (u16)effect->Pos.vy;
            direction.vz = (u16)D_801EF554.vz - (u16)effect->Pos.vz;
            BattleMatrixFromDirection(&direction, &D_801EF55C);
            D_801EF57C = SquareRoot0(
                (direction.vx * direction.vx) + (direction.vy * direction.vy) + (direction.vz * direction.vz));
            for (i = 0; i < 10; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0144)];
                child->Pos.vx = (u16)effect->Pos.vx;
                child->Pos.vy = (u16)effect->Pos.vy;
                child->Pos.vz = (u16)effect->Pos.vz;
                child->unk18 = (D_801EF57C << 12) / 2000;
                child->Velocity.vx = rand() % 0x400 - 0x200;
                child->Velocity.vy = rand() % 0x400 + 0x200;
                child->Velocity.vz = 0x400;
                child->Scale = rand() % 8;
                child->DepthBias = i % 2;
            }
        }
        if (effect->AnimationFrame >= 16) {
            D_801D7516 = (u16)D_801D7516 - 1;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1318(void) {
    s32 unused[14]; // 56 bytes of frame that the function never uses
    Hari1000Data* effect;
    Hari1000Data* newEffect;
    s16* depth;
    s16 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0F74)];
            newEffect->Pos.vx = effect->Pos.vx;
            newEffect->Pos.vy = effect->Pos.vy;
            depth = &newEffect->Pos.vz;
            *depth = effect->Pos.vz;
            D_800F5B74 = 0x1000;
        }
        if (effect->AnimationFrame == 0xD) {
            func_800D5138(2);
        }
        if (effect->AnimationFrame == 0xF) {
            BattleFixedPointRampReconfigure(0xF);
        }
        if (effect->AnimationFrame == 0x46) {
            for (i = 0; i < 10; i++) {
                if ((D_801EF550 >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x50) {
            BattleFixedPointRampUpdateInit(0, 0x14);
            effect->StartFrame = -1;
        }
    }
}

void func_801B1470(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B1540, 0, 0, 0);
    D_801EF550 = targetMask;
    BattleGetPartPosition(
        callbackArg, D_80151918[callbackArg * 0xB9C], &g_BattleEffectSlots[BattleEffectRegister(func_801B1318)].Pos);
    BattleEntityGetCenter(targetMask, &D_801EF554);
    func_800BBA84(0x131, callbackArg, 0);
}
