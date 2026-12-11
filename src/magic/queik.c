//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern void* D_801D0AE8;
extern char D_801B8AE8[];
extern char D_801C4AE8[];
extern s32* D_801D0AEC;

void func_801B0330(s32 targetMask, s32 callbackArg);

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
extern u_long D_801B03CC[];
void func_801B024C(s32 target, s32 callbackArg);
extern Lv5DeathData g_BattleEffectSlots[];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos; // Pos.pad is the height of the first model
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Angle;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 Scale;
    /* 0x1A */ char pad1A[6];
} Heart1Data;
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    s16 Scale;
    s16 ScaleStep;
    s16 TargetIndex;
    char pad12[14];
} ClubImpactData;
extern s32 D_801B840C[];
void func_801B0074(void);

static void func_801B0000(void) {
    D_801D0AE8 = g_dbIndex == 0 ? D_801B8AE8 : D_801C4AE8;
    if (g_BattleEffectCount < 2) {
        *D_801D0AEC = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B0330(targetMask, callbackArg); }

void func_801B0074(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    ClubImpactData* effect;
    ModelRenderDesc* desc;

    effect = (ClubImpactData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = (effect->Scale << 12) / 600;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801B840C;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0;
    desc->clut = 0;
    D_801D0AE8 = func_800D29D4(desc, g_cDb->unk70, 12, D_801D0AE8);
    if (effect->AnimationFrame >= 22) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 14) {
            func_800D5774(effect->TargetIndex);
        }
        if (effect->AnimationFrame < 8) {
            effect->Scale += effect->ScaleStep;
        } else if (effect->AnimationFrame >= 14) {
            effect->Scale -= effect->ScaleStep;
        }
        effect->AnimationFrame++;
    }
}

void func_801B024C(s32 target, s32 callbackArg) {
    Heart1Data* effect;
    s16 speed;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->Pos.vy = 0;
    effect->Velocity.vx = 0;
    speed = (u16)g_BattleModels[target].collisionRadius + 0xE0;
    effect->Velocity.vy = speed;
    if (speed >= 0x76D) {
        effect->Velocity.vy = 0x76C;
    }
    effect->Velocity.vy /= 8;
    effect->Velocity.vz = target;
}

void func_801B0330(s32 targetMask, s32 callbackArg) {
    D_801D0AEC = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B03CC, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 1, func_801B024C);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x47);
}
