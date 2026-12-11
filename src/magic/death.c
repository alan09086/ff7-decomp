//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 Depth;
    /* 0x0C */ char pad0C[0x24];
    /* 0x30 */ s32 TopRight;
    /* 0x34 */ s32 TopLeft;
    /* 0x38 */ char pad38[0x48];
    /* 0x80 */ s32 BottomRight;
    /* 0x84 */ s32 BottomLeft;
    /* 0x88 */ char pad88[0x48];
    /* 0xD0 */ s32 DepthBias;
    /* 0xD4 */ s32 Color;
    /* 0xD8 */ s32 TopColor;
    /* 0xDC */ s32 BottomColor;
} DeathQuadParams;

typedef struct {
    SVECTOR Inner;
    SVECTOR Outer;
} DeathRibbonPair;

typedef struct {
    char pad00[0x10];
    SVECTOR Inner;
    SVECTOR Outer;
    SVECTOR StartInner;
    SVECTOR StartOuter;
    s32 TopScreen[20];
    s32 BottomScreen[20];
    s32 DepthBias;
    s32 Color;
    s32 EndColor;
    s32 PreviousColor;
    s32 InnerRadius;
    s32 OuterRadius;
    s32 InnerStep;
    s32 OuterStep;
    MATRIX Rotation;
    VECTOR Direction;
    VECTOR NextDirection;
    VECTOR Axis;
} DeathRibbonWork;

extern DeathRibbonPair D_801D6D18[];
typedef struct {
    char pad00[0x30];
    s32 TopScreen[10];
    s32 TopDepth[10];
    s32 BottomScreen[10];
    s32 BottomDepth[10];
} DeathStripWork;

void func_801B0494(DeathStripWork* work, s32 topColor, s32 bottomColor);

void DpqColor(CVECTOR* color, s32 depth, CVECTOR* out);

typedef struct {
    s32 unk0;
    long interp;
    long otz;
    long flag;
    char pad10[0x20];
    DVECTOR screen[2];
} WpsiLineWork;

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ long interp; // RotTransPers p
    /* 0x8 */ long otz;
    /* 0xC */ long flag;
} Lv4JibakLineWork;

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

extern SVECTOR D_801D6668;
extern SVECTOR D_801D6880[];
extern SpriteRenderDesc D_801BE634;
extern SpriteRenderDesc D_801BE640;
extern SpriteRenderDesc D_801BE64C;
extern s32 D_801D6660;
extern s32 D_801D6670;
extern s32 D_801D6674;
extern s32 D_801D6678;
typedef struct {
    SVECTOR From;
    SVECTOR To; // To.pad marks an active trail segment.
    VECTOR Direction;
} DeathTrailSegment;

extern DeathTrailSegment D_801D667C[];
extern MATRIX D_80153E64;
extern SVECTOR D_801BE614;
extern SVECTOR D_801BE61C;
extern Hari1000Data g_BattleEffectSlots[];

extern s32 D_801D687C;
extern CVECTOR D_800F5B70;
void func_801B1AF4(void);
void func_801B1D20(void);
void func_801B1F14(void);
void func_801B2228(void);
void func_801B2478(void);

extern char D_801BE658[];
extern char D_801CA658[];
extern void* D_801D6658;
extern Hari1000Data* D_801D665C;

extern EffectModel D_801B9658;

void func_801B31B4(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801D6658 = g_dbIndex == 0 ? D_801BE658 : D_801CA658;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801D665C = -1;
    }
}

