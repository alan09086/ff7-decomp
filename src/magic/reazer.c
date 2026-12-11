//! PSYQ=3.3 CC1=2.6.3

// This file needs a volatile pause flag for instruction scheduling.
#define FF7_PAUSE_FLAG_VOLATILE
#include "common.h"
#include "../battle/battle.h"
#include <psxsdk/inline_c.h>

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ long interp; // RotTransPers p
    /* 0x8 */ long otz;
    /* 0xC */ long flag;
} Lv4JibakLineWork;

typedef struct {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ char pad0C[0x24];
    /* 0x30 */ SVECTOR Origin;
    /* 0x38 */ SVECTOR Target;
    /* 0x40 */ s32 topVertices[4];
    /* 0x50 */ s32 bottomVertices[4];
    /* 0x60 */ s32 unk60;
    /* 0x64 */ s32 unk64;
    /* 0x68 */ s32 unk68;
    /* 0x6C */ s32 unk6C;
} ReazerQuadWork;

typedef struct {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ long Perspective;
    /* 0x08 */ long Depth;
    /* 0x0C */ long Flag;
    /* 0x10 */ SVECTOR Vertices[4];
    /* 0x30 */ SVECTOR Origin;
    /* 0x38 */ SVECTOR Target;
    /* 0x40 */ long Screen[4];
    /* 0x50 */ char pad50[0x20];
    /* 0x70 */ MATRIX Matrix;
    /* 0x90 */ MATRIX ViewMatrix;
    /* 0xB0 */ VECTOR Direction;
    /* 0xC0 */ char padC0[0xC];
    /* 0xCC */ s32 LengthSquared;
    /* 0xD0 */ VECTOR Axis;
} ReazerBeamWork;

typedef struct {
    s32 Frame;
    s32 Speed;
    s32 Amplitude;
    s32 Acceleration;
    s32 AmplitudeStep;
    s32 PreviousDistance;
    s32 Linger;
    char pad1C[8];
    SVECTOR SourcePos;
    SVECTOR TargetPos;
    SVECTOR OriginPos;
    VECTOR Direction;
    VECTOR Perpendicular;
    VECTOR TargetDirection;
    s32 RadiusSquared;
    s32 unk70;
    s32 unk74;
    SVECTOR Vertices[24];
    char pad138[0x40];
} ReazerBeam;
extern ReazerBeam D_801D26AC[];
extern s32 D_801D2688;
extern s32 D_801D268C;
extern SVECTOR D_801D2694;
extern s16 D_801D269C;
extern s32 D_801D2690;
extern s16 D_801D26A4;
extern s16 D_801D26A8;
void func_801B102C(ReazerQuadWork* arg0, s32 frame, s32 frames, s32 arg3);
void* func_801B11C0(ReazerBeamWork* work, s32 width, s32 advance);
void func_801B058C(void);

extern VECTOR D_801BA664;

extern void* D_801D2680;
extern char D_801BA680[];
extern char D_801C6680[];
extern s32* D_801D2684;

void func_801B1F9C(s32 targetMask, s32 callbackArg);

static void func_801B0034(void) {
    D_801D2680 = g_dbIndex == 0 ? D_801BA680 : D_801C6680;
    if (g_BattleEffectCount < 2) {
        *D_801D2684 = -1;
    }
}

static void func_801B0088(s32 targetMask, s32 callbackArg) { func_801B1F9C(targetMask, callbackArg); }

