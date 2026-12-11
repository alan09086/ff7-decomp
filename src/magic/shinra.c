//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"

#include "../battle/battle.h"

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    s16 RotationY;
    char pad16[0xA];
} ShinraProjectileData;

extern SVECTOR D_801CC8C8;
extern s16 D_801CC8C4;
extern CVECTOR D_800F5B70;
extern s8 D_800FAFDC;
void func_801B01E8(void);
void func_801B0504(void);
void func_800BBA84(u16 sound, s32 callbackArg, s32 flags);
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ s16 Rotation;
    /* 0x16 */ char pad16[6];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern u8 D_801BC8C0[2][0x8000];
extern void* D_801CC8C0;
extern JinraiData g_BattleEffectSlots[];

extern EffectModel D_801BAD68;
extern VECTOR D_801BC894;
extern SVECTOR D_801BC8A4;
extern ModelRenderDesc D_801BC8AC;
extern s16 D_801BC890;
extern SVECTOR D_801BA5C8[];
extern SVECTOR D_801BA998[];
extern SVECTOR D_801B9048[];

void func_801B0950(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B0950(targetMask, callbackArg);
    return &D_801BAD68;
}

static void func_801B0028(void) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801CC8C0 = D_801BC8C0[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

extern SVECTOR D_801BC878;
extern s16 D_801BC88A;

void func_801B0088(void) {
    MATRIX rotMatrix;
    MATRIX viewMatrix;
    VECTOR scale;
    JinraiData* effect;
    s16 animFrame;
    s32 scaleValue;
    s16* angleSlot;

    angleSlot = &D_801BC88A;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801BC878, &rotMatrix);
    scaleValue = 0x6000 - (effect->AnimationFrame * 0x4B0);
    scale.vz = scaleValue;
    scale.vy = scaleValue;
    scale.vx = scaleValue;
    ScaleMatrix(&rotMatrix, &scale);
    rotMatrix.t[0] = (s32)effect->SourcePos.vx;
    rotMatrix.t[1] = (s32)effect->SourcePos.vy;
    rotMatrix.t[2] = (s32)effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotMatrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    SetFarColor(0, 0, 0);
    *angleSlot = 0x1000 - (effect->AnimationFrame * 0xC8);
    D_801CC8C0 = func_800D29D4((ModelRenderDesc*)((u8*)angleSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801CC8C0);
    if (D_80062D98 == 0) {
        animFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B01E8(void) {
    MATRIX rotMatrix;
    MATRIX viewMatrix;
    JinraiData* effect;
    s16* rotation;
    s16* color;
    VECTOR* scale;
    s16 frame;
    s16 i;
    SVECTOR* from;
    SVECTOR* to;
    SVECTOR* dest;
    SVECTOR* fromBase;
    SVECTOR* toBase;
    SVECTOR* destBase;

    rotation = &D_801BC8A4.vy;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    *rotation = effect->AnimationFrame * 64;
    RotMatrix((SVECTOR*)(rotation - 1), &rotMatrix);
    RotMatrixY(effect->Rotation, &rotMatrix);
    scale = &D_801BC894;
    ScaleMatrix(&rotMatrix, scale);
    rotMatrix.t[0] = effect->SourcePos.vx;
    rotMatrix.t[1] = effect->SourcePos.vy;
    rotMatrix.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotMatrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    SetFarColor(0, 0, 0);
    color = &D_801BC8AC.color;
    *color = D_801BC890;
    D_801CC8C0 = func_800D29D4((ModelRenderDesc*)((u8*)color - 10), (u32**)g_cDb->unk70, 12, D_801CC8C0);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 40) {
            D_801BC894.vx = D_801BC894.vy = D_801BC894.vz = (rsin(effect->AnimationFrame * 25) * 3600) >> 12;
        }
        frame = effect->AnimationFrame;
        if ((u32)((u16)frame - 45) < 25) {
            frame -= 45;
            if (frame < 4) {
                fromBase = D_801BA5C8;
                toBase = D_801BA998;
                destBase = D_801B9048;
                for (i = 0; i < 122; i++) {
                    from = fromBase + i;
                    to = toBase + i;
                    dest = destBase + i;
                    dest->vx = from->vx + (to->vx - from->vx) * frame / 4;
                    dest->vy = from->vy + (to->vy - from->vy) * frame / 4;
                    dest->vz = from->vz + (to->vz - from->vz) * frame / 4;
                }
            } else {
                D_801BC894.vy += 800;
            }
        }
        if (effect->AnimationFrame >= 70) {
            D_801BC894.vx = D_801BC894.vz -= 180;
        }
        if (effect->AnimationFrame == 80) {
            D_801BC8AC.flags |= 8;
        }
        if (++effect->AnimationFrame == 90) {
            effect->StartFrame = -1;
        }
    }
}

typedef struct {
    s16 Flash;
    s16 Ambient;
} ShinraScreenColor;

extern ShinraScreenColor D_801BC8BC;
extern s32 D_80163C74;
s32 func_800C4FC8(s16 red, s16 green, s16 blue);

static inline void ShinraUpdateColor(JinraiData* effect) {
    s16 next;

    if (effect->AnimationFrame < 0x1E) {
        D_801BC8BC.Ambient -= 8;
    }
    if (effect->AnimationFrame >= 0x1E && effect->AnimationFrame < 0x28) {
        D_801BC8BC.Ambient += 0x18;
    }
    if (effect->AnimationFrame >= 0x37) {
        D_801BC8BC.Ambient -= 8;
    }
    if (D_801BC8BC.Flash > 0) {
        D_801BC8BC.Flash -= 6;
    }
    next = effect->AnimationFrame + 1;
    effect->AnimationFrame = next;
    if (next == 0x56) {
        effect->StartFrame = -1;
    }
}

void func_801B0504(void) {
    JinraiData* effect;
    s16 x;

    x = D_801BC8BC.Flash + D_801BC8BC.Ambient;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (x >= 0xF1) {
        x = 0xF0;
    }
    D_80163C74 = func_800C4FC8(x, D_801BC8BC.Ambient, D_801BC8BC.Ambient);
    if (D_80062D98 == 0) {
        ShinraUpdateColor(effect);
    }
}

void func_801B0664(void) {
    s32 unused[14]; // 56 bytes of unused stack space in the original
    JinraiData* effect;
    ShinraProjectileData* spawn;
    s16 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 40) {
            BattleGetPartPosition(
                effect->CallbackArg, g_BattleModels[effect->CallbackArg].boneIndices[0], &effect->SourcePos);
            effect->SourcePos.vy -= 200;
            effect->Rotation = ratan2(D_801CC8C8.vx - effect->SourcePos.vx, D_801CC8C8.vz - effect->SourcePos.vz);
            spawn = (ShinraProjectileData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B01E8)];
            spawn->RotationY = effect->Rotation;
            spawn->Velocity.vx = (u32)(rsin(effect->Rotation) * 15) >> 9;
            spawn->Velocity.vz = (u32)(rcos(effect->Rotation) * 15) >> 9;
            spawn->Pos.vx = effect->SourcePos.vx;
            spawn->Pos.vy = effect->SourcePos.vy;
            spawn->Pos.vz = effect->SourcePos.vz;
            spawn->Pos.vx += spawn->Velocity.vx * 3;
            spawn->Pos.vz += spawn->Velocity.vz * 3;
            D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 24;
            BattleFixedPointRampUpdateInit(0x1000, 40);
            func_800BBA84(0x136, effect->CallbackArg, 0);
        }
        frame = effect->AnimationFrame;
        if ((u32)((u16)frame - 40) < 30 && (s16)(frame % 10) == 0) {
            spawn = (ShinraProjectileData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0088)];
            spawn->Pos.vx = effect->SourcePos.vx;
            spawn->Pos.vy = 0;
            spawn->Pos.vz = effect->SourcePos.vz;
        }
        if (effect->AnimationFrame == 85) {
            BattleEffectRegister(func_801B0504);
            func_800BBA84(0x176, effect->CallbackArg, 0);
        }
        if (effect->AnimationFrame == 155) {
            for (i = 0; i < 10; i++) {
                if ((D_801CC8C4 >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 185) {
            BattleFixedPointRampUpdateInit(0, 10);
            D_800FAFDC = 0;
            effect->StartFrame = -1;
        }
    }
}

void func_801B0664(void);
extern u_long D_801B09F0[];

void func_801B0950(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0028);
    BattleSetLoadTimToVram(D_801B09F0, 0, 0, 0);
    D_801CC8C4 = (s16)targetMask;
    BattleEntityGetCenter(targetMask, &D_801CC8C8);
    g_BattleEffectSlots[BattleEffectRegister(func_801B0664)].CallbackArg = (s16)callbackArg;
    D_800FAFDC = 1;
}
