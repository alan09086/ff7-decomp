//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include <psxsdk/inline_o.h>

typedef struct {
    SVECTOR corners[4];
    long p;
    long flag;
} VahamutSpriteProjection;
extern VahamutSpriteProjection* D_801FCBF4;

extern u8 D_800F8380;
extern u_long D_801B7A3C[];
extern s32 D_801B7A40[];
extern s32 D_801B7A50[];
extern u_long D_801C167C[];
extern s32 D_801C1680[];
extern s32 D_801FD13C;
extern u8 D_801FD110[10];
extern CVECTOR D_800F5B70;
void BattleEnqueueLoadImage(RECT* rect, u_long* image);
void BattleFixedPointRampReconfigure(s32 frames);
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
void func_800C610C(void);
void func_800D5138(s32 frames);
void func_801B2888(void);
void func_801B3E0C(void);
void func_801B42F0(void);
void func_801B60CC(void);

typedef struct {
    /* 0x00 */ SVECTOR rotation;
    /* 0x08 */ VECTOR scale;
    /* 0x18 */ MATRIX matrix;
} Vahamut0RotTransform; // size:0x38
extern ModelRenderDesc D_801FCF44;
extern Vahamut0RotTransform* D_801FCF54;
extern s32 D_801C168C;

extern ModelRenderDesc D_801FCF9C;
extern SVECTOR D_801FCFAC;
extern s32 D_801C1684[];
extern ModelRenderDesc D_801FCED0;
extern ModelRenderDesc D_801FCEE0;
extern SVECTOR D_801FCEF0;
extern SVECTOR D_801FCEF8;
extern MATRIX D_801FCF00;
extern MATRIX D_801FCF20;
extern VECTOR* D_801FCF40;
extern s16* D_801FD108;
extern s16* D_801FD10C;
void* func_801B1410(ModelRenderDesc* desc, u_long* ot, s32 otLen, void* prim, u8* deltas, s32 blend);

typedef struct {
    s16 type;
    s16 frame;
    SVECTOR pos;
    u_long* data;
    s16 resourceId;
} VahamutResourceEvent;

typedef struct {
    s16 frameIndex;
    s16 radius;
} VahamutRing;
extern VahamutRing D_801FCD10[5];
extern ModelRenderDesc D_801FCCE0;
extern SVECTOR D_801FCCF0;
extern ModelRenderDesc D_801FCCF8;
extern SVECTOR D_801FCD08;
extern ModelRenderDesc D_801FCD84;
extern MATRIX D_801FCD94;
extern MATRIX* D_801FCDB4;
extern SpriteRenderDesc D_801FCD24;
extern SpriteAnim* D_801FCD30[];
extern SVECTOR D_801FCD44;
extern MATRIX* D_801FCD4C;

typedef struct {
    /* 0x00 */ SVECTOR rot;
    /* 0x08 */ MATRIX matrix;
} VahamutViewTransform;

typedef struct {
    s16 Type;
    s16 Frame;
    SVECTOR Pos;
    s32 unk0C;
    s16 Angle;
} VahamutCameraEvent;

extern SVECTOR D_801FC8B8;
extern MATRIX D_801FC8C0;
extern SVECTOR D_801FD088;
extern VahamutViewTransform* D_801FD090;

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
} VahamutCameraPath; // size:0x2C

extern VahamutCameraPath D_801FD094;
extern VahamutCameraPath D_801FD0C0;
extern VahamutCameraPath* D_801FD0EC;
extern VahamutCameraPath* D_801FD0F0;
extern s16 D_80162084;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;

typedef struct {
    /* 0x00 */ SVECTOR rot;
    /* 0x08 */ VECTOR scale;
    /* 0x18 */ MATRIX matrix;
    /* 0x38 */ MATRIX view;
    /* 0x58 */ long flag;
} VahamutBeamTransform;
extern VahamutBeamTransform* D_801FCE70;
extern ModelRenderDesc D_801FCE10;
extern ModelRenderDesc D_801FCE20;
extern ModelRenderDesc D_801FCE30;
extern MATRIX D_801FCE40;
extern SVECTOR D_801FCE60;
extern SVECTOR D_801FCE68;

typedef struct {
    /* 0x00 */ VECTOR scale;
    /* 0x10 */ MATRIX matrix;
    /* 0x30 */ DVECTOR sxy;
    /* 0x34 */ s32 depth;
    /* 0x38 */ long p;
    /* 0x3C */ long flag;
    /* 0x40 */ s32 offX;
    /* 0x44 */ s32 offY;
} VahamutProjectedTransform;
extern VahamutProjectedTransform* D_801FCE0C;
extern MATRIX D_80153E64;

extern ModelRenderDesc D_801FCFDC;
extern s32 D_801B7A48;
extern MATRIX D_801FCFEC;
extern MATRIX* D_801FD00C;
extern CVECTOR D_801FCF8C;
extern s32 D_801FCDB8;
void func_801B3B88(void);

typedef struct {
    SVECTOR* vertices[4];
    POLY_GT4 packets[2];
} VahamutQuad;

typedef struct {
    /* 0x00000 */ SVECTOR Vertices[33][16];
    /* 0x01080 */ VahamutQuad quads[32][16];
    /* 0x10080 */ s32 Height[33];
    /* 0x10104 */ s32 HeightStep[33];
    /* 0x10188 */ CVECTOR Color[33];
} VahamutHeightTable;
extern VahamutHeightTable* D_801FD928;

typedef struct {
    MATRIX matrix;
    VECTOR scale;
    s32 depth;
    long p;
    long flag;
} VahamutTerrainTransform;
extern VahamutTerrainTransform* D_801FCF98;
extern s32 D_801FCF90;

extern void* D_80163C74;
extern u16 D_801FD018;
extern u8 D_801F0650[];
void* func_801B2610(SpriteRenderDesc* desc, OT_TYPE* ot, s32 depth, void* buffer);

extern SVECTOR D_801FCDF4[3];

typedef struct {
    /* 0x00 */ DVECTOR Pos;
    /* 0x04 */ s16 U;
    /* 0x06 */ s16 V;
    /* 0x08 */ DVECTOR Size;
    /* 0x0C */ CVECTOR Color;
    /* 0x10 */ u16 Tpage;
    /* 0x12 */ u16 Clut;
} KnightsSpriteConfig;
typedef struct {
    SPRT Sprite;
    DR_MODE DrawMode;
} KnightsSpritePacket;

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
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} Choco0Data; // size:0x20

typedef void (*VahamutParticleCallback)(Choco0Data* particle);
extern Choco0Data* D_801FD154;
extern VahamutParticleCallback D_801FD158[500];
extern MATRIX D_801FC8E0;
typedef struct {
    char pad00[8];
    VECTOR direction;
    MATRIX matrix;
} VahamutSkyTransform;

extern KnightsSpriteConfig D_801FCC80;
extern KnightsSpriteConfig D_801FCC94[3];
extern DVECTOR D_801FCCD0[3];
extern VahamutSkyTransform* D_801FCCDC;
extern s32 D_801FD100;

extern MATRIX D_801FD11C;
extern s16 D_801FD140[2];
extern Choco0Data g_BattleEffectSlots[];
extern EffectModel D_801D823C;

void func_801B03D4(void);
void func_801B7920(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0060(s32 targetMask, s32 callbackArg) {
    func_801B7920(targetMask, callbackArg);
    return &D_801D823C;
}

MATRIX* func_801B0088(SVECTOR* pos, s32 scale, s32 depthBias) {
    VECTOR normal;
    s32 flag;

    D_801FC8E0.m[0][0] = D_801FC8E0.m[1][1] = D_801FC8E0.m[2][2] = scale;
    SetRotMatrix(&D_801FD11C);
    SetTransMatrix(&D_801FD11C);
    RotTrans(pos, (VECTOR*)D_801FC8E0.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)D_801FC8E0.t, &normal);
        D_801FC8E0.t[0] = ((depthBias * normal.vx) >> 12) + D_801FC8E0.t[0];
        D_801FC8E0.t[1] = ((depthBias * normal.vy) >> 12) + D_801FC8E0.t[1];
        D_801FC8E0.t[2] = ((depthBias * normal.vz) >> 12) + D_801FC8E0.t[2];
    }
    SetRotMatrix(&D_801FC8E0);
    SetTransMatrix(&D_801FC8E0);
    return &D_801FC8E0;
}

static s32 func_801B01A4(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801FD140[-word - 1];
    }
    return word;
}

static s32 func_801B01E0(s32 value, s32 ease) {
    s32 start;
    s32 steps;
    s32 i;

    start = value;
    if (ease > 0) {
        steps = ease >> 8;
        for (i = 0; i < steps; i++) {
            value = rsin(value / 4);
        }
    } else if (ease < 0) {
        ease = -ease;
        steps = ease >> 8;
        value = 0x1000 - value;
        for (i = 0; i < steps; i++) {
            value = rsin(value / 4);
        }
        value = 0x1000 - value;
    } else {
        return value;
    }
    steps = (ease & 0xFF) + 1;
    value = (value * steps + start * (0x100 - steps)) >> 8;
    return value;
}

static void func_801B02D8(s32 actor, s32 bone, MATRIX* matrix, SVECTOR* pos) {
    MATRIX inverse;

    if (bone != -1) {
        BattleGetPartPosition(actor, bone, pos);
    } else {
        pos->vx = g_BattleModels[actor].rootTrans.vx;
        pos->vy = g_BattleModels[actor].rootTrans.vy;
        pos->vz = g_BattleModels[actor].rootTrans.vz;
    }
    pos->vx -= matrix->t[0];
    pos->vy -= matrix->t[1];
    pos->vz -= matrix->t[2];
    TransposeMatrix(matrix, &inverse);
    ApplyMatrixSV(&inverse, pos, pos);
}

