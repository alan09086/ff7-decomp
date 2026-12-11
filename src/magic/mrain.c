//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "../battle/battle.h"

#include "magic.h"
#include "magic_private.h"
#include "choco0.h"
#include <libc.h>

#include <psxsdk/spadstack.h>
#include <psxsdk/inline_c.h>
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ s16 HeightOffset;
    /* 0x12 */ s16 HeightOffsetStep;
    /* 0x14 */ s16 SpawnIndex;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u16 BillboardScale;
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ union {
        s16 TargetCursor;
        s16 Delay;
    } u1C;
    /* 0x1E */ s16 pad1E;
} Lv5DeathData;
extern char D_801D5820[];
extern s8 D_801D5814;
extern char D_801E1820[];
extern void* D_801ED820;
extern Lv5DeathData* D_801ED824;
extern EffectModel D_801D3614;
extern EffectModel D_801D38A8;
void func_801B289C(s32 targetMask, s32 callbackArg);
extern EffectModel D_801D4384;
extern s32 D_801D2E64;
extern s32 D_801D2AF0;
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    char pad14[8];
    s16 Scale;
    s16 pad1E;
} Hari1000Data;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Rot;
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ char pad1A[6];
} BarrierData;
extern s32 D_801D2A2C;
extern u16 D_801D5800[2];
extern BarrierData g_BattleEffectSlots[];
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
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    char pad0C[0xA];
    u16 Rotation;
} NightRainParticle;
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    u16 HorizontalRange;
    u16 VerticalRange;
    SVECTOR Pos;
    char pad10[8];
    s16 SpawnRadius;
    char pad1A[2];
    s16 ParticleGroup;
    char pad1E[2];
} NightRainData;
extern u_long D_801B2928[];
extern s32 D_801ED828;
extern s32 D_801ED82C;
extern s32 D_801D33C0;
extern u16 D_801D580C;
extern NightRainParticle D_801ED838[];
void func_801B27A4(void);
void func_801B2048(void);
NightPrimitive* func_801B0494(NightRenderContext* context, s32* data, s32* primitives);
void func_801B0A08(void);
extern SVECTOR D_801ED830;
extern ModelRenderDesc D_801D5790;
extern ModelRenderDesc D_801D57A0;
extern SVECTOR D_801D57B0;
extern VECTOR D_801D57B8;
extern MATRIX D_801D57C8;
extern ModelRenderDesc D_801D57E8;

typedef union {
    s32 Value;
    struct {
        s16 Angle;
        u8 Index;
        u8 pad;
    } Fields;
} NightSortEntry;
extern NightSortEntry D_801EFC38[];

extern u8 D_8015190F;
extern u8 D_801518F6;
extern u8 D_801517F0[];
extern CVECTOR D_800F5B70;

static void func_801B0000(void) {
    D_801ED820 = g_dbIndex == 0 ? D_801D5820 : D_801E1820;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801ED824 = -1;
    }
}

EffectModel* func_801B0054(s32 targetMask, s32 callbackArg) {
    func_801B289C(targetMask, callbackArg);
    return &D_801D4384;
}

