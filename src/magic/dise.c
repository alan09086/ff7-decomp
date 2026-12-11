//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

extern void* D_801CE140;
extern char D_801B6140[];
extern char D_801C2140[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 Scale;
    /* 0x0E */ char pad0E[6];
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 FrameIndex;
    /* 0x18 */ char pad18[8];
} DiseData; // size:0x20

extern DiseData g_BattleEffectSlots[];
extern SVECTOR D_801CE2D4[6];

typedef struct {
    SVECTOR Velocity;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    s16 unk12;
    s32 FaceIndex;
    s32 unk18;
    s32 FramesLeft;
    VECTOR Axis;
    VECTOR Direction;
} DiseMotion;

extern DiseMotion D_801CE154[6];
extern VECTOR D_801B6130;
extern VECTOR D_801B6020[];
extern VECTOR D_801B6120;
extern s32 D_801B5760[];
void func_801B04E0(void);

extern u_long D_801B1700[];
extern EffectModel D_801B5964;
extern s32* D_801CE144;
extern s32 D_801CE148;
extern s32 D_801CE14C;
extern s32 D_801CE150;

void func_801B1084(void);
void func_801B0000(void);
void func_801B15B4(void);
void func_801B1634(s32 targetMask, s32 callbackArg);

void func_801B0000(void) {
    D_801CE140 = g_dbIndex == 0 ? D_801B6140 : D_801C2140;
    if (g_BattleEffectCount < 2) {
        *D_801CE144 = -1;
    }
}

