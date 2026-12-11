//! PSYQ=3.3 CC1=2.6.3

// Preserve both reads of the pause flag.
#define FF7_PAUSE_FLAG_VOLATILE
#include "common.h"
#include <psxsdk/inline_o.h>

#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
extern s16 D_801F7270[2];
extern EffectModel D_801DCCD0;
extern BattleWorldView D_801F6238;
extern u16 D_801F1D10;
extern u8 D_801DC840[];
extern void* D_80163C74;
extern u8 D_8015120C[];
extern SpriteRenderDesc D_801F1C6C;
extern u8 D_801F1C60;
extern u8 D_801F1C61;
extern u8 D_801F1C62;
extern u8 D_801F1CAC;
extern u8 D_801F1CB0;
extern u8 D_801F1CB1;
extern u8 D_801F1CB2;
extern MATRIX D_801F1CB8;
extern s32 D_801F1CD8;
extern s32 D_801F1C5C;
extern s32 D_801F1C68;
extern MATRIX D_801F5EA4[];
extern BattleModelSub D_801540D4;
extern u8 D_801F6210;
extern s16 D_801F6220;
extern s16 D_801F6222;
extern s16 D_801F6224;
extern s16 D_801F6226;
extern s16 D_801F621C;
extern s16 D_801F621E;
extern u8 D_800F5B70;
extern u8 D_800F5B71;
extern u8 D_800F5B72;
extern s16 D_800F5B74;
extern u8 D_800F8380;
extern u16 D_801F1CE8;
extern u16 D_801F1CEA;
extern SVECTOR D_801F1CEC;
extern OT_TYPE D_801F1E20[0x1000];
extern u16 D_801F5E20[2];
extern DR_OFFSET D_801F5E24;
extern DR_AREA D_801F5E30;
extern DR_ENV D_801F5E3C;
extern DB g_db[2];
extern s16 D_801517B4;
extern u8 D_801F7260[];
extern SVECTOR D_801F5E94;
extern SVECTOR D_801F5E9C;
extern RECT D_801F1CF4;
extern s32 D_801F1CFC;
extern s32 D_801F5E7C;
extern s32 D_801F5E80;
extern s32 D_801F5E84;
extern s32 D_801F5E88;
extern s32 D_801F5E8C;
extern s32 D_801F5E90;
void func_801B2D88(SVECTOR* center, s32 scale);
extern RECT D_801F1DAC;
extern RECT D_801F1DB4;
extern CVECTOR D_801F1D34;
extern POLY_FT4 D_801F7284[2][2];
extern DVECTOR D_801F7324[2][4];
typedef struct {
    SVECTOR Rotation;
    MATRIX Matrix;
} OdinCameraScratch;
extern OdinCameraScratch* D_801F1D04;
void func_801B30B4(void);
void func_801B4B98(void);
void func_801B33DC(void);
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
void BattleSetStoreFromVram(RECT* area, u_long* data);
void BattleEnqueueLoadImage(RECT* area, u_long* data);
void BattleComputeRelativeMatrix(BattleWorldView* view, BattleModelSub* bone, MATRIX* out);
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
void func_801B00A4(void);
void func_801B3A10(void);
extern Choco0Data g_BattleEffectSlots[];
extern MATRIX D_801DCCA8;
extern SVECTOR D_801DCCC8;
extern s16 D_801F1A4C[];
extern s16 D_801F1B44[];
extern s16 D_801F1D14[];
extern u_long D_801B53B0[];
extern s16 D_80151A50[];
s32 BattleCountSetBits(s32 targetMask);
void func_801B4DD4(void);
void func_801B447C(void);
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
extern TuponCameraPath D_801F1DC0;
extern TuponCameraPath D_801F1DEC;
extern TuponCameraPath* D_801F1E18;
extern TuponCameraPath* D_801F1E1C;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;
extern MATRIX D_801F1C3C;
extern MATRIX D_801F1C88;
extern MATRIX* D_801F1CA8;
extern ModelRenderDesc D_801F1C78;
extern ModelRenderDesc D_801F1D20;
extern MATRIX* D_801F1D30;
void func_801B5264(s32 targetMask, s32 callbackArg);
void* func_801B114C(ModelRenderDesc* desc, OT_TYPE* ot, s32 otLen, void* prim);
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
    SVECTOR position;
    SVECTOR unused[2];
    MATRIX matrix;
} OdinRenderScratch;
extern SVECTOR D_801F1D4C;
extern BattleModel* D_801F1D54;
extern s32 D_801F1D6C;
extern s32 D_801F1D70;
extern s32 D_801F1D74;
extern ModelRenderDesc D_801F1D78[2];
extern s32 D_801F1D98;
extern s32 D_801F1D9C;
extern OdinRenderScratch* D_801F1DA0;
void* func_801B1C40(ModelRenderDesc* desc, OT_TYPE* ot, s32 otLen, void* prim);

EffectModel* func_801B0040(s32 targetMask, s32 callbackArg) {
    func_801B5264(targetMask, callbackArg);
    return &D_801DCCD0;
}

