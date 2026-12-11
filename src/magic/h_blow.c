//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

extern u_long D_801B1224[];
void func_801B111C(s32 target, s32 callbackArg);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR unk0C;
    /* 0x14 */ s16 TargetIndex;
    /* 0x16 */ s16 Scale;     // 0x1000 == 1.0
    /* 0x18 */ u16 ScaleStep; // seeded 0x200
    /* 0x1A */ u16 Flags;
    /* 0x1C */ s16 DepthBias;
    /* 0x1E */ char pad1E[2];
} ThunderData; // size:0x20

extern ModelRenderDesc D_801C3448;
typedef struct {
    /* 0x00 */ VECTOR scale;
    /* 0x10 */ MATRIX matrix;
} ThunderTransform; // size:0x30

extern ThunderTransform* D_801C3458;
extern ThunderTransform* D_801C346C;
extern ModelRenderDesc D_801C345C;
extern MATRIX D_801E34EC;

extern ThunderData g_BattleEffectSlots[];
extern void* D_801E34B8;
extern u8 D_801C34B8[2][MAGIC_PAGE_SIZE];
extern EffectModel D_801C2B3C;

typedef struct {
    SVECTOR rot;
    VECTOR scale;
    MATRIX matrix;
} BlowTransform;

extern BlowTransform* D_801C347C;
extern SpriteRenderDesc D_801C3470;
extern u8 D_801C2890[];

typedef struct {
    SVECTOR vector;
    MATRIX matrix;
} BlowModelTransform;

extern BlowModelTransform* D_801C34B0;
extern MATRIX D_801C3490;
extern ModelRenderDesc D_801C3480;
void func_800B8E48(u8 actor);

void func_801B11B4(s32 targetMask, s32 callbackArg);

typedef struct {
    u8 bytes[8];
} Block;
extern s16 D_80161DE8;
extern SVECTOR* D_801C34B4;
extern SVECTOR D_801E34C4;
extern MATRIX D_801E34CC;
extern u8 D_801E350C;
extern s32 D_801E34BC;
extern s32 D_801E34C0;
void func_801B0640(void);
void func_801B078C(void);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B11B4(targetMask, callbackArg);
    return &D_801C2B3C;
}

void func_801B0028(void) {
    ThunderData* slot;
    s32 scale;
    s32 posVz;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (slot->AnimationFrame >= 0) {
        if (slot->AnimationFrame >= 0xF) {
            slot->StartFrame = -1;
            return;
        }
        D_801C3448.color = (slot->AnimationFrame << 0xC) / 15;
    }
    if (slot->AnimationFrame < 0xF) {
        scale = (s32)(((slot->AnimationFrame << 0xC) / 15) << 9) >> 0xC;
    }
    RotMatrixYXZ(&slot->unk0C, &D_801C3458->matrix);
    D_801C3458->matrix.t[0] = slot->Pos.vx;
    D_801C3458->matrix.t[1] = slot->Pos.vy;
    posVz = slot->Pos.vz;
    D_801C3458->scale.vz = scale;
    D_801C3458->scale.vy = scale;
    D_801C3458->scale.vx = scale;
    D_801C3458->matrix.t[2] = posVz;
    ScaleMatrix(&D_801C3458->matrix, &D_801C3458->scale);
    CompMatrix(&D_801E34EC, &D_801C3458->matrix, &D_801C3458->matrix);
    SetRotMatrix(&D_801C3458->matrix);
    SetTransMatrix(&D_801C3458->matrix);
    SetFarColor(0, 0, 0);
    D_801E34B8 = func_800D29D4(&D_801C3448, (u_long**)g_cDb->unk70, 0xC, D_801E34B8);
    if (D_80062D98 == 0) {
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
        slot->unk0C.vz = (u16)slot->unk0C.vz + 0x20;
    }
}

