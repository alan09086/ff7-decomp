//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

#include "magic.h"

typedef struct {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 Depth;
    /* 0x0C */ char pad0C[0x34];
    /* 0x40 */ s32 TopLeft;
    /* 0x44 */ s32 TopRight;
    /* 0x48 */ char pad48[0x48];
    /* 0x90 */ s32 BottomLeft;
    /* 0x94 */ s32 BottomRight;
    /* 0x98 */ char pad98[0x48];
    /* 0xE0 */ s32 DepthBias;
    /* 0xE4 */ s32 Color;
    /* 0xE8 */ s32 TopColor;
    /* 0xEC */ s32 BottomColor;
} SldfangQuadParams;

typedef struct {
    /* 0x00 */ s16 Age;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 Scale;
} SldfangParticle; // size:0x18
extern SldfangParticle D_801D4DDC[];
void func_801B18FC(void);

void DpqColor(CVECTOR* color, s32 depth, CVECTOR* out);

typedef struct {
    /* 0x00 */ s32 writeIndex;
    /* 0x04 */ s32 readIndex;
    /* 0x08 */ s32 count;
    /* 0x0C */ SVECTOR* points[24];
} WpsiPointQueue;

extern WpsiPointQueue D_801D62AC[6];

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ long interp;
    /* 0x08 */ long otz;
    /* 0x0C */ long flag;
    /* 0x10 */ char pad10[0x30];
    /* 0x40 */ DVECTOR screen[2];
} WpsiLineWork;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Scale;
    /* 0x16 */ char pad16[0xA];
} SldfangSlot; // size:0x20

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    s16 Angle;
    s16 unk0E;
    s16 Radius;
    s16 Height;
    s16 TrailIndex;
    char pad16[0xA];
} SldfangTrailData;

extern SVECTOR D_801D6534[6][24];
void func_801B0828(void);
void func_801B0F9C(void);
void func_801B21B8(void);

extern SldfangSlot g_BattleEffectSlots[];
typedef struct {
    /* 0x00 */ CVECTOR FarColor;
    /* 0x04 */ CVECTOR Color;
    /* 0x08 */ s32 AngleSpeed;
    /* 0x0C */ s32 AngleStep;
} SldfangTrailStyle; // size:0x10

extern SldfangTrailStyle D_801D69B4[2];
void func_801B27B8(void);
extern VECTOR D_801BCC5C;
extern EffectModel D_801B94D4;
extern SpriteRenderDesc D_801BCDAC;
extern SpriteRenderDesc D_801BCDB8;
void func_801B3028(s32 targetMask, s32 callbackArg, s32 mode);

extern char D_801BCDC4[];
extern char D_801C8DC4[];
extern void* D_801D4DC4;
extern s32* D_801D4DC8;
extern u_long D_801B3118[];
extern s32 D_801D4DCC;
extern s32 D_801D4DD0;
extern s32 D_801D4DD4;
extern s32 D_801D4DD8;

static void func_801B0000(void) {
    D_801D4DC4 = g_dbIndex == 0 ? D_801BCDC4 : D_801C8DC4;
    if (g_BattleEffectCount < 2) {
        *D_801D4DC8 = -1;
    }
}

static EffectModel* func_801B0054(s32 targetMask, s32 callbackArg) {
    func_801B3028(targetMask, callbackArg, 0);
    return &D_801B94D4;
}

static EffectModel* func_801B007C(s32 targetMask, s32 callbackArg) {
    func_801B3028(targetMask, callbackArg, 1);
    return &D_801B94D4;
}

