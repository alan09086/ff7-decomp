//! PSYQ=3.3 CC1=2.7.2

#include "common.h"

#include "../battle/battle.h"
#include <psxsdk/inline_c.h>
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ s16 HeightOffset;
    /* 0x12 */ s16 HeightOffsetStep;
    /* 0x14 */ s16 SpawnIndex;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} Lv5DeathData;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Scale;
    /* 0x16 */ s16 DepthBias;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 Rotation;
    /* 0x1C */ s16 FrameIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000Data; // size:0x20
extern char D_801D4F6C[];
extern char D_801E0F6C[];
extern void* D_801ECF6C;
extern Lv5DeathData* D_801ECF70;
void func_801B39A8();
extern Lv5DeathData g_BattleEffectSlots[];
extern s32 D_801ECF74;
extern SVECTOR D_801ECF7C;
extern s32 D_801ECF78;
extern s8 D_800FAFDC;
extern u_long D_801B3A98[];
extern s32 D_801EF50C[];
extern s32 D_801EF534;
extern s32 D_801D3D68[];
extern s32 D_801D4F18[];
extern SpriteRenderDesc D_801D4F48;
void func_801B2A4C(void);
typedef struct {
    /* 0x00 */ s16 Active;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u16 Scale;
} Wep4Particle; // size:0x18
extern Wep4Particle D_801ECF8C[][100];
extern SVECTOR D_801ECF84;
extern SpriteRenderDesc D_801D4F3C;
extern SpriteRenderDesc D_801D4F30;
extern SpriteRenderDesc D_801D4F24;
extern SVECTOR D_801EF538[];
extern SVECTOR D_801EF588[];
extern u8 D_801EF5D8[];
extern s32 D_801D4F54[];
extern s32 D_801D4F60[];
void func_800D5138(s32 divisor);
void BattleFixedPointRampReconfigure(s32 divisor);

static void func_801B0000(void) {
    D_801ECF6C = g_dbIndex == 0 ? D_801D4F6C : D_801E0F6C;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801ECF70 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B39A8(targetMask, callbackArg); }

void func_801B0074(s16 actor, s16* minY, s16* maxY) {
    SVECTOR pos;
    s32 i;
    s32 min = 0x7FFF;
    s32 max = -0x8000;

    for (i = 0; i < g_BattleModels[actor].numBones; i++) {
        BattleGetPartPosition(actor, i, &pos);
        if (pos.vy < min) {
            min = pos.vy;
        }
        max = (max > pos.vy) ? max : pos.vy;
    }
    *minY = min;
    *maxY = max;
}

void func_801B0178(void) {
    SVECTOR offset;
    SVECTOR rotatedOffset;
    SVECTOR translation;
    MATRIX matrix;
    Lv5DeathData* effect;
    s32 modelIndex;
    u16 landingY;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        modelIndex = effect->unk1C;
        if (effect->AnimationFrame == 0) {
            D_801EF538[modelIndex] = g_BattleModels[modelIndex].rootTrans;
            D_801EF588[modelIndex] = g_BattleModels[modelIndex].rootRot;
            D_801EF5D8[modelIndex] = g_BattleModels[modelIndex].specialFlags;
            g_BattleModels[modelIndex].specialFlags |= 0x11;
            func_801B0074(modelIndex, (s16*)&effect->Scale, &offset.vx);
            BattleGetPartPosition(modelIndex, g_BattleModels[modelIndex].boneIndices[0], &effect->Pos);
            effect->SpawnIndex = rand() % 180 + 168;
            effect->unk16 = rand() % 208 + 150;
            effect->unk18 = -(rand() % 200 + 550);
            effect->unk1A = rand() % 14 + 34;
            effect->HeightOffsetStep = D_801EF538[modelIndex].vy;
            effect->AnimationFrame++;
        } else {
            effect->HeightOffsetStep += effect->unk18;
            effect->unk18 += effect->unk1A;
            effect->unk1A += effect->unk1A >> 4;
            g_BattleModels[modelIndex].rootRot.vx += effect->SpawnIndex;
            g_BattleModels[modelIndex].rootRot.vz += effect->unk16;
            RotMatrixYXZ(&((BattleModelSub*)&g_BattleModels[modelIndex].stageMatrix)->rot, &matrix);
            offset.vx = effect->Pos.vx - D_801EF538[modelIndex].vx;
            offset.vy = effect->Pos.vy - D_801EF538[modelIndex].vy;
            offset.vz = effect->Pos.vz - D_801EF538[modelIndex].vz;
            ApplyMatrixSV(&matrix, &offset, &rotatedOffset);
            translation.vx = D_801EF538[modelIndex].vx + offset.vx - rotatedOffset.vx;
            translation.vy =
                effect->HeightOffsetStep + (D_801EF538[modelIndex].vy + offset.vy - rotatedOffset.vy) - effect->Pos.vy;
            translation.vz = D_801EF538[modelIndex].vz + offset.vz - rotatedOffset.vz;
            if (effect->HeightOffsetStep < D_801EF538[modelIndex].vy) {
                if (effect->SpawnIndex != 0) {
                    g_BattleModels[modelIndex].rootTrans = translation;
                }
            } else {
                if (effect->SpawnIndex != 0 && effect->unk16 != 0) {
                    g_BattleModels[modelIndex].rootTrans = D_801EF538[modelIndex];
                    landingY = effect->Pos.vy;
                    g_BattleModels[modelIndex].rootRot.vx = 0x800;
                    g_BattleModels[modelIndex].rootTrans.vy = landingY;
                    g_BattleModels[modelIndex].rootRot.vy = ((u16)effect->SpawnIndex + (u16)effect->unk16) * 4;
                    g_BattleModels[modelIndex].rootRot.vz = 0;
                    effect->unk16 = 0;
                    effect->SpawnIndex = 0;
                    func_800D5774(modelIndex);
                }
            }
            if (effect->AnimationFrame >= 30) {
                g_BattleModels[modelIndex].rootTrans = D_801EF538[modelIndex];
                g_BattleModels[modelIndex].rootRot = D_801EF588[modelIndex];
                if (!(D_801EF5D8[modelIndex] & 0x10)) {
                    g_BattleModels[modelIndex].specialFlags &= ~0x10;
                }
                if (!(D_801EF5D8[modelIndex] & 1)) {
                    g_BattleModels[modelIndex].specialFlags &= ~1;
                }
                effect->StartFrame = -1;
            }
            effect->AnimationFrame++;
        }
    }
}

