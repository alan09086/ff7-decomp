//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic_private.h"
#include "../battle/battle.h"

void func_801B0B38(void);

void func_801B1084(s32 targetMask, s32 callbackArg);

void func_801B1220(s32 targetMask, s32 callbackArg);

extern s32 D_801DD870;
extern s32 D_801DD86C;
void func_801B0908(void);
void func_801B082C(void);
void func_801B1014(s32 targetMask, s32 callbackArg);
void func_801B10F4(s32 targetMask, s32 callbackArg);

void func_801B0EB8(s32 target, s32 callbackArg);

extern u_long D_801B134C[];
void func_801B0DBC(s32 target, s32 callbackArg);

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

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Offset;
    s16 Height;
    s16 Velocity;
    s16 Acceleration;
    s16 Angle;
    s16 FrameIndex;
    s16 Duration;
} FlameParticle;
extern FlameParticle D_801DD874[200];
extern s32 D_801BD84C;
void func_801B01FC(FlameParticle* particle);
extern ThunderData g_BattleEffectSlots[];
extern void* D_801DD868;
extern u8 D_801BD868[2][MAGIC_PAGE_SIZE];

void func_801B0000(s32 targetMask, s32 callbackArg) {
    D_801DD870 = 0;
    func_801B1014(targetMask, callbackArg);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x1DE);
}

void func_801B0048(s32 targetMask, s32 callbackArg) {
    D_801DD870 = 1;
    func_801B1014(g_BattleCurrentTargetMask, callbackArg);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(g_BattleCurrentTargetMask), 0x1FA);
}

void func_801B009C(s32 targetMask, s32 callbackArg) {
    D_801DD870 = 1;
    func_801B1084(g_BattleCurrentTargetMask, callbackArg);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(g_BattleCurrentTargetMask), 0x1FA);
}

void func_801B00F0(s32 targetMask, s32 callbackArg) {
    D_801DD870 = 0;
    func_801B10F4(targetMask, callbackArg);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x1DE);
}

void func_801B0138(s32 targetMask, s32 callbackArg) {
    D_801DD870 = 1;
    func_801B10F4(targetMask, callbackArg);
}

void func_801B0164(s32 targetMask, s32 callbackArg) {
    D_801DD870 = 2;
    func_801B10F4(targetMask, callbackArg);
    BattleAkaoCommand(0x21, BattleEntityGetStereoPan(targetMask), 0x1DE, 0x1FA);
}

void func_801B01B4(s32 targetMask, s32 callbackArg) {
    D_801DD870 = 0;
    func_801B1220(targetMask, callbackArg);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x1DE);
}

extern s16 D_801BD844;
extern u16 D_801BD846;
extern SVECTOR* D_801BD848;

void func_801B01FC(FlameParticle* particle) {
    s16 nextFrame;
    s32 waveSin;
    s16* frameSlot;

    waveSin = rsin((particle->Angle * particle->AnimationFrame) / 20);
    D_801BD848->vx = (u16)particle->Pos.vx + ((s32)(particle->Offset.vx * waveSin) >> 0xC);
    D_801BD848->vy = (u16)particle->Pos.vy + ((s32)(particle->Offset.vy * waveSin) >> 0xC) + (u16)particle->Height;
    D_801BD848->vz = (u16)particle->Pos.vz + ((s32)(particle->Offset.vz * waveSin) >> 0xC);
    frameSlot = &D_801BD844;
    *frameSlot = ((s32)(particle->AnimationFrame * 0xA) / (s16)particle->Duration) | 0x8000;
    D_801BD846 = (u16)particle->FrameIndex;
    BattleSetBillboardMatrix(D_801BD848, 0x1800, -0x180);
    D_801DD868 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)g_cDb->unk70, 0xC, D_801DD868);
    if (D_80062D98 == 0) {
        nextFrame = (u16)particle->AnimationFrame + 1;
        particle->AnimationFrame = nextFrame;
        if (nextFrame >= particle->Duration) {
            particle->StartFrame = -1;
            return;
        }
        particle->Height = (u16)particle->Height + (u16)particle->Velocity;
        particle->Velocity = (u16)particle->Velocity + (u16)particle->Acceleration;
    }
}

