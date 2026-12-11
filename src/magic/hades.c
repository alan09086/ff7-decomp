//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include "choco0.h"
#include <libc.h>

#include <psxsdk/spadstack.h>
#include <psxsdk/inline_c.h>
extern s16 D_801F7B78[2];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ union {
        SVECTOR velocity; // dust, smoke
        struct {
            /* 0x0C */ s16 unk0C;
            /* 0x0E */ s16 Angle;
            /* 0x10 */ s16 unk10;
            /* 0x12 */ s16 AngleStep;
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
} Choco0Data;
typedef struct {
    SVECTOR Reference;
    SVECTOR Position;
} HadesPathPoint;
typedef struct {
    s16 Frame;
    s16 FrameLimit;
    SVECTOR Position;
    union {
        s32 Word;
        struct {
            s16 PulseA;
            s16 PulseB;
        } Halves;
    } Pulse;
    s16 PulseStep;
    s16 PulseDirection;
    s16 Duration;
    s16 Scale;
} HadesPathParticle;
typedef struct {
    s32 ClosestDistance;
    s32 NextDistance;
    s32 unk08;
    s32 unk0C;
    s32 ClosestIndex;
    s32 NextIndex;
    u8 pad18[8];
    MATRIX Transform;
    MATRIX Rotation;
    MATRIX Translation;
    void* RenderData;
    u32 RenderFlags;
    s16 FrameIndex;
    s16 pad8A;
    HadesPathPoint Points[20];
} HadesPathContext;
extern Choco0Data g_BattleEffectSlots[];
extern Choco0Data* D_801F1240;
typedef struct {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14[64];
} HadesSlot;
extern HadesSlot D_801F1250[];
extern SVECTOR D_801F34D0[][64];
extern u_long D_801BA9FC[];
extern s32 D_801F1244;
extern s32 D_801F1248;
extern s32 D_801F124C;
extern s32 D_801F78D0;
extern s32 D_801F78D4;
void func_801BA75C(void);
void func_801BA404(void);
extern SVECTOR D_801F0CA0;
extern MATRIX D_801F0C60;
extern MATRIX D_801F7938;
extern MATRIX D_801F7958;
extern HadesPathPoint D_801F0CE8[];
extern u32 D_801DAC04[];
extern s16 D_801F0E38[];
extern s16 D_801F7978[15][16];
extern s32 D_801F0E28[];
extern u16 D_801BAA92[];
extern s16 D_80151A50[];
extern EffectModel D_801DDE34;
extern void* D_80163C74;
extern u16 D_800D3544;
extern u16 D_800D3546;
extern CVECTOR D_800F5B70;
extern CVECTOR D_801F0FA4;
extern s16 D_80153BBE[]; // camera zoom control halfwords
typedef struct {
    char pad00[4];
    SVECTOR Position;
    char pad0C[4];
    s16 Angle;
} HadesCameraEvent;
// The far color is followed by its depth; wep3.c uses the same layout.
typedef struct {
    CVECTOR Color;
    s16 Depth;
} HadesFarColor;
extern s32 D_801F33C8;
extern s32 D_801F33C4;
extern s32 D_801F33C0;
extern s32 D_801F33BC;
extern MATRIX D_801F0C80;
extern s16 D_801F74D0;
extern s16 D_801F74D2;
extern s16 D_801F74D4;
extern s32 D_801F76D0[];
extern s32 D_801F77D0[];
typedef struct {
    s16 depth;
    u8 pad02[6];
} HadesDepthSlot;
extern HadesDepthSlot D_801F74D6[];
extern s32 D_801DC62C[];
extern s32 D_801DCD98[];
extern u16 D_801F10AC[];
extern s32 D_801F108C[];
extern s32 D_801F109C[];
extern MATRIX D_801F78D8;
extern MATRIX D_801F7918;
extern MATRIX D_801F78F8;
extern s32 D_801DB700[];
extern s32 D_801DD3B4[];
extern s32 D_801DD4B0[];
extern s32 D_801DAD8C[];
extern s32 D_801F1004[];
extern s32 D_801F1010;
typedef struct {
    u16 value;
    u16 pad;
} HadesU16Entry;
extern s32 D_801F10EC[];
extern HadesU16Entry D_801F10CC[];
extern HadesU16Entry D_801F10FC[];
extern HadesU16Entry D_801F10DC[];
extern HadesU16Entry D_801F10BC[];
extern s32 D_801F102C[];
extern s32 D_801F1030;
extern u16 D_801F103C[2];
extern MATRIX D_801F1040;
extern u16 D_801F1068[2];
extern MATRIX D_801F106C;
typedef struct {
    s16 Active;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    s16 unk14;
    u16 Scale;
} HadesSpark;
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Position;
    SVECTOR Velocity;
    s16 FirstDirection;
    s16 SecondDirection;
    s16 FrameOffset;
    s16 Phase;
    s16 Index;
    s16 pad1E;
} HadesGlowEffect;
extern s16 D_801F110C[][2];
extern s16 D_801F111C[][2];
extern u16 D_801F112C[4][2];
extern SpriteRenderDesc D_801F113C;
extern MATRIX D_801F1148;
extern u16 D_801F0FA8[][2];
extern u16 D_801F0FB8[][2];
extern s32 D_801F0FC8[];
extern SpriteRenderDesc D_801F0FD8;
extern MATRIX D_801F0FE4;
extern s32 D_801DC250[];
extern CVECTOR D_801F1168;
extern CVECTOR D_801F116C;
extern CVECTOR D_801F1170;
extern CVECTOR D_801F1174;
extern CVECTOR D_801F1178;
extern CVECTOR D_801F117C;
typedef struct {
    /* 0x00 */ s32* Data;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 Result;
    /* 0x10 */ s32 Flags;
    /* 0x14 */ s32 Area;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 Depth;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 GteFlags;
    /* 0x28 */ SVECTOR Vertices[4];
    /* 0x48 */ char pad48[0x68];
    /* 0xB0 */ CVECTOR ShadedColor;
    /* 0xB4 */ char padB4[0x5C];
    /* 0x110 */ VECTOR FirstEdge;
    /* 0x120 */ VECTOR SecondEdge;
    /* 0x130 */ struct {
        u8 u;
        u8 v;
    } UV[4];
    /* 0x138 */ CVECTOR BaseColor;
    /* 0x13C */ CVECTOR FarColor;
} NightRenderContext; // Shared workspace for the mesh render passes.
typedef struct {
    u16 Vertex[4];
    CVECTOR Color[4];
} NightQuad;

typedef struct {
    u16 Vertex[3];
    u8 Shade;
    u8 pad07;
    u16 UV0;
    u16 Clut;
    u16 UV1;
    u16 UV2;
} HadesTexturedTriangle;

typedef struct {
    u16 Vertex[4];
    u16 UV0;
    u16 Clut;
    u16 UV1;
    u16 UV2;
    u16 UV3;
    u8 Shade;
    u8 pad13;
} HadesTexturedQuad;

typedef struct {
    s16 Active;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    s16 ColorIndex;
    s16 Scale;
} HadesAshParticle;
extern u32 D_801F0CA8[];
extern u16 D_801F1188[2];
extern MATRIX D_801F118C;
extern RECT D_801F11AC;

typedef struct {
    s16 Active;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    union {
        u32 Word;
        struct {
            s16 Red;
            s16 Blue;
        } Channels;
    } Color;
    s16 ColorStep;
    s16 ColorDirection;
    s16 unk1C;
    s16 Scale;
} HadesPlumeParticle;
extern u16 D_801F11BC[2];
extern MATRIX D_801F11C0;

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
} HadesCameraPath; // size:0x2C
extern HadesCameraPath D_801F11E0;
extern HadesCameraPath D_801F120C;
extern HadesCameraPath* D_801F1238;
extern HadesCameraPath* D_801F123C;
extern s16 D_80162084;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;

void func_801B8404(HadesPathParticle* particles, HadesPathContext* context);
void func_801B9378(void);
void func_801B9A04(void);
s32* func_801B14A0(NightRenderContext* context, s32* data, s32* primitives, s32 parameter);
void func_801BA978(s32 targetMask, s32 callbackArg);
void func_801B1AE8(void);
void func_801B8D48(void);
void func_801B8888(void);
void func_801BA020(void);
void func_801B4600(void);
void func_801B46B0(void);
void func_801B51F0(void);
void func_801B4DFC(void);
void func_801B5B00(void);
void func_801B5790(void);
void func_801B5310(void);
void func_801B62E0(void);
void func_801B7270(void);
void func_801B79A4(void);
void func_801B8084(void);
void func_801B8314(void);
static void func_801B98BC(void);
static void func_801B9960(void);
void func_801BA298(void);
void func_801BA354(void);

EffectModel* func_801B0040(s32 targetMask, s32 callbackArg) {
    func_801BA978(targetMask, callbackArg);
    return &D_801DDE34;
}

static s32 func_801B0068(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B0144(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

static void func_801B02C0(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static s16 func_801B039C(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

s32* func_801B0480(NightRenderContext* context, s32* data, s32* primitives, s32 parameter) {
    HadesTexturedTriangle* face;
    POLY_FT3* prim;
    s32 count;
    s32 i;
    s32 depthShift;
    s32 shade;

    face = (HadesTexturedTriangle*)(primitives + 1);
    prim = (POLY_FT3*)context->Result;
    count = *(u16*)primitives;
    depthShift = 14 - context->unk08;
    for (i = 0; i < count; i++, face++) {
        context->Vertices[0] = *(SVECTOR*)((u8*)data + face->Vertex[0]);
        if (context->Vertices[0].vy < parameter) {
            context->Vertices[1] = *(SVECTOR*)((u8*)data + face->Vertex[1]);
            context->Vertices[2] = *(SVECTOR*)((u8*)data + face->Vertex[2]);
            gte_ldv3(&context->Vertices[0], &context->Vertices[1], &context->Vertices[2]);
            gte_rtpt();
            shade = face->Shade;
            *(u32*)&prim->r0 = (shade << 16) | (shade << 8) | shade;
            prim->tpage = context->Flags;
            prim->clut = face->Clut;
            *(u16*)&prim->u0 = face->UV0;
            *(u16*)&prim->u1 = face->UV1;
            *(u16*)&prim->u2 = face->UV2;
            setPolyFT3(prim);
            gte_stflg(&context->GteFlags);
            if (!(context->GteFlags & 0x60000)) {
                gte_nclip();
                gte_stopz(&context->Area);
                if (context->Area > 0) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_avsz3();
                    gte_stotz(&context->Depth);
                    addPrim(OT_ENTRY((u_long*)context->unk04, context->Depth >> depthShift), prim);
                    prim++;
                }
            }
        }
    }
    context->Result = (s32)prim;
    return (s32*)face;
}

s32* func_801B0708(NightRenderContext* context, s32* data, s32* primitives, s32 parameter) {
    HadesTexturedQuad* face;
    POLY_FT4* prim;
    s32 count;
    s32 i;
    s32 depthShift;
    s32 value; // Shared temporary for UV interpolation and the face shade.
    s32 clipMask;
    s32 firstHeight;
    s32 secondHeight;

    face = (HadesTexturedQuad*)(primitives + 1);
    i = 0;
    prim = (POLY_FT4*)context->Result;
    count = *primitives;
    depthShift = 14 - context->unk08;
    for (; i < count; i++, face++) {
        context->Vertices[0] = *(SVECTOR*)((u8*)data + face->Vertex[0]);
        context->Vertices[1] = *(SVECTOR*)((u8*)data + face->Vertex[1]);
        context->Vertices[2] = *(SVECTOR*)((u8*)data + face->Vertex[2]);
        context->Vertices[3] = *(SVECTOR*)((u8*)data + face->Vertex[3]);
        firstHeight = context->Vertices[0].vy;
        secondHeight = context->Vertices[2].vy;
        clipMask = firstHeight >= parameter;
        if (secondHeight >= parameter) {
            clipMask |= 2;
        }
        if (clipMask != 3) {
            *(u16*)&context->UV[0] = face->UV0;
            *(u16*)&context->UV[1] = face->UV1;
            *(u16*)&context->UV[2] = face->UV2;
            *(u16*)&context->UV[3] = face->UV3;
            if (clipMask == 1) {
                value =
                    (parameter - secondHeight) * (context->UV[0].v - context->UV[2].v) / (firstHeight - secondHeight);
                context->UV[0].v = context->UV[2].v + value;
                value =
                    (parameter - secondHeight) * (context->UV[1].v - context->UV[3].v) / (firstHeight - secondHeight);
                context->UV[1].v = context->UV[3].v + value;
                context->Vertices[0].vy = context->Vertices[1].vy = parameter + 1;
            } else if (clipMask == 2) {
                value =
                    (parameter - firstHeight) * (context->UV[2].v - context->UV[0].v) / (secondHeight - firstHeight);
                context->UV[2].v = context->UV[0].v + value;
                value =
                    (parameter - firstHeight) * (context->UV[3].v - context->UV[1].v) / (secondHeight - firstHeight);
                context->UV[3].v = context->UV[1].v + value;
                context->Vertices[2].vy = context->Vertices[3].vy = parameter + 1;
            }
            gte_ldv3(&context->Vertices[0], &context->Vertices[1], &context->Vertices[2]);
            gte_rtpt();
            value = face->Shade;
            *(u32*)&prim->r0 = (value << 16) | (value << 8) | value;
            prim->tpage = context->Flags;
            prim->clut = face->Clut;
            *(u16*)&prim->u0 = *(u16*)&context->UV[0];
            *(u16*)&prim->u1 = *(u16*)&context->UV[1];
            *(u16*)&prim->u2 = *(u16*)&context->UV[2];
            *(u16*)&prim->u3 = *(u16*)&context->UV[3];
            setPolyFT4(prim);
            gte_stflg(&context->GteFlags);
            if (!(context->GteFlags & 0x60000)) {
                gte_nclip();
                gte_stopz(&context->Area);
                if (context->Area > 0) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_ldv0(&context->Vertices[3]);
                    gte_rtps();
                    gte_stsxy(&prim->x3);
                    gte_avsz4();
                    gte_stotz(&context->Depth);
                    addPrim(OT_ENTRY((u_long*)context->unk04, context->Depth >> depthShift), prim);
                    prim++;
                }
            }
        }
    }
    context->Result = (s32)prim;
    return (s32*)face;
}

s32 func_801B0B90(NightRenderContext* context, s32 parameter) {
    s32* data = context->Data + 1;
    s32* vertices = (s32*)((char*)data + context->Data[0]);
    context->Flags = ((u16*)vertices)[1];
    SetSpadStack(0x1F8003FC);
    vertices = func_801B0480(context, data, vertices, parameter);
    func_801B0708(context, data, vertices, parameter);
    ResetSpadStack();
    return context->Result;
}

s32* func_801B0C24(NightRenderContext* context, s32* data, s32* primitives, s32 parameter) {
    HadesTexturedTriangle* face;
    POLY_FT3* prim;
    s32 count;
    s32 i;
    s32 depthShift;
    s32 value; // Shared temporary for UV interpolation and the face shade.
    s32 firstLength;
    s32 secondLength;
    s32 firstX;
    s32 firstZ;
    s32 secondX;
    s32 secondZ;

    face = (HadesTexturedTriangle*)(primitives + 1);
    prim = (POLY_FT3*)context->Result;
    count = *(u16*)primitives;
    depthShift = 14 - context->unk08;
    for (i = 0; i < count; i++, face++) {
        context->Vertices[0] = *(SVECTOR*)((u8*)data + face->Vertex[0]);
        context->Vertices[1] = *(SVECTOR*)((u8*)data + face->Vertex[1]);
        context->Vertices[2] = *(SVECTOR*)((u8*)data + face->Vertex[2]);
        *(u16*)&context->UV[0] = face->UV0;
        *(u16*)&context->UV[1] = face->UV1;
        *(u16*)&context->UV[2] = face->UV2;
        context->FirstEdge.vx = context->Vertices[0].vx - context->Vertices[2].vx;
        context->FirstEdge.vy = 0;
        context->FirstEdge.vz = context->Vertices[0].vz - context->Vertices[2].vz;
        // VectorNormal returns the squared length despite the SDK header's void declaration.
        firstLength = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&context->FirstEdge, &context->FirstEdge));
        context->SecondEdge.vx = context->Vertices[1].vx - context->Vertices[2].vx;
        context->SecondEdge.vy = 0;
        context->SecondEdge.vz = context->Vertices[1].vz - context->Vertices[2].vz;
        secondLength =
            SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&context->SecondEdge, &context->SecondEdge));
        if (parameter < firstLength) {
            firstX = parameter * context->FirstEdge.vx;
            firstZ = parameter * context->FirstEdge.vz;
            secondX = parameter * context->SecondEdge.vx;
            secondZ = parameter * context->SecondEdge.vz;
            value = parameter * (context->UV[0].u - context->UV[2].u) / firstLength;
            context->UV[0].u = context->UV[2].u + value;
            value = parameter * (context->UV[0].v - context->UV[2].v) / firstLength;
            context->UV[0].v = context->UV[2].v + value;
            value = parameter * (context->UV[1].u - context->UV[2].u) / secondLength;
            context->UV[1].u = context->UV[2].u + value;
            value = parameter * (context->UV[1].v - context->UV[2].v) / secondLength;
            context->UV[1].v = context->UV[2].v + value;
            context->Vertices[0].vx = context->Vertices[2].vx + (firstX >> 12);
            context->Vertices[0].vz = context->Vertices[2].vz + (firstZ >> 12);
            context->Vertices[1].vx = context->Vertices[2].vx + (secondX >> 12);
            context->Vertices[1].vz = context->Vertices[2].vz + (secondZ >> 12);
        }
        gte_ldv3(&context->Vertices[0], &context->Vertices[1], &context->Vertices[2]);
        gte_rtpt();
        value = face->Shade;
        *(u32*)&prim->r0 = (value << 16) | (value << 8) | value;
        prim->tpage = context->Flags;
        prim->clut = face->Clut;
        *(u16*)&prim->u0 = *(u16*)&context->UV[0];
        *(u16*)&prim->u1 = *(u16*)&context->UV[1];
        *(u16*)&prim->u2 = *(u16*)&context->UV[2];
        setPolyFT3(prim);
        gte_stflg(&context->GteFlags);
        if (!(context->GteFlags & 0x60000)) {
            gte_nclip();
            gte_stopz(&context->Area);
            if (context->Area > 0) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_avsz3();
                gte_stotz(&context->Depth);
                addPrim(OT_ENTRY((u_long*)context->unk04, context->Depth >> depthShift), prim);
                prim++;
            }
        }
    }
    context->Result = (s32)prim;
    return (s32*)face;
}

