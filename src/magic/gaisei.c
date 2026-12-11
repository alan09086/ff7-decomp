//! PSYQ=3.3 CC1=2.6.3

// Preserve the original volatile pause-byte read.
#define FF7_PAUSE_FLAG_VOLATILE
#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

#include <psxsdk/inline_c.h>

extern s16 D_801BC89C[];
extern SVECTOR D_801D6F04[];
extern s16 D_801D6EC8[];

extern SVECTOR D_801D6EFC;
extern s16 D_801BEE40[];
extern RECT D_801BEE38;
void func_801B28DC(void);

extern VECTOR D_801BEDD0;
extern SVECTOR D_801BEDE0;
extern ModelRenderDesc D_801BEDE8;
extern SVECTOR D_801BEEB0;
extern SVECTOR D_801BEEB8;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Scale;
    /* 0x16 */ s16 Rotation;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 FrameIndex;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} ScopeData; // size:0x20

typedef struct {
    CVECTOR color;
    u16 frameIndex;
    s16 clutBias;
} SpriteRenderState;

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 pad06;
} GaiseiSlot; // size:0x8

extern SpriteRenderState D_801BED84;
extern void* D_80163C74;
extern EffectModel D_801BD370;
extern u8 D_801BEEC0[2][0xC000];
extern void* D_801D6EC0;
extern ScopeData g_BattleEffectSlots[];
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

