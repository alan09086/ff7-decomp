//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

void func_801B039C(void);

extern u_long D_801B08E8[];
extern s16 D_801D0AE8[10];
extern s16 D_800F5B74;
extern u_long D_801B49C0[];
void func_800BBA84(u16 sound, s32 callbackArg, s32 flags);
void func_801B07CC(s32 target, s32 callbackArg);

extern s32 D_801B8A04;
extern u16 D_801B8AE0[2];
extern s16 D_801B8AC8;
extern s16 D_801B8ACA;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[6];
    /* 0x1A */ s16 TargetMask;
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern s32 D_801B492C;
extern u16 D_801B8AD4[2];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[0x1C];
} ScopeData; // size:0x20

extern u8 D_801B8AE4[2][0xC000];
extern void* D_801D0AE4;
extern ScopeData g_BattleEffectSlots[];

void func_801B0854(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0854(targetMask, callbackArg); }

static void func_801B0020(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D0AE4 = D_801B8AE4[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

s32 func_800C4FC8(s16 r, s16 g, s16 b);
extern s32 D_80163C74;

void func_801B008C(void) {
    ScopeData* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_80163C74 = func_800C4FC8(0, 0, D_801B8AC8);
    if (D_80062D98 == 0) {
        frame = (u16)D_801B8AC8 + (u16)D_801B8ACA;
        D_801B8AC8 = frame;
        if ((frame << 0x10) == 0) {
            effect->StartFrame = -1;
        }
    }
}

extern u8 D_800F5B70;
extern u8 D_800F5B71;
extern u8 D_800F5B72;

void func_801B0120(s16 divisor) {
    D_801B8AC8 = 0;
    D_801B8ACA = 0xFF / divisor;
    BattleEffectRegister(func_801B008C);
    D_800F5B72 = 0;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    BattleFixedPointRampUpdateInit(0x1000, 0xF);
}

void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);

void func_801B01B4(s16 divisor) {
    D_801B8AC8 = 0xFF;
    D_801B8ACA = -(0xFF / divisor);
    BattleFixedPointRampUpdateInit(0, 0xF);
}

static void func_801B0228(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1800, 0);
    D_801B8AD4[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801B8AD4 - 8);
    D_801D0AE4 = func_800D4D90(desc, g_cDb->unk70, 12, D_801D0AE4);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801B492C) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B02E0(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1800, 0);
    D_801B8AE0[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801B8AE0 - 8);
    D_801D0AE4 = func_800D4D90(desc, g_cDb->unk70, 12, D_801D0AE4);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801B8A04) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B039C(void) {
    SVECTOR offset;
    MATRIX matrix;
    s32 flag;
    JinraiData* effect;
    JinraiData* next;
    s16 i;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            next = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0228)];
            next->Pos.vx = 0;
            next->Pos.vy = ratan2(effect->Pos.vx - effect->SourcePos.vx, effect->Pos.vz - effect->SourcePos.vz);
            offset.vx = offset.vy = 0;
            offset.vz = 100;
            RotMatrixYXZ(&next->Pos, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&offset, &offset, &flag);
            next->SourcePos.vx = effect->SourcePos.vx + offset.vx;
            next->SourcePos.vy = effect->SourcePos.vy + offset.vy;
            next->SourcePos.vz = effect->SourcePos.vz + offset.vz;
        }
        if (effect->AnimationFrame == 2) {
            D_800F5B72 = 0;
            D_800F5B71 = 0;
            D_800F5B70 = 0;
            D_800F5B74 = 0x1000;
            for (i = 0; i < 10; i++) {
                D_801D0AE8[i] = g_BattleModels[i].specialFlags;
                g_BattleModels[i].specialFlags |= 2;
            }
        }
        if (effect->AnimationFrame == 4) {
            D_800F5B74 = 0;
            func_801B0120(15);
            for (i = 0; i < 10; i++) {
                g_BattleModels[i].specialFlags = *(u8*)&D_801D0AE8[i];
            }
        }
        if (effect->AnimationFrame == 20) {
            func_801B01B4(15);
        }
        if (effect->AnimationFrame == 30) {
            func_800D5774(effect->TargetMask);
            func_800BBA84(0x95, effect->TargetMask, 0x40);
        }
        if ((u32)((u16)effect->AnimationFrame - 31) < 4) {
            for (i = 0; i < 2; i++) {
                next = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B02E0)];
                BattleGetPartPosition(
                    effect->TargetMask, g_BattleModels[effect->TargetMask].boneIndices[0], &next->SourcePos);
                next->SourcePos.vx += -500 + rand() % 1000;
                next->SourcePos.vy += -500 + rand() % 1000;
                next->SourcePos.vz += -500 + rand() % 1000;
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 40) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B07CC(s32 targetMask, s32 callbackArg) {
    JinraiData* effect;

    effect = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B039C)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->SourcePos);
    effect->TargetMask = targetMask;
}

void func_801B0854(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B08E8, 0, 0, 0);
    BattleSetLoadTimToVram(D_801B49C0, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B07CC);
    func_800BBA84(0x6B, callbackArg, 0x40);
}
