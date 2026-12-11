//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"
#include <psxsdk/inline_o.h>

typedef struct {
    u8 bytes[8];
} HakouSlotBlock;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 pad6[2];
    /* 0x08 */ HakouSlotBlock unk8;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u8 pad16[2];
    /* 0x18 */ u8* unk18;
    /* 0x1C */ u8 pad1C[4];
} HakouDetachedSlot; // size:0x20

typedef struct {
    /* 0x00 */ s16 FrameIndex;
    /* 0x02 */ s16 Scale;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
} HakouSpriteEntry; // size:0x14

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    s16 unk04;
    s16 Scale;
    SVECTOR Pos;
    SVECTOR Direction;
    u8 pad18[8];
} HakouEffectData;
extern HakouEffectData g_BattleEffectSlots[];
extern HakouSlotBlock D_801B0000;
extern HakouSlotBlock D_801B0008;
extern SpriteRenderDesc D_801B5E24;
void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* matrix);
void BattleMatrixOrthonormalize(MATRIX* matrix);

extern HakouDetachedSlot g_BattleDetachedSlots[];
extern s16 g_BattleDetachedCursor;
extern SVECTOR D_801B5E3C;
extern SpriteRenderDesc D_801B5E30;
extern SpriteRenderDesc D_801B5E54;
extern MATRIX* D_801B5E88;
extern VECTOR D_801B5E78;
extern u16 D_801B5E74;
extern u8 D_801B4D6C[];
extern void* D_80163C74;
extern SpriteRenderDesc D_801B5E60;
extern EffectModel D_801B4EC0;
extern u8 D_801B6778[2][0x10000];
extern void* D_801D6778;
extern s32 D_801B4EBC;
extern HakouSlotBlock D_801D677C;
extern SVECTOR D_801B5E8C;
extern u8* D_801B5F9C;
extern u8 D_80163A98;
void func_801B0488(void);

