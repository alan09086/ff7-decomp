//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData; // size:0x20
void func_801B07FC(void);
void BattleFixedPointRampUpdateInit(s32 value, s32 duration);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;

extern u_long D_801B106C[];
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0F30(s32 target, s32 callbackArg);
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
extern u8 D_801CBA6C[2][0xC000];
extern void* D_801E3A6C;
extern Hari1000Data g_BattleEffectSlots[];
extern s16 D_801CBA4A[3];
extern SVECTOR D_801CBA50;
extern u16 D_801CBA18;
extern u8 D_801CBA14;
extern u8 D_801CBA15;
extern u8 D_801CBA16;
extern SpriteRenderDesc D_801CBA34;
extern SpriteAnim D_801CB560;
extern SpriteAnim D_801CB580;
extern SpriteAnim D_801CB5A0;
extern SpriteAnim D_801CB5C0;
extern SpriteAnim D_801CB61C;
extern SpriteAnim D_801CB63C;
extern SpriteAnim D_801CB65C;
extern SpriteAnim D_801CB67C;
extern SpriteAnim D_801CB69C;
extern SpriteAnim D_801CB6BC;
extern SpriteAnim D_801CB6DC;
extern SpriteAnim D_801CB6FC;
extern SpriteAnim D_801CB71C;
extern SpriteAnim D_801CB73C;

void func_801B0FF0(s32 targetMask, s32 callbackArg);

static void func_801B0030(s32 targetMask, s32 callbackArg) { func_801B0FF0(targetMask, callbackArg); }

static void func_801B0050(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E3A6C = D_801CBA6C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B00BC(void) {
    Hari1000Data* effect;
    u16* frameSlot;
    SpriteRenderDesc* desc;
    s16 nextFrame;
    s32 shade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, (s32)effect->unk18, 0);
    frameSlot = &D_801CBA18;
    *frameSlot = (u16)effect->Rotation;
    shade = (u32)(rsin(effect->AnimationFrame << 7) * 5) >> 8;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    D_801CBA14 = D_801CBA15 = D_801CBA16 = shade;
    D_801E3A6C = func_800D4D90(desc, (u32**)g_cDb->unk70, 0xC, D_801E3A6C);
    if (D_80062D98 == 0) {
        effect->unk18 += 0x180;
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x10) {
            effect->StartFrame = -1;
        }
    }
}

extern u16 D_801CBA24;
extern SpriteAnim* D_801CBA28[];

