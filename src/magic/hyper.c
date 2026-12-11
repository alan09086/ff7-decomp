//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include "choco0.h"
#include <libc.h>

#include <psxsdk/inline_c.h>

typedef struct {
    s32 vertexCount;
    SVECTOR vertices[114];
} HyperMorphModel;
extern HyperMorphModel D_801CE7FC;
extern HyperMorphModel D_801CF720;
extern s32 D_801CE0C0[];
extern SVECTOR D_801D1468[];
extern SVECTOR D_801D17F8[];
extern SVECTOR D_801D1B88[];
extern SVECTOR D_801D1F18[];
extern VECTOR D_801D471C;
extern SVECTOR D_801D472C;
extern ModelRenderDesc D_801D4734;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ char pad14[0xC];
} BoostSpriteData;
extern s16 D_801D46DE;
extern VECTOR D_801D46E4;
extern s32 D_801D22AC;
extern u16 D_801D46B0[2];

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
extern u8 D_801D4780[2][0xC000];
extern void* D_801EC780;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ union {
        SVECTOR Pos;
        struct {
            s16 Radius;
            s16 Yaw;
            s16 unk10;
            s16 unk12;
        } Orbit;
    } u;
    /* 0x14 */ s16 RadiusStep;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 Scale;
    /* 0x1A */ s16 FrameIndex;
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern void* D_80163C74;
extern s32 D_801D2374;
extern u16 D_801D46A4[2];
extern SVECTOR D_801D46B4;
extern ModelRenderDesc D_801D46BC;
extern s32* D_801D46CC[];

extern JinraiData g_BattleEffectSlots[];

extern SVECTOR D_801EC790;
extern s16 D_801D4778[];
extern s16 D_801EC784;
void func_801B179C(void);
void func_801B1AC0(void);

void func_801B254C(s32 targetMask, s32 callbackArg);
extern EffectModel D_801D2440;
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

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B254C(targetMask, callbackArg);
    return &D_801D2440;
}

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

extern SVECTOR D_801EC7A0[0xB0];
extern SVECTOR D_801ECD20[0xB0];

void func_801B1160(void) {
    s16 i;
    s16 speed;
    s16 angle;
    SVECTOR* pos;

    i = 0;
    do {
        speed = rand() % 200;
        angle = rand() % 0x1000;
        pos = &D_801EC7A0[i];
        pos->vz = 0;
        pos->vy = 0;
        D_801EC7A0[i].vx = 0;
        D_801ECD20[i].vx = (rcos(angle) * speed) >> 12;
        D_801ECD20[i].vz = (rsin(angle) * speed) >> 12;
        D_801ECD20[i].vy = (-rand() % 100) - 100;
        i++;
    } while (i < 0xB0);
}

void func_801B12E8(void) {
    s16 i;

    i = 0;
    do {
        D_801EC7A0[i].vx += D_801ECD20[i].vx;
        D_801EC7A0[i].vy += D_801ECD20[i].vy;
        D_801EC7A0[i].vz += D_801ECD20[i].vz;
        D_801ECD20[i].vy += 0x14;
        if (D_801EC7A0[i].vy > 0) {
            D_801EC7A0[i].vy = 0;
            D_801ECD20[i].vy = -D_801ECD20[i].vy;
        }
        i++;
    } while (i < 0xB0);
}

