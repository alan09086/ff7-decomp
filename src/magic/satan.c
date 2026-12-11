//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic_private.h"
#include <psxsdk/spadstack.h>
#include "../battle/battle.h"
#include <psxsdk/inline_c.h>

typedef struct {
    /* 0x00 */ s32 Flags;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR PreviousPos;
    /* 0x14 */ VECTOR Direction;
    /* 0x24 */ char pad24[0x10];
    /* 0x34 */ SVECTOR Target;
    /* 0x3C */ VECTOR TargetDirection;
    /* 0x4C */ s32 Turn;
    /* 0x50 */ s32 TurnAngle;
    /* 0x54 */ s32 TargetAngle;
    /* 0x58 */ s32 Speed;
    /* 0x5C */ s32 PreviousSpeed;
    /* 0x60 */ s32 Distance;
    /* 0x64 */ s32 ArrivalDistance;
    /* 0x68 */ VECTOR Forward;
    /* 0x78 */ MATRIX Matrix;
} SatanMotion; // size:0x98

typedef struct {
    CVECTOR color;
    u16 frameIndex;
    s16 clutBias;
} SatanSprite;

extern SatanMotion D_801E11F0[];
extern SatanSprite D_801C8694;
extern SVECTOR D_801E1810[][8];
extern s32 D_801BEF4C[];
void func_801B4454(SatanMotion* motion);

typedef struct {
    /* 0x00 */ s16 vx;
    /* 0x02 */ s16 vy;
    /* 0x04 */ s16 vz;
    /* 0x06 */ s16 FramesLeft;
} SatanCameraDelta; // size:0x08

typedef struct {
    /* 0x00 */ VECTOR Direction;
    /* 0x10 */ SVECTOR Position;
    /* 0x18 */ SatanCameraDelta PositionDelta;
    /* 0x20 */ SVECTOR PositionStep;
    /* 0x28 */ SVECTOR Target;
    /* 0x30 */ SatanCameraDelta TargetDelta;
    /* 0x38 */ SVECTOR TargetStep;
    /* 0x40 */ SVECTOR OrbitCenter;
    /* 0x48 */ SatanCameraDelta OrbitDelta;
    /* 0x50 */ SVECTOR OrbitStep;
} SatanCameraState; // size:0x58

extern s8 D_800FAFDC;
extern SatanCameraState D_801E1A14;

typedef struct {
    /* 0x00 */ s16 CenterX;
    /* 0x02 */ s16 CenterY;
    /* 0x04 */ s16 CenterZ;
    /* 0x06 */ s16 Scale;
    /* 0x08 */ SVECTOR Rotation;
    /* 0x10 */ s16 RotationStepX;
    /* 0x12 */ s16 RotationStepY;
    /* 0x14 */ s16 RotationStepZ;
    /* 0x16 */ s16 VelocityY;
} SatanFragment;

extern SatanFragment D_801E1A6C[];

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
} SatanCameraPath; // size:0x2C

extern SatanCameraPath D_801C86F0;
extern SatanCameraPath D_801C871C;
extern SatanCameraPath* D_801C8748;
extern SatanCameraPath* D_801C874C;
extern s16 D_80162084;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;

typedef struct {
    MATRIX stageMatrix;
    SVECTOR rootRot;
    SVECTOR rootTrans;
} SatanModelPosition;

typedef struct {
    /* 0x00 */ s32 Flags[9];
} SatanFlagSlot; // size:0x24

typedef struct {
    /* 0x00 */ s32 Flags;
    /* 0x04 */ void* Primitive;
    /* 0x08 */ s32 unk08;
} SatanPrimitiveState; // size:0xC

extern SatanFlagSlot D_801E4B44[14];
extern s32 D_801E4D3C;
extern SatanPrimitiveState D_801E4D40[1042];

typedef struct {
    u8 bytes[8];
} SatanBlock;

extern SatanBlock D_801C58C8[];
void func_801B4B98(void);
void func_801B4F68(void);
void gteMIMefunc(SatanBlock* vertices, SVECTOR* delta, s32 count, s32 weight);

typedef struct {
    u16 vertexIndex[4];
    u8 attributes[12];
} SatanPrimitiveRecord;

typedef struct {
    /* 0x00 */ s32* Data;
    /* 0x04 */ void* Vertices;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 Result;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 Flags;
    /* 0x18 */ s32 unk18[4];
    /* 0x28 */ u32 Color;
    /* 0x2C */ s32 Counter;
    /* 0x30 */ MATRIX Matrix;
    /* 0x50 */ MATRIX FragmentMatrix;
    /* 0x70 */ SVECTOR cachedVertices[4];
    /* 0x90 */ SVECTOR Center;
    /* 0x98 */ SVECTOR Point;
    /* 0xA0 */ SVECTOR Origin;
    /* 0xA8 */ VECTOR Normal;
    /* 0xB8 */ VECTOR Edge0;
    /* 0xC8 */ VECTOR Edge1;
    /* 0xD8 */ s32 Found;
    /* 0xDC */ s32 Visited;
} SatanRenderContext;

void* func_801B1E60(SatanRenderContext* context, void* vertices, void* primitives);
SatanPrimitiveRecord* func_801B2048(SatanRenderContext* context, void* vertices, void* primitives);

s32* func_801B11F8(SatanRenderContext* context, s32* data, s32* vertices, s32 parameter);
s32* func_801B1790(SatanRenderContext* context, s32* data, s32* vertices, s32 parameter);

s32* func_801B0540(SatanRenderContext* context, s32* data, s32* vertices, s32 parameter);
s32* func_801B0818(SatanRenderContext* context, s32* data, s32* vertices, s32 parameter);

void* func_801B0BF8(SatanRenderContext* context, void* vertices, void* primitives);
u16* func_801B0EA8(SatanRenderContext* context, void* vertices, void* primitives);

static void func_801B672C(s32 targetMask, s32 callbackArg);
void func_801B23E0(SatanRenderContext* context, SVECTOR* position);
extern s32 D_801BF980[];
extern s32 D_801BE990;
extern s32 D_801E07C4;
extern SVECTOR D_801E07C8[10];
extern u8 D_801E0818[10];
extern MATRIX D_801E0824;
extern RECT D_801C86DC;
extern SVECTOR D_801C2514[];
extern SVECTOR D_801E0844[];
extern s16 D_801C8624[];
void func_801B6060(void);
void func_801B5388(RECT* rect);

extern POLY_FT4 D_801C869C;
extern POLY_F4 D_801C86C4;
extern DR_ENV D_801C8750;
extern DR_AREA D_801C8790;
extern DR_OFFSET D_801C879C;
extern u16 D_801C87A8[2];
extern DB g_db[2];
extern s32* D_8016209C;
extern CVECTOR D_800F5B70;
void ReadGeomOffset(s32* x, s32* y);

extern u16 D_800D3544;
extern u16 D_800D3546;

typedef struct {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C[8];
} SatanEntry; // size:0x2C

typedef struct {
    SVECTOR Origin;
    SVECTOR Target;
    SVECTOR TrackingTarget;
    VECTOR Direction;
    s32 Turn;
    s32 Speed;
    s32 TrackingTurn;
    s32 Reserved;
} SatanBeamConfig; // size:0x38

// SatanBeam and SatanBeamConfig describe the same 0x38-byte table: SatanBeam from its start at 0x801C8454,
// SatanBeamConfig from 0x801C8458.
typedef struct {
    /* 0x00 */ s32 Frame;
    /* 0x04 */ SVECTOR Origin;
    /* 0x0C */ SVECTOR Target;
    /* 0x14 */ SVECTOR TrackingTarget;
    /* 0x1C */ VECTOR Direction;
    /* 0x2C */ s32 Turn;
    /* 0x30 */ s32 Speed;
    /* 0x34 */ s32 TrackingTurn;
} SatanBeam; // size:0x38

extern SatanBeam D_801C8454[8];
extern VECTOR D_801C8614;
extern SatanEntry D_801E16B0[8];
void func_801B43B0(SatanEntry* queue, s32 value);
void func_801B46C0(void);
extern s16 D_801E7E18[2];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ char pad10[0x10];
} Lv5DeathData; // size:0x20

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
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
} Choco0Data; // size:0x20

extern void* D_801E07AC;
extern char D_801C87AC[];
extern char D_801D47AC[];
extern Lv5DeathData* D_801E07B0;
extern Choco0Data g_BattleDetachedSlots[];
extern Choco0Data g_BattleEffectSlots[];
extern u32 D_801E1A10;
extern s32 D_801E07B4;
extern s32 D_801E07B8;
extern s16 g_BattleDetachedCursor;

void func_801B29CC(void);
void func_801B664C(s32 targetMask, s32 callbackArg);
void func_801B65BC(void);

static void func_801B008C(void) {
    D_801E07AC = g_dbIndex == 0 ? D_801C87AC : D_801D47AC;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801E07B0 = -1;
    }
}

static s32 func_801B00E0(s32 targetMask, s32 callbackArg) {
    func_801B664C(targetMask, callbackArg);
    return 0;
}

static s32 func_801B0104(s32 targetMask, s32 callbackArg) {
    func_801B672C(targetMask, callbackArg);
    return 0;
}