static s32 func_801B00A4(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B0180(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

static void func_801B02FC(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static s16 func_801B03D8(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

void func_801B04BC(SldfangQuadParams* work, s32 frame, s32 frames) {
    POLY_G4* poly;
    s32 topColor;
    s32 bottomColor;
    s32 depth;

    DpqColor((CVECTOR*)&work->Color, (0x1000 / frames) * frame, (CVECTOR*)&work->TopColor);
    poly = D_801D4DC4;
    topColor = work->TopColor;
    bottomColor = work->BottomColor;
    depth = (work->DepthBias + work->Depth) >> 3;
    *(s32*)&poly->x0 = work->TopLeft;
    *(s32*)&poly->x1 = work->TopRight;
    *(s32*)&poly->x2 = work->BottomLeft;
    *(s32*)&poly->x3 = work->BottomRight;
    *(s32*)&poly->r0 = topColor;
    *(s32*)&poly->r1 = topColor;
    *(s32*)&poly->r2 = bottomColor;
    *(s32*)&poly->r3 = bottomColor;
    setlen(poly, 8);
    setcode(poly, 0x3A);
    addPrim(&g_cDb->unk70[depth], poly);
    poly++;
    D_801D4DC4 = poly;
}

static void func_801B05DC(WpsiLineWork* work, SVECTOR* from, SVECTOR* to) {
    work->otz = RotTransPers(from, (long*)&work->screen[0], &work->interp, &work->flag);
    RotTransPers(to, (long*)&work->screen[1], &work->interp, &work->flag);
}

static void func_801B0650(SVECTOR* from, SVECTOR* to, s32 color) {
    long interp;
    long flag;
    s32 depth;
    LINE_G2* line;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    line = D_801D4DC4;
    depth = RotTransPers(from, (long*)&line->x0, &interp, &flag);
    RotTransPers(to, (long*)&line->x1, &interp, &flag);
    *(s32*)&line->r0 = color;
    *(s32*)&line->r1 = color;
    setlen(line, 4);
    setcode(line, 0x52);
    addPrim(&g_cDb->unk70[depth >> 2], line);
    line++;
    D_801D4DC4 = line;
}

void func_801B0754(void) {
    WpsiPointQueue* queue;
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        queue = &D_801D62AC[i];
        queue->count = 0;
        queue->readIndex = 0;
        D_801D62AC[i].writeIndex = 0;
        for (j = 23; j >= 0; j--) {
            D_801D62AC[i].points[j] = NULL;
        }
    }
}

static void func_801B07B4(WpsiPointQueue* queue, SVECTOR* point) {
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

typedef struct {
    s32 unk0;
    s32 interp;
    s32 depth;
    s32 flag;
    SVECTOR caster;
    SVECTOR previous;
    SVECTOR midpoint;
    char pad28[8];
    SVECTOR edge[2];
    s32 screen[2];
    char pad48[0x48];
    s32 previousScreen[2];
    char pad98[0x48];
    s32 depthBias;
    s32 color;
    s32 topColor;
    s32 bottomColor;
    char padF0[0x10];
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR direction;
} SldfangTrailScratch;

typedef struct {
    u16 height;
    u16 pad02;
    u16 angle;
    u16 pad06;
} SldfangTrailProfile;

extern VECTOR D_801BCC4C;
extern SldfangTrailProfile D_801BCC70[];
extern SldfangTrailProfile D_801BCD30[];

void func_801B0828(void) {
    SldfangTrailData* effect;
    SldfangTrailScratch* work = (SldfangTrailScratch*)0x1F800000;
    WpsiPointQueue* queue;
    SVECTOR* point;
    s32 index;
    SVECTOR* points;
    s32 previousIndex;
    s32 count;
    s32 segment;
    s32 radius;
    s32 height;
    s32 angle;
    s32 angleStep;
    s32 yaw;
    s32 tableIndex;
    s32 wrapValue;
    s32 wrapValue2;

    effect = (SldfangTrailData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    queue = &D_801D62AC[effect->TrailIndex];
    points = D_801D6534[effect->TrailIndex];
    if (D_80062D98 == 0) {
        BattleGetPartPosition(D_801D4DD4, g_BattleModels[D_801D4DD4].boneIndices[10], &work->caster);
        work->caster.vy = -380;
        index = queue->writeIndex - 1;
        if (index < 0) {
            index = 23;
        }
        work->previous = points[index];
        if (effect->AnimationFrame < 10) {
            points[queue->writeIndex].vx = (work->caster.vx + work->previous.vx) >> 1;
            points[queue->writeIndex].vy = -380;
            points[queue->writeIndex].vz = (work->caster.vz + work->previous.vz) >> 1;
        } else {
            work->midpoint.vx = (work->caster.vx + work->previous.vx) >> 1;
            work->midpoint.vy = -380;
            work->midpoint.vz = (work->caster.vz + work->previous.vz) >> 1;
            points[queue->writeIndex].vx = (work->midpoint.vx + work->previous.vx) >> 1;
            points[queue->writeIndex].vy = -380;
            points[queue->writeIndex].vz = (work->midpoint.vz + work->previous.vz) >> 1;
            func_801B07B4(queue, &points[queue->writeIndex]);
            points[queue->writeIndex] = work->midpoint;
            func_801B07B4(queue, &points[queue->writeIndex]);
            points[queue->writeIndex].vx = (work->midpoint.vx + work->caster.vx) >> 1;
            points[queue->writeIndex].vy = -380;
            points[queue->writeIndex].vz = (work->midpoint.vz + work->caster.vz) >> 1;
        }
        func_801B07B4(queue, &points[queue->writeIndex]);
        points[queue->writeIndex] = work->caster;
        func_801B07B4(queue, &points[queue->writeIndex]);
    }
    angle = effect->Angle + effect->AnimationFrame * D_801D69B4[0].AngleSpeed;
    yaw = g_BattleModels[D_801D4DD4].rootRot.vy;
    work->rotation.vx = 0;
    work->rotation.vz = 0;
    work->rotation.vy = yaw;
    angleStep = D_801D69B4[0].AngleStep;
    RotMatrixYXZ(&work->rotation, &work->matrix);
    ApplyMatrixLV(&work->matrix, &D_801BCC4C, &work->direction);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    SetFarColor(D_801D69B4[0].FarColor.r, D_801D69B4[0].FarColor.g, D_801D69B4[0].FarColor.b);
    work->topColor = *(s32*)&D_801D69B4[0].Color;
    work->color = *(s32*)&D_801D69B4[0].Color;
    count = queue->count - 1;
    radius = effect->Radius;
    height = effect->Height;
    index = queue->writeIndex - 1;
    if (index < 0) {
        index = 23;
    }
    // Set-once named constant locals: reload puts
    // the 23 back at each wrap, and their stores lengthen index's live range.
    wrapValue = 23;
    wrapValue2 = 23;
    work->edge[0] = *queue->points[index];
    work->edge[0].vx += (height * work->direction.vx) >> 12;
    work->edge[0].vy += (height * work->direction.vy) >> 12;
    work->edge[0].vz += (height * work->direction.vz) >> 12;
    func_801B05DC((WpsiLineWork*)work, &work->edge[0], &work->edge[0]);
    for (segment = 1, tableIndex = 1; segment <= count; tableIndex++, segment++) {
        if (index < 0) {
            index = wrapValue;
        }
        previousIndex = index - 1;
        if (previousIndex < 0) {
            previousIndex = wrapValue2;
        }
        angle += angleStep;
        work->edge[0].vx = 0;
        work->edge[0].vy = -(D_801BCC70[tableIndex].height + radius);
        work->edge[0].vz = height;
        work->rotation.vz = angle - D_801BCC70[segment - 1].angle;
        RotMatrixYXZ(&work->rotation, &work->matrix);
        ApplyMatrixSV(&work->matrix, &work->edge[0], &work->edge[1]);
        work->rotation.vz = angle + D_801BCC70[segment - 1].angle;
        RotMatrixYXZ(&work->rotation, &work->matrix);
        ApplyMatrixSV(&work->matrix, &work->edge[0], &work->edge[0]);
        point = queue->points[previousIndex];
        index--;
        work->edge[0].vx += point->vx;
        work->edge[0].vy += point->vy;
        work->edge[0].vz += point->vz;
        work->edge[1].vx += point->vx;
        work->edge[1].vy += point->vy;
        work->edge[1].vz += point->vz;
        ((SldfangQuadParams*)work)->BottomLeft = ((SldfangQuadParams*)work)->TopLeft;
        ((SldfangQuadParams*)work)->BottomRight = ((SldfangQuadParams*)work)->TopRight;
        ((SldfangQuadParams*)work)->DepthBias = ((SldfangQuadParams*)work)->Depth;
        ((SldfangQuadParams*)work)->BottomColor = ((SldfangQuadParams*)work)->TopColor;
        SetRotMatrix(&g_BattleWorldView.m);
        SetTransMatrix(&g_BattleWorldView.m);
        func_801B05DC((WpsiLineWork*)work, &work->edge[0], &work->edge[1]);
        func_801B04BC((SldfangQuadParams*)work, count - segment, count);
    }
    if (effect->AnimationFrame >= 24) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 16) {
            queue->count -= 2;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0F9C(void) {
    SldfangTrailData* effect;
    SldfangTrailScratch* work = (SldfangTrailScratch*)0x1F800000;
    WpsiPointQueue* queue;
    SVECTOR* point;
    s32 index;
    SVECTOR* points;
    s32 previousIndex;
    s32 count;
    s32 segment;
    s32 radius;
    s32 height;
    s32 angle;
    s32 angleStep;
    s32 yaw;
    s32 tableIndex;

    effect = (SldfangTrailData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    queue = &D_801D62AC[effect->TrailIndex];
    points = D_801D6534[effect->TrailIndex];
    if (D_80062D98 == 0) {
        BattleGetPartPosition(D_801D4DD4, g_BattleModels[D_801D4DD4].boneIndices[10], &work->caster);
        work->caster.vy = -380;
        index = queue->writeIndex - 1;
        if (index < 0) {
            index = 23;
        }
        work->previous = points[index];
        if (effect->AnimationFrame < 2) {
            points[queue->writeIndex].vx = (work->caster.vx + work->previous.vx) >> 1;
            points[queue->writeIndex].vy = -380;
            points[queue->writeIndex].vz = (work->caster.vz + work->previous.vz) >> 1;
        } else {
            work->midpoint.vx = (work->caster.vx + work->previous.vx) >> 1;
            work->midpoint.vy = -380;
            work->midpoint.vz = (work->caster.vz + work->previous.vz) >> 1;
            points[queue->writeIndex].vx = (work->midpoint.vx + work->previous.vx) >> 1;
            points[queue->writeIndex].vy = -380;
            points[queue->writeIndex].vz = (work->midpoint.vz + work->previous.vz) >> 1;
            func_801B07B4(queue, &points[queue->writeIndex]);
            points[queue->writeIndex] = work->midpoint;
            func_801B07B4(queue, &points[queue->writeIndex]);
            points[queue->writeIndex].vx = (work->midpoint.vx + work->caster.vx) >> 1;
            points[queue->writeIndex].vy = -380;
            points[queue->writeIndex].vz = (work->midpoint.vz + work->caster.vz) >> 1;
        }
        func_801B07B4(queue, &points[queue->writeIndex]);
        points[queue->writeIndex] = work->caster;
        func_801B07B4(queue, &points[queue->writeIndex]);
    }
    angle = effect->Angle + effect->AnimationFrame * D_801D69B4[1].AngleSpeed;
    yaw = g_BattleModels[D_801D4DD4].rootRot.vy;
    work->rotation.vx = 0;
    work->rotation.vz = 0;
    work->rotation.vy = yaw;
    angleStep = D_801D69B4[1].AngleStep;
    RotMatrixYXZ(&work->rotation, &work->matrix);
    ApplyMatrixLV(&work->matrix, &D_801BCC4C, &work->direction);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    SetFarColor(D_801D69B4[1].FarColor.r, D_801D69B4[1].FarColor.g, D_801D69B4[1].FarColor.b);
    work->topColor = *(s32*)&D_801D69B4[1].Color;
    work->color = *(s32*)&D_801D69B4[1].Color;
    count = queue->count - 1;
    radius = effect->Radius;
    height = effect->Height;
    if (count >= 16) {
        count = 15;
    }
    index = queue->writeIndex - 1;
    if (index < 0) {
        index = 23;
    }
    work->edge[0] = *queue->points[index];
    work->edge[0].vx += (height * work->direction.vx) >> 12;
    work->edge[0].vy += (height * work->direction.vy) >> 12;
    work->edge[0].vz += (height * work->direction.vz) >> 12;
    func_801B05DC((WpsiLineWork*)work, &work->edge[0], &work->edge[0]);
    for (segment = 1, tableIndex = 1; segment <= count; tableIndex++, segment++) {
        if (index < 0) {
            index = 23;
        }
        previousIndex = index - 1;
        if (previousIndex < 0) {
            previousIndex = 23;
        }
        angle += angleStep;
        work->edge[0].vx = 0;
        work->edge[0].vy = -(D_801BCD30[tableIndex].height + radius);
        work->edge[0].vz = height;
        work->rotation.vz = angle - D_801BCD30[segment - 1].angle;
        RotMatrixYXZ(&work->rotation, &work->matrix);
        ApplyMatrixSV(&work->matrix, &work->edge[0], &work->edge[1]);
        work->rotation.vz = angle + D_801BCD30[segment - 1].angle;
        RotMatrixYXZ(&work->rotation, &work->matrix);
        ApplyMatrixSV(&work->matrix, &work->edge[0], &work->edge[0]);
        point = queue->points[previousIndex];
        index--;
        work->edge[0].vx += point->vx;
        work->edge[0].vy += point->vy;
        work->edge[0].vz += point->vz;
        work->edge[1].vx += point->vx;
        work->edge[1].vy += point->vy;
        work->edge[1].vz += point->vz;
        ((SldfangQuadParams*)work)->BottomLeft = ((SldfangQuadParams*)work)->TopLeft;
        ((SldfangQuadParams*)work)->BottomRight = ((SldfangQuadParams*)work)->TopRight;
        ((SldfangQuadParams*)work)->DepthBias = ((SldfangQuadParams*)work)->Depth;
        ((SldfangQuadParams*)work)->BottomColor = ((SldfangQuadParams*)work)->TopColor;
        SetRotMatrix(&g_BattleWorldView.m);
        SetTransMatrix(&g_BattleWorldView.m);
        func_801B05DC((WpsiLineWork*)work, &work->edge[0], &work->edge[1]);
        func_801B04BC((SldfangQuadParams*)work, count - segment, count);
    }
    if (effect->AnimationFrame >= 16) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 7) {
            queue->count -= 2;
        }
        effect->AnimationFrame++;
    }
}

void func_801B1720(void) {
    SVECTOR rot;
    MATRIX matrix;
    MATRIX spin;
    VECTOR scale;
    s32 unused[8]; // 32 bytes of frame that the function never uses
    SldfangSlot* slot;
    u16* frameSlot;
    s16 scaleBase;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = &D_801BCDAC.frameIndex;
    *frameSlot = slot->AnimationFrame;
    rot.vx = 0x400;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = slot->Pos.vx;
    matrix.t[1] = slot->Pos.vy;
    matrix.t[2] = slot->Pos.vz;
    rot.vx = 0;
    rot.vy = (u16)g_BattleModels[D_801D4DD4].rootRot.vy;
    rot.vz = 0;
    RotMatrix(&rot, &spin);
    MulMatrix2(&spin, &matrix);
    scaleBase = slot->Scale;
    scale.vz = scaleBase;
    scale.vx = scaleBase;
    scale.vy = scaleBase * 2;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D4DC4 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u_long**)g_cDb->unk70, 0xC, D_801D4DC4);
    if (slot->AnimationFrame >= 7) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        slot->Pos.vx += slot->Velocity.vx;
        slot->Pos.vz += slot->Velocity.vz;
        slot->AnimationFrame++;
        slot->Velocity.vx -= slot->Velocity.vx >> 4;
        slot->Velocity.vz -= slot->Velocity.vz >> 4;
    }
}

void func_801B18FC(void) {
    s32 unused[14]; // The original stack frame reserves unused working data.
    SldfangSlot* effect;
    s32 index;
    s32 i;
    u16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801BCDB8.frameIndex = effect->AnimationFrame / 4;
    index = effect->Scale;
    for (i = 0; i < effect->Velocity.vx; i++) {
        scale = D_801D4DDC[index].Scale;
        BattleSetBillboardMatrix(&D_801D4DDC[index].Pos, (s16)scale, -((s16)scale >> 3));
        D_801D4DC4 = func_800D4D90(&D_801BCDB8, g_cDb->unk70, 0xC, D_801D4DC4);
        if (D_80062D98 == 0) {
            D_801D4DDC[index].Pos.vx += D_801D4DDC[index].Velocity.vx;
            D_801D4DDC[index].Pos.vy += D_801D4DDC[index].Velocity.vy;
            D_801D4DDC[index].Pos.vz += D_801D4DDC[index].Velocity.vz;
            D_801D4DDC[index].Velocity.vx -= D_801D4DDC[index].Velocity.vx >> 4;
            D_801D4DDC[index].Velocity.vy -= D_801D4DDC[index].Velocity.vy >> 4;
            D_801D4DDC[index].Velocity.vz -= D_801D4DDC[index].Velocity.vz >> 4;
            if (++index >= 222) {
                index = 0;
            }
        }
    }
    if (effect->AnimationFrame >= 0xB) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B1B60(void) {
    long perspective;
    long flag;
    SldfangSlot* effect;
    TILE_1* tile;
    s32 index;
    s32 depth;
    s32 i;

    tile = D_801D4DC4;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    index = effect->Scale;
    for (i = 0; i < 18; i++) {
        if (D_801D4DDC[index].Age == 0) {
            depth = RotTransPers(&D_801D4DDC[index].Pos, (long*)&tile->x0, &perspective, &flag);
            if (flag & 0x60000) {
                D_801D4DDC[index].Age = 1;
            } else {
                *(s32*)&tile->r0 = 0x686868;
                setlen(tile, 2);
                setcode(tile, 0x6A);
                addPrim(&g_cDb->unk70[depth >> 2], tile);
                tile++;
                if (D_80062D98 == 0) {
                    D_801D4DDC[index].Pos.vx += D_801D4DDC[index].Velocity.vx;
                    D_801D4DDC[index].Pos.vy += D_801D4DDC[index].Velocity.vy;
                    D_801D4DDC[index].Pos.vz += D_801D4DDC[index].Velocity.vz;
                    if (++index >= 222) {
                        index = 0;
                    }
                }
            }
        }
    }
    D_801D4DC4 = tile;
    if (effect->AnimationFrame >= 5) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B1E04(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR direction;
    VECTOR unused; // The original stack frame reserves another vector.
    SldfangSlot* effect;
    SldfangSlot* child;
    s32 index;
    s32 i;
    s32 magnitude;
    s32 baseScale;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if ((u16)effect->AnimationFrame < 3U) {
            index = D_801D4DD8;
            baseScale = 0xDDD;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B18FC)];
            child->Velocity.vx = 8;
            child->Scale = index;
            rotation.vx = 0;
            rotation.vy = g_BattleModels[D_801D4DD4].rootRot.vy;
            rotation.vz = 0;
            RotMatrix(&rotation, &matrix);
            for (i = 0; i < 8; i++) {
                direction.vx = rand() % 0x1000 - 0x800;
                direction.vy = rand() % 0x1000 - 0x800;
                direction.vz = -(rand() % 0x800 + 0x800);
                VectorNormal(&direction, &direction);
                ApplyMatrixLV(&matrix, &direction, &direction);
                D_801D4DDC[index].Age = 0;
                magnitude = rand() % 260;
                D_801D4DDC[index].Pos.vx = effect->Pos.vx + ((magnitude * direction.vx) >> 12);
                D_801D4DDC[index].Pos.vy = effect->Pos.vy + ((magnitude * direction.vy) >> 12);
                D_801D4DDC[index].Pos.vz = effect->Pos.vz + ((magnitude * direction.vz) >> 12);
                magnitude = rand() % 120 + 290;
                D_801D4DDC[index].Velocity.vx = (magnitude * direction.vx) >> 12;
                D_801D4DDC[index].Velocity.vy = (magnitude * direction.vy) >> 12;
                D_801D4DDC[index].Velocity.vz = (magnitude * direction.vz) >> 12;
                magnitude = rand() % 0xC00 + 0xC00;
                D_801D4DDC[index].Scale = (baseScale * magnitude) >> 12;
                index++;
                if (index >= 222) {
                    index = 0;
                }
            }
            D_801D4DD8 = index;
        }
        if (effect->AnimationFrame >= 6) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B21B8(void) {
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX* transform;
    VECTOR direction;
    VECTOR spread;
    SldfangSlot* effect;
    SldfangSlot* child;
    SldfangSlot* burst;
    s32 index;
    s32 i;
    s32 magnitude;
    s32 baseScale;
    s32 range;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if ((u32)((u16)effect->AnimationFrame - 1) < 4U) {
            baseScale = 0x2333;
            rotation.vx = 0;
            rotation.vy = g_BattleModels[D_801D4DD4].rootRot.vy;
            rotation.vz = 0;
            transform = &matrix;
            RotMatrix(&rotation, transform);
            range = 0x600;
            ApplyMatrixLV(transform, &D_801BCC5C, &direction);
            for (i = 0; i < 4; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1720)];
                spread.vx = rand() % 0x1000 - 0x800;
                spread.vy = 0;
                spread.vz = rand() % 0x800;
                VectorNormal(&spread, &spread);
                ApplyMatrixLV(&matrix, &spread, &spread);
                magnitude = (range >> 1) + rand() % range;
                child->Pos.vx = effect->Pos.vx + ((magnitude * spread.vx) >> 12);
                child->Pos.vy = -80;
                child->Pos.vz = effect->Pos.vz + ((magnitude * spread.vz) >> 12);
                magnitude = rand() % 160 + 100;
                child->Velocity.vx = (magnitude * direction.vx) >> 12;
                child->Velocity.vy = 0;
                child->Velocity.vz = (magnitude * direction.vz) >> 12;
                magnitude = rand() % 0xC00 + 0xA00;
                child->Scale = (baseScale * magnitude) >> 12;
            }
        }
        if ((u16)effect->AnimationFrame < 3U) {
            index = D_801D4DD8;
            baseScale = 0xDDD;
            burst = &g_BattleEffectSlots[BattleEffectRegister(func_801B18FC)];
            burst->Velocity.vx = 11;
            burst->Scale = index;
            rotation.vx = 0;
            rotation.vy = g_BattleModels[D_801D4DD4].rootRot.vy;
            rotation.vz = 0;
            RotMatrix(&rotation, &matrix);
            for (i = 0; i < 11; i++) {
                direction.vx = rand() % 0x1000 - 0x800;
                direction.vy = rand() % 0x1000 - 0x800;
                direction.vz = -(rand() % 0x800 + 0x800);
                VectorNormal(&direction, &direction);
                ApplyMatrixLV(&matrix, &direction, &direction);
                D_801D4DDC[index].Age = 0;
                magnitude = rand() % 260;
                D_801D4DDC[index].Pos.vx = effect->Pos.vx + ((magnitude * direction.vx) >> 12);
                D_801D4DDC[index].Pos.vy = effect->Pos.vy + ((magnitude * direction.vy) >> 12);
                D_801D4DDC[index].Pos.vz = effect->Pos.vz + ((magnitude * direction.vz) >> 12);
                magnitude = rand() % 120 + 290;
                D_801D4DDC[index].Velocity.vx = (magnitude * direction.vx) >> 12;
                D_801D4DDC[index].Velocity.vy = (magnitude * direction.vy) >> 12;
                D_801D4DDC[index].Velocity.vz = (magnitude * direction.vz) >> 12;
                magnitude = rand() % 0xC00 + 0xC00;
                D_801D4DDC[index].Scale = (baseScale * magnitude) >> 12;
                index++;
                if (index >= 222) {
                    index = 0;
                }
            }
            D_801D4DD8 = index;
        }
        if (effect->AnimationFrame >= 14) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B27B8(void) {
    SVECTOR pos;
    SldfangSlot* effect;
    SldfangTrailData* particle;
    s32 index;
    s32 i;
    s16 angle;
    s16* anglePtr;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 12) {
            index = effect->Scale;
            i = 0;
            angle = 0;
            do {
                i++;
                particle = (SldfangTrailData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0828)];
                particle->TrailIndex = index;
                // Through a pointer: the store may alias D_801D4DD4, so the load stays after it.
                anglePtr = &particle->Angle;
                *anglePtr = angle;
                particle->Radius = 120;
                particle->Height = -600;
                BattleGetPartPosition(D_801D4DD4, g_BattleModels[D_801D4DD4].boneIndices[10], &D_801D6534[index][0]);
                D_801D6534[index][0].vy = -380;
                func_801B07B4(&D_801D62AC[index], &D_801D6534[index][0]);
                index++;
                angle += 0x550;
            } while (i < 3);
            effect->Scale = index;
            BattleAkaoCommand(AKAO_PLAY_SOUND, 0x40, 0x186);
        }
        if (effect->AnimationFrame == 27) {
            BattleGetPartPosition(D_801D4DD4, g_BattleModels[D_801D4DD4].boneIndices[0], &pos);
            particle = (SldfangTrailData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1E04)];
            particle->Pos.vx = effect->Pos.vx;
            particle->Pos.vy = pos.vy;
            particle->Pos.vz = effect->Pos.vz;
            effect->StartFrame = -1;
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&particle->Pos), 0x1A3);
        }
        effect->AnimationFrame++;
    }
}

