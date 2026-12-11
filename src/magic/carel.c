//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "../battle/battle.h"

#include "magic.h"
#include "magic_private.h"
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u8 u;
    /* 0x0D */ u8 v;
    /* 0x0E */ u16 Clut;
    /* 0x10 */ s16 Scale;
    /* 0x12 */ char pad12[4];
    /* 0x16 */ u16 Tpage;
    /* 0x18 */ char pad18[8];
} Heart1SpriteData;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos; // Pos.pad is the height of the first model
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Angle;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 Scale;
    /* 0x1A */ char pad1A[6];
} Heart1Data;
extern u8 D_801B111C[];
extern void* D_801D1134;
extern Heart1Data g_BattleEffectSlots[];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Rot;
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ char pad1A[6];
} BarrierData;
extern u8 D_801B1134[2][MAGIC_PAGE_SIZE];
extern u16 D_801B1128[5];
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    u8 u;
    u8 v;
    u16 Clut;
    s16 unk10;
    s16 TargetIndex;
    s16 BoneIndex;
    u16 Tpage;
    char pad18[8];
} Heart1EmitterData;
void func_801B03A0(void);
void func_801B015C(void);
void func_801B0648(void);
void func_801B0FCC(s32 targetMask, s32 callbackArg);
s32 BattleCountSetBits(s32 mask);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0FCC(targetMask, callbackArg); }

static void func_801B0020(void) {
    Heart1SpriteData* effect;
    BattleSpriteDesc* desc;
    s32 frame;

    effect = (Heart1SpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, -500);
    desc = (BattleSpriteDesc*)0x1F800000;
    desc->x = desc->y = -16;
    desc->u = D_801B111C[effect->AnimationFrame];
    desc->v = effect->v;
    desc->w = 31;
    desc->h = 31;
    desc->tpage = effect->Tpage;
    *(u32*)&desc->r = 0x2E808080;
    desc->clut = effect->Clut;
    D_801D1134 = BattleEffectSpriteAdd(desc, g_cDb->unk70, 12, D_801D1134);
    if (D_80062D98 == 0) {
        frame = ++effect->AnimationFrame;
        if ((effect->v == 0x80 && frame >= 8) || (effect->v != 0x80 && frame >= 9)) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B015C(void) {
    Heart1EmitterData* effect;
    Heart1SpriteData* particle;
    s32 i;

    effect = (Heart1EmitterData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (i = 0; i < 2; i++) {
            effect->BoneIndex = (effect->BoneIndex + (rand() & 3) + 1) % g_BattleModels[effect->TargetIndex].numBones;
            particle = (Heart1SpriteData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
            BattleGetPartPosition(effect->TargetIndex, effect->BoneIndex, &particle->Pos);
            particle->Pos.vx += rand() % 500 - 250;
            particle->Pos.vy += rand() % 500 - 250;
            particle->Pos.vz += rand() % 500 - 250;
            particle->v = effect->v;
            particle->Clut = effect->Clut;
            particle->Scale = (rand() & 0xFFF) + 0x1000;
            particle->Tpage = effect->Tpage;
        }
        if (++effect->AnimationFrame >= 30) {
            func_800D5774(effect->TargetIndex);
            effect->StartFrame = -1;
        }
    }
}

void func_801B03A0(void) {
    Heart1Data* effect;
    Heart1SpriteData* child;
    s32 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        i = 0;
        do {
            i += 1;
            child = (Heart1SpriteData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
            effect->Angle = (effect->Angle + (rand() & 3) + 1) % g_BattleModels[effect->Velocity.pad].numBones;
            BattleGetPartPosition(effect->Velocity.pad, effect->Angle, &child->Pos);
            child->Pos.vx += rand() % 500 - 250;
            child->Pos.vy += rand() % 500 - 250;
            child->Pos.vz += rand() % 500 - 250;
            child->v = (rand() % 3) << 5;
            child->Clut = D_801B1128[rand() % 5];
            child->Scale = (rand() & 0xFFF) + 0x1000;
            child->Tpage = (u16)effect->unk16;
        } while (i < 2);
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x1E) {
            func_800D5774(effect->Velocity.pad);
            effect->StartFrame = -1;
        }
    }
}

void func_801B0648(void) {
    Heart1Data* effect;
    Heart1SpriteData* particle;
    s32 i;
    s32 base;
    s32 offset;
    u16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        i = 0;
        do {
            i += 1;
            particle = (Heart1SpriteData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
            effect->Angle = (effect->Angle + (rand() & 3) + 1) % g_BattleModels[effect->Velocity.pad].numBones;
            BattleGetPartPosition(effect->Velocity.pad, effect->Angle, &particle->Pos);
            offset = rand();
            base = (u16)particle->Pos.vx - 250;
            base += offset & 0x1F4;
            particle->Pos.vx = base;
            offset = rand();
            base = (u16)particle->Pos.vy - 250;
            base += offset & 0x1F4;
            particle->Pos.vy = base;
            offset = rand();
            base = (u16)particle->Pos.vz - 250;
            base += offset & 0x1F4;
            particle->Pos.vz = base;
            particle->v = (((rand() & 1) * 3) << 5) + 0x20;
            particle->Clut = 0x7887;
            particle->Scale = (rand() & 0xFFF) + 0x1000;
            particle->Tpage = (u16)effect->unk16;
        } while (i < 2);
        frame = (u16)effect->AnimationFrame;
        effect->AnimationFrame = frame + 1;
        if ((s16)frame >= 0xF) {
            func_800D5774(effect->Velocity.pad);
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0814(void) {
    BarrierData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D1134 = D_801B1134[barrier->AnimationFrame];
    barrier->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        barrier->StartFrame = -1;
    }
}

void func_801B0874(s32 target, s32 source) {
    Heart1Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B015C)];
    effect->Velocity.vy = 0x7807;
    effect->Velocity.pad = (s16)target;
    effect->Angle = 0;
    ((u8*)&effect->Velocity)[1] = 0;
    effect->unk16 = 0x3A;
}

void func_801B08D4(s32 targetMask, s32 callbackArg) {
    s32 count;
    s32 delay;

    BattleEffectRegister(func_801B0814);
    count = BattleCountSetBits(targetMask);
    delay = count >= 5 ? 10 : 0;
    MagicAnimationRegister(targetMask, callbackArg, delay, func_801B0874);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targetMask), 6);
}