EffectModel* func_801B0054(s32 targetMask, s32 callbackArg) {
    func_801B31B4(targetMask, callbackArg);
    return &D_801B9658;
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

void func_801B0494(DeathStripWork* work, s32 topColor, s32 bottomColor) {
    POLY_G4* poly;
    s32 depth;
    s32 i;
    s32 next;
    u8 len;

    poly = D_801D6658;
    for (i = 0; i < 8; i = next) {
        len = 8;
        next = i + 1;
        depth = work->TopDepth[i] + work->TopDepth[next] + work->BottomDepth[i] + work->BottomDepth[next];
        depth >>= 4;
        *(s32*)&poly->x0 = work->TopScreen[next];
        *(s32*)&poly->x1 = work->TopScreen[i];
        *(s32*)&poly->x2 = work->BottomScreen[next];
        *(s32*)&poly->x3 = work->BottomScreen[i];
        *(s32*)&poly->r0 = topColor;
        *(s32*)&poly->r1 = topColor;
        *(s32*)&poly->r2 = bottomColor;
        *(s32*)&poly->r3 = bottomColor;
        setlen(poly, len);
        setcode(poly, 0x3A);
        addPrim(&g_cDb->unk70[depth], poly);
        poly++;
    }
    D_801D6658 = poly;
}

typedef struct {
    s32 unk0;
    long interp;
    s32 unk8;
    long flag;
    char pad10[0x20];
    long screen[10];
    long otz[9];
} DeathPointWork;
extern SVECTOR D_801D7518[9];

void func_801B05A4(DeathPointWork* work, SVECTOR* from, SVECTOR* to) {
    s32 i;

    D_801D7518[0] = *from;
    D_801D7518[8] = *to;
    D_801D7518[4].vx = (D_801D7518[0].vx + D_801D7518[8].vx) >> 1;
    D_801D7518[4].vz = (D_801D7518[0].vz + D_801D7518[8].vz) >> 1;
    D_801D7518[2].vx = (D_801D7518[0].vx + D_801D7518[4].vx) >> 1;
    D_801D7518[2].vz = (D_801D7518[0].vz + D_801D7518[4].vz) >> 1;
    D_801D7518[6].vx = (D_801D7518[4].vx + D_801D7518[8].vx) >> 1;
    D_801D7518[6].vz = (D_801D7518[4].vz + D_801D7518[8].vz) >> 1;
    D_801D7518[1].vx = (D_801D7518[0].vx + D_801D7518[2].vx) >> 1;
    D_801D7518[1].vz = (D_801D7518[0].vz + D_801D7518[2].vz) >> 1;
    D_801D7518[3].vx = (D_801D7518[2].vx + D_801D7518[4].vx) >> 1;
    D_801D7518[3].vz = (D_801D7518[2].vz + D_801D7518[4].vz) >> 1;
    D_801D7518[5].vx = (D_801D7518[4].vx + D_801D7518[6].vx) >> 1;
    D_801D7518[5].vz = (D_801D7518[4].vz + D_801D7518[6].vz) >> 1;
    D_801D7518[7].vx = (D_801D7518[6].vx + D_801D7518[8].vx) >> 1;
    D_801D7518[7].vz = (D_801D7518[6].vz + D_801D7518[8].vz) >> 1;

    for (i = 0; i < 9; i++) {
        D_801D7518[i].vy = (u16)from->vy;
        work->otz[i] = RotTransPers(&D_801D7518[i], &work->screen[i], &work->interp, &work->flag);
    }
}

void func_801B07A8(DeathQuadParams* work, s32 topColor, s32 bottomColor) {
    POLY_G4* poly;
    s32 depth;

    poly = D_801D6658;
    depth = (work->DepthBias + work->Depth) >> 3;
    *(s32*)&poly->x0 = work->TopLeft;
    *(s32*)&poly->x1 = work->TopRight;
    *(s32*)&poly->x2 = work->BottomLeft;
    *(s32*)&poly->x3 = work->BottomRight;
    setlen(poly, 8);
    *(s32*)&poly->r0 = topColor;
    *(s32*)&poly->r1 = topColor;
    *(s32*)&poly->r2 = bottomColor;
    *(s32*)&poly->r3 = bottomColor;
    setcode(poly, 0x3A);
    addPrim(&g_cDb->unk70[depth], poly);
    poly++;
    D_801D6658 = poly;
}

void func_801B0858(DeathQuadParams* work, s32 frame, s32 frames) {
    POLY_G4* poly;
    s32 topColor;
    s32 bottomColor;
    s32 depth;

    DpqColor((CVECTOR*)&work->Color, (0x1000 / frames) * frame, (CVECTOR*)&work->TopColor);
    poly = D_801D6658;
    topColor = work->TopColor;
    bottomColor = work->BottomColor;
    depth = (work->DepthBias + work->Depth) >> 3;
    *(s32*)&poly->x0 = work->TopRight;
    *(s32*)&poly->x1 = work->TopLeft;
    *(s32*)&poly->x2 = work->BottomRight;
    *(s32*)&poly->x3 = work->BottomLeft;
    *(s32*)&poly->r0 = topColor;
    *(s32*)&poly->r1 = topColor;
    *(s32*)&poly->r2 = bottomColor;
    *(s32*)&poly->r3 = bottomColor;
    setlen(poly, 8);
    setcode(poly, 0x3A);
    addPrim(&g_cDb->unk70[depth], poly);
    poly++;
    D_801D6658 = poly;
}

static void func_801B0978(WpsiLineWork* work, SVECTOR* from, SVECTOR* to) {
    work->otz = RotTransPers(from, (long*)&work->screen[0], &work->interp, &work->flag);
    RotTransPers(to, (long*)&work->screen[1], &work->interp, &work->flag);
}

static void func_801B09EC(Lv4JibakLineWork* work, SVECTOR* from, SVECTOR* to, s32 color) {
    LINE_G2* line;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    line = D_801D6658;
    work->otz = RotTransPers(from, (long*)&line->x0, &work->interp, &work->flag);
    RotTransPers(to, (long*)&line->x1, &work->interp, &work->flag);
    *(s32*)&line->r0 = color;
    *(s32*)&line->r1 = color;
    setlen(line, 4);
    setcode(line, 0x52);
    addPrim(&g_cDb->unk70[work->otz >> 2], line);
    line++;
    D_801D6658 = line;
}

MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);

