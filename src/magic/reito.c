//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

#include <psxsdk/inline_c.h>

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ char pad06[2];
} ReitoSlot;
extern s32 D_801D3FE0;
extern u8 D_801D3FE4[];
extern s16 D_801ECB9C[0x50];
extern s16 D_801ECC9C[0x50];
extern ReitoSlot D_801ECD9C[0x50];

void func_801B1D74(void);
void func_801B1684(void);
void func_801B1968(void);
void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);

extern SVECTOR D_801D4B10;
extern VECTOR D_801D4B18;
extern ModelRenderDesc D_801D4B28;
extern s32* D_801D4B38[];
extern s16 D_801D4B0C;
typedef struct {
    s16 vertex[3];
    s16 brightness;
    u32 uv0Clut;
    u16 uv1;
    u16 uv2;
} ReitoFragment;

void* func_801B0020(
    ModelRenderDesc* desc, u_long** ot, s32 otLen, void* prim, ReitoSlot* particles, MATRIX* view, MATRIX* local);

extern ModelRenderDesc D_801D4B5C;
extern SVECTOR D_801D4B8C;
extern VECTOR D_801D4B6C;
extern ModelRenderDesc D_801D4B7C;

extern s32 D_801D4A6C;
extern u16 D_801D4AD8[2];
extern SVECTOR D_801D4ADC;
extern VECTOR D_801D4AE4;
extern MATRIX D_801ED19C;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern s32 D_801D481C;
extern u16 D_801D4B08[2];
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
extern u8 D_801D4B98[2][0xC000];
extern void* D_801ECB98;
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

void func_801B2354(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B2354(targetMask, callbackArg); }