void func_801B1B78(s32 targetMask, s32 callbackArg);
void func_801B1C64(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0010(s32 targetMask, s32 callbackArg) {
    func_801B1B78(targetMask, callbackArg);
    return &D_801B4EC0;
}

EffectModel* func_801B0038(s32 targetMask, s32 callbackArg) {
    func_801B1C64(targetMask, callbackArg);
    return &D_801B4EC0;
}

void func_801B0060(void) {
    HakouSlotBlock firstAngles = D_801B0000;
    HakouSlotBlock secondAngles = D_801B0008;
    SVECTOR* offset;
    HakouEffectData* effect;
    SpriteRenderDesc* desc;
    u16* frameSlot;
    s16 frame;

    offset = (SVECTOR*)0x1F800080;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    ((VECTOR*)0x1F800070)->vx = ((VECTOR*)0x1F800070)->vy = ((VECTOR*)0x1F800070)->vz = effect->Scale;
    BattleMatrixFromDirection(&effect->Direction, (MATRIX*)0x1F800000);
    offset->vx = ((MATRIX*)0x1F800000)->m[2][0] >> 6;
    offset->vy = 0;
    offset->vz = ((MATRIX*)0x1F800000)->m[2][2] >> 6;
    RotMatrixYXZ((SVECTOR*)&firstAngles, (MATRIX*)0x1F800020);
    MulMatrix2((MATRIX*)0x1F800000, (MATRIX*)0x1F800020);
    ((MATRIX*)0x1F800020)->t[0] = effect->Pos.vx + offset->vz;
    ((MATRIX*)0x1F800020)->t[1] = effect->Pos.vy;
    ((MATRIX*)0x1F800020)->t[2] = effect->Pos.vz + offset->vx;
    CompMatrix(&g_BattleWorldView.m, (MATRIX*)0x1F800020, (MATRIX*)0x1F800020);
    BattleMatrixOrthonormalize((MATRIX*)0x1F800020);
    ScaleMatrix((MATRIX*)0x1F800020, (VECTOR*)0x1F800070);
    SetRotMatrix((MATRIX*)0x1F800020);
    SetTransMatrix((MATRIX*)0x1F800020);
    frameSlot = &D_801B5E24.frameIndex;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    *frameSlot = effect->AnimationFrame / 2;
    D_801D6778 = func_800D4D90(desc, (u_long**)g_cDb->unk70, 12, D_801D6778);
    RotMatrixYXZ((SVECTOR*)&secondAngles, (MATRIX*)0x1F800020);
    MulMatrix2((MATRIX*)0x1F800000, (MATRIX*)0x1F800020);
    ((MATRIX*)0x1F800020)->t[0] = effect->Pos.vx - offset->vz;
    ((MATRIX*)0x1F800020)->t[1] = effect->Pos.vy;
    ((MATRIX*)0x1F800020)->t[2] = effect->Pos.vz - offset->vx;
    CompMatrix(&g_BattleWorldView.m, (MATRIX*)0x1F800020, (MATRIX*)0x1F800020);
    BattleMatrixOrthonormalize((MATRIX*)0x1F800020);
    ScaleMatrix((MATRIX*)0x1F800020, (VECTOR*)0x1F800070);
    SetRotMatrix((MATRIX*)0x1F800020);
    SetTransMatrix((MATRIX*)0x1F800020);
    D_801D6778 = func_800D4D90(desc, (u_long**)g_cDb->unk70, 12, D_801D6778);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 2;
        effect->AnimationFrame = frame;
        if (frame >= 10) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0378(void) {
    HakouDetachedSlot* slot;
    MATRIX* matrix;
    SVECTOR* pos;
    u16* frame;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    matrix = (MATRIX*)0x1F800000;
    RotMatrixYXZ(&D_801B5E3C, matrix);
    MulMatrix2((MATRIX*)slot->unk18, matrix);
    pos = (SVECTOR*)&slot->unk8;
    matrix->t[0] = pos->vx;
    matrix->t[1] = pos->vy;
    matrix->t[2] = pos->vz;
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    frame = &D_801B5E30.frameIndex;
    *frame = slot->unk0;
    D_801D6778 = func_800D4D90(&D_801B5E30, g_cDb->unk70, 12, D_801D6778);
    if (D_80062D98 == 0) {
        if (++slot->unk2 >= 5) {
            slot->unk0 = -1;
        }
    }
}

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    s16 unk4;
    s16 Scale;
    SVECTOR Pos;
    SVECTOR Velocity;
    MATRIX* Matrix;
    s32 unk1C;
} HakouTrailSlot;
extern s16 D_801B5E4E;
extern s32 D_801B5FA4;
void func_801B0488(void) {
    s32 unused[4]; // The original frame reserves an unused vector.
    HakouTrailSlot* slot;
    HakouTrailSlot* next;
    MATRIX* matrix;
    s32 fade;
    s32 frame;
    s16* color;
    s32 i;
    s32 fraction;
    s32 offset;
    s32 distance;

    slot = (HakouTrailSlot*)&g_BattleDetachedSlots[g_BattleDetachedCursor];
    frame = slot->AnimationFrame;
    matrix = (MATRIX*)0x1F800000;
    // A do { } while (0) wrapper around the fade chain: the target's register choice needs it
    //.
    do {
        if (frame < 8) {
            fade = 0;
        } else if ((frame -= 8) < 4 && D_801B5FA4 <= 0) {
            fade = frame << 10;
        } else {
            slot->StartFrame = -1;
            return;
        }
    } while (0);
    slot->Matrix->t[0] = slot->Pos.vx;
    slot->Matrix->t[1] = slot->Pos.vy;
    slot->Matrix->t[2] = slot->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, slot->Matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    color = &D_801B5E4E;
    ((ModelRenderDesc*)((u8*)color - 10))->color = (fade >> 1) + 0x800;
    D_801D6778 = func_800D29D4((ModelRenderDesc*)((u8*)color - 10), g_cDb->unk70, 12, D_801D6778);
    if (D_80062D98 == 0) {
        for (i = 0; i < 2; i++) {
            next = (HakouTrailSlot*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0060)];
            next->AnimationFrame = i;
            next->Pos.vx = (u16)slot->Pos.vx - slot->Velocity.vx * i / 2;
            next->Pos.vy = 0;
            next->Pos.vz = (u16)slot->Pos.vz - slot->Velocity.vz * i / 2;
            next->Velocity.vx = -slot->Velocity.vx;
            next->Velocity.vy = 0;
            next->Velocity.vz = -slot->Velocity.vz;
            next->Scale = rand() % 0x800 + 0x1000;
        }
        if (slot->AnimationFrame > 0 && D_801B5FA4 > 0) {
            for (i = 0; i < 6;) {
                i++;
                next = (HakouTrailSlot*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B0378)];
                next->StartFrame = rand() % 3;
                fraction = rand() & 0xFFF;
                next->Pos.vx = (u16)slot->Pos.vx - ((slot->Velocity.vx * fraction) >> 12);
                next->Pos.vz = (u16)slot->Pos.vz - ((slot->Velocity.vz * fraction) >> 12);
                offset = rand() % 600 - 300;
                distance = offset < 0 ? -offset : offset;
                next->Pos.vy = (u16)slot->Pos.vy + offset;
                next->AnimationFrame = distance / 60;
                next->Matrix = slot->Matrix;
            }
        }
        slot->AnimationFrame++;
        slot->Pos.vx += slot->Velocity.vx;
        slot->Pos.vy += slot->Velocity.vy;
        slot->Pos.vz += slot->Velocity.vz;
    }
}

