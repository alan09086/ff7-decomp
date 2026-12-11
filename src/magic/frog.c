//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

#include <psxsdk/inline_c.h>

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Rotation;
    s16 Scale;
    s16 pad16;
    s16 Distance;
    s16 Kind;
    s16 pad1C;
    s16 pad1E;
} FrogProjectileData;

extern SVECTOR D_801CAAC0;
extern s16 D_800F836C;
extern s16 D_801517B4;
s32 func_801B1518(void);
void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);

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
extern u8 D_801CAAE8[2][0xC000];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ char pad16[6];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern void* D_801E2AE8;
extern s32 D_801CA93C;
extern u16 D_801CAA74[2];
extern JinraiData g_BattleEffectSlots[];
extern SpriteAnim D_801CA748;
extern SpriteAnim D_801CA810;
extern SpriteRenderDesc D_801CAA60;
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

void func_801B1E14(s32 targetMask, s32 callbackArg);

static void func_801B0008(s32 targetMask, s32 callbackArg) { func_801B1E14(targetMask, callbackArg); }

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
    D_801E2AE8 = D_801CAAE8[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B11CC(void) {
    SpriteAnim* frames[2] = {&D_801CA748, &D_801CA810};
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2400, 0);
    D_801CAA60.frames = frames[effect->Rotation];
    D_801CAA60.frameIndex = effect->AnimationFrame;
    D_801E2AE8 = func_800D4D90(&D_801CAA60, g_cDb->unk70, 12, D_801E2AE8);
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
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x3000, 0);
    D_801CAA74[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801CAA74 - 8);
    D_801E2AE8 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E2AE8);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801CA93C) {
            effect->StartFrame = -1;
        }
    }
}

extern s16 D_801CAA82;
extern SVECTOR D_801CAA88;

void func_801B13A0(void) {
    MATRIX matrix;
    MATRIX rotation;
    s32 flag;
    JinraiData* effect;
    s16* frameSlot;
    s16 scale;
    s16 i;

    i = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    do {
        matrix.m[2][i] = 0;
        matrix.m[1][i] = 0;
        matrix.m[0][i] = 0;
        i++;
    } while (i < 3);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->SourcePos, (VECTOR*)matrix.t, &flag);
    scale = (effect->AnimationFrame * 1000) + 0x400;
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = scale;
    RotMatrixYXZ(&D_801CAA88, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801CAA82;
    *frameSlot = effect->AnimationFrame * 0x100;
    D_801E2AE8 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), g_cDb->unk70, 0xC, D_801E2AE8);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

extern MATRIX D_801CAAC8;
extern s32 D_801C9F8C[];
extern s32 D_801CA280[];
extern ModelRenderDesc D_801CAA94;
extern s16 D_801CAA90;
MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);

s32 func_801B1518(void) {
    MATRIX matrix;
    MATRIX unused;
    SVECTOR rotation;
    SVECTOR particleRotation;
    SVECTOR offset;
    VECTOR scale;
    s32 flag;
    FrogProjectileData* effect;
    Hari1000Data* spawned;
    s16 direction;
    s16* color;
    ModelRenderDesc* desc;
    s32 shade;

    effect = (FrogProjectileData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    direction = ((effect->Kind >> 1) << 1) - 1;
    particleRotation.vx = rotation.vx = (rsin(effect->AnimationFrame << 8) / 40) * direction;
    particleRotation.vy = rotation.vy = (rsin(effect->AnimationFrame << 7) >> 5) * direction;
    particleRotation.vz = rotation.vz = 0;
    rotation.vx -= 0x400;
    RotMatrixYXZ(&rotation, &matrix);
    MulMatrix0(&D_801CAAC8, &matrix, &matrix);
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
    desc = &D_801CAA94;
    desc->model = !(effect->Kind & 1) ? D_801CA280 : D_801C9F8C;
    color = (s16*)&desc->color;
    if (!(effect->Kind & 1)) {
        shade = 0x1000 - D_801CAA90 * 96;
    } else {
        shade = 0x1000 - D_801CAA90 * 32;
    }
    *color = shade;
    D_801E2AE8 = func_800D29D4(&D_801CAA94, g_cDb->unk70, 12, D_801E2AE8);
    if (D_80062D98 == 0) {
        if (!(effect->Kind & 1)) {
            spawned = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B11CC)];
            spawned->Pos.vx = effect->Pos.vx;
            spawned->Pos.vy = effect->Pos.vy;
            spawned->Pos.vz = effect->Pos.vz;
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = effect->Distance;
            RotMatrixYXZ(&particleRotation, &matrix);
            MulMatrix0(&D_801CAAC8, &matrix, &matrix);
            matrix.t[0] = spawned->Pos.vx;
            matrix.t[1] = spawned->Pos.vy;
            matrix.t[2] = spawned->Pos.vz;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&offset, &spawned->Pos, &flag);
            spawned->Velocity.vx = 0;
            spawned->Velocity.vy = effect->Rotation.vy;
            spawned->Velocity.vz = 0;
            spawned->Rotation = 0;
        }
        if (effect->AnimationFrame < 8) {
            D_801CAA90++;
        }
        if (effect->AnimationFrame >= 25) {
            D_801CAA90--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 32) {
            effect->StartFrame = -1;
            return;
        }
    }
}

