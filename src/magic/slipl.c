//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    s16 Rotation;
    s16 OrbitRotation;
    s16 Radius;
    u16 RadialVelocity;
    u16 RiseSpeed;
    s16 Scale;
    s16 ScaleSpeed;
    s16 TargetIndex;
    s16 pad1C[2];
} SliplModelData;

extern s32 D_801B8960[];

extern void* D_801D0E64;
extern s8 D_801B8E38;
extern MATRIX D_801B8E44;
MATRIX* BattleSetMatrixPosition(SVECTOR* pos, s32 depthBias, MATRIX* m);
extern char D_801B8E64[];
extern char D_801C4E64[];
extern s32* D_801D0E68;

void func_801B0824(s32 targetMask, s32 callbackArg);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ u16 unk10; // inferred
    /* 0x12 */ s16 unk12; // inferred
    /* 0x14 */ u16 unk14; // inferred
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ char pad1C[4];
} Lv5DeathData; // size:0x20
extern u_long D_801B08C0[];
void func_801B0614(s32 target, s32 callbackArg);
extern Lv5DeathData g_BattleEffectSlots[];

static void func_801B0000(void) {
    D_801D0E64 = g_dbIndex == 0 ? D_801B8E64 : D_801C4E64;
    if (g_BattleEffectCount < 2) {
        *D_801D0E68 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B0824(targetMask, callbackArg); }

void func_801B0074(void) {
    SVECTOR rotation;
    SVECTOR orbitRotation;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    SliplModelData* effect;
    ModelRenderDesc* desc;
    s32 color;
    s16 frame;
    s16 radius;

    effect = (SliplModelData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0x800;
    rotation.vy = effect->Rotation + 0x400;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    orbitRotation.vx = 0;
    orbitRotation.vy = effect->OrbitRotation;
    orbitRotation.vz = 0;
    RotMatrixYXZ(&orbitRotation, &view);
    offset.vx = effect->Radius;
    offset.vy = 0;
    offset.vz = 0;
    ApplyMatrix(&view, &offset, (VECTOR*)matrix.t);
    matrix.t[0] = effect->Pos.vx + matrix.t[0];
    matrix.t[1] = effect->Pos.vy + matrix.t[1];
    matrix.t[2] = effect->Pos.vz + matrix.t[2];
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&view, &scale);
    desc = (ModelRenderDesc*)0x1F800000;
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    desc->model = D_801B8960;
    desc->flags = 8;
    desc->uvOffset = 0;
    desc->color = color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    frame = effect->AnimationFrame;
    if (frame < 6) {
        desc->color = color - (6 - frame) * 21;
    } else if (frame >= 38) {
        desc->color = color - (frame - 38) * 7;
    }
    D_801D0E64 = func_800D29D4(desc, g_cDb->unk70, 12, D_801D0E64);
    if (effect->AnimationFrame >= 55) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 38) {
            func_800D5774(effect->TargetIndex);
        }
        effect->Rotation = effect->Rotation - 0x100;
        if (effect->AnimationFrame >= 32) {
            effect->Rotation += (effect->AnimationFrame - 32) * 11;
        }
        effect->OrbitRotation = effect->OrbitRotation - 0x100;
        radius = (u16)effect->Radius - effect->RadialVelocity;
        effect->Radius = radius;
        if (radius <= 0) {
            effect->Radius = 0;
        }
        effect->Pos.vy -= effect->RiseSpeed;
        if (effect->AnimationFrame >= 38) {
            effect->Pos.vy -= effect->RiseSpeed;
        }
        effect->Scale += effect->ScaleSpeed;
        if (effect->AnimationFrame >= 38) {
            effect->Scale += effect->ScaleSpeed >> 1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B035C(void) {
    Lv5DeathData* effect;
    s8* frameSlot;
    MATRIX* matrix;
    s16 frame;
    s32 frameWord;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = &D_801B8E38;
    frameWord = effect->AnimationFrame << 5;
    *frameSlot = frameWord;
    matrix = &D_801B8E44;
    matrix->m[0][0] = effect->unk12;
    matrix->m[1][1] = effect->unk14;
    BattleSetMatrixPosition(&effect->Pos, -((s32)((u16)effect->unk12 << 0x10) >> 0x14), matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801D0E64 = BattleEffectSpriteAdd((BattleSpriteDesc*)(frameSlot - 4), (u32**)g_cDb->unk70, 0xC, D_801D0E64);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 7) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B035C(void);

void func_801B0460(void) {
    Lv5DeathData* spawn;
    Lv5DeathData* source;
    s32 spawnCount;
    s32 offsetX;
    s32 offsetY;
    u16 unk14;

    if (D_80062D98 == 0) {
        source = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (source->AnimationFrame >= 9) {
            spawnCount = 0;
            do {
                spawnCount += 1;
                spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B035C)];
                offsetX = rand() % (s16)source->unk12;
                spawn->Pos.vx = ((u16)source->Pos.vx + offsetX) - source->unk10;
                offsetY = rand() % (s16)source->unk12;
                spawn->Pos.vy = ((u16)source->Pos.vy + offsetY) - source->unk10;
                spawn->Pos.vz = ((u16)source->Pos.vz + (rand() % (s16)source->unk12)) - source->unk10;
                unk14 = source->unk14;
                spawn->unk14 = unk14;
                spawn->unk12 = (s16)unk14;
            } while (spawnCount < 2);
        }
        if (source->AnimationFrame >= 0x1F) {
            source->StartFrame = -1;
        }
        source->AnimationFrame = (u16)source->AnimationFrame + 1;
    }
}

void func_801B0614(s32 target, s32 callbackArg) {
    s32 unused[2]; // 8 bytes of frame that the function never uses
    Lv5DeathData* effect;
    Lv5DeathData* spawn;
    u16 posY;
    u16 range;
    s32 frameSpan;
    s32 sum;
    s32 modelSize;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    posY = effect->Pos.vy;
    effect->u.TargetIndex = 0;
    effect->Scale = 0;
    effect->Pos.vy = posY - ((s32)(posY << 0x10) >> 0x11);
    range = (u16)g_BattleModels[target].collisionRadius;
    effect->unk10 = range * 2;
    if ((s16)(range * 2) >= 0x76D) {
        effect->unk10 = 0x76C;
    }
    sum = (s16)((s16)effect->unk10 / 38);
    frameSpan = sum;
    if (sum <= 0) {
        frameSpan = 1;
    }
    effect->unk12 = frameSpan;
    sum = -((effect->Pos.vy * 3) / 55);
    frameSpan = sum < 0x16 ? 0x16 : sum;
    sum = 0xBC;
    effect->unk14 = frameSpan;
    effect->unk16 = 0x400;
    effect->unk18 = sum;
    effect->unk1A = target;
    spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0460)];
    spawn->Pos = effect->Pos;
    range = (u16)g_BattleModels[target].collisionRadius;
    spawn->unk10 = range;
    spawn->unk12 = range * 2;
    modelSize = g_BattleModels[target].modelSetting1 + g_BattleModels[target].modelSetting2;
    sum = (s16)modelSize;
    spawn->unk14 = modelSize;
    if (sum < 0x1000) {
        sum = 0x1000;
    }
    spawn->unk14 = (u16)sum;
}

void func_801B0824(s32 targetMask, s32 callbackArg) {
    D_801D0E68 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B08C0, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 1, func_801B0614);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x49);
}
