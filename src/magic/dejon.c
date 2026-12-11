//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR unk0C;
    /* 0x14 */ s16 TargetIndex;
    /* 0x16 */ s16 Scale;     // 0x1000 == 1.0
    /* 0x18 */ u16 ScaleStep; // seeded 0x200
    /* 0x1A */ u16 Flags;
    /* 0x1C */ s16 DepthBias;
    /* 0x1E */ char pad1E[2];
} ThunderData; // size:0x20

extern ThunderData g_BattleEffectSlots[];
extern s16 D_801517B4;
void func_801B0590(void);
void func_800B8E48(u8 actor);
extern MATRIX D_801C6BC8;
extern SpriteRenderDesc D_801C6BBC;
extern SpriteRenderDesc D_801C6BB0;
extern RECT D_801C6BE8;
extern u16 D_801C6C28[15][16];
extern u16 D_801B0E24[];
extern s32 D_801C6E28;
extern SVECTOR D_801C6E2C;
void func_801B0818(void);
extern BattleSpriteDesc D_801C6BF0;
extern void* D_801E6E34;
extern u8 D_801C6E34[2][MAGIC_PAGE_SIZE];

void func_801B0D0C(s32 targetMask);

static void func_801B0000(s32 targetMask) { func_801B0D0C(targetMask); }