void func_801B29F8(void) {
    SVECTOR pos;
    SldfangSlot* effect;
    SldfangTrailData* particle;
    s32 index;
    s32 i;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 12) {
            index = effect->Scale;
            for (i = 0; i < 3; i++) {
                particle = (SldfangTrailData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0828)];
                particle->TrailIndex = index;
                particle->Angle = i * 0x550;
                particle->Radius = 120;
                particle->Height = -600;
                BattleGetPartPosition(D_801D4DD4, g_BattleModels[D_801D4DD4].boneIndices[10], &D_801D6534[index][0]);
                D_801D6534[index][0].vy = -380;
                func_801B07B4(&D_801D62AC[index], &D_801D6534[index][0]);
                index++;
            }
            effect->Scale = index;
            BattleAkaoCommand(AKAO_PLAY_SOUND, 0x40, 0x186);
        }
        if (effect->AnimationFrame == 21) {
            index = effect->Scale;
            for (i = 0; i < 3; i++) {
                particle = (SldfangTrailData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0F9C)];
                particle->TrailIndex = index;
                particle->Angle = i * 0x550 + 1000;
                particle->Radius = 300;
                particle->Height = -800;
                BattleGetPartPosition(D_801D4DD4, g_BattleModels[D_801D4DD4].boneIndices[10], &D_801D6534[index][0]);
                D_801D6534[index][0].vy = -380;
                func_801B07B4(&D_801D62AC[index], &D_801D6534[index][0]);
                index++;
            }
            effect->Scale = index;
        }
        if (effect->AnimationFrame == 27) {
            BattleGetPartPosition(D_801D4DD4, g_BattleModels[D_801D4DD4].boneIndices[0], &pos);
            particle = (SldfangTrailData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B21B8)];
            particle->Pos.vx = effect->Pos.vx;
            particle->Pos.vy = pos.vy;
            particle->Pos.vz = effect->Pos.vz;
            i = g_BattleModels[D_801D4DD4].collisionRadius + 0x100;
            if (i > 1900) {
                i = 1900;
            }
            particle->Angle = i;
            effect->StartFrame = -1;
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&particle->Pos), 0x1A3);
        }
        effect->AnimationFrame++;
    }
}

