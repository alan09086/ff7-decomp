//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

#include <psxsdk/inline_o.h>

extern SVECTOR* D_801EDB50;
extern SpriteRenderDesc D_801EDB44;
extern SpriteAnim* D_801EDB04[16]; // 0x40 bytes, up to D_801EDB44

typedef struct {
    /* 0x00 */ SVECTOR Center;
    /* 0x08 */ SVECTOR Angle;
    /* 0x10 */ s32 Radius;
} TuponRing;

typedef struct {
    /* 0x00 */ SVECTOR Center;
    /* 0x08 */ s32 unk08[2];
    /* 0x10 */ SVECTOR Points[2][16];
    /* 0x110 */ s32 Depth;
    /* 0x114 */ s32 DepthCue;
    /* 0x118 */ s32 Flags;
} TuponRingContext;

typedef struct {
    char pad00[4];
    s16 pos[3];
    s16 pad0A;
    u_long* texture;
    s16 parameter;
} TuponQueueEvent;

void BattleFixedPointRampUpdateInit(s32 initial, s32 duration);
void func_800C610C(void);
void func_801B2760(void);
void func_801B46B4(void);
void func_801B4E00(void);
void func_801B51E0(void);
extern ModelRenderDesc D_801EDC58;
extern s32 D_801EDC68;
extern MATRIX* D_801EDC6C;
extern SpriteRenderDesc D_801EDC28;
extern SpriteRenderDesc D_801EDC34;
extern u8 D_801D83F0[];
extern SVECTOR D_801EDCBC;
extern SVECTOR D_801EDCC4;

extern s32 D_801EDC44;
extern long* D_801EDC48;
extern SVECTOR D_801F5004[][6];

extern s32 D_801EDB60;
extern TuponRingContext* D_801EDB64;
extern TuponRing D_801F03C4[];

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
} TuponQuadTail; // POLY_FT4 from x1 onward
extern ModelRenderDesc D_801ED8E0;
extern DVECTOR D_801ED8FC;
extern TuponQuadTail D_801ED910;
extern DR_ENV D_801EDD94;
extern DR_AREA D_801EDDD4;
extern DR_OFFSET D_801EDDE0;
extern DVECTOR D_801EDDEC;
extern DB g_db[2];
extern s32* D_8016209C;
void* func_801B114C(ModelRenderDesc* desc, u_long* ot, s32 otLen, void* prim);

extern SVECTOR D_801EDC70;
extern s32 D_801EDC78;
extern SVECTOR D_801EDC7C;
extern SVECTOR D_801EDC84;
extern SVECTOR D_801EDC8C;
extern u8 D_801D84B4[];
s32 BattleModelReadAnimStream(BattleModelSub* transforms, s32 offset, s16 count, u8* stream);
void func_801B592C(void);

typedef struct {
    /* 0x00 */ SVECTOR rot;
    /* 0x08 */ VECTOR scale;
    /* 0x18 */ MATRIX matrix;
} TuponTransform; // size:0x38

extern SVECTOR D_80153D20;
extern SVECTOR D_80153D18;
extern BattleWorldView* D_80153D28;
extern SVECTOR D_801EDDF0;
extern TuponTransform* D_801EDC24;

typedef struct {
    /* 0x00 */ VECTOR scale;
    /* 0x10 */ MATRIX matrix;
} TuponModelTransform;

extern ModelRenderDesc D_801EDACC;
extern SVECTOR D_801EDB68;
extern SVECTOR D_801EDB70;
extern TuponTransform* D_801EDB80;
extern TuponTransform* D_801EDADC;
extern ModelRenderDesc D_801EDAE0;
extern TuponModelTransform* D_801EDAF0;

void func_801B3464(void);
void func_801B3668(s32 angle, s32 brightness);
void func_801B3A08(s32 radius, s32 height, s32 size, s32 rotation);
extern TuponTransform* D_801EDC40;
extern SVECTOR D_801EDB54;
void func_801B30D8(void);

extern CVECTOR D_801EDAB4[];
extern CVECTOR D_800F5B70;
extern ModelRenderDesc D_801EDAF4;
extern void* D_80163C74;
extern s16 D_80153BBE;
extern s16 D_80153BC8;
extern s16 D_80153BCC;
extern s8 D_80153BE0;
extern s8 D_80153BE1;
extern s8 D_80153BE2;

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
    /* 0x28 */ s16 EaseIterations;
} TuponCameraPath; // size:0x2C

extern TuponCameraPath D_801EDD34;
extern TuponCameraPath D_801EDD60;
extern TuponCameraPath* D_801EDD8C;
extern TuponCameraPath* D_801EDD90;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;

extern MATRIX D_801EDA6C;
extern MATRIX D_801EDDF8;
extern MATRIX D_801ED8B8;
extern MATRIX D_801EDB88;
extern MATRIX D_801EDBA8;
extern RECT D_801EDBC8;
extern SVECTOR D_801ED8D8;
extern s32 D_801EDE18;
extern u16 D_801EDE1C[10];
extern u_long D_801B6660[];
#ifdef PLATFORM_PSYZ
// Typhon's two ordering tables of 0x1000 entries. The PS1 keeps them over the
// texture at D_801B6660 once VRAM holds it; natively an entry is 8 bytes and
// they would run over the file's bytes after the texture.
static OT_TYPE s_TuponOt[2][0x1000];
#define TUPON_OT(i) ((u_long*)s_TuponOt[i])
#else
#define TUPON_OT(i) (D_801B6660 + (i) * 0x1000)
#endif
extern s16 D_801ED928[];
extern s16 D_801517B4;
void func_801B5EE8(void);

void func_801B1C0C(MATRIX* matrix, RECT* rect);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 unk4;       // inferred
    /* 0x06 */ s16 unk6;       // inferred
    /* 0x08 */ s16 unk8;       // inferred
    /* 0x0A */ char padA[0xE]; // maybe part of unk8[8]?
    /* 0x18 */ s16 unk18;      // inferred
    /* 0x1A */ char pad1A[2];
} GospelParticleData; // size = 0x1C
typedef s32 (*GospelParticleCallback)(GospelParticleData* particle);

s32 func_801B4A6C(GospelParticleData* effect);
s32 func_801B4B1C(GospelParticleData* particle);

extern GospelParticleData D_801EDE44[300];
extern GospelParticleCallback D_801EFF14[300];

extern s16 D_801EDE30[2];

typedef struct {
    /* 0x00 */ s16 D_80162978;
    /* 0x02 */ s16 D_8016297A;
    /* 0x04 */ s16 D_8016297C;
    /* 0x06 */ s16 D_8016297E;
    /* 0x08 */ s16 D_80162980;
    /* 0x0A */ s16 D_80162982;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 unk19;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} Unk80162978; // size:0x20
extern Unk80162978* D_801EDA8C;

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
    /* 0x18 */ s16 BillboardScale;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s32 unk1C;
} Choco0Data;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ u16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR velocity;
    /* 0x14 */ u8 angleX;
    /* 0x15 */ u8 angleY;
    /* 0x16 */ u8 angleZ;
    /* 0x18 */ s16 Scale;
    /* 0x1A */ u16 unk1A;
} TuponSlotData; // size:0x20

