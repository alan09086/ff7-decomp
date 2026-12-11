//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include <libc.h>
#include "magic.h"
#include "../battle/battle.h"

extern SVECTOR g_BattleCameraPos;
extern VECTOR D_801CB72C;
extern s8 D_800F5B70[];
extern s8 D_800F5B71[];
extern s8 D_800F5B72[];

extern VECTOR D_801E374C;
extern MATRIX D_801E375C;

typedef struct {
    s32 unk00;
    s32 perspective;
    s32 depth;
    s32 flags;
    SVECTOR vertex[4];
    s32 offset;
    s32 segments;
    s32 angle;
    s32 shade;
    s32 mode;
} HMoonRenderWork;

void func_801B05E8(HMoonRenderWork* effect);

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
    /* 0x0C */ u16 VelocityX;
    /* 0x0E */ s16 VelocityY;
    /* 0x10 */ u16 VelocityZ;
    /* 0x12 */ char pad12[2];
    /* 0x14 */ s16 Radius;
    /* 0x16 */ s16 Scale;
    /* 0x18 */ char pad18[4];
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ char pad1E[2];
} HMoonRingData;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 VelocityX;
    /* 0x0E */ s16 VelocityY;
    /* 0x10 */ u16 VelocityZ;
    /* 0x12 */ char pad12[2];
    /* 0x14 */ u16 Scale;
    /* 0x16 */ char pad16[10];
} HMoonSpriteData; // size:0x20

typedef struct {
    /* 0x0 */ CVECTOR color;
    /* 0x4 */ u16 frameIndex;
    /* 0x6 */ s16 clutBias;
} HMoonSpriteState;
extern HMoonSpriteState D_801CB718;

extern u_long D_801B11CC[];
extern s32 D_801E3744;
extern s32 D_801E3748;
extern Lv5DeathData g_BattleEffectSlots[];
void func_801B1014(void);
void func_801B0B00(void);
extern EffectModel D_801C93D4;
extern void* D_801E373C;
extern char D_801CB73C[];
extern char D_801D773C[];
extern Lv5DeathData* D_801E3740;

void func_801B1140(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801E373C = g_dbIndex == 0 ? D_801CB73C : D_801D773C;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801E3740 = -1;
    }
}