void func_801B2D80(void) {
    SldfangSlot* slot;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    slot->StartFrame = -1;
    slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B27B8)];
    BattleGetPartPosition(D_801D4DD0, g_BattleModels[D_801D4DD0].boneIndices[0], &slot->Pos);
    slot->Scale = 0;
    D_801D69B4[0].FarColor.r = 0x20;
    D_801D69B4[0].FarColor.g = 0x20;
    D_801D69B4[0].FarColor.b = 0x88;
    D_801D69B4[0].Color.r = 0;
    D_801D69B4[0].Color.g = 0;
    D_801D69B4[0].Color.b = 8;
    D_801D69B4[0].AngleSpeed = -0x30;
    D_801D69B4[0].AngleStep = 0x40;
    D_801D69B4[1].FarColor.r = 0x28;
    D_801D69B4[1].FarColor.g = 0x28;
    D_801D69B4[1].FarColor.b = 0xA0;
    D_801D69B4[1].Color.r = 0;
    D_801D69B4[1].Color.g = 0;
    D_801D69B4[1].Color.b = 8;
    D_801D69B4[1].AngleSpeed = -0x90;
    D_801D69B4[1].AngleStep = 0x52;
    func_801B0754();
}

void func_801B2ED4(void) {
    SldfangSlot* slot;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    slot->StartFrame = -1;
    slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B29F8)];
    BattleGetPartPosition(D_801D4DD0, g_BattleModels[D_801D4DD0].boneIndices[0], &slot->Pos);
    slot->Scale = 0;
    D_801D69B4[0].FarColor.r = 0x88;
    D_801D69B4[0].FarColor.g = 0x20;
    D_801D69B4[0].FarColor.b = 0x20;
    D_801D69B4[0].Color.r = 8;
    D_801D69B4[0].Color.g = 0;
    D_801D69B4[0].Color.b = 0;
    D_801D69B4[0].AngleSpeed = -0x30;
    D_801D69B4[0].AngleStep = 0x40;
    D_801D69B4[1].FarColor.r = 0xA0;
    D_801D69B4[1].FarColor.g = 0x28;
    D_801D69B4[1].FarColor.b = 0x28;
    D_801D69B4[1].Color.r = 8;
    D_801D69B4[1].Color.g = 0;
    D_801D69B4[1].Color.b = 0;
    D_801D69B4[1].AngleSpeed = -0x90;
    D_801D69B4[1].AngleStep = 0x52;
    func_801B0754();
}

void func_801B2D80(void);
void func_801B2ED4(void);

void func_801B3028(s32 targetMask, s32 callbackArg, s32 mode) {
    s32 count;
    s32 i;

    D_801D4DC8 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B3118, 0, 0, 0);
    D_801D4DCC = targetMask;
    i = 0;
    count = 0;
    for (; i < 10; i++) {
        if (targetMask >> i & 1) {
            count++;
            if (count == 1) {
                D_801D4DD0 = i;
            }
        }
    }
    D_801D4DD4 = callbackArg;
    BattleEffectRegister(mode ? func_801B2ED4 : func_801B2D80);
    D_801D4DD8 = 0;
}
