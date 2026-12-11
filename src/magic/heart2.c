//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern s16 D_801517B4;
extern SVECTOR D_801E7DC8;
extern s32 D_801E7BB8;
extern s32 D_801E7BC0;
extern s32 D_801E7BC4;

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    s16 SavedScale;
    s16 TargetIndex;
    char pad18[8];
} Heart2RestoreData;
void func_800B8E48(u8 actor);

extern MATRIX D_801CFB40;
extern SpriteRenderDesc D_801CFB34;
extern SpriteRenderDesc D_801CFB28;
extern RECT D_801CFB60;
extern s32 D_801E7BB4;
extern u16 D_801E7BC8[15][16];

extern BattleSpriteDesc D_801CFB68;

extern VECTOR D_801CFB18;
extern VECTOR D_801E7DD8;
extern VECTOR D_801E7DE8;

void func_801B0E9C(void);
void func_801B1D54(void);

extern VECTOR D_801CFB08;
extern SVECTOR D_801E7DD0;
extern SVECTOR g_BattleCameraPos;
static void func_801B048C(void);

void BattleSpawnFloatingIcon(s32 actor, s32 arg1);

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
extern s32 D_801CDDC0[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0x14];
} DiseData;
extern u_long D_801B20E0[];
extern s32 D_801E7BA8;
extern s32 D_801E7BAC;
extern s32 D_801E7BB0;
static void func_801B1F18(void);
extern DiseData g_BattleEffectSlots[];
extern ModelRenderDesc D_801CFB90;
extern s32 D_801E7BBC;
extern VECTOR D_801CFB80;
extern SVECTOR D_801CFB78;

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

extern void* D_801E7BA0;
extern char D_801CFBA0[];
extern char D_801DBBA0[];
extern Lv5DeathData* D_801E7BA4;

void func_801B2014(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801E7BA0 = g_dbIndex == 0 ? D_801CFBA0 : D_801DBBA0;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801E7BA4 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B2014(targetMask, callbackArg); }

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
    turn.vy = D_801E7DD0.pad;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    func_801B0150(-angle, &tilt, &D_801CFB18);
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
    desc->model = D_801CDDC0;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801E7BA0 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E7BA0);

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
    desc->model = D_801CDDC0;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801E7BA0 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E7BA0);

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
    desc->model = D_801CDDC0;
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
    D_801E7BA0 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E7BA0);

    if (effect->AnimationFrame >= 20) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 10) {
            pan = BattlePositionToStereoPan(&effect->Pos);
            if (pan > 0x40) {
                BattleSpawnFloatingIcon(D_801E7BAC, 0x118);
            } else {
                BattleSpawnFloatingIcon(D_801E7BAC, 0x18);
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
            child->Pos = D_801E7DD0;
            speed = g_BattleModels[D_801E7BB0].rootTrans.vy - D_801E7DD0.vy;
            if (speed < 0) {
                speed = -speed;
            }
            child->Velocity.vy = -300;
            child->Pos.pad = speed;
            child->Scale = 0x2000;
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&D_801E7DD0), 0x1D5);
        }
        if (effect->AnimationFrame == 24) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B06E0)];
            child->Pos.vy = -266;
            child->Velocity.vy = 33;
            child->Angle = 0;
            BattleAkaoCommand(AKAO_PLAY_SOUND, 0x40, 0x1D6);
        }
        if (effect->AnimationFrame == 72) {
            BattleGetPartPosition(D_801E7BAC, g_BattleModels[D_801E7BAC].boneIndices[0], &effect->Pos);
            delta.vx = effect->Pos.vx - g_BattleCameraPos.vx;
            delta.vy = 0;
            delta.vz = effect->Pos.vz - g_BattleCameraPos.vz;
            // libgte.h declares VectorNormal as void. The library returns the squared length.
            speed = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&delta, &delta)) / 12;
            angle = func_801B0074(&D_801CFB08, &delta, &axis);
            func_801B0150(angle, &matrix, &axis);
            ApplyMatrixLV(&matrix, &D_801CFB08, &delta);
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

    BattleGetPartPosition(D_801E7BB0, g_BattleModels[D_801E7BB0].boneIndices[10], &D_801E7DD0);
    D_801E7DD0.vy -= 224;
    D_801E7DD0.pad = g_BattleModels[D_801E7BB0].rootRot.vy;
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = D_801E7DD0.pad;
    RotMatrix(&rot, &matrix);
    ApplyMatrixLV(&matrix, &D_801CFB08, &D_801E7DD8);
    ApplyMatrixLV(&matrix, &D_801CFB18, &D_801E7DE8);
}

