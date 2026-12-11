//! PSYQ=3.5 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

#include "magic.h"
#include "magic_private.h"
#include <psxsdk/inline_o.h>

typedef struct {
    s32 ByteSize;
    SVECTOR Vertices[1];
} AlexVertexBlock;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 Amplitude;
    /* 0x06 */ s16 AttackFrames;
    /* 0x08 */ s16 HoldFrames;
    /* 0x0A */ s16 DecayFrames;
    /* 0x0C */ char pad0C[0x14];
} KnightsData;

typedef struct {
    /* 0x00 */ s16 x1, y1;
    /* 0x04 */ u8 u1, v1;
    /* 0x06 */ u16 tpage;
    /* 0x08 */ s16 x2, y2;
    /* 0x0C */ u8 u2, v2;
    /* 0x0E */ u16 pad2;
    /* 0x10 */ s16 x3, y3;
    /* 0x14 */ u8 u3, v3;
    /* 0x16 */ u16 pad3;
} KnightsQuadTail; // POLY_FT4 from x1 onward

extern RECT D_801CC800;
extern DR_ENV D_801CC88C;
extern KnightsQuadTail D_801CC728;
extern DVECTOR D_801CC714;
extern ModelRenderDesc D_801CC6F8;
extern DR_AREA D_801CC8CC;
extern DR_OFFSET D_801CC8D8;
extern DVECTOR D_801CC8E4;
extern DB g_db[2];
extern s32* D_8016209C;

void func_801B330C(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ union {
        SVECTOR velocity; // dust, smoke
        struct {
            /* 0x0C */ s16 unk0C;
            /* 0x0E */ s16 Angle;
        } stars;
        struct {
            /* 0x0C */ s16* Script;
            /* 0x10 */ MATRIX* SceneMatrix;
        } camera;
    } u;
    /* 0x14 */ s16 Scale; // the camera effect keeps the caster index here
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
} Choco0Data; // size:0x20

extern u8 D_801CC54C[];
extern u16 D_801CC7BC;
extern void* D_80163C74;
void func_801B34BC(SVECTOR* pos, s16 frame, s16 scale);

extern Choco0Data g_BattleEffectSlots[];
extern s32 D_801CC808;
extern s32 D_801CC80C;
extern SVECTOR D_801CC810;
extern VECTOR D_801CC818;
extern SVECTOR D_801CC948[];
extern AlexVertexBlock D_801C497C;
extern SVECTOR* D_801CC83C[];
extern ModelRenderDesc D_801CC828;
extern SVECTOR D_801CC858;
extern VECTOR D_801CC860;
void* func_801B0B40(ModelRenderDesc* desc, u_long** ot, s32 otLen, void* prim);
void func_801B3524(void);

extern s32 D_801CC874;
extern s32 D_801CC878;
extern s32 D_801CC87C;
extern s32 D_801CC880;

void func_801B2228(void);

extern s16 D_801CD410[2];
extern MATRIX D_801CC794;
extern MATRIX D_801CD3F0;
extern MATRIX D_801CC6D0;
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

void func_801B4770(s32 targetMask, s32 callbackArg);
void func_801B4804(void);

static void func_801B0040(s32 targetMask, s32 callbackArg) { func_801B4770(targetMask, callbackArg); }

static void func_801B0060(void) { func_801B4804(); }

void* func_801B0080(ModelRenderDesc* desc, u_long* ot, s32 otLen, void* prim) {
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
    u32 color;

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
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz > 0) {
                    gte_avsz3();
                    ((POLY_FT3*)prim)->tag = 0x07000000;
                    PSYZ_TAG_WORD(prim, 0x07000000);
                    gte_stotz(&depth);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    gte_stsxy3(&((POLY_FT3*)prim)->x0, &((POLY_FT3*)prim)->x1, &((POLY_FT3*)prim)->x2);
                    *(u32*)&poly->u0 = ((ModelTexTri*)entry)->uv0Clut;
                    *(u16*)&poly->u1 = ((ModelTexTri*)entry)->uv1;
                    *(u16*)&poly->u2 = ((ModelTexTri*)entry)->uv2;
                    poly->tpage = tpage;
                    if (desc->flags & MODEL_DEPTH_CUE) {
                        s32 brightness = ((ModelTexTri*)entry)->brightness;

                        color = brightness | (0x24000000 | brightness << 16 | brightness << 8);
                        if (desc->color != 0) {
                            gte_ldrgb(&color);
                            gte_lddp((u16)desc->color);
                            gte_dpcs();
                            gte_strgb(&((POLY_FT3*)prim)->r0);
                            poly->code = 0x24;
                        } else {
                            *(u32*)&poly->r0 = color;
                        }
                    } else {
                        // color is not set on this path: retail reads its last value.
                        *(u32*)&poly->r0 = 0x24000000 | color << 16 | color << 8 | color;
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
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
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz >= 0) {
                    gte_stsxy3(&((POLY_FT4*)prim)->x0, &((POLY_FT4*)prim)->x1, &((POLY_FT4*)prim)->x2);
                    gte_ldv0((SVECTOR*)(vertices + ((ModelTexQuad*)entry)->vertex[3]));
                    gte_rtps();
                    gte_stsxy(&((POLY_FT4*)prim)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_FT4*)prim)->tag = 0x09000000;
                    PSYZ_TAG_WORD(prim, 0x09000000);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    *(u32*)&poly->u0 = ((ModelTexQuad*)entry)->uv0Clut;
                    *(u16*)&poly->u1 = ((ModelTexQuad*)entry)->uv1;
                    *(u16*)&poly->u2 = ((ModelTexQuad*)entry)->uv2;
                    *(u16*)&poly->u3 = ((ModelTexQuad*)entry)->uv3;
                    poly->tpage = tpage;
                    if (desc->flags & MODEL_DEPTH_CUE) {
                        s32 brightness = ((ModelTexQuad*)entry)->brightness;

                        color = 0x2C000000 | brightness << 16 | brightness << 8 | brightness;
                        if (desc->color != 0) {
                            gte_ldrgb(&color);
                            gte_lddp((u16)desc->color);
                            gte_dpcs();
                            gte_strgb(&((POLY_FT4*)prim)->r0);
                            poly->code = 0x2C;
                        } else {
                            *(u32*)&poly->r0 = color;
                        }
                    } else {
                        color = (u8)desc->color;
                        *(u32*)&poly->r0 = 0x2C000000 | color << 16 | color << 8 | color;
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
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
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz >= 0) {
                    gte_avsz3();
                    ((POLY_G3*)prim)->tag = 0x06000000;
                    PSYZ_TAG_WORD(prim, 0x06000000);
                    gte_stotz(&depth);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    gte_stsxy3(&((POLY_G3*)prim)->x0, &((POLY_G3*)prim)->x1, &((POLY_G3*)prim)->x2);
                    if (desc->color != 0) {
                        gte_ldrgb3(&((ModelColorTri*)entry)->color[0], &((ModelColorTri*)entry)->color[1],
                                   &((ModelColorTri*)entry)->color[2]);
                        gte_lddp((u16)desc->color);
                        gte_dpct();
                        gte_strgb3(&((POLY_G3*)prim)->r0, &((POLY_G3*)prim)->r1, &((POLY_G3*)prim)->r2);
                    } else {
                        *(u32*)&poly->r0 = ((ModelColorTri*)entry)->color[0];
                        *(u32*)&poly->r1 = ((ModelColorTri*)entry)->color[1];
                        *(u32*)&poly->r2 = ((ModelColorTri*)entry)->color[2];
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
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
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz >= 0) {
                    gte_stsxy3(&((POLY_G4*)prim)->x0, &((POLY_G4*)prim)->x1, &((POLY_G4*)prim)->x2);
                    gte_ldv0((SVECTOR*)(vertices + ((ModelColorQuad*)entry)->vertex[3]));
                    gte_rtps();
                    gte_stsxy(&((POLY_G4*)prim)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_G4*)prim)->tag = 0x08000000;
                    PSYZ_TAG_WORD(prim, 0x08000000);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    if (desc->color != 0) {
                        gte_ldrgb3(&((ModelColorQuad*)entry)->color[0], &((ModelColorQuad*)entry)->color[1],
                                   &((ModelColorQuad*)entry)->color[2]);
                        gte_lddp((u16)desc->color);
                        gte_dpct();
                        gte_strgb3(&((POLY_G4*)prim)->r0, &((POLY_G4*)prim)->r1, &((POLY_G4*)prim)->r2);
                        gte_ldrgb(&((ModelColorQuad*)entry)->color[3]);
                        gte_lddp((u16)desc->color);
                        gte_dpcs();
                        gte_strgb(&((POLY_G4*)prim)->r3);
                    } else {
                        *(u32*)&poly->r0 = ((ModelColorQuad*)entry)->color[0];
                        *(u32*)&poly->r1 = ((ModelColorQuad*)entry)->color[1];
                        *(u32*)&poly->r2 = ((ModelColorQuad*)entry)->color[2];
                        *(u32*)&poly->r3 = ((ModelColorQuad*)entry)->color[3];
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_G4);
                }
            }
            entry += sizeof(ModelColorQuad);
        }
    }
    return prim;
}

