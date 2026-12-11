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

extern void* D_801E2FC4;
extern char D_801CAFC4[];
extern char D_801D6FC4[];
extern Lv5DeathData* D_801E2FC8;

void func_801B0F28(s32 targetMask);

typedef struct {
    /* 0x00 */ s16 State;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ SVECTOR unk4; // inferred
    /* 0x0C */ u16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10; // inferred
    /* 0x12 */ u16 unk12;
    /* 0x14 */ u16 unk14;     // inferred
    /* 0x16 */ u16 unk16;     // inferred
    /* 0x18 */ char pad18[8]; // maybe part of unk16[5]?
} HeistScopeData;             // size:0x20
extern s32 D_801C9364[];
extern s32 D_801C9D88[];
extern u_long D_801B0FC0[];
extern s32 D_801E2FCC;
extern CVECTOR D_800F5B70;
void func_801B0A38(void);
void func_801B0914(void);
void func_801B062C(void);
void func_801B0B04(void);
void func_801B0D48(void);
extern HeistScopeData g_BattleEffectSlots[];

static void func_801B0030(void) {
    D_801E2FC4 = g_dbIndex == 0 ? D_801CAFC4 : D_801D6FC4;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801E2FC8 = -1;
    }
}

static void func_801B0084(s32 targetMask) { func_801B0F28(targetMask); }

void func_801B00A4(void) {
    s32 baseColor;
    HeistScopeData* effect;
    SVECTOR rot;
    MATRIX mat;
    VECTOR scale;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = effect->unkC + effect->unkE;
    rot.vz = 0;
    RotMatrix(&rot, &mat);
    mat.t[0] = effect->unk4.vx;
    mat.t[1] = effect->unk4.vy;
    mat.t[2] = effect->unk4.vz;
    scale.vx = scale.vy = scale.vz = (s16)effect->unk12;
    ScaleMatrix(&mat, &scale);
    CompMatrix(&g_BattleWorldView.m, &mat, &mat);
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801C9364;
    desc->flags = MODEL_SEMI_TRANS;
    desc->uvOffset = 0;
    baseColor = 0x80;
    desc->color = baseColor;
    desc->tpage = 0x20;
    desc->clut = 0;
    if ((s16)effect->unk2 < 0xD) {
        desc->color = 0x80 - (0xD - (s16)effect->unk2) * 9;
    } else if ((s16)effect->unk2 >= 0x14) {
        desc->color = 0x80 - ((s16)effect->unk2 - 0x14) * 14;
    }
    D_801E2FC4 = func_800D29D4(desc, (u_long**)&g_cDb->unk70, 12, D_801E2FC4);
    if ((s16)effect->unk2 >= 0x1D) {
        effect->State = -1;
    }
    if (D_80062D98 == 0) {
        effect->unk12 += effect->unk14;
        if ((s16)effect->unk12 < 0) {
            effect->unk12 = 0x7000;
        }
        effect->unkC += effect->unk10;
        effect->unk2++;
    }
}

void func_801B0284(void) {
    s32 baseColor;
    HeistScopeData* effect;
    SVECTOR rot;
    MATRIX mat;
    VECTOR scale;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = effect->unkC + effect->unkE;
    rot.vz = 0;
    RotMatrix(&rot, &mat);
    mat.t[0] = effect->unk4.vx;
    mat.t[1] = effect->unk4.vy;
    mat.t[2] = effect->unk4.vz;
    scale.vx = scale.vy = scale.vz = (s16)effect->unk12;
    ScaleMatrix(&mat, &scale);
    CompMatrix(&g_BattleWorldView.m, &mat, &mat);
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801C9D88;
    desc->flags = MODEL_SEMI_TRANS;
    desc->uvOffset = 0;
    baseColor = 0x80;
    desc->color = baseColor;
    desc->tpage = 0x20;
    desc->clut = 0;
    if ((s16)effect->unk2 < 0xD) {
        desc->color = 0x80 - (0xD - (s16)effect->unk2) * 9;
    } else if ((s16)effect->unk2 >= 0x16) {
        desc->color = 0x80 - ((s16)effect->unk2 - 0x16) * 9;
    }
    D_801E2FC4 = func_800D29D4(desc, (u_long**)&g_cDb->unk70, 12, D_801E2FC4);
    if ((s16)effect->unk2 >= 0x23) {
        effect->State = -1;
    }
    if (D_80062D98 == 0) {
        effect->unk12 += effect->unk14;
        if ((s16)effect->unk12 < 0) {
            effect->unk12 = 0x7000;
        }
        effect->unkC += effect->unk10;
        effect->unk2++;
    }
}