static s32 func_801B0068(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801F7270[-word - 1];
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
            D_801F1DC0.ActorIndex = -1;
            D_801F1DEC.ActorIndex = -1;
            D_801F1DC0.FramesLeft = 0;
            D_801F1DEC.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801F1DC0.FramesLeft == 0 || D_801F1DEC.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801F1E18 = &D_801F1DC0;
                D_801F1E1C = &D_801F1DEC;
            } else {
                D_801F1E18 = &D_801F1DEC;
                D_801F1E1C = &D_801F1DC0;
            }
            D_801F1E18->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801F1E18->Opcode) {
            case CAM_OP_SET_POS:
                D_801F1E18->Pos.vx = *effect->u.camera.Script++;
                D_801F1E18->Pos.vy = *effect->u.camera.Script++;
                D_801F1E18->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801F1E18->FramesLeft = func_801B0068(&effect->u.camera.Script);
                D_801F1E18->Step.vx = (*effect->u.camera.Script++ - D_801F1E18->Pos.vx) / D_801F1E18->FramesLeft;
                D_801F1E18->Step.vy = (*effect->u.camera.Script++ - D_801F1E18->Pos.vy) / D_801F1E18->FramesLeft;
                D_801F1E18->Step.vz = (*effect->u.camera.Script++ - D_801F1E18->Pos.vz) / D_801F1E18->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801F1E1C->Pos.vx - D_801F1E18->Pos.vx;
                delta->vy = D_801F1E1C->Pos.vy - D_801F1E18->Pos.vy;
                delta->vz = D_801F1E1C->Pos.vz - D_801F1E18->Pos.vz;
                D_801F1E18->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801F1E18->StartPos = D_801F1E18->Pos;
                D_801F1E18->FramesLeft = func_801B0068(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801F1E18->Step.vx = (delta->vx - D_801F1E18->Pos.vx) / D_801F1E18->FramesLeft;
                D_801F1E18->Step.vy = (delta->vy - D_801F1E18->Pos.vy) / D_801F1E18->FramesLeft;
                D_801F1E18->Step.vz = (delta->vz - D_801F1E18->Pos.vz) / D_801F1E18->FramesLeft;
                if (D_801F1E1C->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801F1E1C->Pos.vx + D_801F1E1C->Step.vx * D_801F1E1C->FramesLeft;
                    otherEnd->vy = D_801F1E1C->Pos.vy + D_801F1E1C->Step.vy * D_801F1E1C->FramesLeft;
                    otherEnd->vz = D_801F1E1C->Pos.vz + D_801F1E1C->Step.vz * D_801F1E1C->FramesLeft;
                } else {
                    otherEnd->vx = D_801F1E1C->Pos.vx;
                    otherEnd->vy = D_801F1E1C->Pos.vy;
                    otherEnd->vz = D_801F1E1C->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801F1E18->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801F1E18->u.dolly.Distance) /
                    D_801F1E18->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801F1E18->FramesLeft = func_801B0068(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801F1E18->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801F1E18->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801F1E18->Pos.vz;
                D_801F1E18->StartPos.vx = ((delta->vx - D_801F1E18->Step.vx * D_801F1E18->FramesLeft) * 2) /
                                          (D_801F1E18->FramesLeft * D_801F1E18->FramesLeft);
                D_801F1E18->StartPos.vy = ((delta->vy - D_801F1E18->Step.vy * D_801F1E18->FramesLeft) * 2) /
                                          (D_801F1E18->FramesLeft * D_801F1E18->FramesLeft);
                D_801F1E18->StartPos.vz = ((delta->vz - D_801F1E18->Step.vz * D_801F1E18->FramesLeft) * 2) /
                                          (D_801F1E18->FramesLeft * D_801F1E18->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801F1E18->FramesLeft = func_801B0068(&effect->u.camera.Script);
                D_801F1E18->EaseIterations = *effect->u.camera.Script++;
                D_801F1E18->u.ease.Progress = 0;
                D_801F1E18->StartPos.vx = D_801F1E18->Pos.vx;
                D_801F1E18->StartPos.vy = D_801F1E18->Pos.vy;
                D_801F1E18->StartPos.vz = D_801F1E18->Pos.vz;
                D_801F1E18->u.ease.ProgressStep = 0x1000 / D_801F1E18->FramesLeft;
                D_801F1E18->Step.vx = *effect->u.camera.Script++ - D_801F1E18->Pos.vx;
                D_801F1E18->Step.vy = *effect->u.camera.Script++ - D_801F1E18->Pos.vy;
                D_801F1E18->Step.vz = *effect->u.camera.Script++ - D_801F1E18->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801F1E18->ActorIndex = *effect->u.camera.Script++;
                if (D_801F1E18->ActorIndex == 0) {
                    D_801F1E18->ActorIndex = effect->Scale;
                }
                D_801F1E18->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801F1E18->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 8:
                D_801F1E18->FramesLeft = func_801B0068(&effect->u.camera.Script);
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801F1E18 = &D_801F1DC0;
        D_801F1E1C = &D_801F1DEC;
        for (i = 0; i < 2; i++) {
            switch (D_801F1E18->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801F1E18->Step.vx += D_801F1E18->StartPos.vx;
                D_801F1E18->Step.vy += D_801F1E18->StartPos.vy;
                D_801F1E18->Step.vz += D_801F1E18->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801F1E18->Pos.vx += D_801F1E18->Step.vx;
                D_801F1E18->Pos.vy += D_801F1E18->Step.vy;
                D_801F1E18->Pos.vz += D_801F1E18->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801F1E18->StartPos.vx += D_801F1E18->Step.vx;
                D_801F1E18->StartPos.vy += D_801F1E18->Step.vy;
                D_801F1E18->StartPos.vz += D_801F1E18->Step.vz;
                D_801F1E18->u.dolly.Distance += D_801F1E18->u.dolly.DistanceStep;
                worldPos->vx = D_801F1E1C->Pos.vx - D_801F1E18->StartPos.vx;
                worldPos->vy = D_801F1E1C->Pos.vy - D_801F1E18->StartPos.vy;
                worldPos->vz = D_801F1E1C->Pos.vz - D_801F1E18->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801F1E18->Pos.vx = D_801F1E1C->Pos.vx - ((delta->vx * D_801F1E18->u.dolly.Distance) >> 12);
                D_801F1E18->Pos.vy = D_801F1E1C->Pos.vy - ((delta->vy * D_801F1E18->u.dolly.Distance) >> 12);
                D_801F1E18->Pos.vz = D_801F1E1C->Pos.vz - ((delta->vz * D_801F1E18->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801F1E18->u.ease.Progress += D_801F1E18->u.ease.ProgressStep;
                for (j = 0; j < D_801F1E18->EaseIterations; j++) {
                    t = rsin(t / 4);
                }
                D_801F1E18->Pos.vx = D_801F1E18->StartPos.vx + ((D_801F1E18->Step.vx * t) >> 12);
                D_801F1E18->Pos.vy = D_801F1E18->StartPos.vy + ((D_801F1E18->Step.vy * t) >> 12);
                D_801F1E18->Pos.vz = D_801F1E18->StartPos.vz + ((D_801F1E18->Step.vz * t) >> 12);
                break;
            }
            D_801F1E18->FramesLeft--;
            D_801F1E18 = &D_801F1DEC;
            D_801F1E1C = &D_801F1DC0;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801F1DC0.Opcode != 8) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801F1DC0.ActorIndex == -1) {
                RotTrans(&D_801F1DC0.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801F1DC0.Pos, worldPos);
                if (D_801F1DC0.PartIndex != -1) {
                    BattleGetPartPosition(D_801F1DC0.ActorIndex, D_801F1DC0.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801F1DC0.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801F1DC0.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801F1DC0.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801F1DEC.Opcode != 8) {
            if (D_801F1DEC.ActorIndex == -1) {
                RotTrans(&D_801F1DEC.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801F1DEC.Pos, worldPos);
                if (D_801F1DEC.PartIndex != -1) {
                    BattleGetPartPosition(D_801F1DEC.ActorIndex, D_801F1DEC.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801F1DEC.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801F1DEC.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801F1DEC.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801F1DC0.Opcode != 8) {
            g_BattleCameraPos = D_801F1DC0.Pos;
        }
        if (D_801F1DEC.Opcode != 8) {
            g_BattleCameraTarget = D_801F1DEC.Pos;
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

void* func_801B114C(ModelRenderDesc* desc, OT_TYPE* ot, s32 otLen, void* prim) {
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
    s32 uvOffset;

    vertices = (u8*)(desc->model + 1);
    entry = vertices + desc->model[0];
    count = *(s16*)entry;
    entry += 2;
    tpage = (u16)desc->tpage + (*(u16*)entry & 0x19F);
    entry += 2;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    uvOffset = (desc->clut << 16) | (s16)desc->uvOffset;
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
                    addPrim(&ot[depth >> (14 - otLen)], prim);
                    gte_stsxy3(&((POLY_FT3*)prim)->x0, &((POLY_FT3*)prim)->x1, &((POLY_FT3*)prim)->x2);
                    *(u32*)&poly->u0 = ((ModelTexTri*)entry)->uv0Clut + uvOffset;
                    *(u16*)&poly->u1 = ((ModelTexTri*)entry)->uv1 + uvOffset;
                    *(u16*)&poly->u2 = ((ModelTexTri*)entry)->uv2 + uvOffset;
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
                    addPrim(&ot[depth >> (14 - otLen)], prim);
                    *(u32*)&poly->u0 = ((ModelTexQuad*)entry)->uv0Clut + uvOffset;
                    *(u16*)&poly->u1 = ((ModelTexQuad*)entry)->uv1 + uvOffset;
                    *(u16*)&poly->u2 = ((ModelTexQuad*)entry)->uv2 + uvOffset;
                    *(u16*)&poly->u3 = ((ModelTexQuad*)entry)->uv3 + uvOffset;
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
                    addPrim(&ot[depth >> (14 - otLen)], prim);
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
                    addPrim(&ot[depth >> (14 - otLen)], prim);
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

void* func_801B1C40(ModelRenderDesc* desc, OT_TYPE* ot, s32 otLen, void* prim) {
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

    vertices = (u8*)(desc->model + 1);
    entry = vertices + desc->model[0];
    entry += 8;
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
                    depth -= 0x60;
                    if (depth < 0x40) {
                        depth = 0x40;
                    }
                    addPrim(&ot[depth >> (14 - otLen)], prim);
                    gte_stsxy3(&((POLY_G3*)prim)->x0, &((POLY_G3*)prim)->x1, &((POLY_G3*)prim)->x2);
                    if (desc->color != 0) {
                        gte_ldrgb3(&((ModelColorTri*)entry)->color[0], &((ModelColorTri*)entry)->color[1],
                                   &((ModelColorTri*)entry)->color[2]);
                        gte_lddp((u16)desc->color);
                        gte_dpct();
                        gte_strgb3(&((POLY_G3*)prim)->r0, &((POLY_G3*)prim)->r1, &((POLY_G3*)prim)->r2);
                        poly->code = 0x30;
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
                    depth -= 0x60;
                    if (depth < 0x40) {
                        depth = 0x40;
                    }
                    ((POLY_G4*)prim)->tag = 0x08000000;
                    PSYZ_TAG_WORD(prim, 0x08000000);
                    addPrim(&ot[depth >> (14 - otLen)], prim);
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
                        poly->code = 0x38;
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

MATRIX* func_801B2200(SVECTOR* pos, s32 scale, s32 depthBias) {
    VECTOR normal;
    s32 flag;

    D_801F1C3C.m[0][0] = D_801F1C3C.m[1][1] = D_801F1C3C.m[2][2] = scale;
    SetRotMatrix(&D_801F6238);
    SetTransMatrix(&D_801F6238);
    RotTrans(pos, (VECTOR*)D_801F1C3C.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)D_801F1C3C.t, &normal);
        D_801F1C3C.t[0] = ((depthBias * normal.vx) >> 12) + D_801F1C3C.t[0];
        D_801F1C3C.t[1] = ((depthBias * normal.vy) >> 12) + D_801F1C3C.t[1];
        D_801F1C3C.t[2] = ((depthBias * normal.vz) >> 12) + D_801F1C3C.t[2];
    }
    SetRotMatrix(&D_801F1C3C);
    SetTransMatrix(&D_801F1C3C);
    return &D_801F1C3C;
}

MATRIX* func_801B231C(SVECTOR* pos, s32 depthBias, MATRIX* m) {
    VECTOR normal;
    s32 flag;

    SetRotMatrix(&D_801F6238.m);
    SetTransMatrix(&D_801F6238.m);
    RotTrans(pos, (VECTOR*)m->t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)m->t, &normal);
        m->t[0] = ((depthBias * normal.vx) >> 12) + m->t[0];
        m->t[1] = ((depthBias * normal.vy) >> 12) + m->t[1];
        m->t[2] = ((depthBias * normal.vz) >> 12) + m->t[2];
    }
    return m;
}

void func_801B2400(void) {
    Choco0Data* effect;
    MATRIX* m;
    s32 frame;
    s32 value;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 10) {
        value = (u32)(((s32)(frame << 12)) / 10) >> 5;
        D_801F1C62 = value;
        D_801F1C61 = value;
        D_801F1C60 = value;
    } else {
        frame -= 10;
        if (frame < 0x7D) {
            *(u32*)&D_801F1C60 = 0x2E808080;
        } else {
            frame -= 0x7D;
            if (frame >= 0x19) {
                effect->StartFrame = -1;
                return;
            }
            if (frame == 0) {
                effect->Pos.vy = -0x1324;
                effect->Pos.vx = 0;
                effect->Pos.vz = -0x1E0C;
            }
        }
    }

    m = func_801B2200(&effect->Pos, 0x2000, 0);
    m->t[0] += D_801F1C68;
    SetTransMatrix(m);
    D_80163C74 = func_800D4D90(&D_801F1C5C, &g_cDb->unk70[0xFFE], 0, D_80163C74);
    m->t[0] -= 0x1000;
    SetTransMatrix(m);
    D_80163C74 = func_800D4D90(&D_801F1C5C, &g_cDb->unk70[0xFFE], 0, D_80163C74);
    m->t[0] += 0x2000;
    SetTransMatrix(m);
    D_80163C74 = func_800D4D90(&D_801F1C5C, &g_cDb->unk70[0xFFE], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = effect->AnimationFrame + 1;
        D_801F1C68 -= 0x10;
    }
}

void func_801B25F8(void) {
    Choco0Data* data;
    s32 frame;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = data->AnimationFrame;
    if (frame >= 0x87) {
        frame -= 0x87;
        if (frame >= 0x19) {
            data->StartFrame = -1;
            return;
        }
        if (frame == 0) {
            data->Pos.vy = -0x1324;
            data->Pos.vx = 0;
            data->Pos.vz = -0x1E0C;
        }
    }
    func_801B2200(&data->Pos, 0x2000, 0);
    D_80163C74 = func_800D4D90(&D_801F1C6C, (u_long*)&g_cDb->unk70[0xFFF], 0, D_80163C74);
    if (D_80062D98 == 0) {
        data->AnimationFrame++;
    }
}

void func_801B26D0(void) {
    Choco0Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&D_801F6238, &D_801F1C88, D_801F1CA8);
    SetRotMatrix(D_801F1CA8);
    SetTransMatrix(D_801F1CA8);
    D_80163C74 = func_800D29D4(&D_801F1C78, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B27A8(void) {
    Choco0Data* effect;
    s32 frame;
    s32 value;
    s32 old;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0x23) {
        *(u32*)&D_801F1CB0 = 0x2E000000;
    } else {
        frame -= 0x23;
        if (frame < 0xA) {
            value = (((frame << 12) / 10) << 6) >> 12;
            D_801F1CB0 = value;
            D_801F1CB1 = value;
            D_801F1CB2 = value;
        } else {
            frame -= 0xA;
            if (frame < 0xF) {
                value = 0x40;
                D_801F1CB0 = value;
                D_801F1CB1 = value;
                D_801F1CB2 = value;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }

    func_801B231C(&effect->Pos, 0, &D_801F1CB8);
    SetRotMatrix(&D_801F1CB8);
    D_801F1CB8.t[0] += D_801F1CD8;
    SetTransMatrix(&D_801F1CB8);
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)&D_801F1CAC, &g_cDb->unk70[0x1005], 0, D_80163C74);
    D_801F1CB8.t[0] += 0x800;
    SetTransMatrix(&D_801F1CB8);
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)&D_801F1CAC, &g_cDb->unk70[0x1005], 0, D_80163C74);
    D_801F1CB8.t[0] += 0x800;
    SetTransMatrix(&D_801F1CB8);
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)&D_801F1CAC, &g_cDb->unk70[0x1005], 0, D_80163C74);

    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        old = D_801F1CD8;
        D_801F1CD8 = old + 8;
        if (!(D_801F1CD8 < -0x400)) {
            D_801F1CD8 = old - 0x7F8;
        }
    }
}

typedef struct {
    /* 0x00 */ s16 uvOffset;
    /* 0x02 */ u8 pad02[0x72];
} OdinActorRecord; // size:0x74

extern OdinActorRecord D_8015122E[];

void* func_801B29C8(s32 arg0, OT_TYPE* arg1, s32 arg2, void* arg3) {
    BattleModel* model;
    ModelRenderDesc desc;
    s32 i;
    void* buffer;

    model = &g_BattleModels[arg0];
    buffer = arg3;
    for (i = 0; i < model->numBones; i++) {
        if (model->boneModels[i] != NULL) {
            SetRotMatrix(&model->boneTransforms[i].m);
            SetTransMatrix(&model->boneTransforms[i].m);
            desc.model = model->boneModels[i];
            desc.flags = model->boneFlags[i] | MODEL_DEPTH_CUE | MODEL_NO_DEPTH_CUE;
            desc.uvOffset = D_8015122E[arg0].uvOffset;
            desc.color = 0;
            desc.tpage = 0x20;
            desc.clut = model->clutOffset;
            buffer = func_801B114C(&desc, arg1, arg2, buffer);
        }
    }
    return buffer;
}

void ReadGeomOffset(s32* x, s32* y);

void func_801B2B20(s32 actorIndex, RECT* area, SVECTOR* screenPos) {
    s32 geomX;
    s32 geomY;
    s32 perspective;
    s32 flags;
    MATRIX* matrix;
    OT_TYPE* orderingTable;
    u16* primitiveData;

    ClearOTagR(&D_801F1E20, 0x1000);
    orderingTable = D_801F1E20 + 0xFFE;
    primitiveData = &D_801F1CE8;
    *primitiveData = area->w;
    D_801F1CEA = area->h;
    AddPrim(orderingTable, PS1_PRIM((TILE*)((u8*)primitiveData - 0xC)));
    SetDrawArea(&D_801F5E30, area);
    AddPrim(orderingTable, &D_801F5E30);
    D_801F5E20[0] = area->x;
    D_801F5E20[1] = area->y;
    SetDrawOffset(&D_801F5E24, D_801F5E20);
    AddPrim(orderingTable, &D_801F5E24);
    ReadGeomOffset(&geomX, &geomY);
    matrix = &g_BattleModels[actorIndex].boneTransforms[g_BattleModels[actorIndex].boneIndices[0]].m;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    screenPos->vz = RotTransPers(&D_801F1CEC, (long*)screenPos, &perspective, &flags);
    SetGeomOffset(((s16)area->w / 2) - (screenPos->vx - geomX), ((s16)area->h / 2) - (screenPos->vy - geomY));
    D_80163C74 = func_801B29C8(actorIndex, D_801F1E20, 0xC, D_80163C74);
    SetGeomOffset(geomX, geomY);
    SetDrawEnv(&D_801F5E3C, &g_db[g_dbIndex ^ 1].draw);
    AddPrim(D_801F1E20 + 1, &D_801F5E3C);
    AddPrims(&g_cDb->unk4080[1], D_801F1E20 + 0xFFF, D_801F1E20);
}

void func_801B2D88(SVECTOR* center, s32 scale) {
    s32 group;
    s32 primitive;
    s32 scaledHeight;
    s32 lowerY;
    s32 upperY;
    s32 value;

    for (group = 0; group < 2; group++) {
        for (primitive = 0; primitive < 2; primitive++) {
            D_801F7284[group][primitive].tag = 0x09000000;
            PSYZ_TAG_WORD(&D_801F7284[group][primitive], 0x09000000);
            *(u32*)&D_801F7284[group][primitive].r0 = 0x2C808080;
            D_801F7284[group][primitive].tpage = 0x12C;
            D_801F7284[group][primitive].u0 = D_801F7284[group][primitive].u2 = 0;
            D_801F7284[group][primitive].u1 = D_801F7284[group][primitive].u3 = 0xFF;
        }
        scaledHeight = scale << 7;
        lowerY = -scaledHeight >> 12;
        upperY = (scaledHeight - scale) >> 12;
        D_801F7284[group][0].v0 = D_801F7284[group][0].v1 = 0;
        D_801F7284[group][0].v2 = D_801F7284[group][1].v0 = lowerY - 0x80;
        D_801F7284[group][0].v3 = D_801F7284[group][1].v1 = upperY - 0x80;
        D_801F7284[group][1].v2 = D_801F7284[group][1].v3 = 0xFF;
    }
    value = (u16)center->vx - 0x80;
    D_801F7324[1][2].vx = value;
    D_801F7324[1][0].vx = value;
    D_801F7324[0][2].vx = value;
    D_801F7324[0][0].vx = value;
    value = (u16)center->vx + 0x7F;
    D_801F7324[1][3].vx = value;
    D_801F7324[1][1].vx = value;
    D_801F7324[0][3].vx = value;
    D_801F7324[0][1].vx = value;
    value = (u16)center->vy - 0x80;
    D_801F7324[0][1].vy = value;
    D_801F7324[0][0].vy = value;
    value = (u16)center->vy + lowerY;
    D_801F7324[1][0].vy = value;
    D_801F7324[0][2].vy = value;
    value = (u16)center->vy + upperY;
    D_801F7324[1][1].vy = value;
    D_801F7324[0][3].vy = value;
    value = (u16)center->vy + 0x7F;
    D_801F7324[1][3].vy = value;
    D_801F7324[1][2].vy = value;
}

void func_801B2F70(s32 delta, s32 weight, s32 group, s32 slot) {
    s32 scaledWeight;

    if (weight < 0) {
        delta = -delta;
    }
    D_801F7284[group][slot].x0 = D_801F7284[group][slot].x2 = (u16)D_801F7324[slot][0].vx + delta;
    D_801F7284[group][slot].x1 = D_801F7284[group][slot].x3 = (u16)D_801F7324[slot][1].vx + delta;
    scaledWeight = (weight * delta) >> 12;
    D_801F7284[group][slot].y0 = (u16)D_801F7324[slot][0].vy + scaledWeight;
    D_801F7284[group][slot].y1 = (u16)D_801F7324[slot][1].vy + scaledWeight;
    D_801F7284[group][slot].y2 = (u16)D_801F7324[slot][2].vy + scaledWeight;
    D_801F7284[group][slot].y3 = (u16)D_801F7324[slot][3].vy + scaledWeight;
}

void func_801B30B4(void) {
    Choco0Data* effect;
    SVECTOR* screenPos;
    RECT* drawArea;
    s32 frame;
    s32 drawOffset;
    s32 initialOffset;
    s32 bufferIndex;
    s32 step;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame == 0) {
        if (D_80062D98 == 0) {
            drawArea = &D_801F1CF4;
            screenPos = &effect->Pos;
            func_801B2B20(effect->StartFrame, drawArea, screenPos);
            g_BattleModels[effect->StartFrame].specialFlags = D_801F7260[effect->StartFrame];
            func_800B8E48((u8)effect->StartFrame);
            D_801F5E7C = 0;
            func_801B2D88(screenPos, 0);
            D_801F5E80 = 0;
            D_801F5E84 = 0;
            D_801F5E88 = 8;
            D_801F5E8C = 0x2C808080;
            D_801F5E90 = 0x404040;
            func_800D5138(1);
        }
    } else if (frame > 0) {
        frame--;
        if (frame < 6) {
            if (frame == 0) {
                BattleFixedPointRampReconfigure(3);
            }
            initialOffset = D_801F5E7C;
            drawOffset = D_801F5E80;
            step = D_801F5E88;
            bufferIndex = D_801F1CFC;
            drawOffset += step;
            D_801F5E84 -= step;
            D_801F5E80 = drawOffset;
            D_801F5E88 = (step * 0xFF0) >> 12;
            func_801B2F70(drawOffset, initialOffset, bufferIndex, 0);
        } else {
            frame -= 6;
            if (frame >= 2) {
                effect->StartFrame = -1;
                return;
            }
            initialOffset = D_801F5E7C;
            drawOffset = D_801F5E80;
            step = D_801F5E88;
            bufferIndex = D_801F1CFC;
            drawOffset += step;
            D_801F5E84 -= step;
            D_801F5E80 = drawOffset;
            D_801F5E88 = (step * 0xFF0) >> 12;
            D_801F5E8C -= D_801F5E90;
            func_801B2F70(drawOffset, initialOffset, bufferIndex, 0);
        }
        func_801B2F70(D_801F5E84, D_801F5E7C, D_801F1CFC, 1);
        AddPrim(&g_cDb->unk70[(s32)((u16)effect->Pos.vz << 16) >> 18], &D_801F7284[D_801F1CFC][0]);
        AddPrim(&g_cDb->unk70[(s32)((u16)effect->Pos.vz << 16) >> 18], &D_801F7284[D_801F1CFC][1]);
        D_801F1CFC ^= 1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B33DC(void) {
    Choco0Data* effect;
    Choco0Data* child;
    s16 framePart;
    s16 actorIndex;
    s16 nextFrame;
    s32 endFrame;
    s32 targetMask;
    s32 randomValue;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        framePart = effect->AnimationFrame % 15;
        if (framePart == 0) {
            targetMask = *(s32*)&D_801F6238.rot;
            while (((targetMask >> effect->StartFrame) & 1) == 0) {
                effect->StartFrame++;
            }
            actorIndex = effect->StartFrame;
            if ((D_801517B4 >> actorIndex) & 1) {
                D_801F7260[actorIndex] = g_BattleModels[actorIndex].specialFlags;
                g_BattleModels[effect->StartFrame].specialFlags |= 0x10;
                BattleAkaoCommand(0x20, 0x40, 0x1A3);
            } else {
                func_800D5774(actorIndex);
            }
            actorIndex = effect->StartFrame;
            BattleGetPartPosition(actorIndex, g_BattleModels[actorIndex].boneIndices[0], &D_801F5E94);
            randomValue = rand();
            D_801F1D04->Rotation.vx = (randomValue % 0x400) - 0x200;
            D_801F1D04->Rotation.vy = 0x400;
            D_801F1D04->Rotation.vz = -(rand() & 0x7FF);
            RotMatrixYXZ(&D_801F1D04->Rotation, &D_801F1D04->Matrix);
            D_801F1D04->Rotation.vx = g_BattleModels[effect->StartFrame].collisionRadius * 0x14;
            D_801F1D04->Rotation.vy = 0;
            D_801F1D04->Rotation.vz = 0;
            ApplyMatrixSV(&D_801F1D04->Matrix, &D_801F1D04->Rotation, &D_801F1D04->Rotation);
            D_801F5E9C.vx = (u16)D_801F1D04->Rotation.vx + (u16)D_801F5E94.vx;
            D_801F5E9C.vy = (u16)D_801F1D04->Rotation.vy + (u16)D_801F5E94.vy;
            D_801F5E9C.vz = (u16)D_801F1D04->Rotation.vz + (u16)D_801F5E94.vz;
        } else if (framePart == 3) {
            if ((D_801517B4 >> effect->StartFrame) & 1) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B30B4)];
                child->StartFrame = effect->StartFrame++;
            } else {
                effect->StartFrame++;
            }
        }
        g_BattleCameraPos = D_801F5E9C;
        g_BattleCameraTarget = D_801F5E94;
        nextFrame = (u16)effect->AnimationFrame + 1;
        endFrame = D_801F6238.rot.vz;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= endFrame) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B379C(void) {
    Choco0Data* effect;
    SpriteRenderDesc* desc;
    u16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->HueEnd, 0);
    frameSlot = &D_801F1D10;
    *frameSlot = effect->AnimationFrame | 0x8000;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801DC840[0]) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B3860(s32 count) {
    Choco0Data* spawn;
    s32 i;

    for (i = 0; i < count; i++) {
        spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B379C)];
        BattleGetPartPosition(3, D_801F1D14[rand() % 6], &spawn->Pos);
        {
            s32 randomOffset = rand();
            s32 position = (u16)spawn->Pos.vx;
            position -= 200;
            randomOffset %= 400;
            spawn->Pos.vx = position + randomOffset;
        }
        {
            s32 randomOffset = rand();
            s32 position = (u16)spawn->Pos.vy;
            position -= 200;
            randomOffset %= 400;
            spawn->Pos.vy = position + randomOffset;
        }
        {
            s32 randomOffset = rand();
            s32 position = (u16)spawn->Pos.vz;
            position -= 200;
            randomOffset %= 400;
            spawn->Pos.vz = position + randomOffset;
        }
        spawn->HueEnd = rand() % 4096 + 0x1000;
    }
}