static s32 func_801B00A8(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B0184(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

static void func_801B0300(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static s16 func_801B03DC(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

typedef struct {
    /* 0x00 */ s16 StartFrame; // -1 ends the effect
    /* 0x02 */ u16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale; // the depth bias is Scale >> 3, negated
    /* 0x0E */ char pad0E[6];
    /* 0x14 */ s16 unk14;
    /* 0x16 */ char pad16[0xA];
} ReazerData; // size:0x20

extern u16 D_801BA67C;
extern ReazerData g_BattleEffectSlots[];

void func_801B04C0(void) {
    ReazerData* effect;
    u16* frameIndex;
    s32 scaleWord;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameIndex = &D_801BA67C;
    *frameIndex = effect->AnimationFrame;
    scaleWord = effect->Scale << 0x10;
    BattleSetBillboardMatrix(&effect->Pos, scaleWord >> 0x10, -(scaleWord >> 0x13));
    D_801D2680 = func_800D4D90((SpriteRenderDesc*)((u8*)frameIndex - 8), g_cDb->unk70, 12, D_801D2680);
    if ((s16)effect->AnimationFrame >= 0x11) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B058C(void) {
    SVECTOR step;
    char padStep[8];
    SVECTOR point;
    char padPoint[8];
    VECTOR axis;
    char pad[0x10];
    MATRIX matrix;
    ReazerData* effect;
    ReazerBeam* trail;
    ReazerQuadWork* work;
    s16 state;
    u16 frame;
    s32 result;
    s32 value;
    s32 append;
    s32 count;
    s32 oldest;
    s32 segment;
    s32 i;

    work = (ReazerQuadWork*)0x1F800000;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    trail = &D_801D26AC[effect->Pos.vx];
    frame = effect->AnimationFrame;
    if (D_80062D98 != 0) {
        state = 99;
    } else {
        state = trail->Frame;
    }
    append = 0;
    switch (state) {
    case 0:
        trail->Frame = 1;
        trail->Speed = D_801D269C / 8;
        trail->Amplitude = D_801D269C + (D_801D269C >> 1);
        // fallthrough
    case 1:
        step.vx = (trail->Speed * trail->Perpendicular.vx) >> 12;
        step.vy = (trail->Speed * trail->Perpendicular.vy) >> 12;
        step.vz = (trail->Speed * trail->Perpendicular.vz) >> 12;
        trail->SourcePos.vx += step.vx;
        trail->SourcePos.vy += step.vy;
        trail->SourcePos.vz += step.vz;
        value = (rsin(((s16)frame + 1) << 8) * trail->Amplitude) >> 12;
        point.vx = trail->SourcePos.vx + ((value * -trail->Direction.vx) >> 12);
        point.vy = trail->SourcePos.vy + ((value * -trail->Direction.vy) >> 12);
        point.vz = trail->SourcePos.vz + ((value * -trail->Direction.vz) >> 12);
        append = 1;
        if ((s16)frame == 7) {
            trail->Frame = 2;
        }
        break;
    case 2:
        trail->Frame = 3;
        trail->Speed = 507;
        trail->Acceleration = rand() % 14 + 12;
        trail->AmplitudeStep = rand() % 8 + 8;
        trail->Linger = 0;
        trail->TargetDirection.vx = trail->TargetPos.vx - trail->SourcePos.vx;
        trail->TargetDirection.vy = trail->TargetPos.vy - trail->SourcePos.vy;
        trail->TargetDirection.vz = trail->TargetPos.vz - trail->SourcePos.vz;
        trail->PreviousDistance =
            ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&trail->TargetDirection, &trail->TargetDirection);
        result = func_801B00A8(&trail->Direction, &trail->TargetDirection, &axis);
        func_801B0184(result, &matrix, &axis);
        ApplyMatrixLV(&matrix, &trail->Perpendicular, &trail->Perpendicular);
        trail->Amplitude = result * 2 + (result >> 1) + rand() % 64;
        trail->Direction.pad = trail->Perpendicular.pad = 0x1000 / (rand() % 8 + 10);
        trail->TargetDirection.pad = rand() % 8 + 4;
        // fallthrough
    case 3:
        step.vx = (trail->Speed * trail->TargetDirection.vx) >> 12;
        step.vy = (trail->Speed * trail->TargetDirection.vy) >> 12;
        step.vz = (trail->Speed * trail->TargetDirection.vz) >> 12;
        trail->SourcePos.vx += step.vx;
        trail->SourcePos.vy += step.vy;
        trail->SourcePos.vz += step.vz;
        value = (rsin(trail->Direction.pad) * trail->Amplitude) >> 12;
        point.vx = trail->SourcePos.vx + ((value * trail->Perpendicular.vx) >> 12);
        point.vy = trail->SourcePos.vy + ((value * trail->Perpendicular.vy) >> 12);
        point.vz = trail->SourcePos.vz + ((value * trail->Perpendicular.vz) >> 12);
        append = 1;
        trail->Speed += trail->Acceleration;
        trail->Amplitude += trail->AmplitudeStep;
        trail->Direction.pad += trail->Perpendicular.pad;
        trail->Perpendicular.pad -= trail->TargetDirection.pad;
        if (trail->Linger != 0) {
            trail->Linger++;
            if (trail->Linger >= 12) {
                trail->Frame = 4;
            }
        } else {
            axis.vx = trail->TargetPos.vx - trail->SourcePos.vx;
            axis.vy = trail->TargetPos.vy - trail->SourcePos.vy;
            axis.vz = trail->TargetPos.vz - trail->SourcePos.vz;
            result = ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&axis, &axis);
            if (result < trail->RadiusSquared || trail->PreviousDistance < result) {
                D_801D26A4++;
                if (D_801D26A8 < 4) {
                    if (D_801D2688 == D_801D268C) {
                        value = rand() % 4;
                        D_801D26A8 = 0;
                    } else {
                        value = rand() % 16;
                    }
                    if (value == 2) {
                        trail->Linger = 1;
                        D_801D26A8++;
                        trail->Acceleration *= 2;
                        break;
                    }
                }
                trail->Frame = 4;
                trail->OriginPos = point;
            }
            trail->PreviousDistance = result;
        }
        break;
    case 4:
        trail->Frame = 5;
        trail->Speed = (s16)frame;
        if (trail->Linger == 0) {
            ReazerData* particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B04C0)];
            particle->Pos = trail->OriginPos;
            particle->Scale = (trail->TargetPos.pad << 12) / 300;
            if ((s16)(D_801D26A4 % 3) == 1) {
                BattleAkaoCommand(0x29, BattlePositionToStereoPan(&particle->Pos), 0xFA);
            }
        }
        // fallthrough
    case 5:
        value = trail->unk74;
        trail->Vertices[value].pad = 0;
        value++;
        if (value >= 24) {
            value = 0;
        }
        if (value == trail->unk70) {
            trail->Frame = 6;
        }
        trail->unk74 = value;
        break;
    case 6:
        effect->StartFrame = -1;
        break;
    }
    if (append != 0) {
        result = trail->unk70;
        value = trail->unk74;
        trail->Vertices[result] = point;
        trail->Vertices[result].pad = 1;
        result++;
        if (result >= 24) {
            result = 0;
        }
        if (result == value) {
            trail->Vertices[result].pad = 0;
            value = result + 1;
            if (value >= 24) {
                value = 0;
            }
        }
        trail->unk70 = result;
        trail->unk74 = value;
    }
    oldest = trail->unk74;
    work->Target = trail->Vertices[oldest];
    work->Origin = work->Target;
    result = oldest;
    work->unk64 = work->unk68 = 0x10;
    work->Origin.vx -= 100;
    work->Origin.vy -= 100;
    work->Origin.vz -= 100;
    func_801B11C0((ReazerBeamWork*)work, 12, 0);
    count = 0;
    for (;;) {
        if (result >= 24) {
            result = 0;
        }
        value = result + 1;
        if (value >= 24) {
            value = 0;
        }
        if (trail->Vertices[value].pad == 0) {
            break;
        }
        result++;
        count++;
    }
    result = oldest;
    segment = 1;
    for (;;) {
        if (result >= 24) {
            result = 0;
        }
        value = result + 1;
        if (value >= 24) {
            value = 0;
        }
        if (trail->Vertices[value].pad == 0) {
            break;
        }
        work->Origin = trail->Vertices[result];
        work->Target = trail->Vertices[value];
        for (i = 0; i < 4; i++) {
            work->bottomVertices[i] = work->topVertices[i];
        }
        work->unk60 = work->unk08;
        work->unk6C = work->unk68;
        func_801B11C0((ReazerBeamWork*)work, 48, 0);
        func_801B102C(work, segment, count, 0);
        if (segment == count) {
            for (i = 0; i < 4; i++) {
                work->bottomVertices[i] = work->topVertices[i];
            }
            work->unk60 = work->unk08;
            func_801B11C0((ReazerBeamWork*)work, 26, 1);
            func_801B102C(work, segment, count, 1);
        }
        result++;
        segment++;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B102C(ReazerQuadWork* arg0, s32 frame, s32 frames, s32 arg3) {
    POLY_G4* prim;
    s32 topColor;
    s32 bottomColor;
    s32 depth;
    s32 index;
    s32 nextIndex;

    if (arg3 != 0) {
        topColor = arg0->unk6C;
        bottomColor = arg0->unk68;
    } else {
        SetFarColor(0x68, 0x28, 0x28);
        DpqColor((CVECTOR*)&arg0->unk64, (0x1000 / frames) * frame, (CVECTOR*)&arg0->unk68);
        topColor = arg0->unk68;
        bottomColor = arg0->unk6C;
    }
    prim = D_801D2680;
    depth = (arg0->unk60 + arg0->unk08) >> 3;
    index = 0;
    do {
        nextIndex = (index + 1) & 3;
        *(s32*)&prim->x0 = arg0->topVertices[index];
        *(s32*)&prim->x1 = arg0->topVertices[nextIndex];
        *(s32*)&prim->x2 = arg0->bottomVertices[index];
        *(s32*)&prim->x3 = arg0->bottomVertices[nextIndex];
        *(s32*)&prim->r0 = topColor;
        *(s32*)&prim->r1 = topColor;
        *(s32*)&prim->r2 = bottomColor;
        *(s32*)&prim->r3 = bottomColor;
        setlen(prim, 8);
        setcode(prim, 0x3A);
        addPrim(&g_cDb->unk70[depth], prim);
        prim++;
        index += 1;
    } while (index < 4);
    D_801D2680 = prim;
}

void* func_801B11C0(ReazerBeamWork* work, s32 width, s32 advance) {
    s16 size;
    s32 angle;

    if (advance != 0) {
        advance = SquareRoot0(work->LengthSquared) >> 2;
        work->Matrix.t[0] += (work->Direction.vx * advance) >> 12;
        work->Matrix.t[1] += (work->Direction.vy * advance) >> 12;
        work->Matrix.t[2] += (work->Direction.vz * advance) >> 12;
    } else {
        work->Direction.vx = work->Target.vx - work->Origin.vx;
        work->Direction.vy = work->Target.vy - work->Origin.vy;
        work->Direction.vz = work->Target.vz - work->Origin.vz;
        work->LengthSquared = ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&work->Direction, &work->Direction);
        angle = func_801B00A8(&D_801BA664, &work->Direction, &work->Axis);
        func_801B0184(angle, &work->Matrix, &work->Axis);
        work->Matrix.t[0] = work->Target.vx;
        work->Matrix.t[1] = work->Target.vy;
        work->Matrix.t[2] = work->Target.vz;
    }
    size = width;
    work->Vertices[0].vx = 0;
    work->Vertices[0].vy = -width;
    work->Vertices[0].vz = 0;
    work->Vertices[1].vx = size;
    work->Vertices[1].vy = 0;
    work->Vertices[1].vz = 0;
    work->Vertices[2].vx = 0;
    work->Vertices[2].vy = size;
    work->Vertices[2].vz = 0;
    work->Vertices[3].vx = -width;
    work->Vertices[3].vy = 0;
    work->Vertices[3].vz = 0;
    CompMatrix(&g_BattleWorldView.m, &work->Matrix, &work->ViewMatrix);
    SetRotMatrix(&work->ViewMatrix);
    SetTransMatrix(&work->ViewMatrix);
    gte_ldv3(&work->Vertices[0], &work->Vertices[1], &work->Vertices[2]);
    gte_rtpt();
    gte_stsxy3(&work->Screen[0], &work->Screen[1], &work->Screen[2]);
    gte_ldv0(&work->Vertices[3]);
    gte_rtps();
    gte_stsxy(&work->Screen[3]);
    gte_avsz4();
    gte_stotz(&work->Depth);
    return &work->Depth;
}

void func_801B13CC(ReazerBeamWork* work, s16 width) {
    POLY_G4* quad;
    MATRIX* matrix;
    SVECTOR* top;
    SVECTOR* right;
    SVECTOR* left;
    SVECTOR* bottom;
    VECTOR* direction;
    VECTOR* axis;

    direction = &work->Direction;
    work->Direction.vx = work->Target.vx - work->Origin.vx;
    work->Direction.vy = work->Target.vy - work->Origin.vy;
    work->Direction.vz = work->Target.vz - work->Origin.vz;
    VectorNormal(direction, direction);
    axis = &work->Axis;
    matrix = &work->Matrix;
    func_801B0184(func_801B00A8(&D_801BA664, direction, axis), matrix, axis);
    top = &work->Vertices[0];
    work->Vertices[0].vx = 0;
    work->Vertices[0].vy = -width;
    work->Vertices[0].vz = 0;
    work->Vertices[1].vx = width;
    work->Vertices[1].vy = 0;
    work->Vertices[1].vz = 0;
    work->Vertices[2].vx = -width;
    work->Vertices[2].vy = 0;
    work->Vertices[2].vz = 0;
    work->Vertices[3].vx = 0;
    work->Vertices[3].vy = width;
    work->Vertices[3].vz = 0;
    ApplyMatrixSV(matrix, top, top);
    right = &work->Vertices[1];
    ApplyMatrixSV(matrix, right, right);
    left = &work->Vertices[2];
    ApplyMatrixSV(matrix, left, left);
    bottom = &work->Vertices[3];
    ApplyMatrixSV(matrix, bottom, bottom);
    work->Vertices[0].vx = (u16)work->Vertices[0].vx + (u16)work->Origin.vx;
    work->Vertices[0].vy = (u16)work->Vertices[0].vy + (u16)work->Origin.vy;
    work->Vertices[0].vz = (u16)work->Vertices[0].vz + (u16)work->Origin.vz;
    work->Vertices[1].vx = (u16)work->Vertices[1].vx + (u16)work->Origin.vx;
    work->Vertices[1].vy = (u16)work->Vertices[1].vy + (u16)work->Origin.vy;
    work->Vertices[1].vz = (u16)work->Vertices[1].vz + (u16)work->Origin.vz;
    work->Vertices[2].vx = (u16)work->Vertices[2].vx + (u16)work->Origin.vx;
    work->Vertices[2].vy = (u16)work->Vertices[2].vy + (u16)work->Origin.vy;
    work->Vertices[2].vz = (u16)work->Vertices[2].vz + (u16)work->Origin.vz;
    work->Vertices[3].vx = (u16)work->Vertices[3].vx + (u16)work->Origin.vx;
    work->Vertices[3].vy = (u16)work->Vertices[3].vy + (u16)work->Origin.vy;
    work->Vertices[3].vz = (u16)work->Vertices[3].vz + (u16)work->Origin.vz;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    quad = D_801D2680;
    work->Depth = RotAverage4(top, right, left, bottom, (long*)&quad->x0, (long*)&quad->x1, (long*)&quad->x2,
                              (long*)&quad->x3, &work->Perspective, &work->Flag);
    setlen(quad, 8);
    *(s32*)&quad->r0 = 0x686868;
    *(s32*)&quad->r1 = 0x686868;
    *(s32*)&quad->r2 = 0x686868;
    *(s32*)&quad->r3 = 0x686868;
    setcode(quad, 0x3A);
    addPrim(&g_cDb->unk70[work->Depth >> 2], quad);
    quad++;
    D_801D2680 = quad;
}

static void func_801B16C8(Lv4JibakLineWork* work, SVECTOR* from, SVECTOR* to, s32 color) {
    LINE_G2* line;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    line = D_801D2680;
    work->otz = RotTransPers(from, (long*)&line->x0, &work->interp, &work->flag);
    RotTransPers(to, (long*)&line->x1, &work->interp, &work->flag);
    *(s32*)&line->r0 = color;
    *(s32*)&line->r1 = color;
    setlen(line, 4);
    setcode(line, 0x52);
    addPrim(&g_cDb->unk70[work->otz >> 2], line);
    line++;
    D_801D2680 = line;
}

void func_801B17F8(void) {
    VECTOR direction;
    VECTOR perpendicular;
    MATRIX scratch; // The original stack frame reserves an unused matrix.
    s16 frames[12] = {1, 1, 1, 2, 3, 3, 5, 6, 8, 9, 10, 11};
    MATRIX rotation;
    ReazerData* effect;
    s32 i;
    s32 index;
    s32 radius;
    ReazerBeam* beam;
    s32 diameter;
    s32 value;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->unk14 < 12) {
            radius = (s16)effect->Scale;
            diameter = radius * 2;
            for (i = 0; i < 12; i++) {
                if ((s16)effect->AnimationFrame == frames[i]) {
                    value = radius >> 1;
                    value *= value;
                    index = effect->unk14;
                    effect->unk14++;
                    g_BattleEffectSlots[BattleEffectRegister(func_801B058C)].Pos.vx = index;
                    D_801D26AC[index].Frame = 0;
                    D_801D26AC[index].SourcePos = D_801D2694;
                    beam = &D_801D26AC[index];
                    beam->OriginPos = effect->Pos;
                    D_801D26AC[index].TargetPos = beam->OriginPos;
                    D_801D26AC[index].TargetPos.vx += rand() % diameter - radius;
                    D_801D26AC[index].TargetPos.vy += rand() % diameter - radius;
                    D_801D26AC[index].TargetPos.vz += rand() % diameter - radius;
                    D_801D26AC[index].TargetPos.pad = radius;
                    D_801D26AC[index].RadiusSquared = value;
                    D_801D26AC[index].unk70 = 0;
                    D_801D26AC[index].unk74 = 0;
                    value = rand() % 0x1000;
                    direction.vx = D_801D26AC[index].TargetPos.vx - D_801D2694.vx;
                    direction.vy = D_801D26AC[index].TargetPos.vy - D_801D2694.vy;
                    direction.vz = D_801D26AC[index].TargetPos.vz - D_801D2694.vz;
                    perpendicular.vx = -direction.vy - direction.vz;
                    perpendicular.vy = direction.vx - direction.vz;
                    perpendicular.vz = direction.vx + direction.vy;
                    VectorNormal(&direction, &direction);
                    VectorNormal(&perpendicular, &perpendicular);
                    func_801B0184(value, &rotation, &direction);
                    ApplyMatrixLV(&rotation, &perpendicular, &perpendicular);
                    D_801D26AC[index].Direction = direction;
                    D_801D26AC[index].Perpendicular = perpendicular;
                    for (value = 23; value >= 0; value--) {
                        D_801D26AC[index].Vertices[value].pad = 0;
                    }
                }
            }
        }
        if (D_801D26A4 >= 8) {
            if (D_801D2690 == 15) {
                func_800D5774(D_801D2688);
            }
            D_801D2690++;
        }
        if (D_801D2690 >= 20) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B1D54(void) {
    ReazerData* effect;
    s32 scale;
    s16 depth;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B17F8)];
    BattleGetPartPosition(D_801D2688, g_BattleModels[D_801D2688].boneIndices[0], &effect->Pos);
    scale = g_BattleModels[D_801D2688].collisionRadius + 0xAA;
    if (scale >= 0x4F3) {
        scale = 0x4F2;
    }
    effect->Scale = (u16)scale;
    effect->unk14 = 0;
    BattleGetPartPosition(D_801D268C, g_BattleModels[D_801D268C].boneIndices[0], &D_801D2694);
    depth = g_BattleModels[D_801D268C].collisionRadius + 0x12C;
    D_801D269C = depth;
    if (depth >= 0x76D) {
        D_801D269C = 0x76C;
    }
}

