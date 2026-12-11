//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include "choco0.h"
#include <libc.h>
#include <psxsdk/inline_o.h>

typedef struct {
    /* 0x00 */ SVECTOR delta;
    /* 0x08 */ SVECTOR rotation;
    /* 0x10 */ MATRIX matrix;
} KujataWaveDirection; // size:0x30
extern KujataWaveDirection* D_801F01B8;
extern s32 D_801F0094;

typedef struct {
    /* 0x00 */ SVECTOR vertices[4];
    /* 0x20 */ SVECTOR center;
} KujataFragmentScratch; // size:0x28

typedef struct {
    /* 0x00 */ SVECTOR vertices[4];
    /* 0x20 */ u8 pad20[0x30];
    /* 0x50 */ s32 averageDepth;
    /* 0x54 */ s32 depthCue;
    /* 0x58 */ s32 flags;
} KujataProjectionData; // size:0x5C
typedef struct {
    /* 0x00 */ PRIM_TAG(tag);
    /* 0x04 */ u32 code;
    /* 0x08 */ s32 vertex0;
    /* 0x0C */ u32 uv0Clut;
    /* 0x10 */ s32 vertex1;
    /* 0x14 */ u32 uv1Tpage;
    /* 0x18 */ s32 vertex2;
    /* 0x1C */ u16 uv2;
    /* 0x1E */ u16 pad1E;
    /* 0x20 */ s32 vertex3;
    /* 0x24 */ u16 uv3;
    /* 0x26 */ u16 pad26;
} KujataWaveQuad; // size:0x28
extern u16 D_801F00B4[][4];
extern KujataProjectionData* D_801F01B4;

typedef struct {
    /* 0x00 */ PRIM_TAG(tag);
    /* 0x04 */ u32 code;
    /* 0x08 */ s32 vertex0;
    /* 0x0C */ s16 uv0;
    /* 0x0E */ s16 clut;
    /* 0x10 */ s32 vertex1;
    /* 0x14 */ s16 uv1;
    /* 0x16 */ s16 tpage;
    /* 0x18 */ s32 vertex2;
    /* 0x1C */ s16 uv2;
    /* 0x1E */ s16 pad1E;
} KujataRingPrimitive; // size:0x20
void BattleAddDrawModePrim(u_long* orderingTable, s32 mode);
void ReadGeomOffset(s32* x, s32* y);
#ifndef PLATFORM_PSYZ // PSY-Z declares it in libgte.h
s32 RotTransPers3(SVECTOR* vertex0, SVECTOR* vertex1, SVECTOR* vertex2, s32* output0, s32* output1, s32* output2,
                  s32* depthCue, s32* flag);
#endif
extern s32* D_8016209C;
extern ModelRenderDesc D_801EFD0C;
extern ModelRenderDesc D_801EFD1C;
typedef struct {
    u16 width;
    u16 height;
} KujataTextureSize;
extern KujataTextureSize D_801EFD38;
extern MATRIX D_801EFD3C;
extern DR_ENV D_801F0454;
extern DR_AREA D_801F0494;
extern DR_OFFSET D_801F04A0;
extern DVECTOR D_801F04AC;
extern DB g_db[2];

extern s16 D_801F04FC[2];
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
extern Choco0Data g_BattleEffectSlots[];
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
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ u8 unk1E;
    /* 0x1F */ u8 unk1F;
} KnightsData;
extern EffectModel D_801DDD1C;
extern MATRIX D_801EFCE0;
extern MATRIX D_801F04C8;
void func_801B88A4(s32 targetMask, s32 callbackArg);
void func_801B7F6C(void);
void func_801B7028(void);
void func_801B521C(void);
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
extern PhoenixCameraPath D_801F03F4;
extern PhoenixCameraPath D_801F0420;
extern PhoenixCameraPath* D_801F044C;
extern PhoenixCameraPath* D_801F0450;
extern s16 D_80162084;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;
void func_800D5138(s32 divisor);
void BattleFixedPointRampReconfigure(s32 divisor);
typedef struct {
    s16 Active;
    s16 pad02;
    SVECTOR Pos;
} KujataParticle; // size:0xC
typedef struct {
    /* 0x00 */ SVECTOR rot;
    /* 0x08 */ MATRIX mtx;
    /* 0x28 */ MATRIX rotMtx;
} KujataTransform; // size:0x48
extern s32 D_801F026C;
extern KujataParticle D_801F1140[];
extern KujataTransform* D_801F0240;
extern s32 D_801F0234;
extern ModelRenderDesc D_801EFCB0[];
extern SpriteRenderDesc D_801EFD00;
extern MATRIX D_801EFCC0;
extern MATRIX D_801EFC88;
extern SVECTOR D_801EFCA8;
extern MATRIX D_801F0334;
extern MATRIX D_801F0354;
extern RECT D_801F0374;
extern u16 D_801F00A0[2];
extern u8 D_801DDC58[];
extern void* D_80163C74;
extern s16 D_801F032A;
extern u8 D_801F0320[0xA];
extern MATRIX D_801F039C;
extern MATRIX* D_801F03BC;
extern ModelRenderDesc D_801F038C;
extern ModelRenderDesc D_801F0224;
extern ModelRenderDesc D_801F01D8;
extern MATRIX D_801F01E8;
extern ModelRenderDesc D_801F0258;
extern u_long D_801B89E0[];
extern s32 D_801F04E8;
extern u_long* D_801F04EC;
extern MATRIX* D_801F04F0;
extern s16 D_801EFD84[];
extern s16 D_801EFF08[];
extern u8 D_800F8380;
typedef struct {
    /* 0x00 */ SVECTOR* vertex[4];
    /* 0x10 */ POLY_FT4 poly[2];
} KujataWaveMesh; // size:0x60

typedef struct {
    /* 0x0000 */ SVECTOR vertex[33][16];
    /* 0x1080 */ KujataWaveMesh mesh[32][16];
} KujataWaveBuffer;
typedef struct {
    long otz;
    long depth;
    long flags;
} KujataProjectionResult;
extern s32 D_801F037C;
extern CVECTOR D_801F0380;
extern KujataProjectionResult* D_801F0384;
extern KujataWaveBuffer* D_801F0330;
#ifdef PLATFORM_PSYZ
// D_801F0330 starts as 0x801B89E0, inside the file's bytes. Natively the
// buffer is larger (8-byte primitive tags) and would overwrite the bytes
// after it, so it has its own storage.
static KujataWaveBuffer s_KujataWave;
#endif
extern s32 D_801F04B0;
typedef struct {
    SVECTOR normal;
    VECTOR delta;
} KujataDirectionScratch;
extern SpriteRenderDesc D_801F0278;
extern KujataDirectionScratch* D_801F0284;
extern KujataDirectionScratch* D_801F0388;
KujataParticle* func_801B666C(SVECTOR* position);
void func_801B3878(MATRIX* matrix, RECT* rect);
void func_801B7CFC(void);
void func_801B8280(void);
void func_801B68C4(void);
void func_801B5AE0(void);
void func_801B62C0(void);
typedef struct {
    /* 0x00 */ VECTOR scale;
    /* 0x10 */ MATRIX matrix;
} KujataScaledMatrix; // size:0x30
typedef struct {
    /* 0x00 */ u8 selector;
    /* 0x01 */ u8 noiseIndex;
    /* 0x02 */ u8 stateIndex;
    /* 0x03 */ u8 pad03;
    /* 0x04 */ s16 value04;
    /* 0x06 */ u16 value06;
    /* 0x08 */ s16 value08;
    /* 0x0A */ s16 value0A;
    /* 0x0C */ u16 value0C;
    /* 0x0E */ u16 value0E;
    /* 0x10 */ u16 value10;
    /* 0x12 */ u16 pad12;
} KujataWaveRecord; // size:0x14
typedef struct {
    /* 0x00 */ u16 phase00;
    /* 0x02 */ u16 phase02;
    /* 0x04 */ u16 value04;
    /* 0x06 */ u16 phase06;
    /* 0x08 */ u16 value08;
    /* 0x0A */ u16 phase0A;
} KujataWaveState; // size:0x0C
extern s32 D_801F0090;
extern KujataWaveRecord D_801F0510[];
extern KujataWaveState D_801F10C8[];
extern ModelRenderDesc D_801F0244;
extern KujataScaledMatrix* D_801F0254;
extern KujataScaledMatrix* D_801F0268;
extern KujataScaledMatrix* D_801F0220;
extern ModelRenderDesc D_801F0210;
extern KujataScaledMatrix* D_801F031C;
extern ModelRenderDesc D_801F030C;
extern s16 D_801F0292;
extern s16 D_801F02A2;
extern MATRIX D_801F02A8;
extern MATRIX D_801F02C8;
extern MATRIX D_801F02E8;
extern KujataScaledMatrix* D_801F0308;
extern s32 D_801F18C0;
typedef struct {
    /* 0x00 */ SVECTOR rotation;
    /* 0x08 */ VECTOR scale;
    /* 0x18 */ MATRIX matrix;
    /* 0x38 */ MATRIX rotationMatrix;
} KujataRenderData; // size:0x58
extern KujataRenderData* D_801F01D4;
extern KujataRenderData* D_801F020C;
extern s32 D_801F04F4;
extern s32 D_801F04F8;
typedef struct {
    /* 0x0000 */ SVECTOR points[280];
    /* 0x08C0 */ SVECTOR matrixValues[840];
    /* 0x2300 */ s16 textureValues[840];
} KujataOutputBuffer; // size:0x2990
extern KujataOutputBuffer D_801B92A0;
extern u16 D_801F01BC[];
extern SVECTOR D_801F04B4;
extern SVECTOR D_801F04BC;

extern s32 D_801DBAF0;
extern u8 D_801DBAF4[];
extern VECTOR* D_801F0208;
typedef struct {
    s16 vertex[3];
    s16 brightness;
    u32 uv0Clut;
    u16 uv1;
    u16 uv2;
} KujataFragmentFace;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad0C;
    s32 flag;
} KujataEventPosition;
extern s16 D_80153BBE[];
extern CVECTOR D_801F03C0;
extern CVECTOR D_801F03C4;
extern CVECTOR D_801F03C8;
extern SVECTOR D_801F03CC;
extern KujataEventPosition* D_801F03D4;

void* func_801B1AF4(ModelRenderDesc* desc, u32* ot, s32 otLen, void* prim, MATRIX* offsets, s32 textureCoordinates,
                    s16 scale, s16 fade, MATRIX* viewMatrix, MATRIX* rotationMatrix);
void* func_801B2250(ModelRenderDesc* desc, u32* ot, s32 otLen, void* prim, u32* offsets, s16 scale, s16 glow,
                    MATRIX* viewMatrix, MATRIX* rotationMatrix);
void* func_801B1348(ModelRenderDesc* desc, u32* ot, s32 otLen, void* prim, s32 startPositions, MATRIX* offsets,
                    s32 textureCoordinates, s16 progress, s16 fade, MATRIX* viewMatrix, MATRIX* rotationMatrix);
void func_801B3EA8(void);
void func_801B42B8(void);
void func_801B4D10(void);
void* func_801B292C(
    void* desc, u_long* ot, s32 otLen, void* prim, u_long* ot2, s32 scale, MATRIX* mtx, MATRIX* rotMtx, s32* extra);

EffectModel* func_801B0040(s32 targetMask, s32 callbackArg) {
    func_801B88A4(targetMask, callbackArg);
    return &D_801DDD1C;
}

MATRIX* func_801B0068(SVECTOR* pos, s32 scale, s32 depthBias) {
    VECTOR normal;
    s32 flag;

    D_801EFCE0.m[0][0] = D_801EFCE0.m[1][1] = D_801EFCE0.m[2][2] = scale;
    SetRotMatrix(&D_801F04C8);
    SetTransMatrix(&D_801F04C8);
    RotTrans(pos, (VECTOR*)D_801EFCE0.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)D_801EFCE0.t, &normal);
        D_801EFCE0.t[0] = ((depthBias * normal.vx) >> 12) + D_801EFCE0.t[0];
        D_801EFCE0.t[1] = ((depthBias * normal.vy) >> 12) + D_801EFCE0.t[1];
        D_801EFCE0.t[2] = ((depthBias * normal.vz) >> 12) + D_801EFCE0.t[2];
    }
    SetRotMatrix(&D_801EFCE0);
    SetTransMatrix(&D_801EFCE0);
    return &D_801EFCE0;
}

