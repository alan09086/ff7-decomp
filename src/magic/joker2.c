//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern s32 D_801BFE48[];
extern s16 D_801C0244[];
extern s16 D_801C024C[];

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    s16 Roll;
    s16 Yaw;
    s16 Radius;
    s16 RadiusStep;
    s16 Scale;
    s16 ScaleStep;
    s16 unk18;
    s16 ShrinkStep;
    s16 TargetIndex;
    s16 unk1E;
} JokerOrbitData;
extern s32 D_801BFEA4[];
extern s32 D_801C0148[];

extern VECTOR D_801C0234;
extern VECTOR D_801D8270;
extern VECTOR D_801D8280;

void func_801B0E9C(void);

extern VECTOR D_801C0224;
extern SVECTOR D_801D8268;
extern SVECTOR g_BattleCameraPos;
static void func_801B048C(void);

void func_801B17B8(s32 target, s32 source);

void func_801B1CE0(s32 target, s32 source);

void BattleSpawnFloatingIcon(s32 actor, s32 arg1);

extern u_long D_801B1F6C[];
extern s32 D_801D825C;
extern s32 D_801D8260;
extern s32 D_801D8264;
static void func_801B1DA4(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos; // Pos.pad is the height of the first model
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Angle;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 Scale;
    /* 0x1A */ char pad1A[6];
} Heart1Data;
extern s32 D_801BFDEC[];
extern Heart1Data g_BattleEffectSlots[];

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

extern void* D_801D8254;
extern char D_801C0254[];
extern char D_801CC254[];
extern Lv5DeathData* D_801D8258;

void func_801B1EA0(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801D8254 = g_dbIndex == 0 ? D_801C0254 : D_801CC254;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801D8258 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B1EA0(targetMask, callbackArg); }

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

static void func_801B048C(void) {
    SVECTOR roll;
    SVECTOR turn;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX tilt;
    VECTOR scale;
    Heart1Data* effect;
    ModelRenderDesc* desc;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    angle = 0x400;
    if (effect->AnimationFrame < 9) {
        angle = effect->AnimationFrame << 7;
    }
    turn.vx = 0;
    turn.vy = D_801D8268.pad;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    func_801B0150(-angle, &tilt, &D_801C0234);
    MulMatrix2(&matrix, &tilt);
    offset.vx = 0;
    offset.vy = effect->Pos.pad;
    offset.vz = 0;
    ApplyMatrixSV(&tilt, &offset, &offset);
    roll.vx = 0;
    roll.vy = 0;
    roll.vz = 0x800;
    RotMatrix(&roll, &matrix);
    MulMatrix2(&tilt, &matrix);
    matrix.t[0] = effect->Pos.vx + offset.vx;
    matrix.t[1] = effect->Pos.vy + offset.vy;
    matrix.t[2] = effect->Pos.vz + offset.vz;
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801BFDEC;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801D8254 = func_800D29D4(desc, g_cDb->unk70, 12, D_801D8254);

    if (effect->AnimationFrame >= 18) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 8) {
            effect->Pos.vy += effect->Velocity.vy;
            effect->Velocity.vy += effect->Velocity.vy / 6;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B06E0(void) {
    SVECTOR pitch;
    SVECTOR turn;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX spin;
    VECTOR scale;
    Heart1Data* effect;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    pitch.vx = 0x400;
    pitch.vy = 0;
    pitch.vz = 0;
    RotMatrix(&pitch, &matrix);
    matrix.t[0] = 0;
    matrix.t[1] = effect->Pos.vy - 40;
    matrix.t[2] = 0x380;
    turn.vx = 0;
    turn.vy = effect->Angle;
    turn.vz = 0;
    RotMatrix(&turn, &spin);
    MulMatrix2(&spin, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801BFDEC;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801D8254 = func_800D29D4(desc, g_cDb->unk70, 12, D_801D8254);

    if (effect->AnimationFrame >= 48) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 8) {
            effect->Pos.vy += effect->Velocity.vy;
            effect->Velocity.vy -= effect->Velocity.vy >> 5;
            if (effect->Velocity.vy < 2) {
                effect->Velocity.vy = 1;
            }
        } else if (effect->AnimationFrame < 40) {
            effect->Pos.vy = (u32)(rsin((effect->AnimationFrame - 8) << 7) * 3) >> 9;
            if (effect->AnimationFrame >= 22 && effect->AnimationFrame < 34) {
                effect->Angle -= 170;
            }
        } else {
            effect->Pos.vy += effect->Velocity.vy;
            effect->Velocity.vy += effect->Velocity.vy >> 2;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B08F8(void) {
    SVECTOR turn;
    SVECTOR unused;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX tilt;
    VECTOR scale;
    Heart1Data* effect;
    ModelRenderDesc* desc;
    s32 fade;
    s32 pan;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    turn.vx = 0;
    turn.vy = effect->Angle;
    turn.vz = 0x800;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801BFDEC;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= 12) {
        desc->flags = MODEL_SEMI_TRANS;
        fade = (effect->AnimationFrame - 12) << 4;
        desc->color = 0x80 - fade;
    }
    D_801D8254 = func_800D29D4(desc, g_cDb->unk70, 12, D_801D8254);

    if (effect->AnimationFrame >= 20) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 10) {
            pan = BattlePositionToStereoPan(&effect->Pos);
            if (pan > 0x40) {
                BattleSpawnFloatingIcon(D_801D8260, 0x118);
            } else {
                BattleSpawnFloatingIcon(D_801D8260, 0x18);
            }
            BattleAkaoCommand(AKAO_PLAY_SOUND, pan, 0x1D8);
        }
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        effect->Velocity.vx += effect->Velocity.vx >> 4;
        effect->Velocity.vz += effect->Velocity.vz >> 4;
    }
}

