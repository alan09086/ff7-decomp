//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include <libc.h>
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

extern s16 D_801E6BDC;
extern s16 D_801D6B6C;
extern s8 D_800FAFDC;

extern ModelRenderDesc D_801D6ADC;
extern SVECTOR D_801D6AEC;

extern SVECTOR D_801D6B54;
extern s16 D_801D6A3C;
extern ModelRenderDesc D_801D6B5C;

typedef struct {
    /* 0x00 */ s16 Opcode;
    /* 0x02 */ s16 FramesLeft;
    /* 0x04 */ union {
        struct {
            /* 0x04 */ s32 Distance; // to the other path
            /* 0x08 */ s32 DistanceStep;
        } dolly;
        struct {
            /* 0x04 */ s32 Progress; // 0 to 0x1000
            /* 0x08 */ s32 ProgressStep;
        } ease;
    } u;
    /* 0x0C */ s16 ActorIndex;
    /* 0x0E */ s16 PartIndex;
    /* 0x10 */ SVECTOR Pos;
    /* 0x18 */ SVECTOR StartPos; // the acceleration for CAM_OP_ACCEL_TO
    /* 0x20 */ SVECTOR Step;     // the whole displacement for CAM_OP_EASE_TO
    /* 0x28 */ s16 Curve;
} MagicCameraPath; // size:0x2C

extern MagicCameraPath D_801D6B78;
extern MagicCameraPath D_801D6BA4;
extern MagicCameraPath* D_801D6BD0;
extern MagicCameraPath* D_801D6BD4;
extern s16 D_80162084;

extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;
extern void* D_801D6AB0[2];

extern s16 D_801E6C08[2];
extern u16 D_801D6B08[2];
extern s32 D_801D6354;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern void* D_801E6BD8;
extern s32 D_801D5EA8;
extern u16 D_801D6ACC[2];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ union {
        SVECTOR velocity; // dust, smoke
        struct {
            /* 0x0C */ s16 unk0C;
            /* 0x0E */ s16 Angle;
        } stars;
        struct {
            /* 0x0C */ s16* Script;
            /* 0x10 */ MATRIX* SceneMatrix;
        } camera;
    } u;
    /* 0x14 */ s16 Scale; // the camera effect keeps the caster index here
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s32 unk1C;
} Choco0Data; // size:0x20

extern Choco0Data g_BattleEffectSlots[];

void func_801B2A50(s32 targetMask, s32 callbackArg);
void func_801B018C(void);

static void func_801B0040(s32 targetMask, s32 callbackArg) { func_801B2A50(targetMask, callbackArg); }

static s32 func_801B0060(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801E6C08[-word - 1];
    }
    return word;
}

static s32 func_801B009C(s32 value, s32 curve) {
    const s32 original = value;
    s32 iterations;
    s32 i;

    if (curve > 0) {
        iterations = curve >> 8;
        for (i = 0; i < iterations; i++) {
            value = rsin(value / 4);
        }
    } else {
        curve = -curve;
        iterations = curve >> 8;
        value = 0x1000 - value;
        for (i = 0; i < iterations; i++) {
            value = rsin(value / 4);
        }
        value = 0x1000 - value;
    }
    iterations = (curve & 0xFF) + 1;
    value = (value * iterations + original * (0x100 - iterations)) >> 8;
    return value;
}

