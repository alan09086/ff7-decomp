//! PSYQ=3.3 CC1=2.6.3

// Preserve the original volatile pause-byte reads.
#define FF7_PAUSE_FLAG_VOLATILE
#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include <psxsdk/inline_o.h>

typedef struct {
    SVECTOR rotation;
    VECTOR scale;
    MATRIX matrix;
} AlexDebrisTransform;
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    char pad0C[8];
    u8 rotationX, rotationY, rotationZ, pad17;
    s16 scale;
    s16 velocityY;
    char pad1C[4];
} AlexDebrisData;
extern AlexDebrisTransform* D_801EE160;
extern ModelRenderDesc D_801EE144;
extern s32* D_801EE154[3];

typedef struct {
    /* 0x00 */ s16 x1, y1;
    /* 0x04 */ u8 u1, v1;
    /* 0x06 */ u16 tpage;
    /* 0x08 */ s16 x2, y2;
    /* 0x0C */ u8 u2, v2;
    /* 0x0E */ u16 pad2;
    /* 0x10 */ s16 x3, y3;
    /* 0x14 */ u8 u3, v3;
    /* 0x16 */ u16 pad3;
} AlexQuadTail; // POLY_FT4 from x1 onward
extern DB g_db[2];
extern DR_ENV D_801EE1D4;
extern DR_AREA D_801EE214;
extern DR_OFFSET D_801EE220;
extern DVECTOR D_801EE22C;
extern AlexQuadTail D_801EDB88;
extern DVECTOR D_801EDB74;
extern ModelRenderDesc D_801EDB58;
extern s32* D_8016209C;
void* func_801B1124(ModelRenderDesc* desc, u32* ot, s32 otLen, void* prim);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ u32 Color;
    /* 0x18 */ s16 Scale;
    /* 0x1A */ s16 Acceleration;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} AlexSequenceParticle;

typedef struct {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ void* Data;
    /* 0x10 */ s16 Angle;
} AlexSequenceEvent;

extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern s8 D_80153BE0;
extern s8 D_80153BE1;
extern s8 D_80153BE2;
extern u_long D_801BEC4C[];
extern SVECTOR D_801EE168[];
extern SVECTOR* D_801EE178;
void BattleFixedPointRampReconfigure(s32 divisor);
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
void func_800C610C(void);
void func_800D5138(s32 divisor);
void func_801B2FC8(void);
void func_801B3BAC(void);
s32 func_801B3EA0(void);
void func_801B402C(void);
s32 func_801B4348(void);
void func_801B53B0(void);
void func_801B5850(void);
void func_801B5A90(void);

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
} AlexCameraPath;                // size:0x28

typedef struct {
    SVECTOR endpoints[2];
    MATRIX matrix;
} AlexRibbonTransform;
extern AlexRibbonTransform* D_801EDFF8;
void func_801B46E0(void);

extern s16 D_80153D24;
extern s16 D_80153BBE;
extern s16 D_80153BCC;
extern s16 D_80153D22;

extern AlexCameraPath D_801EE17C;
extern AlexCameraPath D_801EE1A4;
extern AlexCameraPath* D_801EE1CC;
extern AlexCameraPath* D_801EE1D0;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;

typedef struct {
    /* 0x00 */ MATRIX matrix;
    /* 0x20 */ char pad20[0xC];
    /* 0x2C */ VECTOR scale;
} AlexScaleTransform;

typedef struct {
    /* 0x00 */ SVECTOR rot;
    /* 0x08 */ VECTOR scale;
    /* 0x18 */ MATRIX matrix;
} AlexFragmentTransform;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR velocity;
    /* 0x14 */ u8 angleX;
    /* 0x15 */ u8 angleY;
    /* 0x16 */ u8 angleZ;
    /* 0x17 */ u8 pad17;
    /* 0x18 */ s16 scale;
    /* 0x1A */ char pad1A[6];
} AlexFragmentData;

extern void* D_80163C74;
extern u16 D_801EDF9C;
extern ModelRenderDesc D_801EDFA4;
extern s32* D_801EDFB4[];
extern AlexFragmentTransform* D_801EDFC0;

extern AlexScaleTransform* D_801EE0B0;
extern ModelRenderDesc D_801EE0A0;

extern ModelRenderDesc D_801EDFFC;
extern u8 D_801DEA40[];
void func_801B3430(SVECTOR* pos, s16 frame, s16 scale);

extern MATRIX D_801EDDEC;
extern MATRIX D_801F0610;
typedef struct {
    SVECTOR vertex[4];
    s32 depthCue;
    s32 flag;
} AlexQuadTransform;
extern AlexQuadTransform* D_801EDFF4;
extern POLY_G4* D_801F060C;

typedef struct {
    s32 ByteSize;
    SVECTOR Vertices[100][3];
} AlexTriangleBlock;
extern AlexTriangleBlock D_801F1C24;

typedef struct {
    s32 ByteSize;
    SVECTOR Vertices[1];
} AlexVertexBlock;

typedef struct {
    SVECTOR vertices[4];
    MATRIX matrix;
    long interp;
    long flag;
} AlexGridTransform;
extern AlexVertexBlock D_801C6DEC;
extern SVECTOR* D_801EDE84[];
extern SVECTOR D_801EE238[];
extern s32 D_801EDEAC;
// Two ordering tables of 256 entries. OT_TYPE gives them native storage of
// 8-byte entries; as words, the native ClearOTagR of table 1 ran over the
// particle data after it (docs/native/native-forms.md).
extern OT_TYPE D_801EFDF0[2][256];
extern MATRIX D_801EDE64;
extern AlexGridTransform* D_801EDF90;
extern ModelRenderDesc D_801EDE54;
extern POLY_F4 D_801EDED0[2][4];

extern s16 D_801F0634[2];

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    char pad04[0x14];
} AlexParticle;
extern AlexParticle D_801F0648[];
typedef void (*AlexParticleCallback)(AlexParticle* particle);
extern AlexParticleCallback D_801F1908[];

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
    /* 0x1C */ s16 HueEnd;
    /* 0x1E */ s16 HueStart;
} Choco0Data;
extern Choco0Data g_BattleEffectSlots[];
extern SVECTOR D_801EDB50;
extern u_long D_801B6BEC[];
extern s32 D_801F0630;
extern s16 D_801EDCC0[];
extern s16 D_801EDBA0[];
extern u8 D_800F8380;
void func_801B2B80(void);
void func_801B5E98(void);
extern MATRIX D_801EDB30;
extern MATRIX D_801EDE0C;
extern MATRIX D_801EDE2C;
extern RECT D_801EDE4C;
void func_801B00A4(void);
void func_801B1BE4(MATRIX* matrix, RECT* rect);
extern EffectModel D_801DED44;
void func_801B6AB0(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0040(s32 targetMask, s32 callbackArg) {
    func_801B6AB0(targetMask, callbackArg);
    return &D_801DED44;
}

static s32 func_801B0068(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801F0634[-word - 1];
    }
    return word;
}

