//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

#include "magic.h"
#include <psxsdk/inline_c.h>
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

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} SekiParticle;

void func_801B1A58(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B1A58(targetMask, callbackArg); }

void* func_801B0020(
    ModelRenderDesc* desc, u_long** ot, s32 otLen, void* prim, SekiParticle* particles, MATRIX* view, MATRIX* local) {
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

extern ModelRenderDesc D_801B9DC4;
extern VECTOR D_801B9DD4;
extern SVECTOR D_801B9DE4;
extern SVECTOR D_801B9DEC;
void* func_801B0020(
    ModelRenderDesc* desc, u_long** ot, s32 otLen, void* prim, SekiParticle* particles, MATRIX* view, MATRIX* local);

extern SekiParticle D_801B9DF4[];
extern SVECTOR D_801B9E94[];

void func_801B1158(void) {
    MATRIX matrix;
    SVECTOR rot;
    SVECTOR translation;
    s16 i;

    i = 0;
    do {
        D_801B9DF4[i].unk0 = D_801B9DF4[i].unk2 = D_801B9DF4[i].unk4 = 0;
        translation.vx = 0;
        translation.vy = 0;
        translation.vz = 0x258;
        rot.vx = rand();
        rot.vy = rand();
        rot.vz = 0;
        RotMatrixYXZ(&rot, &matrix);
        ApplyMatrixSV(&matrix, &translation, &D_801B9E94[i]);
        i++;
    } while (i < 0x14);
}

void func_801B1214(void) {
    s16 i;

    i = 0;
    do {
        D_801B9DF4[i].unk0 += D_801B9E94[i].vx;
        D_801B9DF4[i].unk2 += D_801B9E94[i].vy;
        D_801B9DF4[i].unk4 += D_801B9E94[i].vz;
        i++;
    } while (i < 0x14);
}

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR unk4;
    /* 0x0C */ SVECTOR unkC;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} SekiData; // size:0x20

extern u8 D_801B9F34[2][0x4000];
extern void* D_801C1F34;
extern s16 g_BattleEffectCount;
extern s16 g_BattleEffectCursor;
extern SekiData g_BattleEffectSlots[];