void func_801B018C(void) {
    Choco0Data* effect;
    SVECTOR* delta;
    SVECTOR* otherEnd;
    VECTOR* worldPos;
    s32 i;
    u16 command;
    s32 t;
    u8 unused[0x100];
    s32 flag;

    otherEnd = (SVECTOR*)0x1F800008;
    worldPos = (VECTOR*)0x1F800010;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    delta = (SVECTOR*)0x1F800000;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801D6B78.ActorIndex = -1;
            D_801D6BA4.ActorIndex = -1;
            D_801D6B78.FramesLeft = 0;
            D_801D6BA4.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801D6B78.FramesLeft == 0 || D_801D6BA4.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801D6BD0 = &D_801D6B78;
                D_801D6BD4 = &D_801D6BA4;
            } else {
                D_801D6BD0 = &D_801D6BA4;
                D_801D6BD4 = &D_801D6B78;
            }
            D_801D6BD0->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801D6BD0->Opcode) {
            case CAM_OP_SET_POS:
                D_801D6BD0->Pos.vx = *effect->u.camera.Script++;
                D_801D6BD0->Pos.vy = *effect->u.camera.Script++;
                D_801D6BD0->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801D6BD0->FramesLeft = func_801B0060(&effect->u.camera.Script);
                D_801D6BD0->Step.vx = (*effect->u.camera.Script++ - D_801D6BD0->Pos.vx) / D_801D6BD0->FramesLeft;
                D_801D6BD0->Step.vy = (*effect->u.camera.Script++ - D_801D6BD0->Pos.vy) / D_801D6BD0->FramesLeft;
                D_801D6BD0->Step.vz = (*effect->u.camera.Script++ - D_801D6BD0->Pos.vz) / D_801D6BD0->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801D6BD4->Pos.vx - D_801D6BD0->Pos.vx;
                delta->vy = D_801D6BD4->Pos.vy - D_801D6BD0->Pos.vy;
                delta->vz = D_801D6BD4->Pos.vz - D_801D6BD0->Pos.vz;
                D_801D6BD0->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801D6BD0->StartPos = D_801D6BD0->Pos;
                D_801D6BD0->FramesLeft = func_801B0060(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801D6BD0->Step.vx = (delta->vx - D_801D6BD0->Pos.vx) / D_801D6BD0->FramesLeft;
                D_801D6BD0->Step.vy = (delta->vy - D_801D6BD0->Pos.vy) / D_801D6BD0->FramesLeft;
                D_801D6BD0->Step.vz = (delta->vz - D_801D6BD0->Pos.vz) / D_801D6BD0->FramesLeft;
                if (D_801D6BD4->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801D6BD4->Pos.vx + D_801D6BD4->Step.vx * D_801D6BD4->FramesLeft;
                    otherEnd->vy = D_801D6BD4->Pos.vy + D_801D6BD4->Step.vy * D_801D6BD4->FramesLeft;
                    otherEnd->vz = D_801D6BD4->Pos.vz + D_801D6BD4->Step.vz * D_801D6BD4->FramesLeft;
                } else {
                    otherEnd->vx = D_801D6BD4->Pos.vx;
                    otherEnd->vy = D_801D6BD4->Pos.vy;
                    otherEnd->vz = D_801D6BD4->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801D6BD0->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801D6BD0->u.dolly.Distance) /
                    D_801D6BD0->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801D6BD0->FramesLeft = func_801B0060(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801D6BD0->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801D6BD0->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801D6BD0->Pos.vz;
                D_801D6BD0->StartPos.vx = ((delta->vx - D_801D6BD0->Step.vx * D_801D6BD0->FramesLeft) * 2) /
                                          (D_801D6BD0->FramesLeft * D_801D6BD0->FramesLeft);
                D_801D6BD0->StartPos.vy = ((delta->vy - D_801D6BD0->Step.vy * D_801D6BD0->FramesLeft) * 2) /
                                          (D_801D6BD0->FramesLeft * D_801D6BD0->FramesLeft);
                D_801D6BD0->StartPos.vz = ((delta->vz - D_801D6BD0->Step.vz * D_801D6BD0->FramesLeft) * 2) /
                                          (D_801D6BD0->FramesLeft * D_801D6BD0->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801D6BD0->FramesLeft = func_801B0060(&effect->u.camera.Script);
                D_801D6BD0->Curve = *effect->u.camera.Script++;
                D_801D6BD0->u.ease.Progress = 0;
                D_801D6BD0->StartPos.vx = D_801D6BD0->Pos.vx;
                D_801D6BD0->StartPos.vy = D_801D6BD0->Pos.vy;
                D_801D6BD0->StartPos.vz = D_801D6BD0->Pos.vz;
                D_801D6BD0->u.ease.ProgressStep = 0x1000 / D_801D6BD0->FramesLeft;
                D_801D6BD0->Step.vx = *effect->u.camera.Script++ - D_801D6BD0->Pos.vx;
                D_801D6BD0->Step.vy = *effect->u.camera.Script++ - D_801D6BD0->Pos.vy;
                D_801D6BD0->Step.vz = *effect->u.camera.Script++ - D_801D6BD0->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801D6BD0->ActorIndex = *effect->u.camera.Script++;
                if (D_801D6BD0->ActorIndex == 0) {
                    D_801D6BD0->ActorIndex = effect->Scale;
                }
                D_801D6BD0->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801D6BD0->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 9:
                D_801D6BD0->FramesLeft = func_801B0060(&effect->u.camera.Script);
                break;
            case 8:
                D_80162084 = *effect->u.camera.Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801D6BD0 = &D_801D6B78;
        D_801D6BD4 = &D_801D6BA4;
        for (i = 0; i < 2; i++) {
            switch (D_801D6BD0->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801D6BD0->Step.vx += D_801D6BD0->StartPos.vx;
                D_801D6BD0->Step.vy += D_801D6BD0->StartPos.vy;
                D_801D6BD0->Step.vz += D_801D6BD0->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801D6BD0->Pos.vx += D_801D6BD0->Step.vx;
                D_801D6BD0->Pos.vy += D_801D6BD0->Step.vy;
                D_801D6BD0->Pos.vz += D_801D6BD0->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801D6BD0->StartPos.vx += D_801D6BD0->Step.vx;
                D_801D6BD0->StartPos.vy += D_801D6BD0->Step.vy;
                D_801D6BD0->StartPos.vz += D_801D6BD0->Step.vz;
                D_801D6BD0->u.dolly.Distance += D_801D6BD0->u.dolly.DistanceStep;
                worldPos->vx = D_801D6BD4->Pos.vx - D_801D6BD0->StartPos.vx;
                worldPos->vy = D_801D6BD4->Pos.vy - D_801D6BD0->StartPos.vy;
                worldPos->vz = D_801D6BD4->Pos.vz - D_801D6BD0->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801D6BD0->Pos.vx = D_801D6BD4->Pos.vx - ((delta->vx * D_801D6BD0->u.dolly.Distance) >> 12);
                D_801D6BD0->Pos.vy = D_801D6BD4->Pos.vy - ((delta->vy * D_801D6BD0->u.dolly.Distance) >> 12);
                D_801D6BD0->Pos.vz = D_801D6BD4->Pos.vz - ((delta->vz * D_801D6BD0->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801D6BD0->u.ease.Progress += D_801D6BD0->u.ease.ProgressStep;
                t = func_801B009C(t, D_801D6BD0->Curve);
                D_801D6BD0->Pos.vx = D_801D6BD0->StartPos.vx + ((D_801D6BD0->Step.vx * t) >> 12);
                D_801D6BD0->Pos.vy = D_801D6BD0->StartPos.vy + ((D_801D6BD0->Step.vy * t) >> 12);
                D_801D6BD0->Pos.vz = D_801D6BD0->StartPos.vz + ((D_801D6BD0->Step.vz * t) >> 12);
                break;
            }
            D_801D6BD0->FramesLeft--;
            D_801D6BD0 = &D_801D6BA4;
            D_801D6BD4 = &D_801D6B78;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801D6B78.Opcode != 9) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801D6B78.ActorIndex == -1) {
                RotTrans(&D_801D6B78.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801D6B78.Pos, worldPos);
                if (D_801D6B78.PartIndex != -1) {
                    BattleGetPartPosition(D_801D6B78.ActorIndex, D_801D6B78.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801D6B78.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801D6B78.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801D6B78.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801D6BA4.Opcode != 9) {
            if (D_801D6BA4.ActorIndex == -1) {
                RotTrans(&D_801D6BA4.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801D6BA4.Pos, worldPos);
                if (D_801D6BA4.PartIndex != -1) {
                    BattleGetPartPosition(D_801D6BA4.ActorIndex, D_801D6BA4.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801D6BA4.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801D6BA4.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801D6BA4.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801D6B78.Opcode != 9) {
            g_BattleCameraPos = D_801D6B78.Pos;
        }
        if (D_801D6BA4.Opcode != 9) {
            g_BattleCameraTarget = D_801D6BA4.Pos;
        }
    }
}

static void func_801B11C0(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B018C)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

static void func_801B1224(void) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E6BD8 = D_801D6AB0[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

s32 func_800C4FC8(s16 r, s16 g, s16 b);
extern s32 D_80163C74;

void func_801B1288(void) {
    Choco0Data* effect;
    s16 frame;
    s16 nextFrame;
    s32 phase;
    s16 spread;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    phase = 0x3C - (frame * 3);
    spread = phase * 4;
    if ((phase << 0x12) < 0) {
        spread = 0;
    }
    D_80163C74 = func_800C4FC8((s16)((0x3C - frame) * 4), spread, spread);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

extern SpriteRenderDesc D_801D6AB8;

void func_801B1344(void) {
    Choco0Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x1000, 0);
    D_801E6BD8 = func_800D4D90(&D_801D6AB8, (u32**)g_cDb->unk70, 0xC, D_801E6BD8);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->u.velocity.vx;
        effect->Pos.vy += effect->u.velocity.vy;
        effect->Pos.vz += effect->u.velocity.vz;
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0xA) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B141C(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801D6ACC[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D6ACC - 8);
    D_801E6BD8 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E6BD8);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D5EA8) {
            effect->StartFrame = -1;
        }
    }
}

extern s32 D_801D5CB0;
extern u16 D_801D6AD8;

void func_801B14D4(void) {
    MATRIX rotation;
    MATRIX scale;
    Choco0Data* effect;
    SpriteRenderDesc* desc;
    u16* frameSlot;
    s32 flag;
    s16 i;
    s16 nextFrame;
    s32 unused[2]; // 8 bytes of frame that the function never uses

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 3; i++) {
        scale.m[2][i] = 0;
        scale.m[1][i] = 0;
        scale.m[0][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)scale.t, &flag);
    scale.m[2][2] = 0x3000;
    scale.m[1][1] = 0x3000;
    scale.m[0][0] = 0x3000;
    RotMatrixYXZ(&effect->u.velocity, &rotation);
    MulMatrix(&scale, &rotation);
    SetRotMatrix(&scale);
    SetTransMatrix(&scale);
    frameSlot = &D_801D6AD8;
    *frameSlot = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == D_801D5CB0) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1620(void) {
    SVECTOR rotation;
    SVECTOR position;
    MATRIX matrix;
    s32 flag;
    Choco0Data* effect;
    Choco0Data* child;
    s16 i;
    s16 angle;
    s16 radius;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->unk18, -400);
    SetFarColor(0, 0, 0);
    D_801E6BD8 = func_800D29D4(&D_801D6ADC, (u32**)g_cDb->unk70, 12, D_801E6BD8);
    if (!D_80062D98) {
        if (effect->AnimationFrame < 60) {
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1344)];
                child->Pos.vx = effect->Pos.vx;
                child->Pos.vy = effect->Pos.vy;
                child->Pos.vz = effect->Pos.vz;
                rotation.vx = rand() % 1600 - 800;
                rotation.vy = rand() % 1600 - 800;
                rotation.vz = 0;
                RotMatrixZYX(&rotation, &matrix);
                matrix.t[2] = 0;
                matrix.t[1] = 0;
                matrix.t[0] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&D_801D6AEC, &child->u.velocity, &flag);
                child->Pos.vx += -child->u.velocity.vx * 10;
                child->Pos.vy += -child->u.velocity.vy * 10;
                child->Pos.vz += -child->u.velocity.vz * 10;
            }
            if (!(rand() & 3)) {
                angle = rand() % 4096;
                radius = effect->unk18 / 5 + 200;
                position.vx = (u16)effect->Pos.vx + ((rcos(angle) * radius) >> 12);
                position.vy = (u16)effect->Pos.vy + ((rsin(angle) * radius) >> 12);
                position.vz = effect->Pos.vz;
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B14D4)];
                child->Pos.vx = position.vx;
                child->Pos.vy = position.vy;
                child->Pos.vz = position.vz;
                child->u.velocity.vx = 0;
                child->u.velocity.vy = 0;
                child->u.velocity.vz = rand() % 800 + 0x670;
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B141C)];
                child->Pos.vx = position.vx;
                child->Pos.vy = position.vy;
                child->Pos.vz = position.vz;
            }
        }
        if (effect->AnimationFrame < 70) {
            effect->unk18 += 80;
        } else {
            effect->unk18 -= 40;
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 110) {
            effect->StartFrame = -1;
        }
    }
}

