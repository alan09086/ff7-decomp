//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[4];
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ s16 Scale;
    /* 0x12 */ s16 Rise; // taken from Pos.vy each frame
    /* 0x14 */ char pad14[0xC];
} BioBubbleData;
extern CVECTOR D_801E1CEC;
extern u16 D_801E1CF0[2];

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    s16 Actor;
    char pad6[2];
    SVECTOR Pos;
    s16 unk10;
    char pad12[0xE];
} Bioga1Data; // size:0x20

typedef struct {
    u8 bytes[8];
} Bioga1Block;

extern Bioga1Data g_BattleEffectSlots[];
extern ModelRenderDesc D_801E1C60;
extern s32* D_801E1C70[4];
extern s32* D_801E1C80[4];
extern MATRIX D_801E1C90;
extern u8 D_801B0DA4[];
extern u8 D_801E1EF4[];
extern void* D_801EDEF4;

s32 rand(void);
void func_801B0958(void);
void func_801B0C8C(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0C8C(targetMask, callbackArg); }

void func_801B0020(void) {
    Bioga1Data* effect;
    SVECTOR* dst;
    SVECTOR* src;
    s32* modelA;
    s32* modelB;
    s32 count;
    s32 i;
    s32 frame;
    s32 y;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E1C90.m[0][0] = (rsin((effect->AnimationFrame + effect->StartFrame * 3) * 273) * 512 >> 12) + 0x1200;
    D_801E1C90.m[1][1] = (rsin((effect->AnimationFrame + effect->StartFrame * 3) * 409) * 512 >> 12) + 0x1200;
    frame = effect->AnimationFrame;
    if (frame < 5) {
        D_801E1C90.m[0][0] = D_801E1C90.m[0][0] * frame / 5;
        D_801E1C90.m[1][1] = D_801E1C90.m[1][1] * effect->AnimationFrame / 5;
    } else {
        frame -= 5;
        if (frame >= 20) {
            frame -= 20;
            if (frame < 10) {
                D_801E1C90.m[0][0] = D_801E1C90.m[0][0] * (10 - frame) / 10;
                D_801E1C90.m[1][1] = D_801E1C90.m[1][1] * (10 - frame) / 10;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    scale = (D_801E1C90.m[0][0] * effect->unk10) >> 12;
    D_801E1C90.m[0][0] = scale > 0x7FFF ? 0x7FFF : scale;
    scale = (D_801E1C90.m[1][1] * effect->unk10) >> 12;
    D_801E1C90.m[1][1] = scale > 0x7FFF ? 0x7FFF : scale;
    modelA = D_801E1C70[effect->StartFrame];
    modelB = D_801E1C80[effect->StartFrame];
    dst = (SVECTOR*)(modelA + 1);
    src = (SVECTOR*)(modelB + 1);
    count = *modelA / 8;
    for (i = 0; i < count; i++) {
        dst[i].vx = src[i].vx + (rsin(i * 500 + effect->AnimationFrame * 75 * 4) * 50 >> 12);
        rcos(0);
        y = src[i].vy;
        dst[i].vy = y;
    }
    BattleSetMatrixPosition(&effect->Pos, 0, &D_801E1C90);
    SetRotMatrix(&D_801E1C90);
    SetTransMatrix(&D_801E1C90);
    D_801E1C60.model = D_801E1C70[effect->StartFrame];
    D_801EDEF4 = func_800D29D4(&D_801E1C60, g_cDb->unk70, 12, D_801EDEF4);
    if (!D_80062D98) {
        effect->AnimationFrame++;
    }
}

extern Bioga1Block D_801D0E88[];
extern Bioga1Block* D_801DDD88[];
extern MATRIX D_801E1CC0;
extern ModelRenderDesc D_801E1CB0;

void func_801B03B0(void) {
    s32 unused[2]; // Eight bytes of stack space unused by the target.
    VECTOR* scale;
    Bioga1Data* effect;
    MATRIX* matrix;
    Bioga1Block* src;
    s32 pulse;
    s32 ratio;
    s32 size;
    s32 i;
    s32 frame;
    s32 currentFrame;

    scale = (VECTOR*)0x1F800020;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = (MATRIX*)0x1F800000;
    pulse = ((s32)(rsin(effect->AnimationFrame * 0x111) << 8) >> 0xD) + 0xE80;
    frame = effect->AnimationFrame;
    if (frame < 10) {
        ratio = (frame << 0xC) / 10;
    } else {
        frame -= 10;
        if (frame < 20) {
            ratio = 0x1000;
        } else {
            frame -= 20;
            if (frame < 10) {
                ratio = (-(frame << 0xC) / 10) + 0x1000;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    size = (((pulse * ratio) >> 0xC) * effect->unk10) >> 0xC;
    if (size > 0x7FFF) {
        size = 0x7FFF;
    }
    scale->vx = scale->vy = scale->vz = size;
    if (D_80062D98 == 0) {
        src = D_801DDD88[(u16)effect->AnimationFrame & 0xF];
        for (i = 0; i < 0x146; i++) {
            D_801D0E88[i] = src[i];
        }
    }
    D_801E1CC0.t[0] = effect->Pos.vx;
    D_801E1CC0.t[1] = effect->Pos.vy;
    D_801E1CC0.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801E1CC0, matrix);
    ScaleMatrix(matrix, scale);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801EDEF4 = func_800D29D4(&D_801E1CB0, (u32**)g_cDb->unk70, 0xC, D_801EDEF4);
    if (D_80062D98 == 0) {
        currentFrame = effect->AnimationFrame;
        // Identical arms: the target has both.
        if (currentFrame * 4 % 15 < 2) {
            effect->AnimationFrame = currentFrame + 1;
        } else {
            effect->AnimationFrame = currentFrame + 1;
        }
    }
}

static void func_801B0600(void) {
    BioBubbleData* effect;
    SpriteRenderDesc* desc;
    s32 frame;

    effect = (BioBubbleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 10) {
        *(s32*)&D_801E1CEC = 0x2C808080;
    } else {
        frame -= 10;
        if (frame < 10) {
            D_801E1CEC.cd = 0x2E;
            D_801E1CEC.r = D_801E1CEC.g = D_801E1CEC.b = (frame * -0x80) / 10 + 0x80;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    D_801E1CF0[0] = effect->AnimationFrame % 7;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, 0);
    desc = (SpriteRenderDesc*)((u8*)D_801E1CF0 - 8);
    D_801EDEF4 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EDEF4);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        effect->Pos.vy -= effect->Rise;
    }
}

void func_801B0778(void) {
    Bioga1Data* effect;
    BioBubbleData* bubble;
    s32 scale;
    s32 spread;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        bubble = (BioBubbleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0600)];
        spread = (u16)effect->Pos.vx + (((rand() % 2000 - 1000) * effect->unk10) >> 12);
        bubble->Pos.vy = 0;
        bubble->Pos.vx = spread;
        bubble->Pos.vz = (u16)effect->Pos.vz + (((rand() % 2000 - 1000) * effect->unk10) >> 12);
        scale = ((rand() % 2560 + 0x1000) * effect->unk10) >> 12;
        if (scale > 0x7FFF) {
            scale = 0x7FFF;
        }
        bubble->Scale = scale;
        bubble->Rise = rand() % 140 + 10;
        if (++effect->AnimationFrame >= 30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0020(void);
void func_801B03B0(void);
void func_801B0778(void);

void func_801B0958(void) {
    Bioga1Data* effect;
    Bioga1Data* child;
    s16 frame;
    s32 offset;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B03B0)];
            *(Bioga1Block*)&child->Pos = *(Bioga1Block*)&effect->Pos;
            child->unk10 = (u16)effect->unk10;
        }
        if (((u16)effect->AnimationFrame < 8U) && !((u16)effect->AnimationFrame & 1)) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
            child->StartFrame = (s16)((s16)(u16)effect->AnimationFrame / 2);
            offset = rand();
            child->Pos.vx = ((u16)effect->Pos.vx + (offset - (offset / 0x800) * 0x800)) - 0x400;
            offset = rand();
            child->Pos.vy = ((u16)effect->Pos.vy + (offset - (offset / 0x800) * 0x800)) - 0x400;
            offset = rand();
            child->Pos.vz = ((u16)effect->Pos.vz + (offset - (offset / 0x800) * 0x800)) - 0x400;
            child->unk10 = (u16)effect->unk10;
        }
        if (effect->AnimationFrame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0778)];
            *(Bioga1Block*)&child->Pos = *(Bioga1Block*)&effect->Pos;
            child->unk10 = (u16)effect->unk10;
        }
        frame = effect->AnimationFrame;
        if (frame == 0x1E) {
            func_800D5774((u32)effect->Actor);
            if (effect->AnimationFrame == frame) {
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0B94(s32 actor) {
    Bioga1Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0958)];
    effect->Actor = actor;
    BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[0], &effect->Pos);
    effect->unk10 = func_800D55A4(actor);
}

void func_801B0C24(void) {
    Bioga1Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EDEF4 = effect->AnimationFrame == 0 ? D_801E1EF4 : D_801B0DA4;
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

extern u8 D_801517BC;
extern u16 D_801B0E38[];
extern u16 D_801E1CF4[15][16];

void func_801B0C8C(s32 targetMask, s32 callbackArg) {
    s32 row;
    s32 col;
    s32 diff;
    u16* steps;

    BattleEffectRegister(func_801B0C24);
    if (D_801517BC == 0) {
        steps = D_801B0E38;
        for (row = 0; row < 15; row++) {
            D_801E1CF4[row][0] = 0;
            for (col = 1; col < 16; col++) {
                diff = col - row;
                if (diff >= 2) {
                    D_801E1CF4[row][col] = steps[diff];
                } else {
                    D_801E1CF4[row][col] = steps[1];
                }
            }
        }
        BattleSetLoadTimToVram((u_long*)D_801B0DA4, 0, 0, 0);
    }
    MagicAnimationRegister(targetMask, callbackArg, 0, (void (*)(s32, s32))func_801B0B94);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x5A);
}