void* func_801B0020(
    ModelRenderDesc* desc, u_long** ot, s32 otLen, void* prim, ReitoSlot* particles, MATRIX* view, MATRIX* local) {
    SVECTOR* offsets = (SVECTOR*)particles;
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
            local->t[0] = points[4].vx + offsets->vx;
            local->t[1] = points[4].vy + offsets->vy;
            local->t[2] = points[4].vz + offsets->vz;
            offsets++;
            gte_SetRotMatrix(view);
            gte_ldclmv(&local->m[0][0]);
            gte_rtir();
            gte_stclmv(&matrix->m[0][0]);
            gte_ldclmv(&local->m[0][1]);
            gte_rtir();
            gte_stclmv(&matrix->m[0][1]);
            gte_ldclmv(&local->m[0][2]);
            gte_rtir();
            gte_stclmv(&matrix->m[0][2]);
            gte_SetTransMatrix(view);
            gte_ldlv0(local->t);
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
            local->t[0] = points[4].vx + offsets->vx;
            local->t[1] = points[4].vy + offsets->vy;
            local->t[2] = points[4].vz + offsets->vz;
            offsets++;
            gte_SetRotMatrix(view);
            gte_ldclmv(&local->m[0][0]);
            gte_rtir();
            gte_stclmv(&matrix->m[0][0]);
            gte_ldclmv(&local->m[0][1]);
            gte_rtir();
            gte_stclmv(&matrix->m[0][1]);
            gte_ldclmv(&local->m[0][2]);
            gte_rtir();
            gte_stclmv(&matrix->m[0][2]);
            gte_SetTransMatrix(view);
            gte_ldlv0(local->t);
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

void func_801B1158(void) {
    ReitoSlot* entry;
    s16 i;
    s16 j;
    s16 best;
    u8* base;
    ModelTexTri* table;
    s16 bestIdx;

    for (i = 0; i < 0x50; i++) {
        D_801ECC9C[i] = 0;
        entry = &D_801ECD9C[i];
        entry->unk04 = 0;
        entry->unk02 = 0;
        D_801ECD9C[i].unk00 = 0;
    }
    base = D_801D3FE4;
    table = (ModelTexTri*)(D_801D3FE0 + base);
    table = (ModelTexTri*)((u8*)table + 4);
    for (i = 0; i < 0x50; i++) {
        best = -0x8000;
        for (j = 0; j < 0x50; j++) {
            if (D_801ECC9C[j] == 0) {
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
        D_801ECB9C[i] = bestIdx;
        D_801ECC9C[bestIdx] = 1;
    }
    i = 0;
    do {
        D_801ECC9C[i] = 0;
        i++;
    } while (i < 0x50);
}

static void func_801B12E4(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801ECB98 = D_801D4B98[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B1350(void) {
    MATRIX matrix;
    Hari1000Data* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D4ADC, &matrix);
    MulMatrix0(&D_801ED19C, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801D4AE4);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D4AD8[0] = effect->AnimationFrame % D_801D4A6C;
    desc = (SpriteRenderDesc*)((u8*)D_801D4AD8 - 8);
    D_801ECB98 = func_800D4D90(desc, g_cDb->unk70, 12, D_801ECB98);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

extern s32 D_801D49A4;
extern u16 D_801D4AFC[];

void func_801B149C(void) {
    Hari1000Data* effect;
    SVECTOR pos;
    SpriteRenderDesc* desc;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    pos.vx = effect->Pos.vx + ((rcos(effect->unk18) * effect->Rotation) >> 12);
    pos.vz = effect->Pos.vz + ((rsin(effect->unk18) * effect->Rotation) >> 12);
    pos.vy = effect->Pos.vy;
    BattleSetBillboardMatrix(&pos, 0x2000, 0);
    D_801D4AFC[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D4AFC - 8);
    D_801ECB98 = func_800D4D90(desc, g_cDb->unk70, 12, D_801ECB98);
    if (D_80062D98 == 0) {
        effect->Pos.vy -= 0x32;
        effect->unk18 += 0x100;
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == D_801D49A4) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B15CC(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1000, 0);
    D_801D4B08[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D4B08 - 8);
    D_801ECB98 = func_800D4D90(desc, g_cDb->unk70, 12, D_801ECB98);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D481C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1684(void) {
    MATRIX matrix;
    MATRIX rotation;
    Hari1000Data* effect;
    ReitoFragment* fragments;

    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D4B10, &matrix);
    ScaleMatrix(&matrix, &D_801D4B18);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetFarColor(0, 0, 0);
    if (effect->AnimationFrame < 30) {
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        D_801D4B28.model = D_801D4B38[effect->AnimationFrame < 16 ? effect->AnimationFrame >> 1 : 7];
        D_801ECB98 = func_800D29D4(&D_801D4B28, (u_long**)g_cDb->unk70, 12, D_801ECB98);
    } else {
        RotMatrixYXZ(&D_801D4B10, &rotation);
        D_801ECB98 = func_801B0020(&D_801D4B28, (u_long**)g_cDb->unk70, 12, D_801ECB98, D_801ECD9C, &matrix, &rotation);
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 30) {
            if (D_801D4B0C != 80) {
                for (i = 0; i < 4; i++) {
                    D_801ECC9C[D_801ECB9C[D_801D4B0C]] = 1;
                    D_801D4B0C++;
                }
            }
            fragments = (ReitoFragment*)(D_801D3FE4 + 4);
            fragments = (ReitoFragment*)((u8*)fragments + D_801D3FE0);
            for (i = 0; i < 80; i++) {
                if (D_801ECC9C[i] == 1) {
                    D_801ECD9C[i].unk02 += 20;
                    if (fragments[i].brightness != 0) {
                        fragments[i].brightness -= 16;
                    }
                }
            }
        }
        if (++effect->AnimationFrame == 60) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1968(void) {
    MATRIX matrix;
    char unused[0x20]; // The original frame reserves an unused matrix.
    SVECTOR rotation;
    VECTOR scale;
    Hari1000Data* spark;
    Hari1000Data* effect;
    s16 nextFrame;
    s16 i;
    s32 sizeXZ;
    s32 randomValue;
    s32 secondSize;
    void* buffer;

    rotation.vz = 0;
    rotation.vx = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vy = (u16)effect->AnimationFrame << 8;
    RotMatrixYXZ(&rotation, &matrix);
    scale.vy = 0x3000;
    sizeXZ = (s32)((rsin(effect->AnimationFrame << 7) << 0xE) + 0x2000) >> 0xC;
    scale.vz = sizeXZ;
    scale.vx = sizeXZ;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    buffer = func_800D29D4(&D_801D4B5C, g_cDb->unk70, 0xC, D_801ECB98);
    rotation.vz = 0;
    rotation.vx = 0;
    D_801ECB98 = buffer;
    rotation.vy = -(u16)effect->AnimationFrame << 8;
    RotMatrixYXZ(&rotation, &matrix);
    secondSize = (s32)((rsin(effect->AnimationFrame << 7) * 0x3000) + 0x2000) >> 0xC;
    scale.vz = secondSize;
    scale.vx = secondSize;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801ECB98 = func_800D29D4(&D_801D4B5C, g_cDb->unk70, 0xC, D_801ECB98);
    i = 0;
    if (D_80062D98 == 0) {
        effect->Pos.vy = effect->Pos.vy + 0xBE;
        for (; i < 3; i++) {
            spark = &g_BattleEffectSlots[BattleEffectRegister(func_801B149C)];
            spark->Pos.vx = effect->Pos.vx;
            spark->Pos.vz = effect->Pos.vz;
            spark->Pos.vy = effect->Pos.vy;
            randomValue = rand();
            spark->unk18 = randomValue % 0x1000;
            spark->Rotation = (s16)((s32)((rsin(effect->AnimationFrame << 7) * 0x320) + 0x190) >> 0xC);
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B1C2C(void) {
    MATRIX matrix;
    char unused[0x20];
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801D4B8C, &matrix);
    MulMatrix0(&D_801ED19C, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801D4B6C);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    D_801ECB98 = func_800D29D4(&D_801D4B7C, (u32**)g_cDb->unk70, 0xC, D_801ECB98);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        if (++effect->AnimationFrame == 7) {
            effect->StartFrame = -1;
        }
    }
}

#ifndef PLATFORM_PSYZ // PSY-Z declares it in libgte.h
s32 RotTransSV(SVECTOR* source, SVECTOR* dest, s32* flag);
#endif

void func_801B1D74(void) {
    SVECTOR unusedAngles;
    SVECTOR offset;
    SVECTOR velocity;
    SVECTOR initialOffset;
    MATRIX unusedMatrix;
    s32 flag;
    JinraiData* effect;
    Hari1000Data* spawned;
    s16 i;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            initialOffset.vx = 0;
            initialOffset.vy = 0;
            initialOffset.vz = 200;
            D_801ED19C.t[0] = effect->SourcePos.vx;
            D_801ED19C.t[1] = effect->SourcePos.vy;
            D_801ED19C.t[2] = effect->SourcePos.vz;
            SetRotMatrix(&D_801ED19C);
            SetTransMatrix(&D_801ED19C);
            RotTransSV(&initialOffset, &effect->SourcePos, &flag);
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B1350)];
            spawned->Pos.vx = effect->SourcePos.vx;
            spawned->Pos.vy = effect->SourcePos.vy;
            spawned->Pos.vz = effect->SourcePos.vz;
        }
        if (effect->AnimationFrame < 15) {
            D_801ED19C.t[0] = effect->SourcePos.vx;
            D_801ED19C.t[1] = effect->SourcePos.vy;
            D_801ED19C.t[2] = effect->SourcePos.vz;
            SetRotMatrix(&D_801ED19C);
            SetTransMatrix(&D_801ED19C);
            velocity.vx = (effect->Pos.vx - effect->SourcePos.vx) / 8;
            velocity.vy = (effect->Pos.vy - effect->SourcePos.vy) / 8;
            velocity.vz = (effect->Pos.vz - effect->SourcePos.vz) / 8;
            for (i = 0; i < 3; i++) {
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B1C2C)];
                offset.vx = (u32)(rcos((effect->AnimationFrame << 9) + i * 1365) * 5) >> 8;
                offset.vy = (u32)(rsin((effect->AnimationFrame << 9) + i * 1365) * 5) >> 8;
                offset.vz = rand() % 100 - 50;
                RotTransSV(&offset, &spawned->Pos, &flag);
                spawned->Velocity.vx = velocity.vx;
                spawned->Velocity.vy = velocity.vy;
                spawned->Velocity.vz = velocity.vz;
            }
        }
        if ((u32)((u16)effect->AnimationFrame - 9) < 9) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B15CC)];
            spawned->Pos.vx = effect->Pos.vx + rand() % 800 - 400;
            spawned->Pos.vy = effect->Pos.vy + rand() % 800 - 400;
            spawned->Pos.vz = effect->Pos.vz + rand() % 800 - 400;
        }
        if (effect->AnimationFrame == 13) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B1684)];
            spawned->Pos.vx = effect->Pos.vx;
            spawned->Pos.vy = effect->Pos.vy;
            spawned->Pos.vz = effect->Pos.vz;
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B1968)];
            spawned->Pos.vx = effect->Pos.vx;
            spawned->Pos.vy = effect->Pos.vy - 1400;
            spawned->Pos.vz = effect->Pos.vz;
            func_800BBA84(0x187, effect->TargetIndex, 0);
        }
        if (effect->AnimationFrame == 65) {
            func_800D5774(effect->TargetIndex);
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 70) {
            BattleFixedPointRampUpdateInit(0, 10);
            effect->StartFrame = -1;
        }
    }
}

static void func_801B221C(s32 target, s32 source) {
    SVECTOR direction;
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1D74)];
    BattleGetPartPosition(source, g_BattleModels[source].boneIndices[6], &effect->Pos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Velocity);
    effect->FrameIndex = target;
    direction.vx = (effect->Velocity.vx - effect->Pos.vx) / 8;
    direction.vy = (effect->Velocity.vy - effect->Pos.vy) / 8;
    direction.vz = (effect->Velocity.vz - effect->Pos.vz) / 8;
    BattleMatrixFromDirection(&direction, &D_801ED19C);
}

void func_801B1158(void);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B2400[];

void func_801B2354(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B12E4);
    BattleSetLoadTimToVram(D_801B2400, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B221C);
    func_800BBA84(0x65, callbackArg, 0);
    func_801B1158();
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    D_800F5B72 = 0x40;
    BattleFixedPointRampUpdateInit(0xB00, 0xA);
}
