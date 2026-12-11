//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include <libc.h>

#include "../battle/battle.h"

extern s16 D_801B3050;
extern u8 D_800FA6D4;

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    char pad0C[8];
    s16 Angle;
    s16 AngleStep;
    s16 Radius;
    char pad1A[6];
} LaserOrbitData;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern s32 D_801B2F8C;
extern u16 D_801B3068[2];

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

extern u8 D_801B577C[2][0xC000];
extern void* D_801CD77C;
extern Hari1000Data g_BattleEffectSlots[];

void func_801B0E20(s32 targetMask, s32 callbackArg);

static void func_801B0010(s32 targetMask, s32 callbackArg) { func_801B0E20(targetMask, callbackArg); }

static void func_801B0030(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801CD77C = D_801B577C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

extern s32 D_801B2F24;
extern s16 D_801B305C;

void func_801B009C(void) {
    MATRIX matrix;
    VECTOR scale = {0x1800, 0x1800, 0x1800, 0};
    Hari1000Data* effect;
    s16* frameSlot;
    s16 frames;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&effect->Velocity, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    frameSlot = &D_801B305C;
    *frameSlot = effect->AnimationFrame % D_801B2F24;
    D_801CD77C = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 12, D_801CD77C);
    if (D_80062D98 == 0) {
        frames = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frames;
        if (frames == 8) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B01F8(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801B3068[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801B3068 - 8);
    D_801CD77C = func_800D4D90(desc, g_cDb->unk70, 12, D_801CD77C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801B2F8C) {
            effect->StartFrame = -1;
        }
    }
}

typedef struct {
    /* 0x00 */ s16 active;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ u16 unk4; // inferred
    /* 0x06 */ u16 unk6; // inferred
    /* 0x08 */ u16 unk8; // inferred
    /* 0x0A */ char padA[2];
    /* 0x0C */ u16 unkC;  // inferred
    /* 0x0E */ u16 unkE;  // inferred
    /* 0x10 */ u16 unk10; // inferred
    /* 0x12 */ char pad12[2];
} Laser2Slot; // size = 0x14

extern Laser2Slot D_801B306C[500];

Laser2Slot* func_801B02B4(void) {
    s16 i;

    for (i = 0; i < 500; i++) {
        if (D_801B306C[i].active == 0) {
            D_801B306C[i].active = 1;
            D_801B306C[i].unk02 = 0;
            return &D_801B306C[i];
        }
    }
    return NULL;
}

void func_801B0340(void) {
    Laser2Slot* slot;
    POLY_G4* quad;
    SVECTOR points[4];
    s32 p;
    s32 flag;
    s32 otz;
    s32 shade;
    u32 halfShade;
    s16 i;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    for (i = 0; i < 500; i++) {
        if (D_801B306C[i].active != 0) {
            slot = &D_801B306C[i];
            points[0].vx = slot->unk4;
            points[0].vy = slot->unk6 + 0x14;
            points[0].vz = slot->unk8;
            points[2].vx = slot->unk4;
            points[2].vy = (s16)slot->unk6 - 0x14;
            points[2].vz = slot->unk8;
            points[1].vx = slot->unkC;
            points[1].vy = slot->unkE + 0x14;
            points[1].vz = slot->unk10;
            points[3].vx = slot->unkC;
            points[3].vy = (s16)slot->unkE - 0x14;
            points[3].vz = slot->unk10;
            quad = D_801CD77C;
            otz = RotAverage4(&points[0], &points[1], &points[2], &points[3], (long*)&quad->x0, (long*)&quad->x1,
                              (long*)&quad->x2, (long*)&quad->x3, &p, &flag);
            if (otz > 0) {
                quad->code = 0x3A;
                quad->tag = 0x08000000;
                PSYZ_TAG_WORD(quad, 0x08000000);
                shade = 0x80 - (D_801B306C[i].unk02 * 0x10);
                halfShade = (u32)(shade << 0x10) >> 0x11;
                quad->r3 = 0;
                quad->r2 = 0;
                quad->r1 = 0;
                quad->r0 = 0;
                quad->g3 = (u8)halfShade;
                quad->g2 = (u8)halfShade;
                quad->g1 = (u8)halfShade;
                quad->g0 = (u8)halfShade;
                quad->b3 = shade;
                quad->b2 = shade;
                quad->b1 = shade;
                quad->b0 = shade;
                AddPrim(&g_cDb->unk70[otz >> 2], quad);
                D_801CD77C = (u8*)(quad + 1);
            }
        }
    }
}

void func_801B0558(void) {
    Hari1000Data* effect;
    Laser2Slot* slots;
    s16 frames;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B0340();
    if (D_80062D98 == 0) {
        slots = D_801B306C;
        for (i = 0; i < 500; i++) {
            if (D_801B306C[i].active != 0) {
                frames = D_801B306C[i].unk02 + 1;
                slots[i].unk02 = frames;
                if (frames == 8) {
                    D_801B306C[i].active = 0;
                }
            }
        }
        frames = effect->AnimationFrame + 1;
        effect->AnimationFrame = frames;
        if (frames == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B065C(LaserOrbitData* effect, SVECTOR* pos) {
    pos->vx = effect->Pos.vx + ((rcos(effect->Angle) * effect->Radius) >> 12);
    pos->vy = effect->Pos.vy;
    pos->vz = effect->Pos.vz + ((rsin(effect->Angle) * effect->Radius) >> 12);
}

void func_801B06EC(void) {
    Hari1000Data* effect;
    Laser2Slot* slot;
    s32 unused[4]; // 16 bytes of frame that the function never uses
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        slot = func_801B02B4();
        if (slot != NULL) {
            func_801B065C((LaserOrbitData*)effect, (SVECTOR*)&slot->unk4);
        }
        if (effect->AnimationFrame < 0xA) {
            effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
            effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
            effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Velocity.vz;
            effect->unk18 = (rsin(effect->AnimationFrame * 0xC8) * effect->Rotation) >> 12;
        } else {
            effect->Scale = (u16)effect->Scale + (u16)effect->DepthBias;
            effect->unk18 -= effect->unk18 / 16;
        }
        if (slot != NULL) {
            func_801B065C((LaserOrbitData*)effect, (SVECTOR*)&slot->unkC);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x10) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B082C(void) {
    SVECTOR offset;
    SVECTOR targetPos;
    MATRIX matrix;
    s32 flags;
    Hari1000Data* spawned;
    Hari1000Data* effect;
    s16 i;
    s16 targetHeight;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B009C)];
            spawned->Velocity.vz = 0;
            spawned->Velocity.vx = 0;
            spawned->Velocity.vy = ratan2(effect->Velocity.vx - effect->Pos.vx, effect->Velocity.vz - effect->Pos.vz);
            offset.vy = 0;
            offset.vx = 0;
            offset.vz = 400;
            RotMatrixYXZ(&spawned->Velocity, &matrix);
            matrix.t[2] = 0;
            matrix.t[1] = 0;
            matrix.t[0] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&offset, &offset, &flags);
            spawned->Pos.vx = (u16)effect->Pos.vx + (u16)offset.vx;
            spawned->Pos.vy = (u16)effect->Pos.vy + (u16)offset.vy;
            spawned->Pos.vz = (u16)effect->Pos.vz + (u16)offset.vz;
            spawned->Velocity.vy = (u16)spawned->Velocity.vy - 0x400;
            i = 0;
            BattleGetPartPosition(effect->FrameIndex, g_BattleModels[effect->FrameIndex].boneIndices[10], &targetPos);
            targetHeight = targetPos.vy - 200;
            for (; i < 10; i++) {
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B06EC)];
                spawned->Pos.vx = (u16)effect->Pos.vx + (u16)offset.vx;
                spawned->Pos.vy = (u16)effect->Pos.vy + (u16)offset.vy;
                spawned->Pos.vz = (u16)effect->Pos.vz + (u16)offset.vz;
                spawned->Velocity.vx = (effect->Velocity.vx - spawned->Pos.vx) / 10;
                spawned->Velocity.vy = ((s16)(targetHeight / 10) * i - spawned->Pos.vy) / 10;
                spawned->Velocity.vz = (effect->Velocity.vz - spawned->Pos.vz) / 10;
                if (!(i & 1)) {
                    spawned->Scale = rand() % 512 - 256;
                    spawned->DepthBias = D_801B3050 * 384;
                } else {
                    spawned->Scale = rand() % 512 + 1792;
                    spawned->DepthBias = -(D_801B3050 * 384);
                }
                spawned->unk18 = 0;
                spawned->Rotation = ((rsin(i * 204) * 900) >> 12) + 300;
            }
        }
        if (effect->AnimationFrame == 10) {
            func_800D5774(effect->FrameIndex);
        }
        if ((u32)((u16)effect->AnimationFrame - 11) < 4) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B01F8)];
            BattleGetPartPosition(effect->FrameIndex, g_BattleModels[D_800FA6D4].boneIndices[0], &spawned->Pos);
            spawned->Pos.vx += rand() % 1000 - 500;
            spawned->Pos.vy += rand() % 1000 - 500;
            spawned->Pos.vz += rand() % 1000 - 500;
        }
        if (++effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0558(void);
void func_801B082C(void);
extern s16 D_801B3050;

void func_801B0D30(s32 arg0, s32 arg1) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B082C)];
    BattleGetPartPosition(arg1, g_BattleModels[arg1].boneIndices[8], &effect->Pos);
    BattleGetPartPosition(arg0, g_BattleModels[arg0].boneIndices[0], &effect->Velocity);
    effect->FrameIndex = arg0;
    if (effect->Pos.vz > effect->Velocity.vz) {
        D_801B3050 = -1;
    }
    BattleEffectRegister(func_801B0558);
}

void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0D30(s32 arg0, s32 arg1);
extern u_long D_801B0EE0[];

void func_801B0E20(s32 targetMask, s32 callbackArg) {
    s16 i;

    BattleEffectRegister(func_801B0030);
    BattleSetLoadTimToVram(D_801B0EE0, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0D30);
    func_800BBA84(0x6C, callbackArg, 0x40);
    for (i = 0; i < 500; i++) {
        D_801B306C[i].active = 0;
    }
}
