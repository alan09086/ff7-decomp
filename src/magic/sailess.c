//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern void* D_801D0E7C;
extern char D_801B8E7C[];
extern char D_801C4E7C[];
extern s32* D_801D0E80;

void func_801B03FC(s32 targetMask, s32 callbackArg);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ char pad1A[6];
} Lv5DeathData; // size:0x20
extern u_long D_801B0498[];
void func_801B02E0(s32 target, s32 arg1);
static void func_801B0074(void);
extern Lv5DeathData g_BattleEffectSlots[];
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    s16 Roll;
    s16 Yaw;
    s16 Distance;
    s16 DistanceStep;
    s16 Scale;
    s16 ScaleStep;
    s16 TargetIndex;
    char pad1A[6];
} Dia2SpriteData;
extern s32 D_801B84D8[];

static void func_801B0000(void) {
    D_801D0E7C = g_dbIndex == 0 ? D_801B8E7C : D_801C4E7C;
    if (g_BattleEffectCount < 2) {
        *D_801D0E80 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B03FC(targetMask, callbackArg); }

static void func_801B0074(void) {
    SVECTOR roll;
    SVECTOR turn;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX rotation;
    VECTOR scale;
    Dia2SpriteData* effect;
    ModelRenderDesc* desc;
    s32 color;
    s32 fade;

    effect = (Dia2SpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    roll.vx = 0;
    roll.vy = effect->Yaw;
    roll.vz = effect->Roll;
    RotMatrix(&roll, &matrix);
    turn.vx = 0;
    turn.vy = effect->Yaw;
    turn.vz = 0;
    RotMatrix(&turn, &rotation);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -effect->Distance;
    ApplyMatrix(&rotation, &offset, (VECTOR*)matrix.t);
    matrix.t[0] = effect->Pos.vx + matrix.t[0];
    matrix.t[1] = effect->Pos.vy + matrix.t[1];
    matrix.t[2] = effect->Pos.vz + matrix.t[2];
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801B84D8;
    color = 0x80;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = color;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= 12) {
        desc->flags = 8;
        fade = color - ((effect->AnimationFrame - 12) << 3);
        desc->color = fade;
    }
    D_801D0E7C = func_800D29D4(desc, g_cDb->unk70, 12, D_801D0E7C);
    if (effect->AnimationFrame >= 28) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 20) {
            func_800D5774(effect->TargetIndex);
        }
        if (effect->AnimationFrame < 8) {
            effect->Roll += 0x200;
            effect->Scale += effect->ScaleStep;
        } else if (effect->AnimationFrame >= 12) {
            effect->Distance -= effect->DistanceStep;
        }
        effect->AnimationFrame++;
    }
}

void func_801B02E0(s32 target, s32 arg1) {
    Lv5DeathData* slot;
    s32 radius;

    slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &slot->Pos);
    slot->Scale = 0;
    slot->u.TargetIndex = g_BattleModels[target].rootRot.vy;
    radius = g_BattleModels[target].collisionRadius + 0xE0;
    if (radius >= 0x76D) {
        radius = 0x76C;
    }
    slot->unk10 = radius;
    slot->unk12 = radius / 16;
    slot->unk14 = 0;
    if (radius >= 0x4F3) {
        radius = 0x4F2;
    }
    slot->unk18 = target;
    slot->unk16 = (radius << 0xC) / 2000;
}

void func_801B03FC(s32 targetMask, s32 callbackArg) {
    D_801D0E80 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0498, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 1, func_801B02E0);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x54);
}
