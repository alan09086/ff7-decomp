//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include <psxsdk/spadstack.h>
#include "../battle/battle.h"
#include <psxsdk/inline_c.h>

typedef struct {
    /* 0x00 */ s32* Data;
    /* 0x04 */ void* Vertices;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 Result;
    /* 0x10 */ s32 Flags;
    /* 0x14 */ s32 Facing;
    /* 0x18 */ s32 pad18;
    /* 0x1C */ s32 Depth;
    /* 0x20 */ s32 pad20;
    /* 0x24 */ s32 NormalCount;
    /* 0x28 */ MATRIX Camera;
    /* 0x48 */ MATRIX Transform;
    /* 0x68 */ char pad68[0x10];
    /* 0x78 */ VECTOR TranslatedOffset;
    /* 0x88 */ SVECTOR Offset;
    /* 0x90 */ SVECTOR Points[4];
    /* 0xB0 */ SVECTOR Origin;
} DethperRenderContext;

typedef struct {
    SVECTOR Origin;
    SVECTOR Rotation;
    s16 SpinX;
    s16 Velocity;
    s16 SpinZ;
    s16 Acceleration;
} QueirFragmentData;

typedef struct {
    u16 Vertices[4];
    u32 UV0;
    u16 TexturePage;
    u16 UV2;
    u16 UV3;
    u16 pad12;
} QueirQuad;

extern QueirFragmentData D_801DC4AC[];
MATRIX* func_801B0ECC(SVECTOR* angles, MATRIX* matrix);
void func_801B237C(void);
void func_801B1F00(void);

s32* func_801B0668(DethperRenderContext* context, s32* data, s32* vertices, s32 parameter);
static u8* func_801B104C(DethperRenderContext* context, u8* data, u8* vertices, s32 parameter);

typedef struct {
    /* 0x00 */ u8* Model;
    /* 0x04 */ char pad04[8];
    /* 0x0C */ void* PrimitiveBuffer;
    /* 0x10 */ u32 Flags;
    /* 0x14 */ char pad14[0x10];
    /* 0x24 */ s32 PrimitiveCount;
} QueirRenderContext;

typedef struct {
    u16 vertex[3];
    u16 pad06;
    u32 UV0;
    u16 TexturePage;
    u16 UV2;
} QueirTriangle;

typedef struct {
    u16 vertex[4];
    char pad08[12];
} QueirFace;

u8* func_801B0094(QueirRenderContext* context, u8* model, u8* data);
u8* func_801B033C(QueirRenderContext* context, u8* model, u8* data);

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
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ char pad1C[4];
} Lv5DeathData; // size:0x20

extern void* D_801DC4A0;
extern char D_801C44A0[];
extern char D_801D04A0[];
extern Lv5DeathData* D_801DC4A4;
extern u_long D_801B2E48[];
extern Lv5DeathData g_BattleEffectSlots[];
extern s32 D_801DC4A8;
extern s16 D_801C3C6C[];
extern s16 D_801C346C[];
extern s16 D_801C246C[];
extern s16 D_801C2C6C[];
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
extern u8 D_801C4474[8];
extern MATRIX D_801C4480;

void func_801B19EC(void);
void func_801B237C(void);
void func_801B2C08(void);
void func_801B2A04(void);
void func_801B2590(void);
extern u8 D_801C3210[];
void func_801B2DCC(s32 targetMask);

static void func_801B0020(void) {
    D_801DC4A0 = g_dbIndex == 0 ? D_801C44A0 : D_801D04A0;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801DC4A4 = -1;
    }
}

static void func_801B0074(s32 targetMask) { func_801B2DCC(targetMask); }

