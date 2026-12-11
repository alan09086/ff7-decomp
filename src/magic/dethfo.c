//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR position;
    struct {
        s16 Angle;
        s16 Step;
    } Rotation[3];
    u16 unk18;
    s16 Spread;
    char pad1C[4];
} DethfoData;
extern DethfoData g_BattleEffectSlots[];
extern s32 D_801B7920[];
extern u_long D_801B0B5C[];
extern s32 D_801D0820;
extern CVECTOR D_800F5B70;
void func_801B09A0(void);
void func_801B073C(void);
extern void* D_801D0818;
extern char D_801B8818[];
extern char D_801C4818[];
extern s32* D_801D081C;
extern s16 D_801B7004[];
extern s16 D_801B8004[];

void func_801B0A90(s32 targetMask);

static void func_801B0000(void) {
    D_801D0818 = g_dbIndex == 0 ? D_801B8818 : D_801C4818;
    if (g_BattleEffectCount < 2) {
        *D_801D081C = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B0A90(targetMask); }

extern s8 D_801B880C;

void func_801B0074(void) {
    DethfoData* slot;
    s8* spriteU;
    s32 scaleAndBias;
    s32 frameU;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    spriteU = &D_801B880C;
    frameU = slot->AnimationFrame << 5;
    *spriteU = frameU;
    scaleAndBias = slot->unk18 << 16;
    BattleSetBillboardMatrix(&slot->position, scaleAndBias >> 16, -(scaleAndBias >> 20));
    D_801D0818 = BattleEffectSpriteAdd((BattleSpriteDesc*)(spriteU - 4), g_cDb->unk70, 0xC, D_801D0818);
    if (slot->AnimationFrame >= 7) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        slot->AnimationFrame++;
    }
}

void func_801B0144(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    DethfoData* effect;
    DethfoData* particle;
    ModelRenderDesc* desc;
    s32 spread;
    s32 particleScale;
    s32 i;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = effect->Rotation[0].Angle;
    rotation.vy = effect->Rotation[1].Angle;
    rotation.vz = effect->Rotation[2].Angle;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->position.vx;
    matrix.t[1] = effect->position.vy;
    matrix.t[2] = effect->position.vz;
    scale.vx = scale.vy = scale.vz = (s16)effect->unk18;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801B7920;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    frame = effect->AnimationFrame;
    if (frame < 8) {
        desc->color = 0x1000 - (frame << 9);
    } else if (frame >= 16) {
        desc->color = (frame - 16) << 9;
    }
    SetFarColor(0, 0, 0);
    D_801D0818 = func_800D29D4(desc, g_cDb->unk70, 12, D_801D0818);
    if (effect->AnimationFrame >= 24) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 20) {
            particleScale = (effect->Spread << 12) / 350;
            spread = effect->Spread;
            for (i = 0; i < 4; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
                particle->position = effect->position;
                particle->position.vx += rand() % (spread * 2) - spread;
                particle->position.vy += rand() % (spread * 2) - spread;
                particle->position.vz += rand() % (spread * 2) - spread;
                particle->unk18 = ((s16)(rand() % 0x1000 + 0x800) * particleScale) >> 12;
            }
        }
        effect->Rotation[0].Angle += effect->Rotation[0].Step;
        effect->Rotation[1].Angle += effect->Rotation[1].Step;
        effect->Rotation[2].Angle += effect->Rotation[2].Step;
        effect->AnimationFrame++;
    }
}

s32 func_801B04CC(s32 angle) {
    s32 value;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            value = D_801B8004[angle];
        } else {
            value = D_801B8004[0x800 - angle];
        }
    } else {
        if (angle < 0xC00) {
            value = -D_801B7004[angle];
        } else {
            value = -D_801B8004[0x1000 - angle];
        }
    }
    return value;
}

