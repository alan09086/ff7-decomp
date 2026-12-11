//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern s32 D_801C11B0[];
extern s32 D_801C1E84[];
extern BattleSpriteDesc D_801C2EDC;
extern ModelRenderDesc D_801C2EEC;
extern SVECTOR D_801C2EFC;

extern u8 D_801C6A80[2][0x10000];
extern void* D_801E6A80;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 Radius;
    /* 0x06 */ s16 Height;
    /* 0x08 */ s16 Angle;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ SVECTOR trail[8];
} TornadoParticle;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 CallbackArg;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ char pad10[0x10];
} TornadoData;
extern TornadoParticle D_801C2F20[];
void func_801B0098(TornadoParticle* particle);
extern TornadoData g_BattleEffectSlots[];

extern u_long whirl_texture_tim[];
extern s32 D_801C2ED8;
extern TornadoParticle D_801C4CD0[];
extern SVECTOR D_801C2F14;
extern s32 D_801C2F1C;
void func_801B0C78(void);
void func_801B0398(TornadoParticle* particle);

void func_801B0F4C(s32 target, s32 callbackArg);
void func_801B105C(void);
static void func_801B10E0(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B10E0(targetMask, callbackArg); }

// Near match: the initial array base uses v1 instead of a1.
// The instruction count matches; the typed body is saved in .broker/near.
TornadoParticle* func_801B0020(void) {
    s32 i = 0;
    s32 freeFrame = -1;
    TornadoParticle* particle = D_801C2F20;
    TornadoParticle* slot;

    for (; i < 100; particle++, i++) {
        slot = &D_801C2F20[i];
        if (slot->StartFrame == freeFrame) {
            slot->StartFrame = 0;
            D_801C2F20[i].AnimationFrame = 0;
            D_801C2F20[i].unk0A = 0;
            return particle;
        }
    }
    return NULL;
}

void func_801B0098(TornadoParticle* particle) {
    SVECTOR* vec = (SVECTOR*)0x1F800000;
    SVECTOR* rot = (SVECTOR*)0x1F800008;
    MATRIX* matrix = (MATRIX*)0x1F800010;
    s32 i;
    s32 count;
    s32 slot;
    s32 level;
    s32 decay;
    s32 previousRadius;

    if (D_80062D98 == 0) {
        for (i = 0; i < 3; i++) {
            particle->Angle += 0x25000 / particle->Radius;
            particle->Height -= 0x3A98 / (particle->Radius - 300);
            previousRadius = particle->Radius;
            decay = 100;
            particle->Radius =
                particle->Height >> 3 >= -0x6D ? previousRadius - decay - (particle->Height >> 4) : previousRadius + 10;
            if (particle->Radius < 0x190) {
                particle->Radius = 0x190;
            }
            vec->vx = particle->Radius;
            vec->vy = particle->Height;
            vec->vz = 0;
            rot->vx = 0;
            rot->vz = 0;
            rot->vy = particle->Angle;
            RotMatrixYXZ(rot, matrix);
            ApplyMatrixSV(matrix, vec, vec);
            particle->trail[particle->unk0A].vx = vec->vx + D_801C2F14.vx;
            particle->trail[particle->unk0A].vy = vec->vy;
            particle->trail[particle->unk0A].vz = vec->vz + D_801C2F14.vz;
            particle->unk0A = (particle->unk0A + 1) & 7;
        }
    }
    count = particle->AnimationFrame;
    if (count > 5) {
        count = 5;
    }
    slot = (particle->unk0A - count) & 7;
    for (i = 1; i < count; i++) {
        BattleSetBillboardMatrix(&particle->trail[slot], 0x1000, 0);
        level = ((i << 7) / 5) * D_801C2F1C >> 12;
        D_801C2EDC.r = D_801C2EDC.g = D_801C2EDC.b = level;
        D_801E6A80 = BattleEffectSpriteAdd(&D_801C2EDC, g_cDb->unk70, 12, D_801E6A80);
        slot = (slot + 1) & 7;
    }
    if (D_80062D98 == 0) {
        particle->AnimationFrame++;
        if (particle->AnimationFrame >= 0x33) {
            particle->StartFrame = -1;
        }
    }
}