static s32 func_801B0184(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801F04FC[-word - 1];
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
            D_801F03F4.ActorIndex = -1;
            D_801F0420.ActorIndex = -1;
            D_801F03F4.FramesLeft = 0;
            D_801F0420.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801F03F4.FramesLeft == 0 || D_801F0420.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801F044C = &D_801F03F4;
                D_801F0450 = &D_801F0420;
            } else {
                D_801F044C = &D_801F0420;
                D_801F0450 = &D_801F03F4;
            }
            D_801F044C->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801F044C->Opcode) {
            case CAM_OP_SET_POS:
                D_801F044C->Pos.vx = *effect->u.camera.Script++;
                D_801F044C->Pos.vy = *effect->u.camera.Script++;
                D_801F044C->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801F044C->FramesLeft = func_801B0184(&effect->u.camera.Script);
                D_801F044C->Step.vx = (*effect->u.camera.Script++ - D_801F044C->Pos.vx) / D_801F044C->FramesLeft;
                D_801F044C->Step.vy = (*effect->u.camera.Script++ - D_801F044C->Pos.vy) / D_801F044C->FramesLeft;
                D_801F044C->Step.vz = (*effect->u.camera.Script++ - D_801F044C->Pos.vz) / D_801F044C->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801F0450->Pos.vx - D_801F044C->Pos.vx;
                delta->vy = D_801F0450->Pos.vy - D_801F044C->Pos.vy;
                delta->vz = D_801F0450->Pos.vz - D_801F044C->Pos.vz;
                D_801F044C->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801F044C->StartPos = D_801F044C->Pos;
                D_801F044C->FramesLeft = func_801B0184(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801F044C->Step.vx = (delta->vx - D_801F044C->Pos.vx) / D_801F044C->FramesLeft;
                D_801F044C->Step.vy = (delta->vy - D_801F044C->Pos.vy) / D_801F044C->FramesLeft;
                D_801F044C->Step.vz = (delta->vz - D_801F044C->Pos.vz) / D_801F044C->FramesLeft;
                if (D_801F0450->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801F0450->Pos.vx + D_801F0450->Step.vx * D_801F0450->FramesLeft;
                    otherEnd->vy = D_801F0450->Pos.vy + D_801F0450->Step.vy * D_801F0450->FramesLeft;
                    otherEnd->vz = D_801F0450->Pos.vz + D_801F0450->Step.vz * D_801F0450->FramesLeft;
                } else {
                    otherEnd->vx = D_801F0450->Pos.vx;
                    otherEnd->vy = D_801F0450->Pos.vy;
                    otherEnd->vz = D_801F0450->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801F044C->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801F044C->u.dolly.Distance) /
                    D_801F044C->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801F044C->FramesLeft = func_801B0184(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801F044C->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801F044C->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801F044C->Pos.vz;
                D_801F044C->StartPos.vx = ((delta->vx - D_801F044C->Step.vx * D_801F044C->FramesLeft) * 2) /
                                          (D_801F044C->FramesLeft * D_801F044C->FramesLeft);
                D_801F044C->StartPos.vy = ((delta->vy - D_801F044C->Step.vy * D_801F044C->FramesLeft) * 2) /
                                          (D_801F044C->FramesLeft * D_801F044C->FramesLeft);
                D_801F044C->StartPos.vz = ((delta->vz - D_801F044C->Step.vz * D_801F044C->FramesLeft) * 2) /
                                          (D_801F044C->FramesLeft * D_801F044C->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801F044C->FramesLeft = func_801B0184(&effect->u.camera.Script);
                D_801F044C->Curve = *effect->u.camera.Script++;
                D_801F044C->u.ease.Progress = 0;
                D_801F044C->StartPos.vx = D_801F044C->Pos.vx;
                D_801F044C->StartPos.vy = D_801F044C->Pos.vy;
                D_801F044C->StartPos.vz = D_801F044C->Pos.vz;
                D_801F044C->u.ease.ProgressStep = 0x1000 / D_801F044C->FramesLeft;
                D_801F044C->Step.vx = *effect->u.camera.Script++ - D_801F044C->Pos.vx;
                D_801F044C->Step.vy = *effect->u.camera.Script++ - D_801F044C->Pos.vy;
                D_801F044C->Step.vz = *effect->u.camera.Script++ - D_801F044C->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801F044C->ActorIndex = *effect->u.camera.Script++;
                if (D_801F044C->ActorIndex == 0) {
                    D_801F044C->ActorIndex = effect->Scale;
                }
                D_801F044C->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801F044C->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 9:
                D_801F044C->FramesLeft = func_801B0184(&effect->u.camera.Script);
                break;
            case 8:
                D_80162084 = *effect->u.camera.Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801F044C = &D_801F03F4;
        D_801F0450 = &D_801F0420;
        for (i = 0; i < 2; i++) {
            switch (D_801F044C->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801F044C->Step.vx += D_801F044C->StartPos.vx;
                D_801F044C->Step.vy += D_801F044C->StartPos.vy;
                D_801F044C->Step.vz += D_801F044C->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801F044C->Pos.vx += D_801F044C->Step.vx;
                D_801F044C->Pos.vy += D_801F044C->Step.vy;
                D_801F044C->Pos.vz += D_801F044C->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801F044C->StartPos.vx += D_801F044C->Step.vx;
                D_801F044C->StartPos.vy += D_801F044C->Step.vy;
                D_801F044C->StartPos.vz += D_801F044C->Step.vz;
                D_801F044C->u.dolly.Distance += D_801F044C->u.dolly.DistanceStep;
                worldPos->vx = D_801F0450->Pos.vx - D_801F044C->StartPos.vx;
                worldPos->vy = D_801F0450->Pos.vy - D_801F044C->StartPos.vy;
                worldPos->vz = D_801F0450->Pos.vz - D_801F044C->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801F044C->Pos.vx = D_801F0450->Pos.vx - ((delta->vx * D_801F044C->u.dolly.Distance) >> 12);
                D_801F044C->Pos.vy = D_801F0450->Pos.vy - ((delta->vy * D_801F044C->u.dolly.Distance) >> 12);
                D_801F044C->Pos.vz = D_801F0450->Pos.vz - ((delta->vz * D_801F044C->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801F044C->u.ease.Progress += D_801F044C->u.ease.ProgressStep;
                t = func_801B01C0(t, D_801F044C->Curve);
                D_801F044C->Pos.vx = D_801F044C->StartPos.vx + ((D_801F044C->Step.vx * t) >> 12);
                D_801F044C->Pos.vy = D_801F044C->StartPos.vy + ((D_801F044C->Step.vy * t) >> 12);
                D_801F044C->Pos.vz = D_801F044C->StartPos.vz + ((D_801F044C->Step.vz * t) >> 12);
                break;
            }
            D_801F044C->FramesLeft--;
            D_801F044C = &D_801F0420;
            D_801F0450 = &D_801F03F4;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801F03F4.Opcode != 9) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801F03F4.ActorIndex == -1) {
                RotTrans(&D_801F03F4.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801F03F4.Pos, worldPos);
                if (D_801F03F4.PartIndex != -1) {
                    BattleGetPartPosition(D_801F03F4.ActorIndex, D_801F03F4.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801F03F4.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801F03F4.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801F03F4.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801F0420.Opcode != 9) {
            if (D_801F0420.ActorIndex == -1) {
                RotTrans(&D_801F0420.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801F0420.Pos, worldPos);
                if (D_801F0420.PartIndex != -1) {
                    BattleGetPartPosition(D_801F0420.ActorIndex, D_801F0420.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801F0420.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801F0420.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801F0420.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801F03F4.Opcode != 9) {
            g_BattleCameraPos = D_801F03F4.Pos;
        }
        if (D_801F0420.Opcode != 9) {
            g_BattleCameraTarget = D_801F0420.Pos;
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

void* func_801B1348(ModelRenderDesc* desc, u32* ot, s32 otLen, void* prim, s32 startPositions, MATRIX* offsets,
                    s32 textureCoordinates, s16 progress, s16 fade, MATRIX* viewMatrix, MATRIX* rotationMatrix) {
    void* cursor;
    KujataFragmentScratch* scratch;
    MATRIX* matrix;
    u8* vertices;
    u8* data;
    u8* entry;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    s32 count;
    s32 index;
    s32 flag;
    s32 depth;
    u16 tpage;
    u32 color;
    POLY_FT3* poly;
    SVECTOR* starts = (SVECTOR*)startPositions;
    SVECTOR* offsetsPtr = (SVECTOR*)offsets;
    u16* extraUvs = (u16*)textureCoordinates;

    SetFarColor(0, 0, 0);
    cursor = prim;
    scratch = (KujataFragmentScratch*)0x1F800300;
    matrix = (MATRIX*)0x1F800328;
    data = (u8*)desc->model;
    index = 0;
    vertices = data + 4;
    entry = vertices + *(s32*)data;
    count = *(s16*)entry;
    entry += 2;
    tpage = desc->tpage | (*(u16*)entry & 0x19F);
    entry += 2;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    poly = cursor;
    for (; index < count; index++) {
        KujataFragmentFace* face = (KujataFragmentFace*)entry;
        scratch->center.vx = (first->vx + second->vx + third->vx) / 3;
        scratch->center.vy = (first->vy + second->vy + third->vy) / 3;
        scratch->center.vz = (first->vz + second->vz + third->vz) / 3;
        scratch->vertices[0].vx = (u16)first->vx - (u16)scratch->center.vx;
        scratch->vertices[0].vy = (u16)first->vy - (u16)scratch->center.vy;
        scratch->vertices[0].vz = (u16)first->vz - (u16)scratch->center.vz;
        scratch->vertices[1].vx = (u16)second->vx - (u16)scratch->center.vx;
        scratch->vertices[1].vy = (u16)second->vy - (u16)scratch->center.vy;
        scratch->vertices[1].vz = (u16)second->vz - (u16)scratch->center.vz;
        scratch->vertices[2].vx = (u16)third->vx - (u16)scratch->center.vx;
        scratch->vertices[2].vy = (u16)third->vy - (u16)scratch->center.vy;
        scratch->vertices[2].vz = (u16)third->vz - (u16)scratch->center.vz;
        rotationMatrix->t[0] =
            (((scratch->center.vx + offsetsPtr->vx) * progress) + (starts->vx * (0x1000 - progress))) >> 12;
        rotationMatrix->t[1] =
            (((scratch->center.vy + offsetsPtr->vy) * progress) + (starts->vy * (0x1000 - progress))) >> 12;
        rotationMatrix->t[2] =
            (((scratch->center.vz + offsetsPtr->vz) * progress) + (starts->vz * (0x1000 - progress))) >> 12;
        offsetsPtr++;
        starts++;
        gte_SetRotMatrix(viewMatrix);
        gte_ldclmv(&rotationMatrix->m[0][0]);
        gte_rtir();
        gte_stclmv(&matrix->m[0][0]);
        gte_ldclmv(&rotationMatrix->m[0][1]);
        gte_rtir();
        gte_stclmv(&matrix->m[0][1]);
        gte_ldclmv(&rotationMatrix->m[0][2]);
        gte_rtir();
        gte_stclmv(&matrix->m[0][2]);
        gte_SetTransMatrix(viewMatrix);
        gte_ldlv0(rotationMatrix->t);
        gte_rtv0tr();
        gte_stlvl(matrix->t);
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        gte_ldv3(&scratch->vertices[0], &scratch->vertices[1], &scratch->vertices[2]);
        gte_rtpt();
        first = (SVECTOR*)(vertices + face[1].vertex[0]);
        second = (SVECTOR*)(vertices + face[1].vertex[1]);
        third = (SVECTOR*)(vertices + face[1].vertex[2]);
        gte_stflg(&flag);
        if (!(flag & 0x60000)) {
            gte_avsz3();
            ((POLY_FT3*)cursor)->tag = 0x07000000;
            PSYZ_TAG_WORD(cursor, 0x07000000);
            gte_stotz(&depth);
            addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), cursor);
            gte_stsxy3(&((POLY_FT3*)cursor)->x0, &((POLY_FT3*)cursor)->x1, &((POLY_FT3*)cursor)->x2);
            poly->tpage = 0x2C;
            color = 0x808080;
            gte_ldrgb(&color);
            gte_lddp((u16)fade);
            gte_dpcs();
            gte_strgb(&color);
            *(u32*)&poly->r0 = color | 0x26000000;
            *(u32*)&poly->u0 = extraUvs[0] | 0x78080000;
            *(u16*)&poly->u1 = extraUvs[1];
            *(u16*)&poly->u2 = extraUvs[2];
            poly++;
            cursor = (u8*)cursor + sizeof(POLY_FT3);
            if (fade != 0) {
                ((POLY_FT3*)cursor)->tag = 0x07000000;
                PSYZ_TAG_WORD(cursor, 0x07000000);
                addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), cursor);
                gte_stsxy3(&((POLY_FT3*)cursor)->x0, &((POLY_FT3*)cursor)->x1, &((POLY_FT3*)cursor)->x2);
                poly->tpage = tpage;
                color = (face->brightness << 8) | face->brightness | (face->brightness << 16);
                gte_ldrgb(&color);
                gte_lddp(0x1000 - fade);
                gte_dpcs();
                gte_strgb(&color);
                *(u32*)&poly->r0 = color | 0x26000000;
                *(u32*)&poly->u0 = face->uv0Clut;
                *(u16*)&poly->u1 = face->uv1;
                *(u16*)&poly->u2 = face->uv2;
                poly++;
                cursor = (u8*)cursor + sizeof(POLY_FT3);
            }
        }
        entry += sizeof(KujataFragmentFace);
        extraUvs += 3;
    }
    return cursor;
}

void* func_801B1AF4(ModelRenderDesc* desc, u32* ot, s32 otLen, void* prim, MATRIX* offsets, s32 textureCoordinates,
                    s16 scale, s16 fade, MATRIX* viewMatrix, MATRIX* rotationMatrix) {
    void* cursor;
    KujataFragmentScratch* scratch;
    MATRIX* matrix;
    u8* vertices;
    u8* data;
    u8* entry;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    s32 count;
    s32 index;
    s32 flag;
    s32 depth;
    u16 tpage;
    u32 color;
    POLY_FT3* poly;
    u16* extraUvs = (u16*)textureCoordinates;

    SetFarColor(0, 0, 0);
    cursor = prim;
    scratch = (KujataFragmentScratch*)0x1F800300;
    matrix = (MATRIX*)0x1F800328;
    data = (u8*)desc->model;
    index = 0;
    vertices = data + 4;
    entry = vertices + *(s32*)data;
    count = *(s16*)entry;
    entry += 2;
    tpage = desc->tpage | (*(u16*)entry & 0x19F);
    entry += 2;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    poly = cursor;
    for (; index < count; index++) {
        KujataFragmentFace* face = (KujataFragmentFace*)entry;
        scratch->center.vx = (first->vx + second->vx + third->vx) / 3;
        scratch->center.vy = (first->vy + second->vy + third->vy) / 3;
        scratch->center.vz = (first->vz + second->vz + third->vz) / 3;
        scratch->vertices[0].vx = (u16)first->vx - (u16)scratch->center.vx;
        scratch->vertices[0].vy = (u16)first->vy - (u16)scratch->center.vy;
        scratch->vertices[0].vz = (u16)first->vz - (u16)scratch->center.vz;
        scratch->vertices[1].vx = (u16)second->vx - (u16)scratch->center.vx;
        scratch->vertices[1].vy = (u16)second->vy - (u16)scratch->center.vy;
        scratch->vertices[1].vz = (u16)second->vz - (u16)scratch->center.vz;
        scratch->vertices[2].vx = (u16)third->vx - (u16)scratch->center.vx;
        scratch->vertices[2].vy = (u16)third->vy - (u16)scratch->center.vy;
        scratch->vertices[2].vz = (u16)third->vz - (u16)scratch->center.vz;
        rotationMatrix->t[0] = scratch->center.vx + ((((SVECTOR*)offsets)->vx * scale) >> 12);
        rotationMatrix->t[1] = scratch->center.vy + ((((SVECTOR*)offsets)->vy * scale) >> 12);
        rotationMatrix->t[2] = scratch->center.vz + ((((SVECTOR*)offsets)->vz * scale) >> 12);
        offsets = (MATRIX*)((u8*)offsets + sizeof(SVECTOR));
        gte_SetRotMatrix(viewMatrix);
        gte_ldclmv(&rotationMatrix->m[0][0]);
        gte_rtir();
        gte_stclmv(&matrix->m[0][0]);
        gte_ldclmv(&rotationMatrix->m[0][1]);
        gte_rtir();
        gte_stclmv(&matrix->m[0][1]);
        gte_ldclmv(&rotationMatrix->m[0][2]);
        gte_rtir();
        gte_stclmv(&matrix->m[0][2]);
        gte_SetTransMatrix(viewMatrix);
        gte_ldlv0(rotationMatrix->t);
        gte_rtv0tr();
        gte_stlvl(matrix->t);
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        gte_ldv3(&scratch->vertices[0], &scratch->vertices[1], &scratch->vertices[2]);
        gte_rtpt();
        first = (SVECTOR*)(vertices + face[1].vertex[0]);
        second = (SVECTOR*)(vertices + face[1].vertex[1]);
        third = (SVECTOR*)(vertices + face[1].vertex[2]);
        gte_stflg(&flag);
        if (!(flag & 0x60000)) {
            gte_avsz3();
            ((POLY_FT3*)cursor)->tag = 0x07000000;
            PSYZ_TAG_WORD(cursor, 0x07000000);
            gte_stotz(&depth);
            addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), cursor);
            gte_stsxy3(&((POLY_FT3*)cursor)->x0, &((POLY_FT3*)cursor)->x1, &((POLY_FT3*)cursor)->x2);
            poly->tpage = tpage;
            color = face->brightness | (face->brightness << 8) | (face->brightness << 16);
            gte_ldrgb(&color);
            gte_lddp((u16)fade);
            gte_dpcs();
            gte_strgb(&color);
            *(u32*)&poly->r0 = color | 0x26000000;
            *(u32*)&poly->u0 = face->uv0Clut;
            *(u16*)&poly->u1 = face->uv1;
            *(u16*)&poly->u2 = face->uv2;
            poly++;
            cursor = (u8*)cursor + sizeof(POLY_FT3);
            if (fade != 0) {
                ((POLY_FT3*)cursor)->tag = 0x07000000;
                PSYZ_TAG_WORD(cursor, 0x07000000);
                addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), cursor);
                gte_stsxy3(&((POLY_FT3*)cursor)->x0, &((POLY_FT3*)cursor)->x1, &((POLY_FT3*)cursor)->x2);
                poly->tpage = 0x2C;
                color = 0x808080;
                gte_ldrgb(&color);
                gte_lddp(0x1000 - fade);
                gte_dpcs();
                gte_strgb(&color);
                *(u32*)&poly->r0 = color | 0x26000000;
                *(u32*)&poly->u0 = extraUvs[0] | 0x78080000;
                *(u16*)&poly->u1 = extraUvs[1];
                *(u16*)&poly->u2 = extraUvs[2];
                poly++;
                cursor = (u8*)cursor + sizeof(POLY_FT3);
            }
        }
        entry += sizeof(KujataFragmentFace);
        extraUvs += 3;
    }
    return cursor;
}

void* func_801B2250(ModelRenderDesc* desc, u32* ot, s32 otLen, void* prim, u32* offsets, s16 scale, s16 glow,
                    MATRIX* viewMatrix, MATRIX* rotationMatrix) {
    void* cursor;
    KujataFragmentScratch* scratch;
    MATRIX* matrix;
    u8* vertices;
    u8* data;
    u8* entry;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    s32 count;
    s32 index;
    s32 flag;
    s32 depth;
    u16 tpage;
    u32 color;

    SetFarColor(0, 0, 0);
    scratch = (KujataFragmentScratch*)0x1F800300;
    matrix = (MATRIX*)0x1F800328;
    data = (u8*)desc->model;
    index = 0;
    vertices = data + 4;
    entry = vertices + *(s32*)data;
    count = *(s16*)entry;
    entry += 2;
    tpage = desc->tpage | (*(u16*)entry & 0x19F);
    entry += 2;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    cursor = prim;
    for (; index < count; index++) {
        KujataFragmentFace* face = (KujataFragmentFace*)entry;
        scratch->center.vx = (first->vx + second->vx + third->vx) / 3;
        scratch->center.vy = (first->vy + second->vy + third->vy) / 3;
        scratch->center.vz = (first->vz + second->vz + third->vz) / 3;
        scratch->vertices[0].vx = (u16)first->vx - (u16)scratch->center.vx;
        scratch->vertices[0].vy = (u16)first->vy - (u16)scratch->center.vy;
        scratch->vertices[0].vz = (u16)first->vz - (u16)scratch->center.vz;
        scratch->vertices[1].vx = (u16)second->vx - (u16)scratch->center.vx;
        scratch->vertices[1].vy = (u16)second->vy - (u16)scratch->center.vy;
        scratch->vertices[1].vz = (u16)second->vz - (u16)scratch->center.vz;
        scratch->vertices[2].vx = (u16)third->vx - (u16)scratch->center.vx;
        scratch->vertices[2].vy = (u16)third->vy - (u16)scratch->center.vy;
        scratch->vertices[2].vz = (u16)third->vz - (u16)scratch->center.vz;
        rotationMatrix->t[0] = scratch->center.vx + ((((SVECTOR*)offsets)->vx * scale) >> 12);
        rotationMatrix->t[1] = scratch->center.vy + ((((SVECTOR*)offsets)->vy * scale) >> 12);
        rotationMatrix->t[2] = scratch->center.vz + ((((SVECTOR*)offsets)->vz * scale) >> 12);
        offsets += 2;
        gte_SetRotMatrix(viewMatrix);
        gte_ldclmv(&rotationMatrix->m[0][0]);
        gte_rtir();
        gte_stclmv(&matrix->m[0][0]);
        gte_ldclmv(&rotationMatrix->m[0][1]);
        gte_rtir();
        gte_stclmv(&matrix->m[0][1]);
        gte_ldclmv(&rotationMatrix->m[0][2]);
        gte_rtir();
        gte_stclmv(&matrix->m[0][2]);
        gte_SetTransMatrix(viewMatrix);
        gte_ldlv0(rotationMatrix->t);
        gte_rtv0tr();
        gte_stlvl(matrix->t);
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        gte_ldv3(&scratch->vertices[0], &scratch->vertices[1], &scratch->vertices[2]);
        gte_rtpt();
        first = (SVECTOR*)(vertices + face[1].vertex[0]);
        second = (SVECTOR*)(vertices + face[1].vertex[1]);
        third = (SVECTOR*)(vertices + face[1].vertex[2]);
        gte_stflg(&flag);
        if (!(flag & 0x60000)) {
            gte_avsz3();
            ((POLY_FT3*)cursor)->tag = 0x07000000;
            PSYZ_TAG_WORD(cursor, 0x07000000);
            gte_stotz(&depth);
            addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), cursor);
            gte_stsxy3(&((POLY_FT3*)cursor)->x0, &((POLY_FT3*)cursor)->x1, &((POLY_FT3*)cursor)->x2);
            ((POLY_FT3*)cursor)->tpage = tpage;
            color = face->brightness | (face->brightness << 8) | (face->brightness << 16);
            gte_ldrgb(&color);
            gte_lddp((u16)glow);
            gte_dpcs();
            gte_strgb(&color);
            *(u32*)&((POLY_FT3*)cursor)->r0 = color | 0x26000000;
            *(u32*)&((POLY_FT3*)cursor)->u0 = face->uv0Clut;
            *(u16*)&((POLY_FT3*)cursor)->u1 = face->uv1;
            *(u16*)&((POLY_FT3*)cursor)->u2 = face->uv2;
            cursor = (u8*)cursor + sizeof(POLY_FT3);
            if (glow != 0 && !(index & 1)) {
                matrix->m[0][0] = matrix->m[1][1] = matrix->m[2][2] = glow * 2;
                matrix->m[1][2] = matrix->m[2][0] = matrix->m[2][1] = 0;
                matrix->m[0][1] = matrix->m[0][2] = matrix->m[1][0] = 0;
                SetRotMatrix(matrix);
                cursor = func_800D4D90(&D_801EFD00, g_cDb->unk70, 12, cursor);
            }
        }
        entry += sizeof(KujataFragmentFace);
    }
    return cursor;
}

void* func_801B292C(
    void* desc, u_long* ot, s32 otLen, void* prim, u_long* ot2, s32 scale, MATRIX* mtx, MATRIX* rotMtx, s32* extra) {
    KujataFragmentScratch* scratch = (KujataFragmentScratch*)0x1F800300;
    MATRIX* matrix = (MATRIX*)0x1F800328;
    MATRIX* localMatrix;
    u8* model;
    u8* vertices;
    ModelTexTri* face;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    SVECTOR* offset;
    SpriteRenderDesc* sprite;
    s32 count;
    s32 i;

    model = *(u8**)desc;
    offset = (SVECTOR*)ot2;
    vertices = model + 4;
    face = (ModelTexTri*)(vertices + *(s32*)model);
    count = *(s16*)face;
    localMatrix = rotMtx;
    i = 0;
    sprite = (SpriteRenderDesc*)extra;
    face = (ModelTexTri*)((u8*)face + 4);
    for (; i < count;) {
        first = (SVECTOR*)(vertices + face->vertex[0]);
        second = (SVECTOR*)(vertices + face->vertex[1]);
        third = (SVECTOR*)(vertices + face->vertex[2]);
        scratch->center.vx = (first->vx + second->vx + third->vx) / 3;
        scratch->center.vy = (first->vy + second->vy + third->vy) / 3;
        scratch->center.vz = (first->vz + second->vz + third->vz) / 3;
        scratch->vertices[0].vx = (u16)first->vx - (u16)scratch->center.vx;
        scratch->vertices[0].vy = (u16)first->vy - (u16)scratch->center.vy;
        scratch->vertices[0].vz = (u16)first->vz - (u16)scratch->center.vz;
        scratch->vertices[1].vx = (u16)second->vx - (u16)scratch->center.vx;
        scratch->vertices[1].vy = (u16)second->vy - (u16)scratch->center.vy;
        scratch->vertices[1].vz = (u16)second->vz - (u16)scratch->center.vz;
        scratch->vertices[2].vx = (u16)third->vx - (u16)scratch->center.vx;
        scratch->vertices[2].vy = (u16)third->vy - (u16)scratch->center.vy;
        scratch->vertices[2].vz = (u16)third->vz - (u16)scratch->center.vz;
        localMatrix->t[0] = ((scratch->center.vx + offset->vx) * (s16)scale) >> 12;
        localMatrix->t[1] = ((scratch->center.vy + offset->vy) * (s16)scale) >> 12;
        localMatrix->t[2] = ((scratch->center.vz + offset->vz) * (s16)scale) >> 12;
        offset += 2;
        gte_SetRotMatrix(mtx);
        gte_ldclmv(&localMatrix->m[0][0]);
        gte_rtir();
        gte_stclmv(&matrix->m[0][0]);
        gte_ldclmv(&localMatrix->m[0][1]);
        gte_rtir();
        gte_stclmv(&matrix->m[0][1]);
        gte_ldclmv(&localMatrix->m[0][2]);
        gte_rtir();
        gte_stclmv(&matrix->m[0][2]);
        gte_SetTransMatrix(mtx);
        gte_ldlv0(localMatrix->t);
        gte_rtv0tr();
        gte_stlvl(matrix->t);
        matrix->m[0][0] = matrix->m[1][1] = matrix->m[2][2] = 0x2000;
        matrix->m[1][2] = matrix->m[2][0] = matrix->m[2][1] = 0;
        matrix->m[0][1] = matrix->m[0][2] = matrix->m[1][0] = 0;
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        face++;
        face++;
        i += 2;
        prim = func_800D4D90(sprite, g_cDb->unk70, 12, prim);
    }
    return prim;
}

void* func_801B2DB8(ModelRenderDesc* desc, u_long* ot, s32 otLen, void* prim) {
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

void func_801B3878(MATRIX* matrix, RECT* rect) {
    MATRIX matrixScratch;
    s32 oldOffsetX;
    s32 oldOffsetY;
    SVECTOR center;
    SVECTOR vertex1;
    SVECTOR vertex2;
    s32 depthCue;
    s32 flag;
    KujataRingPrimitive* primitive;
    KujataRingPrimitive* primitiveToAdd;
    s32 angle;
    s32 nextAngle;
    s32 index;
    s32 width;
    s32 height;
    s32 drawMode;
    s16 packedUv;
    KujataTextureSize* sizePacket;

    SetDrawEnv(&D_801F0454, &g_db[g_dbIndex ^ 1].draw);
    AddPrim(&g_cDb->unk4080[1], &D_801F0454);
    ReadGeomOffset(&oldOffsetX, &oldOffsetY);
    width = (u16)rect->w;
    height = (u16)rect->h;
    SetGeomOffset(
        (s32)((s16)width + ((u32)(width << 16) >> 31)) >> 1, (s32)((s16)height + ((u32)(height << 16) >> 31)) >> 1);
    if (D_801EFCA8.vy == 0) {
        D_801EFD3C.t[2] = D_801EFC88.t[2] - 0x1388;
    } else {
        D_801EFD3C.t[2] = D_801EFC88.t[2] + 0x1388;
    }
    CompMatrix(matrix, &D_801EFD3C, &matrixScratch);
    SetRotMatrix(&matrixScratch);
    SetTransMatrix(&matrixScratch);
    index = 0;
    packedUv = -0xC81;
    primitive = (KujataRingPrimitive*)D_80163C74;
    nextAngle = 0x100;
    center.vz = 0;
    center.vx = 0;
    center.vy = 0;
    vertex2.vy = 0;
    vertex1.vy = 0;
    for (; index < 0x10; primitive++, nextAngle += 0x100, index++) {
        angle = index << 8;
        vertex1.vx = (s16)((u32)(rsin(angle) * 0xE1) >> 10);
        vertex1.vz = (s16)((u32)(rcos(angle) * 0xE1) >> 10);
        vertex2.vx = (s16)((u32)(rsin(nextAngle) * 0xE1) >> 10);
        vertex2.vz = (s16)((u32)(rcos(nextAngle) * 0xE1) >> 10);
        RotTransPers3(&center, &vertex1, &vertex2, &primitive->vertex0, &primitive->vertex1, &primitive->vertex2,
                      &depthCue, &flag);
        primitiveToAdd = primitive;
        primitive->tag = 0x07000000;
        PSYZ_TAG_WORD(primitive, 0x07000000);
        primitive->code = 0x26000000;
        primitive->uv2 = packedUv;
        primitive->uv1 = packedUv;
        primitive->uv0 = packedUv;
        primitive->tpage = 0x130;
        AddPrim(&g_cDb->unk4080[1], primitiveToAdd);
    }
    D_80163C74 = primitive;
    drawMode = 0x20;
    BattleAddDrawModePrim(&g_cDb->unk4080[1], drawMode);
    D_80163C74 = func_801B2DB8(&D_801EFD1C, &g_cDb->unk4080[1], 0, D_80163C74);
    drawMode = 0x40;
    BattleAddDrawModePrim(&g_cDb->unk4080[1], drawMode);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801EFD0C.model = D_8016209C;
    D_80163C74 = func_801B2DB8(&D_801EFD0C, &g_cDb->unk4080[1], 0, D_80163C74);
    SetGeomOffset(oldOffsetX, oldOffsetY);
    sizePacket = &D_801EFD38;
    D_801EFD38.width = (u16)rect->w;
    D_801EFD38.height = (u16)rect->h;
    AddPrim(&g_cDb->unk4080[1], PS1_PRIM((TILE*)((u8*)sizePacket - 0xC)));
    SetDrawArea(&D_801F0494, rect);
    AddPrim(&g_cDb->unk4080[1], &D_801F0494);
    D_801F04AC.vx = (u16)rect->x;
    D_801F04AC.vy = (u16)rect->y;
    SetDrawOffset(&D_801F04A0, &D_801F04AC);
    AddPrim(&g_cDb->unk4080[1], &D_801F04A0);
}

void DpqColor(SVECTOR* in, s16 dq, CVECTOR* out);
extern u8 D_800F5B70;
extern u8 D_800F5B71;
extern u8 D_800F5B72;

void func_801B3C60(void) {
    Choco0Data* effect;
    CVECTOR color;
    s16 sum;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        sum = (u16)effect->u.stars.unk0C + (u16)effect->u.stars.Angle;
        effect->u.stars.unk0C = sum;
        if (sum >= 0x1000) {
            effect->u.stars.unk0C = 0x1000;
            effect->StartFrame = -1;
        }
        SetFarColor(((u8*)&effect->Pos.vz)[0], ((u8*)&effect->Pos.vz)[1], ((u8*)&effect->Pos.vz)[2]);
        DpqColor(&effect->Pos, effect->u.stars.unk0C, &color);
        D_800F5B70 = color.r;
        D_800F5B71 = color.g;
        D_800F5B72 = color.b;
    }
}

// Alignment 1 preserves the original unaligned 4-byte copy.
typedef struct {
    u8 bytes[4];
} Unaligned4;

void func_801B3D20(void* src, s32 divisor) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B3C60)];
    ((u8*)&effect->Pos)[0] = D_800F5B70;
    ((u8*)&effect->Pos)[1] = D_800F5B71;
    ((u8*)&effect->Pos)[2] = D_800F5B72;
    *(Unaligned4*)&effect->Pos.vz = *(Unaligned4*)src;
    effect->u.velocity.vx = 0;
    effect->u.velocity.vy = 0x1000 / divisor;
}

