//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern SVECTOR D_801B0B14;
extern ModelRenderDesc D_801B0B04;
void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* matrix);

extern u8 D_801B0B1C[2][0x8000];
extern void* D_801C0B1C;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Scale;
    /* 0x16 */ s16 DepthBias;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 Rotation;
    /* 0x1C */ s16 FrameIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000Data; // size:0x20

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[4];
    /* 0x18 */ s16 TargetIndex;
    /* 0x1A */ char pad1A[6];
} OnpaTargetData; // size:0x20

extern Hari1000Data g_BattleEffectSlots[];

void func_801B02D0(void);
void func_801B059C(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B059C(targetMask, callbackArg); }

static void func_801B0020(void) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801C0B1C = D_801B0B1C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

extern s32 D_801B0898;
extern u16 D_801B0B00;

void func_801B0080(void) {
    Hari1000Data* effect;
    s16 animFrame;
    u16* frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = &D_801B0B00;
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    *frame = (u16)effect->AnimationFrame;
    D_801C0B1C = func_800D4D90((SpriteRenderDesc*)((u8*)frame - 8), (u32**)g_cDb->unk70, 0xC, D_801C0B1C);
    if (D_80062D98 == 0) {
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == D_801B0898) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0158(void) {
    MATRIX rotation;
    MATRIX view;
    MATRIX direction;
    VECTOR scale;
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleMatrixFromDirection(&effect->Velocity, &direction);
    RotMatrixYXZ(&D_801B0B14, &rotation);
    MulMatrix0(&direction, &rotation, &rotation);
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    D_801C0B1C = func_800D29D4(&D_801B0B04, g_cDb->unk70, 12, D_801C0B1C);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Scale += 400;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B02D0(void) {
    Hari1000Data* newEffect;
    Hari1000Data* cursorEffect;
    s16 frame;

    cursorEffect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (cursorEffect->AnimationFrame < 0xA) {
            newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0158)];
            newEffect->Pos.vx = (s16)(u16)cursorEffect->Pos.vx;
            newEffect->Pos.vy = (s16)(u16)cursorEffect->Pos.vy;
            newEffect->Pos.vz = (s16)(u16)cursorEffect->Pos.vz;
            newEffect->Velocity.vx = (cursorEffect->Velocity.vx - cursorEffect->Pos.vx) / 20;
            newEffect->Velocity.vy = (cursorEffect->Velocity.vy - cursorEffect->Pos.vy) / 20;
            newEffect->Velocity.vz = (cursorEffect->Velocity.vz - cursorEffect->Pos.vz) / 20;
            newEffect->Scale = 0x800;
        }
        if ((u32)((u16)cursorEffect->AnimationFrame - 0x10) < 9U) {
            newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0080)];
            newEffect->Velocity.vx = (s16)((u32)(rcos((cursorEffect->AnimationFrame << 9) - 0x2400) * 0xF) >> 0xA);
            newEffect->Velocity.vy = (s16)((u32)(rsin((cursorEffect->AnimationFrame << 9) - 0x2400) * 0xF) >> 0xA);
            newEffect->Pos.vx = (u16)cursorEffect->Velocity.vx + (newEffect->Velocity.vx * 0xA);
            newEffect->Pos.vy = (u16)cursorEffect->Velocity.vy + (newEffect->Velocity.vy * 0xA);
            newEffect->Pos.vz = (s16)(u16)cursorEffect->Velocity.vz;
        }
        frame = (u16)cursorEffect->AnimationFrame + 1;
        cursorEffect->AnimationFrame = frame;
        if (frame == 0x18) {
            func_800D5774((u32)cursorEffect->unk18);
            cursorEffect->StartFrame = -1;
        }
    }
}

void func_801B04DC(s32 target, s32 callbackArg) {
    char pad[8];
    OnpaTargetData* effect;

    effect = (OnpaTargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B02D0)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);

void func_801B059C(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B04DC);
    func_800BBA84(0x118, callbackArg, 0x40);
}
