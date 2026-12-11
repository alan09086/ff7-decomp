//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include <psxsdk/spadstack.h>
#include "../battle/battle.h"
#include <psxsdk/inline_c.h>

#ifndef PLATFORM_PSYZ
// gte_ldrgb3 as in the PSY-Q INLINE_C.H (and include/psxsdk/inline_o.h): it also loads RGBC from
// the third colour. include/psxsdk/inline_c.h leaves that load out; frog.c and nadare.c add a
// gte_ldrgb after it, which gives the same code but one more use of the address register.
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

extern s16 D_801B22EC[];
extern s32 D_801B136C;

typedef struct {
    /* 0x00 */ u8* Model;
    /* 0x04 */ u_long** OrderingTable;
    /* 0x08 */ s32 OrderingTableLength;
    /* 0x0C */ void* PrimitiveBuffer;
    /* 0x10 */ u32 Flags;
    /* 0x14 */ s32 Facing;
    /* 0x18 */ char pad18[4];
    /* 0x1C */ s32 Depth;
    /* 0x20 */ char pad20[4];
    /* 0x24 */ s32 PrimitiveCount;
    /* 0x28 */ char pad28[4];
    /* 0x2C */ s32 DepthBias;
    /* 0x30 */ MATRIX Matrix;
    /* 0x50 */ MATRIX Transform;
    /* 0x70 */ VECTOR Scale;
    /* 0x80 */ char pad80[0x18];
    /* 0x98 */ SVECTOR Points[3];
    /* 0xB0 */ char padB0[8];
    /* 0xB8 */ SVECTOR Origin;
} DebariaRenderContext;

typedef struct {
    /* 0x00 */ u16 vertex[3];
    /* 0x06 */ u16 pad6;
    /* 0x08 */ CVECTOR color[3];
} DebariaFace; // size:0x14

typedef struct {
    /* 0x00 */ SVECTOR Origin;   // pad: start frame
    /* 0x08 */ SVECTOR Rotation; // pad: age
    /* 0x10 */ s16 SpinX;
    /* 0x12 */ s16 Velocity;
    /* 0x14 */ s16 SpinZ;
    /* 0x16 */ s16 Acceleration;
} DebariaFragment; // size:0x18

extern DebariaFragment D_801CAB24[][64];

u8* func_801B0054(DebariaRenderContext* context, u8* model, u8* data);
u8* func_801B036C(DebariaRenderContext* context, u8* model, u8* data, s32 frame);

extern void* D_801CAB18;
extern char D_801B2B18[];
extern char D_801BEB18[];
extern s32* D_801CAB1C;
extern s32 D_801CAB20;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 unkC;  // inferred
    /* 0x0E */ u16 unkE;  // inferred
    /* 0x10 */ u16 unk10; // inferred
    /* 0x12 */ s16 Actor;
    /* 0x14 */ s16 Frame;
    /* 0x16 */ char pad16[0xA];
} DebariaData; // size = 0x20
extern DebariaData g_BattleEffectSlots[];

void func_801B112C(s32 actor, s32 callbackArg);
void func_801B12F8(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801CAB18 = g_dbIndex == 0 ? D_801B2B18 : D_801BEB18;
    if (g_BattleEffectCount < 2) {
        *D_801CAB1C = -1;
    }
}

