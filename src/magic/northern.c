//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"
#include <libc.h>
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
extern u8 D_801CC274[2][0xC000];
extern void* D_801E4274;
extern Hari1000Data g_BattleEffectSlots[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0xA];
    /* 0x16 */ s16 Kind; // index into D_801CC21C
    /* 0x18 */ char pad18[8];
} GesuiData; // size:0x20

extern GesuiData g_BattleDetachedSlots[];
extern s16 g_BattleDetachedCursor;
extern u16 D_801CC218[2];
extern SpriteAnim* D_801CC21C[2];
extern void* D_80163C74;
void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B0F08[];
extern SVECTOR D_801E4278;
extern s16 D_801E4280;
extern ModelRenderDesc D_801CC250;
extern s32 D_801CB5CC[];
extern s32 D_801CB6C8[];
extern s16 D_801CC23E[1];
extern VECTOR D_801CC260;
extern CVECTOR D_801CC248;
static void func_801B018C(void);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B06FC(void);

void func_801B0E10(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0E10(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E4274 = D_801CC274[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B008C(void) {
    GesuiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->Kind == 0 ? 0x1800 : 0x2000, 0);
    D_801CC218[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801CC218 - 8);
    desc->frames = D_801CC21C[effect->Kind];
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801CC21C[effect->Kind]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B018C(void) {
    SVECTOR rot;
    MATRIX view;
    MATRIX matrix;
    Hari1000Data* effect;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = effect->AnimationFrame << 8;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &matrix);
    D_801CC260.vx = D_801CC260.vy = D_801CC260.vz = (effect->AnimationFrame << 9) + 0x1000;
    ScaleMatrix(&matrix, &D_801CC260);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    D_801CC23E[0] = 0x80 - effect->AnimationFrame * 6;
    desc = (ModelRenderDesc*)((u8*)D_801CC23E - 10);
    desc->flags = 0x28;
    desc->model = D_801CB6C8;
    D_801E4274 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E4274);
    desc->model = D_801CB5CC;
    D_801E4274 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E4274);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0334(void) {
    SVECTOR pos;
    Hari1000Data* effect;
    s16 brightness;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    brightness = 8;
    if (effect->AnimationFrame >= 22) {
        brightness = 30 - effect->AnimationFrame;
    }
    pos.vx = (rsin(effect->Scale) * effect->unk18) >> 12;
    pos.vz = (rcos(effect->Scale) * effect->unk18) >> 12;
    pos.vx += effect->Pos.vx;
    pos.vz += effect->Pos.vz;
    pos.vy = effect->Pos.vy;
    BattleSetBillboardMatrix(&pos, (s16)(((rsin(effect->AnimationFrame * 768) << 11) >> 12) + 0x1000), 0);
    D_801CC248.r = D_801CC248.g = D_801CC248.b = brightness * 16;
    desc = (SpriteRenderDesc*)((u8*)&D_801CC248 - 4);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vy += 133;
        effect->Scale += 64 - effect->DepthBias * 128;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B04E8(void) {
    VECTOR scale;
    MATRIX view;
    MATRIX matrix;
    SVECTOR pos;
    SVECTOR rot;
    Hari1000Data* effect;
    Hari1000Data* impact;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    pos.vx = (rsin(effect->Scale) * effect->unk18) >> 12;
    pos.vz = (rcos(effect->Scale) * effect->unk18) >> 12;
    pos.vx += effect->Pos.vx;
    pos.vz += effect->Pos.vz;
    pos.vy = effect->Pos.vy;
    rot.vx = effect->AnimationFrame << 8;
    rot.vy = effect->AnimationFrame << 9;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &matrix);
    scale.vx = scale.vy = scale.vz = 0x1000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = pos.vx;
    matrix.t[1] = pos.vy;
    matrix.t[2] = pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    D_801E4274 = func_800D29D4(&D_801CC250, g_cDb->unk70, 12, D_801E4274);
    if (D_80062D98 == 0) {
        effect->Pos.vy += 133;
        effect->Scale += 64 - effect->DepthBias * 128;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 30) {
            impact = &g_BattleEffectSlots[BattleEffectRegister(func_801B018C)];
            impact->Pos.vx = pos.vx;
            impact->Pos.vy = pos.vy;
            impact->Pos.vz = pos.vz;
            effect->StartFrame = -1;
        }
    }
}

void func_801B06FC(void) {
    char pad[8]; // The original frame reserves eight unused bytes.
    Hari1000Data* effect;
    Hari1000Data* spawned;
    s16 i;
    s16 nextFrame;
    u16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if ((u16)effect->AnimationFrame < 30) {
            for (i = 0; i < 2; i++) {
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0334)];
                spawned->Pos.vx = D_801E4278.vx;
                spawned->Pos.vy = -4000;
                spawned->Pos.vz = D_801E4278.vz;
                spawned->Scale = rand() % 4096;
                spawned->unk18 = rand() % 4000;
                spawned->DepthBias = i;
            }
        }
        frame = effect->AnimationFrame;
        if ((u32)(frame - 15) < 15U && effect->AnimationFrame % 2 == 0) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B04E8)];
            spawned->Pos.vx = D_801E4278.vx;
            spawned->Pos.vy = -4000;
            spawned->Pos.vz = D_801E4278.vz;
            spawned->Scale = rand() % 4096;
            spawned->unk18 = rand() % 4000;
            spawned->DepthBias = rand() & 1;
        }
        if ((u16)effect->AnimationFrame >= 21 && (u16)effect->AnimationFrame < 60) {
            for (i = 0; i < 10; i++) {
                if ((D_801E4280 >> i) & 1) {
                    spawned = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B008C)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &spawned->Pos);
                    spawned->Pos.vx += rand() % 1000 - 500;
                    spawned->Pos.vy += rand() % 1000 - 500;
                    spawned->Pos.vz += rand() % 1000 - 500;
                    spawned->DepthBias = 0;
                }
            }
        }
        if (effect->AnimationFrame == 70) {
            for (i = 0; i < 10; i++) {
                if ((D_801E4280 >> i) & 1) {
                    func_800D5774(i);
                }
            }
            func_800BBA84(250, -1, 64);
        }
        frame = effect->AnimationFrame;
        if ((u32)(frame - 67) < 7U && effect->AnimationFrame % 2 == 0) {
            for (i = 0; i < 10; i++) {
                if ((D_801E4280 >> i) & 1) {
                    spawned = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B008C)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &spawned->Pos);
                    spawned->Pos.vx += rand() % 1400 - 700;
                    spawned->Pos.vy += rand() % 1400 - 700;
                    spawned->Pos.vz += rand() % 1400 - 700;
                    spawned->DepthBias = 5;
                    spawned = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B008C)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &spawned->Pos);
                    spawned->Pos.vx += rand() % 600 - 300;
                    spawned->Pos.vy += rand() % 600 - 300;
                    spawned->Pos.vz += rand() % 600 - 300;
                    spawned->DepthBias = rand() % 4 + 1;
                }
            }
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 80) {
            BattleFixedPointRampUpdateInit(0, 20);
            effect->StartFrame = -1;
        }
    }
}

void func_801B0E10(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B0F08, 0, 0, 0);
    D_801E4280 = targetMask;
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9],
                          &g_BattleEffectSlots[BattleEffectRegister(func_801B06FC)].Pos);
    BattleEntityGetCenter(targetMask, &D_801E4278);
    func_800BBA84(0x123, callbackArg, 0x40);
    D_800F5B72 = 0;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    BattleFixedPointRampUpdateInit(0x1000, 0x14);
    BattleEffectRegister(func_801B0020);
}
