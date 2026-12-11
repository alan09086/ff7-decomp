//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s32 Actor;
    /* 0x04 */ SVECTOR Pos; // pad holds the collision radius
    /* 0x0C */ s32 SpawnCount;
    /* 0x10 */ s32 unk10;
} WpyuTarget; // size:0x14

extern WpyuTarget D_801D3C04[6];
extern s32 D_801D3C7C[6];
extern s32 D_801D3BBC;
extern s32 D_801D3C94;
extern s32 D_801D3C98;
extern s32 D_801D3C9C;

extern SVECTOR D_801D3BCC;
extern SVECTOR D_801D3BD4;
void func_801B0F20(void);
extern VECTOR D_801BBBA4;
extern VECTOR D_801D3BEC;
extern s32 D_801BB390[];
extern s32 D_801B871C[];
extern s32 D_801B7554[];

typedef struct {
    u8 bytes[8];
} WpbaBlock; // copied with lwl/lwr pairs at offsets 0x04..0x0B

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 unk4; // inferred
    /* 0x06 */ s16 unk6; // inferred
    /* 0x08 */ s16 unk8; // inferred
    /* 0x0A */ char pad0A[2];
    /* 0x0C */ s16 unkC;  // inferred
    /* 0x0E */ s16 unkE;  // inferred
    /* 0x10 */ s16 unk10; // inferred
    /* 0x12 */ char pad12[2];
    /* 0x14 */ s16 unk14; // inferred
    /* 0x16 */ s16 unk16; // inferred
    /* 0x18 */ char pad18[4];
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ char pad1E[2];
} WpbaData; // size = 0x20
extern VECTOR D_801D3BDC;
void func_801B14A4(void);
void func_801B169C(void);
void func_801B1878(void);
void func_801B1D00(void);
extern s32 D_801D3BC0;
extern s32 D_801D3BC4;
extern s32 D_801D3BC8;
void func_801B23C8(void);
extern WpbaData g_BattleEffectSlots[];

extern s32 D_801BA410[];

extern s32 D_801B9DDC[];

extern s32 D_801B9288[];

extern s32 D_801B8038[];

extern s32 D_801B6B30[];

extern s32 D_801B6134[];

extern s32 D_801B5420[];

extern s32 D_801B4B8C[];

extern s32 D_801B4178[];

extern s32 D_801B3774[];

extern s32 D_801B2E40[];

extern s32 D_801B265C[];
extern s32* D_801D3BFC;
extern s32 D_801D3C00;
void func_801B25A8(s32 targetMask, s32 callbackArg);

extern void* D_801D3BB4;
extern char D_801BBBB4[];
extern char D_801C7BB4[];
extern s32* D_801D3BB8;