static s32 func_801B007C(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B0158(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

static void func_801B02D4(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static s16 func_801B03B0(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

NightPrimitive* func_801B0494(NightRenderContext* context, s32* data, s32* primitives) {
    NightPrimitive* record;
    NightUV* uv;
    SVECTOR* vertex;
    s32 x1, y1, z1;
    s32 x2, y2, z2;
    s32 x3, y3, z3;
    u32 swap; // Shared temporary for sorting and the next shade.
    s32 count;
    s32 remainder;
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 z;
    s32 angle;
    u8 previousShade;

    record = (NightPrimitive*)(primitives + 1);
    context->Direction.vx = 0;
    context->Direction.vy = 0;
    context->Direction.vz = -0x1000;
    count = *primitives;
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
        y /= 4; // Dead Y accumulator retained from the target.
        z /= 4;
        context->Radial.vx = x;
        context->Radial.vy = 0;
        context->Radial.vz = z;
        VectorNormal(&context->Radial, &context->Radial);
        angle = func_801B007C(&context->Direction, &context->Radial, &context->Axis);
        if (context->Axis.vy > 0) {
            angle = 0x1000 - angle;
        }
        D_801EFC38[i].Fields.Angle = angle;
        D_801EFC38[i].Fields.Index = i;
        D_801EFC38[i].Fields.pad = 0;
    }
    angle = count;
    for (i = 0; i < angle - 1; i++) {
        for (j = i + 1; j < angle; j++) {
            if (D_801EFC38[i].Fields.Angle > D_801EFC38[j].Fields.Angle) {
                swap = *(u32*)&D_801EFC38[i];
                *(u32*)&D_801EFC38[i] = *(u32*)&D_801EFC38[j];
                *(u32*)&D_801EFC38[j] = swap;
            }
        }
    }
    j = 255;
    record = (NightPrimitive*)(primitives + 1);
    remainder = 256 % angle;
    for (i = 0; i < angle; i++) {
        y = D_801EFC38[i].Fields.Index;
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
        record[y].UV.u0 = record[y].UV.u1 = previousShade;
        record[y].UV.u2 = record[y].UV.u3 = j;
        record[y].UV.v0 = record[y].UV.v2 = 0xFF;
        record[y].UV.v1 = record[y].UV.v3 = 0x80;
    }
    return record;
}

s32 func_801B083C(NightRenderContext* context) {
    s32* data = context->Data + 1;
    s32* primitives = (s32*)((char*)data + context->Data[0]);
    context->Flags = primitives[0] & 0xFFFF0000;
    SetSpadStack(0x1F8003FC);
    func_801B0494(context, data, primitives + 1);
    ResetSpadStack();
    return context->Result;
}

void func_801B08AC(void) {
    Hari1000Data* effect;
    TILE_1* tile;
    s32 depth;
    long interp;
    long flag;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    tile = D_801ED820;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    depth = RotTransPers(&effect->Pos, (long*)&tile->x0, &interp, &flag);
    if (!(flag & 0x60000)) {
        SetTile1(tile);
        tile->r0 = 0xFF;
        tile->g0 = rand();
        tile->b0 = 0;
        AddPrim(&g_cDb->unk70[depth >> 2], tile);
        D_801ED820 = tile + 1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 3) {
            effect->Pos.vx += effect->Velocity.vx;
            effect->Pos.vy += effect->Velocity.vy;
            effect->Pos.vz += effect->Velocity.vz;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 5) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0A08(void) {
    Hari1000Data* effect;
    Hari1000Data* child;
    MATRIX* localMatrix;
    MATRIX* viewMatrix;
    MATRIX* rotationMatrix;
    SVECTOR direction;
    SVECTOR* temporaryVector;
    VECTOR* transformedVector;
    s16 scaleFactor;
    s16 scale;
    s32 flag;
    s32 angleIndex;
    s32 angle;

    localMatrix = (MATRIX*)0x1F800000;
    viewMatrix = (MATRIX*)0x1F800020;
    rotationMatrix = (MATRIX*)0x1F800040;
    temporaryVector = (SVECTOR*)0x1F800060;
    transformedVector = (VECTOR*)0x1F800068;
    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    scaleFactor = effect->Scale;
    D_801D57B8.vx = D_801D57B8.vy = D_801D57B8.vz = scaleFactor;
    scale = (effect->Scale << 12) / 2560;
    D_801D57C8.m[0][0] = D_801D57C8.m[1][1] = D_801D57C8.m[2][2] = scale;
    direction.vx = -effect->Velocity.vx;
    direction.vy = -effect->Velocity.vy;
    direction.vz = -effect->Velocity.vz;
    BattleMatrixFromDirection(&direction, localMatrix);
    localMatrix->t[0] = effect->Pos.vx;
    localMatrix->t[1] = effect->Pos.vy;
    localMatrix->t[2] = effect->Pos.vz;
    ScaleMatrix(localMatrix, &D_801D57B8);
    CompMatrix(&g_BattleWorldView.m, localMatrix, viewMatrix);
    SetRotMatrix(viewMatrix);
    SetTransMatrix(viewMatrix);
    D_801ED820 = func_800D29D4(&D_801D57A0, g_cDb->unk70, 0xC, D_801ED820);
    RotMatrixYXZ(&D_801D57B0, rotationMatrix);
    CompMatrix(viewMatrix, rotationMatrix, rotationMatrix);
    SetRotMatrix(rotationMatrix);
    D_801ED820 = func_800D29D4(&D_801D5790, g_cDb->unk70, 0xC, D_801ED820);
    D_801D57C8.t[0] = effect->Pos.vx;
    D_801D57C8.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801D57C8, viewMatrix);
    SetRotMatrix(viewMatrix);
    SetTransMatrix(viewMatrix);
    D_801ED820 = func_800D29D4(&D_801D57E8, g_cDb->unk4078, 1, D_801ED820);
    if (D_80062D98 == 0) {
        SetRotMatrix(localMatrix);
        SetTransMatrix(localMatrix);
        angleIndex = 0;
        do {
            angle = (angleIndex << 12) + (rand() % 4096);
            temporaryVector->vx = (u32)(rsin(angle) * 0x7D) >> 9;
            temporaryVector->vy = (rcos(angle) * 0x3E8) >> 12;
            temporaryVector->vz = rand() % 1000;
            RotTrans(temporaryVector, transformedVector, &flag);
            child = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B08AC)];
            angleIndex++;
            child->Pos.vx = transformedVector->vx;
            child->Pos.vy = transformedVector->vy;
            child->Pos.vz = transformedVector->vz;
            temporaryVector->vz = 0;
            ApplyRotMatrix(temporaryVector, transformedVector);
            child->Velocity.vx = -transformedVector->vx / 3;
            child->Velocity.vy = -transformedVector->vy / 3;
            child->Velocity.vz = -transformedVector->vz / 3;
        } while (angleIndex <= 0);
        D_801D57A0.uvOffset ^= 0x80;
        D_801D57B0.vx += 0x80;
        D_801D57B0.vy += 0x100;
        D_801D57B0.vz += 0x180;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 6) {
            effect->StartFrame = -1;
        }
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
    }
}