void* func_801B0B40(ModelRenderDesc* desc, u_long** ot, s32 otLen, void* prim) {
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
    u32 color;
    s32 noCull;
    s32 semiTrans;
    s32 semiBit;

    // Set-once named constant locals: reload puts the
    // three values back as immediates in the last two loops, and their stores
    // lengthen otLen's live range so the triangle loop's shift gets s8.
    noCull = MODEL_NO_CULL;
    semiTrans = MODEL_SEMI_TRANS;
    semiBit = 2;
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
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz > 0) {
                    gte_avsz3();
                    ((POLY_FT3*)prim)->tag = 0x07000000;
                    PSYZ_TAG_WORD(prim, 0x07000000);
                    gte_stotz(&depth);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    gte_stsxy3(&((POLY_FT3*)prim)->x0, &((POLY_FT3*)prim)->x1, &((POLY_FT3*)prim)->x2);
                    *(u32*)&poly->u0 = ((ModelTexTri*)entry)->uv0Clut;
                    *(u16*)&poly->u1 = ((ModelTexTri*)entry)->uv1;
                    *(u16*)&poly->u2 = ((ModelTexTri*)entry)->uv2;
                    poly->tpage = tpage;
                    poly->v0 = 0xFE - poly->v0;
                    poly->v1 = 0xFE - poly->v1;
                    poly->v2 = 0xFE - poly->v2;
                    if (desc->flags & MODEL_DEPTH_CUE) {
                        s32 brightness = ((ModelTexTri*)entry)->brightness;

                        color = brightness | (0x24000000 | brightness << 16 | brightness << 8);
                        if (desc->color != 0) {
                            gte_ldrgb(&color);
                            gte_lddp((u16)desc->color);
                            gte_dpcs();
                            gte_strgb(&((POLY_FT3*)prim)->r0);
                            poly->code = 0x24;
                        } else {
                            *(u32*)&poly->r0 = color;
                        }
                    } else {
                        // color is not set on this path: retail reads its last value.
                        *(u32*)&poly->r0 = 0x24000000 | color << 16 | color << 8 | color;
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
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
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz >= 0) {
                    gte_stsxy3(&((POLY_FT4*)prim)->x0, &((POLY_FT4*)prim)->x1, &((POLY_FT4*)prim)->x2);
                    gte_ldv0((SVECTOR*)(vertices + ((ModelTexQuad*)entry)->vertex[3]));
                    gte_rtps();
                    gte_stsxy(&((POLY_FT4*)prim)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_FT4*)prim)->tag = 0x09000000;
                    PSYZ_TAG_WORD(prim, 0x09000000);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    *(u32*)&poly->u0 = ((ModelTexQuad*)entry)->uv0Clut;
                    *(u16*)&poly->u1 = ((ModelTexQuad*)entry)->uv1;
                    *(u16*)&poly->u2 = ((ModelTexQuad*)entry)->uv2;
                    *(u16*)&poly->u3 = ((ModelTexQuad*)entry)->uv3;
                    poly->tpage = tpage;
                    poly->v0 = 0xFE - poly->v0;
                    poly->v1 = 0xFE - poly->v1;
                    poly->v2 = 0xFE - poly->v2;
                    poly->v3 = 0xFE - poly->v3;
                    if (desc->flags & MODEL_DEPTH_CUE) {
                        s32 brightness = ((ModelTexQuad*)entry)->brightness;

                        color = 0x2C000000 | brightness << 16 | brightness << 8 | brightness;
                        if (desc->color != 0) {
                            gte_ldrgb(&color);
                            gte_lddp((u16)desc->color);
                            gte_dpcs();
                            gte_strgb(&((POLY_FT4*)prim)->r0);
                            poly->code = 0x2C;
                        } else {
                            *(u32*)&poly->r0 = color;
                        }
                    } else {
                        color = (u8)desc->color;
                        *(u32*)&poly->r0 = 0x2C000000 | color << 16 | color << 8 | color;
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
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
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & noCull) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz >= 0) {
                    gte_avsz3();
                    ((POLY_G3*)prim)->tag = 0x06000000;
                    PSYZ_TAG_WORD(prim, 0x06000000);
                    gte_stotz(&depth);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    gte_stsxy3(&((POLY_G3*)prim)->x0, &((POLY_G3*)prim)->x1, &((POLY_G3*)prim)->x2);
                    if (desc->color != 0) {
                        gte_ldrgb3(&((ModelColorTri*)entry)->color[0], &((ModelColorTri*)entry)->color[1],
                                   &((ModelColorTri*)entry)->color[2]);
                        gte_lddp((u16)desc->color);
                        gte_dpct();
                        gte_strgb3(&((POLY_G3*)prim)->r0, &((POLY_G3*)prim)->r1, &((POLY_G3*)prim)->r2);
                    } else {
                        *(u32*)&poly->r0 = ((ModelColorTri*)entry)->color[0];
                        *(u32*)&poly->r1 = ((ModelColorTri*)entry)->color[1];
                        *(u32*)&poly->r2 = ((ModelColorTri*)entry)->color[2];
                    }
                    if (desc->flags & semiTrans) {
                        poly->code |= semiBit;
                    }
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
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & noCull) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz >= 0) {
                    gte_stsxy3(&((POLY_G4*)prim)->x0, &((POLY_G4*)prim)->x1, &((POLY_G4*)prim)->x2);
                    gte_ldv0((SVECTOR*)(vertices + ((ModelColorQuad*)entry)->vertex[3]));
                    gte_rtps();
                    gte_stsxy(&((POLY_G4*)prim)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_G4*)prim)->tag = 0x08000000;
                    PSYZ_TAG_WORD(prim, 0x08000000);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    if (desc->color != 0) {
                        gte_ldrgb3(&((ModelColorQuad*)entry)->color[0], &((ModelColorQuad*)entry)->color[1],
                                   &((ModelColorQuad*)entry)->color[2]);
                        gte_lddp((u16)desc->color);
                        gte_dpct();
                        gte_strgb3(&((POLY_G4*)prim)->r0, &((POLY_G4*)prim)->r1, &((POLY_G4*)prim)->r2);
                        gte_ldrgb(&((ModelColorQuad*)entry)->color[3]);
                        gte_lddp((u16)desc->color);
                        gte_dpcs();
                        gte_strgb(&((POLY_G4*)prim)->r3);
                    } else {
                        *(u32*)&poly->r0 = ((ModelColorQuad*)entry)->color[0];
                        *(u32*)&poly->r1 = ((ModelColorQuad*)entry)->color[1];
                        *(u32*)&poly->r2 = ((ModelColorQuad*)entry)->color[2];
                        *(u32*)&poly->r3 = ((ModelColorQuad*)entry)->color[3];
                    }
                    if (desc->flags & semiTrans) {
                        poly->code |= semiBit;
                    }
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_G4);
                }
            }
            entry += sizeof(ModelColorQuad);
        }
    }
    return prim;
}

