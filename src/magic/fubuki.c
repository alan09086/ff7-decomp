//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

extern s16 D_801D1B0C;
extern s16 D_801D1B0E;
extern s16 D_801D1B48;
extern u8 D_800F8380;
void func_801B0400(void);
void func_801B0730(void);
s32 rand(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern CVECTOR D_800F5B70;
extern u_long D_801B1898[];
extern s32 D_801D1970;
extern u16 D_801D1AFC[2];
extern void* D_80163C74;
extern ModelRenderDesc D_801D1B38;
extern JinraiData g_BattleDetachedSlots[];
extern s16 g_BattleDetachedCursor;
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
extern u8 D_801D27CC[2][0xC000];
extern void* D_801EA7CC;
extern Hari1000Data g_BattleEffectSlots[];

typedef struct {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    char pad04[4];
} RandomOffset;
extern RandomOffset D_801D1B4E[];

void func_801B0DAC(s32 target, s32 callbackArg);
void func_801B0F20(s32 targetMask, s32 callbackArg);

static void func_801B0020(s32 targetMask, s32 callbackArg) { func_801B0F20(targetMask, callbackArg); }

static void func_801B0040(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EA7CC = D_801D27CC[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B00AC(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1000, 0);
    D_801D1AFC[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D1AFC - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D1970) {
            effect->StartFrame = -1;
        }
    }
}

extern MATRIX D_801B0000;
extern s8 D_801D1B04;
extern s8 D_801D1B05;
extern s8 D_801D1B06;

void func_801B0168(void) {
    VECTOR scale;
    MATRIX matrix;
    Hari1000Data* effect;
    s8* colorSlot;
    s16 nextFrame;
    s8 color;

    matrix = D_801B0000;
    scale.vx = scale.vy = scale.vz = 0xC00;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    colorSlot = &D_801D1B04;
    color = D_801D1B0C * 0x10;
    D_801D1B06 = color;
    D_801D1B05 = color;
    *colorSlot = color;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)(colorSlot - 4), (u32**)g_cDb->unk4070, 1, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx = (u16)effect->Pos.vx + 4;
        effect->Pos.vy = (u16)effect->Pos.vy + 4;
        if (effect->AnimationFrame < 8) {
            D_801D1B0C = (u16)D_801D1B0C + 1;
        }
        if (effect->AnimationFrame >= 0x26) {
            D_801D1B0C = (u16)D_801D1B0C - 1;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x2D) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B032C(s16 brightness) {
    s16 i;
    s32 code;
    s32 tag;
    s32 shade;
    s32 otIndex;
    TILE_1* dot;

    i = 0;
    code = 0x6A;
    tag = 0x02000000;
    shade = brightness << 4;
    otIndex = 0x10;
    for (; i < 400; i++) {
        dot = D_80163C74;
        dot->code = code;
        dot->tag = tag;
        PSYZ_TAG_WORD(dot, tag);
        dot->x0 = D_801D1B4E[i].x;
        dot->y0 = D_801D1B4E[i].y;
        dot->r0 = shade;
        dot->g0 = shade;
        dot->b0 = shade;
        addPrim(&g_cDb->unk70[otIndex], dot);
        D_80163C74 = dot + 1;
    }
}

void func_801B0400(void) {
    Hari1000Data* effect;
    s16 i;
    s16 step;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B032C(D_801D1B0E);
    i = 0;
    if (D_80062D98 == 0) {
        for (; i < 0x190; i++) {
            step = (i % 2) * 2 + 2;
            D_801D1B4E[i].x = (D_801D1B4E[i].x + step) % 320;
            D_801D1B4E[i].y = (D_801D1B4E[i].y + step) % 160;
        }
        if (effect->AnimationFrame < 8) {
            D_801D1B0E++;
        }
        if (effect->AnimationFrame >= 0x2B) {
            D_801D1B0E--;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x32) {
            effect->StartFrame = -1;
        }
    }
}

MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);
extern VECTOR D_801D1B10;
extern s16 D_801D1B2A;
extern s16 D_801D1B32;
extern MATRIX D_801EA7D0;