void func_801B3A10(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame + effect->StartFrame < 0xF && effect->AnimationFrame < 9) {
        D_801F1D20.color = (effect->AnimationFrame << 0xC) / 9;
    } else {
        effect->StartFrame = -1;
        return;
    }
    CompMatrix(&D_801F6238, *(MATRIX**)&effect->Scale, D_801F1D30);
    SetRotMatrix(D_801F1D30);
    SetTransMatrix(D_801F1D30);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801F1D20, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B3B3C(void) {
    Choco0Data* effect;
    Choco0Data* newEffect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B3A10)];
        newEffect->StartFrame = effect->AnimationFrame;
        BattleComputeRelativeMatrix(&D_801F6238, &D_801540D4, (MATRIX*)&D_801F5EA4[effect->AnimationFrame]);
        *(MATRIX**)&newEffect->Scale = (MATRIX*)&D_801F5EA4[effect->AnimationFrame];
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 9) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B3C14(SVECTOR* from, SVECTOR* to, s32 distance, SVECTOR* out) {
    VECTOR delta;

    delta.vx = to->vx - from->vx;
    delta.vy = to->vy - from->vy;
    delta.vz = to->vz - from->vz;
    VectorNormal(&delta, &delta);
    out->vx = from->vx + ((distance * delta.vx) >> 12) - to->vx;
    out->vy = from->vy + ((distance * delta.vy) >> 12) - to->vy;
    out->vz = from->vz + ((distance * delta.vz) >> 12) - to->vz;
}

