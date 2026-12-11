//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ u16 unk4; // inferred
    /* 0x06 */ u16 unk6; // inferred
    /* 0x08 */ u16 unk8; // inferred
    /* 0x0A */ char padA[2];
    /* 0x0C */ u16 unkC;  // inferred
    /* 0x0E */ u16 unkE;  // inferred
    /* 0x10 */ u16 unk10; // inferred
    /* 0x12 */ u16 unk12; // inferred
    /* 0x14 */ u16 unk14; // inferred
    /* 0x16 */ u16 unk16; // inferred
    /* 0x18 */ s16 unk18;
    /* 0x1A */ char pad1A[6];
} ScopeData; // size = 0x20

extern SVECTOR D_801CF300[311];
extern SVECTOR D_801CFCB8;
extern SpriteRenderDesc D_801B72E0;
extern void* D_801CF2EC;
extern char D_801B72EC[];
extern char D_801C32EC[];
extern s32* D_801CF2F0;
extern SVECTOR D_801CFCC0;
extern VECTOR D_801CFCC8;
extern VECTOR D_801CFCD8;
extern VECTOR D_801CFCE8;
void func_801B04AC(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Angle;
    /* 0x0E */ u16 AngleSpeed;
    /* 0x10 */ u16 Scale;
    /* 0x12 */ u16 Radius;
    /* 0x14 */ u16 Rise;
    /* 0x16 */ u16 RadialSpeed;
    /* 0x18 */ s16 Duration;
    /* 0x1A */ char pad1A[6];
} ScopeMotionData;

typedef struct {
    u8 bytes[8];
} PosBlock;

extern s32 D_801CF2F4;
extern u_long D_801B0ED8[];
extern s32 D_801CF2F8;
extern s32 D_801CF2FC;
extern ScopeData g_BattleEffectSlots[];
void func_801B0B18(void);

void func_801B0E38();

static void func_801B0000(void) {
    D_801CF2EC = g_dbIndex == 0 ? D_801B72EC : D_801C32EC;
    if (g_BattleEffectCount < 2) {
        *D_801CF2F0 = -1;
    }
}

static void func_801B0054(s32 targetMask) {
    D_801CF2F4 = 0;
    func_801B0E38(targetMask);
}

void func_801B007C(s32 targetMask, s32 callbackArg) {
    D_801CF2F4 = 1;
    func_801B0E38(targetMask, callbackArg);
}

extern u16 D_801B72DC;

void func_801B00A8(void) {
    ScopeData* slot;
    SVECTOR rotation;
    SVECTOR position;
    MATRIX matrix;
    u16* frameSlot;
    u16 unk10Before;
    u16 unk16Before;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = &D_801B72DC;
    *frameSlot = slot->AnimationFrame;
    rotation.vx = 0;
    rotation.vy = slot->unkC;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    position.vx = slot->unk12;
    position.vy = 0;
    position.vz = 0;
    ApplyMatrixSV(&matrix, &position, &position);
    position.vx += slot->unk4;
    position.vy += slot->unk6;
    position.vz += slot->unk8;
    BattleSetBillboardMatrix(&position, (s32)(slot->unk10 << 0x10) >> 0x10, -((s32)(slot->unk10 << 0x10) >> 0x12));
    D_801CF2EC = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801CF2EC);
    if (slot->AnimationFrame >= 0xB) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        slot->unk6 += slot->unk14;
        unk10Before = slot->unk10;
        slot->unkC -= slot->unkE;
        slot->AnimationFrame++;
        slot->unk10 = unk10Before + ((s32)(unk10Before << 0x10) >> 0x18);
        slot->unk12 += slot->unk16;
        unk16Before = slot->unk16;
        slot->unk16 = unk16Before + ((s32)(unk16Before << 0x10) >> 0x14);
    }
}

