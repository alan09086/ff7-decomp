//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 Scale;
    /* 0x0E */ s16 ScaleStep;
    /* 0x10 */ u16 ListIndex;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 TargetIndex;
    /* 0x18 */ char pad18[8];
} Lv4JibakData; // size:0x20

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ long interp; // RotTransPers p
    /* 0x8 */ long otz;
    /* 0xC */ long flag;
} Lv4JibakLineWork;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ long interp;
    /* 0x08 */ s32 depth;
    /* 0x0C */ long flag;
    /* 0x10 */ SVECTOR vertex[4];
    /* 0x30 */ char pad30[0x10];
    /* 0x40 */ s32 screenXY[4];
    /* 0x50 */ s32 previousScreenXY[4];
    /* 0x60 */ s32 previousDepth;
    /* 0x64 */ char pad64[0x1C];
    /* 0x80 */ MATRIX rotation;
    /* 0xA0 */ MATRIX view;
    /* 0xC0 */ VECTOR direction;
    /* 0xD0 */ VECTOR tangent;
} Lv4JibakWork;

typedef struct {
    /* 0x00 */ SVECTOR pos;
    /* 0x08 */ VECTOR axis;
    /* 0x18 */ s32 angle;
} Lv4JibakEntry; // size:0x1C

typedef struct {
    /* 0x00 */ char pad00[0x4];
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 first;
    /* 0x0C */ char pad0C[8];
    /* 0x14 */ VECTOR direction;
    /* 0x24 */ VECTOR tangent;
    /* 0x34 */ char pad34[8];
    /* 0x3C */ Lv4JibakEntry entries[48];
} Lv4JibakList;

typedef struct {
    char pad00[0x10];
    SVECTOR point[3];
    char pad28[0x38];
    s32 distance;
    s32 amplitude;
    s32 angle;
    char pad6C[0xC];
    s32 angleStep;
    char pad7C[0x44];
    VECTOR direction;
    VECTOR tangent;
    VECTOR side;
    VECTOR axis;
} Lv4JibakBuildWork;

// These frame fields follow the descriptor prefix at the end of D_801B7D00.
extern u16 D_801B7D28[2];
extern Lv4JibakData g_BattleEffectSlots[];
extern u_long lv4jibak_texture_tim[];

extern SVECTOR D_801CFD34;
extern VECTOR D_801B7D00;
extern Lv4JibakList D_801CFD40[];
void func_801B0574(void);
extern s32 D_801CFD3C;
extern void* D_801CFD2C;
extern s32* D_801CFD30;
extern char D_801B7D2C[];
extern char D_801C3D2C[];

void func_801B1858(s32 targetMask, s32 callbackArg);
void func_801B128C(s32 target, s32 callbackArg);

static void func_801B001C(void) {
    D_801CFD2C = g_dbIndex == 0 ? D_801B7D2C : D_801C3D2C;
    if (g_BattleEffectCount < 2) {
        *D_801CFD30 = -1;
    }
}

static void func_801B0070(s32 targetMask, s32 callbackArg) { func_801B1858(targetMask, callbackArg); }