typedef struct {
    /* 0x0000 */ VECTOR rot;
    /* 0x0010 */ SVECTOR transformed[510];
} StingTransformWork;

void* func_801B165C(ModelRenderDesc* desc, u_long** ot, s32 otLen, void* prim, MATRIX* local, MATRIX* view) {
    StingTransformWork work;
    StingTransformWork* w;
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
    void* packet;

    vertices = (u8*)(desc->model + 1);
    entry = vertices + desc->model[0];
    w = &work;
    SetRotMatrix(local);
    SetTransMatrix(local);
    for (i = 0; i < desc->model[0] / 8; i++) {
        RotTrans((SVECTOR*)vertices, &w->rot, &flag);
        w->transformed[i].vx = w->rot.vx;
        w->transformed[i].vy = w->rot.vy > 0 ? 0 : w->rot.vy;
        w->transformed[i].vz = w->rot.vz;
        vertices += sizeof(SVECTOR);
    }
    vertices = (u8*)w->transformed;
    entry += 8;
    SetRotMatrix(view);
    SetTransMatrix(view);
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    packet = prim;
    {
        POLY_G3* poly = packet;
        for (i = 0; i < count; i++) {
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz > 0) {
                    gte_avsz3();
                    ((POLY_G3*)packet)->tag = 0x06000000;
                    PSYZ_TAG_WORD(packet, 0x06000000);
                    gte_stotz(&depth);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), packet);
                    gte_stsxy3(&((POLY_G3*)packet)->x0, &((POLY_G3*)packet)->x1, &((POLY_G3*)packet)->x2);
                    if (desc->color != 0) {
                        gte_ldrgb3(&((ModelColorTri*)entry)->color[0], &((ModelColorTri*)entry)->color[1],
                                   &((ModelColorTri*)entry)->color[2]);
                        gte_lddp((u16)desc->color);
                        gte_dpct();
                        gte_strgb3(&((POLY_G3*)packet)->r0, &((POLY_G3*)packet)->r1, &((POLY_G3*)packet)->r2);
                    } else {
                        *(u32*)&poly->r0 = ((ModelColorTri*)entry)->color[0];
                        *(u32*)&poly->r1 = ((ModelColorTri*)entry)->color[1];
                        *(u32*)&poly->r2 = ((ModelColorTri*)entry)->color[2];
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
                    poly++;
                    packet = (u8*)packet + sizeof(POLY_G3);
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
        POLY_G4* poly = packet;
        for (i = 0; i < count; i++) {
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz > 0) {
                    gte_stsxy3(&((POLY_G4*)packet)->x0, &((POLY_G4*)packet)->x1, &((POLY_G4*)packet)->x2);
                    gte_ldv0((SVECTOR*)(vertices + ((ModelColorQuad*)entry)->vertex[3]));
                    gte_rtps();
                    gte_stsxy(&((POLY_G4*)packet)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_G4*)packet)->tag = 0x08000000;
                    PSYZ_TAG_WORD(packet, 0x08000000);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), packet);
                    if (desc->color != 0) {
                        gte_ldrgb3(&((ModelColorQuad*)entry)->color[0], &((ModelColorQuad*)entry)->color[1],
                                   &((ModelColorQuad*)entry)->color[2]);
                        gte_lddp((u16)desc->color);
                        gte_dpct();
                        gte_strgb3(&((POLY_G4*)packet)->r0, &((POLY_G4*)packet)->r1, &((POLY_G4*)packet)->r2);
                        gte_ldrgb(&((ModelColorQuad*)entry)->color[3]);
                        gte_lddp((u16)desc->color);
                        gte_dpcs();
                        gte_strgb(&((POLY_G4*)packet)->r3);
                    } else {
                        *(u32*)&poly->r0 = ((ModelColorQuad*)entry)->color[0];
                        *(u32*)&poly->r1 = ((ModelColorQuad*)entry)->color[1];
                        *(u32*)&poly->r2 = ((ModelColorQuad*)entry)->color[2];
                        *(u32*)&poly->r3 = ((ModelColorQuad*)entry)->color[3];
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
                    poly++;
                    packet = (u8*)packet + sizeof(POLY_G4);
                }
            }
            entry += sizeof(ModelColorQuad);
        }
    }
    return packet;
}