u8* func_801B0094(QueirRenderContext* context, u8* model, u8* data) {
    s32 count;
    s32 divisor;
    s32 shardIndex;
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    s32 random;
    SVECTOR* vertex;
    QueirTriangle* face;

    count = *(u16*)data;
    face = (QueirTriangle*)(data + 4);
    shardIndex = context->PrimitiveCount;
    divisor = 150416;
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
        D_801DC4AC[shardIndex].Origin.vy = y;
        y = (x * x + z * z) / divisor;
        D_801DC4AC[shardIndex].Origin.vx = x;
        D_801DC4AC[shardIndex].Origin.vz = z;
        D_801DC4AC[shardIndex].Origin.pad = y;
        D_801DC4AC[shardIndex].Rotation.vx = D_801DC4AC[shardIndex].Rotation.vy = D_801DC4AC[shardIndex].Rotation.vz =
            D_801DC4AC[shardIndex].Rotation.pad = 0;
        random = rand();
        if (random & 0x800) {
            D_801DC4AC[shardIndex].SpinX = (random & 7) << 4;
        } else {
            D_801DC4AC[shardIndex].SpinX = -((random & 7) << 4);
        }
        D_801DC4AC[shardIndex].Velocity = 0;
        if (random & 0x204080) {
            D_801DC4AC[shardIndex].SpinZ = (random << 1) & 0x70;
        } else {
            D_801DC4AC[shardIndex].SpinZ = -((random << 1) & 0x70);
        }
        D_801DC4AC[shardIndex].Acceleration = (0x1C - y) * ((random & 1) + 3);
        shardIndex++;
        face++;
    }
    context->PrimitiveCount = shardIndex;
    return (u8*)face;
}

u8* func_801B033C(QueirRenderContext* context, u8* model, u8* data) {
    s32 count;
    s32 divisor;
    s32 shardIndex;
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    s32 random;
    SVECTOR* vertex;
    QueirFace* face;

    count = *(u16*)data;
    face = (QueirFace*)(data + 4);
    shardIndex = context->PrimitiveCount;
    divisor = 150416;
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
        D_801DC4AC[shardIndex].Origin.vy = y;
        y = (x * x + z * z) / divisor;
        D_801DC4AC[shardIndex].Origin.vx = x;
        D_801DC4AC[shardIndex].Origin.vz = z;
        D_801DC4AC[shardIndex].Origin.pad = y;
        D_801DC4AC[shardIndex].Rotation.vx = D_801DC4AC[shardIndex].Rotation.vy = D_801DC4AC[shardIndex].Rotation.vz =
            D_801DC4AC[shardIndex].Rotation.pad = 0;
        random = rand();
        if (random & 0x800) {
            D_801DC4AC[shardIndex].SpinX = (random & 7) << 4;
        } else {
            D_801DC4AC[shardIndex].SpinX = -((random & 7) << 4);
        }
        D_801DC4AC[shardIndex].Velocity = 0;
        if (random & 0x204080) {
            D_801DC4AC[shardIndex].SpinZ = (random << 1) & 0x70;
        } else {
            D_801DC4AC[shardIndex].SpinZ = -((random << 1) & 0x70);
        }
        D_801DC4AC[shardIndex].Acceleration = (0x1C - y) * ((random & 1) + 3);
        shardIndex++;
        face++;
    }
    context->PrimitiveCount = shardIndex;
    return (u8*)face;
}

static u8* func_801B05EC(QueirRenderContext* context) {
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
    data = func_801B0094(context, model, data);
    result = func_801B033C(context, model, data);
    ResetSpadStack();
    return result;
}

