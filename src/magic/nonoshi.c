//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"
#include <psxsdk/inline_c.h>

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Angle;
    /* 0x16 */ s16 Variant;
    /* 0x18 */ s16 Radius;
    /* 0x1A */ s16 Scale;
    /* 0x1C */ s16 Pitch;
    /* 0x1E */ s16 unk1E;
} NonoshiOrbitData;

s32 BattleDetachedRegister(void (*callback)(void));
extern u8 D_800FA6D4;
extern ModelRenderDesc D_801C5BF4;
extern s32* D_801C5C04[6];
extern s16 D_801C5B98;

// Vertex indices are byte offsets into the model's SVECTOR block.
typedef struct {
    /* 0x00 */ s16 vertex[3];
    /* 0x06 */ u8 brightness;
    /* 0x07 */ u8 attr;
    /* 0x08 */ u32 uv0Clut;
    /* 0x0C */ u16 uv1;
    /* 0x0E */ u16 uv2;
} ModelTexTri; // size:0x10

typedef struct {
    /* 0x00 */ s16 vertex[4];
    /* 0x08 */ u32 uv0Clut;
    /* 0x0C */ u16 uv1;
    /* 0x0E */ u16 uv2;
    /* 0x10 */ u16 uv3;
    /* 0x12 */ u8 brightness;
    /* 0x13 */ u8 attr;
} ModelTexQuad; // size:0x14

typedef struct {
    /* 0x00 */ s16 vertex[3];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u32 color[3];
} ModelColorTri; // size:0x14

typedef struct {
    /* 0x00 */ s16 vertex[4];
    /* 0x08 */ u32 color[4];
} ModelColorQuad; // size:0x18

extern SVECTOR D_801C5C1C[0x80];
extern SVECTOR D_801C601C[0x80];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData; // size:0x20
void func_801B1EE0(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern s32 D_801C5938;
extern s32 D_801C5870;
extern u16 D_801C5BB0[2];
extern u16 D_801C5BA4[2];
extern void* D_80163C74;
extern JinraiData g_BattleDetachedSlots[];
extern s16 g_BattleDetachedCursor;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 unk4;        // inferred
    /* 0x06 */ s16 unk6;        // inferred
    /* 0x08 */ s16 unk8;        // inferred
    /* 0x0A */ char padA[0x16]; // maybe part of unk8[0xC]?
} ScopeData;                    // size = 0x20
extern u8 D_801C641C[2][0xC000];
extern void* D_801DE41C;
extern ScopeData g_BattleEffectSlots[];

void func_801B2400(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B2400(targetMask, callbackArg); }

// Restored: target needs a flexible-pointer OTZ store absent from inline_c.h.
// swc2 $7 at 801B0934; no C body compiled.
void* func_801B0020(
    ModelRenderDesc* desc, u_long** ot, s32 otLen, void* prim, SVECTOR* offsets, MATRIX* view, MATRIX* local) {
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

static void func_801B1158(s16 targetMask, SVECTOR* center) {
    VECTOR sum;
    SVECTOR pos;
    s16 i;
    s16 count;

    count = 0;
    sum.vx = sum.vy = sum.vz = 0;
    for (i = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &pos);
            count++;
            sum.vx += pos.vx;
            sum.vy += pos.vy;
            sum.vz += pos.vz;
        }
    }
    center->vx = sum.vx / count;
    center->vy = sum.vy / count;
    center->vz = sum.vz / count;
}

static void func_801B1304(s32 base, s16 range, SVECTOR* out) {
    SVECTOR offset;
    SVECTOR rot;
    MATRIX matrix;

    offset.vx = offset.vz = 0;
    offset.vy = base + ((rand() % range) * 2 - range);
    rot.vy = 0;
    rot.vx = rand() % 800 - 400;
    rot.vz = rand() % 800 - 400;
    RotMatrix(&rot, &matrix);
    ApplyMatrixSV(&matrix, &offset, out);
}

