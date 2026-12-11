//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include <libc.h>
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
    /* 0x10 */ u16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ char pad16[2];
    /* 0x18 */ s16 unk18;
    /* 0x1A */ char pad1A[6];
} Lv5DeathData; // size:0x20

extern void* D_801D9110;
extern char D_801C1110[];
extern char D_801CD110[];
extern Lv5DeathData* D_801D9114;
extern s32 D_801D9118;
extern s32 D_801D911C;
extern u_long D_801B08E4[];
extern Lv5DeathData g_BattleEffectSlots[];
extern SpriteRenderDesc D_801C1104;
extern SpriteRenderDesc D_801C10F8;
extern SVECTOR D_801D9120[];

void func_801B02A4(void);
void func_801B0860(s32 targetMask);
void func_801B07A4(void);

static void func_801B0000(void) {
    D_801D9110 = g_dbIndex == 0 ? D_801C1110 : D_801CD110;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801D9114 = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B0860(targetMask); }

void func_801B0074(void) {
    Lv5DeathData* effect;
    SVECTOR* pos;
    s32 offset;
    s32 count;
    u16 packedDepth;
    s32 depth;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801C10F8.frameIndex = (u16)effect->AnimationFrame;
    offset = effect->unk18 * 8;
    for (count = 0; count <= 0; count++) {
        pos = (SVECTOR*)((u8*)D_801D9120 + offset);
        packedDepth = *(u16*)((u8*)D_801D9120 + 6 + offset);
        offset += 8;
        depth = (s32)(packedDepth << 0x10);
        BattleSetBillboardMatrix(pos, depth >> 0x10, -(depth >> 0x14));
        D_801D9110 = func_800D4D90(&D_801C10F8, g_cDb->unk70, 0xC, D_801D9110);
        if (offset >= 0xDE0) {
            offset = 0;
        }
    }
    if (effect->AnimationFrame >= 0xF) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B018C(void) {
    Lv5DeathData* effect;
    SVECTOR* entry;
    u16 scale;
    s32 offset;
    s32 count;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801C1104.frameIndex = effect->AnimationFrame;
    offset = effect->unk18 * 8;
    count = 0;
    do {
        entry = (SVECTOR*)((u8*)D_801D9120 + offset);
        scale = *(u16*)((u8*)D_801D9120 + offset + 6);
        offset += 8;
        BattleSetBillboardMatrix(entry, (s16)scale, -((s16)scale >> 4));
        D_801D9110 = func_800D4D90(&D_801C1104, g_cDb->unk70, 0xC, D_801D9110);
        if (offset >= 0xDE0) {
            offset = 0;
        }
        count++;
    } while (count <= 0);
    if (effect->AnimationFrame >= 7) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B02A4(void) {
    Lv5DeathData* effect;
    Lv5DeathData* spawned;
    s32 index;
    s32 particle;
    s32 count;
    s32 particleCount;
    s32 scale;
    s32 size;
    s32 x;
    s32 y;
    s32 z;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if ((u32)((u16)effect->AnimationFrame - 2) < 35) {
            index = D_801D911C;
            count = 0;
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
            spawned->unk18 = index;
            scale = (effect->unk14 << 12) / 180;
            particleCount = (rand() & 1) + 1;
            for (particle = index; count < particleCount; count++) {
                index++;
                size = rand() % 5120 + 0x800;
                x = rand() % effect->u.TargetIndex;
                D_801D9120[particle].vx = (u16)effect->Pos.vx + x - effect->Scale;
                y = rand() % effect->unk12;
                D_801D9120[particle].vy = (u16)effect->Pos.vy - y + effect->unk10;
                z = rand() % effect->u.TargetIndex;
                D_801D9120[particle].vz = (u16)effect->Pos.vz + z - effect->Scale;
                D_801D9120[particle].pad = (scale * size) >> 12;
                particle++;
                if (index >= 444) {
                    particle = 0;
                    index = 0;
                }
            }
            count = 0;
            g_BattleEffectSlots[BattleEffectRegister(func_801B018C)].unk18 = index;
            scale = (effect->unk14 << 12) / 200;
            particleCount = (rand() & 1) + 1;
            for (particle = index; count < particleCount; count++) {
                index++;
                size = rand() % 4352 + 0x700;
                x = rand() % effect->u.TargetIndex;
                D_801D9120[particle].vx = (u16)effect->Pos.vx + x - effect->Scale;
                y = rand() % effect->unk12;
                D_801D9120[particle].vy = (u16)effect->Pos.vy - y + effect->unk10;
                z = rand() % effect->u.TargetIndex;
                D_801D9120[particle].vz = (u16)effect->Pos.vz + z - effect->Scale;
                D_801D9120[particle].pad = (scale * size) >> 12;
                particle++;
                if (index >= 444) {
                    particle = 0;
                    index = 0;
                }
            }
            D_801D911C = index;
            if (!((u16)effect->AnimationFrame & 1)) {
                BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x7C);
            }
        }
        if (effect->AnimationFrame == 44) {
            for (count = 0; count < 10; count++) {
                if ((1 << count) & D_801D9118) {
                    func_800D5774(count);
                }
            }
        }
        if (effect->AnimationFrame >= 52) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B07A4(void) {
    Lv5DeathData* slot;
    s32 halfPosY;
    s32 negHalfPosY;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    slot->StartFrame = -1;
    slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B02A4)];
    BattleEntityGetCenter(D_801D9118, &slot->Pos);
    slot->Pos.vy = -0x540;
    slot->Scale = 0x9A0;
    slot->u.TargetIndex = 0x1340;
    slot->unk14 = 0x380;
    halfPosY = (s32)((u16)slot->Pos.vy << 0x10) >> 0x11;
    negHalfPosY = -halfPosY;
    slot->unk10 = (u16)negHalfPosY;
    slot->unk12 = negHalfPosY * 3;
    slot->unk10 *= 2;
}

void func_801B0860(s32 targetMask) {
    D_801D9114 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B08E4, 0, 0, 0);
    BattleEffectRegister(func_801B07A4);
    D_801D9118 = targetMask;
    D_801D911C = 0;
}