void func_801B3D10(void) {
    s32 avgZ;
    s32 flags;
    Choco0Data* effect;
    SVECTOR* vertices;
    s32 frame;
    s32 endFrame;
    s32 phase;
    s32 depthNext;
    s32 depthCur;
    s32 otZ;
    s32 code;
    s32 rgb;
    POLY_G4* quad;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    endFrame = frame + effect->StartFrame;
    if (endFrame < 36) {
        if (frame >= 36) {
            effect->StartFrame = -1;
            return;
        }
        depthNext = ((frame + 1) << 12) / 36;
        depthCur = (frame << 12) / 36;
    } else {
        endFrame -= 36;
        if (endFrame < 24) {
            phase = frame - endFrame;
            depthNext = ((phase + 1) << 12) / 36;
            depthCur = (phase << 12) / 36;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    SetRotMatrix(&D_801F6238.m);
    SetTransMatrix(&D_801F6238.m);
    vertices = (SVECTOR*)effect->unk18;
    quad = D_80163C74;
    otZ = RotAverage4(vertices - 2, vertices - 1, (SVECTOR*)effect->unk18, vertices + 1, (s32*)&quad->x0,
                      (s32*)&quad->x1, (s32*)&quad->x2, (s32*)&quad->x3, &avgZ, &flags);
    if (!(flags & 0x60000)) {
        quad->tag = 0x08000000;
        PSYZ_TAG_WORD(quad, 0x08000000);
        DpqColor(&D_801F1D34, depthNext, (CVECTOR*)&rgb);
        code = rgb | 0x3A000000;
        *(s32*)&quad->r1 = code;
        *(s32*)&quad->r0 = code;
        DpqColor(&D_801F1D34, depthCur, (CVECTOR*)&rgb);
        *(s32*)&quad->r3 = rgb;
        *(s32*)&quad->r2 = rgb;
        AddPrim(&g_cDb->unk70[otZ >> 2], quad);
        D_80163C74 = quad + 1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 4;
    }
}

typedef struct {
    SVECTOR previous[2];
    SVECTOR interpolated[2];
    SVECTOR offset;
    VECTOR current[2];
    MATRIX matrix;
    s32 flags;
} TrailTransform;

extern TrailTransform* D_801F1D48;
extern SVECTOR D_801F1D38[2];
extern SVECTOR D_801F5FC4[][2];
extern BattleModelSub D_801540D4;
void BattleComputeRelativeMatrix(BattleWorldView* view, BattleModelSub* bone, MATRIX* out);
void func_801B3D10(void);

void func_801B3F54(void) {
    Choco0Data* barrier;
    Choco0Data* spawned;
    s32 step;
    s32 blend;
    s32 inverseBlend;
    s16 nextFrame;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        BattleComputeRelativeMatrix(&D_801F6238, &D_801540D4, &D_801F1D48->matrix);
        SetRotMatrix(&D_801F1D48->matrix);
        SetTransMatrix(&D_801F1D48->matrix);
        RotTrans(&D_801F1D38[0], &D_801F1D48->current[0], &D_801F1D48->flags);
        RotTrans(&D_801F1D38[1], &D_801F1D48->current[1], &D_801F1D48->flags);
        if (barrier->StartFrame != 0) {
            D_801F1D48->previous[0] = D_801F5FC4[barrier->StartFrame - 1][0];
            D_801F1D48->previous[1] = D_801F5FC4[barrier->StartFrame - 1][1];
            for (step = 1; step < 5; step++) {
                blend = (step << 12) / 4;
                inverseBlend = 0x1000 - blend;
                D_801F1D48->interpolated[0].vx =
                    (blend * D_801F1D48->current[0].vx + D_801F1D48->previous[0].vx * inverseBlend) >> 12;
                D_801F1D48->interpolated[0].vy =
                    (blend * D_801F1D48->current[0].vy + D_801F1D48->previous[0].vy * inverseBlend) >> 12;
                D_801F1D48->interpolated[0].vz =
                    (blend * D_801F1D48->current[0].vz + D_801F1D48->previous[0].vz * inverseBlend) >> 12;
                D_801F1D48->interpolated[1].vx =
                    (blend * D_801F1D48->current[1].vx + D_801F1D48->previous[1].vx * inverseBlend) >> 12;
                D_801F1D48->interpolated[1].vy =
                    (blend * D_801F1D48->current[1].vy + D_801F1D48->previous[1].vy * inverseBlend) >> 12;
                D_801F1D48->interpolated[1].vz =
                    (blend * D_801F1D48->current[1].vz + D_801F1D48->previous[1].vz * inverseBlend) >> 12;
                func_801B3C14(&D_801F1D48->interpolated[0], &D_801F1D48->interpolated[1], 1400, &D_801F1D48->offset);
                D_801F5FC4[barrier->StartFrame][0].vx =
                    (u16)D_801F1D48->interpolated[0].vx + (u16)D_801F1D48->offset.vx;
                D_801F5FC4[barrier->StartFrame][0].vy =
                    (u16)D_801F1D48->interpolated[0].vy + (u16)D_801F1D48->offset.vy;
                D_801F5FC4[barrier->StartFrame][0].vz =
                    (u16)D_801F1D48->interpolated[0].vz + (u16)D_801F1D48->offset.vz;
                D_801F5FC4[barrier->StartFrame][1].vx = (u16)D_801F1D48->interpolated[1].vx + D_801F1D48->offset.vx * 2;
                D_801F5FC4[barrier->StartFrame][1].vy = (u16)D_801F1D48->interpolated[1].vy + D_801F1D48->offset.vy * 2;
                D_801F5FC4[barrier->StartFrame][1].vz = (u16)D_801F1D48->interpolated[1].vz + D_801F1D48->offset.vz * 2;
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B3D10)];
                spawned->StartFrame = barrier->AnimationFrame * 4 + step - 1;
                spawned->AnimationFrame = 4 - step;
                spawned->unk18 = (s32)&D_801F5FC4[barrier->StartFrame][0];
                barrier->StartFrame = (u16)barrier->StartFrame + 1;
            }
        } else {
            D_801F5FC4[0][0].vx = D_801F1D48->current[0].vx;
            D_801F5FC4[barrier->StartFrame][0].vy = D_801F1D48->current[0].vy;
            D_801F5FC4[barrier->StartFrame][0].vz = D_801F1D48->current[0].vz;
            D_801F5FC4[barrier->StartFrame][1].vx = D_801F1D48->current[1].vx;
            D_801F5FC4[barrier->StartFrame][1].vy = D_801F1D48->current[1].vy;
            D_801F5FC4[barrier->StartFrame][1].vz = D_801F1D48->current[1].vz;
            barrier->StartFrame = (u16)barrier->StartFrame + 1;
        }
        nextFrame = (u16)barrier->AnimationFrame + 1;
        barrier->AnimationFrame = nextFrame;
        if (nextFrame >= 9) {
            barrier->StartFrame = -1;
        }
    }
}