void func_801B0250(void) {
    s32 delta[3];
    SVECTOR* point;
    ScopeData* effect;
    s32 index;
    s32 pointIndex;
    s32 count;
    s32 length;
    u16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    count = 0;
    D_801B72E0.frameIndex = effect->AnimationFrame;
    index = effect->unk18;
    pointIndex = index;
    for (; count < 4; count++) {
        index++;
        if (D_80062D98 == 0) {
            delta[0] = D_801CFCB8.vx - D_801CF300[pointIndex].vx;
            delta[1] = D_801CFCB8.vy - D_801CF300[pointIndex].vy;
            delta[2] = D_801CFCB8.vz - D_801CF300[pointIndex].vz;
            length = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)((VECTOR*)delta, (VECTOR*)delta)) >> 5;
            D_801CF300[pointIndex].vx = (u16)D_801CF300[pointIndex].vx + ((length * delta[0]) >> 12);
            D_801CF300[pointIndex].vy = (u16)D_801CF300[pointIndex].vy + ((length * delta[1]) >> 12);
            D_801CF300[pointIndex].vz = (u16)D_801CF300[pointIndex].vz + ((length * delta[2]) >> 12);
        }
        point = &D_801CF300[pointIndex];
        scale = (u16)D_801CF300[pointIndex].pad;
        pointIndex++;
        BattleSetBillboardMatrix(point, (s32)(scale << 16) >> 16, -((s32)(scale << 16) >> 18));
        D_801CF2EC = func_800D4D90(&D_801B72E0, (u_long**)g_cDb->unk70, 0xC, D_801CF2EC);
        if (index >= 311) {
            pointIndex = 0;
            index = 0;
        }
    }
    if (effect->AnimationFrame >= 11) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern CVECTOR D_800F5B70;
void func_801B04AC(void) {
    ScopeData* effect;
    ScopeData* child;
    s32 index;
    s32 count;
    s32 scale;
    s32 i;
    s32 brightness;
    s32 offset;
    s32 angle;
    SVECTOR* origin;

    if (D_80062D98 == 0) {
        effect = (ScopeData*)&g_BattleEffectSlots[g_BattleEffectCursor];
        if ((u32)((u16)effect->AnimationFrame - 2) < 43) {
            index = D_801CF2FC;
            child = (ScopeData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0250)];
            count = 4;
            if (D_801CF2F4 != 0) {
                count = 5;
            }
            child->unk18 = index;
            for (i = 0; i < count; i++) {
                scale = rand() % 4096 + 2048;
                offset = effect->unk4 + rand() % (s16)effect->unk12 - effect->unk10;
                D_801CF300[index].vy = 0;
                D_801CF300[index].vx = offset;
                D_801CF300[index].vz = effect->unk8 + rand() % (s16)effect->unk12 - effect->unk10;
                D_801CF300[index].pad = ((s16)effect->unk14 * scale) >> 12;
                index++;
                if (index >= 311) {
                    index = 0;
                }
            }
            D_801CF2FC = index;
        }
        if ((u32)((u16)effect->AnimationFrame - 5) < 45) {
            for (i = 0; i < 3; i++) {
                scale = rand() % 2560 + 3072;
                child = (ScopeData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B00A8)];
                *(PosBlock*)&child->unk4 = *(PosBlock*)&effect->unk4;
                angle = (i + D_801CF2FC) & 4095;
                child->unkC = angle << 6;
                child->unkE = rand() % 28 + 32;
                child->unk10 = ((s16)effect->unk14 * scale) >> 12;
                if (D_801CF2F4 != 0) {
                    child->unk12 = rand() % 110 + 32;
                    child->unk14 = -(rand() % 220 + 400);
                    child->unk16 = rand() % 80 + 100;
                } else {
                    child->unk12 = rand() % 180 + 48;
                    child->unk14 = -(rand() % 260 + 500);
                    child->unk16 = rand() % 100 + 120;
                }
            }
        }
        if (effect->AnimationFrame < 8) {
            D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
            brightness = effect->AnimationFrame << 8;
        } else if (effect->AnimationFrame < 48) {
            brightness = 2048;
        } else {
            brightness = 2048 - (effect->AnimationFrame - 48) * 170;
        }
        if (effect->AnimationFrame == 55) {
            for (i = 0; i < 10; i++) {
                if ((1 << i) & D_801CF2F8) {
                    func_800D5774(i);
                }
            }
        }
        if (effect->AnimationFrame >= 60) {
            brightness = 0;
            effect->StartFrame = -1;
        }
        D_800F5B74 = brightness;
        if (D_801CF2F4 != 0) {
            origin = &D_801CFCC0;
            origin->vy = 0;
            origin->vx = (u16)origin->vx + (u16)D_801CFCE8.vx;
            D_801CFCC0.vz = (u16)D_801CFCC0.vz + (u16)D_801CFCE8.vz;
            i = rsin((s16)effect->unkC);
            index = effect->unk18 * 8;
            scale = (index * i) >> 12;
            effect->unkC += effect->unkE;
            effect->unk4 = ((scale * D_801CFCD8.vx) >> 12) + (u16)origin->vx;
            effect->unk6 = 0;
            effect->unk8 = ((scale * D_801CFCD8.vz) >> 12) + (u16)D_801CFCC0.vz;
        }
        *(PosBlock*)&D_801CFCB8 = *(PosBlock*)&effect->unk4;
        effect->AnimationFrame++;
    }
}