extern Choco0Data g_BattleEffectSlots[];
void func_801B00A4(void);
extern EffectModel D_801D90DC;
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
void func_801B64C8(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0040(s32 targetMask, s32 callbackArg) {
    func_801B64C8(targetMask, callbackArg);
    return &D_801D90DC;
}

static s32 func_801B0068(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801EDE30[-word - 1];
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
    s32 j;
    u8 unused[0x100];
    s32 flag;

    otherEnd = (SVECTOR*)0x1F800008;
    worldPos = (VECTOR*)0x1F800010;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    delta = (SVECTOR*)0x1F800000;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801EDD34.ActorIndex = -1;
            D_801EDD60.ActorIndex = -1;
            D_801EDD34.FramesLeft = 0;
            D_801EDD60.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801EDD34.FramesLeft == 0 || D_801EDD60.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801EDD8C = &D_801EDD34;
                D_801EDD90 = &D_801EDD60;
            } else {
                D_801EDD8C = &D_801EDD60;
                D_801EDD90 = &D_801EDD34;
            }
            D_801EDD8C->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801EDD8C->Opcode) {
            case CAM_OP_SET_POS:
                D_801EDD8C->Pos.vx = *effect->u.camera.Script++;
                D_801EDD8C->Pos.vy = *effect->u.camera.Script++;
                D_801EDD8C->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801EDD8C->FramesLeft = func_801B0068(&effect->u.camera.Script);
                D_801EDD8C->Step.vx = (*effect->u.camera.Script++ - D_801EDD8C->Pos.vx) / D_801EDD8C->FramesLeft;
                D_801EDD8C->Step.vy = (*effect->u.camera.Script++ - D_801EDD8C->Pos.vy) / D_801EDD8C->FramesLeft;
                D_801EDD8C->Step.vz = (*effect->u.camera.Script++ - D_801EDD8C->Pos.vz) / D_801EDD8C->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801EDD90->Pos.vx - D_801EDD8C->Pos.vx;
                delta->vy = D_801EDD90->Pos.vy - D_801EDD8C->Pos.vy;
                delta->vz = D_801EDD90->Pos.vz - D_801EDD8C->Pos.vz;
                D_801EDD8C->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801EDD8C->StartPos = D_801EDD8C->Pos;
                D_801EDD8C->FramesLeft = func_801B0068(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801EDD8C->Step.vx = (delta->vx - D_801EDD8C->Pos.vx) / D_801EDD8C->FramesLeft;
                D_801EDD8C->Step.vy = (delta->vy - D_801EDD8C->Pos.vy) / D_801EDD8C->FramesLeft;
                D_801EDD8C->Step.vz = (delta->vz - D_801EDD8C->Pos.vz) / D_801EDD8C->FramesLeft;
                if (D_801EDD90->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801EDD90->Pos.vx + D_801EDD90->Step.vx * D_801EDD90->FramesLeft;
                    otherEnd->vy = D_801EDD90->Pos.vy + D_801EDD90->Step.vy * D_801EDD90->FramesLeft;
                    otherEnd->vz = D_801EDD90->Pos.vz + D_801EDD90->Step.vz * D_801EDD90->FramesLeft;
                } else {
                    otherEnd->vx = D_801EDD90->Pos.vx;
                    otherEnd->vy = D_801EDD90->Pos.vy;
                    otherEnd->vz = D_801EDD90->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801EDD8C->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801EDD8C->u.dolly.Distance) /
                    D_801EDD8C->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801EDD8C->FramesLeft = func_801B0068(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801EDD8C->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801EDD8C->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801EDD8C->Pos.vz;
                D_801EDD8C->StartPos.vx = ((delta->vx - D_801EDD8C->Step.vx * D_801EDD8C->FramesLeft) * 2) /
                                          (D_801EDD8C->FramesLeft * D_801EDD8C->FramesLeft);
                D_801EDD8C->StartPos.vy = ((delta->vy - D_801EDD8C->Step.vy * D_801EDD8C->FramesLeft) * 2) /
                                          (D_801EDD8C->FramesLeft * D_801EDD8C->FramesLeft);
                D_801EDD8C->StartPos.vz = ((delta->vz - D_801EDD8C->Step.vz * D_801EDD8C->FramesLeft) * 2) /
                                          (D_801EDD8C->FramesLeft * D_801EDD8C->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801EDD8C->FramesLeft = func_801B0068(&effect->u.camera.Script);
                D_801EDD8C->EaseIterations = *effect->u.camera.Script++;
                D_801EDD8C->u.ease.Progress = 0;
                D_801EDD8C->StartPos.vx = D_801EDD8C->Pos.vx;
                D_801EDD8C->StartPos.vy = D_801EDD8C->Pos.vy;
                D_801EDD8C->StartPos.vz = D_801EDD8C->Pos.vz;
                D_801EDD8C->u.ease.ProgressStep = 0x1000 / D_801EDD8C->FramesLeft;
                D_801EDD8C->Step.vx = *effect->u.camera.Script++ - D_801EDD8C->Pos.vx;
                D_801EDD8C->Step.vy = *effect->u.camera.Script++ - D_801EDD8C->Pos.vy;
                D_801EDD8C->Step.vz = *effect->u.camera.Script++ - D_801EDD8C->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801EDD8C->ActorIndex = *effect->u.camera.Script++;
                if (D_801EDD8C->ActorIndex == 0) {
                    D_801EDD8C->ActorIndex = effect->Scale;
                }
                D_801EDD8C->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801EDD8C->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 8:
                D_801EDD8C->FramesLeft = func_801B0068(&effect->u.camera.Script);
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801EDD8C = &D_801EDD34;
        D_801EDD90 = &D_801EDD60;
        for (i = 0; i < 2; i++) {
            switch (D_801EDD8C->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801EDD8C->Step.vx += D_801EDD8C->StartPos.vx;
                D_801EDD8C->Step.vy += D_801EDD8C->StartPos.vy;
                D_801EDD8C->Step.vz += D_801EDD8C->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801EDD8C->Pos.vx += D_801EDD8C->Step.vx;
                D_801EDD8C->Pos.vy += D_801EDD8C->Step.vy;
                D_801EDD8C->Pos.vz += D_801EDD8C->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801EDD8C->StartPos.vx += D_801EDD8C->Step.vx;
                D_801EDD8C->StartPos.vy += D_801EDD8C->Step.vy;
                D_801EDD8C->StartPos.vz += D_801EDD8C->Step.vz;
                D_801EDD8C->u.dolly.Distance += D_801EDD8C->u.dolly.DistanceStep;
                worldPos->vx = D_801EDD90->Pos.vx - D_801EDD8C->StartPos.vx;
                worldPos->vy = D_801EDD90->Pos.vy - D_801EDD8C->StartPos.vy;
                worldPos->vz = D_801EDD90->Pos.vz - D_801EDD8C->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801EDD8C->Pos.vx = D_801EDD90->Pos.vx - ((delta->vx * D_801EDD8C->u.dolly.Distance) >> 12);
                D_801EDD8C->Pos.vy = D_801EDD90->Pos.vy - ((delta->vy * D_801EDD8C->u.dolly.Distance) >> 12);
                D_801EDD8C->Pos.vz = D_801EDD90->Pos.vz - ((delta->vz * D_801EDD8C->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801EDD8C->u.ease.Progress += D_801EDD8C->u.ease.ProgressStep;
                for (j = 0; j < D_801EDD8C->EaseIterations; j++) {
                    t = rsin(t / 4);
                }
                D_801EDD8C->Pos.vx = D_801EDD8C->StartPos.vx + ((D_801EDD8C->Step.vx * t) >> 12);
                D_801EDD8C->Pos.vy = D_801EDD8C->StartPos.vy + ((D_801EDD8C->Step.vy * t) >> 12);
                D_801EDD8C->Pos.vz = D_801EDD8C->StartPos.vz + ((D_801EDD8C->Step.vz * t) >> 12);
                break;
            }
            D_801EDD8C->FramesLeft--;
            D_801EDD8C = &D_801EDD60;
            D_801EDD90 = &D_801EDD34;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801EDD34.Opcode != 8) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801EDD34.ActorIndex == -1) {
                RotTrans(&D_801EDD34.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801EDD34.Pos, worldPos);
                if (D_801EDD34.PartIndex != -1) {
                    BattleGetPartPosition(D_801EDD34.ActorIndex, D_801EDD34.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801EDD34.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801EDD34.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801EDD34.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801EDD60.Opcode != 8) {
            if (D_801EDD60.ActorIndex == -1) {
                RotTrans(&D_801EDD60.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801EDD60.Pos, worldPos);
                if (D_801EDD60.PartIndex != -1) {
                    BattleGetPartPosition(D_801EDD60.ActorIndex, D_801EDD60.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801EDD60.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801EDD60.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801EDD60.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801EDD34.Opcode != 8) {
            g_BattleCameraPos = D_801EDD34.Pos;
        }
        if (D_801EDD60.Opcode != 8) {
            g_BattleCameraTarget = D_801EDD60.Pos;
        }
    }
}

static void func_801B10E8(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B00A4)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

void* func_801B114C(ModelRenderDesc* desc, u_long* ot, s32 otLen, void* prim) {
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

void func_801B1C0C(MATRIX* matrix, RECT* rect) {
    s32 savedX;
    s32 savedY;

    // The split symbols name interior fields of the two GPU primitives.
    SetDrawEnv(&D_801EDD94, &g_db[g_dbIndex ^ 1].draw);
    AddPrim(&g_cDb->unk4080[1], &D_801EDD94);
    D_801ED910.x1 = D_801ED910.x3 = rect->w;
    D_801ED910.y2 = D_801ED910.y3 = rect->h;
    AddPrim(&g_cDb->unk4080[1], PS1_PRIM((POLY_FT4*)((u8*)&D_801ED910 - 0x10)));
    ReadGeomOffset(&savedX, &savedY);
    SetGeomOffset(rect->w / 2, rect->h / 2);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801ED8E0.model = D_8016209C;
    D_80163C74 = func_801B114C(&D_801ED8E0, &g_cDb->unk4080[1], 0, D_80163C74);
    SetGeomOffset(savedX, savedY);
    D_801ED8FC.vx = rect->w;
    D_801ED8FC.vy = rect->h;
    AddPrim(&g_cDb->unk4080[1], PS1_PRIM((TILE*)((u8*)&D_801ED8FC - 0xC)));
    SetDrawArea(&D_801EDDD4, rect);
    AddPrim(&g_cDb->unk4080[1], &D_801EDDD4);
    D_801EDDEC.vx = rect->x;
    D_801EDDEC.vy = rect->y;
    SetDrawOffset(&D_801EDDE0, (u16*)&D_801EDDEC);
    AddPrim(&g_cDb->unk4080[1], &D_801EDDE0);
}

static void func_801B1E1C(void) {
    s32 i;
    s32* slot;

    for (i = 299, slot = (s32*)&D_801EFF14[299]; i >= 0; i--, slot--) {
        *slot = 0;
    }
}

static GospelParticleData* func_801B1E40(GospelParticleCallback callback) {
    s32 i;
    GospelParticleData* particle;

    for (i = 0, particle = D_801EDE44; i < 300; i++) {
        if (!D_801EFF14[i]) {
            D_801EFF14[i] = callback;
            D_801EDE44[i].StartFrame = 0;
            D_801EDE44[i].AnimationFrame = 0;
            return particle;
        }
        particle++;
    }
    return NULL;
}

static void func_801B1EB8(void) {
    s32 activeCount = 0;
    s32 i;
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 300; i++) {
        if (D_801EFF14[i]) {
            D_801EFF14[i](&D_801EDE44[i]);
            switch (D_801EDE44[i].StartFrame) {
            case -1:
                D_801EFF14[i] = NULL;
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

MATRIX* func_801B1FB0(SVECTOR* pos, s32 scale, s32 depthBias) {
    VECTOR normal;
    s32 flag;

    D_801EDA6C.m[0][0] = D_801EDA6C.m[1][1] = D_801EDA6C.m[2][2] = scale;
    SetRotMatrix(&D_801EDDF8);
    SetTransMatrix(&D_801EDDF8);
    RotTrans(pos, (VECTOR*)D_801EDA6C.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)D_801EDA6C.t, &normal);
        D_801EDA6C.t[0] = ((depthBias * normal.vx) >> 12) + D_801EDA6C.t[0];
        D_801EDA6C.t[1] = ((depthBias * normal.vy) >> 12) + D_801EDA6C.t[1];
        D_801EDA6C.t[2] = ((depthBias * normal.vz) >> 12) + D_801EDA6C.t[2];
    }
    SetRotMatrix(&D_801EDA6C);
    SetTransMatrix(&D_801EDA6C);
    return &D_801EDA6C;
}

extern u8 D_801EDA90;
extern u8 D_801EDA94;
extern s32 D_801EDAB0;

void func_801B20CC(void) {
    Unk80162978* effect = (Unk80162978*)&g_BattleEffectSlots[g_BattleEffectCursor];
    u8* prim;
    s32 offset;
    s32 frameStep;
    s32 frameCounter;
    u8 value;

    if (D_80062D98 == 0) {
        frameStep = *(s32*)&effect->unkC;
        if (frameStep != 0) {
            frameCounter = *(s32*)&effect->D_8016297C;
            frameCounter += frameStep;
            *(s32*)&effect->D_8016297C = frameCounter;
            if (frameCounter <= 0) {
                effect->D_80162978 = -1;
                D_801EDA8C = NULL;
                return;
            }
            if (frameCounter > 0xFFFF) {
                *(s32*)&effect->D_8016297C = 0xFFFF;
                *(s32*)&effect->unkC = 0;
            }
        }
    }

    value = ((u8*)effect)[5];
    offset = D_801EDAB0 * 0x10;
    prim = &D_801EDA90 + offset;
    prim[6] = value;
    prim[5] = value;
    *(&D_801EDA94 + offset) = value;
    AddPrim(&g_cDb->unk4080[2], PS1_PRIM(&D_801EDA90 + D_801EDAB0 * 0x10));
    D_801EDAB0 ^= 1;
}

void func_801B20CC(void);

void func_801B21C8(s32 arg0) {
    if (D_801EDA8C == NULL) {
        D_801EDA8C = (Unk80162978*)&g_BattleEffectSlots[BattleEffectRegister(func_801B20CC)];
        *(s32*)&D_801EDA8C->D_8016297C = 0;
        *(s32*)&D_801EDA8C->unkC = 0x10000 / arg0;
    }
}

void func_801B2258(s32 frames) {
    if (D_801EDA8C != NULL) {
        *(s32*)&D_801EDA8C->unkC = -*(s32*)&D_801EDA8C->D_8016297C / frames;
    }
}

void func_801B22B4(void) {
    Choco0Data* effect;
    s16 frame;
    s16 nextFrame;
    s16 subFrame;
    s32 weight;
    s16 slot;
    s32 nextSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        subFrame = frame % 16;
        weight = (subFrame << 12) / 16;
        slot = (s16)(frame / 16) % 6;
        nextSlot = (slot + 1) % 6;
        D_800F5B70.r = D_801EDAB4[slot].r + (((D_801EDAB4[nextSlot].r - D_801EDAB4[slot].r) * weight) >> 12);
        D_800F5B70.g = D_801EDAB4[slot].g + (((D_801EDAB4[nextSlot].g - D_801EDAB4[slot].g) * weight) >> 12);
        D_800F5B70.b = D_801EDAB4[slot].b + (((D_801EDAB4[nextSlot].b - D_801EDAB4[slot].b) * weight) >> 12);
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0x195) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B2460(void) {
    TuponSlotData* effect;
    s16 animationFrame;
    s32 frame;
    s32 progress;
    s32 elapsed;
    s32 scale;
    s32 i;

    effect = (TuponSlotData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    animationFrame = effect->AnimationFrame;
    frame = animationFrame + effect->StartFrame;
    if (frame >= 90) {
        elapsed = frame - 90;
        if (elapsed < 10) {
            progress = (elapsed << 12) / 10;
            D_801EDACC.color = progress;
            for (i = 0; i < 3; i++) {
                progress = rsin(progress / 4);
            }
            scale = (effect->Scale * (((progress << 12) >> 12) + 0x1000)) >> 12;
            D_801EDADC->scale.vz = scale;
            D_801EDADC->scale.vx = scale;
            D_801EDADC->scale.vy = effect->Scale;
        } else {
            effect->StartFrame = -1;
            return;
        }
    } else {
        progress = animationFrame;
        if (animationFrame < 5) {
            progress = (progress << 12) / 5;
            D_801EDACC.color = 0x1000 - progress;
        } else if ((progress -= 5) < 5) {
            D_801EDACC.color = 0;
        } else {
            progress = animationFrame - 10;
            if (progress >= 5) {
                effect->StartFrame = -1;
                return;
            }
            progress = (progress << 12) / 5;
            D_801EDACC.color = progress;
        }
        progress = ((s16)effect->AnimationFrame << 12) / 15;
        scale = (effect->Scale * (((-(progress << 11)) >> 12) + 0x1000)) >> 12;
        D_801EDADC->scale.vx = D_801EDADC->scale.vy = D_801EDADC->scale.vz = scale;
    }
    D_801EDADC->rot.vx = effect->angleX * 16;
    D_801EDADC->rot.vy = effect->angleY * 16;
    D_801EDADC->rot.vz = effect->angleZ * 16;
    RotMatrixYXZ(&D_801EDADC->rot, &D_801EDADC->matrix);
    ScaleMatrix(&D_801EDADC->matrix, &D_801EDADC->scale);
    D_801EDADC->matrix.t[0] = effect->Pos.vx;
    D_801EDADC->matrix.t[1] = effect->Pos.vy;
    D_801EDADC->matrix.t[2] = effect->Pos.vz;
    CompMatrix(&D_801EDDF8, &D_801EDADC->matrix, &D_801EDADC->matrix);
    SetRotMatrix(&D_801EDADC->matrix);
    SetTransMatrix(&D_801EDADC->matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EDACC, (u32**)g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->velocity.vy;
        effect->angleY = (u8)(effect->angleY + 16);
    }
}

void func_801B2760(void) {
    Choco0Data* effect;
    TuponSlotData* particle;
    s32 frame;
    s32 progress;
    s32 weight;
    s32 amount;
    s32 size;
    s32 angle;
    s32 radius;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 60) {
            weight = (frame << 12) / 60;
            amount = ((weight * 128) >> 12) + 128;
            progress = weight;
            size = ((progress * 3072) >> 12) + 1024;
        } else {
            frame -= 60;
            amount = 256;
            if (frame >= 25) {
                effect->StartFrame = -1;
                return;
            }
            progress = 4096;
            size = 4096;
        }
        amount += (amount * effect->AnimationFrame) & 0xFF;
        while (amount >= 256) {
            particle = (TuponSlotData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B2460)];
            particle->StartFrame = effect->AnimationFrame;
            angle = rand() & 0xFFF;
            radius = rand() % 300;
            particle->Pos.vx = (radius * rsin(angle)) >> 12;
            particle->Pos.vy = ((rand() % 4000 - 8000) * progress) >> 12;
            particle->Pos.vz = (radius * rcos(angle)) >> 12;
            particle->velocity.vy = ((rand() % 20 + 30) * progress) >> 12;
            particle->angleX = (rand() % 64 - 32) >> 4;
            particle->angleY = rand();
            particle->angleZ = (rand() % 64 - 32) >> 4;
            particle->Scale = ((rand() % 512 + 0x700) * size) >> 12;
            amount -= 256;
        }
        effect->AnimationFrame++;
    }
}

void func_801B2A50(void) {
    Choco0Data* effect;
    s16 animationFrame;
    s16 baseScale;
    s32 frame;
    s32 elapsed;
    s32 progress;
    s32 i;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    animationFrame = effect->AnimationFrame;
    frame = animationFrame + effect->StartFrame;
    if (frame >= 90) {
        elapsed = frame - 90;
        if (elapsed < 10) {
            progress = (elapsed << 12) / 10;
            D_801EDAE0.color = progress;
            for (i = 0; i < 3; i++) {
                progress = rsin(progress / 4);
            }
            scale = (effect->BillboardScale * (((progress << 12) >> 12) + 0x1000)) >> 12;
            D_801EDAF0->scale.vy = 0x400;
            D_801EDAF0->scale.vz = scale;
            D_801EDAF0->scale.vx = scale;
        } else {
            effect->StartFrame = -1;
            return;
        }
    } else {
        progress = animationFrame;
        if (progress < 10) {
            progress = (progress << 12) / 10;
            D_801EDAE0.color = 0x1000 - progress;
        } else {
            progress -= 10;
            if (progress < 10) {
                D_801EDAE0.color = 0;
            } else {
                progress = animationFrame - 20;
                if (progress >= 10) {
                    effect->StartFrame = -1;
                    return;
                }
                progress = (progress << 12) / 10;
                D_801EDAE0.color = progress;
            }
        }
        baseScale = effect->BillboardScale;
        D_801EDAF0->scale.vz = baseScale;
        D_801EDAF0->scale.vx = baseScale;
        D_801EDAF0->scale.vy = 0x400;
    }
    RotMatrixYXZ(&effect->u.velocity, &D_801EDAF0->matrix);
    D_801EDAF0->matrix.t[0] = effect->Pos.vx;
    D_801EDAF0->matrix.t[1] = effect->Pos.vy;
    D_801EDAF0->matrix.t[2] = effect->Pos.vz;
    ScaleMatrix(&D_801EDAF0->matrix, &D_801EDAF0->scale);
    CompMatrix(&D_801EDDF8, &D_801EDAF0->matrix, &D_801EDAF0->matrix);
    SetRotMatrix(&D_801EDAF0->matrix);
    SetTransMatrix(&D_801EDAF0->matrix);
    D_80163C74 = func_800D29D4(&D_801EDAE0, (u32**)g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->u.velocity.vy = (u16)effect->u.velocity.vy + 0x40;
    }
}

void func_801B2A50(void);
s32 rand();

void func_801B2CD0(void) {
    TuponSlotData* slot;
    Choco0Data* effect;
    s32 frame;
    s32 progress;
    s32 z;
    s32 angle;
    s32 radius;
    s32 budget;
    s32 scale;
    s32 spread;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 0x3C) {
            progress = (frame << 0xC) / 60;
            budget = ((s32)(progress * 0x30) >> 0xC) + 0x10;
            spread = progress;
            scale = ((s32)(progress * 0xC00) >> 0xC) + 0x400;
        } else {
            budget = 0x40;
            frame -= 0x3C;
            if (frame >= 0x19) {
                effect->StartFrame = -1;
                return;
            }
            spread = 0x1000;
            scale = 0x1000;
        }
        budget = budget + ((budget * effect->AnimationFrame) & 0xFF);
        if (budget >= 0x100) {
            do {
                budget -= 0x100;
                slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B2A50)];
                slot->StartFrame = (s16)(u16)effect->AnimationFrame;
                angle = rand() & 0xFFF;
                radius = rand() % 200;
                slot->Pos.vx = (s16)((s32)(radius * rsin(angle)) >> 0xC);
                slot->Pos.vy = (s16)((s32)(((rand() % 4000) - 0x1F40) * spread) >> 0xC);
                z = radius * rcos(angle);
                slot->velocity.vx = 0;
                slot->Pos.vz = (s16)(z >> 0xC);
                slot->velocity.vy = rand() & 0xFFF;
                slot->velocity.vz = 0;
                slot->Scale = (s16)((s32)(((rand() % 592) + 0x600) * scale) >> 0xC);
            } while (budget >= 0x100);
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2F4C(void) {
    Choco0Data* effect;
    s32 scale;
    s32 frame;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 3) {
        D_801EDAF4.color = 0;
        fade = (frame << 12) / 3;
        scale = (fade << 11) >> 12;
    } else {
        frame -= 3;
        if (frame < 12) {
            fade = (frame << 12) / 12;
            scale = ((0x1000 - fade) << 11) >> 12;
            D_801EDAF4.color = fade;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    SetFarColor(0, 0, 0);
    func_801B1FB0(&effect->Pos, (s16)scale, 0);
    D_80163C74 = func_800D29D4(&D_801EDAF4, (u32**)&g_cDb->unk4080[1], 0, D_80163C74);
    func_801B1FB0(&effect->u.velocity, (s16)scale, 0);
    D_80163C74 = func_800D29D4(&D_801EDAF4, (u32**)&g_cDb->unk4080[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B30D8(void) {
    Choco0Data* effect;
    s32 frame;
    s32 time;
    s32 spriteFrame;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 16) {
        frame <<= 12;
        // Round the signed fixed-point division toward zero.
        if (frame < 0) {
            frame += 15;
        }
        time = frame >> 4;
        D_801EDB50->vx = (u16)effect->Pos.vx + ((effect->u.velocity.vx * time) >> 12);
        D_801EDB50->vy = (u16)effect->Pos.vy + ((effect->u.velocity.vy * time) >> 12);
        D_801EDB50->vz = (u16)effect->Pos.vz + ((effect->u.velocity.vz * time) >> 12);
        // Round the half-angle toward zero as well.
        frame = (u32)frame >> 31;
        // Subtract the negative bias to preserve the target addition operand order.
        frame = time - -frame;
        angle = frame >> 1;
        D_801EDB50->vy = (u16)D_801EDB50->vy + ((((effect->u.velocity.vz * rsin(angle)) >> 12) * 5) >> 5);
        D_801EDB50->vz = (u16)D_801EDB50->vz - ((((effect->u.velocity.vy * rsin(angle)) >> 12) * 5) >> 5);
        spriteFrame = time >> 8;
    } else {
        effect->StartFrame = -1;
        return;
    }
    func_801B1FB0(D_801EDB50, effect->BillboardScale, 0);
    D_801EDB44.frames = D_801EDB04[spriteFrame];
    D_80163C74 = func_800D4D90(&D_801EDB44, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B32B8(void) {
    Choco0Data* particle;
    Choco0Data* effect;
    s16 frame;
    s32 angle;
    s32 radius;
    s32 count;
    s16 targetZ;
    s32 velocityZ;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (count = 0; count < 2; count++) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B30D8)];
            particle->Pos = D_801EDB54;
            angle = rand() & 0xFFF;
            radius = rand() % 2000;
            particle->u.velocity.vx = ((radius * rsin(angle)) >> 12) - D_801EDB54.vx;
            particle->u.velocity.vy = -D_801EDB54.vy;
            velocityZ = (radius * rcos(angle)) >> 12;
            targetZ = D_801EDB54.vz - 0x1B58;
            particle->u.velocity.vz = velocityZ - targetZ;
            particle->BillboardScale = (rand() % 4096) + 0x2000;
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 40) {
            effect->StartFrame = -1;
        }
    }
}

extern POLY_FT4 D_801F0504[15][16][2];

void func_801B3464(void) {
    s32 row;
    s32 column;
    s32 page;
    s32 band;
    s32 uOffset;
    s32 fraction;
    s8 vTop;
    s8 vBottom;
    s8 uLeft;
    s8 uRight;
    s32 vBase;
    u16 clut;
    POLY_FT4* prim;

    row = 0;
    vBase = -4;
    for (; row < 15; row++) {
        band = row;
        if (row < 8) {
            uOffset = 0;
            clut = 0x3FB0;
        } else {
            band = row - 8;
            uOffset = 0x40;
            clut = 0x3F70;
        }
        fraction = (band << 12) / 8;
        vTop = vBase - ((fraction * 125) >> 12);
        fraction = ((band + 1) << 12) / 8;
        vBottom = vBase - ((fraction * 125) >> 12);
        for (column = 0; column < 16; column++) {
            band = column % 8;
            if (band < 4) {
                uLeft = uOffset + band * 16;
                uRight = uLeft | 15;
            } else {
                band = 8 - band;
                uLeft = uOffset + (s8)(band * 16 - 1);
                uRight = uLeft - 15;
            }
            for (page = 0; page < 2; page++) {
                prim = &D_801F0504[row][column][page];
                prim->tag = 0x09000000;
                PSYZ_TAG_WORD(prim, 0x09000000);
                *(u32*)&prim->r0 = 0x2E808080;
                prim->u2 = uLeft;
                prim->u0 = uLeft;
                prim->u3 = uRight;
                prim->u1 = uRight;
                prim->v1 = vBottom;
                prim->v0 = vBottom;
                prim->v3 = vTop;
                prim->v2 = vTop;
                prim->clut = clut;
                prim->tpage = 0xAF;
            }
        }
    }
    for (row = 0; row < 16; row++) {
        D_801F03C4[row].Center.vy = (row * 1000) / 15;
        D_801F03C4[row].Center.vx = 0;
        D_801F03C4[row].Center.vz = 7000;
        D_801F03C4[row].Radius = 1000;
    }
}

void func_801B3668(s32 angle, s32 brightness) {
    s32 firstVertex;
    s32 firstAngle;
    s32 color;
    s32 ring;
    s32 buffer;
    s32 i;
    s32 theta;
    s32 radius;
    POLY_FT4* quad;

    SetRotMatrix(&D_801EDDF8);
    SetTransMatrix(&D_801EDDF8);
    color = brightness | (brightness << 8) | (brightness << 16) | 0x2E000000;
    buffer = 0;
    D_801EDB64->Center = D_801F03C4[0].Center;
    radius = D_801F03C4[0].Radius;
    for (firstVertex = 0, firstAngle = angle; firstVertex < 16; firstAngle += 0x100, firstVertex++) {
        D_801EDB64->Points[buffer][firstVertex].vx = D_801EDB64->Center.vx + ((radius * rsin(firstAngle)) >> 12);
        D_801EDB64->Points[buffer][firstVertex].vy = D_801EDB64->Center.vy;
        D_801EDB64->Points[buffer][firstVertex].vz = D_801EDB64->Center.vz + ((radius * rcos(firstAngle)) >> 12);
    }
    for (ring = 1; ring < 16; ring++) {
        buffer ^= 1;
        angle -= 0x40;
        D_801EDB64->Center = D_801F03C4[ring].Center;
        radius = D_801F03C4[ring].Radius;
        for (i = 0, theta = angle; i < 16; theta += 0x100, i++) {
            D_801EDB64->Points[buffer][i].vx = D_801EDB64->Center.vx + ((radius * rsin(theta)) >> 12);
            D_801EDB64->Points[buffer][i].vy = D_801EDB64->Center.vy;
            D_801EDB64->Points[buffer][i].vz = D_801EDB64->Center.vz + ((radius * rcos(theta)) >> 12);
        }
        for (i = 0; i < 16; i++) {
            // Ring zero is unused; its base lies 60 entries into the callback storage.
#ifdef PLATFORM_PSYZ
            // On the PS1, ring 1 is D_801F0504[0]. Natively D_801F0504 has its
            // own storage (docs/native/native-forms.md).
            quad = &D_801F0504[ring - 1][i][D_801EDB60];
#else
            quad = &((POLY_FT4(*)[16][2]) & D_801EFF14[60])[ring][i][D_801EDB60];
#endif
            D_801EDB64->Depth = RotAverage4(
                &D_801EDB64->Points[buffer][i], &D_801EDB64->Points[buffer][(i + 1) % 16],
                &D_801EDB64->Points[buffer ^ 1][i], &D_801EDB64->Points[buffer ^ 1][(i + 1) % 16], (s32*)&quad->x0,
                (s32*)&quad->x1, (s32*)&quad->x2, (s32*)&quad->x3, &D_801EDB64->DepthCue, &D_801EDB64->Flags);
            if (!(D_801EDB64->Flags & 0x60000)) {
                *(s32*)&quad->r0 = color;
                AddPrim(&g_cDb->unk70[D_801EDB64->Depth >> 2], quad);
            }
        }
    }
    D_801EDB60 ^= 1;
}

void func_801B3A08(s32 radius, s32 height, s32 size, s32 rotation) {
    s32 i;
    s32 progress;
    s32 eased;
    s32 j;
    s32 verticalOffset;

    for (i = 15; i >= 0; i--) {
        progress = (i << 12) / 15;
        if (i > 0) {
            D_801F03C4[i].Angle.vx = (u16)D_801F03C4[i - 1].Angle.vx + (rand() % 32 - 16);
            D_801F03C4[i].Angle.vy = (u16)D_801F03C4[i - 1].Angle.vy + (rand() % 32 - 16);
            D_801F03C4[i].Angle.vz = (u16)D_801F03C4[i - 1].Angle.vz + (rand() % 32 - 16);
        } else {
            D_801F03C4[i].Angle.vx = D_801EDB68.vx;
            D_801F03C4[i].Angle.vy = D_801EDB68.vy;
            D_801F03C4[i].Angle.vz = D_801EDB68.vz;
            D_801EDB70.vx += rand() % 256 - 128;
            D_801EDB70.vy += rand() % 256 - 128;
            D_801EDB70.vz += rand() % 256 - 128;
            D_801EDB68.vx += (rsin(D_801EDB70.vx) << 9) >> 12;
            D_801EDB68.vy += (rsin(D_801EDB70.vy) << 9) >> 12;
            D_801EDB68.vz += (rsin(D_801EDB70.vz) << 9) >> 12;
        }
        D_801EDB80->rot.vx = (u32)rsin(D_801F03C4[i].Angle.vx) >> 3;
        D_801EDB80->rot.vy = (u32)rsin(D_801F03C4[i].Angle.vy) >> 3;
        D_801EDB80->rot.vz = (u32)rsin(D_801F03C4[i].Angle.vz) >> 3;
        RotMatrixYXZ(&D_801EDB80->rot, &D_801EDB80->matrix);
        D_801EDB80->rot.vx = (size * (((progress * 0xE00) >> 12) + 0x200)) >> 12;
        D_801EDB80->rot.vy = 0;
        D_801EDB80->rot.vz = 0;
        ApplyMatrixSV(&D_801EDB80->matrix, &D_801EDB80->rot, &D_801EDB80->rot);
        verticalOffset = (radius * progress) >> 12;
        D_801F03C4[i].Center.vx = D_801EDB80->rot.vx;
        D_801F03C4[i].Center.vy = (u16)(D_801EDB80->rot.vy >> 4) - verticalOffset;
        D_801F03C4[i].Center.vz = D_801EDB80->rot.vz + 7000;
        eased = rsin(((progress << 11) >> 12) + rotation);
        for (j = 0; j <= 0; j++) {
            eased = rsin(eased / 4);
        }
        D_801F03C4[i].Radius = (height * (0x1000 - ((eased << 11) >> 12))) >> 12;
    }
}

void func_801B3E90(void) {
    Choco0Data* effect;
    s32 frame;
    s32 brightness;
    s32 progress;
    s32 eased;
    s32 radius;
    s32 height;
    s32 size;
    s32 rotation;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 0 && D_80062D98 == 0) {
        func_801B3464();
    }
    frame = effect->AnimationFrame;
    if (frame < 10) {
        brightness = (frame << 7) / 10;
    } else {
        brightness = 0x80;
    }
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 50) {
            i = 0;
            progress = (frame << 12) / 50;
            radius = ((progress * 19000) >> 12) + 1000;
            height = ((progress * 3000) >> 12) + 1000;
            size = ((progress * 900) >> 12) + 100;
            eased = 0x1000 - progress;
            do {
                eased = rsin(eased / 4);
                i++;
            } while (i <= 0);
            eased = 0x1000 - eased;
            rotation = (-((eased << 12) >> 1) >> 12) + 0x800;
        } else {
            frame -= 50;
            if (frame < 120) {
                radius = 20000;
                height = 4000;
                size = 1000;
                rotation = 0;
            } else {
                frame -= 120;
                if (frame >= 15) {
                    effect->StartFrame = -1;
                    return;
                }
                radius = 20000;
                height = 4000;
                size = 1000;
                rotation = 0;
                progress = (frame << 12) / 15;
                brightness = (-(progress << 7) >> 12) + 0x80;
            }
        }
        func_801B3A08(radius, height, size, rotation);
    }
    func_801B3668(effect->AnimationFrame << 7, brightness);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

static void func_801B4104(void) {
    MATRIX matrix;

    D_801EDBA8.m[0][0] = D_801EDBA8.m[2][2] = D_801ED8B8.m[0][0];
    if (D_801ED8D8.vy != 0) {
        D_801EDBA8.t[2] = D_801ED8B8.t[2];
    } else {
        D_801EDBA8.t[2] = -D_801ED8B8.t[2];
    }
    CompMatrix(&D_801EDB88, &D_801EDBA8, &matrix);
    func_801B1C0C(&matrix, &D_801EDBC8);
}

extern ModelRenderDesc D_801EDBD0;
extern s16 D_801EDBD8;
extern void* D_801EDBE0[];

void func_801B4194(MATRIX* matrix, s32 modelIndex, u16 arg2) {
    D_801EDBD8 = arg2;
    D_801EDBD0.model = D_801EDBE0[modelIndex];
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_80163C74 = func_800D29D4(&D_801EDBD0, (u32**)g_cDb->unk70, 0xC, D_80163C74);
}

extern TuponTransform* D_801EDBEC;

void func_801B421C(void) {
    TuponSlotData* effect;
    s16 frame;

    effect = (TuponSlotData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EDBEC->rot.vx = effect->angleX * 0x10;
    D_801EDBEC->rot.vy = effect->angleY * 0x10;
    D_801EDBEC->rot.vz = effect->angleZ * 0x10;
    RotMatrixYXZ(&D_801EDBEC->rot, &D_801EDBEC->matrix);
    D_801EDBEC->matrix.t[0] = effect->Pos.vx;
    D_801EDBEC->matrix.t[1] = effect->Pos.vy;
    D_801EDBEC->matrix.t[2] = effect->Pos.vz;
    D_801EDBEC->scale.vx = D_801EDBEC->scale.vy = D_801EDBEC->scale.vz = effect->Scale;
    ScaleMatrix(&D_801EDBEC->matrix, &D_801EDBEC->scale);
    CompMatrix(&D_801EDDF8, &D_801EDBEC->matrix, &D_801EDBEC->matrix);
    func_801B4194(&D_801EDBEC->matrix, effect->StartFrame, effect->unk1A);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0xF) {
            effect->StartFrame = -1;
            return;
        }
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->velocity.vy;
        effect->angleX += 1;
        effect->angleY += 0x10;
        effect->angleZ += 0x20;
    }
}

void func_801B4378(void) {
    Choco0Data* effect;
    TuponSlotData* spawn;
    s16 nextFrame;
    s32 product;
    s32 delayRoll;
    s32 velocityRoll;
    s32 radius;
    s32 z;
    s32 angle;
    s32 x;
    s32 count;
    s32 column;
    s32 row;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        count = 0;
        do {
            count += 1;
            spawn = (TuponSlotData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B421C)];
            delayRoll = rand();
            spawn->StartFrame = delayRoll % 3;
            angle = rand() & 0xFFF;
            radius = (rand() % 4000) + 0x3E8;
            x = (s32)(radius * rsin(angle)) >> 0xC;
            product = radius * rcos(angle);
            spawn->Pos.vx = (s16)x;
            spawn->Pos.vy = 0;
            z = product >> 0xC;
            spawn->Pos.vz = z + 0x1B58;
            velocityRoll = rand();
            spawn->velocity.vy = -((velocityRoll % 200) + 0x190);
            *(s32*)&spawn->angleX = (s32)(rand() & 0xFFFFFF);
            spawn->Scale = (s16)((rand() % 384) + 0x80);
            column = (x + 0x1388) / 250 + 0x14;
            row = (z + 0x1388) / 250 + 0x14;
            spawn->unk1A = (column & 0xFF) | ((row & 0xFF) << 8);
        } while (count < 2);
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0x32) {
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801EDBF0;
extern MATRIX D_801EDC00;
extern MATRIX* D_801EDC20;

void func_801B45C0(void) {
    Choco0Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&D_801EDDF8, &D_801EDC00, D_801EDC20);
    SetRotMatrix(D_801EDC20);
    SetTransMatrix(D_801EDC20);
    D_80163C74 = func_800D29D4(&D_801EDBF0, (u32**)&g_cDb->unk70[0xFFF], 0, D_80163C74);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x78) {
            effect->StartFrame = -1;
            return;
        }
        RotMatrixY(0x10, &D_801EDC00);
    }
}

void func_801B46B4(void) {
    Choco0Data* effect;
    s32 progress;
    s32 i;
    s32 frame;
    s32 curve;
    s32 blend;
    SVECTOR* savedPos;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801EDDF0 = D_80153D20;
        }
        frame = effect->AnimationFrame;
        if (frame < 10) {
            progress = ((frame + 1) << 12) / 10;
            curve = 0x1000 - progress;
            for (i = 0; i < 2; i++) {
                curve = rsin(curve / 4);
            }
            curve = 0x1000 - curve;
            blend = curve * 5;
            // Keep the blended angle at the 16-bit precision of the camera rotation.
            progress = (u16)((u32)(progress * 3 + blend) >> 4);
            g_BattleWorldView.rot.vx = progress;
        } else {
            frame -= 10;
            if (frame < 10) {
                s32 wobble;
                s16* cameraAngle;
                progress = 0xFFB - (frame << 12) / 15;
                wobble = (progress * 32) >> 12;
                cameraAngle = &g_BattleWorldView.rot.vx;
                *cameraAngle = (frame & 1) ? wobble + 0x800 : -wobble + 0x800;
            } else {
                frame -= 10;
                if (frame < 100) {
                    g_BattleWorldView.rot.vx = 0x800;
                } else {
                    g_BattleWorldView.rot.vx = 0;
                    effect->StartFrame = -1;
                }
            }
        }
    }
    if (D_80153D28 == &g_BattleWorldView) {
        D_80153D18.vx = D_801EDC24->rot.vx = -g_BattleWorldView.rot.vx;
        D_801EDC24->rot.vz = 0;
        D_801EDC24->rot.vy = 0;
        RotMatrixYXZ(&D_801EDC24->rot, &D_801EDC24->matrix);
        SetRotMatrix(&D_801EDC24->matrix);
        savedPos = &D_801EDDF0;
        D_801EDC24->rot.vx = (u16)savedPos->vx - (u16)g_BattleCameraTarget.vx;
        D_801EDC24->rot.vy = (u16)savedPos->vy - (u16)g_BattleCameraTarget.vy;
        D_801EDC24->rot.vz = (u16)savedPos->vz - (u16)g_BattleCameraTarget.vz;
        ApplyRotMatrix(savedPos, &D_801EDC24->scale);
        D_80153D20.vx = (u16)g_BattleCameraTarget.vx + (u16)D_801EDC24->scale.vx;
        D_80153D20.vy = (u16)g_BattleCameraTarget.vy + (u16)D_801EDC24->scale.vy;
        D_80153D20.vz = (u16)g_BattleCameraTarget.vz + (u16)D_801EDC24->scale.vz;
    }
    RotMatrixYXZ(&g_BattleWorldView.rot, &D_801EDC24->matrix);
    SetRotMatrix(&D_801EDC24->matrix);
    ApplyRotMatrix(&g_BattleCameraTarget, &D_801EDC24->scale);
    g_BattleCameraTarget.vx = D_801EDC24->scale.vx;
    g_BattleCameraTarget.vy = D_801EDC24->scale.vy;
    g_BattleCameraTarget.vz = D_801EDC24->scale.vz;
    ApplyRotMatrix(&g_BattleCameraPos, &D_801EDC24->scale);
    g_BattleCameraPos.vx = D_801EDC24->scale.vx;
    g_BattleCameraPos.vy = D_801EDC24->scale.vy;
    g_BattleCameraPos.vz = D_801EDC24->scale.vz;
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

// The callback return value is unused. The non-void signature preserves its scheduling.
s32 func_801B4A6C(GospelParticleData* effect) {
    u16* frameSlot;
    s16 frame;

    func_801B1FB0((SVECTOR*)&effect->unk4, effect->unk18, -1000);
    frameSlot = &D_801EDC28.frameIndex;
    *frameSlot = effect->AnimationFrame;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= D_801D83F0[0]) {
            effect->StartFrame = -1;
        }
    }
}

