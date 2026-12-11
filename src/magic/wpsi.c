//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern VECTOR D_801D2C14;
extern VECTOR D_801D2C24;
extern SVECTOR D_801D2C04;
extern SVECTOR D_801D2C0C;
extern SVECTOR D_801D2C44;
void func_801B1274(void);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ long interp;
    /* 0x08 */ long otz;
    /* 0x0C */ long flag;
    /* 0x10 */ char pad10[0x30];
    /* 0x40 */ DVECTOR screen[2];
} WpsiLineWork;

typedef struct {
    /* 0x00 */ s32 writeIndex;
    /* 0x04 */ s32 readIndex;
    /* 0x08 */ s32 count;
    /* 0x0C */ SVECTOR* points[24];
} WpsiPointQueue;

extern WpsiPointQueue D_801D2C4C[2];
extern VECTOR D_801BABE0;

typedef struct {
    /* 0x00 */ char pad00[0x08];
    /* 0x08 */ s32 unk8;
    /* 0x0C */ char pad0C[0x34];
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 unk54;
    /* 0x58 */ s32 unk58;
    /* 0x5C */ s32 unk5C;
} WpsiQuadParams;

extern s32 D_801B95A8[];

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} WpbaBlock; // copied with lwl/lwr pairs at offsets 0x04..0x0B

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ WpbaBlock unk4;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ char pad14[0x8];
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} WpbaData;

typedef struct {
    /* 0x00 */ CVECTOR Color;
    /* 0x04 */ CVECTOR InnerColor;
    /* 0x08 */ s32 Angle;
    /* 0x0C */ s32 AngleStep;
    /* 0x10 */ s32 Width;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
} WpsiTrailParams;

extern WpsiTrailParams D_801D2EA4[2];
extern WpbaBlock D_801D2C3C;
void func_801B1834(void);
void func_801B0B00(void);

extern s32 D_801D2BF8;
extern s32 D_801D2BFC;
extern s32 D_801D2C00;
void func_801B22E4(void);
extern WpbaData g_BattleEffectSlots[];

extern s32 D_801BA12C[];

extern s32 D_801B8BF0[];

extern s32 D_801B814C[];

extern s32 D_801B7748[];

extern s32 D_801B6CBC[];

extern s32 D_801B63C8[];

extern s32 D_801B5B44[];

extern s32 D_801B5020[];

extern s32 D_801B466C[];

extern s32 D_801B30CC[];

extern s32 D_801B2564[];

extern s32 D_801B3B48[];

extern s32 D_801B28E8[];
extern s32* D_801D2C34;
extern s32 D_801D2C38;
void func_801B24B0(s32 targetMask, s32 callbackArg);

extern void* D_801D2BF0;
extern char D_801BABF0[];
extern char D_801C6BF0[];
extern s32* D_801D2BF4;