s32* func_801B1144(NightRenderContext* context, s32* data, s32* primitives, s32 parameter) {
    HadesTexturedQuad* face;
    POLY_FT4* prim;
    s32 count;
    s32 i;
    s32 depthShift;
    s32 shade;

    face = (HadesTexturedQuad*)(primitives + 1);
    i = 0;
    prim = (POLY_FT4*)context->Result;
    count = *primitives;
    depthShift = 14 - context->unk08;
    for (; i < count; i++, face++) {
        context->Vertices[0] = *(SVECTOR*)((u8*)data + face->Vertex[0]);
        context->Vertices[1] = *(SVECTOR*)((u8*)data + face->Vertex[1]);
        context->Vertices[2] = *(SVECTOR*)((u8*)data + face->Vertex[2]);
        context->Vertices[3] = *(SVECTOR*)((u8*)data + face->Vertex[3]);
        gte_ldv3(&context->Vertices[0], &context->Vertices[1], &context->Vertices[2]);
        gte_rtpt();
        shade = face->Shade;
        *(u32*)&prim->r0 = (shade << 16) | (shade << 8) | shade;
        prim->tpage = context->Flags;
        prim->clut = face->Clut;
        *(u16*)&prim->u0 = face->UV0;
        *(u16*)&prim->u1 = face->UV1;
        *(u16*)&prim->u2 = face->UV2;
        *(u16*)&prim->u3 = face->UV3;
        setPolyFT4(prim);
        gte_stflg(&context->GteFlags);
        if (!(context->GteFlags & 0x60000)) {
            gte_nclip();
            gte_stopz(&context->Area);
            if (context->Area > 0) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&context->Vertices[3]);
                gte_rtps();
                gte_stsxy(&prim->x3);
                gte_avsz4();
                gte_stotz(&context->Depth);
                addPrim(OT_ENTRY((u_long*)context->unk04, context->Depth >> depthShift), prim);
                prim++;
            }
        }
    }
    context->Result = (s32)prim;
    return (s32*)face;
}

s32 func_801B140C(NightRenderContext* context, s32 parameter) {
    s32* data = context->Data + 1;
    s32* vertices = (s32*)((char*)data + context->Data[0]);
    context->Flags = ((u16*)vertices)[1];
    SetSpadStack(0x1F8003FC);
    vertices = func_801B0C24(context, data, vertices, parameter);
    func_801B1144(context, data, vertices, parameter);
    ResetSpadStack();
    return context->Result;
}

s32* func_801B14A0(NightRenderContext* context, s32* data, s32* primitives, s32 parameter) {
    s32 count;
    s32 i;
    s32 depthShift;
    s32 shade;
    NightQuad* face;
    POLY_G4* prim;
    CVECTOR* baseColor;
    CVECTOR* shadedColor;

    face = (NightQuad*)(primitives + 1);
    i = 0;
    prim = (POLY_G4*)context->Result;
    count = *primitives;
    depthShift = 14 - context->unk08;
    for (; i < count; i++, face++) {
        baseColor = &context->BaseColor;
        shadedColor = &context->ShadedColor;
        context->Vertices[0] = *(SVECTOR*)((u8*)data + face->Vertex[0]);
        context->Vertices[1] = *(SVECTOR*)((u8*)data + face->Vertex[1]);
        context->Vertices[2] = *(SVECTOR*)((u8*)data + face->Vertex[2]);
        context->Vertices[3] = *(SVECTOR*)((u8*)data + face->Vertex[3]);
        gte_ldv3(&context->Vertices[0], &context->Vertices[1], &context->Vertices[2]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&context->Area);
        if (context->Area != 0) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_ldv0(&context->Vertices[3]);
            gte_rtps();
            gte_stsxy(&prim->x3);
            gte_avsz4();
            gte_stotz(&context->Depth);
            if (face->Color[0].r != 0) {
                shade = 0x1000 - (face->Color[0].r << 5);
                SetFarColor(0, 0, 0);
                gte_ldrgb(baseColor);
                gte_lddp(shade);
                gte_dpcs();
                gte_strgb(shadedColor);
                SetFarColor(context->FarColor.r, context->FarColor.g, context->FarColor.b);
                gte_ldrgb(shadedColor);
                gte_lddp(parameter);
                gte_dpcs();
                gte_strgb(&prim->r0);
            } else {
                *(u32*)&prim->r0 = 0;
            }
            if (face->Color[1].r != 0) {
                shade = 0x1000 - (face->Color[1].r << 5);
                SetFarColor(0, 0, 0);
                gte_ldrgb(baseColor);
                gte_lddp(shade);
                gte_dpcs();
                gte_strgb(shadedColor);
                SetFarColor(context->FarColor.r, context->FarColor.g, context->FarColor.b);
                gte_ldrgb(shadedColor);
                gte_lddp(parameter);
                gte_dpcs();
                gte_strgb(&prim->r1);
            } else {
                *(u32*)&prim->r1 = 0;
            }
            if (face->Color[2].r != 0) {
                shade = 0x1000 - (face->Color[2].r << 5);
                SetFarColor(0, 0, 0);
                gte_ldrgb(baseColor);
                gte_lddp(shade);
                gte_dpcs();
                gte_strgb(shadedColor);
                SetFarColor(context->FarColor.r, context->FarColor.g, context->FarColor.b);
                gte_ldrgb(shadedColor);
                gte_lddp(parameter);
                gte_dpcs();
                gte_strgb(&prim->r2);
            } else {
                *(u32*)&prim->r2 = 0;
            }
            if (face->Color[3].r != 0) {
                shade = 0x1000 - (face->Color[3].r << 5);
                SetFarColor(0, 0, 0);
                gte_ldrgb(baseColor);
                gte_lddp(shade);
                gte_dpcs();
                gte_strgb(shadedColor);
                SetFarColor(context->FarColor.r, context->FarColor.g, context->FarColor.b);
                gte_ldrgb(shadedColor);
                gte_lddp(parameter);
                gte_dpcs();
                gte_strgb(&prim->r3);
            } else {
                *(u32*)&prim->r3 = 0;
            }
            setPolyG4(prim);
            setSemiTrans(prim, 1);
#ifdef PLATFORM_PSYZ
            addPrim(OT_ENTRY((u_long*)context->unk04, context->Depth >> depthShift), prim);
#else
            addPrim((u_long*)(((context->Depth >> depthShift) << 2) + context->unk04), prim);
#endif
            prim++;
        }
    }
    context->Result = (s32)prim;
    return (s32*)face;
}

s32 func_801B1940(NightRenderContext* context, s32 parameter) {
    s32* data = context->Data + 1;
    s32* primitives = (s32*)((char*)data + context->Data[0]);
    context->Flags = primitives[0] & 0xFFFF0000;
    SetSpadStack(0x1F8003FC);
    func_801B14A0(context, data, primitives + 3, parameter);
    ResetSpadStack();
    return context->Result;
}

static s32 func_801B19B4(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801F7B78[-word - 1];
    }
    return word;
}

