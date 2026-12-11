//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include <psxsdk/spadstack.h>
#include "magic.h"
#include "../battle/battle.h"
#include <psxsdk/inline_c.h>

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Direction; // pad stores the bending distance.
    /* 0x0C */ SVECTOR Side;
    /* 0x14 */ s16 Width;
    /* 0x16 */ s16 WidthStep;
    /* 0x18 */ s16 Length;
    /* 0x1A */ s16 LengthStep;
    /* 0x1C */ s16 EndFrame;
    /* 0x1E */ s16 Normalize;
} TifaTriangleData;

extern SVECTOR D_801F3D60;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[2];
    /* 0x0E */ u16 VelocityY;
    /* 0x10 */ char pad10[2];
    /* 0x12 */ u16 AccelerationY;
    /* 0x14 */ u16 Scale;
    /* 0x16 */ char pad16[6];
    /* 0x1C */ s16 EndFrame;
    /* 0x1E */ s16 DrawStartFrame;
} TifaSpriteData;

typedef struct {
    /* 0x00 */ s16 Active;
    /* 0x02 */ s16 Age;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Color;
    /* 0x16 */ s16 Scale;
} TifaParticle; // size:0x18

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 Scale;
    /* 0x0E */ s16 Speed;
    /* 0x10 */ s16 SpawnFrames;
    /* 0x12 */ s16 SpawnCount;
    /* 0x14 */ char pad14[4];
    /* 0x18 */ s16 EndFrame;
    /* 0x1A */ s16 ParticleFrames;
    /* 0x1C */ char pad1C[4];
} TifaEmitterData;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ u16 Speed;
    /* 0x10 */ char pad10[8];
    /* 0x18 */ s16 FadeEnd;
    /* 0x1A */ s16 FadeStart;
    /* 0x1C */ char pad1C[4];
} TifaFadeData;

typedef struct {
    /* 0x000 */ char pad000[0xC4];
    /* 0x0C4 */ u32 Colors[2];
    /* 0x0CC */ char pad0CC[0x50];
    /* 0x11C */ VECTOR Direction;
} TifaParticleRender;

extern TifaParticle* D_801F3D48;
void func_801B18C4(void* context, s32 size, s32 firstColor, s32 secondColor);

extern CVECTOR D_801F3BBC;

extern SVECTOR D_801F3D68;
typedef union {
    BattleModelSub bone;
    MATRIX matrices[2];
} TifaModelTransform;

extern TifaModelTransform D_800FA6E0[];
extern SVECTOR D_801F533C;
extern u8 D_801F5344;
extern SVECTOR D_801F5368;
extern VECTOR D_801F5378;
extern s32 D_801F5388[];
extern s32 D_801F53B0;
extern u8 D_801F53B4[];
extern VECTOR D_801F3CF8;
extern VECTOR D_801F3D08;
extern VECTOR D_801F3D18;
extern VECTOR D_801F3D28;
extern VECTOR D_801F3D38;
extern u16 D_800D3544;
extern u16 D_800D3546;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 VelocityX;
    /* 0x0E */ s16 VelocityY;
    /* 0x10 */ s16 VelocityZ;
    /* 0x12 */ s16 AccelerationY;
    /* 0x14 */ s16 Scale;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 Angle;
    /* 0x1A */ s16 AngleStep;
    /* 0x1C */ s16 EndFrame;
    /* 0x1E */ s16 FadeStart;
} TifaBurstData;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 RotationX;
    /* 0x0E */ s16 VelocityY;
    /* 0x10 */ s16 RotationZ;
    /* 0x12 */ s16 AccelerationY;
    /* 0x14 */ s16 Scale;
    /* 0x16 */ s16 RotationStepX;
    /* 0x18 */ s16 ModelIndex;
    /* 0x1A */ s16 RotationStepZ;
    /* 0x1C */ s16 EndFrame;
    /* 0x1E */ s16 unk1E;
} TifaFallingData;

extern s32* D_801F3C04[];
extern void* D_80163C74;

extern void* D_801F3B00[];
extern s32 D_801BD138[];

// Battle effect instances.
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 Scale;
    /* 0x0E */ s16 ScaleStep;
    /* 0x10 */ s16 Angle;
    /* 0x12 */ s16 AngleStep;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 Variant;
    /* 0x18 */ s16 ClutRow;
    /* 0x1A */ s16 EndFrame;
    /* 0x1C */ char pad1C[4];
} TifaEffectData; // size:0x20

extern TifaEffectData g_BattleEffectSlots[];
extern u16 D_801F3B7C[2];
extern SVECTOR D_801F5360;
extern SVECTOR D_801F5334;
extern SVECTOR D_801F5358;
extern SVECTOR D_801F5348;
extern SVECTOR D_801F5350;
extern VECTOR D_801F3BF4;
extern s32 D_801C8C94[];
extern s32 D_801C76EC[];

typedef struct {
    /* 0x00 */ void* Vertices;
    /* 0x04 */ s32* Data;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 Result;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 Flags;
    /* 0x1C */ s32 Clip;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 Depth;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 GteFlag;
    /* 0x30 */ s32 Color;
    /* 0x34 */ char pad34[0x18];
    /* 0x4C */ SVECTOR Vertex;
} TifaRenderContext;

s32* func_801B05A8(TifaRenderContext* context, u8* vertices, s32* data, s32 parameter);

s32* func_801B07C8(TifaRenderContext* context, s32* vertices, s32* faces, s32 parameter);
s32* func_801B09FC(TifaRenderContext* context, s32* vertices, s32* faces, s32 parameter);

typedef struct {
    s32 WriteIndex;
    s32 ReadIndex;
    s32 Count;
    s32 Capacity;
    s32 PreviousWriteIndex;
    s32 PreviousPreviousWriteIndex;
    s32 Values[48];
} NightQueue;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[0x14];
    /* 0x18 */ s16 QueueIndex;
    /* 0x1A */ s16 EndFrame;
    /* 0x1C */ char pad1C[4];
} TifaTrailData;

typedef struct {
    /* 0x00 */ char pad00[0x24];
    /* 0x24 */ s32 Depth;
    /* 0x28 */ s32 PreviousDepth;
    /* 0x2C */ char pad2C[8];
    /* 0x34 */ SVECTOR Offset;
    /* 0x3C */ SVECTOR Position;
    /* 0x44 */ SVECTOR Target;
    /* 0x4C */ SVECTOR Origin;
    /* 0x54 */ char pad54[0x20];
    /* 0x74 */ s32 Screen[3];
    /* 0x80 */ char pad80[0x14];
    /* 0x94 */ s32 PreviousScreen[3];
    /* 0xA0 */ char padA0[0x14];
    /* 0xB4 */ s32 Colors[8];
} TifaTrailRender;

void func_801B1A38(TifaTrailRender* context, s32 size, u32 topColor, u32 bottomColor);

extern NightQueue D_801F3D74[];
extern SVECTOR D_801F4434[][48];
extern s32 D_801F3D5C;
void func_801B0D40(TifaTrailRender* context, s32 index, s32 count);

extern s32 D_801CAD44[];
extern s32 D_801CB0D8[];
extern s32 D_801CBB20[];
extern s32 D_801CB46C[];
extern s32 D_801CA730[];
extern EffectModel D_801CDC20;
extern void* D_801F3D50;
extern SVECTOR D_801F5034[];
extern SVECTOR D_801F5134[];
extern SVECTOR D_801F5234[];
extern s32 D_801F3D4C;
extern s32* D_801F3D54;
extern s32 D_801F3D58;
extern s32 D_801F3D70;
extern s8 D_800FAFDC;
extern u16 D_801F3B88[2];
extern u16 D_801F3B94[2];
MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);

extern DR_ENV D_801F3C9C;
extern POLY_FT4 D_801F3B34;
extern TILE D_801F3B5C;
extern DR_AREA D_801F3CDC;
extern DR_OFFSET D_801F3CE8;
extern u16 D_801F3CF4[2];
extern s32* D_8016209C;
extern CVECTOR D_800F5B70;
extern DB g_db[2];
void ReadGeomOffset(s32* x, s32* y);

void func_801B5C74(void);
void func_801B2378(s32 arg0);

void func_801BCE2C(s32 actor, s32 callbackArg, s32 variant);
void func_801BCD98(s32 targetMask, s32 callbackArg);
void func_801B1BEC(s32 count, s32 radius);
void func_801B1CD8(s32 count, s32 radius, SVECTOR* vectors);
void BattleEnqueueLoadImage(RECT* rect, u_long* ptr);

extern s32 D_801F3BC4[6];
extern s32 D_801F3BDC[6];

void func_801B6D34(void);
void func_801B7294(void);
void func_801B7090(void);
void func_801B6EA4(void);
void func_801B2758(void);

void func_801B0020(void) {
    D_801F3D50 = (void*)(D_801F3D4C + (g_dbIndex == 0 ? 0x9960 : 0x14960));
    if (g_BattleEffectCount < 2) {
        *D_801F3D54 = -1;
    }
}

EffectModel* func_801B0088(s32 targetMask, s32 callbackArg) {
    func_801BCD98(targetMask, callbackArg);
    return &D_801CDC20;
}

static void func_801B00B0(s32 actor, s32 arg1) { func_801BCE2C(actor, arg1, 1); }

static void func_801B00D0(s32 actor, s32 arg1) { func_801BCE2C(actor, arg1, 2); }

static void func_801B00F0(s32 actor, s32 arg1) { func_801BCE2C(actor, arg1, 3); }

static void func_801B0110(s32 actor, s32 arg1) { func_801BCE2C(actor, arg1, 4); }

static void func_801B0130(s32 actor, s32 arg1) { func_801BCE2C(actor, arg1, 5); }

static void func_801B0150(s32 actor, s32 arg1) { func_801BCE2C(actor, arg1, 6); }

static void func_801B0170(s32 actor, s32 arg1) { func_801BCE2C(actor, arg1, 7); }

static s32 func_801B0190(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B026C(s32 angle, MATRIX* matrix, VECTOR* axis) {
    s32 sin;
    s32 cos;
    s32 x;
    s32 y;
    s32 z;
    s32 xx;
    s32 yy;
    s32 zz;
    s32 versine;

    sin = rsin(angle);
    cos = rcos(angle);
    versine = 0x1000 - cos;
    x = axis->vx;
    y = axis->vy;
    z = axis->vz;
    xx = (x * x) >> 12;
    yy = (y * y) >> 12;
    zz = (z * z) >> 12;
    matrix->m[0][0] = xx + (((0x1000 - xx) * cos) >> 12);
    matrix->m[0][1] = ((((x * y) >> 12) * versine) >> 12) - ((z * sin) >> 12);
    matrix->m[0][2] = ((((x * z) >> 12) * versine) >> 12) + ((y * sin) >> 12);
    matrix->m[1][0] = ((((x * y) >> 12) * versine) >> 12) + ((z * sin) >> 12);
    matrix->m[1][1] = yy + (((0x1000 - yy) * cos) >> 12);
    matrix->m[1][2] = ((((y * z) >> 12) * versine) >> 12) - ((x * sin) >> 12);
    matrix->m[2][0] = ((((x * z) >> 12) * versine) >> 12) - ((y * sin) >> 12);
    matrix->m[2][1] = ((((y * z) >> 12) * versine) >> 12) + ((x * sin) >> 12);
    matrix->m[2][2] = zz + (((0x1000 - zz) * cos) >> 12);
}

static void func_801B03E8(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
    VECTOR delta;
    s32 projection;

    delta.vx = point->vx - origin->vx;
    delta.vy = point->vy - origin->vy;
    delta.vz = point->vz - origin->vz;
    projection = (normal->vx * delta.vx + normal->vy * delta.vy + normal->vz * delta.vz) >> 12;
    point->vx -= (projection * normal->vx) >> 12;
    point->vy -= (projection * normal->vy) >> 12;
    point->vz -= (projection * normal->vz) >> 12;
}

static s16 func_801B04C4(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
    VECTOR down;
    s32 pointDot;
    s32 originDot;
    s32 downDot;

    down.vx = 0;
    down.vy = -0x1000;
    down.vz = 0;
    pointDot = point->vx * normal->vx + point->vy * normal->vy + point->vz * normal->vz;
    originDot = origin->vx * normal->vx + origin->vy * normal->vy + origin->vz * normal->vz;
    downDot = (normal->vx * down.vx + normal->vy * down.vy + normal->vz * down.vz) >> 12;
    return (originDot - pointDot) / downDot;
}

typedef struct {
    /* 0x00 */ u16 Vertex[3];
    /* 0x06 */ u16 pad;
    /* 0x08 */ u32 Color[3];
} TifaGouraudFace;

s32* func_801B05A8(TifaRenderContext* context, u8* vertices, s32* data, s32 parameter) {
    TifaGouraudFace* face = (TifaGouraudFace*)(data + 1);
    POLY_G3* prim = (POLY_G3*)context->Result;
    s32 count = data[0];
    s32 i;
    s32 otShift = 0xE - context->unk0C;

    for (i = 0; i < count; i++, face++) {
        gte_ldv3(vertices + face->Vertex[0], vertices + face->Vertex[1], vertices + face->Vertex[2]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&context->Clip);
        if (context->Clip > 0) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_avsz3();
            gte_stotz(&context->Depth);
            gte_ldrgb3(&face->Color[0], &face->Color[1], &face->Color[2]);
            gte_ldrgb(&face->Color[2]);
            gte_lddp(parameter);
            gte_dpct();
            gte_strgb3(&prim->r0, &prim->r1, &prim->r2);
            setlen(prim, 6);
            if (parameter) {
                prim->code = 0x32;
            } else {
                prim->code = 0x30;
            }
            addPrim(OT_ENTRY((u32*)context->unk08, context->Depth >> otShift), prim);
            prim++;
        }
    }
    context->Result = (s32)prim;
    return (s32*)face;
}

s32 func_801B0750(TifaRenderContext* context, s32 parameter) {
    s32* primitives = (s32*)((context->Data[0] + 4) + (char*)context->Data);
    void* vertices = context->Vertices;
    context->Flags = primitives[0] & 0xFFFF0000;
    SetSpadStack(0x1F8003FC);
    func_801B05A8(context, vertices, primitives + 2, parameter);
    ResetSpadStack();
    return context->Result;
}

typedef struct {
    /* 0x00 */ u16 Vertex[3];
    /* 0x06 */ u8 Shade;
    /* 0x07 */ u8 pad;
    /* 0x08 */ s32 UvClut;
    /* 0x0C */ u16 Uv1;
    /* 0x0E */ u16 Uv2;
} TifaTexturedFace;

s32* func_801B07C8(TifaRenderContext* context, s32* vertices, s32* faces, s32 parameter) {
    TifaTexturedFace* face = (TifaTexturedFace*)(faces + 1);
    POLY_FT3* prim = (POLY_FT3*)context->Result;
    s32 count = *(u16*)faces;
    s32 i;
    s32 otShift = 0xE - context->unk0C;
    s32 flags = context->unk14;
    s32 shade;

    for (i = 0; i < count; i++, face++) {
        gte_ldv3((u8*)vertices + face->Vertex[0], (u8*)vertices + face->Vertex[1], (u8*)vertices + face->Vertex[2]);
        gte_rtpt();
        setlen(prim, 7);
        *(s32*)&prim->u1 = face->Uv1 | context->Flags;
        *(s32*)&prim->u0 = face->UvClut;
        gte_stflg(&context->GteFlag);
        if (context->GteFlag & 0x60000) {
            continue;
        }
        gte_nclip();
        *(u16*)&prim->u2 = face->Uv2;
        gte_stopz(&context->Clip);
        if (context->Clip > 0 || (flags & 1)) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_avsz3();
            gte_stotz(&context->Depth);
            shade = face->Shade;
            if (flags & 2) {
                gte_SetFarColor(shade, shade, shade);
            } else {
                context->Color = (shade << 16) | (shade << 8) | shade;
            }
            gte_ldrgb(&context->Color);
            gte_lddp(parameter);
            gte_dpcs();
            gte_strgb(&prim->r0);
            prim->code = 0x24;
            addPrim(OT_ENTRY((u32*)context->unk08, context->Depth >> otShift), prim);
            prim++;
        }
    }
    context->Result = (s32)prim;
    return (s32*)face;
}

typedef struct {
    /* 0x00 */ u16 Vertex[4];
    /* 0x08 */ s32 UvClut;
    /* 0x0C */ u16 Uv1;
    /* 0x0E */ u16 Uv2;
    /* 0x10 */ u16 Uv3;
    /* 0x12 */ u8 Shade;
    /* 0x13 */ u8 pad;
} TifaTexturedQuad;

