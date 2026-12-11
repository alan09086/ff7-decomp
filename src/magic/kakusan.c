//! PSYQ=3.3 CC1=2.6.3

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
extern s32 D_801D1740;
extern u16 D_801D180C[2];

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
extern u8 D_801D18E4[2][0xC000];
extern void* D_801E98E4;
extern Hari1000Data g_BattleEffectSlots[];

MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);
extern void* D_80163C74;
extern MATRIX D_801E98F4;
extern SpriteAnim D_801D14EC;
extern SpriteAnim D_801D1674;
extern SpriteRenderDesc D_801D1820;
extern SpriteRenderDesc D_801D1810;
extern s32 D_801D181C;
extern SpriteRenderDesc D_801D1884;
extern ModelRenderDesc D_801D1890;
extern VECTOR D_801D182C;
extern VECTOR D_801D18BC;
extern SVECTOR D_801D18B4;
extern u16* D_801D187C[];
extern s32* D_801D18A0[];
extern u16 D_801D18B0;

extern s16 D_801E98E8;
extern SVECTOR D_801E98EC;
extern s16 D_801E9914;
void func_801B0580(void);
void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B1190(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B1190(targetMask, callbackArg); }

static void func_801B0020(s16 targetMask, SVECTOR* center) {
    VECTOR sum;
    SVECTOR pos;
    s16 i;
    s16 count;

    count = 0;
    sum.vx = sum.vy = sum.vz = 0;
    for (i = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &pos);
            count++;
            sum.vx += pos.vx;
            sum.vy += pos.vy;
            sum.vz += pos.vz;
        }
    }
    center->vx = sum.vx / count;
    center->vy = sum.vy / count;
    center->vz = sum.vz / count;
}

static void func_801B01CC(s32 base, s16 range, SVECTOR* out) {
    SVECTOR offset;
    SVECTOR rot;
    MATRIX matrix;

    offset.vx = offset.vz = 0;
    offset.vy = base + ((rand() % range) * 2 - range);
    rot.vy = 0;
    rot.vx = rand() % 800 - 400;
    rot.vz = rand() % 800 - 400;
    RotMatrix(&rot, &matrix);
    ApplyMatrixSV(&matrix, &offset, out);
}

static void func_801B02FC(SVECTOR* pos, SVECTOR* rot, s16 scale, s32 depthBias) {
    MATRIX matrix;
    MATRIX rotation;
    VECTOR normal;
    s32 flag;
    s16 i;

    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(pos, (VECTOR*)matrix.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)matrix.t, &normal);
        matrix.t[0] = ((depthBias * normal.vx) >> 12) + matrix.t[0];
        matrix.t[1] = ((depthBias * normal.vy) >> 12) + matrix.t[1];
        matrix.t[2] = ((depthBias * normal.vz) >> 12) + matrix.t[2];
    }
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = scale;
    RotMatrixYXZ(rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
}

static void func_801B045C(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E98E4 = D_801D18E4[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B04C8(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2800, 0);
    D_801D180C[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D180C - 8);
    D_801E98E4 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E98E4);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D1740) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0580(void) {
    MATRIX matrix;
    MATRIX rotated;
    s32 flag;
    Hari1000Data* effect;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 3; i++) {
        matrix.m[i][2] = 0;
        matrix.m[i][1] = 0;
        matrix.m[i][0] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x2000;
    MulMatrix(&matrix, &g_BattleWorldView.m);
    RotMatrixYXZ(&effect->Velocity, &rotated);
    MulMatrix(&matrix, &rotated);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D1810.color.r = D_801D1810.color.g = D_801D1810.color.b = (u8)D_801D181C * 16;
    D_801D1810.frameIndex = effect->AnimationFrame % 3;
    D_801E98E4 = func_800D4D90(&D_801D1810, g_cDb->unk70, 12, D_801E98E4);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 33) {
            D_801D181C--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 40) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B075C(void) {
    // pad0 and pad1 are unused; they only reproduce the original 0x98 stack frame.
    VECTOR pad0;
    MATRIX matrix;
    MATRIX pad1;
    MATRIX composed;
    Hari1000Data* effect;
    s16 fade;
    s16 limit;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    fade = 8;
    if (effect->AnimationFrame >= 32) {
        fade = 40 - effect->AnimationFrame;
    }
    RotMatrix(&effect->Velocity, &matrix);
    MulMatrix0(&D_801E98F4, &matrix, &matrix);
    D_801D182C.vy = effect->unk18;
    D_801D182C.vx = D_801D182C.vz = 0x3000;
    ScaleMatrix(&matrix, &D_801D182C);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    D_801D1820.frames = effect->DepthBias == 0 ? &D_801D14EC : &D_801D1674;
    D_801D1820.frameIndex = D_801D187C[effect->DepthBias][effect->Scale];
    D_801D1820.color.r = D_801D1820.color.g = D_801D1820.color.b = ((u32)fade << 16) >> 12;
    D_80163C74 = func_800D4D90(&D_801D1820, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        limit = 12;
        if (effect->DepthBias == 0) {
            limit = 20;
        }
        if (++effect->Scale == limit) {
            effect->Scale -= 4;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 40) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0958(void) {
    MATRIX composed;
    MATRIX matrix;
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D18B4, &matrix);
    ScaleMatrix(&matrix, &D_801D18BC);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    D_801D1890.color = D_801D18B0 * 16;
    D_801D1890.model = D_801D18A0[effect->AnimationFrame % 4];
    D_801E98E4 = func_800D29D4(&D_801D1890, g_cDb->unk70, 12, D_801E98E4);
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801D1884.color.r = D_801D1884.color.g = D_801D1884.color.b = (u8)D_801D18B0 * 16;
    D_801D1884.frameIndex = effect->AnimationFrame % 2;
    D_801E98E4 = func_800D4D90(&D_801D1884, g_cDb->unk70, 12, D_801E98E4);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 33) {
            D_801D18B0--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 40) {
            effect->StartFrame = -1;
        }
    }
}

