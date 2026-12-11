//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include <psxsdk/inline_c.h>
#include <psxsdk/spadstack.h>
#include "../battle/battle.h"

#ifndef PLATFORM_PSYZ
// gte_ldrgb3 as in the PSY-Q INLINE_C.H (and include/psxsdk/inline_o.h): it also loads RGBC from
// the third colour. include/psxsdk/inline_c.h leaves that load out.
#undef gte_ldrgb3
#define gte_ldrgb3(r0, r1, r2)                                                                                         \
    __asm__ volatile(                                                                                                  \
        "lwc2	$20, 0( %0 );"                                                                                           \
        "lwc2	$21, 0( %1 );"                                                                                           \
        "lwc2	$22, 0( %2 );"                                                                                           \
        "lwc2	$6, 0( %2 )"                                                                                             \
        :                                                                                                              \
        : "r"(r0), "r"(r1), "r"(r2))
#endif

typedef struct {
    /* 0x00 */ u8* Model;
    /* 0x04 */ u_long** OrderingTable;
    /* 0x08 */ s32 OrderingTableLength;
    /* 0x0C */ void* PrimitiveBuffer;
    /* 0x10 */ u32 Flags;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 Depth;
    /* 0x20 */ char pad20[4];
    /* 0x24 */ s32 PrimitiveCount;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ MATRIX World;
    /* 0x4C */ MATRIX Transform;
    /* 0x6C */ VECTOR Scale;
    /* 0x7C */ VECTOR EdgeA;
    /* 0x8C */ VECTOR EdgeB;
    /* 0x9C */ VECTOR Normal;
    /* 0xAC */ SVECTOR Pos;
    /* 0xB4 */ SVECTOR Vertices[3];
    /* 0xCC */ char padCC[8];
    /* 0xD4 */ SVECTOR Center;
} BrizagRenderContext;

typedef struct {
    u16 Vertex[3];
    char pad06[2];
    CVECTOR Color[3];
} BrizagFace;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 Impulse;
    SVECTOR Rotation;
    SVECTOR Velocity;
} BrizagShard;

extern SVECTOR D_801D9608;
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    s16 Height;
    s16 Rotation;
    s16 RotationStep;
    s16 SegmentCount;
    s16 SegmentStep;
    s16 MaxSegments;
    s16 Twist;
    s16 Lifetime;
    s16 FadeStart;
    s16 FadeDuration;
    s16 Radius;
    s16 Width;
    s16 Inset;
    s16 ColorIndex;
} BrizagRingData;

typedef struct {
    SVECTOR Rotation;
    SVECTOR Twist;
    MATRIX World;
    MATRIX Step;
    SVECTOR Vertices[6];
    CVECTOR Colors[4];
    CVECTOR Interpolated[2];
    s32 pad98[2];
    s32 Depth;
    s32 padA4;
    VECTOR Transformed;
} BrizagRingScratch;

extern BrizagRingData D_801C0B70[];

extern u32 D_801C0AF0[];

extern BrizagShard D_801D9610[];
extern s16 D_801C15B4[];
extern s16 D_801C15C0[];
extern s16 D_801C15CC[];
extern s16 D_801C15D8[];
extern s16 D_801C15E4[];
extern s16 D_801C15F0[];
extern CVECTOR D_800F5B70;

u8* func_801B0074(BrizagRenderContext* context, u8* model, u8* data);
u8* func_801B0E48(BrizagRenderContext* context, u8* model, u8* data);
u8* func_801B03C0(BrizagRenderContext* context, u8* model, u8* data, s32 frame);
static void func_801B0BCC(SVECTOR* angles, MATRIX* matrix, VECTOR* scale);
u8* func_801B116C(BrizagRenderContext* context, u8* model, u8* data, s32 frame);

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
    /* 0x12 */ char pad12[2];
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ char pad1C[4];
} Lv5DeathData; // size:0x20

extern u8 D_801BF4CC[];
extern s16 D_801C0DB0[];
extern void* D_801D95FC;
extern char D_801C15FC[];
extern char D_801CD5FC[];
extern Lv5DeathData* D_801D9600;
extern Lv5DeathData g_BattleEffectSlots[];
extern u_long D_801B32C8[];
extern s32 D_801D9604;
void func_801B303C(void);

void func_801B324C(s32 targetMask);
void* func_801B15A8(BrizagRenderContext* context, s32 frame);

static void func_801B0000(void) {
    D_801D95FC = g_dbIndex == 0 ? D_801C15FC : D_801CD5FC;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801D9600 = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B324C(targetMask); }

