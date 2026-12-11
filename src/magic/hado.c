//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    CVECTOR color;
    u16 frameIndex;
    s16 clutBias;
} SpriteRenderState;
typedef struct {
    s32 flags;
    u16 uvOffset;
    s16 color;
    s16 tpage;
    s16 clut;
} HadoModelRenderState;

extern HadoModelRenderState D_801D7190;
extern s16 D_801D7188;
extern s32 D_801D4EA8[];
extern s32 D_801D6C4C[];
extern u16 D_801031EA;

extern SpriteRenderState D_801D7168;

extern s32 D_801D6E5C;
extern u16 D_801D7160[2];
extern void* D_80163C74;
extern s16 g_BattleDetachedCursor;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern JinraiData g_BattleDetachedSlots[];
extern s32 D_801D6FD4;
extern u16 D_801D71A4[2];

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
extern u8 D_801D7234[2][0xC000];
extern void* D_801EF234;
extern Hari1000Data g_BattleEffectSlots[];
extern u_long D_801B19FC[];
extern CVECTOR D_800F5B70;
extern MATRIX D_801D7214;
extern SVECTOR D_801D7208;
extern SVECTOR D_801D7200;
extern VECTOR D_801D71D4;
extern s16 D_801D71EE[3];
extern s16 D_801D71D0;
extern SpriteRenderState D_801D71F8;
extern s32 D_801D2C28[];
extern s32 D_801D3BCC[];
extern s32 D_801D4B70[];
extern SVECTOR D_801D71C8;
extern s16 D_801D71C2[3];
extern s16 D_801D71B4;
extern s32 D_801D2160[];
extern s32 D_801D26C4[];

void func_801B13F4(void);
void func_801B10F0(void);
void func_801B08E8(void);
void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* m);
void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B1850(s32 targetMask, s32 callbackArg);
void func_801B1990();

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B1990(targetMask, callbackArg); }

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
    D_801EF234 = D_801D7234[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B04C8(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2800, 0);
    D_801D7160[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D7160 - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D6E5C) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0584(void) {
    MATRIX rotation;
    MATRIX matrix;
    SVECTOR rot;
    s32 flag;
    Hari1000Data* effect;
    SpriteRenderDesc* desc;
    s16 brightness;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    brightness = 8;
    if (effect->AnimationFrame >= 22) {
        brightness = 30 - effect->AnimationFrame;
    }
    rot.vx = rot.vy = 0;
    rot.vz = effect->Scale;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x2000;
    RotMatrixYXZ(&rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D7168.frameIndex = effect->DepthBias;
    D_801D7168.color.cd = brightness == 8 ? 0x2C : 0x2E;
    D_801D7168.color.r = D_801D7168.color.g = D_801D7168.color.b = brightness << 4;
    desc = (SpriteRenderDesc*)((u8*)&D_801D7168 - 4);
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
        effect->Scale += 0x200;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

extern SVECTOR D_801D7170;
extern s16 D_801D7182;
extern SpriteRenderState D_801D71AC;

void func_801B07A0(void) {
    MATRIX rotation;
    MATRIX matrix;
    VECTOR scale;
    Hari1000Data* effect;
    s16* frameSlot;
    s32 frameFixed;
    s32 scaleValue;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801D7170, &rotation);
    scaleValue = effect->AnimationFrame * 0x5DC;
    scale.vx = scale.vy = scale.vz = scaleValue;
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    frameFixed = effect->AnimationFrame << 8;
    frameSlot = &D_801D7182;
    *frameSlot = frameFixed;
    D_801EF234 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801EF234);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B08E8(void) {
    MATRIX rotation;
    MATRIX matrix;
    SVECTOR rot;
    char pad[0x18]; // The original stack frame reserves 24 unused bytes.
    VECTOR scale;
    Hari1000Data* effect;
    Hari1000Data* child;
    HadoModelRenderState* state;
    ModelRenderDesc* desc;
    s16 i;
    s16 angle;
    s16 radius;
    u16* camera;
    s32 cameraAngle;
    s32 shade;
    s32 cameraOffset;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vy = effect->AnimationFrame * 64;
    rot.vx = rot.vz = 0;
    RotMatrix(&rot, &rotation);
    scale.vx = scale.vy = scale.vz = effect->AnimationFrame * 300 + 4096;
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    state = &D_801D7190;
    desc = (ModelRenderDesc*)((u8*)state - 4);
    state->flags = 0x28;
    desc->model = D_801D4EA8;
    state->color = (u16)D_801D7188 << 3;
    D_801EF234 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EF234);
    state->flags = 0xA8;
    desc->model = D_801D6C4C;
    shade = D_801D7188 * 512;
    state->color = 4096 - shade;
    D_801EF234 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EF234);
    rot.vy = -effect->AnimationFrame * 64;
    rot.vx = rot.vz = 0;
    RotMatrix(&rot, &rotation);
    scale.vx = scale.vy = scale.vz = effect->AnimationFrame * 280 + 2048;
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    state->flags = 0x28;
    desc->model = D_801D4EA8;
    state->color = (u16)D_801D7188 << 3;
    D_801EF234 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EF234);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 22) {
            radius = effect->AnimationFrame * 80;
            for (i = 0; i < 6; i++) {
                angle = rand() % 4096;
                child = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B04C8)];
                child->Pos.vx = effect->Pos.vx + ((rcos(angle) * radius) >> 12);
                child->Pos.vz = effect->Pos.vz + ((rsin(angle) * radius) >> 12);
                child->Pos.vy = -150;
                child->DepthBias = 2;
            }
        }
        camera = &D_801031EA;
        cameraAngle = *camera - 8;
        cameraOffset = (s16)(effect->AnimationFrame % 2) << 4;
        *camera = cameraAngle + cameraOffset;
        if (effect->AnimationFrame >= 15) {
            D_801D7188--;
        }
        if (++effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0D04(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801D71A4[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D71A4 - 8);
    D_801EF234 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EF234);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D6FD4) {
            effect->StartFrame = -1;
        }
    }
}