static void func_801B1424(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EC780 = D_801D4780[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B1490(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801D46A4[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D46A4 - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D2374) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B1548(void) {
    BoostSpriteData* effect;
    SpriteRenderDesc* desc;

    effect = (BoostSpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801D46B0[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D46B0 - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D22AC) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1630(void) {
    MATRIX worldMatrix;
    MATRIX viewMatrix;
    VECTOR scale;
    JinraiData* effect;
    ModelRenderDesc* desc;
    s16* colorSlot;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801D46B4, &worldMatrix);
    scale.vx = scale.vy = scale.vz = effect->AnimationFrame * 0x4B0;
    ScaleMatrix(&worldMatrix, &scale);
    worldMatrix.t[0] = (s32)effect->SourcePos.vx;
    worldMatrix.t[1] = (s32)effect->SourcePos.vy;
    worldMatrix.t[2] = (s32)effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &worldMatrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    SetFarColor(0, 0, 0);
    colorSlot = &D_801D46BC.color;
    desc = (ModelRenderDesc*)((u8*)colorSlot - 0xA);
    desc->color = effect->AnimationFrame * 0xC8;
    desc->model = D_801D46CC[effect->FrameIndex];
    D_801EC780 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801EC780);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B179C(void) {
    MATRIX worldMatrix;
    MATRIX viewMatrix;
    SVECTOR rotation;
    JinraiData* effect;
    s32* scale;
    s16 frame;
    s16 frameOffset;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame >= 0x14) {
        frameOffset = (frame - 0x14) * 0xC8;
    } else {
        frameOffset = 0;
    }
    ((ModelRenderDesc*)((u8*)&D_801D46DE - 10))->color = frameOffset;
    rotation.vx = (u16)effect->u.Pos.vx + (((s32)(rsin(effect->AnimationFrame << 9) << 6) >> 0xC) * effect->FrameIndex);
    rotation.vy = (u16)effect->u.Pos.vy;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &worldMatrix);
    scale = &D_801D46E4.vy;
    *scale = (s32)effect->Scale;
    ScaleMatrix(&worldMatrix, (VECTOR*)(scale - 1));
    worldMatrix.t[0] = (s32)effect->SourcePos.vx;
    worldMatrix.t[1] = (s32)effect->SourcePos.vy;
    worldMatrix.t[2] = (s32)effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &worldMatrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    SetFarColor(0, 0, 0);
    D_801EC780 = func_800D29D4((ModelRenderDesc*)((u8*)&D_801D46DE - 10), (u32**)g_cDb->unk70, 0xC, D_801EC780);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x14) {
            effect->Scale = (u16)effect->Scale + 0x78;
        }
        effect->u.Pos.vy = (u16)effect->u.Pos.vy + (u16)effect->RadiusStep;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x28) {
            effect->StartFrame = -1;
        }
    }
}

MATRIX* RotMatrixX(long r, MATRIX* m);
void* func_801B0028(
    ModelRenderDesc* desc, u_long** ot, s32 otLen, void* prim, SVECTOR* offsets, MATRIX* view, MATRIX* local);
extern s16 D_801D46FE;
extern VECTOR D_801D4704;
extern SVECTOR D_801D4714;