static void func_801B0B30(void) {
    SVECTOR unused;
    MATRIX matrix;
    VECTOR delta;
    VECTOR axis;
    Heart1Data* effect;
    Heart1Data* child;
    s32 speed;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 2) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B048C)];
            child->Pos = D_801D8268;
            speed = g_BattleModels[D_801D8264].rootTrans.vy - D_801D8268.vy;
            if (speed < 0) {
                speed = -speed;
            }
            child->Velocity.vy = -300;
            child->Pos.pad = speed;
            child->Scale = 0x2000;
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&D_801D8268), 0x1D5);
        }
        if (effect->AnimationFrame == 24) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B06E0)];
            child->Pos.vy = -266;
            child->Velocity.vy = 33;
            child->Angle = 0;
            BattleAkaoCommand(AKAO_PLAY_SOUND, 0x40, 0x1D6);
        }
        if (effect->AnimationFrame == 72) {
            BattleGetPartPosition(D_801D8260, g_BattleModels[D_801D8260].boneIndices[0], &effect->Pos);
            delta.vx = effect->Pos.vx - g_BattleCameraPos.vx;
            delta.vy = 0;
            delta.vz = effect->Pos.vz - g_BattleCameraPos.vz;
            // libgte.h declares VectorNormal as void. The library returns the squared length.
            speed = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&delta, &delta)) / 12;
            angle = func_801B0074(&D_801C0224, &delta, &axis);
            func_801B0150(angle, &matrix, &axis);
            ApplyMatrixLV(&matrix, &D_801C0224, &delta);
            if (axis.vy < 0) {
                angle = -angle;
            }
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B08F8)];
            child->Pos.vx = g_BattleCameraPos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = g_BattleCameraPos.vz;
            child->Velocity.vx = (speed * delta.vx) >> 12;
            child->Velocity.vy = 0;
            child->Velocity.vz = (speed * delta.vz) >> 12;
            child->Angle = angle;
            child->Scale = 0x2666;
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->Pos), 0x1D7);
        }
        if (effect->AnimationFrame >= 90) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0E9C(void) {
    SVECTOR rot;
    MATRIX matrix;

    BattleGetPartPosition(D_801D8264, g_BattleModels[D_801D8264].boneIndices[10], &D_801D8268);
    D_801D8268.vy -= 224;
    D_801D8268.pad = g_BattleModels[D_801D8264].rootRot.vy;
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = D_801D8268.pad;
    RotMatrix(&rot, &matrix);
    ApplyMatrixLV(&matrix, &D_801C0224, &D_801D8270);
    ApplyMatrixLV(&matrix, &D_801C0234, &D_801D8280);
}

