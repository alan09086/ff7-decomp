//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

s32 BattleDetachedRegister(void (*callback)(void));
#ifndef PLATFORM_PSYZ // PSY-Z declares it in libgte.h
void VectorNormalSS(SVECTOR* input, SVECTOR* output);
#endif
void func_801B07F0(void);
void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
extern SVECTOR D_801EEB60;
extern s16 D_801EEB5C;
extern s16 D_801EEB58;

MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);
void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* m);
extern SVECTOR D_801D6B3C;
extern VECTOR D_801D6A58;
extern SVECTOR D_801D6A78;
extern ModelRenderDesc D_801D6A68;
extern MATRIX D_801EEB90;
extern SVECTOR D_801D6B34;
extern VECTOR D_801D6B08;
extern ModelRenderDesc D_801D6B18;
extern SpriteRenderDesc D_801D6B28;
extern s32 D_801D35DC[];
extern s32 D_801D4580[];
extern s32 D_801D5524[];
extern SVECTOR D_801D6AD8;
extern s16 D_801D6AEA;
extern SVECTOR D_801D6B00;
extern ModelRenderDesc D_801D6AF0;
extern s32 D_801D5668[];
extern s32 D_801D5C6C[];
extern VECTOR D_801D6A94;
extern ModelRenderDesc D_801D6AA4;
extern s32* D_801D6AB4[];
extern SpriteRenderDesc D_801D6A80;
extern SpriteAnim* D_801D6A8C[];
extern s16 D_801D6A0C;
extern SVECTOR D_801EEB68;
extern SVECTOR D_801D6B44;
extern s32 D_801D6B4C;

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
extern u8 D_801D6B54[2][0xC000];
extern void* D_801EEB54;
extern Hari1000Data g_BattleEffectSlots[];

void func_801B22F0(s32 targetMask, s32 actor);