void func_801B0458(void) {
    s32 baseColor;
    HeistScopeData* effect;
    SVECTOR rot;
    MATRIX mat;
    VECTOR scale;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = effect->unkC + effect->unkE;
    rot.vz = 0;
    RotMatrix(&rot, &mat);
    mat.t[0] = effect->unk4.vx;
    mat.t[1] = effect->unk4.vy;
    mat.t[2] = effect->unk4.vz;
    scale.vx = scale.vy = scale.vz = (s16)effect->unk12;
    ScaleMatrix(&mat, &scale);
    CompMatrix(&g_BattleWorldView.m, &mat, &mat);
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801C9D88;
    desc->flags = MODEL_SEMI_TRANS;
    desc->uvOffset = 0;
    baseColor = 0x80;
    desc->color = baseColor;
    desc->tpage = 0x20;
    desc->clut = 0;
    if ((s16)effect->unk2 < 0xD) {
        desc->color = 0x80 - (0xD - (s16)effect->unk2) * 9;
    } else if ((s16)effect->unk2 >= 0x17) {
        desc->color = 0x80 - ((s16)effect->unk2 - 0x17) * 9;
    }
    D_801E2FC4 = func_800D29D4(desc, (u_long**)&g_cDb->unk70, 12, D_801E2FC4);
    if ((s16)effect->unk2 >= 0x24) {
        effect->State = -1;
    }
    if (D_80062D98 == 0) {
        effect->unk12 += effect->unk14;
        if ((s16)effect->unk12 < 0) {
            effect->unk12 = 0x7000;
        }
        effect->unkC += effect->unk10;
        effect->unk2++;
    }
}

void func_801B062C(void) {
    HeistScopeData* effect;
    HeistScopeData* child;
    s32 i;
    s32 size;
    s16 fade;
    s16* frame;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if ((s16)effect->unk2 == 8) {
            size = (s16)effect->unk12 << 12;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B00A4)];
            child->unkC = 0;
            child->unkE = 0;
            child->unk10 = -0x14;
            child->unk4 = effect->unk4;
            child->unk12 = (size / 750) >> 1;
            child->unk14 = size / 24000;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0284)];
            child->unkC = 0;
            child->unkE = -0x400;
            child->unk10 = -0x22;
            child->unk4 = effect->unk4;
            child->unk12 = (size / 620) >> 1;
            child->unk14 = size / 19840;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0458)];
            child->unkC = 0;
            child->unkE = -0x400;
            child->unk10 = -0x1A;
            child->unk4 = effect->unk4;
            child->unk12 = (size / 600) >> 1;
            child->unk14 = size / 19200;
        }
        if ((s16)effect->unk2 < 8) {
            D_800F5B70.r = 0x20;
            D_800F5B70.b = 0;
            D_800F5B70.g = 0;
            fade = (s16)effect->unk2 * 448;
        } else if ((s16)effect->unk2 >= 0x26) {
            fade = 0xE00 - ((s16)effect->unk2 - 0x26) * 597;
            if (fade < 0) {
                fade = 0;
            }
        } else {
            fade = 0xE00;
        }
        if ((s16)effect->unk2 == 0x1D) {
            for (i = 0; i < 10; i++) {
                if ((1 << i) & D_801E2FCC) {
                    func_800D5774(i);
                }
            }
        }
        if ((s16)effect->unk2 >= 0x2E) {
            fade = 0;
            D_800F5B70.r = 0;
            effect->State = -1;
        }
        D_800F5B74 = fade;
        frame = (s16*)&effect->unk2;
        (*frame)++;
    }
}

void BattleFixedPointRampReconfigure(s32 arg0);
void func_800D5138(s32 arg0);
extern SpriteRenderDesc D_801CAFAC;

