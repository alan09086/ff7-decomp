//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    char pad04[0x1C];
} ScopeData;
extern u_long D_801B0584[];
extern s32 D_801CE994;
extern s32 D_801CE998;
void func_801B0428(void);
extern ScopeData g_BattleEffectSlots[];

extern void* D_801CE98C;
extern char D_801B698C[];
extern char D_801C298C[];
extern s32* D_801CE990;
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    s16 Radius;
    s16 Diameter;
    s16 YOffset;
    s16 Height;
    s16 Scale;
    char pad16[2];
    s16 PuffIndex;
    char pad1A[6];
} AyasiiEmitterData;
typedef struct {
    SVECTOR Pos;
    s16 Scale;
    char padA[6];
} KusaiBillboard;
extern KusaiBillboard D_801CE99C[];
extern SpriteRenderDesc D_801B6980;
void func_801B0074(void);
void func_801B0190(void);

void func_801B04E4(s32 targetMask);

static void func_801B0000(void) {
    D_801CE98C = g_dbIndex == 0 ? D_801B698C : D_801C298C;
    if (g_BattleEffectCount < 2) {
        *D_801CE990 = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B04E4(targetMask); }

void func_801B0074(void) {
    AyasiiEmitterData* effect;
    s32 i;
    s32 n;

    effect = (AyasiiEmitterData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    D_801B6980.frameIndex = effect->AnimationFrame;
    n = effect->PuffIndex;
    for (i = 0; i < 4; i++) {
        BattleSetBillboardMatrix(&D_801CE99C[n].Pos, D_801CE99C[n].Scale, -(D_801CE99C[n].Scale >> 2));
        D_801CE98C = func_800D4D90(&D_801B6980, g_cDb->unk70, 12, D_801CE98C);
        n++;
        if (n >= 222) {
            n = 0;
        }
    }
    if (effect->AnimationFrame > 10) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B0190(void) {
    AyasiiEmitterData* slots;
    AyasiiEmitterData* effect;
    s32 n;
    s32 i;
    s32 r;
    s32 child;

    if (D_80062D98 != 0) {
        return;
    }
    slots = (AyasiiEmitterData*)g_BattleEffectSlots;
    effect = &slots[g_BattleEffectCursor];
    if ((u32)((u16)effect->AnimationFrame - 2) < 0x1F) {
        n = D_801CE998;
        child = BattleEffectRegister(func_801B0074);
        slots[child].PuffIndex = n;
        for (i = 0; i < 4; i++) {
            r = rand() % 0x1000 + 0x800;
            D_801CE99C[n].Pos.vx = effect->Pos.vx + rand() % effect->Diameter - effect->Radius;
            D_801CE99C[n].Pos.vy = effect->Pos.vy - rand() % effect->Height + effect->YOffset;
            D_801CE99C[n].Pos.vz = effect->Pos.vz + rand() % effect->Diameter - effect->Radius;
            D_801CE99C[n].Scale = effect->Scale * r >> 12;
            n++;
            if (n >= 222) {
                n = 0;
            }
        }
        D_801CE998 = n;
    }
    if (effect->AnimationFrame == 0x28) {
        for (i = 0; i < 10; i++) {
            if ((1 << i) & D_801CE994) {
                func_800D5774(i);
            }
        }
    }
    if (effect->AnimationFrame >= 0x30) {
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
