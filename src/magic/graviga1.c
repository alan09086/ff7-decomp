//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "../battle/battle.h"

extern BattleSpriteDesc D_801D1798;
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Start;
    SVECTOR End;
    DVECTOR Offset0;
    char pad18[4];
    DVECTOR Offset3;
    char pad20[4];
} GraviEntry;

extern GraviEntry D_801D17B4[];
extern SpriteRenderDesc D_801D177C;
extern void* D_801EFA84;
void BattleAddDrawModePrim(u_long* ot, u16 tpage);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 CallbackArg;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ s16 OffsetX;
    /* 0x12 */ s16 OffsetY;
    /* 0x14 */ s16 OffsetZ;
    /* 0x16 */ char pad16[2];
    /* 0x18 */ s16 DepthBias;
    /* 0x1A */ s16 Scale;
    /* 0x1C */ char pad1C[4];
} BerserkData;
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    char pad04[4];
    SVECTOR Pos;
    SVECTOR Velocity;
    char pad18[8];
} ElecballData;
void BattleFixedPointRampUpdateInit(s32 amount, s32 frames);
void func_801B03A8(void);
extern u8 D_800F5B70;
extern u8 D_800F5B71;
extern u8 D_800F5B72;
void func_801B0000(void);
void func_801B0E54(void);
extern BerserkData g_BattleEffectSlots[];

