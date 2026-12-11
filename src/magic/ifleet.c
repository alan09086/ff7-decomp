//! PSYQ=3.5 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include <psxsdk/inline_o.h>
void BattleComputeRelativeMatrix(MATRIX* view, MATRIX* bone, MATRIX* result);
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
void func_801B14E8(void);
void func_801B1E58(void);
void func_801B24C4(void);
void func_801B301C(void);
extern u8 D_800F5B70;
extern u8 D_800F5B71;
extern u8 D_800F5B72;
extern MATRIX D_80153E30;
extern SVECTOR D_801F02D0[2];
extern SVECTOR D_801F02E0;
typedef struct {
    MATRIX matrix;
    VECTOR position;
    s32 flag;
} IfleetRelativeMatrix;
extern IfleetRelativeMatrix* D_801F02E8;

void BattleEnqueueLoadImage(RECT* rect, u_long* image);
extern POLY_FT4 (*D_801F0224)[42];
extern RECT D_801F0228;
extern u_long D_801F0230[];
extern POLY_FT4* D_801F03DC;
extern POLY_FT4 D_801F03E0[2];
typedef union {
    DR_MOVE primitive;
    struct {
        PRIM_TAG(tag);
        u32 commands[2];
        s16 sourceX;
        s16 sourceY;
        s16 destX;
        s16 destY;
        s16 width;
        s16 height;
    } data;
} IfleetMove;
extern IfleetMove D_801F034C[2][3];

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
} IfleetCameraPath; // size:0x2C
extern IfleetCameraPath D_801F02EC;
extern IfleetCameraPath D_801F0318;
extern IfleetCameraPath* D_801F0344;
extern IfleetCameraPath* D_801F0348;
extern s16 D_80162084;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;