void func_801B1CA8(MATRIX* matrix, RECT* rect) {
    s32 savedX;
    s32 savedY;

    SetDrawEnv(&D_801CC88C, &g_db[g_dbIndex ^ 1].draw);
    AddPrim(&g_cDb->unk4080[1], &D_801CC88C);
    D_801CC728.x1 = D_801CC728.x3 = rect->w;
    D_801CC728.y2 = D_801CC728.y3 = rect->h;
    AddPrim(&g_cDb->unk4080[1], PS1_PRIM((POLY_FT4*)((u8*)&D_801CC728 - 0x10)));
    ReadGeomOffset(&savedX, &savedY);
    SetGeomOffset(rect->w / 2, rect->h / 2);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801CC6F8.model = D_8016209C;
    D_80163C74 = func_801B0080(&D_801CC6F8, &g_cDb->unk4080[1], 0, D_80163C74);
    SetGeomOffset(savedX, savedY);
    D_801CC714.vx = rect->w;
    D_801CC714.vy = rect->h;
    AddPrim(&g_cDb->unk4080[1], PS1_PRIM((TILE*)((u8*)&D_801CC714 - 0xC)));
    SetDrawArea(&D_801CC8CC, rect);
    AddPrim(&g_cDb->unk4080[1], &D_801CC8CC);
    D_801CC8E4.vx = rect->x;
    D_801CC8E4.vy = rect->y;
    SetDrawOffset(&D_801CC8D8, (u16*)&D_801CC8E4);
    AddPrim(&g_cDb->unk4080[1], &D_801CC8D8);
}

static void func_801B1EAC(AlexVertexBlock* block, SVECTOR* base, SVECTOR* delta) {
    s32 count;
    SVECTOR* vertex;
    s32 i;

    count = block->ByteSize / 8;
    vertex = block->Vertices;
    for (i = 0; i < count; vertex++, base++, delta++, i++) {
        delta->vx = vertex->vx - base->vx;
        delta->vy = vertex->vy - base->vy;
        delta->vz = vertex->vz - base->vz;
    }
}

static void func_801B1F3C(AlexVertexBlock* block, SVECTOR* base, SVECTOR* delta, s32 weight) {
    s32 count;
    SVECTOR* vertex;
    s32 i;

    count = block->ByteSize / 8;
    vertex = block->Vertices;
    weight = 0x1000 - weight;
    for (i = 0; i < count; vertex++, base++, delta++, i++) {
        vertex->vx = base->vx + ((delta->vx * weight) >> 12);
        vertex->vy = base->vy + ((delta->vy * weight) >> 12);
        vertex->vz = base->vz + ((delta->vz * weight) >> 12);
    }
}

static s32 func_801B2004(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801CD410[-word - 1];
    }
    return word;
}

static s32 func_801B2040(s32 value, s32 ease) {
    s32 start;
    s32 steps;
    s32 i;

    start = value;
    if (ease > 0) {
        steps = ease >> 8;
        for (i = 0; i < steps; i++) {
            value = rsin(value / 4);
        }
    } else if (ease < 0) {
        ease = -ease;
        steps = ease >> 8;
        value = 0x1000 - value;
        for (i = 0; i < steps; i++) {
            value = rsin(value / 4);
        }
        value = 0x1000 - value;
    } else {
        return value;
    }
    steps = (ease & 0xFF) + 1;
    value = (value * steps + start * (0x100 - steps)) >> 8;
    return value;
}

void func_801B2138(s32 actor, s32 bone, MATRIX* matrix, SVECTOR* pos) {
    MATRIX inverse;

    if (bone != -1) {
        BattleGetPartPosition(actor, bone, pos);
    } else {
        pos->vx = g_BattleModels[actor].rootTrans.vx;
        pos->vy = g_BattleModels[actor].rootTrans.vy;
        pos->vz = g_BattleModels[actor].rootTrans.vz;
    }
    pos->vx -= matrix->t[0];
    pos->vy -= matrix->t[1];
    pos->vz -= matrix->t[2];
    TransposeMatrix(matrix, &inverse);
    ApplyMatrixSV(&inverse, pos, pos);
}

typedef struct {
    /* 0x00 */ s16 Opcode;
    /* 0x02 */ s16 FramesLeft;
    /* 0x04 */ union {
        struct {
            /* 0x04 */ s32 Distance; // to the other path
            /* 0x08 */ s32 DistanceStep;
        } dolly;
        struct {
            /* 0x04 */ s32 Progress; // 0 to 0x1000
            /* 0x08 */ s32 ProgressStep;
        } ease;
    } u;
    /* 0x0C */ s16 ActorIndex;
    /* 0x0E */ s16 PartIndex;
    /* 0x10 */ SVECTOR Pos;
    /* 0x18 */ SVECTOR StartPos; // the acceleration for CAM_OP_ACCEL_TO
    /* 0x20 */ SVECTOR Step;     // the whole displacement for CAM_OP_EASE_TO
    /* 0x28 */ s16 Ease;
} StingCameraPath; // size:0x2C

extern StingCameraPath D_801CC8E8;
extern StingCameraPath D_801CC914;
extern StingCameraPath* D_801CC940;
extern StingCameraPath* D_801CC944;
extern s16 D_80162084;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;
void func_801B2138(s32 actor, s32 bone, MATRIX* matrix, SVECTOR* pos);

