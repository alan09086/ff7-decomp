//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ union {
        SVECTOR Pos;
        struct {
            s16 TargetIndex;
            s16 CallbackArg;
            char pad08[4];
        } director;
    } u;
    /* 0x0C */ SVECTOR unk0C;
    /* 0x14 */ s16 TargetIndex;
    /* 0x16 */ s16 Scale;     // 0x1000 == 1.0
    /* 0x18 */ u16 ScaleStep; // seeded 0x200
    /* 0x1A */ u16 Flags;
    /* 0x1C */ s16 DepthBias;
    /* 0x1E */ char pad1E[2];
} ThunderData;
void func_801B07F8(void);

extern u_long D_801B1A18[];
void func_801B0F88(s32 target, s32 callbackArg);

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

extern void* D_801D59F8;
extern u8 D_801B59F8[2][MAGIC_PAGE_SIZE];
extern BarrierData g_BattleEffectSlots[];
extern EffectModel D_801B10AC;
extern BattleSpriteDesc D_801B5308[];
extern BattleSpriteDesc D_801B5338[];
extern BattleSpriteDesc D_801B5368[];

void func_801B103C(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B103C(targetMask, callbackArg);
    return &D_801B10AC;
}

void func_800D5138(s32 arg0);
extern /*?*/ s32 D_800FA6E0;
extern MATRIX D_801B52B4;
extern s32 D_801B52D8;
extern s16 D_801B52E4[2];
extern u16 D_801B52E8;
extern s16 D_801B52EC[2];
extern u16 D_801B52F0;
extern VECTOR D_801B52F8;

typedef struct {
    SVECTOR Rot;
    SVECTOR Step;
} HvshotParticleRotation;

extern HvshotParticleRotation D_801B53B8[];
void func_801B0258(void);
void func_801B03C0(void);
void func_801B0680(void);
void BattleComputeRelativeMatrix(BattleWorldView* view, void* source, MATRIX* matrix);

