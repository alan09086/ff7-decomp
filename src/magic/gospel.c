//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    SVECTOR inner[32];
    SVECTOR outer[32];
    VECTOR scale;
    MATRIX matrix;
    s32 depth;
    s32 interpolation;
    s32 flags;
} GospelRingGeometry;

typedef struct {
    POLY_G4 gradient;
    POLY_F4 fill;
    POLY_F4 edge[2];
} GospelRingPacket;

extern MATRIX D_801E07E0;
extern GospelRingGeometry* D_801E0800;
void BattleMatrixOrthonormalize(MATRIX* matrix);
void BattleAddDrawModePrim(u_long* orderingTable, s32 mode);

extern SVECTOR D_801E0620;
extern s16 D_801E0648[];
extern s16 D_801E06F8[];
void func_801B130C(void);
void func_801B3414(void);

typedef struct {
    /* 0x00 */ VECTOR scale;
    /* 0x10 */ MATRIX matrix;
} GospelTransform; // size:0x30

extern ModelRenderDesc D_801E08BC;
extern MATRIX D_801E08CC;
extern GospelTransform* D_801E08FC;
extern ModelRenderDesc D_801E08EC;

void DpqColor(CVECTOR* color, s32 depth, CVECTOR* out);
extern u8 D_801DDB88;
extern u16 D_801E0908;
extern CVECTOR D_801E090C;
extern u8 D_801E0910;
extern u8 D_801E0911;
extern u8 D_801E0912;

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
} GospelCameraPath; // size:0x2C

extern GospelCameraPath D_801E091C;
extern GospelCameraPath D_801E0948;
extern GospelCameraPath* D_801E0974;
extern GospelCameraPath* D_801E0978;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ char padA[0x2];
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ char pad12[0x2];
} GospelParticleData;
typedef void (*GospelParticleCallback)(GospelParticleData* particle);

extern GospelParticleData D_801E09C0[300];
extern GospelParticleCallback D_801E2130[300];
extern s16 D_801E09AC[2];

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
    /* 0x18 */ union {
        s32 unk18;
        s16 AngleStep;
    } extra;
    /* 0x1C */ s32 unk1C;
} Choco0Data; // size:0x20

typedef struct {
    /* 0x00 */ s16 TargetIndex;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0x14];
} TearsData; // size:0x20

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Rot;
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ char pad1A[6];
} BarrierData; // size:0x20

extern ModelRenderDesc D_801E0804;
extern MATRIX D_801E0814;
extern MATRIX* D_801E0834;

extern u16 D_801E07B4[2];
extern s32 D_801E07CC[3]; // the t of the MATRIX at 0x801E07B8; D_801E07D8 follows it
extern u8 D_801DDC50[4];
extern MATRIX* D_801E07D8;
extern MATRIX D_801E0988;
extern MATRIX D_801E0628;
extern u8* D_801E09A8;

extern EffectModel D_801DDCE4;
extern Choco0Data g_BattleEffectSlots[];

extern u8 D_800F5B70;
extern u8 D_800F5B71;
extern u8 D_800F5B72;
extern u8 D_800F8380;
extern MATRIX D_801E0600;
extern s32 D_801E0980;
extern s32 D_801E097C;
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
void func_801B2F00(void);

void func_801B3914(s32 targetMask, s32 callbackArg);
void func_801B01C8(void);
void func_801B31BC(void);

EffectModel* func_801B0048(s32 targetMask, s32 callbackArg) {
    func_801B3914(targetMask, callbackArg);
    return &D_801DDCE4;
}

MATRIX* func_801B0070(SVECTOR* pos, s16 scale, s32 distance) {
    VECTOR direction;
    s32 x;
    s32 y;
    s32 z;
    long flag;
    MATRIX* matrix;

    matrix = &D_801E0628;
    matrix->m[2][2] = scale;
    matrix->m[1][1] = scale;
    matrix->m[0][0] = scale;
    SetRotMatrix(&D_801E0988);
    SetTransMatrix(&D_801E0988);
    RotTrans(pos, (VECTOR*)matrix->t, &flag);
    if (distance != 0) {
        VectorNormal((VECTOR*)matrix->t, &direction);
        x = (distance * direction.vx) >> 12;
        y = (distance * direction.vy) >> 12;
        z = (distance * direction.vz) >> 12;
        matrix->t[0] = x + matrix->t[0];
        matrix->t[1] = y + matrix->t[1];
        matrix->t[2] = z + matrix->t[2];
    }
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    return matrix;
}

static s32 func_801B018C(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801E09AC[-word - 1];
    }
    return word;
}

