//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic_private.h"
#include "../battle/battle.h"

#include <psxsdk/inline_o.h>

extern s32 D_801B113C;
extern SVECTOR D_801B1140;
extern SVECTOR D_801B1148;
extern SVECTOR D_801B1150;
extern s32 D_801B1158;
void func_801B05E4(SVECTOR* position);

extern SVECTOR D_801D65C0;
extern s32 D_801D65CC;
extern s32 D_801D65D0;
extern s32 D_801D65D4;
extern s32 D_801D65C8;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Rot;
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ char pad1A[6];
} BarrierData; // size:0x20

typedef struct {
    /* 0x00 */ s16 active;
    /* 0x02 */ char pad02[0x2];
    /* 0x04 */ u16 origin[3];
    /* 0x0A */ char pad0A[0x2];
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ SVECTOR Rot;
    /* 0x1C */ SVECTOR Vel;
} ElevatorEntry; // size:0x24

typedef struct {
    u8 bytes[8];
} Block;

extern void* D_801D65BC;
extern u8 D_801B65BC[2][MAGIC_PAGE_SIZE];
extern BarrierData g_BattleEffectSlots[];

void func_801B0EF0(void);

static void func_801B0000(void) { func_801B0EF0(); }

// Scratchpad work area (0x1F800000) of one debris piece.
typedef struct {
    /* 0x00 */ MATRIX Matrix;
    /* 0x20 */ s32 Depth;
    /* 0x24 */ s32 Flag;
} ElevatorWork;

extern SVECTOR D_801B10F4;
extern SVECTOR D_801B10FC;
extern SVECTOR D_801B1104;

// The inline_o.h macros (pointers in t4, transfers in t5-t7) give the GTE blocks exactly.
void func_801B0020(ElevatorEntry* entry) {
    ElevatorWork* work;
    POLY_F3* prim;
    s32 shade;
    s32* depth;
    s32* flag;
    u32 high;
    u32 lower;

    work = (ElevatorWork*)0x1F800000;
    depth = &work->Depth;
    RotMatrixYXZ(&entry->Rot, &work->Matrix);
    flag = &work->Flag;
    work->Matrix.t[0] = (s16)entry->origin[0];
    work->Matrix.t[1] = (s16)entry->origin[1];
    work->Matrix.t[2] = (s16)entry->origin[2];
    gte_SetRotMatrix(&g_BattleWorldView);
    gte_ldclmv(&work->Matrix.m[0][0]);
    gte_rtir();
    gte_stclmv(&work->Matrix.m[0][0]);
    gte_ldclmv(&work->Matrix.m[0][1]);
    gte_rtir();
    gte_stclmv(&work->Matrix.m[0][1]);
    gte_ldclmv(&work->Matrix.m[0][2]);
    gte_rtir();
    gte_stclmv(&work->Matrix.m[0][2]);
    gte_SetTransMatrix(&g_BattleWorldView);
    gte_ldlv0(work->Matrix.t);
    gte_rt();
    gte_stlvl(work->Matrix.t);
    gte_SetRotMatrix(&work->Matrix);
    gte_SetTransMatrix(&work->Matrix);
    prim = D_801D65BC;
    gte_ldv3(&D_801B10F4, &D_801B10FC, &D_801B1104);
    gte_rtpt();
    gte_stflg(flag);
    if (!(*flag & 0x60000)) {
        shade = (entry->active << 7) / 15;
        high = shade << 16;
        lower = (shade << 8) | 0x22000000;
        shade |= high | lower;
        gte_avsz3();
        gte_stotz(depth);
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        *(u32*)&prim->r0 = shade;
        *(u32*)&prim->tag = 0x04000000;
        PSYZ_TAG_WORD(prim, 0x04000000);
        AddPrim(&g_cDb->unk70[*depth >> 2], prim);
        D_801D65BC = prim + 1;
    }
    entry->origin[0] += entry->Pos.vx;
    entry->origin[1] += entry->Pos.vy;
    entry->origin[2] += entry->Pos.vz;
    entry->Pos.vx = (entry->Pos.vx * 3) >> 2;
    entry->Pos.vy += 200;
    entry->Pos.vz = (entry->Pos.vz * 3) >> 2;
    entry->active--;
    entry->Rot.vx += entry->Vel.vx;
    entry->Rot.vy += entry->Vel.vy;
    entry->Rot.vz += entry->Vel.vz;
}

void func_801B0020(ElevatorEntry* entry);
extern ElevatorEntry D_801B115C[];

void func_801B0418(void) {
    BarrierData* slot;
    s32 activeCount;
    s32 i;

    activeCount = 0;
    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 0x258; i++) {
        if (D_801B115C[i].active != 0) {
            func_801B0020(&D_801B115C[i]);
            activeCount++;
        }
    }
    if ((activeCount == 0) && (g_BattleEffectCount < 3)) {
        slot->StartFrame = -1;
    }
}

