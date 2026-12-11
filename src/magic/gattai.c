//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 RemainingFrames;
    /* 0x06 */ char pad06[0x1A];
} GattaiData; // size:0x20

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 D_801621F2;
    /* 0x04 */ s16 D_801621F4;
    /* 0x06 */ s16 D_801621F6; // player idx? 0, 1 or 2. See func_800D0C80
    /* 0x08 */ char pad08[0x18];
} GattaiDetachedData; // size:0x20

extern GattaiData g_BattleEffectSlots[];
extern GattaiDetachedData g_BattleDetachedSlots[];

static void func_801B0000(void) {
    if (g_BattleEffectSlots[g_BattleEffectCursor].RemainingFrames == 0) {
        g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    }
    g_BattleEffectSlots[g_BattleEffectCursor].RemainingFrames--;
}

s32 BattleDetachedRegister(void (*callback)(void));
void func_800BBA40(s32 arg0);
extern void D_800C55B8(void);
extern u8 D_80151922;
extern u8 D_801524BE;
extern u8 D_8015305A;
extern s8 g_BattleModelFadeFrames;

s32 func_801B007C(s32 arg0, s32 arg1) {
    s32 detachedSlot;

    g_BattleEffectSlots[BattleEffectRegister(func_801B0000)].RemainingFrames = 0x1E;
    detachedSlot = BattleDetachedRegister(D_800C55B8);
    g_BattleDetachedSlots[detachedSlot].D_801621F4 = 0x10;
    g_BattleDetachedSlots[detachedSlot].D_801621F6 = arg1;
    g_BattleDetachedSlots[detachedSlot].D_801621F2 = 0x100;
    g_BattleModelFadeFrames = 0xE;
    func_800BBA40(0x29);
    if (arg1 == 0) {
        u8* flags = &D_801524BE;

        *flags |= 2;
        D_8015305A |= 2;
    }
    if (arg1 == 1) {
        u8* flags = &D_80151922;

        *flags |= 2;
        D_8015305A |= 2;
    }
    if (arg1 == 2) {
        u8* flags = &D_80151922;

        *flags |= 2;
        D_801524BE |= 2;
    }
    return 0;
}
