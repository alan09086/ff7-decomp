//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include <psxsdk/inline_o.h>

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

extern s32 D_801EC72C;
extern u8 D_801EC8E0[20];
void func_801B2138(void);

extern s32 D_801EC798;
void func_801B2C04(void);

extern PhoenixCameraPath D_801EC880;
extern PhoenixCameraPath D_801EC8AC;
extern PhoenixCameraPath* D_801EC8D8;
extern PhoenixCameraPath* D_801EC8DC;
extern s16 D_80162084;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;

typedef struct {
    SVECTOR* vertex[4];
    POLY_FT4 poly[2];
} PhoenixVertexSet;
extern PhoenixVertexSet D_801EDA0C[32][16];
extern SVECTOR D_801EC98C[33][16];
extern s32 D_801EC814;
extern u_long D_801B48FC[];
extern ModelRenderDesc D_801EC6EC;
extern s32 D_801D49DC[];
extern s32 D_801D5670[];
extern ModelRenderDesc D_801EC740;
extern ModelRenderDesc D_801EC750;
extern VECTOR D_801EC760;
extern SVECTOR D_801EC770;
extern SVECTOR D_801EC778;
extern s16 D_801EC708;
extern s16 D_801EC70A;
extern s16 D_801EC710;
extern s16 D_801EC712;
extern s16 D_801EC718;
extern s16 D_801EC71A;
extern s16 D_801EC720;
extern s16 D_801EC722;

extern SVECTOR D_801EC548;
extern MATRIX D_801EC7C4;
extern MATRIX D_801EC7E4;
extern TILE D_801EC804;
extern DR_ENV D_801EC8F4;
extern DR_AREA D_801EC934;
extern DR_OFFSET D_801EC940;
extern DVECTOR D_801EC94C;
extern ModelRenderDesc D_801EC7B4;
extern u32* D_8016209C;
extern DB g_db[2];
void* func_801B122C(ModelRenderDesc* desc, u32* ot, s32 otLen, void* prim);
extern u16 D_801EC6DC;
extern u8 D_801D9FA0[];
extern void* D_80163C74;

extern MATRIX D_801EC6B4;
extern MATRIX D_801EC954;
extern MATRIX D_801EC528;
extern s32 D_801EC974;
extern u8 D_800F8380;
extern s16 D_801EC55C[], D_801EC608[];
void func_801B41C0(void);
extern SVECTOR D_801EC550;
typedef struct {
    VECTOR pos;
    s32 flag;
} PhoenixTransformedPosition;
extern PhoenixTransformedPosition* D_801EC818;
extern SVECTOR D_80153D20;

typedef struct {
    SVECTOR pos;
    VECTOR rotated;
    VECTOR normal;
    s32 flag;
} PhoenixModelPosition;

extern ModelRenderDesc D_801EC81C;
extern MATRIX D_801EC82C;
extern PhoenixModelPosition* D_801EC84C;

extern s16 D_801EC978[2];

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
void func_801B0194(void);
extern EffectModel D_801DA084;
void func_801B47DC(s32 targetMask, s32 callbackArg);

typedef struct {
    SVECTOR angles;
    VECTOR pos;
    MATRIX matrix;
    s32 flag;
} PhoenixTransform;
extern PhoenixTransform* D_801EC87C;
extern s16 D_801EC85E[3];
extern RECT D_801EC864;
extern SVECTOR D_801EC86C[2];
void func_801B3384(SVECTOR* position, RECT* rect);
void func_801B35F8(void);
void func_801B1978(void);
void func_801B39D0(void);
void func_801B1B74(void);
void func_801B1F80(void);
void func_801B2490(void);
void func_801B3C08(void);
void func_801B3D30(void);
void func_801B3F84(void);
void func_801B275C(void);
void func_801B2F34(void);
void func_801B28D0(void);
void func_801B3210(void);

typedef struct {
    /* 0x00 */ u16 x;
    /* 0x02 */ u16 y;
    /* 0x04 */ u16 z;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ u16 vx;
    /* 0x0A */ u16 vy;
    /* 0x0C */ u16 vz;
    /* 0x0E */ u16 unk0E;
    /* 0x10 */ s32 scale;
} PhoenixParticle;

EffectModel* func_801B0040(s32 targetMask, s32 callbackArg) {
    func_801B47DC(targetMask, callbackArg);
    return &D_801DA084;
}

