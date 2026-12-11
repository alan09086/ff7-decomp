//! PSYQ=3.3 CC1=2.6.3

// Volatile pause flag preserves the beam update scheduling.
#define FF7_PAUSE_FLAG_VOLATILE
#include "common.h"

#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include <psxsdk/inline_o.h>
typedef struct {
    /* 0x00 */ SVECTOR Position;
    /* 0x08 */ MATRIX Rotation;
    /* 0x28 */ MATRIX Transform;
} VahamutBeamTransform;

extern ModelRenderDesc D_801EF260;
extern ModelRenderDesc D_801EF270;
extern MATRIX D_801EF280;
extern MATRIX D_801EF2A0;
extern VECTOR D_801EF2C0;
extern VECTOR D_801EF2D0;
extern VahamutBeamTransform* D_801EF2E0;
extern s16 D_801EFC8C[2];
extern EffectModel D_801DB958;
extern void* D_80163C74;
extern SpriteAnim* D_801EF170[];
extern SpriteRenderDesc D_801EF1B0;
extern u_long D_801B3BF8[];
extern s32 D_801EFC88;
extern SVECTOR D_801D403C[];
extern SVECTOR D_801D5D54[];
extern SVECTOR D_801EF360[];
extern SpriteRenderDesc* D_801EF35C;
extern SpriteAnim D_801D4018;
extern SpriteAnim D_801D3FF8;
extern SVECTOR D_80153D20;
extern SVECTOR D_801EF1F0;
extern MATRIX D_801EF1F8;
extern VECTOR D_801EF218;
extern s32 D_801EF228;
extern ModelRenderDesc D_801EF1D0;
extern ModelRenderDesc D_801EF1E0;
extern SVECTOR D_801EEE78;
extern MATRIX D_801EEE80;
extern s16 D_801EEFF0[];
extern s16 D_801EEEC0[];
extern u8 D_800F8380;
extern u16 D_80151A50;
extern s32 D_801EF128;
extern s16 D_801EF12E;
extern s16 D_801EF136;
extern s32 D_801EF13C;
extern u16 D_801EF146;
extern SVECTOR D_801DB950;
extern SpriteRenderDesc D_801EF1BC;
extern ModelRenderDesc D_801EF14C;
extern MATRIX D_801EF23C;
extern ModelRenderDesc D_801EF22C;
extern ModelRenderDesc D_801EF15C;
typedef struct {
    VECTOR Scale;
    u8 pad10[8];
    MATRIX Matrix;
} VahamutScaleTransform;
extern VahamutScaleTransform* D_801EF25C;
typedef struct {
    u8 pad00[8];
    VECTOR Scale;
    MATRIX Matrix;
} VahamutDrawTransform;
extern VahamutDrawTransform* D_801EF16C;
typedef struct {
    /* 0x00 */ SVECTOR Vertices[2];
    /* 0x10 */ MATRIX Matrix;
    /* 0x30 */ s32 Otz;
    /* 0x34 */ s32 Sz3;
    /* 0x38 */ s32 Flags;
} VahamutRenderBuffer;
extern VahamutRenderBuffer* D_801EF1CC;
typedef struct {
    /* 0x00 */ PRIM_TAG(Tag);
    /* 0x04 */ u32 Color;
    /* 0x08 */ s32 Sxy0;
    /* 0x0C */ u32 Color1;
    /* 0x10 */ s32 Sxy1;
} VahamutTriangle;
void func_801B31D8(void);
void func_801B37F8(void);
#ifndef PLATFORM_PSYZ // PSY-Z declares it in libgte.h
extern s32 RotTransPers3(
    SVECTOR* vertex0, SVECTOR* vertex1, SVECTOR* vertex2, s32* sxy0, s32* sxy1, s32* sxy2, s32* sz3, s32* flag);
#endif
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 Amplitude;
    /* 0x06 */ s16 AttackFrames;
    /* 0x08 */ s16 HoldFrames;
    /* 0x0A */ s16 DecayFrames;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ char pad12[2];
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ u8 unk1E;
    /* 0x1F */ u8 unk1F;
} KnightsData;
void func_801B14F8(void);
void func_801B1348(void);
extern KnightsData g_BattleEffectSlots[];
typedef struct {
    u8 pad00[0xC];
    u32 payload;
    s16 unk10;
} VahamutQueuedEvent;
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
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
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
} Choco0Data;
extern MATRIX D_801EEEA0;
extern MATRIX D_801EFC68;
extern SVECTOR D_801EF2F0;
extern SVECTOR* D_801EF2F8;
typedef struct {
    /* 0x00 */ u8 pad00[4];
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u8 pad0C[4];
    /* 0x10 */ s16 Scale;
} VahamutQueueEvent;
void func_801B02B0(void);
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
} PhoenixCameraPath; // size:0x2C
extern PhoenixCameraPath D_801EF2FC;
extern PhoenixCameraPath D_801EF328;
extern PhoenixCameraPath* D_801EF354;
extern PhoenixCameraPath* D_801EF358;
extern s16 D_80162084;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;
void func_801B3AB8(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0040(s32 targetMask, s32 callbackArg) {
    func_801B3AB8(targetMask, callbackArg);
    return &D_801DB958;
}

MATRIX* func_801B0068(SVECTOR* pos, s32 scale, s32 depthBias) {
    VECTOR normal;
    s32 flag;

    D_801EEEA0.m[0][0] = D_801EEEA0.m[1][1] = D_801EEEA0.m[2][2] = scale;
    SetRotMatrix(&D_801EFC68);
    SetTransMatrix(&D_801EFC68);
    RotTrans(pos, (VECTOR*)D_801EEEA0.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)D_801EEEA0.t, &normal);
        D_801EEEA0.t[0] = ((depthBias * normal.vx) >> 12) + D_801EEEA0.t[0];
        D_801EEEA0.t[1] = ((depthBias * normal.vy) >> 12) + D_801EEEA0.t[1];
        D_801EEEA0.t[2] = ((depthBias * normal.vz) >> 12) + D_801EEEA0.t[2];
    }
    SetRotMatrix(&D_801EEEA0);
    SetTransMatrix(&D_801EEEA0);
    return &D_801EEEA0;
}

