//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

#include <psxsdk/inline_c.h>

void func_801B19CC(void);
void func_801B15C8(void);
void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
extern s16 D_801ED97C;
extern SVECTOR D_801D5318;
extern VECTOR D_801D5320;
extern ModelRenderDesc D_801D5330;
extern SVECTOR D_801ED57C[];
void* func_801B0020(
    ModelRenderDesc* desc, u_long** ot, s32 otLen, void* prim, SVECTOR* offsets, MATRIX* world, MATRIX* rotation);

typedef struct {
    s16 vertex[3];
    s16 unk6;
    s32 pad8[2];
} NadareSlot;
extern s16 D_801D530A;
extern s16 D_801ED37C[];
extern s16 D_801ED47C[];
extern u8 D_801D4CA4[];
extern s32 D_801D4C9C;

extern s32 D_801D5244;
extern u16 D_801D5314[2];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern s32 D_801D511C;
extern u16 D_801D5354[2];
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
} Hari1000Data;
extern u8 D_801D5378[2][0xC000];
extern void* D_801ED378;
extern Hari1000Data g_BattleEffectSlots[];
typedef struct {
    /* 0x00 */ s16 vertex[3];
    /* 0x06 */ u8 brightness;
    /* 0x07 */ u8 attr;
    /* 0x08 */ u32 uv0Clut;
    /* 0x0C */ u16 uv1;
    /* 0x0E */ u16 uv2;
} ModelTexTri;
typedef struct {
    /* 0x00 */ s16 vertex[4];
    /* 0x08 */ u32 uv0Clut;
    /* 0x0C */ u16 uv1;
    /* 0x0E */ u16 uv2;
    /* 0x10 */ u16 uv3;
    /* 0x12 */ u8 brightness;
    /* 0x13 */ u8 attr;
} ModelTexQuad;
typedef struct {
    /* 0x00 */ s16 vertex[3];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u32 color[3];
} ModelColorTri;
typedef struct {
    /* 0x00 */ s16 vertex[4];
    /* 0x08 */ u32 color[4];
} ModelColorQuad;

void func_801B1FDC();

static void func_801B0000(s32 targetMask, s32 actor) { func_801B1FDC(targetMask, actor); }

