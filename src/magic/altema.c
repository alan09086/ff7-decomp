//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern s32 D_801C1074;
extern CVECTOR D_800F5B70;
extern u8 D_800F8380;
extern s16 D_801C1E1C;
extern s32 D_801D9EB8;

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    s32 color;
    s32 colorStep;
    char pad0C[0x14];
} AltemaFadeData;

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
    /* 0x18 */ char pad18[8];
} Lv5DeathData; // size:0x20

typedef struct {
    /* 0x00 */ PRIM_TAG(tag);
    /* 0x04 */ u_long rgb0; // code byte at 0x07
    /* 0x08 */ s32 xy0;
    /* 0x0C */ u_long rgb1;
    /* 0x10 */ s32 xy1;
    /* 0x14 */ u_long rgb2;
    /* 0x18 */ s32 xy2;
    /* 0x1C */ u_long rgb3;
    /* 0x20 */ s32 xy3;
} PolyG4Packet; // size:0x24

typedef struct {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ u_long unk10;
} AltemaTable;

typedef struct {
    /* 0x00 */ AltemaTable* unk0;
    /* 0x04 */ char pad04[4];
    /* 0x08 */ PolyG4Packet* unk8;
    /* 0x0C */ char pad0C[0x30];
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ u_long unk44;
} AltemaWork;

extern void* D_801D9EB0;
extern char D_801C1EB0[];
extern char D_801CDEB0[];
extern Lv5DeathData* D_801D9EB4;
extern Lv5DeathData g_BattleEffectSlots[];
// Sprite position and texture-coordinate symbols are separate in the data.
extern s16 D_801C1DEC[2];
extern u8 D_801C1DF0[];
extern s16 D_801C1DFC[4];
extern s16 D_801C1E04[6];
extern s32 D_801C1E10[];
extern s32 D_801C1E14[];
extern s32 D_801C1E18[];

void func_801B0EC4(s32 targetMask);

static void func_801B0000(void) {
    D_801D9EB0 = g_dbIndex == 0 ? D_801C1EB0 : D_801CDEB0;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801D9EB4 = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B0EC4(targetMask); }

void func_801B0074(void) {
    Lv5DeathData* effect;
    s16 animationFrame;
    s32 frame;
    u16 unk12;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->unk16 != 0) {
        frame = (0xF - effect->AnimationFrame) >> 2;
    } else {
        frame = (s32)((u16)effect->AnimationFrame << 0x10) >> 0x12;
    }
    D_801C1DF0[0] = frame << 5;
    unk12 = effect->unk12;
    D_801C1E04[0] = unk12;
    D_801C1DFC[0] = (s16)unk12;
    D_801C1E10[0] = (s32)effect->Pos.vx;
    D_801C1E14[0] = (s32)effect->Pos.vy;
    D_801C1E18[0] = (s32)effect->Pos.vz;
    SetRotMatrix((MATRIX*)D_801C1DFC);
    SetTransMatrix((MATRIX*)D_801C1DFC);
    D_801D9EB0 = BattleEffectSpriteAdd((BattleSpriteDesc*)D_801C1DEC, g_cDb->unk70, 0xC, D_801D9EB0);
    if (D_80062D98 == 0) {
        animationFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animationFrame;
        if (animationFrame >= 0xF) {
            effect->StartFrame = -1;
        }
        effect->Pos.vx = (u16)effect->Pos.vx + effect->Scale;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->u.TargetIndex;
        effect->Pos.vz = (u16)effect->Pos.vz + effect->unk10;
    }
}

void func_801B01E0(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    ModelRenderDesc* desc;
    Lv5DeathData* effect;
    Lv5DeathData* newEffect;
    s16 color;
    u16 frame;
    u16 position;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0x400;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rot, &matrix);
    matrix.t[0] = effect->unk10;
    matrix.t[1] = -0x1E;
    matrix.t[2] = effect->u.TargetIndex;
    scale.vx = scale.vy = scale.vz = (s16)effect->Scale;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801C1074;
    desc->flags = 8;
    desc->uvOffset = 0;
    color = 0x80;
    desc->color = color;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= 0x1C) {
        desc->color = color - ((effect->AnimationFrame - 0x1C) * 0xA);
    }
    D_801D9EB0 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801D9EB0);
    if (effect->AnimationFrame >= 0x28) {
        effect->StartFrame = -1;
    }
    if (effect->unk10 >= effect->unk14) {
        effect->StartFrame = -1;
    }
    if ((effect->unk16 != 0) && (effect->StartFrame != -1) && (effect->unk10 >= 0)) {
        newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B01E0)];
        newEffect->AnimationFrame = effect->AnimationFrame;
        newEffect->Scale = effect->Scale;
        newEffect->u.TargetIndex = effect->u.TargetIndex;
        newEffect->unk10 = effect->unk10 - effect->unk14;
        newEffect->unk12 = effect->unk12;
        newEffect->unk14 = effect->unk14;
        newEffect->unk16 = 1;
        effect->unk16 = 0;
    }
    if (D_80062D98 == 0) {
        position = effect->unk10;
        frame = effect->AnimationFrame + 1;
        effect->unk10 = position + effect->unk12;
        effect->AnimationFrame = frame;
    }
}

