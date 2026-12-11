//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    u16 Rotation;
    char pad0E[10];
    s16 Scale;
    s16 Fade;
    char pad1C[4];
} SparkBurstData;

void func_801B2200(s32 targetMask, s32 callbackArg);
void func_801B2014(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ char pad10[8];
    /* 0x18 */ s16 unk18;
    /* 0x1A */ u8 Fade;
    /* 0x1B */ char pad1B;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ char pad1E[2];
} Lv5DeathData; // size:0x20

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[12];
    /* 0x18 */ u16 Scale;
    /* 0x1A */ u16 ScaleSpeed;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ char pad1E[2];
} SparkModelData; // size:0x20
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos; // pad holds the movement speed
    SVECTOR Direction;
    s32 unk14;
    s16 Radius;
    s16 RadiusStep;
    s16 Duration;
    s16 unk1E;
} SparkArcData;

typedef struct {
    u8 bytes[8];
} SparkVectorBlock;

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    u8 pad0C[12];
    s16 Width;
    s16 Height;
    s32 unk1C;
} SparkControllerData;

extern CVECTOR D_800F5B70;
extern SVECTOR D_801E39CC[];
extern SVECTOR D_801E3A1C[];

extern SVECTOR g_BattleCameraPos;
extern VECTOR D_801CB940;
extern VECTOR D_801CB950;
extern u16 D_801CB98C;
extern u16 D_801CB998;
extern SVECTOR D_801E39C4;
extern s32 D_801CADC8;

extern SpriteRenderDesc D_801CB9A8;
extern u16 D_801CB9A4;
extern CVECTOR D_801CB9A0;
extern void* D_801E39B4;
extern char D_801CB9B4[];
extern char D_801D79B4[];
extern Lv5DeathData* D_801E39B8;
extern s32 D_801E39BC;
extern s32 D_801E39C0;
extern u_long D_801B228C[];
extern Lv5DeathData g_BattleEffectSlots[];

static void func_801B0000(void) {
    D_801E39B4 = g_dbIndex == 0 ? D_801CB9B4 : D_801D79B4;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801E39B8 = -1;
    }
}

static s32 func_801B0054(s32 targetMask, s32 callbackArg) {
    func_801B2200(targetMask, callbackArg);
    return 0;
}

static s32 func_801B0078(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B0154(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

static void func_801B02D0(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static s16 func_801B03AC(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

extern s32 D_801CB384;
extern s32 D_801CB970[];

void func_801B0490(void) {
    Lv5DeathData* effect;
    s32 product;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    product = effect->unk18 * D_801CB970[effect->unk1C];
    BattleSetBillboardMatrix(&effect->Pos, (product << 4) >> 16, -(product >> 16));

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801CB384;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    D_801E39B4 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E39B4);

    if (effect->AnimationFrame >= 4) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->unk1C++;
        effect->AnimationFrame++;
    }
}

void func_801B05AC(void) {
    SparkModelData* effect;
    ModelRenderDesc* desc;
    s32 frame;

    effect = (SparkModelData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, (s16)effect->Scale, -((s16)effect->Scale >> 2));

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801CADC8;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    frame = effect->AnimationFrame;
    if (frame >= 4) {
        desc->color = (frame - 4) << 10;
    }
    SetFarColor(0, 0, 0);
    D_801E39B4 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E39B4);

    if (effect->AnimationFrame >= 8) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Scale += effect->ScaleSpeed;
        effect->AnimationFrame++;
        effect->ScaleSpeed -= (s16)effect->ScaleSpeed / 3;
    }
}