void func_801B0820(HakouSpriteEntry* entry, u8* color) {
    long p;
    long flag;
    long otz;
    SVECTOR* scratch;
    LINE_G2* line;
    s32 count;
    s32 i;
    s16 frame;

    scratch = (SVECTOR*)0x1F800000;
    scratch->vx = entry->Pos.vx;
    scratch->vy = entry->Pos.vy;
    scratch->vz = entry->Pos.vz;
    count = entry->Scale;
    line = D_801D6778;
    if (count >= 4) {
        count = 3;
    }
    for (i = 0; i < count; i++) {
        scratch->vx -= entry->Velocity.vx;
        scratch->vy -= entry->Velocity.vy;
        scratch->vz -= entry->Velocity.vz;
    }
    gte_ldv3(&entry->Pos, scratch, scratch);
    gte_rtpt();
    gte_stsxy3(&line->x0, &line->x1, &line->x1);
    gte_stdp(&p);
    gte_stflg(&flag);
    gte_avsz3();
    gte_stotz(&otz);
    if (!(flag & 0x60000)) {
        SetLineG2(line);
        setSemiTrans(line, 1);
        line->r0 = color[0];
        line->g0 = color[1];
        line->b0 = color[2];
        line->r1 = 0;
        line->g1 = 0;
        line->b1 = 0;
        AddPrim(&g_cDb->unk70[otz >> 2], line);
        D_801D6778 = line + 1;
    }
    if (D_80062D98 == 0) {
        frame = entry->Scale + 1;
        entry->Scale = frame;
        if (frame >= 10) {
            entry->FrameIndex = -1;
            return;
        }
        entry->Pos.vx += entry->Velocity.vx;
        entry->Pos.vy += entry->Velocity.vy;
        entry->Pos.vz += entry->Velocity.vz;
    }
}

void func_801B0820(HakouSpriteEntry* entry, u8* color);
extern HakouSpriteEntry D_801B5FA8[100];

void func_801B0A70(void) {
    HakouDetachedSlot* slot;
    HakouSpriteEntry* entry;
    u8 color[3];
    s32 i;
    s8 value;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    value = ((slot->unk2 * -0xFF) / 10) - 1;
    color[2] = value;
    color[1] = value;
    color[0] = value;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    i = 0;
    entry = D_801B5FA8;
    do {
        func_801B0820(entry, color);
        i += 1;
        entry += 1;
    } while (i < 0x64);
    if (D_80062D98 == 0) {
        slot->unk2 = (u16)slot->unk2 + 1;
        if (slot->unk2 >= 0xA) {
            slot->unk0 = -1;
        }
    }
}

void func_801B0B74(void) {
    HakouDetachedSlot* slot;
    s16 step;
    s32 angle;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    step = slot->unk2;
    angle = step << 0xB;
    if (step < 0) {
        D_801B5E54.color.r = D_801B5E54.color.g = D_801B5E54.color.b = 0x80;
    } else if (step < 8) {
        D_801B5E54.color.r = D_801B5E54.color.g = D_801B5E54.color.b = -(step << 7) / 8 - 0x80;
    } else {
        slot->unk0 = -1;
        return;
    }
    BattleSetBillboardMatrix((SVECTOR*)&slot->unk8, (s32)(s16)angle, 0);
    D_801D6778 = func_800D4D90(&D_801B5E54, (u32**)g_cDb->unk70, 0xC, D_801D6778);
    if (D_80062D98 == 0) {
        slot->unk2++;
    }
}

s32 BattleDetachedRegister(void (*callback)(void));
void func_801B0B74(void);

