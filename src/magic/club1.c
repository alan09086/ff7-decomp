//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

void func_801B0E9C(void);

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    s16 Scale;
    s16 ScaleStep;
    s16 TargetIndex;
    char pad12[14];
} ClubImpactData;

extern s32 D_801CCFC0[];
extern VECTOR D_801CD69C;
extern VECTOR D_801CD6AC;
extern VECTOR D_801E56D8;
extern VECTOR D_801E56E8;
extern SVECTOR D_801E56D0;
extern SVECTOR g_BattleCameraPos;
static void func_801B048C(void);

void func_801B1174(s32 target, s32 arg1);

void func_801B1258(s32 target, s32 source);

extern u_long D_801B14E4[];
extern s32 D_801E56C4;
extern s32 D_801E56CC;
static void func_801B131C(void);

void BattleSpawnFloatingIcon(s32 actor, s32 arg1);
extern s32 D_801E56C8;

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
extern s32 D_801CCF64[];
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

extern void* D_801E56BC;
extern char D_801CD6BC[];
extern char D_801D96BC[];
extern Lv5DeathData* D_801E56C0;

void func_801B1418(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801E56BC = g_dbIndex == 0 ? D_801CD6BC : D_801D96BC;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801E56C0 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B1418(targetMask, callbackArg); }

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
    turn.vy = D_801E56D0.pad;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    func_801B0150(-angle, &tilt, &D_801CD6AC);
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
    desc->model = D_801CCF64;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801E56BC = func_800D29D4(desc, g_cDb->unk70, 12, D_801E56BC);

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
    desc->model = D_801CCF64;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801E56BC = func_800D29D4(desc, g_cDb->unk70, 12, D_801E56BC);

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
    desc->model = D_801CCF64;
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
    D_801E56BC = func_800D29D4(desc, g_cDb->unk70, 12, D_801E56BC);

    if (effect->AnimationFrame >= 20) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 10) {
            pan = BattlePositionToStereoPan(&effect->Pos);
            if (pan > 0x40) {
                BattleSpawnFloatingIcon(D_801E56C8, 0x118);
            } else {
                BattleSpawnFloatingIcon(D_801E56C8, 0x18);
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
            child->Pos = D_801E56D0;
            speed = g_BattleModels[D_801E56CC].rootTrans.vy - D_801E56D0.vy;
            if (speed < 0) {
                speed = -speed;
            }
            child->Velocity.vy = -300;
            child->Pos.pad = speed;
            child->Scale = 0x2000;
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&D_801E56D0), 0x1D5);
        }
        if (effect->AnimationFrame == 24) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B06E0)];
            child->Pos.vy = -266;
            child->Velocity.vy = 33;
            child->Angle = 0;
            BattleAkaoCommand(AKAO_PLAY_SOUND, 0x40, 0x1D6);
        }
        if (effect->AnimationFrame == 72) {
            BattleGetPartPosition(D_801E56C8, g_BattleModels[D_801E56C8].boneIndices[0], &effect->Pos);
            delta.vx = effect->Pos.vx - g_BattleCameraPos.vx;
            delta.vy = 0;
            delta.vz = effect->Pos.vz - g_BattleCameraPos.vz;
            // libgte.h declares VectorNormal as void. The library returns the squared length.
            speed = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&delta, &delta)) / 12;
            angle = func_801B0074(&D_801CD69C, &delta, &axis);
            func_801B0150(angle, &matrix, &axis);
            ApplyMatrixLV(&matrix, &D_801CD69C, &delta);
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

    BattleGetPartPosition(D_801E56CC, g_BattleModels[D_801E56CC].boneIndices[10], &D_801E56D0);
    D_801E56D0.vy -= 224;
    D_801E56D0.pad = g_BattleModels[D_801E56CC].rootRot.vy;
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = D_801E56D0.pad;
    RotMatrix(&rot, &matrix);
    ApplyMatrixLV(&matrix, &D_801CD69C, &D_801E56D8);
    ApplyMatrixLV(&matrix, &D_801CD6AC, &D_801E56E8);
}

void func_801B0F9C(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    ClubImpactData* effect;
    ModelRenderDesc* desc;

    effect = (ClubImpactData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = (effect->Scale << 12) / 600;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801CCFC0;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0;
    desc->clut = 0;
    D_801E56BC = func_800D29D4(desc, g_cDb->unk70, 12, D_801E56BC);
    if (effect->AnimationFrame >= 22) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 14) {
            func_800D5774(effect->TargetIndex);
        }
        if (effect->AnimationFrame < 8) {
            effect->Scale += effect->ScaleStep;
        } else if (effect->AnimationFrame >= 14) {
            effect->Scale -= effect->ScaleStep;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0F9C(void);

void func_801B1174(s32 target, s32 arg1) {
    Heart1Data* effect;
    s16 speed;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0F9C)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->Pos.vy = 0;
    effect->Velocity.vx = 0;
    speed = (u16)g_BattleModels[target].collisionRadius + 0xE0;
    effect->Velocity.vy = speed;
    if (speed >= 0x76D) {
        effect->Velocity.vy = 0x76C;
    }
    effect->Velocity.vy /= 8;
    effect->Velocity.vz = target;
}

void func_801B1258(s32 target, s32 source) {
    func_801B1174(target, source);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(D_801E56C4), 71);
}

static void func_801B1298(void) {
    Heart1Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 90) {
            func_801B1258(D_801E56C8, D_801E56CC);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B131C(void) {
    SVECTOR pos;
    Heart1Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleGetPartPosition(D_801E56C8, g_BattleModels[D_801E56C8].boneIndices[0], &pos);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B30)];
    effect->Pos = pos;
    func_801B0E9C();
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1298)];
    effect->Pos = pos;
}

void func_801B1418(s32 targetMask, s32 callbackArg) {
    s32 i;
    s32 count;

    D_801E56C0 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B14E4, 0, 0, 0);
    D_801E56C4 = targetMask;
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801E56C8 = i;
            }
        }
    }
    D_801E56CC = callbackArg;
    BattleEffectRegister(func_801B131C);
}
