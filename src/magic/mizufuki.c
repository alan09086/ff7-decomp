//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ char pad14[0xC];
} BoostSpriteData;
extern s32 D_801D1914;
extern u16 D_801D1D38[2];
extern SpriteAnim* D_801D1D3C[];
extern u16 D_801D1D58[2];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern s32 D_801D1724;
extern u16 D_801D1D4C[2];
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
extern u8 D_801D1DAC[2][0xC000];
extern void* D_801E9DAC;
extern Hari1000Data g_BattleEffectSlots[];
extern CVECTOR D_800F5B70;
extern u_long D_801B149C[];

extern VECTOR D_801D1D7C;
extern ModelRenderDesc D_801D1D8C;
extern u16 D_801D1D9C;
void func_801B05E0(void);

extern SpriteRenderDesc D_801D1DA0;
extern s16 D_801E9DB0;
extern s16 D_801E9DB4;

void func_801B0E40(void);
void func_801B124C(s32 target, s32 callbackArg);
void func_801B140C(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B140C(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E9DAC = D_801D1DAC[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x3000, 0);
    D_801D1D38[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D1D38 - 8);
    desc->frames = D_801D1D3C[effect->Rotation];
    D_801E9DAC = func_800D4D90(desc, g_cDb->unk70, 12, D_801E9DAC);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D1D3C[effect->Rotation]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B017C(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801D1D4C[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D1D4C - 8);
    D_801E9DAC = func_800D4D90(desc, g_cDb->unk70, 12, D_801E9DAC);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D1724) {
            effect->StartFrame = -1;
        }
    }
}

extern TILE_1* D_80163C74;
extern s16 g_BattleDetachedCursor;
extern BoostSpriteData g_BattleDetachedSlots[];

void func_801B0234(void) {
    BoostSpriteData* slot;
    TILE_1* tile;
    s32 depth;
    long interp;
    long flag;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    tile = D_80163C74;
    SetTile1(tile);
    depth = RotTransPers(&slot->Pos, (long*)&tile->x0, &interp, &flag);
    if (depth > 0) {
        tile->b0 = 0x80;
        tile->g0 = 0x80;
        tile->r0 = 0x80;
        AddPrim(&g_cDb->unk70[depth >> 2], tile);
        D_80163C74 = tile + 1;
    }
    if (D_80062D98 == 0) {
        slot->Pos.vx += slot->Velocity.vx;
        slot->Pos.vy += slot->Velocity.vy;
        slot->Pos.vz += slot->Velocity.vz;
        slot->Velocity.vx -= slot->Velocity.vx / 4;
        slot->Velocity.vy -= slot->Velocity.vy / 4;
        slot->Velocity.vz -= slot->Velocity.vz / 4;
        slot->AnimationFrame++;
        if (slot->AnimationFrame == 0xA) {
            slot->StartFrame = -1;
        }
    }
}

static void func_801B03B0(void) {
    BoostSpriteData* effect;
    SpriteRenderDesc* desc;

    effect = (BoostSpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801D1D58[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D1D58 - 8);
    D_801E9DAC = func_800D4D90(desc, g_cDb->unk70, 12, D_801E9DAC);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D1914) {
            effect->StartFrame = -1;
        }
    }
}

extern SpriteRenderDesc D_801D1D5C;
extern SpriteAnim* D_801D1D68[];

void func_801B0498(void) {
    SVECTOR pos;
    Hari1000Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    pos.vx = effect->Pos.vx + ((rsin(effect->Scale) * effect->DepthBias) >> 12);
    pos.vz = effect->Pos.vz + ((rcos(effect->Scale) * effect->DepthBias) >> 12);
    pos.vy = effect->Pos.vy;
    BattleSetBillboardMatrix(&pos, 0x1000, 0);
    D_801D1D5C.frames = D_801D1D68[effect->Rotation];
    D_801E9DAC = func_800D4D90(&D_801D1D5C, g_cDb->unk70, 12, D_801E9DAC);
    if (D_80062D98 == 0) {
        effect->Pos.vy -= 0xC8;
        effect->Scale += 0x100;
        effect->DepthBias += 0x64;
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x10) {
            effect->StartFrame = -1;
        }
    }
}

extern CVECTOR D_801D1D74;

