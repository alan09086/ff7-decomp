//! PSYQ=3.3 CC1=2.6.3

// Preserve the original volatile pause-byte read.
#define FF7_PAUSE_FLAG_VOLATILE
#include "common.h"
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
} Hari1000Data; // size:0x20

extern u8 D_801B0D98[2][0xC000];
extern void* D_801C8D98;
extern Hari1000Data g_BattleEffectSlots[];

void func_801B07E0(s32 targetMask, s32 callbackArg);

typedef struct {
    s16 AnimationFrame;
    s16 Scale;
    s16 pad04;
    SVECTOR Pos;
    SVECTOR Velocity;
} ChikasuiMotion;
typedef struct {
    s16 Active;
    ChikasuiMotion Motion;
} ChikasuiParticle; // size:0x18

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[8];
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[4];
    /* 0x18 */ s16 TargetIndex;
    /* 0x1A */ char pad1A[6];
} ChikasuiTargetData; // size:0x20

void func_801B071C(s32 targetMask, s32 callbackArg);
void func_801B05C0(void);
extern u_long D_801B08A0[];
extern SVECTOR D_801B0D90;
extern ChikasuiParticle D_801C8D9C[];

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B07E0(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801C8D98 = D_801B0D98[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

ChikasuiParticle* func_801B008C(void) {
    s16 i;

    for (i = 0; i < 300; i++) {
        if (D_801C8D9C[i].Active == 0) {
            D_801C8D9C[i].Active = 1;
            D_801C8D9C[i].Motion.AnimationFrame = 0;
            return &D_801C8D9C[i];
        }
    }
    return NULL;
}

extern CVECTOR D_801B0D84;

void func_801B0118(void) {
    Hari1000Data* effect;
    ChikasuiParticle* particle;
    CVECTOR* color;
    s16 i;
    s16 angle;
    s16 radius;
    s32 brightness;
    s32 velocityY;
    s32 frameVelocity;
    s32 scale;
    ChikasuiMotion* motion;
    s16 activeCount;
    s16 oldVelocity;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    i = 0;
    color = &D_801B0D84;
    for (; i < 300; i++) {
        if (D_801C8D9C[i].Active == 1) {
            brightness = -128 - (D_801C8D9C[i].Motion.AnimationFrame << 3);
            color->r = color->g = color->b = brightness;
            BattleSetBillboardMatrix(&D_801C8D9C[i].Motion.Pos, D_801C8D9C[i].Motion.Scale, 0);
            D_801C8D98 = func_800D4D90((SpriteRenderDesc*)((u8*)color - 4), g_cDb->unk70, 12, D_801C8D98);
        }
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 60) {
            for (i = 0; i < (60 - effect->AnimationFrame) / 5 + 1; i++) {
                particle = func_801B008C();
                if (particle != NULL) {
                    angle = rand() % 4096;
                    radius = rand() % 200;
                    particle->Motion.Pos.vx = D_801B0D90.vx + ((rcos(angle) * radius) >> 12);
                    particle->Motion.Pos.vz = D_801B0D90.vz + ((rsin(angle) * radius) >> 12);
                    particle->Motion.Pos.vy = D_801B0D90.vy;
                    angle = rand() % 4096;
                    radius = rand() % 100;
                    particle->Motion.Velocity.vx = (rcos(angle) * radius) >> 12;
                    particle->Motion.Velocity.vz = (rsin(angle) * radius) >> 12;
                    velocityY = (rsin(effect->AnimationFrame << 10) * 20) >> 12;
                    frameVelocity = effect->AnimationFrame * 2;
                    frameVelocity -= 350;
                    particle->Motion.Velocity.vy = velocityY + frameVelocity;
                    scale = (rand() % 4 << 9) + 3072;
                    particle->Motion.Scale = scale - effect->AnimationFrame * 30;
                }
            }
        }
        i = 0;
        activeCount = 0;
        for (particle = D_801C8D9C; i < 300; particle++, i++) {
            motion = &particle->Motion;
            if (particle->Active == 1) {
                motion->Pos.vx += motion->Velocity.vx;
                motion->Pos.vy += motion->Velocity.vy;
                motion->Pos.vz += motion->Velocity.vz;
                oldVelocity = motion->Velocity.vy;
                motion->Velocity.vy += 20;
                if (motion->AnimationFrame == 0) {
                    if (oldVelocity < 0 && motion->Velocity.vy >= 0) {
                        motion->AnimationFrame = 1;
                    }
                } else {
                    motion->AnimationFrame++;
                    if (motion->AnimationFrame == 16) {
                        particle->Active = 0;
                    }
                }
                activeCount++;
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame > 60 && activeCount == 0) {
            effect->StartFrame = -1;
        }
    }
}

s32 func_800C4FC8(s32 r, s32 g, s32 b);
void func_801B0118(void);
extern u16 D_801031EA;
extern s32 D_80163C74;
extern s16 D_801B0D8C;

void func_801B05C0(void) {
    Hari1000Data* effect;
    u16* scroll;
    u16 next;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_80163C74 = func_800C4FC8(D_801B0D8C, 0, 0);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            BattleEffectRegister(func_801B0118);
        }
        if (effect->AnimationFrame < 0x10) {
            D_801B0D8C = (u16)D_801B0D8C + 4;
        }
        if (effect->AnimationFrame >= 0x41) {
            D_801B0D8C = (u16)D_801B0D8C - 4;
        }
        if (effect->AnimationFrame == 0x3C) {
            func_800D5774(effect->unk18);
        }
        scroll = &D_801031EA;
        next = *scroll + 0x20;
        *scroll = next - (effect->AnimationFrame % 2) * 0x40;
        effect->AnimationFrame += 1;
        if (effect->AnimationFrame == 0x50) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B071C(s32 target, s32 callbackArg) {
    ChikasuiTargetData* effect;

    effect = (ChikasuiTargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B05C0)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &D_801B0D90);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B07E0(s32 targetMask, s32 callbackArg) {
    s16 i;

    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B08A0, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B071C);
    func_800BBA84(0x165, callbackArg, 0x40);
    for (i = 0; i < 300; i++) {
        D_801C8D9C[i].Active = 0;
    }
}