void func_801B00A4(void) {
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
            D_801EE17C.ActorIndex = -1;
            D_801EE1A4.ActorIndex = -1;
            D_801EE17C.FramesLeft = 0;
            D_801EE1A4.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801EE17C.FramesLeft == 0 || D_801EE1A4.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801EE1CC = &D_801EE17C;
                D_801EE1D0 = &D_801EE1A4;
            } else {
                D_801EE1CC = &D_801EE1A4;
                D_801EE1D0 = &D_801EE17C;
            }
            D_801EE1CC->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801EE1CC->Opcode) {
            case CAM_OP_SET_POS:
                D_801EE1CC->Pos.vx = *effect->u.camera.Script++;
                D_801EE1CC->Pos.vy = *effect->u.camera.Script++;
                D_801EE1CC->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801EE1CC->FramesLeft = func_801B0068(&effect->u.camera.Script);
                D_801EE1CC->Step.vx = (*effect->u.camera.Script++ - D_801EE1CC->Pos.vx) / D_801EE1CC->FramesLeft;
                D_801EE1CC->Step.vy = (*effect->u.camera.Script++ - D_801EE1CC->Pos.vy) / D_801EE1CC->FramesLeft;
                D_801EE1CC->Step.vz = (*effect->u.camera.Script++ - D_801EE1CC->Pos.vz) / D_801EE1CC->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801EE1D0->Pos.vx - D_801EE1CC->Pos.vx;
                delta->vy = D_801EE1D0->Pos.vy - D_801EE1CC->Pos.vy;
                delta->vz = D_801EE1D0->Pos.vz - D_801EE1CC->Pos.vz;
                D_801EE1CC->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801EE1CC->StartPos = D_801EE1CC->Pos;
                D_801EE1CC->FramesLeft = func_801B0068(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801EE1CC->Step.vx = (delta->vx - D_801EE1CC->Pos.vx) / D_801EE1CC->FramesLeft;
                D_801EE1CC->Step.vy = (delta->vy - D_801EE1CC->Pos.vy) / D_801EE1CC->FramesLeft;
                D_801EE1CC->Step.vz = (delta->vz - D_801EE1CC->Pos.vz) / D_801EE1CC->FramesLeft;
                if (D_801EE1D0->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801EE1D0->Pos.vx + D_801EE1D0->Step.vx * D_801EE1D0->FramesLeft;
                    otherEnd->vy = D_801EE1D0->Pos.vy + D_801EE1D0->Step.vy * D_801EE1D0->FramesLeft;
                    otherEnd->vz = D_801EE1D0->Pos.vz + D_801EE1D0->Step.vz * D_801EE1D0->FramesLeft;
                } else {
                    otherEnd->vx = D_801EE1D0->Pos.vx;
                    otherEnd->vy = D_801EE1D0->Pos.vy;
                    otherEnd->vz = D_801EE1D0->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801EE1CC->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801EE1CC->u.dolly.Distance) /
                    D_801EE1CC->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801EE1CC->FramesLeft = func_801B0068(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801EE1CC->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801EE1CC->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801EE1CC->Pos.vz;
                D_801EE1CC->StartPos.vx = ((delta->vx - D_801EE1CC->Step.vx * D_801EE1CC->FramesLeft) * 2) /
                                          (D_801EE1CC->FramesLeft * D_801EE1CC->FramesLeft);
                D_801EE1CC->StartPos.vy = ((delta->vy - D_801EE1CC->Step.vy * D_801EE1CC->FramesLeft) * 2) /
                                          (D_801EE1CC->FramesLeft * D_801EE1CC->FramesLeft);
                D_801EE1CC->StartPos.vz = ((delta->vz - D_801EE1CC->Step.vz * D_801EE1CC->FramesLeft) * 2) /
                                          (D_801EE1CC->FramesLeft * D_801EE1CC->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801EE1CC->FramesLeft = func_801B0068(&effect->u.camera.Script);
                D_801EE1CC->u.ease.Progress = 0;
                D_801EE1CC->StartPos.vx = D_801EE1CC->Pos.vx;
                D_801EE1CC->StartPos.vy = D_801EE1CC->Pos.vy;
                D_801EE1CC->StartPos.vz = D_801EE1CC->Pos.vz;
                D_801EE1CC->u.ease.ProgressStep = 0x1000 / D_801EE1CC->FramesLeft;
                D_801EE1CC->Step.vx = *effect->u.camera.Script++ - D_801EE1CC->Pos.vx;
                D_801EE1CC->Step.vy = *effect->u.camera.Script++ - D_801EE1CC->Pos.vy;
                D_801EE1CC->Step.vz = *effect->u.camera.Script++ - D_801EE1CC->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801EE1CC->ActorIndex = *effect->u.camera.Script++;
                if (D_801EE1CC->ActorIndex == 0) {
                    D_801EE1CC->ActorIndex = effect->Scale;
                }
                D_801EE1CC->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801EE1CC->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 8:
                D_801EE1CC->FramesLeft = func_801B0068(&effect->u.camera.Script);
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801EE1CC = &D_801EE17C;
        D_801EE1D0 = &D_801EE1A4;
        for (i = 0; i < 2; i++) {
            switch (D_801EE1CC->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801EE1CC->Step.vx += D_801EE1CC->StartPos.vx;
                D_801EE1CC->Step.vy += D_801EE1CC->StartPos.vy;
                D_801EE1CC->Step.vz += D_801EE1CC->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801EE1CC->Pos.vx += D_801EE1CC->Step.vx;
                D_801EE1CC->Pos.vy += D_801EE1CC->Step.vy;
                D_801EE1CC->Pos.vz += D_801EE1CC->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801EE1CC->StartPos.vx += D_801EE1CC->Step.vx;
                D_801EE1CC->StartPos.vy += D_801EE1CC->Step.vy;
                D_801EE1CC->StartPos.vz += D_801EE1CC->Step.vz;
                D_801EE1CC->u.dolly.Distance += D_801EE1CC->u.dolly.DistanceStep;
                worldPos->vx = D_801EE1D0->Pos.vx - D_801EE1CC->StartPos.vx;
                worldPos->vy = D_801EE1D0->Pos.vy - D_801EE1CC->StartPos.vy;
                worldPos->vz = D_801EE1D0->Pos.vz - D_801EE1CC->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801EE1CC->Pos.vx = D_801EE1D0->Pos.vx - ((delta->vx * D_801EE1CC->u.dolly.Distance) >> 12);
                D_801EE1CC->Pos.vy = D_801EE1D0->Pos.vy - ((delta->vy * D_801EE1CC->u.dolly.Distance) >> 12);
                D_801EE1CC->Pos.vz = D_801EE1D0->Pos.vz - ((delta->vz * D_801EE1CC->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801EE1CC->u.ease.Progress += D_801EE1CC->u.ease.ProgressStep;
                t = rsin(rsin(t / 4) / 4);
                D_801EE1CC->Pos.vx = D_801EE1CC->StartPos.vx + ((D_801EE1CC->Step.vx * t) >> 12);
                D_801EE1CC->Pos.vy = D_801EE1CC->StartPos.vy + ((D_801EE1CC->Step.vy * t) >> 12);
                D_801EE1CC->Pos.vz = D_801EE1CC->StartPos.vz + ((D_801EE1CC->Step.vz * t) >> 12);
                break;
            }
            D_801EE1CC->FramesLeft--;
            D_801EE1CC = &D_801EE1A4;
            D_801EE1D0 = &D_801EE17C;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801EE17C.Opcode != 8) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801EE17C.ActorIndex == -1) {
                RotTrans(&D_801EE17C.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801EE17C.Pos, worldPos);
                if (D_801EE17C.PartIndex != -1) {
                    BattleGetPartPosition(D_801EE17C.ActorIndex, D_801EE17C.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801EE17C.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801EE17C.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801EE17C.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801EE1A4.Opcode != 8) {
            if (D_801EE1A4.ActorIndex == -1) {
                RotTrans(&D_801EE1A4.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801EE1A4.Pos, worldPos);
                if (D_801EE1A4.PartIndex != -1) {
                    BattleGetPartPosition(D_801EE1A4.ActorIndex, D_801EE1A4.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801EE1A4.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801EE1A4.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801EE1A4.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801EE17C.Opcode != 8) {
            g_BattleCameraPos = D_801EE17C.Pos;
        }
        if (D_801EE1A4.Opcode != 8) {
            g_BattleCameraTarget = D_801EE1A4.Pos;
        }
    }
}

static void func_801B10C0(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B00A4)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

// Vertex indices are byte offsets into the model's SVECTOR block.
typedef struct {
    /* 0x00 */ s16 vertex[3];
    /* 0x06 */ u8 brightness;
    /* 0x07 */ u8 attr;
    /* 0x08 */ u32 uv0Clut;
    /* 0x0C */ u16 uv1;
    /* 0x0E */ u16 uv2;
} ModelTexTri; // size:0x10

typedef struct {
    /* 0x00 */ s16 vertex[4];
    /* 0x08 */ u32 uv0Clut;
    /* 0x0C */ u16 uv1;
    /* 0x0E */ u16 uv2;
    /* 0x10 */ u16 uv3;
    /* 0x12 */ u8 brightness;
    /* 0x13 */ u8 attr;
} ModelTexQuad; // size:0x14

typedef struct {
    /* 0x00 */ s16 vertex[3];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u32 color[3];
} ModelColorTri; // size:0x14

typedef struct {
    /* 0x00 */ s16 vertex[4];
    /* 0x08 */ u32 color[4];
} ModelColorQuad; // size:0x18

// Draws the model's textured triangles, textured quads, Gouraud triangles and
// Gouraud quads into ot and returns the next free packet. entry walks the face
// lists; prim and poly both point at the packet being written.
void* func_801B1124(ModelRenderDesc* desc, u32* ot, s32 otLen, void* prim) {
    s32 flag;
    s32 opz;
    s32 depth;
    u8* vertices;
    u8* entry;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    s32 count;
    s32 i;
    u16 tpage;
    u32 color;

    vertices = (u8*)(desc->model + 1);
    entry = vertices + desc->model[0];
    count = *(s16*)entry;
    entry += 2;
    tpage = (u16)desc->tpage | (*(u16*)entry & 0x19F);
    entry += 2;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_FT3* poly = prim;
        for (i = 0; i < count; i++) {
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz > 0) {
                    gte_avsz3();
                    ((POLY_FT3*)prim)->tag = 0x07000000;
                    PSYZ_TAG_WORD(prim, 0x07000000);
                    gte_stotz(&depth);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    gte_stsxy3(&((POLY_FT3*)prim)->x0, &((POLY_FT3*)prim)->x1, &((POLY_FT3*)prim)->x2);
                    *(u32*)&poly->u0 = ((ModelTexTri*)entry)->uv0Clut;
                    *(u16*)&poly->u1 = ((ModelTexTri*)entry)->uv1;
                    *(u16*)&poly->u2 = ((ModelTexTri*)entry)->uv2;
                    poly->tpage = tpage;
                    if (desc->flags & MODEL_DEPTH_CUE) {
                        s32 brightness = ((ModelTexTri*)entry)->brightness;

                        color = brightness | (0x24000000 | brightness << 16 | brightness << 8);
                        if (desc->color != 0) {
                            gte_ldrgb(&color);
                            gte_lddp((u16)desc->color);
                            gte_dpcs();
                            gte_strgb(&((POLY_FT3*)prim)->r0);
                            poly->code = 0x24;
                        } else {
                            *(u32*)&poly->r0 = color;
                        }
                    } else {
                        // color is not set on this path: retail reads its last value.
                        *(u32*)&poly->r0 = 0x24000000 | color << 16 | color << 8 | color;
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_FT3);
                }
            }
            entry += sizeof(ModelTexTri);
        }
    }
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_FT4* poly = prim;
        for (i = 0; i < count; i++) {
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz >= 0) {
                    gte_stsxy3(&((POLY_FT4*)prim)->x0, &((POLY_FT4*)prim)->x1, &((POLY_FT4*)prim)->x2);
                    gte_ldv0((SVECTOR*)(vertices + ((ModelTexQuad*)entry)->vertex[3]));
                    gte_rtps();
                    gte_stsxy(&((POLY_FT4*)prim)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_FT4*)prim)->tag = 0x09000000;
                    PSYZ_TAG_WORD(prim, 0x09000000);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    *(u32*)&poly->u0 = ((ModelTexQuad*)entry)->uv0Clut;
                    *(u16*)&poly->u1 = ((ModelTexQuad*)entry)->uv1;
                    *(u16*)&poly->u2 = ((ModelTexQuad*)entry)->uv2;
                    *(u16*)&poly->u3 = ((ModelTexQuad*)entry)->uv3;
                    poly->tpage = tpage;
                    if (desc->flags & MODEL_DEPTH_CUE) {
                        s32 brightness = ((ModelTexQuad*)entry)->brightness;

                        color = 0x2C000000 | brightness << 16 | brightness << 8 | brightness;
                        if (desc->color != 0) {
                            gte_ldrgb(&color);
                            gte_lddp((u16)desc->color);
                            gte_dpcs();
                            gte_strgb(&((POLY_FT4*)prim)->r0);
                            poly->code = 0x2C;
                        } else {
                            *(u32*)&poly->r0 = color;
                        }
                    } else {
                        color = (u8)desc->color;
                        *(u32*)&poly->r0 = 0x2C000000 | color << 16 | color << 8 | color;
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_FT4);
                }
            }
            entry += sizeof(ModelTexQuad);
        }
    }
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_G3* poly = prim;
        for (i = 0; i < count; i++) {
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz >= 0) {
                    gte_avsz3();
                    ((POLY_G3*)prim)->tag = 0x06000000;
                    PSYZ_TAG_WORD(prim, 0x06000000);
                    gte_stotz(&depth);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    gte_stsxy3(&((POLY_G3*)prim)->x0, &((POLY_G3*)prim)->x1, &((POLY_G3*)prim)->x2);
                    if (desc->color != 0) {
                        gte_ldrgb3(&((ModelColorTri*)entry)->color[0], &((ModelColorTri*)entry)->color[1],
                                   &((ModelColorTri*)entry)->color[2]);
                        gte_lddp((u16)desc->color);
                        gte_dpct();
                        gte_strgb3(&((POLY_G3*)prim)->r0, &((POLY_G3*)prim)->r1, &((POLY_G3*)prim)->r2);
                    } else {
                        *(u32*)&poly->r0 = ((ModelColorTri*)entry)->color[0];
                        *(u32*)&poly->r1 = ((ModelColorTri*)entry)->color[1];
                        *(u32*)&poly->r2 = ((ModelColorTri*)entry)->color[2];
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_G3);
                }
            }
            entry += sizeof(ModelColorTri);
        }
    }
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_G4* poly = prim;
        for (i = 0; i < count; i++) {
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz >= 0) {
                    gte_stsxy3(&((POLY_G4*)prim)->x0, &((POLY_G4*)prim)->x1, &((POLY_G4*)prim)->x2);
                    gte_ldv0((SVECTOR*)(vertices + ((ModelColorQuad*)entry)->vertex[3]));
                    gte_rtps();
                    gte_stsxy(&((POLY_G4*)prim)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_G4*)prim)->tag = 0x08000000;
                    PSYZ_TAG_WORD(prim, 0x08000000);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    if (desc->color != 0) {
                        gte_ldrgb3(&((ModelColorQuad*)entry)->color[0], &((ModelColorQuad*)entry)->color[1],
                                   &((ModelColorQuad*)entry)->color[2]);
                        gte_lddp((u16)desc->color);
                        gte_dpct();
                        gte_strgb3(&((POLY_G4*)prim)->r0, &((POLY_G4*)prim)->r1, &((POLY_G4*)prim)->r2);
                        gte_ldrgb(&((ModelColorQuad*)entry)->color[3]);
                        gte_lddp((u16)desc->color);
                        gte_dpcs();
                        gte_strgb(&((POLY_G4*)prim)->r3);
                    } else {
                        *(u32*)&poly->r0 = ((ModelColorQuad*)entry)->color[0];
                        *(u32*)&poly->r1 = ((ModelColorQuad*)entry)->color[1];
                        *(u32*)&poly->r2 = ((ModelColorQuad*)entry)->color[2];
                        *(u32*)&poly->r3 = ((ModelColorQuad*)entry)->color[3];
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_G4);
                }
            }
            entry += sizeof(ModelColorQuad);
        }
    }
    return prim;
}