// The callback return value is unused. The non-void signature preserves its scheduling.
s32 func_801B4B1C(GospelParticleData* particle) {
    u16* frameSlot;
    s16 frame;

    BattleSetBillboardMatrix((SVECTOR*)&particle->unk4, particle->unk18, -1000);
    frameSlot = &D_801EDC34.frameIndex;
    *frameSlot = particle->AnimationFrame;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        frame = (u16)particle->AnimationFrame + 1;
        particle->AnimationFrame = frame;
        if (frame >= D_801D83F0[0]) {
            particle->StartFrame = -1;
        }
    }
}

void func_801B4BCC(TuponSlotData* effect) {
    GospelParticleData* particle;
    u16 nextY;
    u16 frame;
    s16 velocity;

    D_801EDC40->rot.vx = effect->angleX * 0x10;
    D_801EDC40->rot.vy = effect->angleY * 0x10;
    D_801EDC40->rot.vz = effect->angleZ * 0x10;
    RotMatrixYXZ(&D_801EDC40->rot, &D_801EDC40->matrix);
    D_801EDC40->matrix.t[0] = effect->Pos.vx;
    D_801EDC40->matrix.t[1] = effect->Pos.vy;
    D_801EDC40->matrix.t[2] = effect->Pos.vz;
    D_801EDC40->scale.vx = D_801EDC40->scale.vy = D_801EDC40->scale.vz = effect->Scale;
    ScaleMatrix(&D_801EDC40->matrix, &D_801EDC40->scale);
    CompMatrix(&D_801EDDF8, &D_801EDC40->matrix, &D_801EDC40->matrix);
    func_801B4194(&D_801EDC40->matrix, effect->StartFrame, effect->unk1A);
    if (D_80062D98 == 0) {
        nextY = (u16)effect->Pos.vy + (u16)effect->velocity.vy;
        effect->Pos.vy = nextY;
        if ((s16)nextY < -0x4E1F) {
            particle = func_801B1E40(func_801B4A6C);
            if (particle != NULL) {
                particle->unk4 = (u16)effect->Pos.vx;
                particle->unk6 = -0x4E20;
                particle->unk8 = (u16)effect->Pos.vz;
                particle->unk18 = (rand() % 20480) + 0x3000;
            }
            frame = effect->AnimationFrame + 1;
            effect->AnimationFrame = frame;
            if ((s16)frame == 1) {
                effect->Pos.vy = -0x4E20;
                effect->velocity.vy = (u16)((rand() % 200) + 0x64);
                return;
            }
            effect->StartFrame = -1;
            return;
        }
        velocity = ((effect->velocity.vy * 0x1F) >> 5) - 0x32;
        effect->velocity.vy = velocity;
        effect->angleX = effect->angleX + 1;
        effect->angleY = effect->angleY + 8;
        effect->angleZ = effect->angleZ + 0x10;
    }
}