s32* func_801B0668(DethperRenderContext* context, s32* data, s32* vertices, s32 parameter) {
    s32 count;
    s32 shift;
    s32 color;
    s32 i;
    s32 fade;
    QueirTriangle* triangle;
    s32 fragmentIndex;
    POLY_FT3* primitive;

    fade = 0;
    color = 0x24808080;
    triangle = (QueirTriangle*)((u8*)vertices + 4);
    fragmentIndex = context->NormalCount;
    primitive = (POLY_FT3*)context->Result;
    count = *(u16*)vertices;
    shift = 14 - context->unk08;
    for (i = 0; i < count; i++, fragmentIndex++, triangle++) {
        if (D_801DC4AC[fragmentIndex].Rotation.pad >= 7) {
            fade = (D_801DC4AC[fragmentIndex].Rotation.pad - 7) * 0x60606;
            if (fade > 0x808080) {
                continue;
            }
        }
        context->Origin = D_801DC4AC[fragmentIndex].Origin;
        context->Points[0] = *(SVECTOR*)((u8*)data + triangle->vertex[0]);
        context->Points[0].vx -= context->Origin.vx;
        context->Points[0].vy -= context->Origin.vy;
        context->Points[0].vz -= context->Origin.vz;
        context->Points[1] = *(SVECTOR*)((u8*)data + triangle->vertex[1]);
        context->Points[1].vx -= context->Origin.vx;
        context->Points[1].vy -= context->Origin.vy;
        context->Points[1].vz -= context->Origin.vz;
        context->Points[2] = *(SVECTOR*)((u8*)data + triangle->vertex[2]);
        context->Points[2].vx -= context->Origin.vx;
        context->Points[2].vy -= context->Origin.vy;
        context->Points[2].vz -= context->Origin.vz;
        context->Transform.t[0] = context->Origin.vx;
        context->Transform.t[2] = context->Origin.vz;
        if (D_801DC4AC[fragmentIndex].Origin.pad < parameter) {
            context->Transform.t[1] = context->Origin.vy + D_801DC4AC[fragmentIndex].Velocity;
            if (D_80062D98 == 0) {
                D_801DC4AC[fragmentIndex].Rotation.vx += D_801DC4AC[fragmentIndex].SpinX;
                D_801DC4AC[fragmentIndex].Rotation.vz += D_801DC4AC[fragmentIndex].SpinZ;
                D_801DC4AC[fragmentIndex].Velocity -= D_801DC4AC[fragmentIndex].Acceleration;
                D_801DC4AC[fragmentIndex].Rotation.pad++;
            }
        } else {
            context->Transform.t[1] = context->Origin.vy;
        }
        func_801B0ECC(&D_801DC4AC[fragmentIndex].Rotation, &context->Transform);
        gte_SetRotMatrix(&context->Camera);
        gte_ldclmv(&context->Transform.m[0][0]);
        gte_rtir();
        gte_stclmv(&context->Transform.m[0][0]);
        gte_ldclmv(&context->Transform.m[0][1]);
        gte_rtir();
        gte_stclmv(&context->Transform.m[0][1]);
        gte_ldclmv(&context->Transform.m[0][2]);
        gte_rtir();
        gte_stclmv(&context->Transform.m[0][2]);
        gte_SetTransMatrix(&context->Camera);
        gte_ldlv0(context->Transform.t);
        gte_rtv0tr();
        gte_stlvl(context->Transform.t);
        gte_SetRotMatrix(&context->Camera);
        gte_ldv0(&context->Offset);
        gte_rtv0();
        gte_stlvnl(&context->TranslatedOffset);
        context->Transform.t[0] += context->TranslatedOffset.vx;
        context->Transform.t[1] += context->TranslatedOffset.vy;
        context->Transform.t[2] += context->TranslatedOffset.vz;
        gte_SetRotMatrix(&context->Transform);
        gte_SetTransMatrix(&context->Transform);
        gte_ldv3(&context->Points[0], &context->Points[1], &context->Points[2]);
        gte_rtpt();
        setPolyFT3(primitive);
        if (D_801DC4AC[fragmentIndex].Rotation.pad < 7) {
            *(u32*)&primitive->r0 = color;
        } else {
            *(u32*)&primitive->r0 = (color - fade) | 0x26000000;
        }
        *(u32*)&primitive->u1 = triangle->TexturePage | context->Flags;
        *(u32*)&primitive->u0 = triangle->UV0;
        gte_nclip();
        *(u16*)&primitive->u2 = triangle->UV2;
        gte_stopz(&context->Facing);
        if (context->Facing > 0) {
            gte_stsxy3(&primitive->x0, &primitive->x1, &primitive->x2);
            gte_avsz3();
            gte_stotz(&context->Depth);
            addPrim(OT_ENTRY((u32*)context->Vertices, context->Depth >> shift), primitive);
            primitive++;
        }
    }
    context->NormalCount = fragmentIndex;
    context->Result = (s32)primitive;
    return (s32*)triangle;
}

s32 func_801B0D8C(s32 angle) {
    s32 value;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            value = D_801C3C6C[angle];
        } else {
            value = D_801C3C6C[0x800 - angle];
        }
    } else {
        if (angle < 0xC00) {
            value = -D_801C2C6C[angle];
        } else {
            value = -D_801C3C6C[0x1000 - angle];
        }
    }
    return value;
}

s32 func_801B0E30(s32 angle) {
    s32 value;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            value = D_801C3C6C[0x400 - angle];
        } else {
            value = -D_801C346C[angle];
        }
    } else {
        if (angle < 0xC00) {
            value = -D_801C3C6C[0xC00 - angle];
        } else {
            value = D_801C246C[angle];
        }
    }
    return value;
}