static s32 func_801B19F0(s32 value, s32 ease) {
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

void func_801B1AE8(void) {
    Choco0Data* effect;
    SVECTOR* delta;
    SVECTOR* otherEnd;
    VECTOR* worldPos;
    s32 i;
    u16 command;
    s32 t;
    u8 unused[0x100]; // The original stack frame reserves this buffer.
    s32 flag;

    otherEnd = (SVECTOR*)0x1F800008;
    worldPos = (VECTOR*)0x1F800010;
    effect = (Choco0Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    delta = (SVECTOR*)0x1F800000;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801F11E0.ActorIndex = -1;
            D_801F120C.ActorIndex = -1;
            D_801F11E0.FramesLeft = 0;
            D_801F120C.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801F11E0.FramesLeft == 0 || D_801F120C.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801F1238 = &D_801F11E0;
                D_801F123C = &D_801F120C;
            } else {
                D_801F1238 = &D_801F120C;
                D_801F123C = &D_801F11E0;
            }
            D_801F1238->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801F1238->Opcode) {
            case CAM_OP_SET_POS:
                D_801F1238->Pos.vx = *effect->u.camera.Script++;
                D_801F1238->Pos.vy = *effect->u.camera.Script++;
                D_801F1238->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801F1238->FramesLeft = func_801B19B4(&effect->u.camera.Script);
                D_801F1238->Step.vx = (*effect->u.camera.Script++ - D_801F1238->Pos.vx) / D_801F1238->FramesLeft;
                D_801F1238->Step.vy = (*effect->u.camera.Script++ - D_801F1238->Pos.vy) / D_801F1238->FramesLeft;
                D_801F1238->Step.vz = (*effect->u.camera.Script++ - D_801F1238->Pos.vz) / D_801F1238->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801F123C->Pos.vx - D_801F1238->Pos.vx;
                delta->vy = D_801F123C->Pos.vy - D_801F1238->Pos.vy;
                delta->vz = D_801F123C->Pos.vz - D_801F1238->Pos.vz;
                D_801F1238->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801F1238->StartPos = D_801F1238->Pos;
                D_801F1238->FramesLeft = func_801B19B4(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801F1238->Step.vx = (delta->vx - D_801F1238->Pos.vx) / D_801F1238->FramesLeft;
                D_801F1238->Step.vy = (delta->vy - D_801F1238->Pos.vy) / D_801F1238->FramesLeft;
                D_801F1238->Step.vz = (delta->vz - D_801F1238->Pos.vz) / D_801F1238->FramesLeft;
                if (D_801F123C->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801F123C->Pos.vx + D_801F123C->Step.vx * D_801F1238->FramesLeft;
                    otherEnd->vy = D_801F123C->Pos.vy + D_801F123C->Step.vy * D_801F1238->FramesLeft;
                    otherEnd->vz = D_801F123C->Pos.vz + D_801F123C->Step.vz * D_801F1238->FramesLeft;
                } else {
                    otherEnd->vx = D_801F123C->Pos.vx;
                    otherEnd->vy = D_801F123C->Pos.vy;
                    otherEnd->vz = D_801F123C->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801F1238->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801F1238->u.dolly.Distance) /
                    D_801F1238->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801F1238->FramesLeft = func_801B19B4(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801F1238->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801F1238->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801F1238->Pos.vz;
                D_801F1238->StartPos.vx = ((delta->vx - D_801F1238->Step.vx * D_801F1238->FramesLeft) * 2) /
                                          (D_801F1238->FramesLeft * D_801F1238->FramesLeft);
                D_801F1238->StartPos.vy = ((delta->vy - D_801F1238->Step.vy * D_801F1238->FramesLeft) * 2) /
                                          (D_801F1238->FramesLeft * D_801F1238->FramesLeft);
                D_801F1238->StartPos.vz = ((delta->vz - D_801F1238->Step.vz * D_801F1238->FramesLeft) * 2) /
                                          (D_801F1238->FramesLeft * D_801F1238->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801F1238->FramesLeft = func_801B19B4(&effect->u.camera.Script);
                D_801F1238->Curve = *effect->u.camera.Script++;
                D_801F1238->u.ease.Progress = 0;
                D_801F1238->StartPos.vx = D_801F1238->Pos.vx;
                D_801F1238->StartPos.vy = D_801F1238->Pos.vy;
                D_801F1238->StartPos.vz = D_801F1238->Pos.vz;
                D_801F1238->u.ease.ProgressStep = 0x1000 / D_801F1238->FramesLeft;
                D_801F1238->Step.vx = *effect->u.camera.Script++ - D_801F1238->Pos.vx;
                D_801F1238->Step.vy = *effect->u.camera.Script++ - D_801F1238->Pos.vy;
                D_801F1238->Step.vz = *effect->u.camera.Script++ - D_801F1238->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801F1238->ActorIndex = *effect->u.camera.Script++;
                if (D_801F1238->ActorIndex == 0) {
                    D_801F1238->ActorIndex = effect->Scale;
                }
                D_801F1238->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801F1238->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 9:
                D_801F1238->FramesLeft = func_801B19B4(&effect->u.camera.Script);
                break;
            case 8:
                D_80162084 = *effect->u.camera.Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801F1238 = &D_801F11E0;
        D_801F123C = &D_801F120C;
        for (i = 0; i < 2; i++) {
            switch (D_801F1238->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801F1238->Step.vx += D_801F1238->StartPos.vx;
                D_801F1238->Step.vy += D_801F1238->StartPos.vy;
                D_801F1238->Step.vz += D_801F1238->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801F1238->Pos.vx += D_801F1238->Step.vx;
                D_801F1238->Pos.vy += D_801F1238->Step.vy;
                D_801F1238->Pos.vz += D_801F1238->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801F1238->StartPos.vx += D_801F1238->Step.vx;
                D_801F1238->StartPos.vy += D_801F1238->Step.vy;
                D_801F1238->StartPos.vz += D_801F1238->Step.vz;
                D_801F1238->u.dolly.Distance += D_801F1238->u.dolly.DistanceStep;
                worldPos->vx = D_801F123C->Pos.vx - D_801F1238->StartPos.vx;
                worldPos->vy = D_801F123C->Pos.vy - D_801F1238->StartPos.vy;
                worldPos->vz = D_801F123C->Pos.vz - D_801F1238->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801F1238->Pos.vx = D_801F123C->Pos.vx - ((delta->vx * D_801F1238->u.dolly.Distance) >> 12);
                D_801F1238->Pos.vy = D_801F123C->Pos.vy - ((delta->vy * D_801F1238->u.dolly.Distance) >> 12);
                D_801F1238->Pos.vz = D_801F123C->Pos.vz - ((delta->vz * D_801F1238->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801F1238->u.ease.Progress += D_801F1238->u.ease.ProgressStep;
                t = func_801B19F0(t, D_801F1238->Curve);
                D_801F1238->Pos.vx = D_801F1238->StartPos.vx + ((D_801F1238->Step.vx * t) >> 12);
                D_801F1238->Pos.vy = D_801F1238->StartPos.vy + ((D_801F1238->Step.vy * t) >> 12);
                D_801F1238->Pos.vz = D_801F1238->StartPos.vz + ((D_801F1238->Step.vz * t) >> 12);
                break;
            }
            D_801F1238->FramesLeft--;
            D_801F1238 = &D_801F120C;
            D_801F123C = &D_801F11E0;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801F11E0.Opcode != 9) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801F11E0.ActorIndex == -1) {
                RotTrans(&D_801F11E0.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801F11E0.Pos, worldPos);
                if (D_801F11E0.PartIndex != -1) {
                    BattleGetPartPosition(D_801F11E0.ActorIndex, D_801F11E0.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801F11E0.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801F11E0.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801F11E0.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801F120C.Opcode != 9) {
            if (D_801F120C.ActorIndex == -1) {
                RotTrans(&D_801F120C.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801F120C.Pos, worldPos);
                if (D_801F120C.PartIndex != -1) {
                    BattleGetPartPosition(D_801F120C.ActorIndex, D_801F120C.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801F120C.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801F120C.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801F120C.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801F11E0.Opcode != 9) {
            g_BattleCameraPos = D_801F11E0.Pos;
        }
        if (D_801F120C.Opcode != 9) {
            g_BattleCameraTarget = D_801F120C.Pos;
        }
    }
}

static void func_801B2B1C(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1AE8)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

typedef union {
    CVECTOR Components;
    s32 Word;
} HadesQuadColor;

typedef struct {
    /* 0x00 */ char pad00[0x1C];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ char pad24[4];
    /* 0x28 */ SVECTOR LeftOffset;
    /* 0x30 */ SVECTOR RightOffset;
    /* 0x38 */ SVECTOR Origin;
    /* 0x40 */ char pad40[8];
    /* 0x48 */ SVECTOR Vertex;
    /* 0x50 */ SVECTOR LowerVertex;
    /* 0x58 */ SVECTOR InnerVertex;
    /* 0x60 */ char pad60[8];
    /* 0x68 */ s32 unk68;
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ char pad74[0x14];
    /* 0x88 */ s32 unk88;
    /* 0x8C */ s32 unk8C;
    /* 0x90 */ s32 unk90;
    /* 0x94 */ char pad94[0x14];
    /* 0xA8 */ HadesQuadColor Color;
    /* 0xAC */ s32 unkAC;
    /* 0xB0 */ s32 unkB0;
    /* 0xB4 */ s32 unkB4;
    /* 0xB8 */ HadesQuadColor Color2;
    /* 0xBC */ s32 unkBC;
    /* 0xC0 */ s32 unkC0;
    /* 0xC4 */ s32 unkC4;
    /* 0xC8 */ SVECTOR Rotation;
    /* 0xD0 */ MATRIX Matrix;
} HadesQuadParams;

void func_801B3354(HadesQuadParams* context, s32 count);

void func_801B2B80(HadesQuadParams* arg0, s32 arg1, s32 arg2) {
    POLY_G4* poly;
    s32 scale;
    s32 color0;
    s32 color1;
    s32 color2;
    s32 color3;
    s32 depth;

    scale = (0x1000 / arg2) * arg1;
    SetFarColor(arg0->Color.Components.r, arg0->Color.Components.g, arg0->Color.Components.b);
    DpqColor((CVECTOR*)&arg0->unkAC, scale, (CVECTOR*)&arg0->unkB0);
    color0 = arg0->unkB0;
    color1 = arg0->unkB4;
    SetFarColor(arg0->Color2.Components.r, arg0->Color2.Components.g, arg0->Color2.Components.b);
    DpqColor((CVECTOR*)&arg0->unkBC, scale, (CVECTOR*)&arg0->unkC0);
    poly = (POLY_G4*)D_80163C74;
    color2 = arg0->unkC0;
    color3 = arg0->unkC4;
    depth = (arg0->unk1C + arg0->unk20) >> 3;
    if (depth > 0) {
        *(s32*)&poly->x0 = arg0->unk68;
        *(s32*)&poly->x1 = arg0->unk6C;
        *(s32*)&poly->x2 = arg0->unk88;
        *(s32*)&poly->x3 = arg0->unk8C;
        setlen(poly, 8);
        *(s32*)&poly->r0 = color0;
        *(s32*)&poly->r1 = color2;
        *(s32*)&poly->r2 = color1;
        *(s32*)&poly->r3 = color3;
        setcode(poly, 0x3A);
        addPrim(&g_cDb->unk70[depth], poly);
        poly++;
    }
    D_80163C74 = poly;
}

void func_801B2D04(HadesQuadParams* params, s32 frame, s32 duration, s32 count) {
    s32 depth;
    s32 next;
    s32 color0;
    s32 color1;
    POLY_G4* poly;
    s32 i;

    // Reuse the interpolation factor as the vertex index after shading.
    i = (0x1000 / duration) * frame;
    SetFarColor(params->Color.Components.r, params->Color.Components.g, params->Color.Components.b);
    DpqColor((CVECTOR*)&params->unkAC, i, (CVECTOR*)&params->unkB0);
    color0 = params->unkB0;
    color1 = params->unkB4;
    poly = (POLY_G4*)D_80163C74;
    for (i = 0; i < count; i++) {
        next = i + 1;
        if (next >= count) {
            next = 0;
        }
        depth = (D_801F74D6[i].depth + D_801F74D6[next].depth) >> 3;
        if (depth > 0) {
            *(s32*)&poly->x0 = D_801F76D0[i];
            *(s32*)&poly->x1 = D_801F76D0[next];
            *(s32*)&poly->x2 = D_801F77D0[i];
            *(s32*)&poly->x3 = D_801F77D0[next];
            setlen(poly, 8);
            *(s32*)&poly->r0 = color0;
            *(s32*)&poly->r1 = color0;
            *(s32*)&poly->r2 = color1;
            *(s32*)&poly->r3 = color1;
            setcode(poly, 0x3A);
            addPrim(&g_cDb->unk70[depth], poly);
            poly++;
        }
    }
    D_80163C74 = poly;
}

void func_801B2ED4(HadesQuadParams* arg0, s32 arg1, s32 arg2) {
    POLY_G4* poly;
    s32 scale;
    s32 color0;
    s32 color1;
    s32 color2;
    s32 color3;
    s32 depth;

    scale = (0x1000 / arg2) * arg1;
    SetFarColor(arg0->Color.Components.r, arg0->Color.Components.g, arg0->Color.Components.b);
    DpqColor((CVECTOR*)&arg0->unkAC, scale, (CVECTOR*)&arg0->unkB0);
    color0 = arg0->unkB0;
    color1 = arg0->unkB4;
    SetFarColor(arg0->Color2.Components.r, arg0->Color2.Components.g, arg0->Color2.Components.b);
    DpqColor((CVECTOR*)&arg0->unkBC, scale, (CVECTOR*)&arg0->unkC0);
    poly = (POLY_G4*)D_80163C74;
    color2 = arg0->unkC0;
    color3 = arg0->unkC4;
    depth = (arg0->unk1C + arg0->unk20) >> 3;
    if (depth > 0) {
        *(s32*)&poly->x0 = arg0->unk68;
        *(s32*)&poly->x1 = arg0->unk70;
        *(s32*)&poly->x2 = arg0->unk88;
        *(s32*)&poly->x3 = arg0->unk90;
        *(s32*)&poly->r0 = color0;
        *(s32*)&poly->r1 = color2;
        *(s32*)&poly->r2 = color1;
        *(s32*)&poly->r3 = color3;
        setlen(poly, 8);
        setcode(poly, 0x3A);
        addPrim(&g_cDb->unk70[depth], poly);
        poly++;

        *(s32*)&poly->x0 = arg0->unk70;
        *(s32*)&poly->x1 = arg0->unk6C;
        *(s32*)&poly->x2 = arg0->unk90;
        *(s32*)&poly->x3 = arg0->unk8C;
        *(s32*)&poly->r0 = color2;
        *(s32*)&poly->r1 = color0;
        *(s32*)&poly->r2 = color3;
        *(s32*)&poly->r3 = color1;
        setlen(poly, 8);
        setcode(poly, 0x3A);
        addPrim(&g_cDb->unk70[depth], poly);
        poly++;
    }
    D_80163C74 = poly;
}

void func_801B30D0(HadesQuadParams* arg0, s32 arg1, s32 arg2) {
    POLY_G4* poly;
    s32 scale;
    s32 color0;
    s32 color1;
    s32 depth;

    scale = (0x1000 / arg2) * arg1;
    SetFarColor(arg0->Color.Components.r, arg0->Color.Components.g, arg0->Color.Components.b);
    DpqColor((CVECTOR*)&arg0->unkAC, scale, (CVECTOR*)&arg0->unkB0);
    poly = (POLY_G4*)D_80163C74;
    color0 = arg0->unkB0;
    color1 = arg0->unkB4;
    depth = (arg0->unk1C + arg0->unk20) >> 3;
    if (depth > 0) {
        *(s32*)&poly->x0 = arg0->unk68;
        *(s32*)&poly->x1 = arg0->unk6C;
        *(s32*)&poly->x2 = arg0->unk88;
        *(s32*)&poly->x3 = arg0->unk8C;
        setlen(poly, 8);
        *(s32*)&poly->r0 = color0;
        *(s32*)&poly->r1 = color0;
        *(s32*)&poly->r2 = color1;
        *(s32*)&poly->r3 = color1;
        setcode(poly, 0x3A);
        addPrim(&g_cDb->unk70[depth], poly);
        poly++;
    }
    D_80163C74 = poly;
}

void func_801B3218(SVECTOR* from, SVECTOR* to, s32 color) {
    long interp;
    long flag;
    s32 depth;
    LINE_G2* line;

    line = D_80163C74;
    depth = RotTransPers(from, (long*)&line->x0, &interp, &flag);
    RotTransPers(to, (long*)&line->x1, &interp, &flag);
    *(s32*)&line->r0 = color;
    *(s32*)&line->r1 = color;
    setlen(line, 4);
    setcode(line, 0x52);
    addPrim(&g_cDb->unk70[depth >> 2], line);
    line++;
    D_80163C74 = line;
}

s32 func_801B32FC(u8* arg0, SVECTOR* v0, SVECTOR* v1, SVECTOR* v2) {
    gte_ldv3(v0, v1, v2);
    gte_rtpt();
    gte_stsxy3(arg0 + 0x68, arg0 + 0x6C, arg0 + 0x70);
    gte_stszotz(arg0 + 0x1C);
    return (s32)(arg0 + 0x70);
}

void func_801B3354(HadesQuadParams* context, s32 count) {
    s32 i;

    gte_ldv0(&D_801F74D0);
    gte_rtps();
    gte_stsxy(D_801F76D0);
    gte_stszotz(&context->unk1C);
    for (i = 1; i < count; i++) {
        gte_ldv0((SVECTOR*)((u8*)&D_801F74D0 + i * sizeof(SVECTOR)));
        gte_rtps();
        D_801F74D6[i - 1].depth = context->unk1C;
        gte_stsxy(&D_801F76D0[i]);
        gte_stszotz(&context->unk1C);
    }
    D_801F74D6[i - 1].depth = context->unk1C;
}

void func_801B3434(u8* arg0, u16* arg1, s32 arg2, s16 arg3) {
    s32 interval;
    s32 offset;
    MATRIX* matrix;

    *(s16*)(arg0 + 0x4A) = 0;
    *(s16*)(arg0 + 0x48) = 0;
    *(s16*)(arg0 + 0x4C) = arg3;
    *(s16*)(arg0 + 0xCC) = 0;
    *(s16*)(arg0 + 0xCA) = 0;
    *(s16*)(arg0 + 0xC8) = 0;
    interval = 0x1000 / arg2;
    if (arg2 > 0) {
        matrix = (MATRIX*)(arg0 + 0xD0);
        offset = 0;
        do {
            *(s16*)(arg0 + 0xCA) = *(u16*)(arg0 + 0xCA) + interval;
            RotMatrix((SVECTOR*)(arg0 + 0xC8), matrix);
            ApplyMatrixSV(matrix, (SVECTOR*)(arg0 + 0x48), (SVECTOR*)(arg0 + 0x50));
            *(s16*)((u8*)&D_801F74D0 + offset) = arg1[0] + *(u16*)(arg0 + 0x50);
            *(s16*)((u8*)&D_801F74D2 + offset) = arg1[1] + *(u16*)(arg0 + 0x52);
            *(s16*)((u8*)&D_801F74D4 + offset) = arg1[2] + *(u16*)(arg0 + 0x54);
            offset += 8;
        } while (offset < arg2 * 8);
    }
}

void func_801B3578(void) {
    // Set-once named constant local.
    s32 fillValue = -1;
    HadesSlot* base;
    HadesSlot* slot;
    s32* row;
    s32 j;
    s32 offset;
    s32 i;
    s32* cursor;

    base = D_801F1250;
    row = base[0].unk14;
    for (i = 0, offset = 0; offset < 0x2280; i++, offset += 0x114) {
        slot = &base[i];
        slot->unk0C = 0;
        slot->unk08 = 0;
        slot->unk04 = 0;
        *(s32*)((u8*)&D_801F1250 + offset) = 0;
        *(s32*)((u8*)&D_801F1250[0].unk10 + offset) = fillValue;
        j = 63;
        cursor = row + 63;
        for (; j >= 0; j--) {
            *cursor = 0;
            cursor--;
        }
        row += 69;
    }
}

void func_801B35F0(s32* q, s32 val) {
    s32 tail = q[1];
    s32 head = q[0];
    s32 next;
    s32 cap;
    s32 count = q[2];

    q[4] = head;
    next = head;
    cap = q[3];
    q[5 + next] = val;
    next = next + 1;
    count++;
    if (next >= cap) {
        next = 0;
    }
    if (cap <= count) {
        count = cap;
    }
    if (next == tail) {
        tail++;
        count--;
        if (tail >= cap) {
            tail = 0;
        }
    }
    q[0] = next;
    q[1] = tail;
    q[2] = count;
    q[3] = cap;
}

void func_801B3664(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    NightRenderContext* context;
    Choco0Data* effect;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rotation, &D_801F0C80);
    scale.vz = 0x1000;
    scale.vy = 0x1000;
    scale.vx = 0x1000;
    ScaleMatrix(&matrix, &scale);

    context = (NightRenderContext*)0x1F800000;
    context->Data = D_801DC62C;
    context->unk08 = 12;
    context->unk04 = (s32)g_cDb->unk70;
    context->Result = (s32)D_80163C74;
    D_80163C74 = (void*)func_801B140C(context, (effect->AnimationFrame + 1) << 6);

    if (effect->AnimationFrame >= 0x5A) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B3768(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    NightRenderContext* context;
    Choco0Data* slot;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = slot->Pos.vx;
    matrix.t[1] = slot->Pos.vy;
    matrix.t[2] = slot->Pos.vz;
    scale.vz = 0x1000;
    scale.vy = 0x1000;
    scale.vx = 0x1000;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    context = (NightRenderContext*)0x1F800000;
    context->Data = D_801DCD98;
    context->unk08 = 0xC;
    context->unk04 = (s32)&g_cDb->unk70;
    context->Result = (s32)D_80163C74;
    D_80163C74 = (void*)func_801B0B90(context, *(s16*)&slot->unk18);

    if (slot->AnimationFrame >= 0x28) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (slot->AnimationFrame < 0x10) {
            slot->Pos.vy += *(u16*)((u8*)&slot->unk18 + 2);
            *(s16*)&slot->unk18 -= *(u16*)((u8*)&slot->unk18 + 2);
        }
        slot->AnimationFrame++;
    }
}

void func_801B38DC(void) {
    Choco0Data* effect;
    HadesSlot* track;
    HadesQuadParams* context;
    SVECTOR* history;
    MATRIX* view;
    s32 point;
    s32 segment;
    s32 duration;
    s32 next;
    s32 i;
    s32 offset;

    context = (HadesQuadParams*)0x1F800000;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    track = &D_801F1250[*(s16*)&effect->unk1C];
    history = D_801F34D0[*(s16*)&effect->unk1C];
    if (D_80062D98 == 0) {
        history[track->unk00] = effect->Pos;
        func_801B35F0((s32*)track, (s32)&history[track->unk00]);
    }
    if (effect->AnimationFrame == 0) {
        effect->AnimationFrame++;
    } else {
        context->Color.Word = 0x400202;
        context->unkAC = context->unkB0 = 0x787878;
        point = track->unk04;
        duration = track->unk08 - 1;
        context->Origin = *(SVECTOR*)track->unk14[point];
        func_801B3434((u8*)context, (u16*)&context->Origin, 32, effect->Scale);
        view = &g_BattleWorldView;
        SetRotMatrix(view);
        SetTransMatrix(view);
        func_801B3354(context, 32);
        for (segment = 1; segment <= duration; segment++, point++) {
            if (point >= track->unk0C) {
                point = 0;
            }
            next = point + 1;
            if (next >= track->unk0C) {
                next = 0;
            }
            context->unk20 = context->unk1C;
            context->unkB4 = context->unkB0;
            context->Origin = *(SVECTOR*)track->unk14[next];
            for (i = 0, offset = 0; i < 32; i++, offset += 8) {
                D_801F77D0[i] = D_801F76D0[i];
                *(u16*)((u8*)&D_801F74D2 + offset) = context->Origin.vy;
            }
            func_801B3354(context, 32);
            func_801B2D04(context, segment, duration, 32);
        }
        if (effect->AnimationFrame >= 40) {
            effect->StartFrame = -1;
        }
        if (D_80062D98 == 0) {
            effect->Pos.vy += *(u16*)&effect->unk18;
            effect->AnimationFrame++;
        }
    }
}

void func_801B3BD4(void) {
    Choco0Data* effect;
    HadesSlot* track;
    HadesSlot* innerTrack;
    HadesQuadParams* context = (HadesQuadParams*)0x1F800000;
    SVECTOR* history;
    MATRIX* view;
    s32 point;
    s32 segment;
    s32 duration;
    s32 next;
    s32 index;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    index = *(s16*)&effect->unk1C;
    context->Rotation.vx = 0;
    context->Rotation.vy = effect->u.velocity.vy;
    context->Rotation.vz = 0;
    track = &D_801F1250[index];
    innerTrack = &D_801F1250[1] + index;
    history = D_801F34D0[index];
    RotMatrix(&context->Rotation, &context->Matrix);
    if (D_80062D98 == 0) {
        context->LeftOffset.vx = 0;
        context->LeftOffset.vy = 0;
        context->LeftOffset.vz = -effect->Scale;
        ApplyMatrixSV(&context->Matrix, &context->LeftOffset, &context->LeftOffset);
        history[track->unk00].vx = effect->Pos.vx + context->LeftOffset.vx;
        history[track->unk00].vy = effect->Pos.vy + context->LeftOffset.vy;
        history[track->unk00].vz = effect->Pos.vz + context->LeftOffset.vz;
        func_801B35F0((s32*)track, (s32)&history[track->unk00]);
        context->LeftOffset.vx = 0;
        context->LeftOffset.vy = 0;
        context->LeftOffset.vz = -effect->Scale - 100;
        ApplyMatrixSV(&context->Matrix, &context->LeftOffset, &context->LeftOffset);
        history[track->unk00].vx = effect->Pos.vx + context->LeftOffset.vx;
        history[track->unk00].vy = effect->Pos.vy + context->LeftOffset.vy;
        history[track->unk00].vz = effect->Pos.vz + context->LeftOffset.vz;
        func_801B35F0((s32*)innerTrack, (s32)&history[innerTrack->unk00]);
    }
    if (effect->AnimationFrame == 0) {
        effect->AnimationFrame++;
    } else {
        view = &g_BattleWorldView;
        SetRotMatrix(view);
        SetTransMatrix(view);
        context->Color.Word = 0x301818;
        context->unkAC = context->unkB0 = 0x100202;
        context->Color2.Word = 0x787878;
        context->unkBC = context->unkC0 = 0x480202;
        point = track->unk04;
        duration = track->unk08 - 1;
        context->Origin = *(SVECTOR*)track->unk14[point];
        context->Vertex.vx = context->Origin.vx;
        context->Vertex.vy = context->Origin.vy - 180;
        context->Vertex.vz = context->Origin.vz;
        context->LowerVertex.vx = context->Origin.vx;
        context->LowerVertex.vy = context->Origin.vy + 180;
        context->LowerVertex.vz = context->Origin.vz;
        context->InnerVertex = *(SVECTOR*)innerTrack->unk14[point];
        func_801B32FC((u8*)context, &context->Vertex, &context->LowerVertex, &context->InnerVertex);
        for (segment = 1; segment <= duration; segment++, point++) {
            if (point >= track->unk0C) {
                point = 0;
            }
            next = point + 1;
            if (next >= track->unk0C) {
                next = 0;
            }
            context->unk88 = context->unk68;
            context->unk8C = context->unk6C;
            context->unk90 = context->unk70;
            context->unk20 = context->unk1C;
            context->unkB4 = context->unkB0;
            context->unkC4 = context->unkC0;
            context->Origin = *(SVECTOR*)track->unk14[next];
            context->Vertex.vx = context->Origin.vx;
            context->Vertex.vy = context->Origin.vy - 180;
            context->Vertex.vz = context->Origin.vz;
            context->LowerVertex.vx = context->Origin.vx;
            context->LowerVertex.vy = context->Origin.vy + 180;
            context->LowerVertex.vz = context->Origin.vz;
            context->InnerVertex = *(SVECTOR*)innerTrack->unk14[next];
            func_801B32FC((u8*)context, &context->Vertex, &context->LowerVertex, &context->InnerVertex);
            func_801B2ED4(context, segment, duration);
        }
        if (effect->AnimationFrame >= 40) {
            effect->StartFrame = -1;
        }
        if (D_80062D98 == 0) {
            effect->u.velocity.vy += effect->u.stars.AngleStep;
            effect->AnimationFrame++;
        }
    }
}

void func_801B40FC(void) {
    Choco0Data* effect;
    HadesSlot* track;
    HadesQuadParams* context = (HadesQuadParams*)0x1F800000;
    SVECTOR* history;
    MATRIX* view;
    s32 point;
    s32 segment;
    s32 duration;
    s32 next;
    s32 effectIndex;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effectIndex = *(s16*)&effect->unk1C;
    context->Rotation.vx = 0;
    context->Rotation.vy = effect->u.velocity.vy;
    context->Rotation.vz = 0;
    track = &D_801F1250[effectIndex];
    history = D_801F34D0[effectIndex];
    RotMatrix(&context->Rotation, &context->Matrix);
    if (D_80062D98 == 0) {
        context->LeftOffset.vx = 0;
        context->LeftOffset.vy = 0;
        context->LeftOffset.vz = -effect->Scale;
        ApplyMatrixSV(&context->Matrix, &context->LeftOffset, &context->LeftOffset);
        history[track->unk00].vx = effect->Pos.vx + context->LeftOffset.vx;
        history[track->unk00].vy = effect->Pos.vy + context->LeftOffset.vy;
        history[track->unk00].vz = effect->Pos.vz + context->LeftOffset.vz;
        func_801B35F0((s32*)track, (s32)&history[track->unk00]);
    }
    if (effect->AnimationFrame == 0) {
        effect->AnimationFrame++;
    } else {
        context->LeftOffset.vx = -300;
        context->LeftOffset.vy = 0;
        context->LeftOffset.vz = 0;
        context->RightOffset.vx = 300;
        context->RightOffset.vy = 0;
        context->RightOffset.vz = 0;
        ApplyMatrixSV(&context->Matrix, &context->LeftOffset, &context->LeftOffset);
        ApplyMatrixSV(&context->Matrix, &context->RightOffset, &context->RightOffset);
        view = &g_BattleWorldView;
        SetRotMatrix(view);
        SetTransMatrix(view);
        context->Color.Word = 0x400202;
        context->unkAC = context->unkB0 = 0x787878;
        point = track->unk04;
        duration = track->unk08 - 1;
        context->Origin = *(SVECTOR*)track->unk14[point];
        context->Vertex.vx = context->Origin.vx + context->LeftOffset.vx;
        context->Vertex.vy = context->Origin.vy + context->LeftOffset.vy;
        context->Vertex.vz = context->Origin.vz + context->LeftOffset.vz;
        context->LowerVertex.vx = context->Origin.vx + context->RightOffset.vx;
        context->LowerVertex.vy = context->Origin.vy + context->RightOffset.vy;
        context->LowerVertex.vz = context->Origin.vz + context->RightOffset.vz;
        func_801B32FC((u8*)context, &context->Vertex, &context->LowerVertex, &context->Vertex);
        for (segment = 1; segment <= duration; segment++, point++) {
            if (point >= track->unk0C) {
                point = 0;
            }
            next = point + 1;
            if (next >= track->unk0C) {
                next = 0;
            }
            context->unk88 = context->unk68;
            context->unk8C = context->unk6C;
            context->unk20 = context->unk1C;
            context->unkB4 = context->unkB0;
            context->Origin = *(SVECTOR*)track->unk14[next];
            context->Vertex.vx = context->Origin.vx + context->LeftOffset.vx;
            context->Vertex.vy = context->Origin.vy + context->LeftOffset.vy;
            context->Vertex.vz = context->Origin.vz + context->LeftOffset.vz;
            context->LowerVertex.vx = context->Origin.vx + context->RightOffset.vx;
            context->LowerVertex.vy = context->Origin.vy + context->RightOffset.vy;
            context->LowerVertex.vz = context->Origin.vz + context->RightOffset.vz;
            func_801B32FC((u8*)context, &context->Vertex, &context->LowerVertex, &context->Vertex);
            func_801B30D0(context, segment, duration);
        }
        if (effect->AnimationFrame >= 40) {
            effect->StartFrame = -1;
        }
        if (D_80062D98 == 0) {
            effect->Pos.vy += *(u16*)&effect->unk18;
            effect->AnimationFrame++;
        }
    }
}

void func_801B45B4(void) {
    Choco0Data* effect;

    D_800D3544 = 0x140;
    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        effect->AnimationFrame++;
    }
}

void func_801B4600(void) {
    Choco0Data* effect;
    s32 brightness;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0) {
            D_800F5B70 = D_801F0FA4;
        }
        brightness = effect->AnimationFrame * 0x180;
        ((HadesFarColor*)&D_800F5B70)->Depth = brightness;
        D_800D3546 = brightness;
        if (effect->AnimationFrame > 6) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B46B0(void) {
    Choco0Data* effect;

    CompMatrix(&g_BattleWorldView, &D_801F0C60, &D_801F78D8);
    CompMatrix(&D_801F78D8, &D_801F7938, &D_801F7958);
    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        ((HadesFarColor*)&D_800F5B70)->Depth = 0xC00 - effect->AnimationFrame * 0x180;
        if (effect->AnimationFrame >= 7) {
            D_800F5B70.b = 0;
            D_800F5B70.g = 0;
            D_800F5B70.r = 0;
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B4798(void) {
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX transform;
    VECTOR scale;
    VECTOR normal;
    HadesGlowEffect* effect;
    ModelRenderDesc* context;
    s32 index;
    u8 brightness;
    s32 pulse;
    s32 x;
    s32 y;
    s32 z;
    s32 endFrame;
    s32 fadeFrame;

    effect = (HadesGlowEffect*)&g_BattleEffectSlots[g_BattleEffectCursor];
    index = effect->Index;
    rotation.vx = 0;
    rotation.vy = D_801F0FB8[index][0];
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    offset.vx = 0;
    offset.vy = -200;
    offset.vz = -2600;
    ApplyMatrix(&matrix, &offset, (VECTOR*)matrix.t);
    CompMatrix(&D_801F78D8, &D_801F0C80, &transform);
    CompMatrix(&transform, &matrix, &matrix);
    D_801F0FD8.frameIndex = (effect->AnimationFrame + effect->FrameOffset) % 8;
    if (effect->AnimationFrame < 8) {
        brightness = effect->AnimationFrame * 10;
    } else {
        endFrame = D_801F0FC8[index];
        brightness = 80;
        if (effect->AnimationFrame >= endFrame - 8) {
            fadeFrame = effect->AnimationFrame + 8;
            fadeFrame -= endFrame;
            brightness = 80 - fadeFrame * 10;
        }
    }
    D_801F0FD8.color.r = D_801F0FD8.color.g = D_801F0FD8.color.b = brightness;
    pulse = 0x1C20;
    scale.vx = scale.vy = scale.vz = pulse;
    rotation.vx = 0;
    rotation.vy = effect->FirstDirection * 0x800;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    VectorNormal((VECTOR*)matrix.t, &normal);
    pulse = -900;
    x = (normal.vx * pulse) >> 12;
    y = (normal.vy * pulse) >> 12;
    z = (normal.vz * pulse) >> 12;
    transform.t[0] = x + matrix.t[0];
    transform.t[1] = y + matrix.t[1];
    transform.t[2] = z + matrix.t[2];
    SetTransMatrix(&transform);
    D_80163C74 = func_800D4D90(&D_801F0FD8, g_cDb->unk70, 12, D_80163C74);
    D_801F0FD8.frameIndex = (D_801F0FD8.frameIndex + 4) % 8;
    rotation.vy = effect->SecondDirection * 0x800;
    RotMatrixYXZ(&rotation, &matrix);
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    D_80163C74 = func_800D4D90(&D_801F0FD8, g_cDb->unk70, 12, D_80163C74);
    context = (ModelRenderDesc*)0x1F800000;
    context->model = D_801DC250;
    context->flags = 0x88;
    context->uvOffset = 0;
    context->color = 0x1000 - (brightness << 5);
    context->tpage = 0;
    context->clut = 0;
    pulse = rsin(effect->Phase);
    if (pulse < 0) {
        pulse = -pulse;
    }
    pulse += 0x300;
    if (pulse > 0x1000) {
        pulse = 0x1000;
    }
    context->color = 0x1000 - ((pulse * (0x1000 - context->color)) >> 12);
    if (context->color < 0) {
        context->color = 0;
    }
    if (context->color > 0x1000) {
        context->color = 0x1000;
    }
    D_801F0FE4.m[0][0] = D_801F0FE4.m[1][1] = D_801F0FE4.m[2][2] = 0x2000;
    SetRotMatrix(&D_801F0FE4);
    // Self-store shown by the target.
    transform.t[0] = transform.t[0];
    transform.t[1] -= 50;
    SetTransMatrix(&transform);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(context, g_cDb->unk70, 12, D_80163C74);
    if (D_801F78D4 < 0) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (D_801F0FD8.frameIndex == 0) {
            effect->SecondDirection = rand() % 2;
        }
        if (D_801F0FD8.frameIndex == 4) {
            effect->FirstDirection = rand() % 2;
        }
        effect->Phase += D_801F0FA8[index][0];
        effect->AnimationFrame++;
    }
}

void func_801B4CAC(void) {
    Choco0Data* effect;
    Choco0Data* fresh;
    s32 index;
    s32 i;
    s32* frame;

    if (D_80062D98 == 0) {
        i = 0;
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        frame = D_801F1004;
        for (; i < 4; i++) {
            if (effect->AnimationFrame == *frame) {
                index = BattleEffectRegister(func_801B4798);
                fresh = &g_BattleEffectSlots[index];
                fresh->Scale = rand() % 2;
                ((s16*)fresh)[11] = fresh->Scale ^ 1;
                ((s16*)fresh)[12] = rand() % 8;
                ((s16*)fresh)[13] = (rand() % 4) << 10;
                ((s16*)fresh)[14] = i;
            }
            frame++;
        }
        if (effect->AnimationFrame >= D_801F1010) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B4DFC(void) {
    Choco0Data* effect;
    HadesSlot* slot;
    HadesQuadParams* work;
    SVECTOR* rotation;
    SVECTOR* initialVertex;
    SVECTOR* points;
    SVECTOR* firstVertex;
    SVECTOR* source;
    s32 effectIndex;
    s32 vertexIndex;
    s32 nextVertexIndex;
    s32 segmentCount;
    s32 vertexNumber;
    HadesQuadColor faceColor;
    s32 edgeColor;
    HadesQuadColor faceColor2;
    s32 edgeColor2;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effectIndex = *(s16*)&effect->unk1C;
    rotation = (SVECTOR*)0x1F8000C8;
    rotation->vx = 0;
    rotation->vy = ((u16*)D_801F1004)[effectIndex * 2 + 8] + (u16)effect->u.velocity.vy;
    rotation->vz = 0;
    slot = &D_801F1250[effectIndex];
    points = D_801F34D0[effectIndex];
    RotMatrix(rotation, (MATRIX*)0x1F8000D0);

    if (D_80062D98 == 0) {
        initialVertex = (SVECTOR*)0x1F800028;
        initialVertex->vx = 0;
        initialVertex->vy = 0;
        initialVertex->vz = -0xBB8;
        ApplyMatrixSV((MATRIX*)0x1F8000D0, initialVertex, points + slot->unk00);
        func_801B35F0(&slot->unk00, (s32)(points + slot->unk00));
    }
    work = (HadesQuadParams*)0x1F800000;
    if (effect->AnimationFrame == 0) {
        effect->AnimationFrame++;
        return;
    }

    SetRotMatrix(&D_801F78D8);
    SetTransMatrix(&D_801F78D8);
    faceColor = *(HadesQuadColor*)&D_801F1004[7];
    edgeColor = D_801F1004[6];
    faceColor2 = *(HadesQuadColor*)&D_801F1004[9];
    edgeColor2 = D_801F1004[8];
    work->Color = faceColor;
    work->unkB0 = edgeColor;
    work->unkAC = edgeColor;
    work->Color2 = faceColor2;
    work->unkC0 = edgeColor2;
    work->unkBC = edgeColor2;
    vertexIndex = slot->unk04;
    firstVertex = (SVECTOR*)slot->unk14[vertexIndex];
    segmentCount = slot->unk08 - 1;
    work->Vertex = *firstVertex;
    work->LowerVertex.vx = work->Vertex.vx;
    work->LowerVertex.vy = work->Vertex.vy - 0x3E8;
    work->LowerVertex.vz = work->Vertex.vz;
    func_801B32FC((u8*)work, &work->Vertex, &work->LowerVertex, &work->Vertex);
    for (vertexNumber = 1; vertexNumber <= segmentCount; vertexNumber++, vertexIndex++) {
        if (vertexIndex >= slot->unk0C) {
            vertexIndex = 0;
        }
        nextVertexIndex = vertexIndex + 1;
        if (nextVertexIndex >= slot->unk0C) {
            nextVertexIndex = 0;
        }
        work->unk88 = work->unk68;
        work->unk8C = work->unk6C;
        work->unk20 = work->unk1C;
        work->unkB4 = work->unkB0;
        work->unkC4 = work->unkC0;
        source = (SVECTOR*)slot->unk14[nextVertexIndex];
        work->Vertex = *source;
        work->LowerVertex.vx = work->Vertex.vx;
        work->LowerVertex.vy = work->Vertex.vy - 0x3E8;
        work->LowerVertex.vz = work->Vertex.vz;
        func_801B32FC((u8*)work, &work->Vertex, &work->LowerVertex, &work->Vertex);
        func_801B2B80(work, vertexNumber, segmentCount);
    }

    if (effect->AnimationFrame >= 0x3C) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 0x28) {
            vertexIndex = 0;
            for (; vertexIndex < 2; vertexIndex++) {
                slot->unk04++;
                if (slot->unk04 >= slot->unk0C) {
                    slot->unk04 = 0;
                }
                slot->unk08--;
                if (slot->unk08 < 3) {
                    effect->StartFrame = -1;
                    break;
                }
            }
        }
        effect->u.stars.Angle += 0x50;
        effect->AnimationFrame++;
    }
}

void func_801B51F0(void) {
    s32 i;
    s32 offset;
    s32* frames;
    Choco0Data* effect;
    Choco0Data* fresh;
    s32 slotOffset;
    HadesSlot* track;

    if (D_80062D98 == 0) {
        i = 0;
        offset = 0;
        frames = D_801F102C;
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        for (; i < 2; i++) {
            if (effect->AnimationFrame == *frames) {
                slotOffset = BattleEffectRegister(func_801B4DFC);
                slotOffset *= sizeof(Choco0Data);
                fresh = (Choco0Data*)((u8*)g_BattleEffectSlots + slotOffset);
                fresh->u.stars.Angle = 0;
                *(s16*)&fresh->unk1C = i;
                track = (HadesSlot*)((u8*)D_801F1250 + offset);
                track->unk08 = 0;
                track->unk04 = 0;
                *(s32*)((u8*)D_801F1250 + offset) = 0;
                *(s32*)((u8*)&D_801F1250[0].unk0C + offset) = 0x2C;
            }
            frames++;
            offset += sizeof(HadesSlot);
        }
        if (effect->AnimationFrame >= D_801F1030) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B5310(void) {
    MATRIX matrix;
    s32 i;
    Choco0Data* effect;
    HadesSpark* particles;
    HadesSpark* particle;
    HadesSpark* newParticle;
    HadesSpark* freeParticle;
    s32 baseScale;
    s32 angle;
    s32 radius;
    s32 speed;
    u16* frameIndex;
    MATRIX* rotation;
    s32 freeIndex;

    i = 0;
    frameIndex = D_801F103C;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation = &D_801F1040;
    particles = ((HadesSpark(*)[300])D_801F1240)[*(s16*)&effect->unk1C];
    for (; i < 300; i++) {
        particle = &particles[i];
        if (particle->Active) {
            *frameIndex = particle->AnimationFrame | 0x8000;
            frameIndex[1] = 0x40;
            rotation->m[0][0] = rotation->m[1][1] = rotation->m[2][2] = particle->Scale;
            rotation->t[0] = particle->Pos.vx;
            rotation->t[1] = particle->Pos.vy;
            rotation->t[2] = particle->Pos.vz;
            CompMatrix(&D_801F78D8, rotation, &matrix);
            SetRotMatrix(rotation);
            SetTransMatrix(&matrix);
            D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameIndex - 8), g_cDb->unk70, 12, D_80163C74);
            if (D_80062D98 == 0) {
                particle->Pos.vx += particle->Velocity.vx;
                particle->Pos.vz += particle->Velocity.vz;
                particle->Velocity.vx -= particle->Velocity.vx >> 3;
                particle->Velocity.vz -= particle->Velocity.vz >> 3;
                particle->Scale += 16;
                if (particle->AnimationFrame >= 15) {
                    particle->Active = 0;
                }
                particle->AnimationFrame++;
            }
        }
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 72) {
            effect->StartFrame = -1;
        }
        if (effect->AnimationFrame < 54) {
            baseScale = 0x1900;
            if (*(s16*)&effect->unk18 >= 25) {
                *(s16*)&effect->unk18 = 24;
            }
            (*(s16*)&effect->unk18)++;
            for (i = 0; i < *(s16*)&effect->unk18; i++) {
                for (freeIndex = 0, freeParticle = particles; freeIndex < 300; freeIndex++, freeParticle++) {
                    if (!freeParticle->Active) {
                        break;
                    }
                }
                if (freeIndex >= 300) {
                    break;
                }
                newParticle = (HadesSpark*)(freeIndex * sizeof(*particles) + (u32)particles);
                newParticle->Active = 1;
                newParticle->AnimationFrame = 0;
                angle = rand() % 4096;
                radius = rand() % 240 + D_801F78D0;
                newParticle->Pos.vx = effect->Pos.vx + ((rcos(angle) * radius) >> 12);
                newParticle->Pos.vy = effect->Pos.vy - rand() % 40;
                newParticle->Pos.vz = effect->Pos.vz - ((rsin(angle) * radius) >> 12);
                speed = rand() % 95 + 190;
                radius = effect->u.velocity.vy + speed;
                newParticle->Velocity.vx = (rcos(angle) * radius) >> 12;
                newParticle->Velocity.vz = -((rsin(angle) * radius) >> 12);
                angle = rand() % 3328 + 1536;
                newParticle->Scale = (baseScale * angle) >> 12;
            }
            effect->u.velocity.vy += effect->u.velocity.pad;
            if (effect->u.velocity.vy < 0) {
                effect->u.velocity.vy = 0;
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B5790(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    Choco0Data* effect;
    NightRenderContext* context;
    s32 frame;
    s32 animationFrame;
    s16 height;
    s16 updatedScale;
    char pad[8]; // The original frame reserves an unused doubleword.

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = effect->u.stars.Angle + 100;
    rotation.vz = 0;
    RotMatrix(&rotation, &D_801F0C80);
    matrix = D_801F0C80;
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    scale.vx = scale.vz = 0x2000;
    scale.vy = *(s16*)&effect->unk18;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&D_801F78D8, &D_801F0C80, &D_801F78F8);
    CompMatrix(&D_801F78D8, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    context = (NightRenderContext*)0x1F800000;
    context->Data = D_801DC62C;
    context->unk08 = 12;
    context->unk04 = (s32)&g_cDb->unk70;
    context->Result = (s32)D_80163C74;
    D_80163C74 = (void*)func_801B140C(context, effect->Scale);
    if (D_80062D98 == 0) {
        animationFrame = frame = effect->AnimationFrame;
        if (frame < 2) {
            effect->u.velocity.vx += effect->u.velocity.pad;
            D_801F78D0 = (s16)(effect->u.velocity.vx / 3) * 2 - 100;
        } else {
            frame -= 2;
            if (frame < 12) {
                height = effect->u.velocity.vx + effect->u.velocity.pad;
                updatedScale = effect->Scale + effect->unk16;
                effect->Scale = updatedScale;
                effect->u.velocity.vx = height;
                D_801F78D0 = (s16)(height / 3) * 2 - 100;
            } else {
                frame -= 12;
                if (frame < 8) {
                    effect->Scale = 1550;
                    g_BattleWorldView.u.sub.trans.vy = (effect->AnimationFrame & 1) * 35;
                    D_801F78D0 = (s16)(effect->u.velocity.vx / 3) * 2 - 100;
                } else {
                    frame -= 8;
                    if (frame < 32) {
                        effect->u.velocity.vy += effect->u.velocity.vz;
                        effect->u.velocity.vz -= effect->u.velocity.vz >> 3;
                        D_801F0C80.t[1] = -(frame * 12);
                        *(s16*)&effect->unk18 += ((u16*)&effect->unk18)[1];
                        g_BattleWorldView.u.sub.trans.vy = (effect->AnimationFrame & 1) * 70;
                    } else {
                        frame -= 32;
                        if (frame < 34) {
                            g_BattleWorldView.u.sub.trans.vy = (animationFrame & 1) * 70;
                        } else {
                            frame -= 34;
                            if (frame < 99) {
                                g_BattleWorldView.u.sub.trans.vy = 0;
                            } else if (D_801F78D4 < 0) {
                                effect->StartFrame = -1;
                            }
                        }
                    }
                }
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B5B00(void) {
    HadesPathParticle* table;
    s32 i;
    Choco0Data* fresh;
    Choco0Data* effect;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 6) {
            fresh = &g_BattleEffectSlots[BattleEffectRegister(func_801B5790)];
            fresh->u.velocity.pad = 0xFA;
            fresh->u.velocity.vz = 0x4C;
            fresh->unk16 = 0x78;
            fresh->u.velocity.vx = 0;
            fresh->u.velocity.vy = 0;
            *(s16*)&fresh->unk18 = 0;
            fresh->Scale = 0;
            *(s16*)((u8*)&fresh->unk18 + 2) = 0x9D;
            fresh = &g_BattleEffectSlots[BattleEffectRegister(func_801B5310)];
            table = (HadesPathParticle*)D_801F1240 + 299;
            fresh->Pos.vy = -0x6E;
            fresh->u.velocity.vy = 0xBE;
            fresh->u.velocity.pad = -8;
            fresh->Pos.vz = 0;
            fresh->Pos.vx = 0;
            *(s16*)&fresh->unk18 = 4;
            *(s16*)&fresh->unk1C = 0;
            for (i = 299; i >= 0; i--) {
                table->Frame = 0;
                table--;
            }
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B5C1C(void) {
    MATRIX matrix;
    s32 i;
    Choco0Data* effect;
    HadesSpark* particles;
    HadesSpark* particle;
    HadesSpark* newParticle;
    HadesSpark* freeParticle;
    s32 baseScale;
    s32 angle;
    s32 radius;
    s32 speed;
    u16* frameIndex;
    MATRIX* rotation;
    s32 freeIndex;

    i = 0;
    frameIndex = D_801F1068;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation = &D_801F106C;
    particles = ((HadesSpark(*)[300])D_801F1240)[*(s16*)&effect->unk1C];
    for (; i < 300; i++) {
        particle = &particles[i];
        if (particle->Active) {
            *frameIndex = particle->AnimationFrame | 0x8000;
            frameIndex[1] = 0x40;
            rotation->m[0][0] = rotation->m[1][1] = rotation->m[2][2] = particle->Scale;
            rotation->t[0] = particle->Pos.vx;
            rotation->t[1] = particle->Pos.vy;
            rotation->t[2] = particle->Pos.vz;
            CompMatrix(&D_801F78D8, rotation, &matrix);
            SetRotMatrix(rotation);
            SetTransMatrix(&matrix);
            D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameIndex - 8), g_cDb->unk70, 12, D_80163C74);
            if (D_80062D98 == 0) {
                particle->Pos.vx += particle->Velocity.vx;
                particle->Pos.vz += particle->Velocity.vz;
                particle->Velocity.vx -= particle->Velocity.vx >> 3;
                particle->Velocity.vz -= particle->Velocity.vz >> 3;
                particle->Scale -= 8;
                if (particle->AnimationFrame >= 15) {
                    particle->Active = 0;
                }
                particle->AnimationFrame++;
            }
        }
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 36) {
            effect->StartFrame = -1;
        }
        if (effect->AnimationFrame < 20) {
            baseScale = 0x1900;
            if (*(s16*)&effect->unk18 >= 6) {
                *(s16*)&effect->unk18 = 5;
            }
            (*(s16*)&effect->unk18)++;
            for (i = 0; i < *(s16*)&effect->unk18; i++) {
                for (freeIndex = 0, freeParticle = particles; freeIndex < 300; freeIndex++, freeParticle++) {
                    if (!freeParticle->Active) {
                        break;
                    }
                }
                if (freeIndex >= 300) {
                    break;
                }
                newParticle = (HadesSpark*)(freeIndex * sizeof(*particles) + (u32)particles);
                newParticle->Active = 1;
                newParticle->AnimationFrame = 0;
                angle = rand() % 4096;
                radius = rand() % 90 + 180;
                newParticle->Pos.vx = effect->Pos.vx + ((rcos(angle) * radius) >> 12);
                newParticle->Pos.vy = effect->Pos.vy - rand() % 30;
                newParticle->Pos.vz = effect->Pos.vz - ((rsin(angle) * radius) >> 12);
                speed = rand() % 55 + 110;
                radius = effect->u.velocity.vy + speed;
                newParticle->Velocity.vx = (rcos(angle) * radius) >> 12;
                newParticle->Velocity.vz = -((rsin(angle) * radius) >> 12);
                angle = rand() % 2944 + 1408;
                newParticle->Scale = (baseScale * angle) >> 12;
            }
            effect->u.velocity.vy += effect->u.velocity.pad;
            if (effect->u.velocity.vy < 0) {
                effect->u.velocity.vy = 0;
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B60A0(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    NightRenderContext* context;
    Choco0Data* effect;
    s32 idx;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    idx = *(s16*)&effect->unk1C;

    rot.vx = 0;
    rot.vy = D_801F10AC[idx * 2];
    rot.vz = 0;
    RotMatrix(&rot, &matrix);

    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;

    scale.vx = scale.vz = (D_801F108C[idx] << 12) / 320;
    scale.vy = (D_801F109C[idx] << 12) / 2805;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&D_801F78D8, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    context = (NightRenderContext*)0x1F800000;
    context->Data = D_801DCD98;
    context->unk08 = 0xC;
    context->unk04 = (s32)&g_cDb->unk70;
    context->Result = (s32)D_80163C74;
    D_80163C74 = (void*)func_801B0B90(context, *(s16*)&effect->unk18);

    if (D_801F78D4 < 0) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < *(s16*)((u8*)&effect->unk1C + 2)) {
            effect->Pos.vy += effect->u.velocity.vy;
            effect->u.velocity.vy -= effect->u.velocity.vy >> 3;
            if (effect->Pos.vy < 0) {
                effect->Pos.vy = 0;
            }
            *(s16*)&effect->unk18 += *(u16*)((u8*)&effect->unk18 + 2);
            *(s16*)((u8*)&effect->unk18 + 2) -= *(s16*)((u8*)&effect->unk18 + 2) >> 3;
            if (*(s16*)&effect->unk18 > 0) {
                *(s16*)&effect->unk18 = 0;
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B62E0(void) {
    Choco0Data* effect;
    Choco0Data* slots;
    Choco0Data* first;
    Choco0Data* second;
    HadesSpark* timerBase;
    s32 i;
    s32 j;
    s32 index;
    s32 tableOffset;
    s32 group;
    // Signed byte offsets keep the table and particle index calculations in the original form.

    if (D_80062D98 == 0) {
        i = 0;
        effect = (Choco0Data*)((g_BattleEffectCursor << 5) + (s32)g_BattleEffectSlots);
        slots = g_BattleEffectSlots;
        tableOffset = 0x1C20;
        group = 1;
        for (; i < 4; tableOffset += 0x1C20, i++, group++) {
            if (effect->AnimationFrame == *((s32*)((s32)D_801F10EC + i * (s32)sizeof(s32)))) {
                index = BattleEffectRegister(func_801B60A0);
                first = (Choco0Data*)((index << 5) + (s32)slots);
                first->Pos.vx = ((HadesU16Entry*)((s32)D_801F10CC + i * (s32)sizeof(HadesU16Entry)))->value;
                first->Pos.vy = ((HadesU16Entry*)((s32)D_801F10FC + i * (s32)sizeof(HadesU16Entry)))->value;
                first->Pos.vz = ((HadesU16Entry*)((s32)D_801F10DC + i * (s32)sizeof(HadesU16Entry)))->value;
                first->u.velocity.vy = -((s32)first->Pos.vy / 7);
                ((s16*)&first->unk18)[0] = -0xAF5;
                ((s16*)&first->unk18)[1] = 0x190;
                ((s16*)&first->unk1C)[0] = i;
                ((s16*)&first->unk1C)[1] = ((HadesU16Entry*)((s32)D_801F10BC + i * (s32)sizeof(HadesU16Entry)))->value;

                index = BattleEffectRegister(func_801B5C1C);
                second = (Choco0Data*)((index << 5) + (s32)slots);
                second->Pos = first->Pos;
                timerBase = (HadesSpark*)D_801F1240;
                second->Pos.vy = -0x46;
                second->u.velocity.vy = 0x6E;
                second->u.velocity.pad = -8;
                ((s16*)&second->unk18)[0] = 2;
                ((s16*)&second->unk1C)[0] = group;
                for (j = 0; j < 300; j++) {
                    ((HadesSpark*)((s32)timerBase + (j * (s32)sizeof(HadesSpark) + tableOffset)))->Active = 0;
                }
            }
        }
        if (effect->AnimationFrame >= D_801F10EC[3]) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B64FC(void) {
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX translation;
    VECTOR scale;
    VECTOR direction;
    HadesGlowEffect* effect;
    ModelRenderDesc* context;
    CVECTOR* color;
    SpriteRenderDesc* sprite;
    s32 index;
    u8 brightness;
    s32 intensity;

    effect = (HadesGlowEffect*)&g_BattleEffectSlots[g_BattleEffectCursor];
    index = effect->Index;
    offset.vx = D_801F110C[index][0];
    offset.vy = 10;
    offset.vz = D_801F111C[index][0];
    ApplyMatrix(&D_801F7918, &offset, (VECTOR*)matrix.t);
    matrix.t[0] += D_801F7918.t[0];
    matrix.t[1] += D_801F7918.t[1];
    matrix.t[2] += D_801F7918.t[2];
    D_801F113C.frameIndex = (effect->AnimationFrame + effect->FrameOffset) % 8;
    if (effect->AnimationFrame >= 8) {
        brightness = 80;
    } else {
        brightness = effect->AnimationFrame * 10;
    }
    color = &D_801F113C.color;
    color->r = color->g = color->b = brightness;
    intensity = 0x1900;
    scale.vx = scale.vy = scale.vz = intensity;
    rotation.vx = 0;
    rotation.vy = effect->FirstDirection * 2048;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    VectorNormal((VECTOR*)&matrix.t, &direction);
    intensity = -800;
    translation.t[0] = ((direction.vx * intensity) >> 12) + matrix.t[0];
    translation.t[1] = ((direction.vy * intensity) >> 12) + matrix.t[1];
    translation.t[2] = ((direction.vz * intensity) >> 12) + matrix.t[2];
    SetTransMatrix(&translation);
    sprite = (SpriteRenderDesc*)(color - 1);
    D_80163C74 = func_800D4D90(sprite, g_cDb->unk70, 12, D_80163C74);
    D_801F113C.frameIndex = (D_801F113C.frameIndex + 4) % 8;
    rotation.vy = effect->SecondDirection * 2048;
    RotMatrixYXZ(&rotation, &matrix);
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    D_80163C74 = func_800D4D90(sprite, g_cDb->unk70, 12, D_80163C74);
    context = (ModelRenderDesc*)0x1F800000;
    context->model = D_801DC250;
    context->flags = 0x88;
    context->uvOffset = 0;
    context->color = 0x1000 - (brightness << 6);
    context->tpage = 0;
    context->clut = 0;
    if (context->color < 0) {
        context->color = 0;
    }
    intensity = rsin(effect->Phase);
    if (intensity < 0) {
        intensity = -intensity;
    }
    intensity += 0x300;
    if (intensity > 0x1000) {
        intensity = 0x1000;
    }
    context->color = 0x1000 - ((intensity * (0x1000 - context->color)) >> 12);
    if (context->color < 0) {
        context->color = 0;
    }
    D_801F1148.m[0][0] = D_801F1148.m[1][1] = D_801F1148.m[2][2] = 0x1CCC;
    SetRotMatrix(&D_801F1148);
    // Self-store present in the target.
    translation.t[0] += 0;
    translation.t[1] -= 50;
    SetTransMatrix(&translation);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(context, g_cDb->unk70, 12, D_80163C74);
    if (D_801F78D4 < 0) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (D_801F113C.frameIndex == 0) {
            effect->SecondDirection = rand() % 2;
        }
        if (D_801F113C.frameIndex == 4) {
            effect->FirstDirection = rand() % 2;
        }
        effect->Phase += D_801F112C[index][0];
        effect->AnimationFrame++;
    }
}

void func_801B69C4(void) {
    SVECTOR rot;
    SVECTOR rot2;
    MATRIX m1;
    MATRIX m2;
    VECTOR scale;
    NightRenderContext* context;
    Choco0Data* effect;
    s32 result;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];

    rot.vx = 0;
    rot.vy = 0x264;
    rot.vz = 0;
    RotMatrix(&rot, &m1);

    rot2.vx = 0;
    rot2.vy = 0x834;
    rot2.vz = 0;

    rot.vx = effect->u.stars.unk0C;
    rot.vy = 0x12C;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m2);
    MulMatrix2(&m2, &m1);
    ApplyMatrix(&m2, &rot2, (VECTOR*)m1.t);
    m1.t[1] += -0x19C8;
    scale.vx = scale.vy = scale.vz = 0x1656;
    ScaleMatrix(&m1, &scale);
    CompMatrix(&D_801F78D8, &m1, &D_801F7918);
    SetRotMatrix(&D_801F7918);
    SetTransMatrix(&D_801F7918);

    context = (NightRenderContext*)0x1F800000;
    context->Data = D_801DB700;
    context->unk04 = 0x80;
    ((s16*)context)[4] = 0;
    ((s16*)context)[5] = 0;
    ((s16*)context)[6] = 0x20;
    ((s16*)context)[7] = 0;

    if (effect->AnimationFrame < 0xC) {
        context->unk04 = 0x88;
        ((s16*)context)[5] = 0x1000 - effect->AnimationFrame * 341;
    }

    SetFarColor(0, 0, 0);

    result = (s32)func_800D29D4((ModelRenderDesc*)0x1F800000, g_cDb->unk70, 12, D_80163C74);
    context->Data = D_801DD3B4;
    D_80163C74 = (void*)result;
    context->unk04 = 0xA0;
    D_80163C74 = func_800D29D4((ModelRenderDesc*)0x1F800000, g_cDb->unk70, 12, (void*)result);

    if (D_801F78D4 < 0) {
        effect->StartFrame = -1;
    }

    if (D_80062D98 == 0) {
        effect->u.stars.unk0C = ((u32)(rcos(((s16*)effect)[9]) * 25)) >> 9;
        ((u16*)effect)[9] += 0x40;
        ((u16*)effect)[1]++;
    }
}

void func_801B64FC(void);
void func_801B69C4(void);

void func_801B6C34(void) {
    Choco0Data* effect;
    Choco0Data* fresh;
    s32 index;
    s32 i;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 2) {
            index = BattleEffectRegister(func_801B69C4);
            fresh = &g_BattleEffectSlots[index];
            ((s16*)fresh)[6] = 0xC8;
            ((s16*)fresh)[9] = 0x40;
            for (i = 0; i < 4; i++) {
                index = BattleEffectRegister(func_801B64FC);
                fresh = &g_BattleEffectSlots[index];
                fresh->Scale = rand() % 2;
                ((s16*)fresh)[11] = fresh->Scale ^ 1;
                ((s16*)fresh)[12] = rand() % 8;
                ((s16*)fresh)[13] = (rand() % 4) << 10;
                ((s16*)fresh)[14] = i;
            }
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B6D74(void) {
    Choco0Data* effect;
    HadesSlot* track;
    HadesQuadParams* context = (HadesQuadParams*)0x1F800000;
    SVECTOR* history;
    s32 point;
    s32 segment;
    s32 duration;
    s32 next;
    s32 i;
    s32 index;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    index = *(s16*)&effect->unk1C;
    context->Rotation.vx = 0;
    context->Rotation.vy = effect->u.velocity.vy;
    context->Rotation.vz = 0;
    track = &D_801F1250[index];
    history = D_801F34D0[index];
    RotMatrix(&context->Rotation, &context->Matrix);
    if (effect->AnimationFrame == 0) {
        context->LeftOffset.vx = 0;
        context->LeftOffset.vy = 0;
        context->LeftOffset.vz = -*(u16*)&effect->unk18;
        ApplyMatrixSV(&context->Matrix, &context->LeftOffset, &context->LeftOffset);
        context->LeftOffset.vx += effect->Pos.vx;
        context->LeftOffset.vy += effect->Pos.vy;
        context->LeftOffset.vz += effect->Pos.vz;
        for (i = 0; i < track->unk0C - 1; i++) {
            history[track->unk00].vx = context->LeftOffset.vx;
            history[track->unk00].vy = context->LeftOffset.vy;
            history[track->unk00].vz = context->LeftOffset.vz;
            func_801B35F0((s32*)track, (s32)&history[track->unk00]);
            context->LeftOffset.vy += ((u16*)&effect->unk18)[1];
        }
    }
    context->LeftOffset.vx = -(effect->Scale >> 1);
    context->LeftOffset.vy = 0;
    context->LeftOffset.vz = 0;
    context->RightOffset.vx = effect->Scale >> 1;
    context->RightOffset.vy = 0;
    context->RightOffset.vz = 0;
    ApplyMatrixSV(&context->Matrix, &context->LeftOffset, &context->LeftOffset);
    ApplyMatrixSV(&context->Matrix, &context->RightOffset, &context->RightOffset);
    SetRotMatrix(&D_801F78D8);
    SetTransMatrix(&D_801F78F8);
    context->Color.Word = *(s32*)&D_801F116C;
    context->unkAC = context->unkB0 = *(s32*)&D_801F1168;
    point = track->unk04;
    duration = track->unk08 - 1;
    context->Origin = *(SVECTOR*)track->unk14[point];
    context->Vertex.vx = context->Origin.vx + context->LeftOffset.vx;
    context->Vertex.vy = context->Origin.vy + context->LeftOffset.vy;
    context->Vertex.vz = context->Origin.vz + context->LeftOffset.vz;
    context->LowerVertex.vx = context->Origin.vx + context->RightOffset.vx;
    context->LowerVertex.vy = context->Origin.vy + context->RightOffset.vy;
    context->LowerVertex.vz = context->Origin.vz + context->RightOffset.vz;
    func_801B32FC((u8*)context, &context->Vertex, &context->LowerVertex, &context->Vertex);
    for (segment = 1; segment <= duration; segment++, point++) {
        if (point >= track->unk0C) {
            point = 0;
        }
        next = point + 1;
        if (next >= track->unk0C) {
            next = 0;
        }
        context->unk88 = context->unk68;
        context->unk8C = context->unk6C;
        context->unk20 = context->unk1C;
        context->unkB4 = context->unkB0;
        context->Origin = *(SVECTOR*)track->unk14[next];
        context->Vertex.vx = context->Origin.vx + context->LeftOffset.vx;
        context->Vertex.vy = context->Origin.vy + context->LeftOffset.vy;
        context->Vertex.vz = context->Origin.vz + context->LeftOffset.vz;
        context->LowerVertex.vx = context->Origin.vx + context->RightOffset.vx;
        context->LowerVertex.vy = context->Origin.vy + context->RightOffset.vy;
        context->LowerVertex.vz = context->Origin.vz + context->RightOffset.vz;
        func_801B32FC((u8*)context, &context->Vertex, &context->LowerVertex, &context->Vertex);
        func_801B30D0(context, segment, duration);
    }
    if (effect->AnimationFrame >= ((s16*)&effect->unk1C)[1] - 1) {
        effect->StartFrame = -1;
        D_801F124C--;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < ((s16*)&effect->unk1C)[1] / 2) {
            effect->Scale += effect->unk16;
        } else {
            effect->Scale -= effect->unk16;
        }
        effect->AnimationFrame++;
    }
}

void func_801B7270(void) {
    Choco0Data* effect;
    Choco0Data* fresh;
    HadesSlot* track;
    s32 count;
    s32 i;
    u16 frame;
    s32 frameBase;
    s16 initialScale;
    s32 value;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0) {
            ((s16*)&effect->unk1C)[1] = 1;
        }
        frame = effect->AnimationFrame;
        if ((u32)(frame - 2) < 17) {
            count = ((s16*)&effect->unk1C)[1];
            if ((s16)((s16)frame % 3) == 0) {
                ((s16*)&effect->unk1C)[1]++;
            }
            if (count >= 6) {
                count = 5;
            }
            for (i = 0; i < count; i++) {
                if (D_801F124C >= 31) {
                    break;
                }
                fresh = &g_BattleEffectSlots[BattleEffectRegister(func_801B6D74)];
                fresh->Pos.vz = 0;
                fresh->Pos.vx = 0;
                fresh->Pos.vy = 0;
                fresh->u.stars.Angle = rand() % 2048 + D_801F124C * 300;
                // Dead store: frameBase keeps the frame-dependent scale term grouped.
                value = rand() % 370 + (frameBase = effect->AnimationFrame + 130);
                initialScale = value / 2;
                fresh->unk16 = initialScale;
                fresh->Scale = initialScale;
                ((s16*)&fresh->unk18)[0] = rand() % 1250 + 1550;
                ((s16*)&fresh->unk18)[1] = -(rand() % 250 + 250);
                value = (u16)D_801F124C;
                ((s16*)&fresh->unk1C)[0] = value;
                ((s16*)&fresh->unk1C)[1] = rand() % 4 + 4;
                track = &D_801F1250[D_801F124C];
                track->unk08 = 0;
                track->unk04 = 0;
                D_801F1250[D_801F124C].unk0C = 14;
                D_801F1250[D_801F124C].unk00 = 0;
                D_801F124C++;
            }
        }
        if (effect->AnimationFrame >= 18) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B7594(void) {
    Choco0Data* effect;
    HadesSlot* track;
    HadesQuadParams* context;
    SVECTOR* history;
    s32 point;
    s32 segment;
    s32 duration;
    s32 next;
    s32 i;
    s32 offset;
    s32 frame;
    s32 interpolation;

    context = (HadesQuadParams*)0x1F800000;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    track = &D_801F1250[*(s16*)&effect->unk1C];
    history = D_801F34D0[*(s16*)&effect->unk1C];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0 || (effect->AnimationFrame >= 2 && effect->AnimationFrame <= 4)) {
            history[track->unk00] = effect->Pos;
            func_801B35F0((s32*)track, (s32)&history[track->unk00]);
        }
    }
    if (effect->AnimationFrame == 0) {
        effect->AnimationFrame++;
    } else {
        context->Color.Word = *(s32*)&D_801F117C;
        context->unkAC = context->unkB0 = *(s32*)&D_801F1178;
        point = track->unk04;
        duration = track->unk08 - 1;
        context->Origin = *(SVECTOR*)track->unk14[point];
        func_801B3434((u8*)context, (u16*)&context->Origin, 32, 0xBB8);
        SetRotMatrix(&D_801F78D8);
        SetTransMatrix(&D_801F78F8);
        func_801B3354(context, 32);
        for (segment = 1; segment <= duration; segment++, point++) {
            if (point >= track->unk0C) {
                point = 0;
            }
            next = point + 1;
            if (next >= track->unk0C) {
                next = 0;
            }
            context->unk20 = context->unk1C;
            context->unkB4 = context->unkB0;
            context->Origin = *(SVECTOR*)track->unk14[next];
            for (i = 0, offset = 0; i < 32; i++, offset += 8) {
                D_801F77D0[i] = D_801F76D0[i];
                *(u16*)((u8*)&D_801F74D2 + offset) = context->Origin.vy;
            }
            func_801B3354(context, 32);
            func_801B2D04(context, segment, duration, 32);
        }
        if (D_80062D98 == 0) {
            frame = effect->AnimationFrame;
            if (frame < 2) {
            } else {
                frame -= 2;
                if (frame < 3) {
                    effect->Pos.vy += ((u16*)&effect->unk18)[1];
                } else {
                    frame -= 3;
                    if (frame < 8) {
                        interpolation = (frame + 1) << 9;
                        if (interpolation > 0x1000) {
                            interpolation = 0x1000;
                        }
                        SetFarColor(D_801F1170.r, D_801F1170.g, D_801F1170.b);
                        DpqColor(&D_801F1174, interpolation, &D_801F117C);
                    } else {
                        frame -= 8;
                        if (frame < 6) {
                            D_801F1174 = D_801F1170;
                        } else {
                            frame -= 6;
                            if (frame < 10) {
                                interpolation = frame * 409;
                                SetFarColor(0, 0, 0);
                                DpqColor(&D_801F1170, interpolation, &D_801F1178);
                                DpqColor(&D_801F1174, interpolation, &D_801F117C);
                            } else {
                                effect->StartFrame = -1;
                            }
                        }
                    }
                }
            }
            effect->AnimationFrame++;
        }
    }
}

void func_801B7594(void);

void func_801B79A4(void) {
    Choco0Data* effect;
    Choco0Data* fresh;
    s32 index;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 8) {
            index = BattleEffectRegister(func_801B7594);
            fresh = &g_BattleEffectSlots[index];
            ((s16*)fresh)[13] = -0xD48;
            fresh->Pos.vz = 0;
            fresh->Pos.vx = 0;
            fresh->Pos.vy = 0;
            ((s16*)fresh)[14] = 0x1F;
            D_801F33C8 = 5;
            D_801F33C4 = 0;
            D_801F33C0 = 0;
            D_801F33BC = 0;
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B7A70(void) {
    MATRIX matrix;
    s32 i;
    Choco0Data* effect;
    HadesAshParticle* particles;
    HadesAshParticle* particle;
    HadesAshParticle* fresh;
    HadesAshParticle* freeParticle;
    s32 count;
    s32 baseScale;
    s32 angle;
    s32 radius;
    u16* frameIndex;
    MATRIX* rotation;
    s32 freeIndex;

    i = 0;
    frameIndex = D_801F1188;
    rotation = &D_801F118C;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    particles = (HadesAshParticle*)((u8*)D_801F1240 + 0x8CA0);
    for (; i < 200; i++) {
        particle = &particles[i];
        if (particle->Active) {
            *frameIndex = particle->AnimationFrame;
            ((u32*)frameIndex)[-1] = D_801F0CA8[particle->ColorIndex];
            rotation->m[0][0] = rotation->m[1][1] = rotation->m[2][2] = particle->Scale;
            rotation->t[0] = particle->Pos.vx;
            rotation->t[1] = particle->Pos.vy;
            rotation->t[2] = particle->Pos.vz;
            CompMatrix(&D_801F7958, rotation, &matrix);
            SetRotMatrix(rotation);
            SetTransMatrix(&matrix);
            D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameIndex - 8), g_cDb->unk70, 12, D_80163C74);
            if (D_80062D98 == 0) {
                particle->Pos.vx += particle->Velocity.vx;
                particle->Pos.vy += particle->Velocity.vy;
                particle->Pos.vz += particle->Velocity.vz;
                particle->Velocity.vx -= particle->Velocity.vx >> 4;
                particle->Velocity.vz -= particle->Velocity.vz >> 4;
                particle->Scale -= particle->Pos.pad;
                particle->Velocity.vy += particle->Velocity.pad;
                if (particle->AnimationFrame < 5) {
                    particle->Velocity.pad++;
                }
                if (particle->AnimationFrame >= 15 || particle->Scale < 0) {
                    particle->Active = 0;
                }
                particle->AnimationFrame++;
            }
        }
    }
    if (D_80062D98 == 0) {
        BattleEnqueueLoadImage(&D_801F11AC, D_801F7978[(s16)(effect->AnimationFrame % 15)]);
        if (D_801F78D4 < 0) {
            effect->StartFrame = -1;
        }
        // Set-once named constant local.
        baseScale = 0xE38;
        count = rand() % 6 + 6;
        for (i = 0; i < count; i++) {
            for (freeIndex = 0, freeParticle = particles; freeIndex < 200; freeIndex++, freeParticle++) {
                if (!freeParticle->Active) {
                    break;
                }
            }
            if (freeIndex >= 200) {
                break;
            }
            fresh = (HadesAshParticle*)(freeIndex * sizeof(*particles) + (u32)particles);
            fresh->Active = 1;
            fresh->AnimationFrame = 0;
            angle = rand() % 4096;
            radius = rand() % 90 + 180;
            fresh->Pos.vx = (rcos(angle) * radius) >> 12;
            fresh->Pos.vy = -(rand() % 30 + 28);
            fresh->Pos.vz = -((rsin(angle) * radius) >> 12);
            fresh->Pos.pad = rand() % 16 + 8;
            radius = rand() % 26 + 55;
            fresh->Velocity.vx = (rcos(angle) * radius) >> 12;
            fresh->Velocity.vy = -(rand() % 12 + 24);
            fresh->Velocity.vz = -((rsin(angle) * radius) >> 12);
            fresh->Velocity.pad = rand() % 6 + 4;
            fresh->ColorIndex = rand() % 16;
            angle = rand() % 1664 + 2112;
            fresh->Scale = (baseScale * angle) >> 12;
        }
        effect->AnimationFrame++;
    }
}

void func_801B7A70(void);

void func_801B8014(void) {
    typedef struct {
        s16 StartFrame;
        u8 unk[22];
    } Choco0Slot18;
    Choco0Slot18* table;
    s32 i;

    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    BattleEffectRegister(func_801B7A70);
    table = (Choco0Slot18*)D_801F1240 + 199;
    for (i = 199; i >= 0; i--) {
        table[1500].StartFrame = 0;
        table--;
    }
}

void func_801B8084(void) {
    Choco0Data* effect;
    HadesCameraEvent* event;
    s32 translation;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0x1A) {
            event = (HadesCameraEvent*)BattleEventQueuePush(1);
            event->Position.vx = 0;
            event->Position.vy = -0x1B8;
            translation = D_801F0C60.t[2];
            event->Position.vz = D_801F0CA0.vy == 0 ? translation + 0x36B : translation - 0x36B;
            event->Angle = D_801F0CA0.vy;
            D_80153BBE[0] = 0xE00;
            BattleEffectRegister(func_801B8014);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B8150(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    ModelRenderDesc* desc;
    Choco0Data* effect;
    s32 color;
    s32 amount;
    s32 adjusted;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_801F78D4 < 0) {
        effect->StartFrame = -1;
        return;
    }
    rotation.vx = 0;
    rotation.vy = effect->u.stars.Angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = 0;
    matrix.t[1] = 0;
    matrix.t[2] = 0;
    scale.vz = 0x1000;
    scale.vx = 0x1000;
    scale.vy = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&D_801F7958, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801DAD8C;
    desc->flags = 8;
    color = 0x80;
    desc->uvOffset = 0;
    desc->color = color;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= 8) {
        amount = effect->AnimationFrame - 8;
        adjusted = color - amount * 21;
        desc->color = adjusted;
    }
    D_80163C74 = func_800D29D4(desc, g_cDb->unk70, 12, D_80163C74);
    if (effect->AnimationFrame >= 14) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        // Self-store: the target reloads the angle.
        effect->u.stars.Angle += 0;
        effect->Scale += effect->unk16;
        effect->AnimationFrame++;
        effect->unk16 -= effect->unk16 >> 3;
    }
}

void func_801B8150(void);

void func_801B8314(void) {
    Choco0Data* effect;
    Choco0Data* fresh;
    s32 index;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame >= 2 && effect->AnimationFrame % 6 == 2) {
            index = BattleEffectRegister(func_801B8150);
            fresh = &g_BattleEffectSlots[index];
            fresh->u.stars.Angle = 0;
            fresh->unk16 = 0x400;
            fresh->Scale = 0x400;
        }
        if (D_801F78D4 < 0) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B8404(HadesPathParticle* particles, HadesPathContext* context) {
    HadesPathParticle* particle;
    s32 index;
    s32 offset;
    s32 framePhase;
    s32 currentX;
    s32 currentY;
    s32 currentZ;
    s32 x;
    s32 y;
    s32 z;
    s32 nextX;
    s32 nextY;
    s32 nextZ;
    s32 frame;
    s32 minimumDistance;
    u32* renderFlags;
    s16 scale;

    particle = particles;
    for (offset = 0; offset < 0x1AE * (s32)sizeof(*particle); offset += (s32)sizeof(*particle)) {
        particle = (HadesPathParticle*)((s32)particles + offset);
        if (particle->Frame != 0) {
            currentX = particle->Position.vx;
            currentY = particle->Position.vy;
            currentZ = particle->Position.vz;
            context->NextDistance = 0x7FFFFFFF;
            context->ClosestDistance = 0x7FFFFFFF;
            context->NextIndex = 0;
            context->ClosestIndex = 0;
            for (index = 0; index < 20; index++) {
                minimumDistance = context->ClosestDistance;
                x = currentX - context->Points[index].Reference.vx;
                x = abs(x);
                y = currentY - context->Points[index].Reference.vy;
                y = abs(y);
                z = currentZ - context->Points[index].Reference.vz;
                z = abs(z);
                x = x + y + z;
                if (x < minimumDistance) {
                    if (minimumDistance < context->NextDistance) {
                        context->NextDistance = context->ClosestDistance;
                        context->NextIndex = context->ClosestIndex;
                    }
                    context->ClosestDistance = x;
                    context->ClosestIndex = index;
                }
            }

            index = particle->Duration;
            context->FrameIndex = particle->Frame & 0xF;
            renderFlags = &context->RenderFlags;
            *renderFlags = particle->Pulse.Word | 0x2E000000;
            if (D_80062D98 != 0) {
                x = y = z = 0;
            } else {
                x = context->Points[context->ClosestIndex].Position.vx / index +
                    (context->Points[context->NextIndex].Position.vx >> 1) / index;
                y = context->Points[context->ClosestIndex].Position.vy / index +
                    (context->Points[context->NextIndex].Position.vy >> 1) / index;
                z = context->Points[context->ClosestIndex].Position.vz / index +
                    (context->Points[context->NextIndex].Position.vz >> 1) / index;
                frame = (u16)particle->Frame + 1;
                particle->Frame = frame;
                if ((s16)frame >= particle->FrameLimit) {
                    framePhase = frame & 0xF;
                    if (framePhase == 0xF) {
                        particle->Frame = 0;
                    } else {
                        particle->FrameLimit += 0xF - framePhase;
                    }
                }
                if (particle->Duration >= 6) {
                    particle->Duration--;
                }
                particle->Scale += particle->Scale >> 5;
                if (particle->PulseDirection != 0) {
                    particle->Pulse.Halves.PulseA -= particle->PulseStep;
                    particle->Pulse.Halves.PulseB += particle->PulseStep;
                    if (particle->Pulse.Halves.PulseA < 0) {
                        particle->Pulse.Halves.PulseA = 0;
                        particle->PulseDirection ^= 1;
                    }
                } else {
                    particle->Pulse.Halves.PulseA += particle->PulseStep;
                    particle->Pulse.Halves.PulseB -= particle->PulseStep;
                    if (particle->Pulse.Halves.PulseB < 0) {
                        particle->Pulse.Halves.PulseB = 0;
                        particle->PulseDirection ^= 1;
                    }
                }
            }

            scale = particle->Scale;
            context->Rotation.m[0][0] = context->Rotation.m[1][1] = context->Rotation.m[2][2] = scale;
            context->Rotation.t[0] = particle->Position.vx = currentX + x;
            context->Rotation.t[1] = particle->Position.vy = currentY + y;
            context->Rotation.t[2] = particle->Position.vz = currentZ + z;
            ApplyMatrixLV(&context->Transform, (VECTOR*)context->Rotation.t, (VECTOR*)context->Translation.t);
            context->Translation.t[0] += context->Transform.t[0];
            context->Translation.t[1] += context->Transform.t[1];
            context->Translation.t[2] += context->Transform.t[2];
            SetRotMatrix(&context->Rotation);
            SetTransMatrix(&context->Translation);
            D_80163C74 = (void*)func_800D4D90((SpriteRenderDesc*)&context->RenderData, g_cDb->unk70, 12, D_80163C74);
        }
    }
}

void func_801B8888(void) {
    HadesPathContext* context = (HadesPathContext*)0x1F800000;
    HadesPathParticle* particles = (HadesPathParticle*)D_801F1240;
    Choco0Data* effect;
    HadesPathParticle* particle;
    s32 i;
    s32 j;
    s32 count;
    s32 duration;
    s32 random;
    s32 frameRandom;
    s32 frameBase;
    s32 scaleFactor;

    context->Transform = D_801F7958;
    context->RenderData = D_801DAC04;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    context->Rotation.m[2][1] = 0;
    context->Rotation.m[2][0] = 0;
    context->Rotation.m[1][2] = 0;
    context->Rotation.m[1][0] = 0;
    context->Rotation.m[0][2] = 0;
    context->Rotation.m[0][1] = 0;
    context->RenderFlags = 0x2E686868;
    for (i = 0; i < 20; i++) {
        context->Points[i] = D_801F0CE8[i];
    }

    func_801B8404(particles, context);
    if (effect->AnimationFrame >= 0x44) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 != 0) {
        return;
    }
    if (effect->AnimationFrame < 0x28) {
        scaleFactor = 0x1810;
        count = (0x3C - effect->AnimationFrame) / 8 + rand() % 6;
        for (i = 0; i < count; i++) {
            for (j = 0; j < 0x1AE; j++) {
                if (particles[j].Frame == 0) {
                    break;
                }
            }
            if (j >= 0x1AE) {
                break;
            }
            random = rand();
            particle = (HadesPathParticle*)(j * sizeof(*particles) + (u32)particles);
            particle->Frame = random % 8;
            frameRandom = rand();
            frameBase = (u16)particle->Frame + 0x18;
            particle->FrameLimit = frameBase + frameRandom % 24;
            j = rand() % 4096;
            duration = rand() % 460 + 60;
            particle->Position.vx = (rcos(j) * duration) >> 12;
            particle->Position.vy = -(rand() % 550 + 30);
            particle->Position.vz = -((rsin(j) * duration) >> 12);
            duration = rand() % 6 + 6;
            particle->Pulse.Halves.PulseB = 0;
            particle->PulseDirection = 0;
            particle->Pulse.Halves.PulseA = 0x80;
            particle->PulseStep = 0x80 / duration;
            particle->Duration = rand() % 40 + 0x16;
            j = rand() % 3584 + 0x800;
            particle->Scale = (scaleFactor * j) >> 12;
        }
    }
    effect->AnimationFrame++;
}

void func_801B8D48(void) {
    MATRIX matrix;
    s32 i;
    Choco0Data* effect;
    HadesPlumeParticle* particles;
    HadesPlumeParticle* particle;
    HadesPlumeParticle* fresh;
    HadesPlumeParticle* freeParticle;
    s32 count;
    s32 angle;
    s32 radius;
    s32 baseScale;
    u16* frameIndex;
    MATRIX* rotation;
    s32 freeIndex;

    i = 0;
    frameIndex = D_801F11BC;
    rotation = &D_801F11C0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    particles = (HadesPlumeParticle*)((u8*)D_801F1240 + 0x9F60);
    for (; i < 300; i++) {
        particle = &particles[i];
        if (particle->Active) {
            *frameIndex = particle->AnimationFrame & 15;
            ((u32*)frameIndex)[-1] = particle->Color.Word | 0x2E000000;
            rotation->m[0][0] = rotation->m[1][1] = rotation->m[2][2] = particle->Scale;
            rotation->t[0] = particle->Pos.vx;
            rotation->t[1] = particle->Pos.vy;
            rotation->t[2] = particle->Pos.vz;
            CompMatrix(&D_801F7958, rotation, &matrix);
            SetRotMatrix(rotation);
            SetTransMatrix(&matrix);
            D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameIndex - 8), g_cDb->unk70, 12, D_80163C74);
            if (D_80062D98 == 0) {
                particle->Pos.vx += particle->Velocity.vx;
                particle->Pos.vy += particle->Velocity.vy;
                particle->Pos.vz += particle->Velocity.vz;
                particle->Velocity.vx -= particle->Velocity.vx >> 6;
                particle->Velocity.vz -= particle->Velocity.vz >> 6;
                particle->Scale += particle->Pos.pad;
                particle->Velocity.vy += particle->Velocity.pad;
                particle->Velocity.pad -= particle->Velocity.pad >> 4;
                if (particle->ColorDirection) {
                    particle->Color.Channels.Red -= particle->ColorStep;
                    particle->Color.Channels.Blue += particle->ColorStep;
                    if (particle->Color.Channels.Red < 0) {
                        particle->Color.Channels.Red = 0;
                        particle->ColorDirection ^= 1;
                    }
                } else {
                    particle->Color.Channels.Red += particle->ColorStep;
                    particle->Color.Channels.Blue -= particle->ColorStep;
                    if (particle->Color.Channels.Blue < 0) {
                        particle->Color.Channels.Blue = 0;
                        particle->ColorDirection ^= 1;
                    }
                }
                if (particle->AnimationFrame >= 23) {
                    particle->Active = 0;
                }
                particle->AnimationFrame++;
            }
        }
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 29) {
            effect->StartFrame = -1;
        }
        if (effect->AnimationFrame < 29) {
            // Set-once named constant local.
            baseScale = 0x1810;
            count = (59 - effect->AnimationFrame) / 6 + rand() % 6;
            if (count < 10) {
                count = 10;
            }
            for (i = 0; i < count; i++) {
                for (freeIndex = 0, freeParticle = particles; freeIndex < 300; freeIndex++, freeParticle++) {
                    if (!freeParticle->Active) {
                        break;
                    }
                }
                if (freeIndex >= 300) {
                    break;
                }
                fresh = (HadesPlumeParticle*)(freeIndex * sizeof(*particles) + (u32)particles);
                fresh->Active = 1;
                fresh->AnimationFrame = 0;
                angle = rand() % 4096;
                radius = rand() % 400 + 60;
                fresh->Pos.vx = (rcos(angle) * radius) >> 12;
                fresh->Pos.vy = -(rand() % 110 + 35);
                fresh->Pos.vz = -((rsin(angle) * radius) >> 12);
                fresh->Pos.pad = rand() % 16 + 32;
                radius = rand() % 80 + 115;
                fresh->Velocity.vx = (rcos(angle) * radius) >> 12;
                fresh->Velocity.vy = -(rand() % 150 + 400);
                fresh->Velocity.vz = -((rsin(angle) * radius) >> 12);
                fresh->Velocity.pad = rand() % 14 + 28;
                radius = rand() % 6 + 6;
                fresh->Color.Channels.Blue = 0;
                fresh->ColorDirection = 0;
                fresh->Color.Channels.Red = 128;
                fresh->ColorStep = 128 / radius;
                angle = rand() % 2816 + 2048;
                fresh->Scale = (baseScale * angle) >> 12;
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B9378(void) {
    HadesPathContext* context = (HadesPathContext*)0x1F800000;
    HadesPathParticle* particles = (HadesPathParticle*)D_801F1240;
    Choco0Data* effect;
    s32 i;
    s32 j;
    s32 count;
    s32 duration;
    s32 random;
    s32 frameRandom;
    s32 frameBase;
    s32 scaleFactor;

    context->Transform = D_801F7958;
    context->RenderData = D_801DAC04;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    context->Rotation.m[2][1] = 0;
    context->Rotation.m[2][0] = 0;
    context->Rotation.m[1][2] = 0;
    context->Rotation.m[1][0] = 0;
    context->Rotation.m[0][2] = 0;
    context->Rotation.m[0][1] = 0;
    context->RenderFlags = 0x2E686868;
    for (i = 0; i < 20; i++) {
        context->Points[i] = D_801F0CE8[i];
    }

    func_801B8404(particles, context);
    if (effect->AnimationFrame >= 0x44) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 != 0) {
        return;
    }
    if (effect->AnimationFrame < 0x28) {
        count = (0x50 - effect->AnimationFrame) / 6 + rand() % 6;
        scaleFactor = 0x1810;
        for (i = 0; i < count; i++) {
            for (j = 0; j < 0x1AE; j++) {
                if (particles[j].Frame == 0) {
                    break;
                }
            }
            if (j >= 0x1AE) {
                break;
            }
            random = rand();
            particles[j].Frame = random % 8;
            frameRandom = rand();
            frameBase = (u16)particles[j].Frame + 0x10;
            particles[j].FrameLimit = frameBase + frameRandom % 14;
            particles[j].Position.vx = rand() % 8000 - 0xFA0;
            particles[j].Position.vy = rand() % 2100 - 0x3AC;
            particles[j].Position.vz = -(rand() % 1500 + 0x190);
            duration = rand() % 6 + 6;
            particles[j].Pulse.Halves.PulseB = 0;
            particles[j].PulseDirection = 0;
            particles[j].Pulse.Halves.PulseA = 0x80;
            particles[j].PulseStep = 0x80 / duration;
            particles[j].Duration = rand() % 40 + 0x16;
            particles[j].Scale = (scaleFactor * (rand() % 3584 + 0x800)) >> 12;
        }
    }
    effect->AnimationFrame++;
}

static void func_801B9820(void) {
    typedef struct {
        s16 StartFrame;
        u8 unk[22];
    } Choco0Slot18;
    Choco0Data* effect;
    Choco0Slot18* table;
    s32 i;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 2) {
            BattleEffectRegister(func_801B8888);
            table = (Choco0Slot18*)D_801F1240 + 429;
            for (i = 429; i >= 0; i--) {
                table->StartFrame = 0;
                table--;
            }
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B98BC(void) {
    Choco0Data* effect;
    Choco0Data* table;
    s32 i;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 2) {
            BattleEffectRegister(func_801B8D48);
            table = D_801F1240 + 299;
            for (i = 299; i >= 0; i--) {
                table[1275].StartFrame = 0;
                table--;
            }
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B9960(void) {
    Choco0Data* effect;
    Choco0Data* table;
    s32 i;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 2) {
            BattleEffectRegister(func_801B9378);
            table = D_801F1240 + 299;
            for (i = 299; i >= 0; i--) {
                table[1275].StartFrame = 0;
                table--;
            }
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B9A04(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    Choco0Data* effect;
    NightRenderContext* context;
    s32 frame;
    s32 index;
    s32 nextIndex;
    s32 period;
    s32 remainder;
    s32 interpolation;
    s32* palette;
    char pad[8]; // the original stack frame reserves an unused doubleword
    s16 updatedFrame;
    s16 updatedAngle;
    s16 updatedScale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = effect->u.stars.Angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    context = (NightRenderContext*)0x1F800000;
    context->Data = D_801DD4B0;
    context->unk08 = 12;
    context->unk04 = (s32)&g_cDb->unk70;
    context->Result = (s32)D_80163C74;

    frame = effect->AnimationFrame;
    if (frame < 0x16) {
        index = ((s16*)&effect->unk18)[0];
        period = ((s16*)&effect->unk18)[1];
        nextIndex = index + 1;
        remainder = frame % period;
        if (nextIndex >= 4) {
            nextIndex = 0;
        }
        interpolation = (0x1000 / period) * remainder;
        palette = D_801F0E28 + index;
        *(s32*)&context->BaseColor = *palette;
        palette = D_801F0E28 + nextIndex;
        *(s32*)&context->FarColor = *palette;
        if ((remainder == *(s16*)((u8*)&effect->unk18 + 2) - 1) && (D_80062D98 == 0)) {
            ((s16*)&effect->unk18)[0]++;
            if (((s16*)&effect->unk18)[0] >= 4) {
                ((s16*)&effect->unk18)[0] = 0;
            }
        }
    } else {
        index = ((s16*)&effect->unk18)[0];
        period = ((s16*)&effect->unk18)[1];
        nextIndex = index + 1;
        remainder = 0x16 % period;
        if (nextIndex >= 4) {
            nextIndex = 0;
        }
        interpolation = (0x1000 / period) * remainder;
        palette = D_801F0E28 + index;
        *(s32*)&context->BaseColor = *palette;
        palette = D_801F0E28 + nextIndex;
        *(s32*)&context->FarColor = *palette;
        SetFarColor(context->FarColor.r, context->FarColor.g, context->FarColor.b);
        DpqColor(&context->BaseColor, interpolation, &context->BaseColor);
        context->FarColor.b = 0;
        context->FarColor.g = 0;
        context->FarColor.r = 0;
        interpolation = (effect->AnimationFrame - 0x16) * 0x2AA;
    }
    D_80163C74 = (void*)func_801B1940(context, interpolation);

    if (effect->AnimationFrame >= 0x1C) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        updatedFrame = effect->AnimationFrame + 1;
        updatedAngle = effect->u.stars.Angle + effect->u.stars.AngleStep;
        updatedScale = effect->Scale + effect->unk16;
        effect->u.stars.Angle = updatedAngle;
        effect->Scale = updatedScale;
        effect->AnimationFrame = updatedFrame;
    }
}

void func_801B9DD4(s32 target) {
    Choco0Data* slot;
    SVECTOR position;
    s32 radius;
    s32 scale;
    s32 i;
    s32 iteration;
    s32 range;
    s32 value;
    s32 scaleOffset;

    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &position);
    radius = g_BattleModels[target].collisionRadius + 0x100;
    if (radius >= 0x76D) {
        radius = 0x76C;
    }
    scale = (radius * 0x1000) / 1250;
    i = 0;
    do {
        slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B9A04)];
        slot->Pos = position;
        slot->Pos.pad = rand() % 8 + 1;
        iteration = i + 1;
        range = radius * iteration;
        slot->Pos.vy += rand() % range - (range >> 1);
        slot->u.velocity.vy = 0;
        slot->u.velocity.pad = rand() % 100 + 40;
        value = rand();
        value %= 1536;
        scaleOffset = (i << 8) + 0x800;
        slot->Scale = (scale * (value + scaleOffset)) >> 12;
        slot->unk16 = slot->Scale / 20;
        *(s16*)&slot->unk18 = 0;
        *((s16*)&slot->unk18 + 1) = 5;
        *(s16*)&slot->unk1C = 0;
        i = iteration;
    } while (i <= 0);
}

void func_801BA020(void) {
    Choco0Data* effect;
    Choco0Data* slot;
    s32 angle;
    s32 rnd;
    s32 roll;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame % 11 == 0) {
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B9A04)];
            slot->Pos = effect->Pos;
            rnd = rand();
            slot->Pos.vy += rnd % effect->Scale - (effect->Scale >> 1);
            angle = rand();
            slot->u.stars.Angle = angle % 4096;
            roll = rand();
            slot->Scale = 0xE14;
            slot->unk16 = 0xB4;
            *(s16*)((u8*)&slot->unk18 + 2) = 5;
            *(s16*)&slot->unk18 = 0;
            *(s16*)((u8*)&slot->u + 6) = roll % 100 + 40;
        }
        if (effect->AnimationFrame >= 0x2C) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801BA1EC(s32 target, s32 callbackArg) {
    Choco0Data* effect;
    s32 radius;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801BA020)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    radius = g_BattleModels[target].collisionRadius + 0x100;
    if (radius >= 0x76D) {
        radius = 0x76C;
    }
    effect->Scale = radius;
}

void func_801BA298(void) {
    Choco0Data* effect;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 1) {
            BattleEventQueuePush(2);
            D_801F78D4 |= 0x80000000;
        }
        if (effect->AnimationFrame == 2) {
            MagicAnimationRegister(D_801F1244, D_801F1248, 2, func_801BA1EC);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801BA354(void) {
    Choco0Data* effect;
    s32 bit;
    s32 i;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0x2A) {
            i = 0;
            bit = 1;
            for (; i < 10; i++) {
                if (D_801F1244 & (bit << i)) {
                    func_800D5774(i);
                }
            }
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801BA404(void) {
    MATRIX* matrix;
    Choco0Data* effect;
    s32 frame;

    matrix = &D_801F78D8;
    CompMatrix(&g_BattleWorldView, &D_801F0C60, matrix);
    CompMatrix(matrix, &D_801F7938, &D_801F7958);
    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        frame = effect->AnimationFrame;
        if (frame < 5) {
            if (frame == 0) {
                BattleEffectRegister(func_801B4600);
            }
        } else {
            frame -= 5;
            if (frame < 40) {
                if (frame == 0) {
                    BattleEffectRegister(func_801B4CAC);
                    BattleEffectRegister(func_801B51F0);
                    BattleAkaoCommand(0x22, 0x40, 0x294, 0x295, 0x296);
                }
            } else {
                frame -= 40;
                if (frame >= 10) {
                    frame -= 10;
                    if (frame < 60) {
                        if (frame == 0) {
                            BattleEffectRegister(func_801B5B00);
                        }
                    } else {
                        frame -= 60;
                        if (frame < 60) {
                            if (frame == 0) {
                                BattleEffectRegister(func_801B62E0);
                            }
                        } else {
                            frame -= 60;
                            if (frame < 30) {
                                if (frame == 0) {
                                    BattleEffectRegister(func_801B6C34);
                                }
                                if (frame == 3) {
                                    BattleAkaoCommand(0x22, 0x40, 0x297, 0x298, 0x299);
                                }
                            } else {
                                frame -= 30;
                                if (frame < 30) {
                                    if (frame == 0) {
                                        D_801F124C = 0;
                                        BattleEffectRegister(func_801B7270);
                                        BattleEffectRegister(func_801B79A4);
                                        BattleEffectRegister(func_801B8084);
                                    }
                                } else {
                                    frame -= 30;
                                    if (frame < 48) {
                                        if (frame == 41) {
                                            BattleAkaoCommand(0x22, 0x40, 0x29A, 0x29B, 0x29C);
                                        }
                                    } else {
                                        frame -= 48;
                                        if (frame < 62) {
                                        } else {
                                            frame -= 62;
                                            if (frame < 30) {
                                                if (frame == 0) {
                                                    BattleEffectRegister(func_801B8314);
                                                    BattleEffectRegister(func_801B98BC);
                                                }
                                                if (frame == 3) {
                                                    BattleAkaoCommand(0x22, 0x40, 0x29D, 0x29E, 0x29F);
                                                }
                                            } else {
                                                frame -= 30;
                                                if (frame < 999) {
                                                    if (frame == 0) {
                                                        BattleEffectRegister(func_801B9960);
                                                        BattleEffectRegister(func_801BA298);
                                                        BattleEffectRegister(func_801BA354);
                                                    }
                                                    if (frame == 0x44) {
                                                        BattleEffectRegister(func_801B46B0);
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
        effect->AnimationFrame++;
    }
}

void func_801BA75C(void) {
    Choco0Data* effect;
    VECTOR scale;
    SVECTOR rot;
    s32 z;
    s32 k;
    s32 m;
    u16 value;
    u16* table;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801BA404)];
    BattleEntityGetCenter(D_801F1244, &effect->Pos);
    RotMatrixYXZ(&D_801F0CA0, &D_801F7938);
    scale.vx = scale.vy = scale.vz = 0xE00;
    ScaleMatrix(&D_801F7938, &scale);
    D_801F7938.t[0] = 0;
    D_801F7938.t[1] = -0x681;
    D_801F7938.t[2] = 0;

    z = effect->Pos.vz;
    if (z < D_80151A50[D_801F1248 * 1486]) {
        D_801F0C60.t[2] = z + 0x157C;
    } else {
        D_801F0CA0.vy = 0x800;
        D_801F0C60.t[2] = effect->Pos.vz - 0x157C;
    }
    RotMatrixYXZ(&D_801F0CA0, &D_801F0C60);

    rot.vx = 0;
    rot.vy = 0x64;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &D_801F0C80);

    table = D_801BAA92;
    for (k = 0; k < 15; k++) {
        value = *table++;
        D_801F7978[k][0] = 0;
        for (m = 0; m < 15; m++) {
            D_801F7978[m][(m + k) % 15 + 1] = value;
        }
    }

    func_801B2B1C(D_801F0E38, &D_801F0C60, D_801F1248);
}

void func_801BA978(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801BA9FC, 0, 0, 0);
    BattleEffectRegister(func_801BA75C);
    D_801F1240 = (Choco0Data*)D_801BA9FC;
    D_801F1244 = targetMask;
    D_801F1248 = callbackArg;
    D_801F78D4 = 0;
}