void func_801B05BC(void) {
    MATRIX matrix;
    MATRIX modelView;
    Hari1000Data* effect;
    s16* angleSlot;
    s16* frameSlot;
    s16 nextFrame;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    angleSlot = &D_801D1B32;
    *angleSlot = effect->AnimationFrame * 0x80;
    RotMatrix((SVECTOR*)((u8*)angleSlot - 2), &matrix);
    MulMatrix0(&D_801EA7D0, &matrix, &matrix);
    D_801D1B10.vy = effect->unk18;
    scale = 0x5DC0 - (effect->AnimationFrame * 0x320);
    D_801D1B10.vz = scale;
    D_801D1B10.vx = scale;
    ScaleMatrix(&matrix, &D_801D1B10);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &modelView);
    SetRotMatrix(&modelView);
    SetTransMatrix(&modelView);
    frameSlot = &D_801D1B2A;
    *frameSlot = effect->AnimationFrame * 6;
    D_80163C74 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0730(void) {
    MATRIX modelView;
    VECTOR scale;
    MATRIX matrix = D_801B0000;
    Hari1000Data* effect;
    s16 nextFrame;
    s32 size;
    s16 fade;
    s16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 0xC) {
        fade = 8;
    } else {
        fade = 0x14 - effect->AnimationFrame;
    }
    size = effect->AnimationFrame * 0x1E0;
    scale.vx = scale.vy = scale.vz = size;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &modelView);
    SetRotMatrix(&modelView);
    SetTransMatrix(&modelView);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801D1B38.color;
    *frameSlot = 0x1000 - ((s32)(fade << 16) >> 7);
    D_80163C74 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vy = (u16)effect->Pos.vy + 0x28;
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Velocity.vz;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B08FC(void) {
    SVECTOR direction;
    Hari1000Data* effect;
    Hari1000Data* child;

    s16 i;
    s16 distance;
    u16 frame;
    s32 index;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            BattleEffectRegister(func_801B0400);
            D_801D1B48 = ratan2(effect->Velocity.vx - effect->Pos.vx, effect->Velocity.vz - effect->Pos.vz);
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B05BC)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            direction.vx = effect->Velocity.vx - effect->Pos.vx;
            direction.vy = effect->Velocity.vy - effect->Pos.vy;
            direction.vz = effect->Velocity.vz - effect->Pos.vz;
            BattleMatrixFromDirection(&direction, &D_801EA7D0);
            distance =
                SquareRoot0(direction.vx * direction.vx + direction.vy * direction.vy + direction.vz * direction.vz);
            child->unk18 = distance * 0x1500 / 2800;
        }
        if (effect->AnimationFrame == 8) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0168)];
            child->Pos.vx = -100;
            child->Pos.vy = -100;
            child->Pos.vz = 2000;
            func_800BBA84(0xB0, -1, 0x40);
            D_800F8380 |= 7;
        }
        frame = effect->AnimationFrame;
        if (frame - 15U < 15 && (s16)((s16)frame % 5) == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0730)];
            child->Velocity.vx = (u32)(rsin(D_801D1B48 + 0x800) * 15) >> 10;
            child->Velocity.vz = (u32)(rcos(D_801D1B48 + 0x800) * 15) >> 10;
            child->Pos.vx = effect->Velocity.vx - child->Velocity.vx * 10;
            child->Pos.vy = effect->Velocity.vy + 400;
            child->Pos.vz = effect->Velocity.vz - child->Velocity.vz * 10;
        }
        if (effect->AnimationFrame == 45) {
            func_800D5774(effect->FrameIndex);
            func_800BBA84(0x95, effect->FrameIndex, 0x40);
        }
        if ((u16)effect->AnimationFrame - 42U < 7) {
            for (i = 0; i < 2; i++) {
                index = BattleDetachedRegister(func_801B00AC);
                child = (Hari1000Data*)&g_BattleDetachedSlots[index];
                BattleGetPartPosition(
                    effect->FrameIndex, g_BattleModels[effect->FrameIndex].boneIndices[0], &child->Pos);
                child->Pos.vx += rand() % 1000 - 500;
                child->Pos.vy += rand() % 1000 - 500;
                child->Pos.vz += rand() % 1000 - 500;
            }
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 65) {
            D_800F8380 &= 0xF8;
            BattleFixedPointRampUpdateInit(0, 10);
            effect->StartFrame = -1;
        }
    }
}

void func_801B0DAC(s32 target, s32 callbackArg) {
    Hari1000Data* effect;
    s16 i;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B08FC)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->Pos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Velocity);
    effect->FrameIndex = (s16)target;
    for (i = 0; i < 0x190; i++) {
        D_801D1B4E[i].x = rand() % 320;
        D_801D1B4E[i].y = rand() % 160;
    }
}

void func_801B0F20(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0040);
    BattleSetLoadTimToVram(D_801B1898, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0DAC);
    D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
    BattleFixedPointRampUpdateInit(0x1000, 5);
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/fubuki", D_801B0000);
