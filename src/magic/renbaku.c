//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern VECTOR D_801D9B44;
extern SVECTOR g_BattleCameraPos;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ char pad10[8];
    /* 0x18 */ s16 unk18;
    /* 0x1A */ char pad1A[6];
} Lv5DeathData; // size:0x20

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 Angle;
    /* 0x0E */ s16 AngleStep;
    /* 0x10 */ s16 Spread;
    /* 0x12 */ s16 Range;
    /* 0x14 */ s16 Scale;
    /* 0x16 */ s16 pad16;
    /* 0x18 */ s16 Radius;
    /* 0x1A */ s16 pad1A[3];
} RenbakuData; // size:0x20

extern SVECTOR D_801D9B3C;
extern VECTOR D_801D9B54;
extern VECTOR D_801D9B64;

extern SVECTOR D_801D917C[311];
extern SVECTOR D_801D9B34;
extern SpriteRenderDesc D_801C1160;
extern Lv5DeathData g_BattleEffectSlots[];
extern u_long D_801B0948[];
extern s32 D_801D9174;
extern s32 D_801D9178;
extern void* D_801D916C;
extern char D_801C116C[];
extern char D_801CD16C[];
extern Lv5DeathData* D_801D9170;

void func_801B067C(void);
void func_801B08C4(s32 targetMask);

static void func_801B0000(void) {
    D_801D916C = g_dbIndex == 0 ? D_801C116C : D_801CD16C;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801D9170 = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B08C4(targetMask); }

void func_801B0074(void) {
    s32 delta[3];
    SVECTOR* point;
    Lv5DeathData* effect;
    s32 index;
    s32 pointIndex;
    s32 count;
    s32 length;
    u16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    count = 0;
    D_801C1160.frameIndex = effect->AnimationFrame;
    index = effect->unk18;
    pointIndex = index;
    for (; count < 4; count++) {
        index++;
        if (D_80062D98 == 0) {
            delta[0] = D_801D9B34.vx - D_801D917C[pointIndex].vx;
            delta[1] = D_801D9B34.vy - D_801D917C[pointIndex].vy;
            delta[2] = D_801D9B34.vz - D_801D917C[pointIndex].vz;
            length = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)((VECTOR*)delta, (VECTOR*)delta)) >> 5;
            D_801D917C[pointIndex].vx = (u16)D_801D917C[pointIndex].vx + ((length * delta[0]) >> 12);
            D_801D917C[pointIndex].vy = (u16)D_801D917C[pointIndex].vy + ((length * delta[1]) >> 12);
            D_801D917C[pointIndex].vz = (u16)D_801D917C[pointIndex].vz + ((length * delta[2]) >> 12);
        }
        point = &D_801D917C[pointIndex];
        scale = (u16)D_801D917C[pointIndex].pad;
        pointIndex++;
        BattleSetBillboardMatrix(point, (s32)(scale << 16) >> 16, -((s32)(scale << 16) >> 19));
        D_801D916C = func_800D4D90(&D_801C1160, (u_long**)g_cDb->unk70, 0xC, D_801D916C);
        if (index >= 311) {
            pointIndex = 0;
            index = 0;
        }
    }
    if (effect->AnimationFrame >= 7) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B02D0(void) {
    s32 unused[10]; // Original stack reservation.
    RenbakuData* effect;
    Lv5DeathData* particle;
    SVECTOR* center;
    s32 sine;
    s32 index;
    s32 pointIndex;
    s32 i;
    s32 scale;

    if (D_80062D98 == 0) {
        effect = (RenbakuData*)&g_BattleEffectSlots[g_BattleEffectCursor];
        if ((u32)((u16)effect->AnimationFrame - 2) < 33) {
            index = D_801D9178;
            i = 0;
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
            particle->unk18 = index;
            pointIndex = index;
            for (; i < 4; i++) {
                scale = rand() % 4096 + 2048;
                D_801D917C[pointIndex].vx = (u16)effect->Pos.vx + rand() % effect->Range - (u16)effect->Spread;
                D_801D917C[pointIndex].vy = (u16)effect->Pos.vy + rand() % effect->Range - (u16)effect->Spread;
                D_801D917C[pointIndex].vz = (u16)effect->Pos.vz + rand() % effect->Range - (u16)effect->Spread;
                D_801D917C[pointIndex].pad = (effect->Scale * scale) >> 12;
                index++;
                pointIndex++;
                if (index >= 311) {
                    pointIndex = 0;
                    index = 0;
                }
            }
            D_801D9178 = index;
            if (!(effect->AnimationFrame & 3)) {
                BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x7C);
            }
        }
        if (effect->AnimationFrame == 37) {
            for (i = 0; i < 10; i++) {
                if ((1 << i) & D_801D9174) {
                    func_800D5774(i);
                }
            }
        }
        if (effect->AnimationFrame >= 43) {
            effect->StartFrame = -1;
        }
        center = &D_801D9B3C;
        center->vy = 0;
        center->vx += D_801D9B64.vx;
        center->vz += D_801D9B64.vz;
        sine = rsin(effect->Angle);
        index = effect->Radius << 3;
        scale = (index * sine) >> 12;
        effect->Angle += effect->AngleStep;
        effect->Pos.vx = ((scale * D_801D9B54.vx) >> 12) + (u16)center->vx;
        effect->Pos.vz = ((scale * D_801D9B54.vz) >> 12) + (u16)center->vz;
        D_801D9B34 = effect->Pos;
        effect->AnimationFrame++;
    }
}

void func_801B067C(void) {
    RenbakuData* effect;
    SVECTOR offset;
    s32 unused[12]; // 48 bytes of frame that the function never uses
    s16 targetIndex;
    s32 roll;
    s32 distance;
    s32 speed;

    effect = (RenbakuData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    effect = (RenbakuData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B02D0)];
    BattleEntityGetCenter(D_801D9174, &effect->Pos);
    roll = rand();
    effect->Spread = 0x360;
    effect->Range = 0x6C0;
    effect->Scale = 0x170A;
    targetIndex = roll % 60 + 200;
    effect->AngleStep = targetIndex;
    effect->Angle = targetIndex;
    D_801D9B44.vx = effect->Pos.vx - g_BattleCameraPos.vx;
    D_801D9B44.vy = 0;
    D_801D9B44.vz = effect->Pos.vz - g_BattleCameraPos.vz;
    VectorNormal(&D_801D9B44, &D_801D9B44);
    distance = 0xEA0;
    offset.vx = effect->Pos.vx - ((D_801D9B44.vx * distance) >> 12);
    offset.vy = effect->Pos.vy;
    offset.vz = effect->Pos.vz - ((D_801D9B44.vz * distance) >> 12);
    speed = 0xF9;
    effect->Radius = speed;
    D_801D9B3C = offset;
    D_801D9B54.vy = 0;
    D_801D9B64.vy = 0;
    D_801D9B54.vx = -D_801D9B44.vz;
    D_801D9B54.vz = D_801D9B44.vx;
    D_801D9B64.vx = (s32)(D_801D9B44.vx * speed) >> 0xC;
    D_801D9B64.vz = (s32)(D_801D9B44.vz * speed) >> 0xC;
    effect->Pos = D_801D9B3C;
    D_801D9B34 = effect->Pos;
}

void func_801B08C4(s32 targetMask) {
    D_801D9170 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0948, 0, 0, 0);
    BattleEffectRegister(func_801B067C);
    D_801D9174 = targetMask;
    D_801D9178 = 0;
}