void func_801B1BE4(MATRIX* matrix, RECT* rect) {
    s32 savedX;
    s32 savedY;

    // The split symbols name interior fields of the two GPU primitives.
    SetDrawEnv(&D_801EE1D4, &g_db[g_dbIndex ^ 1].draw);
    AddPrim(&g_cDb->unk4080[1], &D_801EE1D4);
    D_801EDB88.x1 = D_801EDB88.x3 = rect->w;
    D_801EDB88.y2 = D_801EDB88.y3 = rect->h;
    AddPrim(&g_cDb->unk4080[1], PS1_PRIM((POLY_FT4*)((u8*)&D_801EDB88 - 0x10)));
    ReadGeomOffset(&savedX, &savedY);
    SetGeomOffset(rect->w / 2, rect->h / 2);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801EDB58.model = D_8016209C;
    SetFarColor((u8)D_800F5B70, (u8)D_800F5B71, (u8)D_800F5B72);
    D_801EDB58.color = D_800F5B74;
    D_80163C74 = func_801B1124(&D_801EDB58, &g_cDb->unk4080[1], 0, D_80163C74);
    SetGeomOffset(savedX, savedY);
    D_801EDB74.vx = rect->w;
    D_801EDB74.vy = rect->h;
    AddPrim(&g_cDb->unk4080[1], PS1_PRIM((TILE*)((u8*)&D_801EDB74 - 0xC)));
    SetDrawArea(&D_801EE214, rect);
    AddPrim(&g_cDb->unk4080[1], &D_801EE214);
    D_801EE22C.vx = rect->x;
    D_801EE22C.vy = rect->y;
    SetDrawOffset(&D_801EE220, (u16*)&D_801EE22C);
    AddPrim(&g_cDb->unk4080[1], &D_801EE220);
}

static void func_801B1E24(AlexVertexBlock* block, SVECTOR* base, SVECTOR* delta) {
    s32 count;
    SVECTOR* vertex;
    s32 i;

    count = block->ByteSize / 8;
    vertex = block->Vertices;
    for (i = 0; i < count; vertex++, base++, delta++, i++) {
        delta->vx = vertex->vx - base->vx;
        delta->vy = vertex->vy - base->vy;
        delta->vz = vertex->vz - base->vz;
    }
}

static void func_801B1EB4(AlexVertexBlock* block, SVECTOR* base, SVECTOR* delta, s32 weight) {
    s32 count;
    SVECTOR* vertex;
    s32 i;

    count = block->ByteSize / 8;
    vertex = block->Vertices;
    weight = 0x1000 - weight;
    for (i = 0; i < count; vertex++, base++, delta++, i++) {
        vertex->vx = base->vx + ((delta->vx * weight) >> 12);
        vertex->vy = base->vy + ((delta->vy * weight) >> 12);
        vertex->vz = base->vz + ((delta->vz * weight) >> 12);
    }
}

void* func_801B1F7C(ModelRenderDesc* desc, u32* ot, s32 otLen, void* prim) {
    s32 flag;
    s32 opz;
    s32 depth;
    u8* vertices;
    u8* entry;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    s32 count;
    s32 i;
    u16 tpage;
    u32 color;
    s16 minY;

    vertices = (u8*)(desc->model + 1);
    entry = vertices + desc->model[0];
    count = *(s16*)entry;
    entry += 2;
    tpage = (u16)desc->tpage | (*(u16*)entry & 0x19F);
    entry += 2;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_FT3* poly = prim;
        for (i = 0; i < count; i++) {
            gte_ldv3(first, second, third);
            gte_rtpt();
            {
                s16 firstY = first->vy;
                if (firstY < second->vy && firstY < third->vy) {
                    minY = firstY;
                } else {
                    s16 thirdY = third->vy;
                    s16 secondY = second->vy;
                    if (secondY < thirdY) {
                        minY = secondY;
                    } else {
                        minY = thirdY;
                    }
                }
            }
            first = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz > 0) {
                    gte_avsz3();
                    ((POLY_FT3*)prim)->tag = 0x07000000;
                    PSYZ_TAG_WORD(prim, 0x07000000);
                    gte_stotz(&depth);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    gte_stsxy3(&((POLY_FT3*)prim)->x0, &((POLY_FT3*)prim)->x1, &((POLY_FT3*)prim)->x2);
                    *(u32*)&poly->u0 = ((ModelTexTri*)entry)->uv0Clut;
                    *(u16*)&poly->u1 = ((ModelTexTri*)entry)->uv1;
                    *(u16*)&poly->u2 = ((ModelTexTri*)entry)->uv2;
                    poly->tpage = tpage;
                    if (desc->flags & MODEL_DEPTH_CUE) {
                        s32 brightness = ((ModelTexTri*)entry)->brightness;

                        color = brightness | (0x24000000 | brightness << 16 | brightness << 8);
                        if (minY != 0) {
                            gte_ldrgb(&color);
                            gte_lddp(minY >> 2);
                            gte_dpcs();
                            gte_strgb(&((POLY_FT3*)prim)->r0);
                            poly->code = 0x24;
                        } else {
                            *(u32*)&poly->r0 = color;
                        }
                    } else {
                        // color is not set on this path: retail reads its last value.
                        *(u32*)&poly->r0 = 0x24000000 | color << 16 | color << 8 | color;
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_FT3);
                }
            }
            entry += sizeof(ModelTexTri);
        }
    }
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_FT4* poly = prim;
        for (i = 0; i < count; i++) {
            gte_ldv3(first, second, third);
            gte_rtpt();
            {
                s16 firstY = first->vy;
                if (firstY < second->vy && firstY < third->vy) {
                    minY = firstY;
                } else {
                    s16 thirdY = third->vy;
                    s16 secondY = second->vy;
                    if (secondY < thirdY) {
                        minY = secondY;
                    } else {
                        minY = thirdY;
                    }
                }
            }
            first = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz >= 0) {
                    gte_stsxy3(&((POLY_FT4*)prim)->x0, &((POLY_FT4*)prim)->x1, &((POLY_FT4*)prim)->x2);
                    gte_ldv0((SVECTOR*)(vertices + ((ModelTexQuad*)entry)->vertex[3]));
                    gte_rtps();
                    gte_stsxy(&((POLY_FT4*)prim)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_FT4*)prim)->tag = 0x09000000;
                    PSYZ_TAG_WORD(prim, 0x09000000);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    *(u32*)&poly->u0 = ((ModelTexQuad*)entry)->uv0Clut;
                    *(u16*)&poly->u1 = ((ModelTexQuad*)entry)->uv1;
                    *(u16*)&poly->u2 = ((ModelTexQuad*)entry)->uv2;
                    *(u16*)&poly->u3 = ((ModelTexQuad*)entry)->uv3;
                    poly->tpage = tpage;
                    if (desc->flags & MODEL_DEPTH_CUE) {
                        s32 brightness = ((ModelTexQuad*)entry)->brightness;

                        color = 0x2C000000 | brightness << 16 | brightness << 8 | brightness;
                        if (minY != 0) {
                            gte_ldrgb(&color);
                            gte_lddp(minY >> 2);
                            gte_dpcs();
                            gte_strgb(&((POLY_FT4*)prim)->r0);
                            poly->code = 0x2C;
                        } else {
                            *(u32*)&poly->r0 = color;
                        }
                    } else {
                        color = (u8)desc->color;
                        *(u32*)&poly->r0 = 0x2C000000 | color << 16 | color << 8 | color;
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_FT4);
                }
            }
            entry += sizeof(ModelTexQuad);
        }
    }
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_G3* poly = prim;
        for (i = 0; i < count; i++) {
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz >= 0) {
                    gte_avsz3();
                    ((POLY_G3*)prim)->tag = 0x06000000;
                    PSYZ_TAG_WORD(prim, 0x06000000);
                    gte_stotz(&depth);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    gte_stsxy3(&((POLY_G3*)prim)->x0, &((POLY_G3*)prim)->x1, &((POLY_G3*)prim)->x2);
                    if (desc->color != 0) {
                        gte_ldrgb3(&((ModelColorTri*)entry)->color[0], &((ModelColorTri*)entry)->color[1],
                                   &((ModelColorTri*)entry)->color[2]);
                        gte_lddp((u16)desc->color);
                        gte_dpct();
                        gte_strgb3(&((POLY_G3*)prim)->r0, &((POLY_G3*)prim)->r1, &((POLY_G3*)prim)->r2);
                    } else {
                        *(u32*)&poly->r0 = ((ModelColorTri*)entry)->color[0];
                        *(u32*)&poly->r1 = ((ModelColorTri*)entry)->color[1];
                        *(u32*)&poly->r2 = ((ModelColorTri*)entry)->color[2];
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_G3);
                }
            }
            entry += sizeof(ModelColorTri);
        }
    }
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_G4* poly = prim;
        for (i = 0; i < count; i++) {
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz >= 0) {
                    gte_stsxy3(&((POLY_G4*)prim)->x0, &((POLY_G4*)prim)->x1, &((POLY_G4*)prim)->x2);
                    gte_ldv0((SVECTOR*)(vertices + ((ModelColorQuad*)entry)->vertex[3]));
                    gte_rtps();
                    gte_stsxy(&((POLY_G4*)prim)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_G4*)prim)->tag = 0x08000000;
                    PSYZ_TAG_WORD(prim, 0x08000000);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    if (desc->color != 0) {
                        gte_ldrgb3(&((ModelColorQuad*)entry)->color[0], &((ModelColorQuad*)entry)->color[1],
                                   &((ModelColorQuad*)entry)->color[2]);
                        gte_lddp((u16)desc->color);
                        gte_dpct();
                        gte_strgb3(&((POLY_G4*)prim)->r0, &((POLY_G4*)prim)->r1, &((POLY_G4*)prim)->r2);
                        gte_ldrgb(&((ModelColorQuad*)entry)->color[3]);
                        gte_lddp((u16)desc->color);
                        gte_dpcs();
                        gte_strgb(&((POLY_G4*)prim)->r3);
                    } else {
                        *(u32*)&poly->r0 = ((ModelColorQuad*)entry)->color[0];
                        *(u32*)&poly->r1 = ((ModelColorQuad*)entry)->color[1];
                        *(u32*)&poly->r2 = ((ModelColorQuad*)entry)->color[2];
                        *(u32*)&poly->r3 = ((ModelColorQuad*)entry)->color[3];
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_G4);
                }
            }
            entry += sizeof(ModelColorQuad);
        }
    }
    return prim;
}