void func_801B4E00(void) {
    Choco0Data* effect;
    POLY_F4* quad;
    POLY_F4* prim;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    quad = D_80163C74;
    SetRotMatrix(&D_801EDDF8);
    SetTransMatrix(&D_801EDDF8);
    for (i = 0; i < D_801EDC44; i++) {
        RotTransPers4(&D_801F5004[i][1], &D_801F5004[i][2], &D_801F5004[i][0], &D_801F5004[i][3], (long*)&quad->x0,
                      (long*)&quad->x1, (long*)&quad->x2, (long*)&quad->x3, D_801EDC48, D_801EDC48 + 1);
        if (!(D_801EDC48[1] & 0x60000)) {
            prim = quad;
            *(s32*)&prim->tag = 0x05000000;
            PSYZ_TAG_WORD(prim, 0x05000000);
            *(s32*)&prim->r0 = 0x28000000;
            quad++;
            AddPrim(&g_cDb->unk70[0xFFF], prim);
        }
        RotTransPers4(&D_801F5004[i][0], &D_801F5004[i][3], &D_801F5004[i][5], &D_801F5004[i][4], (long*)&quad->x0,
                      (long*)&quad->x1, (long*)&quad->x2, (long*)&quad->x3, D_801EDC48, D_801EDC48 + 1);
        if (!(D_801EDC48[1] & 0x60000)) {
            prim = quad;
            *(s32*)&prim->tag = 0x05000000;
            PSYZ_TAG_WORD(prim, 0x05000000);
            *(s32*)&prim->r0 = 0x28000000;
            quad++;
            AddPrim(&g_cDb->unk70[0xFFF], prim);
        }
    }
    D_80163C74 = quad;
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        if (effect->AnimationFrame >= 0x2D) {
            effect->StartFrame = -1;
        }
    }
}

