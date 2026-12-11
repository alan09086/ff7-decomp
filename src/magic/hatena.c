//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"
#include <psxsdk/spadstack.h>
#include <psxsdk/inline_c.h>

extern void* D_801D3204;
extern char D_801BB204[];
extern char D_801C7204[];
extern s32* D_801D3208;

void func_801B105C(s32 targetMask);

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR pos;
    s16 scale;
    char pad0E[2];
    s16 velX;
    u16 velZ;
    char pad14[0xC];
} DethfoData;
typedef struct {
    u8 bytes[8];
} PosBytes;

extern u_long D_801B1128[];
extern s32 D_801D320C;
extern SpriteRenderDesc D_801BB1F8;
void func_801B0F60(void);
extern DethfoData g_BattleEffectSlots[];

static void func_801B0000(void) {
    D_801D3204 = g_dbIndex == 0 ? D_801BB204 : D_801C7204;
    if (g_BattleEffectCount < 2) {
        *D_801D3208 = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B105C(targetMask); }

typedef struct {
    /* 0x00 */ u8* data;
    /* 0x04 */ u32* unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 clip;
    /* 0x18 */ s32 reserved18;
    /* 0x1C */ s32 depth;
    /* 0x20 */ s32 reserved20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ PosBytes vertices[4];
} HatenaWork;

typedef struct {
    u16 vertices[3];
    u16 pad;
    u32 colors[3];
} HatenaTriangle;

typedef struct {
    u16 vertices[4];
    u32 colors[4];
} HatenaQuad;

typedef struct {
    u16 vertices[4];
    u32 uv0;
    u16 uv1;
    u16 uv2;
    u16 uv3;
    u16 pad;
} HatenaTexturedQuad;

typedef struct {
    u16 vertices[3];
    u16 pad;
    u32 uv0;
    u16 uv1;
    u16 uv2;
} HatenaTexturedTriangle;

s32 func_801B0074(HatenaWork* work, u8* vertices, s32* tail) {
    s32 unused; // The original reserves one unused stack word.
    HatenaTexturedTriangle* triangle;
    POLY_FT3* poly;
    s32 processed;
    s32 count;
    s32 shift;
    s32 i;
    u32 color = 0x26808080;

    triangle = (HatenaTexturedTriangle*)(tail + 1);
    processed = work->unk24;
    poly = (POLY_FT3*)work->unkC;
    count = *(u16*)tail;
    shift = 14 - work->unk08;
    for (i = 0; i < count; triangle++) {
        work->vertices[0] = *(PosBytes*)&vertices[triangle->vertices[0]];
        work->vertices[1] = *(PosBytes*)&vertices[triangle->vertices[1]];
        work->vertices[2] = *(PosBytes*)&vertices[triangle->vertices[2]];
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        setlen(poly, 7);
        *(u32*)&poly->r0 = color;
        *(u32*)&poly->u1 = triangle->uv1 | work->unk10;
        *(u32*)&poly->u0 = triangle->uv0;
        gte_nclip();
        *(u16*)&poly->u2 = triangle->uv2;
        gte_stopz(&work->clip);
        i++;
        if (work->clip > 0) {
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            gte_avsz3();
            gte_stotz(&work->depth);
            addPrim(OT_ENTRY(work->unk04, work->depth >> shift), poly);
            poly++;
        }
        processed++;
    }
    work->unk24 = processed;
    work->unkC = (s32)poly;
    return (s32)triangle;
}

s32 func_801B02AC(HatenaWork* work, u8* vertices, s32 data) {
    HatenaTexturedQuad* quad;
    POLY_FT4* poly;
    s32 processed;
    s32 count;
    s32 shift;
    s32 i;
    u32 color = 0x2E808080;

    quad = (HatenaTexturedQuad*)(data + 4);
    processed = work->unk24;
    poly = (POLY_FT4*)work->unkC;
    count = *(u16*)data;
    shift = 14 - work->unk08;
    for (i = 0; i < count; quad++) {
        work->vertices[0] = *(PosBytes*)&vertices[quad->vertices[0]];
        work->vertices[1] = *(PosBytes*)&vertices[quad->vertices[1]];
        work->vertices[2] = *(PosBytes*)&vertices[quad->vertices[2]];
        work->vertices[3] = *(PosBytes*)&vertices[quad->vertices[3]];
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        setlen(poly, 9);
        *(u32*)&poly->r0 = color;
        *(u32*)&poly->u1 = quad->uv1 | work->unk10;
        *(u32*)&poly->u0 = quad->uv0;
        gte_nclip();
        *(u16*)&poly->u2 = quad->uv2;
        *(u16*)&poly->u3 = quad->uv3;
        gte_stopz(&work->clip);
        i++;
        if (work->clip > 0) {
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            gte_ldv0(&work->vertices[3]);
            gte_rtps();
            gte_stsxy(&poly->x3);
            gte_avsz4();
            gte_stotz(&work->depth);
            addPrim(OT_ENTRY(work->unk04, work->depth >> shift), poly);
            poly++;
        }
        processed++;
    }
    work->unk24 = processed;
    work->unkC = (s32)poly;
    return (s32)quad;
}

s32 func_801B0544(HatenaWork* work, u8* vertices, s32 data) {
    HatenaTriangle* triangle;
    POLY_G3* poly;
    s32 processed;
    s32 count;
    s32 shift;
    s32 i;

    triangle = (HatenaTriangle*)(data + 4);
    processed = work->unk24;
    poly = (POLY_G3*)work->unkC;
    count = *(s32*)data;
    shift = 14 - work->unk08;
    for (i = 0; i < count; triangle++) {
        work->vertices[0] = *(PosBytes*)&vertices[triangle->vertices[0]];
        work->vertices[1] = *(PosBytes*)&vertices[triangle->vertices[1]];
        work->vertices[2] = *(PosBytes*)&vertices[triangle->vertices[2]];
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        *(u32*)&poly->r0 = triangle->colors[0];
        *(u32*)&poly->r1 = triangle->colors[1];
        *(u32*)&poly->r2 = triangle->colors[2];
        setPolyG3(poly);
        gte_nclip();
        gte_stopz(&work->clip);
        i++;
        if (work->clip > 0) {
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            gte_avsz3();
            gte_stotz(&work->depth);
            addPrim(OT_ENTRY(work->unk04, work->depth >> shift), poly);
            poly++;
        }
        processed++;
    }
    work->unk24 = processed;
    work->unkC = (s32)poly;
    return (s32)triangle;
}

s32 func_801B0764(HatenaWork* work, u8* vertices, s32 data) {
    HatenaQuad* quad;
    POLY_G4* poly;
    s32 processed;
    s32 count;
    s32 shift;
    s32 i;

    quad = (HatenaQuad*)(data + 4);
    processed = work->unk24;
    poly = (POLY_G4*)work->unkC;
    count = *(u16*)data;
    shift = 14 - work->unk08;
    for (i = 0; i < count; quad++) {
        work->vertices[0] = *(PosBytes*)&vertices[quad->vertices[0]];
        work->vertices[1] = *(PosBytes*)&vertices[quad->vertices[1]];
        work->vertices[2] = *(PosBytes*)&vertices[quad->vertices[2]];
        work->vertices[3] = *(PosBytes*)&vertices[quad->vertices[3]];
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        *(u32*)&poly->r0 = quad->colors[0];
        *(u32*)&poly->r1 = quad->colors[1];
        *(u32*)&poly->r2 = quad->colors[2];
        *(u32*)&poly->r3 = quad->colors[3];
        setPolyG4(poly);
        gte_nclip();
        gte_stopz(&work->clip);
        i++;
        if (work->clip > 0) {
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            gte_ldv0(&work->vertices[3]);
            gte_rtps();
            gte_stsxy(&poly->x3);
            gte_avsz4();
            gte_stotz(&work->depth);
            addPrim(OT_ENTRY(work->unk04, work->depth >> shift), poly);
            poly++;
        }
        processed++;
    }
    work->unk24 = processed;
    work->unkC = (s32)poly;
    return (s32)quad;
}

s32 func_801B0074(HatenaWork* work, u8* vertices, s32* tail);
s32 func_801B02AC(HatenaWork* work, u8* vertices, s32 data);
s32 func_801B0544(HatenaWork* work, u8* vertices, s32 data);
s32 func_801B0764(HatenaWork* work, u8* vertices, s32 data);

s32 func_801B09E4(HatenaWork* work) {
    u8* args;
    s32 offset;
    s32* tail;
    s32 value;

    args = work->data;
    offset = *(s32*)args;
    args += 4;
    tail = (s32*)(args + offset);
    work->unk10 = *tail & 0xFFFF0000;
    work->unk24 = 0;
    SetSpadStack(0x1F8003FC);
    value = func_801B0074(work, args, tail);
    value = func_801B02AC(work, args, value);
    value = func_801B0544(work, args, value);
    func_801B0764(work, args, value);
    ResetSpadStack();
    return work->unkC;
}

extern s32 D_801BA544;

void func_801B0A90(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    DethfoData* slot;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vy = 0xABE;
    rot.vx = 0;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = slot->pos.vx;
    matrix.t[1] = slot->pos.vy + (s16)slot->velX;
    matrix.t[2] = slot->pos.vz;
    scale.vx = scale.vy = scale.vz = slot->scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    ((HatenaWork*)0x1F800000)->data = (u8*)&D_801BA544;
    ((HatenaWork*)0x1F800000)->unk08 = 0xC;
    ((HatenaWork*)0x1F800000)->unk04 = (u32*)g_cDb->unk70;
    ((HatenaWork*)0x1F800000)->unkC = (s32)D_801D3204;
    D_801D3204 = (void*)func_801B09E4((HatenaWork*)0x1F800000);
    if (slot->AnimationFrame >= 0x18) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (slot->AnimationFrame == 0x12) {
            func_800D5774((u32)D_801D320C);
        }
        if (slot->AnimationFrame < 6) {
            slot->velX += slot->velZ;
        }
        if (slot->AnimationFrame == 6) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&slot->pos), 0xA6);
        }
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