MATRIX* func_801B0ECC(SVECTOR* angles, MATRIX* matrix) {
    s32 cosX, cosY, cosZ;
    s32 sinX, sinY, sinZ;

    cosX = func_801B0E30(angles->vx);
    cosY = func_801B0E30(angles->vy);
    cosZ = func_801B0E30(angles->vz);
    sinX = func_801B0D8C(angles->vx);
    sinY = func_801B0D8C(angles->vy);
    sinZ = func_801B0D8C(angles->vz);
    matrix->m[0][2] = sinY;
    matrix->m[0][0] = (cosZ * cosY) >> 12;
    matrix->m[1][0] = ((sinZ * cosX) >> 12) - ((((cosZ * -sinY) >> 12) * sinX) >> 12);
    matrix->m[2][0] = ((sinZ * sinX) >> 12) + ((((cosZ * -sinY) >> 12) * cosX) >> 12);
    matrix->m[0][1] = (-sinZ * cosY) >> 12;
    matrix->m[1][1] = ((cosZ * cosX) >> 12) + ((((sinZ * -sinY) >> 12) * sinX) >> 12);
    matrix->m[2][1] = ((cosZ * sinX) >> 12) - ((((sinZ * -sinY) >> 12) * cosX) >> 12);
    matrix->m[1][2] = (-cosY * sinX) >> 12;
    matrix->m[2][2] = (cosY * cosX) >> 12;
    return matrix;
}

static u8* func_801B104C(DethperRenderContext* context, u8* data, u8* vertices, s32 parameter) {
    s32 fade = 0;
    u32 color = 0x2C808080;
    QueirQuad* quad = (QueirQuad*)(vertices + 4);
    s32 i;
    s32 index = context->NormalCount;
    POLY_FT4* primitive = (POLY_FT4*)context->Result;
    s32 count = *(u16*)vertices;
    s32 shift = 14 - context->unk08;

    for (i = 0; i < count; i++, index++, quad++) {
        if (D_801DC4AC[index].Rotation.pad >= 7) {
            fade = (D_801DC4AC[index].Rotation.pad - 7) * 0x60606;
            if (fade > 0x808080) {
                continue;
            }
        }
        context->Origin = D_801DC4AC[index].Origin;
        context->Points[0] = *(SVECTOR*)(data + quad->Vertices[0]);
        context->Points[0].vx -= context->Origin.vx;
        context->Points[0].vy -= context->Origin.vy;
        context->Points[0].vz -= context->Origin.vz;
        context->Points[1] = *(SVECTOR*)(data + quad->Vertices[1]);
        context->Points[1].vx -= context->Origin.vx;
        context->Points[1].vy -= context->Origin.vy;
        context->Points[1].vz -= context->Origin.vz;
        context->Points[2] = *(SVECTOR*)(data + quad->Vertices[2]);
        context->Points[2].vx -= context->Origin.vx;
        context->Points[2].vy -= context->Origin.vy;
        context->Points[2].vz -= context->Origin.vz;
        context->Points[3] = *(SVECTOR*)(data + quad->Vertices[3]);
        context->Points[3].vx -= context->Origin.vx;
        context->Points[3].vy -= context->Origin.vy;
        context->Points[3].vz -= context->Origin.vz;
        context->Transform.t[0] = context->Origin.vx;
        context->Transform.t[2] = context->Origin.vz;
        if (D_801DC4AC[index].Origin.pad < parameter) {
            context->Transform.t[1] = context->Origin.vy + D_801DC4AC[index].Velocity;
            if (D_80062D98 == 0) {
                D_801DC4AC[index].Rotation.vx += D_801DC4AC[index].SpinX;
                D_801DC4AC[index].Rotation.vz += D_801DC4AC[index].SpinZ;
                D_801DC4AC[index].Velocity -= D_801DC4AC[index].Acceleration;
                D_801DC4AC[index].Rotation.pad++;
            }
        } else {
            context->Transform.t[1] = context->Origin.vy;
        }
        func_801B0ECC(&D_801DC4AC[index].Rotation, &context->Transform);
        gte_SetRotMatrix(&context->Camera);
        gte_ldclmv(&context->Transform.m[0][0]);
        gte_rtir();
        gte_stclmv(&context->Transform.m[0][0]);
        gte_ldclmv(&context->Transform.m[0][1]);
        gte_rtir();
        gte_stclmv(&context->Transform.m[0][1]);
        gte_ldclmv(&context->Transform.m[0][2]);
        gte_rtir();
        gte_stclmv(&context->Transform.m[0][2]);
        gte_SetTransMatrix(&context->Camera);
        gte_ldlv0(context->Transform.t);
        gte_rt();
        gte_stlvl(context->Transform.t);
        gte_SetRotMatrix(&context->Camera);
        gte_ldv0(&context->Offset);
        gte_rtv0();
        gte_stlvnl(&context->TranslatedOffset);
        context->Transform.t[0] += context->TranslatedOffset.vx;
        context->Transform.t[1] += context->TranslatedOffset.vy;
        context->Transform.t[2] += context->TranslatedOffset.vz;
        gte_SetRotMatrix(&context->Transform);
        gte_SetTransMatrix(&context->Transform);
        gte_ldv3(&context->Points[0], &context->Points[1], &context->Points[2]);
        gte_rtpt();
        setPolyFT4(primitive);
        if (D_801DC4AC[index].Rotation.pad < 7) {
            *(u32*)&primitive->r0 = color;
        } else {
            *(u32*)&primitive->r0 = (color - fade) | 0x2E000000;
        }
        *(u32*)&primitive->u1 = quad->TexturePage | context->Flags;
        *(u32*)&primitive->u0 = quad->UV0;
        gte_nclip();
        *(u16*)&primitive->u2 = quad->UV2;
        *(u16*)&primitive->u3 = quad->UV3;
        gte_stopz(&context->Facing);
        if (context->Facing > 0) {
            gte_stsxy3(&primitive->x0, &primitive->x1, &primitive->x2);
            gte_ldv0(&context->Points[3]);
            gte_rtps();
            gte_stsxy(&primitive->x3);
            gte_avsz4();
            gte_stotz(&context->Depth);
            addPrim(OT_ENTRY((u_long*)context->Vertices, context->Depth >> shift), primitive);
            primitive++;
        }
    }
    context->NormalCount = index;
    context->Result = (s32)primitive;
    return (u8*)quad;
}