void func_801B0B1C(MATRIX* matrix, SVECTOR* from, SVECTOR* to) {
    SVECTOR offset;
    MATRIX inverse;
    MATRIX combined;

    offset.vx = matrix->t[0] - g_BattleWorldView.m.t[0];
    offset.vy = matrix->t[1] - g_BattleWorldView.m.t[1];
    offset.vz = matrix->t[2] - g_BattleWorldView.m.t[2];
    TransposeMatrix(&g_BattleWorldView.m, &inverse);
    ApplyMatrixSV(&inverse, &offset, &offset);
    MulMatrix0(&inverse, matrix, &combined);
    ApplyMatrixSV(&combined, from, to);
    to->vx += offset.vx;
    to->vy += offset.vy;
    to->vz += offset.vz;
}

void func_801B0C20(s32 append) {
    SVECTOR from;
    SVECTOR to;
    s32 total;
    s32 start;
    s32 index;
    s32 next;
    s32 frame;
    DeathQuadParams* work = (DeathQuadParams*)0x1F800000;

    func_801B0B1C(&D_80153E64, &D_801BE614, &from);
    func_801B0B1C(&D_80153E64, &D_801BE61C, &to);
    if (append) {
        index = D_801D6670;
        next = D_801D6674;
        start = D_801D6678;
        D_801D667C[index].From = from;
        D_801D667C[index].To = to;
        start++;
        D_801D667C[index].To.pad = 1;
        index++;
        if (start >= 8) {
            start = 8;
        }
        if (index >= 8) {
            index = 0;
        }
        if (index == next) {
            D_801D667C[index].To.pad = 0;
            start--;
            next = index + 1;
            if (start < 0) {
                start = 0;
            }
            if (next >= 8) {
                next = 0;
            }
        }
        D_801D6670 = index;
        D_801D6674 = next;
        D_801D6678 = start;
    } else {
        if (D_801D6674 != D_801D6670) {
            next = D_801D6674;
            D_801D667C[next].To.pad = 0;
            next++;
            if (next >= 8) {
                next = 0;
            }
            D_801D6674 = next;
        }
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    SetFarColor(0x68, 0x28, 0x28);
    start = D_801D6674;
    total = D_801D6678;
    work->Color = work->TopColor = 0x10;
    func_801B0978((WpsiLineWork*)work, &D_801D667C[start].From, &D_801D667C[start].To);
    frame = 1;
    for (index = start;; index++, frame++) {
        if (index >= 8) {
            index = 0;
        }
        next = index + 1;
        if (next >= 8) {
            next = 0;
        }
        if (D_801D667C[next].To.pad) {
            work->BottomRight = work->TopRight;
            work->BottomLeft = work->TopLeft;
            work->DepthBias = work->Depth;
            work->BottomColor = work->TopColor;
            func_801B0978((WpsiLineWork*)work, &D_801D667C[next].From, &D_801D667C[next].To);
            func_801B0858(work, frame, total);
        } else {
            break;
        }
    }
}

void func_801B0EFC(s32 mode) {
    SVECTOR inner;
    SVECTOR outer;
    s32 color;
    s32 frame;
    s32 frames;
    s32 pointCount;
    s32 colorStep;
    DeathRibbonWork* work = (DeathRibbonWork*)0x1F800000;
    VECTOR* initialDirection;
    s32 writeIndex;
    s32 readIndex;
    s32 count;
    s32 segments;
    s32 i;
    s32 j;
    s32 deltaX;
    s32 deltaZ;

    func_801B0B1C(&D_80153E64, &D_801BE614, &inner);
    work->Direction.vy = 0;
    deltaX = inner.vx - D_801D6668.vx;
    deltaZ = inner.vz - D_801D6668.vz;
    work->Direction.vx = deltaX;
    work->Direction.vz = deltaZ;
    initialDirection = &work->Direction;
    VectorNormal(initialDirection, initialDirection);
    inner.vx = D_801D6668.vx + ((initialDirection->vx * 300) >> 12);
    inner.vz = D_801D6668.vz + ((initialDirection->vz * 300) >> 12);
    outer.vx = D_801D6668.vx + ((initialDirection->vx * 4400) >> 12);
    inner.vy = outer.vy = D_801D6668.vy - 700;
    outer.vz = D_801D6668.vz + ((initialDirection->vz * 4400) >> 12);
    if (mode != 0) {
        if (D_80062D98 == 0) {
            writeIndex = D_801D6670;
            readIndex = D_801D6674;
            count = D_801D6678;
            D_801D667C[writeIndex].From = inner;
            D_801D667C[writeIndex].To = outer;
            D_801D667C[writeIndex].To.pad = 1;
            D_801D667C[writeIndex].Direction = *initialDirection;
            count++;
            writeIndex++;
            if (count >= 8) {
                count = 8;
            }
            if (writeIndex >= 8) {
                writeIndex = 0;
            }
            if (writeIndex == readIndex) {
                D_801D667C[writeIndex].To.pad = 0;
                count--;
                readIndex = writeIndex + 1;
                if (count < 0) {
                    count = 0;
                }
                if (readIndex >= 8) {
                    readIndex = 0;
                }
            }
            D_801D6670 = writeIndex;
            D_801D6674 = readIndex;
            D_801D6678 = count;
        }
    } else if (D_801D6674 != D_801D6670) {
        readIndex = D_801D6674;
        D_801D667C[readIndex].To.pad = 0;
        readIndex++;
        if (readIndex >= 8) {
            readIndex = 0;
        }
        D_801D6674 = readIndex;
    }
    work->EndColor = 0x10;
    work->Color = 0x10;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    func_801B05A4((DeathPointWork*)work, &D_801D667C[D_801D6674].From, &D_801D667C[D_801D6674].To);
    frame = 1;
    writeIndex = D_801D6674;
    frames = D_801D6678;
    for (;;) {
        if (writeIndex >= 8) {
            writeIndex = 0;
        }
        readIndex = writeIndex + 1;
        if (readIndex >= 8) {
            readIndex = 0;
        }
        if (D_801D667C[readIndex].To.pad == 0) {
            break;
        }
        D_801D6D18[0].Inner = D_801D667C[writeIndex].From;
        work->StartInner = D_801D6D18[0].Inner;
        D_801D6D18[0].Outer = D_801D667C[writeIndex].To;
        work->StartOuter = D_801D6D18[0].Outer;
        work->Direction.vy = 0;
        work->Direction.vx = work->StartInner.vx - D_801D6668.vx;
        work->Direction.vz = work->StartInner.vz - D_801D6668.vz;
        work->InnerRadius = ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&work->Direction, &work->Direction);
        work->InnerRadius = SquareRoot0(work->InnerRadius);
        pointCount = 1;
        work->Direction.vy = 0;
        work->Direction.vx = work->StartOuter.vx - D_801D6668.vx;
        work->Direction.vz = work->StartOuter.vz - D_801D6668.vz;
        work->OuterRadius = ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&work->Direction, &work->Direction);
        work->OuterRadius = SquareRoot0(work->OuterRadius);
        work->Direction.vx = D_801D667C[readIndex].From.vx - D_801D6668.vx;
        work->Direction.vy = 0;
        work->Direction.vz = D_801D667C[readIndex].From.vz - D_801D6668.vz;
        work->InnerStep = ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&work->Direction, &work->Direction);
        work->InnerStep = SquareRoot0(work->InnerStep);
        work->Direction.vx = D_801D667C[readIndex].To.vx - D_801D6668.vx;
        work->Direction.vy = 0;
        work->Direction.vz = D_801D667C[readIndex].To.vz - D_801D6668.vz;
        work->OuterStep = ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&work->Direction, &work->Direction);
        work->OuterStep = SquareRoot0(work->OuterStep);
        work->Direction = D_801D667C[writeIndex].Direction;
        work->NextDirection = D_801D667C[readIndex].Direction;
        color = func_801B007C(&work->Direction, &work->NextDirection, &work->Axis);
        segments = color >> 7;
        if (segments >= 2) {
            work->InnerRadius = (work->InnerRadius - work->InnerStep) / segments;
            work->OuterRadius = (work->OuterRadius - work->OuterStep) / segments;
            work->StartInner.vx -= D_801D6668.vx;
            work->StartInner.vz -= D_801D6668.vz;
            work->StartOuter.vx -= D_801D6668.vx;
            work->OuterStep = work->OuterRadius;
            work->StartOuter.vz -= D_801D6668.vz;
            work->Inner.vy = work->Outer.vy = work->StartInner.vy;
            work->InnerStep = work->InnerRadius;
            for (i = 1; i < segments; i++) {
                work->Inner.vx = work->StartInner.vx - ((work->InnerRadius * work->Direction.vx) >> 12);
                work->Inner.vz = work->StartInner.vz - ((work->InnerRadius * work->Direction.vz) >> 12);
                work->Outer.vx = work->StartOuter.vx - ((work->OuterRadius * work->Direction.vx) >> 12);
                work->Outer.vz = work->StartOuter.vz - ((work->OuterRadius * work->Direction.vz) >> 12);
                work->InnerRadius += work->InnerStep;
                work->OuterRadius += work->OuterStep;
                func_801B0158(i << 7, &work->Rotation, &work->Axis);
                ApplyMatrixSV(&work->Rotation, &work->Inner, &work->Inner);
                ApplyMatrixSV(&work->Rotation, &work->Outer, &work->Outer);
                D_801D6D18[i].Inner.vx = work->Inner.vx + D_801D6668.vx;
                D_801D6D18[i].Inner.vz = work->Inner.vz + D_801D6668.vz;
                pointCount++;
                D_801D6D18[i].Outer.vx = work->Outer.vx + D_801D6668.vx;
                D_801D6D18[i].Outer.vz = work->Outer.vz + D_801D6668.vz;
                D_801D6D18[i].Inner.vy = D_801D6D18[i].Outer.vy = work->Inner.vy;
            }
            segments--;
        } else {
            segments = 0;
        }
        D_801D6D18[pointCount].Inner = D_801D667C[readIndex].From;
        D_801D6D18[pointCount].Outer = D_801D667C[readIndex].To;
        segments += 2;
        D_801D667C[writeIndex].From.vx += (work->Direction.vx * 800) >> 12;
        D_801D667C[writeIndex].From.vz += (work->Direction.vz * 800) >> 12;
        D_801D667C[writeIndex].To.vx += (work->Direction.vx * 1600) >> 12;
        D_801D667C[writeIndex].To.vz += (work->Direction.vz * 1600) >> 12;
        colorStep = (0x1000 / frames) * frame;
        work->PreviousColor = work->EndColor;
        SetFarColor(120, 26, 26);
        DpqColor((CVECTOR*)&work->Color, colorStep, (CVECTOR*)&work->EndColor);
        SetRotMatrix(&g_BattleWorldView.m);
        SetTransMatrix(&g_BattleWorldView.m);
        color = work->PreviousColor;
        pointCount = 0x1000 / segments;
        for (i = 1; i < segments; i++) {
            for (j = 0; j < 9; j++) {
                work->BottomScreen[j] = work->TopScreen[j];
                work->BottomScreen[j + 10] = work->TopScreen[j + 10];
            }
            func_801B05A4((DeathPointWork*)work, &D_801D6D18[i].Inner, &D_801D6D18[i].Outer);
            j = pointCount * i;
            count = color;
            SetFarColor(((CVECTOR*)&work->EndColor)->r, ((CVECTOR*)&work->EndColor)->g, ((CVECTOR*)&work->EndColor)->b);
            DpqColor((CVECTOR*)&work->PreviousColor, j, (CVECTOR*)&color);
            func_801B0494((DeathStripWork*)work, color, count);
        }
        writeIndex++;
        frame++;
    }
}