void func_801B1958(void) {
    MATRIX worldMatrix;
    MATRIX rotMatrix;
    MATRIX viewMatrix;
    JinraiData* effect;
    s16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D4714, &worldMatrix);
    ScaleMatrix(&worldMatrix, &D_801D4704);
    worldMatrix.t[0] = (s32)effect->SourcePos.vx;
    worldMatrix.t[1] = (s32)effect->SourcePos.vy;
    worldMatrix.t[2] = (s32)effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &worldMatrix, &viewMatrix);
    RotMatrixYXZ(&D_801D4714, &rotMatrix);
    RotMatrixX(effect->AnimationFrame << 8, &rotMatrix);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801D46FE;
    *frameSlot = 0x80 - (effect->AnimationFrame * 6);
    D_801EC780 = func_801B0028(
        (ModelRenderDesc*)((u8*)frameSlot - 0xA), g_cDb->unk70, 12, D_801EC780, D_801EC7A0, &viewMatrix, &rotMatrix);
    if (D_80062D98 == 0) {
        func_801B12E8();
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1AC0(void) {
    MATRIX worldMatrix;
    MATRIX unusedMatrix;
    MATRIX viewMatrix;
    JinraiData* effect;
    JinraiData* child;
    s16 i;
    s16 frame;
    SVECTOR* source;
    SVECTOR* destination;
    SVECTOR* vertex;
    SVECTOR* sourceVertices;
    SVECTOR* vertices;
    SVECTOR* destinationVertices;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D472C, &worldMatrix);
    D_801D471C.vx = D_801D471C.vy = D_801D471C.vz = effect->AnimationFrame * 200 + 0x2000;
    ScaleMatrix(&worldMatrix, &D_801D471C);
    worldMatrix.t[0] = effect->SourcePos.vx;
    worldMatrix.t[1] = effect->SourcePos.vy;
    worldMatrix.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &worldMatrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    SetFarColor(0, 0, 0);
    D_801D4734.model = (s32*)&D_801CE7FC;
    D_801EC780 = func_800D29D4(&D_801D4734, g_cDb->unk70, 12, D_801EC780);
    D_801D4734.model = (s32*)&D_801CF720;
    D_801EC780 = func_800D29D4(&D_801D4734, g_cDb->unk70, 12, D_801EC780);
    D_801D4734.model = D_801CE0C0;
    D_801EC780 = func_800D29D4(&D_801D4734, g_cDb->unk70, 12, D_801EC780);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        sourceVertices = D_801D1468;
        destinationVertices = D_801D17F8;
        vertices = D_801CE7FC.vertices;
        i = 0;
        do {
            source = &sourceVertices[i];
            destination = &destinationVertices[i];
            vertex = &vertices[i];
            vertex->vx = source->vx + (destination->vx - source->vx) * frame / 20;
            vertex->vy = source->vy + (destination->vy - source->vy) * frame / 20;
            vertex->vz = source->vz + (destination->vz - source->vz) * frame / 20;
            i++;
        } while (i < 114);
        sourceVertices = D_801D1B88;
        destinationVertices = D_801D1F18;
        vertices = D_801CF720.vertices;
        i = 0;
        for (; i < 114; i++) {
            source = &sourceVertices[i];
            destination = &destinationVertices[i];
            vertex = &vertices[i];
            vertex->vx = source->vx + (destination->vx - source->vx) * frame / 20;
            vertex->vy = source->vy + (destination->vy - source->vy) * frame / 20;
            vertex->vz = source->vz + (destination->vz - source->vz) * frame / 20;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1958)];
            child->SourcePos.vx = effect->SourcePos.vx;
            child->SourcePos.vy = effect->SourcePos.vy;
            child->SourcePos.vz = effect->SourcePos.vz;
            func_800BBA84(0x98, effect->CallbackArg, 0);
            effect->StartFrame = -1;
        }
    }
}

void BattleMatrixFromDirection(SVECTOR* direction, MATRIX* matrix);
MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);
extern VECTOR D_801D4750;
extern SVECTOR D_801D4760;
extern ModelRenderDesc D_801D4768;
extern SVECTOR D_801EC798;

