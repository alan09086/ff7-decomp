//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

extern CVECTOR D_800F5B70;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 Scale;
    /* 0x0E */ char pad0E[6];
    /* 0x14 */ u16 unk14; // inferred
    /* 0x16 */ char pad16[0xA];
} DiseData; // size = 0x20
extern u_long D_801B0E10[];
extern s32 D_801E23E0;
extern s32 D_801E23E4;
extern s32 D_801E23E8;
void func_801B0B28(void);
extern DiseData g_BattleEffectSlots[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ u16 Scale;
    /* 0x16 */ char pad16[0xA];
} LunaticParticle;

typedef struct {
    /* 0x00 */ s16 Active;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u16 Scale;
} LunaticSpark; // size:0x18

extern LunaticSpark D_801E23EC[][100];
extern u16 D_801CA3C8[2];

extern SpriteRenderDesc D_801CA3CC;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ char pad10[0x10];
} Lv5DeathData; // size:0x20

extern EffectModel D_801C96E0;
extern void* D_801E23D8;
extern char D_801CA3D8[];
extern char D_801D63D8[];
extern Lv5DeathData* D_801E23DC;

void func_801B0D44(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801E23D8 = g_dbIndex == 0 ? D_801CA3D8 : D_801D63D8;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801E23DC = -1;
    }
}

EffectModel* func_801B0054(s32 targetMask, s32 callbackArg) {
    func_801B0D44(targetMask, callbackArg);
    return &D_801C96E0;
}

