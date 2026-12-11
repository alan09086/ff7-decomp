//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include "choco0.h"
#include <libc.h>

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern s32 D_801D26DC;
extern u16 D_801D3F8C[2];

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
extern u8 D_801D4010[2][0xC000];
extern void* D_801EC010;
extern Hari1000Data g_BattleEffectSlots[];
void func_801B0E48(s32 targetMask, s32 callbackArg);
void func_801B08DC(void);
extern s8 D_800FAFDC;
extern u_long D_801B0F2C[];
extern s16 D_801EC014;
extern SVECTOR D_801EC018;

extern EffectModel D_801D2ED0;
extern ModelRenderDesc D_801D3FE4;
extern SVECTOR D_801D3FF4;
extern VECTOR D_801D3FFC;

void func_801B0300(void);
extern u8 D_801517F0[0x4E];
extern s16 D_801D400C;

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B0E48(targetMask, callbackArg);
    return &D_801D2ED0;
}

static void func_801B0028(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EC010 = D_801D4010[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B0094(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x3000, 0);
    D_801D3F8C[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D3F8C - 8);
    D_801EC010 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EC010);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D26DC) {
            effect->StartFrame = -1;
        }
    }
}

s32 func_800C4FC8(s16, s16, s16);
extern s32 D_80163C74;
extern s16 D_801D3F90;

void func_801B0150(void) {
    Hari1000Data* effect;
    s16 windOffset;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_80163C74 = func_800C4FC8(D_801D3F90, D_801D3F90, D_801D3F90);
    if (D_80062D98 == 0) {
        windOffset = (u16)D_801D3F90 - 0xF;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        D_801D3F90 = windOffset;
        if (frame == 0x10) {
            effect->StartFrame = -1;
        }
    }
}

void BattleMatrixOrthonormalize(MATRIX* matrix);
extern s32 D_801D2470;
extern u16 D_801D3F9C;
extern VECTOR D_801D3FA0;

void func_801B01EC(void) {
    MATRIX localMatrix;
    MATRIX worldMatrix;
    Hari1000Data* effect;
    u16* frameSlot;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&effect->Velocity, &localMatrix);
    localMatrix.t[0] = (s32)effect->Pos.vx;
    localMatrix.t[1] = (s32)effect->Pos.vy;
    localMatrix.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &localMatrix, &worldMatrix);
    BattleMatrixOrthonormalize(&worldMatrix);
    ScaleMatrix(&worldMatrix, &D_801D3FA0);
    SetRotMatrix(&worldMatrix);
    SetTransMatrix(&worldMatrix);
    frameSlot = &D_801D3F9C;
    *frameSlot = effect->AnimationFrame;
    D_80163C74 = (s32)func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 12, (void*)D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == D_801D2470) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0300(void) {
    s16 angle;
    Hari1000Data* effect;
    Hari1000Data* cursorEffect;
    s16 i;
    s16 frame;
    s32 speed;

    cursorEffect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (i = 0; i < 3; i++) {
            angle = rand() % 0x1000;
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B01EC)];
            effect->Pos.vx = D_801EC018.vx;
            effect->Pos.vy = D_801EC018.vy;
            effect->Pos.vz = D_801EC018.vz;
            effect->Pos.vx = (u16)effect->Pos.vx + ((rsin(angle) * 1000) >> 12);
            effect->Pos.vz = (u16)effect->Pos.vz + ((rcos(angle) * 1000) >> 12);
            speed = rand();
            effect->Velocity.vy = angle;
            effect->Velocity.vz = 0;
            effect->Velocity.vx = -0x1F4 - (speed % 0x1F4);
        }
        frame = (u16)cursorEffect->AnimationFrame + 1;
        cursorEffect->AnimationFrame = frame;
        if (frame == 0x10) {
            cursorEffect->StartFrame = -1;
        }
    }
}

extern s32 D_801D21C8;
extern s8 D_801D3FB4;
extern s8 D_801D3FB5;
extern s8 D_801D3FB6;
extern u16 D_801D3FB8;

void func_801B04B4(void) {
    Hari1000Data* effect;
    u16* frameSlot;
    u8 level;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame >= 2) {
        BattleSetBillboardMatrix(&effect->Pos, 0x1C00, 0);
        frameSlot = &D_801D3FB8;
        *frameSlot = effect->AnimationFrame - 2;
        level = 0x20;
        if (effect->AnimationFrame == 2) {
            level = 0x80;
        }
        D_801D3FB6 = level;
        D_801D3FB5 = level;
        D_801D3FB4 = level;
        D_801EC010 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801EC010);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D21C8 + 2) {
            effect->StartFrame = -1;
        }
    }
}

void BattleMatrixFromDirection(SVECTOR* direction, MATRIX* matrix);
MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);
extern VECTOR D_801D3FBC;
extern ModelRenderDesc D_801D3FCC;
extern SVECTOR D_801D3FDC;