EffectModel* func_801B0054(s32 targetMask, s32 callbackArg) {
    func_801B1140(targetMask, callbackArg);
    return &D_801C93D4;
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

static void func_801B0494(void) {
    HMoonSpriteData* effect;
    s32 frame;
    u8* color;
    s8 brightness;

    effect = (HMoonSpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    D_801CB718.frameIndex = effect->AnimationFrame;
    frame = effect->AnimationFrame;
    if (frame >= 9) {
        brightness = 0x60 - ((frame - 9) << 4);
    } else {
        brightness = 0x60;
    }
    color = &D_801CB718.color.r;
    *color = D_801CB718.color.g = D_801CB718.color.b = brightness;
    BattleSetBillboardMatrix(&effect->Pos, (s16)effect->Scale, -((s16)effect->Scale >> 3));
    D_801E373C = func_800D4D90((SpriteRenderDesc*)(color - 4), g_cDb->unk70, 12, D_801E373C);
    if (effect->AnimationFrame >= 15) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx = (u16)effect->Pos.vx + effect->VelocityX;
        effect->Pos.vz = (u16)effect->Pos.vz + effect->VelocityZ;
        effect->AnimationFrame++;
        effect->VelocityX = effect->VelocityX - ((s16)effect->VelocityX >> 3);
        effect->VelocityZ = effect->VelocityZ - ((s16)effect->VelocityZ >> 3);
    }
}

void func_801B05E8(HMoonRenderWork* effect) {
    POLY_FT4* prim;
    s32 baseX;
    s32 color;
    s32 secondX;
    s32 angle;
    s32 product;
    s32 offset;
    s32 count;
    s32 value;
    s32 textureBase;
    s32 texBase;

    prim = D_801E373C;
    angle = effect->angle;
    effect->vertex[0].vx = -0x400;
    effect->vertex[0].vy = -0x400;
    effect->vertex[1].vy = -0x400;
    effect->vertex[2].vx = -0x400;
    effect->vertex[0].vz = 0;
    effect->vertex[1].vx = 0x400;
    effect->vertex[1].vz = 0;
    effect->vertex[2].vy = -0x3F8;
    effect->vertex[2].vz = 0;
    effect->vertex[3].vx = 0x400;
    effect->vertex[3].vy = -0x3F8;
    effect->vertex[3].vz = 0;
    color = (effect->shade << 16) | (effect->shade << 8) | effect->shade;
    baseX = effect->vertex[0].vx;
    secondX = effect->vertex[1].vx;
    offset = 0;
    if (effect->offset != 0) {
        value = rsin(angle);
        product = value * effect->offset;
        angle += effect->segments;
        offset = product >> 0xC;
    }
    effect->vertex[0].vx = effect->vertex[0].vx + offset;
    effect->vertex[1].vx = effect->vertex[1].vx + offset;
    // Set-once texture constants.
    textureBase = 0x2C00FF;
    texBase = 0x78080000;
    for (count = 0; count < 0xFF;) {
        offset = 0;
        if (effect->offset != 0) {
            value = rsin(angle);
            product = value * effect->offset;
            angle += effect->segments;
            offset = product >> 0xC;
        }
        effect->vertex[2].vx = baseX + offset;
        effect->vertex[3].vx = secondX + offset;
        effect->depth = RotAverage4(
            &effect->vertex[0], &effect->vertex[1], &effect->vertex[2], &effect->vertex[3], (long*)&prim->x0,
            (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &effect->perspective, &effect->flags);
        effect->vertex[0].vx = effect->vertex[2].vx;
        effect->vertex[1].vx = effect->vertex[3].vx;
        effect->vertex[0].vy = effect->vertex[2].vy;
        effect->vertex[1].vy = effect->vertex[3].vy;
        effect->vertex[2].vy = effect->vertex[2].vy + 8;
        effect->vertex[3].vy = effect->vertex[3].vy + 8;
        value = count << 8;
        *(u32*)&prim->u0 = texBase + value;
        *(u32*)&prim->u1 = textureBase + value;
        *(u32*)&prim->u2 = texBase + value + 0x100;
        *(u32*)&prim->u3 = textureBase + value + 0x100;
        *(s32*)&prim->r0 = color;
        setlen(prim, 9);
        if (effect->mode == 0) {
            prim->code = 0x2C;
        } else {
            prim->code = 0x2E;
        }
        count++;
        addPrim(&g_cDb->unk70[(s32)effect->depth >> 2], prim);
        prim++;
    }
    D_801E373C = prim;
}

void func_801B08B4(void) {
    SVECTOR rotation;
    s32 unused[2]; // 8 bytes of frame that the function never uses
    MATRIX matrix;
    VECTOR scale;
    HMoonRenderWork* scratch;
    HMoonRingData* effect;
    s16 size;
    s16 frame;
    s16 shadeFrame;
    s32 offset;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    effect = (HMoonRingData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rotation, &matrix);
    MulMatrix2(&D_801E375C, &matrix);
    matrix.t[0] = effect->Pos.vx - ((s32)(effect->Radius * D_801E374C.vx) >> 0xC);
    matrix.t[1] = effect->Pos.vy - ((s32)(effect->Radius * D_801E374C.vy) >> 0xC);
    matrix.t[2] = effect->Pos.vz - ((s32)(effect->Radius * D_801E374C.vz) >> 0xC);
    size = effect->Scale;
    scale.vz = size;
    scale.vy = size;
    scale.vx = size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    scratch = (HMoonRenderWork*)0x1F800000;
    scratch->segments = 0x20;
    scratch->angle = effect->AnimationFrame << 7;
    frame = effect->AnimationFrame;
    if (frame < 0xD) {
        offset = rcos(frame * 0x55) << 11;
        scratch->offset = offset >> 12;
        scratch->mode = 1;
    } else if (frame >= 0x31) {
        offset = rsin((frame - 0x31) << 6) << 11;
        scratch->offset = offset >> 12;
        scratch->mode = 1;
    } else {
        scratch->offset = 0;
        scratch->mode = 0;
    }
    shadeFrame = effect->AnimationFrame;
    if (shadeFrame < 8) {
        scratch->shade = shadeFrame * 0xC;
    } else if (shadeFrame >= 0x39) {
        scratch->shade = 0x60 - ((shadeFrame - 0x39) * 0xC);
    } else {
        scratch->shade = 0x60;
    }
    func_801B05E8(scratch);
    if (effect->AnimationFrame >= 0x41) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0B00(void) {
    VECTOR horizontal;
    VECTOR direction;
    VECTOR axis;
    MATRIX matrix;
    HMoonRingData* effect;
    HMoonRingData* spawned;
    s32 i;
    s32 angle;
    s32 particleAngle;
    s32 radius;
    s32 brightness;
    s32 scale;
    u16* frame;

    effect = (HMoonRingData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    horizontal.vx = g_BattleCameraPos.vx - effect->Pos.vx;
    horizontal.vy = 0;
    horizontal.vz = g_BattleCameraPos.vz - effect->Pos.vz;
    VectorNormal(&horizontal, &D_801E374C);
    angle = func_801B007C(&D_801CB72C, &D_801E374C, &axis);
    func_801B0158(angle, &D_801E375C, &axis);
    direction.vx = g_BattleCameraPos.vx - effect->Pos.vx;
    direction.vy = g_BattleCameraPos.vy - effect->Pos.vy;
    direction.vz = g_BattleCameraPos.vz - effect->Pos.vz;
    VectorNormal(&direction, &direction);
    angle = func_801B007C(&D_801E374C, &direction, &axis);
    func_801B0158(angle, &matrix, &axis);
    MulMatrix2(&matrix, &D_801E375C);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 2) {
            effect->unk1C = 1;
            spawned = (HMoonRingData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B08B4)];
            spawned->Pos = g_BattleModels[D_801E3748].rootTrans;
            spawned->Pos.vy = (u16)spawned->Pos.vy - 2400;
            spawned->Radius = effect->Radius;
            spawned->Scale = 3200;
        }
        if ((u32)((u16)effect->AnimationFrame - 58) < 3) {
            scale = 3200;
            for (i = 0; i < 16; i++) {
                spawned = (HMoonRingData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0494)];
                spawned->Pos = g_BattleModels[D_801E3748].rootTrans;
                particleAngle = rand() % 4096;
                radius = rand() % 80 + 200;
                spawned->Pos.vx += (rsin(particleAngle) * radius) >> 12;
                spawned->Pos.vz += (rcos(particleAngle) * radius) >> 12;
                radius = rand() % 50 + 80;
                spawned->VelocityX = (rsin(particleAngle) * radius) >> 12;
                spawned->VelocityZ = (rcos(particleAngle) * radius) >> 12;
                radius = rand() % 1536 + 2560;
                spawned->Radius = (scale * radius) >> 12;
            }
        }
        if (effect->AnimationFrame < 8) {
            D_800F5B70[0] = 64;
            D_800F5B72[0] = 0;
            D_800F5B71[0] = 0;
            brightness = effect->AnimationFrame << 8;
        } else if (effect->AnimationFrame < 62) {
            brightness = 2048;
        } else {
            brightness = 2048 - ((effect->AnimationFrame - 62) << 8);
        }
        if (effect->AnimationFrame == 65) {
            for (i = 0; i < 10; i++) {
                if ((1 << i) & D_801E3744) {
                    func_800D5774(i);
                }
            }
        }
        if (effect->AnimationFrame >= 70) {
            brightness = 0;
            D_800F5B70[0] = 0;
            effect->StartFrame = -1;
            BattleAkaoCommand(0x28, BattlePositionToStereoPan(&effect->Pos), 0);
        }
        D_800F5B74 = brightness;
        frame = (u16*)&effect->AnimationFrame;
        (*frame)++;
    }
}

void func_801B1014(void) {
    HMoonRingData* slot;
    SVECTOR* pos;
    s32 value;

    slot = (HMoonRingData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    slot->StartFrame = -1;
    slot = (HMoonRingData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0B00)];
    pos = &slot->Pos;
    BattleGetPartPosition(D_801E3748, g_BattleModels[D_801E3748].boneIndices[0], pos);
    value = g_BattleModels[D_801E3748].collisionRadius + 0x180;
    if (value >= 0x76D) {
        value = 0x76C;
    }
    slot->Radius = value;
    slot->unk1C = 0;
    BattleAkaoCommand(0x28, BattlePositionToStereoPan(pos), 0x128);
    BattleAkaoCommand(0x29, BattlePositionToStereoPan(pos), 0x1AA);
}

void func_801B1140(s32 targetMask, s32 callbackArg) {
    D_801E3740 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B11CC, 0, 0, 0);
    BattleEffectRegister(func_801B1014);
    D_801E3744 = targetMask;
    D_801E3748 = callbackArg;
}