void func_801B2228(void) {
    Choco0Data* effect;
    SVECTOR* delta;
    SVECTOR* otherEnd;
    VECTOR* worldPos;
    s32 i;
    u16 command;
    s32 t;
    u8 unused[0x100];
    s32 flag;

    otherEnd = (SVECTOR*)0x1F800008;
    worldPos = (VECTOR*)0x1F800010;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    delta = (SVECTOR*)0x1F800000;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801CC8E8.ActorIndex = -1;
            D_801CC914.ActorIndex = -1;
            D_801CC8E8.FramesLeft = 0;
            D_801CC914.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801CC8E8.FramesLeft == 0 || D_801CC914.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801CC940 = &D_801CC8E8;
                D_801CC944 = &D_801CC914;
            } else {
                D_801CC940 = &D_801CC914;
                D_801CC944 = &D_801CC8E8;
            }
            D_801CC940->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801CC940->Opcode) {
            case CAM_OP_SET_POS:
                D_801CC940->Pos.vx = *effect->u.camera.Script++;
                D_801CC940->Pos.vy = *effect->u.camera.Script++;
                D_801CC940->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801CC940->FramesLeft = func_801B2004(&effect->u.camera.Script);
                D_801CC940->Step.vx = (*effect->u.camera.Script++ - D_801CC940->Pos.vx) / D_801CC940->FramesLeft;
                D_801CC940->Step.vy = (*effect->u.camera.Script++ - D_801CC940->Pos.vy) / D_801CC940->FramesLeft;
                D_801CC940->Step.vz = (*effect->u.camera.Script++ - D_801CC940->Pos.vz) / D_801CC940->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801CC944->Pos.vx - D_801CC940->Pos.vx;
                delta->vy = D_801CC944->Pos.vy - D_801CC940->Pos.vy;
                delta->vz = D_801CC944->Pos.vz - D_801CC940->Pos.vz;
                D_801CC940->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801CC940->StartPos = D_801CC940->Pos;
                D_801CC940->FramesLeft = func_801B2004(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801CC940->Step.vx = (delta->vx - D_801CC940->Pos.vx) / D_801CC940->FramesLeft;
                D_801CC940->Step.vy = (delta->vy - D_801CC940->Pos.vy) / D_801CC940->FramesLeft;
                D_801CC940->Step.vz = (delta->vz - D_801CC940->Pos.vz) / D_801CC940->FramesLeft;
                if (D_801CC944->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801CC944->Pos.vx + D_801CC944->Step.vx * D_801CC940->FramesLeft;
                    otherEnd->vy = D_801CC944->Pos.vy + D_801CC944->Step.vy * D_801CC940->FramesLeft;
                    otherEnd->vz = D_801CC944->Pos.vz + D_801CC944->Step.vz * D_801CC940->FramesLeft;
                } else {
                    otherEnd->vx = D_801CC944->Pos.vx;
                    otherEnd->vy = D_801CC944->Pos.vy;
                    otherEnd->vz = D_801CC944->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801CC940->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801CC940->u.dolly.Distance) /
                    D_801CC940->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801CC940->FramesLeft = func_801B2004(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801CC940->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801CC940->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801CC940->Pos.vz;
                D_801CC940->StartPos.vx = ((delta->vx - D_801CC940->Step.vx * D_801CC940->FramesLeft) * 2) /
                                          (D_801CC940->FramesLeft * D_801CC940->FramesLeft);
                D_801CC940->StartPos.vy = ((delta->vy - D_801CC940->Step.vy * D_801CC940->FramesLeft) * 2) /
                                          (D_801CC940->FramesLeft * D_801CC940->FramesLeft);
                D_801CC940->StartPos.vz = ((delta->vz - D_801CC940->Step.vz * D_801CC940->FramesLeft) * 2) /
                                          (D_801CC940->FramesLeft * D_801CC940->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801CC940->FramesLeft = func_801B2004(&effect->u.camera.Script);
                D_801CC940->Ease = *effect->u.camera.Script++;
                D_801CC940->u.ease.Progress = 0;
                D_801CC940->StartPos.vx = D_801CC940->Pos.vx;
                D_801CC940->StartPos.vy = D_801CC940->Pos.vy;
                D_801CC940->StartPos.vz = D_801CC940->Pos.vz;
                D_801CC940->u.ease.ProgressStep = 0x1000 / D_801CC940->FramesLeft;
                D_801CC940->Step.vx = *effect->u.camera.Script++ - D_801CC940->Pos.vx;
                D_801CC940->Step.vy = *effect->u.camera.Script++ - D_801CC940->Pos.vy;
                D_801CC940->Step.vz = *effect->u.camera.Script++ - D_801CC940->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801CC940->ActorIndex = *effect->u.camera.Script++;
                if (D_801CC940->ActorIndex == 0) {
                    D_801CC940->ActorIndex = effect->Scale;
                }
                D_801CC940->PartIndex = *effect->u.camera.Script++;
                func_801B2138(D_801CC940->ActorIndex, D_801CC940->PartIndex, effect->u.camera.SceneMatrix, delta);
                D_801CC940->Pos.vx -= delta->vx;
                D_801CC940->Pos.vy -= delta->vy;
                D_801CC940->Pos.vz -= delta->vz;
                break;
            case CAM_OP_DETACH:
                func_801B2138(D_801CC940->ActorIndex, D_801CC940->PartIndex, effect->u.camera.SceneMatrix, delta);
                D_801CC940->Pos.vx += delta->vx;
                D_801CC940->Pos.vy += delta->vy;
                D_801CC940->Pos.vz += delta->vz;
                D_801CC940->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 9:
                D_801CC940->FramesLeft = func_801B2004(&effect->u.camera.Script);
                break;
            case 8:
                D_80162084 = *effect->u.camera.Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801CC940 = &D_801CC8E8;
        D_801CC944 = &D_801CC914;
        for (i = 0; i < 2; i++) {
            switch (D_801CC940->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801CC940->Step.vx += D_801CC940->StartPos.vx;
                D_801CC940->Step.vy += D_801CC940->StartPos.vy;
                D_801CC940->Step.vz += D_801CC940->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801CC940->Pos.vx += D_801CC940->Step.vx;
                D_801CC940->Pos.vy += D_801CC940->Step.vy;
                D_801CC940->Pos.vz += D_801CC940->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801CC940->StartPos.vx += D_801CC940->Step.vx;
                D_801CC940->StartPos.vy += D_801CC940->Step.vy;
                D_801CC940->StartPos.vz += D_801CC940->Step.vz;
                D_801CC940->u.dolly.Distance += D_801CC940->u.dolly.DistanceStep;
                worldPos->vx = D_801CC944->Pos.vx - D_801CC940->StartPos.vx;
                worldPos->vy = D_801CC944->Pos.vy - D_801CC940->StartPos.vy;
                worldPos->vz = D_801CC944->Pos.vz - D_801CC940->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801CC940->Pos.vx = D_801CC944->Pos.vx - ((delta->vx * D_801CC940->u.dolly.Distance) >> 12);
                D_801CC940->Pos.vy = D_801CC944->Pos.vy - ((delta->vy * D_801CC940->u.dolly.Distance) >> 12);
                D_801CC940->Pos.vz = D_801CC944->Pos.vz - ((delta->vz * D_801CC940->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801CC940->u.ease.Progress += D_801CC940->u.ease.ProgressStep;
                t = func_801B2040(t, D_801CC940->Ease);
                D_801CC940->Pos.vx = D_801CC940->StartPos.vx + ((D_801CC940->Step.vx * t) >> 12);
                D_801CC940->Pos.vy = D_801CC940->StartPos.vy + ((D_801CC940->Step.vy * t) >> 12);
                D_801CC940->Pos.vz = D_801CC940->StartPos.vz + ((D_801CC940->Step.vz * t) >> 12);
                break;
            }
            D_801CC940->FramesLeft--;
            D_801CC940 = &D_801CC914;
            D_801CC944 = &D_801CC8E8;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801CC8E8.Opcode != 9) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801CC8E8.ActorIndex == -1) {
                RotTrans(&D_801CC8E8.Pos, worldPos, &flag);
            } else {
                func_801B2138(D_801CC8E8.ActorIndex, D_801CC8E8.PartIndex, effect->u.camera.SceneMatrix, delta);
                delta->vx += D_801CC8E8.Pos.vx;
                delta->vy += D_801CC8E8.Pos.vy;
                delta->vz += D_801CC8E8.Pos.vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
                RotTrans(delta, worldPos, &flag);
            }
            g_BattleCameraPos.vx = worldPos->vx;
            g_BattleCameraPos.vy = worldPos->vy;
            g_BattleCameraPos.vz = worldPos->vz;
        }
        if (D_801CC914.Opcode != 9) {
            if (D_801CC914.ActorIndex == -1) {
                RotTrans(&D_801CC914.Pos, worldPos, &flag);
            } else {
                func_801B2138(D_801CC914.ActorIndex, D_801CC914.PartIndex, effect->u.camera.SceneMatrix, delta);
                delta->vx += D_801CC914.Pos.vx;
                delta->vy += D_801CC914.Pos.vy;
                delta->vz += D_801CC914.Pos.vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
                RotTrans(delta, worldPos, &flag);
            }
            g_BattleCameraTarget.vx = worldPos->vx;
            g_BattleCameraTarget.vy = worldPos->vy;
            g_BattleCameraTarget.vz = worldPos->vz;
        }
    } else {
        if (D_801CC8E8.Opcode != 9) {
            g_BattleCameraPos = D_801CC8E8.Pos;
        }
        if (D_801CC914.Opcode != 9) {
            g_BattleCameraTarget = D_801CC914.Pos;
        }
    }
}

static void func_801B318C(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B2228)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

MATRIX* func_801B31F0(SVECTOR* pos, s32 scale, s32 depthBias) {
    VECTOR normal;
    s32 flag;

    D_801CC794.m[0][0] = D_801CC794.m[1][1] = D_801CC794.m[2][2] = scale;
    SetRotMatrix(&D_801CD3F0);
    SetTransMatrix(&D_801CD3F0);
    RotTrans(pos, (VECTOR*)D_801CC794.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)D_801CC794.t, &normal);
        D_801CC794.t[0] = ((depthBias * normal.vx) >> 12) + D_801CC794.t[0];
        D_801CC794.t[1] = ((depthBias * normal.vy) >> 12) + D_801CC794.t[1];
        D_801CC794.t[2] = ((depthBias * normal.vz) >> 12) + D_801CC794.t[2];
    }
    SetRotMatrix(&D_801CC794);
    SetTransMatrix(&D_801CC794);
    return &D_801CC794;
}