u8* func_801B0074(BrizagRenderContext* context, u8* model, u8* data) {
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
    BrizagFace* face;

    face = (BrizagFace*)(data + 4);
    shardIndex = context->PrimitiveCount;
    count = *(s32*)data;
    impulseBias = context->unk18;
    divisor = 0x49DA40 / context->unk14;
    for (i = 0; i < count; i++) {
        vertex = (SVECTOR*)(model + face->Vertex[0]);
        x = vertex->vx;
        y = vertex->vy;
        z = vertex->vz;
        vertex = (SVECTOR*)(model + face->Vertex[1]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        vertex = (SVECTOR*)(model + face->Vertex[2]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        x /= 3;
        y /= 3;
        z /= 3;
        D_801D9610[shardIndex].y = y;
        y += 2200;
        y = y * y / divisor;
        D_801D9610[shardIndex].x = x;
        D_801D9610[shardIndex].z = z;
        D_801D9610[shardIndex].Impulse = y;
        D_801D9610[shardIndex].Rotation.vx = D_801D9610[shardIndex].Rotation.vy = D_801D9610[shardIndex].Rotation.vz =
            D_801D9610[shardIndex].Rotation.pad = 0;
        random = rand();
        if (random & 0x800) {
            D_801D9610[shardIndex].Velocity.vx = (random & 7) * 12;
        } else {
            D_801D9610[shardIndex].Velocity.vx = -((random & 7) * 12);
        }
        D_801D9610[shardIndex].Velocity.vy = 0;
        if (random & 0x204080) {
            D_801D9610[shardIndex].Velocity.vz = ((random >> 3) & 7) * 12;
        } else {
            D_801D9610[shardIndex].Velocity.vz = -(((random >> 3) & 7) * 12);
        }
        D_801D9610[shardIndex].Velocity.pad = -((y + impulseBias) * ((random & 3) + 2));
        shardIndex++;
        face++;
    }
    context->PrimitiveCount = shardIndex;
    return (u8*)face;
}

static u8* func_801B0368(BrizagRenderContext* context) {
    u8* model;
    u8* data;
    s32 offset;
    u8* result;

    model = context->Model;
    offset = *(s32*)model;
    model += 4;
    data = model + offset;
    context->PrimitiveCount = 0;
    SetSpadStack(0x1F8003FC);
    result = func_801B0074(context, model, data + 8);
    ResetSpadStack();
    return result;
}

u8* func_801B03C0(BrizagRenderContext* context, u8* model, u8* data, s32 frame) {
    BrizagFace* face;
    POLY_G3* prim;
    s32 count;
    s32 i;
    s32 index;
    s32 shift;
    s32 scale;
    s32 delay;
    s32 fade;

    count = *(s32*)data;
    face = (BrizagFace*)(data + 4);
    index = context->PrimitiveCount;
    prim = context->PrimitiveBuffer;
    shift = 14 - context->OrderingTableLength;
    scale = context->Scale.vx;
    delay = context->unk28;
    for (i = 0; i < count; i++, index++, face++) {
        if (D_801D9610[index].Rotation.pad < delay + 7) {
            context->Center = *(SVECTOR*)&D_801D9610[index];
            context->Vertices[0] = *(SVECTOR*)(model + face->Vertex[0]);
            context->Vertices[0].vx -= context->Center.vx;
            context->Vertices[0].vy -= context->Center.vy;
            context->Vertices[0].vz -= context->Center.vz;
            context->Vertices[1] = *(SVECTOR*)(model + face->Vertex[1]);
            context->Vertices[1].vx -= context->Center.vx;
            context->Vertices[1].vy -= context->Center.vy;
            context->Vertices[1].vz -= context->Center.vz;
            context->Vertices[2] = *(SVECTOR*)(model + face->Vertex[2]);
            context->Vertices[2].vx -= context->Center.vx;
            context->Vertices[2].vy -= context->Center.vy;
            context->Vertices[2].vz -= context->Center.vz;
            context->Transform.t[0] = ((context->Center.vx * scale) >> 12) + context->Pos.vx;
            context->Transform.t[1] = ((context->Center.vy * scale) >> 12) + context->Pos.vy;
            context->Transform.t[2] = ((context->Center.vz * scale) >> 12) + context->Pos.vz;
            if (D_801D9610[index].Impulse < frame) {
                context->Transform.t[1] += D_801D9610[index].Velocity.vy;
                if (D_80062D98 == 0) {
                    D_801D9610[index].Rotation.vx += D_801D9610[index].Velocity.vx;
                    D_801D9610[index].Rotation.vz += D_801D9610[index].Velocity.vz;
                    D_801D9610[index].Velocity.vy += D_801D9610[index].Velocity.pad;
                    D_801D9610[index].Rotation.pad++;
                }
            }
            func_801B0BCC(&D_801D9610[index].Rotation, &context->Transform, &context->Scale);
            gte_SetRotMatrix(&context->World);
            gte_ldclmv(&context->Transform.m[0][0]);
            gte_rtir();
            gte_stclmv(&context->Transform.m[0][0]);
            gte_ldclmv(&context->Transform.m[0][1]);
            gte_rtir();
            gte_stclmv(&context->Transform.m[0][1]);
            gte_ldclmv(&context->Transform.m[0][2]);
            gte_rtir();
            gte_stclmv(&context->Transform.m[0][2]);
            gte_SetTransMatrix(&context->World);
            gte_ldlv0(context->Transform.t);
            gte_rtv0tr();
            gte_stlvl(context->Transform.t);
            gte_SetRotMatrix(&context->Transform);
            gte_SetTransMatrix(&context->Transform);
            gte_ldv3(&context->Vertices[0], &context->Vertices[1], &context->Vertices[2]);
            gte_rtpt();
            setPolyG3(prim);
            if (D_801D9610[index].Rotation.pad <= delay) {
                fade = 0;
            } else {
                fade = (D_801D9610[index].Rotation.pad - delay) * 585;
            }
            gte_nclip();
            gte_stopz(&context->unk14);
            if (context->unk14 > 0) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_avsz3();
                gte_stotz(&context->Depth);
                gte_ldrgb3(&face->Color[0], &face->Color[1], &face->Color[2]);
                gte_lddp(fade);
                gte_dpct();
                gte_strgb3(&prim->r0, &prim->r1, &prim->r2);
                setcode(prim, 0x32);
                addPrim(OT_ENTRY(context->OrderingTable, context->Depth >> shift), prim);
                prim++;
            }
        }
    }
    context->PrimitiveCount = index;
    context->PrimitiveBuffer = prim;
    return (u8*)face;
}

s32 func_801B0A8C(s32 angle) {
    s32 value;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            value = D_801C0DB0[angle];
        } else {
            value = D_801C0DB0[0x800 - angle];
        }
    } else {
        if (angle < 0xC00) {
            value = -D_801C0DB0[angle - 0x800];
        } else {
            value = -D_801C0DB0[0x1000 - angle];
        }
    }
    return value;
}

