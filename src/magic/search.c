//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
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
extern s32 D_801B4994[];
extern s32 D_801B4D78[];
extern s16 D_801B5418;
extern ModelRenderDesc D_801B541C;
extern MATRIX D_801B543C;
extern SVECTOR D_801B5434;
s32 func_801B022C(void);
void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_801B05A0(void);

extern s32 D_801B5280;
extern u16 D_801B5414[2];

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

extern u8 D_801B545C[2][0xC000];
extern void* D_801CD45C;
extern Hari1000Data g_BattleEffectSlots[];

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801CD45C = D_801B545C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(SVECTOR* pos, SVECTOR* rot, s16 scale) {
    MATRIX rotation;
    MATRIX matrix = {0};
    VECTOR translation;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = scale;
    MulMatrix(&matrix, &g_BattleWorldView.m);
    RotMatrixYXZ(rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
}

static void func_801B0170(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1800, 0);
    D_801B5414[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801B5414 - 8);
    D_801CD45C = func_800D4D90(desc, g_cDb->unk70, 12, D_801CD45C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801B5280) {
            effect->StartFrame = -1;
        }
    }
}

// The integer callback signature preserves the original return-register liveness.
// The effect scheduler ignores its return value.
s32 func_801B022C(void) {
    MATRIX matrix;
    MATRIX unusedMatrix;
    SVECTOR rotation;
    SVECTOR particleRotation;
    SVECTOR offset;
    VECTOR scale;
    long flag;
    Hari1000Data* effect;
    Hari1000Data* particle;
    s16 direction;
    ModelRenderDesc* desc;
    s16* color;
    s16 shade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    direction = (effect->DepthBias >> 1) * 2 - 1;
    particleRotation.vx = rotation.vx = (rsin(effect->AnimationFrame << 8) / 40) * direction;
    particleRotation.vy = rotation.vy = (rsin(effect->AnimationFrame << 7) >> 5) * direction;
    particleRotation.vz = rotation.vz = 0;
    rotation.vx -= 0x400;
    RotMatrixYXZ(&rotation, &matrix);
    MulMatrix0(&D_801B543C, &matrix, &matrix);
    scale.vy = effect->Scale;
    scale.vx = scale.vz = !(effect->DepthBias & 1) ? 0x1400 : 0x1E00;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    desc = &D_801B541C;
    desc->model = !(effect->DepthBias & 1) ? D_801B4D78 : D_801B4994;
    color = &desc->color;
    if (!(effect->DepthBias & 1)) {
        shade = 0x1000 - D_801B5418 * 32;
    } else {
        shade = 0x1000 - D_801B5418 * 24;
    }
    *color = shade;
    D_801CD45C = func_800D29D4(&D_801B541C, g_cDb->unk70, 12, D_801CD45C);
    if (D_80062D98 == 0) {
        if (!(effect->DepthBias & 1)) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0170)];
            particle->Pos.vx = (u16)effect->Pos.vx;
            particle->Pos.vy = (u16)effect->Pos.vy;
            particle->Pos.vz = (u16)effect->Pos.vz;
            offset.vy = offset.vx = 0;
            offset.vz = effect->FrameIndex;
            RotMatrixYXZ(&particleRotation, &matrix);
            MulMatrix0(&D_801B543C, &matrix, &matrix);
            matrix.t[0] = particle->Pos.vx;
            matrix.t[1] = particle->Pos.vy;
            matrix.t[2] = particle->Pos.vz;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&offset, &particle->Pos, &flag);
            particle->Velocity.vx = 0;
            particle->Velocity.vy = (u16)effect->Velocity.vy;
            particle->Velocity.vz = 0;
        }
        if (effect->AnimationFrame < 8) {
            D_801B5418++;
        }
        if (effect->AnimationFrame >= 0x19) {
            D_801B5418--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B05A0(void) {
    s32 unused[12]; // 48 bytes of frame that the function never uses
    Hari1000Data* effect;
    Hari1000Data* slot;
    s16 deltaX;
    s16 deltaY;
    s16 deltaZ;
    s16 distance;
    s16 animFrame;
    s16 count;
    s16 nextCount;
    s32 yaw;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            deltaX = (u16)effect->Velocity.vx - (u16)effect->Pos.vx;
            D_801B5434.vx = deltaX;
            deltaY = (u16)effect->Velocity.vy - (u16)effect->Pos.vy;
            D_801B5434.vy = deltaY;
            deltaZ = (u16)effect->Velocity.vz - (u16)effect->Pos.vz;
            count = 0;
            D_801B5434.vz = deltaZ;
            distance = SquareRoot0((deltaX * deltaX) + (deltaY * deltaY) + (deltaZ * deltaZ));
            do {
                slot = &g_BattleEffectSlots[BattleEffectRegister((void (*)(void))func_801B022C)];
                slot->Pos.vx = (s16)(u16)effect->Pos.vx;
                slot->Pos.vy = (s16)(u16)effect->Pos.vy;
                slot->Pos.vz = (s16)(u16)effect->Pos.vz;
                yaw = ratan2(effect->Velocity.vx - effect->Pos.vx, effect->Velocity.vz - effect->Pos.vz);
                nextCount = count + 1;
                slot->DepthBias = count;
                count = nextCount;
                slot->Velocity.vy = (s16)yaw;
                slot->FrameIndex = distance;
                slot->Scale = (distance * 0x1500) / 2800;
            } while (nextCount < 4);
        }
        if (effect->AnimationFrame == 0x10) {
            func_800D5774((u32)effect->unk18);
        }
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0x28) {
            effect->StartFrame = -1;
            BattleFixedPointRampUpdateInit(0, 0xA);
        }
    }
}

void func_801B07B0(s32 targetMask, s32 callbackArg) {
    JinraiData* effect;
    SVECTOR direction;

    effect = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B05A0)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->SourcePos);
    BattleGetPartPosition(targetMask, g_BattleModels[targetMask].boneIndices[0], &effect->Pos);
    direction.vx = effect->Pos.vx - effect->SourcePos.vx;
    direction.vy = effect->Pos.vy - effect->SourcePos.vy;
    direction.vz = effect->Pos.vz - effect->SourcePos.vz;
    BattleMatrixFromDirection(&direction, &D_801B543C);
    ((Hari1000Data*)effect)->unk18 = targetMask;
}

void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_800BBA84(u16 sound, s32 callbackArg, s32 flags);
void func_801B07B0(s32 targetMask, s32 callbackArg);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B0954[];

void func_801B08B4(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B0954, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B07B0);
    D_800F5B72 = 0;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    BattleFixedPointRampUpdateInit(0x400, 0xA);
    func_800BBA84(0x62, callbackArg, 0x40);
}
