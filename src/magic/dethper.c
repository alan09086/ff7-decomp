//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include <psxsdk/inline_c.h>
#include <psxsdk/spadstack.h>
#include "magic.h"
#include "../battle/battle.h"

extern SVECTOR g_BattleCameraPos;
extern VECTOR D_801B70AC;
extern char D_801B60C8[];
extern VECTOR D_801B70BC;
extern VECTOR D_801B70CC;
extern s32 D_801B6004;
extern s32 D_801B62CC;

typedef struct {
    /* 0x00 */ s32* Data;
    /* 0x04 */ void* Vertices;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 Result;
    /* 0x10 */ s32 Flags;
    /* 0x14 */ s32 Clip;
    /* 0x18 */ s32 pad18;
    /* 0x1C */ s32 Depth;
    /* 0x20 */ s32 pad20;
    /* 0x24 */ s32 NormalCount;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 Page;
    /* 0x30 */ char pad30[0x50];
    /* 0x80 */ VECTOR Edge1;
    /* 0x90 */ VECTOR Edge2;
    /* 0xA0 */ VECTOR Normal;
    /* 0xB0 */ char padB0[8];
    /* 0xB8 */ SVECTOR VerticesCopy[4];
} DethperRenderContext;

typedef struct {
    /* 0x00 */ SVECTOR Pos;
    /* 0x08 */ SVECTOR Rot;
    /* 0x10 */ SVECTOR Normal;
} DethperNormalEntry; // size:0x18

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ char pad1E[2];
} Lv5DeathData; // size:0x20

// 8 bytes with alignment 1: a copy of one compiles to lwl/lwr pairs
typedef struct {
    u8 bytes[8];
} Block;

extern Lv5DeathData g_BattleEffectSlots[];
extern s16 D_801B70DC[];
void func_801B173C(void);
extern DethperNormalEntry D_801CF0F0[2][24];
extern void* D_801CF0E4;
extern char D_801B70E4[];
extern char D_801C30E4[];
extern s32* D_801CF0E8;

u16* func_801B0670(DethperRenderContext* context, u8* model, u16* data);

s32* func_801B08D0(DethperRenderContext* context, s32* data, s32* vertices, s32 parameter);
s32* func_801B0CD4(DethperRenderContext* context, s32* data, s32* vertices, s32 parameter);