void func_801B05E0(void) {
    s16 level;
    u8 fade;
    Hari1000Data* effect;
    s16 nextFrame;
    CVECTOR* color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    level = effect->AnimationFrame < 0xC ? 8 : 0x14 - effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, 0x800, 0);
    color = &D_801D1D74;
    fade = level << 4;
    D_801D1D74.b = fade;
    D_801D1D74.g = fade;
    color->r = fade;
    D_801E9DAC = func_800D4D90((SpriteRenderDesc*)((u8*)color - 4), g_cDb->unk70, 12, D_801E9DAC);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Velocity.vy += 0xA;
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0708(void) {
    SVECTOR rotation;
    MATRIX composed;
    MATRIX matrix;
    Hari1000Data* effect;
    Hari1000Data* child;
    s16 i;
    s16 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = rotation.vz = 0;
    rotation.vy = (u16)effect->AnimationFrame * 64;
    RotMatrixYXZ(&rotation, &matrix);
    ScaleMatrix(&matrix, &D_801D1D7C);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy + 400;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    D_801D1D8C.color = D_801D1D9C * 8;
    D_801E9DAC = func_800D29D4(&D_801D1D8C, g_cDb->unk70, 12, D_801E9DAC);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 37) {
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B03B0)];
                child->Pos.vx = effect->Pos.vx;
                child->Pos.vy = effect->Pos.vy;
                child->Pos.vz = effect->Pos.vz;
                child->Velocity.vx = ((u32)rsin(effect->AnimationFrame * 192 + i * 2048) * 35) >> 11;
                child->Velocity.vz = ((u32)rcos(effect->AnimationFrame * 192 + i * 2048) * 35) >> 11;
                child->Velocity.vy = -180;
            }
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0498)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child->Scale = rand() % 4096;
            child->DepthBias = 0;
            child->Rotation = rand() % 2;
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B05E0)];
                child->Pos.vx = effect->Pos.vx;
                child->Pos.vy = effect->Pos.vy;
                child->Pos.vz = effect->Pos.vz;
                angle = rand() % 4096;
                child->Velocity.vx = ((u32)rsin(angle) * 15) >> 9;
                child->Velocity.vz = ((u32)rcos(angle) * 15) >> 9;
                child->Velocity.vy = -100 - rand() % 100;
            }
        }
        if (effect->AnimationFrame < 16) {
            D_801D1D9C++;
        }
        if (effect->AnimationFrame >= 30) {
            D_801D1D9C--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 45) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0AE8(void) {
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX matrix;
    Hari1000Data* effect;
    Hari1000Data* child;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, (s16)(effect->Rotation * 200 + 0x1000), 0);
    D_801E9DAC = func_800D4D90(&D_801D1DA0, g_cDb->unk70, 12, D_801E9DAC);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Scale += 0x80;
        if (effect->AnimationFrame == D_801E9DB0) {
            if (effect->FrameIndex == 0) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                BattleGetPartPosition(D_801E9DB4, g_BattleModels[D_801E9DB4].boneIndices[0], &child->Pos);
                child->Pos.vx += rand() % 800 - 400;
                child->Pos.vy += rand() % 800 - 400;
                child->Pos.vz += rand() % 800 - 400;
                child->Rotation = 0;
                for (i = 0; i < 10; i++) {
                    child = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B0234)];
                    BattleGetPartPosition(D_801E9DB4, g_BattleModels[D_801E9DB4].boneIndices[0], &child->Pos);
                    offset.vx = 0;
                    offset.vy = 0;
                    offset.vz = rand() % 100 + 250;
                    rotation.vx = rand();
                    rotation.vy = rand();
                    rotation.vz = 0;
                    RotMatrix(&rotation, &matrix);
                    ApplyMatrixSV(&matrix, &offset, &child->Velocity);
                }
            }
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0E40(void) {
    char pad[0x10]; // The original stack frame reserves 16 unused bytes.
    Hari1000Data* effect;
    Hari1000Data* child;
    s16 i;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B017C)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
        }
        if (effect->AnimationFrame < 5) {
            for (i = 0; i < 8; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0AE8)];
                child->Pos.vx = effect->Pos.vx;
                child->Pos.vy = effect->Pos.vy;
                child->Pos.vz = effect->Pos.vz;
                child->Pos.vx += effect->Velocity.vx * (7 - i) / 8;
                child->Pos.vy += effect->Velocity.vy * (7 - i) / 8;
                child->Pos.vz += effect->Velocity.vz * (7 - i) / 8;
                child->Velocity.vx = effect->Velocity.vx;
                child->Velocity.vy = effect->Velocity.vy;
                child->Velocity.vz = effect->Velocity.vz;
                child->Rotation = (5 - effect->AnimationFrame) * 8 - i;
                child->Scale = rand() % 4096;
                child->unk18 = rand() % 2;
                child->DepthBias = child->Rotation * 20 + rand() % 200;
                child->FrameIndex = i;
            }
        }
        if (effect->AnimationFrame == 55) {
            func_800D5774(effect->FrameIndex);
        }
        i = effect->AnimationFrame;
        if ((u32)((u16)i - 10) < 9) {
            angle = (i << 9) - 0x1800;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
            BattleGetPartPosition(effect->FrameIndex, g_BattleModels[effect->FrameIndex].boneIndices[0], &child->Pos);
            child->Pos.vx += (rcos((s16)angle) * 600) >> 12;
            child->Pos.vy += (rsin((s16)angle) * 600) >> 12;
            child->Rotation = 1;
        }
        if (effect->AnimationFrame == 15) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0708)];
            BattleGetPartPosition(effect->FrameIndex, g_BattleModels[effect->FrameIndex].boneIndices[0], &child->Pos);
            child->Pos.vy = 0;
            func_800BBA84(446, effect->FrameIndex, 0);
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 70) {
            BattleFixedPointRampUpdateInit(0, 10);
            effect->StartFrame = -1;
        }
    }
}

void func_801B124C(s32 target, s32 callbackArg) {
    VECTOR dir;
    VECTOR delta;
    SVECTOR targetPos;
    Hari1000Data* effect;
    s32 speedZ;
    s16 frameIndex;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0E40)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->Pos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &targetPos);
    delta.vx = targetPos.vx - effect->Pos.vx;
    delta.vy = targetPos.vy - effect->Pos.vy;
    delta.vz = targetPos.vz - effect->Pos.vz;
    VectorNormal(&delta, &dir);
    effect->Velocity.vx = (s16)((u32)(dir.vx * 0x7D) >> 9);
    effect->Velocity.vy = (s16)((u32)(dir.vy * 0x7D) >> 9);
    speedZ = (s32)(dir.vz * 0x3E8) >> 0xC;
    effect->Velocity.vz = (s16)speedZ;
    D_801E9DB0 = (s16)speedZ != 0 ? delta.vz / (s16)speedZ : 1;
    frameIndex = target;
    D_801E9DB4 = frameIndex;
    effect->FrameIndex = frameIndex;
}

void func_801B140C(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B149C, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B124C);
    D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
    BattleFixedPointRampUpdateInit(0xC00, 10);
}