typedef struct {
    u8 bytes[8];
} Block;

void func_801B0C20(s32 append);
void func_801B0EFC(s32 mode);
extern s16 D_801517B4;

void func_801B1AF4(void) {
    s32 unused[12]; // 48 bytes of frame that the function never uses
    Hari1000Data* effect;
    s16* event;
    s32 count;
    u32 slot;
    u16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 1) {
        event = BattleEventQueuePush(1);
        *(Block*)&event[2] = *(Block*)&effect->Pos;
        event[8] = (u16)effect->Velocity.vx + 0x800 & 0xFFF;
        BattleAkaoCommand(0x29, BattlePositionToStereoPan(&effect->Pos), 0x1A4);
    } else if (effect->AnimationFrame == 0x37) {
        BattleEventQueuePush(2);
    }
    frame = (u16)effect->AnimationFrame;
    if ((u32)(frame - 0x18) < 0x10U) {
        if ((s16)frame < 0x1F) {
            func_801B0C20(1);
        } else {
            func_801B0C20(0);
        }
    } else {
        if ((s16)frame == 1) {
            s32 offset = 0x1E0;
            D_801D6670 = 0;
            D_801D6674 = 0;
            D_801D6678 = 0;
            do {
                *(s16*)((u8*)&D_801D667C[0].To.pad + offset) = 0;
                offset -= 0x20;
            } while (offset >= 0);
        }
    }
    if (effect->AnimationFrame == 0x18) {
        BattleAkaoCommand(0x29, BattlePositionToStereoPan(&effect->Pos), 0x1A3);
    }
    if (effect->AnimationFrame == 0x28) {
        count = 0;
        for (slot = 0; (s32)slot < 0xA; slot++) {
            if ((1 << slot) & D_801D6660) {
                func_800D5774(slot);
                if ((D_801517B4 >> slot) & 1) {
                    count++;
                }
            }
        }
        if (count != 0) {
            BattleAkaoCommand(0x29, BattlePositionToStereoPan(&effect->Pos), 0x1A8);
        }
    }
    if (effect->AnimationFrame >= 0x41) {
        effect->StartFrame = -1;
    }
    effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
}