void func_801B08D0(void) {
    SVECTOR rot;
    MATRIX matrix;
    s32 pad[8];
    VECTOR scale;
    Lv5DeathData* effect;
    s32* model;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = effect->Scale;
    rot.vy = 0;
    rot.vz = effect->HeightOffset;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->SpawnIndex;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    model = D_801D4F18[effect->unk18];
    ((ModelRenderDesc*)0x1F800000)->color = 0x80;
    ((ModelRenderDesc*)0x1F800000)->flags = 0;
    ((ModelRenderDesc*)0x1F800000)->uvOffset = 0;
    ((ModelRenderDesc*)0x1F800000)->tpage = 0x20;
    ((ModelRenderDesc*)0x1F800000)->clut = 0;
    ((ModelRenderDesc*)0x1F800000)->model = model;
    if (effect->AnimationFrame >= effect->unk1E) {
        ((ModelRenderDesc*)0x1F800000)->flags = 8;
        ((ModelRenderDesc*)0x1F800000)->color = 0x80 - ((effect->AnimationFrame - effect->unk1E) * 0x15);
    }
    D_801ECF6C = func_800D29D4((ModelRenderDesc*)0x1F800000, g_cDb->unk70, 0xC, D_801ECF6C);
    if (effect->AnimationFrame >= effect->unk1C) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vy += effect->u.TargetIndex;
        effect->u.TargetIndex += effect->HeightOffsetStep;
        if (effect->u.TargetIndex >= -49) {
            effect->u.TargetIndex = -50;
        } else {
            effect->HeightOffsetStep += effect->HeightOffsetStep >> 4;
        }
        effect->Scale += effect->unk16;
        effect->HeightOffset += effect->unk1A;
        effect->AnimationFrame++;
    }
}

void func_801B0B0C(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->unk1C > 0) {
        if (D_80062D98 == 0) {
            effect->unk1C--;
        }
    } else {
        rot.vx = 0;
        rot.vy = effect->Scale;
        rot.vz = 0;
        RotMatrix(&rot, &matrix);
        matrix.t[0] = effect->Pos.vx;
        matrix.t[1] = effect->Pos.vy;
        matrix.t[2] = effect->Pos.vz;
        scale.vx = scale.vz = effect->SpawnIndex;
        scale.vy = effect->unk18;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        desc = (ModelRenderDesc*)0x1F800000;
        desc->model = D_801D3D68;
        desc->flags = MODEL_SEMI_TRANS;
        desc->color = 0x80;
        desc->uvOffset = 0;
        desc->tpage = 0x20;
        desc->clut = 0;
        if (effect->AnimationFrame >= 0xC) {
            desc->color = 0x80 - ((effect->AnimationFrame - 0xC) * 0x10);
        }
        D_801ECF6C = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801ECF6C);
        if (effect->AnimationFrame >= 0x14) {
            effect->StartFrame = -1;
        }
        if (D_80062D98 == 0) {
            effect->Scale += (u16)effect->u.TargetIndex;
            effect->unk18 = (u16)effect->unk18 + (u16)effect->unk1A;
            effect->unk1A -= (s16)effect->unk1A / 2;
            if (effect->unk18 < 0) {
                effect->unk18 = 0;
            }
            effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        }
    }
}