void func_801B1878(void) {
    SVECTOR offset;
    SVECTOR rotation;
    MATRIX matrix;
    s32 flag;
    JinraiData* effect;
    FrogProjectileData* spawned;
    s16 distance;
    s16 i;
    s16* event;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801CAAC0.vx = effect->Pos.vx - effect->SourcePos.vx;
            D_801CAAC0.vy = effect->Pos.vy - effect->SourcePos.vy;
            D_801CAAC0.vz = effect->Pos.vz - effect->SourcePos.vz;
            distance = SquareRoot0(
                D_801CAAC0.vx * D_801CAAC0.vx + D_801CAAC0.vy * D_801CAAC0.vy + D_801CAAC0.vz * D_801CAAC0.vz);
            for (i = 0; i < 4; i++) {
                spawned =
                    (FrogProjectileData*)&g_BattleEffectSlots[BattleEffectRegister((void (*)(void))func_801B1518)];
                spawned->Pos.vx = effect->SourcePos.vx;
                spawned->Pos.vy = effect->SourcePos.vy;
                spawned->Pos.vz = effect->SourcePos.vz;
                spawned->Rotation.vy =
                    ratan2(effect->Pos.vx - effect->SourcePos.vx, effect->Pos.vz - effect->SourcePos.vz);
                spawned->Kind = i;
                spawned->Distance = distance;
                spawned->Scale = (distance * 0x1500) / 2800;
            }
        }
        if (effect->AnimationFrame == 35) {
            spawned = (FrogProjectileData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B13A0)];
            BattleGetPartPosition(
                effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &spawned->Pos);
        }
        if (effect->AnimationFrame == 45) {
            func_800BBA84(0x134, effect->TargetIndex, 0x40);
        }
        if (effect->AnimationFrame >= 45 && effect->AnimationFrame < 65) {
            for (i = 0; i < 5; i++) {
                spawned = (FrogProjectileData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B12E8)];
                BattleGetPartPosition(
                    effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &spawned->Pos);
                offset.vy = rand() % effect->unk14;
                offset.vx = offset.vz = 0;
                rotation.vx = rand() % 4096;
                rotation.vz = rand() % 4096;
                rotation.vy = 0;
                RotMatrixYXZ(&rotation, &matrix);
                matrix.t[0] = spawned->Pos.vx;
                matrix.t[1] = spawned->Pos.vy;
                matrix.t[2] = spawned->Pos.vz;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&offset, &spawned->Pos, &flag);
            }
        }
        if (effect->AnimationFrame == 50) {
            if ((D_800F836C >> effect->TargetIndex) & 1) {
                event = BattleEventQueuePush(6);
            } else if ((D_801517B4 >> effect->TargetIndex) & 1) {
                event = BattleEventQueuePush(4);
                event[8] = 0;
            } else {
                event = BattleEventQueuePush(4);
            }
            event[0] = effect->TargetIndex;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 80) {
            BattleFixedPointRampUpdateInit(0, 10);
            effect->StartFrame = -1;
        }
    }
}

void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* m);
void func_801B1878(void);

void func_801B1CDC(s32 targetMask, s32 callbackArg) {
    SVECTOR direction;
    JinraiData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1878)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->SourcePos);
    BattleGetPartPosition(targetMask, g_BattleModels[targetMask].boneIndices[0], &effect->Pos);
    effect->unk14 = g_BattleModels[targetMask].collisionRadius + 0xC8;
    effect->TargetIndex = targetMask;
    direction.vx = effect->Pos.vx - effect->SourcePos.vx;
    direction.vy = effect->Pos.vy - effect->SourcePos.vy;
    direction.vz = effect->Pos.vz - effect->SourcePos.vz;
    BattleMatrixFromDirection(&direction, &D_801CAAC8);
    func_800BBA84(0x62, callbackArg, 0x40);
}

void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_801B1CDC(s32 targetMask, s32 callbackArg);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B1EAC[];

void func_801B1E14(s32 targetMask, s32 callbackArg) {
    s32 unused[2]; // 8 bytes of frame that the function never uses

    BattleEffectRegister(func_801B1160);
    BattleSetLoadTimToVram(D_801B1EAC, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B1CDC);
    BattleFixedPointRampUpdateInit(0x1000, 0xA);
    D_800F5B70 = 0x18;
    D_800F5B71 = 0x10;
    D_800F5B72 = 0;
}
