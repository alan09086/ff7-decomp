//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern void* D_801CB280;
extern char D_801B3280[];
extern char D_801BF280[];
extern s32* D_801CB284;

void func_801B0DB8(s32 targetMask, s32 callbackArg);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ char pad10[0x10];
} Lv5DeathData; // size:0x20
extern u_long D_801B0E54[];
void func_801B0890(s32 target, s32 callbackArg);
extern Lv5DeathData g_BattleEffectSlots[];
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    s16 Roll;
    s16 Yaw;
    s16 Radius;
    s16 RadiusStep;
    s16 Scale;
    s16 ScaleStep;
    s16 unk18;
    s16 ShrinkStep;
    s16 TargetIndex;
    s16 unk1E;
} JokerOrbitData;
extern s32 D_801B2EF0[];
extern s32 D_801B3194[];
extern s32 D_801B2E94[];
extern s16 D_801B3270[];
extern s16 D_801B3278[];

static void func_801B0000(void) {
    D_801CB280 = g_dbIndex == 0 ? D_801B3280 : D_801BF280;
    if (g_BattleEffectCount < 2) {
        *D_801CB284 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B0DB8(targetMask, callbackArg); }

static void func_801B0074(void) {
    SVECTOR rotation;
    SVECTOR turn;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX spin;
    VECTOR scale;
    JokerOrbitData* effect;
    ModelRenderDesc* desc;

    effect = (JokerOrbitData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = effect->Yaw;
    rotation.vz = effect->Roll;
    RotMatrix(&rotation, &matrix);
    turn.vx = 0;
    turn.vy = effect->Yaw;
    turn.vz = 0;
    RotMatrix(&turn, &spin);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -effect->Radius;
    ApplyMatrix(&spin, &offset, (VECTOR*)matrix.t);
    matrix.t[0] = effect->Pos.vx + matrix.t[0];
    matrix.t[1] = effect->Pos.vy + matrix.t[1];
    matrix.t[2] = effect->Pos.vz + matrix.t[2];
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801B2EF0;
    desc->flags = 0x80;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    D_801CB280 = func_800D29D4(desc, g_cDb->unk70, 12, D_801CB280);
    if (effect->AnimationFrame >= 35) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 25) {
            func_800D5774(effect->TargetIndex);
        }
        if (effect->AnimationFrame < 4) {
            effect->Scale += effect->ScaleStep;
        }
        if (effect->AnimationFrame >= 25) {
            effect->Roll += 0x80;
            effect->Scale -= effect->ShrinkStep;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B02AC(void) {
    SVECTOR rotation;
    SVECTOR turn;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX spin;
    VECTOR scale;
    JokerOrbitData* effect;
    ModelRenderDesc* desc;

    effect = (JokerOrbitData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 3) {
        if (D_80062D98 == 0) {
            effect->AnimationFrame++;
        }
        return;
    }
    rotation.vx = 0;
    rotation.vy = effect->Yaw;
    rotation.vz = effect->Roll;
    RotMatrix(&rotation, &matrix);
    turn.vx = 0;
    turn.vy = effect->Yaw;
    turn.vz = 0;
    RotMatrix(&turn, &spin);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -effect->Radius;
    ApplyMatrix(&spin, &offset, (VECTOR*)matrix.t);
    matrix.t[0] = effect->Pos.vx + matrix.t[0];
    matrix.t[1] = effect->Pos.vy + matrix.t[1];
    matrix.t[2] = effect->Pos.vz + matrix.t[2];
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801B3194;
    desc->flags = 0x28;
    desc->color = 0x80;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801CB280 = func_800D29D4(desc, g_cDb->unk70, 12, D_801CB280);
    if (effect->AnimationFrame >= 35) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 11) {
            effect->Scale += effect->ScaleStep;
        }
        if (effect->AnimationFrame >= 25) {
            effect->Roll += 0x80;
            effect->Scale -= effect->ShrinkStep;
            effect->Radius -= effect->RadiusStep;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B0510(void) {
    SVECTOR rotation;
    SVECTOR turn;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    JokerOrbitData* effect;
    ModelRenderDesc* desc;
    s32 i;
    s32 angle;
    s32 nextScale;

    effect = (JokerOrbitData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 15) {
        if (D_80062D98 == 0) {
            effect->AnimationFrame++;
        }
        return;
    }
    rotation.vx = 0;
    rotation.vy = effect->Yaw;
    rotation.vz = effect->Roll;
    RotMatrix(&rotation, &matrix);
    turn.vx = 0;
    turn.vy = effect->Yaw;
    turn.vz = 0;
    RotMatrix(&turn, &view);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -effect->Radius;
    ApplyMatrix(&view, &offset, (VECTOR*)matrix.t);
    matrix.t[0] = effect->Pos.vx + matrix.t[0];
    matrix.t[1] = effect->Pos.vy + matrix.t[1];
    matrix.t[2] = effect->Pos.vz + matrix.t[2];
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801B2E94;
    desc->flags = 0xA0;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    D_801CB280 = func_800D29D4(desc, g_cDb->unk70, 12, D_801CB280);
    desc->flags = 0xA8;
    for (i = 0; i < 4; i++) {
        angle = D_801B3270[i] + ((effect->AnimationFrame - 15) << 8);
        if ((u32)(angle - 0x800) < 0x800) {
            rotation.vz = angle;
            RotMatrix(&rotation, &matrix);
            nextScale = effect->ScaleStep + scale.vx;
            if (nextScale > effect->unk18) {
                nextScale = effect->unk18;
            }
            scale.vx = scale.vy = scale.vz = nextScale;
            ScaleMatrix(&matrix, &scale);
            CompMatrix(&g_BattleWorldView.m, &matrix, &view);
            SetRotMatrix(&view);
            SetTransMatrix(&view);
            SetFarColor(0, 0, 0);
            desc->color = D_801B3278[i];
            D_801CB280 = func_800D29D4(desc, g_cDb->unk70, 12, D_801CB280);
        }
    }
    if (effect->AnimationFrame >= 35) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 23) {
            effect->Roll += 0x100;
            effect->Scale -= effect->ScaleStep;
        }
        if (effect->AnimationFrame >= 25) {
            effect->Roll += 0x80;
            effect->Scale -= effect->ShrinkStep;
            effect->Radius -= effect->RadiusStep;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0890(s32 target, s32 callbackArg) {
    JokerOrbitData* first;
    JokerOrbitData* effect;
    s32 radius;
    s32 scaledRadius;
    s32 primaryScale;
    s32 secondaryScale;
    s32 radiusStep;
    s32 expansionStep;

    first = (JokerOrbitData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &first->Pos);
    first->Roll = 0;
    first->Yaw = g_BattleModels[target].rootRot.vy;
    radius = g_BattleModels[target].collisionRadius + 0x100;
    if (radius > 1900) {
        radius = 1900;
    }
    first->Radius = radius;
    if (radius > 1266) {
        radius = 1266;
    }
    scaledRadius = radius << 12;
    first->Scale = 0;
    primaryScale = scaledRadius / 1000;
    first->ScaleStep = first->ShrinkStep = primaryScale;
    first->ScaleStep /= 4;
    first->ShrinkStep /= 10;
    first->TargetIndex = target;

    effect = (JokerOrbitData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B02AC)];
    effect->Pos = first->Pos;
    effect->Roll = 0;
    radiusStep = radius / 5;
    effect->Yaw = first->Yaw;
    effect->RadiusStep = radiusStep;
    effect->Radius = (u16)first->Radius + radiusStep;
    effect->RadiusStep /= 10;
    effect->Scale = 0;
    secondaryScale = scaledRadius / 1120;
    effect->ScaleStep = effect->ShrinkStep = secondaryScale;
    effect->ScaleStep /= 8;
    effect->ShrinkStep /= 10;

    effect = (JokerOrbitData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0510)];
    effect->Pos = first->Pos;
    effect->Roll = 0x800;
    expansionStep = (radius * 264) / 1000;
    effect->Yaw = first->Yaw;
    effect->RadiusStep = expansionStep;
    effect->Radius = (u16)first->Radius + expansionStep;
    effect->RadiusStep /= 10;
    effect->Scale = effect->ShrinkStep = primaryScale;
    effect->ScaleStep = (s16)primaryScale / 8;
    effect->Scale = (u16)effect->Scale * 2;
    effect->unk18 = effect->Scale;
    effect->ShrinkStep /= 10;

    effect = (JokerOrbitData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B02AC)];
    effect->Pos = first->Pos;
    effect->Roll = 0;
    effect->Yaw = first->Yaw;
    effect->RadiusStep = radiusStep;
    effect->Radius = first->Radius - radiusStep;
    effect->RadiusStep /= 10;
    effect->Scale = 0;
    effect->ScaleStep = effect->ShrinkStep = secondaryScale;
    effect->ScaleStep /= 8;
    effect->ShrinkStep /= 10;

    effect = (JokerOrbitData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0510)];
    effect->Pos = first->Pos;
    effect->Roll = 0x800;
    effect->Yaw = first->Yaw;
    effect->RadiusStep = expansionStep;
    effect->Radius = first->Radius - expansionStep;
    effect->RadiusStep /= 10;
    effect->Scale = effect->ShrinkStep = primaryScale;
    effect->ScaleStep = (s16)primaryScale / 8;
    effect->Scale = (u16)effect->Scale * 2;
    effect->unk18 = effect->Scale;
    effect->ShrinkStep /= 10;
}

void func_801B0DB8(s32 targetMask, s32 callbackArg) {
    D_801CB284 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0E54, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 1, func_801B0890);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x57);
}
