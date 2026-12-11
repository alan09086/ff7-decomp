//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ char pad16[0xA];
} TsuraraDetachedData; // size:0x20

extern void* D_80163C74;
extern SpriteRenderDesc D_801D1A88[];
extern SpriteAnim* D_801D1A94[];
extern s16 g_BattleDetachedCursor;
extern TsuraraDetachedData g_BattleDetachedSlots[];

extern MATRIX D_801D1B0C;
extern MATRIX D_801D1ADC;
extern s16 D_801D1B06[1];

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
extern u8 D_801D1B4C[2][0xC000];
extern void* D_801E9B4C;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 TargetIndex;
    /* 0x1C */ char pad1C[4];
} TsuraraTargetData; // size:0x20
void func_801B06D0(void);
void func_801B03F0(void);
extern TsuraraTargetData g_BattleEffectSlots[];

void func_801B0C38(s32 targetMask, s32 callbackArg);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Angle;
    /* 0x16 */ s16 Kind;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 Rotation;
    /* 0x1C */ s16 FrameIndex;
    /* 0x1E */ s16 unk1E;
} HadohoData;
extern s32 D_801D18C4;
extern u16 D_801D1AA4[4];

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0C38(targetMask, callbackArg); }

void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E9B4C = D_801D1B4C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        BattleFixedPointRampUpdateInit(0, 10);
        effect->StartFrame = -1;
    }
}