typedef struct {
    /* 0x00 */ PRIM_TAG(tag);
    /* 0x04 */ u32 color; // 0x2C808080: textured quad, neutral tint
    /* 0x08 */ s32 xy0;
    /* 0x0C */ u16 uv0; // u in the low byte, v in the high byte
    /* 0x0E */ u16 clut;
    /* 0x10 */ s32 xy1;
    /* 0x14 */ u16 uv1;
    /* 0x16 */ u16 tpage;
    /* 0x18 */ s32 xy2;
    /* 0x1C */ u16 uv2;
    /* 0x1E */ u16 pad1E;
    /* 0x20 */ s32 xy3;
    /* 0x24 */ u16 uv3;
    /* 0x26 */ u16 pad26;
} TuponQuad; // size:0x28

typedef struct {
    /* 0x00 */ s32 depth;
    /* 0x04 */ s32 interp;
    /* 0x08 */ s32 flag;
} TuponDepth;
extern TuponDepth* D_801EDC4C;

void func_801B5050(TuponSlotData* effect) {
    TuponQuad* quad;
    u32 color = 0x2C808080;
    u16 nextY;

    quad = D_80163C74;
    D_801EDC4C->depth = RotTransPers(&effect->Pos, (long*)&quad->xy0, &D_801EDC4C->interp, &D_801EDC4C->flag);
    if (!(D_801EDC4C->flag & 0x60000)) {
        quad->tag = 0x09000000;
        PSYZ_TAG_WORD(quad, 0x09000000);
        quad->color = color;
        quad->xy1 = (s32)(quad->xy0 + 1);
        quad->xy2 = (s32)(quad->xy0 + 0x10000);
        quad->xy3 = (s32)(quad->xy0 + 0x10001);
        quad->uv0 = effect->unk1A;
        quad->uv1 = effect->unk1A + 1;
        quad->uv2 = effect->unk1A + 0x100;
        quad->uv3 = effect->unk1A + 1;
        quad->tpage = 0x12E;
        AddPrim(&g_cDb->unk70[D_801EDC4C->depth >> 2], quad);
        D_80163C74 = quad + 1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        nextY = (u16)effect->Pos.vy + (u16)effect->velocity.vy;
        effect->Pos.vy = nextY;
        if ((s16)nextY < -0x4E1F) {
            effect->StartFrame = -1;
            return;
        }
        effect->velocity.vy = (u16)(((s32)((s16)effect->velocity.vy * 0xF) >> 4) - 0x32);
    }
}

