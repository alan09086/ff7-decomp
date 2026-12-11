//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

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

typedef struct {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 unk2; // inferred
    /* 0x04 */ s16 unk4; // inferred
    /* 0x06 */ u16 unk6; // inferred
    /* 0x08 */ s16 unk8; // inferred
    /* 0x0A */ char padA[2];
    /* 0x0C */ s16 unkC;  // inferred
    /* 0x0E */ u16 unkE;  // inferred
    /* 0x10 */ s16 unk10; // inferred
    /* 0x12 */ char pad12[2];
} AerogaSlot; // size:0x14

extern s16 D_801B0A68[][3];
extern s16 D_801B0A94[];
extern s16 D_801B0A64;
extern AerogaSlot D_801B0AA8[0xC8];
extern u8 D_801B1A48[2][0xC000];
extern void* D_801C9A48;
extern Hari1000Data g_BattleEffectSlots[];

void func_801B09F0(s32 targetMask, s32 callbackArg);
void func_801B008C(AerogaSlot* slot);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B09F0(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801C9A48 = D_801B1A48[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B008C(AerogaSlot* slot) {
    SVECTOR corners[4];
    CVECTOR color;
    CVECTOR nextColor;
    long p;
    long flag;
    POLY_G4* quad;
    s32 depth;
    s32 code;
    s16 frame;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    corners[0].vx = slot->unk4;
    corners[0].vy = (s16)slot->unk6 - 50;
    corners[0].vz = slot->unk8;
    corners[1].vx = slot->unkC;
    corners[1].vy = (s16)slot->unkE - 50;
    corners[1].vz = slot->unk10;
    corners[2].vx = slot->unk4;
    corners[2].vy = slot->unk6 + 50;
    corners[2].vz = slot->unk8;
    corners[3].vx = slot->unkC;
    corners[3].vy = slot->unkE + 50;
    corners[3].vz = slot->unk10;
    code = 0x3A000000;
    quad = D_801C9A48;
    depth = RotAverage4(&corners[0], &corners[1], &corners[2], &corners[3], (long*)&quad->x0, (long*)&quad->x1,
                        (long*)&quad->x2, (long*)&quad->x3, &p, &flag);
    if (depth > 0) {
        color.r = (D_801B0A68[(s16)(slot->unk2 % 7)][0] * D_801B0A64) >> 1;
        color.g = (D_801B0A68[(s16)(slot->unk2 % 7)][1] * D_801B0A64) >> 1;
        color.b = (D_801B0A68[(s16)(slot->unk2 % 7)][2] * D_801B0A64) >> 1;
        nextColor.r = (D_801B0A68[(slot->unk2 + 1) % 7][0] * D_801B0A64) >> 1;
        nextColor.g = (D_801B0A68[(slot->unk2 + 1) % 7][1] * D_801B0A64) >> 1;
        nextColor.b = (D_801B0A68[(slot->unk2 + 1) % 7][2] * D_801B0A64) >> 1;
        quad->tag = 0x08000000;
        PSYZ_TAG_WORD(quad, 0x08000000);
        *(s32*)&quad->r0 = *(s32*)&quad->r2 = color.r | code | (color.g << 8) | (color.b << 16);
        *(s32*)&quad->r1 = *(s32*)&quad->r3 = nextColor.r | code | (nextColor.g << 8) | (nextColor.b << 16);
        AddPrim(&g_cDb->unk70[depth >> 2], quad);
        D_801C9A48 = quad + 1;
    }
    if (D_80062D98 == 0) {
        frame = slot->unk2 + 2;
        slot->unk2 = frame;
        if (frame >= 16) {
            slot->state = 0;
        }
    }
}

void func_801B04E8(void) {
    s32 i;

    i = 0;
    do {
        if (D_801B0AA8[i].state != 0) {
            func_801B008C(&D_801B0AA8[i]);
        }
        i++;
    } while (i < 0xC8);
}

AerogaSlot* func_801B055C(void) {
    s32 i;

    i = 0;
    for (; i < 0xC8; i++) {
        if (D_801B0AA8[i].state == 0) {
            D_801B0AA8[i].state = 1;
            return &D_801B0AA8[i];
        }
    }
    return NULL;
}

extern s16 D_801B0A66;

void func_801B05A8(void) {
    Hari1000Data* effect;
    AerogaSlot* slot;
    u16 offsets[4][2]; // [n][0] only: 0 newX, 1 newZ, 2 oldX, 3 oldZ; stride keeps them in the frame
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        i = 0;
        do {
            offsets[2][0] = (rcos(effect->Scale) * effect->DepthBias) >> 12;
            offsets[3][0] = (rsin(effect->Scale) * effect->DepthBias) >> 12;
            effect->Scale = (u16)effect->Scale + 0x100;
            effect->DepthBias = (u16)effect->DepthBias + (u16)effect->unk18;
            offsets[0][0] = (rcos(effect->Scale) * effect->DepthBias) >> 12;
            offsets[1][0] = (rsin(effect->Scale) * effect->DepthBias) >> 12;
            slot = func_801B055C();
            if (slot != NULL) {
                slot->unk4 = offsets[0][0] + (u16)effect->Pos.vx;
                slot->unk6 = (u16)effect->Pos.vy;
                slot->unk8 = offsets[1][0] + (u16)effect->Pos.vz;
                slot->unkC = offsets[2][0] + (u16)effect->Pos.vx;
                slot->unkE = (u16)effect->Pos.vy;
                slot->unk10 = offsets[3][0] + (u16)effect->Pos.vz;
                slot->unk2 = 1 - i;
            }
            i++;
        } while (i < 2);
        if (D_801B0A66 != 0) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0754(void) {
    Hari1000Data* newEffect;
    Hari1000Data* effect;
    s32 phase;
    s32 phaseOffset;
    s16 frame;
    s32 angle;
    s32 random;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B04E8();
    if (D_80062D98 == 0) {
        if (((u16)effect->AnimationFrame < 0x10U) && !((u16)effect->AnimationFrame & 1)) {
            newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B05A8)];
            phase = D_801B0A94[(s32)((u16)effect->AnimationFrame << 0x10) >> 0x11];
            newEffect->Pos.vx = (s16)(u16)effect->Velocity.vx;
            random = rand();
            phaseOffset = (phase << 7) + (u16)effect->Velocity.vy;
            angle = (s32)(phase << 0x17) >> 0xF;
            newEffect->Pos.vy = (random % 100) + phaseOffset - 0x232;
            newEffect->Pos.vz = (s16)(u16)effect->Velocity.vz;
            newEffect->DepthBias = ((s32)(rsin(angle) * 0x258) >> 0xC) + 0xC8;
            newEffect->unk18 = ((s32)(rsin(angle) * 5) >> 0xC) + 5;
            newEffect->Scale = rand() % 0x1000;
        }
        if (effect->AnimationFrame == 0x32) {
            func_800D5774((u32)effect->FrameIndex);
        }
        if (effect->AnimationFrame >= 0x2D) {
            D_801B0A64 -= 1;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x3C) {
            D_801B0A66 = 1;
            effect->StartFrame = -1;
        }
    }
}

void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0754(void);

void func_801B095C(s32 target, s32 arg1) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0754)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Velocity);
    effect->FrameIndex = (s16)target;
    func_800BBA84(0xA3, target, 0x40);
}

void func_801B09F0(s32 targetMask, s32 callbackArg) {
    s32 offset;

    BattleEffectRegister(func_801B0020);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B095C);
    offset = 0xF8C;
    do {
        *(s16*)((u8*)D_801B0AA8 + offset) = 0;
        offset -= 0x14;
    } while (offset >= 0);
}
