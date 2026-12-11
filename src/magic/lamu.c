//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ u8 Rotation[4];
    /* 0x18 */ u8 RotationStep[4];
    /* 0x1C */ s16 Scale;
    /* 0x1E */ s16 pad1E;
} LamuShardData; // size:0x20

extern ModelRenderDesc D_801E7CC8;

extern CVECTOR D_800F5B70;
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
void func_801B1A10(void);
void func_801B2050(void);

extern u_long D_801B3A9C[];
extern u8 D_800F8380;
extern SVECTOR D_801E7AD8;
extern SVECTOR D_801E827C[10];
extern s16 D_801E7AEC[];
extern s16 D_801E7BB0[];
void func_801B3214(void);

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
} LamuCameraPath;                // size:0x28

extern LamuCameraPath D_801E7DC0;
extern LamuCameraPath D_801E7DE8;
extern LamuCameraPath* D_801E7E10;
extern LamuCameraPath* D_801E7E14;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    char pad0C[0x10];
    s16 Scale;
    s16 unk1E;
} LamuSpriteData;
extern MATRIX D_801E7D94;
extern CVECTOR D_801E7D80;
extern s16 D_801E7D84;
extern SpriteRenderDesc D_801E7D88;
extern u8 D_801D42CC[];
extern SpriteRenderDesc D_801E7D34;
extern u8 D_801D4018;
void* func_801B13A0(SpriteRenderDesc* desc, u_long* ot, s32 otLen, void* prim);

extern u16 D_801E7CE0[2];
extern u8 D_801D3E80[];
extern void* D_80163C74;

extern SpriteAnim* D_801E7D40;
extern CVECTOR D_801E7D44;
extern u16 D_801E7D48[2];
extern SpriteAnim D_801D3F44;
extern SpriteAnim D_801D3FAC;
extern BattleSpriteDesc D_801E7D4C;
extern VECTOR D_801E7D70;

extern s16 D_801E82CC[2];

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
    /* 0x1C */ s16 unk1C;
    char pad1E[0x2];
} Choco0Data; // size:0x20

extern EffectModel D_801D6B50;
extern Choco0Data g_BattleEffectSlots[];

void func_801B38E8(s32 targetMask, s32 callbackArg);
void func_801B009C(void);

EffectModel* func_801B0038(s32 targetMask, s32 callbackArg) {
    func_801B38E8(targetMask, callbackArg);
    return &D_801D6B50;
}

static s32 func_801B0060(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801E82CC[-word - 1];
    }
    return word;
}

