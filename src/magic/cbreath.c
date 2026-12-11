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
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData; // size:0x20
void func_801B0A00(void);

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
    /* 0x04 */ SVECTOR Origin;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Angle;
    /* 0x16 */ char pad16[4];
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ char pad1C[4];
} CbreathSprayData; // size:0x20

extern s16 D_801C1ADC;
void func_801B04C8(void);
extern s32 D_801C1914;
extern u16 D_801C1AA0[2];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 unk4; // inferred
    /* 0x06 */ s16 unk6; // inferred
    /* 0x08 */ s16 unk8; // inferred
    /* 0x0A */ char padA[2];
    /* 0x0C */ u16 unkC; // inferred
    /* 0x0E */ char padE[2];
    /* 0x10 */ u16 unk10;       // inferred
    /* 0x12 */ char pad12[0xE]; // maybe part of unk10[8]?
} ScopeData;                    // size = 0x20
extern u8 D_801C2120[2][0xC000];
extern void* D_801DA120;
extern ScopeData g_BattleEffectSlots[];
typedef struct {
    /* 0x00 */ s16 Active;
    /* 0x02 */ s16 Radius;
    /* 0x04 */ s16 Angle;
    /* 0x06 */ s16 AnimationFrame;
} SunaSprite; // size:0x08
extern SunaSprite D_801C1AE0[];
extern u_long D_801B18B0[];

static void func_801B0020(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801DA120 = D_801C2120[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1000, 0);
    D_801C1AA0[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801C1AA0 - 8);
    D_801DA120 = func_800D4D90(desc, g_cDb->unk70, 12, D_801DA120);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801C1914) {
            effect->StartFrame = -1;
        }
    }
}

static SunaSprite* func_801B0148(void) {
    s16 i;

    for (i = 0; i < 200; i++) {
        if (D_801C1AE0[i].Active == 0) {
            D_801C1AE0[i].Active = 1;
            D_801C1AE0[i].AnimationFrame = 0;
            return &D_801C1AE0[i];
        }
    }
    return NULL;
}

void func_801B01C8(CbreathSprayData* effect) {
    SVECTOR rotation;
    SVECTOR point;
    MATRIX matrix;
    long perspective;
    long flag;
    s16 i;
    s16 brightness;
    TILE_1* tile;
    s32 depth;

    rotation.vx = rotation.vz = 0;
    rotation.vy = effect->Angle;
    RotMatrixYXZ(&rotation, &matrix);
    for (i = 0; i < 200; i++) {
        if (D_801C1AE0[i].Active) {
            point.vx =
                (s32)((u32)((rcos(D_801C1AE0[i].Angle) * D_801C1AE0[i].Radius * D_801C1AE0[i].AnimationFrame) / 20)
                      << 8) >>
                20;
            point.vy =
                (s32)((u32)((rsin(D_801C1AE0[i].Angle) * D_801C1AE0[i].Radius * D_801C1AE0[i].AnimationFrame) / 20)
                      << 8) >>
                20;
            point.vz = 0;
            ApplyMatrixSV(&matrix, &point, &point);
            point.vx += (u16)effect->Origin.vx + (u16)effect->Velocity.vx * (u16)D_801C1AE0[i].AnimationFrame;
            point.vy += (u16)effect->Origin.vy + (u16)effect->Velocity.vy * (u16)D_801C1AE0[i].AnimationFrame;
            point.vz += (u16)effect->Origin.vz + (u16)effect->Velocity.vz * (u16)D_801C1AE0[i].AnimationFrame;
            SetRotMatrix(&g_BattleWorldView.m);
            SetTransMatrix(&g_BattleWorldView.m);
            tile = D_801DA120;
            SetTile1(tile);
            setcode(tile, 0x6A);
            depth = RotTransPers(&point, (long*)&tile->x0, &perspective, &flag);
            if (D_801C1AE0[i].AnimationFrame >= 17) {
                brightness = 25 - D_801C1AE0[i].AnimationFrame;
            } else {
                brightness = 8;
            }
            tile->r0 = (s32)((u32)brightness << 16) >> 12;
            tile->g0 = (s32)((u32)brightness << 16) >> 12;
            tile->b0 = (s32)((u32)brightness << 16) >> 12;
            AddPrim(&g_cDb->unk70[depth >> 2], tile);
            D_801DA120 = tile + 1;
        }
    }
}