static void func_801B0000(void) {
    D_801D3BB4 = g_dbIndex == 0 ? D_801BBBB4 : D_801C7BB4;
    if (g_BattleEffectCount < 2) {
        *D_801D3BB8 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) {
    D_801D3BFC = D_801B265C;
    D_801D3C00 = 0;
    func_801B25A8(targetMask, callbackArg);
}

static void func_801B008C(s32 targetMask, s32 callbackArg) {
    D_801D3BFC = D_801B2E40;
    D_801D3C00 = 1;
    func_801B25A8(targetMask, callbackArg);
}

static void func_801B00C8(s32 targetMask, s32 callbackArg) {
    D_801D3BFC = D_801B3774;
    D_801D3C00 = 0;
    func_801B25A8(targetMask, callbackArg);
}

static void func_801B0100(s32 targetMask, s32 callbackArg) {
    D_801D3BFC = D_801B4178;
    D_801D3C00 = 1;
    func_801B25A8(targetMask, callbackArg);
}

static void func_801B013C(s32 targetMask, s32 callbackArg) {
    D_801D3BFC = D_801B4B8C;
    D_801D3C00 = 0;
    func_801B25A8(targetMask, callbackArg);
}

static void func_801B0174(s32 targetMask, s32 callbackArg) {
    D_801D3BFC = D_801B5420;
    D_801D3C00 = 0;
    func_801B25A8(targetMask, callbackArg);
}

static void func_801B01AC(s32 targetMask, s32 callbackArg) {
    D_801D3BFC = D_801B6134;
    D_801D3C00 = 0;
    func_801B25A8(targetMask, callbackArg);
}

static void func_801B01E4(s32 targetMask, s32 callbackArg) {
    D_801D3BFC = D_801B6B30;
    D_801D3C00 = 0;
    func_801B25A8(targetMask, callbackArg);
}

static void func_801B021C(s32 targetMask, s32 callbackArg) {
    D_801D3BFC = D_801B7554;
    D_801D3C00 = 2;
    func_801B25A8(targetMask, callbackArg);
}

static void func_801B0258(s32 targetMask, s32 callbackArg) {
    D_801D3BFC = D_801B8038;
    D_801D3C00 = 1;
    func_801B25A8(targetMask, callbackArg);
}

static void func_801B0294(s32 targetMask, s32 callbackArg) {
    D_801D3BFC = D_801B871C;
    D_801D3C00 = 2;
    func_801B25A8(targetMask, callbackArg);
}

static void func_801B02D0(s32 targetMask, s32 callbackArg) {
    D_801D3BFC = D_801B9288;
    D_801D3C00 = 1;
    func_801B25A8(targetMask, callbackArg);
}

static void func_801B030C(s32 targetMask, s32 callbackArg) {
    D_801D3BFC = D_801B9DDC;
    D_801D3C00 = 0;
    func_801B25A8(targetMask, callbackArg);
}

static void func_801B0344(s32 targetMask, s32 callbackArg) {
    D_801D3BFC = D_801BA410;
    D_801D3C00 = 0;
    func_801B25A8(targetMask, callbackArg);
}

static void func_801B037C(s32 targetMask, s32 callbackArg) {
    D_801D3BFC = D_801BB390;
    D_801D3C00 = 3;
    func_801B25A8(targetMask, callbackArg);
}

static s32 func_801B03B8(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B0494(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

static void func_801B0610(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static s16 func_801B06EC(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

void func_801B07D0(void) {
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX axisMatrix;
    VECTOR offset;
    VECTOR axis;
    WpbaData* slot;
    ModelRenderDesc* desc;
    s16 nextFrame;
    s16 nextZ;

    rotation.vx = 0;
    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vy = (u16)slot->unk14;
    rotation.vz = -0x400;
    RotMatrixYXZ(&rotation, &matrix);
    matrix.t[0] = slot->unk4;
    matrix.t[1] = slot->unk6;
    matrix.t[2] = slot->unk8;
    func_801B0494(func_801B03B8(&D_801BBBA4, &D_801D3BEC, &axis), &axisMatrix, &axis);
    MulMatrix2(&axisMatrix, &matrix);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 0;
    ApplyMatrixLV(&matrix, &offset, &offset);
    matrix.t[0] += offset.vx;
    matrix.t[1] += offset.vy;
    matrix.t[2] += offset.vz;
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->flags = 0x80;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    desc->model = D_801D3BFC;
    if (slot->AnimationFrame >= 0x16) {
        desc->flags = 0x88;
        desc->color = (slot->AnimationFrame - 0x16) * 512;
    }
    SetFarColor(0, 0, 0);
    D_801D3BB4 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 0xC, D_801D3BB4);
    if (slot->AnimationFrame >= 0x1E) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        nextFrame = (u16)slot->AnimationFrame + 1;
        slot->unk4 = (s16)((u16)slot->unk4 + (u16)slot->unkC);
        slot->unk6 = (s16)((u16)slot->unk6 + (u16)slot->unkE);
        nextZ = (u16)slot->unk8 + (u16)slot->unk10;
        slot->unk8 = nextZ;
        slot->unk14 = (u16)slot->unk14 + (u16)slot->unk16;
        slot->AnimationFrame = nextFrame;
    }
}

void func_801B0A24(void) {
    SVECTOR rot;
    MATRIX matrix;
    MATRIX lookMatrix;
    VECTOR offset;
    VECTOR vec;
    WpbaData* slot;
    s16 animFrame;
    s16 nextZ;

    rot.vx = 0;
    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vy = (u16)slot->unk14;
    rot.vz = -0x400;
    RotMatrixYXZ(&rot, &matrix);
    matrix.t[0] = (s32)slot->unk4;
    matrix.t[1] = (s32)slot->unk6;
    matrix.t[2] = (s32)slot->unk8;
    func_801B0494(func_801B03B8(&D_801BBBA4, &D_801D3BEC, &vec), &lookMatrix, &vec);
    MulMatrix2(&lookMatrix, &matrix);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 0;
    ApplyMatrixLV(&matrix, &offset, &offset);
    matrix.t[0] += offset.vx;
    matrix.t[1] += offset.vy;
    matrix.t[2] += offset.vz;
    SetTransMatrix(&matrix);
    *(s32*)0x1F800004 = 0x80;
    *(s16*)0x1F800008 = 0;
    *(s16*)0x1F80000A = 0;
    *(s16*)0x1F80000C = 0;
    *(s16*)0x1F80000E = 0;
    *(s32**)0x1F800000 = D_801D3BFC;
    SetFarColor(0, 0, 0);
    D_801D3BB4 = func_800D29D4((ModelRenderDesc*)0x1F800000, (u32**)g_cDb->unk70, 0xC, D_801D3BB4);
    if (slot->AnimationFrame >= 0x18) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        animFrame = slot->AnimationFrame;
        if (animFrame < 0xC) {
            slot->unk4 = (s16)((u16)slot->unk4 + (u16)slot->unkC);
            slot->unk6 = (s16)((u16)slot->unk6 + (u16)slot->unkE);
            nextZ = (u16)slot->unk8 + (u16)slot->unk10;
            slot->unk8 = nextZ;
            slot->unk14 = (u16)slot->unk14 + (u16)slot->unk16;
        } else if (animFrame < 0x18) {
            slot->unk4 = (s16)((u16)slot->unk4 - (u16)slot->unkC);
            slot->unk6 = (s16)((u16)slot->unk6 - (u16)slot->unkE);
            nextZ = (u16)slot->unk8 - (u16)slot->unk10;
            slot->unk8 = nextZ;
            slot->unk14 = (u16)slot->unk14 + (u16)slot->unk16;
        }
        if (slot->AnimationFrame == 6) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801D3BCC), 0x159);
        }
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

void func_801B0CD0(void) {
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX axisMatrix;
    VECTOR offset;
    VECTOR axis;
    WpbaData* slot;
    ModelRenderDesc* desc;
    s16 nextFrame;
    s16 nextZ;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = (u16)slot->unk14;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    matrix.t[0] = slot->unk4;
    matrix.t[1] = slot->unk6;
    matrix.t[2] = slot->unk8;
    func_801B0494(func_801B03B8(&D_801BBBA4, &D_801D3BEC, &axis), &axisMatrix, &axis);
    MulMatrix2(&axisMatrix, &matrix);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 0;
    ApplyMatrixLV(&matrix, &offset, &offset);
    matrix.t[0] += offset.vx;
    matrix.t[1] += offset.vy;
    matrix.t[2] += offset.vz;
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->flags = 0x80;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    desc->model = D_801D3BFC;
    if (slot->AnimationFrame >= 2) {
        desc->flags = 0x88;
        desc->color = (slot->AnimationFrame - 2) * 512;
    }
    SetFarColor(0, 0, 0);
    D_801D3BB4 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 0xC, D_801D3BB4);
    if (slot->AnimationFrame >= 4) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        nextFrame = (u16)slot->AnimationFrame + 1;
        slot->unk4 = (s16)((u16)slot->unk4 + (u16)slot->unkC);
        slot->unk6 = (s16)((u16)slot->unk6 + (u16)slot->unkE);
        nextZ = (u16)slot->unk8 + (u16)slot->unk10;
        slot->unk8 = nextZ;
        slot->unk14 = (u16)slot->unk14 + (u16)slot->unk16;
        slot->AnimationFrame = nextFrame;
    }
}

