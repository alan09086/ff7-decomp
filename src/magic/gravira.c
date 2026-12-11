//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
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
void func_801B06D4(void);

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    char pad04[4];
    SVECTOR Pos;
    SVECTOR Velocity;
    char pad18[8];
} ElecballData;
void func_801B0020(void);

void func_801B0B50(s32 targetMask, s32 callbackArg);
extern u_long gravira_texture_tim[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 CallbackArg;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ union {
        SVECTOR Velocity;
        SVECTOR Rotation;
    } u;
    /* 0x18 */ s16 DepthBias;
    /* 0x1A */ char pad1A[6];
} BerserkData; // size:0x20

extern BattleSpriteDesc D_801D0F14;
extern u8 D_801D0F40[2][0xF000];
extern void* D_801EEF40;
extern BerserkData g_BattleEffectSlots[];
extern u16 D_801D0F10[2];
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    char pad04[4];
    SVECTOR Pos;
    SVECTOR Rotation;
    s16 DepthBias;
    char pad1A[6];
} ElecballRingData;
extern BattleSpriteDesc D_801D0F24;
extern CVECTOR D_801D0F38;
extern u16 D_801D0F3C[2];

void func_801B0C10(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0C10(targetMask, callbackArg); }

void BattleAddDrawModePrim(u_long* ot, u16 tpage);