void func_801B4434(void) {
    s32 flags;
    s32 i;
    u8* entry;

    i = 0;
    flags = *(s32*)&D_801F6238.rot;
    entry = D_8015120C;
    for (; i < 10; i++, entry += 0x74) {
        if ((flags >> i) & 1) {
            *(u16*)entry ^= 2;
        }
    }
}

void func_801B447C(void) {
    Choco0Data* effect;
    s16* event;
    s32* translation;
    s32 frame;
    s32 i;
    u8 unused[8];

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_801F1D98 != 0) {
        frame = D_801F1D9C % 5;
        D_801F1D78[1].color = ((rsin((frame << 12) / 5) << 10) >> 12) + 0x400;
        SetRotMatrix(&D_801540D4.m);
        SetTransMatrix(&D_801540D4.m);
        SetFarColor(0, 0, 0);
        D_80163C74 = func_801B1C40(&D_801F1D78[1], g_cDb->unk70, 12, D_80163C74);
    }
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame >= 84) {
            frame -= 84;
            if (frame < 60) {
                if (frame == 0) {
                    event = BattleEventQueuePush(1);
                    event[2] = 0;
                    event[3] = -30000;
                    event[4] = 0;
                    event[8] = (u16)D_801DCCC8.vy + 0x800;
                    D_801F1D54->colorR = 0;
                    D_801F1D54->colorG = 0;
                    D_801F1D54->colorB = 0;
                    D_801F1D98 = 1;
                    D_801F1D54->blendAlpha = 0x1000;
                    D_801F1D54->scale = 0x200;
                }
            } else if ((frame -= 60) < 25) {
                if (frame == 0) {
                    D_801F1D54->scale = 0x1000;
                    D_801F1D54->blendAlpha = 0;
                    D_801F1D4C.vy = -5000;
                    D_801F1D4C.vz = -4500;
                }
                D_801F1D9C++;
            } else if ((frame -= 25) < 35) {
                if (frame == 0) {
                    effect->u.velocity.vy = -150;
                }
                if (frame < 15) {
                    func_801B3860(3);
                }
                D_801F1D4C.vy = (u16)D_801F1D4C.vy + (u16)effect->u.velocity.vy;
                D_801F1D4C.vz = (u16)D_801F1D4C.vz + 100;
                D_801F1D9C++;
                effect->u.velocity.vy = (u16)effect->u.velocity.vy + 5;
            } else if ((frame -= 35) < 25) {
                if (frame == 0) {
                    D_801F1D4C.vy = -300;
                    D_801F1D4C.vz = -3000;
                }
                if (frame < 19) {
                    if (D_801F1D4C.vy < 0) {
                        D_801F1D4C.vy += 15;
                        D_801F1D4C.vz = (u16)D_801F1D4C.vz + 300;
                    }
                    D_801F1D9C++;
                }
                if (frame == 10) {
                    BattleEffectRegister(func_801B3B3C);
                    g_BattleEffectSlots[BattleEffectRegister(func_801B3F54)].StartFrame = 0;
                }
            } else if ((frame -= 25) < 15 || (frame -= 15) < 15) {
                if (frame == 0) {
                    D_801F1D4C.vy = -150;
                    D_801F1D4C.vz = 0;
                }
                if (frame < 9) {
                    if (D_801F1D4C.vy < 0) {
                        D_801F1D4C.vy += 15;
                        D_801F1D4C.vz = (u16)D_801F1D4C.vz + 300;
                    }
                    D_801F1D9C++;
                }
                if (frame == 0) {
                    BattleEffectRegister(func_801B3B3C);
                    g_BattleEffectSlots[BattleEffectRegister(func_801B3F54)].StartFrame = 0;
                }
            } else if ((frame -= 15) < D_801F6238.rot.vz) {
                if (frame == 0) {
                    D_801F1D54->specialFlags |= 2;
                    D_801F1D98 = 0;
                }
                effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
                return;
            } else if ((frame -= D_801F6238.rot.vz) < 15) {
                if (frame == 0) {
                    D_801F1D54->specialFlags &= 0xFC;
                    D_801F1D98 = 1;
                    D_801F1D4C.vy = -1600;
                    D_801F1D4C.vz = 0;
                }
                if (frame < 8) {
                    D_801F1D4C.vy = (u16)D_801F1D4C.vy + 200;
                } else if (frame == 8) {
                    effect->u.velocity.vy = -500;
                    D_801F1D54->colorR = D_801F1D54->colorG = D_801F1D54->colorB = 0;
                    D_801F1D54->blendAlpha = 0;
                    for (i = 0; i < D_801F1D54->numBones; i++) {
                        D_801F1D54->boneFlags[i] = 8;
                    }
                } else {
                    D_801F1D54->blendAlpha = ((frame - 8) << 12) / 7;
                    D_801F1D4C.vy = (u16)D_801F1D4C.vy + (u16)effect->u.velocity.vy;
                    effect->u.velocity.vy = (u16)effect->u.velocity.vy + 50;
                }
                D_801F1D4C.vz = (u16)D_801F1D4C.vz + 500;
                if (frame != 0) {
                    translation = &D_801F1D6C;
                    D_801F1D74 = D_801F1D4C.vz - 1000;
                    D_801F1D70 = 0;
                    *translation = D_801F1D4C.vx;
                    CompMatrix(&D_801F6238.m, (MATRIX*)((u8*)translation - 0x14), &D_801F1DA0->matrix);
                    SetRotMatrix(&D_801F1DA0->matrix);
                    SetTransMatrix(&D_801F1DA0->matrix);
                    D_80163C74 = func_800D29D4(&D_801F1D78[0], g_cDb->unk4078, 0, D_80163C74);
                }
                if (frame == 14) {
                    BattleEventQueuePush(2);
                }
                D_801F1D9C++;
            } else {
                effect->StartFrame = -1;
            }
        }
        ApplyMatrixSV(&D_801DCCA8, &D_801F1D4C, &D_801F1DA0->position);
        D_801F1D54->rootTrans.vx = (u16)D_801DCCA8.t[0] + (u16)D_801F1DA0->position.vx;
        D_801F1D54->rootTrans.vy = (u16)D_801DCCA8.t[1] + (u16)D_801F1DA0->position.vy;
        D_801F1D54->rootTrans.vz = (u16)D_801DCCA8.t[2] + (u16)D_801F1DA0->position.vz;
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B4B98(void) {
    s16* color = (s16*)&D_801F6238.u.v;
    s16* end = color + 0x800;
    u16 sourceColor;
    u32 channels;
    u16 alpha;
    s32 weighted;
    u32 blue;
    u16 output;

    do {
        sourceColor = *color;
        channels = *(u16*)color;
        alpha = sourceColor & 0x8000;
        blue = channels >> 10;
        weighted = ((sourceColor & 0x1F) * 3) + ((channels >> 3) & 0x7C) + (blue & 0x1F);
        weighted = (weighted + 4) / 8;
        output = weighted;
        if (output != 0) {
            u16 inverse = 31;
            inverse -= weighted;
            output = inverse;
        } else if (alpha != 0) {
            output = 0x1F;
        }
        *color = output | (alpha | (output << 10) | (output << 5));
        color++;
    } while ((s32)color < (s32)end);
}

