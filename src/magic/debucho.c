//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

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
} DebuchoCameraPath;             // size:0x28

extern DebuchoCameraPath D_801C4248;
extern DebuchoCameraPath D_801C4270;
extern DebuchoCameraPath* D_801C4298;
extern DebuchoCameraPath* D_801C429C;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;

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
} Choco0Data; // size:0x20

extern ModelRenderDesc D_801C4170;
extern MATRIX D_801C4180;
extern MATRIX* D_801C41A0;

extern void* D_80163C74;
extern MATRIX D_801C4030;
extern SVECTOR D_801C4050;
extern s16 D_801C4078[];
extern s16 D_801C40F4[];
extern u_long D_801B1E80[];
extern ModelRenderDesc D_801C41A4;
extern MATRIX D_801C41B4;
extern MATRIX* D_801C41D4;
extern s16 D_80153BC8;
extern s16 D_80153BCC;
extern u8 D_80153BE0;
extern u8 D_80153BE1;
extern u8 D_80153BE2;
extern u8 D_800F8380;
void func_801B1414(void);

extern MATRIX D_801C4058;
extern BattleWorldView D_801C42A0;
extern Choco0Data g_BattleEffectSlots[];
extern EffectModel D_801BAC54;

void func_801B01C0(void);
void func_801B1D64(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0040(s32 targetMask, s32 callbackArg) {
    func_801B1D64(targetMask, callbackArg);
    return &D_801BAC54;
}

MATRIX* func_801B0068(SVECTOR* pos, s32 scale, s32 depthBias) {
    VECTOR normal;
    s32 flag;

    D_801C4058.m[0][0] = D_801C4058.m[1][1] = D_801C4058.m[2][2] = scale;
    SetRotMatrix(&D_801C42A0.m);
    SetTransMatrix(&D_801C42A0.m);
    RotTrans(pos, (VECTOR*)D_801C4058.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)D_801C4058.t, &normal);
        D_801C4058.t[0] = ((depthBias * normal.vx) >> 12) + D_801C4058.t[0];
        D_801C4058.t[1] = ((depthBias * normal.vy) >> 12) + D_801C4058.t[1];
        D_801C4058.t[2] = ((depthBias * normal.vz) >> 12) + D_801C4058.t[2];
    }
    SetRotMatrix(&D_801C4058);
    SetTransMatrix(&D_801C4058);
    return &D_801C4058;
}

static s32 func_801B0184(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = (&D_801C42A0.rot.vz)[-word - 1]; // script variables start at D_801C42C4
    }
    return word;
}