ElevatorEntry* func_801B04E0(void) {
    ElevatorEntry* entry;
    s32 i;
    s32 searching;
    s32 active;

    i = 0;
    active = 0xF;
    entry = D_801B115C;
    for (; searching = (i < 0x258); entry++, i++) {
        if (D_801B115C[i].active == 0) {
            D_801B115C[i].active = active;
            return entry;
        }
    }
    return (ElevatorEntry*)searching;
}

extern u16 D_801B1114[];

void func_801B0528(void) {
    BarrierData* effect;
    s16 scale;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale = effect->Rot.vz;
    BattleSetBillboardMatrix((SVECTOR*)&effect->TargetIndex, scale, -(scale << 5) >> 12);
    D_801B1114[0] = ((u16)effect->AnimationFrame + 4) | 0x8000;
    D_801D65BC = func_800D4D90((SpriteRenderDesc*)((u8*)D_801B1114 - 8), g_cDb->unk70, 12, D_801D65BC);
    // The target reloads and stores this field: original code.
    effect->unk6 += 0;
    frame = (u16)effect->AnimationFrame + 1;
    effect->AnimationFrame = frame;
    if (frame >= 4) {
        effect->StartFrame = -1;
    }
}

extern s16 D_801B10EC;
extern s16 D_801B10F0;
extern SVECTOR D_801B1118;
s32 rand(void);
void BattleMatrixFromDirection(SVECTOR* direction, MATRIX* matrix);

void func_801B05E4(SVECTOR* position) {
    SVECTOR direction;
    MATRIX matrix;
    SVECTOR ring[8];
    s32 dp;
    s32 flag;
    s32 otz;
    s32 radius;
    s32 i;
    POLY_G3* prim;

    direction.vx = position->vx - D_801B10EC;
    direction.vy = 0;
    direction.vz = position->vz - D_801B10F0;
    BattleMatrixFromDirection(&direction, &matrix);
    matrix.t[0] = position->vx;
    matrix.t[1] = position->vy;
    matrix.t[2] = position->vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    for (i = 0; i < 8; i++) {
        radius = rand() % 500 + 1000;
        ring[i].vx = (rsin(i << 9) * radius) >> 12;
        ring[i].vy = (rcos(i << 9) * radius) >> 11;
        ring[i].vz = 0;
    }
    prim = D_801D65BC;
    for (i = 0; i < 8; i++) {
        prim->tag = 0x06000000;
        PSYZ_TAG_WORD(prim, 0x06000000);
        gte_ldv3(&ring[i], &ring[(i + 1) & 7], &D_801B1118);
        gte_rtpt();
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_stdp(&dp);
        gte_stflg(&flag);
        gte_avsz3();
        gte_stotz(&otz);
        *(u32*)&prim->r0 = 0x32000000;
        *(u32*)&prim->r1 = 0x30000000;
        *(u32*)&prim->r2 = 0x30808080;
        AddPrim(&g_cDb->unk70[otz >> 2], prim);
        prim++;
    }
    D_801D65BC = prim;
}

ElevatorEntry* func_801B04E0(void);
void func_801B0528(void);
extern SVECTOR D_801B1120;
extern VECTOR D_801B1128;

void func_801B0854(u16* arg0, SVECTOR* arg1) {
    s32 unused[2]; // 8 bytes of frame that the function never uses
    MATRIX matrix;
    BarrierData* slot;
    ElevatorEntry* entry;
    s32 count;

    count = 0;
    do {
        count++;
        entry = func_801B04E0();
        entry->origin[0] = arg0[0];
        entry->origin[1] = arg0[1];
        entry->origin[2] = arg0[2];
        D_801B1120.vy = (rand() % 1792) - 0x380;
        D_801B1120.vx = (rand() % 1792) - 0x380;
        RotMatrixYXZ(&D_801B1120, &matrix);
        ScaleMatrix(&matrix, &D_801B1128);
        ApplyMatrixSV(&matrix, arg1, &entry->Pos);
        entry->Rot.vz = 0;
        entry->Rot.vy = 0;
        entry->Rot.vx = 0;
        entry->Vel.vx = (rand() & 0x3FF) - 0x200;
        entry->Vel.vy = (rand() & 0x3FF) - 0x200;
        entry->Vel.vz = (rand() & 0x3FF) - 0x200;
    } while (count < 0x14);
    slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0528)];
    *(Block*)&slot->TargetIndex = *(Block*)arg0;
    slot->Rot.vz = 0x1000;
}