void func_801B1D20(void) {
    s32 unused[12]; // 48 bytes of frame that the function never uses
    Hari1000Data* effect;
    s16* event;
    u32 slot;
    u16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 1) {
        event = BattleEventQueuePush(1);
        *(Block*)&event[2] = *(Block*)&effect->Pos;
        event[8] = effect->Velocity.vx;
        BattleAkaoCommand(0x29, BattlePositionToStereoPan(&effect->Pos), 0x1A4);
    } else if (effect->AnimationFrame == 0x37) {
        BattleEventQueuePush(2);
    }
    frame = (u16)effect->AnimationFrame;
    if ((u32)(frame - 0x19) < 0x13U) {
        if ((s16)frame < 0x1F) {
            func_801B0EFC(1);
        } else {
            func_801B0EFC(0);
        }
    } else {
        if ((s16)frame == 1) {
            s32 offset = 0x1E0;
            D_801D6670 = 0;
            D_801D6674 = 0;
            D_801D6678 = 0;
            do {
                *(s16*)((u8*)&D_801D667C[0].To.pad + offset) = 0;
                offset -= 0x20;
            } while (offset >= 0);
        }
    }
    if (effect->AnimationFrame == 0x18) {
        BattleAkaoCommand(0x29, BattlePositionToStereoPan(&effect->Pos), 0x1A3);
    }
    if (effect->AnimationFrame == 0x28) {
        for (slot = 0; (s32)slot < 10; slot++) {
            if ((1 << slot) & D_801D6660) {
                func_800D5774(slot);
            }
        }
        BattleAkaoCommand(0x29, BattlePositionToStereoPan(&effect->Pos), 0x1A8);
    }
    if (effect->AnimationFrame >= 0x41) {
        effect->StartFrame = -1;
    }
    effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
}

