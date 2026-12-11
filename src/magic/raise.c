//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        u16 BillboardScale;
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ union {
        u16 Magnitude;
        s16 Step;
    } u14;
    /* 0x16 */ char pad16[2];
    /* 0x18 */ u16 AccelerationY;
    /* 0x1A */ char pad1A[6];
} Lv5DeathData; // size:0x20

typedef struct {
    /* 0x00 */ u8 bytes[8];
} Lv5Block;

typedef struct {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ Lv5Block pos;
    /* 0x0C */ char pad0C[4];
    /* 0x10 */ u16 scale;
} Lv5QueueEvent;

extern CVECTOR D_801C3D00;
extern BattleSpriteDesc D_801C3CDC;
extern BattleSpriteDesc D_801C3CEC;
extern void* D_801DBD08;
extern char D_801C3D08[];
extern char D_801CFD08[];
extern Lv5DeathData* D_801DBD0C;
extern EffectModel D_801B8874;
extern s32 D_801DBD1C;
extern s32 D_801DBD14;
void func_801B10D0(void);
extern u_long D_801B2084[];
extern s32 D_801DBD10;
extern s32 D_801DBD18;
extern u16 D_80153D22;
extern Lv5DeathData g_BattleEffectSlots[];

void func_801B0C3C(s32 targetMask, s32 callbackArg);
void func_801B1D04(void);
void func_801B0DF4(void);
void func_801B1FF8(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801DBD08 = g_dbIndex == 0 ? D_801C3D08 : D_801CFD08;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801DBD0C = -1;
    }
}

EffectModel* func_801B0054(s32 targetMask, s32 callbackArg) {
    D_801DBD1C = 0;
    func_801B0C3C(targetMask, callbackArg);
    return &D_801B8874;
}

EffectModel* func_801B0084(s32 targetMask, s32 callbackArg) {
    D_801DBD1C = 0;
    func_801B1FF8(targetMask, callbackArg);
    return &D_801B8874;
}

EffectModel* func_801B00B4(s32 targetMask, s32 callbackArg) {
    D_801DBD1C = 1;
    func_801B1FF8(targetMask, callbackArg);
    return &D_801B8874;
}

EffectModel* func_801B00E8(s32 targetMask, s32 callbackArg) {
    D_801DBD1C = 1;
    func_801B0C3C(targetMask, callbackArg);
    return &D_801B8874;
}

void func_801B011C(void) {
    Lv5DeathData* effect;
    u8* frameSlot;

    if (D_801DBD1C != 0) {
        D_801C3CDC.clut = 0x7947;
    }
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = &D_801C3CDC.u;
    *frameSlot = (effect->AnimationFrame >> 1) << 5;
    BattleSetBillboardMatrix(&effect->Pos, (s16)effect->u14.Magnitude, -((s16)effect->u14.Magnitude >> 4));
    D_801DBD08 = BattleEffectSpriteAdd((BattleSpriteDesc*)(frameSlot - 4), g_cDb->unk70, 12, D_801DBD08);
    if (effect->AnimationFrame >= 0xE) {
        effect->StartFrame = -1;
    }
    if (effect->Pos.vy > 0) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Scale;
        effect->Pos.vy += effect->u.TargetIndex;
        effect->Pos.vz += effect->unk10;
        effect->AnimationFrame++;
        effect->u.TargetIndex += effect->AccelerationY;
        effect->AccelerationY = effect->AccelerationY - ((s16)effect->AccelerationY >> 4);
    }
}

void func_801B0270(void) {
    Lv5DeathData* effect;
    u8* frameSlot;
    s16 animationFrame;
    s16 targetIndex;
    s16 velocity;

    if (D_801DBD1C != 0) {
        D_801C3CEC.clut = 0x7947;
    }
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = &D_801C3CEC.u;
    animationFrame = effect->AnimationFrame;
    animationFrame &= 7;
    animationFrame <<= 5;
    *frameSlot = animationFrame;
    targetIndex = effect->u.TargetIndex;
    BattleSetBillboardMatrix(&effect->Pos, targetIndex, -(targetIndex >> 4));
    D_801DBD08 = BattleEffectSpriteAdd((BattleSpriteDesc*)(frameSlot - 4), g_cDb->unk70, 12, D_801DBD08);
    if (effect->AnimationFrame >= 10) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vy += effect->unk12;
        velocity = effect->unk12;
        effect->unk12 = velocity - (velocity >> 3);
        effect->AnimationFrame++;
    }
}

