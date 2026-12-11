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
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ char pad1A[6];
} Lv5DeathData;
extern u16 D_801BA3C4[2];
extern SpriteRenderDesc D_801BA3B0;
extern Lv5DeathData g_BattleEffectSlots[];

extern void* D_801D23C8;
extern char D_801BA3C8[];
extern char D_801C63C8[];
extern s32* D_801D23CC;

typedef struct {
    SVECTOR Pos;
    SVECTOR Offset;
    SVECTOR Velocity;
} GoblinParticle;

extern GoblinParticle D_801D23D8[222];

void func_801B0E64(s32 targetMask);
void func_801B05E4(void);
extern s32 D_801D23D0;
extern s32 D_801D23D4;
void BattleFixedPointRampReconfigure(s32 arg0);
void func_800D5138(s32 arg0);

static void func_801B0000(void) {
    D_801D23C8 = g_dbIndex == 0 ? D_801BA3C8 : D_801C63C8;
    if (g_BattleEffectCount < 2) {
        *D_801D23CC = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B0E64(targetMask); }

void func_801B0074(void) {
    Lv5DeathData* effect;
    s16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame != 0) {
        scale = (s16)effect->Scale >> 1;
    } else {
        scale = effect->Scale;
    }
    BattleSetBillboardMatrix(&effect->Pos, scale, 0);
    D_801D23C8 = func_800D4D90(&D_801BA3B0, g_cDb->unk70, 12, D_801D23C8);
    if (effect->AnimationFrame > 0) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if ((effect->unk18 == 2) || (effect->unk18 == 5)) {
            if (effect->AnimationFrame != 0) {
                BattleFixedPointRampReconfigure(1);
            } else {
                func_800D5138(1);
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B0188(void) {
    // Unused space retained for the original stack layout.
    char unused[16];
    s32* scratch;
    Lv5DeathData* effect;
    LINE_G2* line;
    SVECTOR* endpoint;
    s32 fade;
    s32 index;
    s32 i;
    long* depthCue;
    long* projectionFlags;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    scratch = (s32*)0x1F800000;
    depthCue = (long*)0x1F800004;
    projectionFlags = (long*)0x1F80000C;
    fade = effect->AnimationFrame << 9;
    line = D_801D23C8;
    SetFarColor(0, 0, 0);
    *(s32*)0x1F800010 = 0x1C1450;
    *(s32*)0x1F800014 = 0x6050F0;
    DpqColor((CVECTOR*)0x1F800010, fade, (CVECTOR*)0x1F800018);
    DpqColor((CVECTOR*)0x1F800014, fade, (CVECTOR*)0x1F80001C);
    ((CVECTOR*)0x1F800018)->cd = 0x52;
    index = effect->unk18;
    for (i = 0; i < 18; i++) {
        endpoint = (SVECTOR*)(scratch + 8);
        endpoint->vx = (u16)D_801D23D8[index].Pos.vx + (u16)D_801D23D8[index].Offset.vx;
        endpoint->vy = (u16)D_801D23D8[index].Pos.vy + (u16)D_801D23D8[index].Offset.vy;
        endpoint->vz = (u16)D_801D23D8[index].Pos.vz + (u16)D_801D23D8[index].Offset.vz;
        scratch[2] = RotTransPers(&D_801D23D8[index].Pos, (long*)&line->x0, depthCue, projectionFlags);
        RotTransPers(endpoint, (long*)&line->x1, depthCue, projectionFlags);
        setlen(line, 4);
        *(s32*)&line->r0 = scratch[6];
        *(s32*)&line->r1 = scratch[7];
        addPrim(&g_cDb->unk70[scratch[2] >> 2], line);
        if (D_80062D98 == 0) {
            D_801D23D8[index].Pos.vx += D_801D23D8[index].Velocity.vx;
            D_801D23D8[index].Pos.vy += D_801D23D8[index].Velocity.vy;
            D_801D23D8[index].Pos.vz += D_801D23D8[index].Velocity.vz;
        }
        index++;
        if (index >= 222) {
            index = 0;
        }
        line++;
    }
    D_801D23C8 = line;
    if (effect->AnimationFrame >= 8) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

static void func_801B0518(void) {
    Lv5DeathData* effect;
    SpriteRenderDesc* desc;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801BA3C4[0] = effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, (s16)effect->Scale, -((s16)effect->Scale >> 2));
    desc = (SpriteRenderDesc*)((u8*)D_801BA3C4 - 8);
    D_801D23C8 = func_800D4D90(desc, g_cDb->unk70, 12, D_801D23C8);
    if (effect->AnimationFrame >= 11) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B05E4(void) {
    VECTOR direction;
    VECTOR spread;
    Lv5DeathData* effect;
    Lv5DeathData* child;
    s32 index;
    s32 i;
    s32 sum;
    s32 speed;
    u16 frame;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if ((u32)((u16)effect->AnimationFrame - 1) < 7) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
            child->Pos.vx = effect->Pos.vx + rand() % effect->u.TargetIndex - effect->Scale;
            child->Pos.vy = effect->Pos.vy - rand() % effect->unk12 + effect->unk10;
            child->Pos.vz = effect->Pos.vz + rand() % effect->u.TargetIndex - effect->Scale;
            i = ((s16)effect->Scale << 12) / 400;
            index = rand() % 4096 + 2048;
            child->Scale = (i * index) >> 12;
            child->unk18 = effect->AnimationFrame;
        }
        frame = effect->AnimationFrame;
        if ((u32)(frame - 8) < 3) {
            if ((s16)frame == 9) {
                func_800D5138(1);
            }
            if (effect->AnimationFrame == 10) {
                BattleFixedPointRampReconfigure(4);
            }
            index = D_801D23D4;
            g_BattleEffectSlots[BattleEffectRegister(func_801B0188)].unk18 = index;
            spread.vx = rand() % effect->u.TargetIndex - (s16)effect->Scale;
            spread.vy = rand() % effect->u.TargetIndex - (s16)effect->Scale;
            spread.vz = rand() % effect->u.TargetIndex - (s16)effect->Scale;
            for (i = 0; i < 18; i++) {
                D_801D23D8[index].Pos = effect->Pos;
                direction.vx = rand() % effect->u.TargetIndex - (s16)effect->Scale + spread.vx;
                direction.vy = rand() % effect->u.TargetIndex - (s16)effect->Scale + spread.vy;
                direction.vz = rand() % effect->u.TargetIndex - (s16)effect->Scale + spread.vz;
                VectorNormal(&direction, &direction);
                sum = direction.vx + direction.vy + direction.vz;
                speed = effect->unk14 + (sum & 31);
                D_801D23D8[index].Offset.vx = (speed * direction.vx) >> 12;
                D_801D23D8[index].Offset.vy = (speed * direction.vy) >> 12;
                D_801D23D8[index].Offset.vz = (speed * direction.vz) >> 12;
                speed = sum < 0 ? effect->unk16 >> 1 : 0;
                speed += effect->unk16 + (sum & 15) + (direction.vx & 15);
                D_801D23D8[index].Velocity.vx = (speed * direction.vx) >> 12;
                D_801D23D8[index].Velocity.vy = (speed * direction.vy) >> 12;
                D_801D23D8[index].Velocity.vz = (speed * direction.vz) >> 12;
                D_801D23D8[index].Pos.vx += D_801D23D8[index].Offset.vy;
                D_801D23D8[index].Pos.vy += D_801D23D8[index].Velocity.vz;
                D_801D23D8[index].Pos.vz += D_801D23D8[index].Offset.vx;
                index++;
                if (index >= 222) {
                    index = 0;
                }
            }
            D_801D23D4 = index;
        }
        if (effect->AnimationFrame == 9) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0518)];
            child->Pos = effect->Pos;
            child->Scale = ((s16)effect->Scale << 12) / 350;
            if (effect->AnimationFrame == 9) {
                func_800D5774(D_801D23D0);
            }
        }
        if (effect->AnimationFrame >= 24) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0D14(void) {
    Lv5DeathData* effect;
    s32 scale;
    s32 halfPosY;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B05E4)];
    BattleGetPartPosition(D_801D23D0, g_BattleModels[D_801D23D0].boneIndices[0], &effect->Pos);
    scale = g_BattleModels[D_801D23D0].collisionRadius + 0xE0;
    if (scale >= 0x4F3) {
        scale = 0x4F2;
    }
    effect->Scale = scale;
    effect->u.TargetIndex = scale * 2;
    halfPosY = -(effect->Pos.vy >> 1);
    effect->unk10 = halfPosY;
    effect->unk12 = halfPosY * 3;
    effect->unk14 = (scale / 10) + 0x8C;
    effect->unk16 = (scale / 8) + 0x37;
}

void func_801B0D14(void);
extern u_long D_801B0F38[];

void func_801B0E64(s32 targetMask) {
    s32 count;
    s32 i;

    D_801D23CC = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0F38, 0, 0, 0);
    i = 0;
    count = 0;
    do {
        if ((targetMask >> i) & 1) {
            count += 1;
            if (count == 1) {
                D_801D23D0 = i;
            }
        }
        i += 1;
    } while (i < 0xA);
    BattleEffectRegister(func_801B0D14);
    D_801D23D4 = 0;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x9E);
}