s32 func_801B0B30(s32 angle) {
    s32 value;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            value = D_801C0DB0[0x400 - angle];
        } else {
            value = -D_801C0DB0[angle - 0x400];
        }
    } else {
        if (angle < 0xC00) {
            value = -D_801C0DB0[0xC00 - angle];
        } else {
            value = D_801C0DB0[angle - 0xC00];
        }
    }
    return value;
}

static void func_801B0BCC(SVECTOR* angles, MATRIX* matrix, VECTOR* scale) {
    s32 cosX, cosY, cosZ;
    s32 sinX, sinY, sinZ;
    s32 xx, yx, zx, xy, yy, zy, xz, yz, zz;

    cosX = func_801B0B30(angles->vx);
    cosY = func_801B0B30(angles->vy);
    cosZ = func_801B0B30(angles->vz);
    sinX = func_801B0A8C(angles->vx);
    sinY = func_801B0A8C(angles->vy);
    sinZ = func_801B0A8C(angles->vz);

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

static void* func_801B0DD0(BrizagRenderContext* context, s32 frame) {
    u8* model;
    u8* data;
    s32 offset;
    u32 flags;

    model = context->Model;
    offset = *(s32*)model;
    model += 4;
    data = model + offset;
    flags = *(u32*)data;
    context->PrimitiveCount = 0;
    context->Flags = flags & 0xFFFF0000;
    SetSpadStack(0x1F8003FC);
    func_801B03C0(context, model, data + 8, frame);
    ResetSpadStack();
    return context->PrimitiveBuffer;
}

u8* func_801B0E48(BrizagRenderContext* context, u8* model, u8* data) {
    BrizagFace* face;
    SVECTOR* vertex0;
    SVECTOR* vertex1;
    SVECTOR* vertex2;
    s32 faceCount;
    s32 count;
    s32 i;
    s32 speed;

    face = (BrizagFace*)(data + 4);
    faceCount = *(s32*)data;
    count = context->PrimitiveCount;
    for (i = 0; i < faceCount; i++) {
        vertex1 = (SVECTOR*)(model + face->Vertex[1]);
        vertex2 = (SVECTOR*)(model + face->Vertex[2]);
        vertex0 = (SVECTOR*)(model + face->Vertex[0]);
        context->EdgeA.vx = vertex1->vx - vertex2->vx;
        context->EdgeA.vy = vertex1->vy - vertex2->vy;
        context->EdgeA.vz = vertex1->vz - vertex2->vz;
        context->EdgeB.vx = vertex0->vx - vertex1->vx;
        context->EdgeB.vy = vertex0->vy - vertex1->vy;
        context->EdgeB.vz = vertex0->vz - vertex1->vz;
        OuterProduct12(&context->EdgeA, &context->EdgeB, &context->Normal);
        VectorNormal(&context->Normal, &context->Normal);
        D_801D9610[count].x = D_801D9610[count].y = D_801D9610[count].z = 0;
        if (i < 0x80) {
            context->Normal.vx = -context->Normal.vx;
            context->Normal.vy = -context->Normal.vy;
            context->Normal.vz = -context->Normal.vz;
        }
        speed = (rand() % 120) + 0x118;
        D_801D9610[count].Rotation.vx = (s16)((speed * context->Normal.vx) >> 12);
        D_801D9610[count].Rotation.vy = (s16)((speed * context->Normal.vy) >> 12);
        D_801D9610[count].Rotation.vz = (s16)((speed * context->Normal.vz) >> 12);
        speed = (rand() % 12) + 9;
        D_801D9610[count].Velocity.vx = (s16)((speed * context->Normal.vx) >> 12);
        D_801D9610[count].Velocity.vy = (s16)((speed * context->Normal.vy) >> 12);
        D_801D9610[count].Velocity.vz = (s16)((speed * context->Normal.vz) >> 12);
        count += 1;
        face++;
    }
    context->PrimitiveCount = count;
    return (u8*)face;
}

static u8* func_801B1114(BrizagRenderContext* context) {
    u8* model;
    u8* data;
    s32 offset;
    u8* result;

    model = context->Model;
    offset = *(s32*)model;
    model += 4;
    data = model + offset;
    context->PrimitiveCount = 0;
    SetSpadStack(0x1F8003FC);
    result = func_801B0E48(context, model, data + 8);
    ResetSpadStack();
    return result;
}

u8* func_801B116C(BrizagRenderContext* context, u8* model, u8* data, s32 frame) {
    BrizagFace* face;
    POLY_G3* prim;
    s32 shift;
    s32 count;
    s32 index;
    s32 fade;
    s32 i;
    s32 x;
    s32 y;
    s32 z;

    shift = 14 - context->OrderingTableLength;
    index = context->PrimitiveCount;
    count = *(s32*)data;
    if (frame < 7) {
        fade = 0;
    } else {
        fade = (frame - 6) << 9;
    }
    face = (BrizagFace*)(data + 4);
    prim = context->PrimitiveBuffer;
    for (i = 0; i < count;) {
        context->Vertices[0] = *(SVECTOR*)(model + face->Vertex[0]);
        context->Vertices[1] = *(SVECTOR*)(model + face->Vertex[1]);
        context->Vertices[2] = *(SVECTOR*)(model + face->Vertex[2]);
        x = D_801D9610[index].x;
        y = D_801D9610[index].y;
        z = D_801D9610[index].z;
        if (D_80062D98 == 0) {
            D_801D9610[index].x += D_801D9610[index].Rotation.vx;
            D_801D9610[index].y += D_801D9610[index].Rotation.vy;
            D_801D9610[index].z += D_801D9610[index].Rotation.vz;
            D_801D9610[index].Rotation.vx -= D_801D9610[index].Velocity.vx;
            D_801D9610[index].Rotation.vy -= D_801D9610[index].Velocity.vy;
            D_801D9610[index].Rotation.vz -= D_801D9610[index].Velocity.vz;
        }
        context->Vertices[0].vx += x;
        context->Vertices[0].vy += y;
        context->Vertices[0].vz += z;
        context->Vertices[1].vx += x;
        context->Vertices[1].vy += y;
        context->Vertices[1].vz += z;
        context->Vertices[2].vx += x;
        context->Vertices[2].vy += y;
        context->Vertices[2].vz += z;
        gte_ldv3(&context->Vertices[0], &context->Vertices[1], &context->Vertices[2]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&context->unk14);
        i++;
        if (context->unk14 > 0) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_avsz3();
            gte_stotz(&context->Depth);
            gte_ldrgb3(&face->Color[0], &face->Color[1], &face->Color[2]);
            gte_lddp(fade);
            gte_dpct();
            gte_strgb3(&prim->r0, &prim->r1, &prim->r2);
            setPolyG3(prim);
            setSemiTrans(prim, 1);
            addPrim(OT_ENTRY(context->OrderingTable, context->Depth >> shift), prim);
            prim++;
        }
        index++;
        face++;
    }
    context->PrimitiveCount = index;
    context->PrimitiveBuffer = prim;
    return (u8*)face;
}