static s32 func_801B0128(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B0204(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

static void func_801B0380(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static s16 func_801B045C(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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
    /* 0x06 */ u8 Shade;
    /* 0x07 */ u8 pad;
    /* 0x08 */ s32 UvClut;
    /* 0x0C */ u16 Uv1;
    /* 0x0E */ u16 Uv2;
} SatanTexturedFace;

s32* func_801B0540(SatanRenderContext* context, s32* data, s32* vertices, s32 parameter) {
    SatanTexturedFace* face = (SatanTexturedFace*)(vertices + 1);
    POLY_FT3* prim = (POLY_FT3*)context->Result;
    s32 count = *(u16*)vertices;
    s32 i;
    s32 otShift = 0xE - context->unk08;
    s32 flags = context->unk10;
    s32 shade;

    for (i = 0; i < count; i++, face++) {
        *(SatanBlock*)&context->cachedVertices[0] = *(SatanBlock*)((u8*)data + face->Vertex[0]);
        *(SatanBlock*)&context->cachedVertices[1] = *(SatanBlock*)((u8*)data + face->Vertex[1]);
        *(SatanBlock*)&context->cachedVertices[2] = *(SatanBlock*)((u8*)data + face->Vertex[2]);
        gte_ldv3(&context->cachedVertices[0], &context->cachedVertices[1], &context->cachedVertices[2]);
        gte_rtpt();
        setlen(prim, 7);
        *(s32*)&prim->u1 = face->Uv1 | context->Flags;
        *(s32*)&prim->u0 = face->UvClut;
        gte_stflg(&context->unk18[3]);
        if (context->unk18[3] & 0x60000) {
            continue;
        }
        gte_nclip();
        *(u16*)&prim->u2 = face->Uv2;
        gte_stopz(&context->unk18[0]);
        if (context->unk18[0] > 0 || (flags & 1)) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_avsz3();
            gte_stotz(&context->unk18[2]);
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
            addPrim(OT_ENTRY((u32*)context->Vertices, context->unk18[2] >> otShift), prim);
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
} SatanTexturedQuad;

s32* func_801B0818(SatanRenderContext* context, s32* data, s32* vertices, s32 parameter) {
    SatanTexturedQuad* face = (SatanTexturedQuad*)(vertices + 1);
    POLY_FT4* prim = (POLY_FT4*)context->Result;
    s32 count = vertices[0];
    s32 i;
    s32 otShift = 0xE - context->unk08;
    s32 flags = context->unk10;
    s32 shade;

    for (i = 0; i < count; i++, face++) {
        *(SatanBlock*)&context->cachedVertices[0] = *(SatanBlock*)((u8*)data + face->Vertex[0]);
        *(SatanBlock*)&context->cachedVertices[1] = *(SatanBlock*)((u8*)data + face->Vertex[1]);
        *(SatanBlock*)&context->cachedVertices[2] = *(SatanBlock*)((u8*)data + face->Vertex[2]);
        *(SatanBlock*)&context->cachedVertices[3] = *(SatanBlock*)((u8*)data + face->Vertex[3]);
        gte_ldv3(&context->cachedVertices[0], &context->cachedVertices[1], &context->cachedVertices[2]);
        gte_rtpt();
        setlen(prim, 9);
        *(s32*)&prim->u1 = face->Uv1 | context->Flags;
        *(s32*)&prim->u0 = face->UvClut;
        gte_stflg(&context->unk18[3]);
        if (context->unk18[3] & 0x60000) {
            continue;
        }
        gte_nclip();
        *(u16*)&prim->u2 = face->Uv2;
        *(u16*)&prim->u3 = face->Uv3;
        gte_stopz(&context->unk18[0]);
        if (context->unk18[0] > 0 || (flags & 1)) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_ldv0(&context->cachedVertices[3]);
            gte_rtps();
            gte_stsxy(&prim->x3);
            gte_avsz4();
            gte_stotz(&context->unk18[2]);
            if (context->unk18[2] <= 0) {
                continue;
            }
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
            addPrim(OT_ENTRY((u32*)context->Vertices, context->unk18[2] >> otShift), prim);
            prim++;
        }
    }
    context->Result = (s32)prim;
    return (s32*)face;
}

s32 func_801B0B5C(SatanRenderContext* context, s32 parameter) {
    s32* data = context->Data + 1;
    s32* vertices = (s32*)((char*)data + context->Data[0]);
    context->Flags = vertices[0] & 0xFFFF0000;
    SetSpadStack(0x1F8003FC);
    vertices = func_801B0540(context, data, vertices, parameter);
    func_801B0818(context, data, vertices, parameter);
    ResetSpadStack();
    return context->Result;
}

void* func_801B0BF8(SatanRenderContext* context, void* vertices, void* primitives) {
    SVECTOR* vertex;
    SatanFragment* fragment;
    u16* indices;
    s32 count;
    s32 i;
    s32 counter;
    s32 sumX;
    s32 sumY;
    s32 sumZ;
    s32 squared;
    s32 scaleDivisor;
    s32 angle;
    s32 frame;

    indices = (u16*)((u8*)primitives + 4);
    count = *(u16*)primitives;
    counter = context->Counter;
    scaleDivisor = 317532;
    for (i = 0; i < count; i++) {
        vertex = (SVECTOR*)((u8*)vertices + indices[0]);
        sumX = vertex->vx;
        sumY = vertex->vy;
        sumZ = vertex->vz;
        vertex = (SVECTOR*)((u8*)vertices + indices[1]);
        sumX += vertex->vx;
        sumY += vertex->vy;
        sumZ += vertex->vz;
        vertex = (SVECTOR*)((u8*)vertices + indices[2]);
        sumX += vertex->vx;
        sumY += vertex->vy;
        sumZ += vertex->vz;
        sumX /= 3;
        sumY /= 3;
        sumZ /= 3;
        D_801E1A6C[counter].CenterY = sumY;
        sumY += 0x8CE;
        squared = sumY * sumY;
        sumY = squared / scaleDivisor;
        D_801E1A6C[counter].CenterX = sumX;
        D_801E1A6C[counter].CenterZ = sumZ;
        fragment = &D_801E1A6C[counter];
        D_801E1A6C[counter].Scale = sumY;
        D_801E1A6C[counter].Rotation.vx = fragment->Rotation.vy = fragment->Rotation.vz = fragment->Rotation.pad = 0;
        sumY >>= 1;

        angle = rand();
        frame = angle & 7;
        if (angle & 0x800) {
            D_801E1A6C[counter].RotationStepX = frame * 0xC;
        } else {
            D_801E1A6C[counter].RotationStepX = -(frame * 0xC);
        }
        D_801E1A6C[counter].RotationStepY = 0;
        if (angle & 0x204080) {
            D_801E1A6C[counter].RotationStepZ = ((angle >> 3) & 7) * 0xC;
        } else {
            D_801E1A6C[counter].RotationStepZ = -(((angle >> 3) & 7) * 0xC);
        }
        D_801E1A6C[counter].VelocityY = -((sumY + 0x1C) * ((angle & 7) + 2));

        counter++;
        indices += 8;
    }
    context->Counter = counter;
    return indices;
}

u16* func_801B0EA8(SatanRenderContext* context, void* vertices, void* primitives) {
    SVECTOR* vertex;
    SatanFragment* fragment;
    u16* indices;
    s32 count;
    s32 i;
    s32 counter;
    s32 sumX;
    s32 sumY;
    s32 sumZ;
    s32 squared;
    s32 scaleDivisor;
    s32 angle;
    s32 frame;
    u16* quad;

    indices = (u16*)((u8*)primitives + 4);
    count = *(s32*)primitives;
    counter = context->Counter;
    scaleDivisor = 317532;
    for (i = 0; i < count; i++) {
        quad = indices + 3;
        vertex = (SVECTOR*)((u8*)vertices + indices[0]);
        sumX = vertex->vx;
        sumY = vertex->vy;
        sumZ = vertex->vz;
        vertex = (SVECTOR*)((u8*)vertices + quad[-2]);
        sumX += vertex->vx;
        sumY += vertex->vy;
        sumZ += vertex->vz;
        vertex = (SVECTOR*)((u8*)vertices + quad[-1]);
        sumX += vertex->vx;
        sumY += vertex->vy;
        sumZ += vertex->vz;
        vertex = (SVECTOR*)((u8*)vertices + quad[0]);
        sumX += vertex->vx;
        sumY += vertex->vy;
        sumZ += vertex->vz;
        sumX /= 4;
        sumY /= 4;
        sumZ /= 4;
        D_801E1A6C[counter].CenterY = sumY;
        sumY += 0x8CE;
        squared = sumY * sumY;
        sumY = squared / scaleDivisor;
        D_801E1A6C[counter].CenterX = sumX;
        D_801E1A6C[counter].CenterZ = sumZ;
        fragment = &D_801E1A6C[counter];
        D_801E1A6C[counter].Scale = sumY;
        D_801E1A6C[counter].Rotation.vx = fragment->Rotation.vy = fragment->Rotation.vz = fragment->Rotation.pad = 0;
        sumY >>= 1;

        angle = rand();
        frame = angle & 7;
        if (angle & 0x800) {
            D_801E1A6C[counter].RotationStepX = frame * 0xC;
        } else {
            D_801E1A6C[counter].RotationStepX = -(frame * 0xC);
        }
        D_801E1A6C[counter].RotationStepY = 0;
        if (angle & 0x204080) {
            D_801E1A6C[counter].RotationStepZ = ((angle >> 3) & 7) * 0xC;
        } else {
            D_801E1A6C[counter].RotationStepZ = -(((angle >> 3) & 7) * 0xC);
        }
        D_801E1A6C[counter].VelocityY = -((sumY + 0x1C) * ((angle & 7) + 2));

        counter++;
        indices += 10;
    }
    context->Counter = counter;
    return indices;
}

void func_801B1178(SatanRenderContext* context) {
    void* vertices = context->Vertices;
    void* primitives = (context->Data[0] + 4) + (char*)context->Data;
    context->Counter = 0;
    SetSpadStack(0x1F8003FC);
    primitives = func_801B0BF8(context, vertices, primitives);
    func_801B0EA8(context, vertices, primitives);
    ResetSpadStack();
}

s32* func_801B11F8(SatanRenderContext* context, s32* data, s32* vertices, s32 parameter) {
    s32 count;
    s32 otShift;
    SatanTexturedFace* face;
    POLY_FT3* prim;
    s32 i;
    s32 counter;
    SatanFragment* fragment;
    s32 depth;
    s32 code;
    s32 shade;

    face = (SatanTexturedFace*)(vertices + 1);
    counter = context->Counter;
    prim = (POLY_FT3*)context->Result;
    count = *(u16*)vertices;
    otShift = 0xE - context->unk08;

    for (i = 0; i < count; i++, counter++, face++) {
        if (D_801E1A6C[counter].Rotation.pad >= 12) {
            continue;
        }
        fragment = &D_801E1A6C[counter];
        *(SatanBlock*)&context->Center = *(SatanBlock*)fragment;
        *(SatanBlock*)&context->cachedVertices[0] = *(SatanBlock*)((u8*)data + face->Vertex[0]);
        context->cachedVertices[0].vx -= context->Center.vx;
        context->cachedVertices[0].vy -= context->Center.vy;
        context->cachedVertices[0].vz -= context->Center.vz;
        *(SatanBlock*)&context->cachedVertices[1] = *(SatanBlock*)((u8*)data + face->Vertex[1]);
        context->cachedVertices[1].vx -= context->Center.vx;
        context->cachedVertices[1].vy -= context->Center.vy;
        context->cachedVertices[1].vz -= context->Center.vz;
        *(SatanBlock*)&context->cachedVertices[2] = *(SatanBlock*)((u8*)data + face->Vertex[2]);
        context->cachedVertices[2].vx -= context->Center.vx;
        context->cachedVertices[2].vy -= context->Center.vy;
        context->cachedVertices[2].vz -= context->Center.vz;
        context->FragmentMatrix.t[0] = context->Center.vx;
        context->FragmentMatrix.t[1] = context->Center.vy + D_801E1A6C[counter].RotationStepY;
        context->FragmentMatrix.t[2] = context->Center.vz;
        if (D_801E1A6C[counter].Scale < parameter && D_80062D98 == 0) {
            D_801E1A6C[counter].Rotation.vx += D_801E1A6C[counter].RotationStepX;
            D_801E1A6C[counter].Rotation.vz += D_801E1A6C[counter].RotationStepZ;
            D_801E1A6C[counter].RotationStepY += D_801E1A6C[counter].VelocityY;
            fragment->Rotation.pad = D_801E1A6C[counter].Rotation.pad + 1;
        }
        RotMatrix(&D_801E1A6C[counter].Rotation, &context->FragmentMatrix);
        CompMatrix(&context->Matrix, &context->FragmentMatrix, &context->FragmentMatrix);
        gte_SetRotMatrix(&context->FragmentMatrix);
        gte_SetTransMatrix(&context->FragmentMatrix);
        gte_ldv3(&context->cachedVertices[0], &context->cachedVertices[1], &context->cachedVertices[2]);
        gte_rtpt();
        setlen(prim, 7);
        *(s32*)&prim->u1 = face->Uv1 | context->Flags;
        *(s32*)&prim->u0 = face->UvClut;
        if (D_801E1A6C[counter].Rotation.pad < 5) {
            depth = 0;
            code = 0x24;
        } else {
            depth = (D_801E1A6C[counter].Rotation.pad - 4) << 9;
            code = 0x26;
        }
        gte_stflg(&context->unk18[3]);
        if (context->unk18[3] & 0x60000) {
            D_801E1A6C[counter].Rotation.pad = 12;
            continue;
        }
        gte_nclip();
        *(u16*)&prim->u2 = face->Uv2;
        gte_stopz(&context->unk18[0]);
        if (context->unk18[0] == 0) {
            continue;
        }
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_avsz3();
        gte_stotz(&context->unk18[2]);
        shade = face->Shade;
        context->Color = (shade << 16) | (shade << 8) | shade;
        gte_ldrgb(&context->Color);
        gte_lddp(depth);
        gte_dpcs();
        gte_strgb(&prim->r0);
        prim->code = code;
        addPrim(OT_ENTRY((u32*)context->Vertices, context->unk18[2] >> otShift), prim);
        prim++;
    }
    context->Counter = counter;
    context->Result = (s32)prim;
    return (s32*)face;
}

s32* func_801B1790(SatanRenderContext* context, s32* data, s32* vertices, s32 parameter) {
    s32 count;
    s32 counter;
    s32 otShift;
    SatanTexturedQuad* face;
    POLY_FT4* prim;
    s32 i;
    SatanFragment* fragment;
    s32 depth;
    s32 code;
    s32 shade;

    face = (SatanTexturedQuad*)(vertices + 1);
    counter = context->Counter;
    prim = (POLY_FT4*)context->Result;
    count = vertices[0];
    otShift = 0xE - context->unk08;

    for (i = 0; i < count; i++, counter++, face++) {
        if (D_801E1A6C[counter].Rotation.pad >= 12) {
            continue;
        }
        fragment = &D_801E1A6C[counter];
        *(SatanBlock*)&context->Center = *(SatanBlock*)fragment;
        *(SatanBlock*)&context->cachedVertices[0] = *(SatanBlock*)((u8*)data + face->Vertex[0]);
        context->cachedVertices[0].vx -= context->Center.vx;
        context->cachedVertices[0].vy -= context->Center.vy;
        context->cachedVertices[0].vz -= context->Center.vz;
        *(SatanBlock*)&context->cachedVertices[1] = *(SatanBlock*)((u8*)data + face->Vertex[1]);
        context->cachedVertices[1].vx -= context->Center.vx;
        context->cachedVertices[1].vy -= context->Center.vy;
        context->cachedVertices[1].vz -= context->Center.vz;
        *(SatanBlock*)&context->cachedVertices[2] = *(SatanBlock*)((u8*)data + face->Vertex[2]);
        context->cachedVertices[2].vx -= context->Center.vx;
        context->cachedVertices[2].vy -= context->Center.vy;
        context->cachedVertices[2].vz -= context->Center.vz;
        *(SatanBlock*)&context->cachedVertices[3] = *(SatanBlock*)((u8*)data + face->Vertex[3]);
        context->cachedVertices[3].vx -= context->Center.vx;
        context->cachedVertices[3].vy -= context->Center.vy;
        context->cachedVertices[3].vz -= context->Center.vz;
        context->FragmentMatrix.t[0] = context->Center.vx;
        context->FragmentMatrix.t[1] = context->Center.vy + D_801E1A6C[counter].RotationStepY;
        context->FragmentMatrix.t[2] = context->Center.vz;
        if (D_801E1A6C[counter].Scale < parameter && D_80062D98 == 0) {
            D_801E1A6C[counter].Rotation.vx += D_801E1A6C[counter].RotationStepX;
            D_801E1A6C[counter].Rotation.vz += D_801E1A6C[counter].RotationStepZ;
            D_801E1A6C[counter].RotationStepY += D_801E1A6C[counter].VelocityY;
            fragment->Rotation.pad = D_801E1A6C[counter].Rotation.pad + 1;
        }
        RotMatrix(&D_801E1A6C[counter].Rotation, &context->FragmentMatrix);
        CompMatrix(&context->Matrix, &context->FragmentMatrix, &context->FragmentMatrix);
        gte_SetRotMatrix(&context->FragmentMatrix);
        gte_SetTransMatrix(&context->FragmentMatrix);
        gte_ldv3(&context->cachedVertices[0], &context->cachedVertices[1], &context->cachedVertices[2]);
        gte_rtpt();
        setlen(prim, 9);
        *(s32*)&prim->u1 = face->Uv1 | context->Flags;
        *(s32*)&prim->u0 = face->UvClut;
        if (D_801E1A6C[counter].Rotation.pad < 5) {
            depth = 0;
            code = 0x2C;
        } else {
            depth = (D_801E1A6C[counter].Rotation.pad - 4) << 9;
            code = 0x2E;
        }
        gte_stflg(&context->unk18[3]);
        if (context->unk18[3] & 0x60000) {
            D_801E1A6C[counter].Rotation.pad = 12;
            continue;
        }
        gte_nclip();
        *(u16*)&prim->u2 = face->Uv2;
        *(u16*)&prim->u3 = face->Uv3;
        gte_stopz(&context->unk18[0]);
        if (context->unk18[0] == 0) {
            continue;
        }
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_ldv0(&context->cachedVertices[3]);
        gte_rtps();
        gte_stsxy(&prim->x3);
        gte_avsz4();
        gte_stotz(&context->unk18[2]);
        shade = face->Shade;
        context->Color = (shade << 16) | (shade << 8) | shade;
        gte_ldrgb(&context->Color);
        gte_lddp(depth);
        gte_dpcs();
        gte_strgb(&prim->r0);
        prim->code = code;
        addPrim(OT_ENTRY((u32*)context->Vertices, context->unk18[2] >> otShift), prim);
        prim++;
    }
    context->Counter = counter;
    context->Result = (s32)prim;
    return (s32*)face;
}

s32 func_801B1DC0(SatanRenderContext* context, s32 parameter) {
    s32* data = context->Data + 1;
    s32* vertices = (s32*)((char*)data + context->Data[0]);
    context->Flags = vertices[0] & 0xFFFF0000;
    context->Counter = 0;
    SetSpadStack(0x1F8003FC);
    vertices = func_801B11F8(context, data, vertices, parameter);
    func_801B1790(context, data, vertices, parameter);
    ResetSpadStack();
    return context->Result;
}

void* func_801B1E60(SatanRenderContext* context, void* vertices, void* primitives) {
    s32 unused[2]; // 8 bytes of frame that the function never uses
    s32 count;
    s32 index;
    s32 x;
    s32 z;
    s32* cell;
    s32 gridBase;
    s32 rowAddress;
    s32 nodeIndex;
    s32 link;
    u16* entry;
    u16* next;

    count = *(u16*)primitives;
    entry = (u16*)primitives + 2;
    index = 0;
    if (count != 0) {
        do {
            next = entry + 2;
            *(SatanBlock*)&context->cachedVertices[0] = *(SatanBlock*)((u8*)vertices + *entry);
            *(SatanBlock*)&context->cachedVertices[1] = *(SatanBlock*)((u8*)vertices + next[-1]);
            *(SatanBlock*)&context->cachedVertices[2] = *(SatanBlock*)((u8*)vertices + next[0]);
            x = context->cachedVertices[0].vx + context->cachedVertices[1].vx + context->cachedVertices[2].vx;
            z = context->cachedVertices[0].vz + context->cachedVertices[1].vz + context->cachedVertices[2].vz;
            x /= 3;
            z /= 3;
            x += 0x888;
            z += 0xE70;
            x /= 512;
            z /= 512;
            gridBase = (s32)D_801E4B44;
            rowAddress = z * sizeof(SatanFlagSlot);
            rowAddress += gridBase;
            cell = (s32*)(x * sizeof(s32) + rowAddress);
            link = *cell;
            index++;
            if (link != 1) {
                D_801E4D40[D_801E4D3C].Flags = link;
            }
            nodeIndex = D_801E4D3C;
            *cell = (s32)&D_801E4D40[nodeIndex];
            D_801E4D40[nodeIndex].Primitive = entry;
            D_801E4D40[nodeIndex].unk08 = 0;
            D_801E4D3C = nodeIndex + 1;
            entry += 8;
        } while (index < count);
    }
    return entry;
}

SatanPrimitiveRecord* func_801B2048(SatanRenderContext* context, void* vertices, void* primitives) {
    s32 unused[2]; // 8 bytes of frame that the function never uses
    SatanPrimitiveRecord* record;
    u16 count;
    s32 i;
    s32 sumX;
    s32 sumZ;
    s32 flag;
    s32* flagCell;
    s32 index;
    s32 gridBase;
    s32 rowAddress;

    record = (SatanPrimitiveRecord*)((u8*)primitives + 4);
    count = *(u16*)primitives;
    i = 0;
    if (count != 0) {
        gridBase = (s32)D_801E4B44;
        do {
            *(SatanBlock*)&context->cachedVertices[0] = *(SatanBlock*)((u8*)vertices + record->vertexIndex[0]);
            *(SatanBlock*)&context->cachedVertices[1] = *(SatanBlock*)((u8*)vertices + record->vertexIndex[1]);
            *(SatanBlock*)&context->cachedVertices[2] = *(SatanBlock*)((u8*)vertices + record->vertexIndex[2]);
            *(SatanBlock*)&context->cachedVertices[3] = *(SatanBlock*)((u8*)vertices + record->vertexIndex[3]);
            sumX = context->cachedVertices[0].vx + context->cachedVertices[1].vx + context->cachedVertices[2].vx +
                   context->cachedVertices[3].vx;
            sumX /= 4;
            sumZ = context->cachedVertices[0].vz + context->cachedVertices[1].vz + context->cachedVertices[2].vz +
                   context->cachedVertices[3].vz;
            sumZ /= 4;
            sumX += 0x888;
            sumZ += 0xE70;
            sumX /= 512;
            sumZ /= 512;
            rowAddress = sumZ * sizeof(SatanFlagSlot);
            rowAddress += gridBase;
            flagCell = (s32*)(sumX * sizeof(s32) + rowAddress);
            flag = *flagCell;
            i += 1;
            if (flag != 1) {
                D_801E4D40[D_801E4D3C].Flags = flag;
            }
            index = D_801E4D3C;
            *flagCell = (s32)&D_801E4D40[index];
            D_801E4D40[index].Primitive = record;
            D_801E4D40[index].unk08 = 1;
            D_801E4D3C = index + 1;
            record += 1;
        } while (i < count);
    }
    return record;
}

void func_801B226C(SatanRenderContext* context) {
    s32 slot;
    s32 flag;
    s32 offset;
    s32 value;
    s32* header;
    s32* dataStart;

    D_801E4D3C = 0;
    for (slot = 0; slot < 14; slot++) {
        for (flag = 8; flag >= 0; flag--) {
            D_801E4B44[slot].Flags[flag] = 1;
        }
    }
    value = 1;
    offset = 0x30CC;
    while (offset >= 0) {
        *(s32*)((u8*)&D_801E4D40[0].Flags + offset) = value;
        offset -= sizeof(SatanPrimitiveState);
    }
    header = context->Data;
    dataStart = header + 1;
    func_801B2048(context, dataStart, func_801B1E60(context, dataStart, (u8*)dataStart + *header));
}

typedef struct {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 y;
} ScreenPoint;

u32 func_801B2328(ScreenPoint* p0, ScreenPoint* p1, ScreenPoint* p2, ScreenPoint* p3) {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    s16 x3;
    s16 y3;
    s32 cross0;
    s32 cross1;
    s32 cross2;

    x0 = p0->x;
    x1 = p1->x;
    y1 = p1->y;
    y2 = p2->y;
    y0 = p0->y;
    x2 = p2->x;
    y3 = p3->y;
    x3 = p3->x;
    cross0 = ((x0 - x1) * (y1 - y2)) + ((y0 - y1) * (x2 - x1));
    cross1 = ((x0 - x2) * (y2 - y3)) + ((y0 - y2) * (x3 - x2));
    cross2 = ((x0 - x3) * (y3 - y1)) + ((y0 - y3) * (x1 - x3));
    if (cross0 == 0) {
        cross0 = -1;
    }
    if (cross1 == 0) {
        cross1 = -1;
    }
    if (cross2 == 0) {
        cross2 = -1;
    }
    cross0 = cross0 & cross1 & cross2;
    return (u32)cross0 >> 0x1F;
}

void func_801B23E0(SatanRenderContext* context, SVECTOR* position) {
    s32 closestY;
    s32 x;
    s32 z;
    s32 startX;
    s32 endX;
    s32 startZ;
    s32 endZ;
    s32 row;
    s32 column;
    s32 averageY;
    u32 inside;
    u8* vertices;
    SatanPrimitiveState* primitive;
    SatanPrimitiveState* next;
    SatanPrimitiveRecord* record;
    VECTOR* normal;
    ScreenPoint* point;
    SatanFlagSlot* grid;

    closestY = 1;
    x = position->vx - D_801E0824.t[0];
    z = position->vz - D_801E0824.t[2];
    vertices = (u8*)(context->Data + 1);
    if (context->unk10 != 0) {
        x = -x;
        z = -z;
    }
    context->Point.vx = x;
    context->Point.vy = position->vy;
    context->Point.vz = z;
    x += 0x888;
    z += 0xE70;
    x /= 512;
    z /= 512;
    startX = x - 1;
    endX = x + 2;
    startZ = z - 1;
    endZ = z + 2;
    // These nested clamps preserve the original branch layout.
    // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
    startX = startX < 0 ? 0 : (startX < 9 ? startX : 8);
    // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
    endX = endX < 0 ? 0 : (endX < 9 ? endX : 8);
    // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
    startZ = startZ < 0 ? 0 : (startZ < 14 ? startZ : 13);
    // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
    endZ = endZ < 0 ? 0 : (endZ < 14 ? endZ : 13);
    context->Visited = 0;
    context->Found = 0;
    for (row = startZ; row < endZ; row++) {
        grid = D_801E4B44;
        for (column = startX; column < endX; column++) {
            point = (ScreenPoint*)&context->Point;
            if (grid[row].Flags[column] != 1) {
                normal = &context->Normal;
                context->Visited++;
                for (primitive = (SatanPrimitiveState*)grid[row].Flags[column];; primitive = next) {
                    record = primitive->Primitive;
                    *(SatanBlock*)&context->cachedVertices[0] = *(SatanBlock*)(vertices + record->vertexIndex[0]);
                    *(SatanBlock*)&context->cachedVertices[1] = *(SatanBlock*)(vertices + record->vertexIndex[1]);
                    *(SatanBlock*)&context->cachedVertices[2] = *(SatanBlock*)(vertices + record->vertexIndex[2]);
                    *(SatanBlock*)&context->cachedVertices[3] = *(SatanBlock*)(vertices + record->vertexIndex[3]);
                    inside = func_801B2328(
                        point, (ScreenPoint*)&context->cachedVertices[0], (ScreenPoint*)&context->cachedVertices[1],
                        (ScreenPoint*)&context->cachedVertices[2]);
                    averageY =
                        context->cachedVertices[0].vy + context->cachedVertices[1].vy + context->cachedVertices[2].vy;
                    if (primitive->unk08 != 0) {
                        if (inside == 0) {
                            inside = func_801B2328(
                                point, (ScreenPoint*)&context->cachedVertices[1],
                                (ScreenPoint*)&context->cachedVertices[3], (ScreenPoint*)&context->cachedVertices[2]);
                        }
                        averageY += context->cachedVertices[3].vy;
                        averageY /= 4;
                    } else {
                        averageY /= 3;
                    }
                    if (inside == 1) {
                        if (averageY < closestY) {
                            context->Edge0.vx = context->cachedVertices[1].vx - context->cachedVertices[2].vx;
                            context->Edge0.vy = context->cachedVertices[1].vy - context->cachedVertices[2].vy;
                            context->Edge0.vz = context->cachedVertices[1].vz - context->cachedVertices[2].vz;
                            context->Edge1.vx = context->cachedVertices[0].vx - context->cachedVertices[1].vx;
                            context->Edge1.vy = context->cachedVertices[0].vy - context->cachedVertices[1].vy;
                            context->Edge1.vz = context->cachedVertices[0].vz - context->cachedVertices[1].vz;
                            OuterProduct12(&context->Edge0, &context->Edge1, normal);
                            if (context->Normal.vy <= 0) {
                                VectorNormal(normal, normal);
                                closestY = averageY;
                                *(SatanBlock*)&context->Origin = *(SatanBlock*)&context->cachedVertices[0];
                                context->Found++;
                                D_800D3546++;
                            }
                        }
                    }
                    next = (SatanPrimitiveState*)primitive->Flags;
                    D_800D3544++;
                    if (next == (SatanPrimitiveState*)1) {
                        break;
                    }
                }
            }
        }
    }
}

static s32 func_801B2898(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801E7E18[-word - 1];
    }
    return word;
}

static s32 func_801B28D4(s32 value, s32 ease) {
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

void func_801B29CC(void) {
    Choco0Data* effect;
    SVECTOR* delta;
    SVECTOR* otherEnd;
    VECTOR* worldPos;
    s32 i;
    u16 command;
    s32 t;
    u8 unused[0x100];
    s32 flag;

    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    if (D_801E1A10 & 0x80) {
        effect->StartFrame = -1;
        return;
    }
    otherEnd = (SVECTOR*)0x1F800008;
    worldPos = (VECTOR*)0x1F800010;
    delta = (SVECTOR*)0x1F800000;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801C86F0.ActorIndex = -1;
            D_801C871C.ActorIndex = -1;
            D_801C86F0.FramesLeft = 0;
            D_801C871C.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801C86F0.FramesLeft == 0 || D_801C871C.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801C8748 = &D_801C86F0;
                D_801C874C = &D_801C871C;
            } else {
                D_801C8748 = &D_801C871C;
                D_801C874C = &D_801C86F0;
            }
            D_801C8748->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801C8748->Opcode) {
            case CAM_OP_SET_POS:
                D_801C8748->Pos.vx = *effect->u.camera.Script++;
                D_801C8748->Pos.vy = *effect->u.camera.Script++;
                D_801C8748->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801C8748->FramesLeft = func_801B2898(&effect->u.camera.Script);
                D_801C8748->Step.vx = (*effect->u.camera.Script++ - D_801C8748->Pos.vx) / D_801C8748->FramesLeft;
                D_801C8748->Step.vy = (*effect->u.camera.Script++ - D_801C8748->Pos.vy) / D_801C8748->FramesLeft;
                D_801C8748->Step.vz = (*effect->u.camera.Script++ - D_801C8748->Pos.vz) / D_801C8748->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801C874C->Pos.vx - D_801C8748->Pos.vx;
                delta->vy = D_801C874C->Pos.vy - D_801C8748->Pos.vy;
                delta->vz = D_801C874C->Pos.vz - D_801C8748->Pos.vz;
                D_801C8748->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801C8748->StartPos = D_801C8748->Pos;
                D_801C8748->FramesLeft = func_801B2898(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801C8748->Step.vx = (delta->vx - D_801C8748->Pos.vx) / D_801C8748->FramesLeft;
                D_801C8748->Step.vy = (delta->vy - D_801C8748->Pos.vy) / D_801C8748->FramesLeft;
                D_801C8748->Step.vz = (delta->vz - D_801C8748->Pos.vz) / D_801C8748->FramesLeft;
                if (D_801C874C->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801C874C->Pos.vx + D_801C874C->Step.vx * D_801C8748->FramesLeft;
                    otherEnd->vy = D_801C874C->Pos.vy + D_801C874C->Step.vy * D_801C8748->FramesLeft;
                    otherEnd->vz = D_801C874C->Pos.vz + D_801C874C->Step.vz * D_801C8748->FramesLeft;
                } else {
                    otherEnd->vx = D_801C874C->Pos.vx;
                    otherEnd->vy = D_801C874C->Pos.vy;
                    otherEnd->vz = D_801C874C->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801C8748->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801C8748->u.dolly.Distance) /
                    D_801C8748->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801C8748->FramesLeft = func_801B2898(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801C8748->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801C8748->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801C8748->Pos.vz;
                D_801C8748->StartPos.vx = ((delta->vx - D_801C8748->Step.vx * D_801C8748->FramesLeft) * 2) /
                                          (D_801C8748->FramesLeft * D_801C8748->FramesLeft);
                D_801C8748->StartPos.vy = ((delta->vy - D_801C8748->Step.vy * D_801C8748->FramesLeft) * 2) /
                                          (D_801C8748->FramesLeft * D_801C8748->FramesLeft);
                D_801C8748->StartPos.vz = ((delta->vz - D_801C8748->Step.vz * D_801C8748->FramesLeft) * 2) /
                                          (D_801C8748->FramesLeft * D_801C8748->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801C8748->FramesLeft = func_801B2898(&effect->u.camera.Script);
                D_801C8748->Curve = *effect->u.camera.Script++;
                D_801C8748->u.ease.Progress = 0;
                D_801C8748->StartPos.vx = D_801C8748->Pos.vx;
                D_801C8748->StartPos.vy = D_801C8748->Pos.vy;
                D_801C8748->StartPos.vz = D_801C8748->Pos.vz;
                D_801C8748->u.ease.ProgressStep = 0x1000 / D_801C8748->FramesLeft;
                D_801C8748->Step.vx = *effect->u.camera.Script++ - D_801C8748->Pos.vx;
                D_801C8748->Step.vy = *effect->u.camera.Script++ - D_801C8748->Pos.vy;
                D_801C8748->Step.vz = *effect->u.camera.Script++ - D_801C8748->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801C8748->ActorIndex = *effect->u.camera.Script++;
                if (D_801C8748->ActorIndex == 0) {
                    D_801C8748->ActorIndex = effect->Scale;
                }
                D_801C8748->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801C8748->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 9:
                D_801C8748->FramesLeft = func_801B2898(&effect->u.camera.Script);
                break;
            case 8:
                D_80162084 = *effect->u.camera.Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801C8748 = &D_801C86F0;
        D_801C874C = &D_801C871C;
        for (i = 0; i < 2; i++) {
            switch (D_801C8748->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801C8748->Step.vx += D_801C8748->StartPos.vx;
                D_801C8748->Step.vy += D_801C8748->StartPos.vy;
                D_801C8748->Step.vz += D_801C8748->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801C8748->Pos.vx += D_801C8748->Step.vx;
                D_801C8748->Pos.vy += D_801C8748->Step.vy;
                D_801C8748->Pos.vz += D_801C8748->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801C8748->StartPos.vx += D_801C8748->Step.vx;
                D_801C8748->StartPos.vy += D_801C8748->Step.vy;
                D_801C8748->StartPos.vz += D_801C8748->Step.vz;
                D_801C8748->u.dolly.Distance += D_801C8748->u.dolly.DistanceStep;
                worldPos->vx = D_801C874C->Pos.vx - D_801C8748->StartPos.vx;
                worldPos->vy = D_801C874C->Pos.vy - D_801C8748->StartPos.vy;
                worldPos->vz = D_801C874C->Pos.vz - D_801C8748->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801C8748->Pos.vx = D_801C874C->Pos.vx - ((delta->vx * D_801C8748->u.dolly.Distance) >> 12);
                D_801C8748->Pos.vy = D_801C874C->Pos.vy - ((delta->vy * D_801C8748->u.dolly.Distance) >> 12);
                D_801C8748->Pos.vz = D_801C874C->Pos.vz - ((delta->vz * D_801C8748->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801C8748->u.ease.Progress += D_801C8748->u.ease.ProgressStep;
                t = func_801B28D4(t, D_801C8748->Curve);
                D_801C8748->Pos.vx = D_801C8748->StartPos.vx + ((D_801C8748->Step.vx * t) >> 12);
                D_801C8748->Pos.vy = D_801C8748->StartPos.vy + ((D_801C8748->Step.vy * t) >> 12);
                D_801C8748->Pos.vz = D_801C8748->StartPos.vz + ((D_801C8748->Step.vz * t) >> 12);
                break;
            }
            D_801C8748->FramesLeft--;
            D_801C8748 = &D_801C871C;
            D_801C874C = &D_801C86F0;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801C86F0.Opcode != 9) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801C86F0.ActorIndex == -1) {
                RotTrans(&D_801C86F0.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801C86F0.Pos, worldPos);
                if (D_801C86F0.PartIndex != -1) {
                    BattleGetPartPosition(D_801C86F0.ActorIndex, D_801C86F0.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801C86F0.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801C86F0.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801C86F0.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801C871C.Opcode != 9) {
            if (D_801C871C.ActorIndex == -1) {
                RotTrans(&D_801C871C.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801C871C.Pos, worldPos);
                if (D_801C871C.PartIndex != -1) {
                    BattleGetPartPosition(D_801C871C.ActorIndex, D_801C871C.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801C871C.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801C871C.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801C871C.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801C86F0.Opcode != 9) {
            g_BattleCameraPos = D_801C86F0.Pos;
        }
        if (D_801C871C.Opcode != 9) {
            g_BattleCameraTarget = D_801C871C.Pos;
        }
    }
}

static void func_801B3A14(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B29CC)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

void func_801B3A78(void) {
    Choco0Data* effect;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (D_801E1A10 & 2) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B3AD4(void) {
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX matrix;
    s32 flag;
    Choco0Data* effect;
    s32 factor;

    if (D_80062D98 != 0) {
        SetRotMatrix(&D_801E0824);
        SetTransMatrix(&D_801E0824);
        RotTransSV(&D_801E1A14.Position, &g_BattleCameraPos, &flag);
        RotTransSV(&D_801E1A14.Target, &g_BattleCameraTarget, &flag);
        return;
    }
    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    if (D_801E1A10 & 0x80) {
        D_800FAFDC = 0;
        effect->StartFrame = -1;
        return;
    }
    switch (effect->Scale) {
    case 0:
        D_801E1A14.Position.vx = -3000;
        D_801E1A14.Position.vy = -500;
        D_801E1A14.Position.vz = -9000;
        D_801E1A14.Target.vx = 0;
        D_801E1A14.Target.vy = 0;
        D_801E1A14.Target.vz = 0;
        D_801E1A14.OrbitCenter = D_801E1A14.Target;
        D_801E1A14.OrbitDelta.FramesLeft = 0;
        D_801E1A14.TargetDelta.FramesLeft = 0;
        D_801E1A14.PositionDelta.FramesLeft = 0;
        D_800FAFDC = 1;
        effect->Scale++;
        // fallthrough
    case 1:
        if (effect->unk16 < 10) {
            break;
        }
        effect->unk16 = 0;
        effect->Scale++;
        // fallthrough
    case 2:
        if (effect->unk16 == 0) {
            D_801E1A14.PositionDelta.vy = -3500;
            D_801E1A14.PositionDelta.FramesLeft = -24;
            D_801E1A14.OrbitStep.vy = 16;
            D_801E1A14.PositionDelta.vx = 0;
            D_801E1A14.PositionDelta.vz = 0;
            D_801E1A14.OrbitDelta.FramesLeft = 160;
        }
        if (D_801E1A14.PositionDelta.FramesLeft != 0) {
            break;
        }
        effect->unk16 = 0;
        effect->Scale++;
        // fallthrough
    case 3:
        if (effect->unk16 == 0) {
            D_801E1A14.OrbitStep.vy = 16;
            D_801E1A14.OrbitDelta.FramesLeft = 80;
        }
        if (D_801E1A14.PositionDelta.FramesLeft != 0) {
            break;
        }
        effect->unk16 = 0;
        effect->Scale++;
        // fallthrough
    case 4:
        if (effect->unk16 == 0) {
            D_801E1A14.PositionDelta.vy = -3500;
            D_801E1A14.PositionDelta.FramesLeft = -32;
            D_801E1A14.OrbitStep.vy = 16;
            D_801E1A14.PositionDelta.vx = 0;
            D_801E1A14.PositionDelta.vz = 0;
            D_801E1A14.OrbitDelta.FramesLeft = 160;
        }
        break;
    case 5:
        if (effect->unk16 == 0) {
            D_801E1A14.Position.vx = 3000;
            D_801E1A14.Position.vy = -2800;
            D_801E1A14.Position.vz = -10000;
            BattleEffectRegister(func_801B3A78);
        }
        if (!(D_801E1A10 & 0x80)) {
            break;
        }
        effect->unk16 = 0;
        effect->Scale++;
        // fallthrough
    case 6:
        if (effect->unk16 >= 4) {
            D_800FAFDC = 0;
            effect->StartFrame = -1;
            D_801E1A10 |= 2;
        }
        break;
    case 10:
        factor = 1600;
        if (effect->unk16 == 0) {
            D_801E1A14.PositionDelta.vy = 2000;
            D_801E1A14.PositionDelta.FramesLeft = -40;
            D_801E1A14.OrbitStep.vy = 16;
            D_801E1A14.OrbitDelta.FramesLeft = 80;
            D_801E1A14.PositionDelta.vx = (D_801E1A14.Direction.vx * factor) >> 12;
            D_801E1A14.PositionDelta.vz = (D_801E1A14.Direction.vz * factor) >> 12;
            BattleEffectRegister(func_801B3A78);
        }
        if (D_801E1A10 & 0x80) {
            effect->Scale = 6;
            effect->unk16 = 0;
        }
        break;
    }
    if (D_801E1A14.PositionDelta.FramesLeft != 0) {
        if (D_801E1A14.PositionDelta.FramesLeft < 0) {
            factor = -D_801E1A14.PositionDelta.FramesLeft;
            D_801E1A14.PositionDelta.FramesLeft = factor;
            D_801E1A14.PositionStep.vx = D_801E1A14.PositionDelta.vx / factor;
            D_801E1A14.PositionStep.vy = D_801E1A14.PositionDelta.vy / factor;
            D_801E1A14.PositionStep.vz = D_801E1A14.PositionDelta.vz / factor;
        } else {
            D_801E1A14.PositionDelta.FramesLeft--;
            D_801E1A14.Position.vx += D_801E1A14.PositionStep.vx;
            D_801E1A14.Position.vy += D_801E1A14.PositionStep.vy;
            D_801E1A14.Position.vz += D_801E1A14.PositionStep.vz;
        }
    }
    if (D_801E1A14.TargetDelta.FramesLeft != 0) {
        if (D_801E1A14.TargetDelta.FramesLeft < 0) {
            factor = -D_801E1A14.TargetDelta.FramesLeft;
            D_801E1A14.TargetDelta.FramesLeft = factor;
            D_801E1A14.TargetStep.vx = D_801E1A14.TargetDelta.vx / factor;
            D_801E1A14.TargetStep.vy = D_801E1A14.TargetDelta.vy / factor;
            D_801E1A14.TargetStep.vz = D_801E1A14.TargetDelta.vz / factor;
        } else {
            D_801E1A14.TargetDelta.FramesLeft--;
            D_801E1A14.Target.vx += D_801E1A14.TargetStep.vx;
            D_801E1A14.Target.vy += D_801E1A14.TargetStep.vy;
            D_801E1A14.Target.vz += D_801E1A14.TargetStep.vz;
        }
    }
    if (D_801E1A14.OrbitDelta.FramesLeft != 0) {
        if (D_801E1A14.OrbitDelta.FramesLeft < 0) {
            factor = -D_801E1A14.OrbitDelta.FramesLeft;
            D_801E1A14.OrbitDelta.FramesLeft = factor;
            D_801E1A14.OrbitStep.vy = D_801E1A14.OrbitDelta.vy / factor;
        } else {
            D_801E1A14.OrbitDelta.FramesLeft--;
            rotation.vx = 0;
            rotation.vz = 0;
            rotation.vy = D_801E1A14.OrbitStep.vy;
            RotMatrix(&rotation, &matrix);
            offset.vy = 0;
            offset.vx = D_801E1A14.Position.vx - D_801E1A14.OrbitCenter.vx;
            offset.vz = D_801E1A14.Position.vz - D_801E1A14.OrbitCenter.vz;
            ApplyMatrixSV(&matrix, &offset, &offset);
            D_801E1A14.Position.vx = offset.vx + D_801E1A14.OrbitCenter.vx;
            D_801E1A14.Position.vz = offset.vz + D_801E1A14.OrbitCenter.vz;
        }
    }
    SetRotMatrix(&D_801E0824);
    SetTransMatrix(&D_801E0824);
    RotTransSV(&D_801E1A14.Position, &g_BattleCameraPos, &flag);
    RotTransSV(&D_801E1A14.Target, &g_BattleCameraTarget, &flag);
    D_801E1A14.Direction.vx = D_801E1A14.Target.vx - D_801E1A14.Position.vx;
    D_801E1A14.Direction.vy = D_801E1A14.Target.vy - D_801E1A14.Position.vy;
    D_801E1A14.Direction.vz = D_801E1A14.Target.vz - D_801E1A14.Position.vz;
    VectorNormal(&D_801E1A14.Direction, &D_801E1A14.Direction);
    effect->AnimationFrame++;
    effect->unk16++;
}

void func_801B4350(void) {
    SatanEntry* entry;
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        entry = &D_801E16B0[i];
        entry->unk08 = 0;
        entry->unk04 = 0;
        D_801E16B0[i].unk00 = 0;
        for (j = 7; j >= 0; j--) {
            D_801E16B0[i].unk0C[j] = 0;
        }
    }
}

void func_801B43B0(SatanEntry* queue, s32 value) {
    s32 writeIndex;
    s32 readIndex;
    s32 count;

    writeIndex = queue->unk00;
    readIndex = queue->unk04;
    count = queue->unk08;

    queue->unk0C[writeIndex++] = value;
    if (++count >= 8) {
        count = 8;
    }
    if (writeIndex >= 8) {
        writeIndex = 0;
    }
    if (writeIndex == readIndex) {
        readIndex++;
        if (--count < 0) {
            count = 0;
        }
        if (readIndex >= 8) {
            readIndex = 0;
        }
    }
    queue->unk00 = writeIndex;
    queue->unk04 = readIndex;
    queue->unk08 = count;
}

extern s32 D_801E11EC;

void func_801B4424(void) {
    s32 offset;

    D_801E11EC = 0;
    offset = 0x428;
    do {
        *(s32*)((u8*)D_801E11F0 + offset) = 0;
        offset -= 0x98;
    } while (offset >= 0);
}

void func_801B4454(SatanMotion* motion) {
    VECTOR axis;
    VECTOR horizontal;
    MATRIX turn;
    MATRIX tilt;
    VECTOR* direction;
    s32 length;
    s32 flags;
    s32 angle;

    motion->TargetDirection.vx = motion->Target.vx - motion->Pos.vx;
    motion->TargetDirection.vy = motion->Target.vy - motion->Pos.vy;
    motion->TargetDirection.vz = motion->Target.vz - motion->Pos.vz;
    // VectorNormal returns the squared length; libgte.h currently declares void.
    length = SquareRoot0(((s32 (*)(VECTOR*, VECTOR*))VectorNormal)(&motion->TargetDirection, &motion->TargetDirection));
    if (motion->ArrivalDistance >= length) {
        flags = motion->Flags;
        if (!(flags & 0x40000000)) {
            motion->Flags = flags | 0x80000000;
        }
    } else {
        motion->Flags &= 0x3FFFFFFF;
    }
    motion->Distance = length;
    // Dead if after a store: retained from the target.
    if (length) {
        flags = 0;
    }
    length = motion->Speed;
    motion->PreviousSpeed = length;
    angle = func_801B0128(&motion->Direction, &motion->TargetDirection, &axis);
    motion->TargetAngle = angle;
    if (motion->Flags & 0x04000000) {
        if (motion->Turn < angle) {
            angle = motion->Turn;
        }
    }
    motion->TurnAngle = angle;
    func_801B0204(angle, &turn, &axis);
    direction = &motion->Direction;
    ApplyMatrixLV(&turn, direction, direction);
    *(SatanBlock*)&motion->PreviousPos = *(SatanBlock*)&motion->Pos;
    motion->Pos.vx += (length * motion->Direction.vx) >> 12;
    motion->Pos.vy += (length * motion->Direction.vy) >> 12;
    motion->Pos.vz += (length * motion->Direction.vz) >> 12;
    if (motion->Flags & 0x10000000) {
        func_801B0204(func_801B0128(&motion->Forward, direction, &axis), &motion->Matrix, &axis);
    } else {
        axis.vx = motion->Direction.vx;
        axis.vy = 0;
        axis.vz = motion->Direction.vz;
        VectorNormal(&axis, &axis);
        func_801B0204(func_801B0128(&motion->Forward, &axis, &horizontal), &turn, &horizontal);
        func_801B0204(func_801B0128(&axis, direction, &horizontal), &tilt, &horizontal);
        MulMatrix0(&tilt, &turn, &motion->Matrix);
    }
}

void func_801B46C0(void) {
    char reserved[8];
    MATRIX matrix;
    VECTOR scale;
    VECTOR direction;
    char pad[0x10];
    SVECTOR position;
    Choco0Data* effect;
    SatanMotion* motion;
    SatanEntry* trail;
    ModelRenderDesc* desc;
    CVECTOR* color;
    s32 brightness;
    s32 trailScale;
    s32 turn;
    s32 index;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    motion = &D_801E11F0[effect->unk16];
    trail = &D_801E16B0[effect->unk16];
    if (D_80062D98 == 0) {
        func_801B4454(motion);
        D_801E1810[effect->unk16][trail->unk00] = motion->Pos;
        func_801B43B0(trail, (s32)&D_801E1810[effect->unk16][trail->unk00]);
    }
    switch (effect->Scale) {
    case 0:
        if (motion->Flags < 0) {
            ApplyMatrixSV(&D_801E0824, &D_801C8454[effect->u.stars.Angle].TrackingTarget, &position);
            position.vx = (u16)position.vx + D_801E0824.t[0];
            position.vy = (u16)position.vy + D_801E0824.t[1];
            position.vz = (u16)position.vz + D_801E0824.t[2];
            direction.vx = position.vx - motion->Pos.vx;
            direction.vy = 0;
            direction.vz = position.vz - motion->Pos.vz;
            VectorNormal(&direction, &direction);
            i = 0x4B0;
            motion->Target.vx = motion->Pos.vx + ((direction.vx * i) >> 12);
            motion->Target.vy = motion->Pos.vy;
            motion->Target.vz = motion->Pos.vz + ((direction.vz * i) >> 12);
            turn = D_801C8454[effect->u.stars.Angle].TrackingTurn;
            motion->Flags |= 0x40000000;
            motion->Turn = turn;
            effect->Scale = 1;
        }
        break;
    case 1:
        motion->Target.vy -= 5;
        break;
    }
    matrix = D_801E0824;
    MulMatrix2(&motion->Matrix, &matrix);
    matrix.t[0] = motion->Pos.vx;
    matrix.t[1] = motion->Pos.vy;
    matrix.t[2] = motion->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->u.stars.unk0C;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801BEF4C;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->tpage = 0;
    desc->clut = 0;
    if (effect->AnimationFrame >= 0x2B) {
        brightness = effect->AnimationFrame - 0x2B;
        desc->color = brightness * 0x155;
        brightness = 0x40 - brightness * 5;
    } else {
        desc->color = 0;
        brightness = 0x40;
    }
    SetFarColor(0, 0, 0);
    D_801E07AC = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801E07AC);
    color = &D_801C8694.color;
    color->b = brightness;
    color->g = brightness;
    color->r = brightness;
    index = trail->unk04;
    trailScale = 0x1F40;
    for (i = 0; i < trail->unk08; i++) {
        if (index >= 8) {
            index = 0;
        }
        D_801C8694.frameIndex = i * 2;
        BattleSetBillboardMatrix((SVECTOR*)trail->unk0C[index], trailScale, -(trailScale >> 4));
        index++;
        D_801E07AC = func_800D4D90((SpriteRenderDesc*)((u8*)&D_801C8694 - 4), g_cDb->unk70, 0xC, D_801E07AC);
    }
    if (effect->AnimationFrame >= 0x37) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B4B98(void) {
    SVECTOR position;
    VECTOR direction;
    Choco0Data* effect;
    Choco0Data* spawn;
    s32 index;
    s32 i;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if ((u16)effect->AnimationFrame < 10) {
            index = D_801E11EC;
            for (i = 0; i < 8; i++) {
                if (D_801C8454[i].Frame == effect->AnimationFrame) {
                    D_801C8454[i].Frame = -1;
                    spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B46C0)];
                    spawn->u.stars.unk0C = 0x1B85;
                    spawn->u.stars.Angle = i;
                    spawn->Scale = 0;
                    spawn->unk16 = index;
                    D_801E11F0[index].Flags |= 0x4000000;
                    ApplyMatrixSV(&D_801E0824, &D_801C8454[i].Origin, &position);
                    D_801E11F0[index].Pos.vx = position.vx + D_801E0824.t[0];
                    D_801E11F0[index].Pos.vy = position.vy + D_801E0824.t[1];
                    D_801E11F0[index].Pos.vz = position.vz + D_801E0824.t[2];
                    ApplyMatrixSV(&D_801E0824, &D_801C8454[i].Target, &position);
                    D_801E11F0[index].Target.vx = position.vx + D_801E0824.t[0];
                    D_801E11F0[index].Target.vy = position.vy + D_801E0824.t[1];
                    D_801E11F0[index].Target.vz = position.vz + D_801E0824.t[2];
                    VectorNormal(&D_801C8454[i].Direction, &direction);
                    ApplyMatrixLV(&D_801E0824, &direction, &D_801E11F0[index].Direction);
                    D_801E11F0[index].Turn = D_801C8454[i].Turn;
                    D_801E11F0[index].Speed = D_801C8454[i].Speed;
                    D_801E11F0[index].ArrivalDistance = 1200;
                    ApplyMatrixLV(&D_801E0824, &D_801C8614, &D_801E11F0[index].Forward);
                    {
                        SatanBlock* trail = (SatanBlock*)&D_801E1810[index][0];
                        *trail = *(SatanBlock*)&D_801E11F0[index].Pos;
                        func_801B43B0(&D_801E16B0[index], (s32)trail);
                    }
                    index++;
                }
            }
            D_801E11EC = index;
        }
        if (effect->AnimationFrame >= 12) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B4F68(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    VECTOR left;
    VECTOR right;
    VECTOR direction;
    Choco0Data* effect;
    s32 displacement;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    left.vx = -870;
    left.vy = -1370;
    left.vz = -970;
    right.vx = 870;
    right.vy = -1370;
    right.vz = -970;
    scale.vx = scale.vy = scale.vz = effect->u.velocity.vx;
    ScaleMatrix(&matrix, &scale);
    ApplyMatrixLV(&D_801E0824, &left, &left);
    ApplyMatrixLV(&D_801E0824, &right, &right);
    left.vx += D_801E0824.t[0];
    left.vy += D_801E0824.t[1];
    left.vz += D_801E0824.t[2];
    right.vx += D_801E0824.t[0];
    right.vy += D_801E0824.t[1];
    right.vz += D_801E0824.t[2];
    ApplyMatrixLV(&g_BattleWorldView.m, &left, &left);
    ApplyMatrixLV(&g_BattleWorldView.m, &right, &right);
    left.vx += g_BattleWorldView.m.t[0];
    left.vy += g_BattleWorldView.m.t[1];
    left.vz += g_BattleWorldView.m.t[2];
    right.vx += g_BattleWorldView.m.t[0];
    right.vy += g_BattleWorldView.m.t[1];
    right.vz += g_BattleWorldView.m.t[2];
    displacement = -(effect->u.velocity.vx >> 3);
    VectorNormal(&left, &direction);
    left.vx = ((displacement * direction.vx) >> 12) + left.vx;
    left.vy = ((displacement * direction.vy) >> 12) + left.vy;
    left.vz = ((displacement * direction.vz) >> 12) + left.vz;
    VectorNormal(&right, &direction);
    right.vx = ((displacement * direction.vx) >> 12) + right.vx;
    right.vy = ((displacement * direction.vy) >> 12) + right.vy;
    right.vz = ((displacement * direction.vz) >> 12) + right.vz;
    SetRotMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801BE990;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    SetFarColor(0, 0, 0);
#ifdef PLATFORM_PSYZ
    // The PS1 copies a whole VECTOR into the three words of matrix.t, and
    // its pad word lands on the next local. Natively it hit the stack guard.
    matrix.t[0] = left.vx;
    matrix.t[1] = left.vy;
    matrix.t[2] = left.vz;
#else
    *(VECTOR*)matrix.t = left;
#endif
    SetTransMatrix(&matrix);
    D_801E07AC = func_800D29D4(desc, g_cDb->unk70, 12, D_801E07AC);
#ifdef PLATFORM_PSYZ
    matrix.t[0] = right.vx;
    matrix.t[1] = right.vy;
    matrix.t[2] = right.vz;
#else
    *(VECTOR*)matrix.t = right;
#endif
    SetTransMatrix(&matrix);
    D_801E07AC = func_800D29D4(desc, g_cDb->unk70, 12, D_801E07AC);
    if (effect->AnimationFrame >= 12) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 4) {
            effect->u.velocity.vx += (u16)effect->u.velocity.vy;
        } else {
            effect->u.velocity.vx >>= 1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B5388(RECT* rect) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    s32 savedX;
    s32 savedY;
    s32 columns;
    s32 rows;
    SatanRenderContext* context;

    columns = 23;
    rows = 28;
    if (D_801E07C4 != 0) {
        rotation.vx = 1024;
        rotation.vy = 2048;
        rotation.vz = 0;
        matrix.t[0] = D_801E0824.t[0] / columns;
        matrix.t[1] = -(D_801E0824.t[2] / rows) - 5;
    } else {
        rotation.vx = 1024;
        rotation.vy = 0;
        rotation.vz = 0;
        matrix.t[0] = -(D_801E0824.t[0] / columns);
        matrix.t[1] = D_801E0824.t[2] / rows - 5;
    }
    matrix.t[2] = 512;
    RotMatrix(&rotation, &matrix);
    scale.vx = 4096 / columns;
    scale.vy = 1;
    scale.vz = 4096 / rows;
    ScaleMatrix(&matrix, &scale);
    SetDrawEnv(&D_801C8750, &g_db[g_dbIndex ^ 1].draw);
    AddPrim(&g_cDb->unk4080[1], &D_801C8750);
    AddPrim(&g_cDb->unk4080[1], &D_801C869C);
    ReadGeomOffset(&savedX, &savedY);
    SetGeomOffset(rect->w / 2, rect->h / 2);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    context = (SatanRenderContext*)0x1F800000;
    context->Data = D_8016209C;
    context->unk08 = 0;
    context->unk10 = 1;
    context->Result = (s32)D_801E07AC;
    context->Vertices = &g_cDb->unk4080[1];
    SetFarColor(D_800F5B70.r, D_800F5B70.g, D_800F5B70.b);
    D_801E07AC = (void*)func_801B0B5C(context, 512);
    SetGeomOffset(savedX, savedY);
    AddPrim(&g_cDb->unk4080[1], &D_801C86C4);
    SetDrawArea(&D_801C8790, rect);
    AddPrim(&g_cDb->unk4080[1], &D_801C8790);
    D_801C87A8[0] = rect->x;
    D_801C87A8[1] = rect->y;
    SetDrawOffset(&D_801C879C, D_801C87A8);
    AddPrim(&g_cDb->unk4080[1], &D_801C879C);
}

extern SatanBlock D_801BF984[];

void func_801B5760(SatanBlock* source) {
    s32 i;

    for (i = 0; i < 0x135; i++) {
        D_801BF984[i] = source[i];
    }
}

void func_801B57AC(SVECTOR* from, SVECTOR* to, SVECTOR* delta) {
    s32 i;

    for (i = 0; i < 0x135; i++) {
        delta[i].vx = to[i].vx - from[i].vx;
        delta[i].vy = to[i].vy - from[i].vy;
        delta[i].vz = to[i].vz - from[i].vz;
    }
}

void func_801B5804(void) {
    ModelRenderDesc* desc = (ModelRenderDesc*)0x1F800000;

    desc->model = D_801BF980;
    desc->flags = MODEL_DEPTH_CUE;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801E07AC = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801E07AC);
}

void func_801B5884(SatanRenderContext* context, s32 parameter) {
    context->Data = D_801BF980;
    context->unk08 = 0xC;
    context->unk10 = 0;
    context->Vertices = &g_cDb->unk70;
    context->Result = D_801E07AC;
    D_801E07AC = func_801B0B5C(context, parameter);
}

void func_801B58DC(SatanRenderContext* context, s32 scale) {
    s32 savedScale;
    s32 xMin;
    s32 xMax;
    s32 zMin;
    s32 zMax;
    s32 i;
    s32 height;
    s16 x;
    s16 z;
    u16* baseline;
    u8* flags;
    SatanModelPosition* model;
    SVECTOR* position;

    savedScale = scale;
    context->Data = D_801BF980;
    context->unk10 = D_801E07C4;
    if (D_801E07C4) {
        xMin = D_801E0824.t[0] - 0x888;
        xMax = D_801E0824.t[0] + 0x888;
        zMin = D_801E0824.t[2] - 0xD58;
        zMax = D_801E0824.t[2] + 0xE70;
    } else {
        xMin = D_801E0824.t[0] - 0x888;
        xMax = D_801E0824.t[0] + 0x888;
        zMin = D_801E0824.t[2] - 0xE70;
        zMax = D_801E0824.t[2] + 0xD58;
    }
    i = 0;
    flags = &g_BattleModels[0].specialFlags;
    baseline = (u16*)&D_801E07C8[0].vy;
    D_800D3544 = 0;
    D_800D3546 = 0;
    do {
        model = (SatanModelPosition*)&g_BattleModels[i].stageMatrix;
        x = model->rootTrans.vx;
        position = &model->rootTrans;
        if (x >= xMin && xMax >= x) {
            z = model->rootTrans.vz;
            if (z >= zMin && zMax >= z) {
                func_801B23E0(context, position);
                if (context->Found) {
                    context->Point.vy = *baseline;
                    height = (func_801B045C(&context->Point, &context->Origin, &context->Normal) * savedScale) >> 12;
                    g_BattleModels[i].rootTrans.vy = *baseline - height;
                    if (height) {
                        *flags |= 0x10;
                    } else if (!(D_801E0818[i] & 0x10)) {
                        *flags &= 0xEF;
                    }
                }
            }
        }
        flags += sizeof(BattleModel);
        baseline += sizeof(SVECTOR) / sizeof(u16);
        i++;
    } while (i < 10);
}

void func_801B5ACC(void) {
    s32 unused[2]; // The frame includes eight unused bytes before the matrix.
    MATRIX matrix;
    VECTOR scale;
    Choco0Data* effect;
    Choco0Data* spawn;
    s32 modelScale;
    s32 collisionScale;
    s32 brightness;
    s32 frame;
    s32 weight;
    SatanRenderContext* context = (SatanRenderContext*)0x1F800000;

    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    switch (effect->Scale) {
    case 0:
        frame = effect->unk16;
        modelScale = frame * 0xDB;
        collisionScale = (frame + 1) * 0xDB;
        brightness = frame << 8;
        if (D_80062D98 != 0) {
            break;
        }
        if (frame == 0) {
            BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801E07B4), 0x14C);
        }
        if (effect->unk16 < 16) {
            break;
        }
        effect->Scale = 1;
        effect->unk16 = 0;
        // fall through
    case 1:
        modelScale = collisionScale = 0xDB6;
        brightness = 0x1000;
        if (D_80062D98 != 0) {
            break;
        }
        if (effect->unk16 == 4) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B4F68)];
            spawn->u.velocity.vx = 0;
            spawn->u.velocity.vy = 0xE49;
            BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801E07B4), 0x189);
        }
        if (effect->unk16 == 21) {
            D_801E1A10 |= 0x40000040;
            effect->unk16 = (u16)effect->unk16 + 1;
        }
        if (effect->unk16 >= 32) {
            if (D_801E1A10 & 0x20000000) {
                effect->Scale = 4;
            } else {
                effect->Scale = 2;
            }
            effect->unk16 = 0;
        }
        break;
    case 2:
        modelScale = collisionScale = 0xDB6;
        brightness = 0x1000;
        if (D_80062D98 != 0) {
            break;
        }
        if (effect->unk16 == 1) {
            BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801E07B4), 0x14B);
        }
        weight = effect->unk16 << 8;
        func_801B5760(D_801C58C8);
        gteMIMefunc(D_801BF984, D_801E0844, 0x135, weight);
        if (effect->unk16 < 16) {
            break;
        }
        effect->Scale = 3;
        effect->unk16 = 0;
        // fall through
    case 3:
        modelScale = collisionScale = 0xDB6;
        brightness = 0x1000;
        if (D_80062D98 != 0) {
            break;
        }
        if (effect->unk16 == 0) {
            BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801E07B4), 0x1A5);
        }
        if (effect->unk16 == 6) {
            BattleEffectRegister(func_801B4B98);
        }
        if (effect->unk16 >= 70) {
            effect->Scale = 4;
            effect->unk16 = 0;
        }
        break;
    case 4:
        frame = effect->unk16;
        modelScale = 0xDB6;
        collisionScale = 0xDB6 - (frame + 1) * 0x6D;
        if (collisionScale < 0) {
            collisionScale = 0;
        }
        if (D_80062D98 == 0) {
            if (frame == 1) {
                BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801E07B4), 0x152);
            }
            if (effect->unk16 >= 33) {
                effect->Scale = 5;
                effect->unk16 = 0;
            }
        }
        break;
    case 5:
        modelScale = collisionScale = brightness = 0;
        if (D_80062D98 != 0 || effect->unk16 < 2) {
            break;
        }
        effect->Scale = 6;
        effect->unk16 = 0;
        // fall through
    case 6:
        modelScale = collisionScale = brightness = 0;
        effect->StartFrame = -1;
        D_801E1A10 |= 0x10000000;
        break;
    }
    matrix = D_801E0824;
    scale.vx = scale.vz = 0x1000;
    scale.vy = modelScale;
    ScaleMatrix(&matrix, &scale);
    context->Data = D_801BF980;
    context->unk08 = 12;
    context->Vertices = g_cDb->unk70;
    context->Result = (s32)D_801E07AC;
    if (effect->Scale < 4) {
        CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        context->unk10 = 2;
        context->Color = 0x80808080;
        D_801E07AC = (void*)func_801B0B5C(context, brightness);
    } else {
        CompMatrix(&g_BattleWorldView.m, &matrix, &context->Matrix);
        SetFarColor(0, 0, 0);
        D_801E07AC = (void*)func_801B1DC0(context, effect->unk16 + 4);
    }
    func_801B58DC(context, collisionScale);
    if (!(D_801E1A10 & 0x40000000) && D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->unk16 = (u16)effect->unk16 + 1;
    }
}