static void func_801B2AE4(void) {
    s32 i;
    s32* slot;

    for (i = 199, slot = (s32*)&D_801F1C24; i >= 0; i--, slot--) {
        *slot = 0;
    }
}

static AlexParticle* func_801B2B08(AlexParticleCallback callback) {
    s32 i;
    AlexParticle* particle;

    for (i = 0, particle = D_801F0648; i < 200; particle++, i++) {
        if (D_801F1908[i] == 0) {
            D_801F1908[i] = callback;
            D_801F0648[i].StartFrame = 0;
            D_801F0648[i].AnimationFrame = 0;
            return particle;
        }
    }
    return NULL;
}

void func_801B2B80(void) {
    s32 count;
    s32 i;
    Choco0Data* effect;

    count = 0;
    i = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (; i < 200; i++) {
        if (D_801F1908[i]) {
            D_801F1908[i](&D_801F0648[i]);
            switch (D_801F0648[i].StartFrame) {
            case -1:
                D_801F1908[i] = NULL;
                break;
            default:
                count++;
                break;
            }
        }
    }
    if (count == 0 && g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

MATRIX* func_801B2C78(SVECTOR* pos, s32 scale, s32 depthBias) {
    VECTOR normal;
    s32 flag;

    D_801EDDEC.m[0][0] = D_801EDDEC.m[1][1] = D_801EDDEC.m[2][2] = scale;
    SetRotMatrix(&D_801F0610);
    SetTransMatrix(&D_801F0610);
    RotTrans(pos, (VECTOR*)D_801EDDEC.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)D_801EDDEC.t, &normal);
        D_801EDDEC.t[0] = ((depthBias * normal.vx) >> 12) + D_801EDDEC.t[0];
        D_801EDDEC.t[1] = ((depthBias * normal.vy) >> 12) + D_801EDDEC.t[1];
        D_801EDDEC.t[2] = ((depthBias * normal.vz) >> 12) + D_801EDDEC.t[2];
    }
    SetRotMatrix(&D_801EDDEC);
    SetTransMatrix(&D_801EDDEC);
    return &D_801EDDEC;
}

extern s32 D_801EE230;
extern s32 D_801EE234;