void* func_801B15A8(BrizagRenderContext* context, s32 frame) {
    u8* data;
    u8* model;
    MATRIX* transform;
    s32 offset;
    u32 flags;

    transform = &context->Transform;
    offset = *(s32*)context->Model;
    model = context->Model + 4;
    data = model + offset;
    flags = *(u32*)data;
    context->Transform.m[0][0] = context->Transform.m[1][1] = context->Transform.m[2][2] = (s16)context->Scale.vx;
    context->PrimitiveCount = 0;
    context->Transform.m[0][1] = context->Transform.m[0][2] = context->Transform.m[1][0] = context->Transform.m[1][2] =
        context->Transform.m[2][0] = context->Transform.m[2][1] = 0;
    context->Transform.t[0] = context->Pos.vx;
    context->Transform.t[1] = context->Pos.vy;
    context->Transform.t[2] = context->Pos.vz;
    context->Flags = flags & 0xFFFF0000;
    CompMatrix(&context->World, transform, transform);
    SetRotMatrix(transform);
    SetTransMatrix(transform);
    SetSpadStack(0x1F8003FC);
    data += 8;
    func_801B116C(context, model, data, frame);
    ResetSpadStack();
    return context->PrimitiveBuffer;
}

void func_801B16B0(void) {
    SVECTOR angles;
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    ModelRenderDesc* desc;
    BrizagRenderContext* context;
    s16 fade;
    s32 i;
    s32 mask;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetFarColor(0, 0, 0);
    if (effect->AnimationFrame < 11) {
        angles.vx = 0;
        angles.vy = 0;
        angles.vz = 0;
        RotMatrix(&angles, &matrix);
        matrix.t[0] = effect->Pos.vx;
        matrix.t[1] = effect->Pos.vy;
        matrix.t[2] = effect->Pos.vz;
        scale.vx = scale.vy = scale.vz = effect->unk10;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        if (effect->AnimationFrame < 8) {
            fade = 0x1000 - effect->AnimationFrame * 0x200;
            if (fade < 0) {
                fade = 0;
            }
        } else {
            fade = 0;
        }
        desc = (ModelRenderDesc*)0x1F800000;
        desc->color = fade;
        desc->model = (s32*)D_801BF4CC;
        desc->flags = MODEL_SEMI_TRANS | MODEL_DEPTH_CUE;
        desc->uvOffset = 0;
        desc->tpage = 0x20;
        desc->clut = 0;
        D_801D95FC = func_800D29D4(desc, g_cDb->unk70, 12, D_801D95FC);
    } else {
        context = (BrizagRenderContext*)0x1F800000;
        context->Model = D_801BF4CC;
        context->OrderingTableLength = 12;
        context->unk28 = 3;
        context->OrderingTable = g_cDb->unk70;
        context->PrimitiveBuffer = D_801D95FC;
        context->World = g_BattleWorldView.m;
        context->Scale.vx = context->Scale.vy = context->Scale.vz = effect->unk10;
        context->Pos = effect->Pos;
        D_801D95FC = func_801B0DD0(context, effect->AnimationFrame - 5);
    }
    fade = 0x800;
    if (effect->AnimationFrame >= 23) {
        fade = 0x800 - (effect->AnimationFrame - 23) * 0xCC;
        if (fade < 0) {
            fade = 0;
        }
    }
    if (effect->AnimationFrame >= 33) {
        fade = 0;
        effect->StartFrame = -1;
    }
    D_800F5B74 = fade;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 15) {
            for (i = 0, mask = 1; i < 10; i++) {
                if (D_801D9604 & (mask << i)) {
                    func_800D5774(i);
                }
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B19FC(void) {
    SVECTOR angles;
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    ModelRenderDesc* desc;
    BrizagRenderContext* context;
    s16 fade;
    s32 i;
    s32 mask;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetFarColor(0, 0, 0);
    if (effect->AnimationFrame < 2) {
        angles.vx = 0;
        angles.vy = 0;
        angles.vz = 0;
        RotMatrix(&angles, &matrix);
        matrix.t[0] = effect->Pos.vx;
        matrix.t[1] = effect->Pos.vy;
        matrix.t[2] = effect->Pos.vz;
        scale.vx = scale.vy = scale.vz = effect->unk10;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        if (effect->AnimationFrame < 2) {
            fade = 0x1000 - effect->AnimationFrame * 0x800;
            if (fade < 0) {
                fade = 0;
            }
        } else {
            fade = 0;
        }
        desc = (ModelRenderDesc*)0x1F800000;
        desc->color = fade;
        desc->model = (s32*)D_801BF4CC;
        desc->flags = MODEL_SEMI_TRANS | MODEL_DEPTH_CUE;
        desc->uvOffset = 0;
        desc->tpage = 0x20;
        desc->clut = 0;
        D_801D95FC = func_800D29D4(desc, g_cDb->unk70, 12, D_801D95FC);
    } else {
        context = (BrizagRenderContext*)0x1F800000;
        context->Model = D_801BF4CC;
        context->OrderingTableLength = 12;
        context->OrderingTable = g_cDb->unk70;
        context->PrimitiveBuffer = D_801D95FC;
        context->World = g_BattleWorldView.m;
        context->Scale.vx = context->Scale.vy = context->Scale.vz = effect->unk10;
        context->Pos = effect->Pos;
        D_801D95FC = func_801B15A8(context, effect->AnimationFrame - 2);
    }
    fade = 0x800;
    if (effect->AnimationFrame >= 23) {
        fade = 0x800 - (effect->AnimationFrame - 23) * 0xCC;
        if (fade < 0) {
            fade = 0;
        }
    }
    if (effect->AnimationFrame >= 34) {
        fade = 0;
        effect->StartFrame = -1;
    }
    D_800F5B74 = fade;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 8) {
            for (i = 0, mask = 1; i < 10; i++) {
                if (D_801D9604 & (mask << i)) {
                    func_800D5774(i);
                }
            }
        }
        effect->AnimationFrame++;
    }
}