static void func_801B0000(s32 targetMask, s32 actor) { func_801B22F0(targetMask, actor); }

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
    D_801EEB54 = D_801D6B54[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

extern s16 D_801D6A1A;
extern SVECTOR D_801D6A20;

void func_801B04C8(void) {
    Hari1000Data* effect;
    s16* greyLevel;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B02FC(&effect->Pos, &D_801D6A20, (s16)(rsin(effect->AnimationFrame * 0x33) * 6), -0x3E8);
    SetFarColor(0, 0, 0);
    greyLevel = &D_801D6A1A;
    *greyLevel = rsin(effect->AnimationFrame * 0x33);
    D_801EEB54 = func_800D29D4((ModelRenderDesc*)((u8*)greyLevel - 0xA), g_cDb->unk70, 0xC, D_801EEB54);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

extern s16 D_801D6A32;

void func_801B05D4(void) {
    Hari1000Data* effect;
    s16* frameSlot;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, (s16)(rsin(effect->AnimationFrame * 0xC) * 6), -0x3E8);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801D6A32;
    *frameSlot = 0x1000 - ((s32)(rsin(effect->AnimationFrame * 0x19) << 0xC) >> 0xC);
    D_801EEB54 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), g_cDb->unk70, 0xC, D_801EEB54);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x50) {
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801D6A40;
extern SVECTOR D_801D6A50;

void func_801B06E4(void) {
    Hari1000Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B02FC(&effect->Pos, &D_801D6A50, (s16)((rsin(effect->AnimationFrame * 0x44) << 0xF) >> 0x10), -0x3E8);
    SetFarColor(0, 0, 0);
    D_801EEB54 = func_800D29D4(&D_801D6A40, g_cDb->unk70, 0xC, D_801EEB54);
    if (D_80062D98 == 0) {
        effect->Pos.vx = effect->Pos.vx + effect->Velocity.vx;
        effect->Pos.vy = effect->Pos.vy + effect->Velocity.vy;
        effect->Pos.vz = effect->Pos.vz + effect->Velocity.vz;
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B07F0(void) {
    MATRIX matrix;
    MATRIX rotationMatrix;
    MATRIX viewMatrix;
    Hari1000Data* effect;
    s16* frameSlot;
    ModelRenderDesc* desc;
    s16 nextFrame;
    u16 rotation;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixZYX(&effect->Velocity, &rotationMatrix);
    D_801D6B3C.vx = 0;
    D_801D6B3C.vy = 0;
    D_801D6B3C.vz = (u16)effect->Rotation;
    ApplyMatrixSV(&rotationMatrix, &D_801D6B3C, &D_801D6B3C);
    D_801D6B3C.vx = (u16)D_801D6B3C.vx + (u16)D_801EEB60.vx;
    D_801D6B3C.vy = (u16)D_801D6B3C.vy + D_801EEB60.vy;
    D_801D6B3C.vz += D_801EEB60.vz;
    RotMatrix(&D_801D6A78, &matrix);
    MulMatrix0(&rotationMatrix, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801D6A58);
    matrix.t[0] = (s32)D_801D6B3C.vx;
    matrix.t[1] = (s32)D_801D6B3C.vy;
    matrix.t[2] = (s32)(s16)D_801D6B3C.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801D6A68.color;
    desc = (ModelRenderDesc*)((u8*)frameSlot - 0xA);
    desc->color = rcos(effect->AnimationFrame * 0x44);
    D_801EEB54 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801EEB54);
    if (D_80062D98 == 0) {
        rotation = (u16)effect->Rotation - 0x215;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        effect->Rotation = rotation;
        if (nextFrame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B09E0(void) {
    Hari1000Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x4000, 0);
    D_801D6A80.frames = D_801D6A8C[effect->DepthBias];
    D_801D6A80.frameIndex = effect->AnimationFrame >> 1;
    D_801D6A80.color.r = D_801D6A80.color.g = D_801D6A80.color.b = effect->unk18 * 10;
    D_801EEB54 = func_800D4D90(&D_801D6A80, (u_long**)g_cDb->unk70, 12, D_801EEB54);
    if (D_80062D98 == 0) {
        effect->Velocity.vx -= effect->Velocity.vx / 8;
        effect->Velocity.vy -= effect->Velocity.vy / 8;
        effect->Velocity.vz -= effect->Velocity.vz / 8;
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        if (D_801D6A0C != 0) {
            effect->unk18--;
            if (effect->unk18 == 0) {
                effect->StartFrame = -1;
                return;
            }
            D_801D6B44.vx = effect->Pos.vx - D_801EEB68.vx;
            D_801D6B44.vy = effect->Pos.vy - D_801EEB68.vy;
            D_801D6B44.vz = 0;
            D_801D6B4C = SquareRoot0(D_801D6B44.vx * D_801D6B44.vx + D_801D6B44.vy * D_801D6B44.vy);
            if (D_801D6B4C == 0) {
                effect->StartFrame = -1;
                return;
            }
            if (D_801D6B4C < 2000) {
                D_801D6B4C = (2000 - D_801D6B4C) / 5;
                VectorNormalSS(&D_801D6B44, &D_801D6B44);
                effect->Pos.vx += (D_801D6B44.vx * D_801D6B4C) >> 12;
                effect->Pos.vy += (D_801D6B44.vy * D_801D6B4C) >> 12;
            }
        }
        frame = ++effect->AnimationFrame;
        if (frame >= D_801D6A8C[effect->DepthBias]->frameCount * 2) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0CC4(void) {
    MATRIX matrix;
    MATRIX viewMatrix;
    Hari1000Data* effect;
    long* scaleSlot;
    s16 frame;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleMatrixFromDirection(&effect->Velocity, &matrix);
    scaleSlot = &D_801D6A94.vz;
    *scaleSlot = ((s32)(rsin(effect->AnimationFrame << 7) << 0xC) >> 0xC) + 0x1000;
    ScaleMatrix(&matrix, (VECTOR*)((u8*)scaleSlot - 8));
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    SetFarColor(0, 0, 0);
    for (i = 0; i < 3; i++) {
        D_801D6AA4.model = D_801D6AB4[effect->DepthBias * 3 + i];
        D_801EEB54 = func_800D29D4(&D_801D6AA4, (u_long**)g_cDb->unk70, 0xC, D_801EEB54);
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        frame = ++effect->AnimationFrame;
        if ((frame == 8) || (effect->Pos.vy > 0)) {
            effect->StartFrame = -1;
        }
    }
}

extern s32 D_801D6758;
extern u16 D_801D6AD4;
extern s16 D_801D6AD6;
extern s16 g_BattleDetachedCursor;
extern Hari1000Data g_BattleDetachedSlots[];
extern s32 D_80163C74;

void func_801B0EA0(void) {
    Hari1000Data* effect;
    u16* frameSlot;
    u16 frame;

    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2800, 0);
    frameSlot = &D_801D6AD4;
    frame = effect->AnimationFrame;
    *frameSlot = frame;
    if (effect->DepthBias != 0) {
        *frameSlot = frame | 0x8000;
        D_801D6AD6 = 0x40;
    }
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Velocity.vx -= effect->Velocity.vx / 8;
        effect->Velocity.vy -= effect->Velocity.vy / 8;
        effect->Velocity.vz -= effect->Velocity.vz / 8;
        effect->Pos.vx = (u16)(effect->Pos.vx + (u16)effect->Velocity.vx);
        effect->Pos.vy = (u16)(effect->Pos.vy + (u16)effect->Velocity.vy);
        effect->Pos.vz = (u16)(effect->Pos.vz + (u16)effect->Velocity.vz);
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if ((s16)frame >= D_801D6758) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1004(void) {
    Hari1000Data* effect;
    MATRIX matrix;
    MATRIX viewMatrix;
    VECTOR scale;
    s16* greyLevel;
    ModelRenderDesc* desc;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame >= 3) {
        RotMatrixYXZ(&D_801D6AD8, &matrix);
        MulMatrix0(&D_801EEB90, &matrix, &matrix);
        scale.vx = scale.vy = scale.vz = 0x6000 - (effect->AnimationFrame * 0x258);
        ScaleMatrix(&matrix, &scale);
        matrix.t[0] = effect->Pos.vx;
        matrix.t[1] = effect->Pos.vy;
        matrix.t[2] = effect->Pos.vz;
        CompMatrix(&g_BattleWorldView.m, &matrix, &viewMatrix);
        SetRotMatrix(&viewMatrix);
        SetTransMatrix(&viewMatrix);
        SetFarColor(0, 0, 0);
        greyLevel = &D_801D6AEA;
        desc = (ModelRenderDesc*)((u8*)greyLevel - 0xA);
        desc->color = rsin(effect->AnimationFrame * 0x33);
        D_801EEB54 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801EEB54);
    }
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B118C(void) {
    MATRIX matrix;
    MATRIX viewMatrix;
    VECTOR scale;
    Hari1000Data* effect;
    ModelRenderDesc* desc;
    void* prim;
    s32 zoom;
    s32 step;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D6B00, &matrix);
    MulMatrix0(&D_801EEB90, &matrix, &matrix);
    zoom = 0x6000 - (effect->AnimationFrame * 0x1C2);
    scale.vx = scale.vz = zoom;
    step = effect->AnimationFrame;
    if (step >= 7) {
        step = 6;
    }
    scale.vy = step * 0x708;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    SetFarColor(0, 0, 0);
    D_801D6AF0.color = (u32)rsin(effect->AnimationFrame * 0x33) >> 1;
    desc = &D_801D6AF0;
    desc->model = D_801D5668;
    prim = func_800D29D4(desc, (u_long**)g_cDb->unk70, 0xC, D_801EEB54);
    D_801EEB54 = prim;
    desc->model = D_801D5C6C;
    D_801EEB54 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 0xC, prim);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1374(void) {
    MATRIX matrix;
    MATRIX viewMatrix;
    s32 unused[2]; // 8 bytes of frame that the function never uses
    Hari1000Data* effect;
    Hari1000Data* spawned;
    ModelRenderDesc* desc;
    s16* color;
    s8* colorSlot;
    s16 frame;
    u8 level;
    void* prim;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D6B34, &matrix);
    MulMatrix0(&D_801EEB90, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801D6B08);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    color = &D_801D6B18.color;
    desc = (ModelRenderDesc*)((u8*)color - 0xA);
    desc->color = (s16)((u32)rcos(effect->AnimationFrame * 0x33) >> 5);
    desc->model = D_801D35DC;
    prim = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801EEB54);
    D_801EEB54 = prim;
    desc->model = D_801D4580;
    prim = func_800D29D4(desc, g_cDb->unk70, 0xC, prim);
    D_801EEB54 = prim;
    desc->model = D_801D5524;
    D_801EEB54 = func_800D29D4(desc, g_cDb->unk70, 0xC, prim);
    BattleSetBillboardMatrix(&effect->Pos, 0x4000, 0);
    level = (u32)rsin(effect->AnimationFrame * 0x33) >> 5;
    colorSlot = (s8*)&D_801D6B28.color.r;
    *colorSlot = D_801D6B28.color.g = D_801D6B28.color.b = level;
    D_801D6B28.frameIndex = effect->AnimationFrame % 2;
    D_801EEB54 = func_800D4D90((SpriteRenderDesc*)((u8*)colorSlot - 4), g_cDb->unk70, 0xC, D_801EEB54);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B1004)];
        spawned->Pos.vx = effect->Pos.vx;
        spawned->Pos.vy = effect->Pos.vy;
        spawned->Pos.vz = effect->Pos.vz;
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 6) {
            effect->StartFrame = -1;
        }
    }
}