void func_801B1D58(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801CF0E4 = g_dbIndex == 0 ? D_801B70E4 : D_801C30E4;
    if (g_BattleEffectCount < 2) {
        *D_801CF0E8 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B1D58(targetMask, callbackArg); }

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

static u16* func_801B048C(DethperRenderContext* context, u8* model, u16* data) {
    u16* indices;
    s32 count;
    s32 i;
    s32 page;
    s32 normalCount;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;

    indices = data + 2;
    normalCount = context->NormalCount;
    count = data[0];
    page = context->Page;
    for (i = 0; i < count; i++) {
        first = (SVECTOR*)(model + indices[1]);
        second = (SVECTOR*)(model + indices[2]);
        third = (SVECTOR*)(model + indices[0]);
        context->Edge1.vx = first->vx - second->vx;
        context->Edge1.vy = first->vy - second->vy;
        context->Edge1.vz = first->vz - second->vz;
        context->Edge2.vx = third->vx - first->vx;
        context->Edge2.vy = third->vy - first->vy;
        context->Edge2.vz = third->vz - first->vz;
        D_801CF0F0[page][normalCount].Rot.vx = D_801CF0F0[page][normalCount].Rot.vy =
            D_801CF0F0[page][normalCount].Rot.vz = 0;
        OuterProduct12(&context->Edge1, &context->Edge2, &context->Normal);
        VectorNormal(&context->Normal, &context->Normal);
        D_801CF0F0[page][normalCount].Normal.vx = ((u32)context->Normal.vx * 3) >> 5;
        D_801CF0F0[page][normalCount].Normal.vy = ((u32)context->Normal.vy * 3) >> 5;
        D_801CF0F0[page][normalCount++].Normal.vz = ((u32)context->Normal.vz * 3) >> 5;
        indices += 8;
    }
    context->NormalCount = normalCount;
    return indices;
}

u16* func_801B0670(DethperRenderContext* context, u8* model, u16* data) {
    u16* indices;
    s32 count;
    s32 i;
    s32 page;
    s32 normalCount;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;

    indices = data + 2;
    normalCount = context->NormalCount;
    count = data[0];
    page = context->Page;
    for (i = 0; i < count; i++) {
        first = (SVECTOR*)(model + indices[1]);
        second = (SVECTOR*)(model + indices[2]);
        third = (SVECTOR*)(model + indices[0]);
        context->Edge1.vx = first->vx - second->vx;
        context->Edge1.vy = first->vy - second->vy;
        context->Edge1.vz = first->vz - second->vz;
        context->Edge2.vx = third->vx - first->vx;
        context->Edge2.vy = third->vy - first->vy;
        context->Edge2.vz = third->vz - first->vz;
        D_801CF0F0[page][normalCount].Rot.vx = D_801CF0F0[page][normalCount].Rot.vy =
            D_801CF0F0[page][normalCount].Rot.vz = 0;
        OuterProduct12(&context->Edge1, &context->Edge2, &context->Normal);
        VectorNormal(&context->Normal, &context->Normal);
        D_801CF0F0[page][normalCount].Normal.vx = ((u32)context->Normal.vx * 3) >> 5;
        D_801CF0F0[page][normalCount].Normal.vy = ((u32)context->Normal.vy * 3) >> 5;
        D_801CF0F0[page][normalCount++].Normal.vz = ((u32)context->Normal.vz * 3) >> 5;
        indices += 10;
    }
    context->NormalCount = normalCount;
    return indices;
}

void func_801B0854(DethperRenderContext* context) {
    s32* data = context->Data + 1;
    u16* primitives = (u16*)((char*)data + context->Data[0]);
    context->NormalCount = 0;
    SetSpadStack(0x1F8003FC);
    primitives = func_801B048C(context, (u8*)data, primitives);
    func_801B0670(context, (u8*)data, primitives);
    ResetSpadStack();
}

typedef struct {
    u16 vertices[4];
    u32 uv0;
    u16 uv1;
    u16 uv2;
} DethperTexturedTriangle;

s32* func_801B08D0(DethperRenderContext* context, s32* data, s32* vertices, s32 parameter) {
    DethperTexturedTriangle* triangle;
    POLY_FT3* poly;
    s32 processed;
    s32 count;
    s32 shift;
    s32 i;
    s32 page;
    s32 x;
    s32 y;
    s32 z;
    s32 color;

    processed = context->NormalCount;
    shift = 14 - context->unk08;
    count = *(u16*)vertices;
    page = context->Page;
    if (parameter >= 4) {
        color = (parameter - 4) * 0xA0A0A;
        if (color > 0x808080) {
            color = 0x808080;
        }
        color = (0x808080 - color) | 0x26000000;
    } else {
        color = 0x26808080;
    }
    triangle = (DethperTexturedTriangle*)(vertices + 1);
    poly = (POLY_FT3*)context->Result;
    for (i = 0; i < count; triangle++) {
        *(Block*)&context->VerticesCopy[0] = *(Block*)((u8*)data + triangle->vertices[0]);
        *(Block*)&context->VerticesCopy[1] = *(Block*)((u8*)data + triangle->vertices[1]);
        *(Block*)&context->VerticesCopy[2] = *(Block*)((u8*)data + triangle->vertices[2]);
        x = D_801CF0F0[page][processed].Rot.vx;
        y = D_801CF0F0[page][processed].Rot.vy;
        z = D_801CF0F0[page][processed].Rot.vz;
        if (D_80062D98 == 0) {
            D_801CF0F0[page][processed].Rot.vx += (u16)D_801CF0F0[page][processed].Normal.vx;
            D_801CF0F0[page][processed].Rot.vy += (u16)D_801CF0F0[page][processed].Normal.vy;
            D_801CF0F0[page][processed].Rot.vz += (u16)D_801CF0F0[page][processed].Normal.vz;
        }
        context->VerticesCopy[0].vx += x;
        context->VerticesCopy[0].vy += y;
        context->VerticesCopy[0].vz += z;
        context->VerticesCopy[1].vx += x;
        context->VerticesCopy[1].vy += y;
        context->VerticesCopy[1].vz += z;
        context->VerticesCopy[2].vx += x;
        context->VerticesCopy[2].vy += y;
        context->VerticesCopy[2].vz += z;
        gte_ldv3(&context->VerticesCopy[0], &context->VerticesCopy[1], &context->VerticesCopy[2]);
        gte_rtpt();
        setPolyFT3(poly);
        *(u32*)&poly->r0 = color;
        *(u32*)&poly->u1 = triangle->uv1 | context->Flags;
        *(u32*)&poly->u0 = triangle->uv0;
        gte_nclip();
        *(u16*)&poly->u2 = triangle->uv2;
        gte_stopz(&context->Clip);
        gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
        gte_avsz3();
        gte_stotz(&context->Depth);
        addPrim(OT_ENTRY((u32*)context->Vertices, context->Depth >> shift), poly);
        poly++;
        i++;
        processed++;
    }
    context->NormalCount = processed;
    context->Result = (s32)poly;
    return (s32*)triangle;
}

typedef struct {
    u16 vertices[4];
    u32 uv0;
    u16 uv1;
    u16 uv2;
    u16 uv3;
    u16 pad;
} DethperTexturedQuad;

s32* func_801B0CD4(DethperRenderContext* context, s32* data, s32* vertices, s32 parameter) {
    DethperTexturedQuad* quad;
    POLY_FT4* poly;
    s32 processed;
    s32 count;
    s32 shift;
    s32 i;
    s32 page;
    s32 x;
    s32 y;
    s32 z;
    s32 color;

    processed = context->NormalCount;
    shift = 14 - context->unk08;
    count = *(u16*)vertices;
    page = context->Page;
    if (parameter >= 4) {
        color = (parameter - 4) * 0xA0A0A;
        if (color > 0x808080) {
            color = 0x808080;
        }
        color = (0x808080 - color) | 0x2E000000;
    } else {
        color = 0x2E808080;
    }
    quad = (DethperTexturedQuad*)(vertices + 1);
    poly = (POLY_FT4*)context->Result;
    for (i = 0; i < count; quad++) {
        *(Block*)&context->VerticesCopy[0] = *(Block*)((u8*)data + quad->vertices[0]);
        *(Block*)&context->VerticesCopy[1] = *(Block*)((u8*)data + quad->vertices[1]);
        *(Block*)&context->VerticesCopy[2] = *(Block*)((u8*)data + quad->vertices[2]);
        *(Block*)&context->VerticesCopy[3] = *(Block*)((u8*)data + quad->vertices[3]);
        x = D_801CF0F0[page][processed].Rot.vx;
        y = D_801CF0F0[page][processed].Rot.vy;
        z = D_801CF0F0[page][processed].Rot.vz;
        if (D_80062D98 == 0) {
            D_801CF0F0[page][processed].Rot.vx += (u16)D_801CF0F0[page][processed].Normal.vx;
            D_801CF0F0[page][processed].Rot.vy += (u16)D_801CF0F0[page][processed].Normal.vy;
            D_801CF0F0[page][processed].Rot.vz += (u16)D_801CF0F0[page][processed].Normal.vz;
        }
        context->VerticesCopy[0].vx += x;
        context->VerticesCopy[0].vy += y;
        context->VerticesCopy[0].vz += z;
        context->VerticesCopy[1].vx += x;
        context->VerticesCopy[1].vy += y;
        context->VerticesCopy[1].vz += z;
        context->VerticesCopy[2].vx += x;
        context->VerticesCopy[2].vy += y;
        context->VerticesCopy[2].vz += z;
        context->VerticesCopy[3].vx += x;
        context->VerticesCopy[3].vy += y;
        context->VerticesCopy[3].vz += z;
        gte_ldv3(&context->VerticesCopy[0], &context->VerticesCopy[1], &context->VerticesCopy[2]);
        gte_rtpt();
        setPolyFT4(poly);
        *(u32*)&poly->r0 = color;
        *(u32*)&poly->u1 = quad->uv1 | context->Flags;
        *(u32*)&poly->u0 = quad->uv0;
        gte_nclip();
        *(u16*)&poly->u2 = quad->uv2;
        *(u16*)&poly->u3 = quad->uv3;
        gte_stopz(&context->Clip);
        gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
        gte_ldv0(&context->VerticesCopy[3]);
        gte_rtps();
        gte_stsxy(&poly->x3);
        gte_avsz4();
        gte_stotz(&context->Depth);
        addPrim(OT_ENTRY((u32*)context->Vertices, context->Depth >> shift), poly);
        poly++;
        i++;
        processed++;
    }
    context->NormalCount = processed;
    context->Result = (s32)poly;
    return (s32*)quad;
}

s32 func_801B115C(DethperRenderContext* context, s32 parameter) {
    s32* data = context->Data + 1;
    s32* vertices = (s32*)((char*)data + context->Data[0]);
    context->Flags = vertices[0] & 0xFFFF0000;
    context->NormalCount = 0;
    SetSpadStack(0x1F8003FC);
    vertices = func_801B08D0(context, data, vertices, parameter);
    func_801B0CD4(context, data, vertices, parameter);
    ResetSpadStack();
    return context->Result;
}

void func_801B11FC(void) {
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX facing;
    VECTOR scale;
    VECTOR toCamera;
    VECTOR normal;
    VECTOR axis;
    Lv5DeathData* effect;
    ModelRenderDesc* desc;
    DethperRenderContext* context;
    s32 frame;
    s32 colorFade;
    u16 angle;
    u16 nextFrame;

    rotation.vx = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vy = effect->Scale;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -(s16)effect->unk10;
    toCamera.vx = g_BattleCameraPos.vx - effect->Pos.vx;
    toCamera.vy = 0;
    toCamera.vz = g_BattleCameraPos.vz - effect->Pos.vz;
    VectorNormal(&toCamera, &normal);
    func_801B0150(func_801B0074(&D_801B70AC, &normal, &axis), &facing, &axis);
    MulMatrix0(&facing, &matrix, &matrix);
    ApplyMatrix(&facing, &offset, (VECTOR*)matrix.t);
    matrix.t[0] += effect->Pos.vx;
    matrix.t[1] += effect->Pos.vy;
    matrix.t[2] += effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->unk14;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    if (effect->AnimationFrame < 0x21) {
        desc = (ModelRenderDesc*)0x1F800000;
        desc->model = (void*)D_801B60C8;
        desc->flags = 8;
        desc->uvOffset = 0;
        desc->color = 0x80;
        desc->tpage = 0x20;
        desc->clut = 0;
        frame = effect->AnimationFrame;
        if (frame < 8) {
            colorFade = 8 - frame;
            desc->color -= colorFade * 0x10;
        }
        D_801CF0E4 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801CF0E4);
    } else {
        context = (DethperRenderContext*)0x1F800000;
        context->Data = (s32*)D_801B60C8;
        context->unk08 = 0xC;
        context->Vertices = g_cDb->unk70;
        context->Result = (s32)D_801CF0E4;
        context->Page = effect->unk1C;
        D_801CF0E4 = (void*)func_801B115C(context, effect->AnimationFrame - 0x21);
    }
    if (effect->AnimationFrame >= 0x35) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0x2C) {
            func_800D5774(effect->unk1A);
        }
        if (effect->AnimationFrame == 0x1F) {
            func_800D5138(1);
        }
        if (effect->AnimationFrame == 0x20) {
            BattleFixedPointRampReconfigure(4);
        }
        angle = effect->Scale;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->Scale = angle + (u16)effect->u.TargetIndex;
        effect->AnimationFrame = nextFrame;
    }
}