void func_801B1F14(void) {
    Hari1000Data* effect;
    SVECTOR* center;
    VECTOR direction;
    MATRIX* matrix;
    DR_MODE* mode;
    s32 i = 0;
    s32 index;
    s32 distance;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801BE634.frameIndex = effect->AnimationFrame;
    center = &D_801D6668;
    index = effect->unk18;
    for (; i < 4; i++) {
        if (D_80062D98 == 0) {
            direction.vx = D_801D6880[index].vx - center->vx;
            direction.vy = D_801D6880[index].vy - center->vy;
            direction.vz = D_801D6880[index].vz - center->vz;
            distance = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&direction, &direction)) >> 5;
            D_801D6880[index].vx += (distance * direction.vx) >> 12;
            D_801D6880[index].vy += (distance * direction.vy) >> 12;
            D_801D6880[index].vz += (distance * direction.vz) >> 12;
        }
        matrix = BattleSetBillboardMatrix(&D_801D6880[index], D_801D6880[index].pad, 0);
        if (matrix->t[2] > 0) {
            mode = D_801D6658;
            SetDrawMode(mode, 0, 1, 0x20, NULL);
            addPrim(&g_cDb->unk70[matrix->t[2] >> 4], mode);
            D_801D6658 = ++mode;
        }
        D_801D6658 = func_800D4D90(&D_801BE634, (u_long**)g_cDb->unk70, 12, D_801D6658);
        index++;
        if (index >= 0x90) {
            index = 0;
        }
    }
    if (effect->AnimationFrame >= 11) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2228(void) {
    u16* frameSlot;
    Hari1000Data* effect;
    SVECTOR rotation;
    SVECTOR position;
    MATRIX matrix;
    MATRIX* billboard;
    DR_MODE* prim;
    s8 fade;

    frameSlot = &D_801BE640.frameIndex;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    *frameSlot = (u16)effect->AnimationFrame;
    fade = 0x30 - (effect->AnimationFrame * 4);
    rotation.vx = 0;
    D_801BE640.color.b = fade;
    D_801BE640.color.g = fade;
    D_801BE640.color.r = fade;
    rotation.vy = (u16)effect->Velocity.vx;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    position.vx = (u16)effect->Velocity.pad;
    position.vy = 0;
    position.vz = 0;
    ApplyMatrixSV(&matrix, &position, &position);
    position.vx += (u16)effect->Pos.vx;
    position.vy += (u16)effect->Pos.vy;
    position.vz += (u16)effect->Pos.vz;
    billboard = BattleSetBillboardMatrix(&position, (s32)effect->Velocity.vz, 0);
    if (billboard->t[2] > 0) {
        prim = D_801D6658;
        SetDrawMode(prim, 0, 1, 0x20, NULL);
        addPrim(&g_cDb->unk70[billboard->t[2] >> 4], prim);
        prim++;
        D_801D6658 = prim;
    }
    D_801D6658 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u_long**)g_cDb->unk70, 0xC, D_801D6658);
    if (effect->AnimationFrame >= 0xB) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vy += effect->Scale;
        effect->Velocity.vx -= effect->Velocity.vy;
        effect->Velocity.vz += effect->Velocity.vz >> 8;
        effect->Velocity.pad += effect->DepthBias;
        effect->AnimationFrame++;
    }
}