void func_801B01C0(void) {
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
            D_801C4248.ActorIndex = -1;
            D_801C4270.ActorIndex = -1;
            D_801C4248.FramesLeft = 0;
            D_801C4270.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801C4248.FramesLeft == 0 || D_801C4270.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801C4298 = &D_801C4248;
                D_801C429C = &D_801C4270;
            } else {
                D_801C4298 = &D_801C4270;
                D_801C429C = &D_801C4248;
            }
            D_801C4298->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801C4298->Opcode) {
            case CAM_OP_SET_POS:
                D_801C4298->Pos.vx = *effect->u.camera.Script++;
                D_801C4298->Pos.vy = *effect->u.camera.Script++;
                D_801C4298->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801C4298->FramesLeft = func_801B0184(&effect->u.camera.Script);
                D_801C4298->Step.vx = (*effect->u.camera.Script++ - D_801C4298->Pos.vx) / D_801C4298->FramesLeft;
                D_801C4298->Step.vy = (*effect->u.camera.Script++ - D_801C4298->Pos.vy) / D_801C4298->FramesLeft;
                D_801C4298->Step.vz = (*effect->u.camera.Script++ - D_801C4298->Pos.vz) / D_801C4298->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801C429C->Pos.vx - D_801C4298->Pos.vx;
                delta->vy = D_801C429C->Pos.vy - D_801C4298->Pos.vy;
                delta->vz = D_801C429C->Pos.vz - D_801C4298->Pos.vz;
                D_801C4298->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801C4298->StartPos = D_801C4298->Pos;
                D_801C4298->FramesLeft = func_801B0184(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801C4298->Step.vx = (delta->vx - D_801C4298->Pos.vx) / D_801C4298->FramesLeft;
                D_801C4298->Step.vy = (delta->vy - D_801C4298->Pos.vy) / D_801C4298->FramesLeft;
                D_801C4298->Step.vz = (delta->vz - D_801C4298->Pos.vz) / D_801C4298->FramesLeft;
                if (D_801C429C->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801C429C->Pos.vx + D_801C429C->Step.vx * D_801C429C->FramesLeft;
                    otherEnd->vy = D_801C429C->Pos.vy + D_801C429C->Step.vy * D_801C429C->FramesLeft;
                    otherEnd->vz = D_801C429C->Pos.vz + D_801C429C->Step.vz * D_801C429C->FramesLeft;
                } else {
                    otherEnd->vx = D_801C429C->Pos.vx;
                    otherEnd->vy = D_801C429C->Pos.vy;
                    otherEnd->vz = D_801C429C->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801C4298->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801C4298->u.dolly.Distance) /
                    D_801C4298->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801C4298->FramesLeft = func_801B0184(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801C4298->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801C4298->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801C4298->Pos.vz;
                D_801C4298->StartPos.vx = ((delta->vx - D_801C4298->Step.vx * D_801C4298->FramesLeft) * 2) /
                                          (D_801C4298->FramesLeft * D_801C4298->FramesLeft);
                D_801C4298->StartPos.vy = ((delta->vy - D_801C4298->Step.vy * D_801C4298->FramesLeft) * 2) /
                                          (D_801C4298->FramesLeft * D_801C4298->FramesLeft);
                D_801C4298->StartPos.vz = ((delta->vz - D_801C4298->Step.vz * D_801C4298->FramesLeft) * 2) /
                                          (D_801C4298->FramesLeft * D_801C4298->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801C4298->FramesLeft = func_801B0184(&effect->u.camera.Script);
                D_801C4298->u.ease.Progress = 0;
                D_801C4298->StartPos.vx = D_801C4298->Pos.vx;
                D_801C4298->StartPos.vy = D_801C4298->Pos.vy;
                D_801C4298->StartPos.vz = D_801C4298->Pos.vz;
                D_801C4298->u.ease.ProgressStep = 0x1000 / D_801C4298->FramesLeft;
                D_801C4298->Step.vx = *effect->u.camera.Script++ - D_801C4298->Pos.vx;
                D_801C4298->Step.vy = *effect->u.camera.Script++ - D_801C4298->Pos.vy;
                D_801C4298->Step.vz = *effect->u.camera.Script++ - D_801C4298->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801C4298->ActorIndex = *effect->u.camera.Script++;
                if (D_801C4298->ActorIndex == 0) {
                    D_801C4298->ActorIndex = effect->Scale;
                }
                D_801C4298->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801C4298->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 8:
                D_801C4298->FramesLeft = func_801B0184(&effect->u.camera.Script);
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801C4298 = &D_801C4248;
        D_801C429C = &D_801C4270;
        for (i = 0; i < 2; i++) {
            switch (D_801C4298->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801C4298->Step.vx += D_801C4298->StartPos.vx;
                D_801C4298->Step.vy += D_801C4298->StartPos.vy;
                D_801C4298->Step.vz += D_801C4298->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801C4298->Pos.vx += D_801C4298->Step.vx;
                D_801C4298->Pos.vy += D_801C4298->Step.vy;
                D_801C4298->Pos.vz += D_801C4298->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801C4298->StartPos.vx += D_801C4298->Step.vx;
                D_801C4298->StartPos.vy += D_801C4298->Step.vy;
                D_801C4298->StartPos.vz += D_801C4298->Step.vz;
                D_801C4298->u.dolly.Distance += D_801C4298->u.dolly.DistanceStep;
                worldPos->vx = D_801C429C->Pos.vx - D_801C4298->StartPos.vx;
                worldPos->vy = D_801C429C->Pos.vy - D_801C4298->StartPos.vy;
                worldPos->vz = D_801C429C->Pos.vz - D_801C4298->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801C4298->Pos.vx = D_801C429C->Pos.vx - ((delta->vx * D_801C4298->u.dolly.Distance) >> 12);
                D_801C4298->Pos.vy = D_801C429C->Pos.vy - ((delta->vy * D_801C4298->u.dolly.Distance) >> 12);
                D_801C4298->Pos.vz = D_801C429C->Pos.vz - ((delta->vz * D_801C4298->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801C4298->u.ease.Progress += D_801C4298->u.ease.ProgressStep;
                t = rsin(rsin(t / 4) / 4);
                D_801C4298->Pos.vx = D_801C4298->StartPos.vx + ((D_801C4298->Step.vx * t) >> 12);
                D_801C4298->Pos.vy = D_801C4298->StartPos.vy + ((D_801C4298->Step.vy * t) >> 12);
                D_801C4298->Pos.vz = D_801C4298->StartPos.vz + ((D_801C4298->Step.vz * t) >> 12);
                break;
            }
            D_801C4298->FramesLeft--;
            D_801C4298 = &D_801C4270;
            D_801C429C = &D_801C4248;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801C4248.Opcode != 8) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801C4248.ActorIndex == -1) {
                RotTrans(&D_801C4248.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801C4248.Pos, worldPos);
                if (D_801C4248.PartIndex != -1) {
                    BattleGetPartPosition(D_801C4248.ActorIndex, D_801C4248.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801C4248.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801C4248.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801C4248.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801C4270.Opcode != 8) {
            if (D_801C4270.ActorIndex == -1) {
                RotTrans(&D_801C4270.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801C4270.Pos, worldPos);
                if (D_801C4270.PartIndex != -1) {
                    BattleGetPartPosition(D_801C4270.ActorIndex, D_801C4270.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801C4270.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801C4270.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801C4270.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801C4248.Opcode != 8) {
            g_BattleCameraPos = D_801C4248.Pos;
        }
        if (D_801C4270.Opcode != 8) {
            g_BattleCameraTarget = D_801C4270.Pos;
        }
    }
}

static void func_801B11DC(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B01C0)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

void func_801B1240(void) {
    Choco0Data* effect;
    s32 frame;
    s16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0x2D) {
        frame = (frame << 0xC) / 45;
        scale = ((s32)(frame * 0x6000) >> 0xC) + 0x1000;
        D_801C4180.m[2][2] = scale;
        D_801C4180.m[0][0] = scale;
        D_801C4170.color = 0x1000 - frame;
    } else {
        frame -= 0x2D;
        if (frame < 0x1E) {
            D_801C4180.m[2][2] = 0x6000;
            D_801C4180.m[0][0] = 0x6000;
            D_801C4170.color = 0;
        } else {
            frame -= 0x1E;
            if (frame < 0xF) {
                D_801C4180.m[2][2] = 0x6000;
                D_801C4180.m[0][0] = 0x6000;
                frame = (frame << 0xC) / 15;
                D_801C4170.color = frame;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    CompMatrix(&D_801C42A0.m, &D_801C4180, D_801C41A0);
    SetRotMatrix(D_801C41A0);
    SetTransMatrix(D_801C41A0);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801C4170, (u32**)g_cDb->unk4078, 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1414(void) {
    Choco0Data* effect;
    s32 frame;
    s16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0xA) {
        D_801C41A4.color = 0;
    } else {
        frame -= 0xA;
        if (frame >= 5) {
            effect->StartFrame = -1;
            return;
        }
        D_801C41A4.color = (frame << 0xC) / 5;
    }
    // The do/while (0) wrapper preserves the division scheduling.
    do {
        frame = (effect->AnimationFrame << 12) / 15;
    } while (0);
    scale = ((frame * 0x5000) >> 12) + 0x1000;
    D_801C41B4.m[0][0] = D_801C41B4.m[1][1] = D_801C41B4.m[2][2] = scale;
    CompMatrix(&D_801C42A0.m, &D_801C41B4, D_801C41D4);
    SetRotMatrix(D_801C41D4);
    SetTransMatrix(D_801C41D4);
    D_80163C74 = func_800D29D4(&D_801C41A4, (u_long**)&g_cDb->unk70[0xFFF], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern SpriteAnim* D_801C41D8[];
extern SpriteRenderDesc D_801C4218;

void func_801B1584(void) {
    Choco0Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B0068(&effect->Pos, effect->Scale, 0);
    D_801C4218.frames = D_801C41D8[effect->AnimationFrame];
    D_80163C74 = func_800D4D90(&D_801C4218, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x10) {
            effect->StartFrame = -1;
            return;
        }
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->u.velocity.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->u.velocity.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->u.velocity.vz;
        effect->u.velocity.vx = (effect->u.velocity.vx * 0xF) >> 4;
        effect->u.velocity.vy = (effect->u.velocity.vy * 0x11) >> 4;
        effect->u.velocity.vz = (effect->u.velocity.vz * 0xF) >> 4;
    }
}

void func_801B16BC(void) {
    Choco0Data* particle;
    Choco0Data* effect;
    s16 nextFrame;
    s32 speed;
    s32 angle;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (i = 0; i < 15; i++) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B1584)];
            angle = rand() & 0xFFF;
            speed = rand() % 200 + 100;
            particle->Pos.vx = (u32)(rsin(angle) * 875) >> 10;
            particle->Pos.vy = 0;
            particle->Pos.vz = (u32)(rcos(angle) * 875) >> 10;
            particle->u.velocity.vx = (speed * rsin(angle)) >> 12;
            particle->u.velocity.vy = -(rand() % 100 + 50);
            particle->u.velocity.vz = (speed * rcos(angle)) >> 12;
            particle->Scale = rand() % 0x4000 + 0x4000;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 6) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B18B0(void) {
    Choco0Data* effect;
    u16* timerB;
    u16* timerA;
    s32 drop;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (!(effect->AnimationFrame & 1)) {
            timerA = (u16*)&g_BattleCameraTarget.vy;
            timerB = (u16*)&g_BattleCameraPos.vy;
            drop = (-(effect->AnimationFrame * 0x1F4) / 30) + 0x1F4;
            *timerA -= drop;
            *timerB -= drop;
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1980(void) {
    Choco0Data* effect;
    s16* height;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        height = &g_BattleModels[3].rootTrans.vy;
        *height += 0x29A;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 0xF) {
            effect->StartFrame = -1;
        }
    }
}

extern u8 D_801C4224[2][0x10];
extern s32 D_801C4244;

void func_801B19EC(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    // two TILEs in PS1 layout in the file's bytes (PS1_PRIM: a PSY-Z copy natively)
    AddPrim(&g_cDb->unk70[0xFFF], PS1_PRIM(D_801C4224[D_801C4244]));
    D_801C4244 ^= 1;
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 0xC) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1A98(void) {
    Choco0Data* effect;
    s16 unused[3]; // Unused space in the original stack frame.
    s16* event;
    s32 step;
    s32 activeCount;
    s32 i;
    s16* count;
    u8* flag;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &D_801C4030, &D_801C42A0.m);
    if (D_80062D98 == 0) {
        step = effect->AnimationFrame;
        if (step > 0) {
            step -= 1;
            if (step < 0xF) {
                if (step == 0) {
                    BattleEffectRegister(func_801B1240);
                    BattleAkaoCommand(0x22, 0x40, 0x1FB, 0x1FC, 0x1FD);
                }
            } else {
                step -= 0xF;
                if (step < 0xF) {
                    if (step == 0xE) {
                        event = BattleEventQueuePush(1);
                        event[2] = 0;
                        event[3] = -0x2710;
                        event[4] = (u16)D_801C4030.t[2];
                        event[8] = (u16)D_801C4050.vy;
                    }
                } else {
                    step -= 0xF;
                    if (step < 0xC) {
                        if (step == 0) {
                            BattleEffectRegister(func_801B1980);
                            BattleEffectRegister(func_801B19EC);
                        }
                    } else {
                        step -= 0xC;
                        if (step < 0x30) {
                            if (step >= 3) {
                                step -= 3;
                                if (step < 0x1E) {
                                    if (step == 0) {
                                        BattleEffectRegister(func_801B1414);
                                        BattleEffectRegister(func_801B16BC);
                                        BattleEffectRegister(func_801B18B0);
                                    }
                                } else {
                                    step -= 0x1E;
                                    if (step < 0xF) {
                                        if (step == 0) {
                                            i = 0;
                                            activeCount = D_80153BC8;
                                            D_80153BE2 = 0;
                                            D_80153BE1 = 0;
                                            flag = &D_80153BE0;
                                            *flag = 0;
                                            if (activeCount > 0) {
                                                count = (s16*)(flag - 0x18);
                                                flag += 0x17;
                                                do {
                                                    i += 1;
                                                    *flag |= 8;
                                                    flag += 1;
                                                } while (i < *count);
                                            }
                                        }
                                        D_80153BCC = (step << 0xC) / 15;
                                        if (step == 0xE) {
                                            BattleEventQueuePush(2);
                                        }
                                    }
                                }
                            }
                        } else {
                            for (i = 0; i < 10; i++) {
                                if ((*(s32*)&D_801C42A0.rot >> i) & 1) {
                                    func_800D5774(i);
                                }
                            }
                            D_800F8380 = 0;
                            effect->StartFrame = -1;
                        }
                    }
                }
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1D64(s32 targetMask, s32 callbackArg) {
    SVECTOR center;

    BattleSetLoadTimToVram(D_801B1E80, 0, 0, 0);
    *(s32*)&D_801C42A0.rot = targetMask;
    BattleEntityGetCenter(targetMask, &center);
    if (center.vz < g_BattleModels[callbackArg].rootTrans.vz) {
        D_801C4050.vy = 0x800;
    }
    D_801C4030.t[2] = center.vz;
    RotMatrix(&D_801C4050, &D_801C4030);
    BattleEffectRegister(func_801B1A98);
    if (rand() & 0x100) {
        func_801B11DC(D_801C4078, &D_801C4030, callbackArg);
    } else {
        func_801B11DC(D_801C40F4, &D_801C4030, callbackArg);
    }
    D_800F8380 |= 8;
}
