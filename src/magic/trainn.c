//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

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

extern void* D_801D9134;
extern char D_801C1134[];
extern char D_801CD134[];
extern Lv5DeathData* D_801D9138;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2; // inferred
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 unkC;      // inferred
    /* 0x0E */ s16 unkE;      // inferred
    /* 0x10 */ u16 unk10;     // inferred
    /* 0x12 */ s16 unk12;     // inferred
    /* 0x14 */ u16 unk14;     // inferred
    /* 0x16 */ s16 unk16;     // inferred
    /* 0x18 */ s16 unk18;     // inferred
    /* 0x1A */ u16 unk1A;     // inferred
    /* 0x1C */ char pad1C[4]; // maybe part of unk1A[3]?
} HeistScopeData;             // size = 0x20
extern HeistScopeData g_BattleEffectSlots[];

extern /*?*/ s32 D_801C0810;

extern CVECTOR D_800F5B70;

void func_801B0658(s32 targetMask);

extern u_long D_801B06F0[];
extern s32 D_801D913C;
void func_801B054C(void);

static void func_801B0000(void) {
    D_801D9134 = g_dbIndex == 0 ? D_801C1134 : D_801CD134;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801D9138 = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B0658(targetMask); }

void func_801B0074(void) {
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX* matrixPtr;
    VECTOR scale;
    HeistScopeData* effect;
    ModelRenderDesc* desc;
    s16 brightness;
    s16 size;
    s16 color;
    s16 frame;
    s16 farDepth;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = effect->unkC;
    rotation.vy = effect->unk10;
    rotation.vz = effect->unk14;
    matrixPtr = &matrix;
    RotMatrix(&rotation, matrixPtr);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    size = effect->unk18;
    scale.vx = scale.vy = scale.vz = (s32)size;
    ScaleMatrix(matrixPtr, &scale);
    CompMatrix(&g_BattleWorldView.m, matrixPtr, matrixPtr);
    SetRotMatrix(matrixPtr);
    SetTransMatrix(matrixPtr);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801C0810;
    desc->flags = 8;
    desc->uvOffset = 0;
    desc->color = brightness = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    frame = effect->unk2;
    if (frame >= 0x2C) {
        color = brightness - ((frame - 0x2C) * 0xA);
        desc->color = color;
        if (color < 0) {
            desc->color = 0;
        }
    }
    D_801D9134 = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801D9134);
    if (effect->unk2 < 8) {
        D_800F5B70.r = D_800F5B70.g = 0x30;
        D_800F5B70.b = 0;
        farDepth = effect->unk2 * 384;
    } else if (effect->unk2 >= 52) {
        farDepth = 0xC00 - (effect->unk2 - 52) * 384;
        if (farDepth < 0) {
            farDepth = 0;
        }
    } else {
        farDepth = 0xC00;
    }
    if (effect->unk2 >= 60) {
        farDepth = 0;
        D_800F5B70.r = D_800F5B70.g = 0;
        effect->unk0 = -1;
    }
    D_800F5B74 = farDepth;
    if (D_80062D98 == 0) {
        if (effect->unk2 == 49) {
            for (i = 0; i < 10; i++) {
                if ((1 << i) & D_801D913C) {
                    func_800D5774(i);
                }
            }
        }
        effect->unkC += effect->unkE;
        effect->unk10 += effect->unk12;
        effect->unk14 += effect->unk16;
        if (effect->unk2 < 0x12) {
            effect->unk18 = (u16)effect->unk18 + effect->unk1A;
        }
        effect->unk2 = (s16)((u16)effect->unk2 + 1);
    }
}

void func_801B0354(void) {
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX* matrixPtr;
    VECTOR scale;
    HeistScopeData* effect;
    ModelRenderDesc* desc;
    s16 brightness;
    s16 size;
    s16 color;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = effect->unkC;
    rotation.vy = effect->unk10;
    rotation.vz = effect->unk14;
    matrixPtr = &matrix;
    RotMatrix(&rotation, matrixPtr);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    size = effect->unk18;
    scale.vx = scale.vy = scale.vz = (s32)size;
    ScaleMatrix(matrixPtr, &scale);
    CompMatrix(&g_BattleWorldView.m, matrixPtr, matrixPtr);
    SetRotMatrix(matrixPtr);
    SetTransMatrix(matrixPtr);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801C0810;
    desc->flags = 8;
    desc->uvOffset = 0;
    desc->color = brightness = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    frame = effect->unk2;
    if (frame >= 0x2C) {
        color = brightness - ((frame - 0x2C) * 0xA);
        desc->color = color;
        if (color < 0) {
            desc->color = 0;
        }
    }
    D_801D9134 = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801D9134);
    if (effect->unk2 >= 0x3C) {
        effect->unk0 = -1;
    }
    if (D_80062D98 == 0) {
        effect->unkC += effect->unkE;
        effect->unk10 += effect->unk12;
        effect->unk14 += effect->unk16;
        if (effect->unk2 < 0x12) {
            effect->unk18 = (u16)effect->unk18 + effect->unk1A;
        }
        effect->unk2 = (s16)((u16)effect->unk2 + 1);
    }
}

void func_801B054C(void) {
    HeistScopeData* effect;
    HeistScopeData* nextEffect;
    s32 slot;
    HeistScopeData* slots;

    g_BattleEffectSlots[g_BattleEffectCursor].unk0 = -1;
    slot = BattleEffectRegister(func_801B0074);
    slots = g_BattleEffectSlots;
    effect = &slots[slot];
    BattleEntityGetCenter(D_801D913C, &effect->Pos);
    effect->Pos.vy = -0x380;
    effect->unkC = 0;
    effect->unkE = -0x28;
    effect->unk10 = 0;
    effect->unk12 = 8;
    effect->unk14 = 0;
    effect->unk16 = -0x28;
    effect->unk18 = 0;
    effect->unk1A = 0x20C;
    nextEffect = &slots[BattleEffectRegister(func_801B0354)];
    nextEffect->Pos = effect->Pos;
    nextEffect->unkC = 0;
    nextEffect->unkE = 0x28;
    nextEffect->unk10 = 0;
    nextEffect->unk12 = -8;
    nextEffect->unk14 = 0;
    nextEffect->unk16 = 0x28;
    nextEffect->unk18 = 0;
    nextEffect->unk1A = 0xDA;
}

void func_801B0658(s32 targetMask) {
    D_801D9138 = (Lv5DeathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)].unk0;
    BattleSetLoadTimToVram(D_801B06F0, 0, 0, 0);
    BattleEffectRegister(func_801B054C);
    D_801D913C = targetMask;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0xA0);
}
