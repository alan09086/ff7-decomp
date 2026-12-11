//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

void func_801B03B4(void);
void func_800BBA84(u16 effectId, s32 callbackArg, s32 flags);
void func_801B057C(void);
void func_801B0A04(s32 targetMask, s32 callbackArg);

extern u_long D_801B0B40[];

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

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData; // size:0x20

extern u8 D_801D4778[2][0xC000];
extern void* D_801EC778;
extern Hari1000Data g_BattleEffectSlots[];
extern Hari1000Data g_BattleDetachedSlots[];
extern s16 g_BattleDetachedCursor;
extern SpriteRenderDesc D_801D4708;
extern SpriteAnim* D_801D4714[];
extern void* D_80163C74;
extern ModelRenderDesc D_801D471C;
extern VECTOR D_801D472C;
extern SVECTOR D_801D473C;
extern s16 D_801D4744;
MATRIX* MulMatrix0(MATRIX* first, MATRIX* second, MATRIX* result);

void func_801B0AC4(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0AC4(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EC778 = D_801D4778[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B008C(void) {
    Hari1000Data* slot;
    SVECTOR* pos;
    MATRIX* matrix;
    SpriteRenderDesc* desc;
    u16* frameSlot;
    s32 scale;
    s8 shade;
    s32 depth;
    u16 frameIndex;

    scale = 0x2000;
    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    pos = &slot->Pos;
    if (slot->Rotation == 0) {
        scale = 0x1800;
    }
    matrix = BattleSetBillboardMatrix(pos, scale, 0);
    frameSlot = &D_801D4708.frameIndex;
    *frameSlot = slot->AnimationFrame;
    shade = 0x60;
    if (slot->Rotation == 4) {
        shade = 0x40;
    }
    D_801D4708.color.b = shade;
    D_801D4708.color.g = shade;
    D_801D4708.color.r = shade;
    desc = &D_801D4708;
    desc->frames = D_801D4714[slot->Rotation];
    depth = matrix->t[2];
    if (depth > 0) {
        BattleAddDrawModePrim(g_cDb->unk70[depth >> 4], 0x20);
        D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 0xC, D_80163C74);
    }
    if (D_80062D98 == 0) {
        frameIndex = slot->AnimationFrame + 1;
        slot->AnimationFrame = frameIndex;
        if ((s16)frameIndex == D_801D4714[slot->Rotation]->frameCount) {
            slot->StartFrame = -1;
        }
    }
}

void func_801B01FC(void) {
    MATRIX rotation;
    MATRIX direction;
    MATRIX view;
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleMatrixFromDirection(&effect->Velocity, &direction);
    RotMatrix(&D_801D473C, &rotation);
    MulMatrix0(&direction, &rotation, &rotation);
    D_801D472C.vy = (effect->unk18 * D_801D4744) / 4;
    ScaleMatrix(&rotation, &D_801D472C);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    D_801EC778 = func_800D29D4(&D_801D471C, (u_long**)g_cDb->unk70, 12, D_801EC778);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 4) {
            D_801D4744++;
        } else {
            D_801D472C.vx -= 0x800;
            D_801D472C.vz -= 0x800;
        }
        if (++effect->AnimationFrame == 8) {
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801D4748;
extern s32* D_801D4758[];

extern s16 D_801D4746; // model fade

void func_801B03B4(void) {
    MATRIX viewMatrix;
    VECTOR scale;
    s32 unused[2]; // 8 bytes of frame that the function never uses
    SVECTOR rotation;
    MATRIX matrix;
    Hari1000Data* effect;

    rotation.vx = 0x400;
    rotation.vz = 0;
    rotation.vy = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&rotation, &matrix);
    scale.vz = 0x2800;
    scale.vy = 0x2800;
    scale.vx = 0x2800;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &viewMatrix);
    D_801D4748.model = D_801D4758[effect->AnimationFrame % 8];
    D_801D4748.color = D_801D4746 * 0xC;
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    D_801EC778 = func_800D29D4(&D_801D4748, g_cDb->unk70, 0xC, D_801EC778);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 8) {
            D_801D4746++;
        }
        if (effect->AnimationFrame >= 0xD) {
            D_801D4746--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B057C(void) {
    s32 unused[2]; // Reserved local storage in the original frame.
    SVECTOR delta;
    char unusedMatrix[0x20]; // Reserved matrix storage in the original frame.
    Hari1000Data* effect;
    Hari1000Data* spawn;
    s16 distance;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B01FC)];
            spawn->Scale = ratan2(effect->Velocity.vx - effect->Pos.vx, effect->Velocity.vz - effect->Pos.vz);
            spawn->Pos.vx = effect->Pos.vx;
            spawn->Pos.vy = effect->Pos.vy;
            spawn->Pos.vz = effect->Pos.vz;
            delta.vx = spawn->Velocity.vx = (u16)effect->Velocity.vx - (u16)effect->Pos.vx;
            delta.vy = spawn->Velocity.vy = (u16)effect->Velocity.vy - (u16)effect->Pos.vy;
            delta.vz = spawn->Velocity.vz = (u16)effect->Velocity.vz - (u16)effect->Pos.vz;
            distance = SquareRoot0(delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz);
            spawn->unk18 = (distance << 12) / 2800;
        }
        if (effect->AnimationFrame == 15) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B03B4)];
            spawn->Pos.vx = effect->Velocity.vx;
            spawn->Pos.vy = 0;
            spawn->Pos.vz = effect->Velocity.vz;
            func_800BBA84(10, effect->FrameIndex, 0);
        }
        if (effect->AnimationFrame == 40) {
            func_800D5774(effect->FrameIndex);
        }
        if ((u32)((u16)effect->AnimationFrame - 5) < 4) {
            for (i = 0; i < 2; i++) {
                spawn = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B008C)];
                BattleGetPartPosition(
                    effect->FrameIndex, g_BattleModels[effect->FrameIndex].boneIndices[0], &spawn->Pos);
                spawn->Pos.vx += rand() % 1200 - 600;
                spawn->Pos.vy += rand() % 1200 - 600;
                spawn->Pos.vz += rand() % 1200 - 600;
                spawn->Rotation = 0;
            }
            spawn = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B008C)];
            BattleGetPartPosition(effect->FrameIndex, g_BattleModels[effect->FrameIndex].boneIndices[0], &spawn->Pos);
            spawn->Pos.vx += rand() % 600 - 300;
            spawn->Pos.vy += rand() % 600 - 300;
            spawn->Pos.vz += rand() % 600 - 300;
            spawn->Rotation = 1;
        }
        if (++effect->AnimationFrame == 50) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0A04(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B057C)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B0AC4(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B0B40, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0A04);
    func_800BBA84(0xD5, callbackArg, 0);
}