void func_801B01E4(void) {
    Hari1000Data* effect;
    u16* frameSlot;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    frameSlot = &D_801CBA24;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    desc->frameIndex = effect->AnimationFrame;
    desc->frames = D_801CBA28[effect->Rotation];
    D_801E3A6C = func_800D4D90(desc, (u32**)g_cDb->unk70, 0xC, D_801E3A6C);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801CBA28[effect->Rotation]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0308(void) {
    SVECTOR pos;
    Hari1000Data* effect;
    SpriteRenderDesc* desc;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 11; i++) {
        pos.vx = effect->Pos.vx * (6 - i) / 6;
        pos.vy = effect->Pos.vy * (6 - i) / 6;
        pos.vz = effect->Pos.vz * (6 - i) / 6;
        desc = &D_801CBA34;
        switch (i) {
        case 0:
            desc->frames = &D_801CB560;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E3A6C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E3A6C);
            break;
        case 1:
            desc->frames = &D_801CB580;
            BattleSetBillboardMatrix(&pos, (s16)(((rsin(effect->AnimationFrame << 10) << 11) >> 12) + 0x2000), 0);
            D_801E3A6C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E3A6C);
            desc->frames = &D_801CB5A0;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E3A6C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E3A6C);
            desc->frames = &D_801CB5C0;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E3A6C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E3A6C);
            break;
        case 2:
            desc->frames = &D_801CB61C;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E3A6C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E3A6C);
            break;
        case 3:
            desc->frames = &D_801CB63C;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E3A6C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E3A6C);
            break;
        case 4:
            desc->frames = &D_801CB65C;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E3A6C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E3A6C);
            break;
        case 5:
            desc->frames = &D_801CB67C;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E3A6C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E3A6C);
            break;
        case 6:
            desc->frames = &D_801CB69C;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E3A6C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E3A6C);
            break;
        case 7:
            desc->frames = &D_801CB6BC;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E3A6C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E3A6C);
            break;
        case 8:
            desc->frames = &D_801CB6DC;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E3A6C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E3A6C);
            break;
        case 9:
            desc->frames = &D_801CB6FC;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E3A6C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E3A6C);
            break;
        case 10:
            desc->frames = &D_801CB71C;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E3A6C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E3A6C);
            break;
        case 11:
            desc->frames = &D_801CB73C;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801E3A6C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E3A6C);
            break;
        }
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 15) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0684(void) {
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
    RotMatrixYXZ(&D_801CBA50, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    fade = effect->AnimationFrame << 8;
    D_801CBA4A[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801CBA4A - 10);
    D_801E3A6C = func_800D29D4(desc, g_cDb->unk70, 12, D_801E3A6C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 15) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B07FC(void) {
    SVECTOR rotation;
    char pad[8]; // The original frame reserves an unused vector.
    SVECTOR velocity;
    MATRIX matrix;
    s32 flag;
    Hari1000TargetData* effect;
    Hari1000Data* child;
    s16 angle;
    s16 i;
    u16 frame;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_800F5B72 = 0;
            D_800F5B71 = 0;
            D_800F5B70 = 0;
            BattleFixedPointRampUpdateInit(0x1000, 10);
        }
        frame = effect->AnimationFrame;
        if ((s16)frame < 9 && (s16)((s16)frame % 3) == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0308)];
            child->Pos.vx = effect->SourcePos.vx;
            child->Pos.vy = effect->SourcePos.vy;
            child->Pos.vz = effect->SourcePos.vz;
            child->Velocity.vx = (effect->Pos.vx - effect->SourcePos.vx) / 15;
            child->Velocity.vy = (effect->Pos.vy - effect->SourcePos.vy) / 15;
            child->Velocity.vz = (effect->Pos.vz - effect->SourcePos.vz) / 15;
        }
        if (effect->AnimationFrame == 20) {
            func_800D5774(effect->TargetIndex);
        }
        if (effect->AnimationFrame == 25) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0684)];
            BattleGetPartPosition(effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &child->Pos);
            func_800BBA84(0x189, effect->TargetIndex, 0x40);
        }
        if ((u32)((u16)effect->AnimationFrame - 19) < 19) {
            for (i = 0; i < 3; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B01E4)];
                BattleGetPartPosition(
                    effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &child->Pos);
                child->Pos.vx += rand() % 1600 - 800;
                child->Pos.vy += rand() % 1600 - 800;
                child->Pos.vz += rand() % 1600 - 800;
                child->Rotation = rand() % 3;
                angle = rand() % 4096;
                velocity.vx = (u32)(rcos(angle) * 15) >> 9;
                velocity.vy = (u32)(rsin(angle) * 15) >> 9;
                velocity.vz = 0;
                rotation.vz = 0;
                rotation.vx = 0;
                rotation.vy = rand() % 4096;
                RotMatrixYXZ(&rotation, &matrix);
                matrix.t[2] = 0;
                matrix.t[1] = 0;
                matrix.t[0] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&velocity, &child->Velocity, &flag);
            }
        }
        if ((u32)((u16)effect->AnimationFrame - 19) < 9) {
            for (i = 0; i < 3; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B00BC)];
                BattleGetPartPosition(
                    effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &child->Pos);
                child->Pos.vx += rand() % 1600 - 800;
                child->Pos.vy += rand() % 1600 - 800;
                child->Pos.vz += rand() % 1600 - 800;
                child->Rotation = rand() % 7;
                child->unk18 = ((rand() % 3) << 11) + 0x1000;
                angle = rand() % 4096;
                velocity.vx = (u32)(rcos(angle) * 15) >> 10;
                velocity.vy = (u32)(rsin(angle) * 15) >> 10;
                velocity.vz = 0;
                rotation.vz = 0;
                rotation.vx = 0;
                rotation.vy = rand() % 4096;
                RotMatrixYXZ(&rotation, &matrix);
                matrix.t[2] = 0;
                matrix.t[1] = 0;
                matrix.t[0] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&velocity, &child->Velocity, &flag);
            }
        }
        if (effect->AnimationFrame == 40) {
            BattleFixedPointRampUpdateInit(0, 10);
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 50) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0F30(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B07FC)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B0FF0(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0050);
    BattleSetLoadTimToVram(D_801B106C, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0F30);
    func_800BBA84(0x188, callbackArg, 0x40);
}
