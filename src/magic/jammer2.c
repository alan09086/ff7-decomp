//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "../battle/battle.h"

void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
extern s32 D_801ED134;

extern SpriteRenderDesc D_801D50EC;
extern SpriteAnim* D_801D50F8[];
extern s16 D_801D5128;
extern s16 D_801D512C;
extern s16 D_801D50C8;
extern s32 D_801D50D0;
extern s16 D_801D50E6;
extern u16 D_801D5084[];
extern SpriteAnim* D_801D5088[];

extern u8 D_801D5130[2][0xC000];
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
extern s16 D_801D50BA[3];
extern SVECTOR D_801D50C0;
extern void* D_801ED130;
extern Hari1000Data g_BattleEffectSlots[];

void func_801B0D8C(s32 arg0, s32 target);

static void func_801B0000(s32 arg0, s32 target) { func_801B0D8C(arg0, target); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801ED130 = D_801D5130[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B008C(void) {
    Hari1000Data* effect;
    u16* frameSlot;
    SpriteRenderDesc* desc;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x1800, -0x1F4);
    frameSlot = D_801D5084;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    desc->frameIndex = effect->AnimationFrame;
    desc->frames = D_801D5088[effect->Scale];
    D_801ED130 = func_800D4D90(desc, g_cDb->unk70, 12, D_801ED130);
    if (D_80062D98 == 0) {
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Velocity.vz;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == D_801D5088[effect->Scale]->frameCount) {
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
    RotMatrixYXZ(&D_801D50C0, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    fade = effect->AnimationFrame << 8;
    D_801D50BA[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801D50BA - 10);
    D_801ED130 = func_800D29D4(desc, g_cDb->unk70, 12, D_801ED130);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 15) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0324(void) {
    MATRIX matrix;
    s32 unused[8]; // 32 bytes of frame that the function never uses
    SVECTOR rotation;
    Hari1000Data* effect;
    s16 frame;
    s32* scale;
    s16* slot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    ReadGeomOffset(&D_801D5128, &D_801D512C);
    SetGeomOffset(0xA0, 0x64);
    scale = &D_801D50D0;
    *scale = (effect->AnimationFrame * 0x12C) + 0x2000;
    rotation.vx = 0x400;
    rotation.vy = (u16)effect->AnimationFrame << 5;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    ScaleMatrix(&matrix, (VECTOR*)((u8*)scale - 4));
    matrix.t[0] = 0;
    matrix.t[1] = 0;
    matrix.t[2] = 0x1F40;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    slot = &D_801D50E6;
    *slot = 0x1000 - D_801D50C8 * 0x200;
    D_801ED130 = func_800D29D4((ModelRenderDesc*)((u8*)slot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801ED130);
    SetGeomOffset((s32)D_801D5128, (s32)D_801D512C);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 8) {
            D_801D50C8 = D_801D50C8 + 1;
        }
        if (effect->AnimationFrame >= 0x17) {
            D_801D50C8 = D_801D50C8 - 1;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B04FC(void) {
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
    D_801D50EC.frames = D_801D50F8[effect->Scale];
    D_801D50EC.color.r = D_801D50EC.color.g = D_801D50EC.color.b = brightness << 4;
    D_801ED130 = func_800D4D90(&D_801D50EC, g_cDb->unk70, 12, D_801ED130);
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
    SVECTOR offset;
    SVECTOR rotation;
    MATRIX matrix;
    s32 flag;
    Hari1000Data* effect;
    Hari1000Data* child;
    s16 angle;
    s16 i;
    s16 j;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 20) {
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B04FC)];
                child->Pos.vx = effect->Pos.vx;
                child->Pos.vy = effect->Pos.vy;
                child->Pos.vz = effect->Pos.vz;
                child->Velocity.vx = (effect->Velocity.vx - effect->Pos.vx) / 15;
                child->Velocity.vy = (effect->Velocity.vy - effect->Pos.vy) / 15;
                child->Velocity.vz = (effect->Velocity.vz - effect->Pos.vz) / 15;
                angle = rand() % 4096;
                offset.vx = (rcos(angle) * 100) >> 12;
                offset.vy = (rsin(angle) * 100) >> 12;
                offset.vz = 0;
                rotation.vz = 0;
                rotation.vx = 0;
                rotation.vy = child->DepthBias =
                    ratan2(effect->Velocity.vx - effect->Pos.vx, effect->Velocity.vz - effect->Pos.vz);
                RotMatrixYXZ(&rotation, &matrix);
                matrix.t[0] = child->Velocity.vx;
                matrix.t[1] = child->Velocity.vy;
                matrix.t[2] = child->Velocity.vz;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&offset, &child->Velocity, &flag);
                child->Scale = rand() % 7;
            }
        }
        if (effect->AnimationFrame == 30) {
            BattleEffectRegister(func_801B0324);
        }
        if (effect->AnimationFrame == 54) {
            for (i = 0; i < 10; i++) {
                if ((D_801ED134 >> i) & 1) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B01AC)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &child->Pos);
                }
            }
            func_800BBA84(0x189, -1, 0x40);
        }
        if ((u32)((u16)effect->AnimationFrame - 57) < 7U) {
            for (i = 0; i < 10; i++) {
                if ((D_801ED134 >> i) & 1) {
                    for (j = 0; j < 2; j++) {
                        child = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                        BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &child->Pos);
                        child->Pos.vx += rand() % 1200 - 600;
                        child->Pos.vy += rand() % 1200 - 600;
                        child->Pos.vz += rand() % 1200 - 600;
                        child->Scale = rand() % 10;
                        child->unk18 = ((rand() % 3) << 11) + 4096;
                        angle = rand() % 4096;
                        offset.vx = (rcos(angle) * 60) >> 12;
                        offset.vy = (rsin(angle) * 60) >> 12;
                        offset.vz = 0;
                        rotation.vz = 0;
                        rotation.vx = 0;
                        rotation.vy = rand() % 4096;
                        RotMatrixYXZ(&rotation, &matrix);
                        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                        SetRotMatrix(&matrix);
                        SetTransMatrix(&matrix);
                        RotTransSV(&offset, &child->Velocity, &flag);
                    }
                }
            }
        }
        if (effect->AnimationFrame == 60) {
            for (i = 0; i < 10; i++) {
                if ((D_801ED134 >> i) & 1) {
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

void func_801B06E4(void);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B0E84[];

void func_801B0D8C(s32 arg0, s32 target) {
    Hari1000Data* effect;

    BattleEffectRegister(func_801B0020);
    D_801ED134 = arg0;
    BattleSetLoadTimToVram(D_801B0E84, 0, 0, 0);
    func_800BBA84(0x11E, target, 0);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B06E4)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[9], &effect->Pos);
    BattleEntityGetCenter(arg0, &effect->Velocity);
    BattleFixedPointRampUpdateInit(0xF00, 0xA);
    D_800F5B70 = 0;
    D_800F5B71 = 0x20;
    D_800F5B72 = 0;
}