void func_801B01E0(void) {
    ThunderData* slot;
    s32 scale;
    s32 posVz;
    s32 angle;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (slot->AnimationFrame >= 0) {
        if (slot->AnimationFrame >= 0xA) {
            slot->StartFrame = -1;
            return;
        }
        angle = (slot->AnimationFrame << 0xC) / 10;
        D_801C345C.color = angle;
    }
    if (slot->AnimationFrame < 0xA) {
        s32 i;

        angle = (slot->AnimationFrame << 0xC) / 10;

        for (i = 0; i < 2; i++) {
            angle = rsin(angle / 4);
        }
        scale = (s32)(slot->DepthBias * angle) >> 0xC;
    }
    RotMatrixYXZ(&slot->unk0C, &D_801C346C->matrix);
    D_801C346C->matrix.t[0] = slot->Pos.vx;
    D_801C346C->matrix.t[1] = slot->Pos.vy;
    posVz = slot->Pos.vz;
    D_801C346C->scale.vz = scale;
    D_801C346C->scale.vy = scale;
    D_801C346C->scale.vx = scale;
    D_801C346C->matrix.t[2] = posVz;
    ScaleMatrix(&D_801C346C->matrix, &D_801C346C->scale);
    CompMatrix(&D_801E34EC, &D_801C346C->matrix, &D_801C346C->matrix);
    SetRotMatrix(&D_801C346C->matrix);
    SetTransMatrix(&D_801C346C->matrix);
    SetFarColor(0, 0, 0);
    D_801E34B8 = func_800D29D4(&D_801C345C, (u_long**)g_cDb->unk70, 0xC, D_801E34B8);
    if (D_80062D98 == 0) {
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

void func_801B01E0(void);

void func_801B03C0(void) {
    ThunderData* slot;
    ThunderData* newSlot;
    s32 startFrame;
    s16 nextStartFrame;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (((slot->AnimationFrame % 3) << 0x10) == 0) {
            newSlot = &g_BattleEffectSlots[BattleEffectRegister(func_801B01E0)];
            newSlot->Pos.vx = 0;
            newSlot->Pos.vy = -0x1F4;
            startFrame = slot->StartFrame;
            newSlot->unk0C.vz = 0;
            newSlot->unk0C.vy = 0;
            newSlot->unk0C.vx = 0;
            newSlot->DepthBias = 0x200;
            newSlot->Pos.vz = -(startFrame * 0x12C) - 0x1F4;
            nextStartFrame = (u16)slot->StartFrame + 1;
            slot->StartFrame = nextStartFrame;
            if (nextStartFrame >= 3) {
                slot->StartFrame = -1;
            }
        }
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

void func_801B04DC(void) {
    ThunderData* slot;
    u16* frameSlot;
    SpriteRenderDesc* desc;
    s16 rotX;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotX = slot->unk0C.vx;
    D_801C347C->rot.vy = 0;
    D_801C347C->rot.vz = 0;
    D_801C347C->rot.vx = rotX;
    RotMatrixYXZ(&D_801C347C->rot, &D_801C347C->matrix);
    RotMatrixZ(slot->unk0C.vz, &D_801C347C->matrix);
    D_801C347C->matrix.t[0] = slot->Pos.vx;
    D_801C347C->matrix.t[1] = slot->Pos.vy;
    D_801C347C->matrix.t[2] = slot->Pos.vz;
    D_801C347C->scale.vx = D_801C347C->scale.vy = D_801C347C->scale.vz = slot->DepthBias;
    ScaleMatrix(&D_801C347C->matrix, &D_801C347C->scale);
    CompMatrix(&D_801E34EC, &D_801C347C->matrix, &D_801C347C->matrix);
    SetRotMatrix(&D_801C347C->matrix);
    SetTransMatrix(&D_801C347C->matrix);
    frameSlot = &D_801C3470.frameIndex;
    *frameSlot = slot->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    D_801E34B8 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E34B8);
    if (D_80062D98 == 0) {
        if (++slot->AnimationFrame >= D_801C2890[0]) {
            slot->StartFrame = -1;
        }
    }
}

void func_801B0640(void) {
    ThunderData* slot;
    ThunderData* newSlot;
    s32 angle;
    s32 count;
    s16 nextAnimationFrame;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        count = 0x200;
        count += (count * slot->AnimationFrame) & 0xFF;
        if (count >= 0x100) {
            do {
                newSlot = &g_BattleEffectSlots[BattleEffectRegister(func_801B04DC)];
                angle = rand() & 0xFFF;
                newSlot->Pos.vx = (s16)((u32)(rsin(angle) * 0x19) >> 0xA);
                newSlot->Pos.vy = ((s32)(rcos(angle) * 0x64) >> 0xC) - 0x1F4;
                newSlot->Pos.vz = -0x1F4;
                newSlot->unk0C.vx = (rand() % 128) - 0x240;
                count -= 0x100;
                newSlot->DepthBias = 0x2000;
                newSlot->unk0C.vy = 0;
                newSlot->unk0C.vz = (s16)angle;
            } while (count >= 0x100);
        }
        nextAnimationFrame = (u16)slot->AnimationFrame + 1;
        slot->AnimationFrame = nextAnimationFrame;
        if (nextAnimationFrame >= 5) {
            slot->StartFrame = -1;
        }
    }
}

void func_801B078C(void) {
    ThunderData* effect;
    s16 scale;
    s32 actor;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (++effect->AnimationFrame >= 20) {
            g_BattleModels[D_801E34BC].scale = effect->DepthBias;
            *(Block*)&g_BattleModels[D_801E34BC].rootTrans = *(Block*)&D_801E34C4;
            actor = D_801E34BC;
            g_BattleModels[actor].specialFlags = D_801E350C;
            g_BattleModels[actor].rootRot.vz = 0;
            func_800B8E48((u8)D_801E34BC);
            effect->StartFrame = -1;
            return;
        }
        effect->Pos.vx += (u16)effect->unk0C.vx;
        effect->Pos.vy += (u16)effect->unk0C.vy;
        effect->Pos.vz += (u16)effect->unk0C.vz;
        effect->unk0C.vy += 30;
        g_BattleModels[D_801E34BC].rootRot.vz += 0x200;
    }
    D_801C34B0->vector.vx = effect->TargetIndex;
    D_801C34B0->vector.vy = effect->Scale;
    D_801C34B0->vector.vz = effect->ScaleStep;
    RotMatrixYXZ(&g_BattleModels[D_801E34BC].rootRot, &D_801C34B0->matrix);
    ApplyMatrixSV(&D_801C34B0->matrix, &D_801C34B0->vector, &D_801C34B0->vector);
    g_BattleModels[D_801E34BC].rootTrans.vx = (u16)effect->Pos.vx - (u16)D_801C34B0->vector.vx + effect->TargetIndex;
    g_BattleModels[D_801E34BC].rootTrans.vy = (u16)effect->Pos.vy - (u16)D_801C34B0->vector.vy + effect->Scale;
    g_BattleModels[D_801E34BC].rootTrans.vz = (u16)effect->Pos.vz - (u16)D_801C34B0->vector.vz + effect->ScaleStep;
    scale = effect->DepthBias + (-effect->DepthBias * effect->AnimationFrame) / 20;
    g_BattleModels[D_801E34BC].scale = scale;
    D_801C3490.m[0][0] = ((u16)g_BattleModels[D_801E34BC].modelSetting1 * scale) >> 12;
    D_801C3490.m[2][2] = (g_BattleModels[D_801E34BC].modelSetting2 * g_BattleModels[D_801E34BC].scale) >> 12;
    D_801C3490.t[0] = effect->Pos.vx;
    D_801C3490.t[1] = 0;
    D_801C3490.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801C3490, &D_801C34B0->matrix);
    SetRotMatrix(&D_801C34B0->matrix);
    SetTransMatrix(&D_801C34B0->matrix);
    D_801E34B8 = func_800D29D4(&D_801C3480, &g_cDb->unk70[0x1002], 0, D_801E34B8);
}