void func_801B330C(void) {
    KnightsData* effect;
    s32 frame;
    s32 amplitude;
    s32 fraction;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 != 0) {
        return;
    }
    frame = effect->AnimationFrame;
    if (frame < effect->AttackFrames) {
        fraction = (frame << 12) / effect->AttackFrames;
        amplitude = (effect->Amplitude * fraction) >> 12;
    } else {
        frame -= effect->AttackFrames;
        if (frame < effect->HoldFrames) {
            amplitude = effect->Amplitude;
        } else {
            frame -= effect->HoldFrames;
            if (frame >= effect->DecayFrames) {
                effect->StartFrame = -1;
                g_BattleWorldView.u.sub.trans.vy = 0;
                return;
            }
            fraction = (frame << 12) / effect->DecayFrames;
            amplitude = (effect->Amplitude * (0x1000 - fraction)) >> 12;
        }
    }
    g_BattleWorldView.u.sub.trans.vy = (effect->AnimationFrame & 1) ? amplitude : -amplitude;
    effect->AnimationFrame++;
}

static void func_801B3448(s32 amplitude, s32 attackFrames, s32 holdFrames, s32 decayFrames) {
    KnightsData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B330C)];
    effect->Amplitude = amplitude;
    effect->AttackFrames = attackFrames;
    effect->HoldFrames = holdFrames;
    effect->DecayFrames = decayFrames;
}

void func_801B34BC(SVECTOR* pos, s16 frame, s16 scale) {
    u16* frameSlot;
    SpriteRenderDesc* desc;

    func_801B31F0(pos, scale, -0x3E8);
    frameSlot = &D_801CC7BC;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    desc->frameIndex = frame;
    D_80163C74 = func_800D4D90(desc, (u_long**)g_cDb->unk70, 12, D_80163C74);
}

