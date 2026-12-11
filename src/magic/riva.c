//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include <psxsdk/inline_o.h>

void* func_800D7D3C(void* desc, u_long** ot, int depth, void* packet);
extern s32 D_80163C74;
extern SVECTOR D_801F3538;
extern SVECTOR D_801F3540;
extern s16 D_801F3552;
extern s16 D_801F3562;

extern EffectModel D_801DD26C;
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
    /* 0x1C */ union {
        s32 unk1C;
        struct {
            s16 Background;
            s16 Caster;
        } summon;
    } tail;
} Choco0Data;

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR velocity;
} RivaParticle;

typedef struct {
    s32 type;
    SVECTOR Pos;
    s16 pad0C[2];
    s16 Rotation;
} RivaCameraEvent;

s32 rand(void);
extern s8 D_800F8380;
extern RivaParticle* D_801DD260;
extern SVECTOR D_801DD264;
extern SVECTOR D_801F3668;
extern SVECTOR D_801F3670;
extern Choco0Data* D_801F36D8;
extern Choco0Data* D_801F49A0;
extern s16 D_801F49A4;
extern BattleModel* D_801F49B8;
extern MATRIX D_801F49C0;
extern u_long D_801B3268[];
extern s16 D_801F49AC;
extern s16 D_801F49B0;
extern BattleModel* D_801F49BC;
extern u8 D_800FA6D4;
extern s16 D_801F3444[];
extern s16 D_801F337C[];
void func_801B0194(void);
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
extern PhoenixCameraPath D_801F3678;
extern PhoenixCameraPath D_801F36A4;
extern PhoenixCameraPath* D_801F36D0;
extern PhoenixCameraPath* D_801F36D4;
extern s16 D_80162084;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;
extern Choco0Data g_BattleEffectSlots[];
extern BattleWorldView D_801F49E0;
extern MATRIX D_801F3518;
extern MATRIX D_801F35DC;
extern ModelRenderDesc D_801F35CC;
extern s16 D_801D1934[];
extern s16* D_801DD178[];
extern s16* D_801DD25C;
extern ModelRenderDesc D_801F3634;
extern SVECTOR D_801F3644;
typedef union {
    SVECTOR vector;
    s16 values[4];
} RivaVertex;
extern s32 D_801CB328;
extern RivaVertex D_801CB32C[];
extern SVECTOR D_801F36DC[];
extern SVECTOR D_801F403C[];
extern s32 D_801F499C;

void func_801B309C(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0040(s32 targetMask, s32 callbackArg) {
    func_801B309C(targetMask, callbackArg);
    return &D_801DD26C;
}

static s32 func_801B0068(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = ((s16*)&D_801F49E0.rot)[-word - 1];
    }
    return word;
}