void func_801B12E0(void) {
    SekiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801C1F34 = D_801B9F34[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

extern s32 D_801B9CF4;
extern u16 D_801B9DC0;

void func_801B1340(void) {
    SekiData* effect;
    u16* frameSlot;
    s32 scaled;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->unk4, 0x2000, 0);
    frameSlot = &D_801B9DC0;
    *frameSlot = (u16)effect->AnimationFrame;
    D_801C1F34 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801C1F34);
    if (D_80062D98 == 0) {
        scaled = effect->unkC.vx * 0xC0;
        if (scaled < 0) {
            scaled += 0xFF;
        }
        effect->unkC.vx = scaled >> 8;
        scaled = effect->unkC.vy * 0xC0;
        if (scaled < 0) {
            scaled += 0xFF;
        }
        effect->unkC.vy = scaled >> 8;
        scaled = effect->unkC.vz * 0xC0;
        if (scaled < 0) {
            scaled += 0xFF;
        }
        effect->unkC.vz = scaled >> 8;
        effect->unk4.vx += effect->unkC.vx;
        effect->unk4.vy += effect->unkC.vy;
        effect->unk4.vz += effect->unkC.vz;
        effect->AnimationFrame += 1;
        if (effect->AnimationFrame == D_801B9CF4) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1498(void) {
    MATRIX local;
    MATRIX rotation;
    MATRIX view;
    SekiData* effect;
    s32 fadeFrame;
    s16 nextFrame;
    s16 frame;
    s32* flags;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0x14) {
        D_801B9DE4.vx = -frame * 0x80;
        RotMatrixYXZ(&D_801B9DE4, &local);
        ScaleMatrix(&local, &D_801B9DD4);
        local.t[0] = (s32)effect->unk4.vx;
        local.t[1] = effect->unk4.vy - ((s32)(rsin(effect->AnimationFrame * 0x66) * 0x7D0) >> 0xC);
        local.t[2] = (s32)effect->unk4.vz;
        CompMatrix(&g_BattleWorldView.m, &local, &view);
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        D_801C1F34 = func_800D29D4(&D_801B9DC4, g_cDb->unk70, 0xC, D_801C1F34);
    } else {
        fadeFrame = (s16)(frame - 0x14);
        flags = &D_801B9DC4.flags;
        *flags = 8;
        D_801B9DC4.color = 0x80 - (fadeFrame * 0x10);
        RotMatrixYXZ(&D_801B9DE4, &local);
        ScaleMatrix(&local, &D_801B9DD4);
        local.t[0] = (s32)effect->unk4.vx;
        local.t[1] = (s32)effect->unk4.vy;
        local.t[2] = (s32)effect->unk4.vz;
        CompMatrix(&g_BattleWorldView.m, &local, &view);
        D_801B9DEC.vx = fadeFrame << 8;
        RotMatrixYXZ(&D_801B9DEC, &rotation);
        D_801C1F34 =
            func_801B0020((ModelRenderDesc*)(flags - 1), g_cDb->unk70, 0xC, D_801C1F34, D_801B9DF4, &view, &rotation);
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x14) {
            effect->unk4.vx = (u16)effect->unk4.vx + (u16)effect->unkC.vx;
            effect->unk4.vy = (u16)effect->unk4.vy + (u16)effect->unkC.vy;
            effect->unk4.vz = (u16)effect->unk4.vz + (u16)effect->unkC.vz;
        } else {
            func_801B1214();
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x1C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1498(void);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);

void func_801B173C(void) {
    SVECTOR offset;
    SVECTOR rot;
    MATRIX matrix;
    SekiData* effect;
    SekiData* particle;
    s16 i;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B1498)];
            particle->unk4.vx = (u16)effect->unk4.vx;
            particle->unk4.vy = (u16)effect->unk4.vy;
            particle->unk4.vz = (u16)effect->unk4.vz;
            particle->unkC.vx = (effect->unkC.vx - effect->unk4.vx) / 20;
            particle->unkC.vy = (effect->unkC.vy - effect->unk4.vy) / 20;
            particle->unkC.vz = (effect->unkC.vz - effect->unk4.vz) / 20;

            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B1340)];
            particle->unk4.vx = (u16)effect->unk4.vx;
            particle->unk4.vy = (u16)effect->unk4.vy;
            particle->unk4.vz = (u16)effect->unk4.vz;
            particle->unkC.vx = 0;
            particle->unkC.vy = -0x50;
            particle->unkC.vz = 0;
        }
        if (effect->AnimationFrame == 0x14) {
            i = 0;
            do {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B1340)];
                particle->unk4.vx = (u16)effect->unkC.vx;
                particle->unk4.vy = (u16)effect->unkC.vy;
                particle->unk4.vz = (u16)effect->unkC.vz;
                offset.vx = 0;
                offset.vy = 0;
                offset.vz = 0x190;
                rot.vx = rand();
                rot.vy = rand();
                rot.vz = 0;
                RotMatrixYXZ(&rot, &matrix);
                ApplyMatrixSV(&matrix, &offset, &particle->unkC);
                i++;
            } while (i < 10);
            func_800D5774((u32)effect->unk1C);
            func_800BBA84(0x14U, (s32)effect->unk1C, 0);
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B173C(void);

void func_801B198C(s32 arg0, s32 arg1) {
    SekiData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B173C)];
    BattleGetPartPosition(arg1, g_BattleModels[arg1].boneIndices[15], &effect->unk4);
    BattleGetPartPosition(arg0, g_BattleModels[arg0].boneIndices[10], &effect->unkC);
    effect->unk1E = (s16)arg1;
    effect->unk1C = (s16)arg0;
}

void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B1158(void);
void func_801B198C(s32 arg0, s32 arg1);
extern u_long D_801B1ADC[];

void func_801B1A58(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B12E0);
    BattleSetLoadTimToVram(D_801B1ADC, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B198C);
    func_800BBA84(0x163, callbackArg, 0);
    func_801B1158();
}
