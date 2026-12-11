//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include <psxsdk/spadstack.h>
#include <psxsdk/inline_c.h>
#include "../battle/battle.h"

typedef struct {
    u16 vertex[4];
    char pad08[12];
} QueigFace;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 Impulse;
    SVECTOR Rotation;
    SVECTOR Velocity;
} QueigShard;

extern QueigShard D_801E5860[];

extern s32* D_801CD494[];
extern s16 D_801CD4A4[];
extern s16 D_801CD4BC[];
extern s16 D_801CD4D4[];
extern s16 D_801CD4EC[];
extern s16 D_801CD4FC[];
extern s16 D_801CD50C[];
void func_801B1CDC(void);
extern s16 D_801CD51C[];
extern s16 D_801CD52C[];
extern s16 D_801CD53C[];
void func_801B29E0(void);
void func_801B2274(void);
extern s16 D_801CCC60[];
extern u8 D_801CD468[8];
extern MATRIX D_801CD474;

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    char pad0C[6];
    u8 Texture;
    u8 pad13;
    s16 Scale;
    s16 Velocity;
    s16 Acceleration;
    char pad1A[6];
} QueigSpriteData;

typedef struct {
    /* 0x00 */ s32* Data;
    /* 0x04 */ void* Vertices;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 Result;
    /* 0x10 */ s32 Flags;
    /* 0x14 */ s32 Clip;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 Depth;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 NormalCount;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ MATRIX View;
    /* 0x4C */ MATRIX Matrix;
    /* 0x6C */ char pad6C[0x20];
    /* 0x8C */ VECTOR Scale;
    /* 0x9C */ char pad9C[0x10];
    /* 0xAC */ SVECTOR Offset;
    /* 0xB4 */ SVECTOR Points[4];
    /* 0xD4 */ SVECTOR Origin;
} DethperRenderContext;
typedef struct {
    u16 vertex[3];
    u16 pad06;
    u32 uv0Clut;
    u16 uv1;
    u16 uv2;
} QueigTriangle;

static void func_801B0EFC(SVECTOR* angles, MATRIX* matrix, VECTOR* scale);

s32* func_801B06B8(DethperRenderContext* context, s32* data, s32* vertices, s32 parameter);
s32* func_801B1100(DethperRenderContext* context, s32* data, s32* vertices, s32 parameter);

typedef struct {
    /* 0x00 */ u8* Model;
    /* 0x04 */ u8* Vertices;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ void* PrimitiveBuffer;
    /* 0x10 */ u32 Flags;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ char pad1C[8];
    /* 0x24 */ s32 PrimitiveCount;
} QueigRenderContext;

typedef struct {
    u8 bytes[8];
} QueigBlock;

extern QueigBlock D_801CB844[];
extern u8 D_801CB840[];
extern u8 D_801CC5C4[];
extern QueigBlock D_801CC2BC[];
void func_801B2F34(void);
void func_801B2BBC(void);

s32 func_801B0DBC(s32 angle);
s32 func_801B0E60(s32 angle);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ char pad1A[2];
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ char pad1E[2];
} Lv5DeathData; // size:0x20

extern void* D_801E554C;
extern char D_801CD54C[];
extern char D_801D954C[];
extern Lv5DeathData* D_801E5550;
extern s32 D_801E5554;
extern u_long D_801B3430[];
extern Lv5DeathData g_BattleEffectSlots[];
void func_801B318C(void);
u8* func_801B0074(QueigRenderContext* context, u8* model, u8* data);
u8* func_801B034C(QueigRenderContext* context, u8* model, u8* data);

void func_801B33B4(s32 targetMask);

static void func_801B0000(void) {
    D_801E554C = g_dbIndex == 0 ? D_801CD54C : D_801D954C;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801E5550 = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B33B4(targetMask); }