// Attempt: one instruction short, with a smaller frame and register differences.
// Brightness and frame loads differ; saved in .broker/near/.
void func_801B0DC0(void) {
    Hari1000Data* effect;
    s16 brightness;
    s16 animFrame;
    u16* frameSlot;
    SpriteRenderDesc* desc;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    brightness = effect->AnimationFrame < 6 ? 4 : 10 - effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, (s16)(0x3000 - effect->AnimationFrame * 600), 0);
    frameSlot = &D_801D71AC.frameIndex;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    *frameSlot = effect->AnimationFrame % 2;
    D_801D71AC.color.r = D_801D71AC.color.g = D_801D71AC.color.b = brightness << 5;
    D_801EF234 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EF234);
    if (D_80062D98 == 0) {
        animFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 10) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0EF8(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    Hari1000Data* effect;
    ModelRenderDesc* desc;
    s32 fade;
    s16* color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D71C8, &matrix);
    MulMatrix0(&D_801D7214, &matrix, &matrix);
    scale.vx = scale.vz = 0x2000 - effect->AnimationFrame * 512;
    scale.vy = effect->unk18 * effect->AnimationFrame / 6;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    color = D_801D71C2;
    desc = (ModelRenderDesc*)((u8*)color - 10);
    desc->model = D_801D2160;
    fade = 0x1000 - (D_801D71B4 << 8);
    color[0] = fade;
    D_801EF234 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EF234);
    desc->model = D_801D26C4;
    D_801EF234 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EF234);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 7) {
            D_801D71B4 -= 2;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 10) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B10F0(void) {
    MATRIX matrix;
    MATRIX view;
    s32 flag;
    Hari1000Data* effect;
    SVECTOR* pos;
    ModelRenderDesc* desc;
    s16* color;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    pos = &D_801D7208;
    pos->vy = pos->vx = 0;
    pos->vz = effect->unk18 * effect->AnimationFrame / 6;
    D_801D7214.t[0] = effect->Pos.vx;
    D_801D7214.t[1] = effect->Pos.vy;
    D_801D7214.t[2] = effect->Pos.vz;
    SetRotMatrix(&D_801D7214);
    SetTransMatrix(&D_801D7214);
    RotTransSV(pos, pos, &flag);
    RotMatrixYXZ(&D_801D7200, &matrix);
    MulMatrix0(&D_801D7214, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801D71D4);
    matrix.t[0] = pos->vx;
    matrix.t[1] = pos->vy;
    matrix.t[2] = pos->vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    color = D_801D71EE;
    desc = (ModelRenderDesc*)((u8*)color - 10);
    desc->model = D_801D2C28;
    fade = (u16)D_801D71D0 << 4;
    color[0] = fade;
    D_801EF234 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EF234);
    desc->model = D_801D3BCC;
    D_801EF234 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EF234);
    desc->model = D_801D4B70;
    D_801EF234 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EF234);
    BattleSetBillboardMatrix(pos, 0x3000, 0);
    D_801D71F8.color.r = D_801D71F8.color.g = D_801D71F8.color.b = D_801D71D0 * 20;
    D_801D71F8.frameIndex = effect->AnimationFrame % 2;
    D_801EF234 = func_800D4D90((SpriteRenderDesc*)((u8*)&D_801D71F8 - 4), g_cDb->unk70, 12, D_801EF234);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 3) {
            D_801D71D0--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 10) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B13F4(void) {
    SVECTOR delta;
    VECTOR direction; // Original stack reservation.
    Hari1000Data* effect;
    Hari1000Data* child;
    s16 distance;
    s16 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0DC0)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            if (effect->AnimationFrame == 0) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0EF8)];
                child->Pos.vx = effect->Pos.vx;
                child->Pos.vy = effect->Pos.vy;
                child->Pos.vz = effect->Pos.vz;
                delta.vx = effect->Velocity.vx - child->Pos.vx;
                delta.vy = effect->Velocity.vy - child->Pos.vy;
                delta.vz = effect->Velocity.vz - child->Pos.vz;
                distance = SquareRoot0(delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz);
                child->unk18 = (distance * 0x1200) / 3000;
                child->Rotation = 0;
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B10F0)];
                child->Pos.vx = effect->Pos.vx;
                child->Pos.vy = effect->Pos.vy;
                child->Pos.vz = effect->Pos.vz;
                child->unk18 = distance;
                child->Rotation = 0;
            }
        }
        if ((u32)((u16)effect->AnimationFrame - 7) < 7) {
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0D04)];
                child->Pos.vx = effect->Velocity.vx + rand() % 1200 - 600;
                child->Pos.vy = effect->Velocity.vy + rand() % 1200 - 600;
                child->Pos.vz = effect->Velocity.vz + rand() % 1200 - 600;
            }
        }
        if (effect->AnimationFrame == 10) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B08E8)];
            child->Pos.vx = effect->Velocity.vx;
            child->Pos.vy = 0;
            child->Pos.vz = effect->Velocity.vz;
            child->DepthBias = 0;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B07A0)];
            child->Pos.vx = effect->Velocity.vx;
            child->Pos.vy = -300;
            child->Pos.vz = effect->Velocity.vz;
            for (i = 0; i < 20; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0584)];
                child->Pos.vx = effect->Velocity.vx;
                child->Pos.vz = effect->Velocity.vz;
                child->Pos.vy = 0;
                func_801B01CC(-250, 100, &child->Velocity);
                child->DepthBias = rand() % 7;
            }
            func_800BBA84(0x176, effect->FrameIndex, 0x40);
        }
        if (effect->AnimationFrame == 35) {
            func_800D5774(effect->FrameIndex);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 45) {
            effect->StartFrame = -1;
            BattleFixedPointRampUpdateInit(0, 10);
        }
    }
}

void func_801B1850(s32 targetMask, s32 callbackArg) {
    SVECTOR delta;
    JinraiData* effect;

    effect = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B13F4)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[6], &effect->SourcePos);
    BattleGetPartPosition(targetMask, g_BattleModels[targetMask].boneIndices[0], &effect->Pos);
    delta.vx = effect->Pos.vx - effect->SourcePos.vx;
    delta.vy = effect->Pos.vy - effect->SourcePos.vy;
    delta.vz = effect->Pos.vz - effect->SourcePos.vz;
    BattleMatrixFromDirection(&delta, &D_801D7214);
    effect->TargetIndex = targetMask;
    D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
    BattleFixedPointRampUpdateInit(0xC00, 10);
    func_800BBA84(0xFA, callbackArg, 0x40);
}

void func_801B1990(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B045C);
    BattleSetLoadTimToVram(D_801B19FC, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B1850);
}
