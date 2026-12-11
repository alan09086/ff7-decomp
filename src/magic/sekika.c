//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "../battle/battle.h"

#include "magic.h"
#include <psxsdk/inline_c.h>

extern SVECTOR D_801CD844;
s32 func_801B1EE0(void);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
extern SVECTOR D_801CD7CC;
extern VECTOR D_801CD7D4;
extern s32* D_801CD7E4;
extern s16 D_801CD7EE;
extern s32* D_801CD7F4[];
void* func_801B0028(
    ModelRenderDesc* desc, u_long** ot, s32 otLen, void* prim, SVECTOR* offsets, MATRIX* view, MATRIX* local);

extern u8 D_801CD86C[2][0xC000];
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
extern u16 D_801CD7A4[2];
extern s32 D_801CD6B4;
extern u16 D_801CD7B0[2];
extern s16 D_801CD7BE[3];
extern SVECTOR D_801CD7C4;
extern u16 D_801CD78C[2];
extern SpriteAnim* D_801CD790[];
extern void* D_801E586C;
extern Hari1000Data g_BattleEffectSlots[];
extern SpriteAnim D_801CD2F8;
extern SpriteAnim D_801CD3C0;
extern SpriteRenderDesc D_801CD778;
extern SVECTOR D_801E5870[0x80];
extern SVECTOR D_801E5C70[0x80];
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

void func_801B2914(s32 targetMask, s32 callbackArg);

static void func_801B0008(s32 targetMask, s32 callbackArg) { func_801B2914(targetMask, callbackArg); }