void func_801B037C(void) {
    Lv5DeathData* effect;
    Lv5QueueEvent* event;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 1) {
        event = (Lv5QueueEvent*)BattleEventQueuePush(1);
        event->pos = *(Lv5Block*)&effect->Pos;
        event->scale = effect->Scale;
    } else if (effect->AnimationFrame == 0x20) {
        BattleEventQueuePush(2);
    }
    if ((u32)((u16)effect->AnimationFrame - 2) < 0xFU) {
        u16* total = &D_80153D22;
        *total += effect->u14.Magnitude;
    }
    if ((u32)((u16)effect->AnimationFrame - 0x21) < 0xFU) {
        u16* total = &D_80153D22;
        *total -= effect->u14.Magnitude;
    }
    if (effect->AnimationFrame == 0x28) {
        for (i = 0; i < 10; i++) {
            if ((1 << i) & D_801DBD10) {
                func_800D5774(i);
            }
        }
    }
    if (effect->AnimationFrame >= 0x2D) {
        effect->StartFrame = -1;
    }
    effect->AnimationFrame += 1;
}

void func_801B04F0(void) {
    s32 direction[3];
    Lv5DeathData* effect;
    Lv5DeathData* spawn;
    s32 spawnCount;
    s32 spread;
    s32 magnitude;
    s32 scaledX;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if ((u32)((u16)effect->AnimationFrame - 0x12) < 4U) {
        magnitude = 0x22AA;
        for (spawnCount = 0; spawnCount < 16; spawnCount++) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B011C)];
            spawn->Pos = effect->Pos;
            direction[0] = rand() % 0x1000 - 0x800;
            direction[1] = 0;
            direction[2] = rand() % 0x1000 - 0x800;
            VectorNormal((VECTOR*)direction, (VECTOR*)direction);
            spread = effect->u.TargetIndex + rand() % 448;
            scaledX = spread * direction[0];
            spawn->u.TargetIndex = 0;
            spawn->Scale = spawn->Pos.vx + (scaledX >> 12);
            spawn->unk10 = spawn->Pos.vz + ((spread * direction[2]) >> 12);
            spawn->Scale = ((s16)spawn->Scale - spawn->Pos.vx) / 16;
            spawn->u.TargetIndex = -(rand() % 60 + 250);
            spawn->unk10 = ((s16)spawn->unk10 - spawn->Pos.vz) / 16;
            spread = rand() % 3072 + 0xA00;
            spawn->u14.Magnitude = (magnitude * spread) >> 12;
            spawn->AccelerationY = -spawn->Pos.vy / 24;
        }
    }
    if (effect->AnimationFrame >= 0x2D) {
        effect->StartFrame = -1;
    }
    effect->AnimationFrame++;
}

void func_801B0270(void);
s32 rand(void);

void func_801B07A4(void) {
    Lv5DeathData* effect;
    Lv5DeathData* spawn;
    s16 spawnPosY;
    s32 offsetX;
    s32 offsetZ;
    s32 sizeRoll;
    s32 sizeScale;
    s32 spawnCount;
    u16 targetIndex;
    s32 spawnPosZ;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if ((u32)((u16)effect->AnimationFrame - 0x12) < 0xBU) {
        sizeScale = 0x22AA;
        spawnCount = 0;
        do {
            spawnCount += 1;
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0270)];
            sizeRoll = (rand() % 3072) + 0xA00;
            offsetX = rand() % (s16)effect->unk10;
            spawn->Pos.vx = ((u16)effect->Pos.vx + offsetX) - (u16)effect->u.TargetIndex;
            spawnPosY = ((u16)effect->Pos.vy + (rand() % 100)) - 0x12C;
            spawn->Pos.vy = spawnPosY;
            offsetZ = rand() % (s16)effect->unk10;
            targetIndex = (u16)effect->u.TargetIndex;
            spawnPosZ = ((u16)effect->Pos.vz + offsetZ) - targetIndex;
            spawn->u.TargetIndex = (s16)((s32)(sizeScale * sizeRoll) >> 0xC);
            spawn->Pos.vz = spawnPosZ;
            spawn->unk12 = (effect->u.TargetIndex / 6) + (rand() % 100);
        } while (spawnCount < 2);
    }
    if (effect->AnimationFrame >= 0x2D) {
        effect->StartFrame = -1;
    }
    effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
}

void func_801B04F0(void);