void func_801B3DE4(void) {
    Choco0Data* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B0068(&effect->Pos, effect->Scale, -1000);
    D_801F00A0[0] = effect->AnimationFrame | 0x8000;
    desc = (SpriteRenderDesc*)((u8*)D_801F00A0 - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801DDC58[0]) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B3EA8(void) {
    u16 wavePositions[0x96][4];
    Choco0Data* particle;
    s32 index;
    KujataWaveRecord* record;
    s16 halfWidth;
    u16 selectedY;
    u16 selectedZ;
    s32 sineValue;
    s32 cosineValue;
    s32 randomValue;
    s32 x;
    s32 uvOffset;
    u8 selector;
    KujataWaveQuad* primitiveToAdd;
    KujataWaveQuad* primitive;

    primitive = D_80163C74;
    SetRotMatrix(&D_801F04C8);
    SetTransMatrix(&D_801F04C8);
    record = D_801F0510;
    for (index = 0; index < D_801F0090;) {
        sineValue = rsin(record->value08);
        wavePositions[index][0] = (u16)(record->value0C + (((s32)(sineValue * record->value04)) >> 12) +
                                        (((s32)(rsin(record->value0A) * record->value04)) >> 12));
        wavePositions[index][1] = record->value0E;
        cosineValue = rcos(record->value08);
        wavePositions[index][2] = (u16)(record->value10 + (((s32)(cosineValue * record->value04)) >> 12) +
                                        (((s32)(rcos(record->value0A) * record->value04)) >> 12));
        selector = record->selector;
        if (selector != 0) {
            u16* selectedPosition = wavePositions[selector];

            halfWidth = (s16)record->value06 / 2;
            D_801F01B4->vertices[0].vx = selectedPosition[0] - halfWidth;
            D_801F01B4->vertices[1].vx = D_801F01B4->vertices[0].vx + record->value06;
            selectedY = selectedPosition[1];
            D_801F01B4->vertices[1].vy = selectedY;
            D_801F01B4->vertices[0].vy = selectedY;
            selectedZ = selectedPosition[2];
            D_801F01B4->vertices[1].vz = selectedZ;
            D_801F01B4->vertices[0].vz = selectedZ;
            halfWidth = (s16)record->value06 / 2;
            x = wavePositions[index][0] - halfWidth;
            D_801F01B4->vertices[2].vx = x;
            D_801F01B4->vertices[3].vx = x + record->value06;
            selectedY = wavePositions[index][1];
            D_801F01B4->vertices[3].vy = selectedY;
            D_801F01B4->vertices[2].vy = selectedY;
            selectedZ = wavePositions[index][2];
            D_801F01B4->vertices[3].vz = selectedZ;
            D_801F01B4->vertices[2].vz = selectedZ;
            D_801F01B4->averageDepth = RotAverage4(
                &D_801F01B4->vertices[0], &D_801F01B4->vertices[1], &D_801F01B4->vertices[2], &D_801F01B4->vertices[3],
                &primitive->vertex0, &primitive->vertex1, &primitive->vertex2, &primitive->vertex3,
                &D_801F01B4->depthCue, (long*)&D_801F01B4->flags);
            if (!(D_801F01B4->flags & 0x60000)) {
                uvOffset = record->noiseIndex << 3;
                primitiveToAdd = primitive;
                primitive->tag = 0x09000000;
                PSYZ_TAG_WORD(primitive, 0x09000000);
                primitive->code = 0x2E808080;
                primitive->uv0Clut = *(u16*)((u8*)D_801F00B4 + uvOffset + 0) | 0x78080000;
                primitive->uv1Tpage = *(u16*)((u8*)D_801F00B4 + uvOffset + 2) | 0x2C0000;
                primitive->uv2 = *(u16*)((u8*)D_801F00B4 + uvOffset + 4);
                primitive->uv3 = *(u16*)((u8*)D_801F00B4 + uvOffset + 6);
                primitive++;
                AddPrim(&g_cDb->unk70[D_801F01B4->averageDepth >> 2], primitiveToAdd);
            }
        }
        if (record->pad03 != 0 && D_80062D98 == 0) {
            if (((record->pad03 & 0x7F) % 3) == 0) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B3DE4)];
                particle->Pos.vx = (D_801F01B4->vertices[2].vx + D_801F01B4->vertices[3].vx) / 2;
                particle->Pos.vy = D_801F01B4->vertices[2].vy;
                particle->Pos.vz = D_801F01B4->vertices[2].vz;
                randomValue = rand();
                particle->Scale = (randomValue % 0x1000) + 0x6000;
            }
            record->pad03 = (record->pad03 + 1) | 0x80;
        }
        record++;
        index++;
    }
    D_80163C74 = primitive;
}