void func_801B0BAC(void) {
    SVECTOR targetPosition;
    ThunderData* effect;
    ThunderData* child;
    s16 firstFrame;
    s16 secondFrame;
    s16 thirdFrame;
    u8* modelMatrixBase;
    u8* modelPositionBase;
    s32 x;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &D_801E34CC, &D_801E34EC);
    if (D_80062D98 == 0) {
        firstFrame = effect->AnimationFrame;
        if (firstFrame == 15) {
            modelMatrixBase = (u8*)&g_BattleModels[0].stageMatrix;
            RotMatrixYXZ((SVECTOR*)(modelMatrixBase + D_801E34C0 * sizeof(BattleModel) + sizeof(MATRIX)), &D_801E34CC);
            BattleGetPartPosition(D_801E34C0, g_BattleModels[D_801E34C0].boneIndices[0], D_801C34B4);
            x = D_801C34B4->vx;
            D_801E34CC.t[1] = 0;
            D_801E34CC.t[0] = x;
            D_801E34CC.t[2] = D_801C34B4->vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0028)];
            child->Pos.vx = 0;
            child->Pos.vy = -500;
            child->Pos.vz = -500;
            child->unk0C.vx = child->unk0C.vy = child->unk0C.vz = 0;
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(D_801C34B4), 0x163);
            secondFrame = effect->AnimationFrame;
            if (secondFrame == firstFrame) {
                BattleEffectRegister(func_801B0640);
                thirdFrame = effect->AnimationFrame;
                if (thirdFrame == secondFrame) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B03C0)];
                    child->StartFrame = 0;
                    if (effect->AnimationFrame == thirdFrame) {
                        if ((D_80161DE8 >> D_801E34BC) & 1) {
                            BattleGetPartPosition(
                                D_801E34BC, g_BattleModels[D_801E34BC].boneIndices[0], &targetPosition);
                            modelPositionBase = modelMatrixBase + sizeof(MATRIX) + sizeof(SVECTOR);
                            *(Block*)&D_801E34C4 = *(Block*)(modelPositionBase + D_801E34BC * sizeof(BattleModel));
                            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B078C)];
                            *(Block*)&child->Pos = *(Block*)(modelPositionBase + D_801E34BC * sizeof(BattleModel));
                            child->unk0C.vx = -(rsin(g_BattleModels[D_801E34C0].rootRot.vy) * 500) >> 12;
                            child->unk0C.vy = -500;
                            child->unk0C.vz = -(rcos(g_BattleModels[D_801E34C0].rootRot.vy) * 500) >> 12;
                            child->TargetIndex = (rsin(g_BattleModels[D_801E34BC].rootRot.vy) *
                                                  (targetPosition.vx - g_BattleModels[D_801E34BC].rootTrans.vx)) >>
                                                 12;
                            child->Scale = targetPosition.vy - g_BattleModels[D_801E34BC].rootTrans.vy;
                            child->ScaleStep = (rcos(g_BattleModels[D_801E34BC].rootRot.vy) *
                                                (targetPosition.vz - g_BattleModels[D_801E34BC].rootTrans.vz)) >>
                                               12;
                            child->DepthBias = g_BattleModels[D_801E34BC].scale;
                            D_801E350C = g_BattleModels[D_801E34BC].specialFlags;
                            g_BattleModels[D_801E34BC].specialFlags |= 0x10;
                        } else {
                            func_800D5774(D_801E34BC);
                        }
                    }
                }
            }
        }
        if (effect->AnimationFrame == 60) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B111C(s32 target, s32 callbackArg) {
    D_801E34BC = target;
    D_801E34C0 = callbackArg;
    BattleEffectRegister(func_801B0BAC);
}

static void func_801B1154(void) {
    ThunderData* data;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E34B8 = D_801C34B8[data->AnimationFrame];
    data->AnimationFrame = data->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        data->StartFrame = -1;
    }
}

void func_801B11B4(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B1224, 0, 0, 0);
    BattleEffectRegister(func_801B1154);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B111C);
}