void func_801B0C70(void) {
    HakouDetachedSlot* slot;
    HakouDetachedSlot* copy;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    if (D_80062D98 == 0) {
        if (!(slot->unk2 & 1)) {
            copy = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B0B74)];
            copy->unk8 = slot->unk8;
        }
        slot->unk2 = slot->unk2 + 1;
        if (slot->unk2 >= 6) {
            slot->unk0 = -1;
        }
    }
}

void func_801B0D30(HakouSpriteEntry* entry, s8* color) {
    u16* frameIndex;

    frameIndex = &D_801B5E60.frameIndex;
    *frameIndex = entry->FrameIndex;
    D_801B5E60.color.r = color[0];
    D_801B5E60.color.g = color[1];
    D_801B5E60.color.b = color[2];
    BattleSetBillboardMatrix(&entry->Pos, entry->Scale, 0);
    D_801D6778 = func_800D4D90((SpriteRenderDesc*)(frameIndex - 4), g_cDb->unk70, 12, D_801D6778);
    if (D_80062D98 == 0) {
        entry->Pos.vx += entry->Velocity.vx;
        entry->Pos.vy += entry->Velocity.vy;
        entry->Pos.vz += entry->Velocity.vz;
        entry->Velocity.vx -= entry->Velocity.vx >> 2;
        entry->Velocity.vy -= entry->Velocity.vy >> 2;
        entry->Velocity.vz -= entry->Velocity.vz >> 2;
    }
}

void func_801B0E4C(void) {
    HakouDetachedSlot* slot;
    HakouSpriteEntry* entry;
    s8 color[3];
    s32 i;
    s8 value;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    value = (-(slot->unk2 << 7) / 15) - 0x80;
    color[2] = value;
    color[1] = value;
    color[0] = value;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    i = 0;
    entry = D_801B5FA8;
    do {
        func_801B0D30(entry, color);
        i += 1;
        entry += 1;
    } while (i < 0x32);
    if (D_80062D98 == 0) {
        slot->unk2 = (u16)slot->unk2 + 1;
        if (slot->unk2 >= 0xF) {
            slot->unk0 = -1;
        }
    }
}

void func_801B0F54(void) {
    HakouDetachedSlot* slot;
    s16* position;
    u16* frameSlot;
    s16 elapsed;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    RotMatrixYXZ((SVECTOR*)&slot->unk10, D_801B5E88);
    position = (s16*)&slot->unk8;
    D_801B5E88->t[0] = position[0];
    D_801B5E88->t[1] = position[1];
    D_801B5E88->t[2] = position[2];
    CompMatrix(&g_BattleWorldView.m, D_801B5E88, D_801B5E88);
    BattleMatrixOrthonormalize(D_801B5E88);
    ScaleMatrix(D_801B5E88, &D_801B5E78);
    SetRotMatrix(D_801B5E88);
    SetTransMatrix(D_801B5E88);
    frameSlot = &D_801B5E74;
    *frameSlot = slot->unk2;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        elapsed = (u16)slot->unk2;
        elapsed += 1;
        slot->unk2 = elapsed;
        if (elapsed >= (s32)D_801B4D6C[0]) {
            slot->unk0 = -1;
        }
    }
}

void func_801B1090(void) {
    HakouDetachedSlot* slot;
    HakouDetachedSlot* child;
    s16 count;
    s32 angle;
    s16 posX;
    s16 posY;
    s32 i;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    if (D_80062D98 == 0) {
        for (i = 0; i < 4; i++) {
            child = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B0F54)];
            angle = (s16)slot->unk12 + (i << 0xA);
            posX = (s16)(((s32)(rcos(angle) * 0xC8) >> 0xC) + ((SVECTOR*)&slot->unk8)->vx);
            ((SVECTOR*)&child->unk8)->vy = 0;
            ((SVECTOR*)&child->unk8)->vx = posX;
            posY = (s16)(((SVECTOR*)&slot->unk8)->vz - ((s32)(rsin(angle) * 0xC8) >> 0xC));
            child->unk10 = 0;
            child->unk14 = 0x200;
            child->unk12 = angle;
            ((SVECTOR*)&child->unk8)->vz = posY;
        }
        count = (u16)slot->unk2 + 1;
        slot->unk2 = count;
        if (count >= 0x19) {
            slot->unk0 = -1;
            return;
        }
        slot->unk12 = (s16)((u16)slot->unk12 + 0x147);
    }
}