static void func_801B0F9C(void) {
    SVECTOR rotation;
    SVECTOR turn;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX spin;
    VECTOR scale;
    JokerOrbitData* effect;
    ModelRenderDesc* desc;

    effect = (JokerOrbitData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = effect->Yaw;
    rotation.vz = effect->Roll;
    RotMatrix(&rotation, &matrix);
    turn.vx = 0;
    turn.vy = effect->Yaw;
    turn.vz = 0;
    RotMatrix(&turn, &spin);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -effect->Radius;
    ApplyMatrix(&spin, &offset, (VECTOR*)matrix.t);
    matrix.t[0] = effect->Pos.vx + matrix.t[0];
    matrix.t[1] = effect->Pos.vy + matrix.t[1];
    matrix.t[2] = effect->Pos.vz + matrix.t[2];
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801BFEA4;
    desc->flags = 0x80;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    D_801D8254 = func_800D29D4(desc, g_cDb->unk70, 12, D_801D8254);
    if (effect->AnimationFrame >= 35) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 25) {
            func_800D5774(effect->TargetIndex);
        }
        if (effect->AnimationFrame < 4) {
            effect->Scale += effect->ScaleStep;
        }
        if (effect->AnimationFrame >= 25) {
            effect->Roll += 0x80;
            effect->Scale -= effect->ShrinkStep;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B11D4(void) {
    SVECTOR rotation;
    SVECTOR turn;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX spin;
    VECTOR scale;
    JokerOrbitData* effect;
    ModelRenderDesc* desc;

    effect = (JokerOrbitData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 3) {
        if (D_80062D98 == 0) {
            effect->AnimationFrame++;
        }
        return;
    }
    rotation.vx = 0;
    rotation.vy = effect->Yaw;
    rotation.vz = effect->Roll;
    RotMatrix(&rotation, &matrix);
    turn.vx = 0;
    turn.vy = effect->Yaw;
    turn.vz = 0;
    RotMatrix(&turn, &spin);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -effect->Radius;
    ApplyMatrix(&spin, &offset, (VECTOR*)matrix.t);
    matrix.t[0] = effect->Pos.vx + matrix.t[0];
    matrix.t[1] = effect->Pos.vy + matrix.t[1];
    matrix.t[2] = effect->Pos.vz + matrix.t[2];
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801C0148;
    desc->flags = 0x28;
    desc->color = 0x80;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801D8254 = func_800D29D4(desc, g_cDb->unk70, 12, D_801D8254);
    if (effect->AnimationFrame >= 35) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 11) {
            effect->Scale += effect->ScaleStep;
        }
        if (effect->AnimationFrame >= 25) {
            effect->Roll += 0x80;
            effect->Scale -= effect->ShrinkStep;
            effect->Radius -= effect->RadiusStep;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B1438(void) {
    SVECTOR rotation;
    SVECTOR turn;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    JokerOrbitData* effect;
    ModelRenderDesc* desc;
    s32 i;
    s32 angle;
    s32 nextScale;

    effect = (JokerOrbitData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 15) {
        if (D_80062D98 == 0) {
            effect->AnimationFrame++;
        }
        return;
    }
    rotation.vx = 0;
    rotation.vy = effect->Yaw;
    rotation.vz = effect->Roll;
    RotMatrix(&rotation, &matrix);
    turn.vx = 0;
    turn.vy = effect->Yaw;
    turn.vz = 0;
    RotMatrix(&turn, &view);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -effect->Radius;
    ApplyMatrix(&view, &offset, (VECTOR*)matrix.t);
    matrix.t[0] = effect->Pos.vx + matrix.t[0];
    matrix.t[1] = effect->Pos.vy + matrix.t[1];
    matrix.t[2] = effect->Pos.vz + matrix.t[2];
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801BFE48;
    desc->flags = 0xA0;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    D_801D8254 = func_800D29D4(desc, g_cDb->unk70, 12, D_801D8254);
    desc->flags = 0xA8;
    for (i = 0; i < 4; i++) {
        angle = D_801C0244[i] + ((effect->AnimationFrame - 15) << 8);
        if ((u32)(angle - 0x800) < 0x800) {
            rotation.vz = angle;
            RotMatrix(&rotation, &matrix);
            nextScale = effect->ScaleStep + scale.vx;
            if (nextScale > effect->unk18) {
                nextScale = effect->unk18;
            }
            scale.vx = scale.vy = scale.vz = nextScale;
            ScaleMatrix(&matrix, &scale);
            CompMatrix(&g_BattleWorldView.m, &matrix, &view);
            SetRotMatrix(&view);
            SetTransMatrix(&view);
            SetFarColor(0, 0, 0);
            desc->color = D_801C024C[i];
            D_801D8254 = func_800D29D4(desc, g_cDb->unk70, 12, D_801D8254);
        }
    }
    if (effect->AnimationFrame >= 35) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 23) {
            effect->Roll += 0x100;
            effect->Scale -= effect->ScaleStep;
        }
        if (effect->AnimationFrame >= 25) {
            effect->Roll += 0x80;
            effect->Scale -= effect->ShrinkStep;
            effect->Radius -= effect->RadiusStep;
        }
        effect->AnimationFrame++;
    }
}

void func_801B17B8(s32 target, s32 source) {
    JokerOrbitData* first;
    JokerOrbitData* effect;
    s32 radius;
    s32 scaledRadius;
    s32 primaryScale;
    s32 secondaryScale;
    s32 radiusStep;
    s32 expansionStep;

    first = (JokerOrbitData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0F9C)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &first->Pos);
    first->Roll = 0;
    first->Yaw = g_BattleModels[target].rootRot.vy;
    radius = g_BattleModels[target].collisionRadius + 0x100;
    if (radius > 1900) {
        radius = 1900;
    }
    first->Radius = radius;
    if (radius > 1266) {
        radius = 1266;
    }
    scaledRadius = radius << 12;
    first->Scale = 0;
    primaryScale = scaledRadius / 1000;
    first->ScaleStep = first->ShrinkStep = primaryScale;
    first->ScaleStep /= 4;
    first->ShrinkStep /= 10;
    first->TargetIndex = target;

    effect = (JokerOrbitData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B11D4)];
    effect->Pos = first->Pos;
    effect->Roll = 0;
    radiusStep = radius / 5;
    effect->Yaw = first->Yaw;
    effect->RadiusStep = radiusStep;
    effect->Radius = (u16)first->Radius + radiusStep;
    effect->RadiusStep /= 10;
    effect->Scale = 0;
    secondaryScale = scaledRadius / 1120;
    effect->ScaleStep = effect->ShrinkStep = secondaryScale;
    effect->ScaleStep /= 8;
    effect->ShrinkStep /= 10;

    effect = (JokerOrbitData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1438)];
    effect->Pos = first->Pos;
    effect->Roll = 0x800;
    expansionStep = (radius * 264) / 1000;
    effect->Yaw = first->Yaw;
    effect->RadiusStep = expansionStep;
    effect->Radius = (u16)first->Radius + expansionStep;
    effect->RadiusStep /= 10;
    effect->Scale = effect->ShrinkStep = primaryScale;
    effect->ScaleStep = (s16)primaryScale / 8;
    effect->Scale = (u16)effect->Scale * 2;
    effect->unk18 = effect->Scale;
    effect->ShrinkStep /= 10;

    effect = (JokerOrbitData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B11D4)];
    effect->Pos = first->Pos;
    effect->Roll = 0;
    effect->Yaw = first->Yaw;
    effect->RadiusStep = radiusStep;
    effect->Radius = first->Radius - radiusStep;
    effect->RadiusStep /= 10;
    effect->Scale = 0;
    effect->ScaleStep = effect->ShrinkStep = secondaryScale;
    effect->ScaleStep /= 8;
    effect->ShrinkStep /= 10;

    effect = (JokerOrbitData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1438)];
    effect->Pos = first->Pos;
    effect->Roll = 0x800;
    effect->Yaw = first->Yaw;
    effect->RadiusStep = expansionStep;
    effect->Radius = first->Radius - expansionStep;
    effect->RadiusStep /= 10;
    effect->Scale = effect->ShrinkStep = primaryScale;
    effect->ScaleStep = (s16)primaryScale / 8;
    effect->Scale = (u16)effect->Scale * 2;
    effect->unk18 = effect->Scale;
    effect->ShrinkStep /= 10;
}

void func_801B1CE0(s32 target, s32 source) {
    func_801B17B8(target, source);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(D_801D825C), 87);
}

static void func_801B1D20(void) {
    Heart1Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 90) {
            func_801B1CE0(D_801D8260, D_801D8264);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B1DA4(void) {
    SVECTOR pos;
    Heart1Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleGetPartPosition(D_801D8260, g_BattleModels[D_801D8260].boneIndices[0], &pos);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B30)];
    effect->Pos = pos;
    func_801B0E9C();
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1D20)];
    effect->Pos = pos;
}

void func_801B1EA0(s32 targetMask, s32 callbackArg) {
    s32 i;
    s32 count;

    D_801D8258 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B1F6C, 0, 0, 0);
    D_801D825C = targetMask;
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801D8260 = i;
            }
        }
    }
    D_801D8264 = callbackArg;
    BattleEffectRegister(func_801B1DA4);
}