s32 func_800C4FC8(s32 r, s32 g, s32 b);

void func_801B1634(void) {
    Hari1000Data* effect;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale = (s32)(rsin(effect->AnimationFrame * 0x44) * 0xFF0) >> 0x10;
    D_80163C74 = func_800C4FC8(scale, scale, scale);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B16DC(void) {
    SVECTOR offset;
    SVECTOR rotation;
    MATRIX matrix;
    Hari1000Data* child;
    Hari1000Data* effect;
    s16 angle;
    s16 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B05D4)];
            child->Pos.vx = D_801EEB60.vx;
            child->Pos.vy = D_801EEB60.vy;
            child->Pos.vz = D_801EEB60.vz;
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = BattlePositionToStereoPan(&g_BattleModels[D_801EEB5C].rootTrans);
            g_AkaoCmd.params[1] = 0x2A8;
            AkaoExec();
        }
        if ((u16)effect->AnimationFrame < 20U) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B06E4)];
            child->Pos.vx = D_801EEB60.vx;
            child->Pos.vy = D_801EEB60.vy;
            child->Pos.vz = D_801EEB60.vz;
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = 4000;
            rotation.vx = rand() % 1600 - 800;
            rotation.vy = rand() % 1600 - 800;
            rotation.vz = 0;
            RotMatrix(&rotation, &matrix);
            ApplyMatrixSV(&matrix, &offset, &offset);
            child->Pos.vx += offset.vx;
            child->Pos.vy += offset.vy;
            child->Pos.vz += offset.vz;
            child->Velocity.vx = -offset.vx / 15;
            child->Velocity.vy = -offset.vy / 15;
            child->Velocity.vz = -offset.vz / 15;
        }
        if ((u16)effect->AnimationFrame - 10 < 15U) {
            for (i = 0; i < 4; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B07F0)];
                child->Velocity.vx = rand() % 1600 - 800;
                child->Velocity.vy = 0;
                child->Velocity.vz = rand() % 0x1000;
                child->Rotation = 8000;
            }
        }
        frame = effect->AnimationFrame;
        if ((u16)frame - 60 < 15U && (s16)(frame % 5) == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B04C8)];
            child->Pos.vx = D_801EEB60.vx;
            child->Pos.vy = D_801EEB60.vy;
            child->Pos.vz = D_801EEB60.vz;
        }
        if (effect->AnimationFrame == 30) {
            g_AkaoCmd.opcode = 0x29;
            g_AkaoCmd.params[0] = BattlePositionToStereoPan(&g_BattleModels[D_801EEB5C].rootTrans);
            g_AkaoCmd.params[1] = 0x12E;
            AkaoExec();
        }
        if ((u16)effect->AnimationFrame - 30 < 30U) {
            for (i = 0; i < 4; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0CC4)];
                angle = rand() % 0x1000;
                child->Pos.vx = D_801EEB60.vx + ((rcos(angle) * 600) >> 12);
                child->Pos.vy = D_801EEB60.vy + ((rsin(angle) * 600) >> 12);
                child->Pos.vz = D_801EEB60.vz;
                offset.vx = effect->Pos.vx + ((rcos(angle) * 2000) >> 12);
                offset.vy = 0;
                offset.vz = effect->Pos.vz - ((rsin(angle) * 2000) >> 12);
                offset.vx -= child->Pos.vx;
                offset.vy -= child->Pos.vy;
                offset.vz -= child->Pos.vz;
                VectorNormalSS(&offset, &offset);
                child->Velocity.vx = (offset.vx * 125) >> 9;
                child->Velocity.vy = (offset.vy * 125) >> 9;
                child->Velocity.vz = (offset.vz * 125) >> 9;
                child->DepthBias = rand() % 2;
                child->Scale = angle;
            }
        }
        if ((u16)effect->AnimationFrame - 35 < 15U) {
            for (i = 0; i < 3; i++) {
                child = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B0EA0)];
                rand();
                offset.vx = 0;
                offset.vy = -rand() % 1200;
                offset.vz = 0;
                rotation.vx = rand() % 0x800 - 0x400;
                rotation.vy = rand() % 0x1000;
                rotation.vz = 0;
                RotMatrixYXZ(&rotation, &matrix);
                ApplyMatrixSV(&matrix, &offset, &offset);
                child->Pos.vx = effect->Pos.vx + offset.vx;
                child->Pos.vy = effect->Pos.vy + offset.vy;
                child->Pos.vz = effect->Pos.vz + offset.vz;
                child->Velocity.vx = offset.vx / 4;
                child->Velocity.vy = offset.vy / 4;
                child->Velocity.vz = offset.vz / 4;
                child->DepthBias = rand() % 2;
            }
        }
        if ((u16)effect->AnimationFrame - 40 < 15U) {
            for (i = 0; i < 3; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B09E0)];
                rand();
                offset.vx = 0;
                offset.vy = -rand() % 1500;
                offset.vz = 0;
                rotation.vx = rand() % 0x800 - 0x400;
                rotation.vy = rand() % 0x1000;
                rotation.vz = 0;
                RotMatrixYXZ(&rotation, &matrix);
                ApplyMatrixSV(&matrix, &offset, &offset);
                child->Pos.vx = effect->Pos.vx + offset.vx;
                child->Pos.vy = effect->Pos.vy + offset.vy;
                child->Pos.vz = effect->Pos.vz + offset.vz;
                child->Velocity.vx = offset.vx / 4;
                child->Velocity.vy = offset.vy / 4;
                child->Velocity.vz = offset.vz / 4;
                child->DepthBias = rand() % 2;
                child->unk18 = 12;
            }
        }
        frame = effect->AnimationFrame;
        if (frame == 60) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B118C)];
            child->Pos.vx = D_801EEB60.vx;
            child->Pos.vy = D_801EEB60.vy;
            child->Pos.vz = D_801EEB60.vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1374)];
            child->Pos.vx = D_801EEB60.vx;
            child->Pos.vy = D_801EEB60.vy;
            child->Pos.vz = D_801EEB60.vz;
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = 1200;
            ApplyMatrixSV(&D_801EEB90, &offset, &child->Velocity);
            if (effect->AnimationFrame == frame) {
                D_801EEB68.vx = effect->Pos.vx;
                D_801EEB68.vy = -1000;
                D_801EEB68.vz = effect->Pos.vz;
                D_801D6A0C = 1;
            }
        }
        if (effect->AnimationFrame == 70) {
            BattleEffectRegister(func_801B1634);
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = BattlePositionToStereoPan(&g_BattleModels[D_801EEB5C].rootTrans);
            g_AkaoCmd.params[1] = 0x176;
            AkaoExec();
        }
        if (effect->AnimationFrame == 80) {
            g_AkaoCmd.opcode = 0x29;
            g_AkaoCmd.params[0] = 0;
            g_AkaoCmd.params[1] = 0;
            AkaoExec();
            for (i = 0; i < 10; i++) {
                if ((D_801EEB58 >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        frame = ++effect->AnimationFrame;
        if (frame == 90) {
            BattleFixedPointRampUpdateInit(0, 10);
            effect->StartFrame = -1;
        }
    }
}

extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B243C[];

void func_801B22F0(s32 targetMask, s32 actor) {
    SVECTOR offset;
    Hari1000Data* effect;

    BattleEffectRegister(func_801B045C);
    BattleSetLoadTimToVram(D_801B243C, 0, 0, 0);
    D_801EEB5C = actor;
    D_801EEB58 = targetMask;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B16DC)];
    effect->unk1E = actor;
    BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[9], &D_801EEB60);
    BattleEntityGetCenter(targetMask, &effect->Pos);
    offset.vx = (u16)effect->Pos.vx - (u16)D_801EEB60.vx;
    offset.vy = (u16)effect->Pos.vy - ((u16)D_801EEB60.vy + 0x320);
    offset.vz = (u16)effect->Pos.vz - (u16)D_801EEB60.vz;
    BattleMatrixFromDirection(&offset, &D_801EEB90);
    D_800F5B72 = 0;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    BattleFixedPointRampUpdateInit(0xE00, 0x14);
}
