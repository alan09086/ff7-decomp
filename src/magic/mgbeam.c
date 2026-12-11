//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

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

extern u8 D_800FA6D4;
extern SVECTOR D_801B3CD0;
extern MATRIX D_801CBD24;
extern VECTOR D_801B3CD8;
extern s32 D_801B3C60;
extern u16 D_801B3CCC[2];
extern u8 D_801B3D20[2][0xC000];
extern void* D_801CBD20;
extern Hari1000Data g_BattleEffectSlots[];
extern s32 D_801B1B58;
extern u16 D_801B3CF0;
extern VECTOR D_801B3CF4;
extern ModelRenderDesc D_801B3D04;
extern SVECTOR D_801B3D14;

void func_801B099C(s32 targetMask, s32 callbackArg);
void func_801B03DC(void);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B099C(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801CBD20 = D_801B3D20[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    MATRIX matrix;
    Hari1000Data* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801B3CD0, &matrix);
    MulMatrix0(&D_801CBD24, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801B3CD8);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801B3CCC[0] = effect->AnimationFrame % D_801B3C60;
    desc = (SpriteRenderDesc*)((u8*)D_801B3CCC - 8);
    D_801CBD20 = func_800D4D90(desc, g_cDb->unk70, 12, D_801CBD20);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B01D8(void) {
    Hari1000Data* effect;
    u16* animFrame;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x1000, effect->DepthBias);
    animFrame = &D_801B3CF0;
    *animFrame = (u16)effect->AnimationFrame;
    D_801CBD20 = func_800D4D90((SpriteRenderDesc*)((u8*)animFrame - 8), g_cDb->unk70, 12, D_801CBD20);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= D_801B1B58) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0294(void) {
    MATRIX matrix;
    char unused[0x20];
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801B3D14, &matrix);
    MulMatrix0(&D_801CBD24, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801B3CF4);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    D_801CBD20 = func_800D29D4(&D_801B3D04, (u32**)g_cDb->unk70, 0xC, D_801CBD20);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        if (++effect->AnimationFrame == 7) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B03DC(void) {
    s32 unused[2]; // Reserved local storage in the original frame.
    SVECTOR radial;
    SVECTOR velocity;
    SVECTOR forward;
    char unusedMatrix[0x20]; // Reserved matrix storage in the original frame.
    s32 flags;
    Hari1000Data* effect;
    Hari1000Data* spawn;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            forward.vx = 0;
            forward.vy = 0;
            forward.vz = 500;
            D_801CBD24.t[0] = effect->Pos.vx;
            D_801CBD24.t[1] = effect->Pos.vy;
            D_801CBD24.t[2] = effect->Pos.vz;
            SetRotMatrix(&D_801CBD24);
            SetTransMatrix(&D_801CBD24);
            RotTransSV(&forward, &effect->Pos, &flags);
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
            spawn->Pos.vx = effect->Pos.vx;
            spawn->Pos.vy = effect->Pos.vy;
            spawn->Pos.vz = effect->Pos.vz;
        }
        if (effect->AnimationFrame < 15) {
            D_801CBD24.t[0] = effect->Pos.vx;
            D_801CBD24.t[1] = effect->Pos.vy;
            D_801CBD24.t[2] = effect->Pos.vz;
            SetRotMatrix(&D_801CBD24);
            SetTransMatrix(&D_801CBD24);
            velocity.vx = (effect->Velocity.vx - effect->Pos.vx) / 8;
            velocity.vy = (effect->Velocity.vy - effect->Pos.vy) / 8;
            velocity.vz = (effect->Velocity.vz - effect->Pos.vz) / 8;
            for (i = 0; i < 3; i++) {
                spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0294)];
                radial.vx = rcos((effect->AnimationFrame << 9) + i * 1365) >> 5;
                radial.vy = rsin((effect->AnimationFrame << 9) + i * 1365) >> 5;
                radial.vz = rand() % 100 - 50;
                RotTransSV(&radial, &spawn->Pos, &flags);
                spawn->Velocity.vx = velocity.vx;
                spawn->Velocity.vy = velocity.vy;
                spawn->Velocity.vz = velocity.vz;
            }
        }
        if ((u32)((u16)effect->AnimationFrame - 9) < 19) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B01D8)];
            BattleGetPartPosition(effect->FrameIndex, g_BattleModels[D_800FA6D4].boneIndices[0], &spawn->Pos);
            spawn->Pos.vx += rand() % 800 - 400;
            spawn->Pos.vy += rand() % 800 - 400;
            spawn->Pos.vz += rand() % 800 - 400;
            spawn->Scale = 0x3000;
            spawn->DepthBias = -g_BattleModels[D_800FA6D4].collisionRadius;
        }
        if (effect->AnimationFrame == 15) {
            func_800D5774(effect->FrameIndex);
        }
        if (++effect->AnimationFrame == 40) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0864(s32 target, s32 source) {
    SVECTOR direction;
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B03DC)];
    BattleGetPartPosition(source, g_BattleModels[source].boneIndices[6], &effect->Pos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Velocity);
    effect->FrameIndex = target;
    direction.vx = (effect->Velocity.vx - effect->Pos.vx) / 8;
    direction.vy = (effect->Velocity.vy - effect->Pos.vy) / 8;
    direction.vz = (effect->Velocity.vz - effect->Pos.vz) / 8;
    BattleMatrixFromDirection(&direction, &D_801CBD24);
}

void func_800BBA84(u16 effectId, s32 callbackArg, s32 flags);
extern u_long D_801B0B14[];
extern u_long D_801B1C1C[];

void func_801B099C(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B1C1C, 0, 0, 0);
    BattleSetLoadTimToVram(D_801B0B14, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0864);
    func_800BBA84(0x65, callbackArg, 0);
}