void func_801B0398(TornadoParticle* particle) {
    u32 col = 0x3A000000;
    SVECTOR* vec = (SVECTOR*)0x1F800000;
    SVECTOR* rot = (SVECTOR*)0x1F800008;
    SVECTOR* a = (SVECTOR*)0x1F800010;
    SVECTOR* b = (SVECTOR*)0x1F800018;
    SVECTOR* c = (SVECTOR*)0x1F800020;
    SVECTOR* d = (SVECTOR*)0x1F800028;
    MATRIX* matrix = (MATRIX*)0x1F800030;
    POLY_G4* poly;
    s32 i;
    s32 count;
    s32 slot;
    s32 next;
    s32 level;
    s32 decay;
    s32 previousRadius;
    s32 p;
    s32 flag;
    s32 otz;

    if (D_80062D98 == 0) {
        for (i = 0; i < 3; i++) {
            particle->Angle += 0x25000 / particle->Radius;
            particle->Height -= 0x3A98 / (particle->Radius - 300);
            previousRadius = particle->Radius;
            decay = 100;
            particle->Radius =
                particle->Height >> 3 >= -0x6D ? previousRadius - decay - (particle->Height >> 4) : previousRadius + 10;
            if (particle->Radius < 0x190) {
                particle->Radius = 0x190;
            }
            vec->vx = particle->Radius;
            vec->vy = particle->Height;
            vec->vz = 0;
            rot->vx = 0;
            rot->vz = 0;
            rot->vy = particle->Angle;
            RotMatrixYXZ(rot, matrix);
            ApplyMatrixSV(matrix, vec, vec);
            particle->trail[particle->unk0A].vx = vec->vx + D_801C2F14.vx;
            particle->trail[particle->unk0A].vy = vec->vy;
            particle->trail[particle->unk0A].vz = vec->vz + D_801C2F14.vz;
            particle->unk0A = (particle->unk0A + 1) & 7;
        }
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    count = particle->AnimationFrame;
    if (count > 8) {
        count = 8;
    }
    slot = (particle->unk0A - count) & 7;
    for (i = 1; i < count; i++) {
        a->vx = b->vx = particle->trail[slot].vx;
        a->vy = particle->trail[slot].vy - 25;
        b->vy = particle->trail[slot].vy + 25;
        a->vz = b->vz = particle->trail[slot].vz;
        next = (slot + 1) & 7;
        c->vx = d->vx = particle->trail[next].vx;
        c->vy = particle->trail[next].vy - 25;
        d->vy = particle->trail[next].vy + 25;
        c->vz = d->vz = particle->trail[next].vz;
        poly = D_801E6A80;
        otz =
            RotAverage4(a, b, c, d, (long*)&poly->x0, (long*)&poly->x1, (long*)&poly->x2, (long*)&poly->x3, &p, &flag);
        if ((flag & 0x60000) == 0) {
            poly->tag = 0x08000000;
            PSYZ_TAG_WORD(poly, 0x08000000);
            *(u32*)&poly->r1 = col;
            *(u32*)&poly->r0 = col;
            if (i == count - 1) {
                col = 0x3A000000;
            } else {
                level = (D_801C2F1C << 4) >> 12;
                col += (level << 16) | (level << 8) | level;
            }
            *(u32*)&poly->r3 = col;
            *(u32*)&poly->r2 = col;
            AddPrim(&g_cDb->unk70[otz >> 2], poly);
            D_801E6A80 = poly + 1;
        }
        slot = next;
    }
    if (D_80062D98 == 0) {
        particle->AnimationFrame++;
        if (particle->AnimationFrame >= 0x33) {
            particle->StartFrame = -1;
        }
    }
}

// Near match: the initial array base uses v1 instead of a1.
// The instruction count matches; the typed body is saved in .broker/near.
TornadoParticle* func_801B07CC(void) {
    s32 i = 0;
    s32 freeFrame = -1;
    TornadoParticle* particle = D_801C4CD0;
    TornadoParticle* slot;

    for (; i < 100; particle++, i++) {
        slot = &D_801C4CD0[i];
        if (slot->StartFrame == freeFrame) {
            slot->StartFrame = 0;
            D_801C4CD0[i].AnimationFrame = 0;
            D_801C4CD0[i].unk0A = 0;
            return particle;
        }
    }
    return NULL;
}

static void func_801B0844(void) {
    s32 active = 0;
    s32 i = 0;
    s32 freeFrame = -1;
    TornadoParticle* particle = D_801C2F20;
    TornadoData* effect = &g_BattleEffectSlots[g_BattleEffectCursor];

    for (; i < 100; i++, particle++) {
        if (D_801C2F20[i].StartFrame != freeFrame) {
            func_801B0098(particle);
            active++;
        }
    }
    if (effect->StartFrame == 1 && active == 0) {
        effect->StartFrame = -1;
    }
}

static void func_801B0910(void) {
    s32 active = 0;
    s32 i = 0;
    s32 freeFrame = -1;
    TornadoParticle* particle = D_801C4CD0;
    TornadoData* effect = &g_BattleEffectSlots[g_BattleEffectCursor];

    for (; i < 100; i++, particle++) {
        if (D_801C4CD0[i].StartFrame != freeFrame) {
            func_801B0398(particle);
            active++;
        }
    }
    if (effect->StartFrame == 1 && active == 0) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        D_801C2ED8++;
    }
}

