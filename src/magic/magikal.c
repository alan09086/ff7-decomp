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

extern void* D_801D89AC;
extern char D_801C09AC[];
extern char D_801CC9AC[];
extern Lv5DeathData* D_801D89B0;

void func_801B068C(s32 targetMask, s32 callbackArg);

extern u_long D_801B0734[];
extern s32 D_801D89B4;
extern s32 D_801D89B8;
void func_801B058C(void);
extern Lv5DeathData g_BattleEffectSlots[];
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    s16 Scale;
    s16 ScaleStep;
    char pad18[8];
} HeatbuSpriteData;
extern CVECTOR D_801C09A4;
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
} HeatbuData;
extern SVECTOR D_801D89BC;
typedef struct {
    CVECTOR Color;
    s16 Depth;
} MagikalScreenFade;
extern CVECTOR D_800F5B70;
void func_801B0214(void);

static void func_801B0000(void) {
    D_801D89AC = g_dbIndex == 0 ? D_801C09AC : D_801CC9AC;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801D89B0 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B068C(targetMask, callbackArg); }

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
    color = &D_801C09A4;
    color->r = color->g = color->b = brightness;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, -(effect->Scale >> 2));
    desc = (SpriteRenderDesc*)((u8*)color - 4);
    D_801D89AC = func_800D4D90(desc, g_cDb->unk70, 12, D_801D89AC);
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
    HeatbuSpriteData* sprite;
    s32 x;
    s32 y;
    s32 z;
    s32 i;
    s16 fade;
    s32 fadeValue;
    s32 random;
    s32 frame;

    if (D_80062D98 != 0) {
        return;
    }
    effect = (HeatbuData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if ((u16)effect->AnimationFrame >= 2 && (u16)effect->AnimationFrame < 33) {
        for (i = 0; i < 1; i++) {
            sprite = (HeatbuSpriteData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
            sprite->Pos = D_801D89BC;
            x = effect->Pos.vx + rand() % effect->ScaleStep - effect->Scale;
            y = effect->Pos.vy - rand() % effect->Acceleration + (s16)effect->Velocity;
            z = effect->Pos.vz + rand() % effect->ScaleStep - effect->Scale;
            sprite->Velocity.vx = (x - D_801D89BC.vx) / 17;
            sprite->Velocity.vy = (y - D_801D89BC.vy) / 9;
            sprite->Velocity.vz = (z - D_801D89BC.vz) / 17;
            if (sprite->Velocity.vy > 0) {
                sprite->Velocity.vy = -sprite->Velocity.vy;
            }
            sprite->Scale = 0;
            random = rand() % 0x1000;
            sprite->ScaleStep = ((effect->AngleStep * (random + 0x800)) >> 12) / 11;
        }
    }
    frame = effect->AnimationFrame;
    if (frame < 8) {
        D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
        fade = effect->AnimationFrame * 256;
    } else if (frame < 47) {
        fade = 0x800;
    } else {
        frame -= 47;
        frame <<= 8;
        fadeValue = 0x800 - frame;
        fade = fadeValue;
        if ((s16)fadeValue < 0) {
            fade = 0;
        }
    }
    if (effect->AnimationFrame == 45) {
        for (i = 0; i < 10; i++) {
            if ((1 << i) & D_801D89B4) {
                func_800D5774(i);
            }
        }
    }
    if (effect->AnimationFrame >= 55) {
        fade = 0;
        effect->StartFrame = -1;
    }
    ((MagikalScreenFade*)&D_800F5B70)->Depth = fade;
    effect->AnimationFrame++;
}

void func_801B058C(void) {
    HeatbuData* effect;
    s32 velocity;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleGetPartPosition(D_801D89B8, g_BattleModels[D_801D89B8].boneIndices[8], &D_801D89BC);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0214)];
    BattleEntityGetCenter(D_801D89B4, &effect->Pos);
    effect->Pos.vy = -0x600;
    effect->Scale = 0x800;
    effect->ScaleStep = 0x1000;
    effect->AngleStep = 0xA3D;
    velocity = -(effect->Pos.vy >> 1);
    effect->Velocity = velocity;
    effect->Acceleration = velocity * 3;
    effect->Velocity *= 2;
}

void func_801B068C(s32 targetMask, s32 callbackArg) {
    D_801D89B0 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0734, 0, 0, 0);
    BattleEffectRegister(func_801B058C);
    D_801D89B4 = targetMask;
    D_801D89B8 = callbackArg;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x9C);
}