void func_801B0C50(void) {
    DethfoData* slot;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801BB1F8.frameIndex = (u16)slot->AnimationFrame;
    BattleSetBillboardMatrix(&slot->pos, slot->scale, 0);
    D_801D3204 = func_800D4D90(&D_801BB1F8, g_cDb->unk70, 0xC, D_801D3204);
    if (slot->AnimationFrame >= 0xB) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        u16 frame = (u16)slot->AnimationFrame + 1;

        slot->pos.vx = (u16)slot->pos.vx + slot->velX;
        slot->pos.vz = (u16)slot->pos.vz + slot->velZ;
        slot->AnimationFrame = frame;
    }
}

void func_801B0D2C(void) {
    VECTOR dir;
    DethfoData* parent;
    DethfoData* spark;
    s32 i;
    s32 dist;
    s32 speed;

    parent = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if ((u16)parent->AnimationFrame - 6 < 4U) {
            for (i = 0; i < 20; i++) {
                spark = &g_BattleEffectSlots[BattleEffectRegister(func_801B0C50)];
                dir.vx = rand() % 1800 - 900;
                dir.vy = 0;
                dir.vz = rand() % 1800 - 900;
                VectorNormal(&dir, &dir);
                dist = rand() % 400 + 600;
                spark->pos.vx = (u16)parent->pos.vx + ((dist * dir.vx) >> 12);
                spark->pos.vy = 0;
                spark->pos.vz = (u16)parent->pos.vz + ((dist * dir.vz) >> 12);
                spark->scale = parent->scale;
                speed = rand() % 32 + 100;
                spark->velX = (speed * dir.vx) >> 12;
                spark->velZ = (speed * dir.vz) >> 12;
            }
        }
        if (parent->AnimationFrame >= 24) {
            parent->StartFrame = -1;
        }
        parent->AnimationFrame = (u16)parent->AnimationFrame + 1;
    }
}

void func_801B0F60(void) {
    DethfoData* slot;
    DethfoData* slots;
    DethfoData* next;
    s32 effectIndex;

    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    effectIndex = BattleEffectRegister(func_801B0A90);
    slots = g_BattleEffectSlots;
    slot = &slots[effectIndex];
    BattleGetPartPosition(D_801D320C, g_BattleModels[D_801D320C].boneIndices[0], &slot->pos);
    slot->scale = 0xDB6;
    slot->velX = -0xDAC;
    slot->pos.vy = 0;
    slot->velZ = 0x247;
    next = &slots[BattleEffectRegister(func_801B0D2C)];
    *(PosBytes*)&next->pos = *(PosBytes*)&slot->pos;
    next->scale = 0x1B6D;
}

void func_801B105C(s32 targetMask) {
    s32 i;
    s32 count;

    D_801D3208 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B1128, 0, 0, 0);
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801D320C = i;
            }
        }
    }
    BattleEffectRegister(func_801B0F60);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x85);
}