extern s32 D_801D6100;
extern u16 D_801D6AFC;

void func_801B1A1C(void) {
    Choco0Data* effect;
    SVECTOR billboardPos;
    u16* frameSlot;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    billboardPos.vx = (u16)effect->Pos.vx + ((rsin(effect->Scale) * effect->unk18) >> 12);
    billboardPos.vz = (u16)effect->Pos.vz + ((rcos(effect->Scale) * effect->unk18) >> 12);
    billboardPos.vy = (u16)effect->Pos.vy;
    BattleSetBillboardMatrix(&billboardPos, effect->unk1A, 0);
    frameSlot = &D_801D6AFC;
    *frameSlot = effect->AnimationFrame;
    D_801E6BD8 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 12, D_801E6BD8);
    if (D_80062D98 == 0) {
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->u.velocity.vy;
        effect->Scale = (u16)effect->Scale - 0x40;
        effect->unk18 = (u16)effect->unk18 + 0x28;
        effect->u.velocity.vy = (u16)effect->u.velocity.vy - 0x28;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == D_801D6100) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B1B6C(void) {
    Choco0Data* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801D6B08[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D6B08 - 8);
    D_801E6BD8 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E6BD8);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->u.velocity.vx;
        effect->Pos.vy += effect->u.velocity.vy;
        effect->Pos.vz += effect->u.velocity.vz;
        effect->u.velocity.vy -= 50;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D6354) {
            effect->StartFrame = -1;
        }
    }
}