void func_801B2D94(void) {
    Choco0Data* slot;
    s32 t;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        D_801EE234 = 0;
        D_801EE230 = 0;
        t = slot->AnimationFrame;
        if (t < 0x28) {
            D_801EE230 = 0x32;
        } else {
            t -= 0x28;
            if (t < 0x1E) {
                D_801EE234 = 0x32;
            } else {
                t -= 0x1E;
                if (t >= 0xA) {
                    slot->StartFrame = -1;
                    return;
                }
                D_801EE230 = ((0x1000 - ((t << 0xC) / 10)) * 0x32) >> 0xC;
            }
        }
        if ((u16)slot->AnimationFrame & 1) {
            u16* ptrA = &g_BattleCameraPos.vy;
            u16* ptrB = &g_BattleCameraTarget.vy;

            *ptrA += (u16)D_801EE230;
            *ptrB += (u16)D_801EE230;
            g_BattleCameraPos.vz += (u16)D_801EE234;
            g_BattleCameraTarget.vz += (u16)D_801EE234;
        } else {
            u16* ptrA = &g_BattleCameraPos.vy;
            u16* ptrB = &g_BattleCameraTarget.vy;

            *ptrA -= (u16)D_801EE230;
            *ptrB -= (u16)D_801EE230;
            g_BattleCameraPos.vz -= (u16)D_801EE234;
            g_BattleCameraTarget.vz -= (u16)D_801EE234;
        }
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

static void func_801B2F38(void) {
    MATRIX matrix;

    D_801EDE2C.m[0][0] = D_801EDE2C.m[2][2] = D_801EDB30.m[0][0];
    if (D_801EDB50.vy != 0) {
        D_801EDE2C.t[2] = D_801EDB30.t[2];
    } else {
        D_801EDE2C.t[2] = -D_801EDB30.t[2];
    }
    CompMatrix(&D_801EDE0C, &D_801EDE2C, &matrix);
    func_801B1BE4(&matrix, &D_801EDE4C);
}

void func_801B2FC8(void) {
    Choco0Data* effect;
    POLY_F4* poly;
    s32 frame;
    s32 row;
    s32 column;
    s32 index;
    s32 weight;
    s32 rowProgress;
    s32 columnProgress;
    s16 rowStart;
    s16 rowEnd;
    s16 columnStart;
    s16 columnEnd;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame == 0) {
        if (D_80062D98 == 0) {
            func_801B2F38();
        }
    } else {
        frame--;
        if (frame < 40) {
            if ((frame & 3) == 0) {
                func_801B1E24(&D_801C6DEC, D_801EDE84[frame / 4], D_801EE238);
            }
            weight = ((frame % 4 + 1) << 12) / 4;
            func_801B1EB4(&D_801C6DEC, D_801EDE84[frame / 4], D_801EE238, weight);
        } else {
            frame -= 40;
            if (frame >= 60) {
                effect->StartFrame = -1;
                return;
            }
        }
        ClearOTagR(D_801EFDF0[D_801EDEAC], 256);
        CompMatrix(&D_801F0610, &D_801EDE64, &D_801EDF90->matrix);
        SetRotMatrix(&D_801EDF90->matrix);
        SetTransMatrix(&D_801EDF90->matrix);
        SetFarColor(0, 0, 0);
        D_80163C74 = func_801B1F7C(&D_801EDE54, (u32*)D_801EFDF0[D_801EDEAC], 8, D_80163C74);
        AddPrims(&g_cDb->unk70[4095], &D_801EFDF0[D_801EDEAC][255], D_801EFDF0[D_801EDEAC]);
        index = 0;
        D_801EDF90->vertices[0].vy = D_801EDF90->vertices[1].vy = D_801EDF90->vertices[2].vy =
            D_801EDF90->vertices[3].vy = 0;
        for (row = 0; row < 2; row++) {
            rowProgress = (row << 12) / 2;
            rowStart = ((rowProgress * 11912) >> 12) - 5860;
            rowProgress = ((row + 1) << 12) / 2;
            rowEnd = ((rowProgress * 11912) >> 12) - 5860;
            D_801EDF90->vertices[0].vz = D_801EDF90->vertices[1].vz = rowStart;
            D_801EDF90->vertices[2].vz = D_801EDF90->vertices[3].vz = rowEnd;
            for (column = 0; column < 2; column++) {
                columnProgress = (column << 12) / 2;
                columnStart = ((columnProgress * 11357) >> 12) - 5433;
                columnProgress = ((column + 1) << 12) / 2;
                columnEnd = ((columnProgress * 11357) >> 12) - 5433;
                D_801EDF90->vertices[1].vx = D_801EDF90->vertices[3].vx = columnEnd;
                D_801EDF90->vertices[0].vx = D_801EDF90->vertices[2].vx = columnStart;
                poly = &D_801EDED0[D_801EDEAC][index];
                RotTransPers4(&D_801EDF90->vertices[0], &D_801EDF90->vertices[1], &D_801EDF90->vertices[2],
                              &D_801EDF90->vertices[3], (long*)&poly->x0, (long*)&poly->x1, (long*)&poly->x2,
                              (long*)&poly->x3, &D_801EDF90->interp, &D_801EDF90->flag);
                if (!(D_801EDF90->flag & 0x60000)) {
                    AddPrim(&g_cDb->unk70[4095], &D_801EDED0[D_801EDEAC][index]);
                }
                index++;
            }
        }
        D_801EDEAC ^= 1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B3430(SVECTOR* pos, s16 frame, s16 scale) {
    u16* frameSlot;
    SpriteRenderDesc* desc;

    func_801B2C78(pos, scale, 0);
    frameSlot = &D_801EDF9C;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    desc->frameIndex = frame;
    D_80163C74 = func_800D4D90(desc, (u_long**)g_cDb->unk70, 12, D_80163C74);
}

void func_801B3498(Choco0Data* slot) {
    s32 sinAngle;
    s32 cosAngle;
    s32 x;
    s16 frame;

    func_801B3430(&slot->Pos, slot->AnimationFrame, slot->Scale);
    if (D_80062D98 == 0) {
        frame = (u16)slot->AnimationFrame + 1;
        slot->AnimationFrame = frame;
        if (D_801DEA40[0] < frame) {
            slot->StartFrame = -1;
            return;
        }
        slot->Pos.vy += slot->u.stars.Angle;
        sinAngle = rsin(slot->u.stars.unk0C);
        cosAngle = rcos(slot->u.stars.unk0C);
        x = ((cosAngle * slot->Pos.vx) + (sinAngle * slot->Pos.vz)) >> 12;
        slot->Pos.vx = x;
        slot->Pos.vz = ((-sinAngle * (s16)x) + (cosAngle * slot->Pos.vz)) >> 12;
    }
}

void func_801B359C(void) {
    Choco0Data* effect;
    Choco0Data* particle;
    s32 frame;
    s32 count;
    s32 i;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 10) {
            count = 1;
        } else if ((frame -= 10) < 30) {
            count = 2;
        } else if ((frame -= 30) < 30) {
            count = 4;
        } else {
            count = 6;
        }
        for (i = 0; i < count; i++) {
            particle = PS1_NULL_SLOT((Choco0Data*)func_801B2B08((AlexParticleCallback)func_801B3498));
            particle->Pos.vy = 0;
            switch (rand() % 3) {
            case 0:
                particle->Pos.vx = rand() % 4000 + 2000;
                particle->Pos.vz = rand() % 12000 - 6000;
                break;
            case 1:
                particle->Pos.vx = -(rand() % 4000 + 2000);
                particle->Pos.vz = rand() % 12000 - 6000;
                break;
            case 2:
                particle->Pos.vx = rand() % 12000 - 6000;
                particle->Pos.vz = rand() % 4000 + 2000;
                break;
            }
            particle->u.stars.Angle = -(rand() % 80 + 20);
            particle->u.stars.unk0C = -(rand() % 64);
            particle->Scale = rand() % 0x3800 + 0x1800;
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 140) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B3924(void) {
    AlexFragmentData* effect;
    s32 frame;
    s16 scale;
    s16 y;

    effect = (AlexFragmentData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 10) {
        D_801EDFA4.flags = MODEL_DEPTH_CUE;
        D_801EDFA4.color = 0;
    } else {
        frame -= 10;
        if (frame >= 5) {
            effect->StartFrame = -1;
            return;
        }
        D_801EDFA4.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
        D_801EDFA4.color = (frame << 12) / 5;
    }
    D_801EDFC0->rot.vx = effect->angleX * 16;
    D_801EDFC0->rot.vy = effect->angleY * 16;
    D_801EDFC0->rot.vz = effect->angleZ * 16;
    RotMatrix(&D_801EDFC0->rot, &D_801EDFC0->matrix);
    D_801EDFC0->matrix.t[0] = effect->Pos.vx;
    D_801EDFC0->matrix.t[1] = effect->Pos.vy;
    D_801EDFC0->matrix.t[2] = effect->Pos.vz;
    scale = effect->scale;
    D_801EDFC0->scale.vz = scale;
    D_801EDFC0->scale.vy = scale;
    D_801EDFC0->scale.vx = scale;
    ScaleMatrix(&D_801EDFC0->matrix, &D_801EDFC0->scale);
    CompMatrix(&D_801F0610, &D_801EDFC0->matrix, &D_801EDFC0->matrix);
    SetRotMatrix(&D_801EDFC0->matrix);
    SetTransMatrix(&D_801EDFC0->matrix);
    D_801EDFA4.model = D_801EDFB4[effect->StartFrame];
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EDFA4, (u32**)g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->velocity.vx;
        y = (u16)effect->Pos.vy + (u16)effect->velocity.vy;
        effect->Pos.vy = y;
        if (y > 0) {
            effect->StartFrame = -1;
            return;
        }
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->velocity.vz;
        effect->velocity.vx = (effect->velocity.vx * 15) >> 4;
        effect->velocity.vy = ((effect->velocity.vy * 15) >> 4) + 50;
        effect->velocity.vz = (effect->velocity.vz * 15) >> 4;
        effect->angleX += 8;
        effect->angleY += 16;
        effect->angleZ += 32;
    }
}

void func_801B3BAC(void) {
    AlexFragmentData* slot;
    Choco0Data* cursorSlot;
    s32 angle;
    s32 speed;
    s32 velocityX;
    s32 rnd;
    s32 i;
    s16 frame;

    cursorSlot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        i = 0;
        do {
            slot = (AlexFragmentData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B3924)];
            slot->StartFrame = rand() % 3;
            angle = (rand() % 3584) - 0x300;
            slot->Pos.vx = (s16)((u32)(rcos(angle) * 0x177) >> 9);
            slot->Pos.vy = rand() % 4000 + (s16)(D_80153D22 - 0x1B58);
            slot->Pos.vz = ((s32)(rsin(angle) * 0x5DC) >> 12) - 0x1F4;
            speed = (rand() % 70) + 0x50;
            velocityX = speed * rcos(angle);
            slot->velocity.vy = 0;
            slot->velocity.vx = (s16)(velocityX >> 12);
            slot->velocity.vz = (s16)((s32)(speed * rsin(angle)) >> 12);
            rnd = rand();
            slot->scale = (rnd % 256) + 0x50;
            i += 1;
        } while (i < 3);
        frame = (u16)cursorSlot->AnimationFrame + 1;
        cursorSlot->AnimationFrame = frame;
        if (frame >= 0x32) {
            cursorSlot->StartFrame = -1;
        }
    }
}

void func_801B3E14(Choco0Data* effect) {
    s16 nextFrame;

    func_801B3430(&effect->Pos, effect->AnimationFrame, effect->Scale);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= D_801DEA40[0]) {
            effect->StartFrame = -1;
            return;
        }
        effect->Pos.vy += 0x82;
    }
}

s32 func_801B3EA0(void) {
    Choco0Data* particle;
    Choco0Data* effect;
    s32 angle;
    s32 particleCount;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (particleCount = 0; particleCount < 4; particleCount++) {
            particle = PS1_NULL_SLOT((Choco0Data*)func_801B2B08((AlexParticleCallback)func_801B3E14));
            angle = rand() & 0x7FF;
            particle->Pos.vx = (s16)((u32)(rcos(angle) * 0x177) >> 9);
            particle->Pos.vy = (rand() % 5000) - 0x1770;
            particle->Pos.vz = ((s32)(rsin(angle) * 0x5DC) >> 0xC) - 0x1F4;
            particle->Scale = (rand() % 12288) + 0x1000;
        }
        if (++effect->AnimationFrame >= 0x2D) {
            effect->StartFrame = -1;
            return;
        }
    }
}

void func_801B402C(void) {
    Choco0Data* slot;
    s32 amount;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        amount = (slot->AnimationFrame << 12) / 10;
        amount = ((0x1000 - amount) * 0x28) >> 12;
        if ((u16)slot->AnimationFrame & 1) {
            u16* cameraY = &g_BattleCameraPos.vy;
            u16* targetY = &g_BattleCameraTarget.vy;
            *cameraY += amount;
            *targetY += amount;
        } else {
            u16* cameraY = &g_BattleCameraPos.vy;
            u16* targetY = &g_BattleCameraTarget.vy;
            *cameraY -= amount;
            *targetY -= amount;
        }
        if (++slot->AnimationFrame >= 10) {
            slot->StartFrame = -1;
        }
    }
}

void func_801B4118(void) {
    Choco0Data* slot;
    s16 frame;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B3430(&slot->Pos, slot->AnimationFrame, (s16)slot->unk18);
    if (D_80062D98 == 0) {
        frame = (u16)slot->AnimationFrame + 1;
        slot->AnimationFrame = frame;
        if (frame >= (s32)D_801DEA40[0]) {
            slot->StartFrame = -1;
            return;
        }
        slot->Pos.vx = (u16)slot->Pos.vx + (u16)slot->u.velocity.vx;
        slot->Pos.vy = (u16)slot->Pos.vy + (u16)slot->u.velocity.vy;
        slot->Pos.vz = (u16)slot->Pos.vz + (u16)slot->u.velocity.vz;
        slot->u.velocity.vx = (s16)((s32)(slot->u.velocity.vx * 0xF) >> 4);
        slot->u.velocity.vz = (s16)((s32)(slot->u.velocity.vz * 0xF) >> 4);
    }
}

extern s16 D_801EDFD0;