void func_801B0700(void) {
    SVECTOR position;
    VECTOR axis;
    MATRIX matrix;
    s32 p;
    s32 flag;
    SparkArcData* effect;
    POLY_G3* poly;
    s32 depth;
    s32 scale;
    s32 dx;
    s32 dy;
    s32 dz;

    effect = (SparkArcData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    *(SparkVectorBlock*)&position = *(SparkVectorBlock*)&effect->Pos;
    scale = effect->Radius;
    position.vx += (scale * effect->Direction.vx) >> 12;
    position.vy += (scale * effect->Direction.vy) >> 12;
    position.vz += (scale * effect->Direction.vz) >> 12;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    poly = D_801E39B4;
    depth =
        RotAverage3(&D_801E39C4, &position, &effect->Pos, (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, &p, &flag);
    if (depth > 0) {
        *(u32*)&poly->r0 = 0xA0A0A0;
        *(u32*)&poly->r2 = *(u32*)&poly->r1 = 0x040404;
        setlen(poly, 6);
        setcode(poly, 0x32);
        addPrim(&g_cDb->unk70[depth >> 2], poly);
        poly++;
    }
    D_801E39B4 = poly;
    if (effect->AnimationFrame >= effect->Duration) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < effect->Duration >> 1) {
            effect->Radius += (u16)effect->RadiusStep;
        } else {
            effect->Radius -= (u16)effect->RadiusStep;
        }
        axis.vx = effect->Pos.vx - D_801E39C4.vx;
        axis.vy = effect->Pos.vy - D_801E39C4.vy;
        axis.vz = effect->Pos.vz - D_801E39C4.vz;
        VectorNormal(&axis, &axis);
        scale = effect->Pos.pad;
        dx = (scale * effect->Direction.vx) >> 12;
        dy = (scale * effect->Direction.vy) >> 12;
        dz = (scale * effect->Direction.vz) >> 12;
        effect->Pos.vx += dx;
        effect->Pos.vy += dy;
        effect->Pos.vz += dz;
        func_801B0154(rand() % 50 + 24, &matrix, &axis);
        ApplyMatrixSV(&matrix, &effect->Direction, &effect->Direction);
        effect->AnimationFrame++;
    }
}

void func_801B0A38(void) {
    SVECTOR rotation;
    SVECTOR closest;
    MATRIX matrix;
    MATRIX alignment;
    VECTOR scale;
    VECTOR horizontal;
    VECTOR direction;
    VECTOR toCamera;
    VECTOR delta;
    Lv5DeathData* effect;
    s32 lengthSquared;
    s32 value;
    s16 frame;
    u16* frameSlot;
    u16* nextFrameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    horizontal.vx = effect->Pos.vx - D_801E39C4.vx;
    horizontal.vy = 0;
    horizontal.vz = effect->Pos.vz - D_801E39C4.vz;
    // VectorNormal returns the squared length despite the SDK header's void declaration.
    lengthSquared = ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&horizontal, &horizontal);
    func_801B0154(func_801B0078(&D_801CB940, &horizontal, &direction), &alignment, &direction);
    direction.vx = effect->Pos.vx - D_801E39C4.vx;
    direction.vy = effect->Pos.vy - D_801E39C4.vy;
    direction.vz = effect->Pos.vz - D_801E39C4.vz;
    VectorNormal(&direction, &direction);
    func_801B0154(func_801B0078(&horizontal, &direction, &toCamera), &matrix, &toCamera);
    MulMatrix2(&matrix, &alignment);
    delta.vx = effect->Pos.vx - D_801E39C4.vx;
    delta.vy = effect->Pos.vy - D_801E39C4.vy;
    delta.vz = effect->Pos.vz - D_801E39C4.vz;
    toCamera.vx = g_BattleCameraPos.vx - D_801E39C4.vx;
    toCamera.vy = g_BattleCameraPos.vy - D_801E39C4.vy;
    toCamera.vz = g_BattleCameraPos.vz - D_801E39C4.vz;
    value = (delta.vx * toCamera.vx + delta.vy * toCamera.vy + delta.vz * toCamera.vz) >> 12;
    *(SparkVectorBlock*)&closest = *(SparkVectorBlock*)&D_801E39C4;
    closest.vx += (value * direction.vx) >> 12;
    closest.vy += (value * direction.vy) >> 12;
    closest.vz += (value * direction.vz) >> 12;
    toCamera.vx = g_BattleCameraPos.vx - closest.vx;
    toCamera.vy = g_BattleCameraPos.vy - closest.vy;
    toCamera.vz = g_BattleCameraPos.vz - closest.vz;
    VectorNormal(&toCamera, &toCamera);
    value = func_801B0078(&D_801CB950, &toCamera, &delta);
    OuterProduct12(&direction, &toCamera, &delta);
    if (delta.vy > 0) {
        value = -value;
    }
    rotation.vx = 0x400;
    rotation.vy = 0;
    rotation.vz = value;
    RotMatrixZYX(&rotation, &matrix);
    matrix.t[0] = D_801E39C4.vx;
    matrix.t[1] = D_801E39C4.vy;
    matrix.t[2] = D_801E39C4.vz;
    MulMatrix2(&alignment, &matrix);
    value = SquareRoot0(lengthSquared) * 2;
    scale.vy = value + value / 3;
    scale.vx = scale.vz = effect->unk18;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    frame = effect->AnimationFrame;
    if (frame < 4) {
        frameSlot = &D_801CB98C;
        *frameSlot = frame;
        D_801E39B4 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 12, D_801E39B4);
    } else {
        nextFrameSlot = &D_801CB998;
        *nextFrameSlot = frame - 4;
        D_801E39B4 = func_800D4D90((SpriteRenderDesc*)((u8*)nextFrameSlot - 8), g_cDb->unk70, 12, D_801E39B4);
    }
    if (effect->AnimationFrame >= 8) {
        effect->StartFrame = -1;
    }
    if (!D_80062D98) {
        effect->AnimationFrame++;
    }
}