void* func_801B0020(
    ModelRenderDesc* desc, u_long** ot, s32 otLen, void* prim, SVECTOR* offsets, MATRIX* world, MATRIX* rotation) {
    s32 flag;
    s32 depth;
    u8* vertices;
    u8* entry;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    SVECTOR* points;
    MATRIX* matrix;
    s32 count;
    s32 i;
    u16 tpage;

    points = (SVECTOR*)0x1F800300;
    matrix = (MATRIX*)0x1F800328;
    vertices = (u8*)(desc->model + 1);
    entry = vertices + desc->model[0];
    count = *(s16*)entry;
    entry += 2;
    tpage = (u16)desc->tpage | (*(u16*)entry & 0x19F);
    entry += 2;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_FT3* poly = prim;
        for (i = 0; i < count; i++) {
            ModelTexTri* face = (ModelTexTri*)entry;
            points[4].vx = (first->vx + second->vx + third->vx) / 3;
            points[4].vy = (first->vy + second->vy + third->vy) / 3;
            points[4].vz = (first->vz + second->vz + third->vz) / 3;
            points[0].vx = (u16)first->vx - (u16)points[4].vx;
            points[0].vy = (u16)first->vy - (u16)points[4].vy;
            points[0].vz = (u16)first->vz - (u16)points[4].vz;
            points[1].vx = (u16)second->vx - (u16)points[4].vx;
            points[1].vy = (u16)second->vy - (u16)points[4].vy;
            points[1].vz = (u16)second->vz - (u16)points[4].vz;
            points[2].vx = (u16)third->vx - (u16)points[4].vx;
            points[2].vy = (u16)third->vy - (u16)points[4].vy;
            points[2].vz = (u16)third->vz - (u16)points[4].vz;
            rotation->t[0] = points[4].vx + offsets->vx;
            rotation->t[1] = points[4].vy + offsets->vy;
            rotation->t[2] = points[4].vz + offsets->vz;
            offsets++;
            gte_SetRotMatrix(world);
            gte_ldclmv(&rotation->m[0][0]);
            gte_rtir();
            gte_stclmv(&matrix->m[0][0]);
            gte_ldclmv(&rotation->m[0][1]);
            gte_rtir();
            gte_stclmv(&matrix->m[0][1]);
            gte_ldclmv(&rotation->m[0][2]);
            gte_rtir();
            gte_stclmv(&matrix->m[0][2]);
            gte_SetTransMatrix(world);
            gte_ldlv0(rotation->t);
            gte_rtv0tr();
            gte_stlvl(matrix->t);
            gte_SetRotMatrix(matrix);
            gte_SetTransMatrix(matrix);
            gte_ldv3(&points[0], &points[1], &points[2]);
            gte_rtpt();
            first = (SVECTOR*)(vertices + face[1].vertex[0]);
            second = (SVECTOR*)(vertices + face[1].vertex[1]);
            third = (SVECTOR*)(vertices + face[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                gte_avsz3();
                ((POLY_FT3*)prim)->tag = 0x07000000;
                PSYZ_TAG_WORD(prim, 0x07000000);
                gte_stotz(&depth);
                addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                gte_stsxy3(&((POLY_FT3*)prim)->x0, &((POLY_FT3*)prim)->x1, &((POLY_FT3*)prim)->x2);
                *(u32*)&poly->u0 = face->uv0Clut;
                *(u16*)&poly->u1 = face->uv1;
                *(u16*)&poly->u2 = face->uv2;
                poly->tpage = tpage;
                if (desc->flags & MODEL_DEPTH_CUE) {
                    u32 brightness = face->brightness;
                    u32 color = brightness << 16;
                    u32 lower = (brightness << 8) | 0x24000000;
                    color |= lower;
                    color |= brightness;
                    *(u32*)&poly->r0 = color;
                } else {
                    u32 brightness = desc->color;
                    u32 color = brightness << 16;
                    u32 lower = (brightness << 8) | 0x24000000;
                    color |= lower;
                    color |= brightness;
                    *(u32*)&poly->r0 = color;
                }
                {
                    u8 code = poly->code;
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        code |= 2;
                    }
                    poly->code = code;
                }
                poly++;
                prim = (u8*)prim + sizeof(POLY_FT3);
            }
            entry += sizeof(ModelTexTri);
        }
    }
    entry += 4;
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_G3* poly = prim;
        for (i = 0; i < count; i++) {
            ModelColorTri* face = (ModelColorTri*)entry;
            points[4].vx = (first->vx + second->vx + third->vx) / 3;
            points[4].vy = (first->vy + second->vy + third->vy) / 3;
            points[4].vz = (first->vz + second->vz + third->vz) / 3;
            points[0].vx = (u16)first->vx - (u16)points[4].vx;
            points[0].vy = (u16)first->vy - (u16)points[4].vy;
            points[0].vz = (u16)first->vz - (u16)points[4].vz;
            points[1].vx = (u16)second->vx - (u16)points[4].vx;
            points[1].vy = (u16)second->vy - (u16)points[4].vy;
            points[1].vz = (u16)second->vz - (u16)points[4].vz;
            points[2].vx = (u16)third->vx - (u16)points[4].vx;
            points[2].vy = (u16)third->vy - (u16)points[4].vy;
            points[2].vz = (u16)third->vz - (u16)points[4].vz;
            rotation->t[0] = points[4].vx + offsets->vx;
            rotation->t[1] = points[4].vy + offsets->vy;
            rotation->t[2] = points[4].vz + offsets->vz;
            offsets++;
            gte_SetRotMatrix(world);
            gte_ldclmv(&rotation->m[0][0]);
            gte_rtir();
            gte_stclmv(&matrix->m[0][0]);
            gte_ldclmv(&rotation->m[0][1]);
            gte_rtir();
            gte_stclmv(&matrix->m[0][1]);
            gte_ldclmv(&rotation->m[0][2]);
            gte_rtir();
            gte_stclmv(&matrix->m[0][2]);
            gte_SetTransMatrix(world);
            gte_ldlv0(rotation->t);
            gte_rtv0tr();
            gte_stlvl(matrix->t);
            gte_SetRotMatrix(matrix);
            gte_SetTransMatrix(matrix);
            gte_ldv3(&points[0], &points[1], &points[2]);
            gte_rtpt();
            first = (SVECTOR*)(vertices + face[1].vertex[0]);
            second = (SVECTOR*)(vertices + face[1].vertex[1]);
            third = (SVECTOR*)(vertices + face[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                gte_avsz3();
                ((POLY_G3*)prim)->tag = 0x06000000;
                PSYZ_TAG_WORD(prim, 0x06000000);
                gte_stotz(&depth);
                addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                gte_stsxy3(&((POLY_G3*)prim)->x0, &((POLY_G3*)prim)->x1, &((POLY_G3*)prim)->x2);
                gte_ldrgb3(&face->color[0], &face->color[1], &face->color[2]);
                gte_ldrgb(&face->color[2]);
                gte_lddp((u16)desc->color);
                gte_dpct();
                gte_strgb3(&((POLY_G3*)prim)->r0, &((POLY_G3*)prim)->r1, &poly->r2);
                poly->code = desc->flags & MODEL_SEMI_TRANS ? 0x32 : 0x30;
                poly++;
                prim = (u8*)prim + sizeof(POLY_G3);
            }
            entry += sizeof(ModelColorTri);
        }
    }
    return prim;
}