u8* func_801B0074(QueigRenderContext* context, u8* model, u8* data) {
    s32 count;
    s32 impulseBias;
    s32 divisor;
    s32 shardIndex;
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    s32 random;
    SVECTOR* vertex;
    QueigTriangle* face;

    count = *(u16*)data;
    face = (QueigTriangle*)(data + 4);
    shardIndex = context->PrimitiveCount;
    impulseBias = context->unk18;
    divisor = 0x2EBAE40 / context->unk14;
    for (i = 0; i < count; i++) {
        vertex = (SVECTOR*)(model + face->vertex[0]);
        x = vertex->vx;
        y = vertex->vy;
        z = vertex->vz;
        vertex = (SVECTOR*)(model + face->vertex[1]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        vertex = (SVECTOR*)(model + face->vertex[2]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        x /= 3;
        y /= 3;
        z /= 3;
        D_801E5860[shardIndex].y = y;
        y = y * y / divisor;
        D_801E5860[shardIndex].x = x;
        D_801E5860[shardIndex].z = z;
        D_801E5860[shardIndex].Impulse = y;
        D_801E5860[shardIndex].Rotation.vx = D_801E5860[shardIndex].Rotation.vy = D_801E5860[shardIndex].Rotation.vz =
            D_801E5860[shardIndex].Rotation.pad = 0;
        random = rand();
        if (random & 0x800) {
            D_801E5860[shardIndex].Velocity.vx = (random & 7) << 4;
        } else {
            D_801E5860[shardIndex].Velocity.vx = -((random & 7) << 4);
        }
        D_801E5860[shardIndex].Velocity.vy = 0;
        if (random & 0x204080) {
            D_801E5860[shardIndex].Velocity.vz = (random << 1) & 0x70;
        } else {
            D_801E5860[shardIndex].Velocity.vz = -((random << 1) & 0x70);
        }
        D_801E5860[shardIndex].Velocity.pad = (y + impulseBias) * ((random & 1) + 3);
        shardIndex++;
        face++;
    }
    context->PrimitiveCount = shardIndex;
    return (u8*)face;
}

u8* func_801B034C(QueigRenderContext* context, u8* model, u8* data) {
    s32 count;
    s32 impulseBias;
    s32 divisor;
    s32 shardIndex;
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    s32 random;
    SVECTOR* vertex;
    QueigFace* face;

    count = *(u16*)data;
    face = (QueigFace*)(data + 4);
    shardIndex = context->PrimitiveCount;
    impulseBias = context->unk18;
    divisor = 0xA12BC4 / context->unk14;
    for (i = 0; i < count; i++) {
        vertex = (SVECTOR*)(model + face->vertex[0]);
        x = vertex->vx;
        y = vertex->vy;
        z = vertex->vz;
        vertex = (SVECTOR*)(model + face->vertex[1]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        vertex = (SVECTOR*)(model + face->vertex[2]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        vertex = (SVECTOR*)(model + face->vertex[3]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        x /= 4;
        y /= 4;
        z /= 4;
        D_801E5860[shardIndex].y = y;
        y = y * y / divisor;
        D_801E5860[shardIndex].x = x;
        D_801E5860[shardIndex].z = z;
        D_801E5860[shardIndex].Impulse = y;
        D_801E5860[shardIndex].Rotation.vx = D_801E5860[shardIndex].Rotation.vy = D_801E5860[shardIndex].Rotation.vz =
            D_801E5860[shardIndex].Rotation.pad = 0;
        random = rand();
        if (random & 0x800) {
            D_801E5860[shardIndex].Velocity.vx = (random & 7) << 4;
        } else {
            D_801E5860[shardIndex].Velocity.vx = -((random & 7) << 4);
        }
        D_801E5860[shardIndex].Velocity.vy = 0;
        if (random & 0x204080) {
            D_801E5860[shardIndex].Velocity.vz = (random << 1) & 0x70;
        } else {
            D_801E5860[shardIndex].Velocity.vz = -((random << 1) & 0x70);
        }
        D_801E5860[shardIndex].Velocity.pad = (y + impulseBias) * ((random & 1) + 3);
        shardIndex++;
        face++;
    }
    context->PrimitiveCount = shardIndex;
    return (u8*)face;
}

void func_801B0638(QueigRenderContext* context) {
    u8* vertices = context->Vertices;
    u8* primitives;
    s32 offset = *(s32*)context->Model;
    offset += 4;
    primitives = context->Model + offset;
    context->PrimitiveCount = 0;
    SetSpadStack(0x1F8003FC);
    primitives = func_801B0074(context, vertices, primitives);
    func_801B034C(context, vertices, primitives);
    ResetSpadStack();
}

s32* func_801B06B8(DethperRenderContext* context, s32* data, s32* vertices, s32 parameter) {
    s32 count;
    s32 depthShift;
    s32 baseColor;
    s32 i;
    s32 shade;
    QueigTriangle* face;
    s32 shardIndex;
    POLY_FT3* primitive;
    s32 scale;
    s32 fadeStart;

    shade = 0;
    baseColor = 0x24808080;
    face = (QueigTriangle*)((u8*)vertices + 4);
    shardIndex = context->NormalCount;
    primitive = (POLY_FT3*)context->Result;
    depthShift = 14 - context->unk08;
    count = *(u16*)vertices;
    scale = context->Scale.vx;
    fadeStart = context->unk28;
    for (i = 0; i < count; i++, shardIndex++, face++) {
        if (D_801E5860[shardIndex].Rotation.pad >= fadeStart) {
            shade = (D_801E5860[shardIndex].Rotation.pad - fadeStart) * 0xA0A0A;
            if (shade > 0x808080) {
                continue;
            }
        }
        context->Origin = *(SVECTOR*)&D_801E5860[shardIndex];
        context->Points[0] = *(SVECTOR*)((u8*)data + face->vertex[0]);
        context->Points[0].vx -= context->Origin.vx;
        context->Points[0].vy -= context->Origin.vy;
        context->Points[0].vz -= context->Origin.vz;
        context->Points[1] = *(SVECTOR*)((u8*)data + face->vertex[1]);
        context->Points[1].vx -= context->Origin.vx;
        context->Points[1].vy -= context->Origin.vy;
        context->Points[1].vz -= context->Origin.vz;
        context->Points[2] = *(SVECTOR*)((u8*)data + face->vertex[2]);
        context->Points[2].vx -= context->Origin.vx;
        context->Points[2].vy -= context->Origin.vy;
        context->Points[2].vz -= context->Origin.vz;
        context->Matrix.t[0] = ((context->Origin.vx * scale) >> 12) + context->Offset.vx;
        context->Matrix.t[1] = ((context->Origin.vy * scale) >> 12) + context->Offset.vy;
        context->Matrix.t[2] = ((context->Origin.vz * scale) >> 12) + context->Offset.vz;
        if (D_801E5860[shardIndex].Impulse < parameter) {
            context->Matrix.t[1] += D_801E5860[shardIndex].Velocity.vy;
            if (D_80062D98 == 0) {
                D_801E5860[shardIndex].Rotation.vx += D_801E5860[shardIndex].Velocity.vx;
                D_801E5860[shardIndex].Rotation.vz += D_801E5860[shardIndex].Velocity.vz;
                D_801E5860[shardIndex].Velocity.vy += D_801E5860[shardIndex].Velocity.pad;
                D_801E5860[shardIndex].Rotation.pad++;
            }
        }
        func_801B0EFC(&D_801E5860[shardIndex].Rotation, &context->Matrix, &context->Scale);
        gte_SetRotMatrix(&context->View);
        gte_ldclmv(&context->Matrix.m[0][0]);
        gte_rtir();
        gte_stclmv(&context->Matrix.m[0][0]);
        gte_ldclmv(&context->Matrix.m[0][1]);
        gte_rtir();
        gte_stclmv(&context->Matrix.m[0][1]);
        gte_ldclmv(&context->Matrix.m[0][2]);
        gte_rtir();
        gte_stclmv(&context->Matrix.m[0][2]);
        gte_SetTransMatrix(&context->View);
        gte_ldlv0(context->Matrix.t);
        gte_rt();
        gte_stlvl(context->Matrix.t);
        gte_SetRotMatrix(&context->Matrix);
        gte_SetTransMatrix(&context->Matrix);
        gte_ldv3(&context->Points[0], &context->Points[1], &context->Points[2]);
        gte_rtpt();
        setlen(primitive, 7);
        primitive->code = 0x24;
        if (D_801E5860[shardIndex].Rotation.pad < fadeStart) {
            *(u32*)&primitive->r0 = baseColor;
        } else {
            *(u32*)&primitive->r0 = (baseColor - shade) | 0x26000000;
        }
        *(u32*)&primitive->u1 = face->uv1 | context->Flags;
        *(u32*)&primitive->u0 = face->uv0Clut;
        gte_nclip();
        *(u16*)&primitive->u2 = face->uv2;
        gte_stopz(&context->Clip);
        if (context->Clip > 0) {
            gte_stsxy3(&primitive->x0, &primitive->x1, &primitive->x2);
            gte_avsz3();
            gte_stotz(&context->Depth);
            addPrim(OT_ENTRY((u32*)context->Vertices, context->Depth >> depthShift), primitive);
            primitive++;
        }
    }
    context->NormalCount = shardIndex;
    context->Result = (s32)primitive;
    return (s32*)face;
}

s32 func_801B0DBC(s32 angle) {
    s32 value;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            value = D_801CCC60[angle];
        } else {
            value = D_801CCC60[0x800 - angle];
        }
    } else {
        if (angle < 0xC00) {
            value = -D_801CCC60[angle - 0x800];
        } else {
            value = -D_801CCC60[0x1000 - angle];
        }
    }
    return value;
}

s32 func_801B0E60(s32 angle) {
    s32 value;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            value = D_801CCC60[0x400 - angle];
        } else {
            value = -D_801CCC60[angle - 0x400];
        }
    } else {
        if (angle < 0xC00) {
            value = -D_801CCC60[0xC00 - angle];
        } else {
            value = D_801CCC60[angle - 0xC00];
        }
    }
    return value;
}

static void func_801B0EFC(SVECTOR* angles, MATRIX* matrix, VECTOR* scale) {
    s32 cosX, cosY, cosZ;
    s32 sinX, sinY, sinZ;
    s32 xx, yx, zx, xy, yy, zy, xz, yz, zz;

    cosX = func_801B0E60(angles->vx);
    cosY = func_801B0E60(angles->vy);
    cosZ = func_801B0E60(angles->vz);
    sinX = func_801B0DBC(angles->vx);
    sinY = func_801B0DBC(angles->vy);
    sinZ = func_801B0DBC(angles->vz);

    xx = ((cosZ * cosY) >> 12) * scale->vx;
    yx = (((sinZ * cosX) >> 12) - ((((cosZ * -sinY) >> 12) * sinX) >> 12)) * scale->vx;
    zx = (((sinZ * sinX) >> 12) + ((((cosZ * -sinY) >> 12) * cosX) >> 12)) * scale->vx;
    xy = ((-sinZ * cosY) >> 12) * scale->vy;
    yy = (((cosZ * cosX) >> 12) + ((((sinZ * -sinY) >> 12) * sinX) >> 12)) * scale->vy;
    zy = (((cosZ * sinX) >> 12) - ((((sinZ * -sinY) >> 12) * cosX) >> 12)) * scale->vy;
    xz = sinY * scale->vz;
    yz = ((-cosY * sinX) >> 12) * scale->vz;
    zz = ((cosY * cosX) >> 12) * scale->vz;

    matrix->m[0][0] = xx >> 12;
    matrix->m[1][0] = yx >> 12;
    matrix->m[2][0] = zx >> 12;
    matrix->m[0][1] = xy >> 12;
    matrix->m[1][1] = yy >> 12;
    matrix->m[2][1] = zy >> 12;
    matrix->m[0][2] = xz >> 12;
    matrix->m[1][2] = yz >> 12;
    matrix->m[2][2] = zz >> 12;
}

typedef struct {
    /* 0x00 */ u16 vertex[4];
    /* 0x08 */ u32 uv0Clut;
    /* 0x0C */ u16 uv1;
    /* 0x0E */ u16 uv2;
    /* 0x10 */ u16 uv3;
    /* 0x12 */ u16 pad12;
} QueigQuad;

s32* func_801B1100(DethperRenderContext* context, s32* data, s32* vertices, s32 parameter) {
    s32 count;
    s32 depthShift;
    s32 baseColor;
    s32 i;
    s32 shade;
    QueigQuad* face;
    s32 shardIndex;
    POLY_FT4* primitive;
    s32 scale;
    s32 fadeStart;

    shade = 0;
    baseColor = 0x2C808080;
    face = (QueigQuad*)((u8*)vertices + 4);
    shardIndex = context->NormalCount;
    primitive = (POLY_FT4*)context->Result;
    depthShift = 14 - context->unk08;
    count = *(u16*)vertices;
    scale = context->Scale.vx;
    fadeStart = context->unk28;
    for (i = 0; i < count; i++, shardIndex++, face++) {
        if (D_801E5860[shardIndex].Rotation.pad >= fadeStart) {
            shade = (D_801E5860[shardIndex].Rotation.pad - fadeStart) * 0xA0A0A;
            if (shade > 0x808080) {
                continue;
            }
        }
        context->Origin = *(SVECTOR*)&D_801E5860[shardIndex];
        context->Points[0] = *(SVECTOR*)((u8*)data + face->vertex[0]);
        context->Points[0].vx -= context->Origin.vx;
        context->Points[0].vy -= context->Origin.vy;
        context->Points[0].vz -= context->Origin.vz;
        context->Points[1] = *(SVECTOR*)((u8*)data + face->vertex[1]);
        context->Points[1].vx -= context->Origin.vx;
        context->Points[1].vy -= context->Origin.vy;
        context->Points[1].vz -= context->Origin.vz;
        context->Points[2] = *(SVECTOR*)((u8*)data + face->vertex[2]);
        context->Points[2].vx -= context->Origin.vx;
        context->Points[2].vy -= context->Origin.vy;
        context->Points[2].vz -= context->Origin.vz;
        context->Points[3] = *(SVECTOR*)((u8*)data + face->vertex[3]);
        context->Points[3].vx -= context->Origin.vx;
        context->Points[3].vy -= context->Origin.vy;
        context->Points[3].vz -= context->Origin.vz;
        context->Matrix.t[0] = ((context->Origin.vx * scale) >> 12) + context->Offset.vx;
        context->Matrix.t[1] = ((context->Origin.vy * scale) >> 12) + context->Offset.vy;
        context->Matrix.t[2] = ((context->Origin.vz * scale) >> 12) + context->Offset.vz;
        if (D_801E5860[shardIndex].Impulse < parameter) {
            context->Matrix.t[1] += D_801E5860[shardIndex].Velocity.vy;
            if (D_80062D98 == 0) {
                D_801E5860[shardIndex].Rotation.vx += D_801E5860[shardIndex].Velocity.vx;
                D_801E5860[shardIndex].Rotation.vz += D_801E5860[shardIndex].Velocity.vz;
                D_801E5860[shardIndex].Velocity.vy += D_801E5860[shardIndex].Velocity.pad;
                D_801E5860[shardIndex].Rotation.pad++;
            }
        }
        func_801B0EFC(&D_801E5860[shardIndex].Rotation, &context->Matrix, &context->Scale);
        gte_SetRotMatrix(&context->View);
        gte_ldclmv(&context->Matrix.m[0][0]);
        gte_rtir();
        gte_stclmv(&context->Matrix.m[0][0]);
        gte_ldclmv(&context->Matrix.m[0][1]);
        gte_rtir();
        gte_stclmv(&context->Matrix.m[0][1]);
        gte_ldclmv(&context->Matrix.m[0][2]);
        gte_rtir();
        gte_stclmv(&context->Matrix.m[0][2]);
        gte_SetTransMatrix(&context->View);
        gte_ldlv0(context->Matrix.t);
        gte_rt();
        gte_stlvl(context->Matrix.t);
        gte_SetRotMatrix(&context->Matrix);
        gte_SetTransMatrix(&context->Matrix);
        gte_ldv3(&context->Points[0], &context->Points[1], &context->Points[2]);
        gte_rtpt();
        setlen(primitive, 9);
        primitive->code = 0x2C;
        if (D_801E5860[shardIndex].Rotation.pad < fadeStart) {
            *(u32*)&primitive->r0 = baseColor;
        } else {
            *(u32*)&primitive->r0 = (baseColor - shade) | 0x2E000000;
        }
        *(u32*)&primitive->u1 = face->uv1 | context->Flags;
        *(u32*)&primitive->u0 = face->uv0Clut;
        gte_nclip();
        *(u16*)&primitive->u2 = face->uv2;
        *(u16*)&primitive->u3 = face->uv3;
        gte_stopz(&context->Clip);
        if (context->Clip > 0) {
            gte_stsxy3(&primitive->x0, &primitive->x1, &primitive->x2);
            gte_ldv0(&context->Points[3]);
            gte_rtps();
            gte_stsxy(&primitive->x3);
            gte_avsz4();
            gte_stotz(&context->Depth);
            addPrim(OT_ENTRY((u32*)context->Vertices, context->Depth >> depthShift), primitive);
            primitive++;
        }
    }
    context->NormalCount = shardIndex;
    context->Result = (s32)primitive;
    return (s32*)face;
}

s32 func_801B1898(DethperRenderContext* context, s32 parameter) {
    s32* data = context->Data + 1;
    s32* vertices = (s32*)((char*)data + context->Data[0]);
    context->Flags = vertices[0] & 0xFFFF0000;
    context->NormalCount = 0;
    SetSpadStack(0x1F8003FC);
    vertices = func_801B06B8(context, data, vertices, parameter);
    func_801B1100(context, data, vertices, parameter);
    ResetSpadStack();
    return context->Result;
}

extern /*?*/ s32 D_801CC8CC;

typedef struct {
    SVECTOR rotation;
    u8 pad08[8];
    MATRIX matrix;
    VECTOR scale;
} QueigTransform;

void func_801B1938(void) {
    QueigTransform transform;
    Lv5DeathData* effect;
    s32 scale;
    ModelRenderDesc* desc;

    transform.rotation.vx = 0;
    transform.rotation.vy = 0;
    transform.rotation.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&transform.rotation, &transform.matrix);
    transform.matrix.t[0] = (s32)effect->Pos.vx;
    transform.matrix.t[1] = (s32)effect->Pos.vy;
    transform.matrix.t[2] = (s32)effect->Pos.vz;
    scale = (effect->unk12 << 0xB) / 1450;
    transform.scale.vy = 0x1000 - (effect->AnimationFrame * 0x155);
    transform.scale.vx = scale;
    transform.scale.vz = scale;
    ScaleMatrix(&transform.matrix, &transform.scale);
    CompMatrix(&g_BattleWorldView.m, &transform.matrix, &transform.matrix);
    SetRotMatrix(&transform.matrix);
    SetTransMatrix(&transform.matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801CC8CC;
    desc->flags = 8;
    desc->color = 0x80;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801E554C = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801E554C);
    if (effect->AnimationFrame >= 0xC) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        u16 unk12 = effect->unk12;
        u16 nextFrame = effect->AnimationFrame + 1;

        effect->unk12 = unk12 + effect->unk14;
        effect->AnimationFrame = nextFrame;
    }
}

