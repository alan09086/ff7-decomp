//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include <psxsdk/inline_o.h>

extern DB g_db[2];
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} TitanTranslation;
extern TitanTranslation D_801D3828;
extern TitanTranslation D_801D3848;
extern MATRIX D_801D3D8C;
extern ModelRenderDesc D_801D3804;
extern s32* D_8016209C;
extern DR_ENV D_801D3A08;
extern POLY_FT4 D_801D3854;
extern TILE D_801D387C;
extern DR_AREA D_801D3A48;
extern DR_OFFSET D_801D3A54;
extern u16 D_801D3A60[2];
void* func_801B0068(ModelRenderDesc* desc, u_long* ot, s32 otLen, void* prim);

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
    /* 0x28 */ s16 Curve;
} MagicCameraPath; // size:0x2C

extern MagicCameraPath D_801D39A8;
extern MagicCameraPath D_801D39D4;
extern MagicCameraPath* D_801D3A00;
extern MagicCameraPath* D_801D3A04;
extern s16 D_80162084;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;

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
    /* 0x18 */ u8 rotation[3];
    /* 0x1B */ char pad1B;
    /* 0x1C */ u8 rotationStep[3];
    /* 0x1F */ char pad1F;
} Choco0Data; // size:0x20

typedef struct {
    s32 size;
    SVECTOR points[1];
} TitanPointCloud;

extern s32 D_801D3DB0;
extern SVECTOR D_801D3DB4[];
extern TitanPointCloud D_801C06A8;
extern s32 D_801D3930;
extern s32 D_801D3934[1];
extern s32 D_801D3938[1];
extern Choco0Data g_BattleEffectSlots[];

void func_801B1B50(void);

extern s16 D_801D3E04[2];
extern void* D_80163C74;
extern u8 D_801C0A2C[];
extern u16 D_801D389C[2];
extern SpriteRenderDesc D_801D38E0;
extern SVECTOR D_801D38EC;
extern u8 D_801C0AF4[];

extern EffectModel D_801C0EC8;

typedef struct {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
} TitanSlot;

typedef struct {
    s16 count;
    s16 pad;
} TitanTable;

typedef struct {
    s16 recordOffset;
    u8 pad02[14];
} TitanIndexA;

typedef struct {
    s16 recordOffset;
    u8 pad02[18];
} TitanIndexB;

typedef struct {
    u16 unk00;
    u16 unk02;
    u16 unk04;
} TitanRecord;

extern SVECTOR D_801BD4AC[];
extern SVECTOR D_801BE294[];
extern SVECTOR D_801D3A64[];
extern MATRIX D_801D38C0;
extern ModelRenderDesc D_801D38A0;
extern ModelRenderDesc D_801D38B0;
extern TitanSlot D_801D3E18[];
void* func_801B0830(
    ModelRenderDesc* desc, u_long* orderingTable, s32 depth, void* buffer, MATRIX* matrix, TitanSlot* slots);
extern TitanSlot D_801D5624[];
extern ModelRenderDesc D_801D393C;
extern ModelRenderDesc D_801D394C;
extern SVECTOR D_801D395C;
extern MATRIX D_801D3964;
void func_801B391C(void);
void* func_801B0E64(
    ModelRenderDesc* desc, u_long* orderingTable, s32 depth, void* buffer, MATRIX* matrix, TitanSlot* slots);

extern s32 D_801BF654;
extern u8 D_801BF658[];

extern u_long D_801B5468[];
extern u_long D_801D399C[];
extern RECT D_801D39A0;
extern s32 D_801D3DAC;
extern SVECTOR D_801D35B4;
extern s16 D_801D35CC[];
extern s16 D_801D36D8[];
extern s16 D_801517B4;
extern u8 D_800F8380;
void BattleEnqueueLoadImage(RECT* rect, u_long* ptr);
void func_801B4CC4(void);
void func_801B4910(void);
void func_801B2D88(SVECTOR* position, SVECTOR* size);
extern SVECTOR D_801D3984;
extern SVECTOR D_801D398C;
extern SVECTOR D_801D3994;