void func_801B04C8(void) {
    CbreathSprayData* effect;
    SunaSprite* sprite;
    s16 i;
    s16 activeCount;
    s16 nextFrame;
    s16 spriteFrame;

    effect = (CbreathSprayData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B01C8(effect);
    if (D_80062D98 == 0) {
        if (effect->unk1A != 0) {
            effect->unk1A += 8;
        }
        if ((u16)effect->AnimationFrame - 1U < 0x13U) {
            for (i = 0; i < 8; i++) {
                sprite = func_801B0148();
                if (sprite != NULL) {
                    sprite->Radius = rand() % 0x200;
                    sprite->Angle = rand() & 0xFFF;
                }
            }
        }
        i = 0;
        activeCount = 0;
        for (; i < 200; i++) {
            if (D_801C1AE0[i].Active != 0) {
                D_801C1AE0[i].Angle -= 0x80;
                spriteFrame = ++D_801C1AE0[i].AnimationFrame;
                activeCount++;
                if (spriteFrame == 0x19) {
                    D_801C1AE0[i].Active = 0;
                }
            }
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0x15 && activeCount == 0) {
            effect->StartFrame = -1;
        }
    }
}

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Rot;
    /* 0x14 */ char pad14[4];
    /* 0x18 */ s16 Height;
    /* 0x1A */ s16 HeightStep;
    /* 0x1C */ char pad1C[4];
} CbreathData; // size:0x20

extern u16 D_801C1AA4;
// The vy and vz of a scale vector. Its vx is the 4 bytes before, at the end of D_801C1AA4.
extern s32 D_801C1AAC[1];
extern s32 D_801C1AB0;
// The colour, tpage and clut of a model descriptor. Its first 10 bytes end D_801C1AB0.
extern s16 D_801C1AC2[3];

void func_801B06A8(void) {
    MATRIX matrix;
    MATRIX view;
    CbreathData* effect;
    VECTOR* scale;
    ModelRenderDesc* desc;

    effect = (CbreathData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    effect->Rot.vx = -effect->AnimationFrame << 7;
    RotMatrixYXZ(&effect->Rot, &matrix);
    D_801C1AAC[0] = effect->Height;
    scale = (VECTOR*)((u8*)D_801C1AAC - 4);
    scale->vx = D_801C1AB0 = 0x1A00;
    ScaleMatrix(&matrix, scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    D_801C1AC2[0] = D_801C1AA4 << 4;
    desc = (ModelRenderDesc*)((u8*)D_801C1AC2 - 10);
    D_801DA120 = func_800D29D4(desc, g_cDb->unk70, 12, D_801DA120);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 8) {
            D_801C1AA4++;
        }
        if (effect->AnimationFrame >= 26) {
            D_801C1AA4--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 33) {
            effect->StartFrame = -1;
        }
    }
}

extern MATRIX D_801B0000;
extern s16 D_801C1AC8;
extern s16 D_801C1AD6;

