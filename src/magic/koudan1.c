//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
extern s16 D_801E33D4;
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
extern u8 D_801CB3D0[2][0xC000];
extern void* D_801E33D0;
extern Hari1000Data g_BattleEffectSlots[];
extern u16 D_801CB388[2];
extern SVECTOR D_801CB3B4;
extern s16 D_801CB3AE[3];
extern SpriteAnim* D_801CB38C[];
extern SpriteRenderDesc D_801CB398;
extern SpriteAnim D_801CAF80;
extern SpriteAnim D_801CAFA0;
extern SpriteAnim D_801CAFC0;
extern SpriteAnim D_801CAFE0;
extern SpriteAnim D_801CB03C;
extern SpriteAnim D_801CB05C;
extern SpriteAnim D_801CB07C;
extern SpriteAnim D_801CB09C;
extern SpriteAnim D_801CB0BC;
extern SpriteAnim D_801CB0DC;
extern SpriteAnim D_801CB0FC;
extern SpriteAnim D_801CB11C;
extern SpriteAnim D_801CB13C;
extern SpriteAnim D_801CB15C;

void func_801B0AC4(s32 targetMask, s32 callbackArg);

static void func_801B0030(s32 targetMask, s32 callbackArg) { func_801B0AC4(targetMask, callbackArg); }

static void func_801B0050(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E33D0 = D_801CB3D0[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B00BC(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801CB388[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801CB388 - 8);
    desc->frames = D_801CB38C[effect->Rotation];
    D_801E33D0 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E33D0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801CB38C[effect->Rotation]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B01B0(void) {
    SVECTOR pos;
    Hari1000Data* effect;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 11; i++) {
        pos.vx = effect->Pos.vx * (6 - i) / 6;
        pos.vy = effect->Pos.vy * (6 - i) / 6;
        pos.vz = effect->Pos.vz * (6 - i) / 6;
        switch (i) {
        case 0:
            D_801CB398.frames = &D_801CAF80;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E33D0 = func_800D4D90(&D_801CB398, g_cDb->unk70, 12, D_801E33D0);
            break;
        case 1:
            D_801CB398.frames = &D_801CAFA0;
            BattleSetBillboardMatrix(&pos, (s16)((rsin(effect->AnimationFrame << 10) << 11 >> 12) + 0x2000), 0);
            D_801E33D0 = func_800D4D90(&D_801CB398, g_cDb->unk70, 12, D_801E33D0);
            D_801CB398.frames = &D_801CAFC0;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E33D0 = func_800D4D90(&D_801CB398, g_cDb->unk70, 12, D_801E33D0);
            D_801CB398.frames = &D_801CAFE0;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E33D0 = func_800D4D90(&D_801CB398, g_cDb->unk70, 12, D_801E33D0);
            break;
        case 2:
            D_801CB398.frames = &D_801CB03C;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E33D0 = func_800D4D90(&D_801CB398, g_cDb->unk70, 12, D_801E33D0);
            break;
        case 3:
            D_801CB398.frames = &D_801CB05C;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E33D0 = func_800D4D90(&D_801CB398, g_cDb->unk70, 12, D_801E33D0);
            break;
        case 4:
            D_801CB398.frames = &D_801CB07C;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E33D0 = func_800D4D90(&D_801CB398, g_cDb->unk70, 12, D_801E33D0);
            break;
        case 5:
            D_801CB398.frames = &D_801CB09C;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E33D0 = func_800D4D90(&D_801CB398, g_cDb->unk70, 12, D_801E33D0);
            break;
        case 6:
            D_801CB398.frames = &D_801CB0BC;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E33D0 = func_800D4D90(&D_801CB398, g_cDb->unk70, 12, D_801E33D0);
            break;
        case 7:
            D_801CB398.frames = &D_801CB0DC;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E33D0 = func_800D4D90(&D_801CB398, g_cDb->unk70, 12, D_801E33D0);
            break;
        case 8:
            D_801CB398.frames = &D_801CB0FC;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E33D0 = func_800D4D90(&D_801CB398, g_cDb->unk70, 12, D_801E33D0);
            break;
        case 9:
            D_801CB398.frames = &D_801CB11C;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E33D0 = func_800D4D90(&D_801CB398, g_cDb->unk70, 12, D_801E33D0);
            break;
        case 10:
            D_801CB398.frames = &D_801CB13C;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E33D0 = func_800D4D90(&D_801CB398, g_cDb->unk70, 12, D_801E33D0);
            break;
        case 11:
            D_801CB398.frames = &D_801CB15C;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E33D0 = func_800D4D90(&D_801CB398, g_cDb->unk70, 12, D_801E33D0);
            break;
        }
    }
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

static void func_801B052C(void) {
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
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = effect->AnimationFrame * 800 + 0x1000;
    RotMatrixYXZ(&D_801CB3B4, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    fade = effect->AnimationFrame << 8;
    D_801CB3AE[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801CB3AE - 10);
    D_801E33D0 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E33D0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 15) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B06A4(void) {
    u8 unused[0x38]; // The original frame reserves 56 unused bytes.
    Hari1000Data* effect;
    Hari1000Data* particle;
    s16 i;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B01B0)];
            particle->Pos.vx = effect->Pos.vx;
            particle->Pos.vy = effect->Pos.vy;
            particle->Pos.vz = effect->Pos.vz;
            particle->Velocity.vx = (effect->Velocity.vx - effect->Pos.vx) / 20;
            particle->Velocity.vy = (effect->Velocity.vy - effect->Pos.vy) / 20;
            particle->Velocity.vz = (effect->Velocity.vz - effect->Pos.vz) / 20;
        }
        if (effect->AnimationFrame == 20) {
            func_800D5774(effect->FrameIndex);
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B052C)];
            BattleGetPartPosition(
                effect->FrameIndex, g_BattleModels[effect->FrameIndex].boneIndices[0], &particle->Pos);
            func_800BBA84(0x189, effect->FrameIndex, 0x40);
        }
        if ((u32)((u16)effect->AnimationFrame - 19) < 9U) {
            for (i = 0; i < 3; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B00BC)];
                BattleGetPartPosition(
                    effect->FrameIndex, g_BattleModels[effect->FrameIndex].boneIndices[0], &particle->Pos);
                particle->Pos.vx = (s16)(particle->Pos.vx - 800) + rand() % 1600;
                particle->Pos.vy = (s16)(particle->Pos.vy - 800) + rand() % 1600;
                particle->Pos.vz = (s16)(particle->Pos.vz - 800) + rand() % 1600;
                particle->Rotation = i;
            }
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 40) {
            D_801E33D4--;
            if (D_801E33D4 == 0) {
                BattleFixedPointRampUpdateInit(0, 10);
            }
            effect->StartFrame = -1;
        }
    }
}

void func_801B09F0(s32 targetMask, s32 callbackArg) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B06A4)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->Pos);
    BattleGetPartPosition(targetMask, g_BattleModels[targetMask].boneIndices[0], &effect->Velocity);
    effect->FrameIndex = targetMask;
    D_801E33D4 = (u16)D_801E33D4 + 1;
}

void func_801B09F0(s32 targetMask, s32 callbackArg);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B0B6C[];

void func_801B0AC4(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0050);
    BattleSetLoadTimToVram(D_801B0B6C, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B09F0);
    func_800BBA84(0x188, callbackArg, 0x40);
    D_801E33D4 = 0;
    D_800F5B72 = 0;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    BattleFixedPointRampUpdateInit(0xC00, 0xA);
}