u8* func_801B0054(DebariaRenderContext* context, u8* model, u8* data) {
    DebariaFace* face;
    s32 faceCount;
    s32 faceIndex;
    s32 primitiveCount;
    s32 divisor;
    s32 depthBias;

    face = (DebariaFace*)(data + 4);
    primitiveCount = context->PrimitiveCount;
    faceCount = *(s32*)data;
    depthBias = context->DepthBias;
    divisor = 25000;
    for (faceIndex = 0; faceIndex < faceCount; faceIndex++) {
        SVECTOR* vertex;
        s32 x0, y0, z0;
        s32 x1, y1, z1;
        s32 randomValue;

        vertex = (SVECTOR*)(model + face->vertex[0]);
        x0 = vertex->vx;
        y0 = vertex->vy;
        z0 = vertex->vz;
        vertex = (SVECTOR*)(model + face->vertex[1]);
        x1 = vertex->vx;
        y1 = vertex->vy;
        z1 = vertex->vz;
        vertex = (SVECTOR*)(model + face->vertex[2]);
        x0 += x1;
        x0 += vertex->vx;
        x0 /= 3;
        y0 += y1;
        y0 += vertex->vy;
        y0 /= 3;
        z0 += z1;
        z0 += vertex->vz;
        z0 /= 3;
        D_801CAB24[depthBias][primitiveCount].Origin.vz = z0;
        z0 = (z0 * z0) / divisor;
        D_801CAB24[depthBias][primitiveCount].Origin.vx = x0;
        D_801CAB24[depthBias][primitiveCount].Origin.vy = y0;
        D_801CAB24[depthBias][primitiveCount].Origin.pad = 10 - z0;
        D_801CAB24[depthBias][primitiveCount].Rotation.vx = D_801CAB24[depthBias][primitiveCount].Rotation.vy =
            D_801CAB24[depthBias][primitiveCount].Rotation.vz = D_801CAB24[depthBias][primitiveCount].Rotation.pad = 0;
        randomValue = rand();
        if (randomValue & 0x800) {
            D_801CAB24[depthBias][primitiveCount].SpinX = (randomValue & 7) * 12;
        } else {
            D_801CAB24[depthBias][primitiveCount].SpinX = -((randomValue & 7) * 12);
        }
        D_801CAB24[depthBias][primitiveCount].Velocity = 0;
        if (randomValue & 0x204080) {
            D_801CAB24[depthBias][primitiveCount].SpinZ = ((randomValue >> 3) & 7) * 12;
        } else {
            D_801CAB24[depthBias][primitiveCount].SpinZ = -(((randomValue >> 3) & 7) * 12);
        }
        D_801CAB24[depthBias][primitiveCount].Acceleration = (z0 + 8) * ((randomValue & 3) + 8);

        primitiveCount++;
        face++;
    }
    context->PrimitiveCount = primitiveCount;
    return (u8*)face;
}

static u8* func_801B0314(DebariaRenderContext* context) {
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
    result = func_801B0054(context, model, data + 8);
    ResetSpadStack();
    return result;
}

extern s16 D_801B2AF0[];

// Defined below with two parameters; this call site passes a third.
void func_801B0B58();

u8* func_801B036C(DebariaRenderContext* context, u8* model, u8* data, s32 frame) {
    s32 count;
    s32 shift;
    s32 i;
    s32 fragmentIndex;
    s32 depthBias;
    s32 fog;
    DebariaFace* face;
    POLY_G3* primitive;

    face = (DebariaFace*)(data + 4);
    fragmentIndex = context->PrimitiveCount;
    primitive = context->PrimitiveBuffer;
    count = *(s32*)data;
    shift = 14 - context->OrderingTableLength;
    depthBias = context->DepthBias;
    for (i = 0; i < count; i++, fragmentIndex++, face++) {
        if (D_801CAB24[depthBias][fragmentIndex].Rotation.pad >= 18) {
            continue;
        }
        if (D_801CAB24[depthBias][fragmentIndex].Origin.pad >= frame) {
            continue;
        }
        context->Origin = D_801CAB24[depthBias][fragmentIndex].Origin;
        context->Points[0] = *(SVECTOR*)(model + face->vertex[0]);
        context->Points[0].vx -= context->Origin.vx;
        context->Points[0].vy -= context->Origin.vy;
        context->Points[0].vz -= context->Origin.vz;
        context->Points[1] = *(SVECTOR*)(model + face->vertex[1]);
        context->Points[1].vx -= context->Origin.vx;
        context->Points[1].vy -= context->Origin.vy;
        context->Points[1].vz -= context->Origin.vz;
        context->Points[2] = *(SVECTOR*)(model + face->vertex[2]);
        context->Points[2].vx -= context->Origin.vx;
        context->Points[2].vy -= context->Origin.vy;
        context->Points[2].vz -= context->Origin.vz;
        context->Transform.t[0] = context->Origin.vx;
        context->Transform.t[1] = context->Origin.vy;
        context->Transform.t[2] = context->Origin.vz;
        if (D_801CAB24[depthBias][fragmentIndex].Origin.pad < frame) {
            context->Transform.t[2] += D_801CAB24[depthBias][fragmentIndex].Velocity;
            if (D_80062D98 == 0) {
                D_801CAB24[depthBias][fragmentIndex].Rotation.vx += D_801CAB24[depthBias][fragmentIndex].SpinX;
                D_801CAB24[depthBias][fragmentIndex].Rotation.vz += D_801CAB24[depthBias][fragmentIndex].SpinZ;
                D_801CAB24[depthBias][fragmentIndex].Velocity += D_801CAB24[depthBias][fragmentIndex].Acceleration;
                D_801CAB24[depthBias][fragmentIndex].Rotation.pad++;
            }
        }
        func_801B0B58(&D_801CAB24[depthBias][fragmentIndex].Rotation, &context->Transform, &context->Scale);
        gte_SetRotMatrix(&context->Matrix);
        gte_ldclmv(&context->Transform.m[0][0]);
        gte_rtir();
        gte_stclmv(&context->Transform.m[0][0]);
        gte_ldclmv(&context->Transform.m[0][1]);
        gte_rtir();
        gte_stclmv(&context->Transform.m[0][1]);
        gte_ldclmv(&context->Transform.m[0][2]);
        gte_rtir();
        gte_stclmv(&context->Transform.m[0][2]);
        gte_SetTransMatrix(&context->Matrix);
        gte_ldlv0(context->Transform.t);
        gte_rtv0tr();
        gte_stlvl(context->Transform.t);
        gte_SetRotMatrix(&context->Transform);
        gte_SetTransMatrix(&context->Transform);
        gte_ldv3(&context->Points[0], &context->Points[1], &context->Points[2]);
        gte_rtpt();
        setPolyG3(primitive);
        fog = D_801B2AF0[D_801CAB24[depthBias][fragmentIndex].Rotation.pad];
        gte_nclip();
        gte_stopz(&context->Facing);
        gte_stsxy3(&primitive->x0, &primitive->x1, &primitive->x2);
        gte_avsz3();
        gte_stotz(&context->Depth);
        gte_ldrgb3(&face->color[0], &face->color[1], &face->color[2]);
        gte_lddp(fog);
        gte_dpct();
        gte_strgb3(&primitive->r0, &primitive->r1, &primitive->r2);
        setcode(primitive, 0x32);
        addPrim(OT_ENTRY(context->OrderingTable, context->Depth >> shift), primitive);
        primitive++;
    }
    context->PrimitiveCount = fragmentIndex;
    context->PrimitiveBuffer = primitive;
    return (u8*)face;
}