void func_801B083C(void) {
    MATRIX view;
    VECTOR scale;
    MATRIX matrix;
    ScopeData* effect;
    s16 nextFrame;
    s32 size;
    s16* slot;
    s32 frame;

    matrix = D_801B0000;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    size = effect->AnimationFrame * 0x1E0;
    scale.vz = size;
    scale.vy = size;
    scale.vx = size;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = (s32)effect->unk4;
    matrix.t[1] = (s32)effect->unk6;
    matrix.t[2] = (s32)effect->unk8;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    slot = &D_801C1AD6;
    frame = D_801C1AC8;
    *slot = frame << 9;
    SetFarColor(0, 0, 0);
    D_801DA120 = func_800D29D4((ModelRenderDesc*)((u8*)slot - 10), (u32**)g_cDb->unk70, 0xC, D_801DA120);
    if (D_80062D98 == 0) {
        effect->unk6 = (u16)effect->unk6 + 0x28;
        effect->unk4 = (u16)effect->unk4 + effect->unkC;
        effect->unk8 = (u16)effect->unk8 + effect->unk10;
        if (effect->AnimationFrame >= 0xD) {
            D_801C1AC8 = (u16)D_801C1AC8 + 1;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

typedef union {
    CbreathSprayData spray;
    CbreathData model;
    ScopeData burst;
    JinraiData particle;
} CbreathSpawnData;

void func_801B0A00(void) {
    SVECTOR difference;
    Hari1000TargetData* effect;
    CbreathSpawnData* spawned;
    s16 i;
    s16 distance;
    s16 frame;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801C1ADC = ratan2(effect->Pos.vx - effect->SourcePos.vx, effect->Pos.vz - effect->SourcePos.vz);
            spawned = (CbreathSpawnData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B04C8)];
            spawned->spray.Origin.vx = effect->SourcePos.vx;
            spawned->spray.Origin.vy = effect->SourcePos.vy;
            spawned->spray.Origin.vz = effect->SourcePos.vz;
            spawned->spray.Velocity.vx = (effect->Pos.vx - effect->SourcePos.vx) / 20;
            spawned->spray.Velocity.vy = 0;
            spawned->spray.Velocity.vz = (effect->Pos.vz - effect->SourcePos.vz) / 20;
            spawned->spray.Angle = D_801C1ADC;
            spawned = (CbreathSpawnData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B06A8)];
            spawned->model.Pos.vx = effect->SourcePos.vx;
            spawned->model.Pos.vy = effect->SourcePos.vy;
            spawned->model.Pos.vz = effect->SourcePos.vz;
            spawned->model.Rot.vz = 0x400;
            spawned->model.Rot.vy = D_801C1ADC - 0x400;
            difference.vx = (u16)effect->Pos.vx - (u16)effect->SourcePos.vx;
            difference.vz = (u16)effect->Pos.vz - (u16)effect->SourcePos.vz;
            distance = SquareRoot0(difference.vx * difference.vx + difference.vz * difference.vz);
            spawned->model.HeightStep = spawned->model.Height = (distance * 0x1500) / 2800;
        }
        if (effect->AnimationFrame == 20) {
            spawned = (CbreathSpawnData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B083C)];
            spawned->burst.unkC = (u32)(rsin(D_801C1ADC + 0x800) * 15) >> 11;
            spawned->burst.unk10 = (u32)(rcos(D_801C1ADC + 0x800) * 15) >> 11;
            spawned->burst.unk4 = (u16)effect->Pos.vx - (s16)spawned->burst.unkC * 10;
            spawned->burst.unk6 = (u16)effect->Pos.vy + 400;
            spawned->burst.unk8 = (u16)effect->Pos.vz - (s16)spawned->burst.unk10 * 10;
        }
        if (effect->AnimationFrame == 40) {
            func_800D5774(effect->TargetIndex);
            func_800BBA84(0x95, effect->TargetIndex, 0x40);
        }
        if ((u32)((u16)effect->AnimationFrame - 37) < 7) {
            for (i = 0; i < 2; i++) {
                spawned = (CbreathSpawnData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                BattleGetPartPosition(effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0],
                                      &spawned->particle.SourcePos);
                spawned->particle.SourcePos.vx = (s16)(spawned->particle.SourcePos.vx - 500) + rand() % 1000;
                spawned->particle.SourcePos.vy = (s16)(spawned->particle.SourcePos.vy - 500) + rand() % 1000;
                spawned->particle.SourcePos.vz = (s16)(spawned->particle.SourcePos.vz - 500) + rand() % 1000;
            }
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 50) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0E54(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0A00)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B0F14(s32 targetMask, s32 callbackArg) {
    s16 i;

    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B18B0, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0E54);
    func_800BBA84(0xB0, callbackArg, 0x40);
    for (i = 0; i < 200; i++) {
        D_801C1AE0[i].Active = 0;
    }
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/cbreath", D_801B0000);
