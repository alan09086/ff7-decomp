//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern VECTOR D_801C99AC;
extern ModelRenderDesc D_801C99BC;
extern s32 D_801C9734;
extern u16 D_801C99D4[2];
extern u16 D_801C99E0[2];
s32 rand();
void func_801B0148(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData; // size:0x20
void func_801B0704(void);

extern u_long D_801B0B2C[];
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B09F0(s32 target, s32 callbackArg);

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
extern u8 D_801C99E8[2][0xC000];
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
    /* 0x04 */ char pad04[0x1C];
} ScopeData;
extern s32 D_801C981C;
extern u16 D_801C99A8[2];
extern void* D_801E19E8;
extern ScopeData g_BattleEffectSlots[];

void func_801B0AB0(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0AB0(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E19E8 = D_801C99E8[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801C99A8[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801C99A8 - 8);
    D_801E19E8 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E19E8);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801C981C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0148(void) {
    MATRIX rotation;
    MATRIX matrix;
    SVECTOR angles;
    SVECTOR origin;
    SVECTOR pos;
    SVECTOR velocity;
    s32 flag;
    s32 p;
    Hari1000Data* effect;
    TILE_1* tile;
    s16 i;
    s32 depth;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    angles.vy = angles.vx = -0x400;
    angles.vz = 0;
    RotMatrix(&angles, &rotation);
    RotMatrixY(effect->Scale, &rotation);
    ScaleMatrix(&rotation, &D_801C99AC);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    D_801E19E8 = func_800D29D4(&D_801C99BC, g_cDb->unk70, 12, D_801E19E8);
    angles.vy = effect->Scale;
    angles.vx = angles.vz = 0;
    origin.vx = origin.vy = 0;
    origin.vz = -100;
    RotMatrixYXZ(&angles, &rotation);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    SetRotMatrix(&rotation);
    SetTransMatrix(&rotation);
    RotTransSV(&origin, &origin, &flag);
    BattleSetBillboardMatrix(&origin, 0x2000, 0);
    D_801C99D4[0] = effect->AnimationFrame % D_801C9734;
    D_801E19E8 = func_800D4D90((SpriteRenderDesc*)((u8*)D_801C99D4 - 8), g_cDb->unk70, 12, D_801E19E8);
    if (effect->AnimationFrame >= 6) {
        pos.vx = origin.vx;
        pos.vy = origin.vy;
        pos.vz = origin.vz;
        i = 0;
        velocity.vx = (-rsin(effect->Scale) * ((s16)(effect->AnimationFrame % 2) * 80 + 80)) >> 12;
        velocity.vz = (-rcos(effect->Scale) * ((s16)(effect->AnimationFrame % 2) * 80 + 80)) >> 12;
        for (; i < 12; i++) {
            BattleSetBillboardMatrix(&pos, 0x2000, 0);
            D_801C99E0[0] = i >> 1;
            D_801E19E8 = func_800D4D90((SpriteRenderDesc*)((u8*)D_801C99E0 - 8), g_cDb->unk70, 12, D_801E19E8);
            pos.vx += velocity.vx;
            pos.vz += velocity.vz;
        }
    }
    if (D_80062D98 == 0) {
        SetRotMatrix(&g_BattleWorldView.m);
        SetTransMatrix(&g_BattleWorldView.m);
        for (i = 0; i < 10; i++) {
            pos.vx = origin.vx + rand() % 400 - 200;
            pos.vy = origin.vy + rand() % 400 - 200;
            pos.vz = origin.vz + rand() % 400 - 200;
            tile = D_801E19E8;
            SetTile1(tile);
            tile->code = 0x6A;
            depth = RotTransPers(&pos, (long*)&tile->x0, &p, &flag);
            if (depth > 0) {
                tile->r0 = 0x80;
                tile->g0 = 0x40;
                tile->b0 = 0x20;
                AddPrim(&g_cDb->unk70[depth >> 2], tile);
                D_801E19E8 = tile + 1;
            }
        }
        if (effect->AnimationFrame < 6) {
            effect->Pos.vx += effect->Velocity.vx >> 2;
            effect->Pos.vy += (effect->Velocity.vy >> 2) + effect->Rotation;
            effect->Pos.vz += effect->Velocity.vz >> 2;
            effect->Rotation -= 5;
        }
        if (effect->AnimationFrame >= 6) {
            effect->Pos.vx += effect->Velocity.vx;
            effect->Pos.vy += effect->Velocity.vy - 10;
            effect->Pos.vz += effect->Velocity.vz;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0704(void) {
    s32 unused[14]; // 56 bytes of unused stack space in the original
    Hari1000TargetData* effect;
    Hari1000Data* spawn;
    s16 i;
    s16 frame;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            spawn = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0148)];
            spawn->Pos.vx = effect->SourcePos.vx;
            spawn->Pos.vy = effect->SourcePos.vy;
            spawn->Pos.vz = effect->SourcePos.vz;
            spawn->Scale = ratan2(effect->Pos.vx - effect->SourcePos.vx, effect->Pos.vz - effect->SourcePos.vz);
            spawn->Velocity.vx = (effect->Pos.vx - effect->SourcePos.vx) / 15;
            spawn->Velocity.vy = (effect->Pos.vy - effect->SourcePos.vy) / 15;
            spawn->Velocity.vz = (effect->Pos.vz - effect->SourcePos.vz) / 15;
            spawn->Rotation = 50;
        }
        if (effect->AnimationFrame == 20) {
            func_800D5774(effect->TargetIndex);
        }
        if ((u32)((u16)effect->AnimationFrame - 21) < 3) {
            for (i = 0; i < 2; i++) {
                spawn = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                BattleGetPartPosition(
                    effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &spawn->Pos);
                spawn->Pos.vx = (s16)(spawn->Pos.vx - 500) + (rand() % 1000);
                spawn->Pos.vy = (s16)(spawn->Pos.vy - 500) + (rand() % 1000);
                spawn->Pos.vz = (s16)(spawn->Pos.vz - 500) + (rand() % 1000);
            }
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 40) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B09F0(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0704)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B0AB0(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B0B2C, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B09F0);
    func_800BBA84(0x82, callbackArg, 0x40);
}