extern s32 D_801BF388;

void func_801B1D3C(void) {
    SVECTOR rotation;
    s32 unusedA[2]; // 8 bytes of frame that the function never uses
    SVECTOR offset;
    MATRIX matrix;
    s32 unusedB[8]; // 32 bytes of frame that the function never uses
    VECTOR scale;
    Lv5DeathData* effect;
    u16 targetIndex;
    s16 unk14Value;
    s16 newUnk14;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = effect->Scale;
    targetIndex = (u16)effect->u.TargetIndex;
    rotation.vz = 0;
    rotation.vy = targetIndex;
    RotMatrixYXZ(&rotation, &matrix);
    offset.vx = 0;
    unk14Value = effect->unk14;
    offset.vz = 0;
    offset.vy = -unk14Value;
    ApplyMatrix(&matrix, &offset, (VECTOR*)&matrix.t[0]);
    matrix.t[0] += effect->Pos.vx;
    matrix.t[1] += effect->Pos.vy;
    matrix.t[2] += effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->unk10;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    *(s32**)0x1F800000 = &D_801BF388;
    *(s32*)0x1F800004 = 8;
    *(s16*)0x1F80000A = 0x80;
    *(s16*)0x1F800008 = 0;
    *(s16*)0x1F80000C = 0x20;
    *(s16*)0x1F80000E = 0;
    D_801D95FC = func_800D29D4((ModelRenderDesc*)0x1F800000, (u_long**)g_cDb->unk70, 0xC, D_801D95FC);
    if (effect->AnimationFrame >= effect->unk18) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        newUnk14 = effect->unk14 - effect->unk16;
        effect->unk14 = newUnk14;
        if (newUnk14 < 0) {
            effect->unk14 = 0;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1F08(void) {
    SVECTOR rotation;
    s32 unused0[2]; // 8 bytes of frame that the function never uses
    SVECTOR offset;
    MATRIX matrix;
    s32 unused1[8]; // 32 bytes of frame that the function never uses
    VECTOR scale;
    ModelRenderDesc* desc;
    Lv5DeathData* effect;
    s16 color;
    s16 newUnk14;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = effect->Scale;
    rotation.vy = effect->u.TargetIndex;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    offset.vx = 0;
    offset.vy = -effect->unk14;
    offset.vz = 0;
    ApplyMatrix(&matrix, (SVECTOR*)&offset, (VECTOR*)&matrix.t[0]);
    matrix.t[0] += effect->Pos.vx;
    matrix.t[1] += effect->Pos.vy;
    matrix.t[2] += effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->unk10;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801BF388;
    desc->flags = MODEL_SEMI_TRANS;
    desc->uvOffset = 0;
    color = 0x80;
    desc->color = color;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= effect->unk18) {
        desc->color = color - ((effect->AnimationFrame - effect->unk18) * 0x15);
    }
    D_801D95FC = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801D95FC);
    if (effect->AnimationFrame >= effect->unk18 + 6) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        newUnk14 = effect->unk14 - effect->unk16;
        effect->unk14 = newUnk14;
        if (newUnk14 < 0) {
            effect->unk14 = 0;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B210C(void) {
    Lv5DeathData* effect;
    Lv5DeathData* child;
    s32 stage;
    s32 scale;
    s32 particleScale;
    s16 duration;
    s16 height;
    u16 randomHeight;
    s32 i;
    void (*callback)(void);

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        stage = effect->unk1A;
        if (effect->AnimationFrame == D_801C15CC[stage] && stage < 6) {
            scale = effect->unk10;
            if (scale > 1000) {
                scale = 1000;
            }
            particleScale = (scale << 12) / 1250;
            for (i = 0; i < 6; i++) {
                if (stage < 3) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1F08)];
                    randomHeight = rand() % 2000 + 4000;
                    child->unk14 = randomHeight;
                    duration = D_801C15D8[stage] + (randomHeight & 3);
                    child->unk18 = duration;
                    child->unk16 = (s16)child->unk14 / duration;
                } else {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1D3C)];
                    height = rand() % 2000 + 4000;
                    child->unk14 = height;
                    child->unk16 = height / (D_801C15D8[stage] + (height & 3));
                    child->unk18 = 24 - D_801C15CC[stage];
                }
                child->Pos = effect->Pos;
                child->Scale = D_801C15B4[i] + D_801C15E4[stage];
                child->u.TargetIndex = D_801C15C0[i] + D_801C15F0[stage];
                child->unk10 = particleScale;
            }
            effect->unk1A = ++stage;
        }
        if (effect->AnimationFrame == 24) {
            func_800D5138(1);
        } else if (effect->AnimationFrame == 26) {
            BattleFixedPointRampReconfigure(4);
            callback = func_801B16B0;
            if (effect->unk18 != 0) {
                callback = func_801B19FC;
            }
            child = &g_BattleEffectSlots[BattleEffectRegister(callback)];
            child->Pos = effect->Pos;
            child->unk10 = (effect->unk10 << 12) / 1000;
            effect->StartFrame = -1;
        }
        if (effect->unk18 == 0) {
            if (effect->AnimationFrame < 10) {
                D_800F5B70.b = 0;
                D_800F5B70.g = 0;
                D_800F5B70.r = 0;
                D_800F5B74 = effect->AnimationFrame * 204;
            } else {
                D_800F5B74 = 0x800;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B254C(void) {
    BrizagRingScratch* scratch = (BrizagRingScratch*)0x1F800000;
    BrizagRingData* effect;
    POLY_G4* primitive;
    POLY_G4* next;
    s32 fade;
    s32 count;
    s32 half;
    s32 i;
    s16 segments;
    s16 maxSegments;

    primitive = D_801D95FC;
    scratch->Rotation.vx = 0;
    effect = (BrizagRingData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    scratch->Rotation.vy = effect->Rotation;
    scratch->Rotation.vz = 0;
    RotMatrix(&scratch->Rotation, &scratch->World);
    scratch->World.t[0] = D_801D9608.vx;
    scratch->World.t[1] = effect->Height;
    scratch->World.t[2] = D_801D9608.vz;
    CompMatrix(&g_BattleWorldView.m, &scratch->World, &scratch->World);
    scratch->Twist.vx = 0;
    scratch->Twist.vy = effect->Twist;
    scratch->Twist.vz = 0;
    RotMatrix(&scratch->Twist, &scratch->Step);
    scratch->Vertices[1].vx = effect->Radius;
    scratch->Vertices[1].vy = 0;
    scratch->Vertices[1].vz = 0;
    scratch->Vertices[3].vx = effect->Radius - effect->Inset - effect->Inset;
    scratch->Vertices[3].vy = -effect->Width;
    scratch->Vertices[3].vz = 0;
    scratch->Vertices[5].vx = effect->Radius - effect->Inset;
    scratch->Vertices[5].vy = effect->Width;
    scratch->Vertices[5].vz = 0;
    *(u32*)&scratch->Colors[0] = D_801C0AF0[effect->ColorIndex];
    *(u32*)&scratch->Colors[1] = (D_801C0AF0 + 1)[effect->ColorIndex];
    *(u32*)&scratch->Colors[2] = (D_801C0AF0 + 2)[effect->ColorIndex];
    *(u32*)&scratch->Colors[3] = (D_801C0AF0 + 3)[effect->ColorIndex];
    if (effect->AnimationFrame >= effect->FadeStart) {
        fade = (0x1000 / effect->FadeDuration) * (effect->AnimationFrame - effect->FadeStart);
        SetFarColor(0, 0, 0);
        DpqColor3(&scratch->Colors[0], &scratch->Colors[1], &scratch->Colors[2], fade, &scratch->Colors[0],
                  &scratch->Colors[1], &scratch->Colors[2]);
        DpqColor(&scratch->Colors[3], fade, &scratch->Colors[3]);
    } else if (effect->AnimationFrame < 6) {
        fade = 0x1000 - effect->AnimationFrame * 0x2AA;
        SetFarColor(0, 0, 0);
        DpqColor3(&scratch->Colors[0], &scratch->Colors[1], &scratch->Colors[2], fade, &scratch->Colors[0],
                  &scratch->Colors[1], &scratch->Colors[2]);
        DpqColor(&scratch->Colors[3], fade, &scratch->Colors[3]);
    }
    scratch->Interpolated[0] = scratch->Colors[0];
    scratch->Interpolated[1] = scratch->Colors[2];
    count = effect->SegmentCount;
    half = count / 2;
    gte_SetTransMatrix(&scratch->World);
    for (i = 0; i < count; i++) {
        next = primitive + 1;
        scratch->Vertices[0] = scratch->Vertices[1];
        gte_SetRotMatrix(&scratch->Step);
        gte_ldv0(&scratch->Vertices[0]);
        gte_rtv0();
        scratch->Vertices[2] = scratch->Vertices[3];
        gte_stlvnl(&scratch->Transformed);
        gte_ldv0(&scratch->Vertices[2]);
        gte_rtv0();
        scratch->Vertices[1].vx = scratch->Transformed.vx;
        scratch->Vertices[1].vy = scratch->Transformed.vy;
        scratch->Vertices[1].vz = scratch->Transformed.vz;
        scratch->Vertices[4] = scratch->Vertices[5];
        gte_stlvnl(&scratch->Transformed);
        gte_ldv0(&scratch->Vertices[4]);
        gte_rtv0();
        scratch->Vertices[3].vx = scratch->Transformed.vx;
        scratch->Vertices[3].vy = scratch->Transformed.vy;
        scratch->Vertices[3].vz = scratch->Transformed.vz;
        gte_stlvnl(&scratch->Transformed);
        scratch->Vertices[5].vx = scratch->Transformed.vx;
        scratch->Vertices[5].vy = scratch->Transformed.vy;
        scratch->Vertices[5].vz = scratch->Transformed.vz;
        gte_SetRotMatrix(&scratch->World);
        gte_ldv3(&scratch->Vertices[0], &scratch->Vertices[1], &scratch->Vertices[5]);
        gte_rtpt();
        if (i < half) {
            fade = ((i + 1) << 12) / half;
        } else {
            fade = ((count - i) << 12) / half;
        }
        gte_stsxy3(&next->x0, &next->x1, &next->x3);
        gte_ldv3(&scratch->Vertices[2], &scratch->Vertices[3], &scratch->Vertices[4]);
        gte_rtpt();
        *(s32*)&primitive->x2 = *(s32*)&next->x0;
        *(s32*)&primitive->x3 = *(s32*)&next->x1;
        setPolyG4(primitive);
        setPolyG4(next);
        gte_stsxy3(&primitive->x0, &primitive->x1, &next->x2);
        gte_avsz3();
        gte_stotz(&scratch->Depth);
        gte_SetFarColor(scratch->Colors[1].r, scratch->Colors[1].g, scratch->Colors[1].b);
        gte_ldrgb(&scratch->Colors[0]);
        gte_lddp(fade);
        gte_dpcs();
        *(u32*)&primitive->r0 = *(u32*)&scratch->Interpolated[0] | 0x3A000000;
        *(u32*)&primitive->r2 = *(u32*)&scratch->Interpolated[1];
        *(u32*)&next->r0 = *(u32*)&scratch->Interpolated[1] | 0x3A000000;
        *(u32*)&next->r2 = *(u32*)&scratch->Interpolated[0];
        gte_strgb(&scratch->Interpolated[0]);
        gte_SetFarColor(scratch->Colors[3].r, scratch->Colors[3].g, scratch->Colors[3].b);
        gte_ldrgb(&scratch->Colors[2]);
        gte_dpcs();
        *(u32*)&primitive->r1 = *(u32*)&scratch->Interpolated[0];
        *(u32*)&next->r3 = *(u32*)&scratch->Interpolated[0];
        gte_strgb(&scratch->Interpolated[1]);
        *(u32*)&primitive->r3 = *(u32*)&scratch->Interpolated[1];
        *(u32*)&next->r1 = *(u32*)&scratch->Interpolated[1];
        addPrim(&g_cDb->unk70[scratch->Depth >> 2], primitive);
        addPrim(&g_cDb->unk70[scratch->Depth >> 2], next);
        primitive += 2;
    }
    D_801D95FC = primitive;
    if (effect->AnimationFrame >= effect->Lifetime) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->SegmentCount >= effect->MaxSegments) {
            effect->Rotation += effect->RotationStep;
        }
        effect->SegmentCount += effect->SegmentStep;
        segments = effect->SegmentCount;
        // This clamp expression preserves the original register allocation.
        // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
        segments = segments < 2 ? 2 : ((maxSegments = effect->MaxSegments) < segments ? maxSegments : segments);
        effect->SegmentCount = segments;
        effect->AnimationFrame++;
    }
}

void func_801B2DF0(void) {
    Lv5DeathData* effect;
    Lv5DeathData* spawn;
    BrizagRingData* ring;
    s32 i;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame < 4) {
            for (i = 0; i < 18; i++) {
                if (effect->AnimationFrame == D_801C0B70[i].StartFrame) {
                    ring = (BrizagRingData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B254C)];
                    // Copy each pair of ring parameters as one word.
                    *(s32*)&ring->Height = *(s32*)&D_801C0B70[i].Height;
                    *(s32*)&ring->RotationStep = *(s32*)&D_801C0B70[i].RotationStep;
                    *(s32*)&ring->SegmentStep = *(s32*)&D_801C0B70[i].SegmentStep;
                    *(s32*)&ring->Twist = *(s32*)&D_801C0B70[i].Twist;
                    *(s32*)&ring->FadeStart = *(s32*)&D_801C0B70[i].FadeStart;
                    *(s32*)&ring->Radius = *(s32*)&D_801C0B70[i].Radius;
                    *(s32*)&ring->Inset = *(s32*)&D_801C0B70[i].Inset;
                }
            }
        }

        if (effect->AnimationFrame == 0x14) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B210C)];
            spawn->Pos = effect->Pos;
            spawn->unk10 = (s16)(u16)effect->unk10;
            spawn->unk18 = 1;
            spawn->unk1A = 0;
            BattleAkaoCommand(0x28, BattleEntityGetStereoPan(D_801D9604), 0x79);
        }
        if (effect->AnimationFrame < 0xA) {
            D_800F5B70.b = 0;
            D_800F5B70.g = 0;
            D_800F5B70.r = 0;
            D_800F5B74 = effect->AnimationFrame * 0xCC;
        } else {
            D_800F5B74 = 0x800;
        }
        if (effect->AnimationFrame >= 0x32) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B303C(void) {
    BrizagRenderContext* context;
    Lv5DeathData* slot;
    Lv5DeathData* slots;
    s16 collisionRadius;
    s32 targetCount;
    s32 targetIndex;
    s32 i;

    i = 0;
    targetCount = 0;
    do {
        if ((1 << i) & D_801D9604) {
            targetCount++;
            if (targetCount == 1) {
                targetIndex = i;
            }
        }
        i++;
    } while (i < 10);
    slots = g_BattleEffectSlots;
    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    context = (BrizagRenderContext*)0x1F800000;
    context->Model = D_801BF4CC;
    context->unk14 = 10;
    context->unk18 = 12;
    if (targetCount == 1) {
        slot = &slots[BattleEffectRegister(func_801B210C)];
        BattleGetPartPosition(targetIndex, g_BattleModels[targetIndex].boneIndices[0], &slot->Pos);
        collisionRadius = g_BattleModels[targetIndex].collisionRadius + 0x100;
        slot->unk10 = collisionRadius;
        if (collisionRadius >= 0x66D) {
            slot->unk10 = 0x66C;
        }
        slot->unk1A = 0;
        slot->unk18 = 0;
        func_801B0368(context);
        BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801D9604), 0x79);
    } else {
        slot = &slots[BattleEffectRegister(func_801B2DF0)];
        BattleEntityGetCenter(D_801D9604, &slot->Pos);
        slot->Pos.vy = -0x500;
        slot->unk10 = 0x700;
        D_801D9608 = slot->Pos;
        func_801B1114(context);
        BattleAkaoCommand(0x29, BattleEntityGetStereoPan(D_801D9604), 0xA3);
    }
}

void func_801B324C(s32 targetMask) {
    D_801D9600 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B32C8, 0, 0, 0);
    BattleEffectRegister(func_801B303C);
    D_801D9604 = targetMask;
}
