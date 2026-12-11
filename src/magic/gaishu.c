//! PSYQ=3.3 CC1=2.6.3

// Preserve the original volatile pause-byte read.
#define FF7_PAUSE_FLAG_VOLATILE
#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern u_long D_801B09E0[];
extern s16 D_801CB438;
extern SVECTOR D_801CB43C;
void func_801B0640(void);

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
} Hari1000Data; // size:0x20

extern u8 D_801B3434[2][0xC000];
extern void* D_801CB434;
extern Hari1000Data g_BattleEffectSlots[];

extern EffectModel D_801B2F08;

void func_801B094C(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B094C(targetMask, callbackArg);
    return &D_801B2F08;
}

static void func_801B0028(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801CB434 = D_801B3434[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

extern s16 D_801B33FE;
extern s16 D_801B340E;
extern s16 D_801B3414;
extern s16 D_801B3416;

void func_801B0094(void) {
    MATRIX matrix;
    MATRIX matrix2;
    VECTOR scale;
    Hari1000Data* effect;
    s16 frame;
    s16* rotSlot;
    s16* effectSlot;
    s32 effectStep;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotSlot = &D_801B33FE;
    *rotSlot = (u16)effect->AnimationFrame << 7;
    RotMatrix((SVECTOR*)((u8*)rotSlot - 2), &matrix);
    scale.vz = (s32)D_801B3416;
    scale.vy = (s32)D_801B3416;
    scale.vx = (s32)D_801B3416;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix2);
    SetRotMatrix(&matrix2);
    SetTransMatrix(&matrix2);
    SetFarColor(0, 0, 0);
    effectSlot = &D_801B340E;
    effectStep = D_801B3414;
    *effectSlot = 0x1000 - (effectStep << 9);
    D_801CB434 = func_800D29D4((ModelRenderDesc*)((u8*)effectSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801CB434);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x1E) {
            D_801B3416 = (u16)D_801B3416 + 0x258;
        } else {
            effect->Pos.vy = (u16)effect->Pos.vy - 0x12C;
        }
        if (effect->AnimationFrame < 8) {
            D_801B3414 = (u16)D_801B3414 + 1;
        }
        if (effect->AnimationFrame >= 0x2B) {
            D_801B3414 = (u16)D_801B3414 - 1;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x32) {
            effect->StartFrame = -1;
        }
    }
}

extern s16 D_801B341A;
extern s16 D_801B342A;
extern s16 D_801B3430;

void func_801B027C(void) {
    MATRIX matrix;
    MATRIX matrix2;
    VECTOR scale;
    Hari1000Data* effect;
    s16 frame;
    s32 scaleValue;
    s16* rotSlot;
    s16* scaleSlot;
    s32 scaleStep;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotSlot = &D_801B341A;
    *rotSlot = (u16)effect->AnimationFrame << 5;
    RotMatrix((SVECTOR*)((u8*)rotSlot - 2), &matrix);
    scaleValue = (effect->AnimationFrame * 0xC8) + 0x800;
    scale.vz = scaleValue;
    scale.vy = scaleValue;
    scale.vx = scaleValue;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix2);
    SetRotMatrix(&matrix2);
    SetTransMatrix(&matrix2);
    SetFarColor(0, 0, 0);
    scaleSlot = &D_801B342A;
    scaleStep = D_801B3430 << 8;
    *scaleSlot = 0x1000 - scaleStep;
    D_801CB434 = func_800D29D4((ModelRenderDesc*)((u8*)scaleSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801CB434);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 8) {
            D_801B3430 = D_801B3430 + 2;
        }
        if (effect->AnimationFrame >= 0x2C) {
            D_801B3430 = D_801B3430 - 1;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

#ifndef PLATFORM_PSYZ // PSY-Z declares it in libgte.h
s32 RotTransSV(SVECTOR* v0, SVECTOR* v1, s32* flag);
#endif

void func_801B0434(void) {
    MATRIX matrix;
    SVECTOR lineStart;
    SVECTOR lineEnd;
    s32 interp;
    s32 flag;
    Hari1000Data* effect;
    LINE_G2* line;
    s32 depth;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&effect->Velocity, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    lineStart.vz = (0xA - effect->AnimationFrame) * 0x320;
    lineStart.vy = 0;
    lineStart.vx = 0;
    RotTransSV(&lineStart, &lineStart, &flag);
    lineEnd.vz = (0xA - effect->AnimationFrame) * 0xC8;
    lineEnd.vy = 0;
    lineEnd.vx = 0;
    RotTransSV(&lineEnd, &lineEnd, &flag);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    line = D_801CB434;
    SetLineG2(line);
    SetSemiTrans(line, 1);
    depth = RotTransPers(&lineStart, (long*)&line->x0, &interp, &flag);
    if (depth > 0) {
        line->b0 = 0;
        line->g0 = 0;
        line->r0 = 0;
        line->b1 = 0x80;
        line->g1 = 0x80;
        line->r1 = 0x80;
        RotTransPers(&lineEnd, (long*)&line->x1, &interp, &flag);
        AddPrim(&g_cDb->unk70[depth >> 2], line);
        D_801CB434 = line + 1;
    }
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0xA) {
            effect->StartFrame = -1;
        }
    }
}

extern CVECTOR D_800F5B70;
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
void func_801B027C(void);
void func_801B0434(void);
void func_801B0640(void) {
    s32 unused[6];
    Hari1000Data* effect;
    Hari1000Data* particle;
    s16 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 20) {
            g_AkaoCmd.opcode = 0x21;
            g_AkaoCmd.params[0] = BattleEntityGetStereoPan(D_801CB438);
            g_AkaoCmd.params[1] = 0x130;
            g_AkaoCmd.params[2] = 0x145;
            AkaoExec();
        }
        if (effect->AnimationFrame == 30) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B027C)];
            particle->Pos.vx = (u16)D_801CB43C.vx;
            particle->Pos.vy = (u16)D_801CB43C.vy;
            particle->Pos.vz = (u16)D_801CB43C.vz;
            D_800F5B70.g = 0;
            D_800F5B70.r = 0;
            D_800F5B70.b = 0x40;
            BattleFixedPointRampUpdateInit(0x1000, 10);
        }
        if ((u16)effect->AnimationFrame >= 20U && (u16)effect->AnimationFrame < 80U) {
            for (i = 0; i < (80 - effect->AnimationFrame) / 10; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0434)];
                particle->Pos.vx = (u16)D_801CB43C.vx;
                particle->Pos.vy = (u16)D_801CB43C.vy;
                particle->Pos.vz = (u16)D_801CB43C.vz;
                particle->Velocity.vx = 0;
                particle->Velocity.vy = rand() % 4096;
                particle->Velocity.vz = 0;
            }
        }
        if (effect->AnimationFrame == 40) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0094)];
            particle->Pos.vx = (u16)D_801CB43C.vx;
            particle->Pos.vy = (u16)D_801CB43C.vy;
            particle->Pos.vz = (u16)D_801CB43C.vz;
        }
        if (effect->AnimationFrame == 80) {
            for (i = 0; i < 10; i++) {
                if ((D_801CB438 >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 100) {
            effect->StartFrame = -1;
            BattleFixedPointRampUpdateInit(0, 10);
        }
    }
}

void func_801B094C(s32 targetMask, s32 callbackArg) {
    JinraiData* effect;

    BattleEffectRegister(func_801B0028);
    BattleSetLoadTimToVram(D_801B09E0, 0, 0, 0);
    D_801CB438 = targetMask;
    BattleEntityGetCenter(targetMask, &D_801CB43C);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0640)];
    effect->CallbackArg = callbackArg;
}