s32* func_801B09FC(TifaRenderContext* context, s32* vertices, s32* faces, s32 parameter) {
    TifaTexturedQuad* face = (TifaTexturedQuad*)(faces + 1);
    POLY_FT4* prim = (POLY_FT4*)context->Result;
    s32 count = faces[0];
    s32 i;
    s32 otShift = 0xE - context->unk0C;
    s32 flags = context->unk14;
    s32 shade;

    for (i = 0; i < count; i++, face++) {
        gte_ldv3((u8*)vertices + face->Vertex[0], (u8*)vertices + face->Vertex[1], (u8*)vertices + face->Vertex[2]);
        gte_rtpt();
        context->Vertex = *(SVECTOR*)((u8*)vertices + face->Vertex[3]);
        setlen(prim, 9);
        *(s32*)&prim->u1 = face->Uv1 | context->Flags;
        *(s32*)&prim->u0 = face->UvClut;
        gte_stflg(&context->GteFlag);
        if (context->GteFlag & 0x60000) {
            continue;
        }
        gte_nclip();
        *(u16*)&prim->u2 = face->Uv2;
        *(u16*)&prim->u3 = face->Uv3;
        gte_stopz(&context->Clip);
        if (context->Clip > 0 || (flags & 1)) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_ldv0(&context->Vertex);
            gte_rtps();
            gte_stsxy(&prim->x3);
            gte_avsz4();
            gte_stotz(&context->Depth);
            shade = face->Shade;
            if (flags & 2) {
                gte_SetFarColor(shade, shade, shade);
            } else {
                context->Color = (shade << 16) | (shade << 8) | shade;
            }
            gte_ldrgb(&context->Color);
            gte_lddp(parameter);
            gte_dpcs();
            gte_strgb(&prim->r0);
            prim->code = 0x2C;
            addPrim(OT_ENTRY((u32*)context->unk08, context->Depth >> otShift), prim);
            prim++;
        }
    }
    context->Result = (s32)prim;
    return (s32*)face;
}

s32 func_801B0CA4(TifaRenderContext* context, s32 parameter) {
    s32* data = context->Data + 1;
    s32* vertices = (s32*)((char*)data + context->Data[0]);
    context->Flags = vertices[0] & 0xFFFF0000;
    SetSpadStack(0x1F8003FC);
    vertices = func_801B07C8(context, data, vertices, parameter);
    func_801B09FC(context, data, vertices, parameter);
    ResetSpadStack();
    return context->Result;
}

void func_801B0D40(TifaTrailRender* context, s32 index, s32 count) {
    CVECTOR* colors;
    POLY_G4* quad;
    s32 depth;
    s32 slot;
    s32 colorA;
    s32 colorB;
    s32 colorC;
    s32 colorD;

    colors = (CVECTOR*)context->Colors;
    depth = (0x1000 / count) * index;
    SetFarColor(colors[0].r, colors[0].g, colors[0].b);
    DpqColor(&colors[1], depth, &colors[2]);
    colorA = context->Colors[2];
    colorB = context->Colors[3];
    SetFarColor(colors[4].r, colors[4].g, colors[4].b);
    DpqColor(&colors[5], depth, &colors[6]);

    colorC = context->Colors[6];
    colorD = context->Colors[7];
    slot = (context->Depth + context->PreviousDepth) >> 3;
    quad = D_801F3D50;
    *(s32*)&quad->x0 = context->Screen[0];
    *(s32*)&quad->x1 = context->Screen[2];
    *(s32*)&quad->x2 = context->PreviousScreen[0];
    *(s32*)&quad->x3 = context->PreviousScreen[2];
    *(s32*)&quad->r0 = colorA;
    *(s32*)&quad->r1 = colorC;
    *(s32*)&quad->r2 = colorB;
    *(s32*)&quad->r3 = colorD;
    setlen(quad, 8);
    setcode(quad, 0x3A);
    addPrim(&g_cDb->unk70[slot], quad);

    quad++;
    *(s32*)&quad->x0 = context->Screen[2];
    *(s32*)&quad->x1 = context->Screen[1];
    *(s32*)&quad->x2 = context->PreviousScreen[2];
    *(s32*)&quad->x3 = context->PreviousScreen[1];
    *(s32*)&quad->r0 = colorC;
    *(s32*)&quad->r1 = colorA;
    *(s32*)&quad->r2 = colorD;
    *(s32*)&quad->r3 = colorB;
    setlen(quad, 8);
    setcode(quad, 0x3A);
    addPrim(&g_cDb->unk70[slot], quad);

    quad++;
    D_801F3D50 = quad;
}

void func_801B0F3C(TifaTrailRender* context, s32 index, s32 count) {
    POLY_G4* poly;
    s32 interp;
    s32 slot;
    s32 farColor;
    s32 color;
    u8* rgb;

    interp = (0x1000 / count) * index;
    rgb = (u8*)context->Colors;
    SetFarColor(rgb[0], rgb[1], rgb[2]);
    DpqColor((CVECTOR*)&context->Colors[1], interp, (CVECTOR*)&context->Colors[2]);

    color = context->Colors[2];
    farColor = context->Colors[3];
    slot = (context->Depth + context->PreviousDepth) >> 3;
    poly = D_801F3D50;
    *(s32*)&poly->x0 = context->Screen[0];
    *(s32*)&poly->x1 = context->Screen[1];
    *(s32*)&poly->x2 = context->PreviousScreen[0];
    *(s32*)&poly->x3 = context->PreviousScreen[1];
    *(s32*)&poly->r0 = color;
    *(s32*)&poly->r1 = color;
    *(s32*)&poly->r2 = farColor;
    *(s32*)&poly->r3 = farColor;
    setlen(poly, 8);
    setcode(poly, 0x3A);
    addPrim(&g_cDb->unk70[slot], poly);
    poly++;
    D_801F3D50 = poly;
}

static void func_801B107C(SVECTOR* from, SVECTOR* to, s32 color) {
    long interp;
    long flag;
    s32 depth;
    LINE_G2* line;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    line = D_801F3D50;
    depth = RotTransPers(from, (long*)&line->x0, &interp, &flag);
    RotTransPers(to, (long*)&line->x1, &interp, &flag);
    *(s32*)&line->r0 = color;
    *(s32*)&line->r1 = color;
    setlen(line, 4);
    setcode(line, 0x52);
    addPrim(&g_cDb->unk70[depth >> 2], line);
    line++;
    D_801F3D50 = line;
}

s32 func_801B1180(u8* arg0, SVECTOR* v0, SVECTOR* v1, SVECTOR* v2) {
    gte_ldv3(v0, v1, v2);
    gte_rtpt();
    gte_stsxy3(arg0 + 0x74, arg0 + 0x78, arg0 + 0x7C);
    gte_stszotz(arg0 + 0x24);
    return (s32)(arg0 + 0x7C);
}

void func_801B11D8(NightQueue* queue, s32 value) {
    s32 writeIndex;
    s32 readIndex;
    s32 count;
    s32 capacity;

    readIndex = queue->ReadIndex;
    count = queue->Count;
    capacity = queue->Capacity;
    queue->PreviousPreviousWriteIndex = queue->PreviousWriteIndex;
    writeIndex = queue->PreviousWriteIndex = queue->WriteIndex;
    queue->Values[writeIndex++] = value;
    count++;
    if (writeIndex >= capacity) {
        writeIndex = 0;
    }
    if (count >= capacity) {
        count = capacity;
    }
    if (writeIndex == readIndex) {
        readIndex++;
        count--;
        if (readIndex >= capacity) {
            readIndex = 0;
        }
    }
    queue->WriteIndex = writeIndex;
    queue->ReadIndex = readIndex;
    queue->Count = count;
    queue->Capacity = capacity;
}

void func_801B1258(MATRIX* matrix, SVECTOR* from, SVECTOR* to) {
    SVECTOR offset;
    MATRIX inverse;
    MATRIX combined;

    offset.vx = matrix->t[0] - g_BattleWorldView.m.t[0];
    offset.vy = matrix->t[1] - g_BattleWorldView.m.t[1];
    offset.vz = matrix->t[2] - g_BattleWorldView.m.t[2];
    TransposeMatrix(&g_BattleWorldView.m, &inverse);
    ApplyMatrixSV(&inverse, &offset, &offset);
    MulMatrix0(&inverse, matrix, &combined);
    ApplyMatrixSV(&combined, from, to);
    to->vx += offset.vx;
    to->vy += offset.vy;
    to->vz += offset.vz;
}

void func_801B135C(RECT* source, RECT* destination) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    s32 savedX;
    s32 savedY;
    s32 widthRatio;
    s32 heightRatio;
    TifaRenderContext* context;
    u16* drawOffset;

    widthRatio = source->w / destination->w;
    heightRatio = source->h / destination->h;
    if ((g_BattleModels[D_801F3D5C].rootRot.vy + 0x800) & 0xFFF) {
        rotation.vx = 0x400;
        rotation.vy = 0x800;
        rotation.vz = 0;
        matrix.t[0] = source->x / widthRatio;
        matrix.t[1] = -(source->y / heightRatio);
    } else {
        rotation.vx = 0x400;
        rotation.vy = 0;
        rotation.vz = 0;
        matrix.t[0] = -(source->x / widthRatio);
        matrix.t[1] = source->y / heightRatio;
    }
    matrix.t[2] = 0x200;
    RotMatrix(&rotation, &matrix);
    scale.vx = 0x1000 / widthRatio;
    scale.vz = 0x1000 / heightRatio;
    scale.vy = 1;
    ScaleMatrix(&matrix, &scale);
    SetDrawEnv(&D_801F3C9C, &g_db[g_dbIndex ^ 1].draw);
    AddPrim(&g_cDb->unk4080[1], &D_801F3C9C);
    AddPrim(&g_cDb->unk4080[1], &D_801F3B34);
    ReadGeomOffset(&savedX, &savedY);
    SetGeomOffset(destination->w / 2, destination->h / 2);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    context = (TifaRenderContext*)0x1F800000;
    context->Data = D_8016209C;
    context->unk0C = 0;
    context->unk14 = 1;
    context->Result = (s32)D_801F3D50;
    context->unk08 = (s32)&g_cDb->unk4080[1];
    SetFarColor(D_800F5B70.r, D_800F5B70.g, D_800F5B70.b);
    D_801F3D50 = (void*)func_801B0CA4(context, 0x100);
    SetGeomOffset(savedX, savedY);
    AddPrim(&g_cDb->unk4080[1], &D_801F3B5C);
    SetDrawArea(&D_801F3CDC, destination);
    AddPrim(&g_cDb->unk4080[1], &D_801F3CDC);
    drawOffset = D_801F3CF4;
    drawOffset[0] = destination->x;
    drawOffset[1] = destination->y;
    SetDrawOffset(&D_801F3CE8, drawOffset);
    AddPrim(&g_cDb->unk4080[1], &D_801F3CE8);
}

void func_801B17C0(s16 actor, s16* minY, s16* maxY) {
    SVECTOR pos;
    s32 i;
    s32 min = 0x7FFF;
    s32 max = -0x8000;

    for (i = 0; i < g_BattleModels[actor].numBones; i++) {
        BattleGetPartPosition(actor, i, &pos);
        if (pos.vy < min) {
            min = pos.vy;
        }
        if (max < pos.vy) {
            max = pos.vy;
        }
    }
    *minY = min;
    *maxY = max;
}

void func_801B18C4(void* context, s32 size, s32 firstColor, s32 secondColor) {
    TifaTrailRender* render = context;
    POLY_G3* poly;
    SVECTOR* vertex;
    s32 i;

    render->Offset.vx = render->Offset.vy = render->Offset.vz = 0;
    gte_ldv0(&render->Offset);
    gte_rtps();
    gte_stsxy(&render->Colors[0]);
    gte_stszotz(&render->Depth);
    poly = D_801F3D50;
    gte_ldv0(D_801F5034);
    gte_rtps();
    gte_stsxy(&render->Colors[1]);
    for (i = 1; i <= size; i++) {
        render->Colors[2] = render->Colors[1];
        vertex = D_801F5034;
        if (i != size) {
            vertex = &D_801F5034[i];
        }
        gte_ldv0(vertex);
        gte_rtps();
        gte_stsxy(&render->Colors[1]);
        *(s32*)&poly->x0 = render->Colors[0];
        *(s32*)&poly->x1 = render->Colors[1];
        *(s32*)&poly->x2 = render->Colors[2];
        setlen(poly, 6);
        *(s32*)&poly->r0 = firstColor;
        *(s32*)&poly->r2 = secondColor;
        *(s32*)&poly->r1 = secondColor;
        poly->code = 0x32;
        addPrim(&g_cDb->unk70[render->Depth >> 2], poly);
        poly++;
    }
    D_801F3D50 = poly;
}

void func_801B1A38(TifaTrailRender* context, s32 size, u32 topColor, u32 bottomColor) {
    POLY_G4* poly;
    SVECTOR* top;
    SVECTOR* bottom;
    s32 i;

    poly = D_801F3D50;
    gte_ldv0(D_801F5134);
    gte_rtps();
    gte_stsxy(&context->Colors[1]);
    gte_ldv0(D_801F5234);
    gte_rtps();
    gte_stsxy(&context->Colors[5]);
    gte_stszotz(&context->Depth);
    for (i = 1; i <= size; i++) {
        context->Colors[2] = context->Colors[1];
        context->Colors[6] = context->Colors[5];
        top = D_801F5134;
        if (i != size) {
            top = &D_801F5134[i];
        }
        gte_ldv0(top);
        gte_rtps();
        gte_stsxy(&context->Colors[1]);
        bottom = D_801F5234;
        if (i != size) {
            bottom = &D_801F5234[i];
        }
        gte_ldv0(bottom);
        gte_rtps();
        gte_stsxy(&context->Colors[5]);
        *(s32*)&poly->x0 = context->Colors[2];
        *(s32*)&poly->x1 = context->Colors[1];
        *(s32*)&poly->x2 = context->Colors[6];
        *(s32*)&poly->x3 = context->Colors[5];
        setlen(poly, 8);
        *(s32*)&poly->r0 = *(s32*)&poly->r1 = topColor;
        *(s32*)&poly->r2 = *(s32*)&poly->r3 = bottomColor;
        poly->code = 0x3A;
        addPrim(&g_cDb->unk70[context->Depth >> 2], poly);
        poly++;
    }
    D_801F3D50 = poly;
}

void func_801B1BEC(s32 count, s32 radius) {
    s32 i;
    s32 angle;
    s32 step;
    s32 y;

    i = 0;
    step = 0x1000 / count;
    for (; i < count; i++) {
        angle = i * step;
        D_801F5034[i].vx = (radius * rcos(angle)) >> 12;
        y = (radius * rsin(angle)) >> 12;
        D_801F5034[i].vz = 0;
        D_801F5034[i].vy = y;
    }
}

void func_801B1CD8(s32 count, s32 radius, SVECTOR* vectors) {
    s32 i;
    s32 angle;
    s32 step;
    s32 y;

    i = 0;
    step = 0x1000 / count;
    for (; i < count; i++) {
        angle = i * step;
        vectors[i].vx = (radius * rcos(angle)) >> 12;
        y = (radius * rsin(angle)) >> 12;
        vectors[i].vz = 0;
        vectors[i].vy = y;
    }
}

void func_801B1DB0(NightQueue* queue, SVECTOR* vertices, SVECTOR* target, SVECTOR* origin, s32 angleStep) {
    char pad[24]; // Original stack reservation.
    VECTOR sourceDirection;
    VECTOR targetDirection;
    VECTOR axis;
    VECTOR rotated;
    MATRIX matrix;
    SVECTOR* previous;
    s32 segments;
    s32 sourceRadius;
    s32 targetRadius;
    s32 radiusStep;
    s32 i;

    if (queue->Count != 0) {
        previous = (SVECTOR*)queue->Values[queue->PreviousWriteIndex];
        sourceDirection.vx = previous->vx - origin->vx;
        sourceDirection.vy = previous->vy - origin->vy;
        sourceDirection.vz = previous->vz - origin->vz;
        sourceRadius = ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&sourceDirection, &sourceDirection);
        sourceRadius = SquareRoot0(sourceRadius);
        targetDirection.vx = target->vx - origin->vx;
        targetDirection.vy = target->vy - origin->vy;
        targetDirection.vz = target->vz - origin->vz;
        targetRadius = ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&targetDirection, &targetDirection);
        targetRadius = SquareRoot0(targetRadius);
        segments = func_801B0190(&sourceDirection, &targetDirection, &axis);
        segments /= angleStep;
        if (segments >= 2) {
            if (segments >= 4) {
                segments--;
            }
            radiusStep = (targetRadius - sourceRadius) / segments;
            for (i = 1; i < segments; i++) {
                func_801B026C(angleStep * i, &matrix, &axis);
                ApplyMatrixLV(&matrix, &sourceDirection, &rotated);
                sourceRadius += radiusStep;
                vertices[queue->WriteIndex].vx = ((sourceRadius * rotated.vx) >> 12) + origin->vx;
                vertices[queue->WriteIndex].vy = ((sourceRadius * rotated.vy) >> 12) + origin->vy;
                vertices[queue->WriteIndex].vz = ((sourceRadius * rotated.vz) >> 12) + origin->vz;
                func_801B11D8(queue, (s32)&vertices[queue->WriteIndex]);
            }
        }
    }
    vertices[queue->WriteIndex] = *target;
    func_801B11D8(queue, (s32)&vertices[queue->WriteIndex]);
}