static s32 func_801B00A4(s32 value, s32 curve) {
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

void func_801B0194(void) {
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
            D_801F3678.ActorIndex = -1;
            D_801F36A4.ActorIndex = -1;
            D_801F3678.FramesLeft = 0;
            D_801F36A4.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801F3678.FramesLeft == 0 || D_801F36A4.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801F36D0 = &D_801F3678;
                D_801F36D4 = &D_801F36A4;
            } else {
                D_801F36D0 = &D_801F36A4;
                D_801F36D4 = &D_801F3678;
            }
            D_801F36D0->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801F36D0->Opcode) {
            case CAM_OP_SET_POS:
                D_801F36D0->Pos.vx = *effect->u.camera.Script++;
                D_801F36D0->Pos.vy = *effect->u.camera.Script++;
                D_801F36D0->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801F36D0->FramesLeft = func_801B0068(&effect->u.camera.Script);
                D_801F36D0->Step.vx = (*effect->u.camera.Script++ - D_801F36D0->Pos.vx) / D_801F36D0->FramesLeft;
                D_801F36D0->Step.vy = (*effect->u.camera.Script++ - D_801F36D0->Pos.vy) / D_801F36D0->FramesLeft;
                D_801F36D0->Step.vz = (*effect->u.camera.Script++ - D_801F36D0->Pos.vz) / D_801F36D0->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801F36D4->Pos.vx - D_801F36D0->Pos.vx;
                delta->vy = D_801F36D4->Pos.vy - D_801F36D0->Pos.vy;
                delta->vz = D_801F36D4->Pos.vz - D_801F36D0->Pos.vz;
                D_801F36D0->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801F36D0->StartPos = D_801F36D0->Pos;
                D_801F36D0->FramesLeft = func_801B0068(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801F36D0->Step.vx = (delta->vx - D_801F36D0->Pos.vx) / D_801F36D0->FramesLeft;
                D_801F36D0->Step.vy = (delta->vy - D_801F36D0->Pos.vy) / D_801F36D0->FramesLeft;
                D_801F36D0->Step.vz = (delta->vz - D_801F36D0->Pos.vz) / D_801F36D0->FramesLeft;
                if (D_801F36D4->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801F36D4->Pos.vx + D_801F36D4->Step.vx * D_801F36D4->FramesLeft;
                    otherEnd->vy = D_801F36D4->Pos.vy + D_801F36D4->Step.vy * D_801F36D4->FramesLeft;
                    otherEnd->vz = D_801F36D4->Pos.vz + D_801F36D4->Step.vz * D_801F36D4->FramesLeft;
                } else {
                    otherEnd->vx = D_801F36D4->Pos.vx;
                    otherEnd->vy = D_801F36D4->Pos.vy;
                    otherEnd->vz = D_801F36D4->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801F36D0->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801F36D0->u.dolly.Distance) /
                    D_801F36D0->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801F36D0->FramesLeft = func_801B0068(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801F36D0->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801F36D0->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801F36D0->Pos.vz;
                D_801F36D0->StartPos.vx = ((delta->vx - D_801F36D0->Step.vx * D_801F36D0->FramesLeft) * 2) /
                                          (D_801F36D0->FramesLeft * D_801F36D0->FramesLeft);
                D_801F36D0->StartPos.vy = ((delta->vy - D_801F36D0->Step.vy * D_801F36D0->FramesLeft) * 2) /
                                          (D_801F36D0->FramesLeft * D_801F36D0->FramesLeft);
                D_801F36D0->StartPos.vz = ((delta->vz - D_801F36D0->Step.vz * D_801F36D0->FramesLeft) * 2) /
                                          (D_801F36D0->FramesLeft * D_801F36D0->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801F36D0->FramesLeft = func_801B0068(&effect->u.camera.Script);
                D_801F36D0->Curve = *effect->u.camera.Script++;
                D_801F36D0->u.ease.Progress = 0;
                D_801F36D0->StartPos.vx = D_801F36D0->Pos.vx;
                D_801F36D0->StartPos.vy = D_801F36D0->Pos.vy;
                D_801F36D0->StartPos.vz = D_801F36D0->Pos.vz;
                D_801F36D0->u.ease.ProgressStep = 0x1000 / D_801F36D0->FramesLeft;
                D_801F36D0->Step.vx = *effect->u.camera.Script++ - D_801F36D0->Pos.vx;
                D_801F36D0->Step.vy = *effect->u.camera.Script++ - D_801F36D0->Pos.vy;
                D_801F36D0->Step.vz = *effect->u.camera.Script++ - D_801F36D0->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801F36D0->ActorIndex = *effect->u.camera.Script++;
                if (D_801F36D0->ActorIndex == 0) {
                    D_801F36D0->ActorIndex = effect->Scale;
                }
                D_801F36D0->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801F36D0->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 9:
                D_801F36D0->FramesLeft = func_801B0068(&effect->u.camera.Script);
                break;
            case 8:
                D_80162084 = *effect->u.camera.Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801F36D0 = &D_801F3678;
        D_801F36D4 = &D_801F36A4;
        for (i = 0; i < 2; i++) {
            switch (D_801F36D0->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801F36D0->Step.vx += D_801F36D0->StartPos.vx;
                D_801F36D0->Step.vy += D_801F36D0->StartPos.vy;
                D_801F36D0->Step.vz += D_801F36D0->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801F36D0->Pos.vx += D_801F36D0->Step.vx;
                D_801F36D0->Pos.vy += D_801F36D0->Step.vy;
                D_801F36D0->Pos.vz += D_801F36D0->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801F36D0->StartPos.vx += D_801F36D0->Step.vx;
                D_801F36D0->StartPos.vy += D_801F36D0->Step.vy;
                D_801F36D0->StartPos.vz += D_801F36D0->Step.vz;
                D_801F36D0->u.dolly.Distance += D_801F36D0->u.dolly.DistanceStep;
                worldPos->vx = D_801F36D4->Pos.vx - D_801F36D0->StartPos.vx;
                worldPos->vy = D_801F36D4->Pos.vy - D_801F36D0->StartPos.vy;
                worldPos->vz = D_801F36D4->Pos.vz - D_801F36D0->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801F36D0->Pos.vx = D_801F36D4->Pos.vx - ((delta->vx * D_801F36D0->u.dolly.Distance) >> 12);
                D_801F36D0->Pos.vy = D_801F36D4->Pos.vy - ((delta->vy * D_801F36D0->u.dolly.Distance) >> 12);
                D_801F36D0->Pos.vz = D_801F36D4->Pos.vz - ((delta->vz * D_801F36D0->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801F36D0->u.ease.Progress += D_801F36D0->u.ease.ProgressStep;
                t = func_801B00A4(t, D_801F36D0->Curve);
                D_801F36D0->Pos.vx = D_801F36D0->StartPos.vx + ((D_801F36D0->Step.vx * t) >> 12);
                D_801F36D0->Pos.vy = D_801F36D0->StartPos.vy + ((D_801F36D0->Step.vy * t) >> 12);
                D_801F36D0->Pos.vz = D_801F36D0->StartPos.vz + ((D_801F36D0->Step.vz * t) >> 12);
                break;
            }
            D_801F36D0->FramesLeft--;
            D_801F36D0 = &D_801F36A4;
            D_801F36D4 = &D_801F3678;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801F3678.Opcode != 9) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801F3678.ActorIndex == -1) {
                RotTrans(&D_801F3678.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801F3678.Pos, worldPos);
                if (D_801F3678.PartIndex != -1) {
                    BattleGetPartPosition(D_801F3678.ActorIndex, D_801F3678.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801F3678.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801F3678.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801F3678.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801F36A4.Opcode != 9) {
            if (D_801F36A4.ActorIndex == -1) {
                RotTrans(&D_801F36A4.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801F36A4.Pos, worldPos);
                if (D_801F36A4.PartIndex != -1) {
                    BattleGetPartPosition(D_801F36A4.ActorIndex, D_801F36A4.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801F36A4.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801F36A4.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801F36A4.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801F3678.Opcode != 9) {
            g_BattleCameraPos = D_801F3678.Pos;
        }
        if (D_801F36A4.Opcode != 9) {
            g_BattleCameraTarget = D_801F36A4.Pos;
        }
    }
}

static void func_801B11C8(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0194)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

MATRIX* func_801B122C(SVECTOR* pos, s32 scale, s32 depthBias) {
    VECTOR normal;
    s32 flag;

    D_801F3518.m[0][0] = D_801F3518.m[1][1] = D_801F3518.m[2][2] = scale;
    SetRotMatrix(&D_801F49E0);
    SetTransMatrix(&D_801F49E0);
    RotTrans(pos, (VECTOR*)D_801F3518.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)D_801F3518.t, &normal);
        D_801F3518.t[0] = ((depthBias * normal.vx) >> 12) + D_801F3518.t[0];
        D_801F3518.t[1] = ((depthBias * normal.vy) >> 12) + D_801F3518.t[1];
        D_801F3518.t[2] = ((depthBias * normal.vz) >> 12) + D_801F3518.t[2];
    }
    SetRotMatrix(&D_801F3518);
    SetTransMatrix(&D_801F3518);
    return &D_801F3518;
}

MATRIX* func_801B1348(SVECTOR* pos, s32 depthBias, MATRIX* m) {
    VECTOR normal;
    s32 flag;

    SetRotMatrix(&D_801F49E0.m);
    SetTransMatrix(&D_801F49E0.m);
    RotTrans(pos, (VECTOR*)m->t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)m->t, &normal);
        m->t[0] = ((depthBias * normal.vx) >> 12) + m->t[0];
        m->t[1] = ((depthBias * normal.vy) >> 12) + m->t[1];
        m->t[2] = ((depthBias * normal.vz) >> 12) + m->t[2];
    }
    return m;
}

void func_801B142C(void) {
    s32 offset;
    s32 count;
    s32 index;
    s32 vertexCount;
    s32 outputIndex;
    u8 unused[0x10];
    RivaVertex* vertices;
    s16* group;
    s32 index0;
    s32 index1;
    s32 index2;
    s32 index3;

    vertices = D_801CB32C;
    offset = D_801CB328 / 8;
    group = (s16*)(offset + vertices);
    count = group[0];
    group += 2;
    index = 0;
    vertexCount = 0;
    if (count > 0) {
        outputIndex = 0;
        do {
            index0 = group[0] / 8;
            index1 = group[1] / 8;
            index2 = group[2] / 8;
            D_801F403C[outputIndex].vx =
                (vertices[index0].vector.vx + vertices[index1].vector.vx + vertices[index2].vector.vx) / 6;
            D_801F403C[outputIndex].vy =
                (vertices[index0].vector.vy + vertices[index1].vector.vy + vertices[index2].vector.vy) / 6;
            D_801F403C[outputIndex].vz =
                (vertices[index0].vector.vz + vertices[index1].vector.vz + vertices[index2].vector.vz) / 6;
            group += 8;
            vertexCount++;
            index++;
            D_801F36DC[outputIndex].vx = D_801F36DC[outputIndex].vy = D_801F36DC[outputIndex].vz = 0;
            outputIndex++;
        } while (index < count);
    }
    count = group[0];
    group += 2;
    index = 0;
    if (count > 0) {
        do {
            index0 = group[0] / 8;
            index1 = group[1] / 8;
            index2 = group[2] / 8;
            index3 = group[3] / 8;
            group += 10;
            D_801F403C[vertexCount].vx =
                (vertices[index0].vector.vx + vertices[index1].vector.vx + vertices[index2].vector.vx +
                 vertices[index3].vector.vx) /
                8;
            D_801F403C[vertexCount].vy =
                (vertices[index0].vector.vy + vertices[index1].vector.vy + vertices[index2].vector.vy +
                 vertices[index3].vector.vy) /
                8;
            D_801F403C[vertexCount].vz =
                (vertices[index0].vector.vz + vertices[index1].vector.vz + vertices[index2].vector.vz +
                 vertices[index3].vector.vz) /
                8;
            D_801F36DC[vertexCount].vx = D_801F36DC[vertexCount].vy = D_801F36DC[vertexCount].vz = 0;
            vertexCount++;
            index++;
        } while (index < count);
    }
    D_801F499C = vertexCount;
}

void func_801B1744(void) {
    MATRIX matrix;
    VECTOR scale;
    Choco0Data* effect;
    s16 frame;
    s16 rawAlpha;
    s16 nextFrame;
    s16 alpha;
    s16* firstColor;
    s16* secondColor;
    s32 firstScale;
    s32 secondScale;
    s32 vertexIndex;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0x2D) {
        rawAlpha = (frame * 0xF0) / 45;
        alpha = rawAlpha;
        if (rawAlpha < 0) {
            alpha = 0;
        } else if (rawAlpha >= 0x100) {
            alpha = 0xFF;
        }
        firstColor = &D_801F3552;
        *firstColor = alpha;
        RotMatrixYXZ(&D_801F3538, &matrix);
        firstScale = (effect->AnimationFrame * 0x66) + 0x600;
        scale.vz = firstScale;
        scale.vy = firstScale;
        scale.vx = firstScale;
        ScaleMatrix(&matrix, &scale);
        matrix.t[0] = (s32)effect->Pos.vx;
        matrix.t[1] = (s32)effect->Pos.vy;
        matrix.t[2] = (s32)effect->Pos.vz;
        CompMatrix(&D_801F49E0.m, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        D_80163C74 = func_800D29D4((ModelRenderDesc*)(firstColor - 5), (u32**)g_cDb->unk70, 0xC, (void*)D_80163C74);
        RotMatrixYXZ(&D_801F3540, &matrix);
        secondScale = (effect->AnimationFrame * 0x88) + 0x800;
        scale.vz = secondScale;
        scale.vy = secondScale;
        scale.vx = secondScale;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&D_801F49E0.m, &matrix, &matrix);
        SetRotMatrix(&matrix);
        D_80163C74 =
            (s32)func_800D29D4((ModelRenderDesc*)(firstColor - 5), (u32**)g_cDb->unk70, 0xC, (void*)D_80163C74);
    } else {
        if (D_80062D98 == 0) {
            for (vertexIndex = 0; vertexIndex < D_801F499C; vertexIndex++) {
                D_801F36DC[vertexIndex].vx += D_801F403C[vertexIndex].vx;
                D_801F36DC[vertexIndex].vy += D_801F403C[vertexIndex].vy;
                D_801F36DC[vertexIndex].vz += D_801F403C[vertexIndex].vz;
            }
        }
        secondColor = &D_801F3562;
        *secondColor = 0xFF - (((effect->AnimationFrame - 0x2D) * 0xFF) / 19);
        RotMatrixYXZ(&D_801F3538, &matrix);
        scale.vz = 0x1800;
        scale.vy = 0x1800;
        scale.vx = 0x1800;
        ScaleMatrix(&matrix, &scale);
        matrix.t[0] = (s32)effect->Pos.vx;
        matrix.t[1] = (s32)effect->Pos.vy;
        matrix.t[2] = (s32)effect->Pos.vz;
        CompMatrix(&D_801F49E0.m, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        D_80163C74 =
            (s32)func_800D7D3C((ModelRenderDesc*)(secondColor - 5), (u_long**)g_cDb->unk70, 0xC, (void*)D_80163C74);
        RotMatrixYXZ(&D_801F3540, &matrix);
        scale.vz = 0x2000;
        scale.vy = 0x2000;
        scale.vx = 0x2000;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&D_801F49E0.m, &matrix, &matrix);
        SetRotMatrix(&matrix);
        D_80163C74 =
            (s32)func_800D7D3C((ModelRenderDesc*)(secondColor - 5), (u_long**)g_cDb->unk70, 0xC, (void*)D_80163C74);
    }
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame < 0x41) {
            D_801F3538.vx = (u16)D_801F3538.vx + 0x10;
            D_801F3538.vy = (u16)D_801F3538.vy + 0x20;
            D_801F3538.vz += 0x40;
            D_801F3540.vx = (u16)D_801F3540.vx - 0x10;
            D_801F3540.vy = (u16)D_801F3540.vy - 0x20;
            D_801F3540.vz -= 0x40;
        }
        if (effect->AnimationFrame == 0x2D) {
            func_801B142C();
        }
        if (effect->AnimationFrame >= 0x41) {
            effect->StartFrame = -1;
        }
    }
}

extern BattleSpriteDesc D_801F356C;
extern MATRIX D_801F357C;

void func_801B1C10(void) {
    SVECTOR pos;
    VECTOR a;
    VECTOR b;
    VECTOR normal;
    Choco0Data* effect;
    MATRIX* matrix;
    u8* color;
    u8* green;
    u8* blue;
    s32 value;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame < 0xF) {
            effect->Pos.vx += effect->u.velocity.vx;
            effect->Pos.vy += effect->u.velocity.vy;
            effect->Pos.vz += effect->u.velocity.vz;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    a.vx = effect->u.velocity.vx;
    a.vy = effect->u.velocity.vy;
    a.vz = effect->u.velocity.vz;
    b.vx = 0;
    b.vy = 0;
    b.vz = 0x1000;
    OuterProduct0(&a, &b, &normal);
    while ((normal.vx < 0 ? -normal.vx : normal.vx) > 0x4000 | (normal.vy < 0 ? -normal.vy : normal.vy) > 0x4000 |
           (normal.vz < 0 ? -normal.vz : normal.vz) > 0x4000) {
        normal.vx /= 2;
        normal.vy /= 2;
        normal.vz /= 2;
    }
    VectorNormal(&normal, &normal);
    pos.vx = effect->Pos.vx + ((rsin(effect->AnimationFrame * 136) * normal.vx) >> 14);
    pos.vy = effect->Pos.vy + ((rsin(effect->AnimationFrame * 136) * normal.vy) >> 14);
    pos.vz = effect->Pos.vz + ((rsin(effect->AnimationFrame * 136) * normal.vz) >> 14);
    color = &D_801F356C.r;
    green = color + 1;
    blue = color + 2;
    value = (effect->AnimationFrame < 7) ? effect->AnimationFrame * 18 : 0x80;
    *blue = value;
    *green = value;
    *color = value;
    value = rsin((effect->AnimationFrame * 500) & 0xFFC);
    matrix = &D_801F357C;
    if (value < 0) {
        value += 0xF;
    }
    matrix->m[0][0] = (value >> 4) + 0x800;
    value = rcos((effect->AnimationFrame * 500) & 0xFFC);
    if (value < 0) {
        value += 0xF;
    }
    matrix->m[1][1] = (value >> 4) + 0x800;
    func_801B1348(&pos, 0, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_80163C74 = BattleEffectSpriteAdd(&D_801F356C, g_cDb->unk70, 0xC, D_80163C74);
}

extern BattleSpriteDesc D_801F359C;
extern MATRIX D_801F35AC;

void func_801B1F8C(Choco0Data* effect) {
    s32 sinValue;
    s32 cosValue;
    MATRIX* matrix;

    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->u.velocity.vx;
        effect->Pos.vy += effect->u.velocity.vy;
        effect->Pos.vz += effect->u.velocity.vz;
        if (effect->Pos.vy >= 0) {
            effect->StartFrame = -1;
            return;
        }
    }
    effect->u.velocity.vy += 12;
    effect->u.velocity.vx -= effect->u.velocity.vx >> 3;
    effect->u.velocity.vz -= effect->u.velocity.vz >> 3;
    sinValue = rsin((effect->AnimationFrame * 500) & 0xFFC);
    matrix = &D_801F35AC;
    if (sinValue < 0) {
        sinValue += 0xF;
    }
    matrix->m[0][0] = (sinValue >> 4) + 0x600;
    cosValue = rcos((effect->AnimationFrame * 500) & 0xFFC);
    if (cosValue < 0) {
        cosValue += 0xF;
    }
    D_801F35AC.m[1][1] = (cosValue >> 4) + 0x600;
    func_801B1348(&effect->Pos, 0, &D_801F35AC);
    SetRotMatrix(&D_801F35AC);
    SetTransMatrix(&D_801F35AC);
    D_80163C74 = BattleEffectSpriteAdd(&D_801F359C, g_cDb->unk70, 0xC, D_80163C74);
}

void func_801B2104(void) {
    s32 offset;
    s32 i;
    s32 activeCount;
    s32 freeFrame;
    Choco0Data* effect;

    activeCount = 0;
    i = 0;
    freeFrame = -1;
    offset = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (; i < 300; i++) {
        u8* particle = (u8*)D_801DD260 + offset;
        offset += 0x14;
        if (*(s16*)particle != freeFrame) {
            func_801B1F8C((Choco0Data*)particle);
            activeCount++;
        }
    }
    if (activeCount == 0) {
        effect->StartFrame = -1;
    }
}

void func_801B21B0(void) {
    Choco0Data* effect;
    MATRIX matrix;
    MATRIX* scene;
    s32 count;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    angle = rsin((effect->AnimationFrame << 6) & 0xFC0);
    angle = (angle >> 5) + 0x1000;
    scene = &D_801F35DC;
    scene->m[0][0] = D_801F35DC.m[1][1] = D_801F35DC.m[2][2] = angle;
    CompMatrix(&D_801F49E0.m, scene, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    if (effect->AnimationFrame - 0x87 < 0) {
        D_801F35CC.flags = 0;
        D_801F35CC.color = 0x80;
        D_80163C74 = func_800D29D4(&D_801F35CC, g_cDb->unk70, 0xC, (void*)D_80163C74);
    } else {
        if (effect->AnimationFrame - 0xB6 < 0) {
            D_801F35CC.flags = 0;
            D_801F35CC.color = 0x80;
            count = 0;
        } else {
            effect->StartFrame = -1;
            return;
        }
        D_80163C74 = func_800D29D4(&D_801F35CC, (u_long**)&g_cDb->unk70[0xFFF], count, (void*)D_80163C74);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

extern ModelRenderDesc D_801F35FC;
extern ModelRenderDesc D_801F360C;
extern SVECTOR D_801F361C;
extern SVECTOR D_801F3624;
extern SVECTOR D_801F362C;

void func_801B2308(void) {
    long otz;
    long flag;
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetRotMatrix((MATRIX*)&D_801F49E0);
    SetTransMatrix((MATRIX*)&D_801F49E0);
    RotMatrixYXZ(&D_801F361C, (MATRIX*)0x1F800000);
    ((MATRIX*)0x1F800000)->t[0] = effect->Pos.vx;
    ((MATRIX*)0x1F800000)->t[1] = 0x1000 - effect->AnimationFrame * 0x5D;
    ((MATRIX*)0x1F800000)->t[2] = effect->Pos.vz;
    CompMatrix((MATRIX*)&D_801F49E0, (MATRIX*)0x1F800000, (MATRIX*)0x1F800020);
    SetRotMatrix((MATRIX*)0x1F800020);
    SetTransMatrix((MATRIX*)0x1F800020);
    otz = RotTransPers(&D_801F362C, &flag, &flag, &flag) >> 2;
    otz *= 4;
    D_80163C74 = func_800D29D4(&D_801F35FC, &g_cDb->unk70[(otz >> 2) + 1], 0, (void*)D_80163C74);
    RotMatrixYXZ(&D_801F3624, (MATRIX*)0x1F800000);
    ((MATRIX*)0x1F800000)->t[1] -= effect->AnimationFrame * 100 / 45;
    CompMatrix((MATRIX*)&D_801F49E0, (MATRIX*)0x1F800000, (MATRIX*)0x1F800020);
    SetRotMatrix((MATRIX*)0x1F800020);
    SetTransMatrix((MATRIX*)0x1F800020);
    D_80163C74 = func_800D29D4(&D_801F360C, &g_cDb->unk70[otz >> 2], 0, (void*)D_80163C74);
    if (D_80062D98 == 0) {
        D_801F361C.vx = (u16)D_801F361C.vx - 0x40;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->u.velocity.vz;
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        if (effect->AnimationFrame >= 0x2D) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B254C(s16* a, s16* b, s16* out, s32 div, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        out[0] = (b[0] - a[0]) / div;
        out[1] = (b[1] - a[1]) / div;
        out[2] = (b[2] - a[2]) / div;
        a += 4;
        b += 4;
        out += 4;
    }
}

void func_801B2670(u16* dst, u16* src, s32 count) {
    s32 i;
    s32 unused;
    u16* d = dst;
    u16* s = src;

    for (i = 0; i < count; i++) {
        dst = d + 2;
        src = s + 2;
        d[0] += s[0];
        dst[-1] = dst[-1] + src[-1];
        dst[0] += src[0];
        d += 4;
        s += 4;
    }
}

void func_801B26E4(void) {
    Choco0Data* effect;
    MATRIX localMatrix;
    MATRIX worldMatrix;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0 && effect->AnimationFrame < 27) {
        if (effect->AnimationFrame % 4 == 0) {
            func_801B254C(D_801D1934, D_801DD178[effect->AnimationFrame / 4], D_801DD25C, 4, 480);
        }
        func_801B2670((u16*)D_801D1934, (u16*)D_801DD25C, 480);
    }
    RotMatrixYXZ(&D_801F3644, &localMatrix);
    localMatrix.t[0] = effect->Pos.vx;
    localMatrix.t[1] = effect->Pos.vy;
    localMatrix.t[2] = effect->Pos.vz;
    CompMatrix(&D_801F49E0.m, &localMatrix, &worldMatrix);
    if (effect->AnimationFrame >= 47) {
        SetFarColor(0, 0, 0);
        D_801F3634.flags = 0xC8;
        D_801F3634.color = ((effect->AnimationFrame - 47) << 12) / 15;
    } else {
        D_801F3634.flags = 0xC0;
        D_801F3634.color = 0;
    }
    SetRotMatrix(&worldMatrix);
    SetTransMatrix(&worldMatrix);
    D_80163C74 = func_800D29D4(&D_801F3634, g_cDb->unk70, 12, (void*)D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vz += effect->u.velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 62) {
            effect->StartFrame = -1;
        }
    }
}

extern s16 D_801F3664[];
extern s32 D_801DD198;

void func_801B28EC(void) {
    Choco0Data* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801F3664[0] = effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, -500);
    desc = (SpriteRenderDesc*)((u8*)D_801F3664 - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801DD198) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B29B0(void) {
    MATRIX matrix;
    SVECTOR offset;
    Choco0Data* particle;
    Choco0Data* effect;
    s32 frame;
    s32 i;
    RivaParticle* spark;
    RivaCameraEvent* event;
    s32 angle;
    s16 spread;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &D_801F49C0, &D_801F49E0.m);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 60) {
            if (frame == 0) {
                BattleAkaoCommand(0x2A, 0x40, 0x13);
            }
            if (effect->AnimationFrame == 15) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B1744)];
                particle->Pos = effect->Pos;
            }
            if (effect->AnimationFrame < 45) {
                for (i = 0; i < 2; i++) {
                    particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B1C10)];
                    D_801F3668.vx += 0x456;
                    D_801F3668.vy += 0x567;
                    D_801F3668.vz += 0x678;
                    RotMatrixYXZ(&D_801F3668, &matrix);
                    D_801F3670.vx = (((frame * 0x1800 / 45 + 0x600) * 1000) >> 12) + 3000;
                    ApplyMatrixSV(&matrix, &D_801F3670, &offset);
                    particle->Pos.vx = effect->Pos.vx + offset.vx;
                    particle->Pos.vy = effect->Pos.vy + offset.vy;
                    particle->Pos.vz = effect->Pos.vz + offset.vz;
                    particle->u.velocity.vx = -offset.vx / 15;
                    particle->u.velocity.vy = -offset.vy / 15;
                    particle->u.velocity.vz = -offset.vz / 15;
                }
            }
        } else if ((frame -= 60) < 15) {
            i = 0;
            if (frame == 0) {
                do {
                    D_801DD260[i].StartFrame = 0;
                    D_801F3668.vx += 0x456;
                    D_801F3668.vy += 0x567;
                    D_801F3668.vz += 0x678;
                    RotMatrixYXZ(&D_801F3668, &matrix);
                    D_801F3670.vx = 1500;
                    ApplyMatrixSV(&matrix, &D_801F3670, &offset);
                    spark = &D_801DD260[i];
                    spark->Pos.vx = effect->Pos.vx + offset.vx;
                    spark->Pos.vy = effect->Pos.vy + offset.vy;
                    spark->Pos.vz = effect->Pos.vz + offset.vz;
                    spark->velocity.vx = offset.vx >> 2;
                    spark->velocity.vy = offset.vy >> 2;
                    spark->velocity.vz = offset.vz >> 2;
                    i++;
                } while (i < 300);
                BattleEffectRegister(func_801B2104);
                D_801F36D8 = &g_BattleEffectSlots[BattleEffectRegister(func_801B21B0)];
                event = (RivaCameraEvent*)BattleEventQueuePush(1);
                event->Pos.vx = 0;
                event->Pos.vy = 0;
                event->Pos.vz = D_801F49C0.t[2];
                event->Rotation = D_801DD264.vy + 0x800;
            }
        } else if ((frame -= 15) < 20) {
        } else if ((frame -= 20) < 10) {
        } else if ((frame -= 10) < 30) {
            if (frame == 0) {
                BattleAkaoCommand(0x28, 0x40, 0xE);
                BattleAkaoCommand(0x29, 0x40, 0x11);
            }
        } else if ((frame -= 30) < 15) {
        } else if ((frame -= 15) < 30) {
            if (frame == 0) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B2308)];
                particle->Pos.vz = -5000;
                particle->Pos.vx = 0;
                particle->Pos.vy = 0;
                particle->u.velocity.vx = 0;
                particle->u.velocity.vz = 80;
                ((s16*)&particle->tail.unk1C)[0] = ((s16*)&effect->tail.unk1C)[0];
                ((s16*)&particle->tail.unk1C)[1] = ((s16*)&effect->tail.unk1C)[1];
                D_801F49A0 = particle;
            }
        } else if ((frame -= 30) < 15) {
            if (frame == 13) {
                BattleEventQueuePush(2);
            }
        } else if ((frame -= 15) < 27) {
            if (frame == 0) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B26E4)];
                particle->Pos.vy = -200;
                particle->Pos.vz = -15000;
                particle->Pos.vx = 0;
                particle->u.velocity.vx = 0;
                particle->u.velocity.vy = 0;
                particle->u.velocity.vz = 500;
            }
        } else if ((frame -= 27) < 35) {
            if (frame == 0) {
                for (i = 0; i < 10; i++) {
                    if ((D_801F49A4 >> i) & 1) {
                        func_800D5774(i);
                    }
                }
            }
            if (frame < 20) {
                for (i = 0; i < 10; i++) {
                    if ((D_801F49A4 >> i) & 1) {
                        particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B28EC)];
                        BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &particle->Pos);
                        spread = (rand() & 0x3FF) + 0x600;
                        angle = (D_801F49B8->rootRot.vy + spread) & 0xFFF;
                        particle->Pos.vx += (rsin(angle) * g_BattleModels[i].collisionRadius) >> 12;
                        particle->Pos.vy = -800;
                        particle->Pos.vz -= (rcos(angle) * g_BattleModels[i].collisionRadius) >> 12;
                    }
                }
            }
        } else {
            D_800F8380 = 0;
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B309C(s32 targetMask, s32 callbackArg) {
    SVECTOR targetPos;
    s32 targetZ;
    MATRIX* sceneMatrix;
    Choco0Data* effect;
    s16 caster;
    BattleSetLoadTimToVram(D_801B3268, 0, 0, 0);
    D_801F49C0.t[0] = 0;
    D_801F49C0.t[1] = 0;
    D_801F49A4 = targetMask;
    BattleEntityGetCenter((s16)targetMask, &targetPos);
    targetZ = targetPos.vz;
    if (g_BattleModels[callbackArg].rootTrans.vz < targetZ) {
        D_801F49C0.t[2] = targetZ - 0x1388;
    } else {
        D_801DD264.vy = 0x800;
        D_801F49C0.t[2] = targetZ + 0x1388;
    }
    sceneMatrix = &D_801F49C0;
    RotMatrixYXZ(&D_801DD264, sceneMatrix);
    D_801F49A4 = targetMask;
    caster = D_801F49AC = callbackArg;
    D_801F49B8 = &g_BattleModels[caster];
    D_801F49B0 = 3;
    D_801F49BC = &g_BattleModels[3];
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B29B0)];
    effect->Pos.vx = 0;
    effect->Pos.vy = -2000;
    effect->Pos.vz = 0;
    effect->tail.summon.Caster = caster;
    effect->tail.summon.Background = D_800FA6D4;
    if (rand() & 0x100) {
        func_801B11C8(D_801F337C, sceneMatrix, callbackArg);
    } else {
        func_801B11C8(D_801F3444, sceneMatrix, callbackArg);
    }
    D_800F8380 |= 8;
}
