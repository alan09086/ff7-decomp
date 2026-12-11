//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include <psxsdk/spadstack.h>
#include "../battle/battle.h"
#include <psxsdk/inline_c.h>

typedef struct {
    u16 Vertex[4];
    CVECTOR Color[4];
} NightQuad;

typedef struct {
    /* 0x00 */ s32* Data;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 Result;
    /* 0x10 */ s32 Flags;
    /* 0x14 */ s32 Area;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 Depth;
    /* 0x20 */ char pad20[0x44];
    /* 0x64 */ SVECTOR Vertices[4];
    /* 0x84 */ char pad84[0x18];
    /* 0x9C */ VECTOR Direction;
    /* 0xAC */ VECTOR Radial;
    /* 0xBC */ VECTOR Axis;
    /* 0xCC */ char padCC[8];
    /* 0xD4 */ CVECTOR ShadedColor;
    /* 0xD8 */ s32 unkD8;
    /* 0xDC */ CVECTOR BaseColor;
    /* 0xE0 */ CVECTOR FarColor;
} NightRenderContext;

void func_801B1B54(void);

typedef struct {
    s16 Angle;
    u8 Index;
    u8 Side;
} NightFace;

typedef struct {
    u8 u0, v0;
    u16 clut;
    u8 u1, v1, u2, v2, u3, v3;
    u16 pad12;
} NightUV;

typedef struct {
    u16 VertexIndex[4];
    NightUV UV;
} NightPrimitive;

extern NightFace D_801DC734[24];
extern NightFace D_801DC794[24];

NightPrimitive* func_801B048C(NightRenderContext* context, s32* data, s32* primitives);

s32* func_801B09B8(NightRenderContext* context, s32* data, s32* primitives, s32 parameter);

typedef struct {
    s32 WriteIndex;
    s32 ReadIndex;
    s32 Count;
    s32 Capacity;
    s32 PreviousWriteIndex;
    s32 PreviousPreviousWriteIndex;
    s32 Values[20];
} NightQueue;

typedef struct {
    u8 bytes[8];
} NightPosition;

extern s32 D_801C291C[];
extern VECTOR D_801C3EB8;
extern SpriteRenderDesc D_801C3EC8;
extern SVECTOR D_801DC234[][20];

extern NightQueue D_801DBEF4[];
extern CVECTOR D_800F5B70;
void func_801B0F4C(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 Lifetime;
    /* 0x1E */ s16 unk1E;
} DiseData;
extern u_long D_801B25F4[];
extern s32 D_801DBEE8;
extern s32 D_801DBEEC;
extern s32 D_801DBEF0;
void func_801B2420(void);
extern u16 D_801C3EDC[2];
extern DiseData g_BattleEffectSlots[];
extern s32 D_801C3350;
extern s32 D_801C3964;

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

extern void* D_801DBEE0;
extern char D_801C3EE0[];
extern char D_801CFEE0[];
extern Lv5DeathData* D_801DBEE4;

void func_801B2528(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801DBEE0 = g_dbIndex == 0 ? D_801C3EE0 : D_801CFEE0;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801DBEE4 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B2528(targetMask, callbackArg); }