void func_801B2094(NightQueue* queue, SVECTOR* vertices, SVECTOR* target, SVECTOR* origin, s32 angleStep) {
    char pad[24]; // Original stack reservation.
    VECTOR sourceDirection;
    VECTOR targetDirection;
    VECTOR axis;
    VECTOR rotated;
    MATRIX matrix;
    SVECTOR* previous;
    s32 segments;
    s32 sourceRadius;
    s32 targetRadius;
    s32 radiusStep;
    s32 i;

    if (queue->Count != 0) {
        previous = (SVECTOR*)queue->Values[queue->PreviousWriteIndex];
        sourceDirection.vx = previous->vx - origin->vx;
        sourceDirection.vy = previous->vy - origin->vy;
        sourceDirection.vz = previous->vz - origin->vz;
        sourceRadius = ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&sourceDirection, &sourceDirection);
        sourceRadius = SquareRoot0(sourceRadius);
        targetDirection.vx = target->vx - origin->vx;
        targetDirection.vy = target->vy - origin->vy;
        targetDirection.vz = target->vz - origin->vz;
        targetRadius = ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&targetDirection, &targetDirection);
        targetRadius = SquareRoot0(targetRadius);
        segments = func_801B0190(&sourceDirection, &targetDirection, &axis);
        segments /= angleStep;
        if (segments >= 2) {
            if (segments >= 4) {
                segments--;
            }
            radiusStep = (targetRadius - sourceRadius) / segments;
            for (i = 1; i < segments; i++) {
                func_801B026C(angleStep * i, &matrix, &axis);
                ApplyMatrixLV(&matrix, &sourceDirection, &rotated);
                sourceRadius += radiusStep;
                vertices[queue->WriteIndex].vx = ((sourceRadius * rotated.vx) >> 12) + origin->vx;
                vertices[queue->WriteIndex].vy = ((sourceRadius * rotated.vy) >> 12) + origin->vy;
                vertices[queue->WriteIndex].vz = ((sourceRadius * rotated.vz) >> 12) + origin->vz;
                func_801B11D8(queue, (s32)&vertices[queue->WriteIndex]);
            }
        }
    }
    vertices[queue->WriteIndex] = *target;
    func_801B11D8(queue, (s32)&vertices[queue->WriteIndex]);
}

void func_801B2378(s32 arg0) {
    SVECTOR pos;
    s32 actor;
    s32 bone;

    if (arg0 != 0) {
        actor = D_801F3D5C;
        bone = 0x17;
    } else {
        actor = D_801F3D5C;
        bone = 0x10;
    }
    BattleGetPartPosition(actor, bone, &pos);
    BattleSpawnSparkleEffect(&pos, 0x1000, 0x1000);
    pos.vx = (s16)(pos.vx - 50) + rand() % 100;
    pos.vy = pos.vy + rand() % 30;
    pos.vz = (s16)(pos.vz - 50) + rand() % 100;
    BattleSpawnSparkleEffect(&pos, 0x1000, 0x1000);
}

static void func_801B24A8(void) {
    TifaEffectData* effect;
    SpriteRenderDesc* desc;
    u16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = D_801F3B7C;
    frameSlot[0] = effect->AnimationFrame | 0x8000;
    D_801F3B7C[1] = effect->ClutRow << 6;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, -(effect->Scale >> 3));
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    D_801F3D50 = func_800D4D90(desc, (u_long**)g_cDb->unk70, 12, D_801F3D50);
    if (effect->AnimationFrame >= 7) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

static void func_801B258C(void) {
    TifaEffectData* effect;
    SpriteRenderDesc* desc;
    u16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = D_801F3B88;
    frameSlot[0] = effect->AnimationFrame | 0x8000;
    D_801F3B88[1] = effect->ClutRow << 6;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, -(effect->Scale >> 3));
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    D_801F3D50 = func_800D4D90(desc, (u_long**)g_cDb->unk70, 12, D_801F3D50);
    if (effect->AnimationFrame >= 7) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B2670(void) {
    TifaEffectData* effect;
    SpriteRenderDesc* desc;
    u16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = D_801F3B94;
    frameSlot[0] = effect->AnimationFrame | 0x8000;
    D_801F3B94[1] = effect->ClutRow << 6;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, -(effect->Scale >> 3));
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    D_801F3D50 = func_800D4D90(desc, (u_long**)g_cDb->unk70, 12, D_801F3D50);
    if (effect->AnimationFrame >= effect->EndFrame) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

extern s32 D_801C83D8[];
extern s32 D_801F3B98[];

void func_801B2758(void) {
    ModelRenderDesc* desc;
    TifaEffectData* effect;
    s32 product;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    product = effect->Scale * D_801F3B98[effect->AnimationFrame];
    BattleSetBillboardMatrix(&effect->Pos, (product << 4) >> 16, -(product >> 16));

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801C83D8;
    desc->flags = MODEL_SEMI_TRANS | MODEL_DEPTH_CUE;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    D_801F3D50 = func_800D29D4(desc, g_cDb->unk70, 12, D_801F3D50);

    if (effect->AnimationFrame >= 4) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame += 1;
    }
}

extern s32 D_801F3BAC[];

void func_801B286C(void) {
    ModelRenderDesc* desc;
    TifaEffectData* effect;
    s32 product;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    product = effect->Scale * D_801F3BAC[effect->AnimationFrame];
    BattleSetBillboardMatrix(&effect->Pos, (product << 4) >> 16, -(product >> 16));

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801C83D8;
    desc->flags = MODEL_SEMI_TRANS | MODEL_DEPTH_CUE;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    D_801F3D50 = func_800D29D4(desc, g_cDb->unk70, 12, D_801F3D50);

    if (effect->AnimationFrame >= 2) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame += 1;
    }
}

void func_801B2980(void) {
    TifaFadeData* effect;
    MATRIX* matrix;
    u32 topColor;
    u32 topDepthColor;
    u32 bottomColor;
    u32 bottomDepthColor;
    s32 fade;
    s16 nextFrame;

    effect = (TifaFadeData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = BattleSetBillboardMatrix(&effect->Pos, (s16)effect->Scale, -((s16)effect->Scale >> 3));
    if (effect->AnimationFrame >= effect->FadeStart) {
        fade = (0x1000 / (effect->FadeEnd - effect->FadeStart)) * (effect->AnimationFrame - effect->FadeStart);
    } else {
        fade = 0;
    }
    topColor = 0x785858;
    bottomColor = 0x280202;
    SetFarColor(0, 0, 0);
    DpqColor((CVECTOR*)&topColor, fade, (CVECTOR*)&topDepthColor);
    DpqColor((CVECTOR*)&bottomColor, fade, (CVECTOR*)&bottomDepthColor);
    if (matrix->t[2] > 0) {
        func_801B1A38((TifaTrailRender*)0x1F800000, 0x20, topDepthColor, bottomDepthColor);
    }
    if (effect->AnimationFrame >= effect->FadeEnd) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->Scale += effect->Speed;
        effect->Speed -= (s16)effect->Speed >> 2;
        effect->AnimationFrame = nextFrame;
    }
}

void func_801B2B10(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    TifaEffectData* effect;
    ModelRenderDesc* desc;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801CA730;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    if (effect->AnimationFrame >= effect->EndFrame) {
        desc->color = (0x1000 / (effect->ClutRow - effect->EndFrame)) * (effect->AnimationFrame - effect->EndFrame);
    }
    SetFarColor(0, 0, 0);
    D_801F3D50 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 12, D_801F3D50);
    if (effect->AnimationFrame >= effect->ClutRow) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Scale += effect->ScaleStep;
        effect->AnimationFrame++;
    }
}

void func_801B2CEC(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    TifaEffectData* effect;
    ModelRenderDesc* desc;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801CA730;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    if (effect->AnimationFrame >= effect->EndFrame) {
        desc->color = (0x1000 / (effect->ClutRow - effect->EndFrame)) * (effect->AnimationFrame - effect->EndFrame);
    }
    SetFarColor(0, 0, 0);
    D_801F3D50 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 12, D_801F3D50);
    if (effect->AnimationFrame >= effect->ClutRow) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Scale += effect->ScaleStep;
        effect->ScaleStep -= effect->ScaleStep / effect->AngleStep;
        effect->AnimationFrame++;
    }
}