void func_801B0F20(void) {
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX axisMatrix;
    VECTOR offset;
    VECTOR axis;
    WpbaData* slot;
    ModelRenderDesc* desc;
    s32 fade;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = (u16)slot->unk14;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    matrix.t[0] = slot->unk4;
    matrix.t[1] = slot->unk6;
    matrix.t[2] = slot->unk8;
    func_801B0494(func_801B03B8(&D_801BBBA4, &D_801D3BEC, &axis), &axisMatrix, &axis);
    MulMatrix2(&axisMatrix, &matrix);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 0;
    ApplyMatrixLV(&matrix, &offset, &offset);
    matrix.t[0] += offset.vx;
    matrix.t[1] += offset.vy;
    matrix.t[2] += offset.vz;
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->flags = 0x80;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    desc->model = D_801D3BFC;
    if (slot->AnimationFrame < 4) {
        desc->flags = 0x88;
        desc->color = 0x1000 - slot->AnimationFrame * 0x400;
    } else if (slot->AnimationFrame >= slot->unk1C - 4) {
        desc->flags = 0x88;
        fade = slot->AnimationFrame + 4;
        fade -= slot->unk1C;
        desc->color = fade << 10;
    }
    SetFarColor(0, 0, 0);
    D_801D3BB4 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 0xC, D_801D3BB4);
    if (slot->AnimationFrame >= slot->unk1C) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (slot->AnimationFrame < 4) {
            slot->unk4 = (u16)slot->unk4 + (u16)slot->unkC;
            slot->unk6 = (u16)slot->unk6 + (u16)slot->unkE;
            slot->unk8 = (u16)slot->unk8 + (u16)slot->unk10;
            slot->unk14 = (u16)slot->unk14 + (u16)slot->unk16;
        }
        if (slot->AnimationFrame == 4) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801D3BCC), 0x159);
        }
        slot->AnimationFrame++;
    }
}

