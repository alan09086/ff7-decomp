//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

extern VECTOR D_801B798C;
extern VECTOR D_801CF9B8;
extern VECTOR D_801CF9C8;

extern VECTOR D_801B797C;
extern SVECTOR D_801CF9B0;
extern SVECTOR g_BattleCameraPos;
static void func_801B0494(void);

extern char D_801B799C[];
extern char D_801C399C[];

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
extern s32 D_801B2EB4[];
extern void* D_801CF99C;

extern u_long D_801B140C[];
extern s32* D_801CF9A0;
extern s32 D_801CF9A4;
extern s32 D_801CF9AC;
void func_801B0000(void);
static void func_801B1244(void);

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 unkC[2];
    /* 0x10 */ u16 RotY;
} SennkokuStartEvent;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 RotY;
    /* 0x0E */ char pad0E[0x12];
} SennkokuData; // size:0x20

extern SennkokuData g_BattleEffectSlots[];
extern s32 D_801CF9A8;

extern EffectModel D_801B2F10;

void func_801B1340(s32 targetMask, s32 callbackArg);
void func_801B10B4(void);

void func_801B0000(void) {
    D_801CF99C = g_dbIndex == 0 ? D_801B799C : D_801C399C;
    if (g_BattleEffectCount < 2) {
        *D_801CF9A0 = -1;
    }
}

EffectModel* func_801B0054(s32 targetMask, s32 callbackArg) {
    func_801B1340(targetMask, callbackArg);
    return &D_801B2F10;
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
    turn.vy = D_801CF9B0.pad;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    func_801B0158(-angle, &tilt, &D_801B798C);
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
    desc->model = D_801B2EB4;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801CF99C = func_800D29D4(desc, g_cDb->unk70, 12, D_801CF99C);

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

static void func_801B06E8(void) {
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
    desc->model = D_801B2EB4;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801CF99C = func_800D29D4(desc, g_cDb->unk70, 12, D_801CF99C);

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

static void func_801B0900(void) {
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
    desc->model = D_801B2EB4;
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
    D_801CF99C = func_800D29D4(desc, g_cDb->unk70, 12, D_801CF99C);

    if (effect->AnimationFrame >= 20) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 10) {
            pan = BattlePositionToStereoPan(&effect->Pos);
            if (pan > 0x40) {
                BattleSpawnFloatingIcon(D_801CF9A8, 0x118);
            } else {
                BattleSpawnFloatingIcon(D_801CF9A8, 0x18);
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

static void func_801B0B38(void) {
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
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0494)];
            child->Pos = D_801CF9B0;
            speed = g_BattleModels[D_801CF9AC].rootTrans.vy - D_801CF9B0.vy;
            if (speed < 0) {
                speed = -speed;
            }
            child->Velocity.vy = -300;
            child->Pos.pad = speed;
            child->Scale = 0x2000;
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&D_801CF9B0), 0x1D5);
        }
        if (effect->AnimationFrame == 24) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B06E8)];
            child->Pos.vy = -266;
            child->Velocity.vy = 33;
            child->Angle = 0;
            BattleAkaoCommand(AKAO_PLAY_SOUND, 0x40, 0x1D6);
        }
        if (effect->AnimationFrame == 72) {
            BattleGetPartPosition(D_801CF9A8, g_BattleModels[D_801CF9A8].boneIndices[0], &effect->Pos);
            delta.vx = effect->Pos.vx - g_BattleCameraPos.vx;
            delta.vy = 0;
            delta.vz = effect->Pos.vz - g_BattleCameraPos.vz;
            // libgte.h declares VectorNormal as void. The library returns the squared length.
            speed = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&delta, &delta)) / 12;
            angle = func_801B007C(&D_801B797C, &delta, &axis);
            func_801B0158(angle, &matrix, &axis);
            ApplyMatrixLV(&matrix, &D_801B797C, &delta);
            if (axis.vy < 0) {
                angle = -angle;
            }
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0900)];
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

static void func_801B0EA4(void) {
    SVECTOR rot;
    MATRIX matrix;

    BattleGetPartPosition(D_801CF9AC, g_BattleModels[D_801CF9AC].boneIndices[10], &D_801CF9B0);
    D_801CF9B0.vy -= 224;
    D_801CF9B0.pad = g_BattleModels[D_801CF9AC].rootRot.vy;
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = D_801CF9B0.pad;
    RotMatrix(&rot, &matrix);
    ApplyMatrixLV(&matrix, &D_801B797C, &D_801CF9B8);
    ApplyMatrixLV(&matrix, &D_801B798C, &D_801CF9C8);
}

// Hit timeline, in frames of the effect slot.
#define START_EVENT_FRAME 1
#define SOUND_FRAME 0x11
#define END_EVENT_FRAME 0x20
#define APPLY_FRAME 0x24
#define TIMELINE_LENGTH 50

void func_801B0FA4(void) {
    SennkokuData* effect;
    SennkokuStartEvent* event;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == START_EVENT_FRAME) {
        event = (SennkokuStartEvent*)BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
        event->Pos = effect->Pos;
        event->RotY = effect->RotY;
    } else if (effect->AnimationFrame == SOUND_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->Pos), SFX_1A4);
    } else if (effect->AnimationFrame == END_EVENT_FRAME) {
        BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
    }

    if (effect->AnimationFrame >= TIMELINE_LENGTH) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == APPLY_FRAME) {
            func_800D5774(D_801CF9A8);
        }
        effect->AnimationFrame++;
    }
}

void func_801B10B4(void) {
    SennkokuData* slots;
    SennkokuData* effect;
    s32 slotIndex;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    slots = g_BattleEffectSlots;
    slotIndex = BattleEffectRegister(func_801B0FA4);
    effect = &slots[slotIndex];
    BattleGetPartPosition(D_801CF9A8, g_BattleModels[D_801CF9A8].boneIndices[10], &effect->Pos);
    effect->RotY = g_BattleModels[D_801CF9A8].rootRot.vy;
}

void func_801B1198(s32 target, s32 source) { BattleEffectRegister(func_801B10B4); }

static void func_801B11C0(void) {
    Heart1Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 90) {
            func_801B1198(D_801CF9A8, D_801CF9AC);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B1244(void) {
    SVECTOR pos;
    Heart1Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleGetPartPosition(D_801CF9A8, g_BattleModels[D_801CF9A8].boneIndices[0], &pos);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B38)];
    effect->Pos = pos;
    func_801B0EA4();
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B11C0)];
    effect->Pos = pos;
}

void func_801B1340(s32 targetMask, s32 callbackArg) {
    s32 i;
    s32 count;

    D_801CF9A0 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B140C, 0, 0, 0);
    D_801CF9A4 = targetMask;
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801CF9A8 = i;
            }
        }
    }
    D_801CF9AC = callbackArg;
    BattleEffectRegister(func_801B1244);
}