static void func_801B1AE0(void) {
    QueigSpriteData* effect;
    BattleSpriteDesc* desc;

    effect = (QueigSpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    D_801CD468[0] = effect->Texture;
    D_801CD474.m[0][0] = effect->Scale;
    D_801CD474.m[1][1] = effect->Scale;
    BattleSetMatrixPosition(&effect->Pos, -(effect->Scale >> 4), &D_801CD474);
    SetRotMatrix(&D_801CD474);
    SetTransMatrix(&D_801CD474);
    if (effect->AnimationFrame >= 4) {
        *(s32*)&D_801CD468[4] = 0x2E808080 - (effect->AnimationFrame - 4) * 0x202020;
    }
    desc = (BattleSpriteDesc*)(D_801CD468 - 4);
    D_801E554C = BattleEffectSpriteAdd(desc, g_cDb->unk70, 12, D_801E554C);
    if (D_80062D98 == 0) {
        effect->Pos.vy += effect->Velocity;
        effect->Velocity += effect->Acceleration;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 8) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1C38(QueigBlock* arg0) {
    s32 i;

    for (i = 0; i < 0x61; i++) {
        D_801CB844[i] = arg0[i];
    }
}

typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
    u16 pad;
} UnsignedVector;

extern UnsignedVector D_801E5558[];

void func_801B1C84(UnsignedVector* arg0, UnsignedVector* arg1, UnsignedVector* arg2) {
    s32 i;

    for (i = 0; i < 0x61; i++) {
        arg2[i].vx = arg1[i].vx - arg0[i].vx;
        arg2[i].vy = arg1[i].vy - arg0[i].vy;
        arg2[i].vz = arg1[i].vz - arg0[i].vz;
    }
}

void func_801B1CDC(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    Lv5DeathData* sprite;
    s32 height;
    s32 size;
    s32 diameter;
    s32 texture;
    s16 frame;
    s32 velocity;
    ModelRenderDesc* desc;
    DethperRenderContext* context;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    size = (effect->unk12 << 12) / 1450;
    if (effect->AnimationFrame < 12) {
        height = 0x10;
    } else if (effect->AnimationFrame < 16) {
        height = size - (size / 4) * (16 - effect->AnimationFrame);
    } else {
        height = size;
    }
    if (effect->AnimationFrame < 26) {
        rotation.vx = rotation.vy = rotation.vz = 0;
        RotMatrix(&rotation, &matrix);
        matrix.t[0] = effect->Pos.vx;
        matrix.t[1] = effect->Pos.vy;
        matrix.t[2] = effect->Pos.vz;
        scale.vx = size;
        scale.vy = height;
        scale.vz = size;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        desc = (ModelRenderDesc*)0x1F800000;
        desc->model = (s32*)D_801CB840;
        desc->flags = 0;
        desc->uvOffset = 0;
        desc->color = 0x80;
        desc->tpage = 0;
        desc->clut = 0;
        D_801E554C = func_800D29D4(desc, (u32**)g_cDb->unk70, 12, D_801E554C);
    } else {
        context = (DethperRenderContext*)0x1F800000;
        context->Data = (s32*)D_801CB840;
        context->unk08 = 12;
        context->unk28 = 3;
        context->Vertices = g_cDb->unk70;
        context->Result = (s32)D_801E554C;
        context->View = g_BattleWorldView.m;
        context->Scale.vx = context->Scale.vy = context->Scale.vz = size;
        *(QueigBlock*)&context->Offset = *(QueigBlock*)&effect->Pos;
        D_801E554C = (void*)func_801B1898(context, effect->AnimationFrame - 26);
    }
    if (effect->AnimationFrame >= 45) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 26) {
            for (size = 0; size < 10; size++) {
                if ((1 << size) & D_801E5554) {
                    func_800D5774(size);
                }
            }
        }
        frame = effect->AnimationFrame;
        if (frame < 12) {
            effect->unk12 = (u16)effect->unk12 + effect->unk14;
            texture = rand() % 4;
            size = effect->unk12 >> 1;
            diameter = size * 2;
            for (height = 0; height < 4; height++) {
                sprite = &g_BattleEffectSlots[BattleEffectRegister(func_801B1AE0)];
                sprite->Pos.vx = (u16)effect->Pos.vx + rand() % diameter - size;
                sprite->Pos.vy = (u16)effect->Pos.vy - rand() % (size >> 3);
                sprite->Pos.vz = (u16)effect->Pos.vz + rand() % diameter - size;
                sprite->unk12 = ((texture + height) & 3) << 5;
                sprite->unk14 = (rand() % 4) * 0x555 + 0x800;
                velocity = (u16)effect->AnimationFrame * 2 - 0x180;
                sprite->unk16 = sprite->unk12;
                sprite->unk16 += velocity;
                sprite->unk18 = rand() % 12 + ((u16)effect->AnimationFrame + 12);
                sprite->unk12 = (u16)sprite->unk12 + 0x80;
            }
        } else if (frame >= 15 && frame < 20) {
            func_801B1C38(D_801CC2BC);
            gteMIMefunc(D_801CB844, D_801E5558, 0x61, effect->unk16);
            effect->unk16 += effect->unk18;
            if (effect->unk16 > 0x1000) {
                effect->unk16 = 0x1000;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2274(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    s16 radius;
    Lv5DeathData* effect;
    Lv5DeathData* sprite;
    s32 size;
    s32 height;
    s32 texture;
    s16 frame;
    s32 velocity;
    ModelRenderDesc* desc;
    DethperRenderContext* context;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    size = (effect->unk12 << 12) / 1450;
    if (effect->AnimationFrame < 12) {
        height = 0x10;
    } else if (effect->AnimationFrame < 16) {
        height = size - (size / 4) * (16 - effect->AnimationFrame);
    } else {
        height = size;
    }
    if (effect->AnimationFrame < 24) {
        rotation.vx = rotation.vy = rotation.vz = 0;
        RotMatrix(&rotation, &matrix);
        matrix.t[0] = effect->Pos.vx;
        matrix.t[1] = effect->Pos.vy;
        matrix.t[2] = effect->Pos.vz;
        scale.vx = size;
        scale.vy = height;
        scale.vz = size;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        desc = (ModelRenderDesc*)0x1F800000;
        desc->model = (s32*)D_801CB840;
        desc->flags = 0;
        desc->uvOffset = 0;
        desc->color = 0x80;
        desc->tpage = 0;
        desc->clut = 0;
        D_801E554C = func_800D29D4(desc, (u32**)g_cDb->unk70, 12, D_801E554C);
    } else {
        context = (DethperRenderContext*)0x1F800000;
        context->Data = (s32*)D_801CB840;
        context->unk08 = 12;
        context->unk28 = 3;
        context->Vertices = g_cDb->unk70;
        context->Result = (s32)D_801E554C;
        context->View = g_BattleWorldView.m;
        context->Scale.vx = context->Scale.vy = context->Scale.vz = size;
        *(QueigBlock*)&context->Offset = *(QueigBlock*)&effect->Pos;
        D_801E554C = (void*)func_801B1898(context, effect->AnimationFrame - 24);
    }
    if (effect->AnimationFrame >= 43) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 24) {
            size = 0;
            do {
                if ((1 << size) & D_801E5554) {
                    func_800D5774(size);
                }
                size++;
            } while (size < 10);
        }
        if ((frame = effect->AnimationFrame) < 12) {
            effect->unk12 = (u16)effect->unk12 + effect->unk14;
            texture = rand() % 4;
            for (height = 0; height < 3; height++) {
                sprite = &g_BattleEffectSlots[BattleEffectRegister(func_801B1AE0)];
                radius = effect->unk12 >> 1;
                size = radius;
                sprite->Pos.vx = (u16)effect->Pos.vx + rand() % (size * 2) - size;
                sprite->Pos.vy = (u16)effect->Pos.vy - rand() % (radius >> 3);
                sprite->Pos.vz = (u16)effect->Pos.vz + rand() % (size * 2) - size;
                sprite->unk12 = ((texture + height) & 3) << 5;
                sprite->unk14 = (rand() % 4) * 0x555 + 0x400;
                velocity = (u16)effect->AnimationFrame * 2 - 0x180;
                sprite->unk16 = sprite->unk12;
                sprite->unk16 += velocity;
                sprite->unk18 = rand() % 12 + ((u16)effect->AnimationFrame + 12);
                sprite->unk12 = (u16)sprite->unk12 + 0x80;
            }
        } else if (frame >= 15 && frame < 20) {
            func_801B1C38(D_801CC2BC);
            gteMIMefunc(D_801CB844, D_801E5558, 0x61, effect->unk16);
            effect->unk16 += effect->unk18;
            if (effect->unk16 > 0x1000) {
                effect->unk16 = 0x1000;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2818(void) {
    SVECTOR rotation;
    MATRIX matrix;
    s32 unused[4]; // 16 bytes of frame that the function never uses
    SVECTOR corners[4];
    Lv5DeathData* effect;
    POLY_FT4* poly;
    s32 otz;
    s32 otzIndex;
    s32 p;
    s32 flag;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    corners[0].vx = -0xA00;
    corners[0].vz = 0xA00;
    corners[1].vx = 0xA00;
    corners[1].vz = 0xA00;
    corners[3].vx = 0xA00;
    corners[0].vy = 0;
    corners[1].vy = 0;
    corners[2].vx = -0xA00;
    corners[2].vy = 0;
    corners[2].vz = -0xA00;
    corners[3].vy = 0;
    corners[3].vz = -0xA00;
    poly = D_801E554C;
    otz = RotAverage4(&corners[0], &corners[1], &corners[2], &corners[3], (long*)&poly->x0, (long*)&poly->x1,
                      (long*)&poly->x2, (long*)&poly->x3, &p, &flag);
    setlen(poly, 9);
    poly->code = 0x2C;
    poly->tpage = 0x2D;
    poly->clut = 0x7A88;
    *(u16*)&poly->u0 = 0x8000;
    *(u16*)&poly->u1 = 0x8080;
    *(u16*)&poly->u2 = 0xFF00;
    *(u32*)&poly->r0 = 0x2E808080;
    *(u16*)&poly->u3 = 0xFF80;
    otzIndex = otz >> 2;
    addPrim(&g_cDb->unk70[otzIndex], poly);
    poly++;
    D_801E554C = poly;
    effect->StartFrame = -1;
}

void func_801B29E0(void) {
    SVECTOR rotation;
    s32 unused[2]; // 8 bytes of frame that the function never uses
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    s16 animFrame;
    s32 scaleX;
    ModelRenderDesc* desc;
    s32* model;

    rotation.vx = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vy = (u16)effect->u.TargetIndex + effect->unk10;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    animFrame = effect->AnimationFrame;
    if (animFrame < 7) {
        scaleX = effect->unk12 - effect->unk18 * (7 - animFrame);
    } else if (animFrame < 9) {
        scaleX = effect->unk12;
    } else {
        scaleX = effect->unk12 - effect->unk18 * (animFrame - 9);
    }
    scale.vx = scaleX;
    scale.vy = 0x1000;
    scale.vz = effect->unk12;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    model = D_801CD494[(s16)effect->unk14];
    desc = (ModelRenderDesc*)0x1F800000;
    desc->flags = 8;
    desc->color = 0x80;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    desc->clut = 0;
    desc->model = model;
    D_801E554C = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801E554C);
    if (effect->AnimationFrame >= 0x10) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        animFrame = effect->AnimationFrame + 1;
        effect->u.TargetIndex -= 0x40;
        effect->AnimationFrame = animFrame;
    }
}

void func_801B2BBC(void) {
    Lv5DeathData* effect;
    Lv5DeathData* spawn;
    Lv5DeathData* sprite;
    s32 scale;
    s32 index;
    u16 radius;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        scale = (s16)effect->Scale;
        if (scale < 12 && (s16)scale >= 0) {
            if (effect->AnimationFrame >= D_801CD4A4[scale]) {
                spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B29E0)];
                spawn->Scale = 0;
                *(QueigBlock*)&spawn->Pos = *(QueigBlock*)&effect->Pos;
                spawn->u.TargetIndex = 0;
                spawn->unk10 = D_801CD4BC[(s16)effect->Scale];
                spawn->unk12 = (((effect->unk12 * D_801CD4D4[(s16)effect->Scale]) >> 12) << 12) / 2500;
                spawn->unk14 = effect->Scale & 3;
                spawn->unk18 = spawn->unk12 / 7;
                effect->Scale++;
            }
        } else {
            effect->StartFrame = -1;
        }
        index = effect->unk1C;
        if (index < 7 && (s16)index >= 0 && effect->AnimationFrame >= D_801CD4EC[index]) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B2818)];
            spawn->Pos.vx = (u16)effect->Pos.vx + D_801CD4FC[effect->unk1C];
            spawn->Pos.vy = 0;
            spawn->Pos.vz = (u16)effect->Pos.vz + D_801CD50C[effect->unk1C];
            effect->unk1C++;
        }
        if (effect->AnimationFrame == 12) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B1CDC)];
            *(QueigBlock*)&spawn->Pos = *(QueigBlock*)&effect->Pos;
            spawn->unk12 = 0;
            spawn->unk14 = effect->unk12 / 12;
            spawn->unk16 = 0;
            spawn->unk18 = 0x400;
            func_801B1C84((UnsignedVector*)D_801CC2BC, (UnsignedVector*)D_801CC5C4, D_801E5558);
            sprite = &g_BattleEffectSlots[BattleEffectRegister(func_801B1938)];
            *(QueigBlock*)&sprite->Pos = *(QueigBlock*)&effect->Pos;
            sprite->unk12 = spawn->unk14;
            radius = spawn->unk14;
            sprite->unk14 = radius + ((s16)radius >> 1);
        }
        effect->AnimationFrame++;
    }
}