void func_801B0020(void) {
    MATRIX view;
    ThunderData* effect;
    s32 frame;
    s32 scale;
    s32 positionX;
    void* cursor;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0x14) {
        scale = (frame * 0x2500) / 20;
    } else {
        frame -= 0x14;
        if (frame < 0x28) {
            scale = 0x2500;
        } else {
            frame -= 0x28;
            if (frame < 0xA) {
                scale = (-(frame * 0x2500) / 10) + 0x2500;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    D_801C6BC8.m[0][0] = D_801C6BC8.m[2][1] = scale;
    D_801C6BC8.m[1][2] = -scale;
    positionX = effect->Pos.vx;
    D_801C6BC8.t[1] = 0;
    D_801C6BC8.t[0] = positionX;
    D_801C6BC8.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801C6BC8, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    cursor = func_800D4D90(&D_801C6BBC, (u32**)g_cDb->unk70, 0xC, D_801E6E34);
    D_801E6E34 = cursor;
    D_801E6E34 = func_800D4D90(&D_801C6BB0, (u32**)g_cDb->unk70, 0xC, cursor);
    BattleEnqueueLoadImage(&D_801C6BE8, (u_long*)D_801C6C28[(s16)(effect->AnimationFrame % 15)]);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0238(void) {
    ThunderData* data;
    SVECTOR pos;
    s32 fade;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    fade = data->AnimationFrame;
    if (fade < 2) {
        D_801C6BF0.r = D_801C6BF0.g = D_801C6BF0.b = fade << 6;
    } else if ((fade -= 2) < 25) {
        D_801C6BF0.r = D_801C6BF0.g = D_801C6BF0.b = 0x80;
    } else {
        data->StartFrame = -1;
        return;
    }
    pos.vx = data->Pos.vx;
    pos.vy = data->Pos.vy - ((rsin((data->AnimationFrame << 0xB) / 27) * 0x3E8) >> 0xC);
    pos.vz = data->Pos.vz;
    BattleSetBillboardMatrix(&pos, data->TargetIndex, 0);
    D_801E6E34 = BattleEffectSpriteAdd(&D_801C6BF0, (u32**)g_cDb->unk70, 0xC, D_801E6E34);
    if (D_80062D98 == 0) {
        data->AnimationFrame++;
        data->Pos.vx += data->unk0C.vx;
        data->Pos.vy += data->unk0C.vy;
        data->Pos.vz += data->unk0C.vz;
    }
}

extern s16 D_801C6C02;
extern VECTOR D_801C6C08;
extern ModelRenderDesc D_801C6C18;

void func_801B03A4(void) {
    MATRIX matrix;
    MATRIX matrix2;
    ThunderData* effect;
    s16* frameSlot;
    s32 animFrame;
    s32 frame;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0x14) {
        D_801C6C18.color = 0x80;
        scale = (frame * 0x3000) / 20;
        D_801C6C08.vz = scale;
        D_801C6C08.vx = scale;
    } else {
        frame -= 0x14;
        if (frame < 0x1E) {
            D_801C6C08.vz = 0x3000;
            D_801C6C08.vx = 0x3000;
            D_801C6C18.color = 0x80;
        } else {
            frame -= 0x1E;
            if (frame < 0xA) {
                D_801C6C08.vz = 0x3000;
                D_801C6C08.vx = 0x3000;
                D_801C6C18.color = (-(frame << 7) / 10) + 0x80;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }

    frameSlot = &D_801C6C02;
    animFrame = effect->AnimationFrame;
    *frameSlot = animFrame << 5;
    RotMatrixYXZ((SVECTOR*)((u8*)frameSlot - 2), &matrix);
    ScaleMatrix(&matrix, &D_801C6C08);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = 0;
    matrix.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix2);
    SetRotMatrix(&matrix2);
    SetTransMatrix(&matrix2);
    D_801E6E34 = func_800D29D4(&D_801C6C18, (u32**)g_cDb->unk70, 0xC, D_801E6E34);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0590(void) {
    ThunderData* effect;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame >= 30) {
            g_BattleModels[effect->Scale].rootTrans = effect->Pos;
            g_BattleModels[effect->Scale].scale = effect->TargetIndex;
            func_800B8E48(effect->Scale);
            effect->StartFrame = -1;
        } else {
            g_BattleModels[effect->Scale].scale = effect->TargetIndex + (-effect->TargetIndex * frame) / 30;
            g_BattleModels[effect->Scale].rootTrans.vx += effect->unk0C.vx;
            g_BattleModels[effect->Scale].rootTrans.vy += effect->unk0C.vy;
            g_BattleModels[effect->Scale].rootTrans.vz += effect->unk0C.vz;
            effect->AnimationFrame++;
        }
    }
}

void func_801B0818(void) {
    ThunderData* effect;
    ThunderData* child;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
            child->Pos = D_801C6E2C;
        }
        if ((u16)effect->AnimationFrame < 30) {
            for (i = 0; i < 3; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0238)];
                child->Pos.vx = D_801C6E2C.vx + rand() % 10000 - 5000;
                child->Pos.vy = -rand() % 5000;
                child->Pos.vz = D_801C6E2C.vz + rand() % 10000 - 5000;
                child->unk0C.vx = (D_801C6E2C.vx - child->Pos.vx) / 27;
                child->unk0C.vy = -child->Pos.vy / 27;
                child->unk0C.vz = (D_801C6E2C.vz - child->Pos.vz) / 27;
                child->TargetIndex = rand() % 3328 + 1280;
            }
        }
        if (effect->AnimationFrame == 2) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B03A4)];
            child->Pos = D_801C6E2C;
            child->Pos.vy = 0;
        }
        if (effect->AnimationFrame == 20) {
            for (i = 0; i < 10; i++) {
                if (((D_801C6E28 >> i) & 1) && ((D_801517B4 >> i) & 1)) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0590)];
                    child->Pos = g_BattleModels[i].rootTrans;
                    child->TargetIndex = g_BattleModels[i].scale;
                    child->Scale = i;
                    child->unk0C.vx = (D_801C6E2C.vx - child->Pos.vx) / 30;
                    child->unk0C.vy = (D_801C6E2C.vy - child->Pos.vy) / 30;
                    child->unk0C.vz = (D_801C6E2C.vz - child->Pos.vz) / 30;
                }
            }
        }
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

static void func_801B0CAC(void) {
    ThunderData* data;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E6E34 = D_801C6E34[data->AnimationFrame];
    data->AnimationFrame = data->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        data->StartFrame = -1;
    }
}

void func_801B0D0C(s32 targetMask) {
    u16* palette;
    u16 color;
    s32 i;
    s32 j;

    BattleEffectRegister(func_801B0CAC);
    D_801C6E28 = targetMask;
    BattleEntityGetCenter(targetMask, &D_801C6E2C);
    palette = &D_801B0E24[11];
    for (i = 0; i < 15; i++) {
        color = *palette++;
        D_801C6C28[i][0] = 0;
        for (j = 0; j < 15; j++) {
            D_801C6C28[j][(j + i) % 15 + 1] = color;
        }
    }
    BattleSetLoadTimToVram((u_long*)D_801B0E24, 0, 0, 0);
    BattleEffectRegister(func_801B0818);
    BattleAkaoCommand(0x20, 0x40, 0x4F);
}
