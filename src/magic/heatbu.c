//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ char pad10[0x10];
} Lv5DeathData; // size:0x20

extern void* D_801D89EC;
extern char D_801C09EC[];
extern char D_801CC9EC[];
extern Lv5DeathData* D_801D89F0;

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    s16 Scale;
    s16 ScaleStep;
    u16 Velocity;
    s16 Acceleration;
    s16 AngleStep;
    char pad16[0xA];
} HeatbuData; // size:0x20

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    s16 Scale;
    s16 ScaleStep;
    char pad18[8];
} HeatbuSpriteData;

extern CVECTOR D_801C09E4;
typedef struct {
    CVECTOR color;
    s16 depth;
} HeatbuScreenFade;

extern CVECTOR D_800F5B70;
s32 rand(void);

extern HeatbuData g_BattleEffectSlots[];
extern u_long D_801B0774[];
extern s32 D_801D89F4;
extern s32 D_801D89F8;
extern SVECTOR D_801D89FC;
void func_801B05CC(void);
void func_801B0214(void);

void func_801B06CC(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801D89EC = g_dbIndex == 0 ? D_801C09EC : D_801CC9EC;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801D89F0 = -1;
    }
}

void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B06CC(targetMask, callbackArg); }

static void func_801B0074(void) {
    HeatbuSpriteData* effect;
    SpriteRenderDesc* desc;
    CVECTOR* color;
    s32 frame;
    u8 brightness;

    effect = (HeatbuSpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame >= 10) {
        brightness = -0x80 - ((frame - 10) << 4);
    } else {
        brightness = 0x80;
    }
    color = &D_801C09E4;
    color->r = color->g = color->b = brightness;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, -(effect->Scale >> 2));
    desc = (SpriteRenderDesc*)((u8*)color - 4);
    D_801D89EC = func_800D4D90(desc, g_cDb->unk70, 12, D_801D89EC);
    if (effect->AnimationFrame >= 18) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 17) {
            effect->Pos.vx += effect->Velocity.vx;
            effect->Pos.vz += effect->Velocity.vz;
        }
        if (effect->AnimationFrame >= 7) {
            effect->Pos.vy += effect->Velocity.vy;
            if (effect->AnimationFrame >= 16) {
                effect->Velocity.vy >>= 1;
            }
        }
        if (effect->AnimationFrame < 11) {
            effect->Scale += effect->ScaleStep;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0214(void) {
    HeatbuData* effect;
    HeatbuSpriteData* particle;
    s32 x;
    s32 y;
    s32 z;
    s32 scale;
    s32 i;
    s16 depth;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if ((u16)effect->AnimationFrame >= 2 && (u16)effect->AnimationFrame < 33) {
            for (i = 0; i < 1; i++) {
                particle = (HeatbuSpriteData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
                particle->Pos = D_801D89FC;
                x = effect->Pos.vx + rand() % effect->ScaleStep - effect->Scale;
                y = effect->Pos.vy - rand() % effect->Acceleration + (s16)effect->Velocity;
                z = effect->Pos.vz + rand() % effect->ScaleStep - effect->Scale;
                particle->Velocity.vx = (x - D_801D89FC.vx) / 17;
                particle->Velocity.vy = (y - D_801D89FC.vy) / 9;
                particle->Velocity.vz = (z - D_801D89FC.vz) / 17;
                if (particle->Velocity.vy > 0) {
                    particle->Velocity.vy = -particle->Velocity.vy;
                }
                particle->Scale = 0;
                scale = rand() % 4096 + 2048;
                particle->ScaleStep = ((effect->AngleStep * scale) >> 12) / 11;
            }
        }
        if (effect->AnimationFrame < 8) {
            D_800F5B70.r = 0x20;
            D_800F5B70.b = 0;
            D_800F5B70.g = 0;
            depth = effect->AnimationFrame * 320;
        } else {
            depth = 2560;
            if (effect->AnimationFrame >= 47) {
                depth = 2560 - (effect->AnimationFrame - 47) * 320;
                if (depth < 0) {
                    depth = 0;
                }
            }
        }
        if (effect->AnimationFrame == 45) {
            for (i = 0; i < 10; i++) {
                if ((1 << i) & D_801D89F4) {
                    func_800D5774(i);
                }
            }
        }
        if (effect->AnimationFrame >= 55) {
            depth = 0;
            BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801D89F4), 0);
            D_800F5B70.r = 0;
            effect->StartFrame = -1;
        }
        ((HeatbuScreenFade*)&D_800F5B70)->depth = depth;
        effect->AnimationFrame++;
    }
}

void func_801B05CC(void) {
    HeatbuData* effect;
    s32 velocity;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleGetPartPosition(D_801D89F8, g_BattleModels[D_801D89F8].boneIndices[8], &D_801D89FC);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0214)];
    BattleEntityGetCenter(D_801D89F4, &effect->Pos);
    effect->Pos.vy = -0x600;
    effect->Scale = 0x800;
    effect->ScaleStep = 0x1000;
    effect->AngleStep = 0xA3D;
    velocity = -(effect->Pos.vy >> 1);
    effect->Velocity = velocity;
    effect->Acceleration = velocity * 3;
    effect->Velocity *= 2;
}

void func_801B06CC(s32 targetMask, s32 callbackArg) {
    D_801D89F0 = (Lv5DeathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0774, 0, 0, 0);
    BattleEffectRegister(func_801B05CC);
    D_801D89F4 = targetMask;
    D_801D89F8 = callbackArg;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x165);
}