void func_801B03D4(void) {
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
            D_801FD094.ActorIndex = -1;
            D_801FD0C0.ActorIndex = -1;
            D_801FD094.FramesLeft = 0;
            D_801FD0C0.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801FD094.FramesLeft == 0 || D_801FD0C0.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801FD0EC = &D_801FD094;
                D_801FD0F0 = &D_801FD0C0;
            } else {
                D_801FD0EC = &D_801FD0C0;
                D_801FD0F0 = &D_801FD094;
            }
            D_801FD0EC->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801FD0EC->Opcode) {
            case CAM_OP_SET_POS:
                D_801FD0EC->Pos.vx = *effect->u.camera.Script++;
                D_801FD0EC->Pos.vy = *effect->u.camera.Script++;
                D_801FD0EC->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801FD0EC->FramesLeft = func_801B01A4(&effect->u.camera.Script);
                D_801FD0EC->Step.vx = (*effect->u.camera.Script++ - D_801FD0EC->Pos.vx) / D_801FD0EC->FramesLeft;
                D_801FD0EC->Step.vy = (*effect->u.camera.Script++ - D_801FD0EC->Pos.vy) / D_801FD0EC->FramesLeft;
                D_801FD0EC->Step.vz = (*effect->u.camera.Script++ - D_801FD0EC->Pos.vz) / D_801FD0EC->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801FD0F0->Pos.vx - D_801FD0EC->Pos.vx;
                delta->vy = D_801FD0F0->Pos.vy - D_801FD0EC->Pos.vy;
                delta->vz = D_801FD0F0->Pos.vz - D_801FD0EC->Pos.vz;
                D_801FD0EC->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801FD0EC->StartPos = D_801FD0EC->Pos;
                D_801FD0EC->FramesLeft = func_801B01A4(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801FD0EC->Step.vx = (delta->vx - D_801FD0EC->Pos.vx) / D_801FD0EC->FramesLeft;
                D_801FD0EC->Step.vy = (delta->vy - D_801FD0EC->Pos.vy) / D_801FD0EC->FramesLeft;
                D_801FD0EC->Step.vz = (delta->vz - D_801FD0EC->Pos.vz) / D_801FD0EC->FramesLeft;
                if (D_801FD0F0->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801FD0F0->Pos.vx + D_801FD0F0->Step.vx * D_801FD0EC->FramesLeft;
                    otherEnd->vy = D_801FD0F0->Pos.vy + D_801FD0F0->Step.vy * D_801FD0EC->FramesLeft;
                    otherEnd->vz = D_801FD0F0->Pos.vz + D_801FD0F0->Step.vz * D_801FD0EC->FramesLeft;
                } else {
                    otherEnd->vx = D_801FD0F0->Pos.vx;
                    otherEnd->vy = D_801FD0F0->Pos.vy;
                    otherEnd->vz = D_801FD0F0->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801FD0EC->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801FD0EC->u.dolly.Distance) /
                    D_801FD0EC->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801FD0EC->FramesLeft = func_801B01A4(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801FD0EC->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801FD0EC->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801FD0EC->Pos.vz;
                D_801FD0EC->StartPos.vx = ((delta->vx - D_801FD0EC->Step.vx * D_801FD0EC->FramesLeft) * 2) /
                                          (D_801FD0EC->FramesLeft * D_801FD0EC->FramesLeft);
                D_801FD0EC->StartPos.vy = ((delta->vy - D_801FD0EC->Step.vy * D_801FD0EC->FramesLeft) * 2) /
                                          (D_801FD0EC->FramesLeft * D_801FD0EC->FramesLeft);
                D_801FD0EC->StartPos.vz = ((delta->vz - D_801FD0EC->Step.vz * D_801FD0EC->FramesLeft) * 2) /
                                          (D_801FD0EC->FramesLeft * D_801FD0EC->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801FD0EC->FramesLeft = func_801B01A4(&effect->u.camera.Script);
                D_801FD0EC->Curve = *effect->u.camera.Script++;
                D_801FD0EC->u.ease.Progress = 0;
                D_801FD0EC->StartPos.vx = D_801FD0EC->Pos.vx;
                D_801FD0EC->StartPos.vy = D_801FD0EC->Pos.vy;
                D_801FD0EC->StartPos.vz = D_801FD0EC->Pos.vz;
                D_801FD0EC->u.ease.ProgressStep = 0x1000 / D_801FD0EC->FramesLeft;
                D_801FD0EC->Step.vx = *effect->u.camera.Script++ - D_801FD0EC->Pos.vx;
                D_801FD0EC->Step.vy = *effect->u.camera.Script++ - D_801FD0EC->Pos.vy;
                D_801FD0EC->Step.vz = *effect->u.camera.Script++ - D_801FD0EC->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801FD0EC->ActorIndex = *effect->u.camera.Script++;
                if (D_801FD0EC->ActorIndex == 0) {
                    D_801FD0EC->ActorIndex = effect->Scale;
                }
                D_801FD0EC->PartIndex = *effect->u.camera.Script++;
                func_801B02D8(D_801FD0EC->ActorIndex, D_801FD0EC->PartIndex, effect->u.camera.SceneMatrix, delta);
                D_801FD0EC->Pos.vx -= delta->vx;
                D_801FD0EC->Pos.vy -= delta->vy;
                D_801FD0EC->Pos.vz -= delta->vz;
                break;
            case CAM_OP_DETACH:
                D_801FD0EC->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 9:
                D_801FD0EC->FramesLeft = func_801B01A4(&effect->u.camera.Script);
                break;
            case 8:
                D_80162084 = *effect->u.camera.Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801FD0EC = &D_801FD094;
        D_801FD0F0 = &D_801FD0C0;
        for (i = 0; i < 2; i++) {
            switch (D_801FD0EC->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801FD0EC->Step.vx += D_801FD0EC->StartPos.vx;
                D_801FD0EC->Step.vy += D_801FD0EC->StartPos.vy;
                D_801FD0EC->Step.vz += D_801FD0EC->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801FD0EC->Pos.vx += D_801FD0EC->Step.vx;
                D_801FD0EC->Pos.vy += D_801FD0EC->Step.vy;
                D_801FD0EC->Pos.vz += D_801FD0EC->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801FD0EC->StartPos.vx += D_801FD0EC->Step.vx;
                D_801FD0EC->StartPos.vy += D_801FD0EC->Step.vy;
                D_801FD0EC->StartPos.vz += D_801FD0EC->Step.vz;
                D_801FD0EC->u.dolly.Distance += D_801FD0EC->u.dolly.DistanceStep;
                worldPos->vx = D_801FD0F0->Pos.vx - D_801FD0EC->StartPos.vx;
                worldPos->vy = D_801FD0F0->Pos.vy - D_801FD0EC->StartPos.vy;
                worldPos->vz = D_801FD0F0->Pos.vz - D_801FD0EC->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801FD0EC->Pos.vx = D_801FD0F0->Pos.vx - ((delta->vx * D_801FD0EC->u.dolly.Distance) >> 12);
                D_801FD0EC->Pos.vy = D_801FD0F0->Pos.vy - ((delta->vy * D_801FD0EC->u.dolly.Distance) >> 12);
                D_801FD0EC->Pos.vz = D_801FD0F0->Pos.vz - ((delta->vz * D_801FD0EC->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801FD0EC->u.ease.Progress += D_801FD0EC->u.ease.ProgressStep;
                t = func_801B01E0(t, D_801FD0EC->Curve);
                D_801FD0EC->Pos.vx = D_801FD0EC->StartPos.vx + ((D_801FD0EC->Step.vx * t) >> 12);
                D_801FD0EC->Pos.vy = D_801FD0EC->StartPos.vy + ((D_801FD0EC->Step.vy * t) >> 12);
                D_801FD0EC->Pos.vz = D_801FD0EC->StartPos.vz + ((D_801FD0EC->Step.vz * t) >> 12);
                break;
            }
            D_801FD0EC->FramesLeft--;
            D_801FD0EC = &D_801FD0C0;
            D_801FD0F0 = &D_801FD094;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801FD094.Opcode != 9) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801FD094.ActorIndex == -1) {
                RotTrans(&D_801FD094.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801FD094.Pos, worldPos);
                if (D_801FD094.PartIndex != -1) {
                    BattleGetPartPosition(D_801FD094.ActorIndex, D_801FD094.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801FD094.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801FD094.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801FD094.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801FD0C0.Opcode != 9) {
            if (D_801FD0C0.ActorIndex == -1) {
                RotTrans(&D_801FD0C0.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                func_801B02D8(D_801FD0C0.ActorIndex, D_801FD0C0.PartIndex, effect->u.camera.SceneMatrix, delta);
                delta->vx += D_801FD0C0.Pos.vx;
                delta->vy += D_801FD0C0.Pos.vy;
                delta->vz += D_801FD0C0.Pos.vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
                RotTrans(delta, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            }
        }
    } else {
        if (D_801FD094.Opcode != 9) {
            g_BattleCameraPos = D_801FD094.Pos;
        }
        if (D_801FD0C0.Opcode != 9) {
            g_BattleCameraTarget = D_801FD0C0.Pos;
        }
    }
}

static void func_801B13AC(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B03D4)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

extern SVECTOR* D_801FC900;
typedef struct {
    /* 0x00 */ s16 vertex[3];
    /* 0x06 */ u8 brightness;
    /* 0x07 */ u8 attr;
    /* 0x08 */ u32 uv0Clut;
    /* 0x0C */ u16 uv1;
    /* 0x0E */ u16 uv2;
} ModelTexTri;
typedef struct {
    /* 0x00 */ s16 vertex[4];
    /* 0x08 */ u32 uv0Clut;
    /* 0x0C */ u16 uv1;
    /* 0x0E */ u16 uv2;
    /* 0x10 */ u16 uv3;
    /* 0x12 */ u8 brightness;
    /* 0x13 */ u8 attr;
} ModelTexQuad;
typedef struct {
    /* 0x00 */ s16 vertex[3];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u32 color[3];
} ModelColorTri;
typedef struct {
    /* 0x00 */ s16 vertex[4];
    /* 0x08 */ u32 color[4];
} ModelColorQuad;

void* func_801B1410(ModelRenderDesc* desc, u_long* ot, s32 otLen, void* prim, u8* deltas, s32 blend) {
    s32 flag;
    s32 opz;
    s32 depth;
    u8* vertices;
    u8* entry;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    SVECTOR* firstDelta;
    SVECTOR* secondDelta;
    SVECTOR* thirdDelta;
    s32 count;
    s32 i;
    u16 tpage;
    u32 color;
    SVECTOR* last;
    SVECTOR* lastDelta;

    vertices = (u8*)(desc->model + 1);
    entry = vertices + desc->model[0];
    count = *(s16*)entry;
    entry += 2;
    tpage = (u16)desc->tpage | (*(u16*)entry & 0x19F);
    entry += 2;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    firstDelta = (SVECTOR*)(deltas + ((s16*)entry)[0]);
    secondDelta = (SVECTOR*)(deltas + ((s16*)entry)[1]);
    thirdDelta = (SVECTOR*)(deltas + ((s16*)entry)[2]);
    {
        POLY_FT3* poly = prim;
        for (i = 0; i < count; i++) {
            D_801FC900[0].vx = first->vx + ((firstDelta->vx * blend) >> 12);
            D_801FC900[0].vy = first->vy + ((firstDelta->vy * blend) >> 12);
            D_801FC900[0].vz = first->vz + ((firstDelta->vz * blend) >> 12);
            D_801FC900[1].vx = second->vx + ((secondDelta->vx * blend) >> 12);
            D_801FC900[1].vy = second->vy + ((secondDelta->vy * blend) >> 12);
            D_801FC900[1].vz = second->vz + ((secondDelta->vz * blend) >> 12);
            D_801FC900[2].vx = third->vx + ((thirdDelta->vx * blend) >> 12);
            D_801FC900[2].vy = third->vy + ((thirdDelta->vy * blend) >> 12);
            D_801FC900[2].vz = third->vz + ((thirdDelta->vz * blend) >> 12);
            gte_ldv3(&D_801FC900[0], &D_801FC900[1], &D_801FC900[2]);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[2]);
            firstDelta = (SVECTOR*)(deltas + ((ModelTexTri*)entry)[1].vertex[0]);
            secondDelta = (SVECTOR*)(deltas + ((ModelTexTri*)entry)[1].vertex[1]);
            thirdDelta = (SVECTOR*)(deltas + ((ModelTexTri*)entry)[1].vertex[2]);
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
    firstDelta = (SVECTOR*)(deltas + ((s16*)entry)[0]);
    secondDelta = (SVECTOR*)(deltas + ((s16*)entry)[1]);
    thirdDelta = (SVECTOR*)(deltas + ((s16*)entry)[2]);
    {
        POLY_FT4* poly = prim;
        for (i = 0; i < count; i++) {
            D_801FC900[0].vx = first->vx + ((firstDelta->vx * blend) >> 12);
            D_801FC900[0].vy = first->vy + ((firstDelta->vy * blend) >> 12);
            D_801FC900[0].vz = first->vz + ((firstDelta->vz * blend) >> 12);
            D_801FC900[1].vx = second->vx + ((secondDelta->vx * blend) >> 12);
            D_801FC900[1].vy = second->vy + ((secondDelta->vy * blend) >> 12);
            D_801FC900[1].vz = second->vz + ((secondDelta->vz * blend) >> 12);
            D_801FC900[2].vx = third->vx + ((thirdDelta->vx * blend) >> 12);
            D_801FC900[2].vy = third->vy + ((thirdDelta->vy * blend) >> 12);
            D_801FC900[2].vz = third->vz + ((thirdDelta->vz * blend) >> 12);
            gte_ldv3(&D_801FC900[0], &D_801FC900[1], &D_801FC900[2]);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[2]);
            firstDelta = (SVECTOR*)(deltas + ((ModelTexQuad*)entry)[1].vertex[0]);
            secondDelta = (SVECTOR*)(deltas + ((ModelTexQuad*)entry)[1].vertex[1]);
            thirdDelta = (SVECTOR*)(deltas + ((ModelTexQuad*)entry)[1].vertex[2]);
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
                    {
                        lastDelta = (SVECTOR*)(deltas + ((ModelTexQuad*)entry)->vertex[3]);
                        last = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)->vertex[3]);

                        D_801FC900[3].vx = last->vx + ((lastDelta->vx * blend) >> 12);
                        D_801FC900[3].vy = last->vy + ((lastDelta->vy * blend) >> 12);
                        D_801FC900[3].vz = last->vz + ((lastDelta->vz * blend) >> 12);
                        gte_ldv0(&D_801FC900[3]);
                    }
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
    firstDelta = (SVECTOR*)(deltas + ((s16*)entry)[0]);
    secondDelta = (SVECTOR*)(deltas + ((s16*)entry)[1]);
    thirdDelta = (SVECTOR*)(deltas + ((s16*)entry)[2]);
    {
        POLY_G3* poly = prim;
        for (i = 0; i < count; i++) {
            D_801FC900[0].vx = first->vx + ((firstDelta->vx * blend) >> 12);
            D_801FC900[0].vy = first->vy + ((firstDelta->vy * blend) >> 12);
            D_801FC900[0].vz = first->vz + ((firstDelta->vz * blend) >> 12);
            D_801FC900[1].vx = second->vx + ((secondDelta->vx * blend) >> 12);
            D_801FC900[1].vy = second->vy + ((secondDelta->vy * blend) >> 12);
            D_801FC900[1].vz = second->vz + ((secondDelta->vz * blend) >> 12);
            D_801FC900[2].vx = third->vx + ((thirdDelta->vx * blend) >> 12);
            D_801FC900[2].vy = third->vy + ((thirdDelta->vy * blend) >> 12);
            D_801FC900[2].vz = third->vz + ((thirdDelta->vz * blend) >> 12);
            gte_ldv3(&D_801FC900[0], &D_801FC900[1], &D_801FC900[2]);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[2]);
            firstDelta = (SVECTOR*)(deltas + ((ModelColorTri*)entry)[1].vertex[0]);
            secondDelta = (SVECTOR*)(deltas + ((ModelColorTri*)entry)[1].vertex[1]);
            thirdDelta = (SVECTOR*)(deltas + ((ModelColorTri*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                gte_nclip();
                gte_stopz(&opz);
                if (opz > 0) {
                    gte_avsz3();
                    ((POLY_G3*)prim)->tag = 0x06000000;
                    PSYZ_TAG_WORD(prim, 0x06000000);
                    gte_stotz(&depth);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    gte_stsxy3(&((POLY_G3*)prim)->x0, &((POLY_G3*)prim)->x1, &((POLY_G3*)prim)->x2);
                    *(u32*)&poly->r0 = ((ModelColorTri*)entry)->color[0];
                    *(u32*)&poly->r1 = ((ModelColorTri*)entry)->color[1];
                    *(u32*)&poly->r2 = ((ModelColorTri*)entry)->color[2];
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
    firstDelta = (SVECTOR*)(deltas + ((s16*)entry)[0]);
    secondDelta = (SVECTOR*)(deltas + ((s16*)entry)[1]);
    thirdDelta = (SVECTOR*)(deltas + ((s16*)entry)[2]);
    {
        POLY_G4* poly = prim;
        for (i = 0; i < count; i++) {
            D_801FC900[0].vx = first->vx + ((firstDelta->vx * blend) >> 12);
            D_801FC900[0].vy = first->vy + ((firstDelta->vy * blend) >> 12);
            D_801FC900[0].vz = first->vz + ((firstDelta->vz * blend) >> 12);
            D_801FC900[1].vx = second->vx + ((secondDelta->vx * blend) >> 12);
            D_801FC900[1].vy = second->vy + ((secondDelta->vy * blend) >> 12);
            D_801FC900[1].vz = second->vz + ((secondDelta->vz * blend) >> 12);
            D_801FC900[2].vx = third->vx + ((thirdDelta->vx * blend) >> 12);
            D_801FC900[2].vy = third->vy + ((thirdDelta->vy * blend) >> 12);
            D_801FC900[2].vz = third->vz + ((thirdDelta->vz * blend) >> 12);
            gte_ldv3(&D_801FC900[0], &D_801FC900[1], &D_801FC900[2]);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[2]);
            firstDelta = (SVECTOR*)(deltas + ((ModelColorQuad*)entry)[1].vertex[0]);
            secondDelta = (SVECTOR*)(deltas + ((ModelColorQuad*)entry)[1].vertex[1]);
            thirdDelta = (SVECTOR*)(deltas + ((ModelColorQuad*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                gte_nclip();
                gte_stopz(&opz);
                if (opz >= 0) {
                    gte_stsxy3(&((POLY_G4*)prim)->x0, &((POLY_G4*)prim)->x1, &((POLY_G4*)prim)->x2);
                    {
                        lastDelta = (SVECTOR*)(deltas + ((ModelColorQuad*)entry)->vertex[3]);
                        last = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)->vertex[3]);

                        D_801FC900[3].vx = last->vx + ((lastDelta->vx * blend) >> 12);
                        D_801FC900[3].vy = last->vy + ((lastDelta->vy * blend) >> 12);
                        D_801FC900[3].vz = last->vz + ((lastDelta->vz * blend) >> 12);
                        gte_ldv0(&D_801FC900[3]);
                    }
                    gte_rtps();
                    gte_stsxy(&((POLY_G4*)prim)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_G4*)prim)->tag = 0x08000000;
                    PSYZ_TAG_WORD(prim, 0x08000000);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    *(u32*)&poly->r0 = ((ModelColorQuad*)entry)->color[0];
                    *(u32*)&poly->r1 = ((ModelColorQuad*)entry)->color[1];
                    *(u32*)&poly->r2 = ((ModelColorQuad*)entry)->color[2];
                    *(u32*)&poly->r3 = ((ModelColorQuad*)entry)->color[3];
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

static void func_801B24A4(void) {
    s32 i;
    s32* slot;

    // from the pool's last entry toward lower addresses
    for (i = 499, slot = (s32*)&D_801FD158[499]; i >= 0; i--, slot--) {
        *slot = 0;
    }
}

void* func_801B24C8(VahamutParticleCallback callback) {
    s32 i;
    VahamutParticleCallback* slot;
    Choco0Data* entry;

    i = 0;
    entry = D_801FD154;
    slot = D_801FD158;
    for (; i < 500; i++) {
        if (*slot == 0) {
            *slot = callback;
            entry->StartFrame = 0;
            entry->AnimationFrame = 0;
            return entry;
        }
        entry++;
        slot++;
    }
    return NULL;
}

void func_801B251C(void) {
    Choco0Data* cursorEffect;
    Choco0Data* particle;
    s32 activeCount;
    s32 i;

    activeCount = 0;
    cursorEffect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 500; i++) {
        if (D_801FD158[i]) {
            D_801FD158[i](&D_801FD154[i]);
            particle = &D_801FD154[i];
            switch (particle->StartFrame) {
            case -1:
                D_801FD158[i] = NULL;
                break;
            default:
                activeCount++;
                break;
            }
        }
    }
    if (activeCount == 0 && g_BattleEffectCount < 2) {
        cursorEffect->StartFrame = -1;
    }
}

void* func_801B2610(SpriteRenderDesc* desc, OT_TYPE* ot, s32 depth, void* buffer) {
    s16* frame;
    SpriteQuad* sprite;
    POLY_FT4* quad;
    s32 i;
    s32 count;
    s16 x0;
    s16 x1;
    s16 y0;
    u32 y1;
    u32 width;
    u32 height;
    u16 uvWidth;
    u16 uvHeight;
    s32 otz;
    u8 u;
    u8 v;
    s8 uEnd;
    s8 vEnd;

    quad = buffer;
    i = 0;
    frame = (s16*)desc->frames->frames;
    while (i < desc->frameIndex) {
        i++;
        frame += frame[1] * 10 + 2;
    }
    count = frame[1];
    frame += 2;
    i = 0;
    D_801FCBF4->corners[3].vz = 0;
    D_801FCBF4->corners[2].vz = 0;
    D_801FCBF4->corners[1].vz = 0;
    D_801FCBF4->corners[0].vz = 0;
    for (; i < count; i++, frame += 10) {
        sprite = (SpriteQuad*)frame;
        width = *(u16*)&sprite->w;
        height = *(u16*)&sprite->h;
        uvWidth = width >> 8;
        width &= 0xFF;
        uvHeight = height >> 8;
        height &= 0xFF;
        x0 = sprite->x << 5;
        D_801FCBF4->corners[2].vx = x0;
        D_801FCBF4->corners[0].vx = x0;
        x1 = (width + (u16)sprite->x) << 5;
        D_801FCBF4->corners[3].vx = x1;
        D_801FCBF4->corners[1].vx = x1;
        y0 = sprite->y << 5;
        D_801FCBF4->corners[1].vy = y0;
        D_801FCBF4->corners[0].vy = y0;
        y1 = (height + (u16)sprite->y) << 5;
        D_801FCBF4->corners[3].vy = y1;
        D_801FCBF4->corners[2].vy = y1;
        otz = RotAverage4(
            &D_801FCBF4->corners[0], &D_801FCBF4->corners[1], &D_801FCBF4->corners[2], &D_801FCBF4->corners[3],
            (long*)&quad->x0, (long*)&quad->x1, (long*)&quad->x2, (long*)&quad->x3, &D_801FCBF4->p, &D_801FCBF4->flag);
        if (D_801FCBF4->flag & 0x60000) {
            continue;
        }
        {
            quad->tag = 0x09000000;
            PSYZ_TAG_WORD(quad, 0x09000000);
            *(u32*)&quad->r0 = *(u32*)&desc->color;
            quad->clut = sprite->clut;
            quad->tpage = sprite->tpage;
            u = sprite->u;
            uEnd = uvWidth + u;
            quad->u2 = u;
            quad->u0 = u;
            quad->u3 = uEnd;
            quad->u1 = uEnd;
            v = sprite->v;
            vEnd = uvHeight + v;
            quad->v1 = v;
            quad->v0 = v;
            quad->v3 = vEnd;
            quad->v2 = vEnd;
            addPrim(&g_cDb->unk70[otz >> (14 - depth)], quad);
            quad++;
        }
    }
    return quad;
}

// The scale vector sits first; the matrix starts at 0x10.
typedef struct {
    VECTOR scale;    // 0x00
    MATRIX matrix;   // 0x10
} Vahamut0Transform; // size:0x30

extern ModelRenderDesc D_801FCBF8;
extern ModelRenderDesc D_801FCC08;
extern VECTOR D_801FCC18;
extern VECTOR D_801FCC28;
extern Vahamut0Transform* D_801FCC38;

void func_801B2888(void) {
    Choco0Data* effect;
    MATRIX* matrix;
    MATRIX* velocityMatrix;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0x6E) {
        D_801FCC08.color = 0;
        D_801FCBF8.color = 0;
    } else if ((frame -= 0x6E) < 0x5A) {
        D_801FCC08.color = 0x1000;
        D_801FCBF8.color = 0x1000;
    } else if ((frame -= 0x5A) < 0x37) {
        D_801FCC08.color = 0x1000 - ((frame << 0xC) / 55);
        D_801FCBF8.color = 0x1000 - ((frame << 0xC) / 55);
    } else if ((frame -= 0x37) < 0x127) {
        D_801FCC08.color = 0;
        D_801FCBF8.color = 0;
    } else {
        effect->StartFrame = -1;
        return;
    }
    RotMatrixYXZ(&effect->Pos, &D_801FCC38->matrix);
    D_801FCC38->matrix.t[2] = 0;
    D_801FCC38->matrix.t[1] = 0;
    D_801FCC38->matrix.t[0] = 0;
    ScaleMatrix(&D_801FCC38->matrix, &D_801FCC18);
    matrix = &D_801FCC38->matrix;
    CompMatrix(&D_801FD11C, matrix, matrix);
    SetRotMatrix(&D_801FCC38->matrix);
    SetTransMatrix(&D_801FCC38->matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801FCBF8, (u_long**)&g_cDb->unk70[0xFFC], 0, D_80163C74);
    RotMatrixYXZ(&effect->u.velocity, &D_801FCC38->matrix);
    D_801FCC38->matrix.t[2] = 0;
    D_801FCC38->matrix.t[1] = 0;
    D_801FCC38->matrix.t[0] = 0;
    ScaleMatrix(&D_801FCC38->matrix, &D_801FCC28);
    velocityMatrix = &D_801FCC38->matrix;
    CompMatrix(&D_801FD11C, velocityMatrix, velocityMatrix);
    SetRotMatrix(&D_801FCC38->matrix);
    SetTransMatrix(&D_801FCC38->matrix);
    D_80163C74 = func_800D29D4(&D_801FCC08, (u_long**)&g_cDb->unk70[0xFFB], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        // The target reloads and stores this field: original code.
        effect->Pos.vy += 0;
        effect->u.velocity.vy = (u16)effect->u.velocity.vy - 4;
    }
}

#ifndef PLATFORM_PSYZ // PSY-Z declares it in libgte.h
void MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);
#endif
#ifndef PLATFORM_PSYZ // PSY-Z declares it in libgte.h
void ScaleMatrixL(MATRIX* m, VECTOR* v);
#endif
extern ModelRenderDesc D_801FCC3C;
extern MATRIX D_801FCC4C;
extern VECTOR D_801FCC6C;
extern MATRIX* D_801FCC7C;

void func_801B2AE8(void) {
    Choco0Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    MulMatrix0(&D_801FD11C, &D_801FCC4C, D_801FCC7C);
    ScaleMatrixL(D_801FCC7C, &D_801FCC6C);
    SetRotMatrix(D_801FCC7C);
    SetTransMatrix(&D_801FCC4C);
    D_80163C74 = func_800D29D4(&D_801FCC3C, (u_long**)&g_cDb->unk70[0xFFF], 0, D_80163C74);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x226) {
            effect->StartFrame = -1;
        }
    }
}

static KnightsSpritePacket* func_801B2BDC(KnightsSpriteConfig* config, u_long* ot, KnightsSpritePacket* packet) {
    DR_MODE* drawMode;

    packet->Sprite.tag = 0x04000000;
    PSYZ_TAG_WORD(&packet->Sprite, 0x04000000);
    *(s32*)&packet->Sprite.r0 = *(s32*)&config->Color;
    *(s32*)&packet->Sprite.x0 = *(s32*)&config->Pos;
    packet->Sprite.u0 = config->U;
    packet->Sprite.v0 = config->V;
    packet->Sprite.clut = config->Clut;
    *(s32*)&packet->Sprite.w = *(s32*)&config->Size;
    AddPrim(ot, &packet->Sprite);
    drawMode = &packet->DrawMode;
    SetDrawMode(drawMode, 0, 1, config->Tpage, NULL);
    AddPrim(ot, drawMode);
    return packet + 1;
}

void func_801B2C9C(void) {
    Choco0Data* effect;
    s32 yaw;
    s32 pitch;
    s32 lengthSquared;
    s32 i;
    s16 nextFrame;
    s32 yawOffset;
    s32 pitchOffset;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801FCCDC->matrix.m[0][0] = 0x1000;
    D_801FCCDC->matrix.m[0][1] = 0;
    D_801FCCDC->matrix.m[0][2] = 0;
    D_801FCCDC->matrix.m[1][0] = 0;
    D_801FCCDC->matrix.m[1][1] = D_801FD11C.m[1][1];
    D_801FCCDC->matrix.m[1][2] = -D_801FD11C.m[1][2];
    D_801FCCDC->matrix.m[2][0] = 0;
    D_801FCCDC->matrix.m[2][1] = D_801FD11C.m[1][2];
    D_801FCCDC->matrix.m[2][2] = D_801FD11C.m[1][1];
    MulMatrix2(&D_801FD11C, &D_801FCCDC->matrix);
    yaw = (ratan2(D_801FCCDC->matrix.m[2][2], D_801FCCDC->matrix.m[0][2]) << 11) >> 12;
    D_801FCCDC->direction.vx = D_801FD11C.m[0][2];
    D_801FCCDC->direction.vy = 0;
    D_801FCCDC->direction.vz = D_801FD11C.m[2][2];
    lengthSquared = ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&D_801FCCDC->direction, &D_801FCCDC->direction);
    D_801FD100 = lengthSquared;
    pitch = (ratan2(D_801FD11C.m[1][2], SquareRoot0(lengthSquared)) << 11) >> 12;
    yawOffset = yaw & 0xFF;
    pitchOffset = pitch & 0xFF;
    D_801FCC80.Pos.vx = -yawOffset;
    D_801FCC80.Pos.vy = -pitchOffset;
    D_80163C74 = func_801B2BDC(&D_801FCC80, &g_cDb->unk70[0xFFE], D_80163C74);
    D_801FCC80.Pos.vx += 0x100;
    D_80163C74 = func_801B2BDC(&D_801FCC80, &g_cDb->unk70[0xFFE], D_80163C74);
    D_801FCC80.Pos.vx += 0x100;
    D_80163C74 = func_801B2BDC(&D_801FCC80, &g_cDb->unk70[0xFFE], D_80163C74);
    D_801FCC80.Pos.vy += 0x100;
    D_80163C74 = func_801B2BDC(&D_801FCC80, &g_cDb->unk70[0xFFE], D_80163C74);
    D_801FCC80.Pos.vx -= 0x100;
    D_80163C74 = func_801B2BDC(&D_801FCC80, &g_cDb->unk70[0xFFE], D_80163C74);
    D_801FCC80.Pos.vx -= 0x100;
    D_80163C74 = func_801B2BDC(&D_801FCC80, &g_cDb->unk70[0xFFE], D_80163C74);
    for (i = 0; i < 3; i++) {
        yawOffset = D_801FCCD0[i].vx - yaw;
        yawOffset = (yawOffset % 768 + 768) % 768 - 128;
        pitchOffset = D_801FCCD0[i].vy - pitch;
        pitchOffset = (pitchOffset % 768 + 768) % 768 - 128;
        D_801FCC94[i].Pos.vx = yawOffset;
        D_801FCC94[i].Pos.vy = pitchOffset;
        D_80163C74 = func_801B2BDC(&D_801FCC94[i], &g_cDb->unk70[0xFFD], D_80163C74);
    }
    if (!D_80062D98) {
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0x226) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B3088(void) {
    Choco0Data* effect;
    MATRIX* matrix;
    s32 frame;
    s32 eased;
    s32 posX;
    s32 posY;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = func_801B0088(&D_801FCCF0, 0x2800, 0);
    frame = effect->AnimationFrame;
    if (frame < 0x1E) {
        eased = func_801B01E0((frame << 0xC) / 30, 0x180);
        posX = matrix->t[0];
        posY = matrix->t[1];
        posX -= 0x190;
        posX += -(eased * 0x1F4) >> 12;
        posY -= 0x1F4;
        posY += -(eased * 0x2BC) >> 12;
        matrix->t[0] = posX;
        matrix->t[1] = posY;
    } else if ((frame -= 0x1E) < 0x50) {
        matrix->t[0] -= 0x384;
        matrix->t[1] -= 0x4B0;
    } else {
        effect->StartFrame = -1;
        return;
    }
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_80163C74 = func_800D29D4(&D_801FCCE0, (u_long**)&g_cDb->unk70[0xFFC], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B320C(void) {
    Choco0Data* effect;
    MATRIX* matrix;
    s32 frame;
    s32 eased;
    s32 posX;
    s32 posY;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = func_801B0088(&D_801FCD08, 0x3000, 0);
    frame = effect->AnimationFrame;
    if (frame < 0x3C) {
        eased = func_801B01E0((frame << 0xC) / 60, 0x180);
        posX = matrix->t[0];
        posY = matrix->t[1];
        posX -= 0x4B0;
        posX += (s32)-(eased * 0x4E2) >> 0xC;
        posY -= 0xBB8;
        posY += (s32)-(eased * 0x5DC) >> 0xC;
        matrix->t[0] = posX;
        matrix->t[1] = posY;
    } else if ((frame -= 0x3C) < 0x2C) {
        matrix->t[0] -= 0x992;
        matrix->t[1] -= 0x1194;
    } else {
        effect->StartFrame = -1;
        return;
    }
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_80163C74 = func_800D29D4(&D_801FCCF8, (u_long**)&g_cDb->unk70[0xFFC], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B3398(void) {
    Choco0Data* effect;
    MATRIX* baseMatrix;
    s32 i;
    s32 frame;
    s32 depth;
    s32 radiusScale;
    s32 sinValue;
    s32 cosValue;
    s32 scaledY;
    s32 baseX;
    s32 baseY;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 3) {
        depth = 0;
        radiusScale = (frame << 0xC) / 3;
    } else {
        frame -= 3;
        if (frame >= 0x16) {
            effect->StartFrame = -1;
            return;
        }
        radiusScale = 0x1000;
        depth = (frame << 0xC) / 22;
    }
    SetFarColor(0, 0, 0);
    DpqColor((CVECTOR*)D_801FCD30, depth, &D_801FCD24.color);
    baseMatrix = func_801B0088(&D_801FCD44, 0x2000, 0);
    D_801FCD4C->t[2] = baseMatrix->t[2];
    sinValue = rsin(0x280);
    cosValue = rcos(0x280);
    for (i = 0; i < 5; i++) {
        baseX = baseMatrix->t[0] - 0x6A4;
        D_801FCD4C->t[0] = baseX + ((((D_801FCD10[i].radius * sinValue) >> 12) * radiusScale) >> 12);
        baseY = baseMatrix->t[1] - 0x1194;
        scaledY = ((s32)(D_801FCD10[i].radius * cosValue) >> 0xC) * radiusScale;
        D_801FCD4C->t[1] = baseY + (scaledY >> 0xC);
        SetTransMatrix(D_801FCD4C);
        D_801FCD24.frames = D_801FCD30[D_801FCD10[i].frameIndex];
        D_80163C74 = func_800D4D90(&D_801FCD24, (u_long**)&g_cDb->unk4080[1], 0, D_80163C74);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B3088(void);
void func_801B320C(void);
void func_801B3398(void);
extern s32 D_801FCD50;

void func_801B35F0(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            BattleEffectRegister(func_801B3088);
            D_801FCD50 += 1;
        }
        if (effect->AnimationFrame == 6) {
            BattleEffectRegister(func_801B320C);
            D_801FCD50 += 1;
        }
        if (effect->AnimationFrame == 0x17) {
            BattleEffectRegister(func_801B3398);
            D_801FCD50 += 1;
        }
        if (D_801FCD50 >= 3) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern ModelRenderDesc D_801FCD54;

extern Vahamut0Transform* D_801FCD64;

void func_801B3708(void) {
    Choco0Data* effect;
    s16 nextFrame;
    s32 moveTime;
    s32 progress;
    s32 velocityZ;
    s32 posZ;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    progress = (effect->AnimationFrame << 0xC) / 10;
    moveTime = 0x12FF - func_801B01E0(progress, 0);
    RotMatrixYXZ((SVECTOR*)&effect->Scale, &D_801FCD64->matrix);
    D_801FCD64->matrix.t[0] = (s32)(effect->Pos.vx + ((s32)(effect->u.velocity.vx * moveTime) >> 0xC));
    D_801FCD64->matrix.t[1] = (s32)(effect->Pos.vy + ((s32)(effect->u.velocity.vy * moveTime) >> 0xC));
    velocityZ = effect->u.velocity.vz * moveTime;
    posZ = effect->Pos.vz;
    D_801FCD64->scale.vz = 0x400;
    D_801FCD64->scale.vx = 0x400;
    D_801FCD64->scale.vy = (s32)((0x1000 - progress) * 0x5000) >> 0xC;
    D_801FCD64->matrix.t[2] = (s32)(posZ + ((s32)velocityZ >> 0xC));
    ScaleMatrix(&D_801FCD64->matrix, &D_801FCD64->scale);
    CompMatrix(&D_801FD11C, &D_801FCD64->matrix, &D_801FCD64->matrix);
    SetRotMatrix(&D_801FCD64->matrix);
    SetTransMatrix(&D_801FCD64->matrix);
    D_80163C74 = func_800D29D4(&D_801FCD54, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0xA) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B38D0(void) {
    Choco0Data* effect;
    Choco0Data* dust;
    s32 angle;
    s16 frame;
    s32 speed;
    s32 vertical;
    s32 count;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        count = 0x800;
        count += (count * (u16)effect->AnimationFrame) & 0xFF;
        while (count >= 0x100) {
            count -= 0x100;
            dust = &g_BattleEffectSlots[BattleEffectRegister(func_801B3708)];
            dust->Scale = 0;
            dust->unk16 = 0;
            angle = rand() & 0xFFF;
            dust->unk18 = angle;
            speed = (rand() % 600) + 0x578;
            dust->u.velocity.vx = (speed * rsin(angle)) >> 0xC;
            vertical = -speed * rcos(angle);
            dust->u.velocity.vz = 0;
            dust->Pos.vx = 0;
            dust->Pos.vy = -0x2710;
            dust->Pos.vz = -0x2710;
            dust->u.velocity.vy = vertical >> 0xC;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x23) {
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801FCD6C;
extern SVECTOR D_801FCD7C;

void func_801B3A3C(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 0xA) {
        D_801FCD6C.color = 0;
    } else if (effect->AnimationFrame - 0xA < 0x23) {
        D_801FCD6C.color = ((effect->AnimationFrame - 0xA) << 0xC) / 35;
    } else {
        effect->StartFrame = -1;
        return;
    }
    func_801B0088(&D_801FCD7C, (s32)(func_801B01E0((effect->AnimationFrame << 0xC) / 45, 0) * 0xA000) >> 0x10, 0);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801FCD6C, (u_long**)&g_cDb->unk70[0], 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B3B88(void) {
    Choco0Data* effect;
    s16 scale;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        frame = (frame << 12) / 5;
        D_801FCD84.color = 0x1000 - frame;
    } else if ((frame -= 5) < 5) {
        D_801FCD84.color = 0;
    } else {
        effect->StartFrame = -1;
        return;
    }
    scale = ((s32)-(func_801B01E0((effect->AnimationFrame << 0xC) / 10, -0x2FF) << 0xC) >> 0xC) + 0x1000;
    D_801FCD94.m[0][0] = D_801FCD94.m[1][1] = D_801FCD94.m[2][2] = scale;
    CompMatrix(&D_80153E64, &D_801FCD94, D_801FCDB4);
    SetRotMatrix(D_801FCDB4);
    SetTransMatrix(D_801FCDB4);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801FCD84, (u_long**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B3D14(void) {
    Choco0Data* effect;
    s16 frame;
    s32 rate;
    s32 phase;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        rate = (effect->AnimationFrame << 12) / 65;
        phase = D_801FCDB8 + 4;
        D_801FCDB8 = phase + ((rate * 124) >> 12);
        while (D_801FCDB8 >= 0x100) {
            BattleEffectRegister(func_801B3B88);
            D_801FCDB8 -= 0x100;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x41) {
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801FCDBC;
extern MATRIX D_801FCDCC;
extern SVECTOR D_801FCDEC;

void func_801B3E0C(void) {
    VECTOR normal;
    VECTOR flag;
    Choco0Data* effect;
    s32 frame;
    s32 scale;
    s32 t;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 75) {
        scale = (func_801B01E0((frame << 12) / 75, 0) << 10) >> 12;
    } else if ((frame -= 75) < 8) {
        t = (func_801B01E0((frame << 12) / 8, 0x4FF) * 7 << 10) >> 12;
        scale = t + 0x400;
    } else if ((frame -= 8) < 2) {
        t = func_801B01E0((frame << 12) >> 1, 0x1FF);
        scale = ((t * -0x1A00) >> 12) + 0x2000;
    } else if ((frame -= 2) < 5) {
        scale = 0x600;
    } else {
        effect->StartFrame = -1;
        return;
    }
    D_801FCDCC.m[0][0] = D_801FCDCC.m[1][1] = D_801FCDCC.m[2][2] = scale;
    SetRotMatrix(&D_80153E64);
    SetTransMatrix(&D_80153E64);
    RotTrans(&D_801FCDEC, (VECTOR*)D_801FCDCC.t, (long*)&flag);
    VectorNormal((VECTOR*)D_801FCDCC.t, &normal);
    // The target reloads and stores these fields: original code.
    D_801FCDCC.t[0] = D_801FCDCC.t[0];
    D_801FCDCC.t[1] = D_801FCDCC.t[1];
    D_801FCDCC.t[2] = D_801FCDCC.t[2];
    SetRotMatrix(&D_801FCDCC);
    SetTransMatrix(&D_801FCDCC);
    D_80163C74 = func_800D29D4(&D_801FCDBC, (u_long**)&g_cDb->unk4080[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

POLY_G3* func_801B4018(void) {
    s32 p;
    s32 flag;
    POLY_G3* packet;

    packet = D_80163C74;
    RotTransPers3(&D_801FCDF4[0], &D_801FCDF4[1], &D_801FCDF4[2], &packet->x0, &packet->x1, &packet->x2, &p, &flag);
    packet->tag = 0x06000000;
    PSYZ_TAG_WORD(packet, 0x06000000);
    D_80163C74 = packet + 1;
    return packet;
}

void func_801B4090(void) {
    Choco0Data* effect;
    POLY_G3* packet;
    s32 frame;
    s32 index;
    s32 progress;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 3) {
        progress = (frame << 0xC) / 3;
        D_801FCE0C->scale.vx = (effect->unk1C * progress) >> 0xC;
    } else {
        frame -= 3;
        if (frame < 6) {
            D_801FCE0C->scale.vx = effect->unk1C;
        } else {
            frame -= 6;
            if (frame < 3) {
                progress = (frame << 0xC) / 3;
                D_801FCE0C->scale.vx = (effect->unk1C * (0x1000 - progress)) >> 0xC;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    SetRotMatrix(&D_80153E64);
    SetTransMatrix(&D_80153E64);
    D_801FCE0C->depth = RotTransPers(&effect->Pos, (long*)&D_801FCE0C->sxy, &D_801FCE0C->p, &D_801FCE0C->flag);
    RotMatrixYXZ(&effect->u.velocity, &D_801FCE0C->matrix);
    ReadGeomOffset(&D_801FCE0C->offX, &D_801FCE0C->offY);
    D_801FCE0C->matrix.t[0] = D_801FCE0C->sxy.vx - D_801FCE0C->offX;
    D_801FCE0C->matrix.t[1] = D_801FCE0C->sxy.vy - D_801FCE0C->offY;
    D_801FCE0C->matrix.t[2] = ReadGeomScreen();
    D_801FCE0C->scale.vz = 0x1000;
    D_801FCE0C->scale.vy = 0x1000;
    ScaleMatrix(&D_801FCE0C->matrix, &D_801FCE0C->scale);
    SetRotMatrix(&D_801FCE0C->matrix);
    SetTransMatrix(&D_801FCE0C->matrix);
    packet = func_801B4018();
    *(u32*)&packet->r0 = 0x32808080;
    *(u32*)&packet->r1 = 0x802020;
    *(u32*)&packet->r2 = 0x802020;
    index = D_801FCE0C->depth >> 2;
    if (index > 0) {
        AddPrim(&g_cDb->unk70[index], packet);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->u.velocity.vz = (u16)effect->u.velocity.vz + (u16)effect->unk1E;
    }
}

extern s32 D_801FD104;

void func_801B42F0(void) {
    s32 count;
    s32 velocity;
    s16 frame;
    Choco0Data* effect;
    Choco0Data* particle;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        count = 0x100;
        count += (count * (u16)effect->AnimationFrame) & 0xFF;
        if (count >= 0x100) {
            do {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B4090)];
                frame = effect->AnimationFrame;
                particle->StartFrame = frame;
                particle->Pos.vx = 0;
                particle->Pos.vy = 0x96;
                particle->Pos.vz = -0x2EE;
                particle->u.velocity.vy = 0;
                particle->u.velocity.vx = 0;
                velocity = (rand() & 0x7FF) + 0x400;
                velocity += D_801FD104;
                D_801FD104 = velocity;
                particle->u.velocity.vz = velocity;
                particle->unk1E = (rand() % 32) + 0x20;
                if (rand() & 0x800) {
                    particle->unk1E = -(u16)particle->unk1E;
                }
                count -= 0x100;
                particle->unk1C = (rand() % 2560) + 0x600;
            } while (count >= 0x100);
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0x3F) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B4470(void) {
    Choco0Data* effect;
    s32 frame;
    s32 renderFrame;
    s32 progress;
    s32 distance;
    s16* primaryColor;
    s16* secondaryColor;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 30) {
        progress = (frame << 12) / 30;
        distance = (progress * 0x23B5) >> 12;
    } else {
        frame -= 30;
        if (frame < 40) {
            distance = 0x23B5;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    secondaryColor = &D_801FCE20.color;
    primaryColor = &D_801FCE10.color;
    *primaryColor = *secondaryColor = !(effect->AnimationFrame & 1) << 7;
    SetFarColor(0, 0, 0);
    if (effect->AnimationFrame < 15) {
        RotMatrixYXZ(&D_801FCE68, &D_801FCE70->matrix);
        D_801FCE70->matrix.t[0] = 0;
        D_801FCE70->matrix.t[1] = -50;
        D_801FCE70->matrix.t[2] = -950;
        D_801FCE70->scale.vx = D_801FCE70->scale.vy = 0x900;
        D_801FCE70->scale.vz = (((((distance << 12) / 5103) << 12) / 512) * 0xC00) >> 12;
        ScaleMatrix(&D_801FCE70->matrix, &D_801FCE70->scale);
        CompMatrix(&D_80153E64, &D_801FCE70->matrix, &D_801FCE70->view);
        SetRotMatrix(&D_801FCE70->view);
        SetTransMatrix(&D_801FCE70->view);
        D_80163C74 = func_800D29D4((ModelRenderDesc*)((u8*)primaryColor - 10), g_cDb->unk70, 12, D_80163C74);
    } else {
        RotMatrixYXZ(&D_801FCE60, &D_801FCE70->matrix);
        D_801FCE70->matrix.t[0] = 0;
        D_801FCE70->matrix.t[2] = D_801FCE70->matrix.t[1] = -10000;
        D_801FCE70->scale.vx = D_801FCE70->scale.vy = 0x180;
        D_801FCE70->scale.vz = (distance << 12) / 5103;
        ScaleMatrix(&D_801FCE70->matrix, &D_801FCE70->scale);
        CompMatrix(&D_801FD11C, &D_801FCE70->matrix, &D_801FCE70->view);
        SetRotMatrix(&D_801FCE70->view);
        SetTransMatrix(&D_801FCE70->view);
        D_80163C74 = func_800D29D4((ModelRenderDesc*)((u8*)primaryColor - 10), g_cDb->unk70, 12, D_80163C74);
        renderFrame = effect->AnimationFrame;
        if (renderFrame < 30) {
            RotMatrixYXZ(&D_801FCE60, &D_801FCE70->matrix);
            D_801FCE40.t[2] = 0x27D - distance;
            CompMatrix(&D_801FCE70->matrix, &D_801FCE40, &D_801FCE70->view);
            CompMatrix(&D_801FD11C, &D_801FCE70->view, &D_801FCE70->view);
            SetRotMatrix(&D_801FCE70->view);
            SetTransMatrix(&D_801FCE70->view);
            D_80163C74 = func_800D29D4((ModelRenderDesc*)((u8*)secondaryColor - 10), g_cDb->unk70, 12, D_80163C74);
        } else {
            frame = renderFrame - 30;
            progress = func_801B01E0((frame << 12) / 40, 0x2FF);
            RotMatrixYXZ(&D_801FCE68, &D_801FCE70->view);
            D_801FCE70->scale.vx = D_801FCE70->scale.vy = D_801FCE70->scale.vz = (progress << 5) >> 12;
            ScaleMatrix(&D_801FCE70->view, &D_801FCE70->scale);
            D_801FCE70->rot.vx = D_801FCE60.vx;
            D_801FCE70->rot.vy = D_801FCE60.vy;
            D_801FCE70->rot.vz = 0;
            RotMatrixYXZ(&D_801FCE70->rot, &D_801FCE70->matrix);
            CompMatrix(&D_801FD11C, &D_801FCE70->matrix, &D_801FCE70->matrix);
            D_801FCE70->rot.vx = D_801FCE70->rot.vy = 0;
            D_801FCE70->rot.vz = -distance;
            SetRotMatrix(&D_801FCE70->matrix);
            SetTransMatrix(&D_801FCE70->matrix);
            RotTrans(&D_801FCE70->rot, (VECTOR*)D_801FCE70->view.t, &D_801FCE70->flag);
            SetRotMatrix(&D_801FCE70->view);
            SetTransMatrix(&D_801FCE70->view);
            D_80163C74 = func_800D29D4(&D_801FCE30, g_cDb->unk70, 12, D_80163C74);
        }
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

extern ModelRenderDesc D_801FCE74;
extern SVECTOR D_801FCE84;
extern Vahamut0Transform* D_801FCE8C;

void func_801B493C(void) {
    Choco0Data* effect;
    s32 scale;
    s32 progress;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 5) {
        D_801FCE74.color = 0;
    } else if (effect->AnimationFrame - 5 < 0x19) {
        progress = ((effect->AnimationFrame - 5) << 12) / 25;
        D_801FCE74.color = progress;
    } else {
        effect->StartFrame = -1;
        return;
    }
    progress = (effect->AnimationFrame << 12) / 30;
    scale = (progress * 0x1800) >> 12;
    D_801FCE8C->scale.vz = scale;
    D_801FCE8C->scale.vy = scale;
    D_801FCE8C->scale.vx = scale;
    RotMatrixYXZ(&D_801FCE84, &D_801FCE8C->matrix);
    D_801FCE8C->matrix.t[0] = 0;
    D_801FCE8C->matrix.t[1] = -0xDD0;
    D_801FCE8C->matrix.t[2] = -0xDD0;
    ScaleMatrix(&D_801FCE8C->matrix, &D_801FCE8C->scale);
    CompMatrix(&D_801FD11C, &D_801FCE8C->matrix, &D_801FCE8C->matrix);
    SetRotMatrix(&D_801FCE8C->matrix);
    SetTransMatrix(&D_801FCE8C->matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801FCE74, (u32**)&g_cDb->unk70[0xFF9], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void BattleAddDrawModePrim(u_long* ot, u16 tpage);
extern ModelRenderDesc D_801FCE90;
extern SVECTOR D_801FCEA0;

extern Vahamut0Transform* D_801FCEA8;

void func_801B4AEC(void) {
    Choco0Data* effect;
    s32 scale;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale = (s32)(((effect->AnimationFrame << 0xC) / 40) << 0xD) >> 0xC;
    D_801FCEA8->scale.vz = scale;
    D_801FCEA8->scale.vy = scale;
    D_801FCEA8->scale.vx = scale;
    RotMatrixYXZ(&D_801FCEA0, &D_801FCEA8->matrix);
    D_801FCEA8->matrix.t[0] = 0;
    D_801FCEA8->matrix.t[1] = -0xDD0;
    D_801FCEA8->matrix.t[2] = -0xDD0;
    ScaleMatrix(&D_801FCEA8->matrix, &D_801FCEA8->scale);
    CompMatrix(&D_801FD11C, &D_801FCEA8->matrix, &D_801FCEA8->matrix);
    SetRotMatrix(&D_801FCEA8->matrix);
    SetTransMatrix(&D_801FCEA8->matrix);
    SetFarColor(0, 0, 0);
    BattleAddDrawModePrim(&g_cDb->unk70[0xFFA], 0x20);
    D_80163C74 = func_800D29D4(&D_801FCE90, (u32**)&g_cDb->unk70[0xFFA], 0, D_80163C74);
    BattleAddDrawModePrim(&g_cDb->unk70[0xFFA], 0x40);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x28) {
            effect->StartFrame = -1;
        }
    }
}

extern u8 D_801FCEAC[2][0x10];
extern s32 D_801FCECC;

void func_801B4C74(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    AddPrim(&g_cDb->unk70[0xFFF], PS1_PRIM(D_801FCEAC[D_801FCECC]));
    D_801FCECC ^= 1;
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 0x46) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B4D20(void) {
    Choco0Data* effect;
    s32* table;
    s32* base;
    s32 frame;
    s32 progress;
    s32 scale;
    s32 blend;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 0) {
        table = D_801C1684;
        base = table - 2;
        D_801FCED0.model = base + table[0];
        D_801FCEE0.model = base + table[1];
        D_801FD108 = (s16*)(base + table[3]);
        D_801FD10C = (s16*)(base + table[4]);
    }
    frame = effect->AnimationFrame;
    if (frame < 40) {
        progress = (frame << 12) / 40;
        blend = 0;
        D_801FCF00.t[2] = 0x1000;
        D_801FCF20.t[2] = 0x1000;
        D_801FCF00.t[0] = ((progress * 40) >> 12) - 40;
        D_801FCF00.t[1] = ((progress * -40) >> 12) - 0x100;
        D_801FCF20.t[0] = ((progress * 40) >> 12) - 40;
        D_801FCF20.t[1] = ((progress * -40) >> 12) - 0x100;
        scale = 0x1000;
    } else if ((frame -= 40) < 15) {
        if (frame == 0) {
            D_801FCF00.t[1] = D_801FCF20.t[1] = -0x128;
            D_801FCF00.t[0] = D_801FCF20.t[0] = 0;
            D_801FCF00.t[2] = D_801FCF20.t[2] = 0x1000;
        }
        progress = (frame << 12) / 15;
        scale = ((progress * 0x600) >> 12) + 0x1000;
        blend = func_801B01E0(progress, -0x2F0);
        D_801FCEF0.vx = ((blend * 0x800) >> 12) + 0x400;
        blend = func_801B01E0(progress, -0x2F0);
        D_801FCEF8.vx = ((blend * 0x600) >> 12) + 0x400;
        blend = func_801B01E0(progress, 0x3FF);
    } else {
        effect->StartFrame = -1;
        return;
    }
    D_801FCF40->vx = D_801FCF40->vy = D_801FCF40->vz = scale;
    RotMatrixYXZ(&D_801FCEF0, &D_801FCF00);
    ScaleMatrix(&D_801FCF00, D_801FCF40);
    SetRotMatrix(&D_801FCF00);
    SetTransMatrix(&D_801FCF00);
    D_80163C74 = func_801B1410(&D_801FCED0, (u_long*)&g_cDb->unk70[0xFFF], 0, D_80163C74, (u8*)D_801FD108, blend);
    D_801FCF40->vx = D_801FCF40->vy = D_801FCF40->vz = scale;
    RotMatrixYXZ(&D_801FCEF8, &D_801FCF20);
    ScaleMatrix(&D_801FCF20, D_801FCF40);
    SetRotMatrix(&D_801FCF20);
    SetTransMatrix(&D_801FCF20);
    D_80163C74 = func_801B1410(&D_801FCEE0, (u_long*)&g_cDb->unk70[0xFFF], 0, D_80163C74, (u8*)D_801FD10C, blend);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B5094(void) {
    Choco0Data* effect;
    s16 frame;
    s32 phase;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 0) {
        s32* table = &D_801C168C;
        s32* base = table - 4;
        D_801FCF44.model = &base[*table];
    }
    frame = effect->AnimationFrame;
    phase = frame;
    if (phase < 0xA) {
        if (D_80062D98 == 0) {
            effect->AnimationFrame = frame + 1;
        }
    } else {
        phase -= 0xA;
        if (phase < 5) {
            phase = (phase << 12) / 5;
            D_801FCF54->scale.vx = D_801FCF54->scale.vy = D_801FCF54->scale.vz = (phase * 0x400) >> 0xC;
        } else {
            phase -= 5;
            if (phase >= 5) {
                effect->StartFrame = -1;
                return;
            }
            phase = (phase << 12) / 5;
            D_801FCF54->scale.vx = D_801FCF54->scale.vy = D_801FCF54->scale.vz = ((0x1000 - phase) * 0x400) >> 0xC;
        }
        phase = (effect->AnimationFrame << 12) / 10;
        angle = phase * 3;
        D_801FCF54->rotation.vx = 0;
        D_801FCF54->rotation.vy = 0;
        D_801FCF54->rotation.vz = (u32)angle >> 3;
        RotMatrixYXZ(&D_801FCF54->rotation, &D_801FCF54->matrix);
        D_801FCF54->matrix.t[1] = -0x128;
        D_801FCF54->matrix.t[0] = 0;
        D_801FCF54->matrix.t[2] = 0x1000;
        ScaleMatrix(&D_801FCF54->matrix, &D_801FCF54->scale);
        SetRotMatrix(&D_801FCF54->matrix);
        SetTransMatrix(&D_801FCF54->matrix);
        D_80163C74 = func_800D29D4(&D_801FCF44, (u32**)&g_cDb->unk70[0xFFE], 0, D_80163C74);
        if (D_80062D98 == 0) {
            effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        }
    }
}

extern ModelRenderDesc D_801FCF58;
extern MATRIX D_801FCF68;

void func_801B52A0(void) {
    Choco0Data* effect;
    s16 value;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 0x2D) {
        value = ((s32)(func_801B01E0((effect->AnimationFrame << 0xC) / 45, -0x2F0) * 0x3E0) >> 0xC) + 0x10;
        D_801FCF68.m[2][2] = value;
        D_801FCF68.m[1][1] = value;
        D_801FCF68.m[0][0] = value;
    } else {
        effect->StartFrame = -1;
        return;
    }
    SetRotMatrix(&D_801FCF68);
    SetTransMatrix(&D_801FCF68);
    D_80163C74 = func_800D29D4(&D_801FCF58, (u32**)&g_cDb->unk70[0xFFE], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B53C0(void) {
    s32 row;
    s32 column;
    s32 buffer;
    s32 height;
    s32 radius;
    u16 u0;
    u16 u1;
    VahamutQuad* quad;
    s32 x;

    D_801FD928 = (VahamutHeightTable*)&D_801FD154[500];
    for (row = 0; row < 32; row++) {
        radius = row * 4;
        height = radius + 4;
        if (height >= 128) {
            height = 127;
        }
        for (column = 0; column < 16; column++) {
            quad = &D_801FD928->quads[row][column];
            quad->vertices[0] = &D_801FD928->Vertices[row][column];
            quad->vertices[1] = &D_801FD928->Vertices[row][(column + 1) % 16];
            quad->vertices[2] = &D_801FD928->Vertices[row + 1][column];
            quad->vertices[3] = &D_801FD928->Vertices[row + 1][(column + 1) % 16];
            if (column < 8) {
                u0 = column;
                u1 = column + 1;
            } else {
                u0 = 16 - column;
                u1 = u0 - 1;
            }
            u0 = u0 * 255 / 8;
            u1 = u1 * 255 / 8;
            for (buffer = 0; buffer < 2; buffer++) {
                *(u32*)&quad->packets[buffer].tag = 0x0C000000;
                PSYZ_TAG_WORD(&quad->packets[buffer], 0x0C000000);
                *(u32*)&quad->packets[buffer].r0 = 0x3C808080;
                *(u32*)&quad->packets[buffer].r1 = 0x3C808080;
                *(u32*)&quad->packets[buffer].r2 = 0x3C808080;
                *(u32*)&quad->packets[buffer].r3 = 0x3C808080;
                quad->packets[buffer].u0 = u0;
                quad->packets[buffer].v0 = row * 8;
                quad->packets[buffer].u1 = u1;
                quad->packets[buffer].v1 = row * 8;
                quad->packets[buffer].u2 = u0;
                quad->packets[buffer].v2 = height * 2;
                quad->packets[buffer].u3 = u1;
                quad->packets[buffer].v3 = height * 2;
                quad->packets[buffer].tpage = 0xAE;
                quad->packets[buffer].clut = 0x3FB0;
            }
        }
    }
    for (row = 0; row < 33; row++) {
        radius = 0x1FC0;
        if (row < 32) {
            radius = row << 8;
        }
        for (column = 0; column < 16; column++) {
            x = radius * rsin(column << 8);
            D_801FD928->Vertices[row][column].vy = 0;
            D_801FD928->Vertices[row][column].vx = x >> 12;
            D_801FD928->Vertices[row][column].vz = (-radius * rcos(column << 8)) >> 12;
        }
        D_801FD928->Height[row] = 0;
        D_801FD928->HeightStep[row] = 0;
    }
}

void func_801B563C(void) {
    s32 row;
    s32 column;
    s32 depth;
    s32 drift;
    s16 height;

    for (row = 0; row < 33; row++) {
        D_801FD928->Height[row] += D_801FD928->HeightStep[row];
        if (D_801FD928->Height[row] > 0) {
            D_801FD928->Height[row] = 0;
        }
        for (column = 0; column < 16; column++) {
            D_801FD928->Vertices[row][column].vy = D_801FD928->Height[row] >> 10;
        }
        D_801FD928->HeightStep[row] += 1500;
        drift = func_801B01E0(rsin((row << 5) + 0x400), -0x3C0);
        D_801FD928->HeightStep[row] += (drift * 5000) >> 12;
        height = D_801FD928->Vertices[row][0].vy;
        if (-height < 500) {
            depth = ((height << 12) / 500) + 0x1000;
        } else {
            depth = 0;
        }
        DpqColor(&D_801FCF8C, depth, &D_801FD928->Color[row]);
    }
}

void func_801B57F4(s32 amplitude) {
    s32 i;

    for (i = 0; i < 33; i++) {
        D_801FD928->HeightStep[i] -= (rsin(0x400 + i * 0x20) * amplitude) >> 12;
    }
}

void func_801B5884(void) {
    Choco0Data* effect;
    VahamutQuad* quad;
    POLY_GT4* packet;
    s32 row;
    s32 column;
    s32 scale;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            func_801B53C0();
        }
        if (effect->AnimationFrame == 0) {
            func_801B57F4(160000);
        }
        func_801B563C();
    }
    D_801FCF98->matrix = D_801FD11C;
    scale = ((((effect->AnimationFrame << 12) / 89) * 8192) >> 12) + 4096;
    D_801FCF98->scale.vz = scale;
    D_801FCF98->scale.vy = scale;
    D_801FCF98->scale.vx = scale;
    ScaleMatrix(&D_801FCF98->matrix, &D_801FCF98->scale);
    SetRotMatrix(&D_801FCF98->matrix);
    SetTransMatrix(&D_801FD11C);
    for (row = 0; row < 32; row++) {
        for (column = 0; column < 16; column++) {
            quad = &D_801FD928->quads[row][column];
            packet = &quad->packets[D_801FCF90];
            D_801FCF98->depth = RotAverage4(
                quad->vertices[0], quad->vertices[1], quad->vertices[2], quad->vertices[3], (long*)&packet->x0,
                (long*)&packet->x1, (long*)&packet->x2, (long*)&packet->x3, &D_801FCF98->p, &D_801FCF98->flag);
            if (!(D_801FCF98->flag & 0x60000)) {
                *(u32*)&quad->packets[D_801FCF90].r0 = *(u32*)&quad->packets[D_801FCF90].r1 =
                    *(u32*)&D_801FD928->Color[row];
                *(u32*)&quad->packets[D_801FCF90].r2 = *(u32*)&quad->packets[D_801FCF90].r3 =
                    *(u32*)&D_801FD928->Color[row + 1];
                AddPrim(&g_cDb->unk70[D_801FCF98->depth >> 2], &quad->packets[D_801FCF90]);
            }
        }
    }
    D_801FCF90 ^= 1;
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 89) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B5B90(void) {
    Choco0Data* effect;
    s32 frame;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        D_801FCF9C.color = 0;
    } else {
        frame -= 5;
        if (frame < 0xA) {
            scale = (frame << 0xC) / 10;
            D_801FCF9C.color = scale;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    scale = (effect->AnimationFrame << 12) / 15;
    func_801B0088(&D_801FCFAC, (s16)scale, 0);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801FCF9C, (u32**)&g_cDb->unk4080[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern MATRIX D_801B0040;
extern ModelRenderDesc D_801FCFB4;
extern VECTOR* D_801FCFC4;

void func_801B5CC8(void) {
    MATRIX matrix;
    Choco0Data* effect;
    s16 frame;
    u32 scale;

    matrix = D_801B0040;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 0) {
        s32* table = D_801B7A40;
        s32* base = table - 1;
        D_801FCFB4.model = &base[*table];
    }
    frame = effect->AnimationFrame;
    if (frame < 0x59) {
        scale = (u32)(func_801B01E0((frame << 0xC) / 89, -0x280) << 0xD) >> 0xC;
        matrix.m[2][2] = scale;
        matrix.m[1][1] = scale;
        matrix.m[0][0] = scale;
    } else {
        effect->StartFrame = -1;
        return;
    }
    CompMatrix(&D_801FD11C, &matrix, (MATRIX*)((u8*)D_801FCFC4 + 0x10));
    SetRotMatrix((MATRIX*)((u8*)D_801FCFC4 + 0x10));
    SetTransMatrix((MATRIX*)((u8*)D_801FCFC4 + 0x10));
    D_80163C74 = func_800D29D4(&D_801FCFB4, (u_long**)&g_cDb->unk70[0], 0xC, D_80163C74);
    D_801FCFC4->vz = 0xF00;
    D_801FCFC4->vy = 0xF00;
    D_801FCFC4->vx = 0xF00;
    ScaleMatrix((MATRIX*)((u8*)D_801FCFC4 + 0x10), D_801FCFC4);
    SetRotMatrix((MATRIX*)((u8*)D_801FCFC4 + 0x10));
    D_80163C74 = func_800D29D4(&D_801FCFB4, (u_long**)&g_cDb->unk70[0], 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern s32 D_801B7A44;
extern ModelRenderDesc D_801FCFC8;
extern VECTOR* D_801FCFD8;

void func_801B5EC4(void) {
    Choco0Data* effect;
    s16 frame;
    s32 product;
    s32 scale;
    s32* table;
    s32 count;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_801FCFC8.model == NULL) {
        table = &D_801B7A44;
        count = *table;
        table = table - 2;
        D_801FCFC8.model = (void*)(table + count);
    }
    frame = effect->AnimationFrame;
    if (frame < 0xA) {
        D_801FCFC8.color = 0;
    } else if (frame - 0xA < 5) {
        D_801FCFC8.color = ((frame - 0xA) << 0xC) / 5;
    } else {
        effect->StartFrame = -1;
        return;
    }
    RotMatrixYXZ(&effect->u.velocity, (MATRIX*)((u8*)D_801FCFD8 + 0x10));
    ((MATRIX*)((u8*)D_801FCFD8 + 0x10))->t[0] = effect->Pos.vx;
    ((MATRIX*)((u8*)D_801FCFD8 + 0x10))->t[1] = effect->Pos.vy;
    ((MATRIX*)((u8*)D_801FCFD8 + 0x10))->t[2] = effect->Pos.vz;
    product = effect->unk1C * func_801B01E0((effect->AnimationFrame << 0xC) / 15, -0x280);
    D_801FCFD8->vy = 0x1000;
    scale = product >> 0xC;
    D_801FCFD8->vz = scale;
    D_801FCFD8->vx = scale;
    ScaleMatrix((MATRIX*)((u8*)D_801FCFD8 + 0x10), D_801FCFD8);
    CompMatrix(&D_801FD11C, (MATRIX*)((u8*)D_801FCFD8 + 0x10), (MATRIX*)((u8*)D_801FCFD8 + 0x10));
    SetRotMatrix((MATRIX*)((u8*)D_801FCFD8 + 0x10));
    SetTransMatrix((MATRIX*)((u8*)D_801FCFD8 + 0x10));
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801FCFC8, (u_long**)&g_cDb->unk70[0], 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B60CC(void) {
    Choco0Data* slot;
    Choco0Data* cursorSlot;
    s32 i;
    s32 scale;

    cursorSlot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        scale = 0x6000;
        for (i = 0; i < 5; i++) {
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B5EC4)];
            slot->Pos.vx = slot->Pos.vz = 0;
            slot->Pos.vy = i * -2000 - 5000;
            slot->u.velocity.vx = slot->u.velocity.vz = 0;
            slot->u.velocity.vy = rand() & 0xFFF;
            slot->unk1C = scale + 0x1000;
            scale >>= 1;
        }
        cursorSlot->StartFrame = -1;
    }
}

void func_801B619C(Choco0Data* effect) {
    s32 frame;
    s32 scale;
    s32* table;
    s32* base;

    if (D_801FCFDC.model == NULL) {
        table = &D_801B7A48;
        base = table - 3;
        D_801FCFDC.model = &base[*table];
    }
    frame = effect->AnimationFrame;
    if (frame < 10) {
        D_801FCFDC.color = 0;
    } else if (frame - 10 < 5) {
        D_801FCFDC.color = ((frame - 10) << 0xC) / 5;
    } else {
        effect->StartFrame = -1;
        return;
    }
    RotMatrixYXZ(&effect->u.velocity, D_801FD00C);
    D_801FD00C->t[2] = 0;
    D_801FD00C->t[1] = 0;
    D_801FD00C->t[0] = 0;
    CompMatrix(&D_801FD11C, D_801FD00C, D_801FD00C);
    scale = (effect->AnimationFrame << 0xC) / 15;
    D_801FCFEC.m[0][0] = D_801FCFEC.m[1][1] = 0x1000;
    D_801FCFEC.m[2][2] = scale;
    D_801FCFEC.t[2] = effect->Pos.vz + 0x7D0;
    CompMatrix(D_801FD00C, &D_801FCFEC, D_801FD00C);
    SetRotMatrix(D_801FD00C);
    SetTransMatrix(D_801FD00C);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801FCFDC, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (s16)((u16)effect->AnimationFrame + 1);
        effect->Pos.vz = (s16)((u16)effect->Pos.vz + (u16)effect->Pos.vx);
    }
}

void func_801B619C(Choco0Data* effect);

void func_801B6384(void) {
    Choco0Data* effect;
    Choco0Data* dust;
    s16 frame;
    s32 spawnAccum;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        spawnAccum = ((s32)-(((frame << 0xC) / 30) << 0xB) >> 0xC) + 0xA00;
        spawnAccum += (spawnAccum * frame) & 0xFF;
        if (spawnAccum >= 0x100) {
            do {
                spawnAccum -= 0x100;
                dust = PS1_NULL_SLOT(func_801B24C8(func_801B619C));
                dust->u.velocity.vx = (s16)(-rand() & 0x3FF);
                dust->u.velocity.vy = (s16)(rand() & 0xFFF);
                dust->u.velocity.vz = 0;
                dust->Pos.vz = 0;
                dust->Pos.vx = (s16)((rand() % 200) + 0x320);
            } while (spawnAccum >= 0x100);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B64D8(Choco0Data* effect) {
    u16* frameSlot = &D_801FD018;
    s16 nextFrame;

    func_801B0088(&effect->Pos, effect->unk1C, 0);
    *frameSlot = effect->AnimationFrame;
    D_80163C74 = func_801B2610((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= D_801F0650[0]) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B6584(void) {
    Choco0Data* effect;
    Choco0Data* particle;
    s32 progress;
    s16 frame;
    s16 nextFrame;
    s32 budget;
    s32 speed;
    s32 angle;
    s32 offset;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        progress = (frame << 0xC) / 30;
        budget = (-(progress << 11) >> 12) + 0xA00;
        budget += (budget * frame) & 0xFF;
        speed = (s32)(progress * 0x2710) >> 0xC;
        if (budget >= 0x100) {
            do {
                budget -= 0x100;
                particle = PS1_NULL_SLOT(func_801B24C8(func_801B64D8));
                angle = rand() & 0xFFF;
                offset = speed * rsin(angle);
                particle->Pos.vy = 0;
                particle->Pos.vx = (s16)(offset >> 0xC);
                particle->Pos.vz = (s16)((s32)(speed * rcos(angle)) >> 0xC);
                particle->unk1C = (s16)((rand() % 1536) + 0x1000);
            } while (budget >= 0x100);
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

extern s32 D_801B7A4C;
extern ModelRenderDesc D_801FD01C;
extern ModelRenderDesc D_801FD02C;
extern s16 D_801FD03C;
extern s32 D_801FD050[3]; // the t of the MATRIX at 0x801FD03C; the next MATRIX starts at 0x801FD05C
extern MATRIX D_801FD05C;
extern s32 D_801FD07C;

void func_801B6718(void) {
    Choco0Data* slot;
    MATRIX* matrix;
    s16 frame;
    s32* table;
    s32 count;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_801FD01C.model == NULL) {
        table = &D_801B7A4C;
        count = *table;
        table = table - 4;
        D_801FD01C.model = (void*)(table + count);
        slot->Pos.vz = 0;
        slot->Pos.vy = 0;
        slot->Pos.vx = 0;
    }
    frame = slot->AnimationFrame;
    if (frame < 0) {
        D_801FD03C = 0x7000;
    } else if (frame < 0xF) {
        D_801FD03C = ((s32)-(((frame << 0xC) / 15) * 0x7000) >> 0xC) + 0x7000;
    } else {
        slot->StartFrame = -1;
        return;
    }
    SetRotMatrix(&D_801FD11C);
    SetTransMatrix(&D_801FD11C);
    RotTrans(&slot->Pos, (VECTOR*)D_801FD050, D_801FD07C + 0x28);
    matrix = (MATRIX*)((u8*)D_801FD050 - 0x14);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_80163C74 = func_800D29D4(&D_801FD01C, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    SetRotMatrix(&D_801FD05C);
    D_80163C74 = func_800D29D4(&D_801FD02C, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

extern VahamutViewTransform* D_801FD080;

void func_801B68E4(s32 arg0) {
    s32 angle;
    u32 yaw;

    if (arg0 < 0x2D) {
        yaw = (u32)func_801B01E0((arg0 << 0xC) / 45, -0x1FF) >> 2;
        D_801FD080->rot.vx = 0;
        D_801FD080->rot.vy = (s16)yaw;
        D_801FD080->rot.vz = 0;
    } else {
        arg0 -= 0x2D;
        if (arg0 < 0x2D) {
            angle = func_801B01E0((arg0 << 0xC) / 45, 0x2FF);
            D_801FD080->rot.vy = ((s32)(angle << 0xA) >> 0xC) + 0x400;
            D_801FD080->rot.vx = 0;
            D_801FD080->rot.vz = (s16)((u32)angle >> 3);
        } else {
            arg0 -= 0x2D;
            if (arg0 < 0x2D) {
                angle = func_801B01E0((arg0 << 0xC) / 45, -0x3FF);
                D_801FD080->rot.vx = (s16)((u32)(angle * 3) >> 3);
                D_801FD080->rot.vy = ((s32)(angle << 0xA) >> 0xC) + 0x800;
                D_801FD080->rot.vz = (s16)(((s32)-(angle * 0x300) >> 0xC) + 0x200);
            } else {
                arg0 -= 0x2D;
                angle = func_801B01E0((arg0 << 0xC) / 45, 0x2FF);
                D_801FD080->rot.vx = ((s32)-(angle * 0x600) >> 0xC) + 0x600;
                D_801FD080->rot.vy = ((s32)(angle << 0xA) >> 0xC) + 0xC00;
                D_801FD080->rot.vz = (s16)(((s32)(angle << 8) >> 0xC) - 0x100);
            }
        }
    }
    D_801FD080->rot.vz = 0;
    D_801FD080->rot.vx = 0;
    RotMatrixYXZ(&D_801FD080->rot, &D_801FD080->matrix);
    D_801FD080->matrix.t[2] = 0;
    D_801FD080->matrix.t[1] = 0;
    D_801FD080->matrix.t[0] = 0;
    CompMatrix(&D_801FD080->matrix, &D_801FD11C, &D_801FD11C);
}

void func_801B6AE0(void) {
    Choco0Data* effect;
    Choco0Data* particle;
    VahamutResourceEvent* event;
    s32 frame;
    s32 i;
    u_long* imageOffsets;
    u_long* imageBase;
    u_long* imageData;
    u_long* tim;
    u_long timOffset;
    BattleModel* model;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &D_801FC8C0, &D_801FD11C);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 5) {
            // Wait for the next phase.
        } else if ((frame -= 5) < 30) {
            if (frame == 0) {
                event = (VahamutResourceEvent*)BattleEventQueuePush(7);
                event->resourceId = 7;
                event->data = D_801B7A3C;
            }
            if (frame == 28) {
                func_800C610C();
                imageOffsets = (u_long*)D_801B7A40;
                imageBase = imageOffsets - 1;
                imageData = imageOffsets + 1;
                BattleEnqueueLoadImage((RECT*)&imageBase[imageOffsets[0]], &imageData[imageOffsets[0]]);
                BattleEnqueueLoadImage((RECT*)&imageBase[imageOffsets[1]], &imageData[imageOffsets[1]]);
                BattleEnqueueLoadImage((RECT*)&imageBase[D_801B7A48], &imageData[D_801B7A48]);
            }
            if (frame == 0) {
                func_800D5138(25);
            }
            if (frame == 29) {
                D_800F8380 |= 7;
                for (i = 4, model = &g_BattleModels[4]; i < 10; i++, model++) {
                    D_801FD110[i] = model->specialFlags;
                    model->specialFlags |= 2;
                }
            }
            if (frame == 0) {
                BattleAkaoCommand(0x22, 0x40, 0x2A2, 0x2A3, 0x2A4);
            }
        } else if ((frame -= 30) < 20) {
            if (frame == 5) {
                BattleFixedPointRampReconfigure(15);
            }
            if (frame == 0) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B2888)];
                particle->Pos.vx = particle->Pos.vy = particle->Pos.vz = 0;
                particle->u.velocity.vx = particle->u.velocity.vy = particle->u.velocity.vz = 0;
                BattleEffectRegister(func_801B2AE8);
                BattleEffectRegister(func_801B2C9C);
            }
        } else if ((frame -= 20) < 180) {
            func_801B68E4(frame);
        } else if ((frame -= 180) < 30) {
            if (frame == 0) {
                BattleEffectRegister(func_801B35F0);
            }
            if (frame == 5) {
                BattleAkaoCommand(0x22, 0x40, 0x2A5, 0x2A6, 0x2A7);
            }
        } else if ((frame -= 30) < 15) {
            // Wait for the next phase.
        } else if ((frame -= 15) < 10) {
            // Wait for the next phase.
        } else if ((frame -= 10) < 15) {
            // Wait for the next phase.
        } else if ((frame -= 15) < 20) {
            // Wait for the next phase.
        } else if ((frame -= 20) < 20) {
            // Wait for the next phase.
        } else if ((frame -= 20) < 20) {
            // Wait for the next phase.
        } else if ((frame -= 20) < 30) {
            // Wait for the next phase.
        } else if ((frame -= 30) < 30) {
            if (frame == 0) {
                BattleEffectRegister(func_801B38D0);
                BattleEffectRegister(func_801B3A3C);
            }
        } else if ((frame -= 30) < 15) {
            // Wait for the next phase.
        } else if ((frame -= 15) < 90) {
            if (frame == 0) {
                BattleEffectRegister(func_801B3D14);
                BattleEffectRegister(func_801B3E0C);
                BattleEffectRegister(func_801B42F0);
            }
            if (frame == 75) {
                BattleEffectRegister(func_801B4470);
            }
            if (frame == 0) {
                BattleAkaoCommand(0x22, 0x40, 0x2A8, 0x2A9, 0x2AA);
            }
        } else if ((frame -= 90) < 55) {
            if (frame == 15) {
                BattleEffectRegister(func_801B493C);
                BattleEffectRegister(func_801B4AEC);
            }
            if (frame == 35) {
                event = (VahamutResourceEvent*)BattleEventQueuePush(7);
                event->resourceId = 8;
                event->data = D_801C167C;
            }
            if (frame == 46) {
                func_800D5138(6);
            }
            if (frame == 52) {
                func_800C610C();
                BattleSetLoadTimToVram((u_long*)(D_801C1680 - 1 + D_801C1680[0]), 0, 0, 0);
            }
        } else if ((frame -= 55) < 70) {
            if (frame == 0) {
                event = (VahamutResourceEvent*)BattleEventQueuePush(7);
                event->resourceId = 9;
                event->data = D_801B7A3C;
                BattleFixedPointRampReconfigure(6);
                BattleEffectRegister(func_801B4D20);
                BattleEffectRegister(func_801B4C74);
                BattleEffectRegister(func_801B5094);
            }
            if (frame == 25) {
                BattleEffectRegister(func_801B52A0);
            }
            if (frame == 55) {
                func_800C610C();
                BattleSetLoadTimToVram((u_long*)(D_801B7A40 - 1 + D_801B7A40[0]), 0, 0, 0);
            }
            if (frame == 57) {
                event = (VahamutResourceEvent*)BattleEventQueuePush(7);
                event->resourceId = 10;
                event->data = D_801B7A3C;
            }
            if (frame == 10) {
                BattleAkaoCommand(0x22, 0x40, 0x2AB, 0x2AC, 0x2AD);
            }
        } else if ((frame -= 70) < 10) {
            if (frame == 0) {
                D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
                D_800F5B74 = 0;
                D_800F8380 &= 0xF8;
                BattleFixedPointRampUpdateInit(0x1000, 10);
                for (i = 4; i < 10; i++) {
                    g_BattleModels[i].specialFlags = D_801FD110[i];
                }
                if (frame == 0) {
                    func_800C610C();
                    BattleSetLoadTimToVram((u_long*)(D_801B7A50 - 5 + D_801B7A50[0]), 0, 0, 0);
                }
            }
            if (frame == 9) {
                D_800F8380 |= 7;
            }
        } else if ((frame -= 10) < 90) {
            if (frame == 0) {
                tim = (u_long*)D_801B7A50;
                timOffset = tim[0];
                tim -= 5;
                D_801FD154 = (Choco0Data*)(timOffset + tim);
                func_801B24A4();
                BattleEffectRegister(func_801B6718);
                BattleEffectRegister(func_801B6584);
                BattleEffectRegister(func_801B251C);
            }
            if (frame == 1) {
                BattleEffectRegister(func_801B5B90);
                BattleEffectRegister(func_801B5CC8);
                BattleEffectRegister(func_801B5884);
                BattleEffectRegister(func_801B60CC);
                BattleEffectRegister(func_801B6384);
            }
            if (frame == 60) {
                func_800D5138(15);
            }
            if (frame == 0) {
                BattleAkaoCommand(0x22, 0x40, 0x2AE, 0x2AF, 0x2B0);
            }
        } else {
            BattleFixedPointRampReconfigure(15);
            D_800F5B74 = 0;
            D_800F8380 &= 0xF8;
            for (i = 0; i < 10; i++) {
                if ((D_801FD13C >> i) & 1) {
                    func_800D5774(i);
                }
            }
            D_800F8380 = 0;
            effect->StartFrame = -1;
        }

        effect->AnimationFrame++;
    }
}

void func_801B7320(void) {
    Choco0Data* effect;
    BattleModel* model;
    VahamutCameraEvent* event;
    s32 frame;
    s32 phaseFrame;
    s32 progress;
    s32 pulse;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = &g_BattleModels[3];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame >= 264) {
            frame -= 264;
            if (frame < 25) {
                if (frame == 0) {
                    event = (VahamutCameraEvent*)BattleEventQueuePush(1);
                    ApplyMatrixSV(&D_801FC8C0, &D_801FD088, &D_801FD090->rot);
                    event->Pos.vx = D_801FD090->rot.vx + D_801FC8C0.t[0];
                    event->Pos.vy = D_801FD090->rot.vy + D_801FC8C0.t[1];
                    event->Pos.vz = D_801FD090->rot.vz + D_801FC8C0.t[2];
                    event->Angle = D_801FC8B8.vy;
                    model->scale = 0x10;
                }
                D_801FD090->rot.vy = 0x1000;
                D_801FD090->rot.vz = 0;
                D_801FD090->rot.vx = 0;
                if (frame >= 2) {
                    RotMatrixYXZ(&D_801FD090->rot, &D_801FD090->matrix);
                    D_801FD090->rot.vx = 40;
                    D_801FD090->rot.vy = -200;
                    D_801FD090->rot.vz = -360;
                    ApplyMatrixSV(&D_801FD090->matrix, &D_801FD090->rot, &D_801FD090->rot);
                    D_801FD088.vx += D_801FD090->rot.vx;
                    D_801FD088.vy += D_801FD090->rot.vy;
                    D_801FD088.vz += D_801FD090->rot.vz;
                }
                progress = (frame << 12) / 25;
                model->scale = ((progress * 0x1F0) >> 12) + 0x10;
            } else {
                frame -= 25;
                if (frame < 55) {
                    if (frame == 0) {
                        model->scale = 0x200;
                    }
                    phaseFrame = frame;
                    if (frame < 15) {
                        func_801B01E0((frame << 12) / 15, -0x1FF);
                    } else {
                        frame -= 15;
                        if (frame < 20) {
                            progress = (frame << 12) / 20;
                            model->rootRot.vy = D_801FC8B8.vy + ((-(progress * 0x800)) >> 12);
                        } else {
                            frame -= 20;
                            func_801B01E0((frame << 12) / 20, 0x1FF);
                            model->rootRot.vy = D_801FC8B8.vy - 0x800;
                        }
                    }
                    D_801FD090->rot.vz = 0;
                    D_801FD090->rot.vx = 0;
                    D_801FD090->rot.vy = model->rootRot.vy - D_801FC8B8.vy;
                    RotMatrixYXZ(&D_801FD090->rot, &D_801FD090->matrix);
                    D_801FD090->rot.vx = 40;
                    D_801FD090->rot.vy = -200;
                    D_801FD090->rot.vz = -360;
                    ApplyMatrixSV(&D_801FD090->matrix, &D_801FD090->rot, &D_801FD090->rot);
                    progress = 0x1000 - func_801B01E0((phaseFrame << 12) / 55, 0x2C0);
                    D_801FD088.vx += (D_801FD090->rot.vx * progress) >> 12;
                    D_801FD088.vy += (D_801FD090->rot.vy * progress) >> 12;
                    D_801FD088.vz += (D_801FD090->rot.vz * progress) >> 12;
                } else {
                    frame -= 55;
                    if (frame < 50) {
                        if (frame == 0) {
                            D_801FD088.vy = -0x2616;
                            D_801FD088.vz = -0x2904;
                            D_801FD088.vx = 0;
                            model->scale = 0x1000;
                        }
                    } else {
                        frame -= 50;
                        if (frame < 120) {
                            if (frame == 0) {
                                model->colorR = 0xFF;
                                model->colorG = 0xFF;
                                model->colorB = 0xFF;
                                model->scale = 0x200;
                            }
                            pulse = rsin((frame << 12) / 8) + 0x1000;
                            model->blendAlpha = (u32)(pulse + ((u32)pulse >> 31)) >> 3;
                            if (frame == 45) {
                                model->scale = 0x1000;
                            }
                        } else {
                            frame -= 120;
                            if (frame < 15) {
                                if (frame == 0) {
                                    model->blendAlpha = 0;
                                }
                            } else {
                                frame -= 15;
                                if (frame < 35) {
                                    if (frame == 0) {
                                        D_801FD088.vy = -0x2742;
                                        D_801FD088.vz = -0x299A;
                                        model->rootRot.vx = 0x180;
                                        D_801FD088.vx = 0;
                                        model->scale = 0x200;
                                    }
                                    if (frame == 34) {
                                        BattleEventQueuePush(2);
                                        effect->StartFrame = -1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        ApplyMatrixSV(&D_801FC8C0, &D_801FD088, &D_801FD090->rot);
        model->rootTrans.vx = D_801FD090->rot.vx + D_801FC8C0.t[0];
        model->rootTrans.vy = D_801FD090->rot.vy + D_801FC8C0.t[1];
        model->rootTrans.vz = D_801FD090->rot.vz + D_801FC8C0.t[2];
        effect->AnimationFrame++;
    }
}

void func_801B7320(void);
extern s16 D_801FC904;

void func_801B7920(s32 targetMask, s32 callbackArg) {
    SVECTOR center;

    BattleSetLoadTimToVram(D_801B7A3C, 0, 0, 0);
    D_801FD13C = targetMask;
    BattleEntityGetCenter(targetMask, &center);
    if (center.vz < g_BattleModels[callbackArg].rootTrans.vz) {
        D_801FC8B8.vy = 0x800;
    }
    RotMatrixYXZ(&D_801FC8B8, &D_801FC8C0);
    D_801FC8C0.t[2] = (s32)center.vz;
    BattleEffectRegister(func_801B6AE0);
    BattleEffectRegister(func_801B7320);
    rand();
    func_801B13AC(&D_801FC904, &D_801FC8C0, callbackArg);
    D_800F8380 |= 8;
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/vahamut0", D_801B0040);
