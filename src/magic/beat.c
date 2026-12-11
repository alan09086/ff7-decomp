//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ union {
        s16 StartFrame;
        s16 TargetIndex;
    } u;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ char pad14[2];
    /* 0x16 */ s16 DepthBias;
    /* 0x18 */ char pad18[8];
} BeatData; // size:0x20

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
    u8 bytes[8];
} SVectorBlock;

typedef struct {
    SVECTOR rotation;
    MATRIX matrix;
} BeatParticleWork;

extern BeatParticleWork* D_801BD53C;

typedef struct {
    MATRIX Matrix;
    SVECTOR Rotation;
    VECTOR Scale;
} BeatTransform;

void func_801B03F0(void);

extern ThunderData g_BattleEffectSlots[];
extern void* D_801DD540;
extern u8 D_801BD540[2][MAGIC_PAGE_SIZE];
extern EffectModel D_801BB764;
extern SpriteRenderDesc D_801BD514;
extern BeatTransform* D_801BD520;
extern u_long D_801B0E70[];

void func_801B09E0(void);
void func_801B0DAC(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B0DAC(targetMask, callbackArg);
    return &D_801BB764;
}

void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
extern ModelRenderDesc D_801BD504;

void func_801B0028(void) {
    ThunderData* effect;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0xF) {
        if (frame == 0) {
            BattleFixedPointRampUpdateInit(0x800, 0xF);
        }
        D_801BD504.color = (-(frame << 0xB) / 15) + 0x1000;
    } else {
        frame -= 0xF;
        if (frame < 0x19) {
            D_801BD504.color = 0x800;
        } else {
            frame -= 0x19;
            if (frame < 0xF) {
                if (frame == 0) {
                    BattleFixedPointRampUpdateInit(0, 0xF);
                }
                D_801BD504.color = ((frame << 0xB) / 15) + 0x800;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    BattleSetBillboardMatrix(&effect->Pos, 0x800, (s32)effect->Scale);
    SetFarColor(0, 0, 0);
    D_801DD540 = func_800D29D4(&D_801BD504, (u32**)g_cDb->unk70, 0xC, D_801DD540);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B01BC(void) {
    ThunderData* effect;
    SVECTOR* rotVec;
    VECTOR* scaleVec;
    s32 frame;
    s32 targetIndex;
    s8 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        fade = (frame << 7) / 5;
        D_801BD514.color.r = D_801BD514.color.g = D_801BD514.color.b = fade;
        targetIndex = effect->TargetIndex;
    } else {
        frame -= 5;
        if (frame < 0x14) {
            *(s32*)&D_801BD514.color = 0x2E808080;
            targetIndex = effect->TargetIndex;
        } else {
            frame -= 0x14;
            if (frame < 5) {
                fade = (-(frame << 7) / 5) - 0x80;
                D_801BD514.color.r = D_801BD514.color.g = D_801BD514.color.b = fade;
                targetIndex = effect->TargetIndex + ((-effect->TargetIndex * frame) / 5);
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }

    rotVec = &D_801BD520->Rotation;
    rotVec->vx = 0;
    rotVec->vy = 0;
    rotVec->vz = (u16)effect->unk0C.vz;
    RotMatrixYXZ(rotVec, &D_801BD520->Matrix);
    scaleVec = &D_801BD520->Scale;
    scaleVec->vx = scaleVec->vy = scaleVec->vz = targetIndex;
    ScaleMatrix(&D_801BD520->Matrix, scaleVec);
    BattleSetMatrixPosition(&effect->Pos, effect->Scale, &D_801BD520->Matrix);
    SetRotMatrix(&D_801BD520->Matrix);
    SetTransMatrix(&D_801BD520->Matrix);
    D_801DD540 = func_800D4D90(&D_801BD514, (u32**)g_cDb->unk70, 0xC, D_801DD540);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x19) {
            effect->Pos.vy = (u16)effect->Pos.vy + 0x4B;
            effect->unk0C.vz = (u16)effect->unk0C.vz + 0x80;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B03F0(void) {
    ThunderData* effect;
    ThunderData* spawn;
    s16 animationFrame;
    s32 spawnCount;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (spawnCount = 0; spawnCount < 1; spawnCount++) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B01BC)];
            spawn->StartFrame = 0xA - (u16)effect->AnimationFrame;
            BattleGetPartPosition(
                effect->StartFrame, rand() % g_BattleModels[effect->StartFrame].numBones, &spawn->Pos);
            {
                s32 randomOffset = rand();
                s32 position = (u16)spawn->Pos.vx;
                position -= 100;
                randomOffset %= 200;
                spawn->Pos.vx = position + randomOffset;
            }
            {
                s32 randomOffset = rand();
                s32 position = (u16)spawn->Pos.vy;
                position -= 1975;
                randomOffset %= 200;
                spawn->Pos.vy = position + randomOffset;
            }
            {
                s32 randomOffset = rand();
                s32 position = (u16)spawn->Pos.vz;
                position -= 100;
                randomOffset %= 200;
                spawn->Pos.vz = position + randomOffset;
            }
            spawn->unk0C.vz = rand() & 0xFFF;
            spawn->TargetIndex = rand() % 0x400 + 0x400;
            spawn->Scale = (u16)effect->Scale;
        }
        animationFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animationFrame;
        if (animationFrame >= 0xA) {
            effect->StartFrame = -1;
        }
    }
}

extern u8 D_801BB418;
extern s16 D_801BD52C;

void func_801B0624(void) {
    ThunderData* effect;
    s16* frameSlot;
    s16 animationFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x1000, -0x100);
    frameSlot = &D_801BD52C;
    *frameSlot = (s16)(u16)effect->AnimationFrame / 2;
    D_801DD540 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)g_cDb->unk70, 0xC, D_801DD540);
    if (D_80062D98 == 0) {
        animationFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animationFrame;
        if (animationFrame / 2 >= D_801BB418) {
            effect->StartFrame = -1;
            return;
        }
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->unk0C.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->unk0C.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->unk0C.vz;
        effect->unk0C.vx = (s32)(effect->unk0C.vx * 3) >> 2;
        effect->unk0C.vy = ((s32)(effect->unk0C.vy * 7) >> 3) + 0x1E;
        effect->unk0C.vz = (s32)(effect->unk0C.vz * 3) >> 2;
    }
}