void func_801B2F08(void) {
    TifaEmitterData* effect;
    TifaParticleRender* context;
    MATRIX* matrix;
    s32 value;
    s32 i;
    s32 slot;
    s32 scale;

    context = (TifaParticleRender*)0x1F800000;
    context->Colors[0] = 0x523020;
    context->Colors[1] = 0x100402;
    effect = (TifaEmitterData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 100; i++) {
        if (D_801F3D48[i].Active != 0) {
            matrix = BattleSetBillboardMatrix(&D_801F3D48[i].Pos, D_801F3D48[i].Scale, -(D_801F3D48[i].Scale >> 3));
            value = D_801F3D48[i].Color + context->Colors[0];
            if (matrix->t[2] > 0) {
                func_801B18C4(context, 8, value, context->Colors[1]);
            }
            if (D_80062D98 == 0) {
                D_801F3D48[i].Pos.vx += D_801F3D48[i].Velocity.vx;
                D_801F3D48[i].Pos.vy += D_801F3D48[i].Velocity.vy;
                D_801F3D48[i].Pos.vz += D_801F3D48[i].Velocity.vz;
                D_801F3D48[i].Scale -= (u16)D_801F3D48[i].Age * 2;
                if (D_801F3D48[i].Age >= effect->ParticleFrames) {
                    D_801F3D48[i].Active = 0;
                }
                D_801F3D48[i].Age++;
            }
        }
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= effect->EndFrame) {
            effect->StartFrame = -1;
        }
        if (effect->AnimationFrame < effect->SpawnFrames) {
            scale = effect->Scale << 4;
            for (i = 0; i < effect->SpawnCount; i++) {
                for (slot = 0; slot < 100; slot++) {
                    if (D_801F3D48[slot].Active == 0) {
                        break;
                    }
                }
                if (slot >= 100) {
                    break;
                }
                D_801F3D48[slot].Active = 1;
                D_801F3D48[slot].Age = 0;
                D_801F3D48[slot].Pos = effect->Pos;
                context->Direction.vx = rand() % 4096 - 2048;
                context->Direction.vy = rand() % 4096 - 2048;
                context->Direction.vz = rand() % 4096 - 2048;
                VectorNormal(&context->Direction, &context->Direction);
                value = effect->Speed + rand() % (effect->Speed >> 1);
                D_801F3D48[slot].Velocity.vx = (value * context->Direction.vx) >> 12;
                D_801F3D48[slot].Velocity.vy = (value * context->Direction.vy) >> 12;
                D_801F3D48[slot].Velocity.vz = (value * context->Direction.vz) >> 12;
                D_801F3D48[slot].Color = rand() % 48;
                value = rand() % 2048 + 2560;
                D_801F3D48[slot].Scale = (scale * value) >> 12;
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B3354(void) {
    TifaTriangleData* effect;
    SVECTOR point;
    SVECTOR end;
    VECTOR axis;
    MATRIX rotation;
    s32 depthCue;
    s32 flags;
    s32 depth;
    s32 scale;
    POLY_G3* triangle;

    effect = (TifaTriangleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    scale = effect->Length;
    point.vx = D_801F3D60.vx + ((scale * effect->Direction.vx) >> 12);
    point.vy = D_801F3D60.vy + ((scale * effect->Direction.vy) >> 12);
    point.vz = D_801F3D60.vz + ((scale * effect->Direction.vz) >> 12);
    scale = effect->Width;
    end.vx = point.vx + ((scale * effect->Side.vx) >> 12);
    end.vy = point.vy + ((scale * effect->Side.vy) >> 12);
    end.vz = point.vz + ((scale * effect->Side.vz) >> 12);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    triangle = D_801F3D50;
    depth = RotAverage3(
        &D_801F3D60, &point, &end, (s32*)&triangle->x0, (s32*)&triangle->x1, (s32*)&triangle->x2, &depthCue, &flags);
    if (depth > 0) {
        *(s32*)&triangle->r0 = 0xA08080;
        *(s32*)&triangle->r1 = 0x40404;
        *(s32*)&triangle->r2 = 0x40404;
        setPolyG3(triangle);
        setSemiTrans(triangle, 1);
        addPrim(&g_cDb->unk70[depth >> 2], triangle);
        triangle++;
    }
    D_801F3D50 = triangle;
    if (effect->AnimationFrame >= effect->EndFrame) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < (effect->EndFrame >> 1)) {
            effect->Width += effect->WidthStep;
        } else {
            effect->Width -= effect->WidthStep;
        }
        effect->Length += effect->LengthStep;
        axis.vx = effect->Direction.vx;
        axis.vy = effect->Direction.vy;
        axis.vz = effect->Direction.vz;
        func_801B026C(rand() % 60 + 30, &rotation, &axis);
        ApplyMatrixSV(&rotation, &effect->Side, &effect->Side);
        if (effect->Normalize) {
            scale = effect->Direction.pad;
            point.vx += (scale * effect->Side.vx) >> 12;
            point.vy += (scale * effect->Side.vy) >> 12;
            point.vz += (scale * effect->Side.vz) >> 12;
            point.vx -= D_801F3D60.vx;
            point.vy -= D_801F3D60.vy;
            point.vz -= D_801F3D60.vz;
            VectorNormalSS(&point, &effect->Direction);
        }
        effect->AnimationFrame++;
    }
}

static void func_801B36F4(void) {
    TifaTrailData* effect;
    TifaTrailRender* context;
    SVECTOR* offset;
    NightQueue* first;
    NightQueue* second;
    NightQueue* third;
    SVECTOR* firstVertices;
    SVECTOR* secondVertices;
    SVECTOR* thirdVertices;
    s32 index;
    s32 nextIndex;
    s32 count;
    s32 i;

    effect = (TifaTrailData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    context = (TifaTrailRender*)0x1F800000;
    first = &D_801F3D74[effect->QueueIndex];
    second = &D_801F3D74[effect->QueueIndex + 1];
    third = &D_801F3D74[effect->QueueIndex + 2];
    firstVertices = D_801F4434[effect->QueueIndex];
    secondVertices = D_801F4434[effect->QueueIndex + 1];
    thirdVertices = D_801F4434[effect->QueueIndex + 2];
    if (D_80062D98 == 0 && effect->AnimationFrame < effect->EndFrame) {
        context->Offset.vx = -170;
        context->Offset.vy = 0;
        context->Offset.vz = -80;
        func_801B1258(
            &g_BattleModels[D_801F3D5C].boneTransforms[32].m, &context->Offset, &firstVertices[first->WriteIndex]);
        func_801B11D8(first, (s32)&firstVertices[first->WriteIndex]);
        offset = (SVECTOR*)0x1F800034;
        offset->vx = -110;
        offset->vy = -120;
        offset->vz = -80;
        func_801B1258(&g_BattleModels[D_801F3D5C].boneTransforms[32].m, offset, &secondVertices[second->WriteIndex]);
        func_801B11D8(second, (s32)&secondVertices[second->WriteIndex]);
        offset->vx = -110;
        offset->vy = 120;
        offset->vz = -80;
        func_801B1258(&g_BattleModels[D_801F3D5C].boneTransforms[32].m, offset, &thirdVertices[third->WriteIndex]);
        func_801B11D8(third, (s32)&thirdVertices[third->WriteIndex]);
    }
    if (effect->AnimationFrame == 0) {
        effect->AnimationFrame++;
    } else {
        SetRotMatrix(&g_BattleWorldView.m);
        SetTransMatrix(&g_BattleWorldView.m);
        context->Colors[0] = 0x201010;
        context->Colors[1] = context->Colors[2] = 0x60000;
        context->Colors[4] = 0x785858;
        context->Colors[5] = context->Colors[6] = 0x280202;
        index = first->ReadIndex;
        count = first->Count - 1;
        func_801B1180((u8*)context, (SVECTOR*)second->Values[index], (SVECTOR*)third->Values[index],
                      (SVECTOR*)first->Values[index]);
        for (i = 1; i <= count; i++) {
            if (index >= first->Capacity) {
                index = 0;
            }
            nextIndex = index + 1;
            if (nextIndex >= first->Capacity) {
                nextIndex = 0;
            }
            context->PreviousScreen[0] = context->Screen[0];
            context->PreviousScreen[1] = context->Screen[1];
            context->PreviousScreen[2] = context->Screen[2];
            context->PreviousDepth = context->Depth;
            context->Colors[3] = context->Colors[2];
            context->Colors[7] = context->Colors[6];
            func_801B1180((u8*)context, (SVECTOR*)second->Values[nextIndex], (SVECTOR*)third->Values[nextIndex],
                          (SVECTOR*)first->Values[nextIndex]);
            index++;
            func_801B0D40(context, i, count);
        }
        if (D_80062D98 == 0) {
            if (effect->AnimationFrame >= effect->EndFrame) {
                first->ReadIndex++;
                second->ReadIndex++;
                third->ReadIndex++;
                first->Count--;
                second->Count--;
                third->Count--;
                if (first->ReadIndex >= first->Capacity) {
                    first->ReadIndex = second->ReadIndex = third->ReadIndex = 0;
                }
                if (first->Count == 0) {
                    effect->StartFrame = -1;
                }
            }
            effect->AnimationFrame++;
        }
    }
}

void func_801B3B84(void) {
    TifaEffectData* effect;
    TifaEffectData* child;
    TifaTrailRender* context;
    s32 scale;
    s32 size;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        context = (TifaTrailRender*)0x1F800000;
        if (effect->AnimationFrame == 5 || effect->AnimationFrame == 9 || effect->AnimationFrame == 12) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B24A8)];
            context->Offset.vx = 0;
            context->Offset.vy = 0;
            context->Offset.vz = -300;
            func_801B1258(&g_BattleModels[D_801F3D5C].boneTransforms[32].m, &context->Offset, &child->Pos);
            child->Pos.vx += rand() % 100 - 50;
            child->Pos.vy += rand() % 100 - 50;
            child->Pos.vz += rand() % 100 - 50;
            size = 0x1400;
            if (effect->AnimationFrame == 12) {
                scale = rand() % 0x600 + 0x1000;
            } else {
                scale = rand() % 0x800 + 0xA00;
            }
            child->Scale = (size * scale) >> 12;
            child->ClutRow = 2;
            ((void (*)(s32, s32, s32))BattleAkaoCommand)(0x20, BattlePositionToStereoPan(&child->Pos), 0x15B);
        }
        if (effect->AnimationFrame == 1) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B36F4)];
            child->EndFrame = 4;
            child->ClutRow = D_801F3D70;
            D_801F3D74[D_801F3D70].WriteIndex = D_801F3D74[D_801F3D70].ReadIndex = D_801F3D74[D_801F3D70].Count = 0;
            D_801F3D74[D_801F3D70].Capacity = 5;
            if (++D_801F3D70 >= 8) {
                D_801F3D70 = 0;
            }
            D_801F3D74[D_801F3D70].WriteIndex = D_801F3D74[D_801F3D70].ReadIndex = D_801F3D74[D_801F3D70].Count = 0;
            D_801F3D74[D_801F3D70].Capacity = 5;
            if (++D_801F3D70 >= 8) {
                D_801F3D70 = 0;
            }
            D_801F3D74[D_801F3D70].WriteIndex = D_801F3D74[D_801F3D70].ReadIndex = D_801F3D74[D_801F3D70].Count = 0;
            D_801F3D74[D_801F3D70].Capacity = 5;
            if (++D_801F3D70 >= 8) {
                D_801F3D70 = 0;
            }
        }
        if (effect->AnimationFrame == 7) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B36F4)];
            child->EndFrame = 6;
            child->ClutRow = D_801F3D70;
            D_801F3D74[D_801F3D70].WriteIndex = D_801F3D74[D_801F3D70].ReadIndex = D_801F3D74[D_801F3D70].Count = 0;
            D_801F3D74[D_801F3D70].Capacity = 7;
            if (++D_801F3D70 >= 8) {
                D_801F3D70 = 0;
            }
            D_801F3D74[D_801F3D70].WriteIndex = D_801F3D74[D_801F3D70].ReadIndex = D_801F3D74[D_801F3D70].Count = 0;
            D_801F3D74[D_801F3D70].Capacity = 7;
            if (++D_801F3D70 >= 8) {
                D_801F3D70 = 0;
            }
            D_801F3D74[D_801F3D70].WriteIndex = D_801F3D74[D_801F3D70].ReadIndex = D_801F3D74[D_801F3D70].Count = 0;
            D_801F3D74[D_801F3D70].Capacity = 7;
            if (++D_801F3D70 >= 8) {
                D_801F3D70 = 0;
            }
        }
        if (effect->AnimationFrame == 5 || effect->AnimationFrame == 12) {
            BattleSpawnPartFlickerEffect(D_801F3D5C);
            if (effect->AnimationFrame == 12) {
                func_800D5774(effect->unk14);
            }
        }
        if (effect->AnimationFrame >= 20) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B416C(void) {
    VECTOR direction;
    TifaTrailData* effect;
    TifaTrailRender* context;
    SVECTOR* offset;
    NightQueue* first;
    NightQueue* second;
    NightQueue* third;
    SVECTOR* firstVertices;
    SVECTOR* secondVertices;
    SVECTOR* thirdVertices;
    s32 index;
    s32 nextIndex;
    s32 count;
    s32 i;

    effect = (TifaTrailData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    context = (TifaTrailRender*)0x1F800000;
    first = &D_801F3D74[effect->QueueIndex];
    second = &D_801F3D74[effect->QueueIndex + 1];
    third = &D_801F3D74[effect->QueueIndex + 2];
    firstVertices = D_801F4434[effect->QueueIndex];
    secondVertices = D_801F4434[effect->QueueIndex + 1];
    thirdVertices = D_801F4434[effect->QueueIndex + 2];
    if (D_80062D98 == 0 && effect->AnimationFrame < effect->EndFrame) {
        context->Offset.vx = 0;
        context->Offset.vy = 0;
        context->Offset.vz = 0;
        func_801B1258(&g_BattleModels[D_801F3D5C].boneTransforms[1].m, &context->Offset, &context->Origin);
        offset = (SVECTOR*)0x1F800034;
        offset->vx = 0;
        offset->vy = 0;
        offset->vz = 0;
        func_801B1258(&g_BattleModels[D_801F3D5C].boneTransforms[23].m, offset, &context->Target);
        direction.vx = context->Target.vx - context->Origin.vx;
        direction.vy = context->Target.vy - context->Origin.vy;
        direction.vz = context->Target.vz - context->Origin.vz;
        VectorNormal(&direction, &direction);
        context->Position.vx = context->Origin.vx + ((direction.vx * 600) >> 12);
        context->Position.vy = context->Origin.vy + ((direction.vy * 600) >> 12);
        context->Position.vz = context->Origin.vz + ((direction.vz * 600) >> 12);
        func_801B1DB0(first, firstVertices, &context->Position, &context->Origin, 192);
        context->Position.vx = context->Origin.vx + ((direction.vx * 300) >> 12);
        context->Position.vy = context->Origin.vy + ((direction.vy * 300) >> 12);
        context->Position.vz = context->Origin.vz + ((direction.vz * 300) >> 12);
        func_801B1DB0(second, secondVertices, &context->Position, &context->Origin, 192);
        context->Position.vx = context->Origin.vx + ((direction.vx * 300) >> 12);
        context->Position.vy = context->Origin.vy + ((direction.vy * 300) >> 12);
        context->Position.vz = context->Origin.vz + ((direction.vz * 300) >> 12);
        func_801B1DB0(third, thirdVertices, &context->Position, &context->Origin, 192);
    }
    if (effect->AnimationFrame == 0) {
        effect->AnimationFrame++;
    } else {
        SetRotMatrix(&g_BattleWorldView.m);
        SetTransMatrix(&g_BattleWorldView.m);
        context->Colors[0] = 0x201010;
        context->Colors[1] = context->Colors[2] = 0x60000;
        context->Colors[4] = 0x785858;
        context->Colors[5] = context->Colors[6] = 0x280202;
        index = first->ReadIndex;
        count = first->Count - 1;
        func_801B1180((u8*)context, (SVECTOR*)second->Values[index], (SVECTOR*)third->Values[index],
                      (SVECTOR*)first->Values[index]);
        for (i = 1; i <= count; i++) {
            if (index >= first->Capacity) {
                index = 0;
            }
            nextIndex = index + 1;
            if (nextIndex >= first->Capacity) {
                nextIndex = 0;
            }
            context->PreviousScreen[0] = context->Screen[0];
            context->PreviousScreen[1] = context->Screen[1];
            context->PreviousScreen[2] = context->Screen[2];
            context->PreviousDepth = context->Depth;
            context->Colors[3] = context->Colors[2];
            context->Colors[7] = context->Colors[6];
            func_801B1180((u8*)context, (SVECTOR*)second->Values[nextIndex], (SVECTOR*)third->Values[nextIndex],
                          (SVECTOR*)first->Values[nextIndex]);
            index++;
            func_801B0D40(context, i, count);
        }
        if (D_80062D98 == 0) {
            if (effect->AnimationFrame >= effect->EndFrame) {
                first->ReadIndex++;
                second->ReadIndex++;
                third->ReadIndex++;
                first->Count--;
                second->Count--;
                third->Count--;
                if (first->ReadIndex >= first->Capacity) {
                    first->ReadIndex = second->ReadIndex = third->ReadIndex = 0;
                }
                if (first->Count == 0) {
                    effect->StartFrame = -1;
                }
            }
            effect->AnimationFrame++;
        }
    }
}

void func_801B4798(void) {
    SVECTOR unused; // The original frame reserves an additional short vector.
    VECTOR direction;
    VECTOR side;
    MATRIX rotation;
    TifaEffectData* effect;
    TifaEffectData* child;
    TifaTriangleData* triangle;
    TifaTrailRender* context;
    VECTOR* axis;
    s32 i;
    s32 scale;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 12) {
            BattleGetPartPosition(effect->unk14, g_BattleModels[effect->unk14].boneIndices[0], &effect->Pos);
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B24A8)];
            context = (TifaTrailRender*)0x1F800000;
            context->Offset.vx = 0;
            context->Offset.vy = 0;
            context->Offset.vz = 0;
            func_801B1258(&g_BattleModels[D_801F3D5C].boneTransforms[23].m, &context->Offset, &context->Position);
            if (effect->Pos.vy < context->Position.vy) {
                effect->Pos.vy = context->Position.vy;
            }
            child->Pos = effect->Pos;
            child->Pos.vx += rand() % 100 - 50;
            child->Pos.vy += rand() % 100 - 50;
            child->Pos.vz += rand() % 100 - 50;
            i = 0x1400;
            scale = rand() % 2048 + 4096;
            child->ClutRow = 1;
            child->Scale = (scale * i) >> 12;
            BattleAkaoCommand(0x21, BattlePositionToStereoPan(&effect->Pos), 0x125, 0xE7);
            if (effect->AnimationFrame == 12) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2F08)];
                child->Pos = effect->Pos;
                child->Scale = 50;
                child->ScaleStep = 140;
                child->Angle = 3;
                child->AngleStep = 20;
                child->ClutRow = 8;
                child->EndFrame = 5;
                for (i = 99; i >= 0; i--) {
                    D_801F3D48[i].Active = 0;
                }
            }
        }
        if ((u16)(effect->AnimationFrame - 12) < 2) {
            D_801F3D60 = effect->Pos;
            for (i = 0, axis = &direction; i < 8; i++) {
                triangle = (TifaTriangleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B3354)];
                triangle->EndFrame = 3;
                triangle->Normalize = 0;
                direction.vx = rand() % 4096 - 2048;
                direction.vy = rand() % 4096 - 2048;
                direction.vz = rand() % 4096 - 2048;
                VectorNormal(axis, axis);
                triangle->Direction.vx = direction.vx;
                triangle->Direction.vy = direction.vy;
                triangle->Direction.vz = direction.vz;
                triangle->Direction.pad = rand() % 32 + 16;
                triangle->Width = triangle->WidthStep = rand() % 100 + 400;
                triangle->Length = triangle->LengthStep = rand() % 200 + 900;
                side.vx = -direction.vy - direction.vz;
                side.vy = direction.vx - direction.vz;
                side.vz = direction.vx + direction.vy;
                VectorNormal(&side, &side);
                scale = rand() % 4096;
                func_801B026C(scale, &rotation, axis);
                ApplyMatrixLV(&rotation, &side, &side);
                triangle->Side.vx = side.vx;
                triangle->Side.vy = side.vy;
                triangle->Side.vz = side.vz;
            }
        }
        if (effect->AnimationFrame == 14) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2758)];
            child->Pos = effect->Pos;
            child->Scale = 4096;
        }
        if (effect->AnimationFrame == 11) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B416C)];
            child->EndFrame = 6;
            child->ClutRow = D_801F3D70;
            D_801F3D74[D_801F3D70].WriteIndex = D_801F3D74[D_801F3D70].ReadIndex = D_801F3D74[D_801F3D70].Count = 0;
            D_801F3D74[D_801F3D70].Capacity = 10;
            if (++D_801F3D70 >= 8) {
                D_801F3D70 = 0;
            }
            D_801F3D74[D_801F3D70].WriteIndex = D_801F3D74[D_801F3D70].ReadIndex = D_801F3D74[D_801F3D70].Count = 0;
            D_801F3D74[D_801F3D70].Capacity = 10;
            if (++D_801F3D70 >= 8) {
                D_801F3D70 = 0;
            }
            D_801F3D74[D_801F3D70].WriteIndex = D_801F3D74[D_801F3D70].ReadIndex = D_801F3D74[D_801F3D70].Count = 0;
            D_801F3D74[D_801F3D70].Capacity = 10;
            if (++D_801F3D70 >= 8) {
                D_801F3D70 = 0;
            }
        }
        if (effect->AnimationFrame == 14) {
            BattleSpawnPartFlickerEffect(D_801F3D5C);
        }
        if (effect->AnimationFrame == 13) {
            func_800D5774(effect->unk14);
        }
        if (effect->AnimationFrame >= 28) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B4F70(void) {
    VECTOR direction;
    TifaTrailData* effect;
    TifaTrailRender* context;
    SVECTOR* offset;
    NightQueue* first;
    NightQueue* second;
    NightQueue* third;
    SVECTOR* firstVertices;
    SVECTOR* secondVertices;
    SVECTOR* thirdVertices;
    s32 index;
    s32 nextIndex;
    s32 count;
    s32 i;

    effect = (TifaTrailData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    context = (TifaTrailRender*)0x1F800000;
    first = &D_801F3D74[effect->QueueIndex];
    second = &D_801F3D74[effect->QueueIndex + 1];
    third = &D_801F3D74[effect->QueueIndex + 2];
    firstVertices = D_801F4434[effect->QueueIndex];
    secondVertices = D_801F4434[effect->QueueIndex + 1];
    thirdVertices = D_801F4434[effect->QueueIndex + 2];
    if (D_80062D98 == 0) {
        context->Offset.vx = 0;
        context->Offset.vy = 0;
        context->Offset.vz = 0;
        func_801B1258(&g_BattleModels[D_801F3D5C].boneTransforms[16].m, &context->Offset, &context->Origin);
        context->Origin.vy = 0;
        offset = (SVECTOR*)0x1F800034;
        offset->vx = 0;
        offset->vy = 0;
        offset->vz = 0;
        func_801B1258(&g_BattleModels[D_801F3D5C].boneTransforms[23].m, offset, &context->Target);
        direction.vy = 0;
        direction.vx = context->Target.vx - context->Origin.vx;
        direction.vz = context->Target.vz - context->Origin.vz;
        VectorNormal(&direction, &direction);
        context->Target.vx += (direction.vx * 300) >> 12;
        context->Target.vz += (direction.vz * 300) >> 12;
        func_801B2094(first, firstVertices, &context->Target, &context->Origin, 128);
        offset->vx = 0;
        offset->vy = 0;
        offset->vz = 0;
        func_801B1258(&g_BattleModels[D_801F3D5C].boneTransforms[23].m, offset, &context->Target);
        context->Target.vy = -60;
        func_801B2094(second, secondVertices, &context->Target, &context->Origin, 128);
        context->Target.vy = -10;
        func_801B2094(third, thirdVertices, &context->Target, &context->Origin, 128);
    }
    if (effect->AnimationFrame == 0) {
        effect->AnimationFrame++;
    } else {
        SetRotMatrix(&g_BattleWorldView.m);
        SetTransMatrix(&g_BattleWorldView.m);
        context->Colors[0] = 0x201010;
        context->Colors[1] = context->Colors[2] = 0x60000;
        context->Colors[4] = 0x785858;
        context->Colors[5] = context->Colors[6] = 0x280202;
        index = first->ReadIndex;
        count = first->Count - 1;
        func_801B1180((u8*)context, (SVECTOR*)second->Values[index], (SVECTOR*)third->Values[index],
                      (SVECTOR*)first->Values[index]);
        for (i = 1; i <= count; i++) {
            if (index >= first->Capacity) {
                index = 0;
            }
            nextIndex = index + 1;
            if (nextIndex >= first->Capacity) {
                nextIndex = 0;
            }
            context->PreviousScreen[0] = context->Screen[0];
            context->PreviousScreen[1] = context->Screen[1];
            context->PreviousScreen[2] = context->Screen[2];
            context->PreviousDepth = context->Depth;
            context->Colors[3] = context->Colors[2];
            context->Colors[7] = context->Colors[6];
            func_801B1180((u8*)context, (SVECTOR*)second->Values[nextIndex], (SVECTOR*)third->Values[nextIndex],
                          (SVECTOR*)first->Values[nextIndex]);
            index++;
            func_801B0D40(context, i, count);
        }
        if (effect->AnimationFrame >= 12) {
            effect->StartFrame = -1;
        }
        if (D_80062D98 == 0) {
            if (effect->AnimationFrame >= effect->EndFrame) {
                for (index = 0; index < 5; index++) {
                    first->ReadIndex++;
                    second->ReadIndex++;
                    third->ReadIndex++;
                    first->Count--;
                    second->Count--;
                    third->Count--;
                    if (first->ReadIndex >= first->Capacity) {
                        first->ReadIndex = second->ReadIndex = third->ReadIndex = 0;
                    }
                    if (first->Count == 0) {
                        effect->StartFrame = -1;
                        break;
                    }
                }
            }
            effect->AnimationFrame++;
        }
    }
}

void func_801B54E8(void) {
    TifaEffectData* effect;
    TifaEffectData* child;
    TifaParticle* particles;
    TifaTrailRender* context;
    TifaEffectData* slots;
    s32 particleScale;
    s32 scale;
    s32 count;
    s32 i;

    if (D_80062D98 == 0) {
        slots = g_BattleEffectSlots;
        effect = &slots[g_BattleEffectCursor];
        context = (TifaTrailRender*)0x1F800000;
        if (effect->AnimationFrame == 6) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B24A8)];
            child->Pos = effect->Pos;
            child->Pos.vx += rand() % 100 - 50;
            child->Pos.vy += rand() % 100 - 50;
            i = 0x1400;
            child->Pos.vz += rand() % 100 - 50;
            count = rand() % 0x800 + 0x1100;
            child->ClutRow = 1;
            child->Scale = (count * i) >> 12;
            count = rand() % 4 + 6;
            for (i = 0; i < count; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B258C)];
                child->Pos = effect->Pos;
                child->Pos.vx += rand() % 700 - 350;
                child->Pos.vy += rand() % 700 - 350;
                child->Pos.vz += rand() % 700 - 350;
                particleScale = 0xDC0;
                scale = rand() % 0x500 + 0xA00;
                child->ClutRow = 1;
                child->Scale = (scale * particleScale) >> 12;
            }
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x125);
        }
        if (effect->AnimationFrame == 5) {
            context->Offset.vx = 0;
            context->Offset.vy = 200;
            context->Offset.vz = 0;
            func_801B1258(&g_BattleModels[D_801F3D5C].boneTransforms[23].m, &context->Offset, &D_801F3D60);
            BattleGetPartPosition(effect->unk14, g_BattleModels[effect->unk14].boneIndices[0], &effect->Pos);
            effect->Pos.vy = D_801F3D60.vy - 320;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2F08)];
            child->Pos = effect->Pos;
            child->Scale = 50;
            child->ScaleStep = 270;
            child->Angle = 3;
            child->AngleStep = 20;
            child->ClutRow = 10;
            child->EndFrame = 6;
            particles = D_801F3D48;
            for (i = 99; i >= 0; i--) {
                particles[i].Active = 0;
            }
        }
        if (effect->AnimationFrame == 6) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2980)];
            child->Pos = effect->Pos;
            child->Scale = child->ScaleStep = 0xB75;
            child->ClutRow = 9;
            child->EndFrame = 5;
        }
        if (effect->AnimationFrame == 8) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2980)];
            child->Pos = effect->Pos;
            child->Scale = child->ScaleStep = 0x898;
            child->ClutRow = 7;
            child->EndFrame = 3;
        }
        if (effect->AnimationFrame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B4F70)];
            child->EndFrame = 7;
            child->ClutRow = D_801F3D70;
            D_801F3D74[D_801F3D70].WriteIndex = D_801F3D74[D_801F3D70].ReadIndex = D_801F3D74[D_801F3D70].Count = 0;
            D_801F3D74[D_801F3D70].Capacity = 20;
            if (++D_801F3D70 >= 8) {
                D_801F3D70 = 0;
            }
            D_801F3D74[D_801F3D70].WriteIndex = D_801F3D74[D_801F3D70].ReadIndex = D_801F3D74[D_801F3D70].Count = 0;
            D_801F3D74[D_801F3D70].Capacity = 20;
            if (++D_801F3D70 >= 8) {
                D_801F3D70 = 0;
            }
            D_801F3D74[D_801F3D70].WriteIndex = D_801F3D74[D_801F3D70].ReadIndex = D_801F3D74[D_801F3D70].Count = 0;
            D_801F3D74[D_801F3D70].Capacity = 20;
            if (++D_801F3D70 >= 8) {
                D_801F3D70 = 0;
            }
            BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801F3D58), 0xE7);
        }
        if (effect->AnimationFrame == 6) {
            func_800D5774(effect->unk14);
        }
        if (effect->AnimationFrame >= 16) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B5C74(void) {
    SVECTOR offset;
    SVECTOR transformed;
    SVECTOR position;
    MATRIX matrix;
    MATRIX unused; // The original frame reserves one additional matrix.
    TifaEffectData* effect;
    s32 actor;
    s32 i;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0) {
            D_801F5334 = g_BattleModels[effect->unk14].rootTrans;
            D_801F533C = g_BattleModels[effect->unk14].rootRot;
            D_801F5344 = g_BattleModels[effect->unk14].specialFlags;
            g_BattleModels[effect->unk14].rootRot.vy = g_BattleModels[effect->unk14].defaultRotX;
            g_BattleModels[effect->unk14].specialFlags |= 0x11;
            D_801F53B0 = 0;
            for (i = 0; i < 10; i++) {
                if (i != effect->unk14 && g_BattleModels[i].rootTrans.vx == D_801F5334.vx &&
                    g_BattleModels[i].rootTrans.vz == D_801F5334.vz) {
                    D_801F53B4[i] = g_BattleModels[i].specialFlags;
                    g_BattleModels[i].specialFlags |= 0x11;
                    D_801F5388[D_801F53B0] = i;
                    D_801F53B0++;
                }
            }
        } else {
            if (effect->AnimationFrame == 1) {
                offset.vx = 0;
                offset.vy = 0;
                offset.vz = -100;
                func_801B1258(&g_BattleModels[D_801F3D5C].boneTransforms[32].m, &offset, &D_801F5360);
                BattleGetPartPosition(D_801F3D5C, 28, &offset);
                D_801F5360.vx += (offset.vx - D_801F5360.vx) / 4;
                D_801F5360.vy += (offset.vy - D_801F5360.vy) / 4;
                D_801F5360.vz += (offset.vz - D_801F5360.vz) / 4;
                BattleGetPartPosition(effect->unk14, g_BattleModels[effect->unk14].boneIndices[10], &D_801F5348);
                D_801F3CF8.vx = 0;
                D_801F3CF8.vy = 0x1000;
                D_801F3CF8.vz = 0;
                D_801F3D28.vx = 0;
                D_801F3D28.vy = D_801F5348.vy - D_801F5334.vy;
                D_801F3D28.vz = D_801F5348.vz - D_801F5334.vz;
                if (D_801F3D28.vz == 0) {
                    D_801F3D28.vz = -1;
                }
                VectorNormal(&D_801F3D28, &D_801F3D38);
                i = func_801B0190(&D_801F3D38, &D_801F3CF8, &D_801F5378);
                D_801F3D08.vx = g_BattleModels[D_801F3D5C].rootTrans.vx - D_801F5334.vx;
                D_801F3D08.vy = g_BattleModels[D_801F3D5C].rootTrans.vy;
                D_801F3D08.vz = g_BattleModels[D_801F3D5C].rootTrans.vz - D_801F5334.vz;
                VectorNormal(&D_801F3D08, &D_801F3D18);
                actor = D_801F3D08.vy * D_801F3D28.vy + D_801F3D08.vz * D_801F3D28.vz;
                if (actor <= 0) {
                    D_801F5368.pad = 1;
                    D_801F5378.vx = -D_801F5378.vx;
                    D_801F5378.vy = -D_801F5378.vy;
                    D_801F5378.vz = -D_801F5378.vz;
                    i = 0x1000 - i;
                } else {
                    D_801F5368.pad = 0;
                }
                effect->Scale = i / 14;
            }
            D_800D3544 = D_801F5348.vx;
            D_800D3546 = g_BattleModels[effect->unk14].rootTrans.vx;
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = -100;
            func_801B1258(&g_BattleModels[D_801F3D5C].boneTransforms[32].m, &offset, &D_801F5360);
            BattleGetPartPosition(D_801F3D5C, 28, &offset);
            D_801F5360.vx += (offset.vx - D_801F5360.vx) / 4;
            D_801F5360.vy += (offset.vy - D_801F5360.vy) / 4;
            D_801F5360.vz += (offset.vz - D_801F5360.vz) / 4;
            D_801F5368.vx = D_801F5360.vx - D_801F5348.vx;
            D_801F5368.vy = D_801F5360.vy - D_801F5348.vy;
            D_801F5368.vz = D_801F5360.vz - D_801F5348.vz;
            if (effect->AnimationFrame < 15) {
                g_BattleModels[effect->unk14].rootRot.vx += effect->Scale;
            }
            func_801B026C(g_BattleModels[effect->unk14].rootRot.vx, &matrix, &D_801F5378);
            offset.vx = D_801F5348.vx - D_801F5334.vx;
            offset.vy = D_801F5348.vy - D_801F5334.vy;
            offset.vz = D_801F5348.vz - D_801F5334.vz;
            ApplyMatrixSV(&matrix, &offset, &transformed);
            position.vx = D_801F5334.vx + offset.vx - transformed.vx + D_801F5368.vx;
            position.vy = D_801F5334.vy + offset.vy - transformed.vy + D_801F5368.vy;
            position.vz = D_801F5334.vz + offset.vz - transformed.vz + D_801F5368.vz;
            g_BattleModels[effect->unk14].rootTrans = position;
            for (i = 0; i < D_801F53B0; i++) {
                g_BattleModels[D_801F5388[i]].rootTrans = g_BattleModels[effect->unk14].rootTrans;
                g_BattleModels[D_801F5388[i]].rootRot = g_BattleModels[effect->unk14].rootRot;
            }
            if (effect->AnimationFrame >= 47) {
                g_BattleModels[effect->unk14].rootTrans = D_801F5334;
                g_BattleModels[effect->unk14].rootRot = D_801F533C;
                if (!(D_801F5344 & 0x10)) {
                    g_BattleModels[effect->unk14].specialFlags &= ~0x10;
                }
                if (!(D_801F5344 & 1)) {
                    g_BattleModels[effect->unk14].specialFlags &= ~1;
                }
                effect->StartFrame = -1;
                for (i = 0; i < D_801F53B0; i++) {
                    actor = D_801F5388[i];
                    g_BattleModels[actor].rootTrans = D_801F5334;
                    g_BattleModels[actor].rootRot = D_801F533C;
                    if (!(D_801F53B4[actor] & 0x10)) {
                        g_BattleModels[actor].specialFlags &= ~0x10;
                    }
                    if (!(D_801F53B4[actor] & 1)) {
                        g_BattleModels[actor].specialFlags &= ~1;
                    }
                }
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B6938(void) {
    TifaEffectData* effect;
    TifaEffectData* child;
    s32 radius;
    u16 frame;
    s32 diameter;
    s32 scale;
    s32 i;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B5C74)];
            child->unk14 = effect->unk14;
        }
        if (effect->AnimationFrame == 36) {
            ((void (*)(s32, s32, s32))BattleAkaoCommand)(0x20, BattlePositionToStereoPan(&D_801F5360), 0xE7);
        }
        if (effect->AnimationFrame == 42) {
            i = g_BattleModels[effect->unk14].collisionRadius + 320;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2B10)];
            child->Pos = D_801F5360;
            child->ClutRow = 10;
            child->Pos.vy = 0;
            child->EndFrame = 6;
            child->Scale = child->ScaleStep = (i << 12) / 3600;
            ((void (*)(s32, s32, s32))BattleAkaoCommand)(0x20, BattlePositionToStereoPan(&D_801F5360), 0x14);
        }
        if ((u32)((u16)effect->AnimationFrame - 42) < 2) {
            radius = g_BattleModels[effect->unk14].collisionRadius + 320;
            scale = radius >> 1;
            if (scale < 320) {
                scale = 320;
            }
            diameter = radius * 2;
            for (i = 0; i < 6; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B258C)];
                child->Pos.vx = D_801F5360.vx + rand() % diameter - radius;
                child->Pos.vy = -(rand() % radius);
                child->Pos.vz = D_801F5360.vz + rand() % diameter - radius;
                child->Scale = (scale * ((rand() % 2560 + 2048) << 4)) >> 12;
                child->ClutRow = 0;
            }
        }
        if (effect->AnimationFrame == 34) {
            BattleSpawnPartFlickerEffect(D_801F3D5C);
            func_801B2378(1);
        }
        frame = effect->AnimationFrame;
        if ((u32)(frame - 43) < 4) {
            g_BattleWorldView.u.sub.trans.vy = (frame & 1) * 160;
        }
        if (effect->AnimationFrame == 43) {
            func_800D5774(effect->unk14);
        }
        if (effect->AnimationFrame >= 47) {
            g_BattleWorldView.u.sub.trans.vy = 0;
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B6D34(void) {
    TifaSpriteData* effect;
    s32 colorValue;
    CVECTOR* color;
    SpriteRenderDesc* desc;

    effect = (TifaSpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < effect->DrawStartFrame) {
        if (D_80062D98 == 0) {
            effect->AnimationFrame++;
        }
        return;
    }
    if (effect->AnimationFrame >= 2) {
        colorValue = -0x80 - ((effect->AnimationFrame - 2) << 4);
    } else {
        colorValue = 0x80;
    }
    color = &D_801F3BBC;
    D_801F3BBC.b = colorValue;
    D_801F3BBC.g = colorValue;
    color->r = colorValue;
    BattleSetBillboardMatrix(&effect->Pos, (s16)effect->Scale, -((s16)effect->Scale >> 3));
    desc = (SpriteRenderDesc*)((u8*)color - 4);
    D_801F3D50 = func_800D4D90(desc, (u_long**)g_cDb->unk70, 12, D_801F3D50);
    if (effect->AnimationFrame >= effect->EndFrame) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 != 0) {
        return;
    }
    effect->Pos.vy += effect->VelocityY;
    effect->VelocityY += effect->AccelerationY;
    if ((s16)effect->VelocityY > 0) {
        effect->VelocityY = (s16)effect->VelocityY >> 1;
    }
    effect->AccelerationY += (s16)effect->AccelerationY >> 5;
    effect->AnimationFrame++;
}

