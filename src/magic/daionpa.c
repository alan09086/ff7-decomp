//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "../battle/battle.h"

extern u8 D_801D44B4[2][0xC000];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Kind;
    /* 0x16 */ s16 DepthBias;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 Rotation;
    /* 0x1C */ s16 FrameIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000Data;
extern s16 D_801D443E[3];
extern u16 D_801D4418[2];
extern SpriteAnim* D_801D441C[];
extern SpriteRenderDesc D_801D4470;
extern SpriteAnim* D_801D447C[];
extern SVECTOR D_801D4444;
extern void* D_801EC4B4;
extern Hari1000Data g_BattleEffectSlots[];

extern s32 D_801EC4B8;
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0D98(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0D98(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EC4B4 = D_801D44B4[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x1800, 0);
    D_801D4418[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D4418 - 8);
    desc->frames = D_801D441C[effect->Kind];
    D_801EC4B4 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EC4B4);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D441C[effect->Kind]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B01AC(void) {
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
    RotMatrixYXZ(&D_801D4444, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    fade = effect->AnimationFrame << 8;
    D_801D443E[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801D443E - 10);
    D_801EC4B4 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EC4B4);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 15) {
            effect->StartFrame = -1;
        }
    }
}

void ReadGeomOffset(s32* x, s32* y);
extern s16 D_801D444C;
extern s32 D_801D4454;
extern s16 D_801D446A;
extern s32 D_801D44AC;
extern s32 D_801D44B0;

