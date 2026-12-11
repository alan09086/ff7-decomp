//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR SourcePos;
    SVECTOR Pos;
    char pad14[8];
    s16 TargetIndex;
    s16 CallbackArg;
} Hakugek1TargetData;
void func_801B050C(void);
void func_800BBA84(u16 sound, s32 callbackArg, s32 flags);

extern u_long D_801B0BB0[];
void func_801B0A68(s32 targetMask, s32 callbackArg);

extern s16 D_801D128E[3];
extern SVECTOR D_801D1294;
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
extern u8 D_801D12D8[2][0xC000];
extern void* D_801E92D8;
extern Hari1000Data g_BattleEffectSlots[];
extern u16 D_801D1274[2];
extern SpriteAnim* D_801D1278[];
extern SpriteRenderDesc D_801D129C;
extern SpriteAnim* D_801D12A8[];

void func_801B0B44(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0B44(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E92D8 = D_801D12D8[effect->AnimationFrame];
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
    D_801D1274[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D1274 - 8);
    desc->frames = D_801D1278[effect->Scale];
    D_801E92D8 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E92D8);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D1278[effect->Scale]->frameCount) {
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
    RotMatrixYXZ(&D_801D1294, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    fade = effect->AnimationFrame << 8;
    D_801D128E[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801D128E - 10);
    D_801E92D8 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E92D8);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 15) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0324(void) {
    Hari1000Data* effect;
    MATRIX matrix;
    MATRIX rotated;
    SVECTOR rot;
    s32 flag;
    s16 shade;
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
    RotMatrixYXZ(&rot, &rotated);
    MulMatrix(&matrix, &rotated);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    shade = effect->AnimationFrame < 12 ? 8 : 0x14 - effect->AnimationFrame;
    shade <<= 4;
    D_801D129C.frames = D_801D12A8[effect->Scale];
    D_801D129C.color.r = D_801D129C.color.g = D_801D129C.color.b = shade;
    D_801E92D8 = func_800D4D90(&D_801D129C, g_cDb->unk70, 12, D_801E92D8);
    if (!D_80062D98) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B050C(void) {
    Hari1000Data* effect;
    Hari1000Data* child;
    SVECTOR vec;
    SVECTOR rot;
    MATRIX matrix;
    s32 flag;
    s16 ang;
    s16 j;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (!D_80062D98) {
        if (effect->AnimationFrame < 20) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0324)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child->Velocity.vx = (effect->Velocity.vx - effect->Pos.vx) / 15;
            child->Velocity.vy = (effect->Velocity.vy - effect->Pos.vy) / 15;
            child->Velocity.vz = (effect->Velocity.vz - effect->Pos.vz) / 15;
            ang = rand() % 4096;
            vec.vx = (u32)(rcos(ang) * 15) >> 10;
            vec.vy = (u32)(rsin(ang) * 15) >> 10;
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
            child->Scale = rand() % 7;
        }
        if (effect->AnimationFrame == 24) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B01AC)];
            child->Pos.vx = effect->Velocity.vx;
            child->Pos.vy = effect->Velocity.vy;
            child->Pos.vz = effect->Velocity.vz;
            func_800BBA84(0x189, effect->FrameIndex, 0);
        }
        if (effect->AnimationFrame >= 25 && effect->AnimationFrame < 36) {
            for (j = 0; j < 2; j++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                BattleGetPartPosition(
                    effect->FrameIndex, g_BattleModels[effect->FrameIndex].boneIndices[0], &child->Pos);
                child->Pos.vx += rand() % 1200 - 600;
                child->Pos.vy += rand() % 1200 - 600;
                child->Pos.vz += rand() % 1200 - 600;
                child->Scale = rand() % 3;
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
        if (effect->AnimationFrame == 30) {
            func_800D5774(effect->FrameIndex);
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 50) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0A68(s32 target, s32 callbackArg) {
    Hakugek1TargetData* effect;

    effect = (Hakugek1TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B050C)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
    effect->CallbackArg = callbackArg;
    func_800BBA84(0x11E, callbackArg, 0);
}

void func_801B0B44(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B0BB0, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0A68);
}