static void func_801B0A08(void) {
    MATRIX* matrix;
    VECTOR* scale;
    TornadoData* effect;
    s32 frame;

    matrix = (MATRIX*)0x1F800000;
    scale = (VECTOR*)0x1F800020;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 15) {
        D_801C2EEC.color = frame * 0x80 / 15;
        scale->vy = 0x1500;
        scale->vx = scale->vz = frame * 0x1500 / 15;
    } else {
        frame -= 15;
        if (frame < 0) {
            D_801C2EEC.color = 0x80;
            scale->vy = scale->vx = scale->vz = 0x1500;
        } else if (frame < 30) {
            D_801C2EEC.color = 0x80 + frame * -0x80 / 30;
            scale->vy = scale->vx = scale->vz = 0x1500 + frame * 0x1000 / 30;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    RotMatrixYXZ(&D_801C2EFC, matrix);
    ScaleMatrix(matrix, scale);
    matrix->t[0] = effect->Pos.vx;
    matrix->t[1] = 0;
    matrix->t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801C2EEC.model = D_801C11B0;
    D_801E6A80 = func_800D29D4(&D_801C2EEC, g_cDb->unk70, 12, D_801E6A80);
    D_801C2EEC.model = D_801C1E84;
    D_801E6A80 = func_800D29D4(&D_801C2EEC, g_cDb->unk70, 12, D_801E6A80);
    if (D_80062D98 == 0) {
        D_801C2EFC.vy += 0x80;
        effect->AnimationFrame++;
    }
}

extern TornadoData* D_801C2F04;
extern TornadoData* D_801C2F08;
extern TornadoData* D_801C2F0C;
extern CVECTOR D_800F5B70;

void func_801B0C78(void) {
    TornadoData* effect;
    TornadoParticle* particle;
    s32 step;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 4) {
            D_801C2F04 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0844)];
            D_801C2F04->StartFrame = 0;
            D_801C2F08 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0910)];
            D_801C2F08->StartFrame = 0;
            D_801C2F0C = &g_BattleEffectSlots[BattleEffectRegister(func_801B0A08)];
            D_801C2F0C->Pos = D_801C2F14;
        }
        if (effect->AnimationFrame == 0x22) {
            func_800D5774(effect->TargetIndex);
        }
        if (effect->AnimationFrame == 0) {
            BattleFixedPointRampUpdateInit(0x400, 4);
            D_800F5B70.b = D_800F5B70.g = D_800F5B70.r = 0;
        }
        step = effect->AnimationFrame - 4;
        if (step >= 0) {
            if (step < 30) {
                if (step % 5 == 0) {
                    particle = func_801B07CC();
                    if (particle != NULL) {
                        particle->Radius = rand() % 1000 + 5000;
                        particle->Height = 0;
                        particle->Angle = rand() & 0xFFF;
                    }
                }
                particle = func_801B0020();
                if (particle != NULL) {
                    particle->Radius = rand() % 1000 + 5000;
                    particle->Height = 0;
                    particle->Angle = rand() & 0xFFF;
                    particle->StartFrame = 0;
                }
            } else {
                step = effect->AnimationFrame - 0x22;
                if (step < 15) {
                    D_801C2F1C = -(step << 12) / 15 + 0x1000;
                } else {
                    D_801C2F04->StartFrame = -1;
                    D_801C2F08->StartFrame = -1;
                }
            }
        }
        if (effect->AnimationFrame == 0x31) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0F4C(s32 target, s32 callbackArg) {
    s32 i;
    s32 freeFrame;
    TornadoData* effect;

    freeFrame = -1;
    for (i = 99 * sizeof(TornadoParticle); i >= 0; i -= sizeof(TornadoParticle)) {
        ((TornadoParticle*)((u8*)D_801C2F20 + i))->StartFrame = freeFrame;
    }
    freeFrame = -1;
    for (i = 99 * sizeof(TornadoParticle); i >= 0; i -= sizeof(TornadoParticle)) {
        ((TornadoParticle*)((u8*)D_801C4CD0 + i))->StartFrame = freeFrame;
    }
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &D_801C2F14);
    D_801C2F14.vy = 0;
    D_801C2F1C = 0x1000;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0C78)];
    effect->TargetIndex = target;
    effect->CallbackArg = callbackArg;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&D_801C2F14), 0x4E);
}

void func_801B105C(void) {
    TornadoData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E6A80 = D_801C6A80[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        BattleFixedPointRampUpdateInit(0, 4);
        effect->StartFrame = -1;
    }
}

static void func_801B10E0(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(whirl_texture_tim, 0, 0, 0);
    BattleEffectRegister(func_801B105C);
    MagicAnimationRegister(targetMask, callbackArg, 90, func_801B0F4C);
}