extern s32 D_801D1340;
extern u16 D_801D18D4;
extern SVECTOR D_801D18D8;

void func_801B0B5C(void) {
    Hari1000Data* effect;
    MATRIX rotMatrix;
    MATRIX combined;
    VECTOR scale;
    u16* frameSlot;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801D18D8, &rotMatrix);
    MulMatrix0(&D_801E98F4, &rotMatrix, &rotMatrix);
    scale.vz = 0x4000;
    scale.vy = 0x4000;
    scale.vx = (D_801E9914 << 0xC) / 2000;
    ScaleMatrix(&rotMatrix, &scale);
    rotMatrix.t[0] = effect->Pos.vx;
    rotMatrix.t[1] = effect->Pos.vy;
    rotMatrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotMatrix, &combined);
    SetRotMatrix(&combined);
    SetTransMatrix(&combined);
    frameSlot = &D_801D18D4;
    *frameSlot = effect->AnimationFrame;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == D_801D1340) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0CB4(void) {
    MATRIX matrix;
    SVECTOR move;
    SVECTOR rot;
    Hari1000Data* effect;
    Hari1000Data* child;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            for (i = 0; i < 20; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B075C)];
                child->Pos.vx = effect->Pos.vx;
                child->Pos.vy = effect->Pos.vy;
                child->Pos.vz = effect->Pos.vz;
                child->unk18 = D_801E9914 * 6144 / 2000;
                child->Velocity.vx = rand() % 400 - 200;
                child->Velocity.vy = rand() % 400 + 0x338;
                child->Velocity.vz = 0x400;
                child->Scale = rand() % 8;
                child->DepthBias = i % 2;
            }
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B5C)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0958)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0580)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = 0;
            child->Pos.vz = effect->Pos.vz;
            child->Velocity.vx = 0x400;
            child->Velocity.vy = ratan2(D_801E98EC.vx - effect->Pos.vx, D_801E98EC.vz - effect->Pos.vz);
            child->Velocity.vz = 0;
        }
        if (effect->AnimationFrame < 40) {
            for (i = 0; i < 10; i++) {
                if ((D_801E98E8 >> i) & 1) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B04C8)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &child->Pos);
                    move.vx = 0;
                    move.vy = 0;
                    move.vz = rand() % 400 + 400;
                    rot.vx = rand() % 4096;
                    rot.vy = rand() % 4096;
                    rot.vz = 0;
                    RotMatrix(&rot, &matrix);
                    ApplyMatrixSV(&matrix, &move, &move);
                    child->Pos.vx += move.vx;
                    child->Pos.vy += move.vy;
                    child->Pos.vz += move.vz;
                    child->DepthBias = 1;
                }
            }
        }
        if (effect->AnimationFrame == 40) {
            for (i = 0; i < 10; i++) {
                if ((D_801E98E8 >> i) & 1) {
                    BattleSpawnFloatingIconAtPart(i, 0x3A, 0x1000);
                    func_800D5774(i);
                }
            }
            func_800BBA84(0x95, -1, 0x40);
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 50) {
            BattleFixedPointRampUpdateInit(0, 20);
            effect->StartFrame = -1;
        }
    }
}

void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* m);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B1324[];

void func_801B1190(s32 targetMask, s32 callbackArg) {
    SVECTOR delta;
    Hari1000Data* slot;

    BattleEffectRegister(func_801B045C);
    BattleSetLoadTimToVram(D_801B1324, 0, 0, 0);
    D_801E98E8 = (s16)targetMask;
    slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0CB4)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &slot->Pos);
    func_801B0020((s16)targetMask, &D_801E98EC);
    delta.vx = (u16)D_801E98EC.vx - (u16)slot->Pos.vx;
    delta.vy = (u16)D_801E98EC.vy - (u16)slot->Pos.vy;
    delta.vz = (u16)D_801E98EC.vz - (u16)slot->Pos.vz;
    BattleMatrixFromDirection(&delta, &D_801E98F4);
    D_801E9914 = SquareRoot0((delta.vx * delta.vx) + (delta.vy * delta.vy) + (delta.vz * delta.vz));
    func_800BBA84(0x131, callbackArg, 0);
    D_800F5B72 = 0;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    BattleFixedPointRampUpdateInit(0xC00, 0xA);
}