void func_801B0D1C(void) {
    SVECTOR vertices[6];
    s32 depth[2];
    POLY_G4* primitive;
    POLY_G4* next;
    s32 packetLength;
    s32 packetCode;
    Lv5DeathData* effect;
    s32 depthIndex;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    vertices[0].vx = vertices[2].vx = vertices[4].vx =
        (u16)effect->Pos.vx - ((s32)((u16)effect->SpawnIndex << 16) >> 17);
    vertices[1].vx = vertices[3].vx = vertices[5].vx =
        (u16)effect->Pos.vx + ((s32)((u16)effect->SpawnIndex << 16) >> 17);
    vertices[0].vy = vertices[1].vy = (u16)effect->Pos.vy;
    vertices[3].vy = 0;
    vertices[2].vy = 0;
    vertices[4].vy = vertices[5].vy = (u16)effect->Pos.vy - 0x1F4;
    vertices[0].vz = vertices[1].vz = vertices[2].vz = vertices[3].vz = vertices[4].vz = vertices[5].vz =
        (u16)effect->Pos.vz;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    primitive = D_801ECF6C;
    next = primitive + 1;
    gte_ldv3(&vertices[0], &vertices[1], &vertices[2]);
    gte_rtpt();
    gte_stsxy3(&primitive->x0, &primitive->x1, &primitive->x2);
    gte_stszotz(&depth[0]);
    depthIndex = depth[0] >> 2;
    if (depthIndex > 0) {
        gte_ldv3(&vertices[3], &vertices[4], &vertices[5]);
        gte_rtpt();
        gte_stsxy3(&primitive->x3, &next->x0, &next->x1);
        packetLength = 8;
        packetCode = 0x3A;
        *(s32*)&primitive->r0 = 0x70A060;
        *(s32*)&primitive->r1 = 0x70A060;
        *(s32*)&next->r2 = 0x70A060;
        *(s32*)&next->r3 = 0x70A060;
        *(s32*)&primitive->r2 = 0x305020;
        *(s32*)&primitive->r3 = 0x305020;
        setlen(primitive, packetLength);
        *(s32*)&next->r0 = 0;
        *(s32*)&next->r1 = 0;
        setcode(primitive, packetCode);
        *(s32*)&next->x2 = *(s32*)&primitive->x0;
        *(s32*)&next->x3 = *(s32*)&primitive->x1;
        addPrim(&g_cDb->unk70[depthIndex], primitive);
        setlen(next, packetLength);
        setcode(next, packetCode);
        addPrim(&g_cDb->unk70[depthIndex], next);
        next++;
    }
    D_801ECF6C = next;
    if (effect->AnimationFrame >= 0x1A) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= effect->unk18) {
            effect->SpawnIndex -= effect->unk1A;
            effect->unk1A += effect->unk1A >> 5;
            if (effect->SpawnIndex < 2) {
                effect->SpawnIndex = 2;
            }
            effect->Pos.vx += effect->unk16;
            effect->unk16 += effect->unk16 >> 5;
        }
        effect->AnimationFrame++;
    }
}