void func_801B151C(void) {
    s32 unused[2]; // 8 bytes of frame that the function never uses
    SVECTOR pos;
    MATRIX matrix;
    s32 unused2[4]; // 16 bytes of frame that the function never uses
    VECTOR toCamera;
    VECTOR normal;
    VECTOR lookAt;
    Lv5DeathData* effect;
    ModelRenderDesc* desc;
    s32 frame;

    pos.vx = 0;
    pos.vy = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    pos.vz = -(s16)effect->unk10;
    toCamera.vx = g_BattleCameraPos.vx - effect->Pos.vx;
    toCamera.vy = 0;
    toCamera.vz = g_BattleCameraPos.vz - effect->Pos.vz;
    VectorNormal(&toCamera, &normal);
    func_801B0150(func_801B0074(&D_801B70BC, &normal, &lookAt), &matrix, &lookAt);
    ApplyMatrixSV(&matrix, &pos, &pos);
    pos.vx += (u16)effect->Pos.vx;
    pos.vy += (u16)effect->Pos.vy;
    pos.vz = (u16)pos.vz + (u16)effect->Pos.vz;
    BattleSetBillboardMatrix(&pos, (s32)effect->unk14, 0);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801B62CC;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    frame = effect->AnimationFrame;
    if (frame < 8) {
        desc->color = (8 - frame) << 9;
    } else if (frame >= 0x2B) {
        desc->color = (frame - 0x2B) << 9;
    }
    if (desc->color >= 0x1001) {
        desc->color = 0x1000;
    }
    SetFarColor(0, 0, 0);
    D_801CF0E4 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801CF0E4);
    if (effect->AnimationFrame >= 0x33) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B173C(void) {
    SVECTOR rot;
    SVECTOR offset;
    MATRIX worldMatrix;
    MATRIX axisMatrix;
    VECTOR scale;
    VECTOR toCamera;
    VECTOR viewDir;
    VECTOR axis;
    Lv5DeathData* effect;
    ModelRenderDesc* desc;
    s16 frame;
    s32 colorFade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = effect->Scale;
    RotMatrix(&rot, &worldMatrix);
    offset.vx = 0;
    offset.vy = -effect->unk12;
    offset.vz = -effect->unk10;
    ApplyMatrixSV(&worldMatrix, &offset, &offset);
    toCamera.vx = g_BattleCameraPos.vx - effect->Pos.vx;
    toCamera.vy = 0;
    toCamera.vz = g_BattleCameraPos.vz - effect->Pos.vz;
    VectorNormal(&toCamera, &viewDir);
    func_801B0150(func_801B0074(&D_801B70CC, &viewDir, &axis), &axisMatrix, &axis);
    MulMatrix0(&axisMatrix, &worldMatrix, &worldMatrix);
    ApplyMatrix(&axisMatrix, &offset, (VECTOR*)&worldMatrix.t[0]);
    worldMatrix.t[0] += effect->Pos.vx;
    worldMatrix.t[1] += effect->Pos.vy;
    worldMatrix.t[2] += effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->unk14;
    ScaleMatrix(&worldMatrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &worldMatrix, &worldMatrix);
    SetRotMatrix(&worldMatrix);
    SetTransMatrix(&worldMatrix);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801B6004;
    desc->flags = 8;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    frame = effect->AnimationFrame;
    if (frame < 8) {
        colorFade = 8 - frame;
        desc->color -= colorFade * 0x10;
    } else if (frame >= effect->unk18 - 8) {
        colorFade = frame + 8;
        colorFade -= effect->unk18;
        desc->color -= colorFade * 0x10;
    }
    D_801CF0E4 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801CF0E4);
    if (effect->AnimationFrame >= effect->unk18) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= (effect->unk18 - 0x11)) {
            effect->Scale += (u16)effect->u.TargetIndex;
            effect->unk12 += (u16)effect->unk16;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1A00(void) {
    Lv5DeathData* effect;
    Lv5DeathData* spawn;
    s16 level;
    s32 unk12Shifted;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        level = effect->unk1A;
        if (effect->AnimationFrame == D_801B70DC[level]) {
            if (effect->unk1A < 4) {
                spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B173C)];
                *(Block*)&spawn->Pos = *(Block*)&effect->Pos;
                spawn->Scale = (u16)effect->unk1A << 0xA;
                spawn->u.TargetIndex = 0x80;
                spawn->unk10 = effect->unk10;
                unk12Shifted = effect->unk12 << 0x10;
                spawn->unk12 = (unk12Shifted >> 0x11) + (unk12Shifted >> 0x12);
                spawn->unk14 = effect->unk14;
                spawn->unk16 = (s16)((s32)(effect->unk12 << 0x10) >> 0x13);
                spawn->unk18 = 0x32 - D_801B70DC[effect->unk1A];
                spawn->unk1A = (u16)effect->unk1A;
                effect->unk1A = (u16)effect->unk1A + 1;
            }
        }
        if (effect->unk1A >= 4) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B11FC();