void func_801B1EA4(void) {
    MATRIX worldMatrix;
    MATRIX viewMatrix;
    MATRIX dirMatrix;
    s32 unused[2]; // 8 bytes of frame that the function never uses
    JinraiData* effect;
    s16 callbackArg;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    callbackArg = effect->CallbackArg;
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[7], &effect->SourcePos);
    BattleMatrixFromDirection(&D_801EC798, &dirMatrix);
    RotMatrixYXZ(&D_801D4760, &worldMatrix);
    MulMatrix0(&dirMatrix, &worldMatrix, &worldMatrix);
    ScaleMatrix(&worldMatrix, &D_801D4750);
    worldMatrix.t[0] = (s32)effect->SourcePos.vx;
    worldMatrix.t[1] = (s32)effect->SourcePos.vy;
    worldMatrix.t[2] = (s32)effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &worldMatrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    SetFarColor(0, 0, 0);
    D_801EC780 = func_800D29D4(&D_801D4768, g_cDb->unk70, 12, D_801EC780);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 6) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B2014(void) {
    s32 unusedBefore[2]; // The original frame reserves eight bytes before pos.
    SVECTOR pos;
    s32 unusedAfter[2]; // The original frame reserves eight bytes after pos.
    JinraiData* effect;
    JinraiData* slot;
    s16 i;
    s16 angle;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        BattleGetPartPosition(effect->CallbackArg, g_BattleModels[effect->CallbackArg].boneIndices[0], &pos);
        D_801EC798.vx = pos.vx - D_801EC790.vx;
        D_801EC798.vy = pos.vy - D_801EC790.vy;
        D_801EC798.vz = pos.vz - D_801EC790.vz;
        D_801EC790.vx = pos.vx;
        D_801EC790.vy = pos.vy;
        D_801EC790.vz = pos.vz;
        if (effect->AnimationFrame == 28) {
            func_800BBA84(0x30, effect->CallbackArg, 0);
        }
        if (effect->AnimationFrame == 54) {
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B1EA4)];
            slot->CallbackArg = effect->CallbackArg;
            func_800BBA84(0xD4, effect->CallbackArg, 0);
        }
        if (effect->AnimationFrame == 60) {
            BattleGetPartPosition(
                effect->CallbackArg, g_BattleModels[effect->CallbackArg].boneIndices[0], &effect->SourcePos);
            effect->SourcePos.vy = 0;
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B1630)];
            slot->SourcePos.vx = effect->SourcePos.vx;
            slot->SourcePos.vy = effect->SourcePos.vy;
            slot->SourcePos.vz = effect->SourcePos.vz;
            slot->FrameIndex = 0;
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B1490)];
            slot->SourcePos.vx = effect->SourcePos.vx;
            slot->SourcePos.vy = effect->SourcePos.vy;
            slot->SourcePos.vz = effect->SourcePos.vz;
            for (i = 0; i < 8; i++) {
                slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B179C)];
                slot->SourcePos.vx = effect->SourcePos.vx;
                slot->SourcePos.vy = effect->SourcePos.vy;
                slot->SourcePos.vz = effect->SourcePos.vz;
                slot->u.Orbit.Radius = 0x200 + ((i / 4) << 8);
                slot->u.Orbit.Yaw = i * 0x400;
                slot->RadiusStep = 0x100;
                slot->Scale = 1000;
                slot->FrameIndex = (i / 4) * 2 - 1;
            }
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B1AC0)];
            slot->SourcePos.vx = effect->SourcePos.vx;
            slot->SourcePos.vy = effect->SourcePos.vy;
            slot->SourcePos.vz = effect->SourcePos.vz;
            func_800BBA84(0x98, effect->CallbackArg, 0);
        }
        if ((u32)((u16)effect->AnimationFrame - 60) < 6) {
            if (!(effect->AnimationFrame & 1)) {
                slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B1630)];
                slot->SourcePos.vx = effect->SourcePos.vx;
                slot->SourcePos.vy = effect->SourcePos.vy;
                slot->SourcePos.vz = effect->SourcePos.vz;
                slot->SourcePos.vy += D_801D4778[(effect->AnimationFrame - 60) / 2];
                slot->FrameIndex = 1;
            }
        }
        if ((u32)((u16)effect->AnimationFrame - 60) < 20) {
            for (i = 0; i < 3; i++) {
                angle = rand() % 0x1000;
                slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B1548)];
                slot->SourcePos.vx = effect->SourcePos.vx;
                slot->SourcePos.vy = effect->SourcePos.vy;
                slot->SourcePos.vz = effect->SourcePos.vz;
                slot->u.Pos.vx = (u32)(rsin(angle) * 75) >> 10;
                slot->u.Pos.vz = (u32)(rcos(angle) * 75) >> 10;
                slot->u.Pos.vy = -rand() % 100;
            }
        }
        if (effect->AnimationFrame == 80) {
            for (i = 0; i < 10; i++) {
                if ((D_801EC784 >> i) & 1) {
                    func_800D5774(i);
                }
            }
            func_800BBA84(0xFA, effect->CallbackArg, 0);
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 100) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1160(void);
void func_801B2014(void);
extern u_long D_801B25E8[];
extern SVECTOR D_801EC788;

void func_801B254C(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B1424);
    BattleSetLoadTimToVram(D_801B25E8, 0, 0, 0);
    D_801EC784 = (s16)targetMask;
    BattleEntityGetCenter(targetMask, &D_801EC788);
    g_BattleEffectSlots[BattleEffectRegister(func_801B2014)].CallbackArg = (s16)callbackArg;
    func_801B1160();
}