void func_801B51E0(void) {
    Choco0Data* effect;
    TuponSlotData* particle;
    s32 i;
    s32 j;
    s32 angle;
    s32 radius;
    s32 centerX;
    s32 centerZ;
    s32 angleBase;
    s32 textureU;
    s32 textureV;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (i = 0; i < 5; i++) {
            particle = PS1_NULL_SLOT((TuponSlotData*)func_801B1E40((GospelParticleCallback)func_801B4BCC));
            particle->StartFrame = rand() % 3;
            angle = rand() & 0xFFF;
            radius = rand() % 7000 + 3000;
            centerX = (radius * rsin(angle)) >> 12;
            centerZ = (radius * rcos(angle)) >> 12;
            particle->Pos.vx = centerX;
            particle->velocity.vy = particle->Pos.vy = 0;
            particle->Pos.vz = centerZ + 7000;
            *(u32*)&particle->angleX = rand() & 0xFFFFFF;
            particle->Scale = rand() % 1536 + 256;
            textureU = (centerX + 10000) / 250;
            textureV = (centerZ + 10000) / 250;
            particle->unk1A = (u8)textureU | ((u8)textureV << 8);
            radius = (particle->Scale * 625) >> 9;
            for (j = 0, angleBase = 0; j < 6; angleBase += 0x2AA, j++) {
                angle = angleBase + rand() % 512;
                D_801F5004[D_801EDC44][j].vx = ((radius * rsin(angle)) >> 12) + centerX;
                D_801F5004[D_801EDC44][j].vy = 0;
                D_801F5004[D_801EDC44][j].vz = ((radius * rcos(angle)) >> 12) + centerZ + 7000;
            }
            D_801EDC44++;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 50) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B550C(void) {
    Choco0Data* effect;
    BattleModel* model;
    GospelParticleData* particle;
    s32 count;
    s32 spread;
    s32 angle;
    s32 velocityY;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        velocityY = (u16)effect->u.velocity.vy - 0x32;
        effect->u.velocity.vy = velocityY;
        model = &g_BattleModels[effect->StartFrame];
        model->rootTrans.vy = (u16)model->rootTrans.vy + velocityY;
        if ((s16)model->rootTrans.vy - model->collisionRadius < -0x4E1F) {
            model->rootTrans.vy = model->collisionRadius - 0x4E20;
            count = 0;
            spread = 0;
            do {
                count += 1;
                particle = PS1_NULL_SLOT(func_801B1E40(func_801B4B1C));
                angle = spread + (rand() % 819);
                particle->unk4 = (u16)model->rootTrans.vx + ((model->collisionRadius * rsin(angle)) >> 12);
                particle->unk6 = -0x4E20;
                particle->unk8 = (u16)model->rootTrans.vz + ((model->collisionRadius * rcos(angle)) >> 12);
                particle->unk18 = (rand() % 20480) + 0x3000;
                spread += 0x333;
            } while (count < 5);
            if (effect->AnimationFrame == 0) {
                effect->u.velocity.vy = (rand() % 200) + 200;
                effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
                return;
            }
            func_800D5774(effect->StartFrame);
            effect->StartFrame = -1;
        }
    }
}