void func_801B151C();
void func_801B1A00();
extern s32 D_801CF0EC;

void func_801B1B80(s32 targetMask, s32 callbackArg) {
    Lv5DeathData* effect;
    Lv5DeathData* slot;
    SVECTOR* pos;
    DethperRenderContext* context;
    s32 value;
    u16 unk10;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B11FC)];
    pos = &effect->Pos;
    BattleGetPartPosition(targetMask, g_BattleModels[targetMask].boneIndices[0], pos);
    value = g_BattleModels[targetMask].collisionRadius + 0xE0;
    if (value >= 0x4F3) {
        value = 0x4F2;
    }
    effect->unk10 = (u16)value;
    effect->u.TargetIndex = 0x30;
    effect->Scale = 0;
    effect->unk14 = 0x400;
    effect->unk1A = (s16)targetMask;
    effect->unk1C = D_801CF0EC;
    D_801CF0EC += 1;

    slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B151C)];
    *(Block*)&slot->Pos = *(Block*)&effect->Pos;
    unk10 = effect->unk10;
    slot->unk14 = 0xBDA;
    slot->unk10 = unk10;

    slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B1A00)];
    *(Block*)&slot->Pos = *(Block*)&effect->Pos;
    unk10 = effect->unk10;
    slot->unk12 = 0x1F4;
    slot->unk14 = 0x435;
    slot->unk1A = 0;
    slot->unk10 = unk10;

    context = (DethperRenderContext*)0x1F800000;
    context->Data = (s32*)D_801B60C8;
    context->Page = effect->unk1C;
    func_801B0854(context);
    BattleAkaoCommand(0x20, BattlePositionToStereoPan(pos), 0x86);
}

void func_801B1B80(s32 targetMask, s32 callbackArg);
extern u_long D_801B1DE4[];
extern s32 D_801CF0EC;

void func_801B1D58(s32 targetMask, s32 callbackArg) {
    D_801CF0E8 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B1DE4, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 6, func_801B1B80);
    D_801CF0EC = 0;
}