void func_801B0B18(void) {
    SVECTOR start;
    SVECTOR end;
    ScopeMotionData* effect;
    VECTOR* direction;
    s32 range;
    s32 duration;
    s32 slot;

    effect = (ScopeMotionData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    slot = BattleEffectRegister(func_801B04AC);
    effect = (ScopeMotionData*)&g_BattleEffectSlots[slot];
    BattleEntityGetCenter(D_801CF2F8, &effect->Pos);
    effect->Pos.vy = 0;
    if (D_801CF2F4 != 0) {
        effect->Angle = rand() % 4096;
        range = 4032;
        effect->AngleSpeed = rand() % 96 + 72;
        effect->Scale = 3456;
        effect->Radius = 6912;
        effect->Rise = 9479;
        start.vx = (rand() % range - 2016) * 3;
        start.vz = (rand() % range - 2016) * 3;
        end.vx = effect->Pos.vx - start.vx;
        end.vy = 0;
        end.vz = effect->Pos.vz - start.vz;
        start.vx = effect->Pos.vx + start.vx;
        start.vy = 0;
        start.vz = effect->Pos.vz + start.vz;
        *(PosBlock*)&D_801CFCC0 = *(PosBlock*)&start;
        *(PosBlock*)&effect->Pos = *(PosBlock*)&D_801CFCC0;
        direction = &D_801CFCC8;
        direction->vx = end.vx - start.vx;
        D_801CFCC8.vy = 0;
        D_801CFCC8.vz = end.vz - start.vz;
        duration = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(direction, direction)) / 60;
        D_801CFCD8.vy = 0;
        D_801CFCE8.vy = 0;
        D_801CFCD8.vz = direction->vx;
        D_801CFCD8.vx = -D_801CFCC8.vz;
        D_801CFCE8.vx = (duration * direction->vx) >> 12;
        D_801CFCE8.vz = (duration * D_801CFCC8.vz) >> 12;
        effect->Duration = duration;
    } else {
        effect->Scale = 2304;
        effect->Radius = 4608;
        effect->Rise = 7840;
    }
    *(PosBlock*)&D_801CFCB8 = *(PosBlock*)&effect->Pos;
}

void func_801B0E38(s32 targetMask) {
    D_801CF2F0 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0ED8, 0, 0, 0);
    BattleEffectRegister(func_801B0B18);
    D_801CF2F8 = targetMask;
    D_801CF2FC = 0;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x16A);
}