void func_801B322C(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B322C(targetMask, callbackArg);
    return &D_801BD370;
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

static void func_801B1160(s16 targetMask, SVECTOR* center) {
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

static void func_801B130C(s32 base, s16 range, SVECTOR* out) {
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

static void func_801B143C(SVECTOR* pos, SVECTOR* rot, s16 scale, s32 depthBias) {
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

static void func_801B159C(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D6EC0 = D_801BEEC0[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void ReadGeomOffset(s32* x, s32* y);
extern s32* D_8016209C;
extern ModelRenderDesc D_801BED18;
extern SVECTOR D_801BED28;
extern VECTOR D_801BED30;
extern /*?*/ s32 D_801BED40; // a POLY_FT4 in PS1 layout
extern TILE D_801BED68;
extern DR_ENV D_801BEE54;
extern DR_AREA D_801BEE94;
extern DR_OFFSET D_801BEEA0;
extern u16 D_801BEEAC;
extern u16 D_801BEEAE;
extern s32 D_801D6EF0;
extern s32 D_801D6EF8;
extern DB g_db[2];

void func_801B1608(s16* arg0, RECT* arg1) {
    MATRIX matrix;
    s32 offsetX;
    s32 offsetY;
    u16* drawOffset;

    RotMatrix(&D_801BED28, &matrix);
    ScaleMatrix(&matrix, &D_801BED30);
    matrix.t[0] = D_801D6EF0;
    matrix.t[1] = D_801D6EF8;
    matrix.t[2] = arg0[1];
    SetDrawEnv(&D_801BEE54, &g_db[g_dbIndex ^ 1].draw);
    AddPrim(&g_cDb->unk4080[1], &D_801BEE54);
    AddPrim(&g_cDb->unk4080[1], PS1_PRIM(&D_801BED40)); // a POLY_FT4 in the file's bytes
    ReadGeomOffset(&offsetX, &offsetY);
    SetGeomOffset(arg1->w / 2, arg1->h / 2);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801BED18.model = D_8016209C;
    D_80163C74 = func_801B0A50(&D_801BED18, (u32**)&g_cDb->unk4080[1], 0, D_80163C74);
    SetGeomOffset(offsetX, offsetY);
    SetTile(&D_801BED68);
    AddPrim(&g_cDb->unk4080[1], &D_801BED68);
    SetDrawArea(&D_801BEE94, arg1);
    AddPrim(&g_cDb->unk4080[1], &D_801BEE94);
    drawOffset = &D_801BEEAC;
    *drawOffset = (u16)arg1->x;
    D_801BEEAE = (u16)arg1->y;
    SetDrawOffset(&D_801BEEA0, drawOffset);
    AddPrim(&g_cDb->unk4080[1], &D_801BEEA0);
}

void func_801B181C(void) {
    POLY_FT4* prim;

    prim = D_80163C74;
    SetPolyFT4(prim);
    setRGB0(prim, 0x80, 0x80, 0x80);
    setXY4(prim, 0, 0, 0x60, 0, 0, 0x80, 0x60, 0x80);
    setUV4(prim, 0, 0, 0xC0, 0, 0, 0xFF, 0xC0, 0xFF);
    prim->tpage = 0x10D;
    AddPrim(&g_cDb->unk4080[1], prim);
    D_80163C74 = prim + 1;
}

static void func_801B18D4(void) {
    MATRIX rotation;
    MATRIX matrix;
    SVECTOR rot;
    s32 flag;
    ScopeData* effect;
    SpriteRenderDesc* desc;
    s16 brightness;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    brightness = 8;
    if (effect->AnimationFrame >= 22) {
        brightness = 30 - effect->AnimationFrame;
    }
    rot.vx = rot.vy = 0;
    rot.vz = effect->Rotation;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x800;
    RotMatrixYXZ(&rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801BED84.frameIndex = effect->FrameIndex;
    D_801BED84.color.cd = brightness == 8 ? 0x2C : 0x2E;
    D_801BED84.color.r = D_801BED84.color.g = D_801BED84.color.b = brightness << 4;
    desc = (SpriteRenderDesc*)((u8*)&D_801BED84 - 4);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        if (effect->Pos.vy > 0) {
            effect->Pos.vy = 0;
            effect->Velocity.vy *= -1;
        }
        effect->Velocity.vy += 20;
        effect->Rotation += 0x200;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

extern SpriteRenderDesc D_801BED8C;
extern SpriteAnim* D_801BED98[];

void func_801B1AF0(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801BED8C.frames = D_801BED98[effect->FrameIndex];
    D_801BED8C.frameIndex = (u16)effect->AnimationFrame;
    D_801D6EC0 = func_800D4D90(&D_801BED8C, (u32**)g_cDb->unk70, 0xC, D_801D6EC0);
    if (D_80062D98 == 0) {
        effect->Velocity.vx -= effect->Velocity.vx / 16;
        effect->Velocity.vy -= effect->Velocity.vy / 16;
        effect->Velocity.vz -= effect->Velocity.vz / 16;
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801BED98[effect->FrameIndex]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1C70(void) {
    void (*callback)(void);
    ScopeData* slots;
    ScopeData* spawned;
    ScopeData* effect;
    s16 posZ;
    s16 angle;
    s16 nextFrame;
    s32 verticalSpeed;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    slots = g_BattleEffectSlots;
    if (D_80062D98 == 0) {
        callback = func_801B1AF0;
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Velocity.vz;
        spawned = &slots[BattleEffectRegister(callback)];
        spawned->Pos.vx = effect->Pos.vx;
        spawned->Pos.vy = effect->Pos.vy;
        spawned->Pos.vz = effect->Pos.vz;
        spawned->Velocity.vx = 0;
        spawned->Velocity.vy = 0;
        spawned->Velocity.vz = 0;
        spawned->FrameIndex = 0;
        spawned = &slots[BattleEffectRegister(callback)];
        spawned->Pos.vx = effect->Pos.vx;
        spawned->Pos.vy = effect->Pos.vy;
        posZ = effect->Pos.vz;
        spawned->Velocity.vy = -0x32;
        spawned->Velocity.vx = 0;
        spawned->Velocity.vz = 0;
        spawned->FrameIndex = 1;
        spawned->Pos.vz = posZ;
        spawned = &slots[BattleEffectRegister(func_801B18D4)];
        spawned->Pos.vx = effect->Pos.vx;
        spawned->Pos.vz = effect->Pos.vz;
        spawned->Pos.vy = 0;
        angle = rand() % 0x1000;
        spawned->Velocity.vx = (u32)(rcos(angle) * 25) >> 10;
        spawned->Velocity.vz = (u32)(rsin(angle) * 25) >> 10;
        verticalSpeed = rand();
        spawned->Velocity.vy = (-verticalSpeed % 200) - 0x64;
        spawned->FrameIndex = rand() % 3;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0xA) {
            effect->StartFrame = -1;
        }
    }
}

extern SVECTOR D_801BEDA0;
extern s16 D_801BEDB2;

void func_801B1EA0(void) {
    MATRIX rotation;
    MATRIX matrix;
    VECTOR scale;
    ScopeData* effect;
    s16* frameSlot;
    s32 scaleValue;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = &D_801BEDB2;
    RotMatrix(&D_801BEDA0, &rotation);
    scaleValue = effect->AnimationFrame * 0x3E8;
    scale.vx = scale.vy = scale.vz = scaleValue;
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    *frameSlot = effect->AnimationFrame * 0x100;
    D_801D6EC0 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), g_cDb->unk70, 0xC, D_801D6EC0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

extern SVECTOR D_801BEDB8;
extern s16 D_801BEDCA;

void func_801B1FE0(void) {
    MATRIX rotation;
    MATRIX matrix;
    VECTOR scale;
    ScopeData* effect;
    s16* frameSlot;
    s32 scaleValue;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801BEDB8, &rotation);
    scaleValue = 0x4000 - (effect->AnimationFrame * 0x3E8);
    scale.vx = scale.vy = scale.vz = scaleValue;
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801BEDCA;
    *frameSlot = effect->AnimationFrame * 0x100;
    D_801D6EC0 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), g_cDb->unk70, 0xC, D_801D6EC0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
extern s16 D_801D6EC4;

void func_801B2128(void) {
    ScopeData* effect;
    s16 slot;
    s16 limit;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        g_BattleModels[effect->unk1C].rootTrans.vy =
            (u16)g_BattleModels[effect->unk1C].rootTrans.vy + (u16)effect->Velocity.vy;
        effect->Velocity.vy = (u16)effect->Velocity.vy + 0xA;
        slot = effect->unk1C;
        limit = D_801D6F04[slot].vy;
        if (g_BattleModels[slot].rootTrans.vy >= limit) {
            g_BattleModels[slot].rootTrans.vy = limit;
            if (((s16)D_801D6EC4 >> effect->unk1C) & 1) {
                func_800D5774(effect->unk1C);
                func_800BBA84(0x149, effect->unk1C, 0x40);
            }
            effect->StartFrame = -1;
        }
    }
}

void func_801B226C(void) {
    s16 count;
    s16 i;
    s16 j;
    s16 nearest;
    u32 dist;
    u32 bestDist;
    VECTOR offset;
    VECTOR delta;
    SVECTOR* out;
    SVECTOR* center;
    SVECTOR* modelPositions;
    SVECTOR* entries;
    SVECTOR* entry;
    SVECTOR* dst;
    SVECTOR* src;
    s16* header;
    VECTOR squared;

    header = D_801BC89C;
    count = header[0] / 8;
    entries = (SVECTOR*)(header + 2);
    i = 0;
    out = D_801D6F04;
    modelPositions = &g_BattleModels[0].rootTrans;
    center = &D_801D6EFC;
    for (; i < 10; i++) {
        dst = (SVECTOR*)(i * (s32)sizeof(SVECTOR) + (s32)out);
        src = (SVECTOR*)(i * (s32)sizeof(BattleModel) + (s32)modelPositions);
        dst->vx = src->vx;
        dst->vy = src->vy;
        dst->vz = src->vz;
        offset.vx = src->vx;
        offset.vy = src->vy;
        offset.vz = src->vz;
        offset.vx -= center->vx;
        offset.vy = 0;
        offset.vz -= center->vz;
        bestDist = -1;
        nearest = 0;
        for (j = 0; j < count; j++) {
            entry = &entries[j];
            delta.vx = entry->vx;
            delta.vy = entry->vy;
            delta.vz = entry->vz;
            delta.vx -= offset.vx;
            delta.vz -= offset.vz;
            squared.vx = delta.vx * delta.vx;
            squared.vz = delta.vz * delta.vz;
            dist = squared.vx + squared.vz;
            if (dist < bestDist) {
                bestDist = dist;
                nearest = j;
            }
        }
        D_801D6EC8[i] = nearest;
    }
}

extern GaiseiSlot D_801D6F54[];
extern SVECTOR D_801D72D4[];

void func_801B2420(void) {
    GaiseiSlot* slot;
    s16 i;

    i = 0;
    slot = D_801D6F54;
    do {
        slot[i].unk04 = 0;
        slot[i].unk02 = 0;
        D_801D6F54[i].unk00 = 0;
        func_801B130C(-0x12C, 0x64, &D_801D72D4[i]);
        i++;
    } while (i < 0x70);
}

void func_801B24B4(void) {
    s16 i;

    for (i = 0; i < 0x70; i++) {
        D_801D6F54[i].unk00 += D_801D72D4[i].vx;
        D_801D6F54[i].unk02 += D_801D72D4[i].vy;
        D_801D6F54[i].unk04 += D_801D72D4[i].vz;
        D_801D72D4[i].vy += 20;
        if (D_801D6F54[i].unk02 > 0) {
            D_801D6F54[i].unk02 = 0;
            D_801D72D4[i].vy = -D_801D72D4[i].vy;
        }
    }
}

void func_801B25F0(void) {
    MATRIX rotation;
    MATRIX unused; // 32 bytes of unused stack space in the original
    MATRIX matrix;
    ScopeData* effect;
    ScopeData* spawn;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801BEDE0, &rotation);
    ScaleMatrix(&rotation, &D_801BEDD0);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    if (effect->AnimationFrame >= 23) {
        D_801BEDE8.color = (30 - effect->AnimationFrame) * 12;
        D_801BEDE8.flags = 8;
    }
    D_801D6EC0 = func_800D29D4(&D_801BEDE8, g_cDb->unk70, 12, D_801D6EC0);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 8) {
            for (i = 0; i < 8; i++) {
                spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B1AF0)];
                D_801BEEB8.vx = 0;
                D_801BEEB8.vy = -1000;
                D_801BEEB8.vz = 0;
                D_801BEEB0.vx = rand() % 1024;
                D_801BEEB0.vy = rand() % 4096;
                D_801BEEB0.vz = 0;
                RotMatrixYXZ(&D_801BEEB0, &rotation);
                ApplyMatrixSV(&rotation, &D_801BEEB8, &D_801BEEB8);
                spawn->Pos.vx = effect->Pos.vx;
                spawn->Pos.vy = effect->Pos.vy;
                spawn->Pos.vz = effect->Pos.vz;
                spawn->Pos.vx += D_801BEEB8.vx;
                spawn->Pos.vy += D_801BEEB8.vy;
                spawn->Pos.vz += D_801BEEB8.vz;
                spawn->Velocity.vx = D_801BEEB8.vx / 2;
                spawn->Velocity.vy = D_801BEEB8.vy / 2;
                spawn->Velocity.vz = D_801BEEB8.vz / 2;
                spawn->FrameIndex = 1;
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

extern VECTOR D_801BEDF8;
extern SVECTOR D_801BEE08;
extern ModelRenderDesc D_801BEE14;
extern SVECTOR D_801BB468[];
extern SVECTOR D_801BBDA4[];
extern SVECTOR D_801BC8A0[];
void func_801B28DC(void) {
    MATRIX rotation;
    MATRIX spin;
    MATRIX matrix;
    ScopeData* effect;
    ScopeData* particle;
    SVECTOR* vertices;
    SVECTOR* start;
    SVECTOR* end;
    SVECTOR* vertex;
    SVECTOR* origin;
    SVECTOR* first;
    SVECTOR* second;
    s16 vertexBytes;
    s32 fade;
    s32* flags;
    s16 count;
    s32 vertexCount;

    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801BEE08, &rotation);
    ScaleMatrix(&rotation, &D_801BEDF8);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &matrix);
    if (effect->AnimationFrame < 30) {
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        D_801D6EC0 = func_800D29D4(&D_801BEE14, g_cDb->unk70, 12, D_801D6EC0);
    } else {
        flags = &D_801BEE14.flags;
        *flags = 40;
        fade = (50 - effect->AnimationFrame) << 4;
        D_801BEE14.color = fade;
        RotMatrixYXZ(&D_801BEE08, &spin);
        RotMatrixX((effect->AnimationFrame - 30) * 400, &spin);
        RotMatrixZ((effect->AnimationFrame - 30) * 200, &spin);
        D_801D6EC0 = func_801B0028(
            (ModelRenderDesc*)((u8*)flags - 4), g_cDb->unk70, 12, D_801D6EC0, (SVECTOR*)D_801D6F54, &matrix, &spin);
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 30) {
            vertexBytes = D_801BC89C[0];
            start = D_801BB468;
            end = D_801BBDA4;
            vertices = D_801BC8A0;
            count = vertexBytes / 8;
            for (i = 0; i < count; i++) {
                first = start + i;
                second = end + i;
                vertex = vertices + i;
                vertex->vx = first->vx + ((second->vx - first->vx) * effect->AnimationFrame) / 30;
                vertex->vy = first->vy + ((second->vy - first->vy) * effect->AnimationFrame) / 30;
                vertex->vz = first->vz + ((second->vz - first->vz) * effect->AnimationFrame) / 30;
            }
            i = 0;
            vertexCount = count;
            for (origin = &D_801D6EFC; i < 3; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B1AF0)];
                vertex = &vertices[rand() % vertexCount];
                particle->Pos.vx = (u16)vertex->vx + (u16)origin->vx;
                particle->Pos.vy = (u16)vertex->vy + (u16)origin->vy - 400;
                particle->Pos.vz = (u16)vertex->vz + (u16)origin->vz;
                particle->FrameIndex = 1;
                particle->Velocity.vy = -200;
            }
            for (i = 0; i < 10; i++) {
                vertex = vertices + D_801D6EC8[i];
                g_BattleModels[i].rootTrans.vy = vertex->vy;
            }
        } else {
            func_801B24B4();
        }
        if (effect->AnimationFrame == 30) {
            for (i = 0; i < 10; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B2128)];
                particle->unk1C = i;
                particle->Velocity.vy = -40;
            }
            func_800BBA84(0x152, -1, 0x40);
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B25F0)];
            particle->Pos.vx = effect->Pos.vx;
            particle->Pos.vy = effect->Pos.vy;
            particle->Pos.vz = effect->Pos.vz;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 50) {
            effect->StartFrame = -1;
        }
    }
}