s32 func_801B17F4(DethperRenderContext* context, s32 parameter) {
    s32* data = context->Data + 1;
    s32* vertices = (s32*)((char*)data + context->Data[0]);
    context->Flags = vertices[0] & 0xFFFF0000;
    context->NormalCount = 0;
    SetSpadStack(0x1F8003FC);
    vertices = func_801B0668(context, data, vertices, parameter);
    func_801B104C(context, (u8*)data, (u8*)vertices, parameter);
    ResetSpadStack();
    return context->Result;
}

static void func_801B1894(void) {
    QueigSpriteData* effect;
    BattleSpriteDesc* desc;

    effect = (QueigSpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    D_801C4474[0] = effect->Texture;
    D_801C4480.m[0][0] = effect->Scale;
    D_801C4480.m[1][1] = effect->Scale;
    BattleSetMatrixPosition(&effect->Pos, -(effect->Scale >> 4), &D_801C4480);
    SetRotMatrix(&D_801C4480);
    SetTransMatrix(&D_801C4480);
    if (effect->AnimationFrame >= 4) {
        *(s32*)&D_801C4474[4] = 0x2E808080 - (effect->AnimationFrame - 4) * 0x202020;
    }
    desc = (BattleSpriteDesc*)(D_801C4474 - 4);
    D_801DC4A0 = BattleEffectSpriteAdd(desc, g_cDb->unk70, 12, D_801DC4A0);
    if (D_80062D98 == 0) {
        effect->Pos.vy += effect->Velocity;
        effect->Velocity += effect->Acceleration;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 8) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B19EC(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    QueigSpriteData* particle;
    ModelRenderDesc* desc;
    DethperRenderContext* context;
    s32 size;
    s32 radius;
    s32 range;
    s32 texture;
    s32 velocity;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 32) {
        rot.vz = 0;
        rot.vy = 0;
        rot.vx = 0;
        RotMatrix(&rot, &matrix);
        matrix.t[0] = effect->Pos.vx;
        matrix.t[1] = effect->Pos.vy;
        matrix.t[2] = effect->Pos.vz;
        size = (effect->unk12 << 12) / 1900;
        // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
        size = size < 0 ? 0 : (size > 0x1000 ? 0x1000 : size);
        if (effect->AnimationFrame < 24) {
            if (D_80062D98 == 0) {
                effect->unk12 = (u16)effect->unk12 + effect->unk14;
            }
        }
        scale.vz = size;
        scale.vy = size;
        scale.vx = size;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        desc = (ModelRenderDesc*)0x1F800000;
        desc->model = (s32*)D_801C3210;
        desc->flags = 0;
        desc->uvOffset = 0;
        desc->color = 0x80;
        desc->tpage = 0;
        desc->clut = 0;
        D_801DC4A0 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 12, D_801DC4A0);
    } else {
        context = (DethperRenderContext*)0x1F800000;
        context->Data = (s32*)D_801C3210;
        context->unk08 = 12;
        context->Vertices = g_cDb->unk70;
        context->Result = (s32)D_801DC4A0;
        context->Camera = g_BattleWorldView.m;
        context->Offset = effect->Pos;
        D_801DC4A0 = (void*)func_801B17F4(context, effect->AnimationFrame - 28);
    }
    if (effect->AnimationFrame >= 74) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 32) {
            for (size = 0; size < 10; size++) {
                if ((1 << size) & D_801DC4A8) {
                    func_800D5774(size);
                }
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame < 24) {
            texture = rand() % 4;
            for (i = 0; i < 4; i++) {
                particle = (QueigSpriteData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1894)];
                radius = effect->unk12;
                range = radius * 2;
                particle->Pos.vx = (u16)effect->Pos.vx + rand() % range - radius;
                particle->Pos.vy = (u16)effect->Pos.vy - rand() % (effect->unk12 >> 3);
                particle->Pos.vz = (u16)effect->Pos.vz + rand() % range - radius;
                *(s16*)&particle->Texture = ((texture + i) & 3) << 5;
                particle->Scale = (rand() % 4) * 1365 + 0x800;
                velocity = (u16)effect->AnimationFrame * 2 - 0x180;
                particle->Velocity = *(u16*)&particle->Texture + velocity;
                particle->Acceleration = rand() % 12 + ((u16)effect->AnimationFrame + 12);
                *(s16*)&particle->Texture += 0x80;
            }
        }
    }
}