void* func_801B0028(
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

void* func_801B0A50(ModelRenderDesc* desc, u_long** ot, s32 otLen, void* prim) {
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

static void func_801B1160(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E586C = D_801CD86C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B11CC(void) {
    SpriteAnim* frames[2] = {&D_801CD2F8, &D_801CD3C0};
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2400, 0);
    D_801CD778.frames = frames[effect->Rotation];
    D_801CD778.frameIndex = effect->AnimationFrame;
    D_801E586C = func_800D4D90(&D_801CD778, g_cDb->unk70, 12, D_801E586C);
    if (D_80062D98 == 0) {
        if (++effect->AnimationFrame >= frames[effect->Rotation]->frameCount) {
            if (effect->Rotation == 0) {
                effect->Rotation = 1;
                effect->AnimationFrame = 0;
            } else {
                effect->StartFrame = -1;
            }
        }
    }
}

static void func_801B12E8(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x1800, 0);
    D_801CD78C[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801CD78C - 8);
    desc->frames = D_801CD790[effect->Rotation];
    D_801E586C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E586C);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801CD790[effect->Rotation]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1408(void) {
    SVECTOR pos;
    Hari1000Data* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    pos.vx = effect->Pos.vx + ((rcos(effect->DepthBias) * effect->unk18) >> 12);
    pos.vz = effect->Pos.vz + ((rsin(effect->DepthBias) * effect->unk18) >> 12);
    pos.vy = effect->Pos.vy;
    BattleSetBillboardMatrix(&pos, 0x2000, 0);
    D_801CD7A4[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801CD7A4 - 8);
    D_801E586C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E586C);
    if (D_80062D98 == 0) {
        effect->Pos.vy -= 50;
        effect->DepthBias += 0x100;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801CD6B4) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B1538(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x3000, 0);
    D_801CD7B0[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801CD7B0 - 8);
    D_801E586C = func_800D4D90(desc, g_cDb->unk70, 12, D_801E586C);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Velocity.vy += 20;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801CD6B4) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B162C(void) {
    MATRIX matrix;
    MATRIX rotation;
    s32 flag;
    Hari1000Data* effect;
    ModelRenderDesc* desc;
    s32 fade;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = effect->AnimationFrame * 600 + 0x800;
    RotMatrixYXZ(&D_801CD7C4, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    fade = effect->AnimationFrame << 8;
    D_801CD7BE[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801CD7BE - 10);
    D_801E586C = func_800D29D4(desc, g_cDb->unk70, 12, D_801E586C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 15) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1408(void);

void func_801B17A4(void) {
    Hari1000Data* effect;
    Hari1000Data* spawn;
    s16 i;
    s32 depth;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        effect->Pos.vy += 0xBE;
        for (i = 0; i < 3; i++) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B1408)];
            spawn->Pos.vx = effect->Pos.vx;
            spawn->Pos.vy = effect->Pos.vy;
            spawn->Pos.vz = effect->Pos.vz;
            depth = rand();
            spawn->DepthBias = depth % 0x1000;
            spawn->unk18 = (rsin(effect->AnimationFrame << 7) * 0x320 + 0x190) >> 12;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B18D0(void) {
    SVECTOR* particle;
    s16 i;
    s16 distance;
    s16 angle;

    i = 0;
    do {
        distance = rand() % 180;
        angle = rand() % 0x1000;
        particle = &D_801E5870[i];
        particle->vz = 0;
        particle->vy = 0;
        D_801E5870[i].vx = 0;
        D_801E5C70[i].vx = (rcos(angle) * distance) >> 12;
        D_801E5C70[i].vz = (rsin(angle) * distance) >> 12;
        D_801E5C70[i].vy = (-rand() % 100) - 0x64;
        i++;
    } while (i < 0x80);
}

static void func_801B1A5C(void) {
    s16 i;

    for (i = 0; i < 128; i++) {
        D_801E5870[i].vx += D_801E5C70[i].vx;
        D_801E5870[i].vy += D_801E5C70[i].vy;
        D_801E5870[i].vz += D_801E5C70[i].vz;
        D_801E5C70[i].vy += 20;
        if (D_801E5870[i].vy > 0) {
            D_801E5870[i].vy = 0;
            D_801E5C70[i].vy = -D_801E5C70[i].vy;
        }
    }
}

void func_801B1B98(void) {
    MATRIX world;
    MATRIX rotation;
    Hari1000Data* effect;
    Hari1000Data* particle;
    s32** models;
    s32** model;
    s16* fade;
    s16 i;
    s16 angle;
    s16 speed;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801CD7CC, &world);
    ScaleMatrix(&world, &D_801CD7D4);
    world.t[0] = effect->Pos.vx;
    world.t[1] = effect->Pos.vy;
    world.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &world);
    if (effect->AnimationFrame < 30) {
        SetRotMatrix(&world);
        SetTransMatrix(&world);
        models = D_801CD7F4;
        model = effect->AnimationFrame < 16 ? &models[effect->AnimationFrame >> 1] : &models[7];
        D_801CD7E4 = *model;
        D_801E586C = func_800D29D4((ModelRenderDesc*)&D_801CD7E4, g_cDb->unk70, 12, D_801E586C);
    } else {
        fade = &D_801CD7EE;
        *fade = 0x80 - (effect->AnimationFrame - 30) * 8;
        RotMatrixYXZ(&D_801CD7CC, &rotation);
        RotMatrixX((effect->AnimationFrame - 30) << 8, &rotation);
        D_801E586C = func_801B0028(
            (ModelRenderDesc*)((u8*)fade - 10), g_cDb->unk70, 12, D_801E586C, D_801E5870, &world, &rotation);
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 30) {
            for (i = 0; i < 24; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B1538)];
                particle->Pos.vx = effect->Pos.vx;
                particle->Pos.vy = effect->Pos.vy;
                particle->Pos.vz = effect->Pos.vz;
                angle = rand() % 0x1000;
                speed = rand() % 400;
                particle->Velocity.vx = (rcos(angle) * speed) >> 12;
                particle->Velocity.vz = (rsin(angle) * speed) >> 12;
                particle->Velocity.vy = -rand() % 400;
            }
        }
        if (effect->AnimationFrame >= 30) {
            func_801B1A5C();
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 45) {
            effect->StartFrame = -1;
        }
    }
}