void func_801B0954(s32 target, s32 source) {
    Heart1EmitterData* effect;

    effect = (Heart1EmitterData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B015C)];
    effect->v = 0x40;
    effect->Clut = 0x7947;
    effect->TargetIndex = target;
    effect->BoneIndex = 0;
    effect->Tpage = 0x3A;
}

void func_801B09B8(s32 targetMask, s32 callbackArg) {
    s32 count;
    s32 delay;

    BattleEffectRegister(func_801B0814);
    count = BattleCountSetBits(targetMask);
    delay = count >= 5 ? 10 : 0;
    MagicAnimationRegister(targetMask, callbackArg, delay, func_801B0954);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targetMask), 8);
}

void func_801B0A38(s16 value) {
    Heart1Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B03A0)];
    effect->Velocity.pad = value;
    effect->Angle = 0;
    effect->unk16 = 0x3A;
}

void func_801B0A8C(s32 targetMask, s32 callbackArg) {
    s32 count;
    s32 delay;

    BattleEffectRegister(func_801B0814);
    count = BattleCountSetBits(targetMask);
    delay = count >= 5 ? 10 : 0;
    MagicAnimationRegister(targetMask, callbackArg, delay, func_801B0A38);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targetMask), 0x45);
}

void func_801B0B0C(s16 value) {
    Heart1Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0648)];
    effect->Velocity.pad = value;
    effect->Angle = 0;
    effect->unk16 = 0x3A;
}

void func_801B0B60(s32 targetMask, s32 callbackArg) {
    s32 count;
    s32 delay;

    BattleEffectRegister(func_801B0814);
    count = BattleCountSetBits(targetMask);
    delay = count >= 5 ? 10 : 0;
    MagicAnimationRegister(targetMask, callbackArg, delay, func_801B0B0C);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x5C);
}