void func_801B42B8(void) {
    KujataWaveRecord* record;
    KujataWaveRecord* linkedRecord;
    KujataWaveState* state;
    s32 i;
    s32 randomValue;
    s32 baseValue;
    s16 phase;

    record = &D_801F0510[D_801F0090];
    for (i = 0; i < D_801F0090; i++) {
        record--;
        if (record->selector == 0) {
            state = &D_801F10C8[record->stateIndex];
            randomValue = rand();
            baseValue = state->phase00 - 0x100;
            state->phase00 = baseValue + randomValue % 0x200;
            randomValue = rand();
            baseValue = state->phase02 - 0x100;
            state->phase02 = baseValue + randomValue % 0x200;
            randomValue = rand();
            baseValue = state->phase06 - 0x100;
            phase = baseValue + randomValue % 0x200;
            state->phase06 = phase;
            state->value04 += ((s32)(rsin(phase) << 8) >> 12);
            randomValue = rand();
            baseValue = state->phase0A - 0x10;
            phase = baseValue + randomValue % 0x20;
            state->phase0A = phase;
            state->value08 += ((s32)(rsin(phase) << 8) >> 12);
            record->noiseIndex = rand() & 0xF;
            record->value08 += ((s32)(rsin((s16)state->phase00) << 8) >> 12);
            record->value0A += ((s32)(rsin((s16)state->phase02) << 8) >> 12);
            record->value04 = (((s32)rsin((s16)state->value04) * 0xFA) >> 12) + 0xFA;
            record->value06 = (((s32)rsin((s16)state->value08) * 0x96) >> 12) + 0x546;
        } else {
            linkedRecord = &D_801F0510[record->selector];
            record->value08 = linkedRecord->value08;
            record->value0A = linkedRecord->value0A;
            record->value04 = linkedRecord->value04 + 0x64;
            record->value06 = linkedRecord->value06;
            record->noiseIndex = (record->noiseIndex & 0x10) | (linkedRecord->noiseIndex & 0xF);
        }
    }
}