extern VECTOR D_801D6B0C;
extern ModelRenderDesc D_801D6B1C;

void func_801B1C60(void) {
    MATRIX rotation;
    MATRIX transform;
    SVECTOR angles;
    Choco0Data* effect;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    angles.vx = (u16)effect->AnimationFrame << 8;
    angles.vy = (u16)effect->AnimationFrame << 8;
    angles.vz = 0;
    RotMatrixYXZ(&angles, &rotation);
    ScaleMatrix(&rotation, &D_801D6B0C);
    rotation.t[0] = (s32)effect->Pos.vx;
    rotation.t[1] = (s32)effect->Pos.vy;
    rotation.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &transform);
    SetRotMatrix(&transform);
    SetTransMatrix(&transform);
    SetFarColor(0, 0, 0);
    D_801E6BD8 = func_800D29D4(&D_801D6B1C, (u32**)g_cDb->unk70, 0xC, D_801E6BD8);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1D88(void) {
    Choco0Data* effect;
    Choco0Data* spark;
    s16 nextFrame;
    s32 offsetY;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (!(effect->AnimationFrame & 1)) {
            spark = &g_BattleEffectSlots[BattleEffectRegister(func_801B1B6C)];
            spark->Pos.vx = effect->Pos.vx;
            spark->Pos.vz = effect->Pos.vz + (rand() % 800) - 0x190;
            offsetY = -rand();
            spark->u.velocity.vx = 0x64;
            spark->u.velocity.vy = -0x190;
            spark->Pos.vy = offsetY % 0x190;
            spark->u.velocity.vz = -0x190 - (rand() % 200);
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0xA) {
            effect->StartFrame = -1;
        }
    }
}