void func_801B009C(void) {
    Choco0Data* effect;
    SVECTOR* delta;
    SVECTOR* otherEnd;
    VECTOR* worldPos;
    s32 i;
    u16 command;
    s32 t;
    u8 unused[0x100]; // Reserved by the original camera interpreter.
    s32 flag;

    otherEnd = (SVECTOR*)0x1F800008;
    worldPos = (VECTOR*)0x1F800010;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    delta = (SVECTOR*)0x1F800000;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801E7DC0.ActorIndex = -1;
            D_801E7DE8.ActorIndex = -1;
            D_801E7DC0.FramesLeft = 0;
            D_801E7DE8.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801E7DC0.FramesLeft == 0 || D_801E7DE8.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801E7E10 = &D_801E7DC0;
                D_801E7E14 = &D_801E7DE8;
            } else {
                D_801E7E10 = &D_801E7DE8;
                D_801E7E14 = &D_801E7DC0;
            }
            D_801E7E10->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801E7E10->Opcode) {
            case CAM_OP_HOLD:
                D_801E7E10->FramesLeft = func_801B0060(&effect->u.camera.Script);
                break;
            case CAM_OP_SET_POS:
                D_801E7E10->Pos.vx = *effect->u.camera.Script++;
                D_801E7E10->Pos.vy = *effect->u.camera.Script++;
                D_801E7E10->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801E7E10->FramesLeft = func_801B0060(&effect->u.camera.Script);
                D_801E7E10->Step.vx = (*effect->u.camera.Script++ - D_801E7E10->Pos.vx) / D_801E7E10->FramesLeft;
                D_801E7E10->Step.vy = (*effect->u.camera.Script++ - D_801E7E10->Pos.vy) / D_801E7E10->FramesLeft;
                D_801E7E10->Step.vz = (*effect->u.camera.Script++ - D_801E7E10->Pos.vz) / D_801E7E10->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801E7E14->Pos.vx - D_801E7E10->Pos.vx;
                delta->vy = D_801E7E14->Pos.vy - D_801E7E10->Pos.vy;
                delta->vz = D_801E7E14->Pos.vz - D_801E7E10->Pos.vz;
                D_801E7E10->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801E7E10->StartPos = D_801E7E10->Pos;
                D_801E7E10->FramesLeft = func_801B0060(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801E7E10->Step.vx = (delta->vx - D_801E7E10->Pos.vx) / D_801E7E10->FramesLeft;
                D_801E7E10->Step.vy = (delta->vy - D_801E7E10->Pos.vy) / D_801E7E10->FramesLeft;
                D_801E7E10->Step.vz = (delta->vz - D_801E7E10->Pos.vz) / D_801E7E10->FramesLeft;
                if (D_801E7E14->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801E7E14->Pos.vx + D_801E7E14->Step.vx * D_801E7E14->FramesLeft;
                    otherEnd->vy = D_801E7E14->Pos.vy + D_801E7E14->Step.vy * D_801E7E14->FramesLeft;
                    otherEnd->vz = D_801E7E14->Pos.vz + D_801E7E14->Step.vz * D_801E7E14->FramesLeft;
                } else {
                    otherEnd->vx = D_801E7E14->Pos.vx;
                    otherEnd->vy = D_801E7E14->Pos.vy;
                    otherEnd->vz = D_801E7E14->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801E7E10->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801E7E10->u.dolly.Distance) /
                    D_801E7E10->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801E7E10->FramesLeft = func_801B0060(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801E7E10->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801E7E10->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801E7E10->Pos.vz;
                D_801E7E10->StartPos.vx = ((delta->vx - D_801E7E10->Step.vx * D_801E7E10->FramesLeft) * 2) /
                                          (D_801E7E10->FramesLeft * D_801E7E10->FramesLeft);
                D_801E7E10->StartPos.vy = ((delta->vy - D_801E7E10->Step.vy * D_801E7E10->FramesLeft) * 2) /
                                          (D_801E7E10->FramesLeft * D_801E7E10->FramesLeft);
                D_801E7E10->StartPos.vz = ((delta->vz - D_801E7E10->Step.vz * D_801E7E10->FramesLeft) * 2) /
                                          (D_801E7E10->FramesLeft * D_801E7E10->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801E7E10->FramesLeft = func_801B0060(&effect->u.camera.Script);
                D_801E7E10->u.ease.Progress = 0;
                D_801E7E10->StartPos.vx = D_801E7E10->Pos.vx;
                D_801E7E10->StartPos.vy = D_801E7E10->Pos.vy;
                D_801E7E10->StartPos.vz = D_801E7E10->Pos.vz;
                D_801E7E10->u.ease.ProgressStep = 0x1000 / D_801E7E10->FramesLeft;
                D_801E7E10->Step.vx = *effect->u.camera.Script++ - D_801E7E10->Pos.vx;
                D_801E7E10->Step.vy = *effect->u.camera.Script++ - D_801E7E10->Pos.vy;
                D_801E7E10->Step.vz = *effect->u.camera.Script++ - D_801E7E10->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801E7E10->ActorIndex = *effect->u.camera.Script++;
                if (D_801E7E10->ActorIndex == 0) {
                    D_801E7E10->ActorIndex = effect->Scale;
                }
                D_801E7E10->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801E7E10->ActorIndex = -1;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801E7E10 = &D_801E7DC0;
        D_801E7E14 = &D_801E7DE8;
        for (i = 0; i < 2; i++) {
            switch (D_801E7E10->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801E7E10->Step.vx += D_801E7E10->StartPos.vx;
                D_801E7E10->Step.vy += D_801E7E10->StartPos.vy;
                D_801E7E10->Step.vz += D_801E7E10->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801E7E10->Pos.vx += D_801E7E10->Step.vx;
                D_801E7E10->Pos.vy += D_801E7E10->Step.vy;
                D_801E7E10->Pos.vz += D_801E7E10->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801E7E10->StartPos.vx += D_801E7E10->Step.vx;
                D_801E7E10->StartPos.vy += D_801E7E10->Step.vy;
                D_801E7E10->StartPos.vz += D_801E7E10->Step.vz;
                D_801E7E10->u.dolly.Distance += D_801E7E10->u.dolly.DistanceStep;
                worldPos->vx = D_801E7E14->Pos.vx - D_801E7E10->StartPos.vx;
                worldPos->vy = D_801E7E14->Pos.vy - D_801E7E10->StartPos.vy;
                worldPos->vz = D_801E7E14->Pos.vz - D_801E7E10->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801E7E10->Pos.vx = D_801E7E14->Pos.vx - ((delta->vx * D_801E7E10->u.dolly.Distance) >> 12);
                D_801E7E10->Pos.vy = D_801E7E14->Pos.vy - ((delta->vy * D_801E7E10->u.dolly.Distance) >> 12);
                D_801E7E10->Pos.vz = D_801E7E14->Pos.vz - ((delta->vz * D_801E7E10->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801E7E10->u.ease.Progress += D_801E7E10->u.ease.ProgressStep;
                t = rsin(rsin(t / 4) / 4);
                D_801E7E10->Pos.vx = D_801E7E10->StartPos.vx + ((D_801E7E10->Step.vx * t) >> 12);
                D_801E7E10->Pos.vy = D_801E7E10->StartPos.vy + ((D_801E7E10->Step.vy * t) >> 12);
                D_801E7E10->Pos.vz = D_801E7E10->StartPos.vz + ((D_801E7E10->Step.vz * t) >> 12);
                break;
            }
            D_801E7E10->FramesLeft--;
            D_801E7E10 = &D_801E7DE8;
            D_801E7E14 = &D_801E7DC0;
        }
        if (effect->u.camera.SceneMatrix) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801E7DC0.ActorIndex == -1) {
                RotTrans(&D_801E7DC0.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801E7DC0.Pos, worldPos);
                if (D_801E7DC0.PartIndex != -1) {
                    BattleGetPartPosition(D_801E7DC0.ActorIndex, D_801E7DC0.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801E7DC0.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801E7DC0.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801E7DC0.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
            if (D_801E7DE8.ActorIndex == -1) {
                RotTrans(&D_801E7DE8.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801E7DE8.Pos, worldPos);
                if (D_801E7DE8.PartIndex != -1) {
                    BattleGetPartPosition(D_801E7DE8.ActorIndex, D_801E7DE8.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801E7DE8.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801E7DE8.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801E7DE8.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        } else {
            g_BattleCameraPos = D_801E7DC0.Pos;
            g_BattleCameraTarget = D_801E7DE8.Pos;
        }
    }
}

static void func_801B102C(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B009C)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

void* func_801B1090(SpriteRenderDesc* desc, u_long** ot, int otLen, void* prim) {
    s32 interp;
    s32 flag;
    SVECTOR* corners;
    SpriteQuad* quad;
    POLY_FT4* packet;
    s32 i;
    s32 count;
    s32 width;
    s32 height;
    s16 quadWidth;
    s16 quadHeight;
    s32 depth;
    s32 rightU;
    s32 bottomV;

    corners = (SVECTOR*)0x1F800300;
    packet = prim;
    quad = (SpriteQuad*)desc->frames->frames;
    for (i = 0; i < desc->frameIndex; i++) {
        quad = (SpriteQuad*)((u8*)quad + (((SpriteFrame*)quad)->quadCount * sizeof(SpriteQuad) + 4));
    }
    count = ((SpriteFrame*)quad)->quadCount;
    quad = (SpriteQuad*)((u8*)quad + 4);
    for (i = 0; i < count; quad++, i++) {
        quadWidth = quad->w;
        quadHeight = quad->h;
        corners[0].vx = corners[2].vx = (u16)quad->x << 3;
        width = quadWidth;
        corners[1].vx = corners[3].vx = (quadWidth + (u16)quad->x) << 3;
        height = quadHeight;
        corners[0].vy = corners[1].vy = (u16)quad->y << 3;
        corners[2].vy = corners[3].vy = (quadHeight + (u16)quad->y) << 3;
        corners[0].vz = corners[1].vz = corners[2].vz = corners[3].vz = 0;
        depth = RotAverage4(&corners[0], &corners[1], &corners[2], &corners[3], (long*)&packet->x0, (long*)&packet->x1,
                            (long*)&packet->x2, (long*)&packet->x3, &interp, &flag);
        if (!(flag & 0x60000)) {
            packet->tag = 0x09000000;
            PSYZ_TAG_WORD(packet, 0x09000000);
            *(u32*)&packet->r0 = *(u32*)&desc->color;
            packet->clut = quad->clut;
            packet->tpage = quad->tpage;
            flag = (s16)quad->flags;
            if (flag & 0x200) {
                width = *(u16*)&quad->w >> 8;
                height = *(u16*)&quad->h >> 8;
            }
            if (flag & 1) {
                packet->u0 = packet->u2 = width + (u8)quad->u - 1;
                packet->u1 = packet->u3 = (u8)quad->u;
            } else {
                packet->u0 = packet->u2 = (u8)quad->u;
                rightU = width;
                rightU += (u8)quad->u;
                packet->u1 = packet->u3 = rightU;
            }
            if (flag & 2) {
                packet->v0 = packet->v1 = height + (u8)quad->v - 1;
                packet->v2 = packet->v3 = (u8)quad->v;
            } else {
                packet->v0 = packet->v1 = (u8)quad->v;
                bottomV = height;
                bottomV += (u8)quad->v;
                packet->v2 = packet->v3 = bottomV;
            }
            addPrim(&g_cDb->unk70[depth >> (14 - otLen)], packet);
            packet++;
        }
    }
    return packet;
}

void* func_801B13A0(SpriteRenderDesc* desc, u_long* ot, s32 otLen, void* prim) {
    s32 interp;
    s32 flag;
    SVECTOR* corners;
    SpriteQuad* quad;
    POLY_FT4* packet;
    s32 i;
    s32 count;
    s32 width;
    s32 height;
    s16 quadWidth;
    s16 quadHeight;
    s32 depth;
    s32 rightU;
    s32 bottomV;

    corners = (SVECTOR*)0x1F800300;
    packet = prim;
    quad = (SpriteQuad*)desc->frames->frames;
    for (i = 0; i < desc->frameIndex; i++) {
        quad = (SpriteQuad*)((u8*)quad + (((SpriteFrame*)quad)->quadCount * sizeof(SpriteQuad) + 4));
    }
    count = ((SpriteFrame*)quad)->quadCount;
    quad = (SpriteQuad*)((u8*)quad + 4);
    for (i = 0; i < count; quad++, i++) {
        quadWidth = quad->w;
        quadHeight = quad->h;
        corners[0].vx = corners[2].vx = (u16)quad->x << 5;
        width = quadWidth;
        corners[1].vx = corners[3].vx = (quadWidth + (u16)quad->x) << 5;
        height = quadHeight;
        corners[0].vy = corners[1].vy = (u16)quad->y << 5;
        corners[2].vy = corners[3].vy = (quadHeight + (u16)quad->y) << 5;
        corners[0].vz = corners[1].vz = corners[2].vz = corners[3].vz = 0;
        depth = RotAverage4(&corners[0], &corners[1], &corners[2], &corners[3], (long*)&packet->x0, (long*)&packet->x1,
                            (long*)&packet->x2, (long*)&packet->x3, &interp, &flag);
        if (!(flag & 0x60000)) {
            packet->tag = 0x09000000;
            PSYZ_TAG_WORD(packet, 0x09000000);
            *(u32*)&packet->r0 = *(u32*)&desc->color;
            packet->clut = quad->clut;
            packet->tpage = quad->tpage;
            flag = (s16)quad->flags;
            if (flag & 0x200) {
                width = *(u16*)&quad->w >> 8;
                height = *(u16*)&quad->h >> 8;
            }
            if (flag & 1) {
                packet->u0 = packet->u2 = width + (u8)quad->u - 1;
                packet->u1 = packet->u3 = (u8)quad->u;
            } else {
                packet->u0 = packet->u2 = (u8)quad->u;
                rightU = width;
                rightU += (u8)quad->u;
                packet->u1 = packet->u3 = rightU;
            }
            if (flag & 2) {
                packet->v0 = packet->v1 = height + (u8)quad->v - 1;
                packet->v2 = packet->v3 = (u8)quad->v;
            } else {
                packet->v0 = packet->v1 = (u8)quad->v;
                bottomV = height;
                bottomV += (u8)quad->v;
                packet->v2 = packet->v3 = bottomV;
            }
            addPrim(&g_cDb->unk70[depth >> (14 - otLen)], packet);
            packet++;
        }
    }
    return packet;
}

void func_801B16B0(void) {
    Choco0Data* effect;
    u16* camera;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if ((u16)effect->AnimationFrame & 1) {
        camera = (u16*)&g_BattleCameraPos.vx;
        *camera += (u16)effect->StartFrame;
        camera = (u16*)&g_BattleCameraTarget.vx;
        *camera += (u16)effect->StartFrame;
    } else {
        camera = (u16*)&g_BattleCameraPos.vx;
        *camera -= (u16)effect->StartFrame;
        camera = (u16*)&g_BattleCameraTarget.vx;
        *camera -= (u16)effect->StartFrame;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B16B0(void);
extern Choco0Data* D_801E7C98;

void func_801B1774(s32 startFrame) {
    if (startFrame != 0) {
        if (D_801E7C98 == NULL) {
            D_801E7C98 = &g_BattleEffectSlots[BattleEffectRegister(func_801B16B0)];
        }
        D_801E7C98->StartFrame = startFrame;
        return;
    }
    if (D_801E7C98 != NULL) {
        D_801E7C98->StartFrame = -1;
    }
}

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ s16 unk04;
} LamuSource;

extern LamuSource* D_801E7AE0;
extern s8 D_801E7CA0;

void func_801B1800(void) {
    Choco0Data* effect;
    s8* frameSlot;
    s16 frame;
    s32 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->Pos.vy = D_801E7AE0->unk02;
    frameSlot = &D_801E7CA0;
    animFrame = effect->AnimationFrame;
    *frameSlot = animFrame << 5;
    BattleSetBillboardMatrix(&effect->Pos, 0x4000, -0x80);
    D_80163C74 = BattleEffectSpriteAdd((BattleSpriteDesc*)(frameSlot - 4), (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 8) {
            effect->StartFrame = -1;
        }
    }
}

void BattleMatrixOrthonormalize(MATRIX* matrix);
void* func_801B1090(SpriteRenderDesc* desc, u_long** ot, int otLen, void* prim);
extern s16 D_801E7CB4;
extern VECTOR D_801E7CB8;
extern MATRIX D_801E8258;

void func_801B18D4(void) {
    Choco0Data* effect;
    s16* frameSlot;
    SpriteRenderDesc* desc;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&effect->u.velocity, (MATRIX*)0x1F800000);
    ((MATRIX*)0x1F800000)->t[0] = D_801E7AE0->unk00;
    ((MATRIX*)0x1F800000)->t[1] = (s16)D_801E7AE0->unk02;
    ((MATRIX*)0x1F800000)->t[2] = D_801E7AE0->unk04;
    CompMatrix(&D_801E8258, (MATRIX*)0x1F800000, (MATRIX*)0x1F800000);
    CompMatrix(&g_BattleWorldView.m, (MATRIX*)0x1F800000, (MATRIX*)0x1F800000);
    BattleMatrixOrthonormalize((MATRIX*)0x1F800000);
    ScaleMatrix((MATRIX*)0x1F800000, &D_801E7CB8);
    SetRotMatrix((MATRIX*)0x1F800000);
    SetTransMatrix((MATRIX*)0x1F800000);
    frameSlot = &D_801E7CB4;
    *frameSlot = 3 - ((u16)effect->AnimationFrame & 3);
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    D_80163C74 = func_801B1090(desc, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame - 1;
        effect->AnimationFrame = frame;
        if ((frame << 16) == 0) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1A10(void) {
    s32 flag;
    Choco0Data* particle;
    Choco0Data* cursorEffect;
    s16 offsetX;
    s16 nextFrame;
    VECTOR* screenPos;
    void (*update)(void);

    cursorEffect = &g_BattleEffectSlots[g_BattleEffectCursor];
    update = func_801B18D4;
    screenPos = (VECTOR*)0x1F800008;
    if (D_80062D98 == 0) {
        particle = &g_BattleEffectSlots[BattleEffectRegister(update)];
        particle->Pos.vz = 0;
        particle->Pos.vy = 0;
        particle->Pos.vx = 0;
        particle->u.velocity.vx = (rand() & 0x3FF) - 0x200;
        particle->u.velocity.vy = 0;
        particle->u.velocity.vz = (rand() & 0x3FF) - 0x200;
        particle->AnimationFrame = 3;
        if (!((u16)cursorEffect->AnimationFrame & 3)) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B1800)];
            offsetX = ((u16)D_801E7AE0->unk00 + (rand() % 100)) - 0x32;
            ((SVECTOR*)0x1F800000)->vx = offsetX;
            ((SVECTOR*)0x1F800000)->vy = D_801E7AE0->unk02;
            ((SVECTOR*)0x1F800000)->vz = ((u16)D_801E7AE0->unk04 + (rand() % 100)) - 0x32;
            SetRotMatrix(&D_801E8258);
            SetTransMatrix(&D_801E8258);
            RotTrans((SVECTOR*)0x1F800000, screenPos, &flag);
            particle->Pos.vx = screenPos->vx;
            particle->Pos.vy = screenPos->vy;
            particle->Pos.vz = screenPos->vz;
        }
        nextFrame = (u16)cursorEffect->AnimationFrame + 1;
        cursorEffect->AnimationFrame = nextFrame;
        if (nextFrame >= 0x9D) {
            cursorEffect->StartFrame = -1;
        }
    }
}

void func_801B1C24(void) {
    Choco0Data* effect;
    LamuShardData* shard;
    MATRIX* matrix;
    SVECTOR* rotation;
    VECTOR* scale;
    s16 frame;
    s32 frameIndex;
    s16 size;

    rotation = (SVECTOR*)0x1F800020;
    scale = (VECTOR*)0x1F800028;
    matrix = (MATRIX*)0x1F800000;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 8) {
        D_801E7CC8.flags = 0x80;
        D_801E7CC8.color = 0;
    } else {
        frameIndex = frame - 8;
        if (frameIndex < 4) {
            D_801E7CC8.flags = 0x88;
            D_801E7CC8.color = frameIndex << 10;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }

    shard = (LamuShardData*)effect;
    rotation->vx = (s16)(shard->Rotation[0] * 0x10);
    rotation->vy = (s16)(shard->Rotation[1] * 0x10);
    rotation->vz = (s16)(shard->Rotation[2] * 0x10);
    RotMatrixYXZ(rotation, matrix);
    size = shard->Scale;
    scale->vz = size;
    scale->vy = size;
    scale->vx = size;
    ScaleMatrix(matrix, scale);
    matrix->t[0] = effect->Pos.vx;
    matrix->t[1] = effect->Pos.vy;
    matrix->t[2] = effect->Pos.vz;
    CompMatrix(&D_801E8258, matrix, matrix);
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_80163C74 = func_800D29D4(&D_801E7CC8, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        effect->Pos.vx += effect->u.velocity.vx;
        effect->Pos.vy += effect->u.velocity.vy;
        effect->Pos.vz += effect->u.velocity.vz;
        shard->Rotation[0] += shard->RotationStep[0];
        shard->Rotation[1] += shard->RotationStep[1];
        shard->Rotation[2] += shard->RotationStep[2];
    }
}

static void func_801B1E2C(void) {
    LamuSpriteData* effect;
    SpriteRenderDesc* desc;
    effect = (LamuSpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, -1000);
    D_801E7CE0[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801E7CE0 - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D3E80[0]) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1EEC(SVECTOR* arg0, SVECTOR* arg1, SVECTOR* arg2, s32 arg3) {
    s32 i;

    i = 0;
    do {
        arg2->vx = (arg1->vx - arg0->vx) / arg3;
        arg2->vy = (arg1->vy - arg0->vy) / arg3;
        arg2->vz = (arg1->vz - arg0->vz) / arg3;
        arg0++;
        arg1++;
        arg2++;
        i++;
    } while (i < 0x88);
}

void func_801B1FF0(u16* dst, u16* delta) {
    s32 i;

    for (i = 0; i < 0x88; i++) {
        dst[0] += delta[0];
        dst[1] += delta[1];
        dst[2] += delta[2];
        dst += 4;
        delta += 4;
    }
}

extern MATRIX D_801E7CF4;
extern ModelRenderDesc D_801E7CE4;
extern s16 D_801E7D24[8];
extern SVECTOR D_801D4530[136];
extern SVECTOR D_801E7E18[136];
extern SVECTOR* D_801E7D14[4];

void func_801B2050(void) {
    long flag;
    SVECTOR* offset = (SVECTOR*)0x1F800020;
    VECTOR* transformed = (VECTOR*)0x1F800028;
    Choco0Data* effect;
    SVECTOR* vertex;
    LamuShardData* particle;
    s32 i;
    s32 speed;
    s32 random;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&D_801E8258, &D_801E7CF4, (MATRIX*)0x1F800000);
    CompMatrix(&g_BattleWorldView.m, (MATRIX*)0x1F800000, (MATRIX*)0x1F800000);
    SetRotMatrix((MATRIX*)0x1F800000);
    SetTransMatrix((MATRIX*)0x1F800000);
    D_80163C74 = func_800D29D4(&D_801E7CE4, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            do {
                if (effect->StartFrame == 8) {
                    effect->StartFrame = -1;
                    return;
                }
                effect->AnimationFrame = D_801E7D24[effect->StartFrame];
                if (effect->AnimationFrame != 0 && !(effect->StartFrame & 1)) {
                    func_801B1EEC(
                        D_801D4530, D_801E7D14[effect->StartFrame >> 1], D_801E7E18, D_801E7D24[effect->StartFrame]);
                }
                effect->StartFrame++;
            } while (effect->AnimationFrame == 0);
        }
        if (effect->StartFrame & 1) {
            func_801B1FF0((u16*)D_801D4530, (u16*)D_801E7E18);
        }
        effect->AnimationFrame--;
        if (effect->StartFrame < 8) {
            for (i = 0; i < 3; i++) {
                vertex = &D_801D4530[rand() % 136];
                particle = (LamuShardData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1C24)];
                particle->Pos.vx = vertex->vx;
                particle->Pos.vy = vertex->vy;
                particle->Pos.vz = vertex->vz;
                speed = rand() % 256;
                particle->Velocity.vx = (vertex->vx * speed) >> 12;
                particle->Velocity.vy = -(rand() % 100 + 200);
                particle->Velocity.vz = (vertex->vz * speed) >> 12;
                particle->RotationStep[0] = (rand() & 15) - 8;
                particle->RotationStep[1] = (rand() & 15) - 8;
                particle->RotationStep[2] = (rand() & 15) - 8;
                particle->Scale = rand() % 0x1000 + 0x1000;
            }
            SetRotMatrix(&D_801E8258);
            SetTransMatrix(&D_801E8258);
            for (i = 0; i < 3; i++) {
                particle = (LamuShardData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1E2C)];
                speed = rand() & 0xFFF;
                offset->vx = (u32)(rsin(speed) * 625) >> 10;
                offset->vy = 0;
                offset->vz = (rcos(speed) * 2500) >> 12;
                RotTrans(offset, transformed, &flag);
                particle->Pos.vx = transformed->vx;
                particle->Pos.vy = transformed->vy;
                particle->Pos.vz = transformed->vz;
                particle->Scale = rand() % 0x3000 + 0x1000;
            }
        }
    }
}

void func_801B24A8(s32 blend) {
    long interpolation;
    long flag;
    SVECTOR* vertex;
    s32* center;
    s32* point;
    s32 angle;
    s32 i;
    POLY_G3* prim;

    vertex = (SVECTOR*)0x1F800000;
    center = (s32*)0x1F800008;
    point = (s32*)0x1F80000C;
    angle = 0;
    vertex->vx = 0;
    vertex->vy = 0;
    vertex->vz = 0;
    RotTransPers(vertex, center, &interpolation, &flag);
    vertex->vy = 0x640;
    RotTransPers(vertex, point, &interpolation, &flag);
    prim = D_80163C74;
    for (i = 0; i < 16; i++) {
        angle += 0x100;
        prim->tag = 0x06000000;
        PSYZ_TAG_WORD(prim, 0x06000000);
        *(s32*)&prim->r0 = blend;
        *(s32*)&prim->r2 = 0;
        *(s32*)&prim->r1 = 0;
        *(s32*)&prim->x0 = *center;
        *(s32*)&prim->x1 = *point;
        vertex->vx = (u32)(rsin(angle) * 25) >> 6;
        vertex->vy = (rcos(angle) * 0x640) >> 12;
        RotTransPers(vertex, point, &interpolation, &flag);
        *(s32*)&prim->x2 = *point;
        AddPrim(&g_cDb->unk4080[1], prim);
        prim++;
    }
    D_80163C74 = prim;
}

void func_801B2640(void) {
    Choco0Data* effect;
    s16 scale;
    u16* frameIndex;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 5) {
        scale = (effect->AnimationFrame << 11) / 5;
    } else {
        effect->StartFrame = -1;
        return;
    }
    BattleSetBillboardMatrix(&effect->Pos, scale, 0);
    frameIndex = &D_801E7D34.frameIndex;
    *frameIndex = effect->AnimationFrame % D_801D4018;
    D_80163C74 = func_801B13A0((SpriteRenderDesc*)(frameIndex - 4), &g_cDb->unk4080[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B24A8(s32 blend);

void func_801B275C(void) {
    Choco0Data* effect;
    s32 frame;
    s16 scale;
    s32 blend;
    s32 green;
    s32 red;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0xA) {
        blend = 0x3200FFFF;
        scale = (frame << 0xB) / 5;
    } else if ((frame -= 0xA) < 5) {
        scale = 0x2000;
        blend = ((frame * -0xFF) / 5) + 0xFF;
        green = blend << 8;
        red = blend | 0x32000000;
        blend = green | red;
    } else {
        effect->StartFrame = -1;
        return;
    }
    BattleSetBillboardMatrix(&effect->Pos, (s32)scale, 0);
    func_801B24A8(blend);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2870(void) {
    s32 flag;
    VECTOR* scale = (VECTOR*)0x1F800020;
    SVECTOR* pos = (SVECTOR*)0x1F800030;
    Choco0Data* effect;
    MATRIX* matrix = (MATRIX*)0x1F800000;
    MATRIX* spriteMatrix;
    s32 frame;
    s32 size;
    s32 shade;
    u16 spriteFrame;
    u16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 2) {
        size = frame * 0x3800;
        scale->vz = size;
        scale->vy = size;
        scale->vx = size;
        D_801E7D44.b = 0x80;
        D_801E7D44.g = 0x80;
        D_801E7D44.r = 0x80;
    } else if ((frame -= 2) < 0x26) {
        scale->vz = 0x7000;
        scale->vy = 0x7000;
        scale->vx = 0x7000;
        D_801E7D44.b = 0x80;
        D_801E7D44.g = 0x80;
        D_801E7D44.r = 0x80;
    } else if ((frame -= 0x26) < 5) {
        scale->vz = 0x7000;
        scale->vy = 0x7000;
        scale->vx = 0x7000;
        shade = -(frame << 7) / 5 - 0x80;
        D_801E7D44.b = shade;
        D_801E7D44.g = shade;
        D_801E7D44.r = shade;
    } else {
        effect->StartFrame = -1;
        return;
    }
    RotMatrixYXZ(&effect->u.velocity, matrix);
    matrix->t[0] = D_801E7AE0->unk00;
    matrix->t[1] = (s16)D_801E7AE0->unk02;
    matrix->t[2] = D_801E7AE0->unk04;
    CompMatrix(&D_801E8258, matrix, matrix);
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    BattleMatrixOrthonormalize(matrix);
    ScaleMatrix(matrix, scale);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    frameSlot = D_801E7D48;
    spriteFrame = (u16)effect->AnimationFrame & 7;
    *frameSlot = spriteFrame;
    if (spriteFrame < 4) {
        D_801E7D40 = &D_801D3F44;
    } else {
        D_801E7D40 = &D_801D3FAC;
        *frameSlot = spriteFrame - 4;
    }
    D_80163C74 = func_801B1090((SpriteRenderDesc*)&D_801E7D40, g_cDb->unk70, 12, D_80163C74);
    pos->vx = 0;
    pos->vy = -0x7C0;
    pos->vz = 0;
    RotTrans(pos, &D_801E7D70, &flag);
    spriteMatrix = (MATRIX*)((u8*)&D_801E7D70 - 0x14);
    SetRotMatrix(spriteMatrix);
    SetTransMatrix(spriteMatrix);
    D_80163C74 = BattleEffectSpriteAdd(&D_801E7D4C, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->u.velocity.vy += 0x50;
        effect->AnimationFrame++;
    }
}

void func_801B2870(void);

void func_801B2B38(void) {
    Choco0Data* effect;
    Choco0Data* cursorEffect;
    s32 i;

    cursorEffect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (i = 0; i < 8; i++) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B2870)];
            effect->Pos.vz = 0;
            effect->Pos.vy = 0;
            effect->Pos.vx = 0;
            effect->u.velocity.vx = (rand() % 432) - 0x600;
            effect->u.velocity.vy = (i << 9) + (rand() % 256);
            effect->u.velocity.vz = 0;
        }
        cursorEffect->StartFrame = -1;
    }
}

void func_801B2C3C(void) {
    Choco0Data* effect;
    s16* frameSlot;
    s32 shade;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0) {
        D_801E7D80.r = D_801E7D80.g = D_801E7D80.b = 0x80;
    } else if (frame < 20) {
        shade = (-(frame << 7) / 20) - 0x80;
        D_801E7D80.r = D_801E7D80.g = D_801E7D80.b = shade;
    } else {
        effect->StartFrame = -1;
        return;
    }
    BattleSetBillboardMatrix(&effect->Pos, 0x4000, -0x1F4);
    frameSlot = &D_801E7D84;
    *frameSlot = effect->AnimationFrame % D_801D4018;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2D80(void) {
    LamuSpriteData* effect;
    MATRIX* matrix;
    u16* frameSlot;
    u16 scale;
    s16 frame;

    effect = (LamuSpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = &D_801E7D94;
    scale = effect->Scale;
    D_801E7D94.m[1][1] = scale;
    matrix->m[0][0] = scale;
    D_801E7D94.t[0] = effect->Pos.vx;
    D_801E7D94.t[1] = effect->Pos.vy;
    D_801E7D94.t[2] = effect->Pos.vz;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    frameSlot = &D_801E7D88.frameIndex;
    D_801E7D88.frameIndex = effect->AnimationFrame;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)&g_cDb->unk4080[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= D_801D42CC[0]) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B2D80(void);

void func_801B2E90(void) {
    Choco0Data* effect;
    Choco0Data* cursorEffect;
    s32 i;

    cursorEffect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (i = 0; i < 2; i++) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B2D80)];
            effect->Pos.vx = (rand() % 0xA00) - 0x500;
            effect->Pos.vy = (rand() % 0x780) - 0x3C0;
            effect->Pos.vz = 0x1000;
            effect->unk1C = (rand() % 0xC00) + 0x400;
        }
        cursorEffect->AnimationFrame++;
        if (cursorEffect->AnimationFrame >= 0x2D) {
            cursorEffect->StartFrame = -1;
        }
    }
}