s32 func_801B0A18(s32 angle) {
    s32 value;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            value = D_801B22EC[angle];
        } else {
            value = D_801B22EC[0x800 - angle];
        }
    } else {
        if (angle < 0xC00) {
            value = -D_801B22EC[angle - 0x800];
        } else {
            value = -D_801B22EC[0x1000 - angle];
        }
    }
    return value;
}

s32 func_801B0ABC(s32 angle) {
    s32 value;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            value = D_801B22EC[0x400 - angle];
        } else {
            value = -D_801B22EC[angle - 0x400];
        }
    } else {
        if (angle < 0xC00) {
            value = -D_801B22EC[0xC00 - angle];
        } else {
            value = D_801B22EC[angle - 0xC00];
        }
    }
    return value;
}

void func_801B0B58(s16* arg0, s16* arg1) {
    s32 cosX = func_801B0ABC(arg0[0]);
    s32 cosY = func_801B0ABC(arg0[1]);
    s32 cosZ = func_801B0ABC(arg0[2]);
    s32 sinX = func_801B0A18(arg0[0]);
    s32 sinY = func_801B0A18(arg0[1]);
    s32 sinZ = func_801B0A18(arg0[2]);
    s32 negSinY = -sinY;
    s32 cosZNegSinY = (cosZ * negSinY) >> 12;
    s32 sinZNegSinY = (sinZ * negSinY) >> 12;

    arg1[2] = sinY;
    arg1[0] = (cosZ * cosY) >> 12;
    arg1[3] = ((sinZ * cosX) >> 12) - ((cosZNegSinY * sinX) >> 12);
    arg1[6] = ((sinZ * sinX) >> 12) + ((cosZNegSinY * cosX) >> 12);
    arg1[1] = (-sinZ * cosY) >> 12;
    arg1[4] = ((cosZ * cosX) >> 12) + ((sinZNegSinY * sinX) >> 12);
    arg1[7] = ((cosZ * sinX) >> 12) - ((sinZNegSinY * cosX) >> 12);
    arg1[5] = (-cosY * sinX) >> 12;
    arg1[8] = (cosY * cosX) >> 12;
}

static void* func_801B0CD4(DebariaRenderContext* context, s32 frame) {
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
    func_801B036C(context, model, data + 8, frame);
    ResetSpadStack();
    return context->PrimitiveBuffer;
}

static void func_801B0D4C(s32 targetMask, s32 callbackArg) { func_801B12F8(targetMask, callbackArg); }