void func_801B01C8(void) {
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
            D_801E091C.ActorIndex = -1;
            D_801E0948.ActorIndex = -1;
            D_801E091C.FramesLeft = 0;
            D_801E0948.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801E091C.FramesLeft == 0 || D_801E0948.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801E0974 = &D_801E091C;
                D_801E0978 = &D_801E0948;
            } else {
                D_801E0974 = &D_801E0948;
                D_801E0978 = &D_801E091C;
            }
            D_801E0974->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801E0974->Opcode) {
            case CAM_OP_SET_POS:
                D_801E0974->Pos.vx = *effect->u.camera.Script++;
                D_801E0974->Pos.vy = *effect->u.camera.Script++;
                D_801E0974->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801E0974->FramesLeft = func_801B018C(&effect->u.camera.Script);
                D_801E0974->Step.vx = (*effect->u.camera.Script++ - D_801E0974->Pos.vx) / D_801E0974->FramesLeft;
                D_801E0974->Step.vy = (*effect->u.camera.Script++ - D_801E0974->Pos.vy) / D_801E0974->FramesLeft;
                D_801E0974->Step.vz = (*effect->u.camera.Script++ - D_801E0974->Pos.vz) / D_801E0974->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801E0978->Pos.vx - D_801E0974->Pos.vx;
                delta->vy = D_801E0978->Pos.vy - D_801E0974->Pos.vy;
                delta->vz = D_801E0978->Pos.vz - D_801E0974->Pos.vz;
                D_801E0974->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801E0974->StartPos = D_801E0974->Pos;
                D_801E0974->FramesLeft = func_801B018C(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801E0974->Step.vx = (delta->vx - D_801E0974->Pos.vx) / D_801E0974->FramesLeft;
                D_801E0974->Step.vy = (delta->vy - D_801E0974->Pos.vy) / D_801E0974->FramesLeft;
                D_801E0974->Step.vz = (delta->vz - D_801E0974->Pos.vz) / D_801E0974->FramesLeft;
                if (D_801E0978->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801E0978->Pos.vx + D_801E0978->Step.vx * D_801E0978->FramesLeft;
                    otherEnd->vy = D_801E0978->Pos.vy + D_801E0978->Step.vy * D_801E0978->FramesLeft;
                    otherEnd->vz = D_801E0978->Pos.vz + D_801E0978->Step.vz * D_801E0978->FramesLeft;
                } else {
                    otherEnd->vx = D_801E0978->Pos.vx;
                    otherEnd->vy = D_801E0978->Pos.vy;
                    otherEnd->vz = D_801E0978->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801E0974->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801E0974->u.dolly.Distance) /
                    D_801E0974->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801E0974->FramesLeft = func_801B018C(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801E0974->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801E0974->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801E0974->Pos.vz;
                D_801E0974->StartPos.vx = ((delta->vx - D_801E0974->Step.vx * D_801E0974->FramesLeft) * 2) /
                                          (D_801E0974->FramesLeft * D_801E0974->FramesLeft);
                D_801E0974->StartPos.vy = ((delta->vy - D_801E0974->Step.vy * D_801E0974->FramesLeft) * 2) /
                                          (D_801E0974->FramesLeft * D_801E0974->FramesLeft);
                D_801E0974->StartPos.vz = ((delta->vz - D_801E0974->Step.vz * D_801E0974->FramesLeft) * 2) /
                                          (D_801E0974->FramesLeft * D_801E0974->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801E0974->FramesLeft = func_801B018C(&effect->u.camera.Script);
                D_801E0974->EaseIterations = *effect->u.camera.Script++;
                D_801E0974->u.ease.Progress = 0;
                D_801E0974->StartPos.vx = D_801E0974->Pos.vx;
                D_801E0974->StartPos.vy = D_801E0974->Pos.vy;
                D_801E0974->StartPos.vz = D_801E0974->Pos.vz;
                D_801E0974->u.ease.ProgressStep = 0x1000 / D_801E0974->FramesLeft;
                D_801E0974->Step.vx = *effect->u.camera.Script++ - D_801E0974->Pos.vx;
                D_801E0974->Step.vy = *effect->u.camera.Script++ - D_801E0974->Pos.vy;
                D_801E0974->Step.vz = *effect->u.camera.Script++ - D_801E0974->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801E0974->ActorIndex = *effect->u.camera.Script++;
                if (D_801E0974->ActorIndex == 0) {
                    D_801E0974->ActorIndex = effect->Scale;
                }
                D_801E0974->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801E0974->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 8:
                D_801E0974->FramesLeft = func_801B018C(&effect->u.camera.Script);
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801E0974 = &D_801E091C;
        D_801E0978 = &D_801E0948;
        for (i = 0; i < 2; i++) {
            switch (D_801E0974->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801E0974->Step.vx += D_801E0974->StartPos.vx;
                D_801E0974->Step.vy += D_801E0974->StartPos.vy;
                D_801E0974->Step.vz += D_801E0974->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801E0974->Pos.vx += D_801E0974->Step.vx;
                D_801E0974->Pos.vy += D_801E0974->Step.vy;
                D_801E0974->Pos.vz += D_801E0974->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801E0974->StartPos.vx += D_801E0974->Step.vx;
                D_801E0974->StartPos.vy += D_801E0974->Step.vy;
                D_801E0974->StartPos.vz += D_801E0974->Step.vz;
                D_801E0974->u.dolly.Distance += D_801E0974->u.dolly.DistanceStep;
                worldPos->vx = D_801E0978->Pos.vx - D_801E0974->StartPos.vx;
                worldPos->vy = D_801E0978->Pos.vy - D_801E0974->StartPos.vy;
                worldPos->vz = D_801E0978->Pos.vz - D_801E0974->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801E0974->Pos.vx = D_801E0978->Pos.vx - ((delta->vx * D_801E0974->u.dolly.Distance) >> 12);
                D_801E0974->Pos.vy = D_801E0978->Pos.vy - ((delta->vy * D_801E0974->u.dolly.Distance) >> 12);
                D_801E0974->Pos.vz = D_801E0978->Pos.vz - ((delta->vz * D_801E0974->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801E0974->u.ease.Progress += D_801E0974->u.ease.ProgressStep;
                for (j = 0; j < D_801E0974->EaseIterations; j++) {
                    t = rsin(t / 4);
                }
                D_801E0974->Pos.vx = D_801E0974->StartPos.vx + ((D_801E0974->Step.vx * t) >> 12);
                D_801E0974->Pos.vy = D_801E0974->StartPos.vy + ((D_801E0974->Step.vy * t) >> 12);
                D_801E0974->Pos.vz = D_801E0974->StartPos.vz + ((D_801E0974->Step.vz * t) >> 12);
                break;
            }
            D_801E0974->FramesLeft--;
            D_801E0974 = &D_801E0948;
            D_801E0978 = &D_801E091C;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801E091C.Opcode != 8) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801E091C.ActorIndex == -1) {
                RotTrans(&D_801E091C.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801E091C.Pos, worldPos);
                if (D_801E091C.PartIndex != -1) {
                    BattleGetPartPosition(D_801E091C.ActorIndex, D_801E091C.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801E091C.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801E091C.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801E091C.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801E0948.Opcode != 8) {
            if (D_801E0948.ActorIndex == -1) {
                RotTrans(&D_801E0948.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801E0948.Pos, worldPos);
                if (D_801E0948.PartIndex != -1) {
                    BattleGetPartPosition(D_801E0948.ActorIndex, D_801E0948.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801E0948.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801E0948.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801E0948.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801E091C.Opcode != 8) {
            g_BattleCameraPos = D_801E091C.Pos;
        }
        if (D_801E0948.Opcode != 8) {
            g_BattleCameraTarget = D_801E0948.Pos;
        }
    }
}

static void func_801B120C(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B01C8)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

static void func_801B1270(void) {
    s32 i;
    GospelParticleCallback* slot;

    for (i = 299, slot = &D_801E2130[299]; i >= 0; i--, slot--) {
        *slot = 0;
    }
}

static GospelParticleData* func_801B1294(GospelParticleCallback callback) {
    s32 i;
    GospelParticleData* particle;

    for (i = 0, particle = D_801E09C0; i < 300; i++) {
        if (!D_801E2130[i]) {
            D_801E2130[i] = callback;
            D_801E09C0[i].StartFrame = 0;
            D_801E09C0[i].AnimationFrame = 0;
            return particle;
        }
        particle++;
    }
    return NULL;
}

void func_801B130C(void) {
    s32 count;
    s32 i;
    Choco0Data* effect;

    count = 0;
    i = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (; i < 300; i++) {
        if (D_801E2130[i]) {
            D_801E2130[i](&D_801E09C0[i]);
            switch (D_801E09C0[i].StartFrame) {
            case -1:
                D_801E2130[i] = NULL;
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

void func_801B1404(void) {
    s32 unused[4]; // Unused space in the original stack frame.
    Choco0Data* effect;
    POLY_G3* poly;
    u8* buffer;
    s32 frame;
    s32 progress;
    s32 scale;
    s32 radius;
    s32 i;
    s32 angle;
    s32 nextAngle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 2) {
        progress = frame << 11;
        scale = effect->Scale * progress;
    } else {
        frame -= 2;
        if (frame >= 2) {
            effect->StartFrame = -1;
            return;
        }
        progress = (frame << 12) >> 1;
        scale = effect->Scale * (0x1000 - progress);
    }
    radius = scale >> 0xC;
    buffer = D_801E09A8;
    poly = (POLY_G3*)buffer;
    for (i = 0; i < 0x10; i++) {
        *(u32*)buffer = 0x06000000;
        PSYZ_TAG_WORD(buffer, 0x06000000);
        *(u32*)&poly->r0 = 0x32FFFFFF;
        *(u32*)&poly->r1 = 0;
        *(u32*)&poly->r2 = 0;
        angle = i << 8;
        poly->x0 = (u16)effect->Pos.vx;
        poly->y0 = (u16)effect->Pos.vy;
        poly->x1 = (s16)((u16)effect->Pos.vx + ((s32)(radius * rsin(angle)) >> 0xC));
        nextAngle = (i + 1) << 8;
        poly->y1 = (s16)((u16)effect->Pos.vy + ((s32)(radius * rcos(angle)) >> 0xC));
        poly->x2 = (s16)((u16)effect->Pos.vx + ((s32)(radius * rsin(nextAngle)) >> 0xC));
        poly->y2 = (s16)((u16)effect->Pos.vy + ((s32)(radius * rcos(nextAngle)) >> 0xC));
        buffer += sizeof(POLY_G3);
        AddPrim(&g_cDb->unk4080[1], poly++);
    }
    D_801E09A8 = (u8*)buffer;
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1404(void);
s32 rand(void);
extern s32 D_801E07A8;

void func_801B15D4(s32 arg1) {
    Choco0Data* slot;
    Choco0Data* effect;
    s32 rnd;
    s32 counter;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (D_801E07A8 >= 0x100) {
            do {
                slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B1404)];
                slot->Pos.vx = (rand() % 120) + 0xC8;
                slot->Pos.vy = (rand() % 60) - 0x1E;
                slot->Scale = (rand() % 100) + 0x64;
                D_801E07A8 -= 0x100;
            } while (D_801E07A8 >= 0x100);
        }
        rnd = rand();
        frame = (u16)effect->AnimationFrame + 1;
        counter = D_801E07A8 + 0x40;
        effect->AnimationFrame = frame;
        D_801E07A8 = counter + (rnd % 0xC0);
        if (frame >= 0x16) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B179C(GospelParticleData* effect) {
    s32* translation;
    u16* frame;

    translation = &D_801E07CC[0];
    *translation = (s16)effect->unk4;
    D_801E07CC[2] = (s16)effect->unk8;
    CompMatrix(&D_801E0988, (MATRIX*)((u8*)translation - 0x14), D_801E07D8);
    SetRotMatrix(D_801E07D8);
    SetTransMatrix(D_801E07D8);
    frame = D_801E07B4;
    *frame = effect->AnimationFrame;
    D_801E09A8 = func_800D4D90((SpriteRenderDesc*)((u8*)frame - 8), g_cDb->unk70, 0xC, D_801E09A8);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801DDC50[0]) {
            effect->StartFrame = -1;
        }
    }
}

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} GospelScratch; // size:0x14

typedef struct {
    /* 0x00 */ PRIM_TAG(tag);
    /* 0x04 */ u32 unk4;
    /* 0x08 */ char pad08[0x4];
    /* 0x0C */ u32 unkC;
    /* 0x10 */ char pad10[0x4];
} GospelPrim; // size:0x14

#ifndef PLATFORM_PSYZ // PSY-Z declares it in libgte.h
s32 RotTransPers3(void*, void*, void*, u8*, u8*, u8*, void*, void*);
#endif
extern GospelScratch* D_801E07DC;

void func_801B1890(GospelParticleData* particle) {
    GospelPrim* prim;
    GospelParticleData* spawned;

    D_801E07DC->unk0 = particle->unk4 + particle->unkC;
    D_801E07DC->unk2 = particle->unk6 + particle->unkE;
    D_801E07DC->unk4 = particle->unk8 + (u16)particle->unk10;
    if (D_801E07DC->unk2 > 0) {
        spawned = PS1_NULL_SLOT(func_801B1294(func_801B179C));
        spawned->unk4 = D_801E07DC->unk0;
        spawned->unk6 = 0;
        spawned->unk8 = D_801E07DC->unk4;
        particle->StartFrame = -1;
        return;
    }
    SetRotMatrix(&D_801E0988);
    SetTransMatrix(&D_801E0988);
    prim = (GospelPrim*)D_801E09A8;
    D_801E07DC->unk8 = RotTransPers3(&particle->unk4, D_801E07DC, D_801E07DC, (u8*)prim->pad08, (u8*)prim->pad10,
                                     (u8*)prim->pad10, &D_801E07DC->unkC, &D_801E07DC->unk10);
    if (!(D_801E07DC->unk10 & 0x60000)) {
        prim->tag = 0x04000000;
        PSYZ_TAG_WORD(prim, 0x04000000);
        prim->unk4 = 0x52202020;
        prim->unkC = 0x606060;
        AddPrim(&g_cDb->unk70[(s32)D_801E07DC->unk8 >> 2], prim);
        D_801E09A8 = (u8*)(prim + 1);
    }
    if (D_80062D98 == 0) {
        particle->unk4 = D_801E07DC->unk0;
        particle->unk6 = D_801E07DC->unk2;
        particle->unk8 = D_801E07DC->unk4;
    }
}

void func_801B1A48(void) {
    Choco0Data* effect;
    GospelParticleData* particle;
    s32 scaled;
    s32 shift;
    s32 count;
    s32 rnd;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 0x16) {
            shift = 0;
            frame = (frame << 12) / 22;
            scaled = frame << 12;
            count = scaled >> 0xC;
        } else {
            frame -= 0x16;
            if (frame < 0x12) {
                count = 0x1000;
                shift = 0;
            } else {
                frame -= 0x12;
                if (frame >= 0x14) {
                    effect->StartFrame = -1;
                    return;
                }
                shift = 1;
                frame = (frame << 12) / 20;
                scaled = (0x1000 - frame) << 12;
                count = scaled >> 0xC;
            }
        }
        count += (count * effect->AnimationFrame) & 0xFF;
        if (count >= 0x100) {
            do {
                count -= 0x100;
                particle = PS1_NULL_SLOT(func_801B1294(func_801B1890));
                particle->unk4 = (u16)(((rand() % 4000) - 0x7D0) >> shift);
                particle->unk6 = (rand() % 500) - 0x1388;
                rnd = rand();
                particle->unkE = 0x1F4;
                particle->unk10 = -0x32;
                particle->unkC = 0;
                particle->unk8 = (u16)(((rnd % 4000) - 0x7D0) >> shift);
            } while (count >= 0x100);
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1C6C(s32 color, s32 scale) {
    s32 i;
    POLY_F4* last;
    s32 angle;
    s32 next;
    s32 depth;
    s32 gradientColor;
    s32 fillColor;
    s32 backColor;
    s32 fillTag;
    u_long* front;
    u_long* orderingTable;
    GospelRingPacket* packet;

    CompMatrix(&D_801E0988, &D_801E07E0, &D_801E0800->matrix);
    BattleMatrixOrthonormalize(&D_801E0800->matrix);
    D_801E0800->scale.vx = D_801E0800->scale.vy = D_801E0800->scale.vz = scale;
    ScaleMatrix(&D_801E0800->matrix, &D_801E0800->scale);
    SetRotMatrix(&D_801E0800->matrix);
    SetTransMatrix(&D_801E0800->matrix);
    for (i = 0; i < 32; i++) {
        angle = i << 7;
        D_801E0800->inner[i].vx = (u32)(rcos(angle) * 25) >> 7;
        D_801E0800->inner[i].vy = 0;
        D_801E0800->inner[i].vz = (u32)(rsin(angle) * 25) >> 7;
        D_801E0800->outer[i].vx = (u32)(rcos(angle) * 125) >> 9;
        D_801E0800->outer[i].vy = 0;
        D_801E0800->outer[i].vz = (u32)(rsin(angle) * 125) >> 9;
    }
    front = &g_cDb->unk70[1];
    BattleAddDrawModePrim(front, 0x20);
    packet = (GospelRingPacket*)D_801E09A8;
    gradientColor = color | 0x3A000000;
    fillColor = color | 0x2A000000;
    for (i = 0; i < 16; i++) {
        depth = RotAverage4(
            &D_801E0800->outer[i], &D_801E0800->outer[i + 1], &D_801E0800->inner[i], &D_801E0800->inner[i + 1],
            (s32*)&packet->gradient.x0, (s32*)&packet->gradient.x1, (s32*)&packet->gradient.x2,
            (s32*)&packet->gradient.x3, &D_801E0800->interpolation, &D_801E0800->flags);
        D_801E0800->depth = depth;
        if (!(D_801E0800->flags & 0x60000)) {
            orderingTable = &g_cDb->unk70[depth >> 2];
            BattleAddDrawModePrim(orderingTable, 0x20);
            last = &packet->fill;
            packet->gradient.tag = 0x08000000;
            PSYZ_TAG_WORD(&packet->gradient, 0x08000000);
            *(s32*)&packet->gradient.r0 = *(s32*)&packet->gradient.r1 = gradientColor;
            *(s32*)&packet->gradient.r2 = *(s32*)&packet->gradient.r3 = 0;
            AddPrim(orderingTable, &packet->gradient);
            last->tag = 0x05000000;
            PSYZ_TAG_WORD(last, 0x05000000);
            *(s32*)&last->r0 = fillColor;
            last->y0 = last->y1 = 0;
            last->x0 = last->x2 = packet->gradient.x0;
            last->x1 = last->x3 = packet->gradient.x1;
            last->y2 = packet->gradient.y0;
            last->y3 = packet->gradient.y1;
            AddPrim(orderingTable, last);
            BattleAddDrawModePrim(orderingTable, 0x40);
            if (i == 0) {
                last = &packet->edge[0];
                last->tag = 0x05000000;
                PSYZ_TAG_WORD(last, 0x05000000);
                *(s32*)&last->r0 = fillColor;
                last->x1 = last->x3 = 320;
                last->y0 = last->y1 = 0;
                last->x0 = last->x2 = packet->gradient.x0;
                last->y2 = last->y3 = packet->gradient.y0;
                AddPrim(front, last);
                last++;
                last->tag = 0x05000000;
                PSYZ_TAG_WORD(last, 0x05000000);
                *(s32*)&last->r0 = fillColor;
                last->x1 = last->x3 = 320;
                last->x0 = packet->gradient.x0;
                last->x2 = packet->gradient.x2;
                last->y0 = last->y1 = packet->gradient.y0;
                last->y2 = last->y3 = packet->gradient.y2;
                AddPrim(front, last);
            } else if (i == 15) {
                last = &packet->edge[0];
                last->tag = 0x05000000;
                PSYZ_TAG_WORD(last, 0x05000000);
                *(s32*)&last->r0 = fillColor;
                last->x0 = last->x2 = 0;
                last->y0 = last->y1 = 0;
                last->x1 = last->x3 = packet->gradient.x1;
                last->y2 = last->y3 = packet->gradient.y1;
                AddPrim(front, last);
                last++;
                last->tag = 0x05000000;
                PSYZ_TAG_WORD(last, 0x05000000);
                *(s32*)&last->r0 = fillColor;
                last->x0 = last->x2 = 0;
                last->x1 = packet->gradient.x1;
                last->x3 = packet->gradient.x3;
                last->y0 = last->y1 = packet->gradient.y1;
                last->y2 = last->y3 = packet->gradient.y3;
                AddPrim(front, last);
            }
            packet = (GospelRingPacket*)(last + 1);
        }
    }
    i = 16;
    fillTag = 0x05000000;
    backColor = color | 0x2A000000;
    for (; i < 32; i++) {
        next = i + 1;
        D_801E0800->depth = RotAverage4(
            &D_801E0800->inner[i], &D_801E0800->inner[next % 32], &D_801E0800->outer[i], &D_801E0800->outer[next % 32],
            (s32*)&packet->gradient.x0, (s32*)&packet->gradient.x1, (s32*)&packet->gradient.x2,
            (s32*)&packet->gradient.x3, &D_801E0800->interpolation, &D_801E0800->flags);
        if (!(D_801E0800->flags & 0x60000)) {
            packet->gradient.tag = 0x08000000;
            PSYZ_TAG_WORD(&packet->gradient, 0x08000000);
            *(s32*)&packet->gradient.r0 = *(s32*)&packet->gradient.r1 = 0x3A000000;
            *(s32*)&packet->gradient.r2 = *(s32*)&packet->gradient.r3 = color;
            AddPrim(front, &packet->gradient);
            last = &packet->fill;
            last->tag = fillTag;
            PSYZ_TAG_WORD(last, fillTag);
            *(s32*)&last->r0 = backColor;
            last->y2 = last->y3 = 166;
            last->x0 = last->x2 = packet->gradient.x2;
            last->x1 = last->x3 = packet->gradient.x3;
            last->y0 = packet->gradient.y2;
            last->y1 = packet->gradient.y3;
            AddPrim(front, last);
            if (i == 16) {
                last = &packet->edge[0];
                last->tag = fillTag;
                PSYZ_TAG_WORD(last, fillTag);
                *(s32*)&last->r0 = backColor;
                last->x0 = last->x2 = 0;
                last->x1 = packet->gradient.x0;
                last->x3 = packet->gradient.x2;
                last->y0 = last->y1 = packet->gradient.y0;
                last->y2 = last->y3 = packet->gradient.y2;
                AddPrim(front, last);
                last++;
                last->tag = fillTag;
                PSYZ_TAG_WORD(last, fillTag);
                *(s32*)&last->r0 = backColor;
                last->x0 = last->x2 = 0;
                last->y2 = last->y3 = 166;
                last->x1 = last->x3 = packet->gradient.x2;
                last->y0 = last->y1 = packet->gradient.y2;
                AddPrim(front, last);
            } else if (i == 31) {
                last = &packet->edge[0];
                last->tag = fillTag;
                PSYZ_TAG_WORD(last, fillTag);
                *(s32*)&last->r0 = backColor;
                last->x1 = last->x3 = 320;
                last->x0 = packet->gradient.x1;
                last->x2 = packet->gradient.x3;
                last->y0 = last->y1 = packet->gradient.y1;
                last->y2 = last->y3 = packet->gradient.y3;
                AddPrim(front, last);
                last++;
                last->tag = fillTag;
                PSYZ_TAG_WORD(last, fillTag);
                *(s32*)&last->r0 = backColor;
                last->x1 = last->x3 = 320;
                last->y2 = last->y3 = 166;
                last->x0 = last->x2 = packet->gradient.x3;
                last->y0 = last->y1 = packet->gradient.y3;
                AddPrim(front, last);
            }
            packet = (GospelRingPacket*)(last + 1);
        }
    }
    BattleAddDrawModePrim(front, 0x40);
    D_801E09A8 = (u8*)packet;
}

void func_801B1C6C(s32 color, s32 scale);

void func_801B22E8(void) {
    Choco0Data* effect;
    s32 scale;
    s32 color;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0x19) {
        frame = (frame << 12) / 25;
        color = (frame * 0xFF) >> 12;
        color = color | (color << 8) | (color << 16);
        scale = 0xA00;
    } else {
        frame -= 0x19;
        if (frame < 0xA) {
            color = 0xFFFFFF;
            scale = 0xA00;
        } else {
            frame -= 0xA;
            if (frame < 0x1E) {
                color = 0xFFFFFF;
                frame = (frame << 12) / 30;
                scale = ((frame * 0x3E00) >> 12) + 0xA00;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    func_801B1C6C(color, scale);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B2418(void) {
    Choco0Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0x28) {
        D_801E0804.uvOffset = (u32)((frame << 0xC) / 40) >> 8;
    } else {
        effect->StartFrame = -1;
        return;
    }
    CompMatrix(&D_801E0988, &D_801E0814, D_801E0834);
    SetRotMatrix(D_801E0834);
    SetTransMatrix(D_801E0834);
    D_801E09A8 = func_800D29D4(&D_801E0804, (u32**)&g_cDb->unk70[0xFFF], 0, D_801E09A8);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern ModelRenderDesc D_801E0838;
extern MATRIX D_801E0848;
extern MATRIX* D_801E0868;

void func_801B252C(void) {
    Choco0Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&D_801E0988, &D_801E0848, D_801E0868);
    SetRotMatrix(D_801E0868);
    SetTransMatrix(D_801E0868);
    D_801E09A8 = func_800D29D4(&D_801E0838, (u32**)&g_cDb->unk70[0xFFF], 0, D_801E09A8);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x1E) {
            effect->StartFrame = -1;
            return;
        }
        RotMatrixY(-4, &D_801E0848);
    }
}

typedef struct {
    u8 bytes[8];
} Block;

extern Block D_801B0040;
extern Block D_801D3AE8[0x103];
extern ModelRenderDesc D_801E086C;
extern Block* D_801E087C[];
extern GospelTransform* D_801E08A4;

void func_801B2620(void) {
    Block initial = D_801B0040;
    Choco0Data* effect;
    Block* dst;
    Block* src;
    s32 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    dst = D_801D3AE8;
    src = D_801E087C[effect->StartFrame];
    for (i = 0; i < 0x103; i++) {
        *dst = *src;
        src++;
        dst++;
    }
    RotMatrixYXZ(&effect->u.velocity, &D_801E08A4->matrix);
    D_801E08A4->matrix.t[0] = (effect->Pos.vx * rsin(effect->u.velocity.vy)) >> 12;
    D_801E08A4->matrix.t[1] = effect->Pos.vy;
    D_801E08A4->matrix.t[2] = (effect->Pos.vx * rcos(effect->u.velocity.vy)) >> 12;
    D_801E08A4->scale.vz = 0x100;
    D_801E08A4->scale.vy = 0x100;
    D_801E08A4->scale.vx = 0x100;
    ScaleMatrix(&D_801E08A4->matrix, &D_801E08A4->scale);
    CompMatrix(&D_801E0988, &D_801E08A4->matrix, &D_801E08A4->matrix);
    SetRotMatrix(&D_801E08A4->matrix);
    SetTransMatrix(&D_801E08A4->matrix);
    D_801E09A8 = func_800D29D4(&D_801E086C, (u32**)g_cDb->unk70, 0xC, D_801E09A8);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x1E) {
            effect->StartFrame = -1;
            return;
        }
        effect->Pos.vy += effect->Pos.vz;
        effect->u.velocity.vy += effect->extra.unk18;
        effect->StartFrame = (effect->StartFrame + 1) % 10;
    }
}

extern ModelRenderDesc D_801E08A8;
extern GospelTransform* D_801E08B8;

void func_801B286C(void) {
    Choco0Data* effect;
    GospelTransform* transform;
    s16 frame;
    s32 subFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    transform = D_801E08B8;
    transform->scale.vz = 0x1000;
    transform->scale.vy = 0x1000;
    frame = effect->AnimationFrame;
    if (frame < 5) {
        transform->scale.vx = (s32)(((frame << 0xC) / 5) << 0xC) >> 0xC;
        D_801E08A8.color = 0;
    } else {
        subFrame = frame - 5;
        if (subFrame < 5) {
            transform->scale.vx = 0x1000;
            D_801E08A8.color = (subFrame << 0xC) / 5;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    RotMatrixYXZ(&effect->u.velocity, &D_801E08B8->matrix);
    D_801E08B8->matrix.t[0] = effect->Pos.vx;
    D_801E08B8->matrix.t[1] = effect->Pos.vy;
    D_801E08B8->matrix.t[2] = effect->Pos.vz;
    ScaleMatrix(&D_801E08B8->matrix, &D_801E08B8->scale);
    CompMatrix(&D_801E0988, &D_801E08B8->matrix, &D_801E08B8->matrix);
    SetRotMatrix(&D_801E08B8->matrix);
    SetTransMatrix(&D_801E08B8->matrix);
    SetFarColor(0, 0, 0);
    D_801E09A8 = func_800D29D4(&D_801E08A8, (u_long**)g_cDb->unk70, 0xC, D_801E09A8);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B286C(void);

void func_801B2A2C(void) {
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
            dust = &g_BattleEffectSlots[BattleEffectRegister(func_801B286C)];
            angle = rand() & 0xFFF;
            dust->Pos.vx = (s16)((u32)(rsin(angle) * 0x7D) >> 0xA);
            dust->Pos.vy = -0x2710;
            dust->Pos.vz = (s16)((u32)(rcos(angle) * 0x7D) >> 0xA);
            dust->u.velocity.vx = 0x200;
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

void func_801B2B38(void) {
    Choco0Data* effect;
    s16 frame;
    s32 progress;
    s32 subFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 10) {
        progress = (frame << 12) / 10;
        D_801E08CC.t[0] = effect->Pos.vx + ((effect->u.velocity.vx * progress) >> 12);
        D_801E08CC.t[1] = effect->Pos.vy + ((effect->u.velocity.vy * progress) >> 12);
        D_801E08CC.t[2] = effect->Pos.vz + ((effect->u.velocity.vz * progress) >> 12);
        D_801E08BC.color = 0;
    } else {
        subFrame = frame - 10;
        if (subFrame < 5) {
            D_801E08CC.t[0] = effect->Pos.vx + effect->u.velocity.vx;
            D_801E08CC.t[1] = effect->Pos.vy + effect->u.velocity.vy;
            D_801E08CC.t[2] = effect->Pos.vz + effect->u.velocity.vz;
            progress = (subFrame << 12) / 5;
            D_801E08BC.color = progress;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    D_801E08CC.m[0][0] = D_801E08CC.m[1][1] = D_801E08CC.m[2][2] = effect->Scale;
    SetRotMatrix(&D_801E08CC);
    SetTransMatrix(&D_801E08CC);
    SetFarColor(0, 0, 0);
    D_801E09A8 = func_800D29D4(&D_801E08BC, (u32**)&g_cDb->unk4080[1], 0, D_801E09A8);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B2D34(void) {
    Choco0Data* effect;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E08FC->scale.vy = D_801E08FC->scale.vz = 0x2000;
    frame = effect->AnimationFrame;
    if (frame < 5) {
        frame = (frame << 12) / 5;
        D_801E08FC->scale.vx = (frame * 0x3000) >> 12;
        D_801E08EC.color = 0;
    } else {
        frame -= 5;
        if (frame < 10) {
            D_801E08FC->scale.vx = 0x3000;
            frame = (frame << 12) / 10;
            D_801E08EC.color = frame;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    RotMatrixYXZ(&effect->u.velocity, &D_801E08FC->matrix);
    D_801E08FC->matrix.t[0] = (s32)effect->Pos.vx;
    D_801E08FC->matrix.t[1] = (s32)effect->Pos.vy;
    D_801E08FC->matrix.t[2] = (s32)effect->Pos.vz;
    ScaleMatrix(&D_801E08FC->matrix, &D_801E08FC->scale);
    CompMatrix(&D_801E0988, &D_801E08FC->matrix, &D_801E08FC->matrix);
    SetRotMatrix(&D_801E08FC->matrix);
    SetTransMatrix(&D_801E08FC->matrix);
    SetFarColor(0, 0, 0);
    D_801E09A8 = func_800D29D4(&D_801E08EC, (u32**)g_cDb->unk70, 0xC, D_801E09A8);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2F00(void) {
    Choco0Data* effect;
    Choco0Data* particle;
    s16 frame;
    s32 remaining;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        remaining = 0x100;
        remaining += (remaining * effect->AnimationFrame) & 0xFF;
        for (; remaining >= 0x100; remaining -= 0x100) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B2D34)];
            D_801E097C += (rand() & 0x7FF) + 0x400;
            angle = D_801E097C;
            particle->Pos.vx = (s16)((u32)(rsin(angle) * 0x7D) >> 0xA);
            particle->Pos.vy = -0x1D4C;
            particle->Pos.vz = (s16)((u32)(rcos(D_801E097C) * 0x7D) >> 0xA);
            particle->u.velocity.vx = 0xC0;
            particle->u.velocity.vz = 0;
            particle->u.velocity.vy = (s16)(u16)D_801E097C;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B3034(void) {
    Choco0Data* effect;
    u16* frameSlot;
    u16 animFrame;
    s32 depth;
    s32 colorIndex;
    s16 nextFrame;
    u8* frameCount;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameCount = &D_801DDB88;
    animFrame = (u16)effect->AnimationFrame;
    depth = (animFrame << 0xC) / *frameCount;
    frameSlot = &D_801E0908;
    *frameSlot = animFrame;
    colorIndex = effect->StartFrame * 4;
    SetFarColor(*(&D_801E0910 + colorIndex), *(&D_801E0911 + colorIndex), *(&D_801E0912 + colorIndex));
    DpqColor(&D_801E090C, depth, (CVECTOR*)(frameSlot - 2));
    ((SpriteRenderDesc*)((u8*)frameSlot - 8))->color.cd = 0x2E;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, -0x1F4);
    D_801E09A8 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)g_cDb->unk70, 0xC, D_801E09A8);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= *frameCount) {
            effect->StartFrame = -1;
            return;
        }
        effect->Pos.vy = (u16)effect->Pos.vy - 0x14;
    }
}

void func_801B31BC(void) {
    Choco0Data* spawn;
    Choco0Data* effect;
    s16 frame;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (i = 0; i < 1; i++) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B3034)];
            spawn->StartFrame = rand() % 3;
            spawn->Pos.vx = (s16)(effect->Pos.vx - 0x320) + rand() % 1600;
            spawn->Pos.vy = (s16)(effect->Pos.vy - 0x320) + rand() % 1600;
            spawn->Pos.vz = (s16)(effect->Pos.vz - 0x320) + rand() % 1600;
            spawn->Scale = rand() % 2048 + 0x1800;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0xF) {
            func_800D5774(effect->StartFrame);
            effect->StartFrame = -1;
        }
    }
}

static void func_801B3394(s32 target, s32 callbackArg) {
    TearsData* effect;

    effect = (TearsData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B31BC)];
    effect->TargetIndex = target;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
}

void func_801B3414(void) {
    Choco0Data* effect;
    Choco0Data* child;
    s32 frame;
    s32 i;
    s16 angle;
    s16 xStep;
    s16 yStep;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &D_801E0600, &D_801E0988);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 14) {
            if (frame == 0) {
                D_800F5B70 = 0;
                D_800F5B71 = 0;
                D_800F5B72 = 0;
                BattleFixedPointRampUpdateInit(0x800, 10);
                BattleEffectRegister(func_801B1A48);
                BattleAkaoCommand(0x20, 0x40, 0x242);
            }
        } else if ((frame -= 14) < 8) {
            // Wait for the first transition.
        } else if ((frame -= 8) < 8) {
            // Wait for the second transition.
        } else if ((frame -= 8) < 10) {
            // Wait for the model effect.
        } else if ((frame -= 10) < 25) {
            if (frame == 0) {
                BattleEffectRegister(func_801B22E8);
                BattleFixedPointRampUpdateInit(0, 25);
            }
        } else if ((frame -= 25) < 10) {
            if (frame == 0) {
                BattleEffectRegister(func_801B2418);
            }
        } else if ((frame -= 10) < 5) {
            // Wait for the first pulse.
        } else if ((frame -= 5) < 5) {
            // Wait for the second pulse.
        } else if ((frame -= 5) < 20) {
            // Wait before spawning the rotating models.
        } else if ((frame -= 20) < 10) {
            if (frame == 0) {
                BattleEffectRegister(func_801B252C);
                for (i = 0; i < 3; i++) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2620)];
                    child->StartFrame = rand() % 10;
                    angle = ((i << 12) / 3) + rand() % 341;
                    child->Pos.vx = rand() % 100 + 400;
                    child->Pos.vy = rand() % 1500 - 10000;
                    child->Pos.vz = rand() % 40 - 20;
                    child->u.velocity.vx = 0x200;
                    child->u.velocity.vy = angle;
                    child->u.velocity.vz = 0;
                    child->extra.AngleStep = rand() % 64 - 32;
                }
                BattleEffectRegister(func_801B2A2C);
                i = 0;
                yStep = 0;
                xStep = 0;
                for (; i < 5; i++) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2B38)];
                    child->Pos.vx = 0;
                    child->Pos.vy = -600;
                    child->Pos.vz = 0x1000;
                    child->u.velocity.vx = xStep;
                    child->u.velocity.vy = yStep;
                    child->u.velocity.vz = 0;
                    child->Scale = rand() % 768 + 256;
                    yStep += 240;
                    xStep += 200;
                }
            }
        } else if ((frame -= 10) < 20) {
            // Wait before the final animation.
        } else if ((frame -= 20) < 30) {
            if (frame == 0) {
                BattleEffectRegister(func_801B2F00);
                MagicAnimationRegister(D_801E0980, 0, 0, func_801B3394);
            }
        } else {
            D_800F8380 = 0;
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern s8 D_800FAFDC;
extern u8 D_801B3A84;

void func_801B38A8(void) {
    u8* source;
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    source = &D_801B3A84;
    if (effect->AnimationFrame == 0) {
        source += 0x8000;
    }
    D_801E09A8 = source;
    effect->AnimationFrame = (u16)effect->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 3) {
        effect->StartFrame = -1;
        D_800FAFDC = 0;
    }
}

void func_801B3914(s32 targetMask, s32 callbackArg) {
    SVECTOR center;
    s16* rotY;

    BattleSetLoadTimToVram((u_long*)&D_801B3A84, 0, 0, 0);
    BattleEffectRegister(func_801B38A8);
    D_801E0980 = targetMask;
    BattleEntityGetCenter(targetMask, &center);
    rotY = &D_801E0620.vy;
    *rotY = (u16)g_BattleModels[callbackArg].rootRot.vy + 0x800;
    RotMatrixYXZ(&D_801E0620, &D_801E0600);
    D_801E0600.t[0] = (s32)g_BattleModels[callbackArg].rootTrans.vx;
    D_801E0600.t[2] = (s32)g_BattleModels[callbackArg].rootTrans.vz;
    func_801B1270();
    BattleEffectRegister(func_801B130C);
    if (rand() & 0x100) {
        func_801B120C(D_801E0648, &D_801E0600, callbackArg);
    } else {
        func_801B120C(D_801E06F8, &D_801E0600, callbackArg);
    }
    BattleEffectRegister(func_801B3414);
    D_800FAFDC = 1;
    D_800F8380 |= 8;
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/gospel", D_801B0040);