extern u16 D_800D3544;
extern u16 D_800D3546;
extern void (*g_BattleEffectCallbacks[100])(void);

void func_801B1EF0(void) {
    s32 i;
    void (**callback)(void);
    void* dbData;

    dbData = D_801C6680;
    if (g_dbIndex == 0) {
        dbData = D_801BA680;
    }
    D_801D2680 = dbData;
    if (g_BattleEffectCount < 2) {
        *D_801D2684 = -1;
    }
    i = 0;
    callback = g_BattleEffectCallbacks;
    D_800D3544 = (u16)g_BattleEffectCount;
    do {
        if (*callback++ != NULL) {
            D_800D3546 = (D_800D3546 << 8) | i;
        }
        i += 1;
    } while (i < 100);
}

void func_801B1D54(); // extern
extern u32 D_801B2090;
extern s16 D_801D26A8;

void func_801B1F9C(s32 targetMask, s32 callbackArg) {
    s32 index;
    s32 bits;
    s32 count;

    D_801D2684 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1EF0)];
    BattleSetLoadTimToVram(&D_801B2090, 0, 0, 0);
    index = 0;
    count = 0;
    do {
        bits = targetMask >> index;
        if (bits & 1) {
            count += 1;
            if (count == 1) {
                D_801D2688 = index;
            }
        }
        index += 1;
    } while (index < 0xA);
    D_801D268C = callbackArg;
    D_801D2690 = 0;
    D_801D26A4 = 0;
    D_801D26A8 = 0;
    BattleEffectRegister(func_801B1D54);
    BattleAkaoCommand(0x28, BattleEntityGetStereoPan(targetMask), 0x62);
}