static s32 func_801B0184(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801EFC8C[-word - 1];
    }
    return word;
}

static s32 func_801B01C0(s32 value, s32 curve) {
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

void func_801B02B0(void) {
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
            D_801EF2FC.ActorIndex = -1;
            D_801EF328.ActorIndex = -1;
            D_801EF2FC.FramesLeft = 0;
            D_801EF328.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801EF2FC.FramesLeft == 0 || D_801EF328.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801EF354 = &D_801EF2FC;
                D_801EF358 = &D_801EF328;
            } else {
                D_801EF354 = &D_801EF328;
                D_801EF358 = &D_801EF2FC;
            }
            D_801EF354->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801EF354->Opcode) {
            case CAM_OP_SET_POS:
                D_801EF354->Pos.vx = *effect->u.camera.Script++;
                D_801EF354->Pos.vy = *effect->u.camera.Script++;
                D_801EF354->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801EF354->FramesLeft = func_801B0184(&effect->u.camera.Script);
                D_801EF354->Step.vx = (*effect->u.camera.Script++ - D_801EF354->Pos.vx) / D_801EF354->FramesLeft;
                D_801EF354->Step.vy = (*effect->u.camera.Script++ - D_801EF354->Pos.vy) / D_801EF354->FramesLeft;
                D_801EF354->Step.vz = (*effect->u.camera.Script++ - D_801EF354->Pos.vz) / D_801EF354->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801EF358->Pos.vx - D_801EF354->Pos.vx;
                delta->vy = D_801EF358->Pos.vy - D_801EF354->Pos.vy;
                delta->vz = D_801EF358->Pos.vz - D_801EF354->Pos.vz;
                D_801EF354->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801EF354->StartPos = D_801EF354->Pos;
                D_801EF354->FramesLeft = func_801B0184(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801EF354->Step.vx = (delta->vx - D_801EF354->Pos.vx) / D_801EF354->FramesLeft;
                D_801EF354->Step.vy = (delta->vy - D_801EF354->Pos.vy) / D_801EF354->FramesLeft;
                D_801EF354->Step.vz = (delta->vz - D_801EF354->Pos.vz) / D_801EF354->FramesLeft;
                if (D_801EF358->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801EF358->Pos.vx + D_801EF358->Step.vx * D_801EF358->FramesLeft;
                    otherEnd->vy = D_801EF358->Pos.vy + D_801EF358->Step.vy * D_801EF358->FramesLeft;
                    otherEnd->vz = D_801EF358->Pos.vz + D_801EF358->Step.vz * D_801EF358->FramesLeft;
                } else {
                    otherEnd->vx = D_801EF358->Pos.vx;
                    otherEnd->vy = D_801EF358->Pos.vy;
                    otherEnd->vz = D_801EF358->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801EF354->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801EF354->u.dolly.Distance) /
                    D_801EF354->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801EF354->FramesLeft = func_801B0184(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801EF354->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801EF354->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801EF354->Pos.vz;
                D_801EF354->StartPos.vx = ((delta->vx - D_801EF354->Step.vx * D_801EF354->FramesLeft) * 2) /
                                          (D_801EF354->FramesLeft * D_801EF354->FramesLeft);
                D_801EF354->StartPos.vy = ((delta->vy - D_801EF354->Step.vy * D_801EF354->FramesLeft) * 2) /
                                          (D_801EF354->FramesLeft * D_801EF354->FramesLeft);
                D_801EF354->StartPos.vz = ((delta->vz - D_801EF354->Step.vz * D_801EF354->FramesLeft) * 2) /
                                          (D_801EF354->FramesLeft * D_801EF354->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801EF354->FramesLeft = func_801B0184(&effect->u.camera.Script);
                D_801EF354->Curve = *effect->u.camera.Script++;
                D_801EF354->u.ease.Progress = 0;
                D_801EF354->StartPos.vx = D_801EF354->Pos.vx;
                D_801EF354->StartPos.vy = D_801EF354->Pos.vy;
                D_801EF354->StartPos.vz = D_801EF354->Pos.vz;
                D_801EF354->u.ease.ProgressStep = 0x1000 / D_801EF354->FramesLeft;
                D_801EF354->Step.vx = *effect->u.camera.Script++ - D_801EF354->Pos.vx;
                D_801EF354->Step.vy = *effect->u.camera.Script++ - D_801EF354->Pos.vy;
                D_801EF354->Step.vz = *effect->u.camera.Script++ - D_801EF354->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801EF354->ActorIndex = *effect->u.camera.Script++;
                if (D_801EF354->ActorIndex == 0) {
                    D_801EF354->ActorIndex = effect->Scale;
                }
                D_801EF354->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801EF354->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 9:
                D_801EF354->FramesLeft = func_801B0184(&effect->u.camera.Script);
                break;
            case 8:
                D_80162084 = *effect->u.camera.Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801EF354 = &D_801EF2FC;
        D_801EF358 = &D_801EF328;
        for (i = 0; i < 2; i++) {
            switch (D_801EF354->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801EF354->Step.vx += D_801EF354->StartPos.vx;
                D_801EF354->Step.vy += D_801EF354->StartPos.vy;
                D_801EF354->Step.vz += D_801EF354->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801EF354->Pos.vx += D_801EF354->Step.vx;
                D_801EF354->Pos.vy += D_801EF354->Step.vy;
                D_801EF354->Pos.vz += D_801EF354->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801EF354->StartPos.vx += D_801EF354->Step.vx;
                D_801EF354->StartPos.vy += D_801EF354->Step.vy;
                D_801EF354->StartPos.vz += D_801EF354->Step.vz;
                D_801EF354->u.dolly.Distance += D_801EF354->u.dolly.DistanceStep;
                worldPos->vx = D_801EF358->Pos.vx - D_801EF354->StartPos.vx;
                worldPos->vy = D_801EF358->Pos.vy - D_801EF354->StartPos.vy;
                worldPos->vz = D_801EF358->Pos.vz - D_801EF354->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801EF354->Pos.vx = D_801EF358->Pos.vx - ((delta->vx * D_801EF354->u.dolly.Distance) >> 12);
                D_801EF354->Pos.vy = D_801EF358->Pos.vy - ((delta->vy * D_801EF354->u.dolly.Distance) >> 12);
                D_801EF354->Pos.vz = D_801EF358->Pos.vz - ((delta->vz * D_801EF354->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801EF354->u.ease.Progress += D_801EF354->u.ease.ProgressStep;
                t = func_801B01C0(t, D_801EF354->Curve);
                D_801EF354->Pos.vx = D_801EF354->StartPos.vx + ((D_801EF354->Step.vx * t) >> 12);
                D_801EF354->Pos.vy = D_801EF354->StartPos.vy + ((D_801EF354->Step.vy * t) >> 12);
                D_801EF354->Pos.vz = D_801EF354->StartPos.vz + ((D_801EF354->Step.vz * t) >> 12);
                break;
            }
            D_801EF354->FramesLeft--;
            D_801EF354 = &D_801EF328;
            D_801EF358 = &D_801EF2FC;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801EF2FC.Opcode != 9) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801EF2FC.ActorIndex == -1) {
                RotTrans(&D_801EF2FC.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801EF2FC.Pos, worldPos);
                if (D_801EF2FC.PartIndex != -1) {
                    BattleGetPartPosition(D_801EF2FC.ActorIndex, D_801EF2FC.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801EF2FC.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801EF2FC.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801EF2FC.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801EF328.Opcode != 9) {
            if (D_801EF328.ActorIndex == -1) {
                RotTrans(&D_801EF328.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801EF328.Pos, worldPos);
                if (D_801EF328.PartIndex != -1) {
                    BattleGetPartPosition(D_801EF328.ActorIndex, D_801EF328.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801EF328.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801EF328.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801EF328.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801EF2FC.Opcode != 9) {
            g_BattleCameraPos = D_801EF2FC.Pos;
        }
        if (D_801EF328.Opcode != 9) {
            g_BattleCameraTarget = D_801EF328.Pos;
        }
    }
}

static void func_801B12E4(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B02B0)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

void func_801B1348(void) {
    KnightsData* effect;
    s32 frame;
    s32 amplitude;
    s32 fraction;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 != 0) {
        return;
    }
    frame = effect->AnimationFrame;
    if (frame < effect->AttackFrames) {
        fraction = (frame << 12) / effect->AttackFrames;
        amplitude = (effect->Amplitude * fraction) >> 12;
    } else {
        frame -= effect->AttackFrames;
        if (frame < effect->HoldFrames) {
            amplitude = effect->Amplitude;
        } else {
            frame -= effect->HoldFrames;
            if (frame >= effect->DecayFrames) {
                effect->StartFrame = -1;
                g_BattleWorldView.u.sub.trans.vy = 0;
                return;
            }
            fraction = (frame << 12) / effect->DecayFrames;
            amplitude = (effect->Amplitude * (0x1000 - fraction)) >> 12;
        }
    }
    g_BattleWorldView.u.sub.trans.vy = (effect->AnimationFrame & 1) ? amplitude : -amplitude;
    effect->AnimationFrame++;
}

static void func_801B1484(s32 amplitude, s32 attackFrames, s32 holdFrames, s32 decayFrames) {
    KnightsData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1348)];
    effect->Amplitude = amplitude;
    effect->AttackFrames = attackFrames;
    effect->HoldFrames = holdFrames;
    effect->DecayFrames = decayFrames;
}

void func_801B14F8(void) {
    Choco0Data* effect;
    s32 frame;
    SpriteAnim* frames;
    SpriteRenderDesc* scratch;
    SpriteRenderDesc* bank;

    effect = (Choco0Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    D_801EF35C = (SpriteRenderDesc*)0x1F800000;
    scratch = (SpriteRenderDesc*)0x1F800000;
    if (frame < 4) {
        scratch->color.r = scratch->color.g = scratch->color.b = frame << 5;
    } else {
        frame -= 4;
        if (frame < 4) {
            scratch->color.r = scratch->color.g = scratch->color.b = -(frame << 7) / 4 - 0x80;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    frames = &D_801D4018;
    bank = D_801EF35C;
    if (effect->StartFrame == 0) {
        frames = &D_801D3FF8;
    }
    bank->color.cd = 0x2E;
    bank->frames = frames;
    D_801EF35C->frameIndex = 0;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, 0);
    D_80163C74 = func_800D4D90(D_801EF35C, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1634(void) {
    KnightsData* cursor;
    KnightsData* effect;
    SVECTOR* pos;
    u16* out;
    long* flag;
    s32 i;
    s32 r;

    cursor = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        pos = (SVECTOR*)0x1F800000;
        out = (u16*)0x1F800008;
        flag = (long*)0x1F800018;
        SetRotMatrix(&D_801EEE80);
        SetTransMatrix(&D_801EEE80);
        for (i = 0; i < 2; i++) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B14F8)];
            pos->vx = rand() % 2000 - 1000;
            pos->vy = -20000;
            pos->vz = rand() % 2000 - 1000;
            RotTrans(pos, (VECTOR*)out, flag);
            effect->Amplitude = out[0];
            effect->AttackFrames = out[2];
            effect->HoldFrames = out[4];
            r = rand();
            effect->unk14 = r % 4096 + 0x1000;
        }
        cursor->AnimationFrame++;
        if (cursor->AnimationFrame >= 0x29) {
            cursor->StartFrame = -1;
        }
    }
}

void func_801B1804(void) {
    SVECTOR* reference;
    s32 i;

    for (i = 0; i < 289; i++) {
        reference = &D_801D403C[i];
        D_801EF360[i].vx = (D_801D5D54[i].vx - reference->vx) / 40;
        D_801EF360[i].vy = (D_801D5D54[i].vy - reference->vy) / 40;
        D_801EF360[i].vz = (D_801D5D54[i].vz - reference->vz) / 40;
    }
}

void func_801B18F0(void) {
    KnightsData* effect;
    s32* modelField;
    ModelRenderDesc* model;
    s16* angleField;
    SVECTOR* angles;
    MATRIX* rotation;
    MATRIX* transform;
    VECTOR* scale;
    s32 scaleValue;
    s32 frame;
    s32 index;
    SVECTOR* vertex;

    transform = (MATRIX*)0x1F800020;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation = (MATRIX*)0x1F800000;
    scale = (VECTOR*)0x1F800040;
    if (effect->AnimationFrame == 0) {
        func_801B1804();
    }
    frame = effect->AnimationFrame;
    if (frame < 10) {
        D_801EF12E = 0x1000;
    } else if ((frame -= 10) < 25) {
        D_801EF12E = (-(frame << 12) / 25) + 0x1000;
    } else if ((frame -= 25) < 50) {
        D_801EF12E = 0;
    } else if ((frame -= 50) < 60) {
        D_801EF12E = (frame << 12) / 60;
    } else {
        effect->StartFrame = -1;
        return;
    }

    angleField = &D_801EF136;
    // The data label starts at yaw, one halfword after the vector base.
    angles = (SVECTOR*)(angleField - 1);
    rotation->t[0] = 0;
    rotation->t[1] = -0x4E84;
    rotation->t[2] = 0;
    angleField[0] = effect->AnimationFrame * 16;
    RotMatrixYXZ(angles, rotation);
    scaleValue = 0x2000;
    scale->vx = scale->vy = scale->vz = scaleValue;
    ScaleMatrix(rotation, scale);
    CompMatrix(&D_801EEE80, rotation, transform);
    CompMatrix(&g_BattleWorldView.m, transform, transform);
    SetRotMatrix(transform);
    SetTransMatrix(transform);
    modelField = &D_801EF128;
    // The flags label follows the model pointer in the descriptor.
    model = (ModelRenderDesc*)(modelField - 1);
    *modelField = 0xA0;
    D_80163C74 = func_800D29D4(model, &g_cDb->unk70[0xFFF], 0, D_80163C74);

    rotation->t[1] = -0x4E20;
    angleField[0] = -(effect->AnimationFrame * 16);
    RotMatrixYXZ(angles, rotation);
    scale->vx = scale->vy = scale->vz = scaleValue;
    ScaleMatrix(rotation, scale);
    CompMatrix(&D_801EFC68, rotation, transform);
    SetRotMatrix(transform);
    SetTransMatrix(transform);
    *modelField = 0xA8;
    D_80163C74 = func_800D29D4(model, g_cDb->unk70, 12, D_80163C74);

    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame >= 35) {
            frame -= 35;
            if (frame < 30) {
                for (index = 0; index < 289; index++) {
                    vertex = &D_801D403C[index];
                    vertex->vx += D_801EF360[index].vx;
                    vertex->vy += D_801EF360[index].vy;
                    vertex->vz += D_801EF360[index].vz;
                }
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1C48(void) {
    Choco0Data* effect;
    s16 frame;
    s32 scale;
    s32 scaled;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 4) {
        scale = (((frame * 3) << 2) - frame) * 0x80 + 0x200;
        D_801EF146 = 0;
    } else {
        s32 step;

        step = frame - 4;
        if (step < 4) {
            scale = 0x1800;
            D_801EF146 = step << 10;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    scaled = (scale * effect->Scale) << 4;
    scaled >>= 16;
    func_801B0068(&effect->Pos, scaled, 0);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4((ModelRenderDesc*)&D_801EF13C, (u32**)&g_cDb->unk4080[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1D60(s16* arg0, MATRIX* arg1) {
    SVECTOR rot;

    rot.vx = 0;
    rot.vy = ((u16*)arg0)[1];
    rot.vz = 0;
    RotMatrixYXZ(&rot, arg1);
    RotMatrixX(arg0[0], arg1);
    RotMatrixZ(arg0[2], arg1);
}

void func_801B1DC0(void) {
    MATRIX* matrix = (MATRIX*)0x1F800000;
    VECTOR* scale = (VECTOR*)0x1F800020;
    Choco0Data* effect;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 10) {
        D_801EF14C.color = 0;
    } else {
        frame -= 10;
        if (frame < 5) {
            D_801EF14C.color = (frame << 12) / 5;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    scale->vx = scale->vy = scale->vz = effect->Scale;
    func_801B1D60(&effect->u.velocity.vx, matrix);
    matrix->t[0] = effect->Pos.vx;
    matrix->t[1] = effect->Pos.vy;
    matrix->t[2] = effect->Pos.vz;
    ScaleMatrix(matrix, scale);
    CompMatrix(&D_801EEE80, matrix, matrix);
    CompMatrix(&g_BattleWorldView, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EF14C, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        u16 nextFrame = (u16)effect->AnimationFrame + 1;

        effect->Scale = (u16)effect->Scale + (u16)effect->unk16;
        effect->unk16 = ((s16)effect->unk16 * 15) >> 4;
        effect->AnimationFrame = nextFrame;
    }
}

void func_801B1F70(void) {
    Choco0Data* effect;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 15) {
        SetFarColor(0xFF, 0x80, 0);
        D_801EF15C.color = (-(frame << 12) / 15) + 0x1000;
    } else {
        frame -= 15;
        if (frame < 10) {
            SetFarColor(0, 0, 0);
            D_801EF15C.color = (frame << 12) / 10;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    func_801B1D60(&effect->u.velocity.vx, &D_801EF16C->Matrix);
    D_801EF16C->Matrix.t[0] = effect->Pos.vx;
    D_801EF16C->Matrix.t[1] = effect->Pos.vy;
    D_801EF16C->Matrix.t[2] = effect->Pos.vz;
    D_801EF16C->Scale.vx = D_801EF16C->Scale.vy = D_801EF16C->Scale.vz = effect->Scale;
    ScaleMatrix(&D_801EF16C->Matrix, &D_801EF16C->Scale);
    CompMatrix(&D_801EFC68, &D_801EF16C->Matrix, &D_801EF16C->Matrix);
    SetRotMatrix(&D_801EF16C->Matrix);
    SetTransMatrix(&D_801EF16C->Matrix);
    D_80163C74 = func_800D29D4(&D_801EF15C, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        u16 nextFrame = (u16)effect->AnimationFrame + 1;

        effect->Scale = (u16)effect->Scale + (u16)effect->unk16;
        effect->unk16 = ((s16)effect->unk16 * 15) >> 4;
        effect->u.velocity.vy = (u16)effect->u.velocity.vy + 0x40;
        effect->AnimationFrame = nextFrame;
    }
}

void func_801B2170(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, -256);
    D_801EF1B0.frames = D_801EF170[effect->AnimationFrame];
    D_80163C74 = func_800D4D90(&D_801EF1B0, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        if (++effect->AnimationFrame >= 16) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B2238(void) {
    s32 count;
    KnightsData* effect;
    Choco0Data* particle;
    SVECTOR* position;
    VECTOR* transformed;
    s32* flag;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        transformed = (VECTOR*)0x1F800008;
        flag = (s32*)0x1F800018;
        SetRotMatrix(&D_801EEE80);
        SetTransMatrix(&D_801EEE80);
        count = 0x200;
        // Dead fractional-budget update: the 0x200 rate leaves no remainder.
        count += (count * effect->AnimationFrame) & 0xFF;
        position = (SVECTOR*)0x1F800000;
        for (; count >= 0x100; count -= 0x100) {
            particle = (Choco0Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B2170)];
            position->vx = (rand() % 8000) - 0xFA0;
            position->vy = (rand() % 4000) - 0xFA0;
            position->vz = (rand() % 10000) + 0x1388;
            RotTrans(position, transformed, flag);
            particle->Pos.vx = transformed->vx;
            particle->Pos.vy = transformed->vy;
            particle->Pos.vz = transformed->vz;
            particle->Scale = (rand() % 14336) + 0x3000;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B2464(void) {
    KnightsData* effect;
    s32 frame;
    s16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 25) {
        scale = ((frame * 3) << 7) / 25;
        D_801EF1BC.clutBias = 0;
    } else {
        frame -= 25;
        if (frame < 5) {
            scale = 0x180;
            D_801EF1BC.clutBias = 0;
        } else {
            frame -= 5;
            if (frame < 5) {
                scale = ((frame * 29) << 7) / 5 + 0x180;
                D_801EF1BC.clutBias = (frame << 12) / 5;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    func_801B0068(&D_801DB950, scale, 0);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EF1BC, (u_long**)&g_cDb->unk4080[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B25E4(void) {
    KnightsData* effect;
    VahamutTriangle* primitive;
    s32 curve;
    u16 amplitude;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        effect->Amplitude = (u16)effect->Amplitude + (u16)effect->AttackFrames;
    }
    RotMatrixYXZ((SVECTOR*)&effect->unk0C, &D_801EF1CC->Matrix);
    D_801EF1CC->Matrix.t[0] = D_801DB950.vx;
    D_801EF1CC->Matrix.t[1] = D_801DB950.vy;
    D_801EF1CC->Matrix.t[2] = D_801DB950.vz;
    CompMatrix(&D_801EFC68, &D_801EF1CC->Matrix, &D_801EF1CC->Matrix);
    SetRotMatrix(&D_801EF1CC->Matrix);
    SetTransMatrix(&D_801EF1CC->Matrix);
    primitive = D_80163C74;
    curve = func_801B01C0((effect->AnimationFrame << 12) / 10, 0x1FF);
    D_801EF1CC->Vertices[0].vx = effect->Amplitude;
    D_801EF1CC->Vertices[0].vy = 0;
    D_801EF1CC->Vertices[0].vz = 0;
    amplitude = effect->Amplitude;
    D_801EF1CC->Vertices[1].vz = 0;
    D_801EF1CC->Vertices[1].vy = 0;
    D_801EF1CC->Vertices[1].vx = amplitude + (((0x1000 - curve) * 0x1F4) >> 12);
    D_801EF1CC->Otz =
        RotTransPers3(&D_801EF1CC->Vertices[0], &D_801EF1CC->Vertices[1], &D_801EF1CC->Vertices[1], &primitive->Sxy0,
                      &primitive->Sxy1, &primitive->Sxy1, &D_801EF1CC->Sz3, &D_801EF1CC->Flags);
    if ((D_801EF1CC->Flags & 0x60000) == 0) {
        primitive->Tag = 0x04000000;
        PSYZ_TAG_WORD(primitive, 0x04000000);
        primitive->Color = 0x5200FFFF;
        primitive->Color1 = 0x02008080;
        AddPrim(&g_cDb->unk70[D_801EF1CC->Otz >> 2], primitive);
        D_80163C74 = primitive + 1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        if (effect->AnimationFrame >= 0xA) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B25E4(void);
void func_801B2810(void) {
    s32 count;
    s32 amplitude;
    KnightsData* particle;
    KnightsData* effect;
    s32 unused[2];

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        count = 0x400;
        do {
            if (count < 0x100) {
                break;
            }
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B25E4)];
            particle->unk0C = rand() & 0xFFF;
            particle->unk0E = -0x400;
            particle->unk10 = (rand() % 2048) - 0x400;
            amplitude = (rand() % 500) + 0x3E8;
            particle->Amplitude = amplitude;
            particle->AttackFrames = -(s16)amplitude / 10;
        } while ((count -= 0x100) >= 0x100);
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B2970(void) {
    KnightsData* effect;
    s16* height;
    s32* scaleY;
    s16 frame;
    s32 animationScale;
    s32 scale;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    animationScale = (effect->AnimationFrame << 12) / 55;
    height = &D_80153D20.vy;
    scaleY = &D_801EF218.vy;
    scale = ((*height + 0x6B6C) << 12) / 2000;
    if (scale > 0x7FFF) {
        scale = 0x7FFF;
    }
    *scaleY = scale;
    angle = effect->AnimationFrame;
    D_801EF1F0.vy = angle << 7;
    RotMatrixYXZ(&D_801EF1F0, (MATRIX*)0x1F800000);
    ScaleMatrix((MATRIX*)0x1F800000, (VECTOR*)(scaleY - 1));
    ((MATRIX*)0x1F800000)->t[0] = D_80153D20.vx;
    ((MATRIX*)0x1F800000)->t[1] = *height + 0x7D0;
    ((MATRIX*)0x1F800000)->t[2] = D_80153D20.vz;
    CompMatrix(&g_BattleWorldView.m, (MATRIX*)0x1F800000, (MATRIX*)0x1F800000);
    SetRotMatrix((MATRIX*)0x1F800000);
    SetTransMatrix((MATRIX*)0x1F800000);
    SetFarColor(0, 0, 0);
    D_801EF1D0.color = animationScale;
    D_80163C74 = func_800D29D4(&D_801EF1D0, (u_long**)g_cDb->unk70, 0xC, D_80163C74);
    MulMatrix0(&D_801EFC68, &D_801EF1F8, (MATRIX*)0x1F800000);
    SetRotMatrix((MATRIX*)0x1F800000);
    if (D_801EF228 != 0) {
        D_801EF1E0.color = animationScale;
    } else {
        D_801EF1E0.color = animationScale + (((0x1000 - animationScale) << 8) >> 12);
    }
    D_801EF228 ^= 1;
    D_80163C74 = func_800D29D4(&D_801EF1E0, (u_long**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x37) {
            effect->StartFrame = -1;
        }
        effect->AttackFrames = (u16)effect->AttackFrames + (u16)effect->unk0E;
        RotMatrixY(-0xA0, &D_801EF1F8);
    }
}

void func_801B2BEC(void) {
    KnightsData* effect;
    s32 frame;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        D_801EF22C.color = 0;
    } else if ((frame -= 5) < 5) {
        D_801EF22C.color = (frame << 12) / 5;
    } else {
        effect->StartFrame = -1;
        return;
    }
    CompMatrix(&D_801EFC68, (MATRIX*)effect->unk18, &D_801EF25C->Matrix);
    D_801EF23C.t[2] = -effect->HoldFrames;
    CompMatrix(&D_801EF25C->Matrix, &D_801EF23C, &D_801EF25C->Matrix);
    scale = ((func_801B01C0((effect->AnimationFrame << 12) / 10, 0x3FF) * 9) << 9) >> 12;
    D_801EF25C->Scale.vx = D_801EF25C->Scale.vy = D_801EF25C->Scale.vz = scale;
    ScaleMatrix(&D_801EF25C->Matrix, &D_801EF25C->Scale);
    SetRotMatrix(&D_801EF25C->Matrix);
    SetTransMatrix(&D_801EF25C->Matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EF22C, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2DA8(void) {
    KnightsData* effect;
    Choco0Data* spawned;
    s32* scaleZ;
    s16 animationFrame;
    s32 frame;
    s32 elapsed;
    s32 beamLength;
    s32 scaleLength;
    s32 progress;
    s32 scaleValue;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&D_801EFC68, &D_801EF280, &D_801EF2E0->Rotation);
    if (!effect->AnimationFrame) {
        D_801EF2E0->Position.vx = 0x630;
        D_801EF2E0->Position.vy = 0;
        D_801EF2E0->Position.vz = 0;
        RotMatrixYXZ(&D_801EF2E0->Position, &D_801EF280);
    }

    animationFrame = effect->AnimationFrame;
    frame = animationFrame;
    if (frame < 30) {
        D_801EF270.color = 0;
        D_801EF260.color = 0;
        progress = (frame * 4096) / 30;
        scaleLength = (progress * 0x3A98) >> 12;
        beamLength = scaleLength;
        if (D_80062D98 == 0) {
            if (frame % 5 == 0) {
                spawned = (Choco0Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B2BEC)];
                spawned->unk18 = (s32)&D_801EF280;
                spawned->Pos.vz = beamLength;
            }
        }
    } else {
        elapsed = frame - 30;
        if (elapsed < 5) {
            beamLength = 0x3A98;
            progress = (elapsed * 4096) / 5;
            scaleLength = (-(progress * 0x3A98) >> 12) + 0x3A98;
            D_801EF260.color = D_801EF270.color = progress;
            if (D_80062D98 == 0) {
                if (elapsed == 0) {
                    spawned = (Choco0Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1C48)];
                    D_801EF2E0->Position.vx = 0;
                    D_801EF2E0->Position.vy = 0;
                    D_801EF2E0->Position.vz = -0x3A98;
                    ApplyMatrixSV(&D_801EF2E0->Rotation, &D_801EF2E0->Position, &D_801EF2E0->Position);
                    spawned->Pos.vx = (u16)D_801EF2E0->Position.vx + D_801EF2E0->Rotation.t[0];
                    spawned->Pos.vy = (u16)D_801EF2E0->Position.vy + D_801EF2E0->Rotation.t[1];
                    spawned->Pos.vz = (u16)D_801EF2E0->Position.vz + D_801EF2E0->Rotation.t[2];
                    spawned->Scale = 0x2000;
                }
            }
        } else {
            effect->StartFrame = -1;
            return;
        }
    }

    D_801EF2A0.t[2] = -beamLength + 0x3E8;
    CompMatrix(&D_801EF2E0->Rotation, &D_801EF2A0, &D_801EF2E0->Transform);
    ScaleMatrix(&D_801EF2E0->Transform, &D_801EF2C0);
    SetRotMatrix(&D_801EF2A0);
    SetTransMatrix(&D_801EF2E0->Transform);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EF260, (u_long**)g_cDb->unk70, 0xC, D_80163C74);
    RotMatrixYXZ((SVECTOR*)&effect->unk0C, &D_801EF2E0->Transform);
    D_801EF2E0->Transform.t[0] = 0;
    D_801EF2E0->Transform.t[1] = 0;
    D_801EF2E0->Transform.t[2] = -beamLength;
    CompMatrix(&D_801EF2E0->Rotation, &D_801EF2E0->Transform, &D_801EF2E0->Transform);
    scaleZ = &D_801EF2D0.vz;
    scaleValue = (scaleLength << 12) / 1800;
    if (scaleValue > 0x7FFF) {
        scaleValue = 0x7FFF;
    }
    *scaleZ = scaleValue;
    ScaleMatrix(&D_801EF2E0->Transform, (VECTOR*)(scaleZ - 2));
    SetRotMatrix(&D_801EF2E0->Transform);
    SetTransMatrix(&D_801EF2E0->Transform);
    D_80163C74 = func_800D29D4(&D_801EF270, (u_long**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->unk10 = (u16)effect->unk10 + 0x80;
    }
}

void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_800C610C(void);
void func_801B18F0(void);
void func_801B2238(void);
void func_801B2970(void);
void func_801B2DA8(void);

void func_801B31D8(void) {
    KnightsData* effect;
    Choco0Data* effectSlot;
    Choco0Data* smokeEffect;
    VahamutQueuedEvent* event;
    s32 frame;
    s32 scale;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &D_801EEE80, &D_801EFC68);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 10) {
            if (frame == 0) {
                D_800F5B72 = 0;
                D_800F5B71 = 0;
                D_800F5B70 = 0;
                BattleFixedPointRampUpdateInit(0x1000, 5);
            }
            if (frame == 9) {
                D_800F8380 |= 7;
            }
        } else {
            frame -= 10;
            if (frame < 45) {
                if (frame == 0) {
                    BattleEffectRegister(func_801B1634);
                    BattleEffectRegister(func_801B18F0);
                    BattleAkaoCommand(0x22, 0x40, 0x27C, 0x27D, 0x27E);
                }
            } else {
                frame -= 45;
                if (frame >= 30) {
                    frame -= 30;
                    if (frame < 10) {
                        if (frame == 0) {
                            BattleEffectRegister(func_801B2970);
                        }
                    } else {
                        frame -= 10;
                        if (frame < 60) {
                            if (frame == 50) {
                                BattleAkaoCommand(0x22, 0x40, 0x27F, 0x280, 0x281);
                            }
                        } else {
                            frame -= 60;
                            if (frame < 55) {
                                if (frame == 0) {
                                    event = (VahamutQueuedEvent*)BattleEventQueuePush(7);
                                    event->unk10 = 0;
                                    event->payload = (u32)D_801B3BF8;
                                }
                                if (frame == 54) {
                                    func_800C610C();
                                    BattleSetLoadTimToVram(D_801B3BF8, 0, 0, 0);
                                }
                                if (frame == 0) {
                                    D_800F8380 &= 0xF8;
                                    BattleFixedPointRampUpdateInit(0x800, 0x37);
                                    D_800F5B70 = 0;
                                    D_800F5B71 = 0;
                                    D_800F5B72 = 0;
                                }
                            } else {
                                frame -= 55;
                                if (frame >= 35) {
                                    frame -= 35;
                                    if (frame < 40) {
                                        if (frame == 10) {
                                            BattleEffectRegister(func_801B2464);
                                        }
                                        if (frame == 5) {
                                            BattleEffectRegister(func_801B2810);
                                        }
                                        if (frame == 10) {
                                            BattleAkaoCommand(0x22, 0x40, 0x282, 0x283, 0x284);
                                        }
                                    } else {
                                        frame -= 40;
                                        if (frame < 5) {
                                            if (frame == 0) {
                                                effectSlot = (Choco0Data*)&g_BattleEffectSlots[BattleEffectRegister(
                                                    func_801B2DA8)];
                                                effectSlot->u.velocity.vz = 0;
                                                effectSlot->u.velocity.vy = 0;
                                                effectSlot->u.velocity.vx = 0;
                                            }
                                        } else {
                                            frame -= 5;
                                            if (frame >= 15) {
                                                frame -= 15;
                                                if (frame >= 10) {
                                                    frame -= 10;
                                                    if (frame < 15) {
                                                        if (frame == 0) {
                                                            BattleEffectRegister(func_801B2238);
                                                            func_801B1484(0x64, 0, 0xF, 0x1E);
                                                        }
                                                        if (frame < 10 && (frame & 1) == 0) {
                                                            effectSlot =
                                                                (Choco0Data*)&g_BattleEffectSlots[BattleEffectRegister(
                                                                    func_801B1F70)];
                                                            effectSlot->Pos.vx = (rand() % 6000) - 0xBB8;
                                                            effectSlot->Pos.vy = (rand() % 5000) - 0x1388;
                                                            effectSlot->Pos.vz = (rand() % 6000) + 0x1B58;
                                                            effectSlot->u.velocity.vx = rand() & 0xFFF;
                                                            effectSlot->u.velocity.vy = rand() & 0xFFF;
                                                            effectSlot->u.velocity.vz = rand() & 0xFFF;
                                                            scale = (rand() % 0x80) + 0x100;
                                                            effectSlot->unk16 = scale;
                                                            effectSlot->Scale = scale;
                                                            smokeEffect =
                                                                (Choco0Data*)&g_BattleEffectSlots[BattleEffectRegister(
                                                                    func_801B1DC0)];
                                                            smokeEffect->Pos = effectSlot->Pos;
                                                            smokeEffect->u.velocity = effectSlot->u.velocity;
                                                            scale = (rand() % 0x200) + 0x400;
                                                            smokeEffect->unk16 = scale;
                                                            smokeEffect->Scale = scale;
                                                            smokeEffect =
                                                                (Choco0Data*)&g_BattleEffectSlots[BattleEffectRegister(
                                                                    func_801B1C48)];
                                                            smokeEffect->Pos = effectSlot->Pos;
                                                            smokeEffect->Scale = 0x1000;
                                                        }
                                                        if (frame == 0) {
                                                            BattleAkaoCommand(0x22, 0x40, 0x285, 0x286, 0x287);
                                                        }
                                                    } else {
                                                        frame -= 15;
                                                        if (frame < 30) {
                                                            if (frame == 0) {
                                                                for (i = 0; i < 10; i++) {
                                                                    if ((D_801EFC88 >> i) & 1) {
                                                                        func_800D5774(i);
                                                                    }
                                                                }
                                                            }
                                                        } else {
                                                            BattleFixedPointRampUpdateInit(0, 5);
                                                            D_800F8380 = 0;
                                                            effect->StartFrame = -1;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}
void func_801B37F8(void) {
    BattleModel* model;
    KnightsData* effect;
    VahamutQueueEvent* event;
    s32 frame;
    s32 curve;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = &g_BattleModels[3];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame >= 0x54) {
            frame -= 0x54;
            if (frame < 0x3C) {
                if (frame == 0) {
                    event = (VahamutQueueEvent*)BattleEventQueuePush(1);
                    ApplyMatrixSV(&D_801EEE80, &D_801EF2F0, D_801EF2F8);
                    event->Pos.vx = D_801EF2F8->vx + (u16)D_801EEE80.t[0];
                    event->Pos.vy = D_801EF2F8->vy + (u16)D_801EEE80.t[1];
                    event->Pos.vz = D_801EF2F8->vz + (u16)D_801EEE80.t[2];
                    event->Scale = (u16)D_801EEE78.vy + 0x800;
                    model->scale = 0xC00;
                }
                curve = func_801B01C0((frame << 12) / 60, 0x280);
                D_801EF2F0.vy = ((curve * 23500) >> 12) - 0x6B6C;
            } else {
                frame -= 0x3C;
                if (frame < 0x41) {
                    curve = func_801B01C0((frame << 12) / 65, -0x1FF);
                    D_801EF2F0.vy = ((curve * -3000) >> 12) - 0xFA0;
                } else {
                    frame -= 0x41;
                    if (frame < 0x69) {
                        if (frame == 0) {
                            D_801EF2F0.vy = -0x1B58;
                        }
                        if (frame == 0x68) {
                            BattleEventQueuePush(2);
                            effect->StartFrame = -1;
                        }
                    }
                }
            }
        }
        ApplyMatrixSV(&D_801EEE80, &D_801EF2F0, D_801EF2F8);
        model->rootTrans.vx = D_801EF2F8->vx + (u16)D_801EEE80.t[0];
        model->rootTrans.vy = D_801EF2F8->vy + (u16)D_801EEE80.t[1];
        model->rootTrans.vz = D_801EF2F8->vz + (u16)D_801EEE80.t[2];
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B3AB8(s32 targetMask, s32 callbackArg) {
    SVECTOR center;

    BattleSetLoadTimToVram(D_801B3BF8, 0, 0, 0);
    D_801EFC88 = targetMask;
    BattleEntityGetCenter(targetMask, &center);
    if (center.vz < (s16)*(u16*)((u8*)&D_80151A50 + callbackArg * 0xB9C)) {
        D_801EEE80.t[2] = center.vz + 0x2710;
        D_801EEE78.vy = 0x800;
    } else {
        D_801EEE80.t[2] = center.vz - 0x2710;
    }
    RotMatrixYXZ(&D_801EEE78, &D_801EEE80);
    BattleEffectRegister(func_801B37F8);
    BattleEffectRegister(func_801B31D8);
    if (rand() & 0x100) {
        func_801B12E4(D_801EEEC0, &D_801EEE80, callbackArg);
    } else {
        func_801B12E4(D_801EEFF0, &D_801EEE80, callbackArg);
    }
    D_800F8380 |= 8;
}