extern s16 D_801F0484[2];
extern EffectModel D_801DD188;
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
void func_801B0194(void);
extern Choco0Data g_BattleEffectSlots[];
extern MATRIX D_801F00A8;
extern MATRIX D_801F0450;
extern s32 D_801F028C;
extern s16 D_801F0296;
typedef struct {
    MATRIX matrix; // 0x00
    VECTOR scale;  // 0x20
} IfleetTransform;
extern IfleetTransform* D_801F02BC;
extern MATRIX D_801F0430;
extern SVECTOR D_801EFEC8;
extern s16 D_801EFFB8[];
extern s16 D_801EFED0[];
extern s32 D_801F0480;
extern u_long D_801B3CF0[];
extern u8 D_800F8380;
extern void* D_80163C74;
extern s16 D_801F02C8;
extern SVECTOR* D_801F02CC;
extern SpriteRenderDesc D_801F01D4;
extern SpriteAnim* D_801F01E0[9];
extern MATRIX D_801F0204;
extern ModelRenderDesc D_801F012C;
extern MATRIX D_801F013C;
extern SVECTOR D_801F0234;
extern u16* D_801F023C;
extern u16 D_80153D20[3];
extern ModelRenderDesc D_801F0174;
extern MATRIX D_801F0184;
extern ModelRenderDesc D_801F0240;
extern SVECTOR D_801F0250;
extern VECTOR D_801F0258;
extern MATRIX D_801F0268;
extern MATRIX* D_801F0288;
extern SVECTOR D_801D4290[];
extern SVECTOR* D_801EFEC4;
extern ModelRenderDesc D_801F00C8;
extern ModelRenderDesc D_801F00D8;
extern MATRIX D_801F00E8;
extern SVECTOR* D_801F0108[];
extern SVECTOR D_801D9860[];
extern ModelRenderDesc D_801F01A4;
extern MATRIX D_801F01B4;
void BattleAddDrawModePrim(u_long* orderingTable, u16 tpage);
void func_801B35FC(void);
void func_801B3BB0(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0040(s32 targetMask, s32 callbackArg) {
    func_801B3BB0(targetMask, callbackArg);
    return &D_801DD188;
}

static s32 func_801B0068(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801F0484[-word - 1];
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
    u8 unused[0x100]; // Preserve the original stack workspace before flag.
    s32 flag;

    otherEnd = (SVECTOR*)0x1F800008;
    worldPos = (VECTOR*)0x1F800010;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    delta = (SVECTOR*)0x1F800000;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801F02EC.ActorIndex = -1;
            D_801F0318.ActorIndex = -1;
            D_801F02EC.FramesLeft = 0;
            D_801F0318.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801F02EC.FramesLeft == 0 || D_801F0318.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801F0344 = &D_801F02EC;
                D_801F0348 = &D_801F0318;
            } else {
                D_801F0344 = &D_801F0318;
                D_801F0348 = &D_801F02EC;
            }
            D_801F0344->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801F0344->Opcode) {
            case CAM_OP_SET_POS:
                D_801F0344->Pos.vx = *effect->u.camera.Script++;
                D_801F0344->Pos.vy = *effect->u.camera.Script++;
                D_801F0344->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801F0344->FramesLeft = func_801B0068(&effect->u.camera.Script);
                D_801F0344->Step.vx = (*effect->u.camera.Script++ - D_801F0344->Pos.vx) / D_801F0344->FramesLeft;
                D_801F0344->Step.vy = (*effect->u.camera.Script++ - D_801F0344->Pos.vy) / D_801F0344->FramesLeft;
                D_801F0344->Step.vz = (*effect->u.camera.Script++ - D_801F0344->Pos.vz) / D_801F0344->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801F0348->Pos.vx - D_801F0344->Pos.vx;
                delta->vy = D_801F0348->Pos.vy - D_801F0344->Pos.vy;
                delta->vz = D_801F0348->Pos.vz - D_801F0344->Pos.vz;
                D_801F0344->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801F0344->StartPos = D_801F0344->Pos;
                D_801F0344->FramesLeft = func_801B0068(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801F0344->Step.vx = (delta->vx - D_801F0344->Pos.vx) / D_801F0344->FramesLeft;
                D_801F0344->Step.vy = (delta->vy - D_801F0344->Pos.vy) / D_801F0344->FramesLeft;
                D_801F0344->Step.vz = (delta->vz - D_801F0344->Pos.vz) / D_801F0344->FramesLeft;
                if (D_801F0348->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801F0348->Pos.vx + D_801F0348->Step.vx * D_801F0348->FramesLeft;
                    otherEnd->vy = D_801F0348->Pos.vy + D_801F0348->Step.vy * D_801F0348->FramesLeft;
                    otherEnd->vz = D_801F0348->Pos.vz + D_801F0348->Step.vz * D_801F0348->FramesLeft;
                } else {
                    otherEnd->vx = D_801F0348->Pos.vx;
                    otherEnd->vy = D_801F0348->Pos.vy;
                    otherEnd->vz = D_801F0348->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801F0344->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801F0344->u.dolly.Distance) /
                    D_801F0344->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801F0344->FramesLeft = func_801B0068(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801F0344->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801F0344->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801F0344->Pos.vz;
                D_801F0344->StartPos.vx = ((delta->vx - D_801F0344->Step.vx * D_801F0344->FramesLeft) * 2) /
                                          (D_801F0344->FramesLeft * D_801F0344->FramesLeft);
                D_801F0344->StartPos.vy = ((delta->vy - D_801F0344->Step.vy * D_801F0344->FramesLeft) * 2) /
                                          (D_801F0344->FramesLeft * D_801F0344->FramesLeft);
                D_801F0344->StartPos.vz = ((delta->vz - D_801F0344->Step.vz * D_801F0344->FramesLeft) * 2) /
                                          (D_801F0344->FramesLeft * D_801F0344->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801F0344->FramesLeft = func_801B0068(&effect->u.camera.Script);
                D_801F0344->Curve = *effect->u.camera.Script++;
                D_801F0344->u.ease.Progress = 0;
                D_801F0344->StartPos.vx = D_801F0344->Pos.vx;
                D_801F0344->StartPos.vy = D_801F0344->Pos.vy;
                D_801F0344->StartPos.vz = D_801F0344->Pos.vz;
                D_801F0344->u.ease.ProgressStep = 0x1000 / D_801F0344->FramesLeft;
                D_801F0344->Step.vx = *effect->u.camera.Script++ - D_801F0344->Pos.vx;
                D_801F0344->Step.vy = *effect->u.camera.Script++ - D_801F0344->Pos.vy;
                D_801F0344->Step.vz = *effect->u.camera.Script++ - D_801F0344->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801F0344->ActorIndex = *effect->u.camera.Script++;
                if (D_801F0344->ActorIndex == 0) {
                    D_801F0344->ActorIndex = effect->Scale;
                }
                D_801F0344->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801F0344->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 9:
                D_801F0344->FramesLeft = func_801B0068(&effect->u.camera.Script);
                break;
            case 8:
                D_80162084 = *effect->u.camera.Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801F0344 = &D_801F02EC;
        D_801F0348 = &D_801F0318;
        for (i = 0; i < 2; i++) {
            switch (D_801F0344->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801F0344->Step.vx += D_801F0344->StartPos.vx;
                D_801F0344->Step.vy += D_801F0344->StartPos.vy;
                D_801F0344->Step.vz += D_801F0344->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801F0344->Pos.vx += D_801F0344->Step.vx;
                D_801F0344->Pos.vy += D_801F0344->Step.vy;
                D_801F0344->Pos.vz += D_801F0344->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801F0344->StartPos.vx += D_801F0344->Step.vx;
                D_801F0344->StartPos.vy += D_801F0344->Step.vy;
                D_801F0344->StartPos.vz += D_801F0344->Step.vz;
                D_801F0344->u.dolly.Distance += D_801F0344->u.dolly.DistanceStep;
                worldPos->vx = D_801F0348->Pos.vx - D_801F0344->StartPos.vx;
                worldPos->vy = D_801F0348->Pos.vy - D_801F0344->StartPos.vy;
                worldPos->vz = D_801F0348->Pos.vz - D_801F0344->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801F0344->Pos.vx = D_801F0348->Pos.vx - ((delta->vx * D_801F0344->u.dolly.Distance) >> 12);
                D_801F0344->Pos.vy = D_801F0348->Pos.vy - ((delta->vy * D_801F0344->u.dolly.Distance) >> 12);
                D_801F0344->Pos.vz = D_801F0348->Pos.vz - ((delta->vz * D_801F0344->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801F0344->u.ease.Progress += D_801F0344->u.ease.ProgressStep;
                t = func_801B00A4(t, D_801F0344->Curve);
                D_801F0344->Pos.vx = D_801F0344->StartPos.vx + ((D_801F0344->Step.vx * t) >> 12);
                D_801F0344->Pos.vy = D_801F0344->StartPos.vy + ((D_801F0344->Step.vy * t) >> 12);
                D_801F0344->Pos.vz = D_801F0344->StartPos.vz + ((D_801F0344->Step.vz * t) >> 12);
                break;
            }
            D_801F0344->FramesLeft--;
            D_801F0344 = &D_801F0318;
            D_801F0348 = &D_801F02EC;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801F02EC.Opcode != 9) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801F02EC.ActorIndex == -1) {
                RotTrans(&D_801F02EC.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801F02EC.Pos, worldPos);
                if (D_801F02EC.PartIndex != -1) {
                    BattleGetPartPosition(D_801F02EC.ActorIndex, D_801F02EC.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801F02EC.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801F02EC.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801F02EC.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801F0318.Opcode != 9) {
            if (D_801F0318.ActorIndex == -1) {
                RotTrans(&D_801F0318.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801F0318.Pos, worldPos);
                if (D_801F0318.PartIndex != -1) {
                    BattleGetPartPosition(D_801F0318.ActorIndex, D_801F0318.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801F0318.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801F0318.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801F0318.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801F02EC.Opcode != 9) {
            g_BattleCameraPos = D_801F02EC.Pos;
        }
        if (D_801F0318.Opcode != 9) {
            g_BattleCameraTarget = D_801F0318.Pos;
        }
    }
}

static void func_801B11BC(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0194)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

MATRIX* func_801B1220(SVECTOR* pos, s32 scale, s32 depthBias) {
    VECTOR normal;
    s32 flag;

    D_801F00A8.m[0][0] = D_801F00A8.m[1][1] = D_801F00A8.m[2][2] = scale;
    SetRotMatrix(&D_801F0450);
    SetTransMatrix(&D_801F0450);
    RotTrans(pos, (VECTOR*)D_801F00A8.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)D_801F00A8.t, &normal);
        D_801F00A8.t[0] = ((depthBias * normal.vx) >> 12) + D_801F00A8.t[0];
        D_801F00A8.t[1] = ((depthBias * normal.vy) >> 12) + D_801F00A8.t[1];
        D_801F00A8.t[2] = ((depthBias * normal.vz) >> 12) + D_801F00A8.t[2];
    }
    SetRotMatrix(&D_801F00A8);
    SetTransMatrix(&D_801F00A8);
    return &D_801F00A8;
}

void func_801B133C(void) {
    s32 p;
    s32 flag;
    Choco0Data* effect;
    TILE* tile;
    s32 depth;
    s32 frames;

    tile = D_80163C74;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetRotMatrix(&g_BattleWorldView);
    SetTransMatrix(&g_BattleWorldView);
    depth = RotTransPers(&effect->Pos, (long*)&tile->x0, &p, &flag);
    if ((u16)tile->x0 < 320 && (u16)tile->y0 < 166) {
        if (!(flag & 0x60000)) {
            SetTile(tile);
            tile->r0 = 0xFF;
            tile->g0 = rand();
            tile->b0 = 0;
            tile->w = 2;
            tile->h = 2;
            AddPrim(&g_cDb->unk70[depth >> 2], tile);
            D_80163C74 = tile + 1;
        }
        if (D_80062D98 == 0) {
            effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->u.velocity.vx;
            effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->u.velocity.vy;
            effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->u.velocity.vz;
            effect->u.velocity.vx = (s16)((s32)(effect->u.velocity.vx * 7) >> 3);
            effect->u.velocity.vy = (s16)((s32)(effect->u.velocity.vy * 7) >> 3);
            effect->u.velocity.vz = (s16)((s32)(effect->u.velocity.vz * 7) >> 3);
            frames = (u16)effect->AnimationFrame - 1;
            effect->AnimationFrame = frames;
            if ((frames << 16) == 0) {
                effect->StartFrame = -1;
            }
        }
    } else {
        effect->StartFrame = -1;
    }
}

void func_801B14E8(void) {
    Choco0Data* effect;
    MATRIX* scratch = (MATRIX*)0x1F800000;
    SVECTOR* source;
    SVECTOR* reference;
    SVECTOR* output;
    s32 i;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 10) {
        D_801F00E8.m[0][0] = D_801F00E8.m[1][1] = D_801F00E8.m[2][2] = (frame << 12) / 10;
    } else {
        frame -= 10;
        if (frame >= 30) {
            effect->StartFrame = -1;
            return;
        }
        D_801F00E8.m[0][0] = D_801F00E8.m[1][1] = D_801F00E8.m[2][2] = 0x1000;
    }
    CompMatrix(&D_801F0430, &D_801F00E8, scratch);
    CompMatrix(&g_BattleWorldView.m, scratch, scratch);
    SetRotMatrix(scratch);
    SetTransMatrix(scratch);
    D_80163C74 = func_800D29D4(&D_801F00C8, g_cDb->unk70, 0xC, D_80163C74);
    D_80163C74 = func_800D29D4(&D_801F00D8, (u32**)&g_cDb->unk70[0xFFF], 0, D_80163C74);
    BattleAddDrawModePrim(&g_cDb->unk70[0xFFF], 0x40);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 0x24) {
            if ((frame & 3) == 0) {
                source = D_801F0108[frame / 4];
                reference = D_801D4290;
                output = D_801EFEC4;
                for (i = 0; i < 0xCA; i++) {
                    output[i].vx = (source->vx - reference->vx) / 4;
                    output[i].vy = (source->vy - reference->vy) / 4;
                    output[i].vz = (source->vz - reference->vz) / 4;
                    source++;
                    reference++;
                }
            }
            reference = D_801D4290;
            output = D_801EFEC4;
            for (i = 0; i < 0xCA; i++) {
                reference->vx = (u16)reference->vx + (u16)output[i].vx;
                reference->vy = (u16)reference->vy + (u16)output[i].vy;
                reference->vz = (u16)reference->vz + (u16)output[i].vz;
                reference++;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1798(void) {
    Choco0Data* effect;
    MATRIX* scratch = (MATRIX*)0x1F800000;
    s32 phase;

    scratch = (MATRIX*)0x1F800000;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    phase = effect->AnimationFrame;
    if (phase < 10) {
        D_801F012C.color = 0;
        D_801F013C.m[0][0] = D_801F013C.m[2][2] = ((phase << 11) / 10) + 0x2000;
        D_801F013C.m[1][1] = ((phase * 3) << 12) / 10;
    } else {
        phase -= 10;
        if (phase < 5) {
            D_801F013C.m[0][0] = D_801F013C.m[2][2] = 0x2800;
            D_801F013C.m[1][1] = 0x3000;
            D_801F012C.color = (phase << 12) / 5;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    CompMatrix(&D_801F0430, &D_801F013C, scratch);
    CompMatrix(&g_BattleWorldView.m, scratch, scratch);
    SetRotMatrix(scratch);
    SetTransMatrix(scratch);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801F012C, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame += 1;
    }
}

extern ModelRenderDesc D_801F015C;
extern s16 D_801F016E;
#ifndef PLATFORM_PSYZ // PSY-Z declares it in libgte.h
void ScaleMatrixL(MATRIX* matrix, VECTOR* scale);
#endif

void func_801B1958(void) {
    Choco0Data* effect;
    MATRIX* matrix;
    VECTOR* firstScale;
    VECTOR* secondScale;
    SVECTOR* angles;
    s16* angleY;
    s32 angle;
    s16 angle16;
    s16 frame;
    s32 depth;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = (MATRIX*)0x1F800000;
    firstScale = (VECTOR*)0x1F800020;
    secondScale = (VECTOR*)0x1F800030;
    frame = effect->AnimationFrame;
    if (frame < 0x1E) {
        firstScale->vx = firstScale->vy = firstScale->vz = 0x1A00;
        secondScale->vx = secondScale->vy = secondScale->vz = 0x1C00;
        D_801F015C.color = 0;
        depth = -(frame * 0x7D0) / 30 - 0x4B0;
    } else {
        s32 elapsed;
        s32 horizontalScale;
        s32 verticalScale;

        elapsed = frame - 0x1E;
        if (elapsed < 0x32) {
            verticalScale = ((elapsed * 0x5000) / 50) + 0x1000;
            firstScale->vy = (verticalScale * 0x1A00) >> 12;
            secondScale->vx = (verticalScale * 0x1C00) >> 12;
            horizontalScale = (elapsed << 12) / 50;
            firstScale->vx = firstScale->vz = ((horizontalScale + 0x1000) * 0x1A00) >> 12;
            secondScale->vy = secondScale->vz = ((horizontalScale + 0x1000) * 0x1C00) >> 12;
            D_801F015C.color = horizontalScale;
            depth = -0xC80;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    SetFarColor(0, 0, 0);
    angleY = &D_801F016E;
    angles = (SVECTOR*)((u8*)angleY - 2);
    angle = effect->AnimationFrame << 6;
    *angleY = angle;
    RotMatrixYXZ(angles, matrix);
    ScaleMatrixL(matrix, firstScale);
    matrix->t[0] = 0;
    matrix->t[1] = depth;
    matrix->t[2] = 0;
    CompMatrix(&D_801F0450, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_80163C74 = func_800D29D4(&D_801F015C, g_cDb->unk70, 0xC, D_80163C74);
    angle = effect->AnimationFrame * 64;
    *angleY = angle;
    RotMatrixYXZ(angles, matrix);
    ScaleMatrixL(matrix, secondScale);
    matrix->t[0] = 0;
    matrix->t[1] = depth;
    matrix->t[2] = 0;
    CompMatrix(&D_801F0450, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_80163C74 = func_800D29D4(&D_801F015C, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1C88(void) {
    Choco0Data* effect;
    s32 scale;
    s32 frame;
    s32 phase;
    MATRIX* scratch = (MATRIX*)0x1F800000;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        D_801F0174.color = 0;
    } else {
        phase = frame - 5;
        if (phase < 5) {
            D_801F0174.color = (phase << 12) / 5;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    scale = (((effect->u.velocity.vx - 0x300) * effect->AnimationFrame) / 10) + 0x300;
    D_801F0184.m[0][0] = D_801F0184.m[1][1] = scale;
    D_801F0184.m[2][2] = (((effect->u.velocity.vy - 0x300) * effect->AnimationFrame) / 10) + 0x300;
    D_801F0184.t[0] = effect->Pos.vx;
    D_801F0184.t[1] = effect->Pos.vy;
    D_801F0184.t[2] = effect->Pos.vz;
    CompMatrix(&D_801F0450, &D_801F0184, scratch);
    SetRotMatrix(scratch);
    SetTransMatrix(scratch);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801F0174, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1E58(void) {
    Choco0Data* effect;
    Choco0Data* child;
    MATRIX* localMatrix;
    MATRIX* effectMatrix;
    s16* scaleField;
    SVECTOR* direction;
    VECTOR* transformed;
    SVECTOR* source;
    long flag;
    s16 frame;
    s32 i;

    direction = (SVECTOR*)0x1F800040;
    transformed = (VECTOR*)0x1F800048;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    localMatrix = (MATRIX*)0x1F800000;
    if (frame >= 20) {
        effect->StartFrame = -1;
        return;
    }
    scaleField = &D_801F01B4.m[2][2];
    D_801F01B4.t[2] = (frame * 0x5DC) - 0x1388;
    *scaleField = -(((frame * 0x1500) / 20) + 0x300);
    effectMatrix = &D_801F01B4;
    CompMatrix(&D_801F0430, effectMatrix, localMatrix);
    CompMatrix(&g_BattleWorldView.m, localMatrix, (MATRIX*)0x1F800020);
    SetRotMatrix((MATRIX*)0x1F800020);
    SetTransMatrix((MATRIX*)0x1F800020);
    D_80163C74 = func_800D29D4(&D_801F01A4, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        if ((effect->AnimationFrame & 1) == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1C88)];
            child->Pos.vx = D_801F01B4.t[0];
            child->Pos.vy = D_801F01B4.t[1];
            child->Pos.vz = (u16)D_801F01B4.t[2] - 0x3E8;
            child->u.velocity.vx = (rand() % 0x100) + 0x300;
            child->u.velocity.vy = (rand() % 0x200) + 0x400;
        }
        SetRotMatrix(localMatrix);
        SetTransMatrix(localMatrix);
        for (i = 0; i < 0xF; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B133C)];
            source = D_801D9860;
            source += rand() % 137;
            RotTrans(source, transformed, &flag);
            child->Pos.vx = transformed->vx;
            child->Pos.vy = transformed->vy;
            child->Pos.vz = transformed->vz;
            direction->vx = source->vx / 2;
            direction->vy = source->vy / 2;
            direction->vz = rand() % 50;
            ApplyRotMatrix(direction, transformed);
            child->u.velocity.vx = transformed->vx;
            child->u.velocity.vy = transformed->vy;
            child->u.velocity.vz = transformed->vz;
            child->AnimationFrame = 0xF;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B21F4(void) {
    Choco0Data* effect;
    s32 frame;
    s16 index;
    MATRIX* matrix;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801F0204.t[0] = effect->Pos.vx;
    D_801F0204.t[1] = 0;
    D_801F0204.t[2] = effect->Pos.vz;
    D_801F0204.m[2][0] = *(u16*)&effect->u.stars.unk0C;
    D_801F0204.m[1][1] = *(u16*)&effect->u.stars.Angle;
    matrix = (MATRIX*)0x1F800000;
    CompMatrix(&D_801F0450, &D_801F0204, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    frame = (s16)effect->AnimationFrame;
    index = frame % 9;
    D_801F01D4.frames = D_801F01E0[index];
    D_80163C74 = func_800D4D90(&D_801F01D4, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        if (++effect->AnimationFrame >= 9) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B233C(void) {
    Choco0Data* effect;
    Choco0Data* child;
    s16 frame;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (i = 0; i < 3; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B21F4)];
            child->Pos.vx = rand() % 6000 - 3000;
            child->Pos.vz = rand() % 10000;
            child->u.velocity.vx = rand() % 4096 + 0x1800;
            child->u.velocity.vy = rand() % 4096 + 0x1800;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 6) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B24C4(void) {
    Choco0Data* effect;
    s32 i;
    s32 strip;
    s32 top;
    s32 waveY;
    s32 bottom;
    s32 offset;
    s32 mainLeftX;
    s32 mainRightX;
    s32 upperLeftX;
    s32 upperRightX;
    s32 lowerLeftX;
    s32 lowerRightX;
    s32 frame;
    s32 brightness;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 0) {
        BattleEnqueueLoadImage(&D_801F0228, D_801F0230);
        for (i = 0; i < 2; i++) {
            D_801F03DC = D_801F0224[i];
            for (strip = 0; strip < 21; strip++) {
                top = strip * 8;
                if (strip < 20) {
                    bottom = (strip + 1) * 8;
                } else {
                    bottom = 166;
                }
                D_801F03DC->tag = 0x09000000;
                PSYZ_TAG_WORD(D_801F03DC, 0x09000000);
                *(u32*)&D_801F03DC->r0 = 0x2E8080FF;
                D_801F03DC->tpage = 0x10C;
                D_801F03DC->u0 = D_801F03DC->u2 = 0;
                D_801F03DC->u1 = D_801F03DC->u3 = 255;
                D_801F03DC->v0 = D_801F03DC->v1 = top;
                D_801F03DC->v2 = D_801F03DC->v3 = bottom;
                D_801F03DC->y0 = D_801F03DC->y1 = top;
                D_801F03DC->y2 = D_801F03DC->y3 = bottom;
                D_801F03DC++;
            }
            for (strip = 0; strip < 11; strip++) {
                top = strip * 8;
                bottom = (strip + 1) * 8;
                D_801F03DC->tag = 0x09000000;
                PSYZ_TAG_WORD(D_801F03DC, 0x09000000);
                *(u32*)&D_801F03DC->r0 = 0x2E8080FF;
                D_801F03DC->tpage = 0x10C;
                D_801F03DC->u0 = D_801F03DC->u2 = 0;
                D_801F03DC->u1 = D_801F03DC->u3 = 65;
                D_801F03DC->v0 = D_801F03DC->v1 = top - 90;
                D_801F03DC->v2 = D_801F03DC->v3 = bottom - 90;
                D_801F03DC->y0 = D_801F03DC->y1 = top;
                D_801F03DC->y2 = D_801F03DC->y3 = bottom;
                D_801F03DC++;
            }
            for (strip = 0; strip < 10; strip++) {
                top = strip * 8;
                if (strip < 9) {
                    bottom = (strip + 1) * 8;
                } else {
                    bottom = 78;
                }
                D_801F03DC->tag = 0x09000000;
                PSYZ_TAG_WORD(D_801F03DC, 0x09000000);
                *(u32*)&D_801F03DC->r0 = 0x2E8080FF;
                D_801F03DC->tpage = 0x10C;
                D_801F03DC->u0 = D_801F03DC->u2 = 65;
                D_801F03DC->u1 = D_801F03DC->u3 = 130;
                D_801F03DC->v0 = D_801F03DC->v1 = top - 90;
                D_801F03DC->v2 = D_801F03DC->v3 = bottom - 90;
                D_801F03DC->y0 = D_801F03DC->y1 = top + 88;
                D_801F03DC->y2 = D_801F03DC->y3 = bottom + 88;
                D_801F03DC++;
            }
            D_801F034C[i][0].data.destX = 0x300;
            D_801F034C[i][0].data.destY = 0;
            D_801F034C[i][0].data.width = 256;
            D_801F034C[i][0].data.height = 166;
            D_801F034C[i][1].data.destX = 0x300;
            D_801F034C[i][1].data.destY = 166;
            D_801F034C[i][1].data.width = 65;
            D_801F034C[i][1].data.height = 88;
            D_801F034C[i][1].data.sourceX = 255;
            D_801F034C[i][2].data.destX = 0x341;
            D_801F034C[i][2].data.destY = 166;
            D_801F034C[i][2].data.width = 65;
            D_801F034C[i][2].data.height = 78;
            D_801F034C[i][2].data.sourceX = 255;
            *(u32*)&D_801F03E0[i].r0 = 0x2E000000;
            D_801F03E0[i].tpage = 0x12C;
            D_801F03E0[i].tag = 0x09000000;
            PSYZ_TAG_WORD(&D_801F03E0[i], 0x09000000);
            D_801F03E0[i].u0 = D_801F03E0[i].u1 = D_801F03E0[i].u2 = D_801F03E0[i].u3 = 255;
            D_801F03E0[i].v0 = D_801F03E0[i].v1 = D_801F03E0[i].v2 = D_801F03E0[i].v3 = 255;
            D_801F03E0[i].x0 = D_801F03E0[i].x2 = 0;
            D_801F03E0[i].x1 = D_801F03E0[i].x3 = 320;
            D_801F03E0[i].y0 = D_801F03E0[i].y1 = 0;
            D_801F03E0[i].y2 = D_801F03E0[i].y3 = 166;
        }
    }
    frame = effect->AnimationFrame;
    if (frame < 5) {
        brightness = frame * 127 / 5 - 128;
    } else {
        frame -= 5;
        if (frame >= 5) {
            effect->StartFrame = -1;
            return;
        }
        brightness = frame * -127 / 5 - 1;
    }
    // This overlay initializes each move packet with only its address.
    SET_DRAW_MOVE_PS1(&D_801F034C[g_dbIndex][0].primitive);
    D_801F034C[g_dbIndex][0].data.sourceX = 0;
    D_801F034C[g_dbIndex][0].data.sourceY = (g_dbIndex ^ 1) * 240;
    AddPrim(&g_cDb->unk4080[1], &D_801F034C[g_dbIndex][0]);
    SET_DRAW_MOVE_PS1(&D_801F034C[g_dbIndex][1].primitive);
    D_801F034C[g_dbIndex][1].data.sourceY = (g_dbIndex ^ 1) * 240;
    AddPrim(&g_cDb->unk4080[1], &D_801F034C[g_dbIndex][1]);
    SET_DRAW_MOVE_PS1(&D_801F034C[g_dbIndex][2].primitive);
    D_801F034C[g_dbIndex][2].data.sourceY = (g_dbIndex ^ 1) * 240 + 88;
    AddPrim(&g_cDb->unk4080[1], &D_801F034C[g_dbIndex][2]);
    AddPrim(&g_cDb->unk4080[1], &D_801F03E0[g_dbIndex]);
    if (effect->AnimationFrame != 0) {
        D_801F03DC = D_801F0224[g_dbIndex];
        for (i = 0; i < 21; i++) {
            top = i * 8;
            if (i < 20) {
                bottom = (i + 1) * 8;
            } else {
                bottom = 166;
            }
            D_801F03DC->r0 = brightness;
            mainLeftX = (rsin((top + effect->AnimationFrame * 8) << 6) + 512) >> 10;
            D_801F03DC->x0 = mainLeftX;
            D_801F03DC->x1 = mainLeftX + 255;
            mainRightX = (rsin((bottom + effect->AnimationFrame * 8) << 6) + 512) >> 10;
            D_801F03DC->x2 = mainRightX;
            D_801F03DC->x3 = mainRightX + 255;
            AddPrim(&g_cDb->unk4080[1], D_801F03DC);
            D_801F03DC++;
        }
        for (i = 0; i < 11; i++) {
            bottom = (i + 1) * 8;
            D_801F03DC->r0 = brightness;
            upperLeftX = (rsin((effect->AnimationFrame + i) << 9) + 512) >> 10;
            D_801F03DC->x0 = upperLeftX + 255;
            D_801F03DC->x1 = upperLeftX + 320;
            upperRightX = (rsin((bottom + effect->AnimationFrame * 8) << 6) + 512) >> 10;
            D_801F03DC->x2 = upperRightX + 255;
            D_801F03DC->x3 = upperRightX + 320;
            AddPrim(&g_cDb->unk4080[1], D_801F03DC);
            D_801F03DC++;
        }
        offset = 8;
        for (i = 0, waveY = 88; i < 10; i++, waveY += 8) {
            bottom = 166;
            if (i < 9) {
                bottom = offset + 88;
            }
            D_801F03DC->r0 = brightness;
            offset += 8;
            lowerLeftX = (rsin((waveY + effect->AnimationFrame * 8) << 6) + 512) >> 10;
            D_801F03DC->x0 = lowerLeftX + 255;
            D_801F03DC->x1 = lowerLeftX + 320;
            lowerRightX = (rsin((bottom + effect->AnimationFrame * 8) << 6) + 512) >> 10;
            D_801F03DC->x2 = lowerRightX + 255;
            D_801F03DC->x3 = lowerRightX + 320;
            AddPrim(&g_cDb->unk4080[1], D_801F03DC);
            D_801F03DC++;
        }
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B2E1C(void) {
    Choco0Data* effect;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 != 0) {
        return;
    }
    frame = effect->AnimationFrame;
    if (frame < 30) {
        D_801F0234.vy = -(frame * 2000) / 30;
    } else {
        frame -= 30;
        if (frame >= 100) {
            frame -= 100;
            if (frame < 15) {
                D_801F0234.vx = D_801F0234.vx; // self-store: the target has it
                D_801F0234.vy -= 10;
                D_801F0234.vz -= 20;
            } else {
                frame -= 15;
                if (frame < 3) {
                    D_801F0234.vx = D_801F0234.vx; // self-store: the target has it
                    D_801F0234.vy += 1000;
                    D_801F0234.vz += 2000;
                } else {
                    frame -= 3;
                    if (frame >= 20) {
                        effect->StartFrame = -1;
                        return;
                    }
                    D_801F0234.vy = 500;
                    D_801F0234.vx = 0;
                    D_801F0234.vz = frame * 1500 - 5000;
                }
            }
        }
    }
    SetRotMatrix(&D_801F0430);
    SetTransMatrix(&D_801F0430);
    RotTrans(&D_801F0234, (VECTOR*)D_801F023C, (long*)(D_801F023C + 8));
    D_80153D20[0] = D_801F023C[0];
    D_80153D20[1] = D_801F023C[2];
    D_80153D20[2] = D_801F023C[4];
    effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
}

void func_801B301C(void) {
    Choco0Data* effect;
    s16 frame;
    s32 phase;
    s16 nextFrame;
    s32 blend;
    s16* colorSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = (u16)effect->AnimationFrame;
    blend = ((frame & 1) == 0) << 11;
    phase = frame;
    if (phase < 15) {
        blend = (((blend - 0x1000) * phase) / 15) + 0x1000;
        if (D_80062D98 == 0) {
            D_801F0268.t[0] = D_801F0268.t[0]; // The target has this self-store.
            D_801F0268.t[1] -= 10;
            D_801F0268.t[2] -= 20;
        }
    } else {
        phase -= 15;
        if (phase >= 3) {
            effect->StartFrame = -1;
            return;
        }
        blend = 0;
        if (D_80062D98 == 0) {
            D_801F0268.t[0] = D_801F0268.t[0]; // The target has this self-store.
            D_801F0268.t[1] += 1000;
            D_801F0268.t[2] += 2000;
        }
    }
    RotMatrixYXZ(&D_801F0250, &D_801F0268);
    ScaleMatrix(&D_801F0268, &D_801F0258);
    CompMatrix(&D_801F0450, &D_801F0268, D_801F0288);
    SetRotMatrix(D_801F0288);
    SetTransMatrix(D_801F0288);
    SetFarColor(0, 0, 0);
    colorSlot = &D_801F0240.color;
    D_801F0240.color = blend;
    D_80163C74 = func_800D29D4((ModelRenderDesc*)((u8*)colorSlot - 0xA), g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        D_801F0250.vz = (u16)D_801F0250.vz + 0x10 + ((nextFrame * 0x30) / 18);
        D_801F0258.vz = ((effect->AnimationFrame * 0x700) / 15) + 0x100;
    }
}

void func_801B32A0(void) {
    Choco0Data* effect;
    s32 step;
    s32 angle;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 10) {
        D_801F0296 = (-(effect->AnimationFrame << 12) / 10) + 0x1000;
    } else if (effect->AnimationFrame - 10 < 10) {
        D_801F0296 = ((effect->AnimationFrame - 10) << 12) / 10;
    } else {
        effect->StartFrame = -1;
        return;
    }
    step = (effect->AnimationFrame << 12) / 20;
    angle = rsin(step / 4);
    scale = (effect->Scale * ((((angle * 3) << 12) >> 12) + 0x1000)) >> 12;
    D_801F02BC->scale.vz = scale;
    D_801F02BC->scale.vx = scale;
    D_801F02BC->scale.vy = effect->Scale;
    RotMatrixYXZ(&effect->u.velocity, &D_801F02BC->matrix);
    D_801F02BC->matrix.t[0] = effect->Pos.vx;
    D_801F02BC->matrix.t[1] = effect->Pos.vy;
    D_801F02BC->matrix.t[2] = effect->Pos.vz;
    ScaleMatrix(&D_801F02BC->matrix, &D_801F02BC->scale);
    CompMatrix(&D_801F0450, &D_801F02BC->matrix, &D_801F02BC->matrix);
    SetRotMatrix(&D_801F02BC->matrix);
    SetTransMatrix(&D_801F02BC->matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4((ModelRenderDesc*)&D_801F028C, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->u.stars.Angle = (u16)effect->u.stars.Angle + 0x80;
    }
}

void func_801B34AC(void) {
    Choco0Data* effect;
    s16 nextFrame;
    s16* frameSlot;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, 0);
    frameSlot = &D_801F02C8;
    *frameSlot = effect->AnimationFrame;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0x10) {
            effect->StartFrame = -1;
            return;
        }
        ApplyMatrixSV(&D_801F0430, &effect->u.velocity, D_801F02CC);
        effect->Pos.vx = (u16)effect->Pos.vx - (u16)D_801F02CC->vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)D_801F02CC->vy;
        effect->Pos.vz = (u16)effect->Pos.vz - (u16)D_801F02CC->vz;
        effect->u.velocity.vx = (effect->u.velocity.vx * 0xF) >> 4;
        effect->u.velocity.vy = (effect->u.velocity.vy * 0xF) >> 4;
        effect->u.velocity.vz = ((effect->u.velocity.vz * 0xF) >> 4) + 5;
    }
}

void func_801B35FC(void) {
    Choco0Data* effect;
    Choco0Data* child;
    MATRIX* view;
    s16* event;
    s32 frame;
    s32 i;

    view = &g_BattleWorldView.m;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(view, &D_801F0430, &D_801F0450);
    if (D_80062D98 != 0) {
        return;
    }
    frame = effect->AnimationFrame;
    if (frame < 4) {
        if (frame == 0) {
            BattleFixedPointRampUpdateInit(0x400, 4);
            D_800F5B70 = 0x80;
            D_800F5B71 = 0;
            D_800F5B72 = 0;
        }
    } else {
        frame -= 4;
        if (frame < 10) {
            if (frame == 0) {
                BattleEffectRegister(func_801B14E8);
                BattleAkaoCommand(0x22, 0x40, 0x1AC, 0x1AD, 0x1AE);
            }
        } else {
            frame -= 10;
            if (frame < 10) {
                if (frame == 0) {
                    event = BattleEventQueuePush(1);
                    event[2] = (u16)D_801F0430.t[0];
                    event[3] = (u16)D_801F0430.t[1];
                    event[4] = (u16)D_801F0430.t[2];
                    event[8] = D_801EFEC8.vy ^ 0x800;
                    BattleEffectRegister(func_801B1798);
                    BattleEffectRegister(func_801B1958);
                    BattleEffectRegister(func_801B2E1C);
                }
            } else {
                frame -= 10;
                if (frame < 20) {
                    // No callback runs during this interval.
                } else {
                    frame -= 20;
                    if (frame < 50) {
                        if (frame == 0) {
                            BattleAkaoCommand(0x22, 0x40, 0x1AF, 0x1B0, 0x1B1);
                        }
                        if (frame < 5) {
                            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B32A0)];
                            child->Pos.vx = 0;
                            child->Pos.vy = rand() % 1000 - 3500;
                            child->Pos.vz = 0;
                            child->u.velocity.vx = 0;
                            child->u.velocity.vy = rand() & 0xFFF;
                            child->u.velocity.vz = 0;
                            child->Scale = rand() % 128 + 0x180;
                        }
                    } else {
                        frame -= 50;
                        if (frame < 21) {
                            if (frame == 0) {
                                BattleAkaoCommand(0x22, 0x40, 0x1B2, 0x1B3, 0x1B4);
                            }
                        } else {
                            frame -= 21;
                            if (frame < 29) {
                                BattleComputeRelativeMatrix(view, &D_80153E30, &D_801F02E8->matrix);
                                SetRotMatrix(&D_801F02E8->matrix);
                                SetTransMatrix(&D_801F02E8->matrix);
                                RotTrans(&D_801F02E0, &D_801F02E8->position, &D_801F02E8->flag);
                                for (i = 0; i < 2; i++) {
                                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B34AC)];
                                    child->Pos.vx = D_801F02E8->position.vx;
                                    child->Pos.vy = D_801F02E8->position.vy;
                                    child->Pos.vz = D_801F02E8->position.vz;
                                    child->u.velocity.vx = D_801F02D0[i].vx + rand() % 10 - 5;
                                    child->u.velocity.vy = D_801F02D0[i].vy + rand() % 10 - 5;
                                    child->u.velocity.vz = D_801F02D0[i].vz + rand() % 10 - 5;
                                    child->Scale = rand() % 512 + 0x200;
                                }
                            } else {
                                frame -= 29;
                                if (frame < 18) {
                                    if (frame == 0) {
                                        BattleEffectRegister(func_801B301C);
                                    }
                                } else {
                                    frame -= 18;
                                    if (frame < 20) {
                                        if (frame == 0) {
                                            BattleEffectRegister(func_801B1E58);
                                            BattleAkaoCommand(0x22, 0x40, 0x1B5, 0x1B6, 0x1B7);
                                        }
                                    } else {
                                        frame -= 20;
                                        if (frame < 15) {
                                            if (frame == 0) {
                                                BattleEffectRegister(func_801B233C);
                                                BattleEventQueuePush(2);
                                            }
                                        } else {
                                            frame -= 15;
                                            if (frame < 15) {
                                                if (frame == 0) {
                                                    for (i = 0; i < 10; i++) {
                                                        if ((D_801F0480 >> i) & 1) {
                                                            func_800D5774(i);
                                                        }
                                                    }
                                                    BattleEffectRegister(func_801B24C4);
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
    effect->AnimationFrame++;
}

void func_801B3BB0(s32 targetMask, s32 callbackArg) {
    SVECTOR* center = (SVECTOR*)0x1F800000;

    BattleSetLoadTimToVram(D_801B3CF0, 0, 0, 0);
    D_801F0430.t[1] = 0;
    D_801F0430.t[0] = 0;
    D_801F0480 = targetMask;
    BattleEntityGetCenter(targetMask, center);
    if (center->vz < g_BattleModels[callbackArg].rootTrans.vz) {
        D_801F0430.t[2] = center->vz + 0x1388;
        D_801EFEC8.vy = 0x800;
    } else {
        D_801F0430.t[2] = center->vz - 0x1388;
    }
    RotMatrixYXZ(&D_801EFEC8, &D_801F0430);
    BattleEffectRegister(func_801B35FC);
    if (rand() & 0x100) {
        func_801B11BC(D_801EFED0, &D_801F0430, callbackArg);
    } else {
        func_801B11BC(D_801EFFB8, &D_801F0430, callbackArg);
    }
    D_800F8380 |= 8;
}