void func_801B3524(void) {
    Choco0Data* effect;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B34BC(&effect->Pos, effect->AnimationFrame, effect->u.velocity.vx);
    if (D_80062D98 == 0) {
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame >= D_801CC54C[0]) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1CA8(MATRIX* matrix, RECT* rect);
extern MATRIX D_801CC7C0;
extern MATRIX D_801CC7E0;

void func_801B35B0(void) {
    MATRIX matrix;

    CompMatrix(&D_801CC7C0, &D_801CC7E0, &matrix);
    func_801B1CA8(&matrix, &D_801CC800);
}

void func_801B35F0(void) {
    MATRIX matrix;
    VECTOR pos;
    s32 flag;
    Choco0Data* effect;
    s32 startIndex;
    s32 probeCount;
    s32 slotIndex;
    SVECTOR* vertices;

    vertices = D_801C497C.Vertices;
    RotMatrix(&D_801CC810, &matrix);
    ScaleMatrix(&matrix, &D_801CC818);
    matrix.t[0] = 0x3E8;
    matrix.t[1] = 0;
    matrix.t[2] = 0;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801CC808 += 0x300;
    if (D_801CC808 >= 0x100) {
        do {
            startIndex = rand() % 341;
            probeCount = 0;
            do {
                slotIndex = startIndex + probeCount;
                slotIndex %= 341;
                probeCount += 1;
                if (D_801CC948[slotIndex].vy > 0) {
                    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B3524)];
                    RotTrans(vertices + slotIndex, &pos, &flag);
                    effect->Pos.vx = pos.vx;
                    effect->Pos.vy = pos.vy;
                    effect->Pos.vz = pos.vz;
                    if (D_801CC80C != 0) {
                        effect->Pos.vx = -effect->Pos.vx;
                    }
                    D_801CC80C ^= 1;
                    effect->u.velocity.vx = rand() % 0x800 + 0x1800;
                    break;
                }
            } while (probeCount < 0x155);
            D_801CC808 -= 0x100;
        } while (D_801CC808 >= 0x100);
    }
}

void func_801B37F8(void) {
    MATRIX matrix;
    Choco0Data* slot;
    s32 frame;
    s32 phase;
    s32 scale;
    ModelRenderDesc* modelDesc;
    s32* drawFlags;
    s16* pitch;
    SVECTOR* rotation;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = slot->AnimationFrame;
        if (frame < 0x1C) {
            scale = (frame << 0xC) / 28;
            phase = frame % 4;
            if (phase == 0) {
                func_801B1EAC(&D_801C497C, D_801CC83C[frame / 4], D_801CC948);
            }
            func_801B1F3C(&D_801C497C, D_801CC83C[frame / 4], D_801CC948, ((phase + 1) << 12) / 4);
            D_801CC828.color = 0x1000 - scale;
            func_801B35F0();
        } else {
            frame -= 0x1C;
            if (frame >= 0x2D) {
                slot->StartFrame = -1;
                return;
            }
            D_801CC828.color = 0;
        }
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }

    SetFarColor(0x80, 0x80, 0x80);
    pitch = &D_801CC858.vy;
    rotation = &D_801CC858;
    *pitch = 0x80;
    RotMatrixYXZ(rotation, &matrix);
    ScaleMatrix(&matrix, &D_801CC860);
    matrix.t[0] = -0x3E8;
    matrix.t[1] = 0;
    matrix.t[2] = 0;
    CompMatrix(&D_801CD3F0, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    drawFlags = &D_801CC828.flags;
    modelDesc = &D_801CC828;
    *drawFlags |= 1;
    D_80163C74 = func_800D29D4(modelDesc, (u_long**)g_cDb->unk70, 0xC, D_80163C74);
    *pitch = -0x80;
    RotMatrixYXZ(rotation, &matrix);
    ScaleMatrix(&matrix, &D_801CC860);
    matrix.t[0] = 0x3E8;
    matrix.t[1] = 0;
    matrix.t[2] = 0;
    CompMatrix(&D_801CD3F0, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    *drawFlags &= ~1;
    D_80163C74 = func_801B0B40(modelDesc, (u_long**)g_cDb->unk70, 0xC, D_80163C74);
}

typedef struct {
    s32* model;
    s32 unk04;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    u16 clutOffset;
} BoneDrawParams;

void BattleComputeRelativeMatrix(BattleWorldView* view, BattleModelSub* bone, MATRIX* out);

s32 func_801B3AB0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    BoneDrawParams draw;
    MATRIX matrix;
    BattleModel* model;
    s32 i;
    s32 result;

    result = arg3;
    model = &g_BattleModels[arg0];
    for (i = 0; i < model->numBones; i++) {
        if (model->boneModels[i] != NULL) {
            BattleComputeRelativeMatrix(&g_BattleWorldView, &model->boneTransforms[i], &matrix);
            draw.model = model->boneModels[i];
            draw.unk04 = 0x80;
            draw.unk08 = 0;
            draw.unk0A = 0;
            draw.unk0C = 0x20;
            draw.clutOffset = model->clutOffset;
            result = (s32)func_801B165C(
                (ModelRenderDesc*)&draw, (u_long**)arg1, arg2, (void*)result, &matrix, &g_BattleWorldView.m);
        }
    }
    return result;
}

void func_801B3524(void);

s32 func_801B3BEC(u16* origin, s32 arg1) {
    Choco0Data* effect;
    s32 angle;
    s32 radius;
    s32 offsetX;
    s32 originX;
    s32 randomValue;
    s32 aligned;

    if (arg1 >= 0x100) {
        do {
            angle = rand() & 0xFFF;
            radius = (rand() % 500) + 0x12C;
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B3524)];
            offsetX = rsin(angle) * radius;
            originX = origin[0];
            effect->Pos.vy = 0;
            effect->Pos.vx = originX + (offsetX >> 0xC);
            effect->Pos.vz = origin[2] + ((s32)(rcos(angle) * radius) >> 0xC);
            randomValue = rand();
            aligned = randomValue;
            if (randomValue < 0) {
                aligned = randomValue + 0x7FF;
            }
            effect->u.velocity.vx = (randomValue - ((aligned >> 0xB) << 0xB)) + 0x1800;
            arg1 -= 0x100;
        } while (arg1 >= 0x100);
    }
    return arg1;
}

void func_801B3D20(void) {
    Choco0Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame == 0) {
            g_BattleModels[effect->StartFrame].rootTrans.vy = 5000;
            effect->AnimationFrame++;
            return;
        }
        if (frame < 15) {
            g_BattleModels[effect->StartFrame].rootTrans.vy -= 333;
            if (effect->AnimationFrame == 14) {
                g_BattleModels[effect->StartFrame].specialFlags &= 0xFB;
                g_BattleModels[effect->StartFrame].rootTrans.vy = 0;
            }
            D_801CC874 += 0x100;
            D_801CC874 = func_801B3BEC((u16*)&g_BattleModels[effect->StartFrame].rootTrans, D_801CC874);
        } else {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
    D_80163C74 = (void*)func_801B3AB0(effect->StartFrame, (s32)g_cDb->unk70, 12, (s32)D_80163C74);
}