void func_801B09FC(void) {
    SVECTOR partPos;
    Lv5DeathData* effect;
    Lv5DeathData* subEffect;
    Lv5DeathData* slots;
    s32 targetValue;
    s32 yaw;
    s32 slotIndex;
    s32 targetCount;
    s32 targetIndex;
    s32 i;

    i = 0;
    targetCount = 0;
    do {
        if ((1 << i) & D_801DBD10) {
            targetCount += 1;
            if (targetCount == 1) {
                targetIndex = i;
            }
        }
        i += 1;
    } while (i < 0xA);
    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    slotIndex = BattleEffectRegister(func_801B037C);
    slots = g_BattleEffectSlots;
    effect = &slots[slotIndex];
    if (targetCount == 1) {
        BattleGetPartPosition(targetIndex, g_BattleModels[targetIndex].boneIndices[0], &effect->Pos);
        BattleGetPartPosition(targetIndex, g_BattleModels[targetIndex].boneIndices[10], &partPos);
        effect->Pos.vy = (u16)partPos.vy - 0x1C0;
        targetValue = g_BattleModels[targetIndex].collisionRadius + 0xE0;
        if (targetValue >= 0x3B7) {
            targetValue = 0x3B6;
        }
        subEffect = &slots[BattleEffectRegister(func_801B07A4)];
        *(Lv5Block*)&subEffect->Pos = *(Lv5Block*)&effect->Pos;
        subEffect->u.TargetIndex = targetValue;
        subEffect->unk10 = targetValue * 2;
    } else {
        BattleEntityGetCenter(D_801DBD10, &effect->Pos);
        targetValue = 0xA80;
        effect->Pos.vy = -0x620;
        subEffect = &slots[BattleEffectRegister(func_801B04F0)];
        *(Lv5Block*)&subEffect->Pos = *(Lv5Block*)&effect->Pos;
        subEffect->u.TargetIndex = targetValue;
    }
    effect->Pos.vy = (u16)effect->Pos.vy - 0x2A0;
    yaw = (u16)g_BattleModels[D_801DBD18].rootRot.vy;
    effect->u14.Magnitude = 0x2A;
    effect->Scale = (yaw + 0x800) & 0xFFF;
}

void func_801B09FC();

void func_801B0C3C(s32 targetMask, s32 callbackArg) {
    D_801DBD0C = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleEffectRegister(func_801B09FC);
    D_801DBD10 = targetMask;
    D_801DBD18 = callbackArg;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x17E);
}

void func_801B0CCC(void) {
    Lv5DeathData* effect;
    Lv5QueueEvent* event;
    u16 frame;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 1) {
            event = (Lv5QueueEvent*)BattleEventQueuePush(1);
            event->pos = *(Lv5Block*)&effect->Pos;
            event->scale = effect->Scale;
        } else if (effect->AnimationFrame == 0x1A) {
            BattleEventQueuePush(2);
        }
        frame = (u16)effect->AnimationFrame;
        if ((u32)(frame - 2) < 0xEU) {
            u16* total = &D_80153D22;
            *total += (s32)(effect->u14.Magnitude << 0x10) >> 0x11;
        } else if ((s16)frame >= 0x10) {
            u16* total = &D_80153D22;
            *total += effect->u14.Magnitude;
        }
        if (effect->AnimationFrame >= 0x2A) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0DF4(void) {
    Lv5DeathData* effect;
    CVECTOR* color;
    u8 shade;
    s32 scale;
    u16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale = effect->u.BillboardScale;
    BattleSetBillboardMatrix(&effect->Pos, (s16)scale, -((s32)(scale << 16) >> 19));
    shade = -0x80 - (effect->AnimationFrame * 6);
    color = &D_801C3D00;
    D_801C3D00.b = shade;
    D_801C3D00.g = shade;
    color->r = shade;
    D_801DBD08 = func_800D4D90((SpriteRenderDesc*)((u8*)color - 4), (u_long**)g_cDb->unk70, 0xC, D_801DBD08);
    if (effect->AnimationFrame >= 0x10) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vy = (u16)effect->Pos.vy + effect->unk12;
        if (effect->u.TargetIndex < 0) {
            effect->u.TargetIndex = 0;
        }
        frame = effect->AnimationFrame + 1;
        effect->unk12 -= effect->unk12 >> 4;
        effect->AnimationFrame = frame;
    }
}

extern s32 D_801B8140;

void func_801B0F08(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    ModelRenderDesc* desc;
    Lv5DeathData* effect;
    s32 nextUnk12;
    u16 prevUnk14;
    u16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = effect->Scale;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vz = effect->u.TargetIndex;
    scale.vx = scale.vz;
    scale.vy = effect->unk12;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801B8140;
    desc->flags = 8;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= 2) {
        desc->color = 0x80 - ((effect->AnimationFrame - 2) * 0x10);
    } else {
        desc->color = 0x80;
    }
    D_801DBD08 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801DBD08);
    if (effect->AnimationFrame >= 0xA) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->u.TargetIndex = (u16)effect->u.TargetIndex + effect->unk10;
        nextUnk12 = (u16)effect->unk12 - effect->u14.Magnitude;
        effect->unk12 = nextUnk12;
        if ((s16)nextUnk12 < 0) {
            effect->unk12 = 0;
        }
        frame = (u16)effect->AnimationFrame + 1;
        prevUnk14 = effect->u14.Magnitude;
        effect->u14.Magnitude = prevUnk14 - ((s32)(prevUnk14 << 0x10) >> 0x14);
        effect->AnimationFrame = frame;
    }
}