static void func_801B0EA8(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D5800[0] = effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, 0x2500, 0);
    desc = (SpriteRenderDesc*)((u8*)D_801D5800 - 8);
    D_801ED820 = func_800D4D90(desc, g_cDb->unk70, 12, D_801ED820);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D2A2C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0F6C(void) {
    NightRainData* effect;
    NightRainParticle* particles;
    NightRainParticle* particle;
    u16* frameAddress;
    s32 i;
    s32 particleIndex;
    s32 radius;
    s32 diameter;
    s32 rotation;
    s32 randomValue;
    s32 adjustedAngle;
    s32 animationFrame;

    i = 0;
    effect = (NightRainData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    particles = &D_801ED838[effect->ParticleGroup * 64];
    frameAddress = &D_801D580C;
    do {
        if (particles[i].StartFrame != 0) {
            animationFrame = (u16)particles[i].AnimationFrame;
            *frameAddress = animationFrame;
            rotation = particles[i].Rotation;
            BattleSetBillboardMatrix(&particles[i].Pos, (s16)rotation, -((rotation << 16) >> 19));
            D_801ED820 = func_800D4D90((SpriteRenderDesc*)((u8*)frameAddress - 8), g_cDb->unk70, 12, D_801ED820);
            if (D_80062D98 == 0) {
                animationFrame = particles[i].AnimationFrame;
                if (animationFrame >= 7) {
                    particles[i].StartFrame = 0;
                }
                animationFrame = (u16)particles[i].AnimationFrame;
                particles[i].AnimationFrame = animationFrame + 1;
            }
        }
        i++;
    } while (i < 64);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 16) {
            effect->StartFrame = -1;
        }
        if (effect->AnimationFrame < 6) {
            radius = effect->SpawnRadius;
            diameter = radius * 2;
            i = 0;
            while (i < 2) {
                for (particleIndex = 0; particleIndex < 64; particleIndex++) {
                    if (particles[particleIndex].StartFrame == 0) {
                        break;
                    }
                }
                if (particleIndex >= 64) {
                    break;
                }
                particle = (NightRainParticle*)((particleIndex * sizeof(NightRainParticle)) + (s32)particles);
                particle->StartFrame = 1;
                particle->AnimationFrame = 0;
                particle->Pos.vx = (u16)effect->HorizontalRange + (rand() % diameter - radius);
                particle->Pos.vy = (u16)effect->VerticalRange - (rand() % radius);
                particle->Pos.vz = (u16)effect->Pos.vx + (rand() % diameter - radius);
                randomValue = rand();
                adjustedAngle = randomValue;
                if (randomValue < 0) {
                    adjustedAngle = randomValue + 0x7FF;
                }
                i++;
                particle->Rotation = (randomValue - ((adjustedAngle >> 11) << 11)) + 0x2000;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1238(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    ModelRenderDesc* desc;

    rotation.vx = 0;
    effect = (Lv5DeathData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vy = effect->Scale;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = *(s16*)&effect->BillboardScale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801D2E64;
    desc->flags = 8;
    desc->color = 0x80;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= 8) {
        desc->color = 0x80 - ((effect->AnimationFrame - 8) * 0x10);
    }
    D_801ED820 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801ED820);
    if (effect->AnimationFrame >= 0x10) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Scale += effect->u.TargetIndex;
        effect->BillboardScale += effect->unk1A;
        effect->unk1A -= (s16)effect->unk1A >> 2;
        effect->u.TargetIndex -= (s16)effect->u.TargetIndex / 5;
        effect->AnimationFrame++;
    }
}

void func_801B1420(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    ModelRenderDesc* desc;

    rotation.vx = 0;
    effect = (Lv5DeathData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vy = effect->Scale;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = *(s16*)&effect->BillboardScale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801D33C0;
    desc->flags = 8;
    desc->color = 0x80;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= 8) {
        desc->color = 0x80 - ((effect->AnimationFrame - 8) * 0x10);
    }
    D_801ED820 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801ED820);
    if (effect->AnimationFrame >= 0x10) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Scale += effect->u.TargetIndex;
        effect->BillboardScale += effect->unk1A;
        effect->unk1A -= (s16)effect->unk1A >> 2;
        effect->u.TargetIndex -= (s16)effect->u.TargetIndex / 5;
        effect->AnimationFrame++;
    }
}