static void func_801B03C0(void) {
    s32 activeCount;
    s32 freeFrame;
    FlameParticle* particle;
    s32 i;
    ThunderData* effect;

    activeCount = 0;
    freeFrame = -1;
    particle = D_801DD874;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 200; particle++, i++) {
        if (D_801DD874[i].StartFrame != freeFrame) {
            func_801B01FC(particle);
            activeCount++;
        }
    }
    if (activeCount == 0 && g_BattleEffectCount < 3) {
        effect->StartFrame = -1;
    }
}

static void func_801B0484(void) {
    s32 fill;
    s32 i;

    fill = -1;
    for (i = 0x18E0; i >= 0; i -= 0x20) {
        *(s16*)((u8*)D_801DD874 + i) = fill;
    }
}

static FlameParticle* func_801B04B0(void) {
    s32 freeFrame = -1;
    FlameParticle* particle;
    s32 i;

    for (particle = D_801DD874, i = 0; i < 200; particle++, i++) {
        if (D_801DD874[i].StartFrame == freeFrame) {
            D_801DD874[i].StartFrame = 0;
            D_801DD874[i].AnimationFrame = 0;
            return particle;
        }
    }
    return NULL;
}

void func_801B0514(SVECTOR* pos, SVECTOR* offset, s32 frame, s32 count) {
    FlameParticle* particle;
    s32 i;
    s32 scale;
    s32 waveSin;
    s32 scaleBase;

    scaleBase = 0xE00;
    for (i = 0; i < count; i++) {
        particle = PS1_NULL_SLOT(func_801B04B0());
        particle->Duration = rand() % 15 + 10;
        particle->Pos.vx = pos->vx + (rand() % 200 - 100);
        particle->Pos.vy = pos->vy + (rand() % 200 - 100);
        particle->Pos.vz = pos->vz + (rand() % 200 - 100);
        waveSin = rsin((frame << 12) / 6);
        scale = ((waveSin * 0x400) >> 12) + (rand() % 0x400 + scaleBase);
        particle->Offset.vx = (offset->vx * scale) >> 12;
        particle->Offset.vy = (offset->vy * scale) >> 12;
        particle->Offset.vz = (offset->vz * scale) >> 12;
        particle->Height = 0;
        particle->Velocity = 75;
        particle->Acceleration = -(rand() % 15 + 5);
        particle->Angle = rand() % 384 + 0x440;
        switch (D_801DD870) {
        case 0:
            particle->FrameIndex = 0;
            break;
        case 1:
            particle->FrameIndex = 0x40;
            break;
        case 2:
            particle->FrameIndex = D_801BD84C;
            break;
        }
    }
    D_801BD84C ^= 0x40;
}

void func_801B082C(void) {
    ThunderData* effect;
    u16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            func_801B0484();
            BattleEffectRegister(func_801B03C0);
        }
        animFrame = effect->AnimationFrame;
        if (animFrame < 0x12) {
            func_801B0514(&effect->Pos, &effect->unk0C, (s16)animFrame, 4);
        }
        if (effect->AnimationFrame == 0x1E) {
            func_800D5774(effect->StartFrame);
            if (effect->AnimationFrame == 0x1E) {
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame++;
    }
}

extern u8 D_80151917[];
extern u8 D_80151918[];
extern SVECTOR* D_801BD850;