void func_801B0028(void) {
    s32 scale[3];
    MATRIX matrix;
    s32 unused[6]; // 24 bytes of frame that the function never uses
    s16 animFrame;
    BarrierData* barrier;
    s32 scaleValue;
    s32* slot;
    s32* desc;
    u8* matrixBase;
    u16* stepX;
    u16* stepY;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    animFrame = barrier->AnimationFrame;
    if (animFrame < 0x16) {
        scaleValue = ((animFrame * 0xE00) / 22) + 0x200;
        scale[2] = scaleValue;
        scale[1] = scaleValue;
        scale[0] = scaleValue;
        if (D_80062D98 == 0) {
            stepX = &D_801B52E8;
            stepY = &D_801B52F0;
            *stepX += 0x280;
            *stepY -= 0x1C0;
        }
        RotMatrixYXZ((SVECTOR*)D_801B52E4, &D_801B52B4);
        ScaleMatrix(&D_801B52B4, (VECTOR*)scale);
        matrixBase = (u8*)&D_800FA6E0;
        CompMatrix((MATRIX*)(matrixBase + (barrier->unk6 << 6)), &D_801B52B4, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        slot = &D_801B52D8;
        desc = slot - 1;
        *slot = 0;
        D_801D59F8 = func_800D29D4((ModelRenderDesc*)desc, (u32**)g_cDb->unk70, 0xC, D_801D59F8);
        RotMatrixYXZ((SVECTOR*)D_801B52EC, &D_801B52B4);
        ScaleMatrix(&D_801B52B4, (VECTOR*)scale);
        CompMatrix((MATRIX*)(matrixBase + (barrier->unk6 << 6)), &D_801B52B4, &matrix);
        ScaleMatrix(&matrix, &D_801B52F8);
        SetRotMatrix(&matrix);
        *slot = 8;
        D_801D59F8 = func_800D29D4((ModelRenderDesc*)desc, (u32**)g_cDb->unk70, 0xC, D_801D59F8);
        if (animFrame == 0x15) {
            func_800D5138(1);
            barrier->StartFrame = -1;
        }
    } else {
        barrier->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        barrier->AnimationFrame = (u16)barrier->AnimationFrame + 1;
    }
}

void func_801B0258(void) {
    BarrierData* barrier;
    s32 color;
    s32 frame;
    BattleSpriteDesc* initialSprite;
    BattleSpriteDesc* sprite;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = barrier->AnimationFrame;
    if (frame < 4) {
        color = frame << 5;
        sprite = &D_801B5308[barrier->StartFrame];
        D_801B5308[barrier->StartFrame].r = sprite->g = sprite->b = color;
    } else if ((frame -= 4) < 4) {
        color = 0x80;
        initialSprite = D_801B5308;
        initialSprite += barrier->StartFrame;
        D_801B5308[barrier->StartFrame].r = initialSprite->g = initialSprite->b = color;
    } else {
        barrier->StartFrame = -1;
        return;
    }
    BattleSetBillboardMatrix(&barrier->Pos, (s16)barrier->FaceIndex, 0);
    D_801D59F8 = BattleEffectSpriteAdd(&D_801B5308[barrier->StartFrame], g_cDb->unk70, 0xC, D_801D59F8);
    if (D_80062D98 == 0) {
        barrier->AnimationFrame = (u16)barrier->AnimationFrame + 1;
        barrier->Pos.vx = (u16)barrier->Pos.vx + (u16)barrier->Rot.vx;
        barrier->Pos.vy = (u16)barrier->Pos.vy + (u16)barrier->Rot.vy;
        barrier->Pos.vz = (u16)barrier->Pos.vz + (u16)barrier->Rot.vz;
    }
}

void func_801B03C0(void) {
    MATRIX matrix;
    VECTOR scale;
    s32 flag;
    s32 frame;
    s32 value;
    BarrierData* effect;
    BattleSpriteDesc* sprite;
    BattleSpriteDesc* initialSprite;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0xE) {
        value = 0x80;
        initialSprite = D_801B5338;
        initialSprite += effect->StartFrame;
        D_801B5338[effect->StartFrame].r = initialSprite->g = initialSprite->b = value;
        D_801B5338[effect->StartFrame].code = 0x2C;
    } else {
        frame -= 0xE;
        if (frame >= 8) {
            effect->StartFrame = -1;
            return;
        }
        sprite = &D_801B5338[effect->StartFrame];
        value = -(frame << 7) / 8 - 0x80;
        D_801B5338[effect->StartFrame].r = sprite->g = sprite->b = value;
        D_801B5338[effect->StartFrame].code = 0x2E;
    }

    RotMatrixYXZ(&D_801B53B8[g_BattleEffectCursor].Rot, &matrix);
    scale.vx = scale.vy = scale.vz = (s16)effect->FaceIndex;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)&matrix.t[0], &flag);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D59F8 = BattleEffectSpriteAdd(&D_801B5338[effect->StartFrame], (u32**)g_cDb->unk70, 0xC, D_801D59F8);

    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Rot.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Rot.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Rot.vz;
        effect->Rot.vy = (u16)effect->Rot.vy + 0xA;
        D_801B53B8[g_BattleEffectCursor].Rot.vx =
            (u16)D_801B53B8[g_BattleEffectCursor].Rot.vx + (u16)D_801B53B8[g_BattleEffectCursor].Step.vx;
        D_801B53B8[g_BattleEffectCursor].Rot.vy =
            (u16)D_801B53B8[g_BattleEffectCursor].Rot.vy + (u16)D_801B53B8[g_BattleEffectCursor].Step.vy;
        D_801B53B8[g_BattleEffectCursor].Rot.vz =
            (u16)D_801B53B8[g_BattleEffectCursor].Rot.vz + (u16)D_801B53B8[g_BattleEffectCursor].Step.vz;
        if (effect->Pos.vy > 0) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0680(void) {
    BarrierData* barrier;
    BattleSpriteDesc* desc;
    BattleSpriteDesc* initialSprite;
    s32 frame;
    s32 shade;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = barrier->AnimationFrame;
    if (frame < 0xE) {
        shade = 0x80;
        initialSprite = D_801B5368;
        initialSprite += barrier->StartFrame;
        D_801B5368[barrier->StartFrame].r = initialSprite->g = initialSprite->b = shade;
    } else {
        frame -= 0xE;
        if (frame >= 8) {
            barrier->StartFrame = -1;
            return;
        }
        desc = &D_801B5368[barrier->StartFrame];
        shade = -(frame << 7) / 8 - 0x80;
        D_801B5368[barrier->StartFrame].r = desc->g = desc->b = shade;
    }

    BattleSetBillboardMatrix(&barrier->Pos, (s16)barrier->FaceIndex, 0);
    D_801D59F8 = BattleEffectSpriteAdd(&D_801B5368[barrier->StartFrame], g_cDb->unk70, 0xC, D_801D59F8);
    if (D_80062D98 == 0) {
        barrier->AnimationFrame++;
        barrier->Pos.vx += barrier->Rot.vx;
        barrier->Pos.vy += barrier->Rot.vy;
        barrier->Pos.vz += barrier->Rot.vz;
        if (barrier->Pos.vy > 0) {
            barrier->StartFrame = -1;
        }
    }
}

