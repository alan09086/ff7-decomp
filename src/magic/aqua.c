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
    /* 0x10 */ s16 YOffset;
    /* 0x12 */ s16 YRange;
    /* 0x14 */ s16 ParticleScale;
    /* 0x16 */ char pad16[2];
    /* 0x18 */ s16 unk18;
    /* 0x1A */ char pad1A[6];
} Lv5DeathData; // size:0x20

typedef struct {
    /* 0x00 */ SVECTOR Pos;
    /* 0x08 */ u16 BaseScale;
    /* 0x0A */ u16 Scale;
    /* 0x0C */ u16 Growth;
    /* 0x0E */ u16 Shrink;
} AquaParticle;

extern CVECTOR D_800F5B70;
extern AquaParticle D_801D89A8[];
extern SpriteRenderDesc D_801C098C;

extern Lv5DeathData g_BattleEffectSlots[];
extern u_long D_801B0720[];
extern s32 D_801D89A0;
extern s32 D_801D89A4;
void func_801B05C4(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 XZRadius;
    /* 0x0E */ s16 ZRange;
    /* 0x10 */ s16 YOffset;
    /* 0x12 */ s16 YRange;
    /* 0x14 */ s16 Scale;
    /* 0x16 */ char pad16[0xA];
} AquaData; // size:0x20

void func_801B0254(void);

extern void* D_801D8998;
extern char D_801C0998[];
extern char D_801CC998[];
extern Lv5DeathData* D_801D899C;

void func_801B0680(s32 targetMask);

static void func_801B0000(void) {
    D_801D8998 = g_dbIndex == 0 ? D_801C0998 : D_801CC998;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801D899C = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B0680(targetMask); }

void func_801B0074(void) {
    Lv5DeathData* effect;
    u16* value;
    u16* first;
    s32 index;
    s32 loop;
    u16 scale;
    u16 sum;
    u16 difference;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    loop = 0;
    index = effect->unk18;
    value = &D_801D89A8[index].Scale;
    do {
        scale = *value;
        BattleSetBillboardMatrix(&D_801D89A8[index].Pos, (s16)scale, -((s16)scale >> 2));
        D_801D8998 = func_800D4D90(&D_801C098C, (u_long**)g_cDb->unk70, 0xC, D_801D8998);
        if (D_80062D98 == 0) {
            if (effect->AnimationFrame < 6) {
                sum = *value + D_801D89A8[index].Growth;
                *value = sum;
                if ((s16)sum >= 0x7001) {
                    *value = 0x7000;
                }
            } else if (effect->AnimationFrame >= 7) {
                difference = *value - D_801D89A8[index].Shrink;
                *value = difference;
                if ((s16)difference < 0) {
                    *value = 0;
                }
            } else {
                *value = D_801D89A8[index].BaseScale;
            }
        }
        value += 8;
        index++;
        first = &D_801D89A8[0].Scale;
        if ((s32)value >= (s32)first + (s32)sizeof(AquaParticle) * 0xDE) {
            value = first;
            index = 0;
        }
        loop++;
    } while (loop < 2);
    if (effect->AnimationFrame >= 0xD) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B0254(void) {
    s32 i;
    Lv5DeathData* effect;
    Lv5DeathData* newEffect;
    s32 index;
    s32 targetBit;
    s32 scale;
    s32 baseScale;
    s16 farDepth;
    s16* animationFrame;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if ((u32)((u16)effect->AnimationFrame - 2) < 31) {
            index = D_801D89A4;
            newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
            newEffect->unk18 = index;
            for (i = 0; i < 2; i++) {
                scale = rand() % 0x1000 + 0x800;
                D_801D89A8[index].Pos.vx = (u16)effect->Pos.vx + rand() % effect->u.TargetIndex - (u16)effect->Scale;
                D_801D89A8[index].Pos.vy = (u16)effect->Pos.vy - rand() % effect->YRange + (u16)effect->YOffset;
                D_801D89A8[index].Pos.vz = (u16)effect->Pos.vz + rand() % effect->u.TargetIndex - (u16)effect->Scale;
                baseScale = (effect->ParticleScale * scale) >> 12;
                D_801D89A8[index].Scale = 0;
                D_801D89A8[index].BaseScale = baseScale;
                D_801D89A8[index].Growth = baseScale / 6;
                D_801D89A8[index].Shrink = baseScale / 6;
                index++;
                if (index >= 0xDE) {
                    index = 0;
                }
            }
            D_801D89A4 = index;
        }
        if (effect->AnimationFrame < 8) {
            D_800F5B70.r = D_800F5B70.g = 0;
            D_800F5B70.b = 0x30;
            farDepth = effect->AnimationFrame * 0x180;
        } else {
            farDepth = 0xC00;
            if (effect->AnimationFrame >= 0x28) {
                farDepth = 0xC00 - (effect->AnimationFrame - 0x28) * 0x180;
                if ((s16)farDepth < 0) {
                    farDepth = 0;
                }
            }
        }
        if (effect->AnimationFrame == 0x28) {
            for (i = 0, targetBit = 1; i < 10; i++) {
                if (D_801D89A0 & (targetBit << i)) {
                    func_800D5774(i);
                }
            }
        }
        if (effect->AnimationFrame >= 0x30) {
            farDepth = 0;
            D_800F5B70.b = 0;
            effect->StartFrame = -1;
        }
        animationFrame = &effect->AnimationFrame;
        D_800F5B74 = farDepth;
        *animationFrame = *animationFrame + 1;
    }
}

void func_801B05C4(void) {
    Lv5DeathData* effect;
    s32 velocity;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0254)];
    BattleEntityGetCenter(D_801D89A0, &effect->Pos);
    effect->Pos.vy = -0x600;
    effect->Scale = 0xA00;
    effect->u.TargetIndex = 0x1400;
    effect->ParticleScale = 0xBB3;
    velocity = -(effect->Pos.vy >> 1);
    effect->YOffset = velocity;
    effect->YRange = velocity * 3;
    effect->YOffset = (u16)effect->YOffset * 2;
}

void func_801B0680(s32 targetMask) {
    D_801D899C = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0720, 0, 0, 0);
    BattleEffectRegister(func_801B05C4);
    D_801D89A0 = targetMask;
    D_801D89A4 = 0;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x9D);
}
