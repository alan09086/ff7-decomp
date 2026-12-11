//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Angle;
    /* 0x16 */ s16 Radius;
    /* 0x18 */ s16 Scale;
    /* 0x1A */ u16 Frame;
    /* 0x1C */ char pad1C[4];
} ShowerData; // size:0x20

extern s32 D_801C303C;
extern u16 D_801C3430;
extern SpriteRenderDesc D_801C3434;

extern u_long D_801B0DC4[];
extern SpriteRenderDesc D_801C3404;
void func_801B0C80(s32 targetMask, s32 callbackArg);
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ char pad14[4];
    /* 0x18 */ s16 Scale;
    /* 0x1A */ char pad1A[6];
} ScopeData;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0xE];
    /* 0x1A */ s16 Kind; // index into D_801C33FC
    /* 0x1C */ char pad1C[4];
} GesuiData; // size:0x20
extern u8 D_801C3454[2][0xC000];
extern void* D_801DB454;
extern u16 D_801C33F8[2];
extern SpriteAnim* D_801C33FC[2];
extern ScopeData g_BattleEffectSlots[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData; // size:0x20

void func_801B08A0(void);
void func_801B06FC(void);

void func_801B0D58(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0D58(targetMask, callbackArg); }

static void func_801B0020(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801DB454 = D_801C3454[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    GesuiData* effect;
    SpriteRenderDesc* desc;

    effect = (GesuiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->Kind == 0 ? 0x2000 : 0x3000, 0);
    D_801C33F8[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801C33F8 - 8);
    desc->frames = D_801C33FC[effect->Kind];
    D_801DB454 = func_800D4D90(desc, g_cDb->unk70, 12, D_801DB454);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801C33FC[effect->Kind]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B018C(void) {
    ScopeData* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, 0);
    D_801C3404.color.r = D_801C3404.color.g = D_801C3404.color.b =
        effect->AnimationFrame >= 0x16 ? (0x1E - (u8)effect->AnimationFrame) * 0x10 : 0x80;
    D_801DB454 = func_800D4D90(&D_801C3404, g_cDb->unk70, 12, D_801DB454);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Velocity.vy += 0xA;
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

s32 rand();
extern s16 D_801C341A;
extern SVECTOR D_801C3420;

void func_801B02B4(void) {
    MATRIX matrix;
    MATRIX rot;
    s32 flag;
    s16 i;
    s16 next;
    s16* frameSlot;
    u16 posX;
    s16 scale;
    s16 angle;
    s32 ret;
    s16 frame;
    ScopeData* effect;
    ScopeData* slot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    i = 0;
    do {
        matrix.m[2][i] = 0;
        matrix.m[1][i] = 0;
        matrix.m[0][i] = 0;
        next = i + 1;
        i = next;
    } while (next < 3);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    scale = effect->AnimationFrame * 0xC8 + 0x800;
    matrix.m[2][2] = scale;
    matrix.m[1][1] = scale;
    matrix.m[0][0] = scale;
    RotMatrixYXZ(&D_801C3420, &rot);
    MulMatrix(&matrix, &rot);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801C341A;
    *frameSlot = effect->AnimationFrame * 0x40;
    D_801DB454 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801DB454);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x23) {
            i = 0;
            do {
                slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B018C)];
                posX = (u16)effect->Pos.vx;
                slot->Pos.vy = 0;
                slot->Pos.vx = posX;
                slot->Pos.vz = (u16)effect->Pos.vz;
                angle = rand(posX) % 0x1000;
                slot->Velocity.vx = (s16)((u32)(rsin(angle) * 0xF) >> 0xA);
                slot->Velocity.vz = (s16)((u32)(rcos(angle) * 0xF) >> 0xA);
                ret = rand();
                slot->Velocity.vy = -0x96 - (ret % 50);
                next = i + 1;
                i = next;
                slot->Scale = ((rand(ret / 50) % 3) << 8) + 0x600;
            } while (next < 2);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B056C(void) {
    ShowerData* effect;
    SVECTOR pos;
    u16* frameSlot;
    s32 animFrame;

    effect = (ShowerData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    frameSlot = &D_801C3430;
    *frameSlot = effect->Frame;
    D_801DB454 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801DB454);
    pos.vx = (u16)effect->Pos.vx + ((rcos(effect->Angle) * effect->Radius) >> 12);
    pos.vy = (u16)effect->Pos.vy + ((rsin(effect->Angle) * effect->Radius) >> 12);
    pos.vz = (u16)effect->Pos.vz;
    BattleSetBillboardMatrix(&pos, effect->Scale, 0);
    D_801DB454 = func_800D4D90(&D_801C3434, g_cDb->unk70, 0xC, D_801DB454);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Angle += 0x100;
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (((s16)animFrame >> 1) == D_801C303C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B06FC(void) {
    SVECTOR rot;
    SVECTOR offset;
    MATRIX matrix;
    s32 flag;
    ShowerData* effect;
    ShowerData* child;
    s16 posX;
    s32 seed;
    s32 sine;
    s16 nextFrame;

    effect = (ShowerData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        posX = ((s32)(rsin(effect->AnimationFrame << 6) * 0x140) >> 0xC) + 0x140;
        child = (ShowerData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B056C)];
        child->Pos.vx = effect->Pos.vx;
        child->Pos.vy = effect->Pos.vy;
        child->Pos.vz = effect->Pos.vz;
        seed = (s32)((u16)effect->AnimationFrame << 0x10) >> 0x11;
        child->Scale = posX * 5;
        child->Radius = posX;
        child->Frame = seed;
        child->Angle = rand(seed) % 0x1000;
        offset.vx = 0;
        offset.vy = 0;
        offset.vz = effect->Scale;
        rot.vx = 0;
        sine = -rsin(effect->AnimationFrame * 0x88);
        if (sine < 0) {
            sine += 0xF;
        }
        rot.vy = sine >> 4;
        rot.vz = 0x200;
        RotMatrixZYX(&rot, &matrix);
        RotMatrixY((s32)effect->Angle, &matrix);
        matrix.t[2] = 0;
        matrix.t[1] = 0;
        matrix.t[0] = 0;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransSV(&offset, &child->Velocity, &flag);
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B08A0(void) {
    SVECTOR rotation;
    SVECTOR delta;
    MATRIX matrix;
    JinraiData* effect;
    ShowerData* child;
    s16 angle;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            child = (ShowerData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B06FC)];
            child->Angle = ratan2(effect->Pos.vx - effect->SourcePos.vx, effect->Pos.vz - effect->SourcePos.vz);
            child->Pos.vx = effect->SourcePos.vx;
            child->Pos.vy = effect->SourcePos.vy;
            child->Pos.vz = effect->SourcePos.vz;
            delta.vx = (u16)effect->Pos.vx - (u16)child->Pos.vx;
            delta.vz = (u16)effect->Pos.vz - (u16)child->Pos.vz;
            child->Scale = SquareRoot0(delta.vx * delta.vx + delta.vz * delta.vz) / 24;
        }
        if (effect->AnimationFrame == 32) {
            func_800BBA84(0x10B, effect->TargetIndex, 0);
        }
        if (effect->AnimationFrame == 48) {
            child = (ShowerData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B02B4)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
        }
        angle = effect->AnimationFrame;
        if ((u16)angle - 41U < 7) {
            angle = angle * 512 - 0x5400;
            child = (ShowerData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
            BattleGetPartPosition(effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &child->Pos);
            child->Pos.vx += (rcos(angle) * 800) >> 12;
            child->Pos.vy += (rsin(angle) * 800) >> 12;
            child->Frame = 1;
            child = (ShowerData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
            BattleGetPartPosition(effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &child->Pos);
            child->Pos.vx += rand() % 600 - 300;
            child->Pos.vy += rand() % 600 - 300;
            child->Pos.vz += rand() % 600 - 300;
            child->Frame = 0;
        }
        if (effect->AnimationFrame == 90) {
            func_800D5774(effect->TargetIndex);
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 100) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0C80(s32 target, s32 callbackArg) {
    JinraiData* effect;

    effect = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B08A0)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
    func_800BBA84(0x11F, callbackArg, 0);
}

void func_801B0D58(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B0DC4, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0C80);
}