void func_801B0914(void) {
    HeistScopeData* slot;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&slot->unk4, (s16)slot->unk12, -slot->unk10);
    D_801E2FC4 = func_800D4D90(&D_801CAFAC, (u32**)g_cDb->unk70, 0xC, D_801E2FC4);
    if ((s16)slot->unk2 >= 0xC) {
        slot->State = -1;
    }
    if (D_80062D98 == 0) {
        switch ((s16)slot->unk2) {
        case 2:
        case 6:
            func_800D5138(1);
        case 0:
        case 1:
        case 5:
        case 8:
        case 9:
        case 10:
        case 11:
            slot->unk12 -= slot->unk14;
            break;
        case 3:
            BattleFixedPointRampReconfigure(2);
            slot->unk12 -= slot->unk14;
            break;
        case 4:
            slot->unk12 = slot->unk16;
            break;
        case 7:
            BattleFixedPointRampReconfigure(4);
            slot->unk12 -= slot->unk14;
            break;
        }
        slot->unk2 += 1;
    }
}

extern u16 D_801CAFC0;

void func_801B0A38(void) {
    HeistScopeData* slot;
    u16* frame;
    s32 scaleDepth;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = &D_801CAFC0;
    *frame = slot->unk2;
    scaleDepth = slot->unk12 << 0x10;
    BattleSetBillboardMatrix(&slot->unk4, scaleDepth >> 0x10, -(scaleDepth >> 0x12));
    D_801E2FC4 = func_800D4D90((SpriteRenderDesc*)((char*)frame - 8), (u32**)g_cDb->unk70, 0xC, D_801E2FC4);
    if ((s16)slot->unk2 >= 7) {
        slot->State = -1;
    }
    if (D_80062D98 == 0) {
        slot->unk2 = slot->unk2 + 1;
    }
}

void func_801B0B04(void) {
    HeistScopeData* effect;
    HeistScopeData* child;
    s32 i;
    s32 range;
    s32 diameter;
    s32 step;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if ((u32)((u16)(s16)effect->unk2 - 3) < 0x22) {
            range = (s16)effect->unk12;
            step = (range << 12) / 650;
            range += range >> 1;
            diameter = range * 2;
            for (i = 0; i < 3; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0A38)];
                child->unk4 = effect->unk4;
                child->unk4.vx += rand() % diameter - range;
                child->unk4.vy += rand() % diameter - range;
                child->unk4.vz += rand() % diameter - range;
                child->unk12 = ((s16)effect->unk14 + 0x800 + rand() % 0x1000) * step >> 12;
            }
            effect->unk14 += effect->unk16;
        }
        if ((s16)effect->unk2 >= 0x2E) {
            effect->State = -1;
        }
        effect->unk2++;
    }
}

void func_801B0D48(void) {
    HeistScopeData* effect;
    HeistScopeData* child;
    s32 i;
    s32 count;
    s32 unit;
    s32 size;
    HeistScopeData* slots;

    i = 0;
    count = 0;
    for (; i < 10; i++) {
        if ((1 << i) & D_801E2FCC) {
            count++;
            if (count == 1) {
                unit = i;
            }
        }
    }
    g_BattleEffectSlots[g_BattleEffectCursor].State = -1;
    slots = g_BattleEffectSlots;
    effect = &slots[BattleEffectRegister(func_801B0914)];
    if (count == 1) {
        BattleGetPartPosition(unit, g_BattleModels[unit].boneIndices[0], &effect->unk4);
        size = g_BattleModels[unit].collisionRadius + 0x100;
        if (size > 0x76C) {
            size = 0x76C;
        }
    } else {
        BattleEntityGetCenter(D_801E2FCC, &effect->unk4);
        size = 0x600;
        effect->unk4.vy = -0x500;
    }
    effect->unk12 = 0x5555;
    effect->unk14 = 0xAAA;
    effect->unk10 = size >> 1;
    effect->unk16 = effect->unk12;

    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B062C)];
    child->unk4 = effect->unk4;
    child->unk12 = size;

    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B04)];
    child->unk4 = effect->unk4;
    child->unk12 = size;
    child->unk14 = 0;
    child->unk16 = 0x80;
}

void func_801B0F28(s32 targetMask) {
    D_801E2FC8 = (Lv5DeathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0030)].State;
    BattleSetLoadTimToVram(D_801B0FC0, 0, 0, 0);
    BattleEffectRegister(func_801B0D48);
    D_801E2FCC = targetMask;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x8E);
}
