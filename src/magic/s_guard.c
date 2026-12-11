//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Rot;
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 pad1E;
} BarrierData; // size:0x20

typedef struct {
    /* 0x00 */ s16 TargetIndex;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0x14];
} TearsData; // size:0x20

typedef struct {
    s16 Size;
    s16 Rotation;
} GuardScale;

typedef struct {
    s16 Active;
    s16 pad02;
    SVECTOR Pos;
    GuardScale scale;
} GuardParticle;

GuardParticle* func_801B0228(void);
extern GuardParticle D_801B3228[];
extern u8 D_801B3214[3];
extern void* D_801D3B88;
extern u8 D_801B3B88[2][MAGIC_PAGE_SIZE];
extern BarrierData g_BattleEffectSlots[];
extern EffectModel D_801B10DC;
extern SpriteRenderDesc D_801B321C;
extern CVECTOR D_800F5B70;
void BattleFixedPointRampUpdateInit(s32 rampIndex, s32 rampFrames);
void func_801B0268(void);

void func_801B064C(void);
void func_801B0B5C(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B0B5C(targetMask, callbackArg);
    return &D_801B10DC;
}

void func_801B0028(void) {
    BarrierData* barrier;
    s32* flag;
    GuardParticle* particle;
    GuardScale* scale;
    SVECTOR* rot;
    VECTOR* scaleVec;
    MATRIX* matrix;
    MATRIX* worldView;
    u8* rgb;
    s32 scaleValue;
    s8 colour;
    s32 index;
    s32 drawCount;

    matrix = (MATRIX*)0x1F800000;
    flag = (s32*)0x1F800020;
    rot = (SVECTOR*)0x1F800024;
    scaleVec = (VECTOR*)0x1F80002C;
    particle = D_801B3228;
    drawCount = 0;
    index = 0;
    worldView = &g_BattleWorldView.m;
    rgb = D_801B3214;
    scale = &D_801B3228->scale;
    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    *(s16*)0x1F800026 = 0;
    rot->vx = 0;
    do {
        index += 1;
        if (particle->Active > 0) {
            SetRotMatrix(worldView);
            SetTransMatrix(worldView);
            RotTrans(&particle->Pos, (VECTOR*)matrix->t, flag);
            rot->vz = scale->Rotation;
            RotMatrixYXZ(rot, matrix);
            scaleValue = ((scale->Size << 9) * particle->Active) >> 12;
            scaleVec->vz = scaleValue;
            scaleVec->vy = scaleValue;
            scaleVec->vx = scaleValue;
            ScaleMatrix(matrix, scaleVec);
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            colour = particle->Active * 0x10;
            rgb[2] = colour;
            rgb[1] = colour;
            rgb[0] = colour;
            drawCount += 1;
            D_801D3B88 = func_800D4D90((SpriteRenderDesc*)(rgb - 4), (u32**)g_cDb->unk70, 0xC, D_801D3B88);
            particle->Active = (u16)particle->Active - 2;
        }
        scale = (GuardScale*)((u8*)scale + 0x10);
        particle += 1;
    } while (index < 0x96);
    if ((drawCount == 0) && (g_BattleEffectCount < 3)) {
        barrier->StartFrame = -1;
    }
}

static void func_801B0200(void) {
    s32 i;
    for (i = 149; i >= 0; i--) {
        D_801B3228[i].Active = 0;
    }
}

GuardParticle* func_801B0228(void) {
    GuardParticle* particle;
    s32 i;

    particle = D_801B3228;
    for (i = 0; i < 150; i++, particle++) {
        if (D_801B3228[i].Active <= 0) {
            return particle;
        }
    }
    // The retail epilogue reuses the loop comparison result on exhaustion.
}

void func_801B0268(void) {
    BarrierData* barrier;
    GuardParticle* draw;
    s16 frame;
    s32 angle;
    s32 radius;
    s32 angleStep;
    s32 i;

    angleStep = D_80062D98;
    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (angleStep == 0) {
        i = 0;
        do {
            angle = barrier->Rot.pad;
            if (barrier->StartFrame == 0) {
                angle = -angle;
            }
            draw = func_801B0228();
            draw->Active = (s16)(i + 7);
            draw->Pos.vx = (s16)((u16)barrier->TargetIndex + ((barrier->Rot.vz * rsin(angle)) >> 0xC));
            draw->Pos.vy = (u16)barrier->unk6;
            draw->Pos.vz = (s16)((u16)barrier->Pos.vx + ((barrier->Rot.vz * rcos(angle)) >> 0xC));
            draw->scale.Size = (u16)barrier->unk1A;
            draw->scale.Rotation = (u16)barrier->unk1C;
            radius = barrier->Rot.vz;
            if (radius >= 0x1F5) {
                barrier->Rot.vz = (radius * 13) >> 4;
            }
            angleStep = 0x21555;
            angleStep /= barrier->Rot.vz;
            barrier->unk6 = (u16)barrier->unk6 + (u16)barrier->FaceIndex;
            barrier->Rot.pad = (u16)barrier->Rot.pad + angleStep;
            if ((s16)barrier->FaceIndex >= 0x1F) {
                barrier->FaceIndex = (u16)((s32)((s16)barrier->FaceIndex * 7) >> 3);
            }
            i += 1;
            barrier->unk1C += 0x100;
        } while (i < 2);
        frame = (u16)barrier->AnimationFrame + 1;
        barrier->AnimationFrame = frame;
        if (frame >= 0x14) {
            barrier->StartFrame = -1;
        }
    }
}

