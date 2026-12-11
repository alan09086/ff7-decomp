//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include <psxsdk/spadstack.h>
#include <psxsdk/inline_c.h>
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ u8* Model;
    /* 0x04 */ u_long* OrderTable;
    /* 0x08 */ s32 Depth;
    /* 0x0C */ void* PrimitiveBuffer;
    /* 0x10 */ u32 Flags;
    /* 0x14 */ s32 Clip;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 Otz;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 PrimitiveCount;
    /* 0x28 */ u8 pad28[0x58];
    /* 0x80 */ VECTOR edgeA;
    /* 0x90 */ VECTOR edgeB;
    /* 0xA0 */ VECTOR normal;
    /* 0xB0 */ u8 padB0[8];
    /* 0xB8 */ SVECTOR Vertex[3];
} SealdRenderContext;

typedef struct {
    SVECTOR Pos;
    SVECTOR Velocity;
    u8 pad10[8];
} SealdParticle;

typedef struct {
    u16 Vertex[3];
    u16 unk6;
    u32 Uv0Clut;
    u16 Uv1;
    u16 Uv2;
} SealdTriangle;

extern SealdParticle D_801DB3C0[];

u8* func_801B0074(SealdRenderContext* context, u8* model, u8* data);
u8* func_801B0388(SealdRenderContext* context, u8* model, u8* data, s32 frame);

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
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    char pad0C[0xC];
    s16 Scale;
    char pad1A[6];
} SealdModelData;

extern s32 D_801C1084[];
extern s32 D_801C22A8[];

extern void* D_801DB3AC;
extern char D_801C33AC[];
extern char D_801CF3AC[];
extern Lv5DeathData* D_801DB3B0;

void func_801B0E98(s32 targetMask);

// 8 bytes with alignment 1: a copy of one compiles to lwl/lwr pairs
typedef struct {
    u8 bytes[8];
} Block;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ Block unk4;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ char pad1C[4];
} DethfoData; // size = 0x20

extern u_long D_801B0F64[];
extern s32 D_801DB3B4;
void func_801B0D4C(void);
extern DethfoData g_BattleEffectSlots[];

static void func_801B0000(void) {
    D_801DB3AC = g_dbIndex == 0 ? D_801C33AC : D_801CF3AC;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801DB3B0 = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B0E98(targetMask); }

u8* func_801B0074(SealdRenderContext* context, u8* model, u8* data) {
    s32 faceCount;
    SealdTriangle* face;
    s32 index;
    s32 primitiveCount;
    s32 scale;
    s32 scaleThird;
    SVECTOR* vertex0;
    SVECTOR* vertex1;
    SVECTOR* vertex2;

    face = (SealdTriangle*)(data + 4);
    faceCount = *(u16*)data;
    primitiveCount = context->PrimitiveCount;
    for (index = 0; index < faceCount; index++) {
        vertex1 = (SVECTOR*)(model + face->Vertex[1]);
        vertex2 = (SVECTOR*)(model + face->Vertex[2]);
        vertex0 = (SVECTOR*)(model + face->Vertex[0]);
        context->edgeA.vx = vertex1->vx - vertex2->vx;
        context->edgeA.vy = vertex1->vy - vertex2->vy;
        context->edgeA.vz = vertex1->vz - vertex2->vz;
        context->edgeB.vx = vertex0->vx - vertex1->vx;
        context->edgeB.vy = vertex0->vy - vertex1->vy;
        context->edgeB.vz = vertex0->vz - vertex1->vz;
        scale = rand() % 4000 + 0x3E8;
        scaleThird = scale / 12;
        OuterProduct12(&context->edgeA, &context->edgeB, &context->normal);
        VectorNormal(&context->normal, &context->normal);
        if (index < 0x80) {
            context->normal.vx = -context->normal.vx;
            context->normal.vy = -context->normal.vy;
            context->normal.vz = -context->normal.vz;
        }
        D_801DB3C0[primitiveCount].Pos.vx = (s16)((s32)(scale * context->normal.vx) >> 0xC);
        D_801DB3C0[primitiveCount].Pos.vy = (s16)((s32)(scale * context->normal.vy) >> 0xC);
        D_801DB3C0[primitiveCount].Pos.vz = (s16)((s32)(scale * context->normal.vz) >> 0xC);
        D_801DB3C0[primitiveCount].Velocity.vx = (s16)((s32)(scaleThird * context->normal.vx) >> 0xC);
        D_801DB3C0[primitiveCount].Velocity.vy = (s16)((s32)(scaleThird * context->normal.vy) >> 0xC);
        D_801DB3C0[primitiveCount].Velocity.vz = (s16)((s32)(scaleThird * context->normal.vz) >> 0xC);
        primitiveCount++;
        face++;
    }
    context->PrimitiveCount = primitiveCount;
    return (u8*)face;
}

