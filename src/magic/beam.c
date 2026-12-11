//! PSYQ=3.3 CC1=2.7.2

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Scale;
    /* 0x16 */ s16 DepthBias;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 Rotation;
    /* 0x1C */ s16 FrameIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000Data; // size:0x20

extern CVECTOR D_801C79EC;
extern CVECTOR D_801C79F8;
extern u16 D_801C79FC;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ char pad10[4];
    /* 0x14 */ s16 Delay;
    /* 0x16 */ char pad16[0xA];
} Lv5DeathData; // size:0x20

extern Lv5DeathData g_BattleEffectSlots[];

extern void* D_801DFA00;
extern char D_801C7A00[];
extern char D_801D3A00[];
extern Lv5DeathData* D_801DFA04;
extern s32 D_801DFA34;
extern SVECTOR D_801DFA14;
extern SVECTOR D_801DFA1C;
extern SVECTOR g_BattleCameraPos;
extern VECTOR D_801C79C8;
extern VECTOR D_801C79D8;
extern s32 D_801C5978[];
extern s32 D_801C63E4[];
extern s32 D_801C6E50;
extern s32 D_801C740C;

void func_801B1564(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801DFA00 = g_dbIndex == 0 ? D_801C7A00 : D_801D3A00;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801DFA04 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) {
    D_801DFA34 = 0;
    func_801B1564(targetMask, callbackArg);
}

void func_801B007C(s32 targetMask, s32 callbackArg) {
    D_801DFA34 = 1;
    func_801B1564(targetMask, callbackArg);
}

s32 func_801B00A8(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

void func_801B0184(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

void func_801B0300(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

s16 func_801B03DC(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

void func_801B04C0(void) {
    Hari1000Data* effect;
    s32 brightness;
    CVECTOR* color;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    brightness = effect->AnimationFrame < 10 ? 0x80 : -0x80 - (effect->AnimationFrame - 10) * 21;
    color = &D_801C79EC;
    color->r = color->g = color->b = brightness;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, -(effect->Scale >> 3));
    D_801DFA00 = func_800D4D90((SpriteRenderDesc*)((u8*)color - 4), (u_long**)g_cDb->unk70, 12, D_801DFA00);
    if (effect->AnimationFrame >= 16) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        effect->Velocity.vx -= effect->Velocity.vx >> 3;
        effect->Velocity.vy += effect->Velocity.vy >> 3;
        effect->Velocity.vz -= effect->Velocity.vz >> 3;
    }
}

void func_801B0634(void) {
    Lv5DeathData* effect;
    u16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->Delay > 0) {
        if (D_80062D98 == 0) {
            effect->Delay = effect->Delay - 1;
        }
    } else {
        if (D_801DFA34 != 0) {
            D_801C79F8.r = 0x80;
            D_801C79F8.g = 0x70;
            D_801C79F8.b = 0x20;
        } else {
            D_801C79F8.r = 0x80;
            D_801C79F8.g = 0x80;
            D_801C79F8.b = 0x80;
        }
        frameSlot = &D_801C79FC;
        *frameSlot = (u16)effect->AnimationFrame;
        BattleSetBillboardMatrix(&effect->Pos, (s16)effect->Scale, -((s16)effect->Scale >> 3));
        D_801DFA00 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)g_cDb->unk70, 0xC, D_801DFA00);
        if (effect->AnimationFrame >= 0xF) {
            effect->StartFrame = -1;
        }
        if (D_80062D98 == 0) {
            effect->AnimationFrame = effect->AnimationFrame + 1;
        }
    }
}

