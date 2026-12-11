//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"
#include <libc.h>

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[4];
    /* 0x18 */ s16 TargetIndex;
    /* 0x1A */ char pad1A[6];
} Smog2TargetData; // size:0x20
void func_801B06B4(void);
void func_801B0190(s32 count, s16 rotation, s32 scale, s16 shade);

extern u_long D_801B0F00[];
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0DC4(s32 target, s32 callbackArg);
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
extern s8 D_801D1A04;
extern s8 D_801D1A05;
extern s8 D_801D1A06;
extern s16 D_801D1A0C[];

extern u16 D_801D19D0;
extern s16 D_801D19D4[];
extern SpriteAnim* D_801D19E4[];
extern u8 D_801D1A18[2][0xC000];
extern void* D_801E9A18;
extern Hari1000Data g_BattleEffectSlots[];

void func_801B0E84(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0E84(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E9A18 = D_801D1A18[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B008C(void) {
    Hari1000Data* effect;
    u16* frameSlot;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, D_801D19D4[effect->DepthBias], 0);
    frameSlot = &D_801D19D0;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    desc->frameIndex = effect->AnimationFrame;
    desc->frames = D_801D19E4[effect->DepthBias];
    D_801E9A18 = func_800D4D90(desc, g_cDb->unk70, 0xC, D_801E9A18);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D19E4[effect->DepthBias]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0190(s32 count, s16 rotation, s32 scale, s16 shade) {
    SVECTOR corners[4];
    s32 interp;
    s32 flag;
    u16 clut;
    u16 tpage;
    s32 color;
    s32 blue;
    s32 green;
    s16 brightness;
    POLY_FT4* primitive;
    s16 i;
    s32 startX, endX;
    s32 startV, endV;
    s32 depth;

    brightness = shade;
    blue = brightness << 16;
    green = (brightness << 8) | 0x2E000000;
    color = blue | green | brightness;
    tpage = GetTPage(0, 1, 0x3C0, 0);
    clut = GetClut(0x80, 0x1E3);
    primitive = D_801E9A18;
    for (i = 0; i < 8; i++) {
        startX = (rsin(rotation + i * (s16)scale) * (s16)count) >> 12;
        endX = (rsin(rotation + (i + 1) * (s16)scale) * (s16)count) >> 12;
        corners[0].vx = startX - 64;
        corners[1].vx = startX + 64;
        corners[2].vx = endX - 64;
        corners[3].vx = endX + 64;
        startV = i * 16;
        corners[0].vy = corners[1].vy = startV - 64;
        endV = (i + 1) * 16;
        corners[2].vy = corners[3].vy = endV - 64;
        corners[0].vx <<= 3;
        corners[1].vx <<= 3;
        corners[2].vx <<= 3;
        corners[3].vx <<= 3;
        corners[0].vy <<= 3;
        corners[1].vy <<= 3;
        corners[2].vy <<= 3;
        corners[3].vy <<= 3;
        corners[0].vz = corners[1].vz = corners[2].vz = corners[3].vz = 0;
        depth = RotTransPers4(&corners[0], &corners[1], &corners[2], &corners[3], (long*)&primitive->x0,
                              (long*)&primitive->x1, (long*)&primitive->x2, (long*)&primitive->x3, &interp, &flag);
        if (depth > 0) {
            primitive->tag = 0x09000000;
            PSYZ_TAG_WORD(primitive, 0x09000000);
            *(s32*)&primitive->r0 = color;
            primitive->u0 = primitive->u2 = 0;
            primitive->u1 = primitive->u3 = 0x80;
            primitive->v0 = primitive->v1 = startV;
            primitive->v2 = primitive->v3 = endV;
            primitive->tpage = tpage;
            primitive->clut = clut;
            addPrim(&g_cDb->unk70[depth >> 2], primitive);
            primitive++;
        }
    }
    D_801E9A18 = primitive;
}

void func_801B0458(void) {
    Hari1000Data* effect;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x1800, 0);
    func_801B0190(8, effect->DepthBias, 0x320, 0x78 - (effect->AnimationFrame * 6));
    effect->DepthBias += 0x100;
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Velocity.vx -= effect->Velocity.vx / 8;
        effect->Velocity.vy -= effect->Velocity.vy / 8;
        effect->Velocity.vz -= effect->Velocity.vz / 8;

        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0590(void) {
    Hari1000Data* effect;
    s16 animationFrame;
    s8 shade;
    s8* shadeSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    shadeSlot = &D_801D1A04;
    BattleSetBillboardMatrix(&effect->Pos, (s32)(D_801D1A0C[effect->Scale] * 0x18000) >> 0x10, 0);
    shade = -0x80 - (effect->AnimationFrame * 4);
    D_801D1A06 = shade;
    D_801D1A05 = shade;
    *shadeSlot = shade;
    D_801E9A18 = func_800D4D90((SpriteRenderDesc*)(shadeSlot - 4), g_cDb->unk70, 0xC, D_801E9A18);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        animationFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = animationFrame;
        if (animationFrame == 8) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B06B4(void) {
    MATRIX matrix;
    SVECTOR direction;
    SVECTOR offset;
    Smog2TargetData* effect;
    Hari1000Data* spawned;
    s16 i;
    s16 nextFrame;
    s32 step;

    effect = (Smog2TargetData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            direction.vx = (u16)effect->Pos.vx - (u16)effect->SourcePos.vx;
            direction.vy = (u16)effect->Pos.vy - (u16)effect->SourcePos.vy;
            direction.vz = (u16)effect->Pos.vz - (u16)effect->SourcePos.vz;
            BattleMatrixFromDirection(&direction, &matrix);
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = 300;
            ApplyMatrixSV(&matrix, &offset, &offset);
            for (i = 0; i < 6; i++) {
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0590)];
                spawned->Velocity.vx = direction.vx / 14;
                spawned->Velocity.vy = direction.vy / 14;
                spawned->Velocity.vz = direction.vz / 14;
                step = 6 - i;
                spawned->Pos.vx = (u16)effect->SourcePos.vx + offset.vx * step;
                spawned->Pos.vy = (u16)effect->SourcePos.vy + offset.vy * step;
                spawned->Pos.vz = (u16)effect->SourcePos.vz + offset.vz * step;
                spawned->Scale = i;
            }
        }
        if (effect->AnimationFrame == 8) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
            spawned->Pos.vx = (u16)effect->Pos.vx + rand() % 600 - 300;
            spawned->Pos.vy = (u16)effect->Pos.vy + rand() % 600 - 300;
            spawned->Pos.vz = (u16)effect->Pos.vz + rand() % 600 - 300;
            spawned->DepthBias = 1;
            for (i = 0; i < 4; i++) {
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                spawned->Pos.vx = (u16)effect->Pos.vx + rand() % 1200 - 600;
                spawned->Pos.vy = (u16)effect->Pos.vy + rand() % 1200 - 600;
                spawned->Pos.vz = (u16)effect->Pos.vz + rand() % 1200 - 600;
                spawned->DepthBias = 0;
            }
            for (i = 0; i < 12; i++) {
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0458)];
                spawned->Pos.vx = effect->Pos.vx;
                spawned->Pos.vy = effect->Pos.vy;
                spawned->Pos.vz = effect->Pos.vz;
                offset.vx = 0;
                offset.vy = 0;
                offset.vz = 200;
                direction.vx = rand() % 4096;
                direction.vy = rand() % 4096;
                direction.vz = 0;
                RotMatrixYXZ(&direction, &matrix);
                ApplyMatrixSV(&matrix, &offset, &spawned->Velocity);
                spawned->DepthBias = 0;
            }
        }
        if ((u16)effect->AnimationFrame >= 9 && (u16)effect->AnimationFrame < 28) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
            spawned->Pos.vx = (u16)effect->Pos.vx + rand() % 1000 - 500;
            spawned->Pos.vy = (u16)effect->Pos.vy + rand() % 1000 - 500;
            spawned->Pos.vz = (u16)effect->Pos.vz + rand() % 1000 - 500;
            spawned->DepthBias = 6;
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
            spawned->Pos.vx = (u16)effect->Pos.vx + rand() % 1000 - 500;
            spawned->Pos.vy = (u16)effect->Pos.vy + rand() % 1000 - 500;
            spawned->Pos.vz = (u16)effect->Pos.vz + rand() % 1000 - 500;
            spawned->DepthBias = rand() % 4 + 2;
        }
        if (effect->AnimationFrame == 25) {
            func_800D5774(effect->TargetIndex);
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0DC4(s32 target, s32 callbackArg) {
    Smog2TargetData* effect;

    effect = (Smog2TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B06B4)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B0E84(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B0F00, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0DC4);
    func_800BBA84(0x8A, callbackArg, 0x40);
}