static void func_801B0000(void) {
    D_801D2BF0 = g_dbIndex == 0 ? D_801BABF0 : D_801C6BF0;
    if (g_BattleEffectCount < 2) {
        *D_801D2BF4 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) {
    D_801D2C34 = D_801B2564;
    D_801D2C38 = 0;
    func_801B24B0(targetMask, callbackArg);
}

static void func_801B008C(s32 targetMask, s32 callbackArg) {
    D_801D2C34 = D_801B28E8;
    D_801D2C38 = 0;
    func_801B24B0(targetMask, callbackArg);
}

static void func_801B00C4(s32 targetMask, s32 callbackArg) {
    D_801D2C34 = D_801B30CC;
    D_801D2C38 = 0;
    func_801B24B0(targetMask, callbackArg);
}

static void func_801B00FC(s32 targetMask, s32 callbackArg) {
    D_801D2C34 = D_801B3B48;
    D_801D2C38 = 1;
    func_801B24B0(targetMask, callbackArg);
}

static void func_801B0138(s32 targetMask, s32 callbackArg) {
    D_801D2C34 = D_801B466C;
    D_801D2C38 = 0;
    func_801B24B0(targetMask, callbackArg);
}

static void func_801B0170(s32 targetMask, s32 callbackArg) {
    D_801D2C34 = D_801B5020;
    D_801D2C38 = 1;
    func_801B24B0(targetMask, callbackArg);
}

static void func_801B01AC(s32 targetMask, s32 callbackArg) {
    D_801D2C34 = D_801B5B44;
    D_801D2C38 = 0;
    func_801B24B0(targetMask, callbackArg);
}

static void func_801B01E4(s32 targetMask, s32 callbackArg) {
    D_801D2C34 = D_801B63C8;
    D_801D2C38 = 0;
    func_801B24B0(targetMask, callbackArg);
}

static void func_801B021C(s32 targetMask, s32 callbackArg) {
    D_801D2C34 = D_801B6CBC;
    D_801D2C38 = 0;
    func_801B24B0(targetMask, callbackArg);
}

static void func_801B0254(s32 targetMask, s32 callbackArg) {
    D_801D2C34 = D_801B7748;
    D_801D2C38 = 0;
    func_801B24B0(targetMask, callbackArg);
}

static void func_801B028C(s32 targetMask, s32 callbackArg) {
    D_801D2C34 = D_801B814C;
    D_801D2C38 = 1;
    func_801B24B0(targetMask, callbackArg);
}

static void func_801B02C8(s32 targetMask, s32 callbackArg) {
    D_801D2C34 = D_801B8BF0;
    D_801D2C38 = 0;
    func_801B24B0(targetMask, callbackArg);
}

static void func_801B0300(s32 targetMask, s32 callbackArg) {
    D_801D2C34 = D_801B95A8;
    D_801D2C38 = 2;
    func_801B24B0(targetMask, callbackArg);
}

static void func_801B033C(s32 targetMask, s32 callbackArg) {
    D_801D2C34 = D_801BA12C;
    D_801D2C38 = 0;
    func_801B24B0(targetMask, callbackArg);
}

static s32 func_801B0374(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B0450(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

static void func_801B05CC(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static s16 func_801B06A8(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

void DpqColor(CVECTOR* color, s32 depth, CVECTOR* out);

void func_801B078C(WpsiQuadParams* arg0, s32 arg1, s32 arg2) {
    POLY_G4* poly;
    s32 color0;
    s32 color1;
    s32 depth;

    DpqColor((CVECTOR*)&arg0->unk54, (0x1000 / arg2) * arg1, (CVECTOR*)&arg0->unk58);
    poly = D_801D2BF0;
    color0 = arg0->unk58;
    color1 = arg0->unk5C;
    depth = (arg0->unk50 + arg0->unk8) >> 3;
    if (depth > 0) {
        *(s32*)&poly->x0 = arg0->unk40;
        *(s32*)&poly->x1 = arg0->unk44;
        *(s32*)&poly->x2 = arg0->unk48;
        *(s32*)&poly->x3 = arg0->unk4C;
        setlen(poly, 8);
        *(s32*)&poly->r0 = color0;
        *(s32*)&poly->r1 = color0;
        *(s32*)&poly->r2 = color1;
        *(s32*)&poly->r3 = color1;
        setcode(poly, 0x3A);
        addPrim(&g_cDb->unk70[depth], poly);
        poly++;
    }
    D_801D2BF0 = poly;
}

static void func_801B08B4(WpsiLineWork* work, SVECTOR* from, SVECTOR* to) {
    work->otz = RotTransPers(from, (long*)&work->screen[0], &work->interp, &work->flag);
    RotTransPers(to, (long*)&work->screen[1], &work->interp, &work->flag);
}

static void func_801B0928(SVECTOR* from, SVECTOR* to, s32 color) {
    long interp;
    long flag;
    s32 depth;
    LINE_G2* line;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    line = D_801D2BF0;
    depth = RotTransPers(from, (long*)&line->x0, &interp, &flag);
    RotTransPers(to, (long*)&line->x1, &interp, &flag);
    *(s32*)&line->r0 = color;
    *(s32*)&line->r1 = color;
    setlen(line, 4);
    setcode(line, 0x52);
    addPrim(&g_cDb->unk70[depth >> 2], line);
    line++;
    D_801D2BF0 = line;
}

void func_801B0A2C(void) {
    WpsiPointQueue* queue;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        queue = &D_801D2C4C[i];
        queue->count = 0;
        queue->readIndex = 0;
        D_801D2C4C[i].writeIndex = 0;
        for (j = 23; j >= 0; j--) {
            D_801D2C4C[i].points[j] = NULL;
        }
    }
}

static void func_801B0A8C(WpsiPointQueue* queue, SVECTOR* point) {
    s32 writeIndex;
    s32 readIndex;
    s32 count;

    writeIndex = queue->writeIndex;
    readIndex = queue->readIndex;
    count = queue->count;
    queue->points[writeIndex++] = point;
    count++;
    if (count >= 24) {
        count = 24;
    }
    if (writeIndex >= 24) {
        writeIndex = 0;
    }
    if (writeIndex == readIndex) {
        count--;
        if (count < 0) {
            count = 0;
        }
        readIndex++;
        if (readIndex >= 24) {
            readIndex = 0;
        }
    }
    queue->writeIndex = writeIndex;
    queue->readIndex = readIndex;
    queue->count = count;
}

typedef union {
    WpsiLineWork line;
    WpsiQuadParams quad;
    struct {
        u8 pad00[0x10];
        SVECTOR Origin;
        SVECTOR Previous;
        SVECTOR Midpoint;
        u8 pad28[8];
        SVECTOR From;
        SVECTOR To;
        u8 pad40[0x20];
        s32 Height;
        s32 unk64;
        s32 Angle;
        s32 unk6C;
        SVECTOR Rotation;
        MATRIX Alignment;
        MATRIX Local;
        VECTOR Direction;
        VECTOR Axis;
    } vectors;
} WpsiScratch;

extern SVECTOR D_801D2D24[2][24];

void func_801B0B00(void) {
    WpbaData* effect;
    s32 index;
    s32 radius;
    s32 segments;
    s32 phase;
    SVECTOR* rotation;
    MATRIX* alignment;
    WpsiScratch* scratch;
    WpsiPointQueue* queue;
    WpsiTrailParams* params;
    SVECTOR* points;
    SVECTOR* origin;
    SVECTOR* previous;
    SVECTOR* midpoint;
    SVECTOR* to;
    SVECTOR* point;
    MATRIX* local;
    SVECTOR* from;
    s32 nextIndex;
    s32 segment;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scratch = (WpsiScratch*)0x1F800000;
    queue = &D_801D2C4C[effect->unk1C];
    params = &D_801D2EA4[effect->unk1C];
    points = D_801D2D24[effect->unk1C];
    if (D_80062D98 == 0) {
        origin = &scratch->vectors.Origin;
        *origin = *(SVECTOR*)&D_801D2C3C;
        previous = &scratch->vectors.Previous;
        *previous = D_801D2C44;
        scratch->vectors.Midpoint.vx = (origin->vx + previous->vx) >> 1;
        scratch->vectors.Midpoint.vy = (scratch->vectors.Origin.vy + scratch->vectors.Previous.vy) >> 1;
        scratch->vectors.Midpoint.vz = (scratch->vectors.Origin.vz + scratch->vectors.Previous.vz) >> 1;
        points[queue->writeIndex].vx = (scratch->vectors.Midpoint.vx + previous->vx) >> 1;
        points[queue->writeIndex].vy = (scratch->vectors.Midpoint.vy + scratch->vectors.Previous.vy) >> 1;
        points[queue->writeIndex].vz = (scratch->vectors.Midpoint.vz + scratch->vectors.Previous.vz) >> 1;
        func_801B0A8C(queue, &points[queue->writeIndex]);
        midpoint = &scratch->vectors.Midpoint;
        points[queue->writeIndex] = *midpoint;
        func_801B0A8C(queue, &points[queue->writeIndex]);
        points[queue->writeIndex].vx = (midpoint->vx + origin->vx) >> 1;
        points[queue->writeIndex].vy = (scratch->vectors.Midpoint.vy + scratch->vectors.Origin.vy) >> 1;
        points[queue->writeIndex].vz = (scratch->vectors.Midpoint.vz + scratch->vectors.Origin.vz) >> 1;
        func_801B0A8C(queue, &points[queue->writeIndex]);
        points[queue->writeIndex] = *origin;
        func_801B0A8C(queue, &points[queue->writeIndex]);
    }
    func_801B0450(func_801B0374(&D_801BABE0, &D_801D2C24, &scratch->vectors.Axis), &scratch->vectors.Alignment,
                  &scratch->vectors.Axis);
    ApplyMatrixLV(&scratch->vectors.Alignment, &D_801BABE0, &scratch->vectors.Direction);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    SetFarColor(params->Color.r, params->Color.g, params->Color.b);
    // index holds the colour word for the second store: it gives the target's register order.
    index = scratch->quad.unk58 = *(s32*)&params->InnerColor;
    scratch->quad.unk54 = index;
    phase = effect->AnimationFrame * params->AngleStep + params->Angle;
    scratch->vectors.Height = params->unk18;
    scratch->vectors.Angle = params->unk24;
    index = queue->writeIndex - 1;
    segments = queue->count - 1;
    radius = params->unk30;
    if (index < 0) {
        index = 23;
    }
    scratch->vectors.From = *queue->points[index];
    scratch->vectors.From.vx += (-radius * scratch->vectors.Direction.vx) >> 12;
    scratch->vectors.From.vy += (-radius * scratch->vectors.Direction.vy) >> 12;
    scratch->vectors.From.vz += (-radius * scratch->vectors.Direction.vz) >> 12;
    func_801B08B4(&scratch->line, &scratch->vectors.From, &scratch->vectors.From);
    segment = 1;
    if (segments > 0) {
        rotation = &scratch->vectors.Rotation;
        local = &scratch->vectors.Local;
        from = &scratch->vectors.From;
        to = &scratch->vectors.To;
        alignment = &scratch->vectors.Alignment;
        do {
            if (index < 0) {
                index = 23;
            }
            nextIndex = index - 1;
            if (nextIndex < 0) {
                nextIndex = 23;
            }
            phase += params->Width;
            scratch->vectors.From.vx = 0;
            scratch->vectors.From.vz = (u16)radius;
            scratch->vectors.From.vy = scratch->vectors.Height;
            scratch->vectors.Rotation.vz = phase - scratch->vectors.Angle;
            RotMatrixYXZ(rotation, local);
            ApplyMatrixSV(local, from, to);
            ApplyMatrixSV(alignment, to, to);
            scratch->vectors.Rotation.vz = phase + scratch->vectors.Angle;
            RotMatrixYXZ(rotation, local);
            ApplyMatrixSV(local, from, from);
            ApplyMatrixSV(alignment, from, from);
            scratch->vectors.Height += params->unk1C;
            scratch->vectors.Angle += params->unk28;
            point = queue->points[nextIndex];
            index--;
            scratch->vectors.From.vx += (u16)point->vx;
            scratch->vectors.From.vy += (u16)point->vy;
            scratch->vectors.From.vz += (u16)point->vz;
            scratch->vectors.To.vx += (u16)point->vx;
            scratch->vectors.To.vy += (u16)point->vy;
            scratch->vectors.To.vz += (u16)point->vz;
            scratch->quad.unk48 = scratch->quad.unk40;
            scratch->quad.unk4C = scratch->quad.unk44;
            scratch->quad.unk50 = scratch->quad.unk8;
            scratch->quad.unk5C = scratch->quad.unk58;
            SetRotMatrix(&g_BattleWorldView.m);
            SetTransMatrix(&g_BattleWorldView.m);
            func_801B08B4(&scratch->line, from, to);
            func_801B078C(&scratch->quad, segments - segment, segments);
            segment++;
        } while (segment <= segments);
    }
    if (effect->AnimationFrame >= 30) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 13) {
            queue->count -= 2;
        }
        if (queue->count < 2) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1274(void) {
    SVECTOR angle;
    MATRIX matrix;
    MATRIX rotation;
    VECTOR offset;
    VECTOR axis;
    WpbaData* effect;
    s32* model;
    s32 length;
    s32 height;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    length = func_801B0374(&D_801D2C14, &D_801D2C24, &axis) / 190 + 1;
    height = ((rsin(effect->unk4.pad) * -300) >> 12) * length;
    angle.vx = 0;
    angle.vy = 0;
    angle.vz = 0;
    RotMatrix(&angle, &matrix);
    matrix.t[0] = (s32)effect->unk4.vx;
    matrix.t[1] = effect->unk4.vy + height;
    matrix.t[2] = (s32)effect->unk4.vz;
    offset.vx = matrix.t[0] - D_801D2C44.vx;
    offset.vy = matrix.t[1] - D_801D2C44.vy;
    offset.vz = matrix.t[2] - D_801D2C44.vz;
    VectorNormal(&offset, &offset);
    func_801B0450(func_801B0374(&D_801BABE0, &offset, &axis), &rotation, &axis);
    MulMatrix2(&rotation, &matrix);
    if (D_80062D98 == 0 && effect->AnimationFrame < 10) {
        D_801D2C44.vx = matrix.t[0];
        D_801D2C44.vy = matrix.t[1];
        D_801D2C44.vz = matrix.t[2];
    }
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 0x1A4;
    ApplyMatrixLV(&matrix, &offset, &offset);
    matrix.t[0] += offset.vx;
    matrix.t[1] += offset.vy;
    matrix.t[2] += offset.vz;
    SetTransMatrix(&matrix);
    model = D_801D2C34;
    ((ModelRenderDesc*)0x1F800000)->flags = 0x80;
    ((ModelRenderDesc*)0x1F800000)->uvOffset = 0;
    ((ModelRenderDesc*)0x1F800000)->color = 0;
    ((ModelRenderDesc*)0x1F800000)->tpage = 0;
    ((ModelRenderDesc*)0x1F800000)->clut = 0;
    ((ModelRenderDesc*)0x1F800000)->model = model;
    if (effect->AnimationFrame >= 0x16) {
        ((ModelRenderDesc*)0x1F800000)->flags = 0x88;
        ((ModelRenderDesc*)0x1F800000)->color = (effect->AnimationFrame - 0x16) * 0x200;
    }
    SetFarColor(0, 0, 0);
    D_801D2BF0 = func_800D29D4((ModelRenderDesc*)0x1F800000, (u_long**)g_cDb->unk70, 0xC, D_801D2BF0);
    if (effect->AnimationFrame >= 0x1E) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 10) {
            effect->unk4.vx = (u16)effect->unk4.vx + effect->unkC;
            effect->unk4.vy = (u16)effect->unk4.vy + effect->unkE;
            effect->unk4.vz = (u16)effect->unk4.vz + effect->unk10;
            effect->unk4.pad = (u16)effect->unk4.pad + effect->unk12;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B15DC(void) {
    SVECTOR angle;
    MATRIX matrix;
    MATRIX rotation;
    VECTOR offset;
    VECTOR axis;
    WpbaData* effect;
    s32* model;

    angle.vx = 0;
    angle.vy = 0;
    angle.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&angle, &matrix);
    matrix.t[0] = (s32)effect->unk4.vx;
    matrix.t[1] = (s32)effect->unk4.vy;
    matrix.t[2] = (s32)effect->unk4.vz;
    func_801B0450(func_801B0374(&D_801BABE0, &D_801D2C24, &axis), &rotation, &axis);
    MulMatrix2(&rotation, &matrix);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 0x1A4;
    ApplyMatrixLV(&matrix, &offset, &offset);
    matrix.t[0] += offset.vx;
    matrix.t[1] += offset.vy;
    matrix.t[2] += offset.vz;
    SetTransMatrix(&matrix);
    model = D_801D2C34;
    ((ModelRenderDesc*)0x1F800000)->flags = 0x80;
    ((ModelRenderDesc*)0x1F800000)->uvOffset = 0;
    ((ModelRenderDesc*)0x1F800000)->color = 0;
    ((ModelRenderDesc*)0x1F800000)->tpage = 0;
    ((ModelRenderDesc*)0x1F800000)->clut = 0;
    ((ModelRenderDesc*)0x1F800000)->model = model;
    if (effect->AnimationFrame >= 0x16) {
        ((ModelRenderDesc*)0x1F800000)->flags = 0x88;
        ((ModelRenderDesc*)0x1F800000)->color = (effect->AnimationFrame - 0x16) * 0x200;
    }
    SetFarColor(0, 0, 0);
    D_801D2BF0 = func_800D29D4((ModelRenderDesc*)0x1F800000, (u_long**)g_cDb->unk70, 0xC, D_801D2BF0);
    if (effect->AnimationFrame >= 0x1E) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 5) {
            effect->unk4.vx = (u16)effect->unk4.vx + effect->unkC;
            effect->unk4.vy = (u16)effect->unk4.vy + effect->unkE;
            effect->unk4.vz = (u16)effect->unk4.vz + effect->unk10;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1834(void) {
    SVECTOR rot;
    MATRIX transform;
    MATRIX axisRotation;
    VECTOR offset;
    VECTOR axis;
    WpbaData* effect;
    s32* model;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rot, &transform);
    transform.t[0] = effect->unk4.vx;
    transform.t[1] = effect->unk4.vy;
    transform.t[2] = effect->unk4.vz;
    func_801B0450(func_801B0374(&D_801BABE0, &D_801D2C24, &axis), &axisRotation, &axis);
    MulMatrix2(&axisRotation, &transform);
    CompMatrix(&g_BattleWorldView.m, &transform, &transform);
    SetRotMatrix(&transform);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 0x1A4;
    ApplyMatrixLV(&transform, &offset, &offset);
    transform.t[0] += offset.vx;
    transform.t[1] += offset.vy;
    transform.t[2] += offset.vz;
    SetTransMatrix(&transform);
    model = D_801D2C34;
    ((ModelRenderDesc*)0x1F800000)->flags = 0x80;
    ((ModelRenderDesc*)0x1F800000)->uvOffset = 0;
    ((ModelRenderDesc*)0x1F800000)->color = 0;
    ((ModelRenderDesc*)0x1F800000)->tpage = 0;
    ((ModelRenderDesc*)0x1F800000)->clut = 0;
    ((ModelRenderDesc*)0x1F800000)->model = model;
    if (effect->AnimationFrame >= 0xC) {
        ((ModelRenderDesc*)0x1F800000)->flags = 0x88;
        ((ModelRenderDesc*)0x1F800000)->color = (s16)((effect->AnimationFrame - 0xC) * 0xE3);
    }
    SetFarColor(0, 0, 0);
    D_801D2BF0 = func_800D29D4((ModelRenderDesc*)0x1F800000, (u_long**)g_cDb->unk70, 0xC, D_801D2BF0);
    if (effect->AnimationFrame >= 0x1E) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->unk4.vx = (s16)((u16)effect->unk4.vx + (u16)effect->unkC);
        effect->unk4.vy = (s16)((u16)effect->unk4.vy + (u16)effect->unkE);
        effect->unk4.vz = (s16)((u16)effect->unk4.vz + (u16)effect->unk10);
        *(WpbaBlock*)&D_801D2C44 = D_801D2C3C;
        D_801D2C3C = effect->unk4;
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1ADC(void) {
    s32 unused[4]; // 16 bytes of frame that the function never uses
    WpbaData* effect;
    WpbaData* newEffect;
    s32 length;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801D2C24.vx = D_801D2C04.vx - D_801D2C0C.vx;
            D_801D2C24.vy = D_801D2C04.vy - D_801D2C0C.vy;
            D_801D2C24.vz = D_801D2C04.vz - D_801D2C0C.vz;
            length = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&D_801D2C24, &D_801D2C24)) / 10;
            newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1274)];
            newEffect->unk4 = *(WpbaBlock*)&D_801D2C0C;
            newEffect->unkC = (s16)((s32)(length * D_801D2C24.vx) >> 0xC);
            newEffect->unkE = (s16)((s32)(length * D_801D2C24.vy) >> 0xC);
            newEffect->unk10 = (s16)((s32)(length * D_801D2C24.vz) >> 0xC);
            newEffect->unk12 = 0xCC;
            newEffect->unk4.pad = 0xCC;
            D_801D2C44.vx = (u16)newEffect->unk4.vx - (u16)newEffect->unkC;
            D_801D2C44.vy = (u16)newEffect->unk4.vy - (u16)newEffect->unkE;
            D_801D2C44.vz = (u16)newEffect->unk4.vz - (u16)newEffect->unk10;
        }
        if (effect->AnimationFrame == 0xB) {
            func_800D5774((u32)D_801D2BFC);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801D2C04), 0x156);
        }
        if (effect->AnimationFrame >= 0x1E) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B15DC();