EffectModel* func_801B0054(s32 targetMask, s32 callbackArg) {
    func_801B1634(targetMask, callbackArg);
    return &D_801B5964;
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

// Builds the rotation matrix for a turn of angle about a unit axis.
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

// Height of the plane through origin under point, along the down vector.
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

static s32 func_801B0494(s32 position, s32 velocity, s32 acceleration, s32 target) {
    s32 frame;

    position += velocity;
    velocity += acceleration;
    for (frame = 0; frame < 99; frame++) {
        position += velocity;
        velocity += acceleration;
        acceleration -= acceleration >> 4;
        if (position >= target && velocity > 0) {
            break;
        }
    }
    return frame;
}

void func_801B04E0(void) {
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX turn;
    VECTOR scale;
    VECTOR delta;
    VECTOR axis;
    DiseData* effect;
    DiseMotion* motion;
    s32 i;
    s32 angle;
    s32 frames;
    s32 index;
    s32 yaw;
    s16 brightness;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    index = effect->FrameIndex;
    D_801CE2D4[index] = effect->Pos;
    motion = &D_801CE154[index];
    if (effect->AnimationFrame >= 8) {
        for (i = 0; i < 6; i++) {
            if (D_801CE2D4[i].pad == 0 && i != effect->FrameIndex) {
                delta.vx = D_801CE2D4[i].vx - effect->Pos.vx;
                delta.vy = D_801CE2D4[i].vy - effect->Pos.vy;
                delta.vz = D_801CE2D4[i].vz - effect->Pos.vz;
                if (SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&delta, &delta)) < 151) {
                    delta.vy = 0;
                    VectorNormal(&delta, &delta);
                    func_801B007C(&motion->Direction, &delta, &axis);
                    func_801B0158(-(rand() % 200 + 400), &turn, &axis);
                    delta.vx = motion->Velocity.vx;
                    delta.vy = 0;
                    delta.vz = motion->Velocity.vz;
                    ApplyMatrixLV(&turn, &delta, &delta);
                    motion->Velocity.vx = delta.vx;
                    motion->Velocity.vz = delta.vz;
                    VectorNormal(&delta, &delta);
                    motion->Direction = delta;
                    effect->Pos.vx += motion->Velocity.vx + (motion->Velocity.vx >> 1);
                    effect->Pos.vz += motion->Velocity.vz + (motion->Velocity.vz >> 1);
                }
            }
        }
    }
    rotation.vx = motion->unk08;
    rotation.vy = 0;
    rotation.vz = motion->unk0C;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    switch (effect->unk14) {
    case 0:
        if (D_80062D98 == 0) {
            if (effect->Pos.vy < -100) {
                effect->Pos.vx += motion->Velocity.vx;
                effect->Pos.vy += motion->Velocity.vy;
                effect->Pos.vz += motion->Velocity.vz;
                motion->Velocity.vy += motion->Velocity.pad;
                motion->Velocity.pad -= motion->Velocity.pad >> 4;
                motion->unk08 += motion->unk0A;
                motion->unk0C += motion->unk0E;
                if (effect->Pos.vy >= -99) {
                    effect->Pos.vy = -100;
                }
            } else {
                ApplyMatrixLV(&matrix, &D_801B6020[motion->FaceIndex], &delta);
                angle = func_801B007C(&delta, &D_801B6120, &motion->Axis);
                if (angle > 512) {
                    effect->unk14 = 1;
                    if (angle & 1) {
                        yaw = rand() % 4096;
                        rotation.vx = 0;
                        rotation.vy = yaw;
                        rotation.vz = 0;
                        RotMatrix(&rotation, &turn);
                        ApplyMatrixSV(&turn, &motion->Velocity, &motion->Velocity);
                        motion->Velocity.vx = (s16)(motion->Velocity.vx / 3) * 2;
                        motion->Velocity.vz = (s16)(motion->Velocity.vz / 3) * 2;
                        motion->Velocity.vy = -(rand() % 40 + 100);
                        motion->Velocity.pad = rand() % 16 + 32;
                        frames = func_801B0494(0, motion->Velocity.vy, motion->Velocity.pad, 0);
                        motion->unk10 = 0;
                        if (angle > 1024) {
                            angle = 1024;
                        }
                        motion->unk12 = (angle + 4096) / frames;
                        motion->FramesLeft = frames;
                        effect->Pos.vy += motion->Velocity.vy;
                        motion->Velocity.vy += motion->Velocity.pad;
                        motion->Velocity.pad -= motion->Velocity.pad >> 4;
                    } else {
                        rotation.vy = rand() % 600 - 300;
                        rotation.vx = 0;
                        rotation.vz = 0;
                        RotMatrix(&rotation, &turn);
                        ApplyMatrixSV(&turn, &motion->Velocity, &motion->Velocity);
                        motion->Velocity.vx = (s16)(motion->Velocity.vx / 3) * 2;
                        motion->Velocity.vz = (s16)(motion->Velocity.vz / 3) * 2;
                        effect->Pos.vy = -101;
                        motion->Velocity.pad = 0;
                        motion->Velocity.vy = 0;
                        frames = rand() % 4 + 6;
                        motion->unk10 = 0;
                        motion->FramesLeft = frames;
                        motion->unk12 = (angle + 8192) / frames;
                        effect->Pos.vx += motion->Velocity.vx;
                        effect->Pos.vz += motion->Velocity.vz;
                        BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x226);
                    }
                } else {
                    effect->unk14 = 2;
                    motion->unk10 = angle;
                    motion->unk12 = 0;
                    motion->FramesLeft = 1;
                }
            }
        }
        break;
    case 1:
        if (D_80062D98 == 0) {
            if (effect->Pos.vy < -100 && motion->FramesLeft > 0) {
                effect->Pos.vx += motion->Velocity.vx;
                effect->Pos.vy += motion->Velocity.vy;
                effect->Pos.vz += motion->Velocity.vz;
                motion->Velocity.vy += motion->Velocity.pad;
                motion->Velocity.pad -= motion->Velocity.pad >> 4;
                if (effect->Pos.vy >= -99) {
                    effect->Pos.vy = -100;
                }
            } else {
                effect->unk14 = 2;
            }
        }
        // The tilt continues while the simulation is paused.
    case 2:
        func_801B0158(motion->unk10, &turn, &motion->Axis);
        MulMatrix2(&turn, &matrix);
        if (motion->FramesLeft > 0) {
            motion->unk10 += motion->unk12;
            motion->FramesLeft--;
        } else {
            ApplyMatrixLV(&matrix, &D_801B6020[motion->FaceIndex], &delta);
            angle = func_801B007C(&delta, &D_801B6120, &axis);
            if (angle > 512) {
                yaw = rand() % 4096;
                rotation.vx = 0;
                rotation.vy = yaw;
                rotation.vz = 0;
                RotMatrix(&rotation, &turn);
                ApplyMatrixSV(&turn, &motion->Velocity, &motion->Velocity);
                effect->unk14 = 1;
                motion->Velocity.vx = (s16)(motion->Velocity.vx / 3) * 2;
                motion->Velocity.vz = (s16)(motion->Velocity.vz / 3) * 2;
                motion->Velocity.vy = -(rand() % 30 + 80);
                motion->Velocity.pad = rand() % 10 + 26;
                frames = func_801B0494(0, motion->Velocity.vy, motion->Velocity.pad, 0);
                motion->unk12 = angle / frames;
                motion->FramesLeft = frames;
                effect->Pos.vy += motion->Velocity.vy;
                motion->Velocity.vy += motion->Velocity.pad;
                motion->Velocity.pad -= motion->Velocity.pad >> 4;
            } else {
                motion->unk12 = 0;
                motion->FramesLeft = 1;
                motion->unk10 += angle;
                effect->Pos.vy = -100;
            }
        }
        break;
    }
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    brightness = 128;
    ((ModelRenderDesc*)0x1F800000)->model = D_801B5760;
    ((ModelRenderDesc*)0x1F800000)->flags = 0;
    ((ModelRenderDesc*)0x1F800000)->uvOffset = 0;
    ((ModelRenderDesc*)0x1F800000)->color = brightness;
    ((ModelRenderDesc*)0x1F800000)->tpage = 32;
    ((ModelRenderDesc*)0x1F800000)->clut = 0;
    if (effect->AnimationFrame >= 42) {
        ((ModelRenderDesc*)0x1F800000)->flags = 8;
        ((ModelRenderDesc*)0x1F800000)->color = brightness - (effect->AnimationFrame - 42) * 16;
    }
    if (motion->FaceIndex >= 7) {
        ((ModelRenderDesc*)0x1F800000)->color = 0;
    }
    SetFarColor(0, 0, 0);
    D_801CE140 = func_800D29D4((ModelRenderDesc*)0x1F800000, (u_long**)g_cDb->unk70, 12, D_801CE140);
    if (effect->AnimationFrame >= 50) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B1084(void) {
    SVECTOR rotation;
    MATRIX matrix;
    SVECTOR pos;
    VECTOR direction;
    s32 yaw;
    DiseData* effect;
    DiseData* die;
    s32 i;
    s32 count;
    s32 faces;
    s32 face;
    s32 speed;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 9) {
            BattleGetPartPosition(D_801CE150, g_BattleModels[D_801CE150].boneIndices[6], &pos);
            yaw = g_BattleModels[D_801CE150].rootRot.vy - 350;
            faces = *(s32*)g_BattleData.caitSithRolls;
            for (i = 0, count = 0; i < 6; i++) {
                face = faces & 0xF;
                faces >>= 4;
                if (face != 0xF) {
                    die = &g_BattleEffectSlots[BattleEffectRegister(func_801B04E0)];
                    die->Pos = pos;
                    die->Pos.vx += rand() % 200 - 100;
                    die->Pos.vz += rand() % 200 - 100;
                    die->Pos.pad = 0;
                    die->Scale = 1489;
                    die->unk14 = 0;
                    die->FrameIndex = count;
                    rotation.vy = yaw + rand() % 700;
                    rotation.vx = rotation.vz = 0;
                    RotMatrix(&rotation, &matrix);
                    ApplyMatrixLV(&matrix, &D_801B6130, &direction);
                    speed = rand() % 30 + 80;
                    D_801CE154[count].Velocity.vx = (speed * direction.vx) >> 12;
                    D_801CE154[count].Velocity.vy = -(rand() % 90 + 320);
                    D_801CE154[count].Velocity.vz = (speed * direction.vz) >> 12;
                    D_801CE154[count].Velocity.pad = rand() % 20 + 80;
                    D_801CE154[count].unk08 = D_801CE154[count].unk0C = D_801CE154[count].unk10 =
                        D_801CE154[count].unk12 = 0;
                    D_801CE154[count].unk0A = rand() % 100 + 400;
                    D_801CE154[count].unk0E = rand() % 90 + 340;
                    D_801CE154[count].Direction = direction;
                    D_801CE154[count].FaceIndex = face;
                    count++;
                }
            }
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&pos), 0x15);
        }
        if (effect->AnimationFrame == 55) {
            func_800D5774(D_801CE14C);
        }
        if (effect->AnimationFrame >= 60) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B15B4(void) {
    s32 unused[2]; // The original stack frame reserves eight unused bytes.
    s32 i;

    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    g_BattleEffectSlots[BattleEffectRegister(func_801B1084)].unk14 = 0;
    for (i = 5; i >= 0; i--) {
        D_801CE2D4[i].pad = 1;
    }
}

void func_801B1634(s32 targetMask, s32 callbackArg) {
    s32 i;
    s32 count;

    D_801CE144 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B1700, 0, 0, 0);
    D_801CE148 = targetMask;
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801CE14C = i;
            }
        }
    }
    D_801CE150 = callbackArg;
    BattleEffectRegister(func_801B15B4);
}
