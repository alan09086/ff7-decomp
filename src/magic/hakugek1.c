//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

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
extern u8 D_801D2A80[2][0xC000];
extern void* D_801EAA80;
extern Hari1000Data g_BattleEffectSlots[];
extern u_long D_801B12FC[];
extern u16 D_801D2A38[2];
extern s32 D_801D296C;
extern CVECTOR D_801D2A40;
extern u16 D_801D2A44[2];
extern SpriteAnim* D_801D2A48[];
extern void* D_80163C74;
extern ModelRenderDesc D_801D2A64;
extern s32 D_801D139C[];
extern s32 D_801D1708[];
extern s32 D_801D1B14[];
extern s32 D_801D20E4[];
extern u16 D_801D2A74[];

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR SourcePos;
    SVECTOR Pos;
    char pad14[8];
    s16 TargetIndex;
    s16 CallbackArg;
} Hakugek1TargetData; // size:0x20

void func_800BBA84(u16 sound, s32 callbackArg, s32 flags);
void func_801B0D84(void);

void func_801B1290(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B1290(targetMask, callbackArg); }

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
    D_801EAA80 = D_801D2A80[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B04C8(void) {
    MATRIX matrix;
    MATRIX rotation;
    s32 flag;
    Hari1000Data* effect;
    SpriteRenderDesc* desc;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 3; i++) {
        matrix.m[i][0] = matrix.m[i][1] = matrix.m[i][2] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x3000;
    MulMatrix(&matrix, &g_BattleWorldView.m);
    RotMatrixYXZ(&effect->Velocity, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D2A38[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D2A38 - 8);
    D_801EAA80 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EAA80);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D296C) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B062C(void) {
    MATRIX rotation;
    MATRIX matrix;
    SVECTOR rot;
    s32 flag;
    Hari1000Data* effect;
    SpriteRenderDesc* desc;
    s16 brightness;
    s16 frame;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    brightness = 8;
    if (effect->AnimationFrame >= 12) {
        brightness = 20 - effect->AnimationFrame;
    }
    rot.vx = rot.vy = 0;
    rot.vz = effect->Scale;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x2000;
    RotMatrixYXZ(&rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D2A44[0] = effect->DepthBias % 3;
    frame = effect->DepthBias / 3;
    desc = (SpriteRenderDesc*)((u8*)D_801D2A44 - 8);
    desc->frames = D_801D2A48[frame];
    D_801D2A40.r = D_801D2A40.g = D_801D2A40.b = brightness << 4;
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Velocity.vy += 20;
        effect->Scale += 0x200;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

extern s16 D_801D2A5E;

void func_801B0878(void) {
    SVECTOR rot;
    MATRIX rotMatrix;
    MATRIX worldMatrix;
    VECTOR scale;
    Hari1000Data* effect;
    ModelRenderDesc* desc;
    s16* frameSlot;
    s16 nextFrame;

    rot.vz = 0;
    rot.vx = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vy = effect->Scale;
    RotMatrixYXZ(&rot, &rotMatrix);
    scale.vy = 0x1000;
    scale.vz = effect->unk18;
    scale.vx = scale.vz;
    ScaleMatrix(&rotMatrix, &scale);
    rotMatrix.t[0] = effect->Pos.vx;
    rotMatrix.t[1] = effect->Pos.vy;
    rotMatrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView, &rotMatrix, &worldMatrix);
    SetRotMatrix(&worldMatrix);
    SetTransMatrix(&worldMatrix);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801D2A5E;
    *frameSlot = effect->AnimationFrame * 0xC8;
    desc = (ModelRenderDesc*)((u8*)frameSlot - 0xA);
    D_801EAA80 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801EAA80);
    if (D_80062D98 == 0) {
        effect->unk18 = (u16)effect->unk18 + 0x200;
        effect->Scale = (u16)effect->Scale + 0x80;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B09F0(void) {
    SVECTOR rot;
    MATRIX matrix;
    MATRIX composed;
    VECTOR scale;
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vz = 0;
    rot.vx = 0;
    rot.vy = effect->AnimationFrame * 64;
    RotMatrixYXZ(&rot, &matrix);
    scale.vx = scale.vy = scale.vz = effect->AnimationFrame * 240 + 0x600;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = 0;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    SetFarColor(0, 0, 0);
    D_801D2A64.flags = MODEL_NO_CULL | MODEL_SEMI_TRANS;
    D_801D2A64.model = D_801D139C;
    D_801D2A64.color = 0x80 - effect->AnimationFrame * 6;
    D_801EAA80 = func_800D29D4(&D_801D2A64, g_cDb->unk70, 12, D_801EAA80);
    RotMatrixYXZ(&rot, &matrix);
    scale.vx = scale.vy = scale.vz = effect->AnimationFrame * 320 + 0x800;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = 0;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    D_801D2A64.flags = MODEL_NO_CULL | MODEL_SEMI_TRANS;
    D_801D2A64.model = D_801D1B14;
    D_801D2A64.color = 0x80 - effect->AnimationFrame * 6;
    D_801EAA80 = func_800D29D4(&D_801D2A64, g_cDb->unk70, 12, D_801EAA80);
    RotMatrixYXZ(&rot, &matrix);
    scale.vx = scale.vy = scale.vz = effect->AnimationFrame * 240 + 0x600;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = 0;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    D_801D2A64.flags = MODEL_DEPTH_CUE | MODEL_NO_CULL | MODEL_SEMI_TRANS;
    D_801D2A64.model = D_801D1708;
    D_801D2A64.color = effect->AnimationFrame * 48 + 0xC00;
    D_801EAA80 = func_800D29D4(&D_801D2A64, g_cDb->unk70, 12, D_801EAA80);
    D_801D2A64.flags = MODEL_DEPTH_CUE | MODEL_NO_CULL | MODEL_SEMI_TRANS;
    D_801D2A64.model = D_801D20E4;
    D_801D2A64.color = effect->AnimationFrame * 96;
    D_801EAA80 = func_800D29D4(&D_801D2A64, g_cDb->unk70, 12, D_801EAA80);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0D84(void) {
    SVECTOR pos;
    s32 pad[10]; // The original stack frame reserves ten unused words.
    Hari1000Data* effect;
    Hari1000Data* child;
    s32 ang;
    s16 i;
    s16 j;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            ang = ratan2(effect->Velocity.vx - effect->Pos.vx, effect->Velocity.vz - effect->Pos.vz);
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B04C8)];
            BattleGetPartPosition(effect->unk1E, g_BattleModels[effect->unk1E].boneIndices[11], &child->Pos);
            child->Velocity.vx = 0;
            child->Velocity.vy = ang + 0x400;
            child->Velocity.vz = -0x200;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B04C8)];
            BattleGetPartPosition(effect->unk1E, g_BattleModels[effect->unk1E].boneIndices[12], &child->Pos);
            child->Velocity.vx = 0;
            child->Velocity.vy = ang + 0x400;
            child->Velocity.vz = -0x200;
        }
        if (effect->AnimationFrame == 20) {
            for (i = 0; i < 2; i++) {
                pos.vx = effect->Velocity.vx + (rcos((i << 16 >> 5) + 0x200) * 800 >> 12);
                pos.vy = effect->Velocity.vy;
                pos.vz = effect->Velocity.vz + (rsin((i << 16 >> 5) + 0x200) * 800 >> 12);
                for (j = 0; j < 24; j++) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B062C)];
                    child->Pos.vx = pos.vx + rand() % 400 - 200;
                    child->Pos.vz = pos.vz + rand() % 400 - 200;
                    child->Pos.vy = 0;
                    func_801B01CC(-300, 50, &child->Velocity);
                    child->DepthBias = rand() % 9;
                }
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B09F0)];
                child->Pos.vx = pos.vx;
                child->Pos.vy = 0;
                child->Pos.vz = pos.vz;
                for (j = 0; j < 5; j++) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0878)];
                    child->Pos.vx = pos.vx;
                    child->Pos.vy = pos.vy;
                    child->Pos.vz = pos.vz;
                    child->Pos.vy = (j - 4) * 80;
                    child->unk18 = D_801D2A74[j];
                    child->Velocity.vy = (j - 4) * 10;
                    child->Scale = rand() % 4096;
                }
            }
            func_800BBA84(0xFA, effect->FrameIndex, 0);
        }
        if (effect->AnimationFrame == 35) {
            func_800D5774(effect->FrameIndex);
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 45) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B11B4(s32 target, s32 callbackArg) {
    Hakugek1TargetData* effect;

    effect = (Hakugek1TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0D84)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
    effect->CallbackArg = callbackArg;
    func_800BBA84(0x14, callbackArg, 0);
}

void func_801B1290(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B045C);
    BattleSetLoadTimToVram(D_801B12FC, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B11B4);
}