void func_801B0E70(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    u16* frameSlot;
    u8 value;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = &D_801CB9A4;
    *frameSlot = effect->AnimationFrame;
    value = effect->Fade;
    rotation.vx = 0;
    D_801CB9A0.b = value;
    D_801CB9A0.g = value;
    D_801CB9A0.r = value;
    rotation.vy = effect->Scale;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    scale.vx = scale.vy = scale.vz = effect->unk18;
    ScaleMatrix(&matrix, &scale);
    BattleSetMatrixPosition(&effect->Pos, -(effect->unk18 >> 1), &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801E39B4 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)g_cDb->unk70, 12, D_801E39B4);
    if (effect->AnimationFrame >= 3) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B0FAC(void) {
    Lv5DeathData* effect;
    u16* frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = &D_801CB9A8.frameIndex;
    *frame = effect->AnimationFrame;
    D_801CB9A8.color.r = D_801CB9A8.color.g = D_801CB9A8.color.b = effect->Fade;
    BattleSetBillboardMatrix(&effect->Pos, effect->unk18, -(effect->unk18 >> 2));
    D_801E39B4 = func_800D4D90((SpriteRenderDesc*)((u8*)frame - 8), g_cDb->unk70, 12, D_801E39B4);
    if (effect->AnimationFrame >= 7) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B1098(s32 unusedArg, s32 count) {
    SparkBurstData* effect;
    s16 modelRadius;
    s32 radius;
    s32 diameter;
    s32 smallScale;
    s32 largeScale;
    s32 i;

    BattleGetPartPosition(D_801E39C0, g_BattleModels[D_801E39C0].boneIndices[0], &D_801E39C4);
    modelRadius = g_BattleModels[D_801E39C0].collisionRadius;
    D_801E39C4.pad = modelRadius;
    radius = D_801E39C4.pad;
    diameter = radius * 2;
    smallScale = (radius << 12) / 430;
    largeScale = (radius << 12) / 350;
    for (i = 0; i < count; i++) {
        effect = (SparkBurstData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0E70)];
        *(SVECTOR*)&effect->Pos = D_801E39C4;
        effect->Pos.vx = (u16)effect->Pos.vx + (rand() % diameter - radius);
        effect->Pos.vy = (u16)effect->Pos.vy + (rand() % diameter - radius);
        effect->Pos.vz = (u16)effect->Pos.vz + (rand() % diameter - radius);
        effect->Rotation = (rand() % 2) << 11;
        effect->Scale = (smallScale * (rand() % 3584 + 0x500)) >> 12;
        effect->Fade = rand() % 64 + 80;
    }
    radius += 144;
    diameter = radius * 2;
    for (i = 0; i < count >> 1; i++) {
        effect = (SparkBurstData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0FAC)];
        *(SVECTOR*)&effect->Pos = D_801E39C4;
        effect->Pos.vx = (u16)effect->Pos.vx + (rand() % diameter - radius);
        effect->Pos.vy = (u16)effect->Pos.vy + (rand() % diameter - radius);
        effect->Pos.vz = (u16)effect->Pos.vz + (rand() % diameter - radius);
        effect->Scale = (largeScale * (rand() % 3072 + 0x500)) >> 12;
        effect->Fade = rand() % 80 + 64;
    }
}