void func_801B2F34(void) {
    Lv5DeathData* effect;
    Lv5DeathData* spawn;
    s32 scale;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        scale = (s16)effect->Scale;
        if ((scale < 8) && ((s16)scale >= 0)) {
            if (effect->AnimationFrame >= D_801CD51C[scale]) {
                spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B29E0)];
                spawn->Scale = 0;
                *(QueigBlock*)&spawn->Pos = *(QueigBlock*)&effect->Pos;
                spawn->u.TargetIndex = 0;
                spawn->unk10 = D_801CD52C[(s16)effect->Scale];
                spawn->unk12 = (((s32)(effect->unk12 * D_801CD53C[(s16)effect->Scale]) >> 0xC) << 0xC) / 2500;
                spawn->unk14 = effect->Scale & 3;
                spawn->unk18 = spawn->unk12 / 7;
                effect->Scale += 1;
            }
        } else {
            effect->StartFrame = -1;
        }
        if (effect->AnimationFrame == 8) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B2274)];
            *(QueigBlock*)&spawn->Pos = *(QueigBlock*)&effect->Pos;
            spawn->unk12 = 0;
            spawn->unk14 = effect->unk12 / 12;
            spawn->unk16 = 0;
            spawn->unk18 = 0x400;
            func_801B1C84((UnsignedVector*)D_801CC2BC, (UnsignedVector*)D_801CC5C4, D_801E5558);
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B318C(void) {
    QueigRenderContext* context;
    Lv5DeathData* effect;
    Lv5DeathData* slots;
    s32 slotIndex;
    s32 targetCount;
    s32 targetIndex;
    s32 i;

    i = 0;
    targetCount = 0;
    for (; i < 10; i++) {
        if ((1 << i) & D_801E5554) {
            targetCount++;
            if (targetCount == 1) {
                targetIndex = i;
            }
        }
    }
    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    slots = g_BattleEffectSlots;
    context = (QueigRenderContext*)0x1F800000;
    context->Model = D_801CB840;
    context->Vertices = D_801CC5C4;
    if (targetCount == 1) {
        slotIndex = BattleEffectRegister(func_801B2F34);
        effect = &slots[slotIndex];
        effect->Scale = 0;
        BattleGetPartPosition(targetIndex, g_BattleModels[targetIndex].boneIndices[0], &effect->Pos);
        effect->Pos.vy = 0;
        effect->unk12 = (u16)g_BattleModels[targetIndex].collisionRadius + 0x200;
        if (effect->unk12 >= 0x76D) {
            effect->unk12 = 0x76C;
        }
        context->unk14 = 0xB;
        context->unk18 = 8;
        BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801E5554), 0x58);
    } else {
        slotIndex = BattleEffectRegister(func_801B2BBC);
        effect = &slots[slotIndex];
        effect->unk1C = 0;
        effect->Scale = 0;
        BattleEntityGetCenter(D_801E5554, &effect->Pos);
        effect->unk12 = 0x800;
        context->unk14 = 0xB;
        context->unk18 = 0x10;
        BattleAkaoCommand(0x21, BattleEntityGetStereoPan(D_801E5554), 0x58, 0x59);
    }
    func_801B0638(context);
    func_801B1C38(D_801CC2BC);
}

void func_801B33B4(s32 targetMask) {
    D_801E5550 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B3430, 0, 0, 0);
    BattleEffectRegister(func_801B318C);
    D_801E5554 = targetMask;
}