void func_801B550C(void);

void func_801B575C(s16 startFrame) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B550C)];
    effect->StartFrame = startFrame;
    effect->u.velocity.vy = 0;
}

void func_801B57A8(void) {
    s32 unused[4]; // Reserved local storage in the original frame.
    Choco0Data* effect;
    s32 frame;
    s32 i;
    s16* height;
    s16* count;
    s16* activeCount;
    u8* flags;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            effect->AnimationFrame++;
            return;
        }
        frame = effect->AnimationFrame;
        if (frame == 1) {
            height = &D_80153D20.vy;
            *height = -0xBB8;
            D_80153BCC = 0x1000;
            D_80153BE2 = 0;
            D_80153BE1 = 0;
            D_80153BE0 = 0;
            D_80153BBE = 0xC00;
            i = 0;
            if (D_80153BC8 > 0) {
                activeCount = height - 0xAD;
                flags = (u8*)height - 0x12B;
                do {
                    *flags++ |= 8;
                    i++;
                } while (i < *activeCount);
            }
        }
        if (frame >= 5) {
            D_80153BCC = 0x1000 - (((frame - 5) << 12) / 10);
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 0xF) {
            count = &D_80153BC8;
            i = 0;
            if (*count > 0) {
                flags = (u8*)count + 0x2F;
                do {
                    *flags++ &= 0xF7;
                    i++;
                } while (i < *count);
            }
            effect->StartFrame = -1;
        }
    }
}

void func_801B592C(void) {
    s32 i;
    BattleModel* actor;
    s32* model;
    MATRIX* matrix;
    u_long* ot;

    ot = TUPON_OT(D_801EDC68);
    ClearOTagR(ot, 0x1000);
    actor = &g_BattleModels[EFFECT_MODEL_SLOT];
    for (i = 0; i < actor->numBones; i++) {
        matrix = &actor->boneTransforms[i].m;
        RotMatrixYXZ(&actor->boneTransforms[i].rot, D_801EDC6C);
        D_801EDC6C->t[0] = actor->boneTransforms[i].trans.vx;
        D_801EDC6C->t[1] = actor->boneTransforms[i].trans.vy;
        D_801EDC6C->t[2] = actor->boneTransforms[i].trans.vz;
        CompMatrix(actor->boneTransforms[i].parentMatrix, D_801EDC6C, matrix);
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        model = actor->boneModels[i];
        D_801EDC58.model = model;
        if (model != NULL) {
            D_80163C74 = func_800D29D4(&D_801EDC58, (u_long**)ot, 0xC, D_80163C74);
        }
    }
    AddPrims(&g_cDb->unk4080[1], OT_ENTRY(ot, 0xFFF), ot);
    D_801EDC68 ^= 1;
}

