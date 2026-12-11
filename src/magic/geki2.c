//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

extern SVECTOR D_801D3A40;
extern VECTOR D_801D3A30;
extern ModelRenderDesc D_801D3A48;
extern SVECTOR D_801D3A18;
extern VECTOR D_801D3AFC;
extern s16 D_801D3A2A;

extern SVECTOR D_801D3ABC;
extern VECTOR D_801D3A9C;
extern s16 D_801D3AB6;

extern u16 D_801031EA;
extern s16 D_801D3AC4[8];
extern s16 D_801D3AD4[8];
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B19F8[];
extern s16 D_801EBB10;

void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
s32 BattleDetachedRegister(void (*callback)(void));
void func_801B06F8(void);
void func_801B09E8(void);
void func_801B0B6C(void);
void func_801B0F38(void);
void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern s32 D_801D3908;
extern u16 D_801D3A06;
extern s16 D_801D3A00;
extern SVECTOR D_801D3AF4;
extern s32 D_801D3840;
extern u16 D_801D39F4;
extern u16 D_801D3A14[2];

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
extern u8 D_801D3B0C[2][0xC000];
extern void* D_801EBB0C;
extern VECTOR D_801D3A58;
extern VECTOR D_801D3AE4;
extern ModelRenderDesc D_801D39CC;
extern s32* D_801D39DC[];
extern ModelRenderDesc D_801D3A68;
extern s32* D_801D3A78[];
extern SVECTOR D_801D3A88;

extern Hari1000Data g_BattleEffectSlots[];
extern Hari1000Data g_BattleDetachedSlots[];
extern s16 g_BattleDetachedCursor;
extern SpriteRenderDesc D_801D3A90;
extern void* D_80163C74;

void func_801B18DC(s32 targetMask, s32 actor);