static void func_801B1434(SVECTOR* pos, SVECTOR* rot, s16 scale, s32 depthBias) {
    MATRIX matrix;
    MATRIX rotation;
    VECTOR normal;
    s32 flag;
    s16 i;

    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(pos, (VECTOR*)matrix.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)matrix.t, &normal);
        matrix.t[0] = ((depthBias * normal.vx) >> 12) + matrix.t[0];
        matrix.t[1] = ((depthBias * normal.vy) >> 12) + matrix.t[1];
        matrix.t[2] = ((depthBias * normal.vz) >> 12) + matrix.t[2];
    }
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = scale;
    RotMatrixYXZ(rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
}

static void func_801B1594(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801DE41C = D_801C641C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B1600(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1000, 0);
    D_801C5BA4[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801C5BA4 - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801C5938) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B16BC(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1800, 0);
    D_801C5BB0[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801C5BB0 - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->SourcePos.vy -= 20;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801C5870) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1784(void) {
    SVECTOR* vec;
    s16 i;

    i = 0;
    do {
        vec = &D_801C5C1C[i];
        vec->vz = 0;
        vec->vy = 0;
        D_801C5C1C[i].vx = 0;
        func_801B1304(-0x96, 0x32, &D_801C601C[i]);
        i++;
    } while (i < 0x80);
}

static void func_801B1818(void) {
    s16 i;

    for (i = 0; i < 128; i++) {
        D_801C5C1C[i].vx += D_801C601C[i].vx;
        D_801C5C1C[i].vy += D_801C601C[i].vy;
        D_801C5C1C[i].vz += D_801C601C[i].vz;
        D_801C601C[i].vy += 20;
        if (D_801C5C1C[i].vy > 0) {
            D_801C5C1C[i].vy = 0;
            D_801C601C[i].vy = -D_801C601C[i].vy;
        }
    }
}

extern s16 D_801C5BBE;
extern SVECTOR D_801C5BC4;

void func_801B1954(void) {
    VECTOR scale;
    MATRIX worldMatrix;
    MATRIX viewMatrix;
    ScopeData* effect;
    s16* slot;
    s16 nextFrame;
    s32 scaleStep;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801C5BC4, &worldMatrix);
    scaleStep = effect->AnimationFrame * 0x640;
    scale.vz = scaleStep;
    scale.vy = scaleStep;
    scale.vx = scaleStep;
    ScaleMatrix(&worldMatrix, &scale);
    worldMatrix.t[0] = effect->unk4;
    worldMatrix.t[1] = effect->unk6;
    worldMatrix.t[2] = effect->unk8;
    CompMatrix(&g_BattleWorldView.m, &worldMatrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    SetFarColor(0, 0, 0);
    slot = &D_801C5BBE;
    *slot = 0x80 - (effect->AnimationFrame * 6);
    D_801DE41C = func_800D29D4((ModelRenderDesc*)((u8*)slot - 0xA), (u_long**)g_cDb->unk70, 0xC, D_801DE41C);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void* func_801B0020(
    ModelRenderDesc* desc, u_long** ot, s32 otLen, void* prim, SVECTOR* offsets, MATRIX* view, MATRIX* local);
extern s16 D_801C5BD6;
extern VECTOR D_801C5BDC;
extern SVECTOR D_801C5BEC;

void func_801B1AA8(void) {
    MATRIX viewMatrix;
    MATRIX worldMatrix;
    MATRIX rotation;
    SVECTOR rot;
    ScopeData* effect;
    s16* slot;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801C5BEC, &worldMatrix);
    ScaleMatrix(&worldMatrix, &D_801C5BDC);
    worldMatrix.t[0] = effect->unk4;
    worldMatrix.t[1] = effect->unk6;
    worldMatrix.t[2] = effect->unk8;
    CompMatrix(&g_BattleWorldView.m, &worldMatrix, &viewMatrix);
    SetFarColor(0, 0, 0);
    rot.vx = (u16)effect->AnimationFrame << 9;
    rot.vz = 0;
    rot.vy = 0;
    RotMatrixYXZ(&rot, &rotation);
    slot = &D_801C5BD6;
    *slot = effect->AnimationFrame * 0xC8;
    D_801DE41C = func_801B0020(
        (ModelRenderDesc*)((u8*)slot - 0xA), g_cDb->unk70, 0xC, D_801DE41C, D_801C5C1C, &viewMatrix, &rotation);
    if (D_80062D98 == 0) {
        func_801B1818();
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1C0C(void) {
    MATRIX view;
    VECTOR scale;
    SVECTOR offset;
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX unused; // The original stack frame reserves another matrix.
    NonoshiOrbitData* effect;
    NonoshiOrbitData* child;

    effect = (NonoshiOrbitData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    offset.vx = (rsin(effect->Angle) * effect->Radius) >> 12;
    offset.vz = (rcos(effect->Angle) * effect->Radius) >> 12;
    rotation.vx = effect->Pitch;
    rotation.vy = effect->Angle;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx + offset.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz + offset.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetFarColor(0, 0, 0);
    D_801C5BF4.model = D_801C5C04[effect->Variant];
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    D_801DE41C = func_800D29D4(&D_801C5BF4, g_cDb->unk70, 12, D_801DE41C);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 20) {
            effect->Pos.vx += effect->Velocity.vx;
            effect->Pos.vy += effect->Velocity.vy;
            effect->Pos.vz += effect->Velocity.vz;
            effect->Scale += 0xC0;
            effect->Radius = (u32)(rsin(effect->AnimationFrame * 60) * 125) >> 9;
            effect->Pitch += 0xBE;
        }
        if ((u32)((u16)effect->AnimationFrame - 20) < 21) {
            effect->Radius -= 30;
        }
        if (effect->AnimationFrame == 40 && effect->Variant == 4) {
            child = (NonoshiOrbitData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1AA8)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            D_801C5B98 = 1;
            child->Pos.vy += 200;
        }
        if (D_801C5B98 == 1) {
            effect->StartFrame = -1;
        }
        effect->Angle += 0x100;
        effect->AnimationFrame++;
    }
}

void func_801B1EE0(void) {
    Hari1000TargetData* effect;
    NonoshiOrbitData* spawned;
    SVECTOR unused; // The original stack frame reserves eight extra bytes.
    s16 i;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 15 && (s16)(effect->AnimationFrame % 3) == 0) {
            spawned = (NonoshiOrbitData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1C0C)];
            spawned->Pos.vx = effect->SourcePos.vx;
            spawned->Pos.vy = effect->SourcePos.vy;
            spawned->Pos.vz = effect->SourcePos.vz;
            spawned->Velocity.vx = (effect->Pos.vx - effect->SourcePos.vx) / 20;
            spawned->Velocity.vy = (effect->Pos.vy - effect->SourcePos.vy) / 20;
            spawned->Velocity.vz = (effect->Pos.vz - effect->SourcePos.vz) / 20;
            spawned->Angle = 0;
            spawned->Radius = 0;
            spawned->Pitch = 0;
            spawned->Scale = 1024;
            spawned->Variant = effect->AnimationFrame / 3;
            spawned = (NonoshiOrbitData*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B16BC)];
            spawned->Pos.vx = effect->SourcePos.vx + rand() % 400 - 200;
            spawned->Pos.vy = effect->SourcePos.vy + rand() % 400 - 200;
            spawned->Pos.vz = effect->SourcePos.vz + rand() % 400 - 200;
        }
        if (effect->AnimationFrame == 50) {
            spawned = (NonoshiOrbitData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1954)];
            spawned->Pos.vx = effect->Pos.vx;
            spawned->Pos.vy = effect->Pos.vy;
            spawned->Pos.vz = effect->Pos.vz;
            if (effect->AnimationFrame == 50) {
                func_800D5774(effect->TargetIndex);
            }
        }
        if (effect->AnimationFrame > 40 && effect->AnimationFrame < 48) {
            for (i = 0; i < 2; i++) {
                spawned = (NonoshiOrbitData*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B1600)];
                BattleGetPartPosition(effect->TargetIndex, g_BattleModels[D_800FA6D4].boneIndices[0], &spawned->Pos);
                spawned->Pos.vx = (s16)(spawned->Pos.vx - 500) + rand() % 1000;
                spawned->Pos.vy = (s16)(spawned->Pos.vy - 500) + rand() % 1000;
                spawned->Pos.vz = (s16)(spawned->Pos.vz - 500) + rand() % 1000;
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 80) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B2340(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1EE0)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
extern u32 D_801B2484;

void func_801B2400(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B1594);
    BattleSetLoadTimToVram(&D_801B2484, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B2340);
    func_800BBA84(0x121, callbackArg, 0x40);
    func_801B1784();
}