void func_801B11D0(void) {
    s32 unused[2]; // The original stack frame reserves another eight bytes.
    SVECTOR direction;
    SVECTOR* rotation;
    MATRIX* matrix;
    SVECTOR* velocity;
    HakouDetachedSlot* slot;
    HakouDetachedSlot* copy;
    HakouSpriteEntry* entry;
    u8* nextMatrix;
    s32 i;
    u8 actor;

    rotation = (SVECTOR*)0x1F800008;
    matrix = (MATRIX*)0x1F800010;
    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    velocity = (SVECTOR*)0x1F800000;
    if (D_80062D98 == 0) {
        if (slot->unk2 == 0) {
            copy = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B0488)];
            actor = slot->unk5;
            BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[0], (SVECTOR*)&copy->unk8);
            actor = slot->unk4;
            BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[0], &D_801B5E8C);
            D_801D677C = *(HakouSlotBlock*)&D_801B5E8C;
            copy->unk10 = (D_801B5E8C.vx - ((SVECTOR*)&copy->unk8)->vx) / 8;
            copy->unk12 = (D_801B5E8C.vy - ((SVECTOR*)&copy->unk8)->vy) / 8;
            copy->unk14 = (D_801B5E8C.vz - ((SVECTOR*)&copy->unk8)->vz) / 8;
            direction.vx = -copy->unk10;
            direction.vy = -copy->unk12;
            direction.vz = -copy->unk14;
            BattleMatrixFromDirection(&direction, (MATRIX*)D_801B5F9C);
            nextMatrix = D_801B5F9C;
            D_801B5F9C = nextMatrix + 0x20;
            copy->unk18 = nextMatrix;
        }
        if (slot->unk2 == 8) {
            if (D_80163A98 == 0) {
                for (i = 0; i < 50; i++) {
                    entry = &D_801B5FA8[i];
                    entry->FrameIndex = (rand() & 1) + 1;
                    entry->Scale = rand() % 0x1000 + 0x2000;
                    *(HakouSlotBlock*)&entry->Pos = *(HakouSlotBlock*)&D_801B5E8C;
                    velocity->vx = 0;
                    velocity->vy = 0;
                    velocity->vz = rand() % 600 + 200;
                    rotation->vx = rand() % 2304 - 128;
                    rotation->vy = rand() & 0xFFF;
                    rotation->vz = 0;
                    RotMatrixYXZ(rotation, matrix);
                    ApplyMatrixSV(matrix, velocity, &entry->Velocity);
                }
                BattleDetachedRegister(func_801B0E4C);
                copy = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B0C70)];
                actor = slot->unk4;
                BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[0], (SVECTOR*)&copy->unk8);
            } else {
                for (i = 0; i < 100; i++) {
                    entry = &D_801B5FA8[i];
                    *(HakouSlotBlock*)&entry->Pos = *(HakouSlotBlock*)&D_801B5E8C;
                    entry->FrameIndex = 0;
                    entry->Scale = 0;
                    velocity->vx = 0;
                    velocity->vy = 0;
                    velocity->vz = rand() % 600 + 200;
                    rotation->vx = rand() % 2304 - 128;
                    rotation->vy = rand() & 0xFFF;
                    rotation->vz = 0;
                    RotMatrixYXZ(rotation, matrix);
                    ApplyMatrixSV(matrix, velocity, &entry->Velocity);
                }
                BattleDetachedRegister(func_801B0A70);
                actor = slot->unk4;
                BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[0], velocity);
                g_BattleDetachedSlots[BattleDetachedRegister(func_801B0C70)].unk8 = *(HakouSlotBlock*)velocity;
            }
        }
        if (slot->unk2 == 8) {
            func_800D5774((u8)slot->unk4);
            ((void (*)(s32, s32, s32))BattleAkaoCommand)(
                0x20, BattlePositionToStereoPan(&g_BattleModels[(u8)slot->unk4].rootTrans), 0x1B);
        }
        if (slot->unk2 == 20) {
            slot->unk0 = -1;
        }
        slot->unk2++;
    }
}

void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* m);
extern SVECTOR D_801B5E94;