void func_801B0444(void) {
    BarrierData* barrier;
    MATRIX* matrix;
    SVECTOR* rot;
    VECTOR* scaleVec;
    s32 elapsed;
    s8 colorLevel;

    matrix = (MATRIX*)0x1F800008;
    rot = (SVECTOR*)0x1F800000;
    scaleVec = (VECTOR*)0x1F800028;
    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    elapsed = barrier->AnimationFrame;
    if (elapsed < barrier->StartFrame) {
        *(s32*)&D_801B321C.color = 0x2E808080;
    } else {
        elapsed -= barrier->StartFrame;
        if (elapsed < 5) {
            colorLevel = (-(elapsed << 7) / 5) - 0x80;
            D_801B321C.color.b = colorLevel;
            D_801B321C.color.g = colorLevel;
            D_801B321C.color.r = colorLevel;
        } else {
            barrier->StartFrame = -1;
            return;
        }
    }
    BattleSetMatrixPosition((SVECTOR*)&barrier->TargetIndex, 0, matrix);
    rot->vy = 0;
    rot->vx = 0;
    rot->vz = barrier->unk1C;
    RotMatrixYXZ(rot, matrix);
    scaleVec->vx = scaleVec->vy = scaleVec->vz = barrier->unk1A;
    ScaleMatrix(matrix, scaleVec);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801D3B88 = func_800D4D90(&D_801B321C, g_cDb->unk70, 0xC, D_801D3B88);
    if (D_80062D98 == 0) {
        barrier->AnimationFrame = (u16)barrier->AnimationFrame + 1;
        barrier->TargetIndex = (u16)barrier->TargetIndex + (u16)barrier->Pos.vz;
        barrier->unk6 = (u16)barrier->unk6 + (u16)barrier->Pos.pad;
        barrier->Pos.vx = (u16)barrier->Pos.vx + (u16)barrier->Rot.vx;
        barrier->Pos.vz = (s16)((s32)(barrier->Pos.vz * 7) >> 3);
        barrier->Pos.pad = (s16)((s32)(barrier->Pos.pad * 7) >> 3);
        barrier->Rot.vx = (s16)((s32)(barrier->Rot.vx * 7) >> 3);
    }
    barrier->unk1C += 0x100;
}

void func_801B064C(void) {
    TearsData* effect;
    BarrierData* particle;
    SVECTOR* vector;
    MATRIX* matrix;
    s32 i;
    u16 frame;

    effect = (TearsData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        matrix = (MATRIX*)0x1F800008;
        vector = (SVECTOR*)0x1F800000;
        if (effect->AnimationFrame == 0) {
            D_800F5B70.r = 0x80;
            D_800F5B70.g = 0x60;
            D_800F5B70.b = 0;
            BattleFixedPointRampUpdateInit(0x800, 10);
        }
        frame = effect->AnimationFrame;
        if ((u32)(frame - 25) < 25 && ((s16)frame - 25) % 5 == 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0268)];
            particle->TargetIndex = effect->Pos.vx;
            particle->unk6 = -(rand() % 1000 + 4500);
            particle->Pos.vx = effect->Pos.vz;
            particle->Rot.vz = 5000;
            particle->Rot.pad = (((effect->AnimationFrame - 25) / 5) << 12) / 5;
            particle->FaceIndex = 0x226;
            particle->unk1A = rand() % 4096 + 2048;
            particle->StartFrame = rand() & 1;
            particle->unk1C = rand() & 0xFFF;
        }
        if (effect->AnimationFrame == 70) {
            for (i = 0; i < 20; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0444)];
                particle->StartFrame = rand() % 5 + 5;
                particle->unk1A = rand() % 4096 + 2048;
                vector->vx = rand() % 2048 - 1024;
                vector->vy = rand() & 0xFFF;
                vector->vz = 0;
                RotMatrixYXZ(vector, matrix);
                vector->vx = 0;
                vector->vy = -(rand() % 200 + 300);
                vector->vz = 0;
                ApplyMatrixSV(matrix, vector, (SVECTOR*)&particle->Pos.vz);
                *(SVECTOR*)&particle->TargetIndex = effect->Pos;
                particle->unk1C = rand() & 0xFFF;
            }
        }
        if (effect->AnimationFrame == 70) {
            func_800D5774(effect->TargetIndex);
        }
        if (effect->AnimationFrame == 70) {
            BattleFixedPointRampUpdateInit(0, 10);
            effect->TargetIndex = -1;
        }
        effect->AnimationFrame++;
    }
}

extern s32 D_801D3B8C;

void func_801B09F0(void) {
    BarrierData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (barrier->AnimationFrame == 0x20) {
            BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801D3B8C), 0x7D);
            barrier->StartFrame = -1;
        }
        barrier->AnimationFrame++;
    }
}

static void func_801B0A7C(s32 target, s32 callbackArg) {
    TearsData* effect;

    effect = (TearsData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B064C)];
    effect->TargetIndex = target;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
}

static void func_801B0AFC(void) {
    BarrierData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D3B88 = D_801B3B88[barrier->AnimationFrame];
    barrier->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        barrier->StartFrame = -1;
    }
}

void func_801B0028(void);
extern u_long D_801B0BFC[];

void func_801B0B5C(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B0BFC, 0, 0, 0);
    BattleEffectRegister(func_801B0AFC);
    func_801B0200();
    BattleEffectRegister(func_801B0028);
    D_801D3B8C = targetMask;
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B0A7C);
    BattleEffectRegister(func_801B09F0);
}