void func_801B07F8(void) {
    SVECTOR rotation;
    SVECTOR position;
    MATRIX matrix;
    MATRIX relative;
    VECTOR transformed;
    s32 flag;
    BarrierData* effect;
    BarrierData* child;
    s32 frame;
    s32 i;
    s32 index;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame >= 0) {
            if (frame < 22) {
                if (frame == 0) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0028)];
                    child->TargetIndex = effect->TargetIndex;
                    child->unk6 = effect->unk6;
                    BattleAkaoCommand(0x20, BattlePositionToStereoPan(&g_BattleModels[effect->unk6].rootTrans), 0x28);
                }
                if (frame < 14) {
                    BattleComputeRelativeMatrix(&g_BattleWorldView, (u8*)&D_800FA6E0 + (effect->unk6 << 6), &relative);
                    for (i = 0; i < 2; i++) {
                        child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0258)];
                        position.vx = position.vy = 0;
                        position.vz = -(rand() % 1000 + 1000);
                        rotation.vx = (rand() & 0x3FF) - 0x200;
                        rotation.vy = (rand() & 0x3FF) - 0x200;
                        rotation.vz = 0;
                        RotMatrixYXZ(&rotation, &matrix);
                        matrix.t[0] = matrix.t[1] = matrix.t[2] = -180;
                        CompMatrix(&relative, &matrix, &matrix);
                        SetRotMatrix(&matrix);
                        SetTransMatrix(&matrix);
                        RotTrans(&position, &transformed, &flag);
                        child->Pos.vx = transformed.vx;
                        child->Pos.vy = transformed.vy;
                        child->Pos.vz = transformed.vz;
                        child->Rot.vx = (matrix.t[0] - transformed.vx) / 8;
                        child->Rot.vy = (matrix.t[1] - transformed.vy) / 8;
                        child->Rot.vz = (matrix.t[2] - transformed.vz) / 8;
                        {
                            s32 delay = rand();
                            child->FaceIndex = 0x1000;
                            child->StartFrame = delay % 3;
                        }
                    }
                }
            } else {
                frame -= 22;
                if (frame < 7) {
                    if (frame == 0) {
                        BattleFixedPointRampReconfigure(2);
                        func_800D5774(effect->TargetIndex);
                        for (i = 0; i < 50; i++) {
                            index = BattleEffectRegister(func_801B03C0);
                            child = &g_BattleEffectSlots[index];
                            BattleGetPartPosition(
                                effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &child->Pos);
                            position.vx = position.vy = 0;
                            position.vz = -100 - rand() % 200;
                            rotation.vx = (rand() & 0x7FF) - 0x400;
                            rotation.vy = g_BattleModels[effect->unk6].rootRot.vy + (rand() & 0x7FF) + 0x400;
                            rotation.vz = 0;
                            RotMatrixYXZ(&rotation, &matrix);
                            ApplyMatrixSV(&matrix, &position, &child->Rot);
                            child->FaceIndex = rand() % 6144 + 0x800;
                            child->StartFrame = rand() % 3;
                            D_801B53B8[index].Rot.vx = rand() & 0xFFF;
                            D_801B53B8[index].Rot.vy = rand() & 0xFFF;
                            D_801B53B8[index].Rot.vz = rand() & 0xFFF;
                            D_801B53B8[index].Step.vx = rand() % 150 + 50;
                            D_801B53B8[index].Step.vy = rand() % 150 + 50;
                            D_801B53B8[index].Step.vz = rand() % 150 + 50;
                        }
                        for (i = 0; i < 30; i++) {
                            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0680)];
                            BattleGetPartPosition(
                                effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &child->Pos);
                            position.vx = position.vy = 0;
                            position.vz = -500 - rand() % 300;
                            rotation.vx = (rand() & 0x7FF) - 0x400;
                            rotation.vy = g_BattleModels[effect->unk6].rootRot.vy + (rand() & 0x7FF) + 0x400;
                            rotation.vz = 0;
                            RotMatrixYXZ(&rotation, &matrix);
                            ApplyMatrixSV(&matrix, &position, &child->Rot);
                            child->FaceIndex = rand() % 6144 + 0x800;
                            child->StartFrame = rand() % 3;
                        }
                    }
                } else {
                    frame -= 7;
                    if (frame >= 15) {
                        effect->StartFrame = -1;
                    }
                }
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B0F88(s32 target, s32 callbackArg) {
    ThunderData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B07F8)];
    effect->u.director.TargetIndex = target;
    effect->u.director.CallbackArg = callbackArg;
}

static void func_801B0FDC(void) {
    BarrierData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D59F8 = D_801B59F8[barrier->AnimationFrame];
    barrier->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        barrier->StartFrame = -1;
    }
}

void func_801B103C(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B1A18, 0, 0, 0);
    BattleEffectRegister(func_801B0FDC);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B0F88);
}