void func_801B1F00(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    ModelRenderDesc* desc;
    s16 frame;
    s32 value;

    rot.vz = 0;
    rot.vy = 0;
    rot.vx = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    value = (effect->unk12 << 12) / 1900;
    // The nested clamp preserves the original branch layout.
    // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
    value = value < 0 ? 0 : (value > 0x1000 ? 0x1000 : value);
    scale.vz = value;
    scale.vy = value;
    scale.vx = value;
    ScaleMatrix(&matrix, &scale);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 6) {
            effect->unk12 = (u16)effect->unk12 + effect->unk14;
        } else if (frame >= 18) {
            effect->unk12 = (u16)effect->unk12 - effect->unk14;
        }
    }
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = (s32*)D_801C3210;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0;
    desc->clut = 0;
    D_801DC4A0 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 12, D_801DC4A0);
    if (effect->AnimationFrame >= 24) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 18) {
            for (value = 0; value < 10; value++) {
                if ((1 << value) & D_801DC4A8) {
                    func_800D5774(value);
                }
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B2144(void) {
    SVECTOR rot;
    MATRIX modelMatrix;
    MATRIX* matrix;
    VECTOR scaleVec;
    SVECTOR corners[4];
    long projectionDepth;
    long projectionFlags;
    Lv5DeathData* effect;
    POLY_FT4* prim;
    s16 animFrame;
    s32 scale;
    s32 depth;
    s32 otIndex;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = &modelMatrix;
    RotMatrix(&rot, matrix);
    matrix->t[0] = (s32)effect->Pos.vx;
    matrix->t[1] = (s32)effect->Pos.vy;
    matrix->t[2] = (s32)effect->Pos.vz;
    animFrame = effect->AnimationFrame;
    scale = 0x1000;
    if (animFrame > 0) {
        scale = 0x1000 - ((animFrame - 1) << 0xB);
    }
    scaleVec.vx = scale;
    scaleVec.vy = scale;
    scaleVec.vz = scale;
    ScaleMatrix(matrix, &scaleVec);
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    corners[0].vx = -0xA00;
    corners[0].vy = 0;
    corners[0].vz = 0xA00;
    corners[1].vx = 0xA00;
    corners[1].vy = 0;
    corners[1].vz = 0xA00;
    corners[2].vx = -0xA00;
    corners[2].vy = 0;
    corners[2].vz = -0xA00;
    corners[3].vx = 0xA00;
    corners[3].vy = 0;
    corners[3].vz = -0xA00;
    prim = D_801DC4A0;
    depth = RotAverage4(&corners[0], &corners[1], &corners[2], &corners[3], (long*)&prim->x0, (long*)&prim->x1,
                        (long*)&prim->x2, (long*)&prim->x3, &projectionDepth, &projectionFlags);
    ((u8*)&prim->tag)[3] = 9;
    PSYZ_TAG_LEN(prim, 9);
    prim->code = 0x2C;
    prim->tpage = 0x2D;
    prim->clut = 0x7888;
    *(u16*)&prim->u0 = 0x8000;
    *(u16*)&prim->u1 = 0x8080;
    *(u16*)&prim->u2 = 0xFF00;
    otIndex = depth >> 2;
    *(u32*)&prim->r0 = 0x2E808080;
    *(u16*)&prim->u3 = 0xFF80;
    addPrim(&g_cDb->unk70[otIndex], prim);
    D_801DC4A0 = prim + 1;
    if (effect->AnimationFrame >= 3) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern s32 D_801C2EE8[];
extern s32 D_801C307C[];

void func_801B237C(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    ModelRenderDesc* desc;
    Lv5DeathData* effect;
    s16 animFrame;
    s16 scaledFrame;
    s16 newOffset;
    s16 color;
    s32 brightness;
    s32 value;

    rot.vx = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vy = (u16)effect->u.TargetIndex + effect->unk10;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    value = (effect->unk12 << 12) / 2500;
    scale.vx = value;
    scale.vy = effect->unk16;
    scale.vz = value;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = (s16)effect->unk14 != 0 ? D_801C307C : D_801C2EE8;
    desc->flags = 8;
    desc->uvOffset = 0;
    desc->color = brightness = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    animFrame = effect->AnimationFrame;
    scaledFrame = (s16)effect->Scale;
    if (animFrame > scaledFrame) {
        value = (animFrame - scaledFrame) * 0x10;
        if (value >= 0x81) {
            value = 0x80;
        }
        color = brightness - value;
        desc->color = color;
    }
    D_801DC4A0 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801DC4A0);
    if (effect->AnimationFrame >= ((s16)effect->Scale + 8)) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->u.TargetIndex = (u16)effect->u.TargetIndex - 0x20;
        newOffset = (u16)effect->unk16 + effect->unk18;
        effect->unk16 = newOffset;
        if (newOffset >= 0x1001) {
            effect->unk16 = 0x1000;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2590(void) {
    Lv5DeathData* effect;
    Lv5DeathData* child;
    s32 radius;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        switch ((s16)effect->Scale) {
        case 0:
            if (effect->AnimationFrame > 0) {
                effect->Scale++;
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B237C)];
                child->Scale = 23;
                child->Pos = effect->Pos;
                child->u.TargetIndex = 0;
                child->unk10 = 0x100;
                radius = effect->unk12;
                child->unk18 = 186;
                child->unk14 = 0;
                child->unk16 = 0;
                child->unk1A = 1;
                radius *= 2;
                child->unk12 = radius;
            }
            break;
        case 1:
            if (effect->AnimationFrame >= 5) {
                effect->Scale++;
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B237C)];
                child->Scale = 25;
                child->Pos = effect->Pos;
                child->u.TargetIndex = 0;
                child->unk10 = 0x900;
                radius = effect->unk12;
                child->unk18 = 195;
                child->unk14 = 0;
                child->unk16 = 0;
                child->unk1A = 1;
                radius *= 2;
                child->unk12 = radius;
            }
            break;
        case 2:
            if (effect->AnimationFrame >= 10) {
                effect->Scale++;
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B237C)];
                child->Scale = 26;
                child->Pos = effect->Pos;
                child->u.TargetIndex = 0;
                child->unk10 = 0x100;
                radius = (u16)effect->unk12;
                child->unk18 = 273;
                child->unk14 = 0;
                child->unk16 = 0;
                child->unk1A = 1;
                child->unk12 = (u16)radius;
            }
            break;
        case 3:
            if (effect->AnimationFrame >= 14) {
                effect->Scale++;
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B237C)];
                child->Scale = 27;
                child->Pos = effect->Pos;
                child->u.TargetIndex = 0;
                child->unk10 = 0x900;
                radius = (u16)effect->unk12;
                child->unk18 = 315;
                child->unk14 = 0;
                child->unk16 = 0;
                child->unk1A = 1;
                child->unk12 = (u16)radius;
            }
            break;
        case 4:
            if (effect->AnimationFrame >= 20) {
                effect->Scale++;
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2144)];
                child->Pos.vx = (u16)effect->Pos.vx + (u16)effect->unk12;
                child->Pos.vy = 0;
                child->Pos.vz = (u16)effect->Pos.vz + (u16)effect->unk12 - (effect->unk12 >> 2);
            }
            break;
        case 5:
            if (effect->AnimationFrame >= 26) {
                effect->Scale++;
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2144)];
                child->Pos.vx = (u16)effect->Pos.vx - (u16)effect->unk12 - (effect->unk12 >> 2);
                child->Pos.vy = 0;
                child->Pos.vz = (u16)effect->Pos.vz + (u16)effect->unk12 - (effect->unk12 >> 3);
            }
            break;
        case 6:
            if (effect->AnimationFrame >= 30) {
                effect->Scale++;
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2144)];
                child->Pos.vx = (u16)effect->Pos.vx + (effect->unk12 >> 1);
                child->Pos.vy = 0;
                child->Pos.vz = (u16)effect->Pos.vz - (u16)effect->unk12 - (effect->unk12 >> 3);
            }
            break;
        case 7:
            effect->Scale++;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B19EC)];
            child->Pos = effect->Pos;
            child->unk12 = 0;
            child->unk14 = (effect->unk12 + 0x380) / 24;
            // fallthrough
        default:
            effect->StartFrame = -1;
            break;
        }
        effect->AnimationFrame++;
    }
}

