//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    s16 Rotation;
    s16 Scale;
    s16 Radius;
    s16 Height;
    s16 ScaleDivisor;
    s16 CallbackArg;
} QuakeParticleData;

void func_801B0138(void);
extern SpriteRenderDesc D_801BDA9C;
extern SpriteAnim* D_801BDAA8[];
extern s32 D_801BD9AC;
extern u16 D_801BDAD0[1];
extern ModelRenderDesc D_801B0000;
extern VECTOR D_801BDAD8;
extern s16 D_801BDAD4;
void func_801B04B4(void);

extern s32 D_801BD8E4;
extern u16 D_801BDAB8[1];
extern s32 D_801BD84C;
extern u16 D_801BDAC4[2];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[0x1C];
} ScopeData; // size:0x20

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ s16 AnimIndex;
    /* 0x16 */ char pad16[6];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData; // size:0x20

extern u8 D_801BDAE8[2][0xC000];
extern void* D_801D5AE8;
extern ScopeData g_BattleEffectSlots[];
extern u_long D_801B10A4[];
extern s32 D_801BD9CC;
extern u16 D_801BDA98[2];

void func_801B08E0(void);
void func_801B0C5C(void);
void func_801B0F5C(s32 target, s32 callbackArg);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);

static void func_801B0010(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D5AE8 = D_801BDAE8[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B007C(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801BDA98[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801BDA98 - 8);
    D_801D5AE8 = func_800D4D90(desc, g_cDb->unk70, 12, D_801D5AE8);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801BD9CC) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0138(void) {
    JinraiData* effect;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801BDA9C.frameIndex = effect->AnimationFrame % D_801BDAA8[effect->AnimIndex]->frameCount;
    D_801BDA9C.frames = D_801BDAA8[effect->AnimIndex];
    D_801D5AE8 = func_800D4D90(&D_801BDA9C, g_cDb->unk70, 12, D_801D5AE8);
    if (!D_80062D98) {
        effect->SourcePos.vy += 0x64;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 10) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0264(void) {
    SVECTOR pos;
    QuakeParticleData* effect;
    SpriteRenderDesc* desc;

    effect = (QuakeParticleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    pos.vx = effect->Pos.vx + ((rsin(effect->Rotation) * effect->Radius) >> 12);
    pos.vz = effect->Pos.vz + ((rcos(effect->Rotation) * effect->Radius) >> 12);
    pos.vy = effect->Pos.vy + effect->Height;
    BattleSetBillboardMatrix(&pos, 0x2000, 0);
    D_801BDAB8[0] = effect->AnimationFrame % D_801BD8E4;
    desc = (SpriteRenderDesc*)((u8*)D_801BDAB8 - 8);
    D_801D5AE8 = func_800D4D90(desc, g_cDb->unk70, 12, D_801D5AE8);
    if (D_80062D98 == 0) {
        effect->Radius -= effect->Radius / 10;
        effect->Height -= 50;
        effect->Rotation += 128;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B03FC(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801BDAC4[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801BDAC4 - 8);
    D_801D5AE8 = func_800D4D90(desc, g_cDb->unk70, 12, D_801D5AE8);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801BD84C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B04B4(void) {
    SVECTOR pos;
    QuakeParticleData* effect;
    QuakeParticleData* particle;
    SpriteRenderDesc* desc;

    effect = (QuakeParticleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    pos.vx = effect->Pos.vx + ((rsin(effect->Rotation) * effect->Radius) >> 12);
    pos.vy = effect->Pos.vy + ((rcos(effect->Rotation) * effect->Radius) >> 12);
    pos.vz = effect->Pos.vz;
    BattleSetBillboardMatrix(&pos, (s16)(effect->Scale * 5 / effect->ScaleDivisor), 0);
    D_801BDAD0[0] = effect->AnimationFrame % D_801BD9AC;
    desc = (SpriteRenderDesc*)((u8*)D_801BDAD0 - 8);
    D_801D5AE8 = func_800D4D90(desc, g_cDb->unk70, 12, D_801D5AE8);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 30) {
            effect->Scale += 192;
        }
        if ((u16)effect->AnimationFrame - 30U < 10) {
            effect->Pos.vx += effect->Velocity.vx;
            effect->Pos.vy += effect->Velocity.vy;
            effect->Pos.vz += effect->Velocity.vz;
            effect->Height += 204;
            effect->Radius = (rsin(effect->Height) * 400) >> 12;
            effect->Rotation += 512;
            particle = (QuakeParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B03FC)];
            particle->Pos.vx = effect->Pos.vx + rand() % 800 - 400;
            particle->Pos.vy = effect->Pos.vy + rand() % 800 - 400;
            particle->Pos.vz = effect->Pos.vz + rand() % 800 - 400;
        }
        if (effect->AnimationFrame >= 41) {
            effect->Scale -= 256;
            particle = (QuakeParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0138)];
            particle->Pos.vx = effect->Pos.vx + rand() % 600 - 300;
            particle->Pos.vy = effect->Pos.vy + rand() % 600 - 300;
            particle->Pos.vz = effect->Pos.vz + rand() % 600 - 300;
            particle->Rotation = rand() & 1;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 60) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B08E0(void) {
    MATRIX matrix;
    MATRIX view;
    ModelRenderDesc desc;
    SVECTOR rot;
    QuakeParticleData* effect;
    QuakeParticleData* particle;
    s16 frame;
    s16 i;

    desc = D_801B0000;
    effect = (QuakeParticleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vz = 0;
    rot.vx = 0;
    rot.vy = effect->AnimationFrame << 7;
    RotMatrixYXZ(&rot, &matrix);
    ScaleMatrix(&matrix, &D_801BDAD8);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    desc.color = D_801BDAD4;
    frame = effect->AnimationFrame % 5;
    desc.clut = frame * 192;
    D_801D5AE8 = func_800D29D4(&desc, g_cDb->unk70, 12, D_801D5AE8);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 20) {
            effect->Pos.vx += effect->Velocity.vx;
            effect->Pos.vy += effect->Velocity.vy;
            effect->Pos.vz += effect->Velocity.vz;
            D_801BDAD4 += 6;
        }
        if ((u16)effect->AnimationFrame - 20U < 30) {
            for (i = 0; i < 1; i++) {
                particle = (QuakeParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0264)];
                particle->Pos.vx = effect->Pos.vx;
                particle->Pos.vy = effect->Pos.vy;
                particle->Pos.vz = effect->Pos.vz;
                particle->Rotation = rand() & 0xFFF;
                particle->Radius = 1000;
                particle->Height = 1000;
            }
        }
        if ((u16)effect->AnimationFrame - 38U < 6 && !(effect->AnimationFrame & 1)) {
            particle = (QuakeParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B04B4)];
            particle->Pos.vx = effect->Pos.vx;
            particle->Pos.vy = effect->Pos.vy - 500;
            particle->Pos.vz = effect->Pos.vz;
            particle->Velocity.vx = -effect->Velocity.vx << 1;
            particle->Velocity.vy = -effect->Velocity.vy << 1;
            particle->Velocity.vz = -effect->Velocity.vz << 1;
            particle->Scale = 0x100;
            particle->Height = 0;
            particle->Radius = 0;
            particle->ScaleDivisor = (effect->AnimationFrame - 38) / 2 + 5;
        }
        if (effect->AnimationFrame >= 51) {
            D_801BDAD4 -= 6;
            if (D_801BDAD4 == 0) {
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B0C5C(void) {
    JinraiData* effect;
    QuakeParticleData* particle;
    s16 i;
    s32 height;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            particle = (QuakeParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B08E0)];
            particle->Pos.vx = effect->SourcePos.vx;
            particle->Pos.vy = effect->SourcePos.vy - 400;
            particle->Pos.vz = effect->SourcePos.vz;
            particle->Velocity.vx = (effect->Pos.vx - particle->Pos.vx) / 20;
            height = particle->Pos.vy + 800;
            particle->Velocity.vy = (effect->Pos.vy - height) / 20;
            particle->Velocity.vz = (effect->Pos.vz - particle->Pos.vz) / 20;
        }
        if (effect->AnimationFrame == 90) {
            func_800D5774(effect->TargetIndex);
            func_800BBA84(7, effect->CallbackArg, 0x40);
        }
        if ((u16)effect->AnimationFrame - 87U < 15) {
            for (i = 0; i < 4; i++) {
                particle = (QuakeParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B007C)];
                BattleGetPartPosition(
                    effect->CallbackArg, rand() % g_BattleModels[effect->CallbackArg].numBones, &particle->Pos);
                particle->Pos.vx += rand() % 600 - 300;
                particle->Pos.vy += rand() % 600 - 300;
                particle->Pos.vz += rand() % 600 - 300;
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 110) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0F5C(s32 target, s32 callbackArg) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0C5C)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
    effect->CallbackArg = callbackArg;
}

void func_801B1028(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0010);
    BattleSetLoadTimToVram(D_801B10A4, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0F5C);
    func_800BBA84(0x7E, callbackArg, 0x40);
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/q_ketsu", D_801B0000);