static void func_801B0330(SealdRenderContext* context) {
    u8* model;
    u8* data;
    s32 offset;

    model = context->Model;
    offset = *(s32*)model;
    model += 4;
    data = model + offset;
    context->PrimitiveCount = 0;
    SetSpadStack(0x1F8003FC);
    func_801B0074(context, model, data);
    ResetSpadStack();
}

u8* func_801B0388(SealdRenderContext* context, u8* model, u8* data, s32 frame) {
    s32 count;
    s32 particleIndex;
    s32 depthShift;
    s32 color;
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    POLY_FT3* poly;
    SealdTriangle* triangle;

    particleIndex = context->PrimitiveCount;
    depthShift = 14 - context->Depth;
    count = *(u16*)data;
    if (frame < 8) {
        color = frame * 0xF0F0F;
        color |= 0x26000000;
    } else {
        color = 0x26808080;
    }
    triangle = (SealdTriangle*)(data + 4);
    poly = context->PrimitiveBuffer;
    for (i = 0; i < count;) {
        context->Vertex[0] = *(SVECTOR*)(model + triangle->Vertex[0]);
        context->Vertex[1] = *(SVECTOR*)(model + triangle->Vertex[1]);
        context->Vertex[2] = *(SVECTOR*)(model + triangle->Vertex[2]);
        x = D_801DB3C0[particleIndex].Pos.vx;
        y = D_801DB3C0[particleIndex].Pos.vy;
        z = D_801DB3C0[particleIndex].Pos.vz;
        if (D_80062D98 == 0) {
            D_801DB3C0[particleIndex].Pos.vx -= D_801DB3C0[particleIndex].Velocity.vx;
            D_801DB3C0[particleIndex].Pos.vy -= D_801DB3C0[particleIndex].Velocity.vy;
            D_801DB3C0[particleIndex].Pos.vz -= D_801DB3C0[particleIndex].Velocity.vz;
        }
        context->Vertex[0].vx += x;
        context->Vertex[0].vy += y;
        context->Vertex[0].vz += z;
        context->Vertex[1].vx += x;
        context->Vertex[1].vy += y;
        context->Vertex[1].vz += z;
        context->Vertex[2].vx += x;
        context->Vertex[2].vy += y;
        context->Vertex[2].vz += z;
        gte_ldv3(&context->Vertex[0], &context->Vertex[1], &context->Vertex[2]);
        gte_rtpt();
        setPolyFT3(poly);
        *(u32*)&poly->r0 = color;
        *(u32*)&poly->u1 = triangle->Uv1 | context->Flags;
        *(u32*)&poly->u0 = triangle->Uv0Clut;
        gte_nclip();
        *(u16*)&poly->u2 = triangle->Uv2;
        gte_stopz(&context->Clip);
        gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
        gte_avsz3();
        gte_stotz(&context->Otz);
        addPrim(OT_ENTRY(context->OrderTable, context->Otz >> depthShift), poly);
        poly++;
        i++;
        particleIndex++;
        triangle++;
    }
    context->PrimitiveCount = particleIndex;
    context->PrimitiveBuffer = poly;
    return (u8*)triangle;
}

static void* func_801B0728(SealdRenderContext* context, s32 frame) {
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
    func_801B0388(context, model, data, frame);
    ResetSpadStack();
    return context->PrimitiveBuffer;
}

void func_801B07A0(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    DethfoData* effect;
    s16 scaleValue;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = effect->unkC;
    rotation.vy = effect->unk10;
    rotation.vz = effect->unk14;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = (s32)((SealdModelData*)effect)->Pos.vx;
    matrix.t[1] = (s32)((SealdModelData*)effect)->Pos.vy;
    matrix.t[2] = (s32)((SealdModelData*)effect)->Pos.vz;
    scaleValue = (s16)effect->unk18;
    scale.vz = scaleValue;
    scale.vy = scaleValue;
    scale.vx = scaleValue;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    ((ModelRenderDesc*)0x1F800000)->model = D_801C22A8;
    ((ModelRenderDesc*)0x1F800000)->flags = 0x88;
    ((ModelRenderDesc*)0x1F800000)->uvOffset = 0;
    ((ModelRenderDesc*)0x1F800000)->color = 0;
    ((ModelRenderDesc*)0x1F800000)->tpage = 0;
    ((ModelRenderDesc*)0x1F800000)->clut = 0;
    animFrame = effect->AnimationFrame;
    if (animFrame >= 0xC) {
        ((ModelRenderDesc*)0x1F800000)->color = (s16)((animFrame - 0xC) * 0x155);
    }
    SetFarColor(0, 0, 0);
    D_801DB3AC = func_800D29D4((ModelRenderDesc*)0x1F800000, (u32**)g_cDb->unk70, 0xC, D_801DB3AC);
    if (effect->AnimationFrame >= 0x18) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->unkC += effect->unkE;
        effect->unk10 += effect->unk12;
        effect->unk14 += effect->unk16;
        effect->AnimationFrame++;
    }
}