typedef struct {
    CVECTOR color;
    s16 depth;
} SatanFarColor;

void func_801B6060(void) {
    Choco0Data* slots;
    Choco0Data* slot;
    Choco0Data* child;
    s32 scale;
    s32 frame;
    s32 i;
    u8* flags;

    if ((D_801E1A10 & 0x40000000) || D_80062D98) {
        return;
    }
    slots = g_BattleDetachedSlots;
    slot = &slots[g_BattleDetachedCursor];
    switch (slot->Scale) {
    case 0:
        if (slot->AnimationFrame < 15) {
            break;
        }
        slot->Scale = 1;
    case 1:
        child = &slots[BattleDetachedRegister(func_801B5ACC)];
        child->Pos = slot->Pos;
        child->unk16 = 0;
        child->Scale = 0;
        slot->Scale = 2;
        break;
    case 2:
        break;
    }
    if (D_801E1A10 & 0x10000000) {
        D_801E1A10 &= ~0x10000000;
        slot->unk16 = slot->AnimationFrame;
    }
    frame = slot->AnimationFrame;
    if (frame < 16) {
        scale = 0;
    } else if (slot->AnimationFrame >= 16 && slot->AnimationFrame < 32) {
        D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
        scale = (slot->AnimationFrame - 16) << 7;
    } else if (frame < slot->unk16) {
        scale = 0x800;
    } else {
        scale = 0x800 - ((frame - slot->unk16) << 8);
    }
    if (slot->AnimationFrame == 0x29) {
        for (i = 0; i < 10; i++) {
            if ((1 << i) & D_801E07B4) {
                func_800D5774(i);
            }
        }
    }
    if (slot->AnimationFrame == 0x61 && !(D_801E1A10 & 0x20000000)) {
        for (i = 0; i < 10; i++) {
            if ((1 << i) & D_801E07B4) {
                func_800D5774(i);
            }
        }
    }
    if (slot->AnimationFrame >= slot->unk16 + 8) {
        if (!(D_801E1A10 & 0x20000000)) {
            for (i = 0, flags = &g_BattleModels[0].specialFlags; i < 10; i++) {
                g_BattleModels[i].rootTrans.vy = D_801E07C8[i].vy;
                if (!(D_801E0818[i] & 0x10)) {
                    *flags &= 0xEF;
                }
                flags += sizeof(BattleModel);
            }
        }
        scale = 0;
        slot->StartFrame = -1;
        D_800FAFDC = 0;
        D_801E1A10 |= 0x800000C0;
    }
    ((SatanFarColor*)&D_800F5B70)->depth = scale;
    slot->AnimationFrame = (slot->AnimationFrame + 1);
}