void func_801B4570(void) {
    Choco0Data* effect;
    KujataWaveRecord* record;
    KujataWaveState* state;
    s32 i;
    s32 index;
    s32 stateIndex;
    s16 animationFrame;
    s32 nextIndex;
    s32 rotationAngle;
    s32 randomTurn;
    s32 turn;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 != 0) {
        return;
    }
    animationFrame = effect->AnimationFrame;
    record = &D_801F0510[D_801F0090];
    if (animationFrame == 0) {
        record->selector = 0;
        record->noiseIndex = (rand() & 0xF) + 0x10;
        record->stateIndex = *(u8*)&D_801F0094;
        record->value0C = (u16)effect->Pos.vx;
        record->value0E = (u16)effect->Pos.vy;
        record->value10 = (u16)effect->Pos.vz;
        record->value0A = 0;
        record->value08 = 0;
        record->value04 = rand() % 500;
        record->value06 = (rand() % 300) + 0x4B0;
        record->pad03 = 0;
        index = D_801F0090;
        stateIndex = D_801F0094;
        D_801F0090 = index + 1;
        D_801F0094 = stateIndex + 1;
        record++;
        state = &D_801F10C8[stateIndex];
        state->phase02 = 0;
        state->phase00 = 0;
        state->phase06 = 0;
        state->phase0A = 0;
        effect->StartFrame = index;
    }
    i = 0;
    do {
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->u.velocity.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->u.velocity.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->u.velocity.vz;
        effect->u.velocity.vx = ((s32)effect->u.velocity.vx * 7) >> 3;
        effect->u.velocity.vz = ((s32)effect->u.velocity.vz * 7) >> 3;
        record->selector = (u8)effect->StartFrame;
        record->noiseIndex = (rand() & 0xF) | 0x10;
        record->value0C = (u16)effect->Pos.vx;
        record->value0E = (u16)effect->Pos.vy;
        record->value10 = (u16)effect->Pos.vz;
        record->value0A = 0;
        record->value08 = 0;
        record->value04 = rand() % 500;
        record->value06 = (rand() % 300) + 0x4B0;
        record->pad03 = 0;
        D_801F0510[effect->StartFrame].noiseIndex &= 0xF;
        nextIndex = D_801F0090++;
        animationFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animationFrame;
        effect->StartFrame = nextIndex;
        if (animationFrame >= 0xE) {
            effect->StartFrame = -1;
            return;
        }
        if (--effect->unk16 == 0) {
            if (effect->AnimationFrame == 0xA) {
                record->noiseIndex &= 0xF;
                record->pad03 = 0x80;
            }
            randomTurn = rand() % (0xE - effect->AnimationFrame);
            turn = ++randomTurn;
            for (i = 0; i < randomTurn + 1; i++) {
                effect->StartFrame = D_801F0510[effect->StartFrame].selector;
            }
            effect->Pos.vx = D_801F0510[effect->StartFrame].value0C;
            effect->Pos.vy = D_801F0510[effect->StartFrame].value0E;
            effect->Pos.vz = D_801F0510[effect->StartFrame].value10;
            D_801F01B8->delta.vx = (u16)effect->Pos.vx - D_801F0510[D_801F0510[effect->StartFrame].selector].value0C;
            D_801F01B8->delta.vy = (u16)effect->Pos.vy - D_801F0510[D_801F0510[effect->StartFrame].selector].value0E;
            D_801F01B8->delta.vz = (u16)effect->Pos.vz - D_801F0510[D_801F0510[effect->StartFrame].selector].value10;
            D_801F01B8->rotation.vx = 0;
            D_801F01B8->rotation.vy = 0;
            rotationAngle = (rand() % 384) + 0x80;
            D_801F01B8->rotation.vz = rotationAngle;
            if (D_801F01B8->delta.vx < 0) {
                D_801F01B8->rotation.vz = -rotationAngle;
            }
            RotMatrixYXZ(&D_801F01B8->rotation, &D_801F01B8->matrix);
            ApplyMatrixSV(&D_801F01B8->matrix, &D_801F01B8->delta, &effect->u.velocity);
            effect->unk16 = turn;
        }
        record++;
        i++;
    } while (i < 2);
}

void func_801B4570(void);

void func_801B4B88(void) {
    Choco0Data* effect;
    Choco0Data* cursor;
    s32 i;
    s32 radius;
    s32 seed;
    s32 base;
    s32 frame;

    cursor = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        i = 0;
        do {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B4570)];
            effect->Pos.vz = 0;
            effect->Pos.vx = 0;
            effect->Pos.vy = -10000;
            seed = rand();
            base = D_801F04B0 + 0x200;
            D_801F04B0 = base + (seed & 0x3FF);
            radius = (rand() % 700) + 100;
            effect->u.stars.unk0C = (radius * rsin(D_801F04B0)) >> 12;
            effect->u.stars.Angle = 1000;
            ((s16*)&effect->u.camera.SceneMatrix)[0] = (radius * rcos(D_801F04B0)) >> 12;
            effect->unk16 = 10;
            frame = (u16)cursor->StartFrame - 1;
            cursor->StartFrame = frame;
            if ((s16)frame == 0) {
                cursor->StartFrame = -1;
                return;
            }
            i++;
        } while (i < 2);
        cursor->AnimationFrame++;
    }
}

void func_801B4D10(void) {
    SVECTOR unused[150]; // Preserve the original stack frame size.
    SVECTOR* matrixValues;
    SVECTOR* sourceValues;
    KujataWaveRecord* record;
    SVECTOR* points;
    SVECTOR* pointsBase;
    SVECTOR* matrixBase;
    s16* textureBase;
    s16* textureValues;
    u16* palette;
    u16* paletteCursor;
    s32 recordIndex;
    s32 recordOffset;
    s32 pointIndex;
    s32 colorIndex;
    s32 amplitude;
    s32 sine;
    s32 secondSine;
    s32 cosine;
    s32 secondCosine;
    s32 color;

    pointsBase = D_801B92A0.points;
    matrixBase = pointsBase + 280;
    textureBase = (s16*)(pointsBase + 1120);
    D_801F04B4.vy = -600;
    D_801F04B4.pad = 600;
    D_801F04BC.vx = -1000;
    sourceValues = (SVECTOR*)D_801F04EC;
    D_801F04B4.vx = 0;
    D_801F04B4.vz = 0;
    D_801F04BC.vy = -500;
    D_801F04BC.vz = 0;
    D_801F04BC.pad = -500;
    D_801F04F4 = (s32)pointsBase;
    D_801F04F8 = (s32)textureBase;
    D_801F04F0 = (MATRIX*)matrixBase;
    points = pointsBase;
    matrixValues = matrixBase;
    textureValues = textureBase;
    record = D_801F0510;
    for (recordIndex = 0; recordIndex < D_801F0090; recordIndex++) {
        recordOffset = recordIndex * sizeof(KujataWaveRecord);
        if (record->selector != 0) {
            pointIndex = 0;
            palette = D_801F01BC;
            for (; pointIndex < 2; pointIndex++) {
                sine = rsin(record->value08);
                secondSine = rsin(record->value0A);
                amplitude = record->value04;
                points->vx = record->value0C + ((sine * amplitude) >> 12) + ((secondSine * amplitude) >> 12);
                points->vy = record->value0E;
                cosine = rcos(record->value08);
                secondCosine = rcos(record->value0A);
                amplitude = record->value04;
                points->vz = record->value10 + ((cosine * amplitude) >> 12) + ((secondCosine * amplitude) >> 12);
                matrixValues->vx = sourceValues->vx + ((s32)(points->vx << 10) >> 12);
                matrixValues->vy = sourceValues->vy + ((s32)(points->vy << 10) >> 12);
                matrixValues->vz = sourceValues->vz + ((s32)(points->vz << 10) >> 12);
                color = ((((KujataWaveRecord*)((u8*)D_801F0510 + recordOffset))->noiseIndex & 3) << 6) |
                        ((((KujataWaveRecord*)((u8*)D_801F0510 + recordOffset))->noiseIndex & 4) << 12);
                colorIndex = 0;
                paletteCursor = palette;
                for (; colorIndex < 3; colorIndex++) {
                    *textureValues++ = color + *paletteCursor++;
                }
                points++;
                matrixValues++;
                sourceValues++;
                palette += 3;
            }
        }
        record++;
    }
}