s32 func_801B0A10(SVECTOR* direction, SVECTOR* nearPoint, SVECTOR* farPoint) {
    s32 discriminant;
    s32 distance;

    D_801D65C8 = ((direction->vx * D_801D65D0 + direction->vz * D_801D65D4) * 2) >> 12;
    discriminant = D_801D65C8 * D_801D65C8 - (D_801D65CC << 14);
    if (discriminant < 0) {
        return -1;
    }
    discriminant = SquareRoot0(discriminant);
    distance = (-D_801D65C8 - discriminant) / 2;
    nearPoint->vx = D_801D65C0.vx + ((direction->vx * distance) >> 12);
    nearPoint->vy = D_801D65C0.vy + ((direction->vy * distance) >> 12);
    nearPoint->vz = D_801D65C0.vz + ((direction->vz * distance) >> 12);
    distance = (-D_801D65C8 + discriminant) / 2;
    farPoint->vx = D_801D65C0.vx + ((direction->vx * distance) >> 12);
    farPoint->vy = D_801D65C0.vy + ((direction->vy * distance) >> 12);
    farPoint->vz = D_801D65C0.vz + ((direction->vz * distance) >> 12);
    return 0;
}

void func_801B0BC0(void) {
    BarrierData* slot;
    BarrierData* newSlot;
    s16 frame;
    s16 nextFrame;
    s32 angle;
    s32 status;
    s32 scale;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = slot->AnimationFrame;
    if (frame < 0x2D) {
        angle = ((frame * 0x500) / 45) - 0x300;
        D_801B1150.vx = rsin(angle);
        D_801B1150.vy = (rand() % 512) - 0x100;
        D_801B1150.vz = rcos(angle);
        status = func_801B0A10(&D_801B1150, &D_801B1140, &D_801B1148);
        D_801B1158 = status;
        if (status == 0) {
            func_801B0854((u16*)&D_801B1140, &D_801B1150);
            func_801B0854((u16*)&D_801B1148, &D_801B1150);
            if (!((u16)slot->AnimationFrame & 1)) {
                func_801B05E4(&D_801B1140);
                func_801B05E4(&D_801B1148);
            }
            if (D_801B113C == 0) {
                BattleAkaoCommand(0x29, BattlePositionToStereoPan(&D_801B1140), 0x227);
                D_801B113C = 1;
            }
        } else {
            scale = (s32)((-0xCE4 - D_801D65C0.vx) << 0xC) / (s16)D_801B1150.vx;
            D_801B1140.vz = (u16)D_801D65C0.vz + ((s32)(D_801B1150.vz * scale) >> 0xC);
            if ((u16)(D_801B1140.vz + 0xDAB) < 0x1067) {
                D_801B1140.vx = -0xCE4;
                D_801B1140.vy = (u16)D_801D65C0.vy + ((s32)(D_801B1150.vy * scale) >> 0xC);
                newSlot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0528)];
                *(Block*)&newSlot->TargetIndex = *(Block*)&D_801B1140;
                newSlot->Rot.vz = 0x4000;
            }
            if (D_801B113C == 0) {
                BattleAkaoCommand(0x28, BattlePositionToStereoPan(&D_801B1140), 0x1E7);
            }
        }
    }
    nextFrame = (u16)slot->AnimationFrame + 1;
    slot->AnimationFrame = nextFrame;
    if (nextFrame >= 0x2D) {
        slot->StartFrame = -1;
    }
}

static void func_801B0E90(void) {
    BarrierData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D65BC = D_801B65BC[barrier->AnimationFrame];
    barrier->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        barrier->StartFrame = -1;
    }
}

void BattleSpawnSpriteEffect(s32 arg0, s32 arg1, void* arg2, s32 arg3, s32 arg4, s32 arg5);
void func_801B0BC0(void);
extern u8 D_80154CA4[];

void func_801B0EF0(void) {
    s32 dx;
    s32 dz;
    s32 offset;

    dx = -D_801B10EC;
    dz = -0x1194 - D_801B10F0;
    D_801D65C0.vx = 0;
    D_801D65C0.vy = -0x3E8;
    D_801D65C0.vz = -0x1194;
    D_801D65D0 = dx;
    D_801D65D4 = dz;
    D_801D65CC = (s32)((dx * dx) + (dz * dz) + 0xFF76ABC0) >> 12;
    offset = 0x543C;
    do {
        *(s16*)((u8*)D_801B115C + offset) = 0;
        offset -= 0x24;
    } while (offset >= 0);
    BattleEffectRegister(func_801B0E90);
    BattleEffectRegister(func_801B0BC0);
    BattleEffectRegister(func_801B0418);
    BattleSpawnSpriteEffect(0, 0, D_80154CA4, 0x5DC, 0, 0x2D);
    BattleSpawnSpriteEffect(0, 0, D_80154CA4 + 0x340, 0x5DC, 0, 0x2D);
}