void* func_801B0A48(ModelRenderDesc* desc, u_long** ot, s32 otLen, void* prim) {
    s32 flag;
    s32 opz;
    s32 depth;
    u8* vertices;
    u8* entry;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    s32 count;
    s32 i;
    u16 tpage;

    vertices = (u8*)(desc->model + 1);
    entry = vertices + desc->model[0];
    count = *(s16*)entry;
    entry += 2;
    tpage = (u16)desc->tpage | (*(u16*)entry & 0x19F);
    entry += 2;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_FT3* poly = prim;
        for (i = 0; i < count; i++) {
            ModelTexTri* face = (ModelTexTri*)entry;

            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + face[1].vertex[0]);
            second = (SVECTOR*)(vertices + face[1].vertex[1]);
            third = (SVECTOR*)(vertices + face[1].vertex[2]);
            gte_stflg(&flag);
            gte_nclip();
            if (!(flag & 0x60000)) {
                gte_stopz(&opz);
                if (opz > 0) {
                    gte_avsz3();
                    ((POLY_FT3*)prim)->tag = 0x07000000;
                    PSYZ_TAG_WORD(prim, 0x07000000);
                    gte_stotz(&depth);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    gte_stsxy3(&((POLY_FT3*)prim)->x0, &((POLY_FT3*)prim)->x1, &((POLY_FT3*)prim)->x2);
                    *(u32*)&poly->u0 = face->uv0Clut;
                    *(u16*)&poly->u1 = face->uv1;
                    *(u16*)&poly->u2 = face->uv2;
                    poly->tpage = tpage;
                    if (desc->flags & MODEL_DEPTH_CUE) {
                        u32 brightness = face->brightness;
                        u32 color = brightness << 16;
                        u32 lower = (brightness << 8) | 0x24000000;
                        color |= lower;
                        color |= brightness;
                        *(u32*)&poly->r0 = color;
                    } else {
                        *(u32*)&poly->r0 = 0x24808080;
                    }
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_FT3);
                }
            }
            entry += sizeof(ModelTexTri);
        }
    }
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_FT4* poly = prim;
        for (i = 0; i < count; i++) {
            ModelTexQuad* face = (ModelTexQuad*)entry;

            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + face[1].vertex[0]);
            second = (SVECTOR*)(vertices + face[1].vertex[1]);
            third = (SVECTOR*)(vertices + face[1].vertex[2]);
            gte_stflg(&flag);
            gte_nclip();
            if (!(flag & 0x60000)) {
                gte_stopz(&opz);
                if (opz >= 0) {
                    gte_stsxy3(&((POLY_FT4*)prim)->x0, &((POLY_FT4*)prim)->x1, &((POLY_FT4*)prim)->x2);
                    gte_ldv0((SVECTOR*)(vertices + face->vertex[3]));
                    gte_rtps();
                    gte_stsxy(&((POLY_FT4*)prim)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_FT4*)prim)->tag = 0x09000000;
                    PSYZ_TAG_WORD(prim, 0x09000000);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    *(u32*)&poly->u0 = face->uv0Clut;
                    *(u16*)&poly->u1 = face->uv1;
                    *(u16*)&poly->u2 = face->uv2;
                    *(u16*)&poly->u3 = face->uv3;
                    poly->tpage = tpage;
                    if (desc->flags & MODEL_DEPTH_CUE) {
                        u32 brightness = face->brightness;
                        u32 color = brightness << 16;
                        u32 lower = (brightness << 8) | 0x2C000000;
                        color |= lower;
                        color |= brightness;
                        *(u32*)&poly->r0 = color;
                    } else {
                        *(u32*)&poly->r0 = 0x2C808080;
                    }
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_FT4);
                }
            }
            entry += sizeof(ModelTexQuad);
        }
    }
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_G3* poly = prim;
        for (i = 0; i < count; i++) {
            ModelColorTri* face = (ModelColorTri*)entry;

            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + face[1].vertex[0]);
            second = (SVECTOR*)(vertices + face[1].vertex[1]);
            third = (SVECTOR*)(vertices + face[1].vertex[2]);
            gte_stflg(&flag);
            gte_nclip();
            if (!(flag & 0x60000)) {
                gte_stopz(&opz);
                if (opz >= 0) {
                    gte_avsz3();
                    ((POLY_G3*)prim)->tag = 0x06000000;
                    PSYZ_TAG_WORD(prim, 0x06000000);
                    gte_stotz(&depth);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    gte_stsxy3(&((POLY_G3*)prim)->x0, &((POLY_G3*)prim)->x1, &((POLY_G3*)prim)->x2);
                    *(u32*)&poly->r0 = face->color[0];
                    *(u32*)&poly->r1 = face->color[1];
                    *(u32*)&poly->r2 = face->color[2];
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_G3);
                }
            }
            entry += sizeof(ModelColorTri);
        }
    }
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_G4* poly = prim;
        for (i = 0; i < count; i++) {
            ModelColorQuad* face = (ModelColorQuad*)entry;

            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + face[1].vertex[0]);
            second = (SVECTOR*)(vertices + face[1].vertex[1]);
            third = (SVECTOR*)(vertices + face[1].vertex[2]);
            gte_stflg(&flag);
            gte_nclip();
            if (!(flag & 0x60000)) {
                gte_stopz(&opz);
                if (opz >= 0) {
                    gte_stsxy3(&((POLY_G4*)prim)->x0, &((POLY_G4*)prim)->x1, &((POLY_G4*)prim)->x2);
                    gte_ldv0((SVECTOR*)(vertices + face->vertex[3]));
                    gte_rtps();
                    gte_stsxy(&((POLY_G4*)prim)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_G4*)prim)->tag = 0x08000000;
                    PSYZ_TAG_WORD(prim, 0x08000000);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    *(u32*)&poly->r0 = face->color[0];
                    *(u32*)&poly->r1 = face->color[1];
                    *(u32*)&poly->r2 = face->color[2];
                    *(u32*)&poly->r3 = face->color[3];
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_G4);
                }
            }
            entry += sizeof(ModelColorQuad);
        }
    }
    return prim;
}