void func_801B2A04(void) {
    Lv5DeathData* effect;
    Lv5DeathData* spawned;
    s16 parameter;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        switch ((s16)effect->Scale) {
        case 0:
            if (effect->AnimationFrame > 0) {
                effect->Scale++;
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B237C)];
                spawned->Scale = 0x17;
                spawned->Pos = effect->Pos;
                spawned->u.TargetIndex = 0;
                spawned->unk10 = 0x100;

                parameter = effect->unk12;
                spawned->unk14 = 0;
                spawned->unk16 = 0;
                spawned->unk18 = 0xBA;
                spawned->unk1A = 0;
                spawned->unk12 = parameter;
            }
            break;
        case 1:
            if (effect->AnimationFrame >= 5) {
                effect->Scale++;
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B237C)];
                spawned->Scale = 0x1A;
                spawned->Pos = effect->Pos;
                spawned->u.TargetIndex = 0;
                spawned->unk10 = 0x900;
                parameter = effect->unk12;
                spawned->unk14 = 0;
                spawned->unk16 = 0;
                spawned->unk18 = 0xC3;
                spawned->unk1A = 0;
                spawned->unk12 = parameter;
            }
            break;
        case 2:
            if (effect->AnimationFrame >= 0x12) {
                effect->Scale++;
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B1F00)];
                spawned->Pos = effect->Pos;
                spawned->unk12 = 0;
                spawned->unk14 = effect->unk12 / 6;
            }
            break;
        default:
            effect->StartFrame = -1;
            break;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2C08(void) {
    QueirRenderContext* context;
    Lv5DeathData* slot;
    Lv5DeathData* slots;
    s16 collisionRadius;
    s32 targetCount;
    s32 targetIndex;
    s32 i;

    i = 0;
    targetCount = 0;
    do {
        if ((1 << i) & D_801DC4A8) {
            targetCount++;
            if (targetCount == 1) {
                targetIndex = i;
            }
        }
        i++;
    } while (i < 10);
    slots = g_BattleEffectSlots;
    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    if (targetCount == 1) {
        slot = &slots[BattleEffectRegister(func_801B2A04)];
        slot->Scale = 0;
        BattleGetPartPosition(targetIndex, g_BattleModels[targetIndex].boneIndices[0], &slot->Pos);
        slot->Pos.vy = 0;
        collisionRadius = g_BattleModels[targetIndex].collisionRadius + 0xE0;
        slot->unk12 = collisionRadius;
        if (collisionRadius >= 0x76D) {
            slot->unk12 = 0x76C;
        }
        BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801DC4A8), 0x40);
    } else {
        slot = &slots[BattleEffectRegister(func_801B2590)];
        slot->Scale = 0;
        BattleEntityGetCenter(D_801DC4A8, &slot->Pos);
        slot->unk12 = 0x460;
        context = (QueirRenderContext*)0x1F800000;
        context->Model = D_801C3210;
        func_801B05EC(context);
        BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801DC4A8), 0xD4);
    }
}

void func_801B2DCC(s32 targetMask) {
    D_801DC4A4 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
    BattleSetLoadTimToVram(D_801B2E48, 0, 0, 0);
    BattleEffectRegister(func_801B2C08);
    D_801DC4A8 = targetMask;
}