void func_801B0D6C(void) {
    SVECTOR rot;
    SVECTOR offset;
    MATRIX matrix;
    DebariaData* effect;
    s16 scale;
    DebariaRenderContext* context;
    s32 unused[4]; // 16 bytes of frame that the function never uses

    context = (DebariaRenderContext*)0x1F800000;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetFarColor(0, 0, 0);
    context->Model = (u8*)&D_801B136C;
    context->OrderingTableLength = 0xC;
    context->OrderingTable = g_cDb->unk70;
    context->PrimitiveBuffer = D_801CAB18;
    context->DepthBias = effect->Frame;
    rot.vx = 0;
    rot.vy = effect->unkC;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -effect->unkE;
    ApplyMatrix(&matrix, &offset, (VECTOR*)&matrix.t[0]);
    matrix.t[0] += effect->Pos.vx;
    matrix.t[1] += effect->Pos.vy;
    matrix.t[2] += effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &context->Matrix);
    scale = effect->unk10;
    context->Scale.vz = (s32)scale;
    context->Scale.vy = (s32)scale;
    context->Scale.vx = (s32)scale;
    ScaleMatrix(&context->Matrix, &context->Scale);
    D_801CAB18 = func_801B0CD4(context, effect->AnimationFrame);
    if (effect->AnimationFrame >= 0x1E) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0x16) {
            func_800D5774((u32)effect->Actor);
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void BattleFixedPointRampReconfigure(s32 arg0);
void func_800D5138(s32 arg0);
extern s32 D_801B19C8;

void func_801B0F30(void) {
    SVECTOR rotation;
    s32 unused0[2]; // 8 bytes of frame that the function never uses
    SVECTOR offset;
    MATRIX matrix;
    s32 unused1[8]; // 32 bytes of frame that the function never uses
    DebariaData* effect;
    ModelRenderDesc* desc;
    s16 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = effect->unkC;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -effect->unkE;
    ApplyMatrixSV(&matrix, &offset, &offset);
    offset.vx += (u16)effect->Pos.vx;
    offset.vy += (u16)effect->Pos.vy;
    offset.vz += (u16)effect->Pos.vz;
    switch (effect->AnimationFrame) {
    case 1:
    case 2:
        angle = effect->unk10;
        break;
    case 0:
    case 3:
        angle = (s16)effect->unk10 >> 1;
        break;
    default:
        angle = 0;
        break;
    }
    BattleSetBillboardMatrix(&offset, angle, 0);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801B19C8;
    desc->flags = MODEL_SEMI_TRANS | MODEL_DEPTH_CUE;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    D_801CAB18 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 0xC, D_801CAB18);
    if (effect->AnimationFrame >= 3) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 1) {
            func_800D5138(1);
        }
        if (effect->AnimationFrame == 2) {
            BattleFixedPointRampReconfigure(1);
        }
        effect->AnimationFrame += 1;
    }
}

void func_801B112C(s32 actor, s32 callbackArg) {
    DebariaData* posSlot;
    DebariaData* drawSlot;
    SVECTOR* pos;
    u16 unkCValue;
    s32 x;
    s32 y;

    posSlot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0F30)];
    pos = &posSlot->Pos;
    drawSlot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0D6C)];
    BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[0], pos);
    drawSlot->Pos = posSlot->Pos;
    unkCValue = g_BattleModels[actor].rootRot.vy;
    drawSlot->unkC = unkCValue;
    posSlot->unkC = unkCValue;
    x = g_BattleModels[actor].collisionRadius + 0xE0;
    if (x >= 0x76D) {
        x = 0x76C;
    }
    y = x + 0xFA;
    drawSlot->unkE = x;
    posSlot->unkE = y;
    if (x >= 0x4F3) {
        x = 0x4F2;
    }
    posSlot->unk10 = (x << 0xC) / 375;
    drawSlot->Actor = actor;
    drawSlot->Frame = D_801CAB20;
    drawSlot->unk10 = (x << 0xC) / 500;
    ((DebariaRenderContext*)0x1F800000)->Model = (u8*)&D_801B136C;
    D_801CAB20 += 1;
    ((DebariaRenderContext*)0x1F800000)->DepthBias = drawSlot->Frame;
    func_801B0314((DebariaRenderContext*)0x1F800000);
    BattleAkaoCommand(0x20, BattlePositionToStereoPan(pos), 0x7F);
}

void func_801B12F8(s32 targetMask, s32 callbackArg) {
    D_801CAB1C = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    MagicAnimationRegister(targetMask, callbackArg, 3, func_801B112C);
    D_801CAB20 = 0;
}
