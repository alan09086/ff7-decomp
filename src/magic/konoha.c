//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Center;
    /* 0x14 */ char pad14[0xC];
} ScopeData; // size:0x20

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    s16 ModelIndex;
    s16 Radius;
    s16 Angle;
    s16 Rotation;
    char pad1C[4];
} KonohaParticleData;

typedef struct {
    s32 flags;
    u16 uvOffset;
    s16 color;
    s16 tpage;
    s16 clut;
} ModelRenderState;

extern s16 D_801BDA78;
extern s32 D_801D5AAC;
extern VECTOR D_801BDA7C;
extern ModelRenderState D_801BDA90;
extern s32* D_801BDA9C[];

extern u8 D_801BDAA8[2][0xC000];
extern void* D_801D5AA8;
extern ScopeData g_BattleEffectSlots[];

void func_801B0704(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0704(targetMask, callbackArg); }

static void func_801B0020(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D5AA8 = D_801BDAA8[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B008C(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR offset;
    SVECTOR rotation;
    s32 flag;
    KonohaParticleData* effect;
    ModelRenderState* state;
    ModelRenderDesc* desc;

    effect = (KonohaParticleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    offset.vx = (rsin(effect->Angle) * effect->Radius) >> 12;
    offset.vz = (rcos(effect->Angle) * effect->Radius) >> 12;
    rotation.vx = effect->Rotation;
    rotation.vy = effect->Rotation << 1;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    ScaleMatrix(&matrix, &D_801BDA7C);
    matrix.t[0] = effect->Pos.vx + offset.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz + offset.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    state = &D_801BDA90;
    state->flags = (D_801BDA78 != 8) << 3;
    state->color = D_801BDA78 << 4;
    desc = (ModelRenderDesc*)((u8*)state - 4);
    desc->model = D_801BDA9C[effect->ModelIndex];
    D_801D5AA8 = func_800D29D4(desc, g_cDb->unk70, 12, D_801D5AA8);
    if (D_80062D98 == 0) {
        if ((u32)((u16)effect->AnimationFrame - 10) < 15) {
            effect->Pos.vx += effect->Velocity.vx;
            effect->Pos.vz += effect->Velocity.vz;
        }
        if ((u32)((u16)effect->AnimationFrame - 25) < 10) {
            effect->Pos.vy += (-1600 - effect->Pos.vy) / 8;
            effect->Radius -= effect->Radius / 6;
        }
        if (effect->AnimationFrame == 35) {
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = 400;
            rotation.vx = rand() % 4096;
            rotation.vy = rand() % 4096;
            rotation.vz = 0;
            RotMatrix(&rotation, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&offset, &effect->Velocity, &flag);
        }
        if (effect->AnimationFrame >= 35) {
            effect->Radius += 200;
            effect->Pos.vx += effect->Velocity.vx;
            effect->Pos.vz += effect->Velocity.vz;
            effect->Pos.vy += effect->Velocity.vy;
        }
        effect->Angle += 0x100;
        effect->Rotation += 0x80;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 45) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B03E0(void) {
    s32 unused[4];    // The original stack frame reserves unused vectors.
    SVECTOR velocity; // The original only initializes vx and vz.
    s32 unused2[8];
    ScopeData* effect;
    KonohaParticleData* particle;
    s16 i;
    s32 random;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            velocity.vx = (effect->Center.vx - effect->Pos.vx) / 15;
            velocity.vz = (effect->Center.vz - effect->Pos.vz) / 15;
            for (i = 0; i < 60; i++) {
                particle = (KonohaParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                particle->Angle = rand() % 4096;
                particle->ModelIndex = rand() % 3;
                particle->Rotation = rand() % 4096;
                random = rand();
                particle->Radius = random % (3000 - ((rsin(i * 25 + 500) * 2500) >> 12));
                particle->Pos.vx = effect->Pos.vx;
                particle->Pos.vy = -i * 40;
                particle->Pos.vz = effect->Pos.vz;
                particle->Velocity.vx = velocity.vx;
                particle->Velocity.vy = velocity.vy;
                particle->Velocity.vz = velocity.vz;
            }
        }
        if (effect->AnimationFrame == 40) {
            for (i = 0; i < 10; i++) {
                if ((D_801D5AAC >> i) & 1) {
                    func_800D5774(i);
                    BattleSpawnFloatingIconAtPart(i, 0x27, 0x1800);
                }
            }
        }
        if (effect->AnimationFrame < 8) {
            D_801BDA78++;
        }
        if (effect->AnimationFrame >= 43) {
            D_801BDA78--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 50) {
            effect->StartFrame = -1;
        }
    }
}

void func_800BBA84(u16 effectId, s32 callbackArg, s32 flags);
void func_801B03E0(void);
extern u_long D_801B07DC[];
extern s32 D_801D5AAC;

void func_801B0704(s32 targetMask, s32 callbackArg) {
    ScopeData* effect;

    BattleEffectRegister(func_801B0020);
    D_801D5AAC = targetMask;
    BattleSetLoadTimToVram(D_801B07DC, 0, 0, 0);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B03E0)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &effect->Pos);
    BattleEntityGetCenter(targetMask, &effect->Center);
    func_800BBA84(0x68, callbackArg, 0x40);
}