void func_801B0570(s32 amplitude, s32 angleStep, s32 startAngle, s32 intensity) {
    s32 angle;
    s32 xOffset;
    s32 originX = 0x4D;
    s32 color;
    s32 size;
    u32 slot;
    u16 index;
    s32 count;
    SPRT* prim;

    angle = startAngle;
    color = (intensity << 16) + (intensity << 8) + intensity;
    index = 0;
    slot = 0x3FF00000;
    size = 0x200A6;
    count = 0;
    prim = D_801D0818;
    do {
        if (amplitude != 0) {
            xOffset = amplitude * func_801B04CC(angle) >> 12;
            angle += angleStep;
        } else {
            xOffset = 0;
        }
        prim->y0 = index;
        index += 1;
        *(u_long*)&prim->u0 = slot;
        slot += 0x100;
        count += 1;
        *(u_long*)&prim->r0 = color;
        prim->x0 = originX;
        prim->x0 += xOffset;
        *(u_long*)&prim->w = size;
        setlen(prim, 4);
        setcode(prim, 0x66);
        addPrim(&g_cDb->unk70[4], prim);
        prim++;
    } while (count < 0xA6);
    SetDrawMode((DR_MODE*)prim, 0, 1, 0xAC, NULL);
    addPrim(&g_cDb->unk70[4], prim);
    D_801D0818 = (u8*)prim + sizeof(DR_MODE);
}

void func_801B073C(void) {
    DethfoData* slot;
    DethfoData* newSlot;
    s32 waveOffset;
    s32 frame;
    s32 frameScaled;
    s32 scaleFrame;
    s32 waveScale;
    s32 fadeFrame;
    s32 fade;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = slot->AnimationFrame;
    frameScaled = frame << 7;
    if (frame < 0x15) {
        waveOffset = rcos(frame * 0x33);
        waveOffset = (waveOffset << 7) >> 12;
    } else if (frame >= 0x32) {
        waveOffset = rsin((frame - 0x32) * 0x33);
        waveOffset = (waveOffset << 8) >> 12;
    } else {
        waveOffset = 0;
    }
    scaleFrame = slot->AnimationFrame;
    if (scaleFrame < 0x10) {
        waveScale = scaleFrame * 8;
    } else if (scaleFrame < 0x3A) {
        waveScale = 0x80;
    } else {
        waveScale = 0x80 - ((scaleFrame - 0x3A) * 0xA);
    }
    if (slot->AnimationFrame == 0x15) {
        newSlot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0144)];
        newSlot->position = slot->position;
        newSlot->Rotation[0].Step = 0x84;
        newSlot->Rotation[1].Step = 0x30;
        newSlot->Rotation[0].Angle = 0;
        newSlot->Rotation[1].Angle = 0;
        newSlot->Rotation[2].Angle = 0;
        newSlot->Rotation[2].Step = -0x52;
        newSlot->unk18 = ((s16)slot->unk18 << 0xC) / 800;
        newSlot->Spread = slot->unk18;
    }
    func_801B0570(waveOffset, 0x20, frameScaled, waveScale);
    fadeFrame = slot->AnimationFrame;
    if (fadeFrame < 0xC) {
        D_800F5B70.b = 0;
        D_800F5B70.g = 0;
        D_800F5B70.r = 0;
        fade = slot->AnimationFrame << 8;
    } else if (fadeFrame >= 0x3E) {
        fade = 0xC00 - ((fadeFrame - 0x3E) * 0x180);
    } else {
        fade = 0xC00;
    }
    if (slot->AnimationFrame >= 0x46) {
        fade = 0;
        slot->StartFrame = -1;
    }
    D_800F5B74 = fade;
    if (D_80062D98 == 0) {
        if (slot->AnimationFrame == 0x37) {
            func_800D5774(D_801D0820);
        }
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

void func_801B09A0(void) {
    DethfoData* slot;
    s32 radius;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    slot->StartFrame = -1;
    slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B073C)];
    BattleGetPartPosition(D_801D0820, g_BattleModels[D_801D0820].boneIndices[0], &slot->position);
    radius = g_BattleModels[D_801D0820].collisionRadius + 0x180;
    if (radius >= 0x76D) {
        radius = 0x76C;
    }
    slot->unk18 = (u16)radius;
}

void func_801B0A90(s32 targetMask) {
    s32 i;
    s32 count;

    D_801D081C = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0B5C, 0, 0, 0);
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801D0820 = i;
            }
        }
    }
    BattleEffectRegister(func_801B09A0);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x169);
}