void func_801B4C38(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_800F5B70 = 0x80;
            D_800F5B71 = 0x80;
            D_800F5B72 = 0x80;
            D_800F5B74 = 0x1000;
            SET_DRAW_MOVE_PS1_BYTES((DR_MOVE*)&D_801F6210);
            D_801F6220 = 0x140;
            D_801F6222 = 0x1F8;
            D_801F6224 = 0x100;
            D_801F6226 = 8;
            D_801F621C = 0x300;
            D_801F621E = 8;
            AddPrim(&g_cDb->unk4080[1], PS1_PRIM(&D_801F6210));
        } else if (effect->AnimationFrame == 6) {
            D_800F5B72 = 0;
            D_800F5B71 = 0;
            D_800F5B70 = 0;
            D_800F5B74 = 0x800;
            SET_DRAW_MOVE_PS1_BYTES((DR_MOVE*)&D_801F6210);
            D_801F6220 = 0x140;
            D_801F6222 = 0x1F8;
            D_801F6224 = 0x100;
            D_801F6226 = 8;
            D_801F621C = 0x300;
            D_801F621E = 0;
            AddPrim(&g_cDb->unk4080[1], PS1_PRIM(&D_801F6210));
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B4DD4(void) {
    Choco0Data* effect;
    Choco0Data* slots;
    Choco0Data* spawned;
    s32 frame;
    MATRIX* worldMatrix;
    MATRIX* sceneMatrix;
    MATRIX* viewMatrix;

    worldMatrix = &g_BattleWorldView.m;
    sceneMatrix = &D_801DCCA8;
    viewMatrix = &D_801F6238.m;
    slots = g_BattleEffectSlots;
    effect = &slots[g_BattleEffectCursor];
    // Identical if/else arms preserve the original instruction order.
    if (sceneMatrix->m[0][0] == 0) {
        CompMatrix(worldMatrix, sceneMatrix, viewMatrix);
    } else {
        CompMatrix(worldMatrix, sceneMatrix, viewMatrix);
    }
    if (D_80062D98 != 0) {
        return;
    }
    frame = effect->AnimationFrame;
    if (frame < 10) {
        if (frame == 0) {
            D_800F5B70 = 0;
            D_800F5B71 = 0;
            D_800F5B72 = 0;
            BattleFixedPointRampUpdateInit(0x1000, 10);
            BattleSetStoreFromVram(&D_801F1DAC, (u_long*)&D_801F6238.u.v);
        }
        if (frame == 9) {
            D_800F8380 |= 0xF;
        }
    } else {
        frame -= 10;
        if (frame < 50) {
            if (frame == 0) {
                spawned = (Choco0Data*)(BattleEffectRegister(func_801B2400) * sizeof(*slots) + (u32)slots);
                spawned->Pos.vx = 0;
                spawned->Pos.vy = 0;
                spawned->Pos.vz = -0x1388;
                spawned = (Choco0Data*)(BattleEffectRegister(func_801B25F8) * sizeof(*slots) + (u32)slots);
                spawned->Pos.vx = 0;
                spawned->Pos.vy = 0;
                spawned->Pos.vz = -0x1388;
                BattleAkaoCommand(0x22, 0x40, 0x239, 0x23A, 0x23B);
            }
        } else {
            frame -= 50;
            if (frame < 25) {
            } else {
                frame -= 25;
                if (frame < 40) {
                    if (frame == 0) {
                        BattleEffectRegister(func_801B26D0);
                        spawned = (Choco0Data*)(BattleEffectRegister(func_801B27A8) * sizeof(*slots) + (u32)slots);
                        spawned->Pos.vx = 0;
                        spawned->Pos.vy = -0x46;
                        spawned->Pos.vz = -0x388;
                    }
                } else {
                    frame -= 40;
                    if (frame < 20) {
                    } else {
                        frame -= 20;
                        if (frame < 25) {
                            if (frame == 0) {
                                BattleAkaoCommand(0x22, 0x40, 0x23C, 0x23D, 0x23E);
                            }
                        } else {
                            frame -= 25;
                            if (frame < 35) {
                                if (frame == 0) {
                                    D_800F8380 &= 0xF0;
                                    BattleFixedPointRampUpdateInit(0, 0x23);
                                    BattleEnqueueLoadImage(&D_801F1DB4, (u_long*)&D_801F6238.u.v);
                                }
                                if (frame == 5) {
                                    func_801B4B98();
                                    D_801F1DB4.y += D_801F1DB4.h;
                                    BattleEnqueueLoadImage(&D_801F1DB4, (u_long*)&D_801F6238.u.v);
                                }
                            } else {
                                frame -= 35;
                                if (frame < 25) {
                                    if (frame == 18) {
                                        BattleEffectRegister(func_801B4C38);
                                        func_801B4434();
                                    }
                                    if (frame == 24) {
                                        func_801B4434();
                                    }
                                    if (frame == 10) {
                                        BattleAkaoCommand(0x22, 0x40, 0x247, 0x248, 0x249);
                                    }
                                } else {
                                    frame -= 25;
                                    if (frame < 15) {
                                        if (frame == 8) {
                                            BattleEffectRegister(func_801B4C38);
                                            func_801B4434();
                                        }
                                        if (frame == 14) {
                                            func_801B4434();
                                        }
                                        if (frame == 0) {
                                            BattleAkaoCommand(0x22, 0x40, 0x247, 0x248, 0x249);
                                        }
                                    } else {
                                        frame -= 15;
                                        if (frame < 15) {
                                            if (frame == 8) {
                                                BattleEffectRegister(func_801B4C38);
                                                func_801B4434();
                                            }
                                            if (frame == 14) {
                                                D_800F5B70 = 0;
                                                D_800F5B71 = 0;
                                                D_800F5B72 = 0;
                                                D_800F5B74 = 0x800;
                                                spawned =
                                                    (Choco0Data*)(BattleEffectRegister(func_801B33DC) * sizeof(*slots) +
                                                                  (u32)slots);
                                                spawned->StartFrame = 0;
                                                func_801B4434();
                                            }
                                            if (frame == 0) {
                                                BattleAkaoCommand(0x22, 0x40, 0x247, 0x248, 0x249);
                                            }
                                        } else {
                                            frame -= 15;
                                            if (frame >= 0) {
                                                if (frame < D_801F6238.rot.vz) {
                                                    if (frame == D_801F6238.rot.vz - 1) {
                                                        D_800F5B74 = 0;
                                                    }
                                                } else {
                                                    frame -= D_801F6238.rot.vz;
                                                    if (frame < 15) {
                                                        if (frame == 0) {
                                                            BattleAkaoCommand(0x22, 0x40, 0x24A, 0x24B, 0x24C);
                                                        }
                                                    } else {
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

void func_801B5264(s32 targetMask, s32 callbackArg) {
    SVECTOR center;
    s32 step;

    BattleSetLoadTimToVram(D_801B53B0, 0, 0, 0);
    step = BattleCountSetBits(targetMask) * 15;
    D_801F6238.rot.vz = step;
    D_801F7270[0] = step;
    *(s32*)&D_801F6238.rot = targetMask;
    BattleEntityGetCenter(targetMask, &center);
    if (center.vz > D_80151A50[callbackArg * 1486]) {
        D_801DCCA8.t[2] = center.vz - 0x1388;
    } else {
        D_801DCCC8.vy = 0x800;
        D_801DCCA8.t[2] = center.vz + 0x1388;
    }
    RotMatrixYXZ(&D_801DCCC8, &D_801DCCA8);
    g_BattleEffectSlots[BattleEffectRegister(func_801B4DD4)].StartFrame = 0;
    BattleEffectRegister(func_801B447C);
    if (rand() & 0x100) {
        func_801B10E8(D_801F1A4C, &D_801DCCA8, callbackArg);
    } else {
        func_801B10E8(D_801F1B44, &D_801DCCA8, callbackArg);
    }
}