void func_801B0908(void) {
    SVECTOR* pos;
    ThunderData* effect;
    s16 frame;
    s16 frame2;
    u32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            func_801B0484();
            BattleEffectRegister(func_801B03C0);
        }
        if ((u16)effect->AnimationFrame < 0x12U) {
            D_801BD850->vx = 0;
            D_801BD850->vy = (s16)(u16)effect->TargetIndex;
            D_801BD850->vz = 0;
            RotMatrixYXZ(D_801BD850, (MATRIX*)(D_801BD850 + 2));
            pos = &effect->unk0C;
            ApplyMatrixSV((MATRIX*)(D_801BD850 + 2), pos, D_801BD850);
            frame = effect->StartFrame;
            BattleGetPartPosition((s32)frame, (s32)D_80151917[frame * 0xB9C], D_801BD850 + 1);
            func_801B0514(D_801BD850 + 1, D_801BD850, effect->AnimationFrame, 4);
            D_801BD850->vx = 0;
            D_801BD850->vy = -(s16)(u16)effect->TargetIndex;
            D_801BD850->vz = 0;
            RotMatrixYXZ(D_801BD850, (MATRIX*)(D_801BD850 + 2));
            ApplyMatrixSV((MATRIX*)(D_801BD850 + 2), pos, D_801BD850);
            frame2 = effect->StartFrame;
            BattleGetPartPosition((s32)frame2, (s32)D_80151918[frame2 * 0xB9C], D_801BD850 + 1);
            func_801B0514(D_801BD850 + 1, D_801BD850, effect->AnimationFrame, 4);
            effect->TargetIndex = (u16)effect->TargetIndex + (u16)effect->Scale;
        }
        if (effect->AnimationFrame == 0x1E) {
            i = 0;
            do {
                if (((s32)D_801DD86C >> i) & 1) {
                    func_800D5774(i);
                }
                i += 1;
            } while ((s32)i < 0xA);
            if (effect->AnimationFrame == 0x1E) {
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

typedef struct {
    /* 0x00 */ SVECTOR rot;
    /* 0x08 */ SVECTOR pos;
    /* 0x10 */ VECTOR trans;
    /* 0x20 */ VECTOR offset;
    /* 0x30 */ MATRIX matrix;
    /* 0x50 */ char pad50[0x20];
    /* 0x70 */ s32 flag;
} ThunderScratch; // size:0x74

void BattleComputeRelativeMatrix(BattleWorldView* view, BattleModelSub* bone, MATRIX* out);
extern SVECTOR D_801BD854;
extern SVECTOR D_801BD85C;
extern ThunderScratch* D_801BD864;

void func_801B0B38(void) {
    ThunderData* effect;
    s16 target;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            func_801B0484();
            BattleEffectRegister(func_801B03C0);
        }
        if ((u16)effect->AnimationFrame < 0x12) {
            BattleComputeRelativeMatrix(
                &g_BattleWorldView, &g_BattleModels[effect->StartFrame].boneTransforms[2], &D_801BD864->matrix);
            SetRotMatrix(&D_801BD864->matrix);
            SetTransMatrix(&D_801BD864->matrix);
            RotTrans(&D_801BD854, &D_801BD864->trans, &D_801BD864->flag);
            RotTrans(&D_801BD85C, &D_801BD864->offset, &D_801BD864->flag);
            D_801BD864->rot.vx = 0;
            target = (s16)(u16)effect->TargetIndex;
            D_801BD864->rot.vz = 0;
            D_801BD864->rot.vy = target;
            RotMatrixYXZ(&D_801BD864->rot, &D_801BD864->matrix);
            ApplyMatrixSV(&D_801BD864->matrix, &effect->unk0C, &D_801BD864->rot);
            D_801BD864->pos.vx = (u16)D_801BD864->trans.vx;
            D_801BD864->pos.vy = (u16)D_801BD864->trans.vy;
            D_801BD864->pos.vz = (u16)D_801BD864->trans.vz;
            func_801B0514(&D_801BD864->pos, &D_801BD864->rot, effect->AnimationFrame, 4);
            D_801BD864->rot.vx = 0;
            target = (s16)(u16)effect->TargetIndex;
            D_801BD864->rot.vz = 0;
            D_801BD864->rot.vy = -target;
            RotMatrixYXZ(&D_801BD864->rot, &D_801BD864->matrix);
            ApplyMatrixSV(&D_801BD864->matrix, &effect->unk0C, &D_801BD864->rot);
            D_801BD864->pos.vx = (u16)D_801BD864->offset.vx;
            D_801BD864->pos.vy = (u16)D_801BD864->offset.vy;
            D_801BD864->pos.vz = (u16)D_801BD864->offset.vz;
            func_801B0514(&D_801BD864->pos, &D_801BD864->rot, effect->AnimationFrame, 4);
            effect->TargetIndex = (u16)effect->TargetIndex + (u16)effect->Scale;
        }
        if (effect->AnimationFrame == 0x1E) {
            i = 0;
            do {
                if (((s32)D_801DD86C >> i) & 1) {
                    func_800D5774(i);
                }
                i += 1;
            } while (i < 0xA);
            if (effect->AnimationFrame == 0x1E) {
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0DBC(s32 target, s32 callbackArg) {
    ThunderData* effect;
    SVECTOR targetPos;
    s32 unused[2];

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B082C)];
    effect->StartFrame = target;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &targetPos);
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->Pos);
    effect->unk0C.vx = targetPos.vx - effect->Pos.vx;
    effect->unk0C.vy = targetPos.vy - effect->Pos.vy;
    effect->unk0C.vz = targetPos.vz - effect->Pos.vz;
}

