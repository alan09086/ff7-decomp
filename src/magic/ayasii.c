//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    s16 Radius;
    s16 Diameter;
    s16 YOffset;
    s16 Height;
    s16 Scale;
    char pad16[10];
} AyasiiEmitterData;

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    char pad04[0x14];
    s16 ParticleIndex;
    char pad1A[6];
} ScopeData;
typedef struct {
    SVECTOR Pos;
    s16 Scale;
    char pad0A[6];
} AyasiiParticle;
extern SpriteRenderDesc D_801B6980;
extern AyasiiParticle D_801CE99C[222];

extern u_long D_801B0584[];
extern s32 D_801CE994;
extern s32 D_801CE998;
void func_801B0428(void);
extern ScopeData g_BattleEffectSlots[];

extern void* D_801CE98C;
extern char D_801B698C[];
extern char D_801C298C[];
extern s32* D_801CE990;

void func_801B04E4(s32 targetMask);

static void func_801B0000(void) {
    D_801CE98C = g_dbIndex == 0 ? D_801B698C : D_801C298C;
    if (g_BattleEffectCount < 2) {
        *D_801CE990 = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B04E4(targetMask); }

static void func_801B0074(void) {
    ScopeData* effect;
    s32 i;
    s32 offset;
    s16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801B6980.frameIndex = effect->AnimationFrame;
    offset = effect->ParticleIndex * sizeof(AyasiiParticle);
    for (i = 0; i < 4; i++) {
        scale = ((AyasiiParticle*)((u8*)D_801CE99C + offset))->Scale;
        BattleSetBillboardMatrix((SVECTOR*)((u8*)D_801CE99C + offset), scale, -(scale >> 2));
        offset += sizeof(AyasiiParticle);
        D_801CE98C = func_800D4D90(&D_801B6980, (u32**)g_cDb->unk70, 0xC, D_801CE98C);
        if (offset >= (s32)sizeof(D_801CE99C)) {
            offset = 0;
        }
    }
    if (effect->AnimationFrame >= 11) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

static void func_801B0190(void) {
    AyasiiEmitterData* effect;
    ScopeData* particle;
    s32 particleIndex;
    s32 i;
    s32 scale;

    if (D_80062D98 != 0) {
        return;
    }
    effect = (AyasiiEmitterData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if ((u32)((u16)effect->AnimationFrame - 2) < 31) {
        particleIndex = D_801CE998;
        particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
        particle->ParticleIndex = particleIndex;
        for (i = 0; i < 4; i++) {
            scale = rand() % 4096 + 2048;
            D_801CE99C[particleIndex].Pos.vx = effect->Pos.vx + rand() % effect->Diameter - effect->Radius;
            D_801CE99C[particleIndex].Pos.vy = effect->Pos.vy - rand() % effect->Height + effect->YOffset;
            D_801CE99C[particleIndex].Pos.vz = effect->Pos.vz + rand() % effect->Diameter - effect->Radius;
            D_801CE99C[particleIndex].Scale = (effect->Scale * scale) >> 12;
            if (++particleIndex >= 222) {
                particleIndex = 0;
            }
        }
        D_801CE998 = particleIndex;
    }
    if (effect->AnimationFrame == 40) {
        for (i = 0; i < 10; i++) {
            if ((1 << i) & D_801CE994) {
                func_800D5774(i);
            }
        }
    }
    if (effect->AnimationFrame >= 48) {
        effect->StartFrame = -1;
    }
    effect->AnimationFrame++;
}

void func_801B0428(void) {
    AyasiiEmitterData* effect;
    s32 slot;
    s32 halfY;

    effect = (AyasiiEmitterData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    slot = BattleEffectRegister(func_801B0190);
    effect = (AyasiiEmitterData*)&g_BattleEffectSlots[slot];
    BattleEntityGetCenter(D_801CE994, &effect->Pos);
    effect->Pos.vy = -0x540;
    effect->Radius = 0x8C0;
    effect->Diameter = 0x1180;
    effect->Scale = 0x27D2;
    halfY = (s32)((u16)effect->Pos.vy << 16) >> 17;
    halfY = -halfY;
    effect->YOffset = halfY;
    effect->Height = halfY * 3;
    effect->YOffset = (u16)effect->YOffset * 2;
}

void func_801B04E4(s32 targetMask) {
    D_801CE990 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0584, 0, 0, 0);
    BattleEffectRegister(func_801B0428);
    D_801CE994 = targetMask;
    D_801CE998 = 0;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0xA2);
}