void func_801B05B4(void) {
    MATRIX rotMatrix;
    MATRIX dirMatrix;
    MATRIX worldMatrix;
    Hari1000Data* effect;
    Hari1000Data* spawned;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleMatrixFromDirection(&effect->Velocity, &dirMatrix);
    RotMatrixYXZ(&D_801D3FDC, &rotMatrix);
    MulMatrix0(&dirMatrix, &rotMatrix, &rotMatrix);
    ScaleMatrix(&rotMatrix, &D_801D3FBC);
    rotMatrix.t[0] = (s32)effect->Pos.vx;
    rotMatrix.t[1] = (s32)effect->Pos.vy;
    rotMatrix.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotMatrix, &worldMatrix);
    SetRotMatrix(&worldMatrix);
    SetTransMatrix(&worldMatrix);
    SetFarColor(0, 0, 0);
    D_801EC010 = func_800D29D4(&D_801D3FCC, (u32**)g_cDb->unk70, 0xC, D_801EC010);
    if (D_80062D98 == 0) {
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Velocity.vz;
        effect->Velocity.vy = (u16)effect->Velocity.vy - 0x3C;
        spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B04B4)];
        spawned->Pos.vx = (s16)(u16)effect->Pos.vx;
        spawned->Pos.vy = (s16)(u16)effect->Pos.vy;
        spawned->Pos.vz = (s16)(u16)effect->Pos.vz;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0xA) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0094)];
            spawned->Pos.vx = (s16)(u16)effect->Pos.vx;
            spawned->Pos.vy = (s16)(u16)effect->Pos.vy;
            spawned->Pos.vz = (s16)(u16)effect->Pos.vz;
            effect->StartFrame = -1;
        }
    }
}

void func_801B0798(void) {
    MATRIX rotMatrix;
    MATRIX worldMatrix;
    Hari1000Data* effect;
    s16 nextFrame;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801D3FF4, &rotMatrix);
    scale = (0x14 - effect->AnimationFrame) * 0x640;
    D_801D3FFC.vx = D_801D3FFC.vz = scale;
    ScaleMatrix(&rotMatrix, &D_801D3FFC);
    rotMatrix.t[0] = (s32)effect->Pos.vx;
    rotMatrix.t[1] = (s32)effect->Pos.vy;
    rotMatrix.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotMatrix, &worldMatrix);
    SetRotMatrix(&worldMatrix);
    SetTransMatrix(&worldMatrix);
    SetFarColor(0, 0, 0);
    D_801EC010 = func_800D29D4(&D_801D3FE4, (u32**)g_cDb->unk70, 0xC, D_801EC010);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B08DC(void) {
    s32 unusedBefore[2]; // The original frame reserves eight bytes before the position.
    SVECTOR target;
    s32 unusedAfter[8]; // The original frame also reserves an unused matrix.
    Hari1000Data* effect;
    Hari1000Data* child;
    s16 angle;
    s16 frame;
    s16 i;
    s16* event;
    u8 actor;
    u32 frameIndex;
    u32 eventFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0x35) {
            g_AkaoCmd.opcode = 0x29;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0x21B;
            AkaoExec();
        }
        if (effect->AnimationFrame == 0x45 || effect->AnimationFrame == 0x6F) {
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0x223;
            AkaoExec();
        }
        frameIndex = (u16)effect->AnimationFrame;
        if (((u32)(frameIndex - 0x3C) < 0x1E || (u32)(frameIndex - 0x66) < 0x1E) && (s16)((s16)frameIndex % 3) != 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B05B4)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            angle = rand() % 0x1000;
            child->Pos.vx += (rsin(angle) * 1000) >> 12;
            child->Pos.vz += (rcos(angle) * 1000) >> 12;
            target.vx = D_801EC018.vx;
            target.vy = D_801EC018.vy;
            target.vz = D_801EC018.vz;
            if (rand() % 3 == 0) {
                angle = rand() % 0x1000;
                target.vx += (rsin(angle) * 4000) >> 12;
                target.vz += (rcos(angle) * 4000) >> 12;
            } else {
                target.vx += rand() % 3000 - 1500;
                target.vz += rand() % 3000 - 1500;
            }
            child->Velocity.vx = (target.vx - child->Pos.vx) / 10;
            child->Velocity.vy = 600;
            child->Velocity.vz = (target.vz - child->Pos.vz) / 10;
        }
        eventFrame = (u16)effect->AnimationFrame;
        if (((u32)(eventFrame - 0x45) < 0x1B || (u32)(eventFrame - 0x6F) < 0x1B) && (s16)((s16)eventFrame % 3) == 0) {
            event = BattleEventQueuePush(0xA);
            actor = D_801517F0[D_801D400C];
            event[8] = D_801D400C;
            D_801D400C++;
            event[0] = actor;
        }
        frame = effect->AnimationFrame;
        if (frame == 0x8C) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0798)];
            child->Pos.vx = D_801EC018.vx;
            child->Pos.vy = D_801EC018.vy;
            child->Pos.vz = D_801EC018.vz;
            BattleEffectRegister(func_801B0150);
            BattleEffectRegister(func_801B0300);
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0x7C;
            AkaoExec();
            if (effect->AnimationFrame == frame) {
                for (i = 0; i < 10; i++) {
                    if ((D_801EC014 >> i) & 1) {
                        func_800D5774(i);
                    }
                }
            }
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0xAA) {
            D_800FAFDC = 0;
            effect->StartFrame = -1;
        }
    }
}

void func_801B0E48(s32 targetMask, s32 callbackArg) {
    Hari1000Data* effect;
    SVECTOR* rootTrans;
    SVECTOR* position;
    u8* modelPositionBase;

    BattleEffectRegister(func_801B0028);
    BattleSetLoadTimToVram(D_801B0F2C, 0, 0, 0);
    D_801EC014 = (s16)targetMask;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B08DC)];
    BattleEntityGetCenter(targetMask, &D_801EC018);
    modelPositionBase = (u8*)&g_BattleModels[0].rootTrans;
    rootTrans = (SVECTOR*)(modelPositionBase + callbackArg * sizeof(BattleModel));
    position = &effect->Pos;
    position->vx = rootTrans->vx;
    D_800FAFDC = 1;
    position->vy = rootTrans->vy;
    position->vz = rootTrans->vz;
    position->vy = -0xFA0;
}