void func_801B0020(void) {
    BerserkData* effect;
    SpriteRenderDesc* desc;
    s32 depth;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    depth = BattleSetBillboardMatrix(&effect->Pos, 0xD00, 0)->t[2];
    if (depth > 0) {
        BattleAddDrawModePrim(&g_cDb->unk70[depth >> 4], 0x20);
        D_801D0F10[0] = effect->AnimationFrame;
        desc = (SpriteRenderDesc*)((u8*)D_801D0F10 - 8);
        D_801EEF40 = func_800D4D90(desc, g_cDb->unk70, 0xC, D_801EEF40);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 5) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0108(void) {
    ElecballData* effect;
    ElecballData* particle;

    effect = (ElecballData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        particle = (ElecballData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
        particle->Pos = effect->Pos;
        if (++effect->AnimationFrame >= 8) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B01E0(void) {
    BerserkData* effect;
    s32 frame;
    s16 scale;
    s32 depth;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale = -(effect->AnimationFrame * 0x3000) / 40 + 0x3000;
    frame = effect->AnimationFrame;
    if (frame < 0x14) {
        D_801D0F14.r = D_801D0F14.g = D_801D0F14.b = (frame << 7) / 20;
    } else if ((frame -= 0x14) < 0x14) {
        D_801D0F14.r = D_801D0F14.g = D_801D0F14.b = 0x80;
    } else {
        effect->StartFrame = -1;
        return;
    }
    depth = BattleSetBillboardMatrix(&effect->Pos, scale, effect->DepthBias)->t[2];
    if (depth > 0) {
        BattleAddDrawModePrim(&g_cDb->unk70[depth >> 4], 0x20);
        D_801EEF40 = BattleEffectSpriteAdd(&D_801D0F14, (u32**)g_cDb->unk70, 0xC, D_801EEF40);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

static void func_801B033C(void) {
    SVECTOR pos;
    char unused[8];
    MATRIX matrix;
    ElecballRingData* effect;
    s32 frame;
    s32 i;
    s16 nextFrame;

    effect = (ElecballRingData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        D_801D0F24.r = D_801D0F24.g = D_801D0F24.b = (frame * 128) / 5;
    } else if ((frame -= 5) < 15) {
        D_801D0F24.r = D_801D0F24.g = D_801D0F24.b = 128;
    } else if ((frame -= 15) >= 5) {
        effect->StartFrame = -1;
        return;
    } else {
        D_801D0F24.r = D_801D0F24.g = D_801D0F24.b = -(frame * 128) / 5 - 128;
    }
    for (i = 0; i < 16; i++) {
        pos.vx = (u32)(rsin(i << 8) * 125) >> 10;
        pos.vy = (u32)(rcos(i << 8) * 125) >> 10;
        pos.vz = 0;
        RotMatrixYXZ(&effect->Rotation, &matrix);
        ApplyMatrixSV(&matrix, &pos, &pos);
        pos.vx += effect->Pos.vx;
        pos.vy += effect->Pos.vy;
        pos.vz += effect->Pos.vz;
        BattleSetBillboardMatrix(&pos, 0x600, effect->DepthBias);
        D_801EEF40 = BattleEffectSpriteAdd(&D_801D0F24, (u32**)g_cDb->unk70, 0xC, D_801EEF40);
    }
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->Rotation.vx += 0x50;
        effect->Rotation.vy += 0x40;
        effect->Rotation.vz += 0x50;
        effect->AnimationFrame = nextFrame;
    }
}

void func_801B0558(void) {
    BerserkData* effect;
    SpriteRenderDesc* desc;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        D_801D0F38.r = D_801D0F38.g = D_801D0F38.b = (frame * 128) / 5;
    } else if ((frame -= 5) < 35) {
        D_801D0F38.r = D_801D0F38.g = D_801D0F38.b = 128;
    } else if ((frame -= 35) < 5) {
        D_801D0F38.r = D_801D0F38.g = D_801D0F38.b = -(frame * 128) / 5 - 128;
    } else {
        effect->StartFrame = -1;
        return;
    }
    D_801D0F3C[0] = effect->AnimationFrame % 12;
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, effect->DepthBias);
    desc = (SpriteRenderDesc*)((u8*)D_801D0F3C - 8);
    D_801EEF40 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EEF40);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B06D4(void) {
    SVECTOR pos;
    char pad[8]; // The original reserves an unused vector-sized local.
    BerserkData* effect;
    SVECTOR* particlePos;
    BerserkData* particle;
    s16 depthBias;
    s16 secondDepthBias;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0108)];
            particlePos = &particle->Pos;
            BattleGetPartPosition(effect->CallbackArg, g_BattleModels[effect->CallbackArg].boneIndices[0], particlePos);
            BattleGetPartPosition(effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &pos);
            particle->u.Velocity.vx = (pos.vx - particle->Pos.vx) / 8;
            particle->u.Velocity.vy = (pos.vy - particle->Pos.vy) / 8;
            particle->u.Velocity.vz = (pos.vz - particle->Pos.vz) / 8;
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(particlePos), 0x50);
        }
        if (effect->AnimationFrame == 8) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B01E0)];
            particlePos = &particle->Pos;
            BattleGetPartPosition(effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], particlePos);
            particle->DepthBias = -g_BattleModels[effect->TargetIndex].collisionRadius;
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(particlePos), 0x4B);
        }
        if (effect->AnimationFrame == 8) {
            BattleGetPartPosition(effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &pos);
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B033C)];
            particle->Pos = pos;
            depthBias = -g_BattleModels[effect->TargetIndex].collisionRadius;
            particle->u.Rotation.vx = particle->u.Rotation.vy = particle->u.Rotation.vz = 0;
            particle->DepthBias = depthBias;
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B033C)];
            particle->Pos = pos;
            secondDepthBias = -g_BattleModels[effect->TargetIndex].collisionRadius;
            particle->u.Rotation.vx = 0;
            particle->u.Rotation.vy = 0x400;
            particle->u.Rotation.vz = 0;
            particle->DepthBias = secondDepthBias;
        }
        if (effect->AnimationFrame == 8) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0558)];
            BattleGetPartPosition(
                effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &particle->Pos);
            particle->DepthBias = -g_BattleModels[effect->TargetIndex].collisionRadius;
        }
        if (effect->AnimationFrame == 8) {
            func_800D5774(effect->TargetIndex);
        }
        if (effect->AnimationFrame >= 8) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0B50(s32 target, s32 callbackArg) {
    ThunderData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B06D4)];
    effect->u.director.TargetIndex = target;
    effect->u.director.CallbackArg = callbackArg;
}

static void func_801B0BA4(void) {
    BerserkData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EEF40 = D_801D0F40[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B0C10(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(gravira_texture_tim, 0, 0, 0);
    BattleEffectRegister(func_801B0BA4);
    MagicAnimationRegister(targetMask, callbackArg, 8, func_801B0B50);
}