void func_801B4200(Choco0Data* effect) {
    s16* frameSlot = &D_801EDFD0;

    func_801B2C78(&effect->Pos, effect->Scale, 0);
    *frameSlot = ((effect->AnimationFrame * D_801DEA40[0]) / 10) | 0x8000;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 0xA) {
            effect->StartFrame = -1;
            return;
        }
        effect->Pos.vx += effect->u.velocity.vx;
        effect->Pos.vy += effect->u.velocity.vy;
        effect->Pos.vz += effect->u.velocity.vz;
        effect->u.velocity.vx = (effect->u.velocity.vx * 7) >> 3;
        effect->u.velocity.vy = (effect->u.velocity.vy * 7) >> 3;
        effect->u.velocity.vz = (effect->u.velocity.vz * 7) >> 3;
    }
}

typedef struct {
    SVECTOR vector;
    MATRIX matrix;
} AlexParticleTransform;

extern SVECTOR D_801EDFD4;
extern AlexParticleTransform* D_801EDFDC;
extern s16 D_801F05F0[3];
extern s16 D_801F05F8[3];
extern s16 D_801F0600[3];

s32 func_801B4348(void) {
    Choco0Data* particle;
    Choco0Data* effect;
    s32 i;
    s32 randomValue;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            for (i = 2; i >= 0; i--) {
                D_801F05F8[i] = 0;
            }
        }
        for (i = 0; i < 3; i++) {
            if (--D_801F05F8[i] == -1) {
                D_801F05F0[i] = rand() % 1536 + 0x100;
                D_801F05F8[i] = rand() % 3 + 2;
                D_801F0600[i] = rand() % 300 + 0x64;
            }
            D_801EDFDC->vector.vx = 0;
            D_801EDFDC->vector.vy = D_801F05F0[i];
            D_801EDFDC->vector.vz = -0x120;
            RotMatrixYXZ(&D_801EDFDC->vector, &D_801EDFDC->matrix);
            particle = PS1_NULL_SLOT((Choco0Data*)func_801B2B08((AlexParticleCallback)func_801B4200));
            D_801EDFDC->vector.vx = -0x12C;
            D_801EDFDC->vector.vy = 0;
            D_801EDFDC->vector.vz = 0;
            ApplyMatrixSV(&D_801EDFDC->matrix, &D_801EDFDC->vector, &D_801EDFDC->vector);
            particle->Pos.vx = D_801EDFDC->vector.vx + D_801EDFD4.vx;
            particle->Pos.vy = D_801EDFDC->vector.vy + D_801EDFD4.vy;
            particle->Pos.vz = D_801EDFDC->vector.vz + D_801EDFD4.vz;
            D_801EDFDC->vector.vx = -D_801F0600[i];
            D_801EDFDC->vector.vy = 0;
            D_801EDFDC->vector.vz = 0;
            ApplyMatrixSV(&D_801EDFDC->matrix, &D_801EDFDC->vector, &particle->u.velocity);
            randomValue = rand();
            particle->Scale = randomValue % 0x800 + 0x1000;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame < 5) {
            return;
        }
        effect->StartFrame = -1;
    }
}

s32 func_801B4614(s32 hue) {
    s32 scaled;
    s32 byte0;
    s32 byte1;
    s32 byte2;

    if (hue < 0x555) {
        scaled = hue + (hue << 1);
        byte0 = ((s32)-(scaled << 7) >> 0xC) - 0x80;
        byte1 = ((s32)-(scaled << 6) >> 0xC) - 0x80;
        byte2 = 0x80;
    } else {
        hue -= 0x555;
        if (hue < 0x555) {
            scaled = hue + (hue << 1);
            byte0 = (u32)scaled >> 7;
            byte1 = ((s32)-(scaled << 6) >> 0xC) + 0x40;
            byte2 = ((s32)-(scaled << 6) >> 0xC) - 0x80;
        } else {
            hue -= 0x555;
            if (hue >= 0x555) {
                return 0;
            }
            scaled = hue + (hue << 1);
            byte0 = ((s32)-(scaled << 5) >> 0xC) + 0x20;
            byte1 = 0;
            byte2 = ((s32)-(scaled << 6) >> 0xC) + 0x40;
        }
    }
    return (byte0 & 0xFF) | ((byte1 & 0xFF) << 8) | ((byte2 & 0xFF) << 0x10);
}

typedef struct {
    s32 otz;
    s32 depthCue;
    s32 flag;
} AlexTriangleResult;
extern SVECTOR D_801EDFE0[];
extern AlexTriangleResult* D_801EDFF0;
extern POLY_G3* D_801F0608;