void func_801B639C(void) {
    SVECTOR rotation;
    Choco0Data* slot;
    s32 i;
    s32 yaw;

    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    slot = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B6060)];
    BattleEntityGetCenter(D_801E07B4, &slot->Pos);
    slot->Pos.vy = 0;
    slot->Scale = 0;
    slot->unk16 = 0x16A;
    i = g_BattleModels[D_801E07B8].rootRot.vy;
    if ((u32)(i - 0x400) < 0x800U) {
        D_801E07C4 = 0;
    } else {
        D_801E07C4 = 1;
    }
    rotation.vx = 0;
    yaw = D_801E07C4;
    rotation.vy = yaw << 0xB;
    rotation.vz = 0;
    RotMatrix(&rotation, &D_801E0824);
    D_801E0824.t[0] = slot->Pos.vx;
    D_801E0824.t[1] = 0;
    D_801E0824.t[2] = slot->Pos.vz;
    func_801B5388(&D_801C86DC);
    for (i = 0; i < 10; i++) {
        *(SatanBlock*)&D_801E07C8[i] = *(SatanBlock*)&g_BattleModels[i].rootTrans;
        D_801E0818[i] = g_BattleModels[i].specialFlags;
    }
    *(s32**)0x1F800000 = D_801BF980;
    func_801B226C((SatanRenderContext*)0x1F800000);
    func_801B57AC((SVECTOR*)((u8*)D_801BF980 + 4), D_801C2514, D_801E0844);
    func_801B4424();
    func_801B4350();
    *(SVECTOR**)0x1F800004 = D_801C2514;
    func_801B1178((SatanRenderContext*)0x1F800000);
    func_801B3A14(D_801C8624, &D_801E0824, D_801E07B8);
}