void func_801B6EA4(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    TifaEffectData* effect;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801CB46C;
    desc->flags = MODEL_SEMI_TRANS;
    desc->color = 0x80;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= effect->EndFrame) {
        desc->color =
            0x80 - (0x80 / (effect->ClutRow - effect->EndFrame)) * (effect->AnimationFrame - effect->EndFrame);
    }
    D_801F3D50 = func_800D29D4(desc, g_cDb->unk70, 12, D_801F3D50);
    if (effect->AnimationFrame >= effect->ClutRow) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Scale += effect->ScaleStep;
        effect->ScaleStep -= effect->ScaleStep >> 3;
        effect->AnimationFrame++;
    }
}

void func_801B7090(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    TifaEffectData* effect;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vz = effect->Scale;
    scale.vy = effect->Angle;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801CB0D8;
    desc->flags = MODEL_SEMI_TRANS;
    desc->color = 0x80;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= effect->EndFrame) {
        desc->color =
            0x80 - (0x80 / (effect->ClutRow - effect->EndFrame)) * (effect->AnimationFrame - effect->EndFrame);
    }
    D_801F3D50 = func_800D29D4(desc, g_cDb->unk70, 12, D_801F3D50);
    if (effect->AnimationFrame >= effect->ClutRow) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Scale += effect->ScaleStep;
        effect->ScaleStep -= effect->ScaleStep >> 3;
        effect->Angle += effect->AngleStep;
        effect->AnimationFrame++;
    }
}