void func_801B0F9C(void) {
    MATRIX matrix;
    DiseData* effect;
    s32 scale;
    s32 positionX;
    void* prim;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale = effect->AnimationFrame;
    if (scale < 20) {
        scale = (scale * D_801E7BB4) / 20;
    } else {
        scale -= 20;
        if (scale < 40) {
            scale = D_801E7BB4;
        } else {
            scale -= 40;
            if (scale < 10) {
                scale = ((-D_801E7BB4 * scale) / 10) + D_801E7BB4;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    D_801CFB40.m[0][0] = D_801CFB40.m[2][1] = scale;
    D_801CFB40.m[1][2] = -scale;
    positionX = effect->Pos.vx;
    D_801CFB40.t[1] = 0;
    D_801CFB40.t[0] = positionX;
    D_801CFB40.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801CFB40, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    prim = func_800D4D90(&D_801CFB34, g_cDb->unk70, 0xC, D_801E7BA0);
    D_801E7BA0 = prim;
    D_801E7BA0 = func_800D4D90(&D_801CFB28, g_cDb->unk70, 0xC, prim);
    BattleEnqueueLoadImage(&D_801CFB60, (u_long*)((u8*)D_801E7BC8 + (((effect->AnimationFrame % 15) << 0x10) >> 0xB)));
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

static void func_801B11C4(void) {
    SVECTOR pos;
    Heart1Data* effect;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 2) {
        D_801CFB68.r = D_801CFB68.g = D_801CFB68.b = frame << 6;
    } else if ((frame -= 2) < 30) {
        D_801CFB68.r = D_801CFB68.g = D_801CFB68.b = 0x80;
    } else {
        effect->StartFrame = -1;
        return;
    }
    pos.vx = effect->Pos.vx;
    pos.vy = effect->Pos.vy - ((rsin(effect->AnimationFrame << 6) * 1000) >> 12);
    pos.vz = effect->Pos.vz;
    BattleSetBillboardMatrix(&pos, effect->Angle, 0);
    D_801E7BA0 = BattleEffectSpriteAdd(&D_801CFB68, g_cDb->unk70, 12, D_801E7BA0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
    }
}

void func_801B1318(void) {
    MATRIX localMatrix;
    MATRIX drawMatrix;
    DiseData* effect;
    s32 frame;
    s32 scale;
    s32 rotation;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0x14) {
        D_801CFB90.color = 0x80;
        scale = (frame * D_801E7BBC) / 20;
        D_801CFB80.vz = scale;
        D_801CFB80.vx = scale;
    } else {
        frame -= 0x14;
        if (frame < 0x1E) {
            D_801CFB90.color = 0x80;
            D_801CFB80.vz = D_801E7BBC;
            D_801CFB80.vx = D_801E7BBC;
        } else {
            frame -= 0x1E;
            if (frame < 0xA) {
                D_801CFB80.vz = D_801E7BBC;
                D_801CFB80.vx = D_801E7BBC;
                D_801CFB90.color = (-(frame << 7) / 10) + 0x80;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }

    rotation = effect->AnimationFrame;
    D_801CFB78.vy = rotation << 5;
    RotMatrixYXZ(&D_801CFB78, &localMatrix);
    ScaleMatrix(&localMatrix, &D_801CFB80);
    localMatrix.t[0] = (s32)effect->Pos.vx;
    localMatrix.t[1] = 0;
    localMatrix.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &localMatrix, &drawMatrix);
    SetRotMatrix(&drawMatrix);
    SetTransMatrix(&drawMatrix);
    D_801E7BA0 = func_800D29D4(&D_801CFB90, (u_long**)g_cDb->unk70, 0xC, D_801E7BA0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

static void func_801B1518(void) {
    Heart2RestoreData* effect;

    effect = (Heart2RestoreData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 30) {
            g_BattleModels[effect->TargetIndex].rootTrans = effect->Pos;
            g_BattleModels[effect->TargetIndex].scale = effect->SavedScale;
            func_800B8E48((u8)effect->TargetIndex);
            effect->StartFrame = -1;
        } else {
            g_BattleModels[effect->TargetIndex].scale =
                effect->SavedScale + (-effect->SavedScale * effect->AnimationFrame) / 30;
            g_BattleModels[effect->TargetIndex].rootTrans.vx += effect->Velocity.vx;
            g_BattleModels[effect->TargetIndex].rootTrans.vy += effect->Velocity.vy;
            g_BattleModels[effect->TargetIndex].rootTrans.vz += effect->Velocity.vz;
            effect->AnimationFrame++;
        }
    }
}

void func_801B17A0(void) {
    DiseData* effect;
    Heart2RestoreData* child;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            child = (Heart2RestoreData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0F9C)];
            child->Pos = D_801E7DC8;
        }
        if ((u16)effect->AnimationFrame < 30) {
            for (i = 0; i < 3; i++) {
                child = (Heart2RestoreData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B11C4)];
                child->Pos.vx = D_801E7DC8.vx + rand() % (D_801E7BB8 * 2) - D_801E7BB8;
                child->Pos.vy = -rand() % D_801E7BB8;
                child->Pos.vz = D_801E7DC8.vz + rand() % (D_801E7BB8 * 2) - D_801E7BB8;
                child->Velocity.vx = (D_801E7DC8.vx - child->Pos.vx) / 32;
                child->Velocity.vy = -child->Pos.vy / 32;
                child->Velocity.vz = (D_801E7DC8.vz - child->Pos.vz) / 32;
                child->SavedScale = D_801E7BC0 + rand() % (D_801E7BC4 - D_801E7BC0);
            }
        }
        if (effect->AnimationFrame == 2) {
            child = (Heart2RestoreData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1318)];
            child->Pos = D_801E7DC8;
            child->Pos.vy = 0;
        }
        if (effect->AnimationFrame == 20) {
            for (i = 0; i < 10; i++) {
                if ((1 << i) & D_801E7BA8) {
                    if ((D_801517B4 >> i) & 1) {
                        child = (Heart2RestoreData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1518)];
                        child->Pos = g_BattleModels[i].rootTrans;
                        child->SavedScale = g_BattleModels[i].scale;
                        child->TargetIndex = i;
                        child->Velocity.vx = (D_801E7DC8.vx - child->Pos.vx) / 30;
                        child->Velocity.vy = (D_801E7DC8.vy - child->Pos.vy) / 30;
                        child->Velocity.vz = (D_801E7DC8.vz - child->Pos.vz) / 30;
                    } else {
                        func_800D5774(i);
                    }
                }
            }
        }
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B17A0(void);
extern u16 D_801B20F6[];

