//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    s16 HalfWidth;
    s16 Width;
    u16 HalfHeight;
    s16 Height;
    s16 unk14;
    s16 AngleStep;
    s16 Radius;
    s16 Angle;
    char pad1C[4];
} ScopeData;
void func_801B0074(void);
extern CVECTOR D_800F5B70;
void func_801B0218(void);
extern SVECTOR D_801CC84C;
extern u_long D_801B0794[];
extern s32 D_801CC844;
extern s32 D_801CC848;
void func_801B05EC(void);
extern ScopeData g_BattleEffectSlots[];

extern void* D_801CC83C;
extern char D_801B483C[];
extern char D_801C083C[];
extern s32* D_801CC840;

void func_801B06EC(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801CC83C = g_dbIndex == 0 ? D_801B483C : D_801C083C;
    if (g_BattleEffectCount < 2) {
        *D_801CC840 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B06EC(targetMask, callbackArg); }

extern CVECTOR D_801B4834;

void func_801B0074(void) {
    CVECTOR* color;
    ScopeData* effect;
    s16 frame;
    u8 brightness;
    s32 scale;
    s32 wave;
    s32 age;
    s32 displacement;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame >= 14) {
        brightness = -0x80 - (frame - 14) * 16;
    } else {
        brightness = 0x80;
    }
    color = &D_801B4834;
    D_801B4834.b = brightness;
    D_801B4834.g = brightness;
    color->r = brightness;
    scale = (u16)effect->unk14;
    BattleSetBillboardMatrix(&effect->Pos, (s16)scale, -((s32)(scale << 16) >> 18));
    D_801CC83C = func_800D4D90((SpriteRenderDesc*)(color - 1), (u_long**)g_cDb->unk70, 12, D_801CC83C);
    if (effect->AnimationFrame >= 22) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->HalfWidth;
        effect->Pos.vy += effect->Width;
        effect->Pos.vz += effect->HalfHeight;
        wave = (effect->Radius * rsin(effect->Angle)) >> 12;
        age = effect->AnimationFrame;
        displacement = wave - effect->Pos.pad;
        effect->Pos.pad = displacement;
        effect->Pos.vy -= displacement;
        effect->Radius += effect->Radius >> 4;
        effect->Angle += effect->Height;
        if (age < 13) {
            effect->unk14 += effect->AngleStep;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0218(void) {
    ScopeData* effect;
    ScopeData* particle;
    VECTOR direction;
    s32 x;
    s32 y;
    s32 z;
    s32 i;
    s16 fade;
    s32 bit;
    s32 radialScale;
    s32 fadeValue;
    u16* animationFrame;
    s32 frame;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if ((u32)((u16)effect->AnimationFrame - 2) < 38) {
            for (i = 0; i < 2; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
                particle->Pos = D_801CC84C;
                particle->Pos.pad = 0;
                x = effect->Pos.vx + rand() % effect->Width - effect->HalfWidth;
                y = effect->Pos.vy - rand() % effect->Height + (s16)effect->HalfHeight;
                z = effect->Pos.vz + rand() % effect->Width - effect->HalfWidth;
                direction.vx = x - D_801CC84C.vx;
                direction.vy = y - D_801CC84C.vy;
                direction.vz = z - D_801CC84C.vz;
                particle->HalfWidth = direction.vx / 21;
                particle->Width = direction.vy / 21;
                particle->HalfHeight = direction.vz / 21;
                particle->unk14 = 0;
                radialScale = rand() % 4096 + 2048;
                particle->AngleStep = ((effect->unk14 * radialScale) >> 12) / 13;
                particle->Radius = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&direction, &direction)) >> 5;
                particle->Angle = particle->Height = rand() % 96 + 220;
            }
        }
        frame = effect->AnimationFrame;
        if (frame < 8) {
            D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
            fade = effect->AnimationFrame * 128;
        } else if (frame < 52) {
            fade = 1024;
        } else {
            frame -= 52;
            frame <<= 7;
            fadeValue = 1024 - frame;
            fade = fadeValue;
            if ((s16)fadeValue < 0) {
                fade = 0;
            }
        }
        if (effect->AnimationFrame == 53) {
            for (i = 0, bit = 1; i < 10; i++) {
                if (D_801CC844 & (bit << i)) {
                    func_800D5774(i);
                }
            }
        }
        if (effect->AnimationFrame >= 60) {
            fade = 0;
            effect->StartFrame = -1;
        }
        D_800F5B74 = fade;
        animationFrame = (u16*)&effect->AnimationFrame;
        (*animationFrame)++;
    }
}

void func_801B05EC(void) {
    ScopeData* effect;
    ScopeData* slots;
    s32 slot;
    s32 halfHeight;

    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    BattleGetPartPosition(D_801CC848, g_BattleModels[D_801CC848].boneIndices[0], &D_801CC84C);
    slot = BattleEffectRegister(func_801B0218);
    slots = g_BattleEffectSlots;
    effect = &slots[slot];
    BattleEntityGetCenter(D_801CC844, &effect->Pos);
    effect->Pos.vy = -0x600;
    effect->HalfWidth = 0xA00;
    effect->Width = 0x1400;
    effect->unk14 = 0xA3D;
    halfHeight = -(effect->Pos.vy >> 1);
    effect->HalfHeight = halfHeight;
    effect->Height = halfHeight * 3;
    effect->HalfHeight *= 2;
}

void func_801B06EC(s32 targetMask, s32 callbackArg) {
    D_801CC840 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0794, 0, 0, 0);
    BattleEffectRegister(func_801B05EC);
    D_801CC844 = targetMask;
    D_801CC848 = callbackArg;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x16F);
}