void* func_800C4FC8(s16 r, s16 g, s16 b);
extern u16 D_801031EA;
extern s16 D_801BEE24;

void func_801B2DFC(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_801BEE24 > 0) {
        D_80163C74 = func_800C4FC8(D_801BEE24, D_801BEE24, D_801BEE24);
    }
    if (D_80062D98 == 0) {
        if (D_801BEE24 > 0) {
            D_801BEE24 -= 0x40;
        }
        {
            u16* timer = &D_801031EA;
            u16 value;
            s32 offset;

            value = *timer + 0x20;
            offset = (effect->AnimationFrame % 2) * 0x40;
            *timer = value - offset;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x28) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B2EEC(void) {
    ScopeData* effect;
    s16 frame;
    s16 phase;
    s32 framesLeft;
    s32 direction;
    s32 delta;
    u16* timer;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        framesLeft = 6 - frame;
        phase = frame % 2;
        direction = 1 - phase * 2;
        delta = direction * 10;
        timer = &D_801031EA;
        *timer += framesLeft * delta;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 6) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B2F9C(void) {
    s32 unused[8]; // 32 bytes of frame that the function never uses
    ScopeData* projectile;
    ScopeData* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0x20) {
            projectile = &g_BattleEffectSlots[BattleEffectRegister(func_801B1C70)];
            projectile->Pos.vx = effect->Pos.vx;
            projectile->Pos.vy = effect->Pos.vy;
            projectile->Pos.vz = effect->Pos.vz;
            projectile->Velocity.vx = (D_801D6EFC.vx - effect->Pos.vx) / 10;
            projectile->Velocity.vy = (D_801D6EFC.vy - effect->Pos.vy) / 10;
            projectile->Velocity.vz = (D_801D6EFC.vz - effect->Pos.vz) / 10;
            func_800BBA84(0x175, effect->unk1E, 0x40);
            BattleEffectRegister(func_801B2EEC);
        }
        if (effect->AnimationFrame == 0x2A) {
            projectile = &g_BattleEffectSlots[BattleEffectRegister(func_801B1EA0)];
            projectile->Pos.vx = D_801D6EFC.vx;
            projectile->Pos.vy = D_801D6EFC.vy;
            projectile->Pos.vz = D_801D6EFC.vz;
            projectile = &g_BattleEffectSlots[BattleEffectRegister(func_801B1FE0)];
            projectile->Pos.vx = D_801D6EFC.vx;
            projectile->Pos.vy = D_801D6EFC.vy;
            projectile->Pos.vz = D_801D6EFC.vz;
            BattleEffectRegister(func_801B2DFC);
            func_800BBA84(0xFA, -1, 0x40);
        }
        if (effect->AnimationFrame == 0x38) {
            func_801B1608(D_801BEE40, &D_801BEE38);
        }
        if (effect->AnimationFrame == 0x39) {
            projectile = &g_BattleEffectSlots[BattleEffectRegister(func_801B28DC)];
            projectile->Pos.vx = D_801D6EFC.vx;
            projectile->Pos.vy = D_801D6EFC.vy;
            projectile->Pos.vz = D_801D6EFC.vz;
            func_800BBA84(0x1AC, -1, 0x40);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x70) {
            effect->StartFrame = -1;
        }
    }
}

void BattleEnqueueLoadImage(RECT* rect, u_long* ptr);
void func_801B226C(void);
void func_801B2F9C();
extern RECT D_801BEE4C;
extern u_long D_801BEE48[];
extern u_long D_801B334C[];
extern s32 D_801D6EF4;

void func_801B322C(s32 targetMask, s32 callbackArg) {
    ScopeData* effect;

    BattleEffectRegister(func_801B159C);
    D_801D6EC4 = (s16)targetMask;
    BattleSetLoadTimToVram(D_801B334C, 0, 0, 0);
    BattleEnqueueLoadImage(&D_801BEE4C, D_801BEE48);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B2F9C)];
    effect->unk1E = (s16)callbackArg;
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &effect->Pos);
    BattleEntityGetCenter(targetMask, &D_801D6EFC);
    D_801D6EFC.vx = 0;
    D_801D6EF0 = 0;
    D_801D6EF4 = (s32)D_801D6EFC.vy;
    D_801D6EF8 = (s32)D_801D6EFC.vz;
    func_801B226C();
    func_801B2420();
}