void func_801B2478(void) {
    Hari1000Data* effect;
    SVECTOR* center;
    VECTOR direction;
    MATRIX* matrix;
    DR_MODE* mode;
    s32 i = 0;
    s32 index;
    s32 distance;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801BE64C.frameIndex = effect->AnimationFrame;
    center = &D_801D6668;
    index = effect->unk18;
    for (; i < 4; i++) {
        if (D_80062D98 == 0) {
            direction.vx = center->vx - D_801D6880[index].vx;
            direction.vy = center->vy - D_801D6880[index].vy;
            direction.vz = center->vz - D_801D6880[index].vz;
            distance = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&direction, &direction)) >> 6;
            D_801D6880[index].vx += (distance * direction.vx) >> 12;
            D_801D6880[index].vy += (distance * direction.vy) >> 12;
            D_801D6880[index].vz += (distance * direction.vz) >> 12;
        }
        matrix = BattleSetBillboardMatrix(&D_801D6880[index], D_801D6880[index].pad, 0);
        if (matrix->t[2] > 0) {
            mode = D_801D6658;
            SetDrawMode(mode, 0, 1, 0x20, NULL);
            addPrim(&g_cDb->unk70[matrix->t[2] >> 4], mode);
            D_801D6658 = ++mode;
        }
        D_801D6658 = func_800D4D90(&D_801BE64C, (u_long**)g_cDb->unk70, 12, D_801D6658);
        index++;
        if (index >= 0x90) {
            index = 0;
        }
    }
    if (effect->AnimationFrame >= 11) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B278C(void) {
    Hari1000Data* effect;
    Hari1000Data* child;
    s32 index;
    s32 i;
    s32 scale;
    s32 scaleFactor;
    s16 intensity;
    s32 frame;
    u16* animationFrame;
    void (*callback)(void);

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 30) {
            callback = func_801B1AF4;
            if (effect->unk18 != 0) {
                callback = func_801B1D20;
            }
            child = &g_BattleEffectSlots[BattleEffectRegister(callback)];
            child->Pos = effect->Pos;
            child->Velocity.vx = (u16)effect->Velocity.vx;
        }
        if ((u32)((u16)effect->AnimationFrame - 1) < 16U) {
            scaleFactor = 0x12AA;
            index = D_801D687C;
            g_BattleEffectSlots[BattleEffectRegister(func_801B2478)].unk18 = index;
            for (i = 0; i < 4; i++) {
                scale = rand() % 4096 + 2048;
                D_801D6880[index].vx = (u16)effect->Pos.vx + rand() % 1800 - 900;
                D_801D6880[index].vy = (u16)effect->Pos.vy - 2650;
                D_801D6880[index].vz = (u16)effect->Pos.vz + rand() % 1800 - 900;
                D_801D6880[index].pad = (scaleFactor * scale) >> 12;
                index++;
                if (index >= 144) {
                    index = 0;
                }
            }
            D_801D687C = index;
        }
        if ((u32)((u16)effect->AnimationFrame - 6) < 21U) {
            scaleFactor = 0x12AA;
            for (i = 0; i < 5; i++) {
                scale = rand() % 2048 + 1792;
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2228)];
                child->Pos = effect->Pos;
                child->Pos.vy = (u16)child->Pos.vy - 2550;
                {
                    s32 angle = ((i + D_801D687C) & 0xFFF) << 6;
                    child->Velocity.vx = angle;
                }
                child->Velocity.vy = rand() % 28 + 32;
                child->Velocity.vz = (scaleFactor * scale) >> 12;
                child->Velocity.pad = rand() % 30 + 28;
                child->Scale = rand() % 60 + 220;
                child->DepthBias = rand() % 15 + 20;
            }
        }
        if ((u32)((u16)effect->AnimationFrame - 21) < 75U) {
            scaleFactor = 0x12AA;
            index = D_801D687C;
            g_BattleEffectSlots[BattleEffectRegister(func_801B1F14)].unk18 = index;
            effect->Velocity.pad = (u16)effect->Velocity.pad + 1;
            if (effect->Velocity.pad >= 5) {
                effect->Velocity.pad = 5;
            }
            for (i = 0; i < effect->Velocity.pad; i++) {
                scale = rand() % 3072 + 1792;
                D_801D6880[index].vx = (u16)effect->Pos.vx + rand() % 1100 - 550;
                D_801D6880[index].vy = (u16)effect->Pos.vy;
                D_801D6880[index].vz = (u16)effect->Pos.vz + rand() % 1100 - 550;
                D_801D6880[index].pad = (scaleFactor * scale) >> 12;
                index++;
                if (index >= 144) {
                    index = 0;
                }
            }
            D_801D687C = index;
        }
        frame = effect->AnimationFrame;
        if (frame < 10) {
            D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
            intensity = effect->AnimationFrame * 204;
        } else if (frame >= 95) {
            intensity = 2048 - ((frame - 95) << 8);
            if (intensity < 0) {
                intensity = 0;
            }
        } else {
            intensity = 2048;
        }
        if (effect->AnimationFrame >= 103) {
            intensity = 0;
            effect->StartFrame = -1;
        }
        D_800F5B74 = intensity;
        animationFrame = (u16*)&effect->AnimationFrame;
        (*animationFrame)++;
    }
}