static s32 func_801B0068(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801EC978[-word - 1];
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
            D_801EC880.ActorIndex = -1;
            D_801EC8AC.ActorIndex = -1;
            D_801EC880.FramesLeft = 0;
            D_801EC8AC.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801EC880.FramesLeft == 0 || D_801EC8AC.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801EC8D8 = &D_801EC880;
                D_801EC8DC = &D_801EC8AC;
            } else {
                D_801EC8D8 = &D_801EC8AC;
                D_801EC8DC = &D_801EC880;
            }
            D_801EC8D8->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801EC8D8->Opcode) {
            case CAM_OP_SET_POS:
                D_801EC8D8->Pos.vx = *effect->u.camera.Script++;
                D_801EC8D8->Pos.vy = *effect->u.camera.Script++;
                D_801EC8D8->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801EC8D8->FramesLeft = func_801B0068(&effect->u.camera.Script);
                D_801EC8D8->Step.vx = (*effect->u.camera.Script++ - D_801EC8D8->Pos.vx) / D_801EC8D8->FramesLeft;
                D_801EC8D8->Step.vy = (*effect->u.camera.Script++ - D_801EC8D8->Pos.vy) / D_801EC8D8->FramesLeft;
                D_801EC8D8->Step.vz = (*effect->u.camera.Script++ - D_801EC8D8->Pos.vz) / D_801EC8D8->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801EC8DC->Pos.vx - D_801EC8D8->Pos.vx;
                delta->vy = D_801EC8DC->Pos.vy - D_801EC8D8->Pos.vy;
                delta->vz = D_801EC8DC->Pos.vz - D_801EC8D8->Pos.vz;
                D_801EC8D8->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801EC8D8->StartPos = D_801EC8D8->Pos;
                D_801EC8D8->FramesLeft = func_801B0068(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801EC8D8->Step.vx = (delta->vx - D_801EC8D8->Pos.vx) / D_801EC8D8->FramesLeft;
                D_801EC8D8->Step.vy = (delta->vy - D_801EC8D8->Pos.vy) / D_801EC8D8->FramesLeft;
                D_801EC8D8->Step.vz = (delta->vz - D_801EC8D8->Pos.vz) / D_801EC8D8->FramesLeft;
                if (D_801EC8DC->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801EC8DC->Pos.vx + D_801EC8DC->Step.vx * D_801EC8DC->FramesLeft;
                    otherEnd->vy = D_801EC8DC->Pos.vy + D_801EC8DC->Step.vy * D_801EC8DC->FramesLeft;
                    otherEnd->vz = D_801EC8DC->Pos.vz + D_801EC8DC->Step.vz * D_801EC8DC->FramesLeft;
                } else {
                    otherEnd->vx = D_801EC8DC->Pos.vx;
                    otherEnd->vy = D_801EC8DC->Pos.vy;
                    otherEnd->vz = D_801EC8DC->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801EC8D8->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801EC8D8->u.dolly.Distance) /
                    D_801EC8D8->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801EC8D8->FramesLeft = func_801B0068(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801EC8D8->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801EC8D8->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801EC8D8->Pos.vz;
                D_801EC8D8->StartPos.vx = ((delta->vx - D_801EC8D8->Step.vx * D_801EC8D8->FramesLeft) * 2) /
                                          (D_801EC8D8->FramesLeft * D_801EC8D8->FramesLeft);
                D_801EC8D8->StartPos.vy = ((delta->vy - D_801EC8D8->Step.vy * D_801EC8D8->FramesLeft) * 2) /
                                          (D_801EC8D8->FramesLeft * D_801EC8D8->FramesLeft);
                D_801EC8D8->StartPos.vz = ((delta->vz - D_801EC8D8->Step.vz * D_801EC8D8->FramesLeft) * 2) /
                                          (D_801EC8D8->FramesLeft * D_801EC8D8->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801EC8D8->FramesLeft = func_801B0068(&effect->u.camera.Script);
                D_801EC8D8->Curve = *effect->u.camera.Script++;
                D_801EC8D8->u.ease.Progress = 0;
                D_801EC8D8->StartPos.vx = D_801EC8D8->Pos.vx;
                D_801EC8D8->StartPos.vy = D_801EC8D8->Pos.vy;
                D_801EC8D8->StartPos.vz = D_801EC8D8->Pos.vz;
                D_801EC8D8->u.ease.ProgressStep = 0x1000 / D_801EC8D8->FramesLeft;
                D_801EC8D8->Step.vx = *effect->u.camera.Script++ - D_801EC8D8->Pos.vx;
                D_801EC8D8->Step.vy = *effect->u.camera.Script++ - D_801EC8D8->Pos.vy;
                D_801EC8D8->Step.vz = *effect->u.camera.Script++ - D_801EC8D8->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801EC8D8->ActorIndex = *effect->u.camera.Script++;
                if (D_801EC8D8->ActorIndex == 0) {
                    D_801EC8D8->ActorIndex = effect->Scale;
                }
                D_801EC8D8->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801EC8D8->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 9:
                D_801EC8D8->FramesLeft = func_801B0068(&effect->u.camera.Script);
                break;
            case 8:
                D_80162084 = *effect->u.camera.Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801EC8D8 = &D_801EC880;
        D_801EC8DC = &D_801EC8AC;
        for (i = 0; i < 2; i++) {
            switch (D_801EC8D8->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801EC8D8->Step.vx += D_801EC8D8->StartPos.vx;
                D_801EC8D8->Step.vy += D_801EC8D8->StartPos.vy;
                D_801EC8D8->Step.vz += D_801EC8D8->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801EC8D8->Pos.vx += D_801EC8D8->Step.vx;
                D_801EC8D8->Pos.vy += D_801EC8D8->Step.vy;
                D_801EC8D8->Pos.vz += D_801EC8D8->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801EC8D8->StartPos.vx += D_801EC8D8->Step.vx;
                D_801EC8D8->StartPos.vy += D_801EC8D8->Step.vy;
                D_801EC8D8->StartPos.vz += D_801EC8D8->Step.vz;
                D_801EC8D8->u.dolly.Distance += D_801EC8D8->u.dolly.DistanceStep;
                worldPos->vx = D_801EC8DC->Pos.vx - D_801EC8D8->StartPos.vx;
                worldPos->vy = D_801EC8DC->Pos.vy - D_801EC8D8->StartPos.vy;
                worldPos->vz = D_801EC8DC->Pos.vz - D_801EC8D8->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801EC8D8->Pos.vx = D_801EC8DC->Pos.vx - ((delta->vx * D_801EC8D8->u.dolly.Distance) >> 12);
                D_801EC8D8->Pos.vy = D_801EC8DC->Pos.vy - ((delta->vy * D_801EC8D8->u.dolly.Distance) >> 12);
                D_801EC8D8->Pos.vz = D_801EC8DC->Pos.vz - ((delta->vz * D_801EC8D8->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801EC8D8->u.ease.Progress += D_801EC8D8->u.ease.ProgressStep;
                t = func_801B00A4(t, D_801EC8D8->Curve);
                D_801EC8D8->Pos.vx = D_801EC8D8->StartPos.vx + ((D_801EC8D8->Step.vx * t) >> 12);
                D_801EC8D8->Pos.vy = D_801EC8D8->StartPos.vy + ((D_801EC8D8->Step.vy * t) >> 12);
                D_801EC8D8->Pos.vz = D_801EC8D8->StartPos.vz + ((D_801EC8D8->Step.vz * t) >> 12);
                break;
            }
            D_801EC8D8->FramesLeft--;
            D_801EC8D8 = &D_801EC8AC;
            D_801EC8DC = &D_801EC880;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801EC880.Opcode != 9) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801EC880.ActorIndex == -1) {
                RotTrans(&D_801EC880.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801EC880.Pos, worldPos);
                if (D_801EC880.PartIndex != -1) {
                    BattleGetPartPosition(D_801EC880.ActorIndex, D_801EC880.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801EC880.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801EC880.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801EC880.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801EC8AC.Opcode != 9) {
            if (D_801EC8AC.ActorIndex == -1) {
                RotTrans(&D_801EC8AC.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801EC8AC.Pos, worldPos);
                if (D_801EC8AC.PartIndex != -1) {
                    BattleGetPartPosition(D_801EC8AC.ActorIndex, D_801EC8AC.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801EC8AC.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801EC8AC.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801EC8AC.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801EC880.Opcode != 9) {
            g_BattleCameraPos = D_801EC880.Pos;
        }
        if (D_801EC8AC.Opcode != 9) {
            g_BattleCameraTarget = D_801EC8AC.Pos;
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

typedef struct {
    /* 0x00 */ s16 vertex[3];
    /* 0x06 */ u8 brightness;
    /* 0x07 */ u8 attr;
    /* 0x08 */ u32 uv0Clut;
    /* 0x0C */ u16 uv1;
    /* 0x0E */ u16 uv2;
} PhoenixTexTri; // size:0x10

typedef struct {
    /* 0x00 */ s16 vertex[4];
    /* 0x08 */ u32 uv0Clut;
    /* 0x0C */ u16 uv1;
    /* 0x0E */ u16 uv2;
    /* 0x10 */ u16 uv3;
    /* 0x12 */ u8 brightness;
    /* 0x13 */ u8 attr;
} PhoenixTexQuad; // size:0x14

// Draws the model's textured triangles and textured quads into ot and returns the next free
// packet: the first two passes of alex func_801B1124, with no semi-transparency bit.
void* func_801B122C(ModelRenderDesc* desc, u32* ot, s32 otLen, void* prim) {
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
            first = (SVECTOR*)(vertices + ((PhoenixTexTri*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((PhoenixTexTri*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((PhoenixTexTri*)entry)[1].vertex[2]);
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
                    *(u32*)&poly->u0 = ((PhoenixTexTri*)entry)->uv0Clut;
                    *(u16*)&poly->u1 = ((PhoenixTexTri*)entry)->uv1;
                    *(u16*)&poly->u2 = ((PhoenixTexTri*)entry)->uv2;
                    poly->tpage = tpage;
                    if (desc->flags & MODEL_DEPTH_CUE) {
                        s32 brightness = ((PhoenixTexTri*)entry)->brightness;

                        color = brightness | (0x24000000 | brightness << 16 | brightness << 8);
                        if (desc->color != 0) {
                            gte_ldrgb(&color);
                            gte_lddp((u16)desc->color);
                            gte_dpcs();
                            gte_strgb(&poly->r0);
                            poly->code = 0x24;
                        } else {
                            *(u32*)&poly->r0 = color;
                        }
                    } else {
                        // color is not set on this path: retail reads its last value.
                        *(u32*)&poly->r0 = 0x24000000 | color << 16 | color << 8 | color;
                    }
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_FT3);
                }
            }
            entry += sizeof(PhoenixTexTri);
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
            first = (SVECTOR*)(vertices + ((PhoenixTexQuad*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((PhoenixTexQuad*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((PhoenixTexQuad*)entry)[1].vertex[2]);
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
                    gte_ldv0((SVECTOR*)(vertices + ((PhoenixTexQuad*)entry)->vertex[3]));
                    gte_rtps();
                    gte_stsxy(&((POLY_FT4*)prim)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_FT4*)prim)->tag = 0x09000000;
                    PSYZ_TAG_WORD(prim, 0x09000000);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    *(u32*)&poly->u0 = ((PhoenixTexQuad*)entry)->uv0Clut;
                    *(u16*)&poly->u1 = ((PhoenixTexQuad*)entry)->uv1;
                    *(u16*)&poly->u2 = ((PhoenixTexQuad*)entry)->uv2;
                    *(u16*)&poly->u3 = ((PhoenixTexQuad*)entry)->uv3;
                    poly->tpage = tpage;
                    if (desc->flags & MODEL_DEPTH_CUE) {
                        s32 brightness = ((PhoenixTexQuad*)entry)->brightness;

                        color = 0x2C000000 | brightness << 16 | brightness << 8 | brightness;
                        if (desc->color != 0) {
                            gte_ldrgb(&color);
                            gte_lddp((u16)desc->color);
                            gte_dpcs();
                            gte_strgb(&poly->r0);
                            poly->code = 0x2C;
                        } else {
                            *(u32*)&poly->r0 = color;
                        }
                    } else {
                        color = (u8)desc->color;
                        *(u32*)&poly->r0 = 0x2C000000 | color << 16 | color << 8 | color;
                    }
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_FT4);
                }
            }
            entry += sizeof(PhoenixTexQuad);
        }
    }
    return prim;
}

MATRIX* func_801B179C(SVECTOR* pos, s32 scale, s32 depthBias) {
    VECTOR normal;
    s32 flag;

    D_801EC6B4.m[0][0] = D_801EC6B4.m[1][1] = D_801EC6B4.m[2][2] = scale;
    SetRotMatrix(&D_801EC954);
    SetTransMatrix(&D_801EC954);
    RotTrans(pos, (VECTOR*)D_801EC6B4.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)D_801EC6B4.t, &normal);
        D_801EC6B4.t[0] = ((depthBias * normal.vx) >> 12) + D_801EC6B4.t[0];
        D_801EC6B4.t[1] = ((depthBias * normal.vy) >> 12) + D_801EC6B4.t[1];
        D_801EC6B4.t[2] = ((depthBias * normal.vz) >> 12) + D_801EC6B4.t[2];
    }
    SetRotMatrix(&D_801EC6B4);
    SetTransMatrix(&D_801EC6B4);
    return &D_801EC6B4;
}

void func_801B18B8(void) {
    Choco0Data* effect;
    SpriteRenderDesc* desc;
    u16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B179C(&effect->Pos, effect->Scale, 0);
    frameSlot = &D_801EC6DC;
    *frameSlot = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        if (++effect->AnimationFrame >= D_801D9FA0[0]) {
            effect->StartFrame = -1;
        }
    }
}

extern SpriteRenderDesc D_801EC6E0;

void func_801B1978(void) {
    Choco0Data* particle;
    Choco0Data* effect;
    s16 frame;
    s32 rnd;
    s32 phase;
    u16 baseZ;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B179C(&effect->Pos, 0x400, 0);
    D_80163C74 = func_800D4D90(&D_801EC6E0, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        phase = ((effect->AnimationFrame * 0xC0) & 0xFF) + 0xC0;
        if (phase >= 0x100) {
            do {
                phase -= 0x100;
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B18B8)];
                particle->Pos.vx = ((u16)effect->Pos.vx + (rand() % 400)) - 0xC8;
                particle->Pos.vy = ((u16)effect->Pos.vy + (rand() % 400)) - 0xC8;
                rnd = rand();
                baseZ = effect->Pos.vz;
                particle->Scale = 0x1000;
                particle->Pos.vz = ((u16)baseZ + (rnd % 400)) - 0xC8;
            } while (phase >= 0x100);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x14) {
            effect->StartFrame = -1;
            return;
        }
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->u.velocity.vy;
    }
}

void func_801B1B74(void) {
    Choco0Data* effect;
    SVECTOR* rotation;
    MATRIX* matrix;
    VECTOR* scale;
    MATRIX* sceneMatrix;
    s32 frame;
    s32 scaleValue;
    ModelRenderDesc* renderDesc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation = (SVECTOR*)0x1F800020;
    matrix = (MATRIX*)0x1F800000;
    scale = (VECTOR*)0x1F800028;
    sceneMatrix = (MATRIX*)0x1F800038;
    frame = effect->AnimationFrame;
    if (frame < 0x14) {
        D_801EC6EC.color = 0;
        scaleValue = (frame << 0xC) / 20;
        scale->vz = scaleValue;
        scale->vy = scaleValue;
        scale->vx = scaleValue;
    } else {
        frame -= 0x14;
        if (frame < 0) {
            scale->vz = 0x1000;
            scale->vy = 0x1000;
            scale->vx = 0x1000;
            D_801EC6EC.color = 0;
        } else if (frame < 0x2D) {
            scaleValue = ((frame << 0xB) / 45) + 0x1000;
            scale->vz = scaleValue;
            scale->vy = scaleValue;
            scale->vx = scaleValue;
            D_801EC6EC.color = (frame << 0xC) / 45;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }

    rotation->vx = 0;
    rotation->vy = effect->AnimationFrame * 0x80;
    rotation->vz = 0;
    RotMatrixYXZ(rotation, matrix);
    ScaleMatrix(matrix, scale);
    matrix->t[0] = effect->Pos.vx;
    matrix->t[1] = effect->Pos.vy;
    matrix->t[2] = effect->Pos.vz;
    CompMatrix(&D_801EC954, matrix, sceneMatrix);
    SetRotMatrix(sceneMatrix);
    SetTransMatrix(sceneMatrix);
    SetFarColor(0, 0, 0);
    renderDesc = &D_801EC6EC;
    renderDesc->model = D_801D49DC;
    D_80163C74 = func_800D29D4(renderDesc, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    rotation->vy = -(effect->AnimationFrame * 0x80);
    RotMatrixYXZ(rotation, matrix);
    ScaleMatrix(matrix, scale);
    MulMatrix0(&D_801EC954, matrix, sceneMatrix);
    SetRotMatrix(sceneMatrix);
    renderDesc->model = D_801D5670;
    D_80163C74 = func_800D29D4(renderDesc, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern SpriteRenderDesc D_801EC6FC;

void func_801B1E40(void) {
    Choco0Data* effect;
    s32 frame;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0xA) {
        *(u32*)&D_801EC6FC.color = 0x2E808080;
    } else {
        frame -= 0xA;
        if (frame < 5) {
            fade = (-(frame << 7) / 5) - 0x80;
            D_801EC6FC.color.b = fade;
            D_801EC6FC.color.g = fade;
            D_801EC6FC.color.r = fade;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    func_801B179C(&effect->Pos, effect->Scale, 0);
    D_80163C74 = func_800D4D90(&D_801EC6FC, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->u.velocity.vy;
        effect->u.velocity.vy = (s16)((s32)(effect->u.velocity.vy * 0xD) >> 4);
    }
}

s32 rand(void);

void func_801B1F80(void) {
    Choco0Data* cursorSlot;
    Choco0Data* effect;
    s16 frame;
    s32 angle;
    s32 product;
    s32 speed;
    s32 spawned;

    cursorSlot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        spawned = 0;
        do {
            spawned += 1;
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1E40)];
            effect->Scale = (rand() % 1536) + 0x200;
            speed = (rand() % 1000) + 0x1F4;
            angle = rand() & 0xFFF;
            product = rsin(angle) * speed;
            effect->Pos.vy = -0x1F4;
            effect->Pos.vx = (s16)(product >> 0xC);
            effect->Pos.vz = (s16)((s32)(rcos(angle) * speed) >> 0xC);
            effect->u.velocity.vy = -((rand() % 500) + 0x1F4);
        } while (spawned < 3);
        frame = (u16)cursorSlot->AnimationFrame + 1;
        cursorSlot->AnimationFrame = frame;
        if (frame >= 0x2D) {
            cursorSlot->StartFrame = -1;
        }
    }
}

void func_801B2138(void) {
    long* depth = (long*)0x1F800040;
    long* p = (long*)0x1F800044;
    long* flag = (long*)0x1F800048;
    MATRIX* matrix = (MATRIX*)0x1F800000;
    Choco0Data* effect;
    POLY_F4* poly;
    SVECTOR* corners;
    s16* left;
    s32 frame;
    s32 width;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        width = effect->Scale * frame / 5;
    } else if ((frame -= 5) < 30) {
        width = effect->Scale;
    } else if ((frame -= 30) < 5) {
        if (D_80062D98 == 0) {
            effect->u.velocity.vx -= effect->unk16;
        }
        width = effect->Scale;
    } else if ((frame -= 5) < 5) {
        if (D_80062D98 == 0) {
            effect->u.velocity.vx -= effect->unk16;
        }
        width = effect->Scale + -effect->Scale * frame / 5;
    } else {
        effect->StartFrame = -1;
        return;
    }
    left = &D_801EC708;
    *left = D_801EC718 = -width;
    D_801EC710 = D_801EC720 = width;
    RotMatrixYXZ(&effect->u.velocity, matrix);
    matrix->t[0] = effect->Pos.vx;
    matrix->t[1] = effect->Pos.vy;
    matrix->t[2] = effect->Pos.vz;
    CompMatrix(&D_801EC954, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    poly = D_80163C74;
    D_801EC70A = D_801EC712 = -1000;
    D_801EC71A = D_801EC722 = 0;
    i = 0;
    corners = (SVECTOR*)left;
    for (; i < 8; i++) {
        *depth = RotAverage4(&corners[0], &corners[1], &corners[2], &corners[3], (long*)&poly->x0, (long*)&poly->x1,
                             (long*)&poly->x2, (long*)&poly->x3, p, flag);
        if (!(*flag & 0x60000)) {
            poly->tag = 0x05000000;
            PSYZ_TAG_WORD(poly, 0x05000000);
            *(u32*)&poly->r0 = 0x2A408080;
            AddPrim(&g_cDb->unk70[*depth >> 2], poly);
            poly++;
        }
        D_801EC70A -= 1000;
        D_801EC712 -= 1000;
        D_801EC71A -= 1000;
        D_801EC722 -= 1000;
    }
    D_80163C74 = poly;
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B2490(void) {
    Choco0Data* particle;
    Choco0Data* effect;
    s32 i;
    s32 angle;
    u8* flag;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        i = 19;
        if (effect->AnimationFrame == 0) {
            flag = &D_801EC8E0[19];
            do {
                *flag-- = 0;
            } while (--i >= 0);
        }
        particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B2138)];
        D_801EC72C = rand() % 20;
        while (D_801EC8E0[D_801EC72C]) {
            D_801EC72C = (D_801EC72C + 1) % 20;
        }
        D_801EC8E0[D_801EC72C] = 1;
        angle = ((D_801EC72C << 12) / 20) + (rand() % 153);
        D_801EC72C = angle;
        particle->Pos.vx = (u32)(rsin(angle) * 375) >> 10;
        particle->Pos.vy = -500;
        particle->Pos.vz = (u32)(rcos(D_801EC72C) * 375) >> 10;
        particle->u.velocity.vx = 0;
        particle->u.velocity.vz = 0;
        particle->u.velocity.vy = D_801EC72C;
        particle->Scale = (rand() % 250) + 50;
        particle->unk16 = (rand() % 16) + 16;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 20) {
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801EC730;

void func_801B275C(void) {
    Choco0Data* slot;
    s32 frame;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = slot->AnimationFrame;
    if (frame < 5) {
        D_801EC730.color = (-(frame << 0xC) / 5) + 0x1000;
    } else if ((frame -= 5) < 5) {
        D_801EC730.color = 0;
    } else if ((frame -= 5) < 5) {
        D_801EC730.color = (frame << 0xC) / 5;
    } else {
        slot->StartFrame = -1;
        return;
    }
    func_801B179C(&slot->Pos, (s32)(s16)(((slot->AnimationFrame * 0x300) / 15) + 0x800), -0x3E8);
    D_80163C74 = func_800D29D4(&D_801EC730, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

void func_801B28D0(void) {
    MATRIX* transform = (MATRIX*)0x1F800020;
    MATRIX* camera = (MATRIX*)0x1F800040;
    VECTOR* step = (VECTOR*)0x1F800060;
    SVECTOR* rotation = (SVECTOR*)0x1F800070;
    MATRIX* matrix = (MATRIX*)0x1F800000;
    Choco0Data* effect;
    s32 frame;
    s32 i;
    u16 z;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 50) {
        D_801EC740.color = D_801EC750.color = 0;
    } else if ((frame -= 50) < 15) {
        D_801EC740.color = D_801EC750.color = (frame << 12) / 15;
    } else {
        effect->StartFrame = -1;
        return;
    }
    RotMatrixYXZ(&D_801EC770, camera);
    camera->t[2] = camera->t[1] = camera->t[0] = 0;
    CompMatrix(&D_801EC954, camera, camera);
    rotation->vx = 0;
    rotation->vy = 0x800;
    rotation->vz = effect->AnimationFrame * 32;
    RotMatrix(rotation, matrix);
    matrix->t[0] = effect->Pos.vx;
    matrix->t[1] = effect->Pos.vy;
    matrix->t[2] = effect->Pos.vz;
    ScaleMatrix(matrix, &D_801EC760);
    CompMatrix(camera, matrix, transform);
    SetRotMatrix(transform);
    SetTransMatrix(transform);
    ApplyRotMatrix(&D_801EC778, step);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EC740, &g_cDb->unk70[0x2AA], 0, D_80163C74);
    for (i = 1; i < 4; i++) {
        transform->t[0] += step->vx;
        transform->t[1] += step->vy;
        transform->t[2] += step->vz;
        SetTransMatrix(transform);
        D_80163C74 = func_800D29D4(&D_801EC740, &g_cDb->unk70[0x2AA], 0, D_80163C74);
    }
    rotation->vz = effect->AnimationFrame * 32;
    RotMatrix(rotation, matrix);
    matrix->t[0] = effect->u.velocity.vx;
    matrix->t[1] = effect->u.velocity.vy;
    matrix->t[2] = effect->u.velocity.vz;
    ScaleMatrix(matrix, &D_801EC760);
    CompMatrix(camera, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_80163C74 = func_800D29D4(&D_801EC750, &g_cDb->unk70[0x2AA], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
    z = effect->Pos.vz;
    effect->Pos.vz = z + 1000;
    if (effect->Pos.vz >= 15000) {
        effect->Pos.vz = z - 0x2018;
    }
}

extern SVECTOR D_801EC780;
extern SVECTOR D_801EC788;
extern SVECTOR D_801EC790;

void func_801B2C04(void) {
    Choco0Data* effect;
    MATRIX* matrix = (MATRIX*)0x1F800000;
    s32* depth = (s32*)0x1F800020;
    s32* p = (s32*)0x1F800024;
    s32* flag = (s32*)0x1F800028;
    DVECTOR* screen = (DVECTOR*)0x1F80002C;
    s32* offsetX = (s32*)0x1F800030;
    s32* offsetY = (s32*)0x1F800034;
    POLY_G3* poly;
    s32 frame;
    s32 width;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        width = effect->Scale * frame / 5;
    } else if ((frame -= 5) <= 0) {
        width = effect->Scale;
    } else if (--frame < 5) {
        width = effect->Scale + -effect->Scale * frame / 5;
    } else {
        effect->StartFrame = -1;
        return;
    }
    D_801EC780.vx = -width;
    D_801EC788.vx = width;
    SetRotMatrix(&D_801EC954);
    SetTransMatrix(&D_801EC954);
    *depth = RotTransPers(&effect->Pos, (s32*)screen, p, flag);
    ReadGeomOffset(offsetX, offsetY);
    RotMatrixYXZ(&effect->u.velocity, matrix);
    matrix->t[0] = (screen->vx - *offsetX) << 3;
    matrix->t[1] = (screen->vy - *offsetY) << 3;
    matrix->t[2] = ReadGeomScreen() << 3;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    poly = D_80163C74;
    gte_ldv3(&D_801EC780, &D_801EC788, &D_801EC790);
    gte_rtpt();
    gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
    gte_stdp(p);
    gte_stflg(flag);
    gte_avsz3();
    gte_stotz(p);
    if (!(*flag & 0x60000)) {
        poly->tag = 0x06000000;
        PSYZ_TAG_WORD(poly, 0x06000000);
        *(u32*)&poly->r0 = *(u32*)&poly->r1 = 0x32001010;
        *(u32*)&poly->r2 = 0x32FFFFFF;
        AddPrim(&g_cDb->unk70[*depth >> 2], poly);
        D_80163C74 = poly + 1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        effect->u.velocity.vz += effect->unk16;
    }
}

void func_801B2F34(void) {
    Choco0Data* particle;
    Choco0Data* source;
    s16 frame;
    s32 count;
    s32 phase;
    s32 flip;

    source = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        count = 0x100;
        count += (count * source->AnimationFrame) & 0xFF;
        if (count >= 0x100) {
            do {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B2C04)];
                particle->Pos = source->Pos;
                particle->u.velocity.vx = 0;
                particle->u.velocity.vy = 0;
                phase = (rand() & 0x7FF) + 0x400;
                phase += D_801EC798;
                phase &= 0xFFF;
                D_801EC798 = phase;
                particle->u.velocity.vz = (s16)phase;
                particle->Scale = (rand() % 200) + 0x64;
                particle->unk16 = (rand() % 48) + 0x10;
                flip = rand() & 1;
                if (flip) {
                    particle->unk16 = -(s16)(u16)particle->unk16;
                }
                count -= 0x100;
            } while (count >= 0x100);
        }
        frame = (u16)source->AnimationFrame + 1;
        source->AnimationFrame = frame;
        if (frame >= 0x36) {
            source->StartFrame = -1;
        }
    }
}

extern SpriteRenderDesc D_801EC79C;
extern SVECTOR D_801EC7A8;
typedef struct {
    /* 0x00 */ SVECTOR screenPos;
    /* 0x08 */ VECTOR viewPos;
    /* 0x18 */ MATRIX matrix;
    /* 0x38 */ s32 flag;
} PhoenixDraw;
extern PhoenixDraw* D_801EC7B0;

void func_801B30D0(void) {
    Choco0Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801EC7A8, &D_801EC7B0->matrix);
    D_801EC7B0->matrix.t[0] = 0;
    D_801EC7B0->matrix.t[1] = -0xBB8;
    D_801EC7B0->matrix.t[2] = 0;
    SetRotMatrix(&D_801EC7B0->matrix);
    SetTransMatrix(&D_801EC7B0->matrix);
    RotTrans(&effect->Pos, &D_801EC7B0->viewPos, &D_801EC7B0->flag);
    D_801EC7B0->screenPos.vx = (s16)D_801EC7B0->viewPos.vx;
    D_801EC7B0->screenPos.vy = (s16)D_801EC7B0->viewPos.vy;
    D_801EC7B0->screenPos.vz = (s16)D_801EC7B0->viewPos.vz;
    func_801B179C(&D_801EC7B0->screenPos, effect->Scale, 0);
    D_80163C74 = func_800D4D90(&D_801EC79C, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x1E) {
            effect->StartFrame = -1;
        }
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->u.velocity.vz;
    }
}

void func_801B3210(void) {
    Choco0Data* effect;
    Choco0Data* particle;
    s16 frame;
    s32 angle;
    s32 count;
    s32 velocity;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        count = 0x200;
        count += (count * effect->AnimationFrame) & 0xFF;
        for (; count >= 0x100; count -= 0x100) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B30D0)];
            angle = rand() & 0xFFF;
            particle->Pos.vx = (s16)((u32)(rsin(angle) * 0xE1) >> 9);
            particle->Pos.vy = (s16)((u32)(rcos(angle) * 0xE1) >> 9);
            particle->Pos.vz = 0;
            velocity = rand();
            particle->u.velocity.vz = (velocity % 200) + 0x12C;
            particle->Scale = rand() % 0x2000 + 0x1000;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x23) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B3384(SVECTOR* position, RECT* rect) {
    s32 offsetX;
    s32 offsetY;
    MATRIX* matrix;

    if (D_801EC548.vy == 0) {
        D_801EC7C4.t[0] = -position->vx - D_801EC528.t[0];
        D_801EC7C4.t[1] = -position->vz - D_801EC528.t[2];
        D_801EC7C4.t[2] = (s32)position->vy;
        matrix = &D_801EC7C4;
    } else {
        D_801EC7E4.t[0] = position->vx - D_801EC528.t[0];
        D_801EC7E4.t[1] = position->vz - D_801EC528.t[2];
        matrix = &D_801EC7E4;
        D_801EC7E4.t[2] = (s32)position->vy;
    }
    SetDrawEnv(&D_801EC8F4, &g_db[g_dbIndex ^ 1].draw);
    AddPrim(&g_cDb->unk4080[1], &D_801EC8F4);
    ReadGeomOffset(&offsetX, &offsetY);
    SetGeomOffset(rect->w / 2, rect->h / 2);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801EC7B4.model = D_8016209C;
    D_80163C74 = func_801B122C(&D_801EC7B4, &g_cDb->unk4080[1], 0, D_80163C74);
    SetGeomOffset(offsetX, offsetY);
    D_801EC804.w = (u16)rect->w;
    D_801EC804.h = (u16)rect->h;
    AddPrim(&g_cDb->unk4080[1], &D_801EC804);
    SetDrawArea(&D_801EC934, rect);
    AddPrim(&g_cDb->unk4080[1], &D_801EC934);
    D_801EC94C.vx = (u16)rect->x;
    D_801EC94C.vy = (u16)rect->y;
    SetDrawOffset(&D_801EC940, &D_801EC94C);
    AddPrim(&g_cDb->unk4080[1], &D_801EC940);
}

void func_801B35F8(void) {
    s32 ring;
    s32 segment;
    s32 page;
    s32 innerRadius;
    s32 outerRadius;
    s32 angle;
    s32 nextAngle;
    PhoenixVertexSet* face;

    for (ring = 0; ring < 32; ring++) {
        innerRadius = ring * 3;
        outerRadius = innerRadius + 3;
        if (outerRadius >= 96) {
            outerRadius = 95;
        }
        for (segment = 0; segment < 16; segment++) {
            face = &D_801EDA0C[ring][segment];
            face->vertex[0] = &D_801EC98C[ring][segment];
            face->vertex[1] = &D_801EC98C[ring][(segment + 1) % 16];
            face->vertex[2] = &D_801EC98C[ring + 1][segment];
            face->vertex[3] = &D_801EC98C[ring + 1][(segment + 1) % 16];
            angle = segment << 8;
            nextAngle = (segment + 1) << 8;
            for (page = 0; page < 2; page++) {
                face->poly[page].tag = 0x09000000;
                PSYZ_TAG_WORD(&face->poly[page], 0x09000000);
                *(u32*)&face->poly[page].r0 = 0x2C808080;
                face->poly[page].u0 = ((innerRadius * rsin(angle)) >> 12) + 96;
                face->poly[page].v0 = ((innerRadius * rcos(angle)) >> 12) + 96;
                face->poly[page].u1 = ((innerRadius * rsin(nextAngle)) >> 12) + 96;
                face->poly[page].v1 = ((innerRadius * rcos(nextAngle)) >> 12) + 96;
                face->poly[page].u2 = ((outerRadius * rsin(angle)) >> 12) + 96;
                face->poly[page].v2 = ((outerRadius * rcos(angle)) >> 12) + 96;
                face->poly[page].u3 = ((outerRadius * rsin(nextAngle)) >> 12) + 96;
                face->poly[page].v3 = ((outerRadius * rcos(nextAngle)) >> 12) + 96;
                face->poly[page].tpage = 0x14C;
                if (ring != 0 || segment != 0) {
                    CatPrim(&face[-1].poly[page], &face->poly[page]);
                }
            }
        }
    }
    for (ring = 0; ring < 33; ring++) {
        innerRadius = ring < 32 ? ring * 72 : 2280;
        for (segment = 0; segment < 16; segment++) {
            angle = segment << 8;
            D_801EC98C[ring][segment].vx = (innerRadius * rsin(angle)) >> 12;
            D_801EC98C[ring][segment].vy = 0;
            D_801EC98C[ring][segment].vz = (-innerRadius * rcos(angle)) >> 12;
        }
    }
}

void func_801B3960(s32 elapsed, s32 duration, s32 fillValue) {
    s16 value;
    s32 delta;
    s32 mask;
    s32 row;
    s32 slot;
    s32 offset;

    row = 0;
    do {
        value = 0;
        if (elapsed >= row) {
            delta = elapsed - row;
            if (delta < duration) {
                mask = -!(delta & 7);
                value = fillValue & mask;
            }
        }
        slot = 15;
        offset = (row << 7) + 0x78;
        for (; slot >= 0; slot--) {
            *(s16*)((u8*)&D_801EC98C[0][0].vy + offset) = value;
            offset -= 8;
        }
        row += 1;
    } while (row < 0x21);
}

void func_801B39D0(void) {
    struct {
        long depth;
        long flag;
        long unused[2]; // The original frame reserves two additional words.
    } projection;
    Choco0Data* effect;
    s16 frame;
    s32 phase;
    s32 row;
    s32 col;
    PhoenixVertexSet* vertexSet;
    POLY_FT4* poly;
    s32 halfOffset;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    phase = effect->AnimationFrame;
    frame = phase;
    if (phase >= 0x14) {
        phase -= 0x14;
        if (phase < 0x18) {
            func_801B3960(phase * 2, 0x14, -((-(phase * 0x96) / 24) + 0x96));
        } else if (phase == 0x18) {
            effect->AnimationFrame = frame + 1;
            return;
        } else {
            BattleSetLoadTimToVram(D_801B48FC, 0, 0, 0);
            effect->StartFrame = -1;
            return;
        }
    }
    SetRotMatrix(&D_801EC954);
    SetTransMatrix(&D_801EC954);
    for (row = 0; row < 0x20; row++) {
        for (col = 0; col < 0x10; col++) {
#ifdef PLATFORM_PSYZ
            vertexSet = &D_801EDA0C[row][col];
#else
            vertexSet = (PhoenixVertexSet*)((u8*)&D_801EDA0C + row * 0x600 + col * 0x60);
#endif
            poly = &vertexSet->poly[D_801EC814];
            RotAverage4(vertexSet->vertex[0], vertexSet->vertex[1], vertexSet->vertex[2], vertexSet->vertex[3],
                        (long*)&poly->x0, (long*)&poly->x1, (long*)&poly->x2, (long*)&poly->x3, &projection.depth,
                        &projection.flag);
        }
    }
#ifdef PLATFORM_PSYZ
    AddPrims(g_cDb->unk4078, &D_801EDA0C[0][0].poly[D_801EC814], &D_801EDA0C[31][15].poly[D_801EC814]);
#else
    halfOffset = D_801EC814 * 0x28;
    AddPrims(g_cDb->unk4078, (u8*)&D_801EDA0C + 0x10 + halfOffset, (u8*)&D_801EDA0C[31][15].poly[0] + halfOffset);
#endif
    D_801EC814 ^= 1;
    if (D_80062D98 == 0) {
        effect->AnimationFrame = effect->AnimationFrame + 1;
    }
}

void func_801B3C08(void) {
    Choco0Data* effect;
    s16 animationFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        animationFrame = effect->AnimationFrame;
        if (animationFrame < 0x2D) {
            D_801EC550.vy = (-(animationFrame * 0x5DC) / 45) - 0x3E8;
        } else {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        SetRotMatrix(&D_801EC528);
        SetTransMatrix(&D_801EC528);
        RotTrans(&D_801EC550, &D_801EC818->pos, &D_801EC818->flag);
        D_80153D20.vx = D_801EC818->pos.vx;
        D_80153D20.vy = D_801EC818->pos.vy;
        D_80153D20.vz = D_801EC818->pos.vz;
    }
}

void func_801B3D30(void) {
    Choco0Data* effect;
    s16 frame;
    s16 diagonal;
    MATRIX* matrix;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0x32) {
        D_801EC81C.color = 0;
    } else if (frame - 0x32 < 0xA) {
        D_801EC81C.color = ((frame - 0x32) << 0xC) / 10;
    } else {
        effect->StartFrame = -1;
        return;
    }

    diagonal = ((effect->AnimationFrame << 0xC) / 60) + 0x800;
    matrix = &D_801EC82C;
    D_801EC82C.m[1][1] = diagonal;
    matrix->m[0][0] = diagonal;
    SetRotMatrix(&D_801EC954);
    SetTransMatrix(&D_801EC954);

    D_801EC84C->pos.vx = (u16)D_801EC550.vx;
    D_801EC84C->pos.vy = (u16)D_801EC550.vy - 0x12C;
    D_801EC84C->pos.vz = (u16)D_801EC550.vz;
    RotTrans(&D_801EC84C->pos, &D_801EC84C->rotated, &D_801EC84C->flag);
    VectorNormal(&D_801EC84C->rotated, &D_801EC84C->normal);
    D_801EC82C.t[0] = ((s32)(D_801EC84C->normal.vx * 0x3E8) >> 0xC) + D_801EC84C->rotated.vx;
    D_801EC82C.t[1] = ((s32)(D_801EC84C->normal.vy * 0x3E8) >> 0xC) + D_801EC84C->rotated.vy;
    D_801EC82C.t[2] = ((s32)(D_801EC84C->normal.vz * 0x3E8) >> 0xC) + D_801EC84C->rotated.vz;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_80163C74 = func_800D29D4(&D_801EC81C, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern PhoenixParticle* D_801EC558;
extern SpriteRenderDesc D_801EC850;

void func_801B3F84(void) {
    Choco0Data* effect;
    PhoenixParticle* particle;
    s32 frame;
    s32 scale;
    s32 fade;
    s32 count;
    s32 offset;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        *(s32*)&D_801EC850.color = 0x2E808080;
        scale = (frame << 0xC) / 5;
    } else {
        frame -= 5;
        if (frame < 0x14) {
            *(s32*)&D_801EC850.color = 0x2E808080;
            scale = 0x1000;
        } else {
            frame -= 0x14;
            if (frame >= 5) {
                effect->StartFrame = -1;
                return;
            }
            scale = 0x1000;
            fade = ((s32)-(((frame << 0xC) / 5) << 7) >> 0xC) - 0x80;
            D_801EC850.color.b = fade;
            D_801EC850.color.g = fade;
            D_801EC850.color.r = fade;
        }
    }

    count = 0;
    offset = 0;
    do {
        func_801B179C((SVECTOR*)((u8*)D_801EC558 + offset),
                      (s32)(scale * (((PhoenixParticle*)((u8*)D_801EC558 + offset))->scale) * 0x10) >> 0x10, 0);
        D_80163C74 = func_800D4D90(&D_801EC850, (u32**)g_cDb->unk70, 0xC, D_80163C74);
        count += 1;
        if (D_80062D98 == 0) {
            particle = (PhoenixParticle*)((u8*)D_801EC558 + offset);
            particle->x = (u16)(particle->x + particle->vx);
            particle->y = (u16)(particle->y + particle->vy);
            particle->z = (u16)(particle->z + particle->vz);
            particle->vx = (u16)((s32)((s16)particle->vx * 0xF) >> 4);
            particle->vy = (u16)((s32)((s16)particle->vy * 0xF) >> 4);
            particle->vz = (u16)((s32)((s16)particle->vz * 0xF) >> 4);
        }
        offset += 0x14;
    } while (count < 0x64);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

// Phoenix effect timeline and particle initialization.
void func_801B41C0(void) {
    Choco0Data* effect;
    Choco0Data* particle;
    s16* event;
    s32 frame;
    s32 i;
    s16* field;
    BattleWorldView* worldView;
    MATRIX* sceneMatrix;
    SVECTOR* position;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &D_801EC528, &D_801EC954);
    sceneMatrix = &D_801EC528;
    worldView = &g_BattleWorldView;
    if (D_80062D98) {
        return;
    }
    frame = effect->AnimationFrame;
    if (frame < 10) {
        if (frame == 0) {
            field = D_801EC85E;
            *field = ReadGeomScreen() * 24;
            func_801B3384((SVECTOR*)((u8*)field - 2), &D_801EC864);
            func_801B35F8();
        }
    } else if ((frame -= 10) < 45) {
        if (frame == 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B1978)];
            particle->Pos.vx = 0;
            particle->Pos.vy = -3125;
            particle->Pos.vz = 0;
            particle->u.velocity.vx = 0;
            particle->u.velocity.vy = 156;
            particle->u.velocity.vz = 0;
            particle->Scale = 0x1000;
            BattleEffectRegister(func_801B39D0);
            BattleAkaoCommand(0x22, 0x40, 0x1F1, 0x1F2, 0x1F3);
        }
    } else if ((frame -= 45) < 20) {
        if (frame == 0) {
            BattleAkaoCommand(0x22, 0x40, 0x1F4, 0x1F5, 0x1F6);
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B1B74)];
            particle->Pos.vx = 0;
            particle->Pos.vy = 0;
            particle->Pos.vz = 0;
        }
        if (frame == 19) {
            event = BattleEventQueuePush(1);
            // The event takes the low halves of the scene translation.
            field = (s16*)&sceneMatrix->t[0];
            event[2] = *field;
            event[3] = -1000;
            field = (s16*)&sceneMatrix->t[2];
            event[4] = *field;
            event[8] = D_801EC548.vy ^ 0x800;
        }
    } else if ((frame -= 20) < 20) {
        if (frame == 0) {
            BattleEffectRegister(func_801B1F80);
            BattleEffectRegister(func_801B2490);
            BattleEffectRegister(func_801B3C08);
            BattleEffectRegister(func_801B3D30);
        }
    } else if ((frame -= 20) < 25) {
        if (frame < 15) {
            BattleComputeRelativeMatrix(worldView, &g_BattleModels[3].boneTransforms[10], &D_801EC87C->matrix);
            SetRotMatrix(sceneMatrix);
            SetTransMatrix(&D_801EC87C->matrix);
            RotTrans(&D_801EC86C[0], &D_801EC87C->pos, &D_801EC87C->flag);
            g_BattleCameraTarget.vx = D_801EC87C->pos.vx;
            g_BattleCameraTarget.vy = D_801EC87C->pos.vy;
            g_BattleCameraTarget.vz = D_801EC87C->pos.vz;
            RotTrans(&D_801EC86C[1], &D_801EC87C->pos, &D_801EC87C->flag);
            g_BattleCameraPos.vx = D_801EC87C->pos.vx;
            g_BattleCameraPos.vy = D_801EC87C->pos.vy;
            g_BattleCameraPos.vz = D_801EC87C->pos.vz;
        }
    } else if ((frame -= 25) < 10) {
        if (frame == 0) {
            BattleEffectRegister(func_801B3F84);
            for (i = 0; i < 100; i++) {
                position = (SVECTOR*)&D_801EC558[i];
                position->vx = 0;
                position->vy = -2000;
                position->vz = 0;
                D_801EC558[i].scale = rand() % 1024 + 512;
                D_801EC87C->angles.vx = rand() & 0x1FF;
                D_801EC87C->angles.vy = 0;
                D_801EC87C->angles.vz = rand() % 4096;
                RotMatrixYXZ(&D_801EC87C->angles, &D_801EC87C->matrix);
                D_801EC87C->angles.vx = 0;
                D_801EC87C->angles.vy = -(rand() % 200 + 300);
                D_801EC87C->angles.vz = 0;
                ApplyMatrixSV(&D_801EC87C->matrix, &D_801EC87C->angles, (SVECTOR*)&D_801EC558[i].vx);
            }
        }
    } else if ((frame -= 10) < 20) {
        if (frame == 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B275C)];
            particle->Pos.vx = 0;
            particle->Pos.vy = -3000;
            particle->Pos.vz = 0;
        }
    } else if ((frame -= 20) < 20) {
        if (frame == 0) {
            BattleAkaoCommand(0x22, 0x40, 0x1F7, 0x1F8, 0x1F9);
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B2F34)];
            particle->Pos.vx = 0;
            particle->Pos.vy = -3000;
            particle->Pos.vz = -1000;
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B28D0)];
            particle->Pos.vx = 0;
            particle->Pos.vy = -3000;
            particle->Pos.vz = 14000;
            particle->u.velocity.vx = 0;
            particle->u.velocity.vy = -3000;
            particle->u.velocity.vz = -7000;
            BattleEffectRegister(func_801B3210);
        }
    } else if ((frame -= 20) < 45) {
        if (frame == 43) {
            BattleEventQueuePush(2);
        }
    } else {
        for (i = 0; i < 10; i++) {
            if ((D_801EC974 >> i) & 1) {
                func_800D5774(i);
            }
        }
        D_800F8380 = 0;
        effect->StartFrame = -1;
    }
    effect->AnimationFrame++;
}

void func_801B47DC(s32 targetMask, s32 callbackArg) {
    SVECTOR targetPos;
    s32 depth;
    s32 targetZ;
    MATRIX* sceneMatrix;

    BattleSetLoadTimToVram(D_801B48FC, 0, 0, 0);
    D_801EC974 = targetMask;
    BattleEntityGetCenter(targetMask, &targetPos);
    targetZ = targetPos.vz;
    if (targetZ > g_BattleModels[callbackArg].rootTrans.vz) {
        depth = targetZ - 0x1388;
    } else {
        D_801EC548.vy = 0x800;
        depth = targetZ + 0x1388;
    }
    sceneMatrix = &D_801EC528;
    sceneMatrix->t[2] = depth;
    RotMatrixYXZ(&D_801EC548, sceneMatrix);
    if (rand() & 0x100) {
        func_801B11C8(D_801EC55C, sceneMatrix, callbackArg);
    } else {
        func_801B11C8(D_801EC608, sceneMatrix, callbackArg);
    }
    BattleEffectRegister(func_801B41C0);
    D_800F8380 |= 8;
}