extern MATRIX D_801CD84C;
extern ModelRenderDesc D_801CD818;
extern s16 D_801CD814;
extern s32 D_801CAA9C[];
extern s32 D_801CAD90[];

s32 func_801B1EE0(void) {
    MATRIX matrix;
    MATRIX unusedMatrix; // Original frame reserves a second matrix.
    SVECTOR rotation;
    SVECTOR spawnRotation;
    SVECTOR offset;
    VECTOR scale;
    s32 flag;
    Hari1000Data* effect;
    Hari1000Data* spawn;
    s16 direction;
    s32 fade;
    s16* color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    direction = ((effect->Rotation >> 1) << 1) - 1;
    spawnRotation.vx = rotation.vx = (rsin(effect->AnimationFrame << 8) / 40) * direction;
    spawnRotation.vy = rotation.vy = (rsin(effect->AnimationFrame << 7) >> 5) * direction;
    spawnRotation.vz = rotation.vz = 0;
    rotation.vx -= 0x400;
    RotMatrixYXZ(&rotation, &matrix);
    MulMatrix0(&D_801CD84C, &matrix, &matrix);
    scale.vy = effect->Scale;
    scale.vx = scale.vz = 0x3000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    D_801CD818.model = !(effect->Rotation & 1) ? D_801CAD90 : D_801CAA9C;
    color = &D_801CD818.color;
    if (!(effect->Rotation & 1)) {
        fade = 0x1000 - (D_801CD814 << 5);
    } else {
        fade = 0x1000 - D_801CD814 * 24;
    }
    *color = fade;
    D_801E586C = func_800D29D4(&D_801CD818, g_cDb->unk70, 12, D_801E586C);
    if (D_80062D98 == 0) {
        if (!(effect->Rotation & 1)) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B11CC)];
            spawn->Pos.vx = effect->Pos.vx;
            spawn->Pos.vy = effect->Pos.vy;
            spawn->Pos.vz = effect->Pos.vz;
            offset.vy = offset.vx = 0;
            offset.vz = effect->unk18;
            RotMatrixYXZ(&spawnRotation, &matrix);
            MulMatrix0(&D_801CD84C, &matrix, &matrix);
            matrix.t[0] = spawn->Pos.vx;
            matrix.t[1] = spawn->Pos.vy;
            matrix.t[2] = spawn->Pos.vz;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&offset, &spawn->Pos, &flag);
            spawn->Velocity.vx = 0;
            spawn->Velocity.vy = effect->Velocity.vy;
            spawn->Velocity.vz = 0;
            spawn->Rotation = 0;
        }
        if (effect->AnimationFrame < 8) {
            D_801CD814++;
        }
        if (effect->AnimationFrame >= 25) {
            D_801CD814--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 32) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B2240(void) {
    SVECTOR velocity;
    SVECTOR angles;
    MATRIX rotation;
    s32 flag;
    Hari1000Data* effect;
    Hari1000Data* spawn;
    s32 distanceSquared;
    s16 distance;
    s16 i;
    s16 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801CD844.vx = effect->Velocity.vx - effect->Pos.vx;
            distanceSquared = D_801CD844.vx * D_801CD844.vx;
            D_801CD844.vy = effect->Velocity.vy - effect->Pos.vy;
            distanceSquared += D_801CD844.vy * D_801CD844.vy;
            D_801CD844.vz = effect->Velocity.vz - effect->Pos.vz;
            distanceSquared += D_801CD844.vz * D_801CD844.vz;
            i = 0;
            distance = SquareRoot0(distanceSquared);
            for (; i < 4; i++) {
                spawn = &g_BattleEffectSlots[BattleEffectRegister((void (*)(void))func_801B1EE0)];
                spawn->Pos.vx = effect->Pos.vx;
                spawn->Pos.vy = effect->Pos.vy;
                spawn->Pos.vz = effect->Pos.vz;
                spawn->Velocity.vy = ratan2(effect->Velocity.vx - effect->Pos.vx, effect->Velocity.vz - effect->Pos.vz);
                spawn->unk18 = distance;
                spawn->Rotation = i;
                spawn->Scale = (distance * 0x1500) / 2800;
            }
        }
        if (effect->AnimationFrame == 45) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B162C)];
            BattleGetPartPosition(effect->FrameIndex, g_BattleModels[effect->FrameIndex].boneIndices[0], &spawn->Pos);
            func_800BBA84(0x188, effect->FrameIndex, 0);
        }
        if ((u32)((u16)effect->AnimationFrame - 45) < 12) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B12E8)];
            BattleGetPartPosition(effect->FrameIndex, g_BattleModels[effect->FrameIndex].boneIndices[0], &spawn->Pos);
            spawn->Pos.vx = (s16)(spawn->Pos.vx - 600) + rand() % 1200;
            spawn->Pos.vy = (s16)(spawn->Pos.vy - 600) + rand() % 1200;
            spawn->Pos.vz = (s16)(spawn->Pos.vz - 600) + rand() % 1200;
            spawn->Rotation = rand() % 3;
            spawn->Scale = ((rand() % 3) << 11) + 0x1000;
            angle = rand() % 0x1000;
            velocity.vx = (u32)(rcos(angle) * 15) >> 10;
            velocity.vy = (u32)(rsin(angle) * 15) >> 10;
            velocity.vz = 0;
            angles.vx = angles.vz = 0;
            angles.vy = rand() % 0x1000;
            RotMatrixYXZ(&angles, &rotation);
            rotation.t[0] = rotation.t[1] = rotation.t[2] = 0;
            SetRotMatrix(&rotation);
            SetTransMatrix(&rotation);
            RotTransSV(&velocity, &spawn->Velocity, &flag);
        }
        if (effect->AnimationFrame == 55) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B1B98)];
            BattleGetPartPosition(effect->FrameIndex, g_BattleModels[effect->FrameIndex].boneIndices[0], &spawn->Pos);
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B17A4)];
            BattleGetPartPosition(effect->FrameIndex, g_BattleModels[effect->FrameIndex].boneIndices[0], &spawn->Pos);
            spawn->Pos.vy -= 1400;
            func_800BBA84(0x13C, effect->FrameIndex, 0);
        }
        if (effect->AnimationFrame == 85) {
            func_800D5774(effect->FrameIndex);
            func_800BBA84(0x189, effect->FrameIndex, 0);
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 100) {
            effect->StartFrame = -1;
            BattleFixedPointRampUpdateInit(0, 10);
        }
    }
}