void func_801B500C(void) {
    Choco0Data* effect;
    s32 frame;
    s16 offset;
    s32 progress;
    s32 ease;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0x2D) {
        if (D_80062D98 == 0) {
            func_801B42B8();
        }
        func_801B3EA8();
    } else {
        frame -= 0x2D;
        if (frame < 0xF) {
            if (frame == 0) {
                func_801B4D10();
            }
            offset = 0;
            progress = (frame << 0xC) / 15;
            ease = func_801B01C0(progress, 0x3C0);
            if (progress >= 0x800) {
                offset = progress - 0x800;
            }
            CompMatrix(&D_801F04C8, &D_801EFCC0, &D_801F01D4->matrix);
            D_801F01D4->rotation.vx = 0;
            D_801F01D4->rotation.vy = progress;
            D_801F01D4->rotation.vz = 0;
            RotMatrixYXZ(&D_801F01D4->rotation, &D_801F01D4->rotationMatrix);
            D_801F01D4->scale.vx = D_801F01D4->scale.vy = D_801F01D4->scale.vz = 0x1000;
            ScaleMatrix(&D_801F01D4->rotationMatrix, &D_801F01D4->scale);
            D_80163C74 = func_801B1348(D_801EFCB0, g_cDb->unk70, 0xC, D_80163C74, D_801F04F4, D_801F04F0, D_801F04F8,
                                       (s16)ease, offset, &D_801F01D4->matrix, &D_801F01D4->rotationMatrix);
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B521C(void) {
    Choco0Data* effect;
    s32 frame;
    s32 scale;
    s32 unused[2];

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame <= 0) {
        scale = (effect->Scale * (frame << 12)) >> 12;
        D_801F01D8.color = 0;
    } else {
        frame--;
        if (frame < 2) {
            scale = effect->Scale;
            frame = (frame << 12) >> 1;
            D_801F01D8.color = frame;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    D_801F01E8.m[0][0] = D_801F01E8.m[1][1] = D_801F01E8.m[2][2] = scale;
    D_801F01E8.t[0] = effect->Pos.vx;
    D_801F01E8.t[1] = effect->Pos.vy;
    SetRotMatrix(&D_801F01E8);
    SetTransMatrix(&D_801F01E8);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801F01D8, (u32**)&g_cDb->unk4080[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B536C(void) {
    Choco0Data* effect;
    Choco0Data* source;
    s32 adjustedFrame;

    source = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (source->AnimationFrame >= 10) {
            adjustedFrame = source->AnimationFrame - 10;
            if (adjustedFrame < 0x3E) {
                if (!(adjustedFrame & 1)) {
                    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B521C)];
                    effect->Pos.vx = (rand() % 400) - 200;
                    effect->Pos.vy = (rand() % 400) - 200;
                    effect->Scale = (rand() % 96) + 32;
                }
            } else {
                source->StartFrame = -1;
            }
        }
        source->AnimationFrame = (u16)source->AnimationFrame + 1;
    }
}

void func_801B54CC(void) {
    SVECTOR* output;
    u8* vertices;
    ModelTexTri* triangle;
    Choco0Data* effect;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    s16 count;
    s32 i;
    s32 speed;

    D_801F04EC = D_801B89E0;
    output = (SVECTOR*)D_801F04EC;
    vertices = D_801DBAF4;
    triangle = (ModelTexTri*)(D_801DBAF0 + vertices);
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    count = *(s16*)triangle;
    triangle = (ModelTexTri*)((u8*)triangle + 4);
    for (i = 0; i < count; triangle++, i++, output++) {
        first = (SVECTOR*)(vertices + triangle->vertex[0]);
        second = (SVECTOR*)(vertices + triangle->vertex[1]);
        third = (SVECTOR*)(vertices + triangle->vertex[2]);
        D_801F0208[0].vx = third->vx - second->vx;
        D_801F0208[0].vy = third->vy - second->vy;
        D_801F0208[0].vz = third->vz - second->vz;
        D_801F0208[1].vx = second->vx - first->vx;
        D_801F0208[1].vy = second->vy - first->vy;
        D_801F0208[1].vz = second->vz - first->vz;
        OuterProduct0(&D_801F0208[0], &D_801F0208[1], &D_801F0208[2]);
        while ((u32)(D_801F0208[2].vx + 0x4000) > 0x8000 || (u32)(D_801F0208[2].vy + 0x4000) > 0x8000 ||
               (u32)(D_801F0208[2].vz + 0x4000) > 0x8000) {
            D_801F0208[2].vx >>= 1;
            D_801F0208[2].vy >>= 1;
            D_801F0208[2].vz >>= 1;
        }
        VectorNormal(&D_801F0208[2], &D_801F0208[2]);
        // Named normal scale.
        speed = 2000;
        output->vx = (D_801F0208[2].vx * speed) >> 12;
        output->vy = (D_801F0208[2].vy * speed) >> 12;
        output->vz = (D_801F0208[2].vz * speed) >> 12;
    }
    effect->StartFrame = -1;
}

void func_801B575C(void) {
    Choco0Data* effect;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&D_801F04C8, &D_801EFCC0, &D_801F020C->matrix);
    frame = effect->AnimationFrame;
    if (frame < 15) {
        s32 progress;
        s32 strength;
        s32 rotationAngle;

        progress = (frame << 12) / 15;
        strength = 0x1000 - func_801B01C0(progress, -0x2FF);
        rotationAngle = progress < 0x800 ? 0x800 - progress : 0;
        if (progress >= 0xC00) {
            D_801F020C->rotation.vz = 0;
            D_801F020C->rotation.vy = 0;
            D_801F020C->rotation.vx = 0;
        } else {
            D_801F020C->rotation.vx = 0;
            D_801F020C->rotation.vz = 0;
            D_801F020C->rotation.vy = 0x800 - ((progress << 12) / 3072);
        }
        RotMatrixYXZ(&D_801F020C->rotation, &D_801F020C->rotationMatrix);
        D_801F020C->scale.vx = D_801F020C->scale.vy = D_801F020C->scale.vz = 0x1000;
        ScaleMatrix(&D_801F020C->rotationMatrix, &D_801F020C->scale);
        D_80163C74 = func_801B1AF4(D_801EFCB0, g_cDb->unk70, 12, D_80163C74, D_801F04F0, D_801F04F8, strength,
                                   rotationAngle, &D_801F020C->matrix, &D_801F020C->rotationMatrix);
    } else {
        frame -= 15;
        if (frame < 20) {
            SetRotMatrix(&D_801F020C->matrix);
            SetTransMatrix(&D_801F020C->matrix);
            D_80163C74 = func_800D29D4((ModelRenderDesc*)D_801EFCB0, (u32**)g_cDb->unk70, 12, D_80163C74);
        } else {
            frame -= 20;
            if (frame < 20) {
                s32 progress;
                s32 strength;
                s32 rotationAngle;

                progress = (frame << 12) / 20;
                strength = func_801B01C0(progress, 0x2FF);
                if (progress >= 0x800) {
                    rotationAngle = (progress - 0x800) * 2;
                } else {
                    rotationAngle = 0;
                }
                D_801F020C->rotation.vx = progress;
                D_801F020C->rotation.vy = (s32)(progress << 13) >> 12;
                D_801F020C->rotation.vz = 0;
                RotMatrixYXZ(&D_801F020C->rotation, &D_801F020C->rotationMatrix);
                D_801F020C->scale.vx = D_801F020C->scale.vy = D_801F020C->scale.vz =
                    ((s32)-(rotationAngle << 11) >> 12) + 0x1000;
                ScaleMatrix(&D_801F020C->rotationMatrix, &D_801F020C->scale);
                D_80163C74 = func_801B2250(D_801EFCB0, g_cDb->unk70, 12, D_80163C74, D_801F04EC, (s16)strength,
                                           rotationAngle, &D_801F020C->matrix, &D_801F020C->rotationMatrix);
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B5AE0(void) {
    Choco0Data* effect;
    KujataScaledMatrix* transform;
    s32 frame;
    s32 progress;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    transform = D_801F0220;
    transform->scale.vy = transform->scale.vz = 0x4000;
    frame = effect->AnimationFrame;
    if (frame < 3) {
        progress = (frame << 12) / 3;
        transform->scale.vx = (progress << 14) >> 12;
        D_801F0210.color = 0;
    } else {
        frame -= 3;
        if (frame < 3) {
            transform->scale.vx = 0x4000;
            progress = (frame << 12) / 3;
            D_801F0210.color = progress;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    RotMatrixYXZ(&effect->u.velocity, &D_801F0220->matrix);
    D_801F0220->matrix.t[0] = effect->Pos.vx;
    D_801F0220->matrix.t[1] = effect->Pos.vy;
    D_801F0220->matrix.t[2] = effect->Pos.vz;
    ScaleMatrix(&D_801F0220->matrix, &D_801F0220->scale);
    CompMatrix(&D_801F04C8, &D_801F0220->matrix, &D_801F0220->matrix);
    SetRotMatrix(&D_801F0220->matrix);
    SetTransMatrix(&D_801F0220->matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801F0210, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B5C98(void) {
    Choco0Data* cursor;
    Choco0Data* effect;
    s32 i;
    s16 nextFrame;

    cursor = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (i = 0; i < 3; i++) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B5AE0)];
            effect->Pos.vx = 0;
            effect->Pos.vy = -1000;
            effect->Pos.vz = 0;
            effect->u.velocity.vx = (rand() % 1024) + 0x100;
            effect->u.velocity.vy = rand() & 0xFFF;
            effect->u.velocity.vz = 0;
        }
        nextFrame = (u16)cursor->AnimationFrame + 1;
        cursor->AnimationFrame = nextFrame;
        if (nextFrame >= 5) {
            cursor->StartFrame = -1;
        }
    }
}

void func_801B5D88(void) {
    Choco0Data* effect;
    s32 frame;
    s16 scale;
    s16 color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        color = 0;
        frame = (frame << 12) / 5;
        scale = ((s32)(frame * 0x5800) >> 12) + 0x800;
    } else {
        frame -= 5;
        if (frame < 5) {
            scale = 0x6000;
            frame = (frame << 12) / 5;
            color = frame;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    SetFarColor(0, 0, 0);
    D_801F0224.color = color;
    func_801B0068(&effect->Pos, scale, 0);
    D_80163C74 = func_800D29D4(&D_801F0224, (u32**)&g_cDb->unk4080[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B5EDC(void) {
    Choco0Data* effect;
    s32 frame;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0x19) {
        scale = 0x1000 - func_801B01C0((frame << 12) / 25, -0x180);
    } else {
        effect->StartFrame = -1;
        return;
    }
    CompMatrix(&D_801F04C8, &D_801EFCC0, &D_801F0240->mtx);
    D_801F0240->rot.vx = 0;
    D_801F0240->rot.vy = 0;
    D_801F0240->rot.vz = 0;
    RotMatrixYXZ(&D_801F0240->rot, &D_801F0240->rotMtx);
    D_80163C74 = func_801B292C(D_801EFCB0, g_cDb->unk70, 12, D_80163C74, D_801F04EC, (s16)scale, &D_801F0240->mtx,
                               &D_801F0240->rotMtx, &D_801F0234);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B6034(void) {
    Choco0Data* effect;
    s32 frame;
    s32 scale;
    u16 nextFrame;
    u16 nextAngle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 10) {
        frame = (frame << 12) / 10;
        D_801F0244.color = 0x1000 - frame;
    } else {
        frame -= 10;
        if (frame < 20) {
            D_801F0244.color = 0;
        } else {
            frame -= 20;
            if (frame < 10) {
                frame = (frame << 12) / 10;
                D_801F0244.color = frame;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }

    frame = effect->AnimationFrame;
    if (frame < 10) {
        frame = (frame << 12) / 10;
        scale = (frame * 0x1200) >> 12;
    } else {
        frame -= 10;
        if (frame < 30) {
            scale = 0x1200;
        } else {
            frame -= 30;
            if (frame < 0) {
                // Original dead zero-duration decay branch; the color lifetime ends first.
                frame = DIV_BY_ZERO(frame << 12);
                scale = (-(frame * 0x1200) >> 12) + 0x1200;
            }
        }
    }
    RotMatrixYXZ(&effect->u.velocity, &D_801F0254->matrix);
    D_801F0254->matrix.t[0] = effect->Pos.vx;
    D_801F0254->matrix.t[1] = effect->Pos.vy;
    D_801F0254->matrix.t[2] = effect->Pos.vz;
    D_801F0254->scale.vz = scale;
    D_801F0254->scale.vy = scale;
    D_801F0254->scale.vx = scale;
    ScaleMatrix(&D_801F0254->matrix, &D_801F0254->scale);
    CompMatrix(&D_801F04C8, &D_801F0254->matrix, &D_801F0254->matrix);
    SetRotMatrix(&D_801F0254->matrix);
    SetTransMatrix(&D_801F0254->matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801F0244, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        nextAngle = (u16)effect->u.velocity.vy + 0x50;
        effect->u.velocity.vy = nextAngle;
        effect->AnimationFrame = nextFrame;
    }
}

void func_801B62C0(void) {
    Choco0Data* slot;
    s32 frame;
    s32 phase;
    s32 scale1;
    s32 scale2;
    MATRIX* matrix;
    u16 nextAnimationFrame;
    u16 nextAngle;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = slot->AnimationFrame;
    if (frame < 5) {
        phase = (frame << 12) / 5;
        D_801F0258.color = 0x1000 - phase;
    } else {
        frame -= 5;
        if (frame < 5) {
            D_801F0258.color = 0;
        } else {
            frame -= 5;
            if (frame >= 5) {
                slot->StartFrame = -1;
                return;
            }
            phase = (frame << 12) / 5;
            D_801F0258.color = phase;
        }
    }
    frame = slot->AnimationFrame;
    if (frame < 0xF) {
        phase = (frame << 12) / 15;
        scale1 = (phase << 13) >> 12;
        scale2 = (phase * 3 << 11) >> 12;
    } else if ((frame -= 0xF) < 0) {
        scale1 = 0x2000;
        scale2 = 0x1800;
    }
    RotMatrixYXZ(&slot->u.velocity, &D_801F0268->matrix);
    D_801F0268->matrix.t[0] = slot->Pos.vx;
    D_801F0268->matrix.t[1] = slot->Pos.vy;
    D_801F0268->matrix.t[2] = slot->Pos.vz;
    D_801F0268->scale.vz = scale1;
    D_801F0268->scale.vx = scale1;
    D_801F0268->scale.vy = scale2;
    ScaleMatrix(&D_801F0268->matrix, &D_801F0268->scale);
    matrix = &D_801F0268->matrix;
    CompMatrix(&D_801F04C8, matrix, matrix);
    SetRotMatrix(&D_801F0268->matrix);
    SetTransMatrix(&D_801F0268->matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801F0258, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        nextAnimationFrame = (u16)slot->AnimationFrame + 1;
        nextAngle = (u16)slot->u.stars.Angle + 0x50;
        slot->u.stars.Angle = nextAngle;
        slot->AnimationFrame = nextAnimationFrame;
    }
}

void func_801B6500(void) {
    Choco0Data* cursor;
    Choco0Data* effect;
    s32 angle;
    s32 amplitude;
    s16 nextFrame;

    cursor = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (!(cursor->AnimationFrame & 1)) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B62C0)];
            angle = rand() & 0xFFF;
            amplitude = (rand() % 500) + 1000;
            effect->Pos.vx = (amplitude * rsin(angle)) >> 12;
            effect->Pos.vy = 0;
            effect->Pos.vz = (amplitude * rcos(angle)) >> 12;
            effect->u.velocity.vz = 0;
            effect->u.velocity.vy = 0;
            effect->u.velocity.vx = 0;
        }
        nextFrame = (u16)cursor->AnimationFrame + 1;
        cursor->AnimationFrame = nextFrame;
        if (nextFrame >= 30) {
            cursor->StartFrame = -1;
            cursor->u.stars.Angle += 0x40;
        }
    }
}

static void func_801B6644(void) {
    s32 i;
    for (i = 0; i < 160; i++) {
        D_801F1140[i].Active = 0;
    }
}

KujataParticle* func_801B666C(SVECTOR* position) {
    KujataParticle* particle = &D_801F1140[D_801F026C];
    particle->Active = 1;
    particle->pad02 = 0;
    D_801F026C = (D_801F026C + 1) % 160;
    particle->Pos = *position;
    return particle;
}

typedef struct {
    MATRIX mtx;
    s32 unk20;
    s32 unk24;
    u32 unk28;
    s16 unk2C;
} KujataWorkMatrix;
extern s32 D_801EFC48[];
extern KujataWorkMatrix* D_801F0274;

void func_801B66F8(void) {
    Choco0Data* cursor;
    KujataParticle* particle;
    s16 frame;
    s32 i;
    s32 activeCount;
    u32 color = 0x2E808080;

    activeCount = 0;
    particle = D_801F1140;
    i = 0;
    cursor = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801F0274->mtx.m[2][2] = 0x2800;
    D_801F0274->mtx.m[1][1] = 0x2800;
    D_801F0274->mtx.m[0][0] = 0x2800;
    D_801F0274->mtx.m[2][1] = 0;
    D_801F0274->mtx.m[2][0] = 0;
    D_801F0274->mtx.m[1][2] = 0;
    D_801F0274->mtx.m[1][0] = 0;
    D_801F0274->mtx.m[0][2] = 0;
    D_801F0274->mtx.m[0][1] = 0;
    D_801F0274->unk28 = color;
    D_801F0274->unk2C = 0;
    do {
        if (particle->Active != 0) {
            SetRotMatrix(&D_801F04C8);
            SetTransMatrix(&D_801F04C8);
            RotTrans(&particle->Pos, D_801F0274->mtx.t, &D_801F0274->unk20);
            SetRotMatrix(&D_801F0274->mtx);
            SetTransMatrix(&D_801F0274->mtx);
            D_801F0274->unk24 = D_801EFC48[particle->pad02];
            D_80163C74 = func_800D4D90(&D_801F0274->unk24, g_cDb->unk70, 12, D_80163C74);
            if (D_80062D98 == 0) {
                frame = (u16)particle->pad02 + 1;
                particle->pad02 = frame;
                if (frame >= 0x10) {
                    particle->Active = 0;
                }
                particle->Pos.vy = (u16)particle->Pos.vy - 0x32;
            }
            activeCount += 1;
        }
        particle++;
        i++;
    } while (i < 0xA0);
    if (activeCount == 0) {
        cursor->StartFrame = -1;
    }
}

void func_801B68C4(void) {
    Choco0Data* effect;
    s32 frame;
    s16 startFrame;
    s32 frameScale;
    s32 blendScale;
    s32 inverseScale;
    s32 distance;
    s32 unused[2];

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame % 12;
        if (frame == 0) {
            startFrame = effect->StartFrame;
            if (startFrame >= 3) {
                effect->StartFrame = -1;
                return;
            }
            frameScale = startFrame << 11;
            D_801F0284->delta.vx = -effect->Pos.vx;
            D_801F0284->delta.vy = 0;
            D_801F0284->delta.vz = -0x1388 - effect->Pos.vz;
            distance = SquareRoot0(VectorNormalS(&D_801F0284->delta, &D_801F0284->normal));
            blendScale = 0x2000 - frameScale;
            distance = (distance * blendScale) >> 12;
            inverseScale = 0x1000 - frameScale;
            effect->u.velocity.vx = (effect->u.velocity.vx * inverseScale + D_801F0284->normal.vx * frameScale) >> 12;
            effect->u.velocity.vy = (effect->u.velocity.vy * inverseScale + D_801F0284->normal.vy * frameScale) >> 12;
            effect->u.velocity.vz = (effect->u.velocity.vz * inverseScale + D_801F0284->normal.vz * frameScale) >> 12;
            frameScale = 0x1000 / (3 - effect->StartFrame);
            effect->unk16 = ((distance * frameScale) / 10) >> 12;
            effect->Scale = (rand() % 1000) + 2000;
            effect->StartFrame = (u16)effect->StartFrame + 1;
        }
        if (frame < 10) {
            frameScale = (frame << 12) / 10;
            effect->Pos.vx = (u16)effect->Pos.vx + ((effect->u.velocity.vx * effect->unk16) >> 12);
            effect->Pos.vy = ((-effect->Scale * rsin(frameScale / 2)) >> 12);
            effect->Pos.vz = (u16)effect->Pos.vz + ((effect->u.velocity.vz * effect->unk16) >> 12);
        } else {
            effect->Pos.vy = 0;
        }
        func_801B666C(&effect->Pos);
    }
    func_801B0068(&effect->Pos, 0x2800, 0);
    D_80163C74 = func_800D4D90(&D_801F0278, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B6C18(void) {
    Choco0Data* cursor;
    Choco0Data* effect;
    s32 phase;

    cursor = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B68C4)];
        effect->StartFrame = 0;
        effect->Pos.vz = 0;
        effect->Pos.vy = 0;
        effect->Pos.vx = 0;
        phase = rand() & 0xFFF;
        effect->u.stars.unk0C = rsin(phase);
        effect->u.stars.Angle = 0;
        ((s16*)&effect->u.camera.SceneMatrix)[0] = rcos(phase);

        cursor->AnimationFrame++;
        if (cursor->AnimationFrame >= 10) {
            cursor->StartFrame = -1;
        }
    }
}

void func_801B6CE0(void) {
    Choco0Data* effect;
    s32 frame;
    s32 entryFrames;
    s32 frameProgress;
    s32 progress;
    s32 scale;
    s32 halfProgress;
    s16* phaseValue;
    s16* lastPhase;
    MATRIX* matrix;
    MATRIX* rotationA;
    MATRIX* rotationB;
    ModelRenderDesc* descriptor;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0) {
        frameProgress = frame << 12;
        // Zero entry duration preserves the original divide path.
        entryFrames = 0;
        progress = 0x1000 - frameProgress / entryFrames;
    } else if (frame < 0x14) {
        progress = 0;
    } else {
        frame -= 0x14;
        if (frame >= 0xA) {
            effect->StartFrame = -1;
            return;
        }
        progress = (frame << 12) / 10;
    }

    frame = effect->AnimationFrame;
    if (frame < 0x1E) {
        scale = (func_801B01C0((frame << 12) / 30, 0x2FF) * 0x1400) >> 12;
    } else {
        frame -= 0x1E;
        if (frame < 0) {
            scale = 0x1400;
        }
    }
    SetFarColor(0, 0, 0);
    D_801F18C0 = scale;
    rotationA = &D_801F02A8;
    D_801F0308->scale.vz = scale;
    D_801F0308->scale.vy = scale;
    D_801F0308->scale.vx = scale;
    CompMatrix(&D_801F04C8, rotationA, &D_801F0308->matrix);
    ScaleMatrix(&D_801F0308->matrix, &D_801F0308->scale);
    phaseValue = &D_801F0292;
    matrix = &D_801F0308->matrix;
    *phaseValue = progress;
    SetRotMatrix(matrix);
    matrix = &D_801F0308->matrix;
    SetTransMatrix(matrix);
    descriptor = (ModelRenderDesc*)((u8*)phaseValue - 0xA);
    D_80163C74 = func_800D29D4(descriptor, g_cDb->unk70, 0xC, D_80163C74);

    rotationB = &D_801F02C8;
    CompMatrix(&D_801F04C8, rotationB, &D_801F0308->matrix);
    ScaleMatrix(&D_801F0308->matrix, &D_801F0308->scale);
    halfProgress = progress / 2;
    matrix = &D_801F0308->matrix;
    *phaseValue = halfProgress + 0x800;
    SetRotMatrix(matrix);
    matrix = &D_801F0308->matrix;
    SetTransMatrix(matrix);
    D_80163C74 = func_800D29D4(descriptor, g_cDb->unk70, 0xC, D_80163C74);

    CompMatrix(&D_801F04C8, &D_801F02E8, &D_801F0308->matrix);
    ScaleMatrix(&D_801F0308->matrix, &D_801F0308->scale);
    lastPhase = &D_801F02A2;
    matrix = &D_801F0308->matrix;
    *lastPhase = progress;
    SetRotMatrix(matrix);
    matrix = &D_801F0308->matrix;
    SetTransMatrix(matrix);
    D_80163C74 = func_800D29D4((ModelRenderDesc*)((u8*)lastPhase - 0xA), g_cDb->unk70, 0xC, D_80163C74);

    if (D_80062D98 == 0) {
        RotMatrixY(0x40, rotationA);
        RotMatrixY(-0x40, rotationB);
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B7028(void) {
    Choco0Data* effect;
    KujataScaledMatrix* transform;
    s32 frame;
    s32 progress;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    transform = D_801F031C;
    transform->scale.vy = transform->scale.vz = 0x2000;
    frame = effect->AnimationFrame;
    if (frame < 3) {
        progress = (frame << 12) / 3;
        transform->scale.vx = (progress << 13) >> 12;
        D_801F030C.color = 0;
    } else {
        frame -= 3;
        if (frame < 5) {
            transform->scale.vx = 0x2000;
            progress = (frame << 12) / 5;
            D_801F030C.color = progress;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    RotMatrixYXZ(&effect->u.velocity, &D_801F031C->matrix);
    D_801F031C->matrix.t[0] = (effect->Pos.vx * D_801F18C0) >> 12;
    D_801F031C->matrix.t[1] = 0;
    D_801F031C->matrix.t[2] = ((effect->Pos.vz * D_801F18C0) >> 12) - 5000;
    CompMatrix(&D_801F04C8, &D_801F031C->matrix, &D_801F031C->matrix);
    ScaleMatrix(&D_801F031C->matrix, &D_801F031C->scale);
    SetRotMatrix(&D_801F031C->matrix);
    SetTransMatrix(&D_801F031C->matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801F030C, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B7208(void) {
    Choco0Data* effect;
    Choco0Data* dust;
    s16 frame;
    s32 count;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        count = 0;
        do {
            count += 1;
            dust = &g_BattleEffectSlots[BattleEffectRegister(func_801B7028)];
            angle = rand() & 0xFFF;
            dust->Pos.vx = (s16)((u32)(rsin(angle) * 0x447) >> 0xA);
            dust->Pos.vz = (s16)((u32)(rcos(angle) * 0x447) >> 0xA);
            dust->u.velocity.vx = -0x100;
            dust->u.velocity.vy = (s16)angle;
            dust->u.velocity.vz = 0;
        } while (count <= 0);
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B731C(void) {
    Choco0Data* effect;
    s16 frame;
    s32 scale;
    s32 step;
    s32 unused[2];

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 2) {
        D_801F032A = 0;
        scale = (effect->Scale * (frame << 11)) >> 12;
    } else {
        step = frame - 2;
        if (step < 4) {
            step = (step << 12) / 4;
            D_801F032A = step;
            scale = effect->Scale;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    func_801B0068(&effect->Pos, (s16)scale, 0);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4((ModelRenderDesc*)&D_801F0320, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B7438(void) {
    Choco0Data* effect;
    Choco0Data* dust;
    s16 frame;
    s32 angle;
    s32 seed;
    s32 radius;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if ((effect->AnimationFrame & 1) == 0) {
            dust = &g_BattleEffectSlots[BattleEffectRegister(func_801B731C)];
            angle = rand() & 0xFFF;
            seed = rand();
            radius = (seed % 1000) + 500;
            dust->Pos.vx = (s16)((radius * rsin(angle)) >> 12);
            dust->Pos.vy = (rand() % 1000) - 1000;
            dust->Pos.vz = (s16)((radius * rcos(angle)) >> 12);
            dust->Scale = (rand() % 3584) + 512;
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B75D8(void) {
    MATRIX matrix;

    D_801F0354.m[0][0] = D_801F0354.m[2][2] = D_801EFC88.m[0][0];
    if (D_801EFCA8.vy != 0) {
        D_801F0354.t[2] = D_801EFC88.t[2];
    } else {
        D_801F0354.t[2] = -D_801EFC88.t[2];
    }
    CompMatrix(&D_801F0334, &D_801F0354, &matrix);
    func_801B3878(&matrix, &D_801F0374);
}

void func_801B7668(void) {
    s32 ring;
    s32 segment;
    s32 page;
    s32 innerRadius;
    s32 outerRadius;
    KujataWaveMesh* mesh;
    s32 angle;
    s32 nextAngle;
    s32 radiusStep;
    s32 x;

#ifdef PLATFORM_PSYZ
    D_801F0330 = &s_KujataWave;
#endif
    for (ring = 0; ring < 32; ring++) {
        innerRadius = ring * 4;
        outerRadius = innerRadius + 4;
        if (outerRadius >= 0x80) {
            outerRadius = 0x7F;
        }
        for (segment = 0; segment < 16; segment++) {
            mesh = &D_801F0330->mesh[ring][segment];
            mesh->vertex[0] = &D_801F0330->vertex[ring][segment];
            mesh->vertex[1] = &D_801F0330->vertex[ring][(segment + 1) % 16];
            mesh->vertex[2] = &D_801F0330->vertex[ring + 1][segment];
            mesh->vertex[3] = &D_801F0330->vertex[ring + 1][(segment + 1) % 16];
            angle = segment << 8;
            nextAngle = (segment + 1) << 8;
            for (page = 0; page < 2; page++) {
                mesh->poly[page].tag = 0x09000000;
                PSYZ_TAG_WORD(&mesh->poly[page], 0x09000000);
                mesh->poly[page].u0 = ((innerRadius * rsin(angle)) >> 12) - 0x80;
                mesh->poly[page].v0 = ((innerRadius * rcos(angle)) >> 12) - 0x80;
                mesh->poly[page].u1 = ((innerRadius * rsin(nextAngle)) >> 12) - 0x80;
                mesh->poly[page].v1 = ((innerRadius * rcos(nextAngle)) >> 12) - 0x80;
                mesh->poly[page].u2 = ((outerRadius * rsin(angle)) >> 12) - 0x80;
                mesh->poly[page].v2 = ((outerRadius * rcos(angle)) >> 12) - 0x80;
                mesh->poly[page].u3 = ((outerRadius * rsin(nextAngle)) >> 12) - 0x80;
                mesh->poly[page].v3 = ((outerRadius * rcos(nextAngle)) >> 12) - 0x80;
                mesh->poly[page].tpage = 0x12C;
            }
        }
    }
    for (ring = 0, radiusStep = 0; ring < 33; ring++, radiusStep += 3) {
        if (ring < 32) {
            innerRadius = radiusStep << 7;
        } else {
            innerRadius = 0x2FA0;
        }
        for (segment = 0; segment < 16; segment++) {
            angle = segment << 8;
            x = innerRadius * rsin(angle);
            D_801F0330->vertex[ring][segment].vy = 0;
            D_801F0330->vertex[ring][segment].vx = x >> 12;
            D_801F0330->vertex[ring][segment].vz = ((-innerRadius * rcos(angle)) >> 12) - 0x1388;
        }
    }
}

void func_801B794C(s32 arg0) {
    s32 row;
    s32 src;
    u8* base;
    s32 dst;
    s32 from;
    s32 col;
    u16 temp;
    u8* ptr;

    row = 0x20;
    base = (u8*)D_801F0330;
    src = 0xF80;
    for (; row > 0; row--) {
        col = 0;
        from = src;
        dst = row << 7;
        for (; col < 0x10; col++) {
            temp = *(u16*)(base + from + 2);
            from += 8;
            *(u16*)(base + dst + 2) = temp;
            dst += 8;
        }
        src -= 0x80;
    }
    for (row = 0xF, ptr = (u8*)D_801F0330 + 0x78; row >= 0; row--) {
        *(s16*)(ptr + 2) = arg0;
        ptr -= 8;
    }
}

void func_801B79C0(void) {
    Choco0Data* effect;
    s32 frame;
    s32 cellCount;
    s32 innerCount;
    s32 frameBaseOffset;
    s32 frameOffset;
    s32 cellOffset;
    s32 fraction;
    s32 scale;
    KujataWaveMesh* quad;
    KujataProjectionResult* projection;
    POLY_FT4* packet;
    long average;
    s32 buffer;
    union {
        CVECTOR color;
        u32 tag;
    } color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0xD) {
        if (frame == 0) {
            func_801B75D8();
            func_801B7668();
        }
    } else {
        if (D_80062D98 == 0) {
            frame -= 0xD;
            if (frame < 0x1E) {
                for (cellCount = 0; cellCount < 1; cellCount++) {
                    fraction = ((frame + cellCount) << 12) / 30;
                    scale = ((s32)-(fraction * 0x3E8) >> 12) + 0x3E8;
                    func_801B794C((-(((s32)rsin(fraction * 5) + 0x1000) / 2) * scale) >> 12);
                }
            } else {
                frame -= 0x1E;
                if (frame < 0x20) {
                    for (cellCount = 0; cellCount < 1; cellCount++) {
                        func_801B794C(0);
                    }
                } else {
                    effect->StartFrame = -1;
                    return;
                }
            }
        }

        cellCount = 0;
        frameOffset = 0x1080;
        SetFarColor(D_800F5B70, D_800F5B71, D_800F5B72);
        DpqColor(&D_801F0380, D_800F5B74, &color.color);
        color.tag = (color.tag & 0xFFFFFF) | 0x2C000000;
        SetRotMatrix(&D_801F04C8);
        SetTransMatrix(&D_801F04C8);
        do {
            innerCount = 0;
            frameBaseOffset = frameOffset;
            cellOffset = 0;
            do {
#ifdef PLATFORM_PSYZ
                quad = &D_801F0330->mesh[cellCount][innerCount];
#else
                quad = (KujataWaveMesh*)((u8*)D_801F0330 + frameBaseOffset + cellOffset);
#endif
                buffer = D_801F037C;
                packet = &quad->poly[buffer];
                average = RotAverage4(
                    quad->vertex[0], quad->vertex[1], quad->vertex[2], quad->vertex[3], (long*)&packet->x0,
                    (long*)&packet->x1, (long*)&packet->x2, (long*)&packet->x3, &D_801F0384->depth, &D_801F0384->flags);
                projection = D_801F0384;
                projection->otz = average;
                if (!(projection->flags & 0x60000)) {
                    *(u32*)&quad->poly[D_801F037C].r0 = color.tag;
                    AddPrim(&g_cDb->unk70[projection->otz >> 2], &quad->poly[D_801F037C]);
                }
                cellOffset += 0x60;
                innerCount++;
            } while (innerCount < 0x10);
            cellCount++;
            frameOffset += 0x600;
        } while (cellCount < 0x20);
        D_801F037C ^= 1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B7CFC(void) {
    BattleModel* model;
    Choco0Data* effect;
    s32 distance;
    s32 modelX;
    s32 sceneX;
    s32 sample;
    s32 fraction;
    s32 height;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = &g_BattleModels[effect->StartFrame];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            effect->Pos.vy = model->rootTrans.vy;
            effect->Pos.vx = model->specialFlags;
        }
        D_801F0388->normal.vy = 0;
        D_801F0388->normal.vx = 0;
        D_801F0388->normal.vz = -5000;
        ApplyMatrixSV(&D_801EFC88, &D_801F0388->normal, &D_801F0388->normal);
        modelX = model->rootTrans.vx;
        sceneX = D_801EFC88.t[0];
        D_801F0388->delta.vy = 0;
        D_801F0388->delta.vx = modelX - (D_801F0388->normal.vx + sceneX);
        D_801F0388->delta.vz = model->rootTrans.vz - (D_801F0388->normal.vz + D_801EFC88.t[2]);
        // VectorNormal also returns the squared length.
        distance = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&D_801F0388->delta, &D_801F0388->delta));
        sample = distance / 384;
        fraction = ((distance % 384) << 12) / 384;
        height = (D_801F0330->vertex[sample][0].vy * (0x1000 - fraction) +
                  D_801F0330->vertex[sample + 1][0].vy * fraction) >>
                 12;
        model->rootTrans.vy = height;
        if ((s16)height != effect->Pos.vy) {
            model->specialFlags |= BATTLE_MODEL_NO_SHADOW;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 75) {
            model->rootTrans.vy = effect->Pos.vy;
            model->specialFlags =
                (model->specialFlags & ~BATTLE_MODEL_NO_SHADOW) | ((u8)effect->Pos.vx & BATTLE_MODEL_NO_SHADOW);
            effect->StartFrame = -1;
        }
    }
}

static void func_801B7F24(s32 target, s32 callbackArg) {
    g_BattleEffectSlots[BattleEffectRegister(func_801B7CFC)].StartFrame = target;
}

void func_801B7F6C(void) {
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

static void func_801B80A8(s32 amplitude, s32 attackFrames, s32 holdFrames, s32 decayFrames) {
    KnightsData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B7F6C)];
    effect->Amplitude = amplitude;
    effect->AttackFrames = attackFrames;
    effect->HoldFrames = holdFrames;
    effect->DecayFrames = decayFrames;
}

static void func_801B811C(void) {
    Choco0Data* effect = &g_BattleEffectSlots[g_BattleEffectCursor];

    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            func_800D5138(7);
        }
        if (effect->AnimationFrame == 12) {
            BattleFixedPointRampReconfigure(10);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B81A8(void) {
    Choco0Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&D_801F04C8, &D_801F039C, D_801F03BC);
    SetRotMatrix(D_801F03BC);
    SetTransMatrix(D_801F03BC);
    D_80163C74 = func_800D29D4(&D_801F038C, (u_long**)&g_cDb->unk70[0x1002], 0, D_80163C74);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x69) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B8280(void) {
    Choco0Data* effect;
    Choco0Data* spawned;
    s16* event;
    s32 frame;
    s32 target;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &D_801EFC88, &D_801F04C8);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 5) {
            if (frame == 0) {
                D_800F5B70 = 0x40;
                D_800F5B71 = 0x40;
                D_800F5B72 = 0;
                BattleFixedPointRampUpdateInit(0xA00, 5);
                BattleEffectRegister(func_801B811C);
            }
        } else {
            frame -= 5;
            if (frame < 10) {
                if (frame == 0) {
                    spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B4B88)];
                    spawned->StartFrame = 10;
                    BattleEffectRegister(func_801B500C);
                    BattleEffectRegister(func_801B536C);
                }
                if (frame == 5) {
                    BattleAkaoCommand(0x22, 0x40, 0x26F, 0x270, 0x271);
                }
            } else {
                frame -= 10;
                if (frame < 35) {
                    if (frame == 0) {
                        BattleEffectRegister(func_801B54CC);
                    }
                } else {
                    frame -= 35;
                    if (frame < 30) {
                        if (frame == 15) {
                            func_801B3D20(&D_801F03C0, 5);
                            BattleEffectRegister(func_801B575C);
                        }
                    } else {
                        frame -= 30;
                        if (frame < 20) {
                            if (frame == 10) {
                                BattleEffectRegister(func_801B5C98);
                                BattleAkaoCommand(0x22, 0x40, 0x272, 0x273, 0x274);
                            }
                            if (frame == 15) {
                                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B5D88)];
                                spawned->Pos.vx = 0;
                                spawned->Pos.vy = -1000;
                                spawned->Pos.vz = 0;
                            }
                        } else {
                            frame -= 20;
                            if (frame < 20) {
                            } else {
                                frame -= 20;
                                if (frame < 15) {
                                    if (frame == 0) {
                                        func_801B3D20(&D_801F03C4, 5);
                                        BattleEffectRegister(func_801B5EDC);
                                    }
                                } else {
                                    frame -= 15;
                                    if (frame < 30) {
                                        if (frame == 0) {
                                            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B6034)];
                                            spawned->Pos.vz = 0;
                                            spawned->Pos.vy = 0;
                                            spawned->Pos.vx = 0;
                                            spawned->u.velocity.vz = 0;
                                            spawned->u.velocity.vy = 0;
                                            spawned->u.velocity.vx = 0;
                                            BattleEffectRegister(func_801B6500);
                                            BattleEffectRegister(func_801B7438);
                                        }
                                    } else {
                                        frame -= 30;
                                        if (frame < 25) {
                                            if (frame == 0) {
                                                func_801B3D20(&D_801F03C8, 5);
                                                func_801B6644();
                                                BattleEffectRegister(func_801B6C18);
                                            }
                                            if (frame == 1) {
                                                BattleEffectRegister(func_801B66F8);
                                            }
                                            if (frame == 0) {
                                                event = BattleEventQueuePush(7);
                                                event[8] = 4;
                                                *(u32*)&event[6] = (u32)D_801B89E0;
                                            }
                                            if (frame == 15) {
                                                BattleAkaoCommand(0x22, 0x40, 0x275, 0x276, 0x277);
                                            }
                                        } else {
                                            frame -= 25;
                                            if (frame < 25) {
                                                if (frame == 24) {
                                                    func_800C610C();
                                                    for (target = 1; target < 3; target++) {
                                                        BattleSetLoadTimToVram(
                                                            &D_801B89E0[D_801B89E0[target]], 0, 0, 0);
                                                    }
                                                }
                                            } else {
                                                frame -= 25;
                                                if (frame < 15) {
                                                    if (frame == 0) {
                                                        BattleEffectRegister(func_801B6CE0);
                                                        BattleEffectRegister(func_801B7208);
                                                    }
                                                    if (frame == 14) {
                                                        event = BattleEventQueuePush(1);
                                                        SetRotMatrix(&D_801EFC88);
                                                        SetTransMatrix(&D_801EFC88);
                                                        RotTrans(&D_801F03CC, (VECTOR*)D_801F03D4, &D_801F03D4->flag);
                                                        event[2] = D_801F03D4->x;
                                                        event[3] = D_801F03D4->y;
                                                        event[4] = D_801F03D4->z;
                                                        event[8] = D_801EFCA8.vy + 0x800;
                                                        D_80153BBE[0] = 0xD00;
                                                    }
                                                } else {
                                                    frame -= 15;
                                                    if (frame < 30) {
                                                        if (frame == 0) {
                                                            BattleEffectRegister(func_801B81A8);
                                                            BattleFixedPointRampUpdateInit(0, 10);
                                                        }
                                                    } else {
                                                        frame -= 30;
                                                        if (frame < 45) {
                                                            if (frame == 0) {
                                                                BattleEffectRegister(func_801B79C0);
                                                                MagicAnimationRegister(0x3F0, 0, 0, func_801B7F24);
                                                            }
                                                            if (frame == 8) {
                                                                func_801B80A8(120, 0, 20, 10);
                                                                BattleAkaoCommand(0x22, 0x40, 0x278, 0x279, 0x27A);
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
        }
        frame -= 45;
        if (frame < 30) {
            if (frame == 0) {
                for (target = 0; target < 10; target++) {
                    if ((D_801F04E8 >> target) & 1) {
                        func_800D5774(target);
                    }
                }
            }
            if (frame == 28) {
                BattleEventQueuePush(2);
            }
        } else {
            D_800F8380 = 0;
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B88A4(s32 targetMask, s32 callbackArg) {
    SVECTOR center;
    MATRIX* sceneMatrix;

    BattleSetLoadTimToVram(D_801B89E0, 0, 0, 0);
    D_801F04E8 = targetMask;
    BattleEntityGetCenter(targetMask, &center);
    if (center.vz < g_BattleModels[callbackArg].rootTrans.vz) {
        D_801EFCA8.vy = 0x800;
    }
    sceneMatrix = &D_801EFC88;
    RotMatrixYXZ(&D_801EFCA8, sceneMatrix);
    D_801F04EC = D_801B89E0;
    D_801F04F0 = (MATRIX*)((u8*)D_801B89E0 + 0x8C0);
    D_801EFC88.t[2] = center.vz;
    if (rand() & 0x100) {
        func_801B12E4(D_801EFD84, sceneMatrix, callbackArg);
    } else {
        func_801B12E4(D_801EFF08, sceneMatrix, callbackArg);
    }
    BattleEffectRegister(func_801B8280);
    D_800F8380 |= 8;
}