static void func_801B1158(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801ED378 = D_801D5378[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

// s32 with no return value: v0 stays live at the exit, so the last loop keeps its empty delay slot.
s32 func_801B11C4(void) {
    SVECTOR* entry;
    s16 i;
    s16 j;
    s16 best;
    u8* base;
    ModelTexTri* table;
    s16 bestIdx;

    for (i = 0; i < 0x24; i++) {
        D_801ED47C[i] = 0;
        entry = &D_801ED57C[i];
        entry->vz = 0;
        entry->vy = 0;
        D_801ED57C[i].vx = 0;
    }
    base = D_801D4CA4 - 4;
    table = (ModelTexTri*)(D_801D4C9C + base);
    table = (ModelTexTri*)((u8*)table + 4);
    for (i = 0; i < 0x24; i++) {
        best = -0x8000;
        for (j = 0; j < 0x24; j++) {
            if (D_801ED47C[j] == 0) {
                s16 value;
                SVECTOR* vertex;

                vertex = (SVECTOR*)(base + table[j].vertex[0]);
                value = vertex->vy;

                if (value > best) {
                    best = value;
                    bestIdx = j;
                }
            }
        }
        D_801ED37C[i] = bestIdx;
        D_801ED47C[bestIdx] = 1;
    }

    for (i = 0; i < 0x24; i++) {
        D_801ED47C[i] = 0;
    }
}

void func_801B1350(void) {
    Hari1000Data* effect;
    s32 index;
    s16 velocity;
    s16 frame;
    s16 next;
    s16 count;
    s16 i;
    u8* slotBase;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0x1E) {
            func_800BBA84(0x18AU, -1, 0x40);
        }
        if (effect->AnimationFrame >= 0x1E) {
            count = 0;
            if (D_801D530A != 0x24) {
                do {
                    next = count + 1;
                    count = next;
                    index = D_801ED37C[D_801D530A];
                    D_801D530A += 1;
                    D_801ED47C[index] = 1;
                } while (next < 2);
            }
            slotBase = D_801D4CA4;
            slotBase += D_801D4C9C;
            for (i = 0; i < 0x24; i++) {
                if (D_801ED47C[i] == 1) {
                    D_801ED57C[i].vy += 0x28;
                    velocity = ((NadareSlot*)slotBase)[i].unk6;
                    if (velocity != 0) {
                        ((NadareSlot*)slotBase)[i].unk6 = velocity - 0x10;
                    }
                }
            }
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B1500(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801D5314[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D5314 - 8);
    D_801ED378 = func_800D4D90(desc, g_cDb->unk70, 12, D_801ED378);
    if (D_80062D98 == 0) {
        effect->SourcePos.vy += 80;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D5244) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B15C8(void) {
    MATRIX transform;
    MATRIX rotation;
    Hari1000Data* effect;
    Hari1000Data* particle;
    s16 angle;
    s16 nextFrame;
    s32 frameOffset;
    u16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D5318, &transform);
    ScaleMatrix(&transform, &D_801D5320);
    transform.t[0] = effect->Pos.vx;
    transform.t[1] = effect->Pos.vy;
    transform.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &transform, &transform);
    RotMatrixYXZ(&D_801D5318, &rotation);
    SetFarColor(0, 0, 0);
    D_801ED378 = func_801B0020(&D_801D5330, g_cDb->unk70, 0xC, D_801ED378, D_801ED57C, &transform, &rotation);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame;
        if (frame >= 0x1E && frame < 0x30) {
            frameOffset = frame - 0x1E;
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B1500)];
            angle = rand() % 0x1000;
            particle->Pos.vx = (u16)effect->Pos.vx + ((rsin(angle) * 0x2BC) >> 12);
            particle->Pos.vz = (u16)effect->Pos.vz + ((rcos(angle) * 0x2BC) >> 12);
            particle->Pos.vy = (-(s16)frameOffset * 0x5A) + (rand() % 400) - 0xC8;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

extern s32 D_801D4F94;
extern s16 D_801D5308;
extern u16 D_801D5348;

static void func_801B1820(void) {
    Hari1000Data* effect;
    u16* frameSlot;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x3000, 0);
    frameSlot = &D_801D5348;
    *frameSlot = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    D_801ED378 = func_800D4D90(desc, g_cDb->unk70, 12, D_801ED378);
    if (D_80062D98 == 0) {
        effect->Pos.vy -= 0x64;
        effect->Pos.vz += D_801D5308 * 0x384;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D4F94) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B1910(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1800, 0);
    D_801D5354[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D5354 - 8);
    D_801ED378 = func_800D4D90(desc, g_cDb->unk70, 12, D_801ED378);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D511C) {
            effect->StartFrame = -1;
        }
    }
}