void func_801B2240(void);
void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* m);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
extern MATRIX D_801CD84C;

void func_801B27FC(s32 targetMask, s32 callbackArg) {
    SVECTOR delta;
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B2240)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->Pos);
    BattleGetPartPosition(targetMask, g_BattleModels[targetMask].boneIndices[0], &effect->Velocity);
    effect->FrameIndex = targetMask;
    delta.vx = effect->Velocity.vx - effect->Pos.vx;
    delta.vy = effect->Velocity.vy - effect->Pos.vy;
    delta.vz = effect->Velocity.vz - effect->Pos.vz;
    BattleMatrixFromDirection(&delta, &D_801CD84C);
    func_800BBA84(0x62, callbackArg, 0);
}

void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_801B18D0(void);
void func_801B27FC(s32 targetMask, s32 callbackArg);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B29BC[];

void func_801B2914(s32 targetMask, s32 callbackArg) {
    s32 unused[2]; // 8 bytes of frame that the function never uses

    BattleEffectRegister(func_801B1160);
    BattleSetLoadTimToVram(D_801B29BC, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B27FC);
    D_800F5B72 = 0;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    BattleFixedPointRampUpdateInit(0x1000, 0xA);
    func_800BBA84(0x62, callbackArg, 0x40);
    func_801B18D0();
}