void func_801B0BE0(s32 target, s32 source) {
    Heart1EmitterData* effect;

    effect = (Heart1EmitterData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B015C)];
    effect->v = 0x60;
    effect->Clut = 0x7887;
    effect->TargetIndex = target;
    effect->BoneIndex = 0;
    effect->Tpage = 0x3A;
}

void func_801B0C44(s32 targetMask, s32 callbackArg) {
    s32 count;
    s32 delay;

    BattleEffectRegister(func_801B0814);
    count = BattleCountSetBits(targetMask);
    delay = count >= 5 ? 10 : 0;
    MagicAnimationRegister(targetMask, callbackArg, delay, func_801B0BE0);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x5B);
}

void func_801B0CC4(s32 target, s32 source) {
    Heart1Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B015C)];
    effect->Velocity.vy = 0x7A47;
    effect->Velocity.pad = (s16)target;
    effect->Angle = 0;
    ((u8*)&effect->Velocity)[1] = 0;
    effect->unk16 = 0x3A;
}

void func_801B0D24(s32 targetMask, s32 callbackArg) {
    s32 count;
    s32 delay;

    BattleEffectRegister(func_801B0814);
    count = BattleCountSetBits(targetMask);
    delay = count >= 5 ? 10 : 0;
    MagicAnimationRegister(targetMask, callbackArg, delay, func_801B0CC4);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targetMask), 0x1F);
}

void func_801B0DA4(s32 target, s32 source) {
    Heart1EmitterData* effect;

    effect = (Heart1EmitterData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B015C)];
    effect->v = 0x20;
    effect->Clut = 0x7907;
    effect->TargetIndex = target;
    effect->BoneIndex = 0;
    effect->Tpage = 0x3A;
}

void func_801B0E08(s32 targetMask, s32 callbackArg) {
    s32 count;
    s32 delay;

    BattleEffectRegister(func_801B0814);
    count = BattleCountSetBits(targetMask);
    delay = count >= 5 ? 10 : 0;
    MagicAnimationRegister(targetMask, callbackArg, delay, func_801B0DA4);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targetMask), 0x1F);
}

void func_801B0E88(s32 target, s32 source) {
    Heart1EmitterData* effect;

    effect = (Heart1EmitterData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B015C)];
    effect->v = 0x20;
    effect->Clut = 0x78C7;
    effect->TargetIndex = target;
    effect->BoneIndex = 0;
    effect->Tpage = 0x3A;
}

void func_801B0EEC(s32 targetMask, s32 callbackArg) {
    s32 count;
    s32 delay;

    BattleEffectRegister(func_801B0814);
    count = BattleCountSetBits(targetMask);
    delay = count >= 5 ? 10 : 0;
    MagicAnimationRegister(targetMask, callbackArg, delay, func_801B0E88);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x17E);
}

void func_801B0F6C(s32 target, s32 source) {
    Heart1Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B015C)];
    effect->Velocity.vy = 0x7A07;
    effect->Velocity.pad = (s16)target;
    effect->Angle = 0;
    ((u8*)&effect->Velocity)[1] = 0;
    effect->unk16 = 0x3A;
}

void func_801B0FCC(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0814);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B0F6C);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targetMask), 0x166);
}

void func_801B1038(s32 target, s32 source) {
    Heart1EmitterData* effect;

    effect = (Heart1EmitterData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B015C)];
    effect->v = 0x20;
    effect->Clut = 0x7847;
    effect->TargetIndex = target;
    effect->BoneIndex = 0;
    effect->Tpage = 0x3A;
}

void func_801B109C(s32 targetMask, s32 callbackArg) {
    s32 count;
    s32 delay;

    BattleEffectRegister(func_801B0814);
    count = BattleCountSetBits(targetMask);
    delay = count >= 5 ? 10 : 0;
    MagicAnimationRegister(targetMask, callbackArg, delay, func_801B1038);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 7);
}
