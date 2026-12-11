//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

extern VECTOR D_801D5D70;
extern ModelRenderDesc D_801D5D80;
extern void* D_801D5DA8[];
extern s32 D_801D5A24;
extern s16 D_801D5D98[1];
extern s16 D_801D5DA4;

extern u_long D_801B0DD8[];
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0C9C(s32 target, s32 callbackArg);
void func_801B0878(void);
void func_801B0264(void);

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
extern u8 D_801D5DD4[2][0xC000];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData; // size:0x20
extern void* D_801EDDD4;
extern s32 D_801D5C94;
extern u16 D_801D5D60[2];
extern JinraiData g_BattleEffectSlots[];

void func_801B0D5C(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0D5C(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EDDD4 = D_801D5DD4[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801D5D60[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D5D60 - 8);
    D_801EDDD4 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EDDD4);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D5C94) {
            effect->StartFrame = -1;
        }
    }
}

void BattleAddDrawModePrim(u_long* ot, u16 tpage);
extern s32 D_801D5B0C;
extern u16 D_801D5D6C;

void func_801B0144(void) {
    JinraiData* effect;
    MATRIX* matrix;
    u16* frameSlot;
    s32 depth;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = BattleSetBillboardMatrix(&effect->SourcePos, 0x4000, 0);
    frameSlot = &D_801D5D6C;
    *frameSlot = (u16)effect->AnimationFrame;
    depth = matrix->t[2];
    if (depth > 0) {
        BattleAddDrawModePrim((u_long*)OT_LINK(g_cDb->unk70[depth >> 4]), 0x20);
        D_801EDDD4 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801EDDD4);
    }
    if (D_80062D98 == 0) {
        effect->SourcePos.vx = (u16)effect->SourcePos.vx + (u16)effect->Pos.vx;
        effect->SourcePos.vy = (u16)effect->SourcePos.vy + (u16)effect->Pos.vy;
        effect->SourcePos.vz = (u16)effect->SourcePos.vz + (u16)effect->Pos.vz;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == D_801D5B0C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0264(void) {
    MATRIX rotation;
    MATRIX world;
    SVECTOR angles;
    SVECTOR pos;
    SVECTOR trail;
    SVECTOR step;
    s32 flag;
    s32 p;
    TILE_1* tile;
    Hari1000Data* effect;
    s16 i;
    s16 frame;
    s32 depth;
    s16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    angles.vx = -0x400;
    angles.vy = -0x400;
    angles.vz = 0;
    RotMatrix(&angles, &rotation);
    RotMatrixY(effect->Scale, &rotation);
    ScaleMatrix(&rotation, &D_801D5D70);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    if (effect->AnimationFrame < 10) {
        frame = 0;
    } else if (effect->AnimationFrame < 19) {
        frame = effect->AnimationFrame - 10;
    } else {
        frame = 9;
    }
    D_801D5D80.model = D_801D5DA8[frame];
    SetFarColor(0, 0, 0);
    D_801EDDD4 = func_800D29D4(&D_801D5D80, g_cDb->unk70, 12, D_801EDDD4);
    angles.vy = effect->Scale;
    angles.vz = 0;
    angles.vx = 0;
    pos.vy = 0;
    pos.vx = 0;
    pos.vz = -100;
    RotMatrixYXZ(&angles, &rotation);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    SetRotMatrix(&rotation);
    SetTransMatrix(&rotation);
    RotTransSV(&pos, &pos, &flag);
    BattleSetBillboardMatrix(&pos, 0x2000, 0);
    D_801D5D98[0] = effect->AnimationFrame % D_801D5A24;
    D_801EDDD4 = func_800D4D90((SpriteRenderDesc*)((u8*)D_801D5D98 - 8), g_cDb->unk70, 12, D_801EDDD4);
    if (effect->AnimationFrame >= 20) {
        trail.vx = pos.vx;
        trail.vy = pos.vy;
        trail.vz = pos.vz;
        step.vx = (-rsin(effect->Scale) * ((s16)(effect->AnimationFrame % 2) * 100 + 100)) >> 12;
        step.vz = (-rcos(effect->Scale) * ((s16)(effect->AnimationFrame % 2) * 100 + 100)) >> 12;
        frameSlot = &D_801D5DA4;
        for (i = 0; i < 12; i++) {
            BattleSetBillboardMatrix(&trail, 0x2000, 0);
            *frameSlot = i >> 1;
            D_801EDDD4 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 12, D_801EDDD4);
            trail.vx += step.vx;
            trail.vz += step.vz;
        }
    }
    if (D_80062D98 == 0) {
        SetRotMatrix(&g_BattleWorldView.m);
        SetTransMatrix(&g_BattleWorldView.m);
        for (i = 0; i < 10; i++) {
            trail.vx = pos.vx + rand() % 400 - 200;
            trail.vy = pos.vy + rand() % 400 - 200;
            trail.vz = pos.vz + rand() % 400 - 200;
            tile = D_801EDDD4;
            SetTile1(tile);
            tile->code = 0x6A;
            depth = RotTransPers(&trail, (s32*)&tile->x0, &p, &flag);
            if (depth > 0) {
                tile->r0 = 0x80;
                tile->g0 = 0x40;
                tile->b0 = 0x20;
                AddPrim(&g_cDb->unk70[depth >> 2], tile);
                D_801EDDD4 = tile + 1;
            }
        }
        if (effect->AnimationFrame < 20) {
            effect->Pos.vx += effect->Velocity.vx >> 3;
            effect->Pos.vy += (effect->Velocity.vy >> 3) + effect->Rotation;
            effect->Pos.vz += effect->Velocity.vz >> 3;
            effect->Rotation--;
        }
        if (effect->AnimationFrame >= 20) {
            effect->Pos.vx += effect->Velocity.vx;
            effect->Pos.vy += effect->Velocity.vy - 10;
            effect->Pos.vz += effect->Velocity.vz;
        }
        if (++effect->AnimationFrame == 33) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0878(void) {
    Hari1000TargetData* effect;
    Hari1000Data* child;
    char pad[8]; // Original stack reservation.
    SVECTOR velocity;
    SVECTOR rotation;
    MATRIX matrix;
    s32 flag;
    s16 angle;
    s16 i;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (!D_80062D98) {
        if (effect->AnimationFrame == 0) {
            child = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0264)];
            child->Pos.vx = effect->SourcePos.vx;
            child->Pos.vy = effect->SourcePos.vy;
            child->Pos.vz = effect->SourcePos.vz;
            child->Scale = ratan2(effect->Pos.vx - effect->SourcePos.vx, effect->Pos.vz - effect->SourcePos.vz);
            child->Velocity.vx = (effect->Pos.vx - effect->SourcePos.vx) / 15;
            child->Velocity.vy = (effect->Pos.vy - effect->SourcePos.vy) / 15;
            child->Velocity.vz = (effect->Pos.vz - effect->SourcePos.vz) / 15;
            child->Rotation = 20;
        }
        if (effect->AnimationFrame == 35) {
            for (i = 0; i < 16; i++) {
                child = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0144)];
                child->Pos.vx = effect->Pos.vx;
                child->Pos.vy = effect->Pos.vy;
                child->Pos.vz = effect->Pos.vz;
                angle = rand() % 4096;
                velocity.vx = (u32)(rcos(angle) * 15) >> 10;
                velocity.vy = (u32)(rsin(angle) * 15) >> 10;
                velocity.vz = 0;
                rotation.vz = 0;
                rotation.vx = 0;
                rotation.vy = i << 8;
                RotMatrixYXZ(&rotation, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&velocity, &child->Velocity, &flag);
                child->unk18 = rand() % 4096;
            }
            func_800D5774(effect->TargetIndex);
            func_800BBA84(0xFA, effect->TargetIndex, 0x40);
        }
        if (effect->AnimationFrame == 33) {
            for (i = 0; i < 3; i++) {
                child = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                BattleGetPartPosition(
                    effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &child->Pos);
                child->Pos.vx += rand() % 1000 - 500;
                child->Pos.vy += rand() % 1000 - 500;
                child->Pos.vz += rand() % 1000 - 500;
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 45) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0C9C(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0878)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B0D5C(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B0DD8, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0C9C);
    func_800BBA84(0x82, callbackArg, 0x40);
}