void func_801B5AB0(void) {
    Choco0Data* effect;
    s32 frame;
    s32 weight;
    s32 i;
    BattleModel* model;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = &g_BattleModels[EFFECT_MODEL_SLOT];
    if (effect->AnimationFrame == 0) {
        RotMatrixYXZ(&D_801EDC70, &model->stageMatrix);
    }
    frame = effect->AnimationFrame;
    if (frame < 10) {
        weight = (frame << 12) / 10;
        i = 0;
        do {
            weight = rsin(weight / 4);
            i++;
        } while (i <= 0);
        model->stageMatrix.t[0] = D_801EDC7C.vx + (((D_801EDC84.vx - D_801EDC7C.vx) * weight) >> 12);
        model->stageMatrix.t[1] = D_801EDC7C.vy + (((D_801EDC84.vy - D_801EDC7C.vy) * weight) >> 12);
        model->stageMatrix.t[2] = D_801EDC7C.vz + (((D_801EDC84.vz - D_801EDC7C.vz) * weight) >> 12);
    } else {
        frame -= 10;
        if (frame >= 10) {
            frame -= 10;
            if (frame < 10) {
                weight = (frame << 12) / 10;
                weight = 0x1000 - weight;
                i = 0;
                do {
                    weight = rsin(weight / 4);
                    i++;
                } while (i <= 0);
                weight = 0x1000 - weight;
                model->stageMatrix.t[0] = D_801EDC84.vx + (((D_801EDC8C.vx - D_801EDC84.vx) * weight) >> 12);
                model->stageMatrix.t[1] = D_801EDC84.vy + (((D_801EDC8C.vy - D_801EDC84.vy) * weight) >> 12);
                model->stageMatrix.t[2] = D_801EDC84.vz + (((D_801EDC8C.vz - D_801EDC84.vz) * weight) >> 12);
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    func_801B592C();
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        D_801EDC78 = BattleModelReadAnimStream(model->boneTransforms, D_801EDC78, model->numBones, D_801D84B4);
    }
}

void BattleAddDrawModePrim(u_long* ot, u16 tpage);
void DpqColor(CVECTOR* color, s32 depth, CVECTOR* out);
extern u8 D_800F8380;
extern u8 D_801EDC98;
extern CVECTOR D_801EDCB4;
extern s32 D_801EDCB8;

void func_801B5D00(void) {
    Choco0Data* effect;
    s16 frame;
    s32 depth;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 20) {
        depth = (frame << 12) / 20;
        SetFarColor(0xFF, 0xFF, 0xFF);
        DpqColor(&D_801EDCB4, depth, (CVECTOR*)((D_801EDCB8 * 0x10) + &D_801EDC98));
        BattleAddDrawModePrim(g_cDb->unk40A4, 0x20);
        // two TILEs in PS1 layout in the file's bytes (PS1_PRIM: a PSY-Z copy natively)
        AddPrim(g_cDb->unk40A4, PS1_PRIM((D_801EDCB8 * 0x10) + (&D_801EDC98 - 4)));
        BattleAddDrawModePrim(g_cDb->unk40A4, 0x40);
        D_801EDCB8 ^= 1;
    } else {
        effect->StartFrame = -1;
        D_800F8380 |= 4;
        return;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

static void func_801B5E5C(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 != 0) {
        return;
    }
    if (effect->AnimationFrame == 0) {
        func_801B21C8(4);
    } else if (effect->AnimationFrame == 4) {
        func_801B2258(4);
        effect->StartFrame = -1;
    }
    effect->AnimationFrame++;
}

void func_801B5EE8(void) {
    Choco0Data* effect;
    Choco0Data* particle;
    TuponQueueEvent* event;
    s32 frame;
    s32 i;
    s32 targetMask;
    u16* savedHeight;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &D_801ED8B8, &D_801EDDF8);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 5) {
            if (frame == 0) {
                BattleEffectRegister(func_801B22B4);
                BattleFixedPointRampUpdateInit(0x1000, 5);
            }
        } else if ((frame -= 5) < 50) {
            if (frame == 0) {
                BattleEffectRegister(func_801B2760);
                BattleEffectRegister(func_801B2CD0);
                event = (TuponQueueEvent*)BattleEventQueuePush(7);
                event->parameter = 3;
                event->texture = D_801B6660;
                BattleAkaoCommand(0x22, 0x40, 0x21A, 0x21B, 0x21C);
            }
        } else if ((frame -= 50) < 10) {
            // No event in this interval.
        } else if ((frame -= 10) < 10) {
            if (frame == 9) {
                event = (TuponQueueEvent*)BattleEventQueuePush(1);
                event->pos[0] = 0;
                event->pos[1] = -20000;
                event->pos[2] = D_801ED8B8.t[2];
                event->parameter = D_801ED8D8.vy + 0x800;
                BattleEffectRegister(func_801B57A8);
            }
        } else if ((frame -= 10) < 15) {
            if (frame == 0) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B2F4C)];
                particle->Pos = D_801EDCBC;
                particle->u.velocity = D_801EDCC4;
            }
        } else if ((frame -= 15) < 30) {
            // No event in this interval.
        } else if ((frame -= 30) < 35) {
            if (frame == 0) {
                BattleAkaoCommand(0x22, 0x40, 0x21D, 0x21E, 0x21F);
            }
            if (frame == 34) {
                func_801B4104();
            }
        } else if ((frame -= 35) < 15) {
            if (frame == 0) {
                BattleEffectRegister(func_801B32B8);
            }
        } else if ((frame -= 15) < 30) {
            if (frame == 0) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B3E90)];
                particle->Pos.vx = rand() & 0xFFF;
                particle->Pos.vy = rand() & 0xFFF;
                particle->Pos.vz = rand() & 0xFFF;
                particle->u.velocity.vx = particle->u.velocity.vy = particle->u.velocity.vz = 0;
                BattleEffectRegister(func_801B4378);
            }
        } else if ((frame -= 30) < 20) {
            // No event in this interval.
        } else if ((frame -= 20) < 30) {
            // No event in this interval.
        } else if ((frame -= 30) < 35) {
            if (frame == 34) {
                func_800C610C();
                BattleSetLoadTimToVram(D_801B6660, 0, 0, 0);
                BattleEffectRegister(func_801B46B4);
            }
            if (frame == 30) {
                BattleEffectRegister(func_801B5E5C);
                BattleAkaoCommand(0x22, 0x40, 0x220, 0x221, 0x222);
            }
        } else if ((frame -= 35) < 25) {
            if (frame == 0) {
                BattleEffectRegister(func_801B45C0);
            }
            if (frame == 23) {
                BattleEventQueuePush(2);
            }
        } else if ((frame -= 25) < 45) {
            if (frame == 0) {
                BattleEffectRegister(func_801B51E0);
                BattleEffectRegister(func_801B4E00);
                BattleEffectRegister(func_801B5D00);
                BattleAkaoCommand(0x22, 0x40, 0x223, 0x224, 0x225);
            }
            if (frame == 10 && D_801517B4 != 0) {
                MagicAnimationRegister(D_801517B4, 0, 2, (MagicEntry)func_801B575C);
            }
        } else if ((frame -= 45) < 50) {
            if (frame == 25) {
                func_801B21C8(15);
            }
            if (frame == 49) {
                i = 0;
                targetMask = D_801EDE18;
                for (savedHeight = D_801EDE1C; i < 10; savedHeight++, i++) {
                    if ((targetMask >> i) & 1) {
                        g_BattleModels[i].rootTrans.vy = *savedHeight;
                    }
                }
                D_800F5B74 = 0;
                D_800F8380 &= 0xFB;
            }
        } else {
            func_801B2258(5);
            if (~D_801517B4 & D_801EDE18) {
                for (i = 0; i < 10; i++) {
                    if (((~D_801517B4 & D_801EDE18) >> i) & 1) {
                        func_800D5774(i);
                    }
                }
            }
            D_800F8380 = 0;
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B64C8(s32 targetMask, s32 callbackArg) {
    SVECTOR center;
    s32 cameraZ;
    s32 i;
    u16* rotation;

    BattleSetLoadTimToVram(D_801B6660, 0, 0, 0);
    D_801EDE18 = targetMask;
    BattleEntityGetCenter(targetMask, &center);
    if (center.vz < g_BattleModels[callbackArg].rootTrans.vz) {
        D_801ED8D8.vy = 0x800;
        cameraZ = center.vz + 0x1B58;
    } else {
        cameraZ = center.vz - 0x1B58;
    }
    ((VECTOR*)D_801ED8B8.t)->vz = cameraZ;
    RotMatrixYXZ(&D_801ED8D8, (MATRIX*)D_801ED8B8.m);
    i = 0;
    rotation = D_801EDE1C;
    for (; i < 10; i++) {
        *rotation++ = g_BattleModels[i].rootTrans.vy;
    }
    func_801B1E1C();
    BattleEffectRegister(func_801B1EB8);
    if (~D_801517B4 & D_801EDE18) {
        *D_801EDE30 = 0xF;
    } else {
        *D_801EDE30 = 0;
    }
    func_801B10E8(D_801ED928, &D_801ED8B8, callbackArg);
    BattleEffectRegister(func_801B5EE8);
    D_800F8380 |= 8;
}