extern VECTOR D_801D5358;
extern s32 D_801D536C;
extern s16 D_801D5372;
extern s16 D_801031EA;
void func_801B19CC(void) {
    MATRIX matrix;
    s32 unused[10]; // 40 bytes of frame that the function never uses
    SVECTOR rotation;
    Hari1000Data* child;
    Hari1000Data* effect;
    s16 i;
    s16 brightness;
    s32* flags;
    s16* camera;
    s32 cameraHeight;
    s16 frame;

    rotation.vz = 0;
    rotation.vx = 0;
    rotation.vy = D_801D5308 * -1024;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&rotation, &matrix);
    ScaleMatrix(&matrix, &D_801D5358);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    frame = effect->AnimationFrame;
    if (frame >= 42) {
        brightness = (50 - frame) << 4;
    } else {
        brightness = 128;
    }
    D_801D5372 = brightness;
    flags = &D_801D536C;
    *flags = (((ModelRenderDesc*)(flags - 1))->color != 128) * 8;
    D_801ED378 = func_800D29D4((ModelRenderDesc*)(flags - 1), g_cDb->unk70, 12, D_801ED378);
    if (!D_80062D98) {
        D_801D5358.vx += 300;
        D_801D5358.vy += 400;
        if (effect->AnimationFrame < 15) {
            for (i = 0; i < 6; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1820)];
                child->Pos.vx = rand() % 0x4000 - 0x2000;
                {
                    s16 z = effect->Pos.vz;
                    child->Pos.vy = 0;
                    child->Pos.vz = z;
                }
            }
        }
        effect->Pos.vz += effect->Velocity.vz;
        effect->Velocity.vz -= D_801D5308 * 15;
        camera = &D_801031EA;
        cameraHeight = (u16)*camera + 64;
        *camera = cameraHeight - (s16)(effect->AnimationFrame % 2) * 128;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 50) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1C54(void) {
    char pad[0x40]; // The original frame reserves two unused matrices.
    Hari1000Data* effect;
    JinraiData* particle;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            particle = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B19CC)];
            particle->SourcePos.vx = 0;
            particle->SourcePos.vy = 0;
            particle->SourcePos.vz = -(D_801D5308 * 8192);
            particle->Pos.vz = D_801D5308 * 1000;
        }
        if ((u32)((u16)effect->AnimationFrame - 87) < 7) {
            for (i = 0; i < 10; i++) {
                if ((D_801ED97C >> i) & 1) {
                    particle = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1910)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &particle->SourcePos);
                    particle->SourcePos.vx += rand() % 600 - 300;
                    particle->SourcePos.vy += rand() % 600 - 300;
                    particle->SourcePos.vz += rand() % 600 - 300;
                }
            }
        }
        if (effect->AnimationFrame == 40) {
            for (i = 0; i < 10; i++) {
                if ((D_801ED97C >> i) & 1) {
                    particle = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B15C8)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &particle->SourcePos);
                }
            }
            BattleEffectRegister(func_801B1350);
            func_800BBA84(0x189, -1, 0x40);
        }
        if (effect->AnimationFrame == 90) {
            for (i = 0; i < 10; i++) {
                if ((D_801ED97C >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        if (++effect->AnimationFrame == 100) {
            BattleFixedPointRampUpdateInit(0, 10);
            effect->StartFrame = -1;
        }
    }
}

s32 func_801B11C4(void);
void func_801B1C54(void);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B2118[];

void func_801B1FDC(s32 targetMask, s32 actor) {
    Hari1000Data* effect;

    BattleEffectRegister(func_801B1158);
    BattleSetLoadTimToVram(D_801B2118, 0, 0, 0);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1C54)];
    effect->FrameIndex = actor;
    BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[9], &effect->Pos);
    BattleEntityGetCenter(targetMask, &effect->Velocity);
    if (effect->Pos.vz > effect->Velocity.vz) {
        D_801D5308 *= -1;
    }
    D_801ED97C = targetMask;
    func_801B11C4();
    func_800BBA84(0x18B, actor, 0x40);
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    D_800F5B72 = 0x40;
    BattleFixedPointRampUpdateInit(0xE00, 0x1E);
}