extern SpriteAnim D_801BB574;
extern SpriteAnim D_801BB66C;
extern SpriteRenderDesc D_801BD530;

void func_801B0778(void) {
    SpriteRenderDesc* desc;
    SpriteAnim* frames;
    ThunderData* effect;
    s16 animationFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->TargetIndex, effect->Scale);
    desc = &D_801BD530;
    frames = &D_801BB66C;
    if (effect->StartFrame == 0) {
        frames = &D_801BB574;
    }
    desc->frames = frames;
    D_801BD530.frameIndex = effect->AnimationFrame;
    D_801DD540 = func_800D4D90(desc, (u32**)g_cDb->unk70, 0xC, D_801DD540);
    if (D_80062D98 == 0) {
        animationFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = animationFrame;
        if (animationFrame >= (u8)D_801BD530.frames->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0858(void) {
    ThunderData* effect;
    ThunderData* newEffect;
    s16 targetIndex;
    s16 animationFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0778)];
        newEffect->StartFrame = (u16)effect->AnimationFrame & 1;
        newEffect->Pos.vx = (u16)effect->Pos.vx + ((s32)(rsin((s32)effect->unk0C.vy) * effect->Scale) >> 0xC);
        newEffect->Pos.vy = ((u16)effect->Pos.vy + (rand() % 100)) - 0x32;
        newEffect->Pos.vz = (u16)effect->Pos.vz + ((s32)(rcos((s32)effect->unk0C.vy) * effect->Scale) >> 0xC);
        targetIndex = rand() % 0x1000 + 0x1000;
        newEffect->TargetIndex = targetIndex;
        newEffect->Scale = (s16)((s32)-((s32)(targetIndex << 0x10) >> 0xC) >> 9);
        effect->Pos.vy = (u16)effect->Pos.vy - 0x28;
        effect->unk0C.vy = (u16)effect->unk0C.vy + 0x280;
        animationFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animationFrame;
        if (animationFrame >= 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B09E0(void) {
    ThunderData* effect;
    ThunderData* child;
    s32 speed;
    s16 frame;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame == 0x38) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0028)];
            child->Pos.vx = (u16)effect->Pos.vx;
            child->Pos.vy = 0;
            child->Pos.vz = (u16)effect->Pos.vz;
            child->Scale = (u16)effect->Scale;
            if (effect->AnimationFrame == frame) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B03F0)];
                child->StartFrame = (u16)effect->StartFrame;
                child->Scale = (u16)effect->Scale;
            }
        }
        if (effect->AnimationFrame == 0x61) {
            for (i = 0; i < 20; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0624)];
                *(SVectorBlock*)&child->Pos = *(SVectorBlock*)&effect->Pos;
                D_801BD53C->rotation.vx = 0;
                D_801BD53C->rotation.vy = rand() & 0xFFF;
                D_801BD53C->rotation.vz = -((rand() % 0x100) + 0x200);
                RotMatrixYXZ(&D_801BD53C->rotation, &D_801BD53C->matrix);
                speed = rand();
                D_801BD53C->rotation.vy = 0;
                D_801BD53C->rotation.vz = 0;
                D_801BD53C->rotation.vx = (speed % 0xC8) + 0x12C;
                ApplyMatrixSV(&D_801BD53C->matrix, &D_801BD53C->rotation, &child->unk0C);
            }
            func_800D5774(effect->StartFrame);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0C00(s32 target, s32 callbackArg) {
    BeatData* effect;

    effect = (BeatData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B09E0)];
    effect->u.TargetIndex = target;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->DepthBias = -g_BattleModels[target].collisionRadius;
}

void func_801B0CA0(void) {
    BeatData* effect;

    effect = (BeatData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 5) {
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->Pos), 0x15);
        } else if (effect->AnimationFrame == 56) {
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->Pos), 0x11E);
            effect->u.StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B0D4C(void) {
    ThunderData* data;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801DD540 = D_801BD540[data->AnimationFrame];
    data->AnimationFrame = data->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        data->StartFrame = -1;
    }
}

void func_801B0DAC(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B0E70, 0, 0, 0);
    BattleEffectRegister(func_801B0D4C);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B0C00);
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0],
                          &g_BattleEffectSlots[BattleEffectRegister(func_801B0CA0)].Pos);
}