void func_801B65BC(void) {
    Choco0Data* slot;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (slot->Scale & D_801E1A10) {
        slot->StartFrame = -1;
    }
}

void func_801B65FC(void) {
    char* table;

    table = D_801D47AC;
    if (g_dbIndex == 0) {
        table = D_801C87AC;
    }
    D_801E07AC = table;
    if ((s32)D_801E1A10 < 0) {
        *(s32*)D_801E07B0 = -1;
    }
}

s32 BattleDetachedRegister(void (*callback)(void));
void BattleEnqueueLoadImage(RECT* rect, u_long* ptr);
void func_801B639C(void);
extern u_long D_801B67C8[];
extern u_long D_801C86E4;
extern RECT D_801C86E8;

void func_801B664C(s32 targetMask, s32 callbackArg) {
    D_801E07B0 = (Lv5DeathData*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B65FC)];
    BattleSetLoadTimToVram(D_801B67C8, 3, 0x80, 0);
    BattleEnqueueLoadImage(&D_801C86E8, &D_801C86E4);
    g_BattleEffectSlots[BattleEffectRegister(func_801B65BC)].Scale = 0x40;
    BattleEffectRegister(func_801B639C);
    D_801E07B4 = targetMask;
    D_801E07B8 = callbackArg;
    D_801E1A10 = 0;
    D_800FAFDC = 1;
}

static void func_801B672C(s32 targetMask, s32 callbackArg) {
    g_BattleEffectSlots[BattleEffectRegister(func_801B65BC)].Scale = 0x80;
    D_801E1A10 &= ~0x40000000;
    if (targetMask == (1 << callbackArg)) {
        D_801E1A10 |= 0x20000000;
    }
    D_801E07B4 = targetMask;
    D_801E07B8 = callbackArg;
}
