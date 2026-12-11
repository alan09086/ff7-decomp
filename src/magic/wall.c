//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

extern ModelRenderDesc D_801B16FC;
extern ModelRenderDesc D_801B16EC;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Rot;
    /* 0x14 */ s16 TargetIndex;
    /* 0x16 */ char pad16[0xA];
} WallData; // size:0x20

extern s32 D_801D1710;
extern s32 D_801D1714;
extern void* D_801D170C;
extern u8 D_801B170C[2][MAGIC_PAGE_SIZE];
extern WallData g_BattleEffectSlots[];

void func_801B0020(void);
void func_801B0200(void);
void func_801B074C(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B074C(targetMask, callbackArg); }

void func_801B0020(void) {
    VECTOR scale;
    MATRIX matrix;
    s32 shade;
    WallData* effect;
    s16 nextFrame;
    s16 frame;
    s32 scaleFactor;
    s32 phase;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 16) {
        scaleFactor = -(frame << 13) / 16 + 0x3000;
    } else {
        scaleFactor = 0x1000;
    }
    scale.vx = scale.vy = scale.vz = (scaleFactor * D_801D1710) >> 12;
    phase = effect->AnimationFrame;
    if (phase < 8) {
        shade = 0x1000 - (phase << 9);
    } else {
        phase -= 8;
        if (phase < 16) {
            shade = 0;
        } else {
            phase -= 16;
            if (phase < 8) {
                shade = phase << 9;
            }
        }
    }
    shade = shade + (((0x1000 - shade) * D_801D1714) >> 12);
    RotMatrixYXZ(&effect->Rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    D_801B16EC.color = shade;
    D_801D170C = func_800D29D4(&D_801B16EC, g_cDb->unk70, 12, D_801D170C);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 32) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0200(void) {
    VECTOR scale;
    MATRIX matrix;
    s32 shade;
    WallData* effect;
    s16 nextFrame;
    s16 frame;
    s32 scaleFactor;
    s32 phase;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scaleFactor = ((-(effect->AnimationFrame << 13) / 16 + 0x3000) * D_801D1710) >> 12;
    scale.vx = scale.vy = scale.vz = scaleFactor;
    frame = effect->AnimationFrame;
    if (frame < 8) {
        shade = 0x1000 - (frame << 9);
    } else {
        phase = frame - 8;
        if (phase < 8) {
            shade = phase << 9;
        }
    }
    shade = shade + ((s32)((0x1000 - shade) * D_801D1714) >> 0xC);
    RotMatrixYXZ(&effect->Rot, &matrix);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    D_801B16FC.color = shade;
    D_801D170C = func_800D29D4(&D_801B16FC, g_cDb->unk70, 0xC, D_801D170C);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0x10) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B03B4(void) {
    WallData* effect;
    WallData* next;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 != 0) {
        return;
    }

    if (effect->AnimationFrame == 0) {
        next = &g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
        next->Rot = effect->Rot;
        next->Pos = effect->Pos;
    }

    if (effect->AnimationFrame == 4) {
        next = &g_BattleEffectSlots[BattleEffectRegister(func_801B0200)];
        next->Rot = effect->Rot;
        next->Pos = effect->Pos;
    }

    if (effect->AnimationFrame == 8) {
        next = &g_BattleEffectSlots[BattleEffectRegister(func_801B0200)];
        next->Rot = effect->Rot;
        next->Pos = effect->Pos;
    }

    if (effect->AnimationFrame == 16) {
        func_800D5774(effect->TargetIndex);
        effect->StartFrame = -1;
    }

    effect->AnimationFrame++;
}

static void func_801B056C(s32 target, s32 callbackArg) {
    BattleModel* model;
    WallData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B03B4)];
    model = &g_BattleModels[target];
    BattleGetPartPosition(target, model->boneIndices[0], &effect->Pos);
    effect->Pos.vx = effect->Pos.vx - ((rsin(model->rootRot.vy) * model->collisionRadius) >> 12);
    effect->Pos.vz -= (rcos(model->rootRot.vy) * model->collisionRadius) >> 12;
    effect->Rot = model->rootRot;
    effect->TargetIndex = target;
}

static void func_801B0670(void) {
    WallData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D170C = D_801B170C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B06D0(s32 targetMask, s32 callbackArg) {
    D_801D1710 = 0x1000;
    D_801D1714 = 0xD00;
    BattleEffectRegister(func_801B0670);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B056C);
    BattleAkaoCommand(0x20, 0x40, 0x44);
}

void func_801B074C(s32 targetMask, s32 callbackArg) {
    D_801D1710 = 0x1800;
    D_801D1714 = 0x800;
    BattleEffectRegister(func_801B0670);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B056C);
    BattleAkaoCommand(0x20, 0x40, 0x44);
}

void func_801B07C8(s32 targetMask, s32 callbackArg) {
    D_801D1710 = 0x2000;
    D_801D1714 = 0;
    BattleEffectRegister(func_801B0670);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B056C);
}