void func_801B7294(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    TifaBurstData* effect;
    TifaRenderContext* context;
    s32 frame;
    s32 fade;

    effect = (TifaBurstData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = effect->Angle;
    rotation.vy = g_BattleModels[D_801F3D5C].rootRot.vy + 0x800;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    frame = effect->AnimationFrame;
    if (frame >= 13) {
        frame = 12;
    }
    context = (TifaRenderContext*)0x1F800000;
    context->Vertices = D_801F3B00[frame];
    context->Data = D_801BD138;
    context->unk0C = 12;
    context->unk08 = (s32)g_cDb->unk70;
    context->Result = (s32)D_801F3D50;
    if (effect->AnimationFrame >= effect->FadeStart) {
        fade = (0x1000 / (effect->EndFrame - effect->FadeStart)) * (effect->AnimationFrame - effect->FadeStart);
    } else {
        fade = 0;
    }
    SetFarColor(0, 0, 0);
    D_801F3D50 = (void*)func_801B0750(context, fade);
    if (effect->AnimationFrame >= effect->EndFrame) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->VelocityX;
        effect->Pos.vy += effect->VelocityY;
        effect->Pos.vz += effect->VelocityZ;
        effect->VelocityY += effect->AccelerationY;
        if (effect->VelocityY > 0) {
            effect->VelocityY >>= 2;
        }
        effect->AccelerationY += effect->AccelerationY / 14;
        if (effect->AnimationFrame >= 8) {
            effect->Angle += effect->AngleStep;
            effect->AngleStep += 5;
        }
        effect->AnimationFrame++;
    }
}

// Impact bursts, pillars, shockwaves and timed sparks.
void func_801B7574(void) {
    TifaBurstData* burst;
    TifaEffectData* pillar;
    TifaEffectData* spark;
    TifaEffectData* effect;
    s32 duration; // Set-once named constant local.
    s32 scaledRadius;
    s32 radius;
    s32 angle;
    s32 offset;
    s32 spread;
    s32 velocityY;
    s32 value;
    s32 height;
    s32 range;
    s32 i;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        BattleGetPartPosition(D_801F3D5C, 1, &D_801F3D68);
        if (effect->AnimationFrame == 10) {
            duration = 20;
            radius = g_BattleModels[D_801F3D5C].collisionRadius + 50;
            angle = g_BattleModels[D_801F3D5C].rootRot.vy;
            if (radius > 1600) {
                radius = 1600;
            }
            if (radius < 256) {
                radius = 256;
            }
            effect->Scale = radius;
            burst = (TifaBurstData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B7294)];
            range = radius * 300;
            offset = -(range / 256);
            burst->Pos.vx = D_801F3D68.vx + ((offset * rsin(angle)) >> 12);
            burst->Pos.vz = D_801F3D68.vz + ((offset * rcos(angle)) >> 12);
            burst->Pos.vy -= radius * 400 / 256;
            burst->VelocityX = (D_801F3D68.vx - burst->Pos.vx) / 20;
            burst->VelocityY = -(radius * 480) / 256;
            burst->VelocityZ = (D_801F3D68.vz - burst->Pos.vz) / 20;
            burst->AccelerationY = radius * 60 / 256;
            burst->Scale = radius * 16;
            burst->Angle = 0;
            burst->AngleStep = 5;
            burst->EndFrame = duration;
            burst->FadeStart = 14;
            pillar = (TifaEffectData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B7090)];
            pillar->Pos.vx = D_801F3D68.vx + ((offset * rsin(angle)) >> 12);
            pillar->Pos.vy = 0;
            pillar->Pos.vz = D_801F3D68.vz + ((offset * rcos(angle)) >> 12);
            scaledRadius = radius << 12;
            pillar->Angle = scaledRadius / 750;
            pillar->Scale = pillar->ScaleStep = pillar->Angle / 3;
            pillar->AngleStep = -(pillar->Angle / 24);
            pillar->ClutRow = duration;
            pillar->EndFrame = 14;
            pillar = (TifaEffectData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B6EA4)];
            // Keep range live across the shockwave spawn for the original register allocation.
            // Wrapper.
            do {
                // Wrapper.
                do {
                    // Dead if.
                    if (range < 0) {
                        velocityY = 0;
                    }
                    // Dead if.
                    if (range > 0) {
                        velocityY = 1;
                    }
                    // Dead if.
                    if (range == 0) {
                        velocityY = 2;
                    }
                } while (0);
            } while (0);
            pillar->Pos.vx = D_801F3D68.vx + ((offset * rsin(angle)) >> 12);
            pillar->Pos.vy = 0;
            pillar->Pos.vz = D_801F3D68.vz + ((offset * rcos(angle)) >> 12);
            pillar->Scale = pillar->ScaleStep = scaledRadius / 1350;
            pillar->ClutRow = duration;
            pillar->EndFrame = 14;
            ((void (*)(s32, s32, s32))BattleAkaoCommand)(0x20, BattlePositionToStereoPan(&D_801F3D68), 0x196);
        }
        if ((u32)((u16)effect->AnimationFrame - 10) < 4) {
            radius = g_BattleModels[D_801F3D5C].collisionRadius;
            angle = g_BattleModels[D_801F3D5C].rootRot.vy;
            if (radius > 1266) {
                radius = 1266;
            }
            if (radius < 256) {
                radius = 256;
            }
            offset = -(effect->Scale * 300 / 256);
            D_801F3D60.vx = D_801F3D68.vx + ((offset * rsin(angle)) >> 12);
            D_801F3D60.vz = D_801F3D68.vz + ((offset * rcos(angle)) >> 12);
            spread = radius * 580 / 256;
            velocityY = radius * 470 / 256;
            value = radius * 58 / 256;
            height = radius * 300 / 256;
            for (i = 0; i < 18; i++) {
                range = spread * 2;
                burst = (TifaBurstData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B6D34)];
                burst->Pos.vx = D_801F3D60.vx + rand() % range - spread;
                burst->Pos.vy = -(rand() % height);
                burst->Pos.vz = D_801F3D60.vz + rand() % range - spread;
                burst->VelocityY = -(velocityY + rand() % (velocityY >> 2));
                burst->AccelerationY = value + rand() % (value >> 2);
                offset = rand() % 1280 + 1792;
                burst->EndFrame = 10;
                burst->Scale = (radius * (offset << 3)) >> 12;
                burst->FadeStart = rand() % 4;
            }
        }
        if (effect->AnimationFrame >= D_801F3BC4[0] && effect->AnimationFrame <= D_801F3BC4[5]) {
            BattleGetPartPosition(effect->unk14, g_BattleModels[effect->unk14].boneIndices[0], &D_801F3D60);
            for (i = 0; i < 6; i++) {
                if (effect->AnimationFrame == D_801F3BC4[i]) {
                    spark = (TifaEffectData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B2758)];
                    spark->Pos.vx = D_801F3D60.vx + rand() % 500 - 250;
                    spark->Pos.vy = D_801F3BDC[i];
                    spark->Pos.vz = D_801F3D60.vz + rand() % 500 - 250;
                    radius = rand() % 1024 + 3328;
                    spark->Scale = (radius * 2457) >> 12;
                }
            }
        }
        if (effect->AnimationFrame == 10 || effect->AnimationFrame == 16) {
            BattleSpawnPartFlickerEffect(D_801F3D5C);
            func_801B2378(1);
        }
        if (effect->AnimationFrame == 11) {
            func_800D5774(effect->unk14);
        }
        if (effect->AnimationFrame >= 23) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B7F28(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    TifaEffectData* effect;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801CAD44;
    desc->flags = MODEL_SEMI_TRANS;
    desc->color = 0x80;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= effect->EndFrame) {
        desc->color =
            0x80 - (0x80 / (effect->ClutRow - effect->EndFrame)) * (effect->AnimationFrame - effect->EndFrame);
    }
    D_801F3D50 = func_800D29D4(desc, g_cDb->unk70, 12, D_801F3D50);
    if (effect->AnimationFrame >= effect->ClutRow) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Scale += effect->ScaleStep;
        effect->ScaleStep -= effect->ScaleStep / 6;
        effect->AnimationFrame++;
    }
}

void func_801B8128(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    TifaEffectData* effect;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = effect->Angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->Scale;
    scale.vy += effect->Scale >> 2;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801C76EC;
    desc->flags = MODEL_SEMI_TRANS;
    desc->color = 0x80;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    desc->clut = effect->Variant;
    if (effect->AnimationFrame >= effect->EndFrame) {
        desc->color =
            0x80 - (0x80 / (effect->ClutRow - effect->EndFrame)) * (effect->AnimationFrame - effect->EndFrame);
    }
    D_801F3D50 = func_800D29D4(desc, g_cDb->unk70, 12, D_801F3D50);
    if (effect->AnimationFrame >= effect->ClutRow) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Scale += effect->ScaleStep;
        effect->Angle += effect->AngleStep;
        effect->ScaleStep -= effect->ScaleStep / 6;
        effect->AngleStep -= effect->AngleStep / 6;
        effect->AnimationFrame++;
    }
}