void func_801B0974(void) {
    SVECTOR rotation;
    s32 unused[2]; // 8 bytes of frame that the function never uses
    MATRIX matrix;
    VECTOR scale;
    SealdModelData* effect;
    s32 scaleFactor;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    effect = (SealdModelData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scaleFactor = effect->Scale;
    scale.vz = scaleFactor;
    scale.vy = scaleFactor;
    scale.vx = scaleFactor;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    if (effect->AnimationFrame >= 0xC) {
        ((ModelRenderDesc*)0x1F800000)->model = D_801C1084;
        ((ModelRenderDesc*)0x1F800000)->flags = 8;
        ((ModelRenderDesc*)0x1F800000)->color = 0x80;
        ((ModelRenderDesc*)0x1F800000)->uvOffset = 0;
        ((ModelRenderDesc*)0x1F800000)->tpage = 0x20;
        ((ModelRenderDesc*)0x1F800000)->clut = 0;
        D_801DB3AC = func_800D29D4((ModelRenderDesc*)0x1F800000, (u_long**)g_cDb->unk70, 0xC, D_801DB3AC);
    } else {
        ((SealdRenderContext*)0x1F800000)->Model = (u8*)D_801C1084;
        ((SealdRenderContext*)0x1F800000)->Depth = 0xC;
        ((SealdRenderContext*)0x1F800000)->OrderTable = g_cDb->unk70;
        ((SealdRenderContext*)0x1F800000)->PrimitiveBuffer = D_801DB3AC;
        D_801DB3AC = func_801B0728((SealdRenderContext*)0x1F800000, effect->AnimationFrame);
    }
    if (effect->AnimationFrame >= 0xE) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void BattleFixedPointRampReconfigure(s32 arg0);
void func_800D5138(s32 arg0);
void func_801B07A0();
void func_801B0974();
s32 rand();

void func_801B0B3C(void) {
    DethfoData* effect;
    DethfoData* nextEffect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 1) {
            nextEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0974)];
            nextEffect->unk4 = effect->unk4;
            nextEffect->unk18 = effect->unk18;
        }
        if (effect->AnimationFrame == 0xE) {
            func_800D5138(1);
        }
        if (effect->AnimationFrame == 0x10) {
            BattleFixedPointRampReconfigure(3);
        }
        if (effect->AnimationFrame == 0xF) {
            nextEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B07A0)];
            nextEffect->unk4 = effect->unk4;
            nextEffect->unkC = 0;
            nextEffect->unkE = (rand() % 16) + 0x2A;
            nextEffect->unk10 = 0x10;
            nextEffect->unk12 = (rand() % 8) + 8;
            nextEffect->unk14 = 4;
            nextEffect->unk16 = (rand() % 24) + 0x20;
            nextEffect->unk18 = effect->unk1A;
        }
        if (effect->AnimationFrame == 0x20) {
            func_800D5774(D_801DB3B4);
        }
        if (effect->AnimationFrame >= 0x2C) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0D4C(void) {
    DethfoData* slots;
    DethfoData* slot;
    s32 radius;

    slots = g_BattleEffectSlots;
    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    slot->StartFrame = -1;
    slot = &slots[BattleEffectRegister(func_801B0B3C)];
    BattleGetPartPosition(D_801DB3B4, g_BattleModels[D_801DB3B4].boneIndices[0], (SVECTOR*)&slot->unk4);
    radius = g_BattleModels[D_801DB3B4].collisionRadius + 0x120;
    if (radius >= 0x76D) {
        radius = 0x76C;
    }
    slot->unk18 = (radius << 0xC) / 1000;
    radius += 0x240;
    slot->unk1A = (radius << 0xC) / 425;
    ((SealdRenderContext*)0x1F800000)->Model = (u8*)D_801C1084;
    func_801B0330((SealdRenderContext*)0x1F800000);
}

void func_801B0E98(s32 targetMask) {
    s32 i;
    s32 count;

    D_801DB3B0 = (Lv5DeathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0F64, 0, 0, 0);
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801DB3B4 = i;
            }
        }
    }
    BattleEffectRegister(func_801B0D4C);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x16D);
}