void BattleComputeRelativeMatrix(MATRIX* arg0, s32* arg1, MATRIX* arg2);
extern s32 D_80154650;
extern u16 D_801E7AE4;
extern u16 D_801E7AE6;
extern u16 D_801E7AE8;
extern SVECTOR D_801E7DB4;

void func_801B2FF0(void) {
    VECTOR pos;
    MATRIX mat;
    s32 flag;
    s32* offsetX;

    BattleComputeRelativeMatrix(&g_BattleWorldView.m, &D_80154650, &mat);
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);
    RotTrans(&D_801E7DB4, &pos, &flag);
    offsetX = &D_801E8258.t[0];
    pos.vx -= *offsetX;
    pos.vy -= D_801E8258.t[1];
    pos.vz -= D_801E8258.t[2];
    TransposeMatrix((MATRIX*)((u8*)offsetX - 0x14), &mat);
    ApplyMatrixLV(&mat, &pos, &pos);
    D_801E7AE4 = pos.vx;
    D_801E7AE6 = pos.vy;
    D_801E7AE8 = pos.vz;
}

extern s32 D_801E8278;

void func_801B30D0(void) {
    Choco0Data* effect;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 10; i++) {
        if ((D_801E8278 >> i) & 1) {
            if (effect->AnimationFrame & 1) {
                g_BattleModels[i].rootTrans.vx += effect->StartFrame;
            } else {
                g_BattleModels[i].rootTrans.vx -= effect->StartFrame;
            }
        }
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B30D0(void);
extern Choco0Data* D_801E7DBC;

void func_801B3180(s32 arg0) {
    if (arg0 != 0) {
        if (D_801E7DBC == NULL) {
            D_801E7DBC = &g_BattleEffectSlots[BattleEffectRegister(func_801B30D0)];
        }
        D_801E7DBC->StartFrame = arg0;
    } else if (D_801E7DBC != NULL) {
        D_801E7DBC->StartFrame = -1;
        D_801E7DBC = NULL;
    }
}

void func_801B3214(void) {
    s32 flags;
    Choco0Data* effect;
    Choco0Data* particle;
    SVECTOR* input;
    VECTOR* output;
    SVECTOR* savedPositions;
    s16* event;
    s32 frame;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        output = (VECTOR*)0x1F800008;
        frame = effect->AnimationFrame;
        input = (SVECTOR*)0x1F800000;
        if (frame < 4) {
            if (frame == 0) {
                BattleFixedPointRampUpdateInit(0x800, 4);
                D_800F5B70.r = 0;
                D_800F5B70.g = 0;
                D_800F5B70.b = 0;
            }
        } else if ((frame -= 4) < 15) {
            if (frame == 0) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B18D4)];
                particle->AnimationFrame = 15;
                particle->Pos.vx = particle->Pos.vy = particle->Pos.vz = 0;
                particle->u.velocity.vx = particle->u.velocity.vy = particle->u.velocity.vz = 0;
                BattleAkaoCommand(0x22, 0x40, 0x13A, 0x13B, 0x13C);
            }
            if ((frame & 3) == 0) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B1800)];
                input->vx = (u16)D_801E7AE0->unk00 + rand() % 100 - 50;
                input->vy = D_801E7AE0->unk02;
                input->vz = (u16)D_801E7AE0->unk04 + rand() % 100 - 50;
                SetRotMatrix(&D_801E8258);
                SetTransMatrix(&D_801E8258);
                RotTrans(input, output, &flags);
                particle->Pos.vx = output->vx;
                particle->Pos.vy = output->vy;
                particle->Pos.vz = output->vz;
            }
        } else if ((frame -= 15) < 5) {
            // Hold before the next effect.
        } else if ((frame -= 5) < 10) {
            if (frame == 0) {
                BattleEffectRegister(func_801B1A10);
                BattleAkaoCommand(0x22, 0x40, 0x13D, 0x13E, 0x13F);
            }
        } else if ((frame -= 10) < 10) {
            if (frame == 0) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B2050)];
                particle->StartFrame = 0;
                func_801B1774(50);
            }
        } else if ((frame -= 10) < 45) {
            if (frame == 0) {
                func_801B1774(30);
            }
        } else if ((frame -= 45) < 15) {
            if (frame == 0) {
                func_801B1774(10);
            }
            if (frame == 14) {
                func_800D5138(1);
            }
        } else if ((frame -= 15) < 50) {
            if (frame == 0) {
                func_801B1774(0);
                BattleFixedPointRampReconfigure(10);
                event = BattleEventQueuePush(1);
                event[2] = D_801E8258.t[0];
                event[3] = D_801E7AE0->unk02;
                event[4] = D_801E8258.t[2];
                event[8] = (u16)D_801E7AD8.vy ^ 0x800;
                BattleAkaoCommand(0x22, 0x40, 0x140, 0x141, 0x142);
            }
            if (frame == 10) {
                BattleAkaoCommand(0x22, 0x40, 0x143, 0x144, 0x145);
            }
        } else if ((frame -= 50) < 30) {
            if (frame == 0) {
                D_801E7AE0 = (LamuSource*)&D_801E7AE4;
            }
            func_801B2FF0();
        } else if ((frame -= 30) < 10) {
            func_801B2FF0();
            if (frame == 0) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B2640)];
                input->vx = D_801E7AE4;
                input->vy = D_801E7AE6;
                input->vz = D_801E7AE8;
                SetRotMatrix(&D_801E8258);
                SetTransMatrix(&D_801E8258);
                RotTrans(input, output, &flags);
                particle->Pos.vx = output->vx;
                particle->Pos.vy = output->vy;
                particle->Pos.vz = output->vz;
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B275C)];
                particle->Pos.vx = output->vx;
                particle->Pos.vy = output->vy;
                particle->Pos.vz = output->vz;
                BattleAkaoCommand(0x22, 0x40, 0x146, 0x147, 0x148);
            }
        } else if ((frame -= 10) < 15) {
            if (frame == 0) {
                BattleEffectRegister(func_801B2B38);
                BattleEffectRegister(func_801B2E90);
            }
        } else if ((frame -= 15) < 30) {
            if (frame == 0) {
                BattleEventQueuePush(2);
                func_801B3180(50);
            }
        } else if ((frame -= 30) < 20) {
            if (frame == 0) {
                func_801B3180(0);
                i = 0;
                savedPositions = D_801E827C;
                for (; i < 10; i++) {
                    if ((D_801E8278 >> i) & 1) {
                        particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B2C3C)];
                        BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &particle->Pos);
                        func_800D5774(i);
                        g_BattleModels[i].rootTrans = *savedPositions;
                    }
                    savedPositions++;
                }
            }
        } else {
            BattleFixedPointRampUpdateInit(0, 4);
            D_800F8380 = 0;
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B38E8(s32 targetMask, s32 callbackArg) {
    u8* modelPositions;
    SVECTOR* dst;
    s16 centerZ;
    s32 i;

    BattleSetLoadTimToVram(D_801B3A9C, 0, 0, 0);
    D_801E8258.t[1] = 0;
    D_801E8258.t[0] = 0;
    D_801E8278 = targetMask;
    BattleEntityGetCenter(targetMask, (SVECTOR*)0x1F800000);
    centerZ = ((SVECTOR*)0x1F800000)->vz;
    if (centerZ < g_BattleModels[callbackArg].rootTrans.vz) {
        D_801E8258.t[2] = centerZ + 0x1388;
        D_801E7AD8.vy = 0x800;
    } else {
        D_801E8258.t[2] = centerZ - 0x1388;
        D_801E7AD8.vy = 0;
    }
    RotMatrixYXZ(&D_801E7AD8, &D_801E8258);
    i = 0;
    dst = D_801E827C;
    modelPositions = (u8*)&g_BattleModels[0].rootTrans;
    do {
        if ((D_801E8278 >> i++) & 1) {
            *dst = *(SVECTOR*)modelPositions;
        }
        dst += 1;
        modelPositions += sizeof(BattleModel);
    } while (i < 10);
    BattleEffectRegister(func_801B3214);
    if (rand() & 0x100) {
        func_801B102C(D_801E7AEC, &D_801E8258, callbackArg);
    } else {
        func_801B102C(D_801E7BB0, &D_801E8258, callbackArg);
    }
    D_800F8380 |= 8;
}