extern SVECTOR D_801D2C04;
extern SVECTOR D_801D2C0C;

void func_801B1D20(void) {
    s32 unused[4]; // 16 bytes of frame that the function never uses
    WpbaData* effect;
    WpbaData* newEffect;
    s32 length;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801D2C24.vx = D_801D2C04.vx - D_801D2C0C.vx;
            D_801D2C24.vy = D_801D2C04.vy - D_801D2C0C.vy;
            D_801D2C24.vz = D_801D2C04.vz - D_801D2C0C.vz;
            length = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&D_801D2C24, &D_801D2C24)) / 5;
            newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B15DC)];
            newEffect->unk4 = *(WpbaBlock*)&D_801D2C0C;
            newEffect->unkC = (s16)((s32)(length * D_801D2C24.vx) >> 0xC);
            newEffect->unkE = (s16)((s32)(length * D_801D2C24.vy) >> 0xC);
            newEffect->unk10 = (s16)((s32)(length * D_801D2C24.vz) >> 0xC);
        }
        if (effect->AnimationFrame == 5) {
            func_800D5774((u32)D_801D2BFC);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801D2C04), 0x156);
        }
        if (effect->AnimationFrame >= 0x1E) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1F10(void) {
    s32 unused[4]; // The original frame reserves an unused vector.
    WpbaData* effect;
    WpbaData* newEffect;
    WpbaData* slots;
    s32 slot;
    s32 length;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801D2C24.vx = D_801D2C04.vx - D_801D2C0C.vx;
            D_801D2C24.vy = D_801D2C04.vy - D_801D2C0C.vy;
            D_801D2C24.vz = D_801D2C04.vz - D_801D2C0C.vz;
            length = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&D_801D2C24, &D_801D2C24)) * 3 / 7;
            slot = BattleEffectRegister(func_801B1834);
            slots = g_BattleEffectSlots;
            newEffect = &slots[slot];
            newEffect->unk4 = *(WpbaBlock*)&D_801D2C0C;
            newEffect->unkC = (length * D_801D2C24.vx) >> 12;
            newEffect->unkE = (length * D_801D2C24.vy) >> 12;
            newEffect->unk10 = (length * D_801D2C24.vz) >> 12;
            D_801D2C3C = newEffect->unk4;
            D_801D2C44.vx = (u16)newEffect->unk4.vx - (u16)newEffect->unkC;
            D_801D2C44.vy = (u16)newEffect->unk4.vy - (u16)newEffect->unkE;
            D_801D2C44.vz = (u16)newEffect->unk4.vz - (u16)newEffect->unk10;
            length = 1;
            slot = BattleEffectRegister(func_801B0B00);
            slots = g_BattleEffectSlots;
            newEffect = &slots[slot];
            newEffect->unk1C = 0;
            D_801D2EA4[0].Color.r = 128;
            D_801D2EA4[0].Color.g = 128;
            D_801D2EA4[0].Color.b = 128;
            D_801D2EA4[0].InnerColor.r = 4;
            D_801D2EA4[0].InnerColor.g = 4;
            D_801D2EA4[0].InnerColor.b = 4;
            D_801D2EA4[0].Angle = 0;
            D_801D2EA4[0].AngleStep = -300;
            D_801D2EA4[0].Width = 96;
            D_801D2EA4[0].unk18 = 0;
            D_801D2EA4[0].unk1C = -32;
            D_801D2EA4[0].unk24 = 8;
            D_801D2EA4[0].unk28 = 8;
            D_801D2EA4[0].unk30 = -400;
            slot = BattleEffectRegister(func_801B0B00);
            slots = g_BattleEffectSlots;
            newEffect = &slots[slot];
            newEffect->unk1C = length;
            D_801D2EA4[1].Color.r = 128;
            D_801D2EA4[1].Color.g = 128;
            D_801D2EA4[1].Color.b = 128;
            D_801D2EA4[1].InnerColor.r = 4;
            D_801D2EA4[1].InnerColor.g = 4;
            D_801D2EA4[1].InnerColor.b = 4;
            D_801D2EA4[1].Angle = 2048;
            D_801D2EA4[1].AngleStep = -300;
            D_801D2EA4[1].Width = 96;
            D_801D2EA4[1].unk18 = 0;
            D_801D2EA4[1].unk1C = -32;
            D_801D2EA4[1].unk24 = 8;
            D_801D2EA4[1].unk28 = 8;
            D_801D2EA4[1].unk30 = -400;
        }
        if (effect->AnimationFrame == 6) {
            func_800D5774(D_801D2BFC);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801D2C04), 0x156);
        }
        if (effect->AnimationFrame >= 30) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0A2C(void);