void func_801B1044(void) {
    SVECTOR vertices[6];
    s32 depth[2];
    POLY_G4* primitive;
    POLY_G4* next;
    s32 packetLength;
    s32 packetCode;
    Lv5DeathData* effect;
    s32 depthIndex;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    vertices[0].vx = vertices[2].vx = vertices[4].vx =
        (u16)effect->Pos.vx - ((s32)((u16)effect->SpawnIndex << 16) >> 17);
    vertices[1].vx = vertices[3].vx = vertices[5].vx =
        (u16)effect->Pos.vx + ((s32)((u16)effect->SpawnIndex << 16) >> 17);
    vertices[0].vy = vertices[1].vy = (u16)effect->Pos.vy;
    vertices[3].vy = 0;
    vertices[2].vy = 0;
    vertices[4].vy = vertices[5].vy = (u16)effect->Pos.vy - 0x1F4;
    vertices[0].vz = vertices[1].vz = vertices[2].vz = vertices[3].vz = vertices[4].vz = vertices[5].vz =
        (u16)effect->Pos.vz;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    primitive = D_801ECF6C;
    next = primitive + 1;
    gte_ldv3(&vertices[0], &vertices[1], &vertices[2]);
    gte_rtpt();
    gte_stsxy3(&primitive->x0, &primitive->x1, &primitive->x2);
    gte_stszotz(&depth[0]);
    depthIndex = depth[0] >> 2;
    if (depthIndex > 0) {
        gte_ldv3(&vertices[3], &vertices[4], &vertices[5]);
        gte_rtpt();
        gte_stsxy3(&primitive->x3, &next->x0, &next->x1);
        packetLength = 8;
        packetCode = 0x3A;
        *(s32*)&primitive->r0 = 0xB07070;
        *(s32*)&primitive->r1 = 0xB07070;
        *(s32*)&next->r2 = 0xB07070;
        *(s32*)&next->r3 = 0xB07070;
        *(s32*)&primitive->r2 = 0x603030;
        *(s32*)&primitive->r3 = 0x603030;
        setlen(primitive, packetLength);
        *(s32*)&next->r0 = 0;
        *(s32*)&next->r1 = 0;
        setcode(primitive, packetCode);
        *(s32*)&next->x2 = *(s32*)&primitive->x0;
        *(s32*)&next->x3 = *(s32*)&primitive->x1;
        addPrim(&g_cDb->unk70[depthIndex], primitive);
        setlen(next, packetLength);
        setcode(next, packetCode);
        addPrim(&g_cDb->unk70[depthIndex], next);
        next++;
    }
    D_801ECF6C = next;
    if (effect->AnimationFrame >= 0x1A) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= effect->unk18) {
            effect->SpawnIndex = (u16)effect->SpawnIndex - (u16)effect->unk1A;
            {
                u16 step = effect->unk1A;
                effect->unk1A = step + ((s16)step >> 5);
            }
            if (effect->SpawnIndex < 2) {
                effect->SpawnIndex = 2;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1348(void) {
    SVECTOR vertices[6];
    s32 depth[2];
    POLY_G4* primitive;
    POLY_G4* next;
    s32 depthIndex;
    s32 packetLength;
    s32 packetCode;
    Lv5DeathData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    vertices[0].vx = vertices[2].vx = vertices[4].vx =
        (u16)effect->Pos.vx - ((s32)((u16)effect->SpawnIndex << 16) >> 17);
    vertices[1].vx = vertices[3].vx = vertices[5].vx =
        (u16)effect->Pos.vx + ((s32)((u16)effect->SpawnIndex << 16) >> 17);
    vertices[0].vy = vertices[1].vy = (u16)effect->Pos.vy;
    vertices[3].vy = 0;
    vertices[2].vy = 0;
    vertices[4].vy = vertices[5].vy = (u16)effect->Pos.vy - 0x190;
    vertices[0].vz = vertices[1].vz = vertices[2].vz = vertices[3].vz = vertices[4].vz = vertices[5].vz =
        (u16)effect->Pos.vz;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    primitive = D_801ECF6C;
    next = primitive + 1;
    gte_ldv3(&vertices[0], &vertices[1], &vertices[2]);
    gte_rtpt();
    gte_stsxy3(&primitive->x0, &primitive->x1, &primitive->x2);
    gte_stszotz(&depth[0]);
    depthIndex = depth[0] >> 2;
    if (depthIndex > 0) {
        gte_ldv3(&vertices[3], &vertices[4], &vertices[5]);
        gte_rtpt();
        gte_stsxy3(&primitive->x3, &next->x0, &next->x1);
        packetLength = 8;
        packetCode = 0x3A;
        *(s32*)&primitive->r0 = 0xB0B0B0;
        *(s32*)&primitive->r1 = 0xB0B0B0;
        *(s32*)&next->r2 = 0xB0B0B0;
        *(s32*)&next->r3 = 0xB0B0B0;
        *(s32*)&primitive->r2 = 0x707070;
        *(s32*)&primitive->r3 = 0x707070;
        setlen(primitive, packetLength);
        *(s32*)&next->r0 = 0;
        *(s32*)&next->r1 = 0;
        setcode(primitive, packetCode);
        *(s32*)&next->x2 = *(s32*)&primitive->x0;
        *(s32*)&next->x3 = *(s32*)&primitive->x1;
        addPrim(&g_cDb->unk70[depthIndex], primitive);
        setlen(next, packetLength);
        setcode(next, packetCode);
        addPrim(&g_cDb->unk70[depthIndex], next);
        next++;
    }
    D_801ECF6C = next;
    if (effect->AnimationFrame >= 0x1E) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= effect->unk18) {
            effect->SpawnIndex = (u16)effect->SpawnIndex - (u16)effect->unk1A;
            {
                u16 step = effect->unk1A;
                effect->unk1A = step + ((s16)step >> 4);
            }
            if (effect->SpawnIndex < 2) {
                effect->SpawnIndex = 2;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B164C(void) {
    Lv5DeathData* effect;
    Wep4Particle* particles;
    Wep4Particle* drawParticle;
    Wep4Particle* freeParticle;
    SVECTOR part8;
    SVECTOR part10;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    s32 depthOffset;
    s32 freeIndex;
    s32 i;
    s32 spawnCount;
    s32 spawnedCount;
    s32 scaleMultiplier;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    particles = D_801ECF8C[effect->unk1C];
    BattleGetPartPosition(D_801ECF78, 8, &part8);
    BattleGetPartPosition(D_801ECF78, 10, &part10);
    rotation.vx = 0;
    rotation.vy = 0x800;
    rotation.vz = 0;
    i = 0;
    do {
        drawParticle = &particles[i];
        if (drawParticle->Active != 0) {
            D_801D4F24.frameIndex = (u16)drawParticle->AnimationFrame;
            depthOffset = drawParticle->Velocity.vz;
            if (depthOffset & 1) {
                drawParticle->Pos.vz = D_801ECF84.vz + depthOffset;
            } else {
                drawParticle->Pos.vz = D_801ECF84.vz - depthOffset;
            }
            RotMatrix(&rotation, &matrix);
            scale.vx = scale.vy = scale.vz = (s16)drawParticle->Scale;
            ScaleMatrix(&matrix, &scale);
            BattleSetMatrixPosition(&drawParticle->Pos, -((s16)drawParticle->Scale >> 3), &matrix);
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            D_801ECF6C = func_800D4D90(&D_801D4F24, (u32**)g_cDb->unk70, 0xC, D_801ECF6C);
            if (D_80062D98 == 0) {
                drawParticle->Pos.vx += drawParticle->Velocity.vx;
                drawParticle->Pos.vy += drawParticle->Velocity.vy;
                drawParticle->Velocity.vx -= drawParticle->Velocity.vx >> 3;
                drawParticle->Velocity.vy -= drawParticle->Velocity.vy >> 3;
                if (drawParticle->AnimationFrame >= 7) {
                    drawParticle->Active = 0;
                }
                drawParticle->AnimationFrame = (u16)drawParticle->AnimationFrame + 1;
            }
        }
        i++;
    } while ((s32)&particles[i] < (s32)(particles + 100));

    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 0x76) {
            effect->StartFrame = -1;
        }
        if ((u32)((u16)effect->AnimationFrame - 0x20) < 0x50) {
            spawnCount = ((s32)(u16)effect->AnimationFrame << 16) >> 20;
            scaleMultiplier = 0x1900;
            if (spawnCount == 0) {
                spawnCount = 1;
            }
            if (spawnCount >= 2) {
                spawnCount = 2;
            }
            for (spawnedCount = 0; spawnedCount < spawnCount; spawnedCount++) {
                for (freeIndex = 0, freeParticle = particles; freeIndex < 100; freeIndex++, freeParticle++) {
                    if (freeParticle->Active == 0) {
                        break;
                    }
                }
                if (freeIndex >= 100) {
                    break;
                }

                particles[freeIndex].Active = 1;
                particles[freeIndex].AnimationFrame = 0;
                particles[freeIndex].Pos.vx = (s16)(part8.vx + 0x2BC) - (rand() % 1100);
                particles[freeIndex].Pos.vy = (s16)(part8.vy - 0x384) + (rand() % 1400);
                particles[freeIndex].Pos.vz = (rand() % 1000) + 0x2BC;
                particles[freeIndex].Velocity.vx = -((rand() % 55) + 0x1E);
                particles[freeIndex].Velocity.vy = (rand() % 40) + 0x1C;
                particles[freeIndex].Scale = (u16)((scaleMultiplier * ((rand() % 2816) + 0xB00)) >> 12);
            }
            for (spawnedCount = 0; spawnedCount < spawnCount; spawnedCount++) {
                for (freeIndex = 0, freeParticle = particles; freeIndex < 100; freeIndex++, freeParticle++) {
                    if (freeParticle->Active == 0) {
                        break;
                    }
                }
                if (freeIndex >= 100) {
                    break;
                }

                particles[freeIndex].Active = 1;
                particles[freeIndex].AnimationFrame = 0;
                particles[freeIndex].Pos.vx = part10.vx - (rand() % 2100) + 0x7D0;
                particles[freeIndex].Pos.vy = (s16)(part10.vy - 0x258) + (rand() % 1200);
                particles[freeIndex].Pos.vz = (rand() % 900) + 0x2BC;
                particles[freeIndex].Velocity.vx = -((rand() % 105) + 0x3C);
                particles[freeIndex].Velocity.vy = (rand() % 40) + 0x1C;
                particles[freeIndex].Scale = (u16)((scaleMultiplier * ((rand() % 0x800) + 0xA00)) >> 12);
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1CE0(void) {
    Lv5DeathData* effect;
    Wep4Particle* particles;
    Wep4Particle* drawParticle;
    Wep4Particle* freeParticle;
    SVECTOR part15;
    SVECTOR part17;
    s32 depthOffset;
    s32 i;
    s32 freeIndex;
    s32 spawnCount;
    s32 spawnedCount;
    s32 scaleMultiplier;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    particles = D_801ECF8C[effect->unk1C];
    BattleGetPartPosition(D_801ECF78, 0x15, &part15);
    BattleGetPartPosition(D_801ECF78, 0x17, &part17);
    i = 0;
    do {
        drawParticle = &particles[i];
        if (drawParticle->Active != 0) {
            D_801D4F30.frameIndex = (u16)drawParticle->AnimationFrame;
            depthOffset = drawParticle->Velocity.vz;
            if (depthOffset & 1) {
                drawParticle->Pos.vz = D_801ECF84.vz + depthOffset;
            } else {
                drawParticle->Pos.vz = D_801ECF84.vz - depthOffset;
            }
            BattleSetBillboardMatrix(&drawParticle->Pos, (s16)drawParticle->Scale, -((s16)drawParticle->Scale >> 3));
            D_801ECF6C = func_800D4D90(&D_801D4F30, (u32**)g_cDb->unk70, 0xC, D_801ECF6C);
            if (D_80062D98 == 0) {
                drawParticle->Pos.vx += drawParticle->Velocity.vx;
                drawParticle->Pos.vy += drawParticle->Velocity.vy;
                drawParticle->Velocity.vx -= drawParticle->Velocity.vx >> 3;
                drawParticle->Velocity.vy -= drawParticle->Velocity.vy >> 3;
                if (drawParticle->AnimationFrame >= 7) {
                    drawParticle->Active = 0;
                }
                drawParticle->AnimationFrame = (u16)drawParticle->AnimationFrame + 1;
            }
        }
        i++;
    } while ((s32)&particles[i] < (s32)(particles + 100));

    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 0x76) {
            effect->StartFrame = -1;
        }
        if ((u32)((u16)effect->AnimationFrame - 0x20) < 0x50) {
            spawnCount = ((s32)(u16)effect->AnimationFrame << 16) >> 20;
            scaleMultiplier = 0x1900;
            if (spawnCount == 0) {
                spawnCount = 1;
            }
            if (spawnCount >= 2) {
                spawnCount = 2;
            }
            for (spawnedCount = 0; spawnedCount < spawnCount; spawnedCount++) {
                for (freeIndex = 0, freeParticle = particles; freeIndex < 100; freeIndex++, freeParticle++) {
                    if (freeParticle->Active == 0) {
                        break;
                    }
                }
                if (freeIndex >= 100) {
                    break;
                }
                particles[freeIndex].Active = 1;
                particles[freeIndex].AnimationFrame = 0;
                particles[freeIndex].Pos.vx = (s16)(part15.vx - 0x2BC) + (rand() % 1100);
                particles[freeIndex].Pos.vy = (s16)(part15.vy - 0x384) + (rand() % 1400);
                particles[freeIndex].Pos.vz = (rand() % 1000) + 0x2BC;
                particles[freeIndex].Velocity.vx = (rand() % 55) + 0x1E;
                particles[freeIndex].Velocity.vy = (rand() % 40) + 0x1C;
                particles[freeIndex].Scale = (u16)((scaleMultiplier * ((rand() % 2816) + 0xB00)) >> 12);
            }
            for (spawnedCount = 0; spawnedCount < spawnCount; spawnedCount++) {
                for (freeIndex = 0, freeParticle = particles; freeIndex < 100; freeIndex++, freeParticle++) {
                    if (freeParticle->Active == 0) {
                        break;
                    }
                }
                if (freeIndex >= 100) {
                    break;
                }
                particles[freeIndex].Active = 1;
                particles[freeIndex].AnimationFrame = 0;
                particles[freeIndex].Pos.vx = part17.vx + (rand() % 2100) - 0x7D0;
                particles[freeIndex].Pos.vy = (s16)(part17.vy - 0x258) + (rand() % 1200);
                particles[freeIndex].Pos.vz = (rand() % 900) + 0x2BC;
                particles[freeIndex].Velocity.vx = (rand() % 105) + 0x3C;
                particles[freeIndex].Velocity.vy = (rand() % 40) + 0x1C;
                particles[freeIndex].Scale = (u16)((scaleMultiplier * ((rand() % 0x800) + 0xA00)) >> 12);
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2320(void) {
    Lv5DeathData* effect;
    Wep4Particle* particles;
    Wep4Particle* drawParticle;
    Wep4Particle* freeParticle;
    s32 i;
    s32 freeIndex;
    s32 frame;
    s32 spawnCount;
    s32 spawnedCount;
    s32 scaleMultiplier;

    i = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    particles = D_801ECF8C[effect->unk1C];
    for (; i < 100; i++) {
        drawParticle = &particles[i];
        if (drawParticle->Active != 0) {
            D_801D4F3C.frameIndex = (u16)drawParticle->AnimationFrame;
            BattleSetBillboardMatrix(
                &drawParticle->Pos, (s16)drawParticle->Scale, -((s32)(s16)drawParticle->Scale >> 3));
            D_801ECF6C = func_800D4D90(&D_801D4F3C, (u32**)g_cDb->unk70, 0xC, D_801ECF6C);
            if (D_80062D98 == 0) {
                drawParticle->Pos.vx += drawParticle->Velocity.vx;
                drawParticle->Pos.vy += drawParticle->Velocity.vy;
                drawParticle->Pos.vz += drawParticle->Velocity.vz;
                drawParticle->Velocity.vx -= drawParticle->Velocity.vx >> 4;
                drawParticle->Velocity.vy -= drawParticle->Velocity.vy >> 4;
                drawParticle->Velocity.vz -= drawParticle->Velocity.vz >> 4;
                if (drawParticle->AnimationFrame >= 0xF) {
                    drawParticle->Active = 0;
                }
                drawParticle->AnimationFrame = (u16)drawParticle->AnimationFrame + 1;
            }
        }
    }

    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 0x5B) {
            effect->StartFrame = -1;
        }
        frame = (u16)effect->AnimationFrame;
        if ((u32)(frame - 1) < 0x4C) {
            spawnCount = ((s32)(u16)frame << 16) >> 19;
            scaleMultiplier = 0x1900;
            if (spawnCount == 0) {
                spawnCount = 1;
            }
            if (spawnCount >= 3) {
                spawnCount = 3;
            }
            for (spawnedCount = 0; spawnedCount < spawnCount; spawnedCount++) {
                for (freeIndex = 0, freeParticle = particles; freeIndex < 100; freeIndex++, freeParticle++) {
                    if (freeParticle->Active == 0) {
                        break;
                    }
                }
                if (freeIndex >= 100) {
                    break;
                }
                particles[freeIndex].Active = 1;
                particles[freeIndex].AnimationFrame = 0;
                particles[freeIndex].Pos.vx = (s16)((rand() % 2600) + 0x190);
                particles[freeIndex].Pos.vy = D_801ECF84.vy - 0x190;
                particles[freeIndex].Pos.vz = (s16)(D_801ECF84.vz - 0x96) + (rand() % 300);
                particles[freeIndex].Velocity.vx = (s16)((rand() % 55) + 0x1E);
                particles[freeIndex].Velocity.vy = (s16)((rand() % 80) + 0xA0);
                particles[freeIndex].Velocity.vz = (s16)-((rand() % 60) + 0x14);
                particles[freeIndex].Scale = (s16)((scaleMultiplier * ((rand() % 0x800) + 0xB00)) >> 12);
            }
            for (spawnedCount = 0; spawnedCount < spawnCount; spawnedCount++) {
                for (freeIndex = 0, freeParticle = particles; freeIndex < 100; freeIndex++, freeParticle++) {
                    if (freeParticle->Active == 0) {
                        break;
                    }
                }
                if (freeIndex >= 100) {
                    break;
                }
                particles[freeIndex].Active = 1;
                particles[freeIndex].AnimationFrame = 0;
                particles[freeIndex].Pos.vx = (s16)-((rand() % 2600) + 0x190);
                particles[freeIndex].Pos.vy = D_801ECF84.vy - 0x190;
                particles[freeIndex].Pos.vz = (s16)(D_801ECF84.vz + 0x96) - (rand() % 300);
                particles[freeIndex].Velocity.vx = (s16)-((rand() % 55) + 0x1E);
                particles[freeIndex].Velocity.vy = (s16)((rand() % 80) + 0xA0);
                particles[freeIndex].Velocity.vz = (s16)((rand() % 60) + 0x14);
                particles[freeIndex].Scale = (s16)((scaleMultiplier * ((rand() % 0x800) + 0xB00)) >> 12);
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2918(void) {
    Hari1000Data* effect;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D4F48.frameIndex = (u16)effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, -(effect->Scale >> 3));
    D_801ECF6C = func_800D4D90(&D_801D4F48, (u_long**)g_cDb->unk70, 12, D_801ECF6C);
    if (effect->AnimationFrame >= 15) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        effect->Velocity.vx -= effect->Velocity.vx >> 4;
        effect->Velocity.vy -= effect->Velocity.vy >> 4;
        effect->Velocity.vz -= effect->Velocity.vz >> 4;
    }
}

void func_801B2A4C(void) {
    SVECTOR pos;
    Lv5DeathData* effect;
    Lv5DeathData* child;
    Lv5DeathData* particle;
    s32 distance;
    s32 width;
    s32 value;
    s32 diameter;
    s32 count;
    s32 remaining;
    s16 startFrame;
    s16 randomFrame;
    s32 particleScale;

    BattleGetPartPosition(D_801ECF78, g_BattleModels[D_801ECF78].boneIndices[0], &D_801ECF84);
    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2320)];
            child->unk1C = effect->unk1C;
            effect->unk1C++;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1CE0)];
            child->unk1C = effect->unk1C;
            effect->unk1C++;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B164C)];
            child->unk1C = effect->unk1C;
            effect->unk1C++;
        }
        if (effect->AnimationFrame == 92) {
            distance = 0;
            pos.vx = D_801ECF84.vx - 3000;
            pos.vy = D_801ECF84.vy + 200;
            pos.vz = D_801ECF84.vz + 200;
            do {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1348)];
                width = ((rand() % 500) + 400) & ~1;
                if (distance + width > 6000) {
                    width = 6002 - distance;
                }
                child->SpawnIndex = width;
                child->Pos.vx = pos.vx + (width >> 1);
                child->Pos.vy = pos.vy;
                child->Pos.vz = pos.vz;
                distance += width;
                pos.vx += width;
                startFrame = (rand() % 8) + 20;
                child->unk18 = startFrame;
                child->unk1A = child->SpawnIndex / (30 - startFrame);
            } while (distance < 6000);
            distance = 0;
            pos.vx = D_801ECF84.vx - 2800;
            pos.vy = D_801ECF84.vy + 300;
            pos.vz = D_801ECF84.vz + 300;
            do {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1044)];
                width = ((rand() % 300) + 200) & ~1;
                if (distance + width > 5600) {
                    width = 5602 - distance;
                }
                child->SpawnIndex = width;
                child->Pos.vx = pos.vx + (width >> 1);
                child->Pos.vy = pos.vy;
                child->Pos.vz = pos.vz;
                pos.vx += width;
                startFrame = (rand() % 6) + 18;
                child->unk18 = startFrame;
                child->unk1A = child->SpawnIndex / (26 - startFrame);
                distance += width;
            } while (distance < 5600);
            distance = 0;
            pos.vx = D_801ECF84.vx - 2600;
            pos.vy = D_801ECF84.vy + 300;
            pos.vz = D_801ECF84.vz + 100;
            do {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0D1C)];
                width = ((rand() % 220) + 180) & ~1;
                if (distance + width > 5200) {
                    width = 5202 - distance;
                }
                child->SpawnIndex = width;
                child->Pos.vx = pos.vx + (width >> 1);
                child->Pos.vy = pos.vy;
                child->Pos.vz = pos.vz;
                pos.vx += width;
                startFrame = (rand() % 6) + 18;
                child->unk18 = startFrame;
                child->unk1A = child->SpawnIndex / (26 - startFrame);
                distance += width;
                value = (rand() % 160) + 60;
                if (D_801ECF84.vx > pos.vx) {
                    child->unk16 = value;
                } else {
                    child->unk16 = -value;
                }
            } while (distance < 5200);
        }
        if (effect->AnimationFrame == 126) {
            distance = 10778;
            for (count = 0; count < D_801EF534; count++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B0C)];
                BattleGetPartPosition(count, g_BattleModels[count].boneIndices[0], &child->Pos);
                width = g_BattleModels[count].collisionRadius * 3;
                diameter = width * 2;
                child->Pos.vx += (rand() % diameter) - width;
                child->Pos.vy = 0;
                child->Pos.vz += (rand() % diameter) - width;
                child->Scale = rand() % 4096;
                width = (rand() % 20) + 10;
                if (child->Scale & 1) {
                    child->u.TargetIndex = width;
                } else {
                    child->u.TargetIndex = -width;
                }
                width = (rand() % 1536) + 3072;
                child->unk18 = 0;
                value = (distance * width) >> 12;
                child->SpawnIndex = value;
                child->unk1A = value / 2;
                child->unk1C = rand() % 6;
            }
            remaining = 6 - count;
            for (count = 0; count < remaining; count++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B0C)];
                child->Pos = D_801ECF84;
                child->Pos.vx += (rand() % 5500) - 2750;
                child->Pos.vy = 0;
                child->Pos.vz += (rand() % 3000) - 1500;
                child->Scale = rand() % 4096;
                width = (rand() % 20) + 10;
                if (child->Scale & 1) {
                    child->u.TargetIndex = width;
                } else {
                    child->u.TargetIndex = -width;
                }
                width = (rand() % 1536) + 3072;
                child->unk18 = 0;
                value = (distance * width) >> 12;
                child->SpawnIndex = value;
                child->unk1A = value / 2;
                child->unk1C = rand() % 6;
            }
        }
        if ((u32)((u16)effect->AnimationFrame - 128) < 5) {
            distance = 3000;
            width = 6000;
            for (count = 0; count < 10; count++) {
                value = rand() % 3;
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B08D0)];
                particle->Pos = D_801ECF84;
                particle->Pos.vx += (rand() % width) - distance;
                particle->Pos.vy = -((rand() % (distance >> 2)) + 450);
                particle->Pos.vz += (rand() % width) - distance;
                particle->u.TargetIndex = -((rand() % 350) + 190);
                particle->HeightOffsetStep = (rand() % 32) + 18;
                particle->Pos.pad = particle->Scale = particle->HeightOffset = rand() % 4096;
                particle->unk16 = (rand() % 180) + 96;
                particle->unk1A = (rand() % 200) + 78;
                remaining = (D_801D4F60[value] << 12) / D_801D4F54[value];
                particleScale = (remaining * ((rand() % 3072) + 1280)) >> 12;
                particle->unk18 = value;
                particle->SpawnIndex = particleScale;
                randomFrame = rand() % 10;
                particle->unk1C = randomFrame + 12;
                particle->unk1E = randomFrame + 6;
            }
        }
        if (effect->AnimationFrame == 128) {
            for (count = 0; count < D_801EF534; count++) {
                distance = D_801EF50C[count];
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0178)];
                particle->unk1C = distance;
            }
        }
        if (effect->AnimationFrame == 124) {
            func_800D5138(1);
        }
        if (effect->AnimationFrame == 125) {
            BattleFixedPointRampReconfigure(4);
        }
        if (effect->AnimationFrame == 1) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801ECF84), 0x18C);
        }
        if (effect->AnimationFrame == 92) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801ECF84), 0x130);
        }
        if (effect->AnimationFrame == 126) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801ECF7C), 0x176);
        }
        if (effect->AnimationFrame >= 160) {
            effect->StartFrame = -1;
            D_800FAFDC = 0;
        }
        effect->AnimationFrame++;
    }
}

void func_801B3934(void) {
    s32 unused[2]; // 8 bytes of frame that the function never uses

    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    g_BattleEffectSlots[BattleEffectRegister(func_801B2A4C)].unk1C = 0;
    BattleEntityGetCenter(D_801ECF74, &D_801ECF7C);
}

void func_801B39A8(s32 targetMask, s32 callbackArg) {
    s32 bit;
    s32 count;

    D_801ECF70 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B3A98, 0, 0, 0);
    BattleEffectRegister(func_801B3934);
    D_801ECF74 = targetMask;
    D_801EF534 = 0;
    for (bit = 0; bit < 0xA; bit++) {
        if ((targetMask >> bit) & 1) {
            count = D_801EF534;
            D_801EF50C[count] = bit;
            D_801EF534 = count + 1;
        }
    }
    D_801ECF78 = callbackArg;
    D_800FAFDC = 1;
}