void func_801B8380(void) {
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX orientation;
    VECTOR scale;
    VECTOR direction;
    VECTOR axis;
    SVECTOR pos;
    TifaEffectData* effect;
    ModelRenderDesc* desc;
    s32 distance;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    pos = g_BattleModels[effect->unk14].rootTrans;
    direction.vx = D_801F5334.vx - g_BattleModels[effect->unk14].rootTrans.vx;
    direction.vy = D_801F5334.vy - g_BattleModels[effect->unk14].rootTrans.vy;
    direction.vz = D_801F5334.vz - g_BattleModels[effect->unk14].rootTrans.vz;
    VectorNormal(&direction, &direction);
    func_801B026C(func_801B0190(&D_801F3BF4, &direction, &axis), &orientation, &axis);
    distance = (s16)(effect->Scale / 3) * 2;
    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = pos.vx + ((distance * direction.vx) >> 12);
    matrix.t[1] = pos.vy + ((distance * direction.vy) >> 12) - D_801F5348.vy + D_801F5350.vy;
    matrix.t[2] = pos.vz + ((distance * direction.vz) >> 12);
    MulMatrix2(&orientation, &matrix);
    scale.vx = scale.vy = scale.vz = (effect->Scale << 12) / 840;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801C8C94;
    desc->flags = MODEL_SEMI_TRANS;
    desc->color = 0x80;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    desc->clut = (effect->AnimationFrame & 1) << 6;
    D_801F3D50 = func_800D29D4(desc, g_cDb->unk70, 12, D_801F3D50);
    if (effect->AnimationFrame >= effect->ClutRow) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B872C(void) {
    SVECTOR offset;
    u8 unused[8]; // The original frame reserves another eight bytes.
    TifaEffectData* effect;
    s32 i;
    s32 actor;
    s16 frame;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0) {
            i = 0;
            func_801B17C0(effect->unk14, &D_801F5348.vy, &D_801F5350.vy);
            D_801F3D68 = g_BattleModels[D_801F3D5C].rootTrans;
            effect->Angle = 840;
            effect->AngleStep = 466;
            D_801F5334 = g_BattleModels[effect->unk14].rootTrans;
            D_801F533C = g_BattleModels[effect->unk14].rootRot;
            D_801F5344 = g_BattleModels[effect->unk14].specialFlags;
            g_BattleModels[effect->unk14].specialFlags |= 0x11;
            D_801F53B0 = 0;
            for (; i < 10; i++) {
                if (i != effect->unk14 && g_BattleModels[i].rootTrans.vx == D_801F5334.vx &&
                    g_BattleModels[i].rootTrans.vz == D_801F5334.vz) {
                    D_801F53B4[i] = g_BattleModels[i].specialFlags;
                    g_BattleModels[i].specialFlags |= 0x11;
                    D_801F5388[D_801F53B0] = i;
                    D_801F53B0++;
                }
            }
            for (i = 0; i < D_801F53B0; i++) {
                ((void (*)(s32, s16*, s16*))func_801B17C0)(D_801F5388[i], &offset.vx, &offset.vz);
                if (offset.vx < D_801F5348.vy) {
                    D_801F5348.vy = offset.vx;
                }
                if (D_801F5350.vy < offset.vz) {
                    D_801F5350.vy = offset.vz;
                }
            }
        } else {
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = -100;
            func_801B1258(&g_BattleModels[D_801F3D5C].boneTransforms[32].m, &offset, &D_801F5360);
            frame = effect->AnimationFrame;
            if (frame >= 31) {
                if (frame < 36) {
                    g_BattleModels[D_801F3D5C].rootTrans.vy -= (u16)effect->Angle;
                    D_801F5360.vy -= (u16)effect->Angle;
                } else if (frame >= 48) {
                    if (frame < 57) {
                        g_BattleModels[D_801F3D5C].rootTrans.vy += (u16)effect->AngleStep;
                    }
                }
            }
            D_800D3544 = D_801F5334.vy;
            D_800D3546 = D_801F5350.vy;
            if (effect->AnimationFrame >= 8) {
                if (effect->AnimationFrame < 19) {
                    g_BattleModels[effect->unk14].rootTrans = D_801F5360;
                    g_BattleModels[effect->unk14].rootTrans.vy -= -D_801F5334.vy + (u16)D_801F5350.vy;
                } else if (effect->AnimationFrame < 45) {
                    g_BattleModels[effect->unk14].rootTrans = D_801F5360;
                    g_BattleModels[effect->unk14].rootTrans.vy -= -D_801F5334.vy + (u16)D_801F5350.vy;
                    g_BattleModels[effect->unk14].rootRot.vy = D_800FA6E0[D_801F3D5C].bone.rot.vz;
                    if (effect->AnimationFrame == 30) {
                        g_BattleModels[effect->unk14].rootTrans.vy -= (u16)effect->Angle;
                    }
                    if (effect->AnimationFrame == 44) {
                        effect->Pos = g_BattleModels[effect->unk14].rootTrans;
                        effect->Pos.vy = (u16)effect->Pos.vy - (u16)D_801F5350.vy;
                        D_801F5368.vx = (D_801F5334.vx - g_BattleModels[effect->unk14].rootTrans.vx) / 5;
                        D_801F5368.vy = -g_BattleModels[effect->unk14].rootTrans.vy / 5;
                        D_801F5368.vz = (D_801F5334.vz - g_BattleModels[effect->unk14].rootTrans.vz) / 5;
                    }
                } else if (effect->AnimationFrame < 50) {
                    effect->Pos.vx = (u16)effect->Pos.vx + (u16)D_801F5368.vx;
                    effect->Pos.vy = (u16)effect->Pos.vy + (u16)D_801F5368.vy;
                    effect->Pos.vz = (u16)effect->Pos.vz + (u16)D_801F5368.vz;
                    g_BattleModels[effect->unk14].rootTrans = effect->Pos;
                    g_BattleModels[effect->unk14].rootTrans.vy += (u16)D_801F5348.vy + (u16)D_801F5350.vy;
                    g_BattleModels[effect->unk14].rootRot.vx = 0x800;
                } else {
                    g_BattleModels[effect->unk14].rootTrans = D_801F5334;
                    g_BattleModels[effect->unk14].rootTrans.vy = D_801F5348.vy;
                    g_BattleModels[effect->unk14].rootRot.vx = 0x800;
                    g_BattleModels[effect->unk14].rootRot.vy += (60 - (u16)effect->AnimationFrame) << 7;
                }
            }
            for (i = 0; i < D_801F53B0; i++) {
                g_BattleModels[D_801F5388[i]].rootTrans = g_BattleModels[effect->unk14].rootTrans;
                g_BattleModels[D_801F5388[i]].rootRot = g_BattleModels[effect->unk14].rootRot;
            }
            if (effect->AnimationFrame >= 60) {
                g_BattleModels[D_801F3D5C].rootTrans.vy = D_801F3D68.vy;
                g_BattleModels[effect->unk14].rootTrans = D_801F5334;
                g_BattleModels[effect->unk14].rootRot = D_801F533C;
                if (!(D_801F5344 & 0x10)) {
                    g_BattleModels[effect->unk14].specialFlags &= ~0x10;
                }
                if (!(D_801F5344 & 1)) {
                    g_BattleModels[effect->unk14].specialFlags &= ~1;
                }
                for (i = 0; i < D_801F53B0; i++) {
                    actor = D_801F5388[i];
                    g_BattleModels[actor].rootTrans = D_801F5334;
                    g_BattleModels[actor].rootRot = D_801F533C;
                    if (!(D_801F53B4[actor] & 0x10)) {
                        g_BattleModels[actor].specialFlags &= ~0x10;
                    }
                    if (!(D_801F53B4[actor] & 1)) {
                        g_BattleModels[actor].specialFlags &= ~1;
                    }
                }
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B96B4(void) {
    s32 size;
    TifaEffectData* child;
    TifaEffectData* effect;
    u16 frame;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B872C)];
            child->unk14 = effect->unk14;
        }
        if (effect->AnimationFrame == 9) {
            ((void (*)(s32, s32, s32))BattleAkaoCommand)(0x20, BattlePositionToStereoPan(&D_801F5360), 0x15);
        } else if (effect->AnimationFrame == 31) {
            ((void (*)(s32, s32, s32))BattleAkaoCommand)(0x20, BattlePositionToStereoPan(&D_801F5360), 0x21);
        }
        if (effect->AnimationFrame == 45) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B8380)];
            size = g_BattleModels[effect->unk14].collisionRadius + 680;
            if (size > 1900) {
                size = 1900;
            }
            child->Scale = effect->Scale = size;
            child->unk14 = effect->unk14;
            child->ClutRow = 5;
        }
        if (effect->AnimationFrame == 50) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B8128)];
            child->Pos = D_801F5334;
            child->Pos.vy = 0;
            child->Scale = child->ScaleStep = (effect->Scale << 12) / 2700;
            child->Angle = rand() % 4096;
            child->AngleStep = rand() % 180 + 262;
            child->Variant = 0;
            child->ClutRow = 18;
            child->EndFrame = 12;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B8128)];
            child->Pos = D_801F5334;
            child->Pos.vy = 0;
            child->Scale = child->ScaleStep = (effect->Scale << 12) / 3300;
            child->Angle = rand() % 4096;
            child->AngleStep = -(rand() % 180 + 262);
            child->Variant = 64;
            child->ClutRow = 18;
            child->EndFrame = 12;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B7F28)];
            child->Pos = D_801F5334;
            child->Pos.vy = 0;
            child->Scale = child->ScaleStep = (effect->Scale << 12) / 3390;
            child->ClutRow = 18;
            child->EndFrame = 12;
            ((void (*)(s32, s32, s32))BattleAkaoCommand)(0x20, BattlePositionToStereoPan(&D_801F5334), 0xFA);
        }
        frame = effect->AnimationFrame;
        if ((u32)(frame - 50) < 11 && (frame & 1)) {
            s32 minSize = 220;

            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2CEC)];
            child->Pos.vx = D_801F5334.vx;
            child->Pos.vz = D_801F5334.vz;
            size = (effect->AnimationFrame - 50) * (rand() % 55 + 190) + 290;
            child->Pos.vy = -(effect->Scale * size / 800);
            size = rand() % 300 + ((effect->AnimationFrame - 50) * (rand() % 25) + minSize);
            child->Scale = child->ScaleStep = ((effect->Scale << 12) / size) / 4;
            child->AngleStep = 5;
            child->ClutRow = 10;
            child->EndFrame = 4;
        }
        if (effect->AnimationFrame == 28 || effect->AnimationFrame == 58) {
            BattleSpawnPartFlickerEffect(D_801F3D5C);
            func_801B2378(1);
            func_801B2378(0);
        }
        frame = effect->AnimationFrame;
        if ((u32)(frame - 49) < 8) {
            g_BattleWorldView.u.sub.trans.vy = (frame & 1) * 250;
        }
        if (effect->AnimationFrame == 55) {
            func_800D5774(effect->unk14);
        }
        if (effect->AnimationFrame >= 60) {
            g_BattleWorldView.u.sub.trans.vy = 0;
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B9D18(void) {
    TifaTrailData* effect;
    TifaTrailRender* context;
    SVECTOR* offset;
    NightQueue* first;
    NightQueue* second;
    NightQueue* third;
    SVECTOR* firstVertices;
    SVECTOR* secondVertices;
    SVECTOR* thirdVertices;
    s32 index;
    s32 nextIndex;
    s32 count;
    s32 i;

    effect = (TifaTrailData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    context = (TifaTrailRender*)0x1F800000;
    first = &D_801F3D74[effect->QueueIndex];
    second = &D_801F3D74[effect->QueueIndex + 1];
    third = &D_801F3D74[effect->QueueIndex + 2];
    firstVertices = D_801F4434[effect->QueueIndex];
    secondVertices = D_801F4434[effect->QueueIndex + 1];
    thirdVertices = D_801F4434[effect->QueueIndex + 2];
    if (D_80062D98 == 0 && effect->AnimationFrame < effect->EndFrame) {
        context->Offset.vx = -170;
        context->Offset.vy = 0;
        context->Offset.vz = -130;
        func_801B1258(
            &g_BattleModels[D_801F3D5C].boneTransforms[32].m, &context->Offset, &firstVertices[first->WriteIndex]);
        func_801B11D8(first, (s32)&firstVertices[first->WriteIndex]);
        offset = (SVECTOR*)0x1F800034;
        offset->vx = -110;
        offset->vy = -120;
        offset->vz = -130;
        func_801B1258(&g_BattleModels[D_801F3D5C].boneTransforms[32].m, offset, &secondVertices[second->WriteIndex]);
        func_801B11D8(second, (s32)&secondVertices[second->WriteIndex]);
        offset->vx = -110;
        offset->vy = 120;
        offset->vz = -130;
        func_801B1258(&g_BattleModels[D_801F3D5C].boneTransforms[32].m, offset, &thirdVertices[third->WriteIndex]);
        func_801B11D8(third, (s32)&thirdVertices[third->WriteIndex]);
    }
    if (effect->AnimationFrame == 0) {
        effect->AnimationFrame++;
    } else {
        SetRotMatrix(&g_BattleWorldView.m);
        SetTransMatrix(&g_BattleWorldView.m);
        context->Colors[0] = 0x201010;
        context->Colors[1] = context->Colors[2] = 0x60000;
        context->Colors[4] = 0x785858;
        context->Colors[5] = context->Colors[6] = 0x280202;
        index = first->ReadIndex;
        count = first->Count - 1;
        func_801B1180((u8*)context, (SVECTOR*)second->Values[index], (SVECTOR*)third->Values[index],
                      (SVECTOR*)first->Values[index]);
        for (i = 1; i <= count; i++) {
            if (index >= first->Capacity) {
                index = 0;
            }
            nextIndex = index + 1;
            if (nextIndex >= first->Capacity) {
                nextIndex = 0;
            }
            context->PreviousScreen[0] = context->Screen[0];
            context->PreviousScreen[1] = context->Screen[1];
            context->PreviousScreen[2] = context->Screen[2];
            context->PreviousDepth = context->Depth;
            context->Colors[3] = context->Colors[2];
            context->Colors[7] = context->Colors[6];
            func_801B1180((u8*)context, (SVECTOR*)second->Values[nextIndex], (SVECTOR*)third->Values[nextIndex],
                          (SVECTOR*)first->Values[nextIndex]);
            index++;
            func_801B0D40(context, i, count);
        }
        if (D_80062D98 == 0) {
            if (effect->AnimationFrame >= effect->EndFrame) {
                first->ReadIndex++;
                second->ReadIndex++;
                third->ReadIndex++;
                first->Count--;
                second->Count--;
                third->Count--;
                if (first->ReadIndex >= first->Capacity) {
                    first->ReadIndex = second->ReadIndex = third->ReadIndex = 0;
                }
                if (first->Count == 0) {
                    effect->StartFrame = -1;
                }
            }
            effect->AnimationFrame++;
        }
    }
}

void func_801BA1A8(void) {
    SVECTOR offset;
    SVECTOR transformed;
    SVECTOR position;
    MATRIX matrix;
    TifaEffectData* effect;
    s32 actor;
    s32 i;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0) {
            D_801F5334 = g_BattleModels[effect->unk14].rootTrans;
            D_801F533C = g_BattleModels[effect->unk14].rootRot;
            D_801F5344 = g_BattleModels[effect->unk14].specialFlags;
            g_BattleModels[effect->unk14].specialFlags |= 0x11;
            D_801F53B0 = 0;
            for (i = 0; i < 10; i++) {
                if (i != effect->unk14 && g_BattleModels[i].rootTrans.vx == D_801F5334.vx &&
                    g_BattleModels[i].rootTrans.vz == D_801F5334.vz) {
                    D_801F53B4[i] = g_BattleModels[i].specialFlags;
                    g_BattleModels[i].specialFlags |= 0x11;
                    D_801F5388[D_801F53B0] = i;
                    D_801F53B0++;
                }
            }
            func_801B17C0(effect->unk14, &D_801F5348.vx, &D_801F5350.vx);
            BattleGetPartPosition(effect->unk14, g_BattleModels[effect->unk14].boneIndices[0], &D_801F5358);
            effect->Scale = rand() % 180 + 168;
            effect->ScaleStep = rand() % 208 + 150;
            effect->Angle = -(rand() % 100 + 650);
            effect->AngleStep = rand() % 14 + 38;
            D_801F5368.vy = D_801F5334.vy;
        } else {
            D_801F5368.vy += effect->Angle;
            effect->Angle += effect->AngleStep;
            effect->AngleStep += effect->AngleStep >> 4;
            g_BattleModels[effect->unk14].rootRot.vx += effect->Scale;
            g_BattleModels[effect->unk14].rootRot.vz += effect->ScaleStep;
            RotMatrixYXZ(&((BattleModelSub*)&g_BattleModels[effect->unk14].stageMatrix)->rot, &matrix);
            offset.vx = D_801F5358.vx - D_801F5334.vx;
            offset.vy = D_801F5358.vy - D_801F5334.vy;
            offset.vz = D_801F5358.vz - D_801F5334.vz;
            ApplyMatrixSV(&matrix, &offset, &transformed);
            position.vx = D_801F5334.vx + offset.vx - transformed.vx;
            position.vy = D_801F5334.vy + offset.vy - transformed.vy + D_801F5368.vy - D_801F5358.vy;
            position.vz = D_801F5334.vz + offset.vz - transformed.vz;
            if (D_801F5368.vy < D_801F5334.vy) {
                if (effect->Scale != 0) {
                    g_BattleModels[effect->unk14].rootTrans = position;
                }
            } else if (effect->Scale != 0 && effect->ScaleStep != 0) {
                g_BattleModels[effect->unk14].rootTrans = D_801F5334;
                g_BattleModels[effect->unk14].rootTrans.vy = D_801F5348.vy;
                g_BattleModels[effect->unk14].rootRot.vx = 0x800;
                g_BattleModels[effect->unk14].rootRot.vy = ((u16)effect->Scale + (u16)effect->ScaleStep) * 4;
                g_BattleModels[effect->unk14].rootRot.vz = 0;
                effect->ScaleStep = 0;
                effect->Scale = 0;
                func_800D5774(effect->unk14);
            }
            if (effect->ScaleStep < 6) {
                g_BattleWorldView.u.sub.trans.vy = (effect->AnimationFrame & 1) * 300;
                effect->ScaleStep++;
            } else if (effect->ScaleStep < 8 && !(effect->AnimationFrame & 1)) {
                g_BattleWorldView.u.sub.trans.vy = 0;
            }
            for (i = 0; i < D_801F53B0; i++) {
                g_BattleModels[D_801F5388[i]].rootTrans = g_BattleModels[effect->unk14].rootTrans;
                g_BattleModels[D_801F5388[i]].rootRot = g_BattleModels[effect->unk14].rootRot;
            }
            if (effect->AnimationFrame >= 31) {
                g_BattleWorldView.u.sub.trans.vy = 0;
                g_BattleModels[effect->unk14].rootTrans = D_801F5334;
                g_BattleModels[effect->unk14].rootRot = D_801F533C;
                if (!(D_801F5344 & 0x10)) {
                    g_BattleModels[effect->unk14].specialFlags &= ~0x10;
                }
                if (!(D_801F5344 & 1)) {
                    g_BattleModels[effect->unk14].specialFlags &= ~1;
                }
                for (i = 0; i < D_801F53B0; i++) {
                    actor = D_801F5388[i];
                    g_BattleModels[actor].rootTrans = D_801F5334;
                    g_BattleModels[actor].rootRot = D_801F533C;
                    if (!(D_801F53B4[actor] & 0x10)) {
                        g_BattleModels[actor].specialFlags &= ~0x10;
                    }
                    if (!(D_801F53B4[actor] & 1)) {
                        g_BattleModels[actor].specialFlags &= ~1;
                    }
                }
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801BADB8(void) {
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX shadowMatrix;
    VECTOR scale;
    TifaFallingData* effect;
    ModelRenderDesc* desc;
    s32 bufferBase;
    s32 shadowScale;
    s32 frame;
    s32 endFrame;

    effect = (TifaFallingData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = effect->RotationX;
    rotation.vy = 0;
    rotation.vz = effect->RotationZ;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801F3C04[effect->ModelIndex];
    desc->flags = MODEL_DEPTH_CUE;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0x20;
    desc->clut = 0;
    SetFarColor(0, 0, 0);
    D_801F3D50 = func_800D29D4(desc, g_cDb->unk70, 12, D_801F3D50);
    bufferBase = 0x184000;
    if (g_dbIndex == 0) {
        bufferBase = 0x168000;
    }
    bufferBase += 0x1B000;
    if (((s32)D_80163C74 & 0x7FFFFFFF) < bufferBase) {
        rotation.vx = 0;
        rotation.vy = effect->Pos.pad;
        rotation.vz = 0;
        RotMatrix(&rotation, &shadowMatrix);
        shadowMatrix.t[0] = effect->Pos.vx;
        shadowMatrix.t[1] = 0;
        shadowMatrix.t[2] = effect->Pos.vz;
        endFrame = effect->EndFrame;
        frame = effect->AnimationFrame;
        if (frame < endFrame - 4) {
            shadowScale = effect->Scale;
        } else {
            shadowScale = effect->Scale - (effect->Scale / 4) * (4 - endFrame + frame);
        }
        scale.vx = scale.vz = shadowScale;
        scale.vy = 0;
        ScaleMatrix(&shadowMatrix, &scale);
        CompMatrix(&g_BattleWorldView.m, &shadowMatrix, &shadowMatrix);
        SetRotMatrix(&shadowMatrix);
        SetTransMatrix(&shadowMatrix);
        desc = (ModelRenderDesc*)0x1F800000;
        desc->model = D_801F3C04[effect->ModelIndex];
        desc->flags = MODEL_DEPTH_CUE;
        desc->color = 0x1000;
        desc->uvOffset = 0;
        desc->tpage = 0x20;
        desc->clut = 0;
        SetFarColor(0, 0, 0);
        D_80163C74 = func_800D29D4(desc, g_cDb->unk70, 12, D_80163C74);
    }
    if (effect->Pos.vy > 0) {
        effect->StartFrame = -1;
    }
    if (effect->AnimationFrame >= effect->EndFrame) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vy += effect->VelocityY;
        effect->VelocityY += effect->AccelerationY;
        effect->AccelerationY += effect->AccelerationY >> 4;
        effect->RotationX += effect->RotationStepX;
        effect->RotationZ += effect->RotationStepZ;
        effect->AnimationFrame++;
    }
}

extern s32 D_801CC2B4[];

void func_801BB144(void) {
    TifaEffectData* effect;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = effect->Angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vz = effect->Scale;
    scale.vy = effect->Pos.pad;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801CC2B4;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    if (effect->AnimationFrame >= effect->EndFrame) {
        desc->color = (0x1000 / (effect->ClutRow - effect->EndFrame)) * (effect->AnimationFrame - effect->EndFrame);
    }
    SetFarColor(0, 0, 0);
    D_801F3D50 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 12, D_801F3D50);
    if (effect->AnimationFrame >= effect->ClutRow) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Scale += effect->ScaleStep;
        effect->Angle += effect->AngleStep;
        effect->AnimationFrame++;
        effect->ScaleStep -= effect->ScaleStep / 6;
    }
}

void func_801BB364(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    TifaEffectData* effect;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = effect->Angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801CBB20;
    desc->flags = MODEL_SEMI_TRANS;
    desc->color = 0x80;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= effect->EndFrame) {
        desc->color =
            0x80 - (0x80 / (effect->ClutRow - effect->EndFrame)) * (effect->AnimationFrame - effect->EndFrame);
    }
    D_801F3D50 = func_800D29D4(desc, g_cDb->unk70, 12, D_801F3D50);
    if (effect->AnimationFrame >= effect->ClutRow) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Scale += effect->ScaleStep;
        effect->ScaleStep -= effect->ScaleStep / 6;
        effect->AnimationFrame++;
    }
}