void func_801B1508(void) {
    VECTOR direction;
    VECTOR axis;
    MATRIX matrix;
    SparkControllerData* effect;
    SparkArcData* particle;
    s32 width;
    s32 height;
    s32 span;
    s32 multiplier;
    u32 frame;
    s32 i;
    s32 fade;
    s16* intensity = &D_800F5B74;

    if (D_80062D98 == 0) {
        effect = (SparkControllerData*)&g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame < 16) {
            if ((s16)(effect->AnimationFrame % 3) == 1) {
                func_801B1098((s32)effect, 1);
            }
        } else if (effect->AnimationFrame < 25) {
            if (effect->AnimationFrame & 1) {
                func_801B1098((s32)effect, 1);
            }
        } else if (effect->AnimationFrame < 38) {
            func_801B1098((s32)effect, 1);
        } else if (effect->AnimationFrame < 63) {
            func_801B1098((s32)effect, 2);
        } else if (effect->AnimationFrame < 65) {
            func_801B1098((s32)effect, 1);
        } else if (effect->AnimationFrame < 80) {
            if (effect->AnimationFrame & 1) {
                func_801B1098((s32)effect, 1);
            }
        } else if ((s16)(effect->AnimationFrame % 3) == 1) {
            func_801B1098((s32)effect, 1);
        }
        if (effect->AnimationFrame == 6) {
            BattleAkaoCommand(0x28, BattlePositionToStereoPan(&D_801E39C4), 0x183);
        } else if (effect->AnimationFrame == 38) {
            BattleAkaoCommand(0x29, 0x40, 0x176);
        } else if (effect->AnimationFrame == 65) {
            BattleAkaoCommand(0x28, BattlePositionToStereoPan(&D_801E39C4), 0);
        }
        frame = (u16)effect->AnimationFrame;
        if ((u32)(frame - 37) < 20) {
            i = ((s16)frame + 1) / 4;
            if ((s16)frame + 1 == i * 4) {
                particle = (SparkArcData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B05AC)];
                particle->Pos = D_801E39C4;
                particle->Radius = 0;
                ((SparkModelData*)particle)->ScaleSpeed = (D_801E39C4.pad << 12) / 900;
            }
        }
        // Keep the frame offset unsigned before wrapping it to 16 bits.
        if ((u16)((u16)effect->AnimationFrame + 0xFFD8) < 16U) {
            width = effect->Width;
            height = effect->Height;
            span = width * 2;
            particle = (SparkArcData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0A38)];
            particle->Pos = effect->Pos;
            particle->Pos.vx += rand() % span - width;
            particle->Pos.vy += rand() % (height * 2) - height;
            width = (width / 3) * 2;
            span = width * 2;
            particle->Pos.vz += rand() % span - width;
            width = 0x1800;
            span = rand() % 4608 + 0xE00;
            particle->Radius = (span * width) >> 12;
            if ((u16)((u16)effect->AnimationFrame + 0xFFD8) < 16U) {
                width = effect->Width;
                height = effect->Height;
                span = width * 2;
                particle = (SparkArcData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0700)];
                particle->Pos = effect->Pos;
                particle->Pos.vx += rand() % span - width;
                particle->Pos.vy += rand() % (height * 2) - height;
                width = (width / 3) * 2;
                span = width * 2;
                particle->Pos.vz += rand() % span - width;
                particle->Pos.pad = rand() % 32 + 16;
                direction.vx = particle->Pos.vx - D_801E39C4.vx;
                direction.vy = particle->Pos.vy - D_801E39C4.vy;
                direction.vz = particle->Pos.vz - D_801E39C4.vz;
                width = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&direction, &direction)) / 3;
                particle->Pos.vx += (width * direction.vx) >> 12;
                particle->Pos.vy += (width * direction.vy) >> 12;
                particle->Pos.vz += (width * direction.vz) >> 12;
                particle->Radius = 8;
                particle->RadiusStep = (rand() % 420 + 240) * 2;
                direction.vx = -particle->Pos.vy - particle->Pos.vz;
                direction.vy = particle->Pos.vx - particle->Pos.vz;
                direction.vz = particle->Pos.vx + particle->Pos.vy;
                VectorNormal(&direction, &direction);
                // The original passes the separate, uninitialized stack vector here.
                width = rand() % 4096;
                func_801B0154(width, &matrix, &axis);
                ApplyMatrixLV(&matrix, &direction, &direction);
                particle->Direction.vx = direction.vx;
                particle->Direction.vy = direction.vy;
                particle->Direction.vz = direction.vz;
                particle->Duration = rand() % 8 + 10;
                particle->RadiusStep = particle->RadiusStep / particle->Duration;
            }
        }
        multiplier = 0x1CCC;
        if ((u32)((u16)effect->AnimationFrame - 42) < 19) {
            width = effect->Width;
            height = effect->Height;
            span = width * 2;
            for (i = 0; i < 2; i++) {
                particle = (SparkArcData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0490)];
                particle->Pos = effect->Pos;
                particle->Pos.vx += rand() % span - width;
                particle->Pos.vy += rand() % (height * 2) - height;
                particle->Pos.vz += rand() % span - width;
                particle->Radius = (multiplier * (rand() % 4096 + 0x200)) >> 12;
                particle->Duration = 0;
            }
            width = 32;
            for (i = 0; i < 10; i++) {
                if ((1 << i) & D_801E39BC) {
                    if (D_801E3A1C[i].pad & 1) {
                        span = width;
                    } else {
                        span = -width;
                    }
                    if (D_801E3A1C[i].vx & 1) {
                        span = -span;
                    }
                    g_BattleModels[i].rootTrans.vx = D_801E39CC[i].vx + span;
                    D_801E3A1C[i].pad++;
                }
            }
        }
        if (effect->AnimationFrame < 8) {
            D_800F5B70.b = 0;
            D_800F5B70.g = 0;
            D_800F5B70.r = 0;
            fade = effect->AnimationFrame * 0x140;
        } else if (effect->AnimationFrame < 72) {
            fade = 0xA00;
        } else {
            fade = 0xA00 - (effect->AnimationFrame - 72) * 0x140;
        }
        if (effect->AnimationFrame == 75) {
            for (i = 0; i < 10; i++) {
                if ((1 << i) & D_801E39BC) {
                    func_800D5774(i);
                }
            }
        }
        if (effect->AnimationFrame >= 80) {
            for (i = 0; i < 10; i++) {
                if ((1 << i) & D_801E39BC) {
                    g_BattleModels[i].rootTrans = D_801E39CC[i];
                }
            }
            fade = 0;
            effect->StartFrame = -1;
        }
        *intensity = fade;
        effect->AnimationFrame++;
    }
}

void func_801B2014(void) {
    SparkModelData* effect;
    s32 i;

    effect = (SparkModelData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleGetPartPosition(D_801E39C0, g_BattleModels[D_801E39C0].boneIndices[0], &D_801E39C4);
    D_801E39C4.pad = g_BattleModels[D_801E39C0].collisionRadius;
    effect = (SparkModelData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1508)];
    BattleEntityGetCenter(D_801E39BC, &effect->Pos);
    effect->Pos.vy = -0x360;
    effect->Scale = 0xD80;
    effect->ScaleSpeed = 0x5A0;
    effect->unk1C = 0;
    for (i = 0; i < 10; i++) {
        if ((1 << i) & D_801E39BC) {
            D_801E39CC[i] = g_BattleModels[i].rootTrans;
            D_801E3A1C[i].vx = rand();
            D_801E3A1C[i].pad = 0;
        }
    }
}

void func_801B2200(s32 targetMask, s32 callbackArg) {
    D_801E39B8 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B228C, 0, 0, 0);
    BattleEffectRegister(func_801B2014);
    D_801E39BC = targetMask;
    D_801E39C0 = callbackArg;
}