void func_801B5190(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0040(s32 targetMask, s32 callbackArg) {
    func_801B5190(targetMask, callbackArg);
    return &D_801C0EC8;
}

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

void* func_801B0068(ModelRenderDesc* desc, u_long* ot, s32 otLen, void* prim) {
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

typedef struct {
    SVECTOR Vertices[4];
    SVECTOR Center;
} TitanRenderScratch;

// Vertex indices are byte offsets into the model's SVECTOR block.
typedef struct {
    /* 0x00 */ s16 vertex[3];
    /* 0x06 */ s16 grey;
    /* 0x08 */ u32 uv0Clut;
    /* 0x0C */ u16 uv1;
    /* 0x0E */ u16 uv2;
} TitanTexTri; // size:0x10

extern VECTOR D_801D35BC;

void* func_801B0830(
    ModelRenderDesc* desc, u_long* orderingTable, s32 depth, void* buffer, MATRIX* matrix, TitanSlot* slots) {
    TitanRenderScratch* scratch;
    MATRIX* localMatrix;
    SVECTOR** source;
    u8* modelData;
    u8* entry;
    POLY_FT3* poly;
    s32 flags;
    s32 z;
    s32 color;
    s32 i;
    s32 count;
    s32 j;
    u16 tpage;

    scratch = (TitanRenderScratch*)0x1F800200;
    localMatrix = (MATRIX*)0x1F800228;
    source = (SVECTOR**)0x1F800248;
    modelData = (u8*)desc->model + 4;
    entry = modelData + *(s32*)desc->model;
    count = *(s16*)entry;
    entry += 2;
    tpage = (*(u16*)entry & 0x19F) | desc->tpage;
    entry += 2;
    source[0] = (SVECTOR*)(modelData + ((TitanTexTri*)entry)->vertex[0]);
    source[1] = (SVECTOR*)(modelData + ((TitanTexTri*)entry)->vertex[1]);
    source[2] = (SVECTOR*)(modelData + ((TitanTexTri*)entry)->vertex[2]);
    poly = buffer;
    for (i = 0; i < count; i++) {
        scratch->Center.vx = (source[0]->vx + source[1]->vx + source[2]->vx) / 3;
        scratch->Center.vy = (source[0]->vy + source[1]->vy + source[2]->vy) / 3;
        scratch->Center.vz = (source[0]->vz + source[1]->vz + source[2]->vz) / 3;
        for (j = 0; j < 3; j++) {
            scratch->Vertices[j].vx = source[j]->vx - scratch->Center.vx;
            scratch->Vertices[j].vy = source[j]->vy - scratch->Center.vy;
            scratch->Vertices[j].vz = source[j]->vz - scratch->Center.vz;
        }
        RotMatrixYXZ((SVECTOR*)&slots->unk14, localMatrix);
        localMatrix->t[0] = scratch->Center.vx + slots->unk04;
        localMatrix->t[1] = scratch->Center.vy + slots->unk06;
        localMatrix->t[2] = scratch->Center.vz + slots->unk08;
        if (localMatrix->t[1] > 0) {
            slots->unk0C = 0;
            slots->unk0E = 0;
            localMatrix->t[1] = 0;
        }
        ScaleMatrix(localMatrix, &D_801D35BC);
        gte_SetRotMatrix(matrix);
        gte_ldclmv(&localMatrix->m[0][0]);
        gte_rtir();
        gte_stclmv(&localMatrix->m[0][0]);
        gte_ldclmv(&localMatrix->m[0][1]);
        gte_rtir();
        gte_stclmv(&localMatrix->m[0][1]);
        gte_ldclmv(&localMatrix->m[0][2]);
        gte_rtir();
        gte_stclmv(&localMatrix->m[0][2]);
        gte_SetTransMatrix(matrix);
        gte_ldlv0(localMatrix->t);
        gte_rtv0tr();
        gte_stlvl(localMatrix->t);
        gte_SetRotMatrix(localMatrix);
        gte_SetTransMatrix(localMatrix);
        gte_ldv3(&scratch->Vertices[0], &scratch->Vertices[1], &scratch->Vertices[2]);
        gte_rtpt();
        source[0] = (SVECTOR*)(modelData + ((TitanTexTri*)entry)[1].vertex[0]);
        source[1] = (SVECTOR*)(modelData + ((TitanTexTri*)entry)[1].vertex[1]);
        source[2] = (SVECTOR*)(modelData + ((TitanTexTri*)entry)[1].vertex[2]);
        gte_stflg(&flags);
        if (!(flags & 0x60000) && slots->unk00 < 0x1000) {
            gte_avsz3();
            poly->tag = 0x07000000;
            PSYZ_TAG_WORD(poly, 0x07000000);
            gte_stotz(&z);
            addPrim(OT_ENTRY(orderingTable, z >> (14 - depth)), poly);
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            *(u32*)&poly->u0 = ((TitanTexTri*)entry)->uv0Clut;
            *(u16*)&poly->u1 = ((TitanTexTri*)entry)->uv1;
            *(u16*)&poly->u2 = ((TitanTexTri*)entry)->uv2;
            poly->tpage = tpage;
            color =
                ((TitanTexTri*)entry)->grey | (((TitanTexTri*)entry)->grey << 16 | ((TitanTexTri*)entry)->grey << 8);
            if (slots->unk00 < 0x800) {
                *(u32*)&poly->r0 = color | 0x24000000;
            } else {
                gte_ldrgb(&color);
                gte_lddp((u16)slots->unk00);
                gte_dpcs();
                gte_strgb(&poly->r0);
                poly->code = 0x26;
            }
            poly++;
        }
        slots++;
        entry += sizeof(TitanTexTri);
    }
    return poly;
}

void* func_801B0E64(
    ModelRenderDesc* desc, u_long* orderingTable, s32 depth, void* buffer, MATRIX* matrix, TitanSlot* slots) {
    TitanRenderScratch* scratch;
    MATRIX* localMatrix;
    SVECTOR** source;
    u8* modelData;
    u8* entry;
    POLY_FT3* tri;
    POLY_FT4* quad;
    s32 flags;
    s32 z;
    s32 color;
    s32 i;
    s32 count;
    s32 j;
    u16 tpage;

    scratch = (TitanRenderScratch*)0x1F800200;
    localMatrix = (MATRIX*)0x1F800228;
    source = (SVECTOR**)0x1F800248;
    modelData = (u8*)desc->model + 4;
    entry = modelData + *(s32*)desc->model;
    count = *(s16*)entry;
    entry += 2;
    tpage = (*(u16*)entry & 0x19F) | desc->tpage;
    entry += 2;
    source[0] = (SVECTOR*)(modelData + ((TitanTexTri*)entry)->vertex[0]);
    source[1] = (SVECTOR*)(modelData + ((TitanTexTri*)entry)->vertex[1]);
    source[2] = (SVECTOR*)(modelData + ((TitanTexTri*)entry)->vertex[2]);
    tri = buffer;
    for (i = 0; i < count; i++) {
        scratch->Center.vx = (source[0]->vx + source[1]->vx + source[2]->vx) / 3;
        scratch->Center.vy = (source[0]->vy + source[1]->vy + source[2]->vy) / 3;
        scratch->Center.vz = (source[0]->vz + source[1]->vz + source[2]->vz) / 3;
        for (j = 0; j < 3; j++) {
            scratch->Vertices[j].vx = source[j]->vx - scratch->Center.vx;
            scratch->Vertices[j].vy = source[j]->vy - scratch->Center.vy;
            scratch->Vertices[j].vz = source[j]->vz - scratch->Center.vz;
        }
        RotMatrixYXZ((SVECTOR*)&slots->unk14, localMatrix);
        localMatrix->t[0] = scratch->Center.vx + slots->unk04;
        localMatrix->t[1] = scratch->Center.vy + slots->unk06;
        localMatrix->t[2] = scratch->Center.vz + slots->unk08;
        gte_SetRotMatrix(matrix);
        gte_ldclmv(&localMatrix->m[0][0]);
        gte_rtir();
        gte_stclmv(&localMatrix->m[0][0]);
        gte_ldclmv(&localMatrix->m[0][1]);
        gte_rtir();
        gte_stclmv(&localMatrix->m[0][1]);
        gte_ldclmv(&localMatrix->m[0][2]);
        gte_rtir();
        gte_stclmv(&localMatrix->m[0][2]);
        gte_SetTransMatrix(matrix);
        gte_ldlv0(localMatrix->t);
        gte_rtv0tr();
        gte_stlvl(localMatrix->t);
        gte_SetRotMatrix(localMatrix);
        gte_SetTransMatrix(localMatrix);
        gte_ldv3(&scratch->Vertices[0], &scratch->Vertices[1], &scratch->Vertices[2]);
        gte_rtpt();
        source[0] = (SVECTOR*)(modelData + ((TitanTexTri*)entry)[1].vertex[0]);
        source[1] = (SVECTOR*)(modelData + ((TitanTexTri*)entry)[1].vertex[1]);
        source[2] = (SVECTOR*)(modelData + ((TitanTexTri*)entry)[1].vertex[2]);
        gte_stflg(&flags);
        if (!(flags & 0x60000) && slots->unk00 < 0x1000) {
            gte_avsz3();
            tri->tag = 0x07000000;
            PSYZ_TAG_WORD(tri, 0x07000000);
            gte_stotz(&z);
            addPrim(OT_ENTRY(orderingTable, z >> (14 - depth)), tri);
            gte_stsxy3(&tri->x0, &tri->x1, &tri->x2);
            *(u32*)&tri->u0 = ((TitanTexTri*)entry)->uv0Clut;
            *(u16*)&tri->u1 = ((TitanTexTri*)entry)->uv1;
            *(u16*)&tri->u2 = ((TitanTexTri*)entry)->uv2;
            tri->tpage = tpage;
            color =
                ((TitanTexTri*)entry)->grey | (((TitanTexTri*)entry)->grey << 16 | ((TitanTexTri*)entry)->grey << 8);
            if (slots->unk00 < 0x800) {
                *(u32*)&tri->r0 = color | 0x24000000;
            } else {
                gte_ldrgb(&color);
                gte_lddp((u16)slots->unk00);
                gte_dpcs();
                gte_strgb(&tri->r0);
                tri->code = 0x26;
            }
            tri++;
        }
        slots++;
        entry += sizeof(TitanTexTri);
    }
    count = *(s16*)entry;
    entry += 4;
    source[0] = (SVECTOR*)(modelData + ((ModelTexQuad*)entry)->vertex[0]);
    source[1] = (SVECTOR*)(modelData + ((ModelTexQuad*)entry)->vertex[1]);
    source[2] = (SVECTOR*)(modelData + ((ModelTexQuad*)entry)->vertex[2]);
    source[3] = (SVECTOR*)(modelData + ((ModelTexQuad*)entry)->vertex[3]);
    quad = (POLY_FT4*)tri;
    for (i = 0; i < count; i++) {
        scratch->Center.vx = (source[0]->vx + source[1]->vx + source[2]->vx + source[3]->vx) / 4;
        scratch->Center.vy = (source[0]->vy + source[1]->vy + source[2]->vy + source[3]->vy) / 4;
        scratch->Center.vz = (source[0]->vz + source[1]->vz + source[2]->vz + source[3]->vz) / 4;
        for (j = 0; j < 4; j++) {
            scratch->Vertices[j].vx = source[j]->vx - scratch->Center.vx;
            scratch->Vertices[j].vy = source[j]->vy - scratch->Center.vy;
            scratch->Vertices[j].vz = source[j]->vz - scratch->Center.vz;
        }
        RotMatrixYXZ((SVECTOR*)&slots->unk14, localMatrix);
        localMatrix->t[0] = scratch->Center.vx + slots->unk04;
        localMatrix->t[1] = scratch->Center.vy + slots->unk06;
        localMatrix->t[2] = scratch->Center.vz + slots->unk08;
        gte_SetRotMatrix(matrix);
        gte_ldclmv(&localMatrix->m[0][0]);
        gte_rtir();
        gte_stclmv(&localMatrix->m[0][0]);
        gte_ldclmv(&localMatrix->m[0][1]);
        gte_rtir();
        gte_stclmv(&localMatrix->m[0][1]);
        gte_ldclmv(&localMatrix->m[0][2]);
        gte_rtir();
        gte_stclmv(&localMatrix->m[0][2]);
        gte_SetTransMatrix(matrix);
        gte_ldlv0(localMatrix->t);
        gte_rtv0tr();
        gte_stlvl(localMatrix->t);
        gte_SetRotMatrix(localMatrix);
        gte_SetTransMatrix(localMatrix);
        gte_ldv3(&scratch->Vertices[0], &scratch->Vertices[1], &scratch->Vertices[2]);
        gte_rtpt();
        source[0] = (SVECTOR*)(modelData + ((ModelTexQuad*)entry)[1].vertex[0]);
        source[1] = (SVECTOR*)(modelData + ((ModelTexQuad*)entry)[1].vertex[1]);
        source[2] = (SVECTOR*)(modelData + ((ModelTexQuad*)entry)[1].vertex[2]);
        source[3] = (SVECTOR*)(modelData + ((ModelTexQuad*)entry)[1].vertex[3]);
        gte_stflg(&flags);
        if (!(flags & 0x60000)) {
            gte_stsxy3(&quad->x0, &quad->x1, &quad->x2);
            gte_ldv0(&scratch->Vertices[3]);
            gte_rtps();
            gte_stsxy(&quad->x3);
            gte_avsz4();
            gte_stotz(&z);
            quad->tag = 0x09000000;
            PSYZ_TAG_WORD(quad, 0x09000000);
            addPrim(OT_ENTRY(orderingTable, z >> (14 - depth)), quad);
            *(u32*)&quad->u0 = ((ModelTexQuad*)entry)->uv0Clut;
            *(u16*)&quad->u1 = ((ModelTexQuad*)entry)->uv1;
            *(u16*)&quad->u2 = ((ModelTexQuad*)entry)->uv2;
            *(u16*)&quad->u3 = ((ModelTexQuad*)entry)->uv3;
            quad->tpage = tpage;
            color = (((ModelTexQuad*)entry)->brightness << 16 | ((ModelTexQuad*)entry)->brightness << 8) |
                    ((ModelTexQuad*)entry)->brightness;
            if (slots->unk00 < 0x800) {
                *(u32*)&quad->r0 = color | 0x2C000000;
            } else {
                gte_ldrgb(&color);
                gte_lddp((u16)slots->unk00);
                gte_dpcs();
                gte_strgb(&quad->r0);
                quad->code = 0x2E;
            }
            quad++;
        }
        entry += sizeof(ModelTexQuad);
        slots++;
    }
    return quad;
}

static s32 func_801B1A24(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801D3E04[-word - 1];
    }
    return word;
}

static s32 func_801B1A60(s32 value, s32 curve) {
    const s32 original = value;
    s32 iterations;
    s32 i;

    if (curve > 0) {
        iterations = curve >> 8;
        for (i = 0; i < iterations; i++) {
            value = rsin(value / 4);
        }
    } else {
        curve = -curve;
        iterations = curve >> 8;
        value = 0x1000 - value;
        for (i = 0; i < iterations; i++) {
            value = rsin(value / 4);
        }
        value = 0x1000 - value;
    }
    iterations = (curve & 0xFF) + 1;
    value = (value * iterations + original * (0x100 - iterations)) >> 8;
    return value;
}

void func_801B1B50(void) {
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
            D_801D39A8.ActorIndex = -1;
            D_801D39D4.ActorIndex = -1;
            D_801D39A8.FramesLeft = 0;
            D_801D39D4.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801D39A8.FramesLeft == 0 || D_801D39D4.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801D3A00 = &D_801D39A8;
                D_801D3A04 = &D_801D39D4;
            } else {
                D_801D3A00 = &D_801D39D4;
                D_801D3A04 = &D_801D39A8;
            }
            D_801D3A00->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801D3A00->Opcode) {
            case CAM_OP_SET_POS:
                D_801D3A00->Pos.vx = *effect->u.camera.Script++;
                D_801D3A00->Pos.vy = *effect->u.camera.Script++;
                D_801D3A00->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801D3A00->FramesLeft = func_801B1A24(&effect->u.camera.Script);
                D_801D3A00->Step.vx = (*effect->u.camera.Script++ - D_801D3A00->Pos.vx) / D_801D3A00->FramesLeft;
                D_801D3A00->Step.vy = (*effect->u.camera.Script++ - D_801D3A00->Pos.vy) / D_801D3A00->FramesLeft;
                D_801D3A00->Step.vz = (*effect->u.camera.Script++ - D_801D3A00->Pos.vz) / D_801D3A00->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801D3A04->Pos.vx - D_801D3A00->Pos.vx;
                delta->vy = D_801D3A04->Pos.vy - D_801D3A00->Pos.vy;
                delta->vz = D_801D3A04->Pos.vz - D_801D3A00->Pos.vz;
                D_801D3A00->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801D3A00->StartPos = D_801D3A00->Pos;
                D_801D3A00->FramesLeft = func_801B1A24(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801D3A00->Step.vx = (delta->vx - D_801D3A00->Pos.vx) / D_801D3A00->FramesLeft;
                D_801D3A00->Step.vy = (delta->vy - D_801D3A00->Pos.vy) / D_801D3A00->FramesLeft;
                D_801D3A00->Step.vz = (delta->vz - D_801D3A00->Pos.vz) / D_801D3A00->FramesLeft;
                if (D_801D3A04->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801D3A04->Pos.vx + D_801D3A04->Step.vx * D_801D3A04->FramesLeft;
                    otherEnd->vy = D_801D3A04->Pos.vy + D_801D3A04->Step.vy * D_801D3A04->FramesLeft;
                    otherEnd->vz = D_801D3A04->Pos.vz + D_801D3A04->Step.vz * D_801D3A04->FramesLeft;
                } else {
                    otherEnd->vx = D_801D3A04->Pos.vx;
                    otherEnd->vy = D_801D3A04->Pos.vy;
                    otherEnd->vz = D_801D3A04->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801D3A00->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801D3A00->u.dolly.Distance) /
                    D_801D3A00->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801D3A00->FramesLeft = func_801B1A24(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801D3A00->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801D3A00->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801D3A00->Pos.vz;
                D_801D3A00->StartPos.vx = ((delta->vx - D_801D3A00->Step.vx * D_801D3A00->FramesLeft) * 2) /
                                          (D_801D3A00->FramesLeft * D_801D3A00->FramesLeft);
                D_801D3A00->StartPos.vy = ((delta->vy - D_801D3A00->Step.vy * D_801D3A00->FramesLeft) * 2) /
                                          (D_801D3A00->FramesLeft * D_801D3A00->FramesLeft);
                D_801D3A00->StartPos.vz = ((delta->vz - D_801D3A00->Step.vz * D_801D3A00->FramesLeft) * 2) /
                                          (D_801D3A00->FramesLeft * D_801D3A00->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801D3A00->FramesLeft = func_801B1A24(&effect->u.camera.Script);
                D_801D3A00->Curve = *effect->u.camera.Script++;
                D_801D3A00->u.ease.Progress = 0;
                D_801D3A00->StartPos.vx = D_801D3A00->Pos.vx;
                D_801D3A00->StartPos.vy = D_801D3A00->Pos.vy;
                D_801D3A00->StartPos.vz = D_801D3A00->Pos.vz;
                D_801D3A00->u.ease.ProgressStep = 0x1000 / D_801D3A00->FramesLeft;
                D_801D3A00->Step.vx = *effect->u.camera.Script++ - D_801D3A00->Pos.vx;
                D_801D3A00->Step.vy = *effect->u.camera.Script++ - D_801D3A00->Pos.vy;
                D_801D3A00->Step.vz = *effect->u.camera.Script++ - D_801D3A00->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801D3A00->ActorIndex = *effect->u.camera.Script++;
                if (D_801D3A00->ActorIndex == 0) {
                    D_801D3A00->ActorIndex = effect->Scale;
                }
                D_801D3A00->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801D3A00->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 9:
                D_801D3A00->FramesLeft = func_801B1A24(&effect->u.camera.Script);
                break;
            case 8:
                D_80162084 = *effect->u.camera.Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801D3A00 = &D_801D39A8;
        D_801D3A04 = &D_801D39D4;
        for (i = 0; i < 2; i++) {
            switch (D_801D3A00->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801D3A00->Step.vx += D_801D3A00->StartPos.vx;
                D_801D3A00->Step.vy += D_801D3A00->StartPos.vy;
                D_801D3A00->Step.vz += D_801D3A00->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801D3A00->Pos.vx += D_801D3A00->Step.vx;
                D_801D3A00->Pos.vy += D_801D3A00->Step.vy;
                D_801D3A00->Pos.vz += D_801D3A00->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801D3A00->StartPos.vx += D_801D3A00->Step.vx;
                D_801D3A00->StartPos.vy += D_801D3A00->Step.vy;
                D_801D3A00->StartPos.vz += D_801D3A00->Step.vz;
                D_801D3A00->u.dolly.Distance += D_801D3A00->u.dolly.DistanceStep;
                worldPos->vx = D_801D3A04->Pos.vx - D_801D3A00->StartPos.vx;
                worldPos->vy = D_801D3A04->Pos.vy - D_801D3A00->StartPos.vy;
                worldPos->vz = D_801D3A04->Pos.vz - D_801D3A00->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801D3A00->Pos.vx = D_801D3A04->Pos.vx - ((delta->vx * D_801D3A00->u.dolly.Distance) >> 12);
                D_801D3A00->Pos.vy = D_801D3A04->Pos.vy - ((delta->vy * D_801D3A00->u.dolly.Distance) >> 12);
                D_801D3A00->Pos.vz = D_801D3A04->Pos.vz - ((delta->vz * D_801D3A00->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801D3A00->u.ease.Progress += D_801D3A00->u.ease.ProgressStep;
                t = func_801B1A60(t, D_801D3A00->Curve);
                D_801D3A00->Pos.vx = D_801D3A00->StartPos.vx + ((D_801D3A00->Step.vx * t) >> 12);
                D_801D3A00->Pos.vy = D_801D3A00->StartPos.vy + ((D_801D3A00->Step.vy * t) >> 12);
                D_801D3A00->Pos.vz = D_801D3A00->StartPos.vz + ((D_801D3A00->Step.vz * t) >> 12);
                break;
            }
            D_801D3A00->FramesLeft--;
            D_801D3A00 = &D_801D39D4;
            D_801D3A04 = &D_801D39A8;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801D39A8.Opcode != 9) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801D39A8.ActorIndex == -1) {
                RotTrans(&D_801D39A8.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801D39A8.Pos, worldPos);
                if (D_801D39A8.PartIndex != -1) {
                    BattleGetPartPosition(D_801D39A8.ActorIndex, D_801D39A8.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801D39A8.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801D39A8.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801D39A8.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801D39D4.Opcode != 9) {
            if (D_801D39D4.ActorIndex == -1) {
                RotTrans(&D_801D39D4.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801D39D4.Pos, worldPos);
                if (D_801D39D4.PartIndex != -1) {
                    BattleGetPartPosition(D_801D39D4.ActorIndex, D_801D39D4.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801D39D4.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801D39D4.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801D39D4.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801D39A8.Opcode != 9) {
            g_BattleCameraPos = D_801D39A8.Pos;
        }
        if (D_801D39D4.Opcode != 9) {
            g_BattleCameraTarget = D_801D39D4.Pos;
        }
    }
}

static void func_801B2B84(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1B50)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

void func_801B2BE8(void) {
    Choco0Data* effect;
    s16 frameStep;
    s16 startFrame;
    s16* cameraOffset;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    startFrame = effect->StartFrame;
    if (startFrame != -1) {
        if ((u16)effect->AnimationFrame & 1) {
            cameraOffset = &g_BattleCameraPos.vy;
            *cameraOffset += effect->StartFrame;
            g_BattleCameraTarget.vy += (u16)effect->StartFrame;
        } else {
            cameraOffset = &g_BattleCameraPos.vy;
            *cameraOffset -= startFrame;
            g_BattleCameraTarget.vy -= (u16)effect->StartFrame;
        }
        if (D_80062D98 == 0) {
            frameStep = (u16)effect->StartFrame - (u16)effect->unk16;
            effect->StartFrame = frameStep;
            if (frameStep < 0) {
                effect->StartFrame = 0;
            }
            effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        }
    }
}

void func_801B2BE8(void);
extern Choco0Data* D_801D3800;

void func_801B2CE0(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        if (D_801D3800 == NULL) {
            D_801D3800 = &g_BattleEffectSlots[BattleEffectRegister(func_801B2BE8)];
        }
        D_801D3800->StartFrame = arg0;
        D_801D3800->unk16 = arg1;
        return;
    }
    if (D_801D3800 != NULL) {
        D_801D3800->StartFrame = -1;
        D_801D3800 = NULL;
    }
}

void func_801B2D88(SVECTOR* position, SVECTOR* size) {
    s32 offsetX;
    s32 offsetY;
    MATRIX* matrix;
    u16 width;
    u16 tileWidth;
    u16 height;
    ModelRenderDesc* drawSlot;
    s16* sizeSlot;
    u16* offsetSlot;
    DB* drawBuffer;

    if (D_801D35B4.vy == 0) {
        TitanTranslation* pos = &D_801D3828;

        pos->x = -position->vx - D_801D3D8C.t[0];
        D_801D3828.y = -position->vz - D_801D3D8C.t[2];
        D_801D3828.z = (s32)position->vy;
        matrix = (MATRIX*)((u8*)pos - 0x14);
    } else {
        TitanTranslation* pos = &D_801D3848;

        pos->x = position->vx - D_801D3D8C.t[0];
        D_801D3848.y = position->vz - D_801D3D8C.t[2];
        matrix = (MATRIX*)((u8*)pos - 0x14);
        D_801D3848.z = (s32)position->vy;
    }
    SetDrawEnv(&D_801D3A08, &g_db[g_dbIndex ^ 1].draw);
    AddPrim(&g_cDb->unk4080[1], &D_801D3A08);
    AddPrim(&g_cDb->unk4080[1], &D_801D3854);
    ReadGeomOffset(&offsetX, &offsetY);
    width = size->vz;
    height = size->pad;
    SetGeomOffset((s16)width / 2, (s16)height / 2);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    drawSlot = &D_801D3804;
    drawSlot->model = D_8016209C;
    D_80163C74 = func_801B0068(drawSlot, &g_cDb->unk4080[1], 0, D_80163C74);
    SetGeomOffset(offsetX, offsetY);
    drawBuffer = g_cDb;
    tileWidth = size->vz;
    sizeSlot = &D_801D387C.w;
    D_801D387C.w = tileWidth;
    D_801D387C.h = size->pad;
#ifdef PLATFORM_PSYZ
    // w is 0xC into a PS1 TILE and 0x10 into a native one
    AddPrim(&drawBuffer->unk4080[1], (u8*)sizeSlot - offsetof(TILE, w));
#else
    AddPrim(&drawBuffer->unk4080[1], (u8*)sizeSlot - 0xC);
#endif
    SetDrawArea(&D_801D3A48, (RECT*)size);
    AddPrim(&g_cDb->unk4080[1], &D_801D3A48);
    offsetSlot = D_801D3A60;
    *offsetSlot = (u16)size->vx;
    D_801D3A60[1] = (u16)size->vy;
    SetDrawOffset(&D_801D3A54, offsetSlot);
    AddPrim(&g_cDb->unk4080[1], &D_801D3A54);
}

void func_801B3014(void) {
    POLY_FT4* poly;
    Choco0Data* effect;

    poly = D_80163C74;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetPolyFT4(poly);
    setRGB0(poly, 0x80, 0x80, 0x80);
    setXY4(poly, 0, 0, 0x60, 0, 0, 0x80, 0x60, 0x80);
    setUV4(poly, 0, 0, 0xC0, 0, 0, 0xFF, 0xC0, 0xFF);
    poly->tpage = 0x10C;
    AddPrim(&g_cDb->unk4080[1], poly);
    D_80163C74 = poly + 1;
    effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
}

static void func_801B30F8(void) {
    Choco0Data* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, -128);
    D_801D389C[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D389C - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801C0A2C[0]) {
            effect->StartFrame = -1;
        }
    }
}

s32 rand();

void func_801B31B8(void) {
    SVECTOR* offset;
    VECTOR* rotated;
    int* flags;
    Choco0Data* effect;
    s32 radius;
    s32 angle;
    s32 i;

    rotated = (VECTOR*)0x1F800300;
    flags = (int*)0x1F800310;
    offset = (SVECTOR*)0x1F800314;
    SetRotMatrix(&D_801D3D8C);
    SetTransMatrix(&D_801D3D8C);
    i = 0;
    *(s16*)0x1F800316 = 0;
    do {
        i += 1;
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B30F8)];
        radius = (rand() % 1500) + 0x1F4;
        angle = rand() & 0xFFF;
        offset->vx = (s16)((radius * rsin(angle)) >> 0xC);
        offset->vz = (s16)((radius * rcos(angle)) >> 0xC);
        RotTrans(offset, rotated, flags);
        effect->Pos.vx = (s16)rotated->vx;
        effect->Pos.vy = (s16)rotated->vy;
        effect->Pos.vz = (s16)rotated->vz;
        effect->Scale = (rand() % 20480) + 0x3000;
    } while (i < 5);
}

void func_801B3358(void) {
    Choco0Data* effect;
    MATRIX* matrix;
    SVECTOR* source;
    SVECTOR* target;
    SVECTOR* points;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = (MATRIX*)0x1F800000;
    if (effect->AnimationFrame == 0) {
        for (i = 0; i < 101; i++) {
            D_801D3A64[i] = D_801BD4AC[i];
        }
        effect->u.stars.unk0C = 0x1000;
        effect->u.stars.Angle = 0x500;
    }
    CompMatrix(&D_801D3D8C, &D_801D38C0, matrix);
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    i = effect->AnimationFrame;
    if (i < 15) {
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        D_80163C74 = func_800D29D4(&D_801D38A0, g_cDb->unk70, 12, D_80163C74);
    } else {
        i -= 15;
        if (i >= 60) {
            effect->StartFrame = -1;
            return;
        }
        SetFarColor(0, 0, 0);
        D_80163C74 = func_801B0830(&D_801D38A0, g_cDb->unk70, 12, D_80163C74, matrix, D_801D3E18);
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        D_80163C74 = func_800D29D4(&D_801D38B0, &g_cDb->unk70[0xFFF], 0, D_80163C74);
        BattleAddDrawModePrim(&g_cDb->unk70[0xFFF], 0x40);
    }
    if (D_80062D98 == 0) {
        i = effect->AnimationFrame;
        if (i < 10) {
            i = 0;
            source = D_801BD4AC;
            target = D_801BE294;
            points = D_801D3A64;
            effect->u.stars.unk0C -= effect->u.stars.Angle;
            effect->u.stars.Angle -= 0x94;
            for (; i < 101; i++) {
                LoadAverageShort12(points, target, effect->u.stars.unk0C, 0x1000 - effect->u.stars.unk0C, source);
                source++;
                target++;
                points++;
            }
        } else {
            i -= 10;
            if (i >= 5) {
                i -= 5;
                if (i < 41) {
                    func_801B31B8();
                }
                if (i < 4) {
                    for (; i < 171; i += 4) {
                        D_801D3E18[i].unk00 = 99;
                    }
                }
                for (i = 0; i < 171; i++) {
                    if (D_801D3E18[i].unk00 != 0) {
                        D_801D3E18[i].unk04 += D_801D3E18[i].unk0C;
                        D_801D3E18[i].unk06 += D_801D3E18[i].unk0E;
                        D_801D3E18[i].unk08 += D_801D3E18[i].unk10;
                        D_801D3E18[i].unk0E += 50;
                        D_801D3E18[i].unk14 += D_801D3E18[i].unk1C;
                        D_801D3E18[i].unk16 += D_801D3E18[i].unk1E;
                        D_801D3E18[i].unk18 += D_801D3E18[i].unk20;
                        if (D_801D3E18[i].unk00 < 0x1000) {
                            D_801D3E18[i].unk00 += 99;
                        }
                    }
                }
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B37B0(void) {
    Choco0Data* effect;
    u16* frameSlot;
    MATRIX* matrix;
    VECTOR* scaleVector;
    SpriteRenderDesc* desc;
    s16 nextFrame;
    s16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleMatrixFromDirection(&effect->u.velocity, (MATRIX*)0x1F800000);
    D_801D38EC.vx = (u16)effect->unk16;
    RotMatrixYXZ(&D_801D38EC, (MATRIX*)0x1F800020);
    MulMatrix((MATRIX*)0x1F800000, (MATRIX*)0x1F800020);
    matrix = (MATRIX*)0x1F800000;
    matrix->t[0] = effect->Pos.vx;
    matrix->t[1] = effect->Pos.vy;
    matrix->t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, (MATRIX*)0x1F800000, (MATRIX*)0x1F800000);
    BattleMatrixOrthonormalize((MATRIX*)0x1F800000);
    scale = effect->Scale;
    scaleVector = (VECTOR*)0x1F800040;
    scaleVector->vx = scaleVector->vy = scaleVector->vz = scale;
    ScaleMatrix((MATRIX*)0x1F800000, (VECTOR*)0x1F800040);
    SetRotMatrix((MATRIX*)0x1F800000);
    SetTransMatrix((MATRIX*)0x1F800000);
    frameSlot = &D_801D38E0.frameIndex;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    desc->frameIndex = effect->AnimationFrame;
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if ((s16)nextFrame >= (s32)D_801C0AF4[0]) {
            effect->StartFrame = -1;
        }
    }
}

extern SVECTOR D_801D38F4;
extern VECTOR D_801D38FC;
void func_801B37B0(void);
void func_801B391C(void) {
    Choco0Data* effect;
    Choco0Data* particle;
    VECTOR* transformed;
    SVECTOR* point;
    SVECTOR* source;
    SVECTOR* points;
    s16 jitter;
    u16 coordinate;
    s32 pointCount;
    s32 i;
    long flag;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        transformed = (VECTOR*)0x1F800020;
        point = (SVECTOR*)0x1F800030;
        points = D_801C06A8.points;
        pointCount = D_801C06A8.size / 8;
        RotMatrixYXZ(&D_801D38F4, (MATRIX*)0x1F800000);
        ((MATRIX*)0x1F800000)->t[0] = effect->Pos.vx;
        ((MATRIX*)0x1F800000)->t[1] = effect->Pos.vy;
        ((MATRIX*)0x1F800000)->t[2] = effect->Pos.vz;
        CompMatrix(&D_801D3D8C, (MATRIX*)0x1F800000, (MATRIX*)0x1F800000);
        ScaleMatrix((MATRIX*)0x1F800000, &D_801D38FC);
        SetRotMatrix((MATRIX*)0x1F800000);
        SetTransMatrix((MATRIX*)0x1F800000);
        for (i = 0; i < 10; i++) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B37B0)];
            source = &points[rand() % pointCount];
            jitter = rand() % 600 - 300;
            coordinate = source->vx;
            coordinate += jitter;
            point->vx = coordinate;
            point->vy = 0;
            jitter = rand() % 600 - 300;
            jitter += source->vz;
            point->vz = jitter;
            if (D_801D35B4.vy == 0) {
                particle->u.velocity.vx = point->vx;
                particle->u.velocity.vy = 0;
                particle->u.velocity.vz = -point->vz;
            } else {
                particle->u.velocity.vx = -point->vx;
                particle->u.velocity.vy = 0;
                particle->u.velocity.vz = point->vz;
            }
            RotTrans(point, transformed, &flag);
            particle->Pos.vx = (u16)transformed->vx;
            particle->Pos.vy = (u16)transformed->vy;
            particle->Pos.vz = (u16)transformed->vz;
            particle->Scale = rand() % 0x2800 + 0x2800;
            particle->unk16 = -(rand() % 0x200 + 0x200);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 6) {
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801D390C;

void func_801B3C2C(void) {
    Choco0Data* effect;
    SVECTOR* angles;
    MATRIX* matrix;
    VECTOR* scale;
    s16 posY;
    s32 frame;
    s32 progress;
    s32 scaleFactor;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = (MATRIX*)0x1F800008;
    scale = (VECTOR*)0x1F800028;
    angles = (SVECTOR*)0x1F800000;
    if (D_80062D98 == 0) {
        effect->rotation[0] = (u8)(effect->rotation[0] + effect->rotationStep[0]);
        effect->rotation[1] = (u8)(effect->rotation[1] + effect->rotationStep[1]);
        effect->rotation[2] = (u8)(effect->rotation[2] + effect->rotationStep[2]);
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->u.velocity.vx;
        posY = (u16)effect->Pos.vy + (u16)effect->u.velocity.vy;
        effect->Pos.vy = posY;
        if ((posY << 0x10) > 0) {
            effect->Pos.vy = -posY;
            effect->u.velocity.vy = (s16)(-(s16)effect->u.velocity.vy >> 2);
        }
        effect->u.velocity.vy = (u16)effect->u.velocity.vy + 0x14;
    }
    frame = effect->AnimationFrame;
    if (frame < 0xA) {
        D_801D390C.flags = 0x80;
        D_801D390C.color = 0;
    } else {
        progress = frame - 0xA;
        if (progress < 5) {
            D_801D390C.flags = 0x88;
            D_801D390C.color = ((progress << 0xB) / 5) + 0x800;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    angles->vx = effect->rotation[0] * 0x10;
    angles->vy = effect->rotation[1] * 0x10;
    angles->vz = effect->rotation[2] * 0x10;
    RotMatrixYXZ(angles, matrix);
    scaleFactor = effect->Scale;
    scale->vz = scaleFactor;
    scale->vy = scaleFactor;
    scale->vx = scaleFactor;
    ScaleMatrix(matrix, scale);
    matrix->t[0] = effect->Pos.vx;
    matrix->t[1] = effect->Pos.vy;
    matrix->t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801D390C, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame += 1;
    }
}

void func_801B3E80(SVECTOR* angles, s32 distance) {
    MATRIX* transposed;
    MATRIX* rotation;
    MATRIX* camera;
    u16* translation;
    SVECTOR* point;
    s32 i;
    s32 z;

    transposed = (MATRIX*)0x1F800300;
    rotation = (MATRIX*)0x1F800320;
    point = (SVECTOR*)0x1F800340;
    camera = &D_801D3D8C;
    TransposeMatrix(camera, transposed);
    RotMatrixYXZ(angles, rotation);
    i = 4;
    translation = (u16*)camera->t;
    for (; i < 10; i++) {
        if ((D_801D3DB0 >> i) & 1) {
            point->vx = (u16)D_801D3DB4[i].vx - translation[0];
            point->vy = (u16)D_801D3DB4[i].vy - translation[2];
            point->vz = (u16)D_801D3DB4[i].vz - translation[4];
            ApplyMatrixSV(transposed, point, point);
            z = (u16)point->vz - 5000;
            z += distance * 100;
            point->vz = z;
            if ((s16)z < 0) {
                ApplyMatrixSV(rotation, point, point);
                point->vz = (u16)point->vz + 5000;
                ApplyMatrixSV((MATRIX*)(translation - 10), point, point);
                g_BattleModels[i].rootTrans.vx = (u16)point->vx + translation[0];
                g_BattleModels[i].rootTrans.vy = (u16)point->vy + translation[2];
                g_BattleModels[i].rootTrans.vz = (u16)point->vz + translation[4];
            }
            g_BattleModels[i].rootRot.vx = (u16)angles->vx;
        }
    }
}

void func_801B40A0(void) {
    Choco0Data* effect;
    Choco0Data* source;
    TitanPointCloud* table;
    SVECTOR* samples;
    u8* translation;
    VECTOR* rotated;
    s32* flags;
    s32 range;
    s32 span;
    s32 i;

    rotated = (VECTOR*)0x1F800020;
    flags = (s32*)0x1F800030;
    table = &D_801C06A8;
    range = table->size;
    source = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (range < 0) {
        range += 7;
    }
    translation = (u8*)&D_801D3930;
    *(s32*)translation = (s32)source->Pos.vx;
    D_801D3934[0] = (s32)source->Pos.vy;
    span = range >> 3;
    D_801D3938[0] = (s32)source->Pos.vz;
    samples = table->points;
    CompMatrix(&D_801D3D8C, (MATRIX*)((u8*)translation - 0x14), (MATRIX*)0x1F800000);
    SetRotMatrix((MATRIX*)0x1F800000);
    SetTransMatrix((MATRIX*)0x1F800000);
    for (i = 0; i < 0x1E; i++) {
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B30F8)];
        RotTrans(&samples[rand() % span], rotated, flags);
        effect->Pos.vx = (s16)rotated->vx;
        effect->Pos.vy = (s16)rotated->vy;
        effect->Pos.vz = (s16)rotated->vz;
        effect->Scale = rand() % 0x1000 + 0x2000;
    }
    source->StartFrame = -1;
}

void func_801B4244(void) {
    Choco0Data* effect;
    Choco0Data* particle;
    MATRIX* local;
    MATRIX* view;
    VECTOR* point;
    s32* flags;
    SVECTOR* samples;
    s32 frame;
    s32 i;

    view = (MATRIX*)0x1F800020;
    point = (VECTOR*)0x1F800040;
    flags = (s32*)0x1F800050;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    local = (MATRIX*)0x1F800000;
    if (frame < 10) {
        if (frame == 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B40A0)];
            particle->Pos = effect->Pos;
        }
        D_801D395C.vx = -((frame + 1) * 176 / 10);
        func_801B3E80(&D_801D395C, 0);
        D_801D395C.vx = -(frame * 176 / 10);
    } else {
        frame -= 10;
        if (frame < 20) {
            D_801D395C.vx = -176;
            func_801B3E80(&D_801D395C, 0);
        } else {
            frame -= 20;
            if (frame < 35) {
                D_801D395C.vx = -((frame + 1) * (frame + 1) * 3 / 2 + 176);
                func_801B3E80(&D_801D395C, frame);
                D_801D395C.vx = -(frame * frame * 3 / 2 + 176);
            } else {
                frame -= 35;
                if (frame == 0) {
                    particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B391C)];
                    particle->Pos = effect->Pos;
                }
            }
        }
    }
    RotMatrix(&D_801D395C, local);
    D_801D3964.t[0] = local->t[0] = effect->Pos.vx;
    D_801D3964.t[1] = local->t[1] = effect->Pos.vy;
    D_801D3964.t[2] = local->t[2] = effect->Pos.vz;
    CompMatrix(&D_801D3D8C, local, local);
    CompMatrix(&g_BattleWorldView.m, local, view);
    frame = effect->AnimationFrame;
    if (frame < 65) {
        SetRotMatrix(view);
        SetTransMatrix(view);
        D_80163C74 = func_800D29D4(&D_801D393C, &g_cDb->unk70[16], 12, D_80163C74);
        D_801D394C.color = 0;
    } else {
        frame -= 65;
        if (frame < 15) {
            SetFarColor(0, 0, 0);
            D_80163C74 = func_801B0E64(&D_801D393C, g_cDb->unk70, 12, D_80163C74, view, D_801D5624);
            D_801D394C.color = (frame << 12) / 15;
        } else {
            effect->StartFrame = -1;
        }
    }
    CompMatrix(&D_801D3D8C, &D_801D3964, view);
    CompMatrix(&g_BattleWorldView.m, view, view);
    SetRotMatrix(view);
    SetTransMatrix(view);
    D_80163C74 = func_800D29D4(&D_801D394C, &g_cDb->unk70[0xFFF], 0, D_80163C74);
    BattleAddDrawModePrim(&g_cDb->unk70[0xFFF], 0x40);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 64) {
            SetRotMatrix(local);
            SetTransMatrix(local);
            samples = (SVECTOR*)D_801BF658;
            for (i = 0; i < 2; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B3C2C)];
                RotTrans(&samples[rand() % 108], point, flags);
                particle->Pos.vx = point->vx;
                particle->Pos.vy = point->vy;
                particle->Pos.vz = point->vz;
                particle->u.velocity.vx = 0;
                particle->u.velocity.vy = 0;
                particle->u.velocity.vz = 0;
                particle->rotation[0] = rand();
                particle->rotation[1] = rand();
                particle->rotation[2] = rand();
                particle->rotationStep[0] = rand() & 15;
                particle->rotationStep[1] = rand() & 15;
                particle->rotationStep[2] = rand() & 15;
                particle->Scale = rand() % 3072 + 1024;
            }
        } else {
            frame -= 64;
            if (frame < 15) {
                for (i = 0; i < 204; i++) {
                    D_801D5624[i].unk04 += (u16)D_801D5624[i].unk0C;
                    D_801D5624[i].unk06 += (u16)D_801D5624[i].unk0E;
                    D_801D5624[i].unk08 += (u16)D_801D5624[i].unk10;
                    D_801D5624[i].unk0C = (D_801D5624[i].unk0C * 15) >> 4;
                    D_801D5624[i].unk0E = (D_801D5624[i].unk0E * 15) >> 4;
                    D_801D5624[i].unk10 = (D_801D5624[i].unk10 * 15) >> 4;
                    D_801D5624[i].unk14 += (u16)D_801D5624[i].unk1C;
                    D_801D5624[i].unk16 += (u16)D_801D5624[i].unk1E;
                    D_801D5624[i].unk18 += (u16)D_801D5624[i].unk20;
                    D_801D5624[i].unk00 += 273;
                }
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B4910(void) {
    Choco0Data* effect;
    Choco0Data* particle;
    s16* event;
    s32 frame;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 4) {
            if (frame == 3) {
                func_801B2D88(&D_801D398C, &D_801D3984);
            }
        } else {
            frame -= 4;
            if (frame < 15) {
                if (frame == 0) {
                    BattleEffectRegister(func_801B3358);
                    func_801B2CE0(10, 0);
                    BattleAkaoCommand(0x22, 0x40, 0x149, 0x14A, 0x14B);
                }
                if (frame == 10) {
                    func_801B2CE0(0, 0);
                }
            } else {
                frame -= 15;
                if (frame < 25) {
                    if (frame == 0) {
                        event = BattleEventQueuePush(1);
                        event[2] = (u16)D_801D3D8C.t[0];
                        event[3] = 0;
                        event[4] = (u16)D_801D3D8C.t[2];
                        event[8] = (u16)D_801D35B4.vy ^ 0x800;
                        BattleAkaoCommand(0x22, 0x40, 0x14C, 0x14D, 0x14E);
                    }
                } else {
                    frame -= 25;
                    if (frame < 20) {
                    } else {
                        frame -= 20;
                        if (frame < 15) {
                            if (frame == 10) {
                                func_801B2CE0(10, 0);
                            }
                        } else {
                            frame -= 15;
                            if (frame < 10) {
                            } else {
                                frame -= 10;
                                if (frame < 10) {
                                    if (frame == 9) {
                                        func_801B2D88(&D_801D3994, &D_801D3984);
                                    }
                                } else {
                                    frame -= 10;
                                    if (frame < 30) {
                                        if (frame == 0) {
                                            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B4244)];
                                            particle->Pos.vx = 0;
                                            particle->Pos.vy = 0;
                                            particle->Pos.vz = 5000;
                                        }
                                        if (frame == 10) {
                                            func_801B2CE0(0, 0);
                                        }
                                    } else {
                                        frame -= 30;
                                        if (frame < 5) {
                                        } else {
                                            frame -= 5;
                                            if (frame < 15) {
                                                if (frame == 0) {
                                                    BattleEventQueuePush(2);
                                                    BattleAkaoCommand(0x22, 0x40, 0x14F, 0x150, 0x151);
                                                }
                                            } else {
                                                frame -= 15;
                                                if (frame < 10) {
                                                } else {
                                                    frame -= 10;
                                                    if (frame < 5) {
                                                    } else {
                                                        frame -= 5;
                                                        if (frame < 15) {
                                                            if (frame == 0) {
                                                                for (i = 0; i < 10; i++) {
                                                                    if ((D_801D3DB0 >> i) & 1) {
                                                                        g_BattleModels[i].rootTrans = D_801D3DB4[i];
                                                                        g_BattleModels[i].rootRot.vx = 0;
                                                                    }
                                                                }
                                                                func_801B2CE0(100, 6);
                                                                BattleAkaoCommand(0x22, 0x40, 0x152, 0x153, 0x154);
                                                            }
                                                        } else {
                                                            frame -= 20;
                                                            if (frame < 20) {
                                                                if (frame == 0) {
                                                                    for (i = 0; i < 10; i++) {
                                                                        if ((D_801D3DAC >> i) & 1) {
                                                                            func_800D5774(i);
                                                                        }
                                                                    }
                                                                }
                                                            } else {
                                                                frame -= 20;
                                                                func_801B2CE0(0, 0);
                                                                D_800F8380 = 0;
                                                                effect->StartFrame = -1;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        effect->AnimationFrame++;
    }
}

typedef struct {
    s16 vertex[3];
    u8 pad06[10];
} TitanTriangle;
extern s32 D_801BD4A8;

void func_801B4CC4(void) {
    s32* header;
    u8* vertices;
    VECTOR* scratch;
    s32 count;
    s32 size;
    s32 offset;
    s32* data;
    s32 i;
    TitanTriangle* triangle;
    TitanSlot* particle;
    SVECTOR* vertA;
    SVECTOR* vertB;
    SVECTOR* vertC;

    header = &D_801BD4A8;
    size = *header;
    scratch = (VECTOR*)0x1F800000;
    vertices = (u8*)D_801BE294;
    offset = (size / 4) * 4;
    data = header + 1;
    triangle = (TitanTriangle*)((u8*)data + offset);
    particle = D_801D3E18;
    count = *(s16*)triangle;
    triangle = (TitanTriangle*)((u8*)triangle + 4);

    for (i = 0; i < count; i++) {
        particle->unk08 = 0;
        particle->unk06 = 0;
        particle->unk04 = 0;
        vertA = (SVECTOR*)(triangle->vertex[0] + vertices);
        vertB = (SVECTOR*)(triangle->vertex[1] + vertices);
        vertC = (SVECTOR*)(triangle->vertex[2] + vertices);

        scratch[0].vx = vertB->vx - vertA->vx;
        scratch[0].vy = vertB->vy - vertA->vy;
        scratch[0].vz = vertB->vz - vertA->vz;
        scratch[1].vx = vertC->vx - vertB->vx;
        scratch[1].vy = vertC->vy - vertB->vy;
        scratch[1].vz = vertC->vz - vertB->vz;

        OuterProduct0(&scratch[0], &scratch[1], &scratch[2]);
        while ((u32)(scratch[2].vx + 0x4000) > 0x8000U || (u32)(scratch[2].vy + 0x4000) > 0x8000U ||
               (u32)(scratch[2].vz + 0x4000) > 0x8000U) {
            scratch[2].vx >>= 1;
            scratch[2].vy >>= 1;
            scratch[2].vz >>= 1;
        }

        VectorNormal(&scratch[2], &scratch[2]);

        particle->unk0C = (s16)((u32)(-scratch[2].vx * 0x19) >> 9);
        particle->unk0E = (s16)((u32)(-scratch[2].vy * 0x19) >> 9);
        particle->unk10 = (s16)((u32)(-scratch[2].vz * 0x19) >> 9);
        particle->unk00 = 0;
        particle->unk18 = 0;
        particle->unk16 = 0;
        particle->unk14 = 0;
        particle->unk1C = (s16)(rand() & 0xFF);
        particle->unk1E = (s16)(rand() & 0xFF);
        particle->unk20 = (s16)(rand() & 0xFF);

        triangle++;
        particle++;
    }
}

void func_801B4F68(void) {
    s32 count;
    TitanSlot* slot;
    u8* cursor;
    TitanRecord* record;
    u8* base;
    s32 i;

    base = D_801BF658;
    cursor = base + D_801BF654;
    slot = D_801D5624;
    count = ((TitanTable*)cursor)->count;
    cursor += sizeof(TitanTable);
    for (i = 0; i < count; i++) {
        record = (TitanRecord*)(base + ((TitanIndexA*)cursor)->recordOffset);
        slot->unk08 = 0;
        slot->unk06 = 0;
        slot->unk04 = 0;
        slot->unk0C = (s16)record->unk00 >> 5;
        slot->unk0E = rand() % 190 + 10;
        cursor += sizeof(TitanIndexA);
        slot->unk10 = (s16)record->unk04 >> 5;
        slot->unk18 = 0;
        slot->unk16 = 0;
        slot->unk14 = 0;
        slot->unk1C = rand() & 0xFF;
        slot->unk1E = rand() & 0xFF;
        slot->unk20 = rand() & 0xFF;
        slot->unk00 = 0;
        slot++;
    }

    count = ((TitanTable*)cursor)->count;
    cursor += sizeof(TitanTable);
    for (i = 0; i < count; i++) {
        record = (TitanRecord*)(base + ((TitanIndexB*)cursor)->recordOffset);
        slot->unk08 = 0;
        slot->unk06 = 0;
        slot->unk04 = 0;
        slot->unk0C = (s16)record->unk00 >> 4;
        slot->unk0E = rand() % 190 + 10;
        cursor += sizeof(TitanIndexB);
        slot->unk10 = (s16)record->unk04 >> 4;
        slot->unk18 = 0;
        slot->unk16 = 0;
        slot->unk14 = 0;
        slot->unk1C = rand() & 0xFF;
        slot->unk1E = rand() & 0xFF;
        slot->unk20 = rand() & 0xFF;
        slot->unk00 = 0;
        slot++;
    }
}

void func_801B5190(s32 targetMask, s32 callbackArg) {
    SVECTOR center;
    char unused[0x40]; // Reserved local space in the original setup function.
    s32 i;
    s32 j;

    BattleSetLoadTimToVram(D_801B5468, 0, 0, 0);
    BattleEnqueueLoadImage(&D_801D39A0, D_801D399C);
    D_801D3D8C.t[1] = 0;
    D_801D3D8C.t[0] = 0;
    D_801D3DAC = targetMask;
    BattleEntityGetCenter(targetMask, &center);
    if (center.vz < g_BattleModels[callbackArg].rootTrans.vz) {
        D_801D3D8C.t[2] = center.vz + 3000;
        D_801D35B4.vy = 0x800;
    } else {
        D_801D3D8C.t[2] = center.vz - 3000;
    }
    RotMatrixYXZ(&D_801D35B4, &D_801D3D8C);
    func_801B4CC4();
    func_801B4F68();
    BattleEffectRegister(func_801B4910);
    D_801D3DB0 = D_801517B4;
    for (i = 4; i < 10; i++) {
        D_801D3DB4[i] = g_BattleModels[i].rootTrans;
        if (!((D_801517B4 >> i) & 1)) {
            for (j = 4; j < 10; j++) {
                if (i != j && ((D_801517B4 >> j) & 1) &&
                    g_BattleModels[i].rootTrans.vx == g_BattleModels[j].rootTrans.vx &&
                    g_BattleModels[i].rootTrans.vz == g_BattleModels[j].rootTrans.vz) {
                    D_801D3DB0 |= 1 << i;
                }
            }
        }
    }
    if (rand() & 0x100) {
        func_801B2B84(D_801D35CC, &D_801D3D8C, callbackArg);
    } else {
        func_801B2B84(D_801D36D8, &D_801D3D8C, callbackArg);
    }
    D_800F8380 |= 8;
    ((void (*)(s32, s32, s32))func_8001C3C4)(D_801D3DAC, D_801517B4, D_801D3DB0);
}