void func_801B3F1C(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            g_BattleModels[effect->StartFrame].specialFlags |= BATTLE_MODEL_HIDDEN;
            effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
            return;
        }
        if (effect->AnimationFrame < 0x1E) {
            g_BattleModels[effect->StartFrame].rootTrans.vy += 0xA6;
            D_801CC878 += 0x100;
            D_801CC878 = func_801B3BEC((u16*)&g_BattleModels[effect->StartFrame].rootTrans, D_801CC878);
        } else {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
    D_80163C74 = (void*)func_801B3AB0(effect->StartFrame, (s32)g_cDb->unk70, 0xC, (s32)D_80163C74);
}

void func_801B40A0(s32 startFrame, s32 callbackArg) {
    g_BattleEffectSlots[BattleEffectRegister(func_801B3D20)].StartFrame = startFrame;
}

void func_801B40E4(s32 startFrame, s32 callbackArg) {
    g_BattleEffectSlots[BattleEffectRegister(func_801B3F1C)].StartFrame = startFrame;
}

void func_801B4128(void) {
    Choco0Data* particle;
    Choco0Data* source;
    s16 frame;
    s32 xOffset;
    s32 radius;
    s32 angle;
    u16 baseX;

    source = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        D_801CC87C += 0x200;
        if (D_801CC87C >= 0x100) {
            do {
                angle = rand() & 0xFFF;
                radius = (rand() % 500) + 0x1F4;
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B3524)];
                xOffset = rsin(angle) * radius;
                baseX = source->Pos.vx;
                particle->Pos.vy = 0;
                particle->Pos.vx = baseX + (xOffset >> 12);
                particle->Pos.vz = (u16)source->Pos.vz + ((rcos(angle) * radius) >> 12);
                particle->u.velocity.vx = (rand() % 0x1000) + 0x1800;
                D_801CC87C -= 0x100;
            } while (D_801CC87C >= 0x100);
        }
        frame = (u16)source->AnimationFrame + 1;
        source->AnimationFrame = frame;
        if (frame >= 10) {
            source->StartFrame = -1;
        }
    }
}

void func_801B42C4(void) {
    Choco0Data* particle;
    Choco0Data* source;
    s16 frame;
    s32 xOffset;
    s32 radius;
    s32 angle;
    u16 baseX;

    source = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        D_801CC880 += 0x100;
        if (D_801CC880 >= 0x100) {
            do {
                angle = rand() & 0xFFF;
                radius = (rand() % 500) + 0x1F4;
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B3524)];
                xOffset = rsin(angle) * radius;
                baseX = source->Pos.vx;
                particle->Pos.vy = 0;
                particle->Pos.vx = baseX + (xOffset >> 12);
                particle->Pos.vz = (u16)source->Pos.vz + ((rcos(angle) * radius) >> 12);
                particle->u.velocity.vx = (rand() % 0x1000) + 0x1800;
                D_801CC880 -= 0x100;
            } while (D_801CC880 >= 0x100);
        }
        frame = (u16)source->AnimationFrame + 1;
        source->AnimationFrame = frame;
        if (frame >= 40) {
            source->StartFrame = -1;
        }
    }
}

void func_801B37F8(void);
void func_801B40A0(s32 startFrame, s32 callbackArg);
void func_801B4128();
extern s8 D_80163B3C;
extern s8 D_800FAFDC;

void func_801B4460(void) {
    Choco0Data* effect;
    Choco0Data* slot;
    s32 phase;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &D_801CC6D0, &D_801CD3F0);
    if (D_80062D98 != 0) {
        return;
    }
    phase = effect->AnimationFrame;
    if (phase <= 0) {
        if (phase == 0) {
            func_801B35B0();
        }
    } else {
        phase -= 1;
        if (phase < 10) {
            if (phase == 0) {
                func_801B3448(0x32, 0, 0xA, 0);
                slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B4128)];
                slot->Pos.vx = 0x9C4;
                slot->Pos.vz = -0xDAC;
                slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B4128)];
                slot->Pos.vx = -0x9C4;
                slot->Pos.vz = -0xDAC;
                BattleAkaoCommand(0x20, 0x40, 0x14C);
            }
        } else {
            phase -= 10;
            if (phase < 0x1C) {
                if (phase == 0) {
                    BattleEffectRegister(func_801B37F8);
                    func_801B3448(0x14, 0, 0x1C, 0xF);
                }
            } else {
                phase -= 0x1C;
                if (phase < 0xF) {
                    if (phase == 0) {
                        MagicAnimationRegister(0x60, 0, 0, func_801B40A0);
                        BattleAkaoCommand(0x20, 0x40, 0x152);
                    }
                } else {
                    phase -= 0xF;
                    if (phase >= 0x1E) {
                        effect->StartFrame = -1;
                        D_800FAFDC = 0;
                        D_80163B3C = 1;
                        return;
                    }
                }
            }
        }
    }
    effect->AnimationFrame += 1;
}

void func_801B40E4(s32 startFrame, s32 callbackArg);
void func_801B42C4(void);

void func_801B4640(void) {
    Choco0Data* effect;
    Choco0Data* slot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &D_801CC6D0, &D_801CD3F0);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            func_801B3448(0x14, 0, 0x1E, 0xA);
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B42C4)];
            slot->Pos.vx = 0x9C4;
            slot->Pos.vz = -0xDAC;
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B42C4)];
            slot->Pos.vx = -0x9C4;
            slot->Pos.vz = -0xDAC;
            MagicAnimationRegister(0x60, 0, 0, func_801B40E4);
            BattleAkaoCommand(0x20, 0x40, 0x278);
        }
        if (effect->AnimationFrame >= 0x2E) {
            effect->StartFrame = -1;
            return;
        }
        effect->AnimationFrame += 1;
    }
}

void func_801B4640(void);
void func_801B4460(void);
extern u_long D_801B485C[];
extern SVECTOR D_801CC6F0;
extern s16 D_801CC740;

void func_801B4770(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B485C, 0, 0, 0);
    RotMatrixYXZ(&D_801CC6F0, &D_801CC6D0);
    rand();
    func_801B318C(&D_801CC740, &D_801CC6D0, callbackArg);
    BattleEffectRegister(func_801B4460);
    D_800FAFDC = 1;
}

void func_801B4804(void) {
    BattleSetLoadTimToVram(D_801B485C, 0, 0, 0);
    RotMatrixYXZ(&D_801CC6F0, &D_801CC6D0);
    BattleEffectRegister(func_801B4640);
}
