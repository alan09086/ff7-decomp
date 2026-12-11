//! PSYQ=3.5 CC1=2.6.3

// Preserve both reads of the pause flag.
#define FF7_PAUSE_FLAG_VOLATILE
#include "common.h"

#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include "choco0.h"
#include <libc.h>
#include <psxsdk/inline_o.h>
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
typedef struct {
    SVECTOR source;
    SVECTOR target;
    void (*callback)(SVECTOR* vertex, s32 unk04, s32 arg2);
    u8 unk14[4];
} SivaVectorSlot;
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    union {
        SVECTOR velocity;
        struct {
            s16 unk0C;
            s16 Angle;
        } stars;
    } u;
    MATRIX* SceneMatrix;
    s16 scale;
    s16 unk1A;
    s32 unk1C;
} SivaEffectData;
typedef struct {
    s32 unk00[2];
    VECTOR scale;
    MATRIX matrix;
    MATRIX secondaryMatrix;
} SivaRenderData;
typedef struct {
    SVECTOR position;
    MATRIX matrix;
} SivaPositionMatrix;
typedef struct {
    s16 unk00;
    s16 unk02;
    s16 x;
    s16 y;
    s16 z;
    s16 unk0A;
} SivaDustParticle;
typedef struct {
    SVECTOR position;
    SVECTOR velocity;
    SVECTOR rotation;
    SVECTOR angularVelocity;
} SivaFragment;
typedef struct {
    s16 vertex[3];
    u16 tpage;
    u32 color;
    u32 uv0Clut;
    u16 uv1;
    u16 uv2;
} SivaTriangle;
typedef struct {
    s16 vertex[4];
    u32 color;
    u32 uv0Clut;
    u16 uv1;
    u16 uv2;
    u16 uv3;
    u16 tpage;
} SivaQuad;
typedef struct {
    VECTOR firstEdge;
    VECTOR secondEdge;
    VECTOR normal;
} SivaFragmentWork;
typedef struct {
    SVECTOR vertices[3];
    s32 unk18[2];
    SVECTOR center;
} SivaTriangleWork;
typedef struct {
    s16 type;
    s16 unk02;
    SVECTOR position;
    s16 vectorX;
    s16 vectorY;
    s16 vectorZ;
    s16 unk12;
} SivaVectorCommand;
typedef struct {
    s16 targetMask;
    s16 unk02;
    SVECTOR position;
    SVECTOR velocity;
} SivaVectorTarget;
typedef union {
    Gpu gpu;
    SivaVectorCommand* commands;
} SivaVectorBuffer;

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
} SivaCameraPath; // size:0x2C
extern SivaCameraPath D_801F0394;
extern SivaCameraPath D_801F03C0;
extern SivaCameraPath* D_801F03EC;
extern SivaCameraPath* D_801F03F0;
extern s16 D_80162084;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;

extern SivaTriangleWork* D_801F0208;
extern SivaFragment D_801F92B8[];
extern SivaFragmentWork* D_801F0330;
extern MATRIX D_801F45B8[];
extern s32 D_801F035C;
extern SVECTOR D_801F0360;
extern SivaPositionMatrix* D_801F0368;
extern MATRIX D_801F0BF4[];
extern s32 D_801F0308;
extern SivaPositionMatrix* D_801F030C;
extern MATRIX D_801F03F4[];
extern Choco0Data g_BattleEffectSlots[];
extern EffectModel D_801D9E98;
extern MATRIX D_801F0040;
extern MATRIX D_801F1374;
extern MATRIX D_801546EC;
extern MATRIX* D_801F0374;
extern SVECTOR D_801F036C;
extern Gpu D_801F2674;
void BattleComputeRelativeMatrix(MATRIX* view, MATRIX* bone, MATRIX* matrix);
extern s16 D_801F13A0[2];
extern s16 D_801F13B4[2];
extern SivaVectorSlot D_801F13B8[];
typedef void (*SivaParticleCallback)(SivaDustParticle* particle);
extern SivaParticleCallback D_801F3DE8[500];
extern SivaDustParticle D_801F2678[];
extern SVECTOR D_801F0018;
extern MATRIX D_801F0020;
extern s16 D_801F0060[];
extern s16 D_801F0134[];
extern s32 D_801F1394;
extern u_long D_801B4B1C[];
extern u8 D_800F8380;
extern s16 D_80151A50[];
void func_801B49CC(s32 targetMask, s32 callbackArg);
void func_801B02C4(void);
extern s32* D_801F0008[4];
extern SVECTOR D_801F0310[4];
extern MATRIX D_801F0B74[4];
extern s32 D_801F02E4;
extern ModelRenderDesc D_801F02F4;
extern SivaRenderData* D_801F0304;
extern ModelRenderDesc D_801F0338;
extern SivaRenderData* D_801F0348;
void* func_801B1364(ModelRenderDesc* model, u_long** orderingTable, s32 depthShift, void* primitive);
void* func_801B1760(ModelRenderDesc* model, u_long** orderingTable, s32 depthShift, void* primitive, MATRIX* matrices);
void BattleMatrixFromDirection(SVECTOR* direction, MATRIX* matrix);
s32 func_801B3644(s32* model, s32 fragmentIndex);
void func_801B3B10(void);
void func_801B249C(void);
void func_801B47B4(void);
void func_801B440C(void);
void func_801B2658(void);
void func_801B3408(void);
void func_801B40F0(void);
void BattleFixedPointRampUpdateInit(s32 value, s32 duration);

EffectModel* func_801B0054(s32 targetMask, s32 callbackArg) {
    func_801B49CC(targetMask, callbackArg);
    return &D_801D9E98;
}

MATRIX* func_801B007C(SVECTOR* pos, s32 scale, s32 depthBias) {
    VECTOR normal;
    s32 flag;

    D_801F0040.m[0][0] = D_801F0040.m[1][1] = D_801F0040.m[2][2] = scale;
    SetRotMatrix(&D_801F1374);
    SetTransMatrix(&D_801F1374);
    RotTrans(pos, (VECTOR*)D_801F0040.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)D_801F0040.t, &normal);
        D_801F0040.t[0] = ((depthBias * normal.vx) >> 12) + D_801F0040.t[0];
        D_801F0040.t[1] = ((depthBias * normal.vy) >> 12) + D_801F0040.t[1];
        D_801F0040.t[2] = ((depthBias * normal.vz) >> 12) + D_801F0040.t[2];
    }
    SetRotMatrix(&D_801F0040);
    SetTransMatrix(&D_801F0040);
    return &D_801F0040;
}

static s32 func_801B0198(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801F13A0[-word - 1];
    }
    return word;
}

