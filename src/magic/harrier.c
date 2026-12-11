//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include <libc.h>
#include "magic.h"
#include "../battle/battle.h"

extern u8 D_800FA6D4;
extern s16 D_801C9408;

void func_801B04B4(void);

extern s32 D_801C9338;
extern u16 D_801C93A4[2];
extern SVECTOR D_801C93A8;
extern VECTOR D_801C93B0;
extern MATRIX D_801E1410;

extern u_long D_801B0F9C[];
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
static void func_801B0C20(s32 target, s32 source);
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
extern u8 D_801C940C[2][0xC000];
extern void* D_801E140C;
extern Hari1000Data g_BattleEffectSlots[];

void func_801B0D58(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0D58(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E140C = D_801C940C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    MATRIX matrix;
    Hari1000Data* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801C93A8, &matrix);
    MulMatrix0(&D_801E1410, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801C93B0);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801C93A4[0] = effect->AnimationFrame % D_801C9338;
    desc = (SpriteRenderDesc*)((u8*)D_801C93A4 - 8);
    D_801E140C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E140C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

extern SpriteRenderDesc D_801C93C0;
extern SpriteAnim* D_801C93CC[];
extern s16 D_801C93D8[];

void func_801B01D8(void) {
    Hari1000Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, D_801C93D8[effect->Rotation], 0);
    D_801C93C0.frames = D_801C93CC[effect->Rotation];
    D_801C93C0.frameIndex = (u16)effect->AnimationFrame;
    D_801E140C = func_800D4D90(&D_801C93C0, g_cDb->unk70, 0xC, D_801E140C);
    if (D_80062D98 == 0) {
        if (effect->Rotation == 0) {
            effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
            effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
            effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Velocity.vz;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= D_801C93CC[effect->Rotation]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

extern s32 D_801B0DD4;
extern s32 D_801B0EB8;
extern VECTOR D_801C93E0;
extern ModelRenderDesc D_801C93F0;
extern SVECTOR D_801C9400;

void func_801B0324(void) {
    MATRIX matrix;
    s32 unused[8]; // 32 bytes of frame that the function never uses
    Hari1000Data* effect;
    void* drawPtr;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801C9400, &matrix);
    MulMatrix0(&D_801E1410, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801C93E0);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    D_801C93F0.model = &D_801B0DD4;
    drawPtr = func_800D29D4(&D_801C93F0, g_cDb->unk70, 0xC, D_801E140C);
    D_801E140C = drawPtr;
    D_801C93F0.model = &D_801B0EB8;
    D_801E140C = func_800D29D4(&D_801C93F0, g_cDb->unk70, 0xC, drawPtr);
    if (D_80062D98 == 0) {
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Velocity.vz;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 8) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B04B4(void) {
    u8 unusedArgs[8]; // The original frame reserves these bytes before the vectors.
    SVECTOR offset;
    SVECTOR velocity;
    SVECTOR initialOffset;
    u8 unused[0x20]; // The original frame also reserves an unused matrix.
    s32 flag;
    Hari1000Data* effect;
    Hari1000Data* child;
    s32* translation;
    s32 angle;
    s16 i;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            initialOffset.vx = 0;
            initialOffset.vy = 0;
            initialOffset.vz = 200;
            translation = &D_801E1410.t[0];
            *translation = effect->Pos.vx;
            D_801E1410.t[1] = effect->Pos.vy;
            D_801E1410.t[2] = effect->Pos.vz;
            SetRotMatrix((MATRIX*)(translation - 5));
            SetTransMatrix((MATRIX*)(translation - 5));
            RotTransSV(&initialOffset, &effect->Pos, &flag);
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
            child->Pos.vx = (u16)effect->Pos.vx;
            child->Pos.vy = (u16)effect->Pos.vy;
            child->Pos.vz = (u16)effect->Pos.vz;
        }
        if (effect->AnimationFrame < 15) {
            translation = &D_801E1410.t[0];
            *translation = effect->Pos.vx;
            D_801E1410.t[1] = effect->Pos.vy;
            D_801E1410.t[2] = effect->Pos.vz;
            SetRotMatrix((MATRIX*)(translation - 5));
            SetTransMatrix((MATRIX*)(translation - 5));
            velocity.vx = (effect->Velocity.vx - effect->Pos.vx) / 8;
            velocity.vy = (effect->Velocity.vy - effect->Pos.vy) / 8;
            velocity.vz = (effect->Velocity.vz - effect->Pos.vz) / 8;
            for (i = 0; i < 3; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0324)];
                angle = i * 0x555;
                offset.vx = rcos((effect->AnimationFrame << 9) + angle) >> 5;
                offset.vy = rsin((effect->AnimationFrame << 9) + angle) >> 5;
                offset.vz = rand() % 100 - 50;
                RotTransSV(&offset, &child->Pos, &flag);
                child->Velocity.vx = (u16)velocity.vx;
                child->Velocity.vy = (u16)velocity.vy;
                child->Velocity.vz = (u16)velocity.vz;
            }
        }
        if ((u32)((u16)effect->AnimationFrame - 5) < 10) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B01D8)];
            BattleGetPartPosition(effect->FrameIndex, g_BattleModels[D_800FA6D4].boneIndices[0], &child->Pos);
            child->Pos.vx = (u16)child->Pos.vx + (rand() % 800 - 400);
            child->Pos.vy = (u16)child->Pos.vy + (rand() % 800 - 400);
            child->Pos.vz = (u16)child->Pos.vz + (rand() % 800 - 400);
            child->Rotation = 1;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B01D8)];
            BattleGetPartPosition(effect->FrameIndex, g_BattleModels[effect->FrameIndex].boneIndices[0], &child->Pos);
            child->Pos.vx = (u16)child->Pos.vx + (rand() % 800 - 400);
            child->Pos.vy = (u16)child->Pos.vy + (rand() % 800 - 400);
            child->Pos.vz = (u16)child->Pos.vz + (rand() % 800 - 400);
            child->Rotation = 2;
        }
        if ((u32)((u16)effect->AnimationFrame - 16) < 3) {
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B01D8)];
                BattleGetPartPosition(
                    effect->FrameIndex, g_BattleModels[effect->FrameIndex].boneIndices[0], &child->Pos);
                child->Pos.vx = (u16)child->Pos.vx + (rand() % 800 - 400);
                child->Pos.vy = (u16)child->Pos.vy + (rand() % 800 - 400);
                child->Pos.vz = (u16)child->Pos.vz + (rand() % 800 - 400);
                D_801C9408 = rand() % 4096;
                child->Velocity.vx = (u32)(rcos(D_801C9408) * 25) >> 11;
                child->Velocity.vz = (u32)(rsin(D_801C9408) * 25) >> 11;
                child->Velocity.vy = -rand() % 100;
                child->Rotation = 0;
            }
        }
        if (effect->AnimationFrame == 15) {
            func_800D5774(effect->FrameIndex);
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 40) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0C20(s32 target, s32 source) {
    SVECTOR direction;
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B04B4)];
    BattleGetPartPosition(source, g_BattleModels[source].boneIndices[6], &effect->Pos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Velocity);
    effect->FrameIndex = target;
    direction.vx = (effect->Velocity.vx - effect->Pos.vx) / 8;
    direction.vy = (effect->Velocity.vy - effect->Pos.vy) / 8;
    direction.vz = (effect->Velocity.vz - effect->Pos.vz) / 8;
    BattleMatrixFromDirection(&direction, &D_801E1410);
}

void func_801B0D58(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B0F9C, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0C20);
    func_800BBA84(0x65, callbackArg, 0x40);
}