void func_801B1608(void) {
    s16 rotation[3];
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    ModelRenderDesc* desc;
    s32 frame;

    effect = (Lv5DeathData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rotation[0] = 0;
    rotation[1] = 0;
    rotation[2] = 0;
    RotMatrix((SVECTOR*)rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = (s16)effect->BillboardScale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801D3614;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    frame = effect->AnimationFrame;
    if (frame >= 4) {
        desc->color = (frame - 4) << 9;
    }
    SetFarColor(0, 0, 0);
    D_801ED820 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801ED820);
    if (effect->AnimationFrame >= 0xC) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->BillboardScale += effect->unk1A;
        effect->AnimationFrame++;
    }
}

void func_801B179C(void) {
    s32 unused[14]; // 56 bytes of frame that the function never uses
    ModelRenderDesc* desc;
    Lv5DeathData* effect;
    s16 animFrame;

    effect = (Lv5DeathData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, (s16)effect->BillboardScale, -0x240);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801D38A8;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    animFrame = effect->AnimationFrame;
    if (animFrame < 6) {
        desc->color = 0x1000 - (animFrame * 0x2AA);
    } else if (animFrame >= 0x11) {
        desc->color = (animFrame - 0x11) * 409;
    } else {
        desc->color = 0;
    }
    SetFarColor(0, 0, 0);
    D_801ED820 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801ED820);
    if (effect->AnimationFrame >= 0x1B) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 8) {
            effect->BillboardScale -= effect->unk1A;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1940(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    ModelRenderDesc* desc;
    s16 color;

    rotation.vx = 0;
    effect = (Lv5DeathData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vy = effect->Scale;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vz = effect->HeightOffset;
    scale.vy = effect->SpawnIndex;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801D2AF0;
    desc->flags = 0x28;
    desc->uvOffset = 0;
    desc->color = color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= 0xC) {
        desc->color = color - ((effect->AnimationFrame - 0xC) * 0x10);
    }
    D_801ED820 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801ED820);
    if (effect->AnimationFrame >= 0x14) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Scale += effect->u.TargetIndex;
        effect->u.TargetIndex -= (s16)effect->u.TargetIndex >> 6;
        effect->HeightOffset += effect->HeightOffsetStep;
        if (effect->AnimationFrame < 9) {
            effect->SpawnIndex = (u16)effect->SpawnIndex + effect->unk16;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1B24(void) {
    Lv5DeathData* effect;
    s8* frameByte;
    s32 angle;

    effect = (Lv5DeathData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frameByte = &D_801D5814;
    *frameByte = effect->AnimationFrame * 32;
    angle = effect->BillboardScale;
    BattleSetBillboardMatrix(&effect->Pos, (s16)angle, -((s32)(angle << 0x10) >> 0x13));
    D_801ED820 = BattleEffectSpriteAdd((BattleSpriteDesc*)(frameByte - 4), (u32**)g_cDb->unk70, 0xC, D_801ED820);
    if (effect->AnimationFrame >= 7) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        u16 y = effect->Pos.vy + effect->unk1A;
        u16 frame = effect->AnimationFrame + 1;
        effect->Pos.vy = y;
        effect->unk1A -= (s16)effect->unk1A >> 4;
        effect->AnimationFrame = frame;
    }
}

void func_801B1C14(void) {
    BarrierData* spawned;
    BarrierData* initialSpawn;
    BarrierData* effect;
    BarrierData* effectSlots;
    s16 verticalStep;
    s16 faceIndex;
    s32 halfAngleScale;
    s32 scaledFacing;
    s32 angleScale;
    s32 firstOffsetRandom;
    s32 secondDepthRandom;
    s32 secondOffsetRandom;
    s32 firstRandom;
    s32 firstRoundedRandom;
    s32 secondRoundedRandom;
    u16 firstScale;
    u16 secondScale;

    if (D_80062D98 == 0) {
        effectSlots = g_BattleEffectSlots;
        effect = &effectSlots[g_BattleEffectCursor];
        verticalStep = *(s16*)((char*)effect + 0x1C);
        if (verticalStep < effect->Pos.vy) {
            *(s16*)((char*)effect + 0x1C) = verticalStep + 1;
            return;
        }
        if (effect->AnimationFrame == 0) {
            initialSpawn = &effectSlots[BattleEffectRegister(func_801B0A08)];
            *(SVECTOR*)&initialSpawn->TargetIndex = D_801ED830;
            initialSpawn->Pos.vz = (effect->TargetIndex - initialSpawn->TargetIndex) / 6;
            initialSpawn->Pos.pad = (effect->unk6 - initialSpawn->unk6) / 6;
            initialSpawn->Rot.vx = (effect->Pos.vx - initialSpawn->Pos.vx) / 6;
            *(s16*)((char*)initialSpawn + 0x1C) = (s16)effect->FaceIndex;
        }
        if (effect->AnimationFrame == 5) {
            faceIndex = (s16)effect->FaceIndex;
            scaledFacing = faceIndex * 2;
            scaledFacing += faceIndex;
            scaledFacing <<= 2;
            scaledFacing -= faceIndex;
            scaledFacing <<= 4;
            scaledFacing -= faceIndex;
            scaledFacing <<= 2;
            angleScale = scaledFacing / 2560;
            halfAngleScale = angleScale >> 1;
            angleScale += halfAngleScale;
            spawned = &effectSlots[BattleEffectRegister(func_801B1238)];
            *(SVECTOR*)&spawned->TargetIndex = *(SVECTOR*)&effect->TargetIndex;
            firstRoundedRandom = rand();
            firstRandom = firstRoundedRandom;
            if (firstRandom < 0) {
                firstRoundedRandom = firstRandom + 0xFFF;
            }
            spawned->Pos.vz = firstRandom - ((firstRoundedRandom >> 0xC) << 0xC);
            firstOffsetRandom = rand();
            spawned->FaceIndex = 0;
            spawned->Pos.pad = firstOffsetRandom % 240 + 0x12C;
            firstScale = (angleScale << 0xC) / 1200;
            *(u16*)((char*)spawned + 0x1A) = firstScale;
            spawned = &effectSlots[BattleEffectRegister(func_801B1420)];
            *(SVECTOR*)&spawned->TargetIndex = *(SVECTOR*)&effect->TargetIndex;
            secondDepthRandom = rand();
            secondRoundedRandom = secondDepthRandom;
            if (secondDepthRandom < 0) {
                secondRoundedRandom += 0xFFF;
            }
            secondRoundedRandom >>= 0xC;
            spawned->Pos.vz = secondDepthRandom - (secondRoundedRandom << 0xC);
            secondOffsetRandom = rand();
            spawned->FaceIndex = 0;
            *(u16*)((char*)spawned + 0x1A) = firstScale;
            spawned->Pos.pad = -(secondOffsetRandom % 240 + 0x12C);
            spawned = &effectSlots[BattleEffectRegister(func_801B1608)];
            *(SVECTOR*)&spawned->TargetIndex = *(SVECTOR*)&effect->TargetIndex;
            secondScale = (angleScale << 0xC) / 2100;
            *(u16*)((char*)spawned + 0x1A) = secondScale;
            spawned->FaceIndex = secondScale;
            BattleAkaoCommand(0x20, BattlePositionToStereoPan((SVECTOR*)&effect->TargetIndex), 0xFA);
        }
        if (effect->AnimationFrame == 7) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0F6C)];
            *(SVECTOR*)&spawned->TargetIndex = *(SVECTOR*)&effect->TargetIndex;
            spawned->FaceIndex = (u16)((s16)effect->FaceIndex / 2);
            *(s16*)((char*)spawned + 0x1C) = (s16)(u16)effect->Pos.vz;
        }
        if (effect->AnimationFrame >= ((effect->Pos.vz * 3) + 0x14)) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2048(void) {
    Lv5DeathData* effect;
    Lv5DeathData* child;
    BarrierData* effectSlots;
    s16* event;
    u16* animationFrame;
    s16 intensity;
    s16 frame;
    s16 scale;
    s32 radius;
    s32 diameter;
    s32 actorOffset;
    s32 i;
    s32 heightRandom;
    s32 delayRandom;
    s32 jitter;
    s32 target;
    s32 baseCoordinate;
    s32 xRandom;
    s32 zRandom;

    if (D_80062D98 == 0) {
        effectSlots = g_BattleEffectSlots;
        effect = (Lv5DeathData*)&effectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 1) {
            i = D_801ED830.pad + 0x120;
            child = (Lv5DeathData*)&effectSlots[BattleEffectRegister(func_801B1940)];
            child->Pos = D_801ED830;
            scale = (i << 12) / 750;
            child->HeightOffset = scale;
            child->Pos.vy = 0;
            child->Scale = 0;
            child->SpawnIndex = 0;
            child->u.TargetIndex = -0x120;
            child->HeightOffsetStep = scale / 9;
            child->unk16 = (s16)(child->HeightOffset / 9) * 2;
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x21B);
        }
        if (effect->AnimationFrame == 25) {
            BattleGetPartPosition(D_801ED82C, *(&D_8015190F + D_801ED82C * 0xB9C), &D_801ED830);
            for (i = 0; i < 8; i++) {
                child = (Lv5DeathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1B24)];
                child->Pos = D_801ED830;
                xRandom = rand();
                baseCoordinate = (u16)child->Pos.vx;
                baseCoordinate -= 200;
                baseCoordinate += xRandom % 400;
                child->Pos.vx = baseCoordinate;
                zRandom = rand();
                baseCoordinate = (u16)child->Pos.vz;
                baseCoordinate -= 200;
                baseCoordinate += zRandom % 400;
                child->Pos.vz = baseCoordinate;
                D_801ED830.vy = (u16)D_801ED830.vy + (rand() % 60 + (i * 4 + 150));
                child->BillboardScale = 0x2000 - (i << 9);
                child->unk1A = rand() % 30 + (i + 80);
            }
            BattleAkaoCommand(0x29, BattlePositionToStereoPan(&effect->Pos), 0x30);
        }
        if (effect->AnimationFrame == 28) {
            i = D_801ED830.pad + 0x240;
            child = (Lv5DeathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B179C)];
            BattleGetPartPosition(D_801ED82C, *(&D_8015190F + D_801ED82C * 0xB9C), &child->Pos);
            target = i * 8;
            child->BillboardScale = (i << 15) / 1000;
            child->unk1A = ((target - i) << 12) / 8000;
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x188);
        }
        if (effect->AnimationFrame == 40) {
            BattleGetPartPosition(D_801ED82C, *(&D_8015190F + D_801ED82C * 0xB9C), &D_801ED830);
            for (i = 0; i < 8; i++) {
                target = D_801517F0[i];
                if (target == 0xFF) {
                    break;
                }
                child = (Lv5DeathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1C14)];
                actorOffset = target * 0xB9C;
                BattleGetPartPosition(target, *(&D_8015190F + actorOffset), &child->Pos);
                radius = *(s16*)(&D_801518F6 + actorOffset) + 0x120;
                if (radius > 1900) {
                    radius = 1900;
                }
                diameter = radius * 2;
                jitter = rand() % diameter;
                child->Pos.vy = 0;
                child->Pos.vx = (u16)child->Pos.vx + (jitter - radius);
                child->Pos.vz = (u16)child->Pos.vz + (rand() % diameter - radius);
                heightRandom = rand();
                child->Scale = i;
                child->u.TargetIndex = target;
                child->Pos.pad = heightRandom % 9 + (i >> 1) + 1;
                delayRandom = rand();
                child->u1C.Delay = 0;
                child->BillboardScale = delayRandom % 768 + 0x500;
            }
        }
        frame = effect->AnimationFrame;
        if (frame < 16) {
            D_800F5B70.r = 0x54;
            D_800F5B70.g = 0x1C;
            D_800F5B70.b = 4;
            intensity = effect->AnimationFrame * 0x90;
        } else {
            intensity = 0x900;
            if (frame >= 67) {
                intensity = 0x900 - (frame - 67) * 0x120;
            }
        }
        if ((s16)(u16)effect->AnimationFrame >= 50 && (s16)(effect->AnimationFrame % 3) == 0) {
            i = D_801517F0[effect->u1C.TargetCursor];
            if (i != 0xFF) {
                event = BattleEventQueuePush(0xA);
                event[0] = i;
                event[8] = (u16)effect->u1C.TargetCursor;
                effect->u1C.TargetCursor = (u16)effect->u1C.TargetCursor + 1;
            }
        }
        if (effect->AnimationFrame >= 75) {
            intensity = 0;
            effect->StartFrame = -1;
        }
        D_800F5B74 = intensity;
        animationFrame = (u16*)&effect->AnimationFrame;
        (*animationFrame)++;
    }
}

void func_801B27A4(void) {
    s32 unused[2];
    s32 slot;

    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    BattleGetPartPosition(D_801ED82C, *(u8*)(&D_8015190F + D_801ED82C * 0xB9C), &D_801ED830);
    D_801ED830.pad = *(u16*)(&D_801518F6 + D_801ED82C * 0xB9C);
    slot = BattleEffectRegister(func_801B2048);
    *(s16*)&g_BattleEffectSlots[slot].pad1A[2] = 0;
    ((NightRenderContext*)0x1F800000)->Data = &D_801D2AF0;
    func_801B083C((NightRenderContext*)0x1F800000);
}

void func_801B289C(s32 targetMask, s32 callbackArg) {
    D_801ED824 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B2928, 0, 0, 0);
    BattleEffectRegister(func_801B27A4);
    D_801ED828 = targetMask;
    D_801ED82C = callbackArg;
}