void func_801B11F8(void) {
    SVECTOR rot;
    MATRIX matrix;
    MATRIX rotMatrix;
    VECTOR scale;
    VECTOR axis;
    VECTOR cross;
    WpbaData* slot;
    s32* model;

    rot.vz = 0x400;
    rot.vx = 0;
    rot.vy = 0;
    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rot, &matrix);
    matrix.t[0] = (s32)slot->unk4;
    matrix.t[1] = (s32)slot->unk6;
    matrix.t[2] = (s32)slot->unk8;
    axis.vx = slot->unkC;
    axis.vy = slot->unkE;
    axis.vz = slot->unk10;
    VectorNormal(&axis, &axis);
    func_801B0494(func_801B03B8(&D_801BBBA4, &axis, &cross), &rotMatrix, &cross);
    MulMatrix2(&rotMatrix, &matrix);
    scale.vz = 0xCCC;
    scale.vy = 0xCCC;
    scale.vx = 0xCCC;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    axis.vx = 0;
    axis.vy = 0;
    axis.vz = 0;
    ApplyMatrixLV(&matrix, &axis, &axis);
    matrix.t[0] += axis.vx;
    matrix.t[1] += axis.vy;
    matrix.t[2] += axis.vz;
    SetTransMatrix(&matrix);
    model = D_801D3BFC;
    ((ModelRenderDesc*)0x1F800000)->flags = 0x80;
    ((ModelRenderDesc*)0x1F800000)->uvOffset = 0;
    ((ModelRenderDesc*)0x1F800000)->color = 0;
    ((ModelRenderDesc*)0x1F800000)->tpage = 0;
    ((ModelRenderDesc*)0x1F800000)->clut = 0;
    ((ModelRenderDesc*)0x1F800000)->model = model;
    if (slot->AnimationFrame >= 6) {
        ((ModelRenderDesc*)0x1F800000)->flags = 0x88;
        ((ModelRenderDesc*)0x1F800000)->color = (slot->AnimationFrame - 6) * 0x400;
    }
    SetFarColor(0, 0, 0);
    D_801D3BB4 = func_800D29D4((ModelRenderDesc*)0x1F800000, (u_long**)g_cDb->unk70, 0xC, D_801D3BB4);
    if (slot->AnimationFrame >= 0xA) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (slot->AnimationFrame < 4) {
            slot->unk4 = (s16)((u16)slot->unk4 + (u16)slot->unkC);
            slot->unk6 = (s16)((u16)slot->unk6 + (u16)slot->unkE);
            slot->unk8 = (s16)((u16)slot->unk8 + (u16)slot->unk10);
        }
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

