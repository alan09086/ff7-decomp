//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern s32 D_801C1278;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u16 unk18; // inferred
    /* 0x1A */ u16 unk1A; // inferred
    /* 0x1C */ s16 unk1C; // inferred
    /* 0x1E */ char pad1E[2];
} Lv5DeathData; // size:0x20

void func_801B0254(void);

extern Lv5DeathData g_BattleEffectSlots[];
extern u_long D_801B0ADC[];
extern s32 D_801C0BFC[];
void func_801B0974(s32 target, s32 callbackArg);

extern s8 D_801C1960;
extern void* D_801D996C;
extern char D_801C196C[];
extern char D_801CD96C[];
extern Lv5DeathData* D_801D9970;

void func_801B0A40(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801D996C = g_dbIndex == 0 ? D_801C196C : D_801CD96C;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801D9970 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B0A40(targetMask, callbackArg); }

// Near match: natural descriptor fields give 145 instructions versus 144.
// Saved the C body in .broker/near/mytyg-func_801B0074.c.
void func_801B0074(void) {
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* slot;
    s16 scaleValue;
    s32 animFrame;
    s16 color;
    ModelRenderDesc* desc;

    rotation.vx = 0;
    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vy = slot->Scale;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -(s16)slot->unk10;
    ApplyMatrix(&matrix, &offset, &matrix.t[0]);
    matrix.t[0] = slot->Pos.vx + matrix.t[0];
    matrix.t[1] = slot->Pos.vy + matrix.t[1];
    matrix.t[2] = slot->Pos.vz + matrix.t[2];
    scaleValue = slot->unk18;
    scale.vz = scaleValue;
    scale.vy = scaleValue;
    scale.vx = scaleValue;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801C0BFC;
    desc->flags = MODEL_SEMI_TRANS;
    desc->uvOffset = 0;
    color = 0x80;
    desc->color = color;
    desc->tpage = 0x20;
    desc->clut = 0;
    animFrame = slot->AnimationFrame;
    if (animFrame >= 8) {
        desc->color = color - (animFrame - 8) * 0x10;
    }
    SetFarColor(0, 0, 0);
    D_801D996C = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801D996C);
    if (slot->AnimationFrame >= 0x10) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        u16 size = slot->unk18 + slot->unk1A;
        u16 frame = slot->AnimationFrame + 1;
        slot->unk18 = size;
        slot->AnimationFrame = frame;
    }
}

void func_801B0254(void) {
    SVECTOR rotation;
    MATRIX matrix;
    s32 scale[3];
    s32 frame;
    s16 size;
    Lv5DeathData* effect;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = effect->Scale;
    rotation.vy = effect->unk10;
    rotation.vz = effect->unk14;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    size = effect->unk18;
    scale[2] = size;
    scale[1] = size;
    scale[0] = size;
    ScaleMatrix(&matrix, (VECTOR*)scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801C1278;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    frame = effect->AnimationFrame;
    if (frame >= 2) {
        desc->color = (frame - 2) << 9;
    }
    SetFarColor(0, 0, 0);
    D_801D996C = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801D996C);
    if (effect->AnimationFrame >= 10) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        u16 nextFrame = effect->AnimationFrame + 1;
        effect->Scale += (u16)effect->u.TargetIndex;
        effect->unk10 += effect->unk12;
        effect->unk14 += effect->unk16;
        effect->unk18 = (u16)effect->unk18 + effect->unk1A;
        effect->AnimationFrame = nextFrame;
    }
}

void func_801B0424(void) {
    Lv5DeathData* effect;
    s8* frameByte;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameByte = &D_801C1960;
    *frameByte = effect->AnimationFrame * 32;
    angle = effect->unk18;
    BattleSetBillboardMatrix(&effect->Pos, (s16)angle, -((s32)(angle << 0x10) >> 0x14));
    D_801D996C = BattleEffectSpriteAdd((BattleSpriteDesc*)(frameByte - 4), (u32**)g_cDb->unk70, 0xC, D_801D996C);
    if (effect->AnimationFrame >= 7) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        u16 y = effect->Pos.vy - effect->u.TargetIndex;
        u16 frame = effect->AnimationFrame + 1;
        effect->Pos.vy = y;
        effect->AnimationFrame = frame;
    }
}

void func_801B0500(void) {
    Lv5DeathData* effect;
    Lv5DeathData* child;
    s32 radius;
    u16 frame;
    s32 diameter;
    s32 scale;
    s32 i;
    s32 random;
    s32 size;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if ((u32)(frame - 1) < 44 && (frame & 1)) {
            radius = (s16)effect->unk18;
            diameter = radius * 2;
            scale = (radius << 12) / 350;
            for (i = 0; i < 3; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0424)];
                child->Pos = effect->Pos;
                child->Pos.vx = (u16)child->Pos.vx + (rand() % diameter - radius);
                child->Pos.vy = -(rand() % radius);
                child->Pos.vz = (u16)child->Pos.vz + (rand() % diameter - radius);
                random = rand();
                child->u.TargetIndex = random % 90 + 50;
                child->unk18 = ((s16)(random % 4096 + 0x800) * scale) >> 12;
            }
        }
        frame = effect->AnimationFrame;
        if ((u32)(frame - 2) < 17 && (s16)((s16)frame % 6) == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0254)];
            child->Pos = effect->Pos;
            child->Scale = 0;
            size = rand() % 48 + 100;
            child->u.TargetIndex = size;
            child->unk10 = size * (u16)effect->AnimationFrame;
            child->unk12 = rand() % 48 + 20;
            child->unk14 = 0;
            child->unk16 = -(rand() % 32 + 70);
            child->unk18 = 0;
            child->unk1A = ((s16)effect->unk18 << 12) / 2250;
        }
        if (effect->AnimationFrame == 26) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
            child->Pos = effect->Pos;
            child->Scale = effect->unk1A;
            child->unk10 = effect->unk18;
            child->unk18 = 0;
            child->unk1A = ((s16)effect->unk18 << 12) / 7000;
        }
        if (effect->AnimationFrame == 48) {
            func_800D5774(effect->unk1C);
        }
        if (effect->AnimationFrame >= 55) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0500(void);

void func_801B0974(s32 target, s32 callbackArg) {
    Lv5DeathData* effect;
    s32 radius;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0500)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    radius = g_BattleModels[target].collisionRadius + 0xE0;
    if (radius >= 0x76D) {
        radius = 0x76C;
    }
    effect->unk18 = radius;
    effect->unk1A = g_BattleModels[target].rootRot.vy;
    effect->unk1C = (s16)target;
}

void func_801B0A40(s32 targetMask, s32 callbackArg) {
    D_801D9970 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0ADC, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 3, func_801B0974);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x170);
}