void func_801B007C(void) {
    s32 i;
    DiseData* effect;
    LunaticSpark* particles;
    LunaticSpark* particle;
    LunaticSpark* newParticle;
    LunaticSpark* freeParticle;
    s32 baseScale;
    s32 angle;
    s32 radius;
    s32 scale;
    u16* frameIndex;
    s32 freeIndex;

    i = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameIndex = D_801CA3C8;
    particles = D_801E23EC[(s16)effect->unk14];
    for (; i < 100; i++) {
        particle = &particles[i];
        if (particle->Active) {
            *frameIndex = particle->AnimationFrame;
            scale = particle->Scale << 16;
            BattleSetBillboardMatrix(&particle->Pos, scale >> 16, -(scale >> 19));
            D_801E23D8 = func_800D4D90((SpriteRenderDesc*)((u8*)frameIndex - 8), g_cDb->unk70, 12, D_801E23D8);
            if (D_80062D98 == 0) {
                particle->Pos.vx += particle->Velocity.vx;
                particle->Pos.vy += particle->Velocity.vy;
                particle->Pos.vz += particle->Velocity.vz;
                particle->Velocity.vx -= particle->Velocity.vx >> 3;
                particle->Velocity.vz -= particle->Velocity.vz >> 3;
                if (particle->AnimationFrame >= 15) {
                    particle->Active = 0;
                }
                particle->AnimationFrame = (u16)particle->AnimationFrame + 1;
            }
        }
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 35) {
            effect->StartFrame = -1;
        }
        if (effect->AnimationFrame < 19) {
            baseScale = 3520;
            for (i = 0; i < 5; i++) {
                for (freeIndex = 0, freeParticle = particles; freeIndex < 100; freeIndex++, freeParticle++) {
                    if (!freeParticle->Active) {
                        break;
                    }
                }
                if (freeIndex >= 100) {
                    break;
                }
                newParticle = (LunaticSpark*)(freeIndex * sizeof(*particles) + (u32)particles);
                newParticle->Active = 1;
                newParticle->AnimationFrame = 0;
                angle = rand() % 4096;
                radius = (s16)(effect->Scale / 3) * 2 + rand() % 100;
                newParticle->Pos.vx = effect->Pos.vx + ((rcos(angle) * radius) >> 12);
                newParticle->Pos.vy = effect->Pos.vy;
                newParticle->Pos.vz = effect->Pos.vz + ((rsin(angle) * radius) >> 12);
                radius = rand() % 90 + 90;
                newParticle->Velocity.vx = (rcos(angle) * radius) >> 12;
                newParticle->Velocity.vy = -(rand() % 10 + 20);
                newParticle->Velocity.vz = (rsin(angle) * radius) >> 12;
                angle = rand() % 2816 + 3584;
                newParticle->Scale = (baseScale * angle) >> 12;
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B0484(void) {
    LunaticParticle* slot;
    s8* colorSlot;
    s8 brightness;
    u16 scale;

    slot = (LunaticParticle*)&g_BattleEffectSlots[g_BattleEffectCursor];
    D_801CA3CC.frameIndex = (u16)slot->AnimationFrame;
    if (slot->AnimationFrame >= 7) {
        brightness = 0x60 - ((slot->AnimationFrame - 7) * 0xC);
    } else {
        brightness = 0x60;
    }
    colorSlot = (s8*)&D_801CA3CC.color.r;
    D_801CA3CC.color.b = brightness;
    D_801CA3CC.color.g = brightness;
    *colorSlot = brightness;
    scale = slot->Scale;
    BattleSetBillboardMatrix(&slot->Pos, (s32)(s16)scale, -((s16)scale >> 3));
    D_801E23D8 = func_800D4D90((SpriteRenderDesc*)((u8*)colorSlot - 4), (u32**)g_cDb->unk70, 0xC, D_801E23D8);
    if (slot->AnimationFrame >= 0xF) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        slot->Pos.vx += slot->Velocity.vx;
        slot->Pos.vy += slot->Velocity.vy;
        slot->Pos.vz += slot->Velocity.vz;
        slot->Velocity.vx -= slot->Velocity.vx >> 3;
        slot->Velocity.vz -= slot->Velocity.vz >> 3;
        slot->AnimationFrame++;
    }
}

extern s32 D_801C8FF8[];

void func_801B05F0(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    DiseData* effect;
    ModelRenderDesc* desc;
    u32 frameIndex;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    frameIndex = (u16)effect->AnimationFrame & 3;
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801C8FF8;
    desc->flags = 0x28;
    desc->color = 0x80;
    desc->clut = 0;
    desc->uvOffset = (frameIndex & 1) << 7;
    desc->tpage = (frameIndex >> 1) | 0x20;
    if (effect->AnimationFrame < 8) {
        desc->color = effect->AnimationFrame * 0x10;
    } else if (effect->AnimationFrame >= 0x16) {
        desc->color = 0x80 - ((effect->AnimationFrame - 0x16) * 0x10);
    }
    D_801E23D8 = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801E23D8);
    if (effect->AnimationFrame >= 0x1E) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern s32 D_801C936C;

void func_801B0798(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    DiseData* effect;
    ModelRenderDesc* desc;
    s32 frameIndex;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    frameIndex = effect->AnimationFrame + 2;
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801C936C;
    desc->flags = 0x28;
    desc->color = 0x80;
    desc->clut = 0;
    desc->uvOffset = (frameIndex & 1) << 7;
    desc->tpage = ((frameIndex & 2) >> 1) | 0x20;
    if (effect->AnimationFrame < 8) {
        desc->color = effect->AnimationFrame * 0x10;
    } else if (effect->AnimationFrame >= 0x16) {
        desc->color = 0x80 - ((effect->AnimationFrame - 0x16) * 0x10);
    }
    D_801E23D8 = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801E23D8);
    if (effect->AnimationFrame >= 0x1E) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

typedef struct {
    u8 bytes[8];
} PosBytes;

void func_801B0944(void) {
    DiseData* effect;
    DiseData* child;
    s32 frame;
    s32 i;
    s32 offset;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        frame = effect->AnimationFrame;
        if (frame == 1) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B05F0)];
            *(PosBytes*)&child->Pos = *(PosBytes*)&effect->Pos;
            child->Scale = (effect->Scale << 0xD) / 750;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0798)];
            *(PosBytes*)&child->Pos = *(PosBytes*)&effect->Pos;
            child->Scale = (effect->Scale << 0xD) / 350;
            if (effect->AnimationFrame == frame) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B007C)];
                *(PosBytes*)&child->Pos = *(PosBytes*)&effect->Pos;
                child->Scale = (u16)effect->Scale;
                child->unk14 = effect->unk14;
                for (i = 0; i < 100; i++) {
                    offset = i * 0x18 + (s16)effect->unk14 * 0x960;
                    *(s16*)((u8*)&D_801E23EC + offset) = 0;
                }
            }
        }
        if (effect->AnimationFrame >= 0x28) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0B28(void) {
    DiseData* child;
    DiseData* effect;
    s32 farDepth;
    s32 target;
    s16* depth = &D_800F5B74;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0) {
            for (target = 0; target < 10; target++) {
                if ((1 << target) & D_801E23E0) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0944)];
                    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &child->Pos);
                    child->Pos.vy = 0;
                    child->Scale = (u16)g_BattleModels[target].collisionRadius + 0x12C;
                    child->unk14 = (u16)target;
                }
            }
            BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801E23E0), 0x182);
        }
        if (effect->AnimationFrame < 8) {
            D_800F5B70.r = 0x48;
            D_800F5B70.g = 0x40;
            D_800F5B70.b = 0;
            farDepth = effect->AnimationFrame << 8;
        } else if (effect->AnimationFrame >= 0x20) {
            farDepth = 0x800 - ((effect->AnimationFrame - 0x20) << 8);
        } else {
            farDepth = 0x800;
        }
        if (effect->AnimationFrame == 0x23) {
            for (target = 0; target < 10; target++) {
                if ((1 << target) & D_801E23E0) {
                    func_800D5774(target);
                }
            }
        }
        if (effect->AnimationFrame >= 0x28) {
            farDepth = 0;
            D_800F5B70.g = 0;
            D_800F5B70.r = 0;
            effect->StartFrame = -1;
            BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801E23E0), 0);
        }
        *depth = farDepth;
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0D44(s32 targetMask, s32 callbackArg) {
    s32 i;
    s32 count;

    D_801E23DC = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0E10, 0, 0, 0);
    D_801E23E0 = targetMask;
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801E23E4 = i;
            }
        }
    }
    D_801E23E8 = callbackArg;
    BattleEffectRegister(func_801B0B28);
}