void func_801B07D0();

void func_801B14A4(void) {
    s32 unused[4]; // 16 bytes of frame that the function never uses
    WpbaData* slot;
    WpbaData* newSlot;
    s32 scale;
    s32 scaledZ;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (slot->AnimationFrame == 0) {
            D_801D3BEC.vx = D_801D3BCC.vx - D_801D3BD4.vx;
            D_801D3BEC.vy = D_801D3BCC.vy - D_801D3BD4.vy;
            D_801D3BEC.vz = D_801D3BCC.vz - D_801D3BD4.vz;
            scale = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&D_801D3BEC, &D_801D3BEC)) / 6;
            newSlot = &g_BattleEffectSlots[BattleEffectRegister(func_801B07D0)];
            *(WpbaBlock*)&newSlot->unk4 = *(WpbaBlock*)&D_801D3BD4;
            newSlot->unkC = (s16)((scale * D_801D3BEC.vx) >> 12);
            newSlot->unkE = (s16)((scale * D_801D3BEC.vy) >> 12);
            scaledZ = (scale * D_801D3BEC.vz) >> 12;
            newSlot->unk14 = 0;
            newSlot->unk16 = 0x2BC;
            newSlot->unk10 = scaledZ;
        }
        if (slot->AnimationFrame == 7) {
            func_800D5774((u32)D_801D3BC4);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801D3BCC), 0x159);
        }
        if (slot->AnimationFrame >= 0x1E) {
            slot->StartFrame = -1;
        }
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

void func_801B169C(void) {
    s32 unused[4]; // 16 bytes of frame that the function never uses
    WpbaData* slot;
    WpbaData* newSlot;
    s32 scale;
    s32 scaledZ;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (slot->AnimationFrame == 0) {
            D_801D3BEC.vx = D_801D3BCC.vx - D_801D3BD4.vx;
            D_801D3BEC.vy = D_801D3BCC.vy - D_801D3BD4.vy;
            D_801D3BEC.vz = D_801D3BCC.vz - D_801D3BD4.vz;
            scale = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&D_801D3BEC, &D_801D3BEC)) / 4;
            newSlot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0A24)];
            *(WpbaBlock*)&newSlot->unk4 = *(WpbaBlock*)&D_801D3BD4;
            newSlot->unkC = (s16)((scale * D_801D3BEC.vx) >> 12);
            newSlot->unkE = (s16)((scale * D_801D3BEC.vy) >> 12);
            scaledZ = (scale * D_801D3BEC.vz) >> 12;
            newSlot->unk14 = 0;
            newSlot->unk16 = 0x2BC;
            newSlot->unk10 = scaledZ;
        }
        if (slot->AnimationFrame == 0x14) {
            func_800D5774((u32)D_801D3BC4);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801D3BCC), 0x159);
        }
        if (slot->AnimationFrame >= 0x1E) {
            slot->StartFrame = -1;
        }
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