extern s32 D_801D6660;
extern s32 D_801D6664;
extern SVECTOR D_801D6668;
extern VECTOR D_801BE624;
extern VECTOR D_801D6D00;
extern SVECTOR D_801D6D10;
extern Hari1000Data g_BattleEffectSlots[];
void func_801B278C(void);

void func_801B2E14(void) {
    SVECTOR rot;
    SVECTOR offset;
    MATRIX matrix;
    VECTOR axis;
    Hari1000Data* effect;
    Hari1000Data* slots;
    u32 facing;
    s32 i;
    s32 count;
    s32 target;
    s32 distance;
    s32 angle;

    for (i = 0, count = 0; i < 10; i++) {
        if ((1 << i) & D_801D6660) {
            count++;
            if (count == 1) {
                target = i;
            }
        }
    }
    slots = g_BattleEffectSlots;
    effect = &slots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    if (count == 1 && g_BattleModels[D_801D6664].currentActionId != 0x14) {
        effect = &slots[BattleEffectRegister(func_801B278C)];
        BattleGetPartPosition(target, g_BattleModels[target].boneIndices[10], &effect->Pos);
        distance = g_BattleModels[target].collisionRadius + 0xE0;
        if (distance >= 0x76D) {
            distance = 0x76C;
        }
        facing = (u16)g_BattleModels[target].rootRot.vy;
        effect->Velocity.vz = distance;
        effect->Velocity.pad = 0;
        effect->unk18 = 0;
        effect->Velocity.vx = facing;
    } else {
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B278C)];
        BattleGetPartPosition(D_801D6664, g_BattleModels[D_801D6664].boneIndices[10], &effect->Pos);
        distance = g_BattleModels[D_801D6664].collisionRadius + 0x1C0;
        if (distance >= 0x76D) {
            distance = 0x76C;
        }
        effect->Velocity.vz = distance;
        effect->Velocity.pad = 0;
        effect->unk18 = 1;
        BattleEntityGetCenter(D_801D6660, &D_801D6D10);
        D_801D6D00.vx = D_801D6D10.vx - effect->Pos.vx;
        D_801D6D00.vy = 0;
        D_801D6D00.vz = D_801D6D10.vz - effect->Pos.vz;
        VectorNormal(&D_801D6D00, &D_801D6D00);
        angle = func_801B007C(&D_801BE624, &D_801D6D00, &axis);
        effect->Velocity.vx = angle;
        if (axis.vy < 0) {
            effect->Velocity.vx = -angle;
        }
    }
    rot.vx = 0;
    rot.vy = effect->Velocity.vx;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -distance;
    ApplyMatrixSV(&matrix, &offset, &offset);
    effect->Pos.vx = (u16)effect->Pos.vx + (u16)offset.vx;
    effect->Pos.vy = (u16)effect->Pos.vy + 300 + (u16)offset.vy;
    effect->Pos.vz = (u16)effect->Pos.vz + (u16)offset.vz;
    if (effect->Pos.vy > 0) {
        effect->Pos.vy = 0;
    }
    D_801D6668 = effect->Pos;
    BattleAkaoCommand(0x28, BattlePositionToStereoPan(&effect->Pos), 0x1A5);
}

extern u_long D_801B3248[];
extern s32 D_801D6664;

void func_801B2E14(void);

void func_801B31B4(s32 targetMask, s32 callbackArg) {
    D_801D665C = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B3248, 0, 0, 0);
    BattleEffectRegister(func_801B2E14);
    D_801D6660 = targetMask;
    D_801D6664 = callbackArg;
    D_801D687C = 0;
}