static s32 func_801B0090(VECTOR* first, VECTOR* second, VECTOR* axis) {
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
static void func_801B016C(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

static void func_801B02E8(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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
static s16 func_801B03C4(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static void func_801B04A8(void) {
    Lv4JibakData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801B7D28[0] = effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, -(effect->Scale >> 3));
    desc = (SpriteRenderDesc*)((u8*)D_801B7D28 - 8);
    D_801CFD2C = func_800D4D90(desc, g_cDb->unk70, 12, D_801CFD2C);
    if (effect->AnimationFrame >= 11) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B096C(Lv4JibakWork* work, Lv4JibakList* list);
void func_801B0CF4(Lv4JibakWork* work, Lv4JibakList* list, s32 color);

typedef struct {
    u8 bytes[8];
} Lv4JibakPosBytes;

void func_801B0574(void) {
    Lv4JibakData* effect;
    Lv4JibakData* child;
    Lv4JibakList* list;
    Lv4JibakWork* work;
    s32 color;
    s32 radius;
    s32 diameter;
    s32 random;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    list = &D_801CFD40[(s16)effect->ListIndex];
    work = (Lv4JibakWork*)0x1F800000;
    switch (effect->unk14) {
    case 0:
        list->first = 0;
        color = effect->AnimationFrame * 0x60606;
        if (effect->AnimationFrame >= 7) {
            effect->unk14 = 1;
        }
        break;
    case 1:
        list->first = 0;
        color = 0x303030;
        if (effect->AnimationFrame >= 11) {
            effect->unk14 = 2;
        }
        break;
    case 2:
        color = 0x303030;
        list->first = effect->AnimationFrame - 11;
        if (list->count == list->first) {
            effect->unk14 = 3;
            effect->unk12 = (u16)effect->AnimationFrame + 4;
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 250);
        }
        break;
    case 3:
        if (D_80062D98 == 0) {
            radius = effect->Scale;
            diameter = radius * 2;
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B04A8)];
                *(Lv4JibakPosBytes*)&child->Pos = *(Lv4JibakPosBytes*)&effect->Pos;
                child->Pos.vx += rand() % diameter - radius;
                child->Pos.vy += rand() % diameter - radius;
                child->Pos.vz += rand() % diameter - radius;
                random = rand() % 4096 + 2048;
                child->Scale = (effect->ScaleStep * random) >> 12;
            }
        }
        if (effect->AnimationFrame >= effect->unk12) {
            effect->unk14 = 4;
            effect->unk12 = (u16)effect->unk12 + 5;
        }
        break;
    case 4:
        if (effect->AnimationFrame >= effect->unk12) {
            effect->unk14 = 5;
        }
        break;
    case 5:
        if (D_80062D98 == 0) {
            func_800D5774(effect->TargetIndex);
            effect->unk14 = 6;
            effect->unk12 = (u16)effect->unk12 + 8;
        }
        break;
    case 6:
        if (effect->AnimationFrame >= effect->unk12) {
            effect->StartFrame = -1;
        }
        break;
    }
    if (list->count != list->first) {
        func_801B0CF4(work, list, color);
        if (effect->unk14 == 2) {
            func_801B096C(work, list);
        }
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B096C(Lv4JibakWork* work, Lv4JibakList* list) {
    POLY_G3* poly;
    s32 index;
    s32 i;
    s32 distance;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    poly = D_801CFD2C;
    index = list->first;
    for (i = 0; i < 40; i++) {
        work->direction.vx = rand() % 4096 - 2048;
        work->direction.vy = -(rand() % 2048);
        work->direction.vz = rand() % 4096 - 2048;
        work->tangent.vx = -work->direction.vy - work->direction.vz;
        work->tangent.vy = work->direction.vx - work->direction.vz;
        work->tangent.vz = work->direction.vx + work->direction.vy;
        VectorNormal(&work->direction, &work->direction);
        VectorNormal(&work->tangent, &work->tangent);
        distance = rand() % 180 + 400;
        work->vertex[0] = list->entries[index].pos;
        work->vertex[0].vx += (distance * work->direction.vx) >> 12;
        work->vertex[0].vy += (distance * work->direction.vy) >> 12;
        work->vertex[0].vz += (distance * work->direction.vz) >> 12;
        work->vertex[1] = list->entries[index].pos;
        distance >>= 3;
        work->vertex[1].vx += (distance * work->tangent.vx) >> 12;
        work->vertex[1].vy += (distance * work->tangent.vy) >> 12;
        work->vertex[1].vz += (distance * work->tangent.vz) >> 12;
        work->depth = RotTransPers3(&work->vertex[0], &work->vertex[1], &list->entries[index].pos, (long*)&poly->x0,
                                    (long*)&poly->x1, (long*)&poly->x2, &work->interp, &work->flag);
        *(s32*)&poly->r0 = 0x2030A;
        *(s32*)&poly->r1 = work->direction.vx & 0x1F1F3F;
        *(s32*)&poly->r2 = 0xE0E24;
        setlen(poly, 6);
        setcode(poly, 0x32);
        addPrim(&g_cDb->unk70[work->depth >> 2], poly);
        poly++;
    }
    D_801CFD2C = poly;
}

void func_801B0DF0(Lv4JibakWork* work, Lv4JibakEntry* entry, s32 value);
void func_801B0FE4(Lv4JibakWork* quad, Lv4JibakEntry* turn, s32 radius);

void func_801B0CF4(Lv4JibakWork* work, Lv4JibakList* list, s32 color) {
    s32 i;
    s32 index;
    s32 offset;
    Lv4JibakEntry* entry;

    func_801B0FE4(work, &list->entries[list->first], 0x1A);
    index = list->first;
    if (index < list->count) {
        offset = (index * 0x1C) + 0x58;
        do {
            for (i = 0; i < 4; i++) {
                work->previousScreenXY[i] = work->screenXY[i];
            }
            work->previousDepth = work->depth;
            entry = (Lv4JibakEntry*)((u8*)list + offset);
            func_801B0FE4(work, entry, 0x1A);
            offset += 0x1C;
            func_801B0DF0(work, entry, color);
            index++;
        } while (index < list->count);
    }
}

void func_801B0DF0(Lv4JibakWork* work, Lv4JibakEntry* entry, s32 value) {
    DR_MODE* mode;
    POLY_F4* quad;
    s32 index;
    s32 i;
    s32 next;

    index = (work->previousDepth + work->depth) >> 3;
    if (index >= 0) {
        mode = D_801CFD2C;
        SetDrawMode(mode, 0, 1, 0x20, NULL);
        addPrim(&g_cDb->unk70[index], mode);
        mode++;
        quad = (POLY_F4*)mode;
        for (i = 0; i < 4; i++) {
            next = (i + 1) & 3;
            *(s32*)&quad->x0 = work->screenXY[i];
            *(s32*)&quad->x1 = work->screenXY[next];
            *(s32*)&quad->x2 = work->previousScreenXY[i];
            *(s32*)&quad->x3 = work->previousScreenXY[next];
            *(s32*)&quad->r0 = value;
            setlen(quad, 5);
            setcode(quad, 0x2A);
            addPrim(&g_cDb->unk70[index], quad);
            quad++;
        }
        mode = (DR_MODE*)quad;
        SetDrawMode(mode, 0, 1, 0x40, NULL);
        addPrim(&g_cDb->unk70[index], mode);
        mode++;
        D_801CFD2C = mode;
    }
}

// Projects a turning diamond of the given radius, four vertices, into the screen.
void func_801B0FE4(Lv4JibakWork* quad, Lv4JibakEntry* turn, s32 radius) {
    func_801B016C(turn->angle, &quad->rotation, &turn->axis);
    quad->rotation.t[0] = turn->pos.vx;
    quad->rotation.t[1] = turn->pos.vy;
    quad->rotation.t[2] = turn->pos.vz;
    quad->vertex[0].vx = 0;
    quad->vertex[0].vy = -radius;
    quad->vertex[0].vz = 0;
    quad->vertex[1].vx = radius;
    quad->vertex[1].vy = 0;
    quad->vertex[1].vz = 0;
    quad->vertex[2].vx = 0;
    quad->vertex[2].vy = radius;
    quad->vertex[2].vz = 0;
    quad->vertex[3].vx = -radius;
    quad->vertex[3].vy = 0;
    quad->vertex[3].vz = 0;
    CompMatrix(&g_BattleWorldView.m, &quad->rotation, &quad->view);
    gte_SetRotMatrix(&quad->view);
    gte_SetTransMatrix(&quad->view);
    gte_ldv3(&quad->vertex[0], &quad->vertex[1], &quad->vertex[2]);
    gte_rtpt();
    gte_stsxy3(&quad->screenXY[0], &quad->screenXY[1], &quad->screenXY[2]);
    gte_ldv0(&quad->vertex[3]);
    gte_rtps();
    gte_stsxy2(&quad->screenXY[3]);
    gte_avsz4();
    gte_stotz(&quad->depth);
}

// Draws a semi-transparent line of one colour between two world points.
static void func_801B115C(Lv4JibakLineWork* work, SVECTOR* from, SVECTOR* to, s32 color) {
    LINE_G2* line;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    line = D_801CFD2C;
    work->otz = RotTransPers(from, (long*)&line->x0, &work->interp, &work->flag);
    RotTransPers(to, (long*)&line->x1, &work->interp, &work->flag);
    *(s32*)&line->r0 = color;
    *(s32*)&line->r1 = color;
    setlen(line, 4);
    setcode(line, 0x52);
    addPrim(&g_cDb->unk70[work->otz >> 2], line);
    line++;
    D_801CFD2C = line;
}

void func_801B128C(s32 target, s32 callbackArg) {
    Lv4JibakData* effect;
    Lv4JibakList* list;
    Lv4JibakBuildWork* work = (Lv4JibakBuildWork*)0x1F800000;
    s32 radius;
    s32 index;
    s32 random;
    s32 length;
    s32 segments;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0574)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    radius = (s16)g_BattleModels[target].collisionRadius + 224;
    if (radius >= 1267) {
        radius = 1266;
    }
    effect->Scale = radius;
    effect->unk12 = 0;
    effect->unk14 = 0;
    effect->TargetIndex = target;
    effect->ListIndex = D_801CFD3C;
    index = D_801CFD3C++;
    effect->ScaleStep = (radius << 12) / 300;
    list = &D_801CFD40[index];
    // The SVECTOR padding halfword records whether the origin is initialized.
    if (D_801CFD34.pad == 0) {
        BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &D_801CFD34);
        D_801CFD34.vy = 0;
        D_801CFD34.pad = 1;
    }
    random = rand();
    list->direction.vx = effect->Pos.vx - D_801CFD34.vx;
    list->direction.vy = 0;
    list->direction.vz = effect->Pos.vz - D_801CFD34.vz;
    if (random & 1) {
        list->tangent.vx = -list->direction.vz;
        list->tangent.vz = list->direction.vx;
    } else {
        list->tangent.vx = list->direction.vz;
        list->tangent.vz = -list->direction.vx;
    }
    list->tangent.vy = 0;
    // VectorNormal returns the squared length, although libgte.h declares void.
    length = ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&list->direction, &list->direction);
    VectorNormal(&list->tangent, &list->tangent);
    length = SquareRoot0(length);
    work->distance = random % 140 + 200;
    radius = radius / 3;
    work->amplitude = radius + random % radius;
    work->angle = work->angleStep = 4096 / (random % 12 + 16);
    work->point[0] = D_801CFD34;
    work->point[1] = effect->Pos;
    work->tangent.vx = (list->direction.vx * work->distance) >> 12;
    work->tangent.vy = 0;
    work->tangent.vz = (list->direction.vz * work->distance) >> 12;
    work->side = list->tangent;
    segments = length / work->distance + 1;
    if (segments >= 33) {
        segments = 32;
    }
    list->count = segments;
    segments++;
    list->entries[0].pos = work->point[0];
    for (radius = 1; radius < segments; radius++) {
        work->point[0].vx += work->tangent.vx;
        work->point[0].vz += work->tangent.vz;
        length = (rsin(work->angle) * work->amplitude) >> 12;
        work->point[2].vx = work->point[0].vx + ((length * work->side.vx) >> 12);
        work->point[2].vy = 0;
        work->point[2].vz = work->point[0].vz + ((length * work->side.vz) >> 12);
        list->entries[radius].pos = work->point[2];
        work->direction.vx = work->point[2].vx - list->entries[radius - 1].pos.vx;
        work->direction.vy = 0;
        work->direction.vz = work->point[2].vz - list->entries[radius - 1].pos.vz;
        VectorNormal(&work->direction, &work->direction);
        list->entries[radius].angle = func_801B0090(&D_801B7D00, &work->direction, &work->axis);
        list->entries[radius].axis = work->axis;
        work->angle += work->angleStep;
    }
    list->entries[0].axis = list->entries[1].axis;
    list->entries[0].angle = list->entries[1].angle;
}

void func_801B1858(s32 targetMask, s32 callbackArg) {
    D_801CFD30 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B001C)];
    BattleSetLoadTimToVram(lv4jibak_texture_tim, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 1, func_801B128C);
    D_801CFD34.pad = 0;
    D_801CFD3C = 0;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targetMask), 0x116);
}