void func_801B1878(void) {
    s32 unused[4]; // Reserved local storage in the original frame.
    WpbaData* slot;
    WpbaData* newSlot;
    s32 value;
    s32 scale;
    s32 scaledZ;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (slot->AnimationFrame == 0) {
            D_801D3BEC.vx = D_801D3BCC.vx - D_801D3BD4.vx;
            D_801D3BEC.vy = D_801D3BCC.vy - D_801D3BD4.vy;
            D_801D3BEC.vz = D_801D3BCC.vz - D_801D3BD4.vz;
            VectorNormal(&D_801D3BEC, &D_801D3BEC);
            newSlot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0CD0)];
            *(WpbaBlock*)&newSlot->unk4 = *(WpbaBlock*)&D_801D3BD4;
            newSlot->unkC = ((u32)D_801D3BEC.vx * 75) >> 10;
            newSlot->unkE = ((u32)D_801D3BEC.vy * 75) >> 10;
            scaledZ = ((u32)D_801D3BEC.vz * 75) >> 10;
            newSlot->unk14 = 0;
            newSlot->unk16 = 700;
            newSlot->unk10 = scaledZ;
        }
        if ((u32)((u16)slot->AnimationFrame - 7) < 7) {
            newSlot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0F20)];
            *(WpbaBlock*)&newSlot->unk4 = *(WpbaBlock*)&D_801D3BCC;
            value = g_BattleModels[D_801D3BC4].collisionRadius;
            newSlot->unk4 += rand() % (value * 2) - value;
            newSlot->unk6 += rand() % (value * 2) - value;
            newSlot->unk8 += rand() % (value * 2) - value;
            scale = rand() % 150 + 300;
            value = (scale * D_801D3BEC.vx) >> 12;
            newSlot->unkC = value;
            newSlot->unk4 -= value * 4;
            value = (scale * D_801D3BEC.vy) >> 12;
            newSlot->unkE = value;
            newSlot->unk6 -= value * 4;
            value = (scale * D_801D3BEC.vz) >> 12;
            newSlot->unk10 = value;
            newSlot->unk8 -= value * 4;
            newSlot->unk14 = rand() % 200 + 300;
            newSlot->unk16 = rand() % 300 + 400;
            newSlot->unk1C = 29 - (u16)slot->AnimationFrame;
        }
        if (slot->AnimationFrame == 26) {
            func_800D5774(D_801D3BC4);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801D3BCC), 0x155);
        }
        if (slot->AnimationFrame >= 30) {
            slot->StartFrame = -1;
        }
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