void func_801B0774(void) {
    SVECTOR rotation;
    SVECTOR projected;
    MATRIX matrix;
    MATRIX beamMatrix;
    VECTOR scale;
    VECTOR horizontal;
    VECTOR direction;
    VECTOR camera;
    VECTOR axis;
    Lv5DeathData* effect;
    ModelRenderDesc* desc;
    s32 length;
    s32 angle;

    horizontal.vx = D_801DFA14.vx - D_801DFA1C.vx;
    horizontal.vy = 0;
    horizontal.vz = D_801DFA14.vz - D_801DFA1C.vz;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    VectorNormal(&horizontal, &horizontal);
    angle = func_801B00A8(&D_801C79D8, &horizontal, &direction);
    func_801B0184(angle, &beamMatrix, &direction);
    direction.vx = D_801DFA14.vx - D_801DFA1C.vx;
    direction.vy = D_801DFA14.vy - D_801DFA1C.vy;
    direction.vz = D_801DFA14.vz - D_801DFA1C.vz;
    length = ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&direction, &direction);
    angle = func_801B00A8(&horizontal, &direction, &camera);
    func_801B0184(angle, &matrix, &camera);
    MulMatrix2(&matrix, &beamMatrix);

    axis.vx = D_801DFA14.vx - D_801DFA1C.vx;
    axis.vy = D_801DFA14.vy - D_801DFA1C.vy;
    axis.vz = D_801DFA14.vz - D_801DFA1C.vz;
    camera.vx = g_BattleCameraPos.vx - D_801DFA1C.vx;
    camera.vy = g_BattleCameraPos.vy - D_801DFA1C.vy;
    camera.vz = g_BattleCameraPos.vz - D_801DFA1C.vz;
    angle = (axis.vx * camera.vx + axis.vy * camera.vy + axis.vz * camera.vz) >> 12;
    projected = D_801DFA1C;
    projected.vx += (angle * direction.vx) >> 12;
    projected.vy += (angle * direction.vy) >> 12;
    projected.vz += (angle * direction.vz) >> 12;
    camera.vx = g_BattleCameraPos.vx - projected.vx;
    camera.vy = g_BattleCameraPos.vy - projected.vy;
    camera.vz = g_BattleCameraPos.vz - projected.vz;
    VectorNormal(&camera, &camera);
    angle = func_801B00A8(&D_801C79C8, &camera, &axis);
    OuterProduct12(&direction, &camera, &axis);
    if (axis.vy > 0) {
        angle = -angle;
    }
    rotation.vx = angle;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = D_801DFA1C.vx;
    matrix.t[1] = D_801DFA1C.vy;
    matrix.t[2] = D_801DFA1C.vz;
    MulMatrix2(&beamMatrix, &matrix);
    angle = (SquareRoot0(length) << 12) / 1525;
    if (effect->AnimationFrame < 3) {
        angle = (angle / 3) * effect->AnimationFrame;
    }
    scale.vx = angle;
    scale.vy = scale.vz = (s16)effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801DFA34 != 0 ? D_801C63E4 : D_801C5978;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    if (effect->AnimationFrame >= 4) {
        desc->color = (effect->AnimationFrame - 4) * 682;
    }
    SetFarColor(0, 0, 0);
    D_801DFA00 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 12, D_801DFA00);
    if (effect->AnimationFrame >= 10) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B0C40(void) {
    ModelRenderDesc* desc;
    Lv5DeathData* effect;
    s32* model;
    s32 unused[18]; // 72 bytes of frame that the function never uses
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&D_801DFA1C, (s16)effect->Scale, -((s16)effect->Scale >> 3));
    model = &D_801C6E50;
    desc = (ModelRenderDesc*)0x1F800000;
    if (D_801DFA34 != 0) {
        model = &D_801C740C;
    }
    desc->model = model;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    animFrame = effect->AnimationFrame;
    if (animFrame < 6) {
        desc->color = 0x1000 - (animFrame * 0x2AA);
    } else if (animFrame >= 0xA) {
        desc->color = (animFrame - 0xA) * 0x2AA;
    }
    SetFarColor(0, 0, 0);
    D_801DFA00 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 0xC, D_801DFA00);
    if (effect->AnimationFrame >= 0x10) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 6) {
            effect->Scale -= (u16)effect->u.TargetIndex;
            effect->u.TargetIndex -= effect->u.TargetIndex / 9;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern s32 D_801DFA0C;
extern s32 D_801DFA10;
extern VECTOR D_801DFA24;
s32 rand(void);
void func_801B0E1C(void) {
    Lv5DeathData* effect;
    Lv5DeathData* sprite;
    Hari1000Data* particle;
    s32 i;
    s32 angle;
    s32 magnitude;
    s32 scaleFactor;
    VECTOR* direction;
    u16 modelRadius;

    BattleGetPartPosition(D_801DFA10, g_BattleModels[D_801DFA10].boneIndices[0], &D_801DFA1C);
    direction = &D_801DFA24;
    modelRadius = g_BattleModels[D_801DFA10].collisionRadius;
    direction->vx = D_801DFA14.vx - D_801DFA1C.vx;
    D_801DFA1C.pad = modelRadius + 0x100;
    direction->vy = D_801DFA14.vy - D_801DFA1C.vy;
    direction->vz = D_801DFA14.vz - D_801DFA1C.vz;
    VectorNormal(direction, direction);
    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 1) {
            sprite = &g_BattleEffectSlots[BattleEffectRegister(func_801B0C40)];
            sprite->Scale = 0x6000;
            sprite->u.TargetIndex = 0x1333;
        }
        if (effect->AnimationFrame == 6) {
            sprite = &g_BattleEffectSlots[BattleEffectRegister(func_801B0774)];
            sprite->Scale = 0x666;
        }
        if (effect->AnimationFrame == 16) {
            scaleFactor = 0x2440;
            for (i = 0; i < 3; i++) {
                sprite = &g_BattleEffectSlots[BattleEffectRegister(func_801B0634)];
                sprite->Pos = D_801DFA14;
                sprite->Pos.vx = ((u16)sprite->Pos.vx + 400) - rand() % 800;
                sprite->Pos.vy = ((u16)sprite->Pos.vy + 400) - rand() % 800;
                sprite->Pos.vz = ((u16)sprite->Pos.vz + 400) - rand() % 800;
                angle = rand() % 2560 + 0xC00;
                sprite->Scale = (scaleFactor * angle) >> 12;
                sprite->Delay = rand() % 6;
            }
        }
        if ((u32)((u16)effect->AnimationFrame - 18) < 4) {
            scaleFactor = 0x666;
            for (i = 0; i < 10;) {
                particle = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B04C0)];
                angle = rand() % 4096;
                magnitude = (D_801DFA14.pad >> 1) + rand() % 100;
                particle->Pos.vx = (u16)D_801DFA14.vx + ((rcos(angle) * magnitude) >> 12);
                particle->Pos.vy = (u16)D_801DFA14.vy + 30 + rand() % 180;
                particle->Pos.vz = (u16)D_801DFA14.vz + ((rsin(angle) * magnitude) >> 12);
                magnitude = rand() % 180 + 50;
                particle->Velocity.vx = (rcos(angle) * magnitude) >> 12;
                particle->Velocity.vy = -(rand() % 60 + 20);
                particle->Velocity.vz = (rsin(angle) * magnitude) >> 12;
                angle = rand() % 2560 + 0x800;
                particle->Scale = (scaleFactor * angle) >> 12;
                i++;
            }
        }
        if (effect->AnimationFrame == 7) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801DFA1C), 0x241);
        }
        if (effect->AnimationFrame == 16) {
            BattleAkaoCommand(0x21, BattlePositionToStereoPan(&D_801DFA14), 0x1D2, 0x1D2);
        }
        if (effect->AnimationFrame == 26) {
            func_800D5774(D_801DFA0C);
        }
        if (effect->AnimationFrame >= 40) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0E1C(void);
extern u_long D_801B1630[];
extern s32 D_801DFA08;

void func_801B147C(void) {
    s32 unused[2]; // 8 bytes of frame that the function never uses
    s32 slotIndex;
    s32 partIndex;

    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    slotIndex = BattleEffectRegister(func_801B0E1C);
    partIndex = D_801DFA0C;
    *(s16*)&g_BattleEffectSlots[slotIndex].pad10[4] = 0;
    BattleGetPartPosition(partIndex, g_BattleModels[partIndex].boneIndices[0], &D_801DFA14);
    D_801DFA14.pad = (u16)g_BattleModels[D_801DFA0C].collisionRadius + 0x100;
}

void func_801B1564(s32 targetMask, s32 callbackArg) {
    s32 count;
    s32 bit;

    D_801DFA04 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B1630, 0, 0, 0);
    BattleEffectRegister(func_801B147C);
    bit = 0;
    count = 0;
    D_801DFA08 = targetMask;
    for (; bit < 0xA; bit++) {
        if ((targetMask >> bit) & 1) {
            count += 1;
            if (count == 1) {
                D_801DFA0C = bit;
            }
        }
    }
    D_801DFA10 = callbackArg;
}