void func_801B17D8(void) {
    s32 unused[2]; // 8 bytes of frame that the function never uses
    HakouDetachedSlot* slot;
    HakouDetachedSlot* copy;
    SVECTOR direction;
    u8* matrix;
    u8 actor;
    s32 deltaX;
    s32 deltaY;
    s32 deltaZ;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    if (D_80062D98 == 0) {
        if (slot->unk2 == 0) {
            copy = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B0488)];
            copy->unk8 = D_801D677C;
            actor = slot->unk4;
            BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[0], &D_801B5E94);
            deltaX = D_801B5E94.vx - ((s16*)copy->unk8.bytes)[0];
            if (deltaX < 0) {
                deltaX += 7;
            }
            copy->unk10 = deltaX >> 3;
            deltaY = D_801B5E94.vy - ((s16*)copy->unk8.bytes)[1];
            if (deltaY < 0) {
                deltaY += 7;
            }
            copy->unk12 = deltaY >> 3;
            deltaZ = D_801B5E94.vz - ((s16*)copy->unk8.bytes)[2];
            if (deltaZ < 0) {
                deltaZ += 7;
            }
            copy->unk14 = deltaZ >> 3;
            direction.vx = -copy->unk10;
            direction.vy = -copy->unk12;
            direction.vz = -copy->unk14;
            BattleMatrixFromDirection(&direction, (MATRIX*)D_801B5F9C);
            matrix = D_801B5F9C;
            D_801B5F9C = matrix + 0x20;
            copy->unk18 = matrix;
        }
        if (slot->unk2 == 8) {
            func_800D5774((u32)(u8)slot->unk4);
        }
        if (slot->unk2 == 0x14) {
            D_801B4EBC = 1;
            slot->unk0 = -1;
        }
        slot->unk2 = (u16)slot->unk2 + 1;
    }
}

void func_801B11D0(void);

void func_801B19CC(void) {
    HakouDetachedSlot* slot;
    HakouDetachedSlot* copy;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    if (D_80062D98 == 0) {
        slot->unk2++;
        if (slot->unk2 == 0x1E) {
            copy = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B11D0)];
            copy->unk4 = slot->unk4;
            copy->unk5 = slot->unk5;
            slot->unk0 = -1;
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&g_BattleModels[slot->unk5].rootTrans), 0x173);
        }
    }
}

void func_801B17D8(void);
extern s32 D_801B4EB4;

void func_801B1AAC(s8 value) {
    HakouDetachedSlot* slot;

    slot = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B17D8)];
    slot->unk4 = value;
    slot->unk5 = D_801B4EB4;
}

void func_801B1B04(void) {
    HakouDetachedSlot* slot;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    D_801D6778 = D_801B6778[slot->unk2];
    slot->unk2 = slot->unk2 ^ 1;
    if (D_801B4EBC == 1 && g_BattleEffectCount == 0) {
        slot->unk0 = -1;
    }
}

void func_801B1B04(void);
extern u_long D_801B1D24[];
extern HakouDetachedSlot* D_801B4EB8;
extern u8 D_801B5E9C[];
extern s32 D_801B5FA4;

void func_801B1B78(s32 targetMask, s32 callbackArg) {
    HakouDetachedSlot* slot;
    s32 i;

    BattleSetLoadTimToVram(D_801B1D24, 0, 0, 0);
    D_801B4EB8 = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B1B04)];
    D_801B4EBC = 0;
    D_801B5FA4 = 1;
    for (i = 0; i < 0xA; i++) {
        if ((targetMask >> i) & 1) {
            break;
        }
    }
    D_801B4EB4 = i;
    slot = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B19CC)];
    slot->unk4 = i;
    slot->unk5 = callbackArg;
    D_801B5F9C = D_801B5E9C;
}

extern s32 D_801B5FA0;

void func_801B1C64(s32 targetMask, s32 callbackArg) {
    if ((targetMask >> callbackArg) & 1) {
        D_801B4EBC = 1;
        return;
    }
    D_801B5FA4 = 0;
    D_801B5F9C = &D_801B5E9C[0];
    D_801B5FA0 = targetMask;
    MagicAnimationRegister(targetMask, D_801B4EB4, 0, func_801B1AAC);
    BattleAkaoCommand(0x20, BattlePositionToStereoPan(&g_BattleModels[D_801B4EB4].rootTrans), 0x1A3);
    func_8001C3C4();
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/hakou", D_801B0000);

INCLUDE_RODATA("asm/us/magic/nonmatchings/hakou", D_801B0008);