void func_801B1D00(void) {
    SVECTOR position;
    WpbaData* effect;
    WpbaData* child;
    VECTOR* direction;
    u32 actor;
    s32 radius;
    s32 selected;
    s32 range;
    s32 value;
    s32 count;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        value = 0;
        if (effect->AnimationFrame == 0) {
            for (actor = 0; (s32)actor < 10; actor++) {
                if ((1 << actor) & D_801D3BC0) {
                    D_801D3C04[value].Actor = actor;
                    BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[0], &D_801D3C04[value].Pos);
                    {
                        s32 targetRadius = g_BattleModels[actor].collisionRadius;
                        if (targetRadius > 1200) {
                            targetRadius = 1200;
                        }
                        D_801D3C04[value].Pos.pad = targetRadius;
                    }
                    D_801D3C04[value].SpawnCount = 0;
                    value++;
                }
            }
            D_801D3BBC = value;
            D_801D3C98 = 1;
            D_801D3C9C = 24 / value;
            BattleAkaoCommand(0x20, 0x40, 0x2A0);
        }
        if (D_801D3C98 == 1) {
            switch (D_801D3BBC) {
            case 0:
                break;
            case 1:
                D_801D3C7C[0] = 0;
                break;
            case 2:
                actor = rand() % 2;
                D_801D3C7C[0] = actor;
                D_801D3C7C[1] = (actor + 1) & 1;
                break;
            default:
                for (actor = 0; (s32)actor < D_801D3BBC; actor++) {
                    D_801D3C7C[actor] = actor;
                }
                for (actor = 0, count = D_801D3BBC; (s32)actor < count; actor++) {
                    s32* swapTarget;
                    value = count - (s32)actor;
                    if (value < 2) {
                        break;
                    }
                    selected = rand() % value + (s32)actor;
                    value = D_801D3C7C[actor];
                    count = D_801D3BBC;
                    swapTarget = &D_801D3C7C[selected];
                    selected = *swapTarget;
                    D_801D3C7C[actor] = selected;
                    *swapTarget = value;
                }
                break;
            }
            D_801D3C98 = 0;
            D_801D3C94 = 0;
        }
        actor = 0;
        if (D_801D3C98 == 0) {
            direction = &D_801D3BEC;
            value = D_801D3C7C[D_801D3C94];
            selected = value;
            radius = D_801D3C04[value].Pos.pad;
            range = radius * 2;
            for (; (s32)actor < 2; actor++) {
                SVECTOR* origin;
                s32 x;
                s32 y;
                s32 z;
                D_801D3C04[selected].SpawnCount++;
                if (D_801D3C04[selected].SpawnCount > D_801D3C9C) {
                    break;
                }
                *(WpbaBlock*)&position = *(WpbaBlock*)&D_801D3C04[selected].Pos;
                position.vx += rand() % range - radius;
                position.vy += rand() % range - radius;
                position.vz += rand() % range - radius;
                origin = &D_801D3BD4;
                x = position.vx - origin->vx;
                y = position.vy - origin->vy;
                z = position.vz - origin->vz;
                direction->vx = x;
                direction->vy = y;
                direction->vz = z;
                value = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(direction, direction)) / 4;
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B11F8)];
                *(WpbaBlock*)&child->unk4 = *(WpbaBlock*)origin;
                child->unkC = (value * direction->vx) >> 12;
                child->unkE = (value * direction->vy) >> 12;
                child->unk10 = (value * direction->vz) >> 12;
                child->unk1C = 30 - (u16)effect->AnimationFrame;
            }
            D_801D3C94++;
            if (D_801D3C94 >= D_801D3BBC) {
                value = 0;
                for (actor = 0; (s32)actor < D_801D3BBC; actor++) {
                    if (D_801D3C04[actor].SpawnCount >= D_801D3C9C) {
                        value++;
                    }
                }
                if (value >= D_801D3BBC) {
                    D_801D3C98 = 2;
                } else {
                    D_801D3C98 = 1;
                }
            }
        }
        if (effect->AnimationFrame == 25) {
            for (actor = 0; (s32)actor < 10; actor++) {
                if ((1 << actor) & D_801D3BC0) {
                    func_800D5774(actor);
                }
            }
        }
        if (effect->AnimationFrame >= 30) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B23C8(void) {
    SVECTOR rot;
    MATRIX matrix;
    WpbaData* slots;
    WpbaData* slot;
    u16 rootRotY;

    slots = g_BattleEffectSlots;
    slot = &slots[g_BattleEffectCursor];
    slot->StartFrame = -1;
    BattleGetPartPosition(D_801D3BC4, (s32)g_BattleModels[D_801D3BC4].boneIndices[0], &D_801D3BCC);
    BattleGetPartPosition(D_801D3BC8, (s32)g_BattleModels[D_801D3BC8].boneIndices[0], &D_801D3BD4);
    rootRotY = (u16)g_BattleModels[D_801D3BC8].rootRot.vy;
    rot.vx = 0;
    rot.vz = 0;
    D_801D3BD4.pad = rootRotY;
    rot.vy = rootRotY;
    RotMatrix(&rot, &matrix);
    ApplyMatrixLV(&matrix, &D_801BBBA4, &D_801D3BDC);
    switch (D_801D3C00) {
    case 0:
        slot = &slots[BattleEffectRegister(func_801B14A4)];
        break;
    case 1:
        slot = &slots[BattleEffectRegister(func_801B169C)];
        break;
    case 2:
        slot = &slots[BattleEffectRegister(func_801B1878)];
        break;
    case 3:
        slot = &slots[BattleEffectRegister(func_801B1D00)];
        break;
    }
    slot->unk1C = 0;
}

void func_801B25A8(s32 targetMask, s32 callbackArg) {
    s32 i;
    s32 count;

    D_801D3BB8 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    D_801D3BC0 = targetMask;
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801D3BC4 = i;
            }
        }
    }
    D_801D3BC8 = callbackArg;
    BattleEffectRegister(func_801B23C8);
}