MATRIX* func_801B00B0(SVECTOR* pos, SVECTOR* rotation, s16 scale) {
    s32 depth;
    s16 i;
    MATRIX* matrix;

    for (i = 0; i < 3; i++) {
        D_801D1B0C.m[0][i] = D_801D1B0C.m[1][i] = D_801D1B0C.m[2][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(pos, (VECTOR*)D_801D1B0C.t, &depth);
    matrix = &D_801D1B0C;
    matrix->m[0][0] = matrix->m[1][1] = matrix->m[2][2] = scale;
    RotMatrixYXZ(rotation, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    return matrix;
}

void func_801B01A8(void) {
    TsuraraDetachedData* effect;
    s16 frame;
    SVECTOR offset;

    offset.vy = 0;
    offset.vx = 0;
    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    offset.vz = effect->AnimationFrame << 8;
    func_801B00B0(&effect->Pos, &offset, 0x1800);
    D_801D1A88[0].frames = D_801D1A94[effect->unk14];
    D_801D1A88[0].color.r = D_801D1A88[0].color.g = D_801D1A88[0].color.b =
        effect->AnimationFrame >= 0xC ? (0x14 - (u8)effect->AnimationFrame) * 0x10 : 0x80;
    D_80163C74 = func_800D4D90(D_801D1A88, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Velocity.vy += 0x28;
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vz += effect->Velocity.vz;
        frame = ++effect->AnimationFrame;
        effect->Pos.vy += effect->Velocity.vy;
        if (frame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0304(void) {
    HadohoData* effect;
    SpriteRenderDesc* desc;

    effect = (HadohoData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801D1AA4[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D1AA4 - 8);
    D_801E9B4C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E9B4C);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D18C4) {
            effect->StartFrame = -1;
        }
    }
}

extern VECTOR D_801D1AAC;
extern ModelRenderDesc D_801D1ABC;
extern void* D_801D1ACC[];

void func_801B03F0(void) {
    MATRIX matrix;
    s32 unused[8]; // frame space the function never uses
    SVECTOR rot;
    TsuraraTargetData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = effect->unk18;
    rot.vy = effect->unk16;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &matrix);
    ScaleMatrix(&matrix, &D_801D1AAC);
    matrix.t[0] = effect->SourcePos.vx;
    matrix.t[1] = effect->SourcePos.vy;
    matrix.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D1ABC.model = D_801D1ACC[effect->unk14];
    D_801D1ABC.color = effect->AnimationFrame > 0x10 ? (0x19 - effect->AnimationFrame) << 4 : 0x80;
    D_801E9B4C = func_800D29D4(&D_801D1ABC, (u_long**)g_cDb->unk70, 0xC, D_801E9B4C);
    if (D_80062D98 == 0) {
        if (effect->SourcePos.vy < 0x64) {
            effect->Pos.vy += 0x32;
            effect->SourcePos.vy += effect->Pos.vy;
        } else {
            effect->unk18 += 0x40;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x19) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B058C(void) {
    MATRIX matrix;
    MATRIX* rotMatrix;
    TsuraraTargetData* effect;
    s16 scale;
    s16 frame;

    rotMatrix = &D_801D1ADC;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale = effect->AnimationFrame * 0x7D0;
    D_801D1ADC.m[2][2] = scale;
    D_801D1ADC.m[1][1] = scale;
    rotMatrix->m[0][0] = scale;
    D_801D1ADC.t[0] = effect->SourcePos.vx;
    D_801D1ADC.t[1] = effect->SourcePos.vy;
    D_801D1ADC.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, rotMatrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    D_801D1B06[0] = effect->AnimationFrame * 0x111;
    D_801E9B4C = func_800D29D4((ModelRenderDesc*)((u8*)D_801D1B06 - 0xA), (u32**)g_cDb->unk70, 0xC, D_801E9B4C);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B06D0(void) {
    u8 unused[0x40]; // The original stack frame reserves 64 unused bytes.
    TsuraraTargetData* effect;
    Hari1000Data* spawned;
    s16 angle;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            angle = rand() % 4096;
            for (i = 0; i < 5; i++) {
                spawned = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B03F0)];
                spawned->Pos.vx = effect->Pos.vx + ((rcos(angle) * 500) >> 12);
                spawned->Pos.vz = effect->Pos.vz + ((rsin(angle) * 500) >> 12);
                spawned->Pos.vy = -3000 - rand() % 2000;
                spawned->Velocity.vy = 100;
                spawned->DepthBias = angle;
                spawned->unk18 = 0;
                spawned->Scale = rand() % 3;
                angle += 720 + rand() % 200;
            }
        }
        if (effect->AnimationFrame == 10) {
            spawned = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B058C)];
            spawned->Pos.vx = effect->Pos.vx;
            spawned->Pos.vz = effect->Pos.vz;
            spawned->Pos.vy = 0;
        }
        if ((u32)((u16)effect->AnimationFrame - 10) < 4) {
            for (i = 0; i < 2; i++) {
                angle = rand() % 4096;
                spawned = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0304)];
                spawned->Velocity.vx = (u32)(rcos(angle) * 25) >> 10;
                spawned->Velocity.vz = (u32)(rsin(angle) * 25) >> 10;
                spawned->Velocity.vy = -rand() % 100;
                spawned->Pos.vx = effect->Pos.vx + spawned->Velocity.vx * 4;
                spawned->Pos.vz = effect->Pos.vz + spawned->Velocity.vz * 4;
                spawned->Pos.vy = 0;
            }
            for (i = 0; i < 2; i++) {
                angle = rand() % 4096;
                spawned = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B01A8)];
                spawned->Velocity.vx = (u32)(rcos(angle) * 25) >> 10;
                spawned->Velocity.vz = (u32)(rsin(angle) * 25) >> 10;
                spawned->Velocity.vy = -300 - rand() % 200;
                spawned->Pos.vx = effect->Pos.vx + spawned->Velocity.vx * 4;
                spawned->Pos.vz = effect->Pos.vz + spawned->Velocity.vz * 4;
                spawned->Pos.vy = 0;
                spawned->Scale = i;
            }
        }
        if (effect->AnimationFrame == 30) {
            func_800D5774(effect->TargetIndex);
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 45) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0B78(s32 target, s32 callbackArg) {
    TsuraraTargetData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B06D0)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B0CDC[];

void func_801B0C38(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B0CDC, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0B78);
    func_800BBA84(0x16E, callbackArg, 0x40);
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    D_800F5B72 = 0x40;
    BattleFixedPointRampUpdateInit(0x1000, 0xA);
}