static void func_801B0000(s32 targetMask, s32 actor) { func_801B18DC(targetMask, actor); }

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
    D_801EBB0C = D_801D3B0C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B04C8(void) {
    MATRIX localMatrix;
    MATRIX viewMatrix;
    SVECTOR rotation;
    Hari1000Data* effect;
    ModelRenderDesc* desc;
    s32 scale;
    s16 frame;
    s32* model;

    rotation.vz = 0;
    rotation.vx = 0;
    rotation.vy = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rotation, &localMatrix);
    scale = effect->AnimationFrame * 0x280;
    D_801D3AE4.vx = D_801D3AE4.vy = D_801D3AE4.vz = scale;
    ScaleMatrix(&localMatrix, &D_801D3AE4);
    localMatrix.t[0] = effect->Pos.vx;
    localMatrix.t[1] = effect->Pos.vy;
    localMatrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &localMatrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    desc = &D_801D39CC;
    model = D_801D39DC[(s16)(effect->AnimationFrame % 4)];
    desc->flags = 0x28;
    desc->model = model;
    desc->color = (s16)((u32)rcos(effect->AnimationFrame * 0x44) >> 5);
    D_801EBB0C = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801EBB0C);
    desc->model = D_801D39DC[(effect->AnimationFrame + 1) % 4];
    desc->color = (s16)((u32)(rcos(effect->AnimationFrame * 0x44) * 3) >> 7);
    D_801EBB0C = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801EBB0C);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B06F8(void) {
    Hari1000Data* effect;
    u16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x1800, 0);
    frameSlot = &D_801D39F4;
    *frameSlot = effect->AnimationFrame;
    D_801EBB0C = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801EBB0C);
    if (D_80062D98 == 0) {
        effect->Velocity.vy -= effect->Velocity.vy / 4;
        effect->Pos.vy += effect->Velocity.vy;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D3840) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B07DC(void) {
    MATRIX matrix;
    s32 flag;
    Hari1000Data* effect;
    u16* rotation;
    s16* frameSlot;
    s16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation = &D_801D3A06;
    *rotation = effect->Rotation;
    RotMatrixYXZ(&effect->Velocity, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    RotTransSV((SVECTOR*)((u8*)rotation - 2), &D_801D3AF4, &flag);
    BattleSetBillboardMatrix(&D_801D3AF4, 0x1200, 0);
    frameSlot = &D_801D3A00;
    *frameSlot = (s16)((s32)((u16)effect->AnimationFrame << 0x10) >> 0x11);
    D_801EBB0C = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801EBB0C);
    if (D_80062D98 == 0) {
        effect->Velocity.vx = (u16)effect->Velocity.vx + (u16)effect->Scale;
        scale = effect->Scale;
        effect->Scale = scale - scale / 4;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D3840 * 2) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0930(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2800, 0);
    D_801D3A14[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D3A14 - 8);
    D_801EBB0C = func_800D4D90(desc, g_cDb->unk70, 12, D_801EBB0C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D3908) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B09E8(void) {
    MATRIX matrix;
    MATRIX rotation;
    Hari1000Data* effect;
    s16 nextFrame;
    s32 sinScale;
    s16* color;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D3A18, &rotation);
    sinScale = (s32)(rsin(effect->AnimationFrame * 0x44) << 0xF) >> 0xC;
    D_801D3AFC.vx = D_801D3AFC.vz = sinScale;
    D_801D3AFC.vy = (s32)(rcos(effect->AnimationFrame * 0x44) << 0xB) >> 0xC;
    ScaleMatrix(&rotation, &D_801D3AFC);
    rotation.t[0] = (s32)effect->Pos.vx;
    rotation.t[1] = (s32)effect->Pos.vy;
    rotation.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    color = &D_801D3A2A;
    desc = (ModelRenderDesc*)((u8*)color - 0xA);
    desc->color = (u32)rcos(effect->AnimationFrame * 0x44) >> 5;
    D_801EBB0C = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801EBB0C);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0B6C(void) {
    MATRIX worldMatrix;
    MATRIX localMatrix;
    Hari1000Data* effect;
    s16* slot;
    s32 scale;
    s16 frame;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D3A40, &localMatrix);
    scale = effect->unk18;
    D_801D3A30.vx = D_801D3A30.vz = scale;
    ScaleMatrix(&localMatrix, &D_801D3A30);
    localMatrix.t[0] = effect->Pos.vx;
    localMatrix.t[1] = effect->Pos.vy;
    localMatrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &localMatrix, &worldMatrix);
    SetRotMatrix(&worldMatrix);
    SetTransMatrix(&worldMatrix);
    SetFarColor(0, 0, 0);
    fade = rsin(effect->AnimationFrame * 0x33);
    slot = &D_801D3A48.color;
    ((ModelRenderDesc*)(slot - 5))->color = fade;
    D_801EBB0C = func_800D29D4((ModelRenderDesc*)(slot - 5), g_cDb->unk70, 12, D_801EBB0C);
    if (D_80062D98 == 0) {
        effect->Rotation -= effect->Rotation / 16;
        effect->unk18 += effect->Rotation;
        frame = ++effect->AnimationFrame;
        if (frame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0CDC(void) {
    MATRIX combined;
    MATRIX object;
    Hari1000Data* effect;
    s16* frameSlot;
    ModelRenderDesc* desc;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D3A88, &object);
    scale = effect->AnimationFrame << 9;
    D_801D3A58.vx = D_801D3A58.vz = scale;
    ScaleMatrix(&object, &D_801D3A58);
    object.t[0] = (s32)effect->Pos.vx;
    object.t[1] = (s32)effect->Pos.vy;
    object.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &object, &combined);
    SetRotMatrix(&combined);
    SetTransMatrix(&combined);
    frameSlot = &D_801D3A68.color;
    *frameSlot = 0x80 - (effect->AnimationFrame * 6);
    desc = (ModelRenderDesc*)((u8*)frameSlot - 0xA);
    desc->model = D_801D3A78[(s16)(effect->AnimationFrame % 4)];
    D_801EBB0C = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801EBB0C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0E48(void) {
    Hari1000Data* effect;
    u16* frameSlot;
    s16 frame;
    u8 shade;

    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    frameSlot = &D_801D3A90.frameIndex;
    *frameSlot = effect->DepthBias;
    shade = (u32)rcos(effect->AnimationFrame << 6) >> 5;
    D_801D3A90.color.b = shade;
    D_801D3A90.color.g = shade;
    D_801D3A90.color.r = shade;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vy = (u16)(effect->Pos.vy - 0x12C);
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x10) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0F38(void) {
    MATRIX matrix;
    MATRIX rotation;
    Hari1000Data* effect;
    s32 size;
    s16* color;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D3ABC, &rotation);
    size = (effect->AnimationFrame * 0x190) + 0x800;
    D_801D3A9C.vx = D_801D3A9C.vz = size;
    D_801D3A9C.vy = ((s32)(rcos(effect->AnimationFrame * 0x44) << 0xA) >> 0xC) + 0x400;
    ScaleMatrix(&rotation, &D_801D3A9C);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    color = &D_801D3AB6;
    desc = (ModelRenderDesc*)(color - 5);
    desc->color = (u32)rcos(effect->AnimationFrame * 0x44) >> 5;
    D_801EBB0C = func_800D29D4(desc, (u_long**)g_cDb->unk70, 0xC, D_801EBB0C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B10BC(void) {
    s32 unused[12]; // Original stack reservation.
    Hari1000Data* effect;
    Hari1000Data* child;
    u16 animationFrame;
    u16 emissionFrame;
    u16* shake;
    u16 cameraHeight;
    s32 offset;
    s16 frame;
    s16 i;
    s16 j;
    s16 angle;
    s16 radius;
    s32 rotation;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 5) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B04C8)];
            child->Pos.vx = 0;
            child->Pos.vy = 0;
            child->Pos.vz = 0;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0CDC)];
            child->Pos.vx = 0;
            child->Pos.vy = 0;
            child->Pos.vz = 0;
            for (i = 0; i < 7; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B6C)];
                child->Pos.vx = 0;
                child->Pos.vy = D_801D3AD4[i];
                child->Pos.vz = 0;
                child->unk18 = D_801D3AC4[i];
                child->Rotation = D_801D3AC4[i] / 3;
            }
        }
        animationFrame = effect->AnimationFrame;
        if ((u32)((animationFrame + 0xFFFB) & 0xFFFF) < 15) {
            if ((s16)((s16)animationFrame % 3) == 0) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B09E8)];
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 0;
            }
            emissionFrame = effect->AnimationFrame;
            if ((u32)((emissionFrame + 0xFFFB) & 0xFFFF) < 15) {
                radius = (s16)emissionFrame * 360;
                for (i = 0; i < 2; i++) {
                    child = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B0E48)];
                    angle = rand() % 4096;
                    child->Pos.vx = (rcos(angle) * radius) >> 12;
                    child->Pos.vz = (rsin(angle) * radius) >> 12;
                    child->Pos.vy = 0;
                    child->DepthBias = rand() % 6;
                }
                for (i = 0; i < 8; i++) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B06F8)];
                    angle = rand() % 4096;
                    child->Pos.vx = (rcos(angle) * radius) >> 12;
                    child->Pos.vz = (rsin(angle) * radius) >> 12;
                    child->Pos.vy = 0;
                    child->Velocity.vx = 0;
                    child->Velocity.vy = -200;
                    child->Velocity.vz = 0;
                }
            }
        }
        if (effect->AnimationFrame == 25) {
            func_800BBA84(250, -1, 64);
        }
        if ((u32)((u16)effect->AnimationFrame - 25) < 4 && !(effect->AnimationFrame & 1)) {
            for (i = 0; i < 10; i++) {
                if ((D_801EBB10 >> i) & 1) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0F38)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &child->Pos);
                    child->Pos.vy = 0;
                }
            }
        }
        if ((u32)((u16)effect->AnimationFrame - 26) < 4) {
            for (i = 0; i < 10; i++) {
                for (j = 0; j < 2; j++) {
                    if ((D_801EBB10 >> i) & 1) {
                        child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0930)];
                        BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &child->Pos);
                        child->Pos.vx = (s16)(child->Pos.vx - 600) + rand() % 1200;
                        child->Pos.vy = (s16)(child->Pos.vy - 600) + rand() % 1200;
                        child->Pos.vz = (s16)(child->Pos.vz - 600) + rand() % 1200;
                    }
                }
            }
        }
        if ((u32)((u16)effect->AnimationFrame - 26) < 11) {
            for (i = 0; i < 10; i++) {
                if ((D_801EBB10 >> i) & 1) {
                    for (j = 0; j < 2; j++) {
                        child = &g_BattleEffectSlots[BattleEffectRegister(func_801B07DC)];
                        BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &child->Pos);
                        rotation = rand() % 200 + 500;
                        child->Scale = 320;
                        child->Velocity.vx = 0;
                        child->Rotation = rotation;
                        child->Pos.vy = -rotation - 200;
                        child->Velocity.vy = rand();
                        child->Velocity.vz = 0;
                    }
                }
            }
        }
        if (effect->AnimationFrame == 26) {
            for (i = 0; i < 10; i++) {
                if ((D_801EBB10 >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        frame = effect->AnimationFrame;
        if (frame < 48) {
            shake = &D_801031EA;
            cameraHeight = *shake + 32;
            offset = (s16)(frame % 2) * 64;
            *shake = cameraHeight - offset;
        }
        if (effect->AnimationFrame == 39) {
            BattleFixedPointRampUpdateInit(0, 16);
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 55) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B18DC(s32 targetMask, s32 actor) {
    Hari1000Data* effect;

    BattleEffectRegister(func_801B045C);
    BattleSetLoadTimToVram(D_801B19F8, 0, 0, 0);
    D_801EBB10 = targetMask;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B10BC)];
    BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[0], &effect->Pos);
    BattleEntityGetCenter(targetMask, &effect->Velocity);
    g_AkaoCmd.opcode = 0x21;
    g_AkaoCmd.params[0] = 0x40;
    g_AkaoCmd.params[1] = 0x173;
    g_AkaoCmd.params[2] = 0x7C;
    AkaoExec();
    D_800F5B72 = 0;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    BattleFixedPointRampUpdateInit(0x1000, 0x10);
}