typedef struct {
    s16 blendAlpha;
    s16 unk24;
    CVECTOR color;
} RaiseModelState;

extern RaiseModelState D_801DBD20[10];
extern CVECTOR D_800F5B70;

void func_801B10D0(void) {
    Lv5DeathData* effect;
    s32 alpha;
    s32 i;
    s32 j;
    s16* intensity = &D_800F5B74;
    u16 frame;

    if (!D_80062D98) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0) {
            for (i = 0; i < 10; i++) {
                D_801DBD20[i].blendAlpha = g_BattleModels[i].blendAlpha;
                D_801DBD20[i].unk24 = g_BattleModels[i].unk24;
                D_801DBD20[i].color.r = g_BattleModels[i].colorR;
                D_801DBD20[i].color.g = g_BattleModels[i].colorG;
                D_801DBD20[i].color.b = g_BattleModels[i].colorB;
                g_BattleModels[i].specialFlags |= 1;
                g_BattleModels[i].blendAlpha = 0;
                g_BattleModels[i].colorR = g_BattleModels[i].colorG = g_BattleModels[i].colorB = 0;
            }
        }
        if (effect->AnimationFrame < 10) {
            alpha = effect->AnimationFrame * 409;
            for (j = 0; j < 10; j++) {
                g_BattleModels[j].blendAlpha = alpha;
            }
        } else if (effect->AnimationFrame >= 67) {
            alpha = 0x1000 - ((effect->AnimationFrame - 67) << 9);
            for (i = 0; i < 10; i++) {
                if (!((1 << i) & D_801DBD10)) {
                    g_BattleModels[i].blendAlpha = alpha;
                }
            }
        }
        frame = effect->AnimationFrame;
        if ((u32)(frame - 38) < 19) {
            alpha = 0x1000 - ((s16)frame - 38) * 227;
            for (i = 0; i < 10; i++) {
                if ((1 << i) & D_801DBD10) {
                    g_BattleModels[i].blendAlpha = alpha;
                }
            }
        }
        if (effect->AnimationFrame < 10) {
            D_800F5B70.b = 0;
            D_800F5B70.g = 0;
            D_800F5B70.r = 0;
            alpha = effect->AnimationFrame * 409;
        } else if (effect->AnimationFrame >= 67) {
            alpha = 0x1000 - ((effect->AnimationFrame - 67) << 9);
        } else {
            alpha = 0x1000;
        }
        *intensity = alpha;
        if (effect->AnimationFrame >= 75) {
            for (i = 0; i < 10; i++) {
                g_BattleModels[i].specialFlags &= 0xFE;
                g_BattleModels[i].blendAlpha = D_801DBD20[i].blendAlpha;
                g_BattleModels[i].unk24 = D_801DBD20[i].unk24;
                g_BattleModels[i].colorR = D_801DBD20[i].color.r;
                g_BattleModels[i].colorG = D_801DBD20[i].color.g;
                g_BattleModels[i].colorB = D_801DBD20[i].color.b;
            }
            D_800F5B74 = 0;
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B14BC(void) {
    Lv5DeathData* effect;
    Lv5DeathData* child;
    s32 scale;
    s32 radius;
    s32 count;
    s32 i;
    u16 frame;
    s32 width;

    if (!D_80062D98) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        frame = effect->AnimationFrame;
        if ((u32)(frame - 10) < 23 && (s16)((s16)frame % 3) == 0) {
            scale = (effect->u.TargetIndex << 12) / 700;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0F08)];
            child->Pos = effect->Pos;
            child->Scale = 0x800;
            child->u.TargetIndex = scale >> 1;
            child->unk10 = scale / 8;
            child->unk12 = (scale / 3) * 2;
            child->u14.Magnitude = child->unk12 / 8;
        }
        if ((u32)((u16)effect->AnimationFrame - 24) < 15) {
            i = 0;
            radius = effect->u.TargetIndex;
            width = radius * 2;
            count = (s16)effect->unk10 + 4;
            for (; i < count; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0DF4)];
                child->Pos = effect->Pos;
                child->Pos.vx += rand() % width - radius;
                child->Pos.vy -= rand() % 233;
                child->Pos.vz += rand() % width - radius;
                child->u.TargetIndex = 0x555;
                child->u.TargetIndex = (child->u.TargetIndex * (rand() % 0xC00 + 0x800)) >> 12;
                child->unk10 = child->u.TargetIndex >> 4;
                child->unk12 = -(rand() % 120 + 100);
            }
        }
        if (effect->AnimationFrame == 28) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0CCC)];
            child->Pos = effect->Pos;
            child->Scale = effect->Scale;
            child->u14.Step = -80;
        }
        if (effect->AnimationFrame == 60) {
            for (i = 0; i < 10; i++) {
                if ((1 << i) & D_801DBD10) {
                    func_800D5774(i);
                }
            }
        }
        if (effect->AnimationFrame >= 75) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B18D8(void) {
    Lv5DeathData* effect;
    Lv5DeathData* child;
    s32 scale;
    s32 radius;
    s32 count;
    s32 i;
    u16 frame;
    s32 width;

    if (!D_80062D98) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        frame = effect->AnimationFrame;
        if ((u32)(frame - 10) < 23 && (s16)((s16)frame % 3) == 0) {
            scale = (effect->u.TargetIndex << 12) / 700;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0F08)];
            child->Pos = effect->Pos;
            child->Scale = 0;
            child->u.TargetIndex = scale >> 1;
            child->unk10 = scale / 8;
            child->unk12 = (scale / 3) * 2;
            child->u14.Magnitude = child->unk12 / 8;
        }
        if ((u32)((u16)effect->AnimationFrame - 24) < 15) {
            i = 0;
            radius = effect->u.TargetIndex;
            width = radius * 2;
            count = (s16)effect->unk10 + 4;
            for (; i < count; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0DF4)];
                child->Pos = effect->Pos;
                child->Pos.vx += rand() % width - radius;
                child->Pos.vy += rand() % 233 + 100;
                child->Pos.vz += rand() % width - radius;
                child->u.TargetIndex = 0x555;
                child->u.TargetIndex = (child->u.TargetIndex * (rand() % 0xC00 + 0x800)) >> 12;
                child->unk10 = child->u.TargetIndex >> 4;
                child->unk12 = rand() % 100 + 90;
            }
        }
        if (effect->AnimationFrame == 28) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0CCC)];
            child->Pos = effect->Pos;
            child->Pos.vy += 0x200;
            child->Scale = effect->Scale;
            child->u14.Magnitude = 60;
        }
        if (effect->AnimationFrame == 60) {
            for (i = 0; i < 10; i++) {
                if ((1 << i) & D_801DBD10) {
                    func_800D5774(i);
                }
            }
        }
        if (effect->AnimationFrame >= 75) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B1D04(void) {
    s32 actor;
    s32 count;
    Lv5DeathData* effect;

    actor = 0;
    count = 0;
    for (; actor < 10; actor++) {
        if ((1 << actor) & D_801DBD10) {
            count++;
            if (count == 1) {
                D_801DBD14 = actor;
            }
        }
    }
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    if (count == 1) {
        if (D_801DBD1C != 0) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B18D8)];
            BattleGetPartPosition(D_801DBD14, g_BattleModels[D_801DBD14].boneIndices[0], &effect->Pos);
            effect->Pos.vy = g_BattleModels[D_801DBD14].rootTrans.vy - 0xA00;
            BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801DBD10), 0x1A7);
        } else {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B14BC)];
            BattleGetPartPosition(D_801DBD14, g_BattleModels[D_801DBD14].boneIndices[0], &effect->Pos);
            effect->Pos.vy = g_BattleModels[D_801DBD14].rootTrans.vy;
            BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801DBD10), 0x1A7);
        }
        effect->Scale = g_BattleModels[D_801DBD14].rootRot.vy;
        effect->u.TargetIndex = 700;
        effect->unk10 = 0;
    } else {
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B14BC)];
        BattleEntityGetCenter(D_801DBD10, &effect->Pos);
        effect->Pos.vy = g_BattleModels[D_801DBD18].rootTrans.vy;
        effect->Scale = g_BattleModels[D_801DBD18].rootRot.vy;
        effect->u.TargetIndex = 1400;
        effect->unk10 = 1;
        BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801DBD10), 0x1A7);
    }
    BattleEffectRegister(func_801B10D0);
}

void func_801B1FF8(s32 targetMask, s32 callbackArg) {
    D_801DBD0C = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B2084, 0, 0, 0);
    BattleEffectRegister(func_801B1D04);
    D_801DBD10 = targetMask;
    D_801DBD18 = callbackArg;
}