void func_801B0EB8(s32 target, s32 callbackArg) {
    ThunderData* effect;
    SVECTOR targetPos;
    s32 unused[2];

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B082C)];
    effect->StartFrame = target;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &targetPos);
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->Pos);
    effect->unk0C.vx = targetPos.vx - effect->Pos.vx;
    effect->unk0C.vy = targetPos.vy - effect->Pos.vy;
    effect->unk0C.vz = targetPos.vz - effect->Pos.vz;
}

static void func_801B0FB4(void) {
    ThunderData* data;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801DD868 = D_801BD868[data->AnimationFrame];
    data->AnimationFrame = data->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        data->StartFrame = -1;
    }
}

void func_801B1014(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B134C, 0, 0, 0);
    BattleEffectRegister(func_801B0FB4);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B0DBC);
}

void func_801B1084(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B134C, 0, 0, 0);
    BattleEffectRegister(func_801B0FB4);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B0EB8);
}

void func_801B10F4(s32 targetMask, s32 callbackArg) {
    SVECTOR delta;
    SVECTOR casterPos;
    FlameParticle* effect;

    BattleSetLoadTimToVram(D_801B134C, 0, 0, 0);
    BattleEffectRegister(func_801B0FB4);
    D_801DD86C = targetMask;
    BattleEntityGetCenter(targetMask, &delta);
    delta.vy = -500;
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &casterPos);
    delta.vx -= casterPos.vx;
    delta.vy -= casterPos.vy;
    delta.vz -= casterPos.vz;
    effect = (FlameParticle*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0908)];
    effect->StartFrame = callbackArg;
    effect->Offset = delta;
    effect->Height = 0x200;
    effect->Velocity = -56;
}

void func_801B1220(s32 targetMask, s32 callbackArg) {
    SVECTOR delta;
    SVECTOR casterPos;
    FlameParticle* effect;

    BattleSetLoadTimToVram(D_801B134C, 0, 0, 0);
    BattleEffectRegister(func_801B0FB4);
    D_801DD86C = targetMask;
    BattleEntityGetCenter(targetMask, &delta);
    delta.vy = -500;
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &casterPos);
    delta.vx -= casterPos.vx;
    delta.vy -= casterPos.vy;
    delta.vz -= casterPos.vz;
    effect = (FlameParticle*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0B38)];
    effect->StartFrame = callbackArg;
    effect->Offset = delta;
    effect->Height = 0x200;
    effect->Velocity = -56;
}