extern s32 D_801D6B30;
extern SVECTOR D_801D6B3C;
extern ModelRenderDesc D_801D6B44;

void func_801B1F04(void) {
    MATRIX local;
    MATRIX world;
    Choco0Data* effect;
    Choco0Data* child;
    s16 nextFrame;
    s32* frameSlot;
    u16 posZ;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D6B3C, &local);
    frameSlot = &D_801D6B30;
    *frameSlot = effect->AnimationFrame * 0x640;
    ScaleMatrix(&local, (VECTOR*)((u8*)frameSlot - 4));
    local.t[0] = (s32)effect->Pos.vx;
    local.t[1] = (s32)effect->Pos.vy;
    local.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &local, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    SetFarColor(0, 0, 0);
    D_801E6BD8 = func_800D29D4(&D_801D6B44, (u32**)g_cDb->unk70, 0xC, D_801E6BD8);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0xF) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1D88)];
            child->Pos.vx = 0x7D0;
            frame = effect->AnimationFrame;
            posZ = (u16)effect->Pos.vz;
            child->Pos.vy = 0;
            child->Pos.vz = posZ + (frame * 0x320);
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B2098(void) {
    MATRIX rotation;
    MATRIX transform;
    s32 unused; // 4 bytes of frame that the function never uses
    Choco0Data* effect;
    s16 nextFrame;
    VECTOR scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D6B54, &rotation);
    scale.vz = D_801D6A3C;
    scale.vy = 0x5000;
    scale.vx = D_801D6A3C;
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = (s32)effect->Pos.vx;
    rotation.t[1] = (s32)effect->Pos.vy;
    rotation.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &transform);
    SetRotMatrix(&transform);
    SetTransMatrix(&transform);
    SetFarColor(0, 0, 0);
    D_801E6BD8 = func_800D29D4(&D_801D6B5C, (u32**)g_cDb->unk70, 0xC, D_801E6BD8);
    if (D_80062D98 == 0) {
        effect->Pos.vz = (u16)effect->Pos.vz + 0x2BA;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0xA) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B21C8(void) {
    Choco0Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x46) {
            D_801D6B6C += 1;
        }
        g_BattleCameraTarget.vy += -D_801D6B6C / 2 + (effect->AnimationFrame % 2) * D_801D6B6C;
        g_BattleCameraPos.vy += -D_801D6B6C / 2 + (effect->AnimationFrame % 2) * D_801D6B6C;
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x46) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B22EC(void) {
    u8 unused[0x38]; // Reserved by the original animation controller.
    Choco0Data* effect;
    Choco0Data* child;
    s16 i;
    s16 nextFrame;
    u16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1620)];
            child->Pos.vx = (u16)effect->Pos.vx;
            child->Pos.vy = (u16)effect->Pos.vy;
            child->Pos.vz = (u16)effect->Pos.vz;
            child->unk18 = 0;
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0x13D;
            AkaoExec();
        }
        if (effect->AnimationFrame < 70) {
            if (effect->AnimationFrame < 40) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1A1C)];
                child->Pos.vx = (u16)effect->Pos.vx;
                child->Pos.vy = -400;
                child->Pos.vz = (u16)effect->Pos.vz;
                child->u.velocity.vy = -50;
                child->Scale = rand() % 2048 - 1024;
                child->unk18 = rand() % 1000 + 500;
                child->unk1A = 0x3000;
            } else {
                for (i = 0; i < 2; i++) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1A1C)];
                    child->Pos.vx = (u16)effect->Pos.vx;
                    child->Pos.vy = -400;
                    child->Pos.vz = (u16)effect->Pos.vz;
                    child->u.velocity.vy = -50;
                    child->Scale = rand() % 2048 - 1024;
                    child->unk18 = rand() % 3000 + 1000;
                    child->unk1A = 0x4000;
                }
            }
        }
        if (effect->AnimationFrame == 70) {
            BattleEffectRegister(func_801B1288);
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1C60)];
            child->Pos.vx = (u16)effect->Pos.vx;
            child->Pos.vy = (u16)effect->Pos.vy;
            child->Pos.vz = (u16)effect->Pos.vz;
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0x182;
            AkaoExec();
            g_AkaoCmd.opcode = 0x29;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0x241;
            AkaoExec();
        }
        if (effect->AnimationFrame == 110) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1F04)];
            child->Pos.vx = (u16)effect->Pos.vx;
            child->Pos.vy = (u16)effect->Pos.vy;
            child->Pos.vz = (u16)effect->Pos.vz;
        }
        if (effect->AnimationFrame == 130) {
            g_AkaoCmd.opcode = 0x2A;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0x13E;
            AkaoExec();
        }
        frame = effect->AnimationFrame;
        if ((u32)(frame - 130) < 60) {
            if ((s16)((s16)frame % 10) == 0) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2098)];
                child->Pos.vx = (u16)effect->Pos.vx;
                child->Pos.vy = (u16)effect->Pos.vy;
                child->Pos.vz = (u16)effect->Pos.vz;
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2098)];
                child->Pos.vx = (u16)effect->Pos.vx;
                child->Pos.vy = (u16)effect->Pos.vy;
                child->Pos.vz = (u16)effect->Pos.vz - 6995;
            }
            if (!(rand() & 1)) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B14D4)];
                child->Pos.vx = 1000;
                child->Pos.vy = (u16)effect->Pos.vy + rand() % 1000 - 500;
                child->Pos.vz = rand() % 4000 - 2000;
                child->u.velocity.vx = 0;
                child->u.velocity.vy = 0;
                child->u.velocity.vz = rand() % 1024 - 1536;
            }
            for (i = 0; i < 3; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1B6C)];
                child->Pos.vx = rand() % 600 + 1600;
                child->Pos.vz = rand() % 4000 - 1000;
                child->Pos.vy = -rand() % 400;
                child->u.velocity.vx = 0;
                child->u.velocity.vy = -200;
                child->u.velocity.vz = rand() % 100 + 400;
            }
            if (effect->AnimationFrame >= 170) {
                D_801D6A3C = (u16)D_801D6A3C - 600;
            }
        }
        if (effect->AnimationFrame == 180) {
            for (i = 0; i < 10; i++) {
                if ((D_801E6BDC >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 200) {
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0;
            AkaoExec();
            D_800FAFDC = 0;
            effect->StartFrame = -1;
        }
    }
}

void func_801B21C8(); // extern
void func_801B22EC(); // extern
extern u32 D_801B2B88;
extern s16 D_801D6A40;
extern SVECTOR D_801D6B70;
extern SVECTOR D_801E6BE0;
extern s32 D_801E6BFC;
extern s32 D_801E6C00;
extern s32 D_801E6C04;

void func_801B2A50(s32 targetMask, s32 callbackArg) {
    Choco0Data* slot;
    s32* frameSlot;
    MATRIX* matrix;

    BattleEffectRegister(func_801B1224);
    BattleSetLoadTimToVram(&D_801B2B88, 0, 0, 0);
    D_801E6BDC = (s16)targetMask;
    BattleEntityGetCenter(targetMask, &D_801E6BE0);
    slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B22EC)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[15], &slot->Pos);
    BattleEntityGetCenter(D_801E6BDC, &slot->u.velocity);
    frameSlot = &D_801E6BFC;
    matrix = (MATRIX*)((u8*)frameSlot - 0x14);
    D_801E6C00 = 0;
    *frameSlot = 0;
    D_801E6C04 = 0;
    RotMatrixYXZ(&D_801D6B70, matrix);
    func_801B11C0(&D_801D6A40, matrix, callbackArg);
    BattleEffectRegister(func_801B21C8);
    D_800FAFDC = 1;
}