void func_801B46E0(void) {
    Choco0Data* effect;
    s32 progress;
    s32 startHue;
    s32 endHue;
    s32 startColor;
    s32 endColor;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801F0608 = D_80163C74;
    SetRotMatrix(&D_801F0610);
    SetTransMatrix(&D_801F0610);
    gte_ldv3(&D_801EDFE0[effect->StartFrame], &effect->Pos, &effect->u.velocity);
    gte_rtpt();
    gte_stsxy3(&D_801F0608->x0, &D_801F0608->x1, &D_801F0608->x2);
    gte_stdp(&D_801EDFF0->depthCue);
    gte_stflg(&D_801EDFF0->flag);
    gte_avsz3();
    gte_stotz(&D_801EDFF0->otz);
    if (!(D_801EDFF0->flag & 0x60000)) {
        progress = (effect->AnimationFrame << 12) / 6;
        startHue = effect->HueEnd + (((0x1000 - effect->HueEnd) * progress) >> 12);
        progress = ((effect->AnimationFrame + 1) << 12) / 6;
        endHue = effect->HueStart + (((0x1000 - effect->HueStart) * progress) >> 12);
        startColor = func_801B4614(startHue);
        endColor = func_801B4614(endHue);
        *(u32*)&D_801F0608->r0 = startColor | 0x32000000;
        *(u32*)&D_801F0608->r1 = startColor;
        *(u32*)&D_801F0608->r2 = endColor;
        D_801F0608->tag = 0x06000000;
        PSYZ_TAG_WORD(D_801F0608, 0x06000000);
        AddPrim(&g_cDb->unk70[D_801EDFF0->otz >> 2], D_801F0608);
        D_80163C74 = D_801F0608 + 1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame += 2;
        if (effect->AnimationFrame >= 6) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B4970(void) {
    Choco0Data* effect;
    s32 width;
    s32 color;
    s32 frame;
    s32 progress;
    s32 shade;
    s32 lower;
    s32 upper;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801F060C = D_80163C74;
    SetRotMatrix(&D_801F0610);
    SetTransMatrix(&D_801F0610);
    frame = effect->AnimationFrame + effect->StartFrame;
    if (frame < 15) {
        width = 100;
        color = 0x808080;
    } else {
        frame -= 15;
        if (frame < 15) {
            progress = (frame << 12) / 15;
            width = ((progress * 900) >> 12) + 100;
            shade = (-(progress << 7) >> 12) + 128;
            lower = shade << 8;
            upper = (shade << 16) | 0x80;
            color = lower | upper;
        } else {
            width = 1000;
            color = 0x80;
        }
    }
    D_801EDFF4->vertex[0].vx = D_801EDFF4->vertex[2].vx = effect->Pos.vx;
    D_801EDFF4->vertex[0].vz = effect->Pos.vz - width;
    D_801EDFF4->vertex[2].vz = effect->Pos.vz;
    D_801EDFF4->vertex[0].vy = D_801EDFF4->vertex[2].vy = 0;
    D_801EDFF4->vertex[1].vx = D_801EDFF4->vertex[3].vx = effect->u.velocity.vx;
    D_801EDFF4->vertex[1].vz = effect->u.velocity.vz - width;
    D_801EDFF4->vertex[3].vz = effect->u.velocity.vz;
    D_801EDFF4->vertex[1].vy = D_801EDFF4->vertex[3].vy = 0;
    RotTransPers4(&D_801EDFF4->vertex[0], &D_801EDFF4->vertex[1], &D_801EDFF4->vertex[2], &D_801EDFF4->vertex[3],
                  (s32*)&D_801F060C->x0, (s32*)&D_801F060C->x1, (s32*)&D_801F060C->x2, (s32*)&D_801F060C->x3,
                  &D_801EDFF4->depthCue, &D_801EDFF4->flag);
    if (!(D_801EDFF4->flag & 0x60000)) {
        *(u32*)&D_801F060C->r0 = *(u32*)&D_801F060C->r1 = 0x3A000000;
        *(u32*)&D_801F060C->r2 = *(u32*)&D_801F060C->r3 = color;
        D_801F060C->tag = 0x08000000;
        PSYZ_TAG_WORD(D_801F060C, 0x08000000);
        AddPrim(&g_cDb->unk70[4095], D_801F060C);
        D_801F060C++;
    }
    D_801EDFF4->vertex[0].vz += width;
    D_801EDFF4->vertex[2].vz += width;
    D_801EDFF4->vertex[1].vz += width;
    D_801EDFF4->vertex[3].vz += width;
    RotTransPers4(&D_801EDFF4->vertex[0], &D_801EDFF4->vertex[1], &D_801EDFF4->vertex[2], &D_801EDFF4->vertex[3],
                  (s32*)&D_801F060C->x0, (s32*)&D_801F060C->x1, (s32*)&D_801F060C->x2, (s32*)&D_801F060C->x3,
                  &D_801EDFF4->depthCue, &D_801EDFF4->flag);
    if (!(D_801EDFF4->flag & 0x60000)) {
        *(u32*)&D_801F060C->r0 = *(u32*)&D_801F060C->r1 = color | 0x3A000000;
        *(u32*)&D_801F060C->r2 = *(u32*)&D_801F060C->r3 = 0x3A000000;
        D_801F060C->tag = 0x08000000;
        PSYZ_TAG_WORD(D_801F060C, 0x08000000);
        AddPrim(&g_cDb->unk70[4095], D_801F060C);
        D_801F060C++;
    }
    D_80163C74 = D_801F060C;
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame + effect->StartFrame >= 35) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B4CD4(void) {
    Choco0Data* effect;
    Choco0Data* child;
    s32 i;
    s32 sine;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        D_801EDFF8->endpoints[0].vx = 0;
        D_801EDFF8->endpoints[0].vy = effect->Pos.vz;
        D_801EDFF8->endpoints[0].vz = 0;
        RotMatrixYXZ(&D_801EDFF8->endpoints[0], &D_801EDFF8->matrix);
        for (i = 0; i < 2; i++) {
            D_801EDFF8->endpoints[1].vx = (u32)(rcos(effect->Pos.vx) * 375) >> 9;
            D_801EDFF8->endpoints[1].vy = 0;
            sine = rsin(effect->Pos.vx);
            D_801EDFF8->endpoints[1].vz = ((sine * 1000) >> 12) + (((s16)effect->unk18 * rsin(effect->Pos.vy)) >> 12);
            ApplyMatrixSV(&D_801EDFF8->matrix, &D_801EDFF8->endpoints[1], &D_801EDFF8->endpoints[1]);
            D_801EDFF8->endpoints[1].vz += 5000;
            effect->Pos.vx += effect->u.velocity.vx;
            effect->Pos.vy += effect->u.velocity.vy;
            D_801EDFF8->endpoints[0].vx = (u32)(rcos(effect->Pos.vx) * 375) >> 9;
            D_801EDFF8->endpoints[0].vy = 0;
            sine = rsin(effect->Pos.vx);
            D_801EDFF8->endpoints[0].vz = ((sine * 1000) >> 12) + (((s16)effect->unk18 * rsin(effect->Pos.vy)) >> 12);
            ApplyMatrixSV(&D_801EDFF8->matrix, &D_801EDFF8->endpoints[0], &D_801EDFF8->endpoints[0]);
            D_801EDFF8->endpoints[0].vz += 5000;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B46E0)];
            child->StartFrame = effect->StartFrame;
            child->AnimationFrame = 1 - i;
            frame = effect->AnimationFrame;
            if (frame < 10) {
                child->HueEnd = 0;
                child->HueStart = 0;
            } else {
                frame -= 10;
                frame *= 2;
                frame += i;
                child->HueStart = (frame << 12) / 10;
                child->HueEnd = ((frame + 1) << 12) / 10;
            }
            child->Pos = D_801EDFF8->endpoints[0];
            child->u.velocity = D_801EDFF8->endpoints[1];
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B4970)];
            child->StartFrame = effect->AnimationFrame;
            child->Pos = D_801EDFF8->endpoints[0];
            child->u.velocity = D_801EDFF8->endpoints[1];
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 15) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B5084(void) {
    Choco0Data* effect;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        D_801EDFFC.color = 0;
    } else {
        frame -= 5;
        if (frame < 0) {
            // The original keeps this unreachable zero-duration fade branch.
            frame = DIV_BY_ZERO(frame << 12);
            D_801EDFFC.color = frame;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    frame = (effect->AnimationFrame << 0xC) / 5;
    func_801B2C78(&effect->Pos, (s16)(((frame * 0x5B00) >> 0xC) + 0x500), 0);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EDFFC, (u32**)&g_cDb->unk4080[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B51EC(void) {
    Choco0Data* effect;
    s16 frame;
    s32 elapsed;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EE0B0->scale.vz = 0x1000;
    D_801EE0B0->scale.vy = 0x1000;
    frame = effect->AnimationFrame;
    if (frame < 5) {
        D_801EE0B0->scale.vx = (s32)((s32)((s16)effect->unk18 * ((frame << 0xC) / 5)) >> 0xC);
        D_801EE0A0.color = 0;
    } else {
        elapsed = frame - 5;
        if (elapsed < 5) {
            D_801EE0B0->scale.vx = (s32)(s16)effect->unk18;
            D_801EE0A0.color = (elapsed << 0xC) / 5;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    RotMatrixYXZ(&effect->u.velocity, &D_801EE0B0->matrix);
    D_801EE0B0->matrix.t[0] = (s32)effect->Pos.vx;
    D_801EE0B0->matrix.t[1] = (s32)effect->Pos.vy;
    D_801EE0B0->matrix.t[2] = (s32)effect->Pos.vz;
    ScaleMatrix(&D_801EE0B0->matrix, &D_801EE0B0->scale);
    CompMatrix(&D_801F0610, &D_801EE0B0->matrix, &D_801EE0B0->matrix);
    SetRotMatrix(&D_801EE0B0->matrix);
    SetTransMatrix(&D_801EE0B0->matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EE0A0, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Rot;
    s16 Scale;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s32 unk1C;
} AlexDustData;

void func_801B53B0(void) {
    Choco0Data* effect;
    AlexDustData* spawned;
    s32 i;
    s32 angle;
    s32 spread;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        i = 0;
        do {
            spawned = (AlexDustData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B51EC)];
            spread = rand();
            angle = (i * 0xE00) / 3 - 0x100 + spread % 1194;
            spawned->Pos.vx = (u32)(rsin(angle) * 125) >> 9;
            spawned->Pos.vy = 0;
            spawned->Pos.vz = ((rcos(angle) * 1000) >> 12) + 5000;
            spawned->Rot.vx = -(rand() % 256 + 512);
            spawned->Rot.vy = angle;
            spawned->Rot.vz = 0;
            spawned->unk18 = rand() % 4096 + 4096;
            i++;
        } while (i < 3);
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 3) {
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801EE0B4;
extern s16 D_801EE0C4[4]; // m[0][0] to m[1][0] of a MATRIX; m[1][1] and m[2][2] are D_801EE0CC and D_801EE0D4
extern s16 D_801EE0CC;
extern s16 D_801EE0D4;
extern MATRIX* D_801EE0E4;

void func_801B5584(void) {
    Choco0Data* effect;
    s16 frame;
    s32 angle;
    s32 step;
    s32 sine;
    s32 i;
    s32 arg;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0xF) {
        D_801EE0B4.color = 0;
    } else {
        step = frame - 0xF;
        if (step >= 0xA) {
            effect->StartFrame = -1;
            return;
        }
        D_801EE0B4.color = (step << 0xC) / 10;
    }
    i = 0;
    angle = (effect->AnimationFrame << 0xC) / 25;
    sine = angle;
    do {
        arg = sine;
        if (sine < 0) {
            arg = sine + 3;
        }
        sine = rsin(arg >> 2);
        i += 1;
    } while (i < 4);
    angle = (((s32)(sine * 0x600) >> 0xC) + ((s32)(angle * 0xA00) >> 0xC));
    D_801EE0D4 = 0x2500;
    D_801EE0C4[0] = 0x2500;
    D_801EE0CC = (s16)((u32)(angle * 0x35) >> 4);
    CompMatrix(&D_801F0610, (MATRIX*)D_801EE0C4, D_801EE0E4);
    SetRotMatrix(D_801EE0E4);
    SetTransMatrix(D_801EE0E4);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EE0B4, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern s32 D_801EE0E8[];
extern SpriteRenderDesc D_801EE118;
extern MATRIX D_801EE124;

void func_801B5770(void) {
    Choco0Data* slot;
    s16 frame;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = slot->AnimationFrame;
    if (frame >= 0xC) {
        slot->StartFrame = -1;
        return;
    }
    SetRotMatrix(&D_801EE124);
    SetTransMatrix(&D_801EE124);
    D_801EE118.frames = D_801EE0E8[frame];
    D_80163C74 = func_800D4D90(&D_801EE118, (u32**)&g_cDb->unk4080[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        slot->AnimationFrame++;
    }
}

void func_801B5850(void) {
    AlexDebrisData* effect;
    s16 frame;
    s32 elapsed;

    effect = (AlexDebrisData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 8) {
        D_801EE144.flags = 0x80;
        D_801EE144.color = 0;
    } else {
        elapsed = frame - 8;
        if (elapsed < 6) {
            D_801EE144.flags = 0x88;
            D_801EE144.color = (elapsed << 12) / 6;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    D_801EE160->rotation.vx = effect->rotationX * 16;
    D_801EE160->rotation.vy = effect->rotationY * 16;
    D_801EE160->rotation.vz = effect->rotationZ * 16;
    RotMatrix(&D_801EE160->rotation, &D_801EE160->matrix);
    D_801EE160->matrix.t[0] = effect->Pos.vx;
    D_801EE160->matrix.t[1] = effect->Pos.vy;
    D_801EE160->matrix.t[2] = effect->Pos.vz;
    D_801EE160->scale.vx = D_801EE160->scale.vy = D_801EE160->scale.vz = effect->scale;
    ScaleMatrix(&D_801EE160->matrix, &D_801EE160->scale);
    CompMatrix(&D_801F0610, &D_801EE160->matrix, &D_801EE160->matrix);
    SetRotMatrix(&D_801EE160->matrix);
    SetTransMatrix(&D_801EE160->matrix);
    D_801EE144.model = D_801EE154[effect->StartFrame];
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EE144, (u32**)g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->Pos.vy += effect->velocityY - 30;
        effect->velocityY = (effect->velocityY * 13) >> 4;
        effect->rotationX += 4;
        effect->rotationY += 8;
        effect->rotationZ += 21;
    }
}

extern s32* D_801EE164;

void func_801B5A90(void) {
    Choco0Data* slot;
    MATRIX* matrix;
    POLY_F3* prim;
    s32 i;
    s16 frame;

    matrix = &D_801F0610;
    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    prim = D_80163C74;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    for (i = 0; i < 100; i++) {
        RotTransPers3(&D_801F1C24.Vertices[i][0], &D_801F1C24.Vertices[i][1], &D_801F1C24.Vertices[i][2],
                      (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)D_801EE164, (long*)&D_801EE164[1]);
        if (!(D_801EE164[1] & 0x60000)) {
            prim->tag = 0x04000000;
            PSYZ_TAG_WORD(prim, 0x04000000);
            *(u32*)&prim->r0 = 0x20000000;
            AddPrim(&g_cDb->unk70[0xFFF], prim);
            prim++;
        }
    }
    D_80163C74 = prim;
    if (D_80062D98 == 0) {
        frame = (u16)slot->AnimationFrame + 1;
        slot->AnimationFrame = frame;
        if (frame >= 0x29) {
            slot->StartFrame = -1;
        }
    }
}

void func_801B5C14(void) {
    Choco0Data* effect;
    u16 frame;
    s16 fadeFrame;
    s16 zoomFrame;
    s16 distance;
    s32 progress;
    s32 elapsed;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if ((u32)(frame - 30) < 10) {
            elapsed = (s16)frame - 30;
            progress = (elapsed << 12) / 10;
            if (frame & 1) {
                D_80153D24 = (u16)D_801EDB30.t[2] + ((progress * 1000) >> 12);
            } else {
                D_80153D24 = (u16)D_801EDB30.t[2] - ((progress * 1000) >> 12);
            }
        } else {
            D_80153D24 = (u16)D_801EDB30.t[2];
        }
        fadeFrame = effect->AnimationFrame;
        if (fadeFrame < 30) {
            progress = ((fadeFrame + 1) << 12) / 30;
            progress = 0x1000 - progress;
            for (i = 0; i < 2; i++) {
                progress = rsin(progress / 4);
            }
            progress = 0x1000 - progress;
            D_80153BBE = ((progress << 11) >> 12) + 0x800;
            D_80153BCC = 0x1000 - progress;
        }
        zoomFrame = effect->AnimationFrame;
        if (zoomFrame < 40) {
            progress = ((zoomFrame + 1) << 12) / 40;
            progress = 0x1000 - progress;
            for (i = 0; i < 2; i++) {
                progress = rsin(progress / 4);
            }
            progress = 0x1000 - progress;
            distance = (-(progress * 21000) >> 12) + 20000;
            D_80153D22 = distance;
        } else {
            s16* distanceSlot;

            elapsed = zoomFrame - 40;
            if (elapsed >= 5) {
                effect->StartFrame = -1;
                return;
            }
            distanceSlot = &D_80153D22;
            *distanceSlot += 200;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B5E98(void) {
    Choco0Data* effect;
    AlexSequenceParticle* child;
    AlexSequenceEvent* event;
    s32 frame;
    s32 angle;
    s32 speed;
    s32 i;
    s32 j;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &D_801EDB30, &D_801F0610);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 105) {
            D_800F5B70 = 0;
            D_800F5B71 = 0;
            D_800F5B72 = 0;
            BattleFixedPointRampUpdateInit(0x400, 50);
        }
        frame = effect->AnimationFrame;
        if (frame < 5) {
        } else if ((frame -= 5) < 10) {
            if (frame == 0) {
                BattleEffectRegister(func_801B2FC8);
                BattleEffectRegister(func_801B359C);
                BattleEffectRegister(func_801B2D94);
                BattleAkaoCommand(0x22, 0x40, 0x20D, 0x20E, 0x20F);
            }
        } else if ((frame -= 10) < 30) {
            if (frame == 28) {
                event = (AlexSequenceEvent*)BattleEventQueuePush(1);
                event->unk04 = 0;
                event->unk06 = 20000;
                event->unk08 = D_801EDB30.t[2];
                event->Angle = D_801EDB50.vy + 0x800;
            }
            if (frame == 29) {
                D_80153BE2 = 0;
                D_80153BE1 = 0;
                D_80153BE0 = 0;
                D_80153BCC = 0x1000;
                BattleEffectRegister(func_801B5C14);
            }
        } else if ((frame -= 30) < 30) {
        } else if ((frame -= 30) < 30) {
            if (frame == 0) {
                BattleEffectRegister(func_801B3BAC);
            }
            if (frame == 10) {
                BattleAkaoCommand(0x22, 0x40, 0x210, 0x211, 0x212);
            }
        } else if ((frame -= 30) < 40) {
            if (frame == 0) {
                BattleEffectRegister((void (*)(void))func_801B3EA0);
            }
        } else if ((frame -= 40) < 10) {
        } else if ((frame -= 10) < 35) {
            if (frame == 24) {
                BattleEffectRegister(func_801B402C);
                for (i = 0; i < 20; i++) {
                    for (j = 0; j < 2; j++) {
                        child = (AlexSequenceParticle*)&g_BattleEffectSlots[BattleEffectRegister(func_801B4118)];
                        angle = (i << 12) / 20 + rand() % 204;
                        child->Pos.vx = D_801EE168[j].vx + ((rsin(angle) * 800) >> 12);
                        child->Pos.vy = 0;
                        child->Pos.vz = D_801EE168[j].vz + ((rcos(angle) * 800) >> 12);
                        speed = rand() % 50 + 50;
                        child->Velocity.vx = (speed * rsin(angle)) >> 12;
                        child->Velocity.vy = -(rand() % 20 + 30);
                        child->Velocity.vz = (speed * rcos(angle)) >> 12;
                        child->Scale = rand() % 0x2000 + 0x2000;
                    }
                }
            }
            if (frame == 0) {
                BattleAkaoCommand(0x22, 0x40, 0x213, 0x214, 0x215);
            }
        } else if ((frame -= 35) < 25) {
            if (frame == 0) {
                BattleEffectRegister((void (*)(void))func_801B4348);
            }
        } else if ((frame -= 25) < 30) {
            if (frame == 0) {
                BattleSetLoadTimToVram(D_801BEC4C, 0, 0, 0);
            }
            if (frame == 1) {
                event = (AlexSequenceEvent*)BattleEventQueuePush(7);
                event->Angle = 1;
                event->Data = D_801B6BEC;
            }
            if (frame == 0) {
                child = (AlexSequenceParticle*)&g_BattleEffectSlots[BattleEffectRegister(func_801B4CD4)];
                child->StartFrame = 0;
                child->Pos.vx = rand() & 0xFFF;
                angle = child->Pos.vx;
                child->Velocity.vx = 119;
                child->Pos.vy = rand() % 0x800 - 0x400;
                child->Velocity.vy = -(rand() % 0x2000 + 0x1000) / 30;
                child->Pos.vz = rand() % 0x100 + 0x180;
                child->Scale = rand() % 1000 + 1000;
                child = (AlexSequenceParticle*)&g_BattleEffectSlots[BattleEffectRegister(func_801B4CD4)];
                child->StartFrame = 1;
                child->Pos.vx = angle + (rand() & 0x7FF) + 0x400;
                child->Velocity.vx = 119;
                child->Pos.vy = rand() % 0x800 - 0x400;
                child->Velocity.vy = (rand() % 0x2000 + 0x1000) / 30;
                child->Pos.vz = -(rand() % 0x100 + 0x180);
                child->Scale = rand() % 1000 + 1000;
                BattleAkaoCommand(0x22, 0x40, 0x216, 0x217, 0x218);
            }
        } else if ((frame -= 30) < 5) {
            if (frame == 0) {
                child = (AlexSequenceParticle*)&g_BattleEffectSlots[BattleEffectRegister(func_801B5084)];
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 5000;
                BattleEffectRegister(func_801B53B0);
            }
        } else if ((frame -= 5) < 20) {
            if (frame == 0) {
                BattleEffectRegister(func_801B5584);
                for (i = 0; i < 40; i++) {
                    child = (AlexSequenceParticle*)&g_BattleEffectSlots[BattleEffectRegister(func_801B5850)];
                    child->StartFrame = rand() % 3;
                    angle = rand() & 0xFFF;
                    speed = rand() % 4500 + 500;
                    child->Pos.vx = (speed * rsin(angle)) >> 12;
                    child->Pos.vy = 0;
                    child->Pos.vz = ((speed * rcos(angle)) >> 12) + 5000;
                    child->Velocity.vy = -(rand() % 600 + 100);
                    child->Acceleration = -(rand() % 600 + 200);
                    child->Scale = rand() % 0x200 + 80;
                    child->Color = rand() & 0xFFFFFF;
                }
                for (i = 0; i < 100; i++) {
                    angle = rand() & 0xFFF;
                    speed = rand() % 4500 + 500;
                    D_801EE178->vx = (speed * rsin(angle)) >> 12;
                    D_801EE178->vz = ((speed * rcos(angle)) >> 12) + 5000;
                    for (j = 0; j < 3; j++) {
                        angle += 0x200 + rand() % 1280;
                        D_801F1C24.Vertices[i][j].vx = D_801EE178->vx + ((rsin(angle) * 1000) >> 12);
                        D_801F1C24.Vertices[i][j].vy = 0;
                        D_801F1C24.Vertices[i][j].vz = D_801EE178->vz + ((rcos(angle) * 1000) >> 12);
                    }
                }
                BattleEffectRegister(func_801B5A90);
            }
            if (frame == 19) {
                func_800C610C();
                BattleSetLoadTimToVram(D_801B6BEC, 0, 0, 0);
            }
        } else if ((frame -= 20) < 21) {
            if (frame == 0) {
                BattleEffectRegister(func_801B5770);
            }
            if (frame == 2) {
                func_800D5138(10);
            }
            if (frame == 19) {
                BattleFixedPointRampUpdateInit(0, 1);
                BattleEventQueuePush(2);
            }
        } else {
            D_800F8380 = 0;
            BattleFixedPointRampReconfigure(8);
            for (i = 0; i < 10; i++) {
                if ((D_801F0630 >> i) & 1) {
                    func_800D5774(i);
                }
            }
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B6AB0(s32 targetMask, s32 callbackArg) {
    SVECTOR center;

    BattleSetLoadTimToVram(D_801B6BEC, 0, 0, 0);
    D_801F0630 = targetMask;
    BattleEntityGetCenter(targetMask, &center);
    if (center.vz < g_BattleModels[callbackArg].rootTrans.vz) {
        D_801EDB50.vy = 0x800;
        D_801EDB30.t[2] = center.vz + 0x1388;
    } else {
        D_801EDB30.t[2] = center.vz - 0x1388;
    }
    RotMatrixYXZ(&D_801EDB50, &D_801EDB30);
    func_801B2AE4();
    BattleEffectRegister(func_801B2B80);
    if (rand() & 0x100) {
        func_801B10C0(D_801EDBA0, &D_801EDB30, callbackArg);
    } else {
        func_801B10C0(D_801EDCC0, &D_801EDB30, callbackArg);
    }
    BattleEffectRegister(func_801B5E98);
    D_800F8380 |= 8;
}
