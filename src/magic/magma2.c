//! PSYQ=3.3 CC1=2.6.3

// Preserve the original volatile pause-byte read.
#define FF7_PAUSE_FLAG_VOLATILE
#include "common.h"
#include "../battle/battle.h"

typedef struct {
    s16 AnimationFrame;
    s16 Scale;
    s16 pad06;
    SVECTOR Pos;
    SVECTOR Velocity;
} ChikasuiMotion;
typedef struct {
    s16 Active;
    ChikasuiMotion Motion;
} ChikasuiParticle; // size:0x18

extern ChikasuiParticle D_801C8D0C[];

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

extern u8 D_801B0D08[2][0xC000];
extern void* D_801C8D08;
extern Hari1000Data g_BattleEffectSlots[];
extern CVECTOR D_801B0CF0;
extern SVECTOR D_801B0D00;

void func_801B0718(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0718(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801C8D08 = D_801B0D08[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

ChikasuiParticle* func_801B008C(void) {
    s16 i;

    for (i = 0; i < 300; i++) {
        if (D_801C8D0C[i].Active == 0) {
            D_801C8D0C[i].Active = 1;
            D_801C8D0C[i].Motion.AnimationFrame = 0;
            return &D_801C8D0C[i];
        }
    }
    return NULL;
}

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
    color = &D_801B0CF0;
    for (; i < 300; i++) {
        if (D_801C8D0C[i].Active == 1) {
            brightness = -128 - (D_801C8D0C[i].Motion.AnimationFrame << 3);
            color->r = color->g = color->b = brightness;
            BattleSetBillboardMatrix(&D_801C8D0C[i].Motion.Pos, D_801C8D0C[i].Motion.Scale, 0);
            D_801C8D08 = func_800D4D90((SpriteRenderDesc*)((u8*)color - 4), g_cDb->unk70, 12, D_801C8D08);
        }
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 60) {
            for (i = 0; i < (60 - effect->AnimationFrame) / 5 + 1; i++) {
                particle = func_801B008C();
                if (particle) {
                    // The original reads angle and radius before their first assignment.
                    particle->Motion.Pos.vx = D_801B0D00.vx + ((rcos(angle) * radius) >> 12);
                    particle->Motion.Pos.vz = D_801B0D00.vz + ((rsin(angle) * radius) >> 12);
                    particle->Motion.Pos.vy = D_801B0D00.vy;
                    angle = rand() % 4096;
                    radius = rand() % 200;
                    particle->Motion.Velocity.vx = (rcos(angle) * radius) >> 12;
                    particle->Motion.Velocity.vz = (rsin(angle) * radius) >> 12;
                    velocityY = (rsin(effect->AnimationFrame << 10) * 20) >> 12;
                    frameVelocity = effect->AnimationFrame * 2;
                    frameVelocity -= 350;
                    particle->Motion.Velocity.vy = velocityY + frameVelocity;
                    scale = (rand() % 4 << 9) + 6144;
                    particle->Motion.Scale = scale - effect->AnimationFrame * 30;
                }
            }
        }
        i = 0;
        activeCount = 0;
        for (particle = D_801C8D0C; i < 300; particle++, i++) {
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

void* func_800C4FC8(s16 arg0, s32 arg1, s16 arg2);
void func_801B0118(void);
extern u16 D_801031EA;
extern s32 D_80163C74;
extern s16 D_801B0CF8;
extern s16 D_801B0CFC;

void func_801B0578(void) {
    Hari1000Data* effect;
    s16 i;
    u16* slot;
    s32 pos;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_80163C74 = func_800C4FC8(D_801B0CF8, 0, 0);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            BattleEffectRegister(func_801B0118);
        }
        if (effect->AnimationFrame < 0x10) {
            D_801B0CF8 = (u16)D_801B0CF8 + 8;
        }
        if (effect->AnimationFrame >= 0x41) {
            D_801B0CF8 = (u16)D_801B0CF8 - 8;
        }
        if (effect->AnimationFrame == 0x3C) {
            for (i = 0; i < 0xA; i++) {
                if ((D_801B0CFC >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        slot = &D_801031EA;
        pos = *slot + 0x40;
        *slot = pos - (effect->AnimationFrame % 2) * 0x80;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x50) {
            effect->StartFrame = -1;
        }
    }
}

void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0578(void);
extern u_long D_801B080C[];

void func_801B0718(s32 targetMask, s32 callbackArg) {
    s16 i;

    D_801B0CFC = (s16)targetMask;
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B080C, 0, 0, 0);
    func_800BBA84(0x165, callbackArg, 0x40);
    for (i = 0; i < 300; i++) {
        D_801C8D0C[i].Active = 0;
    }
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &D_801B0D00);
    BattleEffectRegister(func_801B0578);
}