void func_801B0324(void) {
    MATRIX matrix;
    s32 unused[8]; // 32 bytes of frame that the function never uses
    SVECTOR rot;
    Hari1000Data* effect;
    s32* scale;
    s16* slot;
    s16 nextFrame;
    s32 biasedFrame;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    ReadGeomOffset(&D_801D44AC, &D_801D44B0);
    SetGeomOffset(0xA0, 0x64);
    scale = &D_801D4454;
    frame = effect->AnimationFrame;
    rot.vx = 0x400;
    *scale = (frame * 0x12C) + 0x2000;
    rot.vy = (u16)effect->AnimationFrame << 5;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    ScaleMatrix(&matrix, (VECTOR*)(scale - 1));
    matrix.t[0] = 0;
    matrix.t[1] = 0;
    matrix.t[2] = 0x1F40;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    slot = &D_801D446A;
    biasedFrame = D_801D444C;
    *slot = 0x1000 - (biasedFrame << 8);
    D_801EC4B4 = func_800D29D4((ModelRenderDesc*)((u8*)slot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801EC4B4);
    SetGeomOffset(D_801D44AC, D_801D44B0);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 8) {
            D_801D444C = (u16)D_801D444C + 1;
        }
        if (effect->AnimationFrame >= 0x17) {
            D_801D444C = (u16)D_801D444C - 1;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B04FC(void) {
    MATRIX matrix;
    MATRIX rotation;
    SVECTOR rot;
    s32 flag;
    Hari1000Data* effect;
    s16 brightness;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = rot.vy = 0;
    rot.vz = effect->AnimationFrame << 8;
    for (i = 0; i < 3; i++) {
        matrix.m[i][0] = matrix.m[i][1] = matrix.m[i][2] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x1400;
    RotMatrixYXZ(&rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    if (effect->AnimationFrame >= 12) {
        brightness = 20 - effect->AnimationFrame;
    } else {
        brightness = 8;
    }
    D_801D4470.frames = D_801D447C[effect->Kind];
    D_801D4470.color.r = D_801D4470.color.g = D_801D4470.color.b = brightness << 4;
    D_801EC4B4 = func_800D4D90(&D_801D4470, g_cDb->unk70, 12, D_801EC4B4);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B06E4(void) {
    Hari1000Data* effect;
    Hari1000Data* child;
    SVECTOR vec;
    SVECTOR rot;
    MATRIX matrix;
    s32 flag;
    s16 ang;
    s16 i;
    s16 j;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (!D_80062D98) {
        if (effect->AnimationFrame < 20) {
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B04FC)];
                child->Pos.vx = effect->Pos.vx;
                child->Pos.vy = effect->Pos.vy;
                child->Pos.vz = effect->Pos.vz;
                child->Velocity.vx = (effect->Velocity.vx - effect->Pos.vx) / 15;
                child->Velocity.vy = (effect->Velocity.vy - effect->Pos.vy) / 15;
                child->Velocity.vz = (effect->Velocity.vz - effect->Pos.vz) / 15;
                ang = rand() % 4096;
                vec.vx = (u32)(rcos(ang) * 25) >> 10;
                vec.vy = (u32)(rsin(ang) * 25) >> 10;
                vec.vz = 0;
                rot.vz = 0;
                rot.vx = 0;
                rot.vy = child->DepthBias =
                    ratan2(effect->Velocity.vx - effect->Pos.vx, effect->Velocity.vz - effect->Pos.vz);
                RotMatrixYXZ(&rot, &matrix);
                matrix.t[0] = child->Velocity.vx;
                matrix.t[1] = child->Velocity.vy;
                matrix.t[2] = child->Velocity.vz;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&vec, &child->Velocity, &flag);
                child->Kind = rand() % 7;
            }
        }
        if (effect->AnimationFrame == 30) {
            BattleEffectRegister(func_801B0324);
            func_800BBA84(0xF6, -1, 0x40);
        }
        if (effect->AnimationFrame == 54) {
            for (i = 0; i < 10; i++) {
                if ((D_801EC4B8 >> i) & 1) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B01AC)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &child->Pos);
                }
            }
            func_800BBA84(0x189, -1, 0x40);
        }
        if (effect->AnimationFrame >= 57 && effect->AnimationFrame < 64) {
            for (i = 0; i < 10; i++) {
                if ((D_801EC4B8 >> i) & 1) {
                    for (j = 0; j < 2; j++) {
                        child = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                        BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &child->Pos);
                        child->Pos.vx += rand() % 1200 - 600;
                        child->Pos.vy += rand() % 1200 - 600;
                        child->Pos.vz += rand() % 1200 - 600;
                        child->Kind = rand() % 6;
                        child->unk18 = (rand() % 3 << 11) + 0x1000;
                        ang = rand() % 4096;
                        vec.vx = (u32)(rcos(ang) * 15) >> 10;
                        vec.vy = (u32)(rsin(ang) * 15) >> 10;
                        vec.vz = 0;
                        rot.vz = 0;
                        rot.vx = 0;
                        rot.vy = rand() % 4096;
                        RotMatrixYXZ(&rot, &matrix);
                        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                        SetRotMatrix(&matrix);
                        SetTransMatrix(&matrix);
                        RotTransSV(&vec, &child->Velocity, &flag);
                    }
                }
            }
        }
        if (effect->AnimationFrame == 60) {
            for (i = 0; i < 10; i++) {
                if ((D_801EC4B8 >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 70) {
            BattleFixedPointRampUpdateInit(0, 10);
            effect->StartFrame = -1;
        }
    }
}

void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B06E4(void);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B0E98[];
extern s32 D_801EC4B8;

void func_801B0D98(s32 targetMask, s32 callbackArg) {
    Hari1000Data* effect;

    BattleEffectRegister(func_801B0020);
    D_801EC4B8 = targetMask;
    BattleSetLoadTimToVram(D_801B0E98, 0, 0, 0);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B06E4)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->Pos);
    BattleEntityGetCenter(targetMask, &effect->Velocity);
    func_800BBA84(0x118, callbackArg, 0);
    BattleFixedPointRampUpdateInit(0xF00, 0xA);
    D_800F5B70 = 0;
    D_800F5B71 = 0;
    D_800F5B72 = 0x20;
}