static s32 func_801B0074(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B0150(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

static void func_801B02CC(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static s16 func_801B03A8(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

NightPrimitive* func_801B048C(NightRenderContext* context, s32* data, s32* primitives) {
    NightPrimitive* record;
    NightUV* uv;
    SVECTOR* vertex;
    s32 x1, y1, z1;
    s32 x2, y2, z2;
    s32 x3, y3, z3;
    u32 swap; // Shared temporary for sorting and the next shade.
    s32 count;
    s32 remainder;
    s32 upper;
    s32 lower;
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 z;
    s32 angle;
    u8 previousShade;

    context->Direction.vx = 0;
    context->Direction.vy = 0;
    context->Direction.vz = -0x1000;
    count = *primitives;
    upper = lower = 0;
    record = (NightPrimitive*)(primitives + 1);
    for (i = 0; i < count; i++, record++) {
        uv = &record->UV;
        vertex = (SVECTOR*)((u8*)data + record->VertexIndex[0]);
        x = vertex->vx;
        y = vertex->vy;
        z = vertex->vz;
        vertex = (SVECTOR*)((u8*)data + record->VertexIndex[1]);
        x1 = vertex->vx;
        y1 = vertex->vy;
        z1 = vertex->vz;
        x += x1;
        y += y1;
        z += z1;
        vertex = (SVECTOR*)((u8*)data + record->VertexIndex[2]);
        x2 = vertex->vx;
        y2 = vertex->vy;
        z2 = vertex->vz;
        x += x2;
        y += y2;
        z += z2;
        vertex = (SVECTOR*)((u8*)data + record->VertexIndex[3]);
        x3 = vertex->vx;
        y3 = vertex->vy;
        z3 = vertex->vz;
        x += x3;
        y += y3;
        z += z3;
        uv->u0 = uv->u1 = uv->u2 = uv->u3 = 0;
        x /= 4;
        y /= 4;
        z /= 4;
        context->Radial.vx = x;
        context->Radial.vy = 0;
        context->Radial.vz = z;
        VectorNormal(&context->Radial, &context->Radial);
        angle = func_801B0074(&context->Direction, &context->Radial, &context->Axis);
        if (context->Axis.vy > 0) {
            angle = 0x1000 - angle;
        }
        if (y < -555) {
            D_801DC734[upper].Angle = angle;
            D_801DC734[upper].Index = i;
            D_801DC734[upper].Side = 1;
            upper++;
        } else {
            D_801DC794[lower].Angle = angle;
            D_801DC794[lower].Index = i;
            D_801DC794[lower].Side = 0;
            lower++;
        }
    }
    angle = count / 2;
    for (i = 0; i < angle - 1; i++) {
        for (j = i + 1; j < angle; j++) {
            if (D_801DC734[i].Angle > D_801DC734[j].Angle) {
                swap = *(u32*)&D_801DC734[i];
                *(u32*)&D_801DC734[i] = *(u32*)&D_801DC734[j];
                *(u32*)&D_801DC734[j] = swap;
            }
            if (D_801DC794[i].Angle > D_801DC794[j].Angle) {
                swap = *(u32*)&D_801DC794[i];
                *(u32*)&D_801DC794[i] = *(u32*)&D_801DC794[j];
                *(u32*)&D_801DC794[j] = swap;
            }
        }
    }
    j = 255;
    record = (NightPrimitive*)(primitives + 1);
    remainder = 256 % angle;
    for (i = 0; i < angle; i++) {
        x = D_801DC734[i].Index;
        y = D_801DC794[i].Index;
        if (i < angle - remainder) {
            swap = j - 256 / angle;
        } else {
            swap = j - 256 / angle - 1;
            if ((s32)swap < 0) {
                swap = 0;
            }
        }
        previousShade = j;
        j = swap;
        record[x].UV.u0 = record[x].UV.u2 = j;
        record[x].UV.u1 = record[x].UV.u3 = previousShade;
        record[x].UV.v0 = record[x].UV.v1 = 0xC0;
        record[x].UV.v2 = record[x].UV.v3 = 0x80;
        record[y].UV.u0 = record[y].UV.u2 = previousShade;
        record[y].UV.u1 = record[y].UV.u3 = j;
        record[y].UV.v0 = record[y].UV.v1 = 0xC0;
        record[y].UV.v2 = record[y].UV.v3 = 0xFF;
    }
    return record;
}

s32 func_801B0948(NightRenderContext* context) {
    s32* data = context->Data + 1;
    s32* primitives = (s32*)((char*)data + context->Data[0]);
    context->Flags = primitives[0] & 0xFFFF0000;
    SetSpadStack(0x1F8003FC);
    func_801B048C(context, data, primitives + 1);
    ResetSpadStack();
    return context->Result;
}

s32* func_801B09B8(NightRenderContext* context, s32* data, s32* primitives, s32 parameter) {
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

s32 func_801B0E58(NightRenderContext* context, s32 parameter) {
    s32* data = context->Data + 1;
    s32* primitives = (s32*)((char*)data + context->Data[0]);
    context->Flags = primitives[0] & 0xFFFF0000;
    SetSpadStack(0x1F8003FC);
    func_801B09B8(context, data, primitives + 3, parameter);
    ResetSpadStack();
    return context->Result;
}

void func_801B0ECC(NightQueue* queue, s32 value) {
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

void func_801B0F4C(void) {
    SVECTOR rotation;
    SVECTOR position;
    MATRIX matrix;
    MATRIX pitch;
    VECTOR scale;
    VECTOR direction;
    VECTOR axis;
    DiseData* effect;
    NightQueue* queue;
    SVECTOR* vertices;
    ModelRenderDesc* desc;
    void* primitives;
    s16 waitCount;
    s32 i;
    s32 index;
    s32 frame;
    u8 brightness;
    u16 angleStep;
    s32 size; // Holds the previous vertex index before the billboard size.

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    queue = &D_801DBEF4[effect->Lifetime];
    vertices = D_801DC234[effect->Lifetime];
    waitCount = effect->unk1E;
    if (waitCount < effect->Pos.pad) {
        if (D_80062D98 == 0) {
            effect->unk1E = waitCount + 1;
        }
    } else {
        rotation.vx = 0;
        rotation.vy = effect->unkC;
        rotation.vz = 0;
        RotMatrix(&rotation, &matrix);
        position.vx = 0;
        position.vy = 0;
        position.vz = -effect->unk10;
        ApplyMatrixSV(&matrix, &position, &position);
        position.vx += effect->Pos.vx;
        position.vy += effect->Pos.vy;
        position.vz += effect->Pos.vz;
        if (D_80062D98 == 0) {
            vertices[queue->WriteIndex] = position;
            func_801B0ECC(queue, (s32)&vertices[queue->WriteIndex]);
        }
        if (effect->AnimationFrame == 0) {
            if (D_80062D98 == 0) {
                effect->AnimationFrame++;
                effect->unkC += effect->unkE;
            }
        } else {
            index = queue->PreviousWriteIndex;
            size = queue->PreviousPreviousWriteIndex;
            direction.vx = vertices[index].vx - vertices[size].vx;
            direction.vy = 0;
            direction.vz = vertices[index].vz - vertices[size].vz;
            VectorNormal(&direction, &direction);
            func_801B0150(func_801B0074(&D_801C3EB8, &direction, &axis), &matrix, &axis);
            axis.vx = vertices[index].vx - vertices[size].vx;
            axis.vy = vertices[index].vy - vertices[size].vy;
            axis.vz = vertices[index].vz - vertices[size].vz;
            VectorNormal(&axis, &axis);
            func_801B0150(func_801B0074(&direction, &axis, &axis), &pitch, &axis);
            MulMatrix2(&pitch, &matrix);
            matrix.t[0] = vertices[index].vx;
            matrix.t[1] = vertices[index].vy;
            matrix.t[2] = vertices[index].vz;
            scale.vx = scale.vy = scale.vz = effect->unk18;
            ScaleMatrix(&matrix, &scale);
            CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            desc = (ModelRenderDesc*)0x1F800000;
            desc->model = D_801C291C;
            desc->flags = 0x88;
            desc->uvOffset = 0;
            desc->color = 0;
            desc->tpage = 0;
            desc->clut = 0;
            frame = effect->AnimationFrame;
            if (frame < 4) {
                desc->color = 0x1000 - (frame << 9);
                brightness = effect->AnimationFrame * 14;
            } else {
                index = frame - 20;
                if (frame >= 20) {
                    desc->color = index << 9;
                    brightness = 0x70 - index * 14;
                } else {
                    desc->color = 0;
                    brightness = 0x70;
                }
            }
            SetFarColor(0, 0, 0);
            primitives = func_800D29D4(desc, g_cDb->unk70, 12, D_801DBEE0);
            size = 0x1C20;
            D_801C3EC8.color.r = D_801C3EC8.color.g = D_801C3EC8.color.b = brightness;
            index = queue->ReadIndex;
            D_801DBEE0 = primitives;
            for (i = 0; i < queue->Count; i++) {
                if (index >= 8) {
                    index = 0;
                }
                D_801C3EC8.frameIndex = i * 2;
                BattleSetBillboardMatrix((SVECTOR*)queue->Values[index], (s16)size, -(size >> 4));
                index++;
                D_801DBEE0 = func_800D4D90(&D_801C3EC8, g_cDb->unk70, 12, D_801DBEE0);
            }
            if (effect->AnimationFrame >= 28) {
                effect->StartFrame = -1;
            }
            if (D_80062D98 == 0) {
                effect->unkC += effect->unkE;
                angleStep = effect->unkE;
                effect->unkE = angleStep + ((s16)angleStep >> 6);
                effect->Pos.vy += effect->unk1A;
                if (effect->AnimationFrame < 12) {
                    effect->unk1A += effect->unk1A >> 4;
                } else {
                    effect->unk1A += effect->unk1A / 12;
                }
                effect->AnimationFrame++;
            }
        }
    }
}

void func_801B14C8(void) {
    SVECTOR rot;
    MATRIX matrix;
    MATRIX tilt;
    VECTOR scale;
    DiseData* slot;
    NightRenderContext* context;
    s16 phaseLength;
    s16 frame;
    s32 blend;
    u16 acceleration;

    rot.vx = 0;
    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vy = slot->unkC;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = slot->Pos.vx;
    matrix.t[1] = slot->Pos.vy;
    matrix.t[2] = slot->Pos.vz;
    rot.vx = slot->unk10;
    rot.vy = 0;
    rot.vz = slot->unk14;
    RotMatrix(&rot, &tilt);
    MulMatrix2(&tilt, &matrix);
    scale.vx = scale.vy = scale.vz = slot->unk18;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    context = (NightRenderContext*)0x1F800000;
    context->Data = &D_801C3964;
    ((NightRenderContext*)0x1F800000)->unk08 = 12;
    ((NightRenderContext*)0x1F800000)->unk04 = (s32)g_cDb->unk70;
    ((NightRenderContext*)0x1F800000)->Result = (s32)D_801DBEE0;
    phaseLength = slot->Lifetime / 3;
    frame = slot->AnimationFrame;
    if (frame < phaseLength) {
        ((NightRenderContext*)0x1F800000)->BaseColor.r = 0x80;
        ((NightRenderContext*)0x1F800000)->BaseColor.g = 8;
        ((NightRenderContext*)0x1F800000)->BaseColor.b = 0x10;
        ((NightRenderContext*)0x1F800000)->FarColor.r = 0x60;
        ((NightRenderContext*)0x1F800000)->FarColor.g = 8;
        ((NightRenderContext*)0x1F800000)->FarColor.b = 0x80;
        blend = (0x1000 / phaseLength) * slot->AnimationFrame;
    } else if (frame < phaseLength * 2) {
        ((NightRenderContext*)0x1F800000)->BaseColor.r = 0x60;
        ((NightRenderContext*)0x1F800000)->BaseColor.g = 8;
        ((NightRenderContext*)0x1F800000)->BaseColor.b = 0x80;
        ((NightRenderContext*)0x1F800000)->FarColor.r = 0x10;
        ((NightRenderContext*)0x1F800000)->FarColor.g = 8;
        ((NightRenderContext*)0x1F800000)->FarColor.b = 0x80;
        blend = (0x1000 / phaseLength) * (slot->AnimationFrame - phaseLength);
    } else if (frame < 9) {
        ((NightRenderContext*)0x1F800000)->BaseColor.r = 0x10;
        ((NightRenderContext*)0x1F800000)->BaseColor.g = 8;
        ((NightRenderContext*)0x1F800000)->BaseColor.b = 0x80;
        ((NightRenderContext*)0x1F800000)->FarColor.r = 0x10;
        ((NightRenderContext*)0x1F800000)->FarColor.g = 8;
        ((NightRenderContext*)0x1F800000)->FarColor.b = 0x80;
        blend = 0;
    } else {
        ((NightRenderContext*)0x1F800000)->BaseColor.r = 0x10;
        ((NightRenderContext*)0x1F800000)->BaseColor.g = 8;
        ((NightRenderContext*)0x1F800000)->BaseColor.b = 0x80;
        ((NightRenderContext*)0x1F800000)->FarColor.r = 0;
        ((NightRenderContext*)0x1F800000)->FarColor.g = 0;
        ((NightRenderContext*)0x1F800000)->FarColor.b = 0;
        blend = (slot->AnimationFrame - 9) << 9;
    }
    D_801DBEE0 = (void*)func_801B0E58(context, blend);
    if (slot->AnimationFrame >= slot->Lifetime) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        slot->unkC += slot->unkE;
        slot->unk18 += slot->unk1A;
        acceleration = slot->unk1A;
        slot->AnimationFrame++;
        slot->unk1A = acceleration + ((s32)(acceleration << 16) >> 20);
    }
}

void func_801B1860(void) {
    DiseData* slot;
    u16* frameIndex;
    s32 scale;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameIndex = D_801C3EDC;
    *frameIndex = slot->AnimationFrame | 0x8000;
    D_801C3EDC[1] = slot->unk1A;
    scale = (u16)slot->unk18 << 16;
    BattleSetBillboardMatrix(&slot->Pos, scale >> 16, -(scale >> 20));
    D_801DBEE0 = func_800D4D90((SpriteRenderDesc*)((u8*)frameIndex - 8), (u32**)g_cDb->unk70, 0xC, D_801DBEE0);
    if (slot->AnimationFrame >= 8) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

void func_801B1940(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    DiseData* slot;
    s32 frame;
    s16 color;
    u16 unkEPrev;

    rot.vx = 0;
    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vy = slot->unkC;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = (s32)slot->Pos.vx;
    matrix.t[1] = (s32)slot->Pos.vy;
    matrix.t[2] = (s32)slot->Pos.vz;
    scale.vx = scale.vz = slot->unk10;
    scale.vy = slot->unk14;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    ((ModelRenderDesc*)0x1F800000)->model = &D_801C3350;
    ((ModelRenderDesc*)0x1F800000)->flags = 0x28;
    ((ModelRenderDesc*)0x1F800000)->uvOffset = 0;
    ((ModelRenderDesc*)0x1F800000)->color = color = 0x80;
    ((ModelRenderDesc*)0x1F800000)->tpage = 0x20;
    ((ModelRenderDesc*)0x1F800000)->clut = 0;
    frame = slot->AnimationFrame;
    if (frame >= 0x18) {
        frame -= 24;
        ((ModelRenderDesc*)0x1F800000)->color = color - frame * 10;
    }
    D_801DBEE0 = func_800D29D4((ModelRenderDesc*)0x1F800000, (u_long**)g_cDb->unk70, 0xC, D_801DBEE0);
    if (slot->AnimationFrame >= 0x24) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        slot->unkC += slot->unkE;
        unkEPrev = slot->unkE;
        slot->unkE = unkEPrev - ((s32)(unkEPrev << 0x10) >> 0x16);
        slot->unk10 = (u16)slot->unk10 + slot->unk12;
        if (slot->AnimationFrame < 0x16) {
            slot->unk14 = (u16)slot->unk14 + slot->unk16;
        }
        if (slot->AnimationFrame == 0) {
            BattleAkaoCommand(0x29, BattlePositionToStereoPan(&slot->Pos), 0x21B);
        }
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

void func_801B1B54(void) {
    DiseData* effect;
    DiseData* spawned;
    s16 radius;
    s16 scale;
    s32 spread;
    s32 diameter;
    s32 particleScale;
    s32 i;
    s16 intensity;
    u32 frame;
    s32 fadeFrame;
    u16* animationFrame;
    NightQueue* queue;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        frame = (u16)effect->AnimationFrame;
        if (frame >= 13 && frame < 21) {
            if ((s16)frame == 13) {
                func_800D5138(1);
            }
            if (effect->AnimationFrame == 15) {
                BattleFixedPointRampReconfigure(2);
            }
        }
        if (effect->AnimationFrame == 21) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B1940)];
            *(NightPosition*)&spawned->Pos = *(NightPosition*)&effect->Pos;
            spawned->Pos.vy = 0;
            spawned->unkC = 0;
            spawned->unkE = 0x120;
            scale = (effect->unk18 << 12) / 655;
            spawned->unk10 = scale;
            spawned->unk14 = 0;
            spawned->unk12 = (scale >> 1) / 22;
            scale = spawned->unk10 / 3;
            spawned->unk16 = scale / 11;
        }
        if ((u16)effect->AnimationFrame >= 36 && (u16)effect->AnimationFrame < 57) {
            radius = effect->unk18 / 3;
            spread = radius * 2;
            particleScale = spread;
            if (particleScale >= 1267) {
                particleScale = 1266;
            }
            particleScale <<= 4;
            i = 0;
            diameter = radius * 4;
            for (; i < 2; i++) {
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B1860)];
                *(NightPosition*)&spawned->Pos = *(NightPosition*)&effect->Pos;
                spawned->Pos.vx += rand() % diameter - spread;
                spawned->Pos.vy += rand() % diameter - spread;
                spawned->Pos.vz += rand() % diameter - spread;
                spawned->unk18 = (particleScale * (rand() % 2304 + 0x600)) >> 12;
                spawned->unk1A = (rand() % 3) << 6;
            }
        }
        frame = (u16)effect->AnimationFrame;
        if (frame >= 50 && frame < 65 && (frame & 1)) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B14C8)];
            *(NightPosition*)&spawned->Pos = *(NightPosition*)&effect->Pos;
            spawned->unkC = rand() % 4096;
            spawned->unkE = rand() % 170 + 128;
            if ((u16)spawned->unkC & 1) {
                spawned->unkE = -spawned->unkE;
            }
            spawned->unk10 = rand() % 1024 - 512;
            spawned->unk14 = ((effect->AnimationFrame * 700) & 0xFFF) + rand() % 500;
            particleScale = (effect->unk18 << 12) / 1350;
            spawned->unk18 = (particleScale * (rand() % 1536 + 0xB00)) >> 12;
            spawned->unk1A = particleScale >> 4;
            spawned->Lifetime = rand() % 9 + 17;
        }
        if (effect->AnimationFrame == 60) {
            i = 0;
            spread = effect->unk18 + (effect->unk18 >> 1);
            for (; i < 4; i++) {
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0F4C)];
                *(NightPosition*)&spawned->Pos = *(NightPosition*)&effect->Pos;
                spawned->Pos.vy = -108;
                spawned->Pos.pad = rand() % 8 + i;
                spawned->unkC = rand() % 4096;
                spawned->unkE = rand() % 120 + 70;
                if ((u16)spawned->unkC & 1) {
                    spawned->unkE = -spawned->unkE;
                }
                spawned->unk10 = spread + rand() % 200;
                spawned->unk18 = 0x1851;
                spawned->unk1A = -(rand() % 50 + 28);
                spawned->Lifetime = i;
                spawned->unk1E = 0;
                queue = &D_801DBEF4[i];
                queue->ReadIndex = queue->Count = 0;
                D_801DBEF4[i].Capacity = 8;
                D_801DBEF4[i].WriteIndex = 0;
                D_801DBEF4[i].PreviousWriteIndex = -1;
            }
        }
        if (effect->AnimationFrame == 50) {
            BattleAkaoCommand(0x28, BattlePositionToStereoPan(&effect->Pos), 0x16A);
        } else if (effect->AnimationFrame == 60) {
            BattleAkaoCommand(0x29, BattlePositionToStereoPan(&effect->Pos), 0x17B);
        } else if (effect->AnimationFrame == 85) {
            BattleAkaoCommand(0x29, BattlePositionToStereoPan(&effect->Pos), 0);
        }
        fadeFrame = effect->AnimationFrame;
        if (fadeFrame < 6) {
            D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
            intensity = effect->AnimationFrame * 341;
        } else {
            intensity = 2048;
            if (fadeFrame >= 77) {
                intensity = 2048 - ((fadeFrame - 77) << 8);
            }
        }
        if (effect->AnimationFrame == 65) {
            func_800D5774(D_801DBEEC);
        }
        if (effect->AnimationFrame >= 85) {
            intensity = 0;
            effect->StartFrame = -1;
        }
        D_800F5B74 = intensity;
        animationFrame = (u16*)&effect->AnimationFrame;
        (*animationFrame)++;
    }
}

void func_801B2420(void) {
    DiseData* effect;
    s32 unk18Value;
    s32 slot;
    DiseData* slots;

    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    slot = BattleEffectRegister(func_801B1B54);
    slots = g_BattleEffectSlots;
    effect = &slots[slot];
    BattleGetPartPosition(D_801DBEEC, g_BattleModels[D_801DBEEC].boneIndices[0], &effect->Pos);
    unk18Value = g_BattleModels[D_801DBEEC].collisionRadius + 0x1B0;
    if (unk18Value >= 0x76D) {
        unk18Value = 0x76C;
    }
    effect->unk18 = unk18Value;
    ((NightRenderContext*)0x1F800000)->Data = &D_801C3350;
    func_801B0948((NightRenderContext*)0x1F800000);
}

void func_801B2528(s32 targetMask, s32 callbackArg) {
    s32 i;
    s32 count;

    D_801DBEE4 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B25F4, 0, 0, 0);
    D_801DBEE8 = targetMask;
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801DBEEC = i;
            }
        }
    }
    D_801DBEF0 = callbackArg;
    BattleEffectRegister(func_801B2420);
}