void func_801BB568(void) {
    TifaEffectData* effect;
    s32 frame;
    s32 fade;
    CVECTOR colors[4];
    s32 delta;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 12) {
        if (D_80062D98 == 0) {
            effect->AnimationFrame++;
        }
        return;
    }

    fade = 0;
    if (frame >= 0x54) {
        fade = (frame - 0x54) << 10;
    }
    *(s32*)&colors[0] = 0x108888;
    *(s32*)&colors[2] = 0x404;
    SetFarColor(0, 0, 0);
    DpqColor(&colors[0], fade, &colors[1]);
    DpqColor(&colors[2], fade, &colors[3]);
    BattleSetBillboardMatrix(&D_801F5360, effect->Scale, -(effect->Scale >> 4));
    func_801B18C4((void*)0x1F800000, 0x20, *(s32*)&colors[1], *(s32*)&colors[3]);

    if (effect->AnimationFrame >= 0x58) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 0x12) {
            effect->Scale += effect->ScaleStep;
        } else if (frame < 0x44) {
            delta = (rsin(effect->Angle) * 240) >> 12;
            effect->Scale += delta;
            effect->Angle += 0x17C;
        } else {
            effect->Scale -= effect->Scale >> 3;
            if (effect->Scale < 0) {
                effect->Scale = 0;
            }
        }
        effect->AnimationFrame++;
    }
}

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 Length;
    /* 0x0E */ s16 LengthStep;
    /* 0x10 */ s16 Speed;
    /* 0x12 */ s16 Shade;
    /* 0x14 */ char pad14[4];
    /* 0x18 */ s16 PreviousDistance;
    /* 0x1A */ s16 Distance;
    /* 0x1C */ char pad1C[4];
} TifaHomingData; // size:0x20

void func_801BB734(void) {
    VECTOR direction;
    SVECTOR tail;
    long perspective;
    long flag;
    TifaHomingData* effect;
    s32 distance;
    s32 depth;
    LINE_G2* line;
    u32 color;

    effect = (TifaHomingData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    direction.vx = D_801F5360.vx - effect->Pos.vx;
    direction.vy = D_801F5360.vy - effect->Pos.vy;
    direction.vz = D_801F5360.vz - effect->Pos.vz;
    distance = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&direction, &direction));
    tail.vx = (u16)effect->Pos.vx + ((-effect->Length * direction.vx) >> 12);
    tail.vy = (u16)effect->Pos.vy + ((-effect->Length * direction.vy) >> 12);
    tail.vz = (u16)effect->Pos.vz + ((-effect->Length * direction.vz) >> 12);
    color = ((effect->Shade + 0x38) << 8) | 0x200020;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    line = D_801F3D50;
    depth = RotTransPers(&effect->Pos, (long*)&line->x0, &perspective, &flag);
    RotTransPers(&tail, (long*)&line->x1, &perspective, &flag);
    *(s32*)&line->r0 = *(s32*)&line->r1 = color;
    setlen(line, 4);
    setcode(line, 0x52);
    addPrim(&g_cDb->unk70[depth >> 2], line);
    line++;
    D_801F3D50 = line;
    effect->PreviousDistance = effect->Distance;
    effect->Distance = distance;
    if (distance < 60 || effect->PreviousDistance < effect->Distance || effect->Length < 0) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += (effect->Speed * direction.vx) >> 12;
        effect->Pos.vy += (effect->Speed * direction.vy) >> 12;
        effect->Pos.vz += (effect->Speed * direction.vz) >> 12;
        effect->Length -= effect->LengthStep;
        effect->LengthStep += effect->LengthStep >> 3;
        effect->Shade++;
        effect->AnimationFrame++;
    }
}

typedef struct {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s16 unk10;
} TifaQueueEvent;

typedef struct {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ u16 Flags;
    /* 0x0E */ char pad0E[0x66];
} TifaActorRecord; // size:0x74

extern TifaActorRecord D_80151200[];
extern RECT D_801F3C10;
extern s32 D_801F3C18[3];
extern s32 D_801F3C24[3];
extern SVECTOR D_801F5370;
extern s32 D_801D3900;
void func_800C610C(void);

void func_801BBA30(void) {
    VECTOR direction;
    VECTOR side;
    SVECTOR offset;
    MATRIX matrix;
    RECT rect;
    TifaEffectData* child;
    TifaTriangleData* triangle;
    TifaFallingData* falling;
    s32 scale;
    s32 size;
    s32 i;
    s32 randomSize;
    s32 model;

    s32 value;
    s32 duration;
    s32 fade;
    u32 frame;
    TifaEffectData* effect;
    TifaQueueEvent* event;
    u16* flags;
    u16* animationFrame;

    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -180;
    func_801B1258(&g_BattleModels[D_801F3D5C].boneTransforms[32].m, &offset, &D_801F5360);
    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801BB568)];
            child->Scale = 0;
            child->ScaleStep = 150;
            child->Angle = 0;
            func_801B1BEC(0x20, 0x400);
        }
        if (effect->AnimationFrame == 12) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801F5360), 0x241);
        }
        frame = (u16)effect->AnimationFrame;
        if ((u32)(frame - 12) < 50) {
            for (i = 0; i < 6; i++) {
                if (g_BattleEffectCount >= 90) {
                    break;
                }
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801BB734)];
                child->Pos = D_801F5360;
                direction.vx = rand() % 4096 - 2048;
                direction.vy = rand() % 4096 - 2048;
                direction.vz = rand() % 4096 - 2048;
                VectorNormal(&direction, &direction);
                size = effect->AnimationFrame * 9 + 350 + rand() % 240;
                child->Pos.vx += (size * direction.vx) >> 12;
                child->Pos.vy += (size * direction.vy) >> 12;
                child->Pos.vz += (size * direction.vz) >> 12;
                child->Scale = rand() % 100 + 210;
                child->ScaleStep = (effect->AnimationFrame >> 1) + (s16)(rand() % 16 + 16);
                child->Angle = (effect->AnimationFrame >> 1) + (s16)(rand() % 26 + 22);
                child->AngleStep = (effect->AnimationFrame >> 1) + (s16)(rand() % 56 + 10);
                child->ClutRow = child->EndFrame = 10000;
            }
        }
        if (effect->AnimationFrame == 68) {
            for (i = 0, flags = &D_80151200[0].Flags; i < 10; i++,
                flags = (u16*)((u8*)flags + sizeof(TifaActorRecord))) {
                *flags |= 2;
            }
            BattleGetPartPosition(effect->unk14, g_BattleModels[effect->unk14].boneIndices[0], &effect->Pos);
            i = g_BattleModels[effect->unk14].collisionRadius + 300;
            if (i < 1000) {
                i = 1000;
            }
            if (i > 1900) {
                i = 1900;
            }
            effect->Scale = i + (i >> 1);
            rect.x = effect->Pos.vx;
            rect.y = effect->Pos.vz;
            rect.w = rect.h = i * 2;
            func_801B135C(&rect, &D_801F3C10);
            BattleGetPartPosition(D_801F3D5C, g_BattleModels[D_801F3D5C].boneIndices[0], &D_801F3D68);
            D_801F5370.vx = (effect->Pos.vx - D_801F3D68.vx) / 3;
            D_801F5370.vz = (effect->Pos.vz - D_801F3D68.vz) / 3;
            event = (TifaQueueEvent*)BattleEventQueuePush(7);
            event->unk10 = 0x1A;
            event->unkC = (s32)&D_801D3900;
        }
        if ((u32)((u16)effect->AnimationFrame - 68) < 3) {
            D_801F3D60 = D_801F5360;
            for (i = 0; i < 7; i++) {
                triangle = (TifaTriangleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B3354)];
                triangle->EndFrame = 10;
                triangle->Normalize = 1;
                direction.vx = rand() % 4096 - 2048;
                direction.vy = rand() % 4096 - 2048;
                direction.vz = rand() % 4096 - 2048;
                VectorNormal(&direction, &direction);
                triangle->Direction.vx = direction.vx;
                triangle->Direction.vy = direction.vy;
                triangle->Direction.vz = direction.vz;
                triangle->Direction.pad = rand() % 96 + 126;
                triangle->Width = triangle->WidthStep = (rand() % 300 + 1000) / triangle->EndFrame;
                triangle->LengthStep = 0;
                triangle->Length = 4500;
                side.vx = -direction.vy - direction.vz;
                side.vy = direction.vx - direction.vz;
                side.vz = direction.vx + direction.vy;
                VectorNormal(&side, &side);
                size = rand() % 4096;
                func_801B026C(size, &matrix, &direction);
                ApplyMatrixLV(&matrix, &side, &side);
                triangle->Side.vx = side.vx;
                triangle->Side.vy = side.vy;
                triangle->Side.vz = side.vz;
            }
        }
        if (effect->AnimationFrame == 80) {
            func_800C610C();
            BattleSetLoadTimToVram((u32*)&D_801D3900, 0, 0, 0);
        }
        if (effect->AnimationFrame == 82) {
            for (i = 0, flags = &D_80151200[0].Flags; i < 10; i++,
                flags = (u16*)((u8*)flags + sizeof(TifaActorRecord))) {
                *flags &= 0xFFFD;
            }
        }
        if (effect->AnimationFrame == 85) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B286C)];
            child->Pos = effect->Pos;
            child->Scale = (effect->Scale * 0x3000) / 1000;
        }
        if (effect->AnimationFrame == 89) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801BB364)];
            child->Pos = effect->Pos;
            child->Pos.vy = 0;
            child->Scale = child->ScaleStep = (effect->Scale << 12) / 4290;
            child->Angle = rand() % 4096;
            child->ClutRow = 18;
            child->EndFrame = 12;
            for (i = 0; i < 3; i++) {
                randomSize = rand() % 100;
                size = effect->Scale + 100 + i * (randomSize + 100) + rand() % 200;
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801BB144)];
                child->Pos = effect->Pos;
                child->Pos.vy = -(i * (randomSize * 4 + 700) + (s16)(rand() % 650 + 500));
                child->Pos.pad = 0x8F5;
                child->Scale = child->ScaleStep = (size << 12) / 3750;
                child->Angle = rand() % 4096;
                child->AngleStep = rand() % 64 + 46;
                child->ClutRow = 18;
                child->EndFrame = 12;
            }
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x176);
        }
        if ((u32)((u16)effect->AnimationFrame - 89) < 6) {
            size = effect->Scale + (effect->Scale >> 1);
            randomSize = size * 2;
            for (i = 0; i < 12; i++) {
                model = rand() % 3;
                falling = (TifaFallingData*)&g_BattleEffectSlots[BattleEffectRegister(func_801BADB8)];
                falling->Pos = effect->Pos;
                falling->Pos.vx += rand() % randomSize - size;
                value = rand() % (size >> 2);
                falling->Pos.vy += -450 - value;
                falling->Pos.vz += rand() % randomSize - size;
                falling->VelocityY = -(rand() % 240 + 380);
                falling->AccelerationY = rand() % 16 + 24;
                falling->Pos.pad = falling->RotationX = falling->RotationZ = rand() % 4096;
                falling->RotationStepX = rand() % 180 + 96;
                falling->RotationStepZ = rand() % 200 + 78;
                scale = (D_801F3C24[model] << 12) / D_801F3C18[model];
                falling->Scale = (scale * (rand() % 5632 + 1280)) >> 12;
                falling->ModelIndex = model;
                duration = rand() % 10 + 12;
                falling->EndFrame = duration;
                falling->unk1E = duration - 6;
            }
        }
        if (effect->AnimationFrame == 89) {
            g_BattleEffectSlots[BattleEffectRegister(func_801BA1A8)].unk14 = effect->unk14;
        }
        if (effect->AnimationFrame == 11 || effect->AnimationFrame == 69) {
            BattleSpawnPartFlickerEffect(D_801F3D5C);
        }
        if ((u32)((u16)effect->AnimationFrame - 82) < 6) {
            BattleSpawnPartFlickerEffect(D_801F3D5C);
        }
        frame = (u16)effect->AnimationFrame;
        if ((u32)(frame - 85) < 10) {
            g_BattleWorldView.u.sub.trans.vy = (frame & 1) * 340;
        }
        if ((u32)((u16)effect->AnimationFrame - 84) < 3) {
            g_BattleModels[D_801F3D5C].rootTrans.vx += D_801F5370.vx;
            g_BattleModels[D_801F3D5C].rootTrans.vz += D_801F5370.vz;
        }
        if (effect->AnimationFrame == 82) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B9D18)];
            child->EndFrame = 10;
            child->ClutRow = D_801F3D70;
            D_801F3D74[D_801F3D70].WriteIndex = D_801F3D74[D_801F3D70].ReadIndex = D_801F3D74[D_801F3D70].Count = 0;
            D_801F3D74[D_801F3D70].Capacity = 16;
            if (++D_801F3D70 >= 8) {
                D_801F3D70 = 0;
            }
            D_801F3D74[D_801F3D70].WriteIndex = D_801F3D74[D_801F3D70].ReadIndex = D_801F3D74[D_801F3D70].Count = 0;
            D_801F3D74[D_801F3D70].Capacity = 16;
            if (++D_801F3D70 >= 8) {
                D_801F3D70 = 0;
            }
            D_801F3D74[D_801F3D70].WriteIndex = D_801F3D74[D_801F3D70].ReadIndex = D_801F3D74[D_801F3D70].Count = 0;
            D_801F3D74[D_801F3D70].Capacity = 16;
            if (++D_801F3D70 >= 8) {
                D_801F3D70 = 0;
            }
        }
        if (effect->AnimationFrame < 16) {
            D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
            fade = effect->AnimationFrame << 7;
        } else if (effect->AnimationFrame >= 117) {
            fade = 2048 - ((effect->AnimationFrame - 117) << 8);
        } else {
            fade = 2048;
        }
        if (effect->AnimationFrame >= 125) {
            fade = 0;
            g_BattleWorldView.u.sub.trans.vy = 0;
            effect->StartFrame = -1;
            D_800FAFDC = 0;
        }
        D_800F5B74 = fade;
        animationFrame = (u16*)&effect->AnimationFrame;
        (*animationFrame)++;
    }
}

void func_801BCCD4(void) {
    TifaQueueEvent* event;
    TifaEffectData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame >= 5) {
        event = (TifaQueueEvent*)BattleEventQueuePush(7);
        event->unk10 = 0x1A;
        event->unkC = (s32)&D_801D3900;
        effect->StartFrame = -1;
    }
    effect->AnimationFrame += 1;
}

s32 func_801BCD54(s32 flags, s32 unused, s32 fallback) {
    s32 bit;
    s32 count;
    s32 index;

    index = fallback;
    bit = 0;
    count = 0;
    do {
        if ((flags >> bit) & 1) {
            count += 1;
            if (count == 1) {
                index = bit;
            }
        }
        bit += 1;
    } while (bit < 0xA);
    return index;
}

extern RECT D_801F3C94;
extern u_long D_801F3C90[];

void func_801BCD98(s32 targetMask, s32 callbackArg) {
    u8* bufferStart;

    bufferStart = (u8*)&D_801D3900;
    D_801F3D4C = (s32)bufferStart;
    D_801F3D48 = (TifaParticle*)(bufferStart + 0x9000);
    BattleSetLoadTimToVram((u_long*)bufferStart, 0, 0, 0);
    BattleEnqueueLoadImage(&D_801F3C94, D_801F3C90);
    func_801B1BEC(8, 0x100);
    func_801B1CD8(0x20, 0x200, D_801F5134);
    func_801B1CD8(0x20, 0x180, D_801F5234);
}

void func_801B3B84(void);
void func_801B4798(void);
void func_801B54E8(void);
void func_801B6938(void);
void func_801B7574(void);
void func_801B96B4(void);
void func_801BBA30(void);
void DpqColor(CVECTOR* color, s32 depth, CVECTOR* out);

void func_801BCE2C(s32 actor, s32 callbackArg, s32 variant) {
    TifaEffectData* effect;

    D_801F3D54 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
    switch (variant) {
    case 0:
        break;
    case 1:
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B3B84)];
        break;
    case 2:
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B4798)];
        break;
    case 3:
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B54E8)];
        break;
    case 4:
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B6938)];
        break;
    case 5:
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B7574)];
        break;
    case 6:
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B96B4)];
        break;
    case 7:
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801BBA30)];
        D_800FAFDC = 1;
        break;
    }
    effect->unk14 = ((s32 (*)(s32))func_801BCD54)(actor);
    effect->Variant = variant;
    effect->ClutRow = 0;
    D_801F3D58 = actor;
    D_801F3D5C = callbackArg;
    D_801F3D70 = 0;
}