void func_801B0000(void) {
    BerserkData* effect;
    MATRIX* matrix;
    u16* frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = BattleSetBillboardMatrix(&effect->Pos, 0x1200, 0);
    if (matrix->t[2] > 0) {
        BattleAddDrawModePrim(&g_cDb->unk70[matrix->t[2] >> 4], 0x20);
        frame = &D_801D177C.frameIndex;
        *frame = effect->AnimationFrame;
        D_801EFA84 = func_800D4D90(&D_801D177C, g_cDb->unk70, 12, D_801EFA84);
    }
    if (D_80062D98 == 0) {
        if (++effect->AnimationFrame >= 5) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B00E8(void) {
    ElecballData* effect;
    ElecballData* particle;

    effect = (ElecballData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        particle = (ElecballData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
        particle->Pos = effect->Pos;
        if (++effect->AnimationFrame >= 8) {
            effect->StartFrame = -1;
        }
    }
}

extern BattleSpriteDesc D_801D1788;

void func_801B01C0(void) {
    BerserkData* effect;
    MATRIX* matrix;
    s16 scale;
    s32 frame;
    s8 brightness;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0xF) {
        D_801D1788.b = 0x80;
        D_801D1788.g = 0x80;
        D_801D1788.r = 0x80;
        scale = ((frame * 0x2400) / 15) + 0x100;
    } else if ((frame -= 0xF) < 0x14) {
        D_801D1788.b = 0x80;
        D_801D1788.g = 0x80;
        D_801D1788.r = 0x80;
        scale = 0x2500;
    } else if ((frame -= 0x14) < 0xF) {
        brightness = (-(frame << 7) / 15) - 0x80;
        D_801D1788.b = brightness;
        D_801D1788.g = brightness;
        D_801D1788.r = brightness;
        scale = ((frame * 0x1B00) / 15) + 0x2500;
    } else {
        effect->StartFrame = -1;
        return;
    }
    matrix = BattleSetBillboardMatrix(&effect->Pos, scale, effect->DepthBias);
    if (matrix->t[2] > 0) {
        BattleAddDrawModePrim(&g_cDb->unk70[matrix->t[2] >> 4], 0x20);
        D_801EFA84 = BattleEffectSpriteAdd(&D_801D1788, (u_long**)g_cDb->unk70, 0xC, D_801EFA84);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B03A8(void) {
    SVECTOR vertex;
    s32 unused[2]; // 8 bytes of frame that the function never uses
    MATRIX matrix;
    BerserkData* effect;
    s32 frame;
    s32 brightness;
    s32 depth;
    s32 angle;
    s32 sinValue;
    s32 product;
    s32 i;
    u16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        brightness = (frame << 7) / 5;
        D_801D1798.b = brightness;
        D_801D1798.g = brightness;
        D_801D1798.r = brightness;
    } else if ((frame -= 5) < 0x1E) {
        brightness = 0x80;
        D_801D1798.b = brightness;
        D_801D1798.g = brightness;
        D_801D1798.r = brightness;
    } else if ((frame -= 0x1E) < 5) {
        brightness = (-(frame << 7) / 5) - 0x80;
        D_801D1798.b = brightness;
        D_801D1798.g = brightness;
        D_801D1798.r = brightness;
    } else {
        effect->StartFrame = -1;
        return;
    }

    depth = (s32)(effect->DepthBias *
                  (((s32)(rsin(((effect->StartFrame + effect->AnimationFrame) << 0xC) / 30) << 0xA) >> 0xC) + 0xC00)) >>
            0xC;
    i = 0;
    do {
        angle = (effect->AnimationFrame << 6) + (i << 8);
        sinValue = rsin(angle);
        vertex.vx = (u16)((s32)(((s32)(sinValue * rcos(angle)) >> 0xC) * depth) >> 0xC);
        product = rcos(angle) * depth;
        i += 1;
        vertex.vz = 0;
        vertex.vy = (u16)(product >> 0xC);
        RotMatrixYXZ((SVECTOR*)&effect->OffsetX, &matrix);
        ApplyMatrixSV(&matrix, &vertex, &vertex);
        vertex.vx += (u16)effect->Pos.vx;
        vertex.vy += (u16)effect->Pos.vy;
        vertex.vz += (u16)effect->Pos.vz;
        BattleSetBillboardMatrix(&vertex, 0x900, 0);
        D_801EFA84 = BattleEffectSpriteAdd(&D_801D1798, (u_long**)g_cDb->unk70, 0xC, D_801EFA84);
    } while (i < 0x10);
    if (D_80062D98 == 0) {
        nextFrame = effect->AnimationFrame + 1;
        effect->OffsetX = (u16)effect->OffsetX + 0x50;
        effect->OffsetY += 0x40;
        effect->OffsetZ += 0x50;
        effect->AnimationFrame = nextFrame;
    }
}

extern u8 D_801D17AC;
extern u8 D_801D17AD;
extern u8 D_801D17AE;
extern s16 D_801D17B0;

void func_801B0634(void) {
    BerserkData* effect;
    MATRIX* matrix;
    s16* frameSlot;
    s32 frame;
    u8 brightness;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        brightness = (frame << 7) / 5;
        D_801D17AC = D_801D17AD = D_801D17AE = brightness;
    } else if ((frame -= 5) < 40) {
        brightness = 0x80;
        D_801D17AC = D_801D17AD = D_801D17AE = brightness;
    } else if ((frame -= 40) < 5) {
        brightness = -(frame << 7) / 5 + 0x80;
        D_801D17AC = D_801D17AD = D_801D17AE = brightness;
    } else {
        effect->StartFrame = -1;
        return;
    }
    frameSlot = &D_801D17B0;
    *frameSlot = (effect->AnimationFrame + effect->StartFrame) % 12;
    matrix = BattleSetBillboardMatrix(&effect->Pos, effect->Scale, effect->DepthBias);
    matrix->t[0] += effect->OffsetX;
    matrix->t[1] += effect->OffsetY;
    SetTransMatrix(matrix);
    D_801EFA84 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u_long**)g_cDb->unk70, 12, D_801EFA84);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B07D8(GraviEntry* entry) {
    s32 depth;
    s32 flag;
    SVECTOR* points;
    POLY_G4* prim;
    s32 otz;
    s32 frame;
    s16 deltaX;
    s16 deltaY;
    u16 startX;
    u16 startY;
    u16 endX;
    u16 endY;

    points = (SVECTOR*)0x1F800000;
    endX = entry->End.vx;
    ((SVECTOR*)0x1F800008)->vx = endX;
    startX = entry->Start.vx;
    deltaX = endX - startX;
    points[0].vx = startX;
    points[2].vx = deltaX;
    endY = entry->End.vy;
    points[1].vy = endY;
    startY = entry->Start.vy;
    points[0].vz = 0;
    points[1].vz = 0;
    points[2].vz = 0;
    deltaY = endY - startY;
    points[0].vy = startY;
    points[2].vy = deltaY;
    frame = entry->AnimationFrame;
    if (frame < 2) {
        ((SVECTOR*)0x1F800008)->vx = startX + (deltaX * frame) / 2;
        points[1].vy = startY + (deltaY * frame) / 2;
    } else {
        frame -= 2;
        if (frame < 2) {
            points[0].vx = startX + (deltaX * frame) / 2;
            points[0].vy = startY + (deltaY * frame) / 2;
        } else {
            entry->StartFrame = -1;
            return;
        }
    }
    prim = D_801EFA84;
    otz =
        RotTransPers3(points, &points[1], &points[1], (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x2, &depth, &flag);
    if (!(flag & 0x60000)) {
        prim->tag = 0x08000000;
        PSYZ_TAG_WORD(prim, 0x08000000);
        *(s32*)&prim->r3 = 0x3A000000;
        *(s32*)&prim->r1 = 0x3A000000;
        *(s32*)&prim->r0 = 0x3A000000;
        *(s32*)&prim->r2 = 0x3A606060;
        prim->x0 = (u16)prim->x2 + (u16)entry->Offset0.vx;
        prim->y0 = (u16)prim->y2 + (u16)entry->Offset0.vy;
        prim->x3 = (u16)prim->x2 + (u16)entry->Offset3.vx;
        prim->y3 = (u16)prim->y2 + (u16)entry->Offset3.vy;
        AddPrim(&g_cDb->unk70[otz >> 2], prim);
        D_801EFA84 = prim + 1;
    }
    if (D_80062D98 == 0) {
        entry->AnimationFrame = (s16)((u16)entry->AnimationFrame + 1);
    }
}

void func_801B07D8(GraviEntry* entry);

s32 func_801B0A34(void) {
    s32 offset;
    s32 activeCount;
    s32 emptyFrame;
    s32 i;
    u8* entry;

    activeCount = 0;
    i = 0;
    emptyFrame = -1;
    entry = (u8*)D_801D17B4;
    offset = 0;
    do {
        if (*(s16*)&((u8*)D_801D17B4)[offset] != emptyFrame) {
            func_801B07D8((GraviEntry*)entry);
            activeCount += 1;
        }
        offset += 0x24;
        i += 1;
        entry += 0x24;
    } while (i < 0x14);
    return activeCount;
}

void func_801B0AC8(void) {
    SVECTOR* normal;
    BerserkData* effect;
    VECTOR* direction;
    MATRIX* matrix;
    s32 particle;
    s32 i;
    s32 innerRadius;
    s32 outerRadius;
    s32 radius;
    s32 angle;
    s32 sin;
    s32 cos;

    normal = (SVECTOR*)0x1F800010;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    direction = (VECTOR*)0x1F800000;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 40) {
            for (particle = 0; particle < 5; particle++) {
                for (i = 0; i < 20; i++) {
                    if (D_801D17B4[i].StartFrame == -1) {
                        D_801D17B4[i].AnimationFrame = 0;
                        D_801D17B4[i].StartFrame = 0;
                        innerRadius = rand() % 1500 + 500;
                        outerRadius = rand() % 1000 + 1000;
                        radius = innerRadius + outerRadius;
                        angle = rand() & 0xFFF;
                        sin = rsin(angle);
                        cos = rcos(angle);
                        D_801D17B4[i].Start.vx = (radius * sin) >> 12;
                        D_801D17B4[i].Start.vy = (radius * cos) >> 12;
                        D_801D17B4[i].End.vx = (innerRadius * sin) >> 12;
                        D_801D17B4[i].End.vy = (innerRadius * cos) >> 12;
                        direction->vx = D_801D17B4[i].End.vy - D_801D17B4[i].Start.vy;
                        direction->vy = D_801D17B4[i].Start.vx - D_801D17B4[i].End.vx;
                        direction->vz = 0;
                        VectorNormalS(direction, normal);
                        D_801D17B4[i].Offset0.vx = (normal->vx + normal->vy) >> 12;
                        D_801D17B4[i].Offset0.vy = (normal->vy - normal->vx) >> 12;
                        D_801D17B4[i].Offset3.vx = (normal->vy - normal->vx) >> 12;
                        D_801D17B4[i].Offset3.vy = (-normal->vy - normal->vx) >> 12;
                        break;
                    }
                }
            }
        }
        effect->AnimationFrame++;
    }
    matrix = BattleSetBillboardMatrix(&effect->Pos, 0x1000, 0);
    BattleAddDrawModePrim(&g_cDb->unk70[matrix->t[2] >> 4], 0x20);
    if (func_801B0A34() == 0) {
        effect->StartFrame = -1;
    }
    BattleAddDrawModePrim(&g_cDb->unk70[matrix->t[2] >> 4], 0x40);
}