extern s32 D_801C1810;

void func_801B0420(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    ModelRenderDesc* desc;
    Lv5DeathData* effect;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rot, &matrix);
    matrix.t[1] = -0x1E;
    matrix.t[0] = 0;
    matrix.t[2] = 0x200;
    scale.vx = scale.vy = scale.vz = (s16)effect->Scale;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801C1810;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    D_801D9EB0 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801D9EB0);
    if (effect->AnimationFrame >= 0x20) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x14) {
            effect->Scale += (u16)effect->u.TargetIndex;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

PolyG4Packet* func_801B0580(AltemaWork* arg0, s16 frame) {
    PolyG4Packet* prim = arg0->unk8;
    s32 count = arg0->unk40;
    s32 i;
    s32 xyA = 0;
    s32 xyB = 0x13F;
    s32 step = arg0->unk3C << 16;
    u_long rgb = arg0->unk44;

    for (i = 0; i < count; i++) {
        prim->xy2 = xyA;
        xyA += step;
        prim->xy3 = xyB;
        xyB += step;
        prim->xy0 = xyA;
        prim->xy1 = xyB;
        prim->rgb3 = rgb;
        prim->rgb2 = rgb;
        prim->rgb1 = rgb;
        prim->rgb0 = rgb;
        setlen(prim, 8);
        setcode(prim, 0x3A);
        addPrim(&arg0->unk0->unk10, prim);
        prim++;
    }
    return prim;
}

PolyG4Packet* func_801B0650(AltemaWork* arg0, s32 frame) {
    s16 arg1 = frame;
    PolyG4Packet* prim = arg0->unk8;
    s32 rgbStep = arg0->unk44;
    s32 y0 = 0x5A0000;
    s32 y1 = 0x5A013F;
    s32 rgb = 0;
    s32 i = 0;
    s32 step = arg0->unk3C << 16;
    s32 count = arg0->unk40;

    for (; i < count; i++) {
        if (i < arg1) {
            y0 -= step;
            y1 -= step;
        } else {
            prim->xy2 = y0;
            y0 -= step;
            prim->xy3 = y1;
            y1 -= step;
            prim->rgb3 = rgb;
            prim->rgb2 = rgb;
            rgb += rgbStep;
            prim->xy0 = y0;
            prim->xy1 = y1;
            if (rgb > 0xFFFFFF) {
                rgb = 0xFFFFFF;
            }
            setlen(prim, 8);
            prim->rgb1 = rgb;
            prim->rgb0 = rgb;
            setcode(prim, 0x3A);
            addPrim(&arg0->unk0->unk10, prim);
            prim++;
        }
    }
    y0 = 0x5A0000;

    y1 = 0x5A013F;
    rgb = 0;
    i = 0;
    rgbStep = arg0->unk44;
    for (; i < count; i++) {
        if (i < arg1) {
            y0 += step;
            y1 += step;
        } else {
            prim->xy0 = y0;
            y0 += step;
            prim->xy1 = y1;
            y1 += step;
            prim->rgb1 = rgb;
            prim->rgb0 = rgb;
            rgb += rgbStep;
            prim->xy2 = y0;
            prim->xy3 = y1;
            if (rgb > 0xFFFFFF) {
                rgb = 0xFFFFFF;
            }
            setlen(prim, 8);
            prim->rgb3 = rgb;
            prim->rgb2 = rgb;
            setcode(prim, 0x3A);
            addPrim(&arg0->unk0->unk10, prim);
            prim++;
        }
    }
    return prim;
}

void func_801B0850(void) {
    AltemaFadeData* effect;
    Lv5DeathData* newEffect;
    s32 i;
    s32 targetBit;

    effect = (AltemaFadeData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 0x20) {
        ((AltemaWork*)0x1F800000)->unk3C = 6;
        ((AltemaWork*)0x1F800000)->unk40 = 0x1E;
        ((AltemaWork*)0x1F800000)->unk0 = (AltemaTable*)g_cDb->unk70;
        ((AltemaWork*)0x1F800000)->unk8 = D_801D9EB0;
        ((AltemaWork*)0x1F800000)->unk44 = effect->color;
        D_801D9EB0 = func_801B0580((AltemaWork*)0x1F800000, effect->AnimationFrame);
    } else {
        ((AltemaWork*)0x1F800000)->unk3C = 3;
        ((AltemaWork*)0x1F800000)->unk40 = 0x1E;
        ((AltemaWork*)0x1F800000)->unk0 = (AltemaTable*)g_cDb->unk70;
        ((AltemaWork*)0x1F800000)->unk8 = D_801D9EB0;
        ((AltemaWork*)0x1F800000)->unk44 = effect->colorStep;
        D_801D9EB0 = func_801B0650((AltemaWork*)0x1F800000, effect->AnimationFrame - 0x20);
    }
    if (effect->AnimationFrame == 0x20) {
        newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B01E0)];
        newEffect->Scale = 0xB6;
        newEffect->u.TargetIndex = 0x200;
        newEffect->unk10 = 0;
        newEffect->unk12 = 0xA;
        newEffect->unk14 = 0x107;
        newEffect->unk16 = 1;
        newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B01E0)];
        newEffect->Scale = 0xDA;
        newEffect->u.TargetIndex = 0x228;
        newEffect->unk10 = 0;
        newEffect->unk12 = 4;
        newEffect->unk14 = 0x13B;
        newEffect->unk16 = 1;
        D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
        D_801C1E1C = 0x1000;
        D_800F8380 |= 7;
    }
    if (effect->AnimationFrame >= 0x4A) {
        if (effect->AnimationFrame == 0x4B) {
            D_800F8380 &= ~7;
        }
        D_801C1E1C = 0x1000 - (effect->AnimationFrame - 0x4A) * 0x199;
        if (D_801C1E1C < 0) {
            D_801C1E1C = 0;
        }
    }
    if (effect->AnimationFrame >= 0x54) {
        D_801C1E1C = 0;
        effect->StartFrame = -1;
    }
    D_800F5B74 = D_801C1E1C;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0x4E) {
            for (i = 0, targetBit = 1; i < 10; i++) {
                if (D_801D9EB8 & (targetBit << i)) {
                    func_800D5774(i);
                }
            }
        }
        if (effect->AnimationFrame < 0x20) {
            effect->color += 0x80808;
            if (effect->color > 0xFFFFFF) {
                effect->color = 0xFFFFFF;
            }
        } else {
            effect->colorStep -= 0x20202;
            if (effect->colorStep < 0x10101) {
                effect->colorStep = 0x10101;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern u16 D_801C1E20[];
extern u16 D_801C1E50[];
extern u16 D_801C1E80[];

void func_801B0BBC(void) {
    Lv5DeathData* cursorSlot;
    Lv5DeathData* effect;
    Lv5DeathData* slot;
    s16 animFrame;
    u32 tableIndex;
    s32 sparkCount;
    s32 rnd;
    s32 rnd2;
    s32 rnd3;
    s16 angle;

    if (D_80062D98 == 0) {
        cursorSlot = &g_BattleEffectSlots[g_BattleEffectCursor];
        animFrame = cursorSlot->AnimationFrame;
        if (animFrame <= 0) {
            tableIndex = cursorSlot->unk16;
            for (sparkCount = 0; sparkCount < 0x18; sparkCount++, tableIndex++) {
                effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
                effect->Pos.vy = -0x1E;
                effect->Pos.vx = 0;
                effect->Pos.vz = 0x1000;
                effect->Scale = D_801C1E20[tableIndex] * 2;
                effect->u.TargetIndex = D_801C1E50[tableIndex] * 2;
                effect->unk10 = D_801C1E80[tableIndex] * 4;
                angle = (rand() % 0x1000) + 0x800;
                effect->unk12 = angle;
                effect->unk16 = (angle >> 3) & 1;
            }
            cursorSlot->unk16 = tableIndex;
        } else if (animFrame < 3) {
            sparkCount = 0;
            do {
                effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
                effect->Pos.vy = -0x1E;
                effect->Pos.vx = 0;
                effect->Pos.vz = 0x1000;
                rnd = rand();
                effect->Scale = ((rnd % 0x80) - 0x40) * 2;
                rnd2 = rand();
                effect->u.TargetIndex = ((rnd2 % 0x80) - 0x40) * 2;
                effect->unk10 = ((effect->Scale & 0xF) + 0xA) * 4;
                angle = (rand() % 0x1000) + 0x800;
                sparkCount++;
                effect->unk12 = angle;
                effect->unk16 = (angle >> 3) & 1;
            } while (sparkCount < 0x18);
        }
        if (cursorSlot->AnimationFrame >= 2) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0420)];
            effect->Scale = 0;
            effect->u.TargetIndex = 0x12;
            effect->unk16 = 0;
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0850)];
            *(s32*)&slot->Pos = 0;
            *((s32*)&slot->Pos + 1) = 0x242424;
            cursorSlot->StartFrame = -1;
        }
        cursorSlot->AnimationFrame = (u16)cursorSlot->AnimationFrame + 1;
    }
}

void func_801B0BBC(void);

void func_801B0E7C(void) {
    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    BattleEffectRegister(func_801B0BBC);
}

extern u_long D_801B0F54[];

void func_801B0EC4(s32 targetMask) {
    D_801D9EB4 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0F54, 0, 0, 0);
    BattleEffectRegister(func_801B0E7C);
    D_801D9EB8 = targetMask;
    BattleAkaoCommand(0x21, 0x40, 0x136, 0x137);
}