static s32 func_801B01D4(s32 value, s32 curve) {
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

void func_801B02C4(void) {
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
    effect = (Choco0Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    delta = (SVECTOR*)0x1F800000;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801F0394.ActorIndex = -1;
            D_801F03C0.ActorIndex = -1;
            D_801F0394.FramesLeft = 0;
            D_801F03C0.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801F0394.FramesLeft == 0 || D_801F03C0.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801F03EC = &D_801F0394;
                D_801F03F0 = &D_801F03C0;
            } else {
                D_801F03EC = &D_801F03C0;
                D_801F03F0 = &D_801F0394;
            }
            D_801F03EC->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801F03EC->Opcode) {
            case CAM_OP_SET_POS:
                D_801F03EC->Pos.vx = *effect->u.camera.Script++;
                D_801F03EC->Pos.vy = *effect->u.camera.Script++;
                D_801F03EC->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801F03EC->FramesLeft = func_801B0198(&effect->u.camera.Script);
                D_801F03EC->Step.vx = (*effect->u.camera.Script++ - D_801F03EC->Pos.vx) / D_801F03EC->FramesLeft;
                D_801F03EC->Step.vy = (*effect->u.camera.Script++ - D_801F03EC->Pos.vy) / D_801F03EC->FramesLeft;
                D_801F03EC->Step.vz = (*effect->u.camera.Script++ - D_801F03EC->Pos.vz) / D_801F03EC->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801F03F0->Pos.vx - D_801F03EC->Pos.vx;
                delta->vy = D_801F03F0->Pos.vy - D_801F03EC->Pos.vy;
                delta->vz = D_801F03F0->Pos.vz - D_801F03EC->Pos.vz;
                D_801F03EC->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801F03EC->StartPos = D_801F03EC->Pos;
                D_801F03EC->FramesLeft = func_801B0198(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801F03EC->Step.vx = (delta->vx - D_801F03EC->Pos.vx) / D_801F03EC->FramesLeft;
                D_801F03EC->Step.vy = (delta->vy - D_801F03EC->Pos.vy) / D_801F03EC->FramesLeft;
                D_801F03EC->Step.vz = (delta->vz - D_801F03EC->Pos.vz) / D_801F03EC->FramesLeft;
                if (D_801F03F0->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801F03F0->Pos.vx + D_801F03F0->Step.vx * D_801F03F0->FramesLeft;
                    otherEnd->vy = D_801F03F0->Pos.vy + D_801F03F0->Step.vy * D_801F03F0->FramesLeft;
                    otherEnd->vz = D_801F03F0->Pos.vz + D_801F03F0->Step.vz * D_801F03F0->FramesLeft;
                } else {
                    otherEnd->vx = D_801F03F0->Pos.vx;
                    otherEnd->vy = D_801F03F0->Pos.vy;
                    otherEnd->vz = D_801F03F0->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801F03EC->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801F03EC->u.dolly.Distance) /
                    D_801F03EC->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801F03EC->FramesLeft = func_801B0198(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801F03EC->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801F03EC->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801F03EC->Pos.vz;
                D_801F03EC->StartPos.vx = ((delta->vx - D_801F03EC->Step.vx * D_801F03EC->FramesLeft) * 2) /
                                          (D_801F03EC->FramesLeft * D_801F03EC->FramesLeft);
                D_801F03EC->StartPos.vy = ((delta->vy - D_801F03EC->Step.vy * D_801F03EC->FramesLeft) * 2) /
                                          (D_801F03EC->FramesLeft * D_801F03EC->FramesLeft);
                D_801F03EC->StartPos.vz = ((delta->vz - D_801F03EC->Step.vz * D_801F03EC->FramesLeft) * 2) /
                                          (D_801F03EC->FramesLeft * D_801F03EC->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801F03EC->FramesLeft = func_801B0198(&effect->u.camera.Script);
                D_801F03EC->Curve = *effect->u.camera.Script++;
                D_801F03EC->u.ease.Progress = 0;
                D_801F03EC->StartPos.vx = D_801F03EC->Pos.vx;
                D_801F03EC->StartPos.vy = D_801F03EC->Pos.vy;
                D_801F03EC->StartPos.vz = D_801F03EC->Pos.vz;
                D_801F03EC->u.ease.ProgressStep = 0x1000 / D_801F03EC->FramesLeft;
                D_801F03EC->Step.vx = *effect->u.camera.Script++ - D_801F03EC->Pos.vx;
                D_801F03EC->Step.vy = *effect->u.camera.Script++ - D_801F03EC->Pos.vy;
                D_801F03EC->Step.vz = *effect->u.camera.Script++ - D_801F03EC->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801F03EC->ActorIndex = *effect->u.camera.Script++;
                if (D_801F03EC->ActorIndex == 0) {
                    D_801F03EC->ActorIndex = effect->Scale;
                }
                D_801F03EC->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801F03EC->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 9:
                D_801F03EC->FramesLeft = func_801B0198(&effect->u.camera.Script);
                break;
            case 8:
                D_80162084 = *effect->u.camera.Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801F03EC = &D_801F0394;
        D_801F03F0 = &D_801F03C0;
        for (i = 0; i < 2; i++) {
            switch (D_801F03EC->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801F03EC->Step.vx += D_801F03EC->StartPos.vx;
                D_801F03EC->Step.vy += D_801F03EC->StartPos.vy;
                D_801F03EC->Step.vz += D_801F03EC->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801F03EC->Pos.vx += D_801F03EC->Step.vx;
                D_801F03EC->Pos.vy += D_801F03EC->Step.vy;
                D_801F03EC->Pos.vz += D_801F03EC->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801F03EC->StartPos.vx += D_801F03EC->Step.vx;
                D_801F03EC->StartPos.vy += D_801F03EC->Step.vy;
                D_801F03EC->StartPos.vz += D_801F03EC->Step.vz;
                D_801F03EC->u.dolly.Distance += D_801F03EC->u.dolly.DistanceStep;
                worldPos->vx = D_801F03F0->Pos.vx - D_801F03EC->StartPos.vx;
                worldPos->vy = D_801F03F0->Pos.vy - D_801F03EC->StartPos.vy;
                worldPos->vz = D_801F03F0->Pos.vz - D_801F03EC->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801F03EC->Pos.vx = D_801F03F0->Pos.vx - ((delta->vx * D_801F03EC->u.dolly.Distance) >> 12);
                D_801F03EC->Pos.vy = D_801F03F0->Pos.vy - ((delta->vy * D_801F03EC->u.dolly.Distance) >> 12);
                D_801F03EC->Pos.vz = D_801F03F0->Pos.vz - ((delta->vz * D_801F03EC->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801F03EC->u.ease.Progress += D_801F03EC->u.ease.ProgressStep;
                t = func_801B01D4(t, D_801F03EC->Curve);
                D_801F03EC->Pos.vx = D_801F03EC->StartPos.vx + ((D_801F03EC->Step.vx * t) >> 12);
                D_801F03EC->Pos.vy = D_801F03EC->StartPos.vy + ((D_801F03EC->Step.vy * t) >> 12);
                D_801F03EC->Pos.vz = D_801F03EC->StartPos.vz + ((D_801F03EC->Step.vz * t) >> 12);
                break;
            }
            D_801F03EC->FramesLeft--;
            D_801F03EC = &D_801F03C0;
            D_801F03F0 = &D_801F0394;
        }
    }
    if (D_80062D98 == 0) {
        if (effect->u.camera.SceneMatrix) {
            if (D_801F0394.Opcode != 9) {
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
                if (D_801F0394.ActorIndex == -1) {
                    RotTrans(&D_801F0394.Pos, worldPos, &flag);
                    g_BattleCameraPos.vx = worldPos->vx;
                    g_BattleCameraPos.vy = worldPos->vy;
                    g_BattleCameraPos.vz = worldPos->vz;
                } else {
                    ApplyRotMatrix(&D_801F0394.Pos, worldPos);
                    if (D_801F0394.PartIndex != -1) {
                        BattleGetPartPosition(D_801F0394.ActorIndex, D_801F0394.PartIndex, delta);
                    } else {
                        delta->vx = g_BattleModels[D_801F0394.ActorIndex].rootTrans.vx;
                        delta->vy = g_BattleModels[D_801F0394.ActorIndex].rootTrans.vy;
                        delta->vz = g_BattleModels[D_801F0394.ActorIndex].rootTrans.vz;
                    }
                    g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                    g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                    g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                    SetRotMatrix(effect->u.camera.SceneMatrix);
                    SetTransMatrix(effect->u.camera.SceneMatrix);
                }
            }
            if (D_801F03C0.Opcode != 9) {
                if (D_801F03C0.ActorIndex == -1) {
                    RotTrans(&D_801F03C0.Pos, worldPos, &flag);
                    g_BattleCameraTarget.vx = worldPos->vx;
                    g_BattleCameraTarget.vy = worldPos->vy;
                    g_BattleCameraTarget.vz = worldPos->vz;
                } else {
                    ApplyRotMatrix(&D_801F03C0.Pos, worldPos);
                    if (D_801F03C0.PartIndex != -1) {
                        BattleGetPartPosition(D_801F03C0.ActorIndex, D_801F03C0.PartIndex, delta);
                    } else {
                        delta->vx = g_BattleModels[D_801F03C0.ActorIndex].rootTrans.vx;
                        delta->vy = g_BattleModels[D_801F03C0.ActorIndex].rootTrans.vy;
                        delta->vz = g_BattleModels[D_801F03C0.ActorIndex].rootTrans.vz;
                    }
                    g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                    g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                    g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
                }
            }
        } else {
            if (D_801F0394.Opcode != 9) {
                g_BattleCameraPos = D_801F0394.Pos;
            }
            if (D_801F03C0.Opcode != 9) {
                g_BattleCameraTarget = D_801F03C0.Pos;
            }
        }
    }
}

static void func_801B1300(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B02C4)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

void* func_801B1364(ModelRenderDesc* model, u_long** orderingTable, s32 depthShift, void* primitive) {
    s32 flag;
    s32 area;
    s32 depth;
    u8* vertices;
    u8* entry;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    s32 count;
    s32 i;

    vertices = (u8*)(model->model + 1);
    entry = vertices + model->model[0];
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_FT3* poly = primitive;
        for (i = 0; i < count; i++) {
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((SivaTriangle*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((SivaTriangle*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((SivaTriangle*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            gte_nclip();
            if (!(flag & 0x60000)) {
                gte_stopz(&area);
                if (area > 0) {
                    gte_avsz3();
                    ((POLY_FT3*)primitive)->tag = 0x07000000;
                    PSYZ_TAG_WORD(primitive, 0x07000000);
                    gte_stotz(&depth);
                    addPrim(OT_ENTRY_LINK(orderingTable, depth >> (14 - depthShift)), primitive);
                    gte_stsxy3(&((POLY_FT3*)primitive)->x0, &((POLY_FT3*)primitive)->x1, &((POLY_FT3*)primitive)->x2);
                    poly->tpage = ((SivaTriangle*)entry)->tpage;
                    *(u32*)&poly->r0 = ((SivaTriangle*)entry)->color;
                    *(u32*)&poly->u0 = ((SivaTriangle*)entry)->uv0Clut;
                    *(u16*)&poly->u1 = ((SivaTriangle*)entry)->uv1;
                    *(u16*)&poly->u2 = ((SivaTriangle*)entry)->uv2;
                    primitive = (u8*)primitive + sizeof(POLY_FT3);
                    poly++;
                }
            }
            entry += sizeof(SivaTriangle);
        }
    }
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_FT4* poly = primitive;
        for (i = 0; i < count; i++) {
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((SivaQuad*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((SivaQuad*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((SivaQuad*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            gte_nclip();
            if (!(flag & 0x60000)) {
                gte_stopz(&area);
                if (area >= 0) {
                    gte_stsxy3(&((POLY_FT4*)primitive)->x0, &((POLY_FT4*)primitive)->x1, &((POLY_FT4*)primitive)->x2);
                    gte_ldv0((SVECTOR*)(vertices + ((SivaQuad*)entry)->vertex[3]));
                    gte_rtps();
                    gte_stsxy(&((POLY_FT4*)primitive)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_FT4*)primitive)->tag = 0x09000000;
                    PSYZ_TAG_WORD(primitive, 0x09000000);
                    addPrim(OT_ENTRY_LINK(orderingTable, depth >> (14 - depthShift)), primitive);
                    *(u32*)&poly->r0 = ((SivaQuad*)entry)->color;
                    *(u32*)&poly->u0 = ((SivaQuad*)entry)->uv0Clut;
                    *(u16*)&poly->u1 = ((SivaQuad*)entry)->uv1;
                    *(u16*)&poly->u2 = ((SivaQuad*)entry)->uv2;
                    *(u16*)&poly->u3 = ((SivaQuad*)entry)->uv3;
                    poly->tpage = ((SivaQuad*)entry)->tpage;
                    primitive = (u8*)primitive + sizeof(POLY_FT4);
                    poly++;
                }
            }
            entry += sizeof(SivaQuad);
        }
    }
    return primitive;
}

void* func_801B1760(ModelRenderDesc* model, u_long** orderingTable, s32 depthShift, void* primitive, MATRIX* matrices) {
    s32 flag;
    s32 depth;
    u8* vertices;
    SivaTriangle* entry;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    s32 count;
    s32 i;
    POLY_FT3* poly;

    i = 0;
    vertices = (u8*)(model->model + 1);
    entry = (SivaTriangle*)(vertices + model->model[0]);
    count = *(s16*)entry;
    entry = (SivaTriangle*)((u8*)entry + 4);
    first = (SVECTOR*)(vertices + entry->vertex[0]);
    second = (SVECTOR*)(vertices + entry->vertex[1]);
    third = (SVECTOR*)(vertices + entry->vertex[2]);
    poly = primitive;
    for (; i < count; i++) {
        D_801F0208->center.vx = (first->vx + second->vx + third->vx) / 3;
        D_801F0208->center.vy = (first->vy + second->vy + third->vy) / 3;
        D_801F0208->center.vz = (first->vz + second->vz + third->vz) / 3;
        D_801F0208->vertices[0].vx = first->vx - D_801F0208->center.vx;
        D_801F0208->vertices[0].vy = first->vy - D_801F0208->center.vy;
        D_801F0208->vertices[0].vz = first->vz - D_801F0208->center.vz;
        D_801F0208->vertices[1].vx = second->vx - D_801F0208->center.vx;
        D_801F0208->vertices[1].vy = second->vy - D_801F0208->center.vy;
        D_801F0208->vertices[1].vz = second->vz - D_801F0208->center.vz;
        D_801F0208->vertices[2].vx = third->vx - D_801F0208->center.vx;
        D_801F0208->vertices[2].vy = third->vy - D_801F0208->center.vy;
        D_801F0208->vertices[2].vz = third->vz - D_801F0208->center.vz;
        gte_SetRotMatrix(matrices);
        gte_SetTransMatrix(matrices);
        matrices++;
        gte_ldv3(&D_801F0208->vertices[0], &D_801F0208->vertices[1], &D_801F0208->vertices[2]);
        gte_rtpt();
        first = (SVECTOR*)(vertices + entry[1].vertex[0]);
        second = (SVECTOR*)(vertices + entry[1].vertex[1]);
        third = (SVECTOR*)(vertices + entry[1].vertex[2]);
        gte_stflg(&flag);
        if (!(flag & 0x60000)) {
            gte_avsz3();
            ((POLY_FT3*)primitive)->tag = 0x07000000;
            PSYZ_TAG_WORD(primitive, 0x07000000);
            gte_stotz(&depth);
            addPrim(OT_ENTRY_LINK(orderingTable, depth >> (14 - depthShift)), primitive);
            gte_stsxy3(&((POLY_FT3*)primitive)->x0, &((POLY_FT3*)primitive)->x1, &((POLY_FT3*)primitive)->x2);
            poly->tpage = entry->tpage | 0x20;
            gte_ldrgb(&entry->color);
            gte_lddp((u16)model->color);
            gte_dpcs();
            gte_strgb(&((POLY_FT3*)primitive)->r0);
            poly->code = 0x26;
            *(u32*)&poly->u0 = entry->uv0Clut;
            *(u16*)&poly->u1 = entry->uv1;
            *(u16*)&poly->u2 = entry->uv2;
            primitive = (u8*)primitive + sizeof(POLY_FT3);
            poly++;
        }
        entry++;
    }
    return primitive;
}

void func_801B1B5C(SivaVectorTarget* target) {
    s32 index;
    VECTOR* delta;
    VECTOR* tangent;
    SVECTOR* normal;

    delta = (VECTOR*)0x1F800008;
    normal = (SVECTOR*)0x1F800000;
    tangent = (VECTOR*)0x1F800018;
    for (index = 0; ((SivaVectorCommand*)D_801F2674.poly)[index].type != -1; index++) {
        if ((target->targetMask >> index) & 1) {
            switch (((SivaVectorCommand*)D_801F2674.poly)[index].type) {
            case 0:
                break;
            case 1: {
                SivaVectorBuffer commandBuffer;
                s32 dot;
                s32 length;
                s32 scale;

                commandBuffer.gpu = D_801F2674;
                delta->vx = target->position.vx - commandBuffer.commands[index].position.vx;
                delta->vy = target->position.vy - commandBuffer.commands[index].position.vy;
                delta->vz = target->position.vz - commandBuffer.commands[index].position.vz;
                while (abs(delta->vx) > 0x7FFF || abs(delta->vy) > 0x7FFF || abs(delta->vz) > 0x7FFF) {
                    delta->vx /= 2;
                    delta->vy /= 2;
                    delta->vz /= 2;
                }
                length = VectorNormalS(delta, normal);
                if (length > 0) {
                    SivaVectorBuffer directionBuffer;
                    directionBuffer.gpu = D_801F2674;
                    dot = normal->vx * directionBuffer.commands[index].vectorX +
                          normal->vy * directionBuffer.commands[index].vectorY +
                          normal->vz * directionBuffer.commands[index].vectorZ;
                    if (dot > 0) {
                        SivaVectorBuffer forceBuffer;
                        scale = (dot >> 8) / SquareRoot0(length);
                        forceBuffer.gpu = D_801F2674;
                        target->velocity.vx = (u16)(target->velocity.vx +
                                                    ((forceBuffer.commands[index].vectorX + normal->vx) * scale >> 10));
                        target->velocity.vy = (u16)(target->velocity.vy +
                                                    ((forceBuffer.commands[index].vectorY + normal->vy) * scale >> 10));
                        target->velocity.vz = (u16)(target->velocity.vz +
                                                    ((forceBuffer.commands[index].vectorZ + normal->vz) * scale >> 10));
                    }
                }
                break;
            }
            case 2: {
                SivaVectorBuffer commandBuffer;
                SivaVectorBuffer forceBuffer;
                commandBuffer.gpu = D_801F2674;
                delta->vx = commandBuffer.commands[index].position.vx - target->position.vx;
                delta->vy = commandBuffer.commands[index].position.vy - target->position.vy;
                delta->vz = commandBuffer.commands[index].position.vz - target->position.vz;
                VectorNormalS(delta, normal);
                forceBuffer.gpu = D_801F2674;
                target->velocity.vx =
                    (u16)(target->velocity.vx + ((normal->vx * forceBuffer.commands[index].vectorX) >> 12));
                target->velocity.vy =
                    (u16)(target->velocity.vy + ((normal->vy * forceBuffer.commands[index].vectorY) >> 12));
                target->velocity.vz =
                    (u16)(target->velocity.vz + ((normal->vz * forceBuffer.commands[index].vectorZ) >> 12));
                break;
            }
            case 3: {
                SivaVectorBuffer commandBuffer;
                commandBuffer.gpu = D_801F2674;
                target->velocity.vx = (u16)(target->velocity.vx + (u16)commandBuffer.commands[index].vectorX);
                target->velocity.vy = (u16)(target->velocity.vy + (u16)commandBuffer.commands[index].vectorY);
                target->velocity.vz = (u16)(target->velocity.vz + (u16)commandBuffer.commands[index].vectorZ);
                break;
            }
            case 4: {
                SivaVectorBuffer commandBuffer;
                SivaVectorBuffer directionBuffer;
                commandBuffer.gpu = D_801F2674;
                delta->vx = commandBuffer.commands[index].position.vx - target->position.vx;
                delta->vy = commandBuffer.commands[index].position.vy - target->position.vy;
                delta->vz = commandBuffer.commands[index].position.vz - target->position.vz;
                VectorNormal(delta, delta);
                directionBuffer.gpu = D_801F2674;
                tangent->vx = directionBuffer.commands[index].vectorX;
                tangent->vy = directionBuffer.commands[index].vectorY;
                tangent->vz = directionBuffer.commands[index].vectorZ;
                OuterProduct12(delta, tangent, delta);
                target->velocity.vx = (u16)(target->velocity.vx + (delta->vx >> 4));
                target->velocity.vy = (u16)(target->velocity.vy + (delta->vy >> 4));
                target->velocity.vz = (u16)(target->velocity.vz + (delta->vz >> 4));
                break;
            }
            }
        }
    }
}

extern void* D_80163C74;

void func_801B2078(SVECTOR* vert) {
    u8* cur;
    POLY_F4* prim;
    s32 otz;
    long p;
    long flag;

    cur = D_80163C74;
    otz = RotTransPers(vert, (long*)&((POLY_F4*)cur)->x0, &p, &flag);
    if (!(flag & 0x60000)) {
        SetPolyF4((POLY_F4*)cur);
        ((POLY_F4*)cur)->r0 = 0xFF;
        ((POLY_F4*)cur)->g0 = 0xFF;
        ((POLY_F4*)cur)->b0 = 0xFF;
        ((POLY_F4*)cur)->code |= 2;
        *(u32*)&((POLY_F4*)cur)->x1 = *(u32*)&((POLY_F4*)cur)->x0 + 2;
        *(u32*)&((POLY_F4*)cur)->x2 = *(u32*)&((POLY_F4*)cur)->x0 + 0x20000;
        *(u32*)&((POLY_F4*)cur)->x3 = *(u32*)&((POLY_F4*)cur)->x0 + 0x20002;
        prim = (POLY_F4*)cur;
        cur += 0x18;
        AddPrim(&g_cDb->unk70[otz >> 2], prim);
    }
    D_80163C74 = cur;
}

#ifndef PLATFORM_PSYZ // PSY-Z declares it in libgte.h
s32 RotTransPers3(void*, void*, void*, u8*, u8*, u8*, void*, void*);
#endif
extern void* D_80163C74;

void func_801B2150(SVECTOR* vert0, SVECTOR* vert1) {
    u8* cur;
    LINE_G2* prim;
    s32 otz;
    s32 p;
    s32 flag;

    cur = D_80163C74;
    otz =
        RotTransPers3(vert0, vert0, vert1, &((LINE_G2*)cur)->x0, &((LINE_G2*)cur)->x0, &((LINE_G2*)cur)->x1, &p, &flag);
    if (!(flag & 0x60000)) {
        SetLineG2((LINE_G2*)cur);
        prim = (LINE_G2*)cur;
        ((LINE_G2*)cur)->r0 = 0xFF;
        ((LINE_G2*)cur)->g0 = 0xFF;
        ((LINE_G2*)cur)->b0 = 0xFF;
        ((LINE_G2*)cur)->r1 = 0x80;
        ((LINE_G2*)cur)->g1 = 0x80;
        ((LINE_G2*)cur)->b1 = 0x80;
        ((LINE_G2*)cur)->code |= 2;
        cur += 0x14;
        AddPrim(&g_cDb->unk70[otz >> 2], prim);
    }
    D_80163C74 = cur;
}

s32 func_801B2224(void) {
    SVECTOR* work;
    u8* source;
    s16* slotHeader;
    s16* firstHeader;
    s16* frame;
    s32 activeCount;
    s32 slotOffset;
    // Set-once range constant.
    u32 maximumRange;

    activeCount = 0;
    work = (SVECTOR*)0x1F800000;
    SetRotMatrix(&g_BattleWorldView);
    SetTransMatrix(&g_BattleWorldView);
    maximumRange = 0x9C40;
    firstHeader = D_801F13B4;
    frame = firstHeader + 1;
    slotOffset = 0;
    slotHeader = firstHeader;
    source = (u8*)slotHeader + 4;
    // Loop with a label preserves the original scheduling.
nextSlot: {
    if (*frame != 0) {
        if (D_80062D98 == 0) {
            // do/while (0) wrapper.
            do {
                func_801B1B5C((SivaVectorTarget*)slotHeader);
            } while (0);
        }
        work->vx = ((SivaVectorSlot*)((u8*)D_801F13B8 + slotOffset))->source.vx +
                   ((SivaVectorSlot*)((u8*)D_801F13B8 + slotOffset))->target.vx;
        work->vy = ((SivaVectorSlot*)((u8*)D_801F13B8 + slotOffset))->source.vy +
                   ((SivaVectorSlot*)((u8*)D_801F13B8 + slotOffset))->target.vy;
        // do/while (0) wrapper.
        do {
            work->vz = ((SivaVectorSlot*)((u8*)D_801F13B8 + slotOffset))->source.vz +
                       ((SivaVectorSlot*)((u8*)D_801F13B8 + slotOffset))->target.vz;
            ((SivaVectorSlot*)((u8*)D_801F13B8 + slotOffset))->callback(work, (s32)source, *frame);
        } while (0);
        if (D_80062D98 == 0) {
            *(SVECTOR*)source = *work;
            ((SivaVectorSlot*)((u8*)D_801F13B8 + slotOffset))->target.vx -=
                ((SivaVectorSlot*)((u8*)D_801F13B8 + slotOffset))->target.vx >> 2;
            ((SivaVectorSlot*)((u8*)D_801F13B8 + slotOffset))->target.vy -=
                ((SivaVectorSlot*)((u8*)D_801F13B8 + slotOffset))->target.vy >> 2;
            ((SivaVectorSlot*)((u8*)D_801F13B8 + slotOffset))->target.vz -=
                ((SivaVectorSlot*)((u8*)D_801F13B8 + slotOffset))->target.vz >> 2;
            slotHeader[1] = *frame - 1;
            if (((u16)(((SivaVectorSlot*)((u8*)D_801F13B8 + slotOffset))->source.vx + 0x4E20) > maximumRange) ||
                ((u16)(((SivaVectorSlot*)((u8*)D_801F13B8 + slotOffset))->source.vz + 0x4E20) > maximumRange) ||
                (((SivaVectorSlot*)((u8*)D_801F13B8 + slotOffset))->source.vy > 0)) {
                *frame = 0;
            }
        }
        activeCount++;
    }
    frame += 12;
    slotOffset += sizeof(SivaVectorSlot);
    slotHeader += 12;
    source += 0x18;
}
    if ((s32)frame < (s32)((u8*)&D_801F2674 + 2)) {
        goto nextSlot;
    }
    return activeCount;
}

void func_801B249C(void) {
    s32 i;

    for (i = 0x12A8; i >= 0; i -= 0x18) {
        *(s16*)((u8*)D_801F13B8 + i - 2) = 0;
    }
}

void* func_801B24C0(SVECTOR* source, SVECTOR* target, s16 frame) {
    SivaVectorSlot* base;
    SVECTOR* sourceSlot;
    SVECTOR* targetSlot;
    s16* frameSlot;
    s16* returnSlot;
    s32 offset;
    s32 i;
    s16 emptyState;

    i = 0;
    emptyState = -1;
    base = D_801F13B8;
    returnSlot = (s16*)((u8*)base - 4);
    frameSlot = (s16*)((u8*)base - 2);
    targetSlot = (SVECTOR*)((u8*)base + 8);
    sourceSlot = (SVECTOR*)base;
    offset = 0;
    while (i < 200) {
        if (*frameSlot == 0) {
            *sourceSlot = *source;
            *targetSlot = *target;
            *(s16*)((u8*)D_801F13B8 - 4 + offset) = emptyState;
            *frameSlot = frame;
            return returnSlot;
        }
        returnSlot += 12;
        frameSlot += 12;
        targetSlot = (SVECTOR*)((u8*)targetSlot + 0x18);
        sourceSlot = (SVECTOR*)((u8*)sourceSlot + 0x18);
        offset += 0x18;
        i++;
    }
    return NULL;
}

void* func_801B257C(s16 startFrame) {
    s32 i;
    s16* slot;

    for (i = 0, slot = D_801F2674.poly; i < 5; i++, slot += 10) {
        if (slot[0] == 0) {
            slot[0] = startFrame;
            slot[1] = 0;
            return slot;
        }
    }
    return NULL;
}

static void func_801B25C4(void) {
    s32 i;
    s32* slot;

    for (i = 499, slot = (s32*)&D_801F3DE8[499]; i >= 0; i--, slot--) {
        *slot = 0;
    }
}

void* func_801B25E8(s32 value) {
    s32 i;
    s16* slot;
    s32 offset;
    s32* owner;

    i = 0;
    slot = (s16*)D_801F2678;
    offset = 0;
    owner = (s32*)D_801F3DE8;
    for (; i < 500; slot += 6, offset += 12, i++, owner++) {
        if (*owner == 0) {
            *owner = value;
            *(s16*)((u8*)D_801F2678 + offset) = 0;
            *(s16*)((u8*)&D_801F2678[0].unk02 + offset) = 0;
            return slot;
        }
    }
    return NULL;
}

void func_801B2658(void) {
    s32 activeCount = 0;
    s32 i;
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 500; i++) {
        if (D_801F3DE8[i]) {
            D_801F3DE8[i](&D_801F2678[i]);
            switch (D_801F2678[i].unk00) {
            case -1:
                D_801F3DE8[i] = NULL;
                break;
            default:
                activeCount++;
                break;
            }
        }
    }
    if (activeCount == 0 && g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B274C(void* prim) { D_801F2674.poly = prim; }

extern u8 D_801F0298[];
extern void* D_80163C74;

void func_801B275C(SVECTOR* pos) {
    func_801B007C(pos, 0x1000, 0);
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)D_801F0298, (u_long**)g_cDb->unk70, 12, D_80163C74);
}

void func_801B27AC(SVECTOR* vert, s32 unk04, s32 arg2) {
    TILE* cur;
    s32 otz;
    long p;
    long flag;
    u32 color;

    cur = D_80163C74;
    SetRotMatrix(&D_801F1374);
    SetTransMatrix(&D_801F1374);
    otz = RotTransPers(vert, (long*)&cur->x0, &p, &flag);
    if (!(flag & 0x60000)) {
        color = ((0x14 - arg2) << 3) + 0x14;
        color = color | (color << 8) | (color << 16);
        *(u32*)cur = 0x03000000;
        PSYZ_TAG_WORD(cur, 0x03000000);
        *(u32*)&cur->r0 = color | 0x62000000;
        *(u32*)&cur->w = 0x00020002;
        AddPrim(&g_cDb->unk70[otz >> 2], cur);
        D_80163C74 = cur + 1;
    }
}

extern SVECTOR D_801F02A4;
extern SVECTOR* D_801F02AC;

typedef struct {
    s16 state;
    s16 frame;
    SVECTOR source;
    SVECTOR target;
    void (*callback)(SVECTOR* vertex, s32 unk04, s32 arg2);
} SivaVectorEffect;

void func_801B28A0(void) {
    Choco0Data* effect;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0xA5) {
            i = 0;
            do {
                s32 randomValue;

                i++;
                D_801F02AC->vx = (rand() % 6000) - 0xBB8;
                D_801F02AC->vy = -0x1388;
                randomValue = rand();
                D_801F02AC->vz = (randomValue % 6000) - 0xBB8;
                ((SivaVectorEffect*)PS1_NULL_SLOT(((void* (*)(SVECTOR*, SVECTOR*, s16, s32))func_801B24C0)(
                     D_801F02AC, &D_801F02A4, 0x64, randomValue / 6000)))
                    ->callback = func_801B275C;
            } while (i <= 0);
        }
        if ((u32)((u16)effect->AnimationFrame - 0x69) < 0x3CU) {
            i = 0;
            do {
                s32 randomValue;

                i++;
                D_801F02AC->vx = (rand() % 10000) - 0x1388;
                D_801F02AC->vy = (rand() % 10000) - 0x1B58;
                randomValue = rand();
                D_801F02AC->vz = (randomValue % 10000) - 0x1388;
                ((SivaVectorEffect*)PS1_NULL_SLOT(((void* (*)(SVECTOR*, SVECTOR*, s16, s32))func_801B24C0)(
                     D_801F02AC, &D_801F02A4, 0x14, randomValue / 10000)))
                    ->callback = func_801B27AC;
            } while (i < 5);
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
    if (func_801B2224() == 0) {
        effect->StartFrame = -1;
    }
}

typedef struct {
    s32 scale[3];
    s32 unk0C;
    MATRIX matrix;
} SivaMatrixSet;

extern ModelRenderDesc D_801F02B0;
extern ModelRenderDesc D_801F02C0;
extern ModelRenderDesc D_801F02D0;
extern SivaMatrixSet* D_801F02E0;
extern SVECTOR D_801F1398;

void func_801B2B1C(void) {
    Choco0Data* effect;
    s32 frame;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 30) {
        scale = (frame << 12) / 30;
        D_801F02B0.color = 0x1000 - scale;
    } else {
        frame -= 30;
        if (frame < 50) {
            D_801F02B0.color = 0;
        } else {
            frame -= 50;
            if (frame < 20) {
                scale = (frame << 12) / 20;
                D_801F02B0.color = scale;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    func_801B007C(&effect->Pos, 0x3000, 0x1F4);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801F02B0, (u32**)&g_cDb->unk4080[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2C6C(void) {
    Choco0Data* effect;
    s32 frame;
    s32 step;
    s32 t;
    s16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 50) {
        D_801F02C0.color = 0;
        t = (frame << 12) / 50;
        scale = (t * 23 << 7 >> 12) + 0x80;
    } else {
        step = frame - 50;
        if (step < 15) {
            t = (step << 12) / 15;
            D_801F02C0.color = t;
            t = func_801B01D4(t, 0x3C0);
            scale = (t * 13 << 10 >> 12) + 0xC00;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    func_801B007C(&D_801F1398, scale, -0x1F4);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801F02C0, (u_long**)g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2DE0(void) {
    Choco0Data* effect;
    s32 frame;
    s32 t;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 8) {
        D_801F02D0.color = 0x1000 - ((frame << 12) / 8);
    } else {
        frame -= 8;
        if (frame < 2) {
            D_801F02D0.color = 0;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    RotMatrixYXZ(&effect->u.velocity, &D_801F02E0->matrix);
    D_801F02E0->matrix.t[0] = D_801F1398.vx;
    D_801F02E0->matrix.t[1] = D_801F1398.vy;
    D_801F02E0->matrix.t[2] = D_801F1398.vz;
    t = effect->AnimationFrame;
    t = (t << 12) / 10;
    scale = ((s32)-((t * 3) << 12) >> 12) + 0x3000;
    D_801F02E0->scale[2] = scale;
    D_801F02E0->scale[1] = scale;
    D_801F02E0->scale[0] = scale;
    ScaleMatrix(&D_801F02E0->matrix, (VECTOR*)D_801F02E0->scale);
    CompMatrix(&D_801F1374, &D_801F02E0->matrix, &D_801F02E0->matrix);
    SetRotMatrix(&D_801F02E0->matrix);
    SetTransMatrix(&D_801F02E0->matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801F02D0, (u_long**)g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2FAC(void) {
    Choco0Data* effect;
    Choco0Data* particle;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B2C6C)];
            particle->Pos.vy = -0xBB8;
            particle->Pos.vx = 0;
            particle->Pos.vz = 0x3E8;
        }
        if (((u16)effect->AnimationFrame & 3) == 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B2DE0)];
            particle->Pos.vx = D_801F1398.vx;
            particle->Pos.vy = D_801F1398.vy;
            particle->Pos.vz = D_801F1398.vz;
            particle->u.velocity.vx = rand() & 0xFFF;
            particle->u.velocity.vy = rand() & 0xFFF;
            particle->u.velocity.vz = rand() & 0xFFF;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0x28) {
            effect->StartFrame = -1;
        }
    }
}

extern u16 D_801F02F0;
extern u8 D_801D9C2C[];
extern void* D_80163C74;

void func_801B30DC(Choco0Data* effect) {
    u16* frameSlot = &D_801F02F0;
    s16 nextFrame;

    func_801B007C(&effect->Pos, 0x2000, 0);
    *frameSlot = effect->AnimationFrame;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u_long**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= D_801D9C2C[0]) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B3188(void) {
    SivaEffectData* effect;
    s16 nextFrame;
    SivaDustParticle* particle;

    effect = (SivaEffectData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    effect->SceneMatrix->t[0] = effect->Pos.vx;
    effect->SceneMatrix->t[1] = effect->Pos.vy;
    effect->SceneMatrix->t[2] = effect->Pos.vz;
    CompMatrix(&D_801F1374, effect->SceneMatrix, &D_801F0304->matrix);
    D_801F0304->scale.vx = D_801F0304->scale.vy = D_801F0304->scale.vz = effect->scale;
    ScaleMatrix(&D_801F0304->matrix, &D_801F0304->scale);
    SetRotMatrix(&D_801F0304->matrix);
    SetTransMatrix(&D_801F0304->matrix);
    D_80163C74 = func_800D29D4(&D_801F02F4, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0xF) {
            effect->StartFrame = -1;
            return;
        }
        effect->Pos.vx = (u16)effect->Pos.vx - (u16)effect->u.velocity.vx;
        effect->Pos.vy = (u16)effect->Pos.vy - (u16)effect->u.velocity.vy;
        effect->Pos.vz = (u16)effect->Pos.vz - (u16)effect->u.velocity.vz;
        D_801F02E4 += 0xA0;
        if (D_801F02E4 >= 0x100) {
            do {
                s32 randomValue;

                particle = PS1_NULL_SLOT((SivaDustParticle*)func_801B25E8((s32)func_801B30DC));
                particle->x = (u16)effect->Pos.vx + (rand() % 200 - 0x64);
                particle->y = (u16)effect->Pos.vy + (rand() % 200 - 0x64);
                randomValue = rand();
                D_801F02E4 -= 0x100;
                particle->z = (u16)effect->Pos.vz + (randomValue % 200 - 0x64);
            } while (D_801F02E4 >= 0x100);
        }
    }
}

void func_801B3408(void) {
    Choco0Data* effect;
    SivaEffectData* slot;
    SVECTOR* velocity;
    s16 frame;
    s32 count;
    s32 angle;
    s32 speed;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        count = 0x400;
        // Dead store: retain the fractional spawn calculation.
        count += (count * effect->AnimationFrame) & 0xFF;
        while (count >= 0x100) {
            slot = (SivaEffectData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B3188)];
            slot->Pos.vy = -0xBB8;
            slot->Pos.vx = 0;
            slot->Pos.vz = 0x3E8;
            D_801F030C->position.vx = rand() & 0xFFF;
            D_801F030C->position.vy = 0x400;
            angle = rand();
            D_801F030C->position.vz = (angle % 0x400) - 0x200;
            RotMatrixYXZ(&D_801F030C->position, &D_801F030C->matrix);
            velocity = &slot->u.velocity;
            speed = rand();
            D_801F030C->position.vy = 0;
            D_801F030C->position.vz = 0;
            D_801F030C->position.vx = (speed % 0x1F4) + 0x5DC;
            ApplyMatrixSV(&D_801F030C->matrix, &D_801F030C->position, velocity);
            BattleMatrixFromDirection(velocity, &D_801F03F4[D_801F0308]);
            slot->SceneMatrix = &D_801F03F4[D_801F0308];
            D_801F0308 = (D_801F0308 + 1) % 60;
            slot->scale = (rand() % 0xC0) + 0x40;
            count -= 0x100;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

s32 func_801B3644(s32* model, s32 fragmentIndex) {
    u8* vertices;
    SivaTriangle* triangle;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    s32 triangleCount;
    s32 i;

    i = 0;
    vertices = (u8*)(model + 1);
    triangle = (SivaTriangle*)(vertices + *model);
    triangleCount = triangle->vertex[0];
    triangle = (SivaTriangle*)((u8*)triangle + 4);
    for (; i < triangleCount; fragmentIndex++, i++, triangle++) {
        first = (SVECTOR*)(vertices + triangle->vertex[0]);
        second = (SVECTOR*)(vertices + triangle->vertex[1]);
        third = (SVECTOR*)(vertices + triangle->vertex[2]);
        D_801F92B8[fragmentIndex].position.vx = (first->vx + second->vx + third->vx) / 3;
        D_801F92B8[fragmentIndex].position.vy = (first->vy + second->vy + third->vy) / 3;
        D_801F92B8[fragmentIndex].position.vz = (first->vz + second->vz + third->vz) / 3;
        D_801F0330->firstEdge.vx = second->vx - first->vx;
        D_801F0330->firstEdge.vy = second->vy - first->vy;
        D_801F0330->firstEdge.vz = second->vz - first->vz;
        D_801F0330->secondEdge.vx = third->vx - second->vx;
        D_801F0330->secondEdge.vy = third->vy - second->vy;
        D_801F0330->secondEdge.vz = third->vz - second->vz;
        OuterProduct0(&D_801F0330->firstEdge, &D_801F0330->secondEdge, &D_801F0330->normal);
        D_801F92B8[fragmentIndex].velocity.vx = ((u32)-D_801F0330->normal.vx * 3) >> 7;
        D_801F92B8[fragmentIndex].velocity.vy = ((u32)-D_801F0330->normal.vy * 3) >> 7;
        D_801F92B8[fragmentIndex].velocity.vz = ((u32)-D_801F0330->normal.vz * 3) >> 7;
        D_801F92B8[fragmentIndex].rotation.vx = D_801F92B8[fragmentIndex].rotation.vy =
            D_801F92B8[fragmentIndex].rotation.vz = 0;
        D_801F92B8[fragmentIndex].angularVelocity.vx = rand() % 256 - 128;
        D_801F92B8[fragmentIndex].angularVelocity.vy = rand() % 256 - 128;
        D_801F92B8[fragmentIndex].angularVelocity.vz = rand() % 256 - 128;
    }
    return fragmentIndex;
}

void func_801B3938(u8* script, s32 frameIndex, MATRIX* transform, MATRIX* view) {
    s32 frameCount;
    s32 i;
    u16* outputX;
    u16* outputY;
    u16* outputZ;

    frameCount = *(s16*)(script + *(s32*)script + 4);
    i = frameIndex;
    if (i >= frameIndex + frameCount) {
        return;
    }
    outputZ = (u16*)&D_801F92B8[i].position.vz;
    outputY = (u16*)&D_801F92B8[i].position.vy;
    outputX = (u16*)&D_801F92B8[i].position.vx;
    for (; i < frameIndex + frameCount; i++) {
        if (D_80062D98 == 0) {
            *outputX += (u16)D_801F92B8[i].velocity.vx;
            *outputY += (u16)D_801F92B8[i].velocity.vy;
            *outputZ += (u16)D_801F92B8[i].velocity.vz;
            D_801F92B8[i].velocity.vx = (D_801F92B8[i].velocity.vx * 7) >> 3;
            D_801F92B8[i].velocity.vy = (D_801F92B8[i].velocity.vy * 7) >> 3;
            D_801F92B8[i].velocity.vz = (D_801F92B8[i].velocity.vz * 7) >> 3;
        }
        transform->t[0] = (s16)*outputX;
        transform->t[1] = (s16)*outputY;
        transform->t[2] = (s16)*outputZ;
        CompMatrix(view, transform, &D_801F45B8[i]);
        outputX += 16;
        outputY += 16;
        outputZ += 16;
    }
}

void func_801B3B10(void) {
    SivaEffectData* effect;
    s32 frame;
    s32 progress;

    effect = (SivaEffectData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    D_801F0338.model = D_801F0008[effect->StartFrame];
    frame = effect->AnimationFrame;
    if (frame < 25) {
        if (frame < 5) {
            progress = (frame << 12) / 5;
            D_801F0348->scale.vx = D_801F0348->scale.vy = D_801F0348->scale.vz = (progress * 0x1200) >> 12;
        } else {
            D_801F0348->scale.vx = D_801F0348->scale.vy = D_801F0348->scale.vz = 0x1200;
        }
        CompMatrix(&D_801F1374, effect->SceneMatrix, &D_801F0348->matrix);
        ScaleMatrix(&D_801F0348->matrix, &D_801F0348->scale);
        SetRotMatrix(&D_801F0348->matrix);
        SetTransMatrix(&D_801F0348->matrix);
        D_80163C74 = func_801B1364(&D_801F0338, (u_long**)g_cDb->unk70, 12, D_80163C74);
    } else {
        frame -= 25;
        if (frame < 30) {
            progress = (frame << 12) / 30;
            if (frame == 0) {
                D_801F0348->scale.vx = D_801F0348->scale.vy = D_801F0348->scale.vz = 0x1200;
                ScaleMatrix(effect->SceneMatrix, &D_801F0348->scale);
            }
            RotMatrixYXZ(&effect->Pos, &D_801F0348->matrix);
            if (D_80062D98 == 0) {
                effect->Pos.vx += (u16)effect->u.velocity.vx;
                effect->Pos.vy += (u16)effect->u.velocity.vy;
                effect->Pos.vz += (u16)effect->u.velocity.vz;
            }
            CompMatrix(&D_801F1374, effect->SceneMatrix, &D_801F0348->secondaryMatrix);
            func_801B3938(
                (u8*)D_801F0008[effect->StartFrame], effect->unk1A, &D_801F0348->matrix, &D_801F0348->secondaryMatrix);
            SetFarColor(0, 0, 0);
            D_801F0338.color = progress;
            D_80163C74 = func_801B1760(&D_801F0338, (u_long**)g_cDb->unk70, 12, D_80163C74, &D_801F45B8[effect->unk1A]);
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}
void func_801B3E00(void) {
    Choco0Data* effect;
    Choco0Data* particle;
    MATRIX* matrix;
    s32** effectArg;
    s32 previousEffect;
    s32 matrixOffset;
    s32 directionOffset;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        previousEffect = 0;
        i = 0;
        matrixOffset = 0;
        directionOffset = 0;
        for (; i < 4; i++, directionOffset += 8, matrixOffset += 0x20) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B3B10)];
            particle->StartFrame = i;
            particle->Pos.vz = 0;
            particle->Pos.vy = 0;
            particle->Pos.vx = 0;
            particle->u.velocity.vx = rand() % 0x100 - 0x80;
            particle->u.velocity.vy = rand() % 0x100 - 0x80;
            particle->u.velocity.vz = rand() % 0x100 - 0x80;
            matrix = (MATRIX*)((u8*)D_801F0B74 + matrixOffset);
            BattleMatrixFromDirection((SVECTOR*)((u8*)D_801F0310 + directionOffset), matrix);
            *(s32*)((u8*)D_801F0B74 + matrixOffset + 0x14) = *(s16*)((u8*)&D_801F0310[0].vx + directionOffset);
            effectArg = &D_801F0008[i];
            *(s32*)((u8*)&D_801F0B74[0].t[1] + matrixOffset) = *(s16*)((u8*)&D_801F0310[0].vy + directionOffset);
            *(s32*)((u8*)&D_801F0B74[0].t[2] + matrixOffset) = *(s16*)((u8*)&D_801F0310[0].vz + directionOffset);
            *(MATRIX**)&particle->Scale = matrix;
            ((s16*)&particle->unk18)[1] = previousEffect;
            previousEffect = func_801B3644(*effectArg, previousEffect);
        }
        effect->StartFrame = -1;
    }
}

extern SivaMatrixSet* D_801F0358;
extern u16 D_801F0354;
extern u8 D_801D9CF4[];
void BattleMatrixOrthonormalize(MATRIX* matrix);

void func_801B3FD4(void) {
    Choco0Data* effect;
    SivaMatrixSet* set;
    u16* frameSlot = &D_801F0354;
    s16 elapsed;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&D_801F1374, *(MATRIX**)&effect->Scale, &D_801F0358->matrix);
    BattleMatrixOrthonormalize(&D_801F0358->matrix);
    set = D_801F0358;
    set->scale[0] = set->scale[1] = set->scale[2] = *(s16*)&effect->unk18;
    ScaleMatrix(&set->matrix, (VECTOR*)set);
    SetRotMatrix(&D_801F0358->matrix);
    SetTransMatrix(&D_801F0358->matrix);
    *frameSlot = *(u16*)&effect->AnimationFrame;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u_long**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        elapsed = *(u16*)&effect->AnimationFrame;
        elapsed += 1;
        effect->AnimationFrame = elapsed;
        if (elapsed >= (s32)D_801D9CF4[0]) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B40F0(void) {
    Choco0Data* effect;
    SivaEffectData* particle;
    s32 i;
    s32 randomX;
    s32 randomZ;
    s32 x;
    s32 z;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (i = 0; i < 4; i++) {
            particle = (SivaEffectData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B3FD4)];
            randomX = rand();
            x = (u16)D_801F0310[i].vx - 0x320;
            D_801F0368->position.vy = 0;
            D_801F0368->position.vx = x + randomX % 1600;
            randomZ = rand();
            z = (u16)D_801F0310[i].vz - 0x320;
            D_801F0368->position.vz = z + randomZ % 1600;
            BattleMatrixFromDirection(&D_801F0368->position, &D_801F0BF4[D_801F035C]);
            RotMatrixYXZ(&D_801F0360, &D_801F0368->matrix);
            MulMatrix(&D_801F0BF4[D_801F035C], &D_801F0368->matrix);
            D_801F0BF4[D_801F035C].t[0] = D_801F0368->position.vx;
            D_801F0BF4[D_801F035C].t[1] = D_801F0368->position.vy;
            D_801F0BF4[D_801F035C].t[2] = D_801F0368->position.vz;
            particle->SceneMatrix = &D_801F0BF4[D_801F035C];
            particle->scale = (rand() % 0x2000) + 0x4000;
            D_801F035C++;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B4334(void) {
    Choco0Data* effect;
    MATRIX* matrix;
    u16* prim;
    u16 v;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleComputeRelativeMatrix(&D_801F1374, &D_801546EC, D_801F0374);
    matrix = D_801F0374;
    prim = (u16*)D_801F2674.poly;
    v = ((u16*)matrix)[10];
    prim[12] = v;
    prim[2] = v;
    v = ((u16*)matrix)[12];
    prim[13] = v;
    prim[3] = v;
    v = ((u16*)matrix)[14];
    prim[14] = v;
    prim[4] = v;
    ApplyMatrixSV(matrix, &D_801F036C, (SVECTOR*)(prim + 16));
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern MATRIX D_801546B8;
extern u8 D_801F020C[];
extern u8 D_801F0234[];
extern u8 D_801F0270[];
extern SVECTOR D_801F037C;
extern SivaPositionMatrix* D_801F0384;

void func_801B440C(void) {
    Choco0Data* effect;
    Choco0Data* particle;
    s32 unused[8];
    s32 frame;
    s32 actor;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &D_801F0020, &D_801F1374);
    BattleComputeRelativeMatrix(&D_801F1374, &D_801546B8, &D_801F0384->matrix);
    ApplyMatrixSV(&D_801F0384->matrix, &D_801F037C, &D_801F0384->position);
    D_801F1398.vx = (u16)D_801F0384->position.vx + (u16)D_801F0384->matrix.t[0];
    D_801F1398.vy = (u16)D_801F0384->position.vy + (u16)D_801F0384->matrix.t[1];
    D_801F1398.vz = (u16)D_801F0384->position.vz + (u16)D_801F0384->matrix.t[2];
    if (D_80062D98 != 0) {
        return;
    }

    frame = effect->AnimationFrame;
    if (frame < 5) {
        BattleFixedPointRampUpdateInit(0x800, 5);
        D_800F5B72 = 0;
        D_800F5B71 = 0;
        D_800F5B70 = 0;
    } else {
        frame -= 5;
        if (frame < 0x1E) {
            if (frame == 0) {
                func_801B274C(D_801F020C);
                BattleEffectRegister(func_801B28A0);
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B2B1C)];
                particle->Pos.vx = 0;
                particle->Pos.vy = 0;
                particle->Pos.vz = 0;
                BattleAkaoCommand(0x22, 0x40, 0x264, 0x265, 0x266);
            }
        } else {
            frame -= 0x1E;
            if (frame >= 0x1E) {
                frame -= 0x1E;
                if (frame >= 0x14) {
                    frame -= 0x14;
                    if (frame < 0x19) {
                        if (frame == 0) {
                            BattleAkaoCommand(0x21, 0x40, 0x267, 0x268);
                        }
                    } else {
                        frame -= 0x19;
                        if (frame < 0xA) {
                            if (frame == 0) {
                                func_801B274C(D_801F0234);
                                BattleEffectRegister(func_801B4334);
                            }
                        } else {
                            frame -= 0xA;
                            if (frame >= 0) {
                                if (frame < 0x32) {
                                    if (frame == 0) {
                                        BattleEffectRegister(func_801B2FAC);
                                    }
                                } else {
                                    frame -= 0x32;
                                    if (frame < 0x1E) {
                                        if (frame == 0) {
                                            func_801B274C(D_801F0270);
                                            BattleEffectRegister(func_801B3408);
                                            BattleAkaoCommand(0x22, 0x40, 0x269, 0x26A, 0x26B);
                                        }
                                    } else {
                                        frame -= 0x1E;
                                        if (frame < 0x23) {
                                            if (frame == 0) {
                                                BattleEffectRegister(func_801B3E00);
                                                BattleEffectRegister(func_801B40F0);
                                                BattleAkaoCommand(0x22, 0x40, 0x26C, 0x26D, 0x26E);
                                            }
                                        } else {
                                            frame -= 0x23;
                                            if (frame < 0x14) {
                                                if (frame == 0) {
                                                    for (actor = 0; actor < 10; actor++) {
                                                        if ((D_801F1394 >> actor) & 1) {
                                                            func_800D5774(actor);
                                                        }
                                                    }
                                                }
                                            } else {
                                                BattleFixedPointRampUpdateInit(0, 4);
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
    effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
}

extern s16 D_80153BB8[];
extern SVECTOR D_801F0388;
extern SVECTOR* D_801F0390;

void func_801B47B4(void) {
    Choco0Data* effect;
    s16* out;
    s16* prim;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    out = D_80153BB8;
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame >= 0x22) {
            frame -= 0x22;
            if (frame < 0x4B) {
                if (frame == 0) {
                    prim = BattleEventQueuePush(1);
                    ApplyMatrixSV(&D_801F0020, &D_801F0388, D_801F0390);
                    prim[2] = (s16)((u16)D_801F0390->vx + ((u16*)&D_801F0020)[10]);
                    prim[3] = (s16)((u16)D_801F0390->vy + ((u16*)&D_801F0020)[12]);
                    prim[4] = (s16)((u16)D_801F0390->vz + ((u16*)&D_801F0020)[14]);
                    prim[8] = (s16)((u16)D_801F0018.vy + 0x800);
                    out[3] = 0x1800;
                }
                D_801F0388.vy = ((s32)(((frame << 0xC) / 75) * 0x7D0) >> 0xC) - 0xBB8;
            } else {
                frame -= 0x4B;
                if (frame < 0x5A && frame == 0x59) {
                    BattleEventQueuePush(2);
                    effect->StartFrame = -1;
                }
            }
        }
        ApplyMatrixSV(&D_801F0020, &D_801F0388, D_801F0390);
        out[0xB4] = (s16)((u16)D_801F0390->vx + ((u16*)&D_801F0020)[10]);
        out[0xB5] = (s16)((u16)D_801F0390->vy + ((u16*)&D_801F0020)[12]);
        out[0xB6] = (s16)((u16)D_801F0390->vz + ((u16*)&D_801F0020)[14]);
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B49CC(s32 targetMask, s32 callbackArg) {
    SVECTOR center;
    s32 unused[2];

    BattleSetLoadTimToVram(D_801B4B1C, 0, 0, 0);
    D_801F1394 = targetMask;
    BattleEntityGetCenter(targetMask, &center);
    if (center.vz < D_80151A50[callbackArg * 1486]) {
        D_801F0018.vy = 0x800;
        D_801F0020.t[2] = center.vz + 0x1388;
    } else {
        D_801F0020.t[2] = center.vz - 0x1388;
    }
    RotMatrixYXZ(&D_801F0018, &D_801F0020);
    func_801B249C();
    BattleEffectRegister(func_801B47B4);
    if (rand() & 0x100) {
        func_801B1300(D_801F0060, &D_801F0020, callbackArg);
    } else {
        func_801B1300(D_801F0134, &D_801F0020, callbackArg);
    }
    BattleEffectRegister(func_801B440C);
    func_801B25C4();
    BattleEffectRegister(func_801B2658);
    D_800F8380 |= 8;
}