void func_801B1C60(s32 arg0, s32 arg1) {
    u16* src;
    s32 i;
    s32 j;
    u16 value;

    BattleEntityGetCenter(D_801E7BA8, &D_801E7DC8);
    src = D_801B20F6;
    for (j = 0; j < 15; j++) {
        value = *src++;
        D_801E7BC8[j][0] = 0;
        for (i = 0; i < 15; i++) {
            D_801E7BC8[i][(i + j) % 15 + 1] = value;
        }
    }
    BattleEffectRegister(func_801B17A0);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801E7BA8), 0x4F);
}

void func_801B1D54(void) {
    DiseData* effect;
    s32 scale;
    s32 radius;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0x5A) {
            radius = g_BattleModels[D_801E7BAC].collisionRadius + 0xE0;
            if (radius >= 0x76D) {
                radius = 0x76C;
            }
            scale = (radius << 0xC) / 560;
            D_801E7BB4 = scale;
            D_801E7BB8 = (radius * 0x1388) / 1295;
            D_801E7BBC = (scale * 0x3000) / 9472;
            D_801E7BC0 = (scale * 0x500) / 9472;
            D_801E7BC4 = (scale * 0x1200) / 9472;
            func_801B1C60(D_801E7BAC, D_801E7BB0);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

static void func_801B1F18(void) {
    SVECTOR pos;
    Heart1Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleGetPartPosition(D_801E7BAC, g_BattleModels[D_801E7BAC].boneIndices[0], &pos);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B30)];
    effect->Pos = pos;
    func_801B0E9C();
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1D54)];
    effect->Pos = pos;
}

void func_801B2014(s32 targetMask, s32 callbackArg) {
    s32 i;
    s32 count;

    D_801E7BA4 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B20E0, 0, 0, 0);
    D_801E7BA8 = targetMask;
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801E7BAC = i;
            }
        }
    }
    D_801E7BB0 = callbackArg;
    BattleEffectRegister(func_801B1F18);
}