void func_801B0E54(void) {
    SVECTOR destination;
    SVECTOR unused; // The original stack frame reserves another vector.
    BerserkData* effect;
    BerserkData* spawned;
    SVECTOR* position;
    s32 frame;
    s16 caster;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame == 0) {
            BattleFixedPointRampUpdateInit(0x400, 4);
            D_800F5B70 = 0xFF;
            D_800F5B71 = 0xFF;
            D_800F5B72 = 0xFF;
        }
        frame -= 4;
        if (frame == 0) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B00E8)];
            caster = effect->CallbackArg;
            position = &spawned->Pos;
            BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[0], position);
            destination = effect->Pos;
            spawned->OffsetX = (destination.vx - spawned->Pos.vx) / 8;
            spawned->OffsetY = (destination.vy - spawned->Pos.vy) / 8;
            spawned->OffsetZ = (destination.vz - spawned->Pos.vz) / 8;
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(position), 0x50);
        }
        if (frame == 0xC) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B03A8)];
            spawned->StartFrame = 0;
            spawned->Pos = effect->Pos;
            spawned->DepthBias = 0x3E8;
            spawned->OffsetZ = 0;
            spawned->OffsetY = 0;
            spawned->OffsetX = 0;
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B03A8)];
            spawned->StartFrame = 0xF;
            spawned->Pos = effect->Pos;
            spawned->DepthBias = 0x3E8;
            spawned->OffsetX = 0;
            spawned->OffsetY = 0x400;
            spawned->OffsetZ = 0;
        }
        if (frame == 8) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0634)];
            spawned->StartFrame = 0;
            spawned->Pos = effect->Pos;
            spawned->OffsetX = 0;
            spawned->OffsetY = -0x1F4;
            spawned->DepthBias = -(u16)g_BattleModels[effect->TargetIndex].collisionRadius;
            spawned->Scale = 0x2000;
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0634)];
            spawned->StartFrame = 2;
            spawned->Pos = effect->Pos;
            spawned->OffsetX = -0x12C;
            spawned->OffsetY = 0;
            spawned->DepthBias = -(u16)g_BattleModels[effect->TargetIndex].collisionRadius;
            spawned->Scale = 0x2000;
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0634)];
            spawned->StartFrame = 4;
            spawned->Pos = effect->Pos;
            spawned->OffsetX = 0x12C;
            spawned->OffsetY = 0xC8;
            spawned->DepthBias = -(u16)g_BattleModels[effect->TargetIndex].collisionRadius;
            spawned->Scale = 0x2000;
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B01C0)];
            spawned->Pos = effect->Pos;
            spawned->DepthBias = -(u16)g_BattleModels[effect->TargetIndex].collisionRadius;
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&spawned->Pos), 0x4A);
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0AC8)];
            spawned->Pos = effect->Pos;
        }
        if (frame == 15) {
            func_800D5774(effect->TargetIndex);
        }
        if (frame >= 15) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1348(s32 target, s32 callbackArg) {
    BerserkData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0E54)];
    effect->TargetIndex = target;
    effect->CallbackArg = callbackArg;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
}

extern u8 D_801D1A84[];

void func_801B13D4(void) {
    BerserkData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EFA84 = (effect->AnimationFrame * 0xF000) + D_801D1A84;
    effect->AnimationFrame = (u16)effect->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        BattleFixedPointRampUpdateInit(0, 4);
        effect->StartFrame = -1;
    }
}

extern u_long D_801B14F4[];

void func_801B1464(s32 targetMask, s32 callbackArg) {
    s32 offset;
    s32 startFrame;

    BattleSetLoadTimToVram(D_801B14F4, 0, 0, 0);
    BattleEffectRegister(func_801B13D4);
    startFrame = -1;
    offset = 0x2AC;
    do {
        *(s16*)&((u8*)D_801D17B4)[offset] = startFrame;
        offset -= 0x24;
    } while (offset >= 0);
    MagicAnimationRegister(targetMask, callbackArg, 8, func_801B1348);
}
