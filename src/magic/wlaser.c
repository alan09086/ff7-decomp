//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

void func_801B07A8(s32 targetMask, s32 callbackArg);
void func_801B0364(void);

extern u_long D_801B08B8[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Scale;
    /* 0x16 */ s16 SpriteIndex;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 Rotation;
    /* 0x1C */ s16 FrameIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000Data;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData; // size:0x20
extern u8 D_801C8E68[2][0xC000];
extern void* D_801E0E68;
extern Hari1000Data g_BattleEffectSlots[];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0xA];
    /* 0x16 */ s16 SpriteIndex;
    /* 0x18 */ char pad18[8];
} SeijaSpriteData;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Rotation;
    /* 0x16 */ union {
        s16 FrameIndex;
        s16 RotationY;
    } u;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} Jibaku2ParticleData;
extern void* D_80163C74;
extern SpriteRenderDesc D_801C8E3C;
extern SpriteRenderDesc D_801C8E54;
extern SVECTOR D_801C8E60;
extern s32 D_801C893C;
extern SpriteAnim* D_801C8E48[];
extern s16 g_BattleDetachedCursor;
extern Jibaku2ParticleData g_BattleDetachedSlots[];

void func_801B083C(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B083C(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E0E68 = D_801C8E68[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    SeijaSpriteData* effect;

    effect = (SeijaSpriteData*)&g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801C8E3C.frames = D_801C8E48[effect->SpriteIndex];
    D_801C8E3C.frameIndex = effect->AnimationFrame;
    D_80163C74 = func_800D4D90(&D_801C8E3C, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801C8E48[effect->SpriteIndex]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0180(void) {
    MATRIX direction;
    MATRIX rotation;
    MATRIX worldMatrix;
    SVECTOR dir;
    VECTOR scale;
    Hari1000Data* effect;
    s16 distance;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    dir.vx = (u16)effect->Velocity.vx - (u16)effect->Pos.vx;
    dir.vy = (u16)effect->Velocity.vy - (u16)effect->Pos.vy;
    dir.vz = (u16)effect->Velocity.vz - (u16)effect->Pos.vz;
    distance = SquareRoot0((dir.vx * dir.vx) + (dir.vy * dir.vy) + (dir.vz * dir.vz));
    BattleMatrixFromDirection(&dir, &direction);
    RotMatrix(&D_801C8E60, &rotation);
    MulMatrix0(&direction, &rotation, &rotation);
    scale.vz = 0x4000;
    scale.vy = 0x4000;
    scale.vx = (distance << 12) / 2000;
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = (s32)effect->Pos.vx;
    rotation.t[1] = (s32)effect->Pos.vy;
    rotation.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &worldMatrix);
    SetRotMatrix(&worldMatrix);
    SetTransMatrix(&worldMatrix);
    D_801C8E54.frameIndex = effect->AnimationFrame;
    D_80163C74 = func_800D4D90(&D_801C8E54, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == D_801C893C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0364(void) {
    s32 unused[12]; // Original 48-byte local reservation.
    JinraiData* effect;
    Hari1000Data* child;
    s16 bone;
    s16 nextFrame;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            for (bone = 6; bone < 8; bone++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0180)];
                BattleGetPartPosition(
                    effect->CallbackArg, g_BattleModels[effect->CallbackArg].boneIndices[bone], &child->Pos);
                child->Velocity.vx = effect->Pos.vx;
                child->Velocity.vy = effect->Pos.vy;
                child->Velocity.vz = effect->Pos.vz;
            }
        }
        if ((u32)((u16)effect->AnimationFrame - 4) < 4) {
            child = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B008C)];
            child->Pos.vx = (u16)effect->Pos.vx + rand() % 800 - 400;
            child->Pos.vy = (u16)effect->Pos.vy + rand() % 800 - 400;
            child->Pos.vz = (u16)effect->Pos.vz + rand() % 800 - 400;
            child->SpriteIndex = 0;
        }
        if ((u32)((u16)effect->AnimationFrame - 8) < 8) {
            child = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B008C)];
            child->Pos.vx = (u16)effect->Pos.vx + rand() % 1200 - 600;
            child->Pos.vy = (u16)effect->Pos.vy + rand() % 1200 - 600;
            child->Pos.vz = (u16)effect->Pos.vz + rand() % 1200 - 600;
            child->SpriteIndex = 1;
            child = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B008C)];
            child->Pos.vx = (u16)effect->Pos.vx + rand() % 1200 - 600;
            child->Pos.vy = (u16)effect->Pos.vy + rand() % 1200 - 600;
            child->Pos.vz = (u16)effect->Pos.vz + rand() % 1200 - 600;
            child->SpriteIndex = 2;
        }
        if (effect->AnimationFrame == 10) {
            func_800D5774(effect->TargetIndex);
            func_800BBA84(250, effect->TargetIndex, 0);
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 35) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B07A8(s32 target, s32 callbackArg) {
    JinraiData* effect;

    effect = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0364)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
    effect->CallbackArg = callbackArg;
}

void func_801B083C(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B08B8, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B07A8);
    func_800BBA84(0x3A, callbackArg, 0);
}
