//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Rot;
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ char pad1A[6];
} BarrierData; // size:0x20

extern u8 D_801B6354[];
extern MATRIX D_801B670C;
extern u16 D_801B6734[];
extern void* D_801D6738;
extern u8 D_801B6738[2][MAGIC_PAGE_SIZE];
extern BarrierData g_BattleEffectSlots[];

void func_801B02B0(void);

static void func_801B0000(void) { func_801B02B0(); }

void func_801B0020(void) {
    BarrierData* barrier;
    s32* trans;
    u16* frameIndex;
    SpriteRenderDesc* desc;
    s16 nextFrame;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    trans = D_801B670C.t;
    *trans = barrier->TargetIndex * 4;
    D_801B670C.t[1] = barrier->unk6 * 4;
    D_801B670C.t[2] = ReadGeomScreen() * 4;
    trans -= 5;
    SetRotMatrix((MATRIX*)trans);
    SetTransMatrix((MATRIX*)trans);
    frameIndex = D_801B6734;
    desc = (SpriteRenderDesc*)((u8*)frameIndex - 8);
    desc->frameIndex = barrier->AnimationFrame;
    D_801D6738 = func_800D4D90(desc, (u32**)&g_cDb->unk4080[1], 0, D_801D6738);
    if (D_80062D98 == 0) {
        nextFrame = (u16)barrier->AnimationFrame + 1;
        barrier->AnimationFrame = nextFrame;
        if (nextFrame >= D_801B6354[0]) {
            barrier->StartFrame = -1;
        }
    }
}

void func_801B0020(void);

void func_801B0124(void) {
    BarrierData* barrier;
    BarrierData* spawn;
    s32 count;
    s32 rnd;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (barrier->AnimationFrame < 0x1E) {
            for (count = 0; count < 7; count++) {
                spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
                rnd = rand();
                spawn->TargetIndex = (rnd % 320) - 0xA0;
                spawn->unk6 = (rand() % 166) - 0x78;
            }
        } else {
            barrier->StartFrame = -1;
        }
        barrier->AnimationFrame = (u16)barrier->AnimationFrame + 1;
    }
}

static void func_801B0250(void) {
    BarrierData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D6738 = D_801B6738[barrier->AnimationFrame];
    barrier->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        barrier->StartFrame = -1;
    }
}

void func_801B0124(void);
extern u32 D_801B0310;

void func_801B02B0(void) {
    BattleSetLoadTimToVram(&D_801B0310, 0, 0, 0);
    BattleEffectRegister(func_801B0250);
    BattleEffectRegister(func_801B0124);
    BattleAkaoCommand(0x20, 0x40, 0x261);
}