void func_801B1ADC(void);
void func_801B1D20(void);
void func_801B1F10(void);

void func_801B22E4(void) {
    SVECTOR rot;
    MATRIX matrix;
    WpbaData* effect;
    s16 rotY;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleGetPartPosition(D_801D2BFC, g_BattleModels[D_801D2BFC].boneIndices[0], &D_801D2C04);
    BattleGetPartPosition(D_801D2C00, g_BattleModels[D_801D2C00].boneIndices[0], &D_801D2C0C);
    rotY = g_BattleModels[D_801D2C00].rootRot.vy;
    rot.vx = 0;
    rot.vz = 0;
    D_801D2C0C.pad = rotY;
    rot.vy = rotY;
    RotMatrix(&rot, &matrix);
    ApplyMatrixLV(&matrix, &D_801BABE0, &D_801D2C14);
    switch (D_801D2C38) {
    case 0:
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1ADC)];
        break;
    case 1:
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1D20)];
        break;
    case 2:
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1F10)];
        break;
    }
    effect->unk1C = 0;
    func_801B0A2C();
}

void func_801B24B0(s32 targetMask, s32 callbackArg) {
    s32 i;
    s32 count;

    D_801D2BF4 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    D_801D2BF8 = targetMask;
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801D2BFC = i;
            }
        }
    }
    D_801D2C00 = callbackArg;
    BattleEffectRegister(func_801B22E4);
}
