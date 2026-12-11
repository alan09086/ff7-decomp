//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

extern u_long D_801B0B54[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData; // size:0x20
void func_801B04E4(void);
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 Scale;
    /* 0x1A */ s16 FrameIndex;
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} ScopeData;
extern ModelRenderDesc D_801C2878;
extern s32 D_801C288C[3];
extern SVECTOR D_801C2898;
extern s16 D_801C28A0;
extern u8 D_801C28A4[2][0xC000];
extern void* D_801DA8A4;
extern ScopeData g_BattleEffectSlots[];

void func_801B0AD8(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0AD8(targetMask, callbackArg); }

static void func_801B0020(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801DA8A4 = D_801C28A4[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

// The tail of the sprite descriptor at 0x801C2864, after its frames pointer.
typedef struct {
    CVECTOR color;
    u16 frameIndex;
    s16 clutBias;
} SpriteRenderState;
extern SpriteRenderState D_801C2868;
extern SpriteAnim* D_801C2870[2];

void func_801B008C(void) {
    ScopeData* effect;
    SpriteRenderDesc* desc;
    u16* frameIndex;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->FrameIndex == 0 ? 0x1800 : 0x2000, 0);
    frameIndex = &D_801C2868.frameIndex;
    desc = (SpriteRenderDesc*)(frameIndex - 4);
    desc->frameIndex = effect->AnimationFrame;
    D_801C2868.color.r = D_801C2868.color.g = D_801C2868.color.b = 0x60;
    desc->frames = D_801C2870[effect->FrameIndex];
    D_801DA8A4 = func_800D4D90(desc, g_cDb->unk70, 12, D_801DA8A4);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801C2870[effect->FrameIndex]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B01A8(void) {
    ScopeData* effect;
    TILE_1* tile;
    s32 depth;
    long interp;
    long flag;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    tile = D_801DA8A4;
    SetTile1(tile);
    tile->code = 0x6A;
    depth = RotTransPers(&effect->Pos, (long*)&tile->x0, &interp, &flag);
    if (depth > 0) {
        tile->b0 = 0x80;
        tile->g0 = 0x80;
        tile->r0 = 0x80;
        AddPrim(&g_cDb->unk70[depth >> 2], tile);
        D_801DA8A4 = (u8*)(tile + 1);
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Velocity.vx -= effect->Velocity.vx / 4;
        effect->Velocity.vy -= effect->Velocity.vy / 4;
        effect->Velocity.vz -= effect->Velocity.vz / 4;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0xA) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B032C(void) {
    MATRIX rotation;
    MATRIX direction;
    MATRIX view;
    ScopeData* effect;
    s32* scaleY;

    effect = (ScopeData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleMatrixFromDirection(&effect->Velocity, &direction);
    RotMatrix(&D_801C2898, &rotation);
    MulMatrix0(&direction, &rotation, &rotation);
    scaleY = D_801C288C;
    *scaleY = effect->Scale * D_801C28A0 / 4;
    ScaleMatrix(&rotation, (VECTOR*)(scaleY - 1));
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    D_801DA8A4 = func_800D29D4(&D_801C2878, g_cDb->unk70, 12, D_801DA8A4);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 4) {
            D_801C28A0++;
        } else {
            scaleY[-1] -= 0x800;
            D_801C288C[1] -= 0x800;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 8) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B008C(void);

void func_801B04E4(void) {
    SVECTOR rotation;
    SVECTOR velocity;
    SVECTOR delta;
    MATRIX matrix;
    Hari1000TargetData* effect;
    ScopeData* particle;
    s16 i;
    s16 frame;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B032C)];
            particle->unk14 = ratan2(effect->Pos.vx - effect->SourcePos.vx, effect->Pos.vz - effect->SourcePos.vz);
            particle->Pos.vx = effect->SourcePos.vx;
            particle->Pos.vy = effect->SourcePos.vy;
            particle->Pos.vz = effect->SourcePos.vz;
            delta.vx = particle->Velocity.vx = effect->Pos.vx - effect->SourcePos.vx;
            delta.vy = particle->Velocity.vy = effect->Pos.vy - effect->SourcePos.vy;
            delta.vz = particle->Velocity.vz = effect->Pos.vz - effect->SourcePos.vz;
            particle->Scale =
                ((s16)SquareRoot0(delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz) << 12) / 2800;
        }
        if (effect->AnimationFrame == 10) {
            func_800D5774(effect->TargetIndex);
        }
        if ((u32)((u16)effect->AnimationFrame - 6) < 4) {
            for (i = 0; i < 2; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                BattleGetPartPosition(
                    effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &particle->Pos);
                particle->Pos.vx += rand() % 1200 - 600;
                particle->Pos.vy += rand() % 1200 - 600;
                particle->Pos.vz += rand() % 1200 - 600;
                particle->FrameIndex = 0;
            }
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
            BattleGetPartPosition(
                effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &particle->Pos);
            particle->Pos.vx += rand() % 600 - 300;
            particle->Pos.vy += rand() % 600 - 300;
            particle->Pos.vz += rand() % 600 - 300;
            particle->FrameIndex = 1;
            for (i = 0; i < 10; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B01A8)];
                BattleGetPartPosition(
                    effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &particle->Pos);
                velocity.vy = velocity.vx = 0;
                velocity.vz = rand() % 100 + 250;
                rotation.vx = rand();
                rotation.vy = rand();
                rotation.vz = 0;
                RotMatrix(&rotation, &matrix);
                ApplyMatrixSV(&matrix, &velocity, &particle->Velocity);
            }
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0A18(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B04E4)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B0AD8(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B0B54, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0A18);
    func_800BBA84(0xEB, callbackArg, 0);
}
