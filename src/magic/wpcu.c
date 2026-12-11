//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ char pad14[0xC];
} WpbaData;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[0x18];
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ char pad1E[2];
} WpbiData;
typedef struct {
    u8 bytes[8];
} Block;
extern VECTOR D_801D321C;
void func_801B07B4(void);

extern s32 D_801D31F0;
extern s32 D_801D31F4;
extern s32 D_801D31F8;
void func_801B0A0C(void);
void func_801B0BDC(void);
extern WpbaData g_BattleEffectSlots[];

extern s32 D_801BA4C4[];

extern s32 D_801B9930[];

extern s32 D_801B8F54[];

extern s32 D_801B8178[];

extern s32 D_801B78FC[];

extern s32 D_801B6ED8[];

extern s32 D_801B6718[];

extern s32 D_801B5B48[];

extern s32 D_801B4D54[];

extern s32 D_801B4200[];

extern s32 D_801B36E4[];

extern s32 D_801B2B98[];

extern s32 D_801B212C[];

extern s32 D_801B17EC[];

extern s32 D_801B0E0C[];
extern s32* D_801D322C;
extern s32 D_801D3230;
extern VECTOR D_801BB1D8;
extern SVECTOR D_801D31FC;
extern SVECTOR D_801D3204;
extern VECTOR D_801D320C;
void func_801B0D58(s32 targetMask, s32 callbackArg);

extern void* D_801D31E8;
extern char D_801BB1E8[];
extern char D_801C71E8[];
extern s32* D_801D31EC;

static void func_801B0000(void) {
    D_801D31E8 = g_dbIndex == 0 ? D_801BB1E8 : D_801C71E8;
    if (g_BattleEffectCount < 2) {
        *D_801D31EC = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) {
    D_801D322C = D_801B0E0C;
    D_801D3230 = 0;
    func_801B0D58(targetMask, callbackArg);
}

static void func_801B008C(s32 targetMask, s32 callbackArg) {
    D_801D322C = D_801B17EC;
    D_801D3230 = 0;
    func_801B0D58(targetMask, callbackArg);
}

static void func_801B00C4(s32 targetMask, s32 callbackArg) {
    D_801D322C = D_801B212C;
    D_801D3230 = 0;
    func_801B0D58(targetMask, callbackArg);
}

static void func_801B00FC(s32 targetMask, s32 callbackArg) {
    D_801D322C = D_801B2B98;
    D_801D3230 = 0;
    func_801B0D58(targetMask, callbackArg);
}

static void func_801B0134(s32 targetMask, s32 callbackArg) {
    D_801D322C = D_801B36E4;
    D_801D3230 = 0;
    func_801B0D58(targetMask, callbackArg);
}

static void func_801B016C(s32 targetMask, s32 callbackArg) {
    D_801D322C = D_801B4200;
    D_801D3230 = 0;
    func_801B0D58(targetMask, callbackArg);
}

static void func_801B01A4(s32 targetMask, s32 callbackArg) {
    D_801D322C = D_801B4D54;
    D_801D3230 = 0;
    func_801B0D58(targetMask, callbackArg);
}

static void func_801B01DC(s32 targetMask, s32 callbackArg) {
    D_801D322C = D_801B5B48;
    D_801D3230 = 0;
    func_801B0D58(targetMask, callbackArg);
}

static void func_801B0214(s32 targetMask, s32 callbackArg) {
    D_801D322C = D_801B6718;
    D_801D3230 = 0;
    func_801B0D58(targetMask, callbackArg);
}

static void func_801B024C(s32 targetMask, s32 callbackArg) {
    D_801D322C = D_801B6ED8;
    D_801D3230 = 0;
    func_801B0D58(targetMask, callbackArg);
}

static void func_801B0284(s32 targetMask, s32 callbackArg) {
    D_801D322C = D_801B78FC;
    D_801D3230 = 0;
    func_801B0D58(targetMask, callbackArg);
}

static void func_801B02BC(s32 targetMask, s32 callbackArg) {
    D_801D322C = D_801B8178;
    D_801D3230 = 0;
    func_801B0D58(targetMask, callbackArg);
}

static void func_801B02F4(s32 targetMask, s32 callbackArg) {
    D_801D322C = D_801B8F54;
    D_801D3230 = 0;
    func_801B0D58(targetMask, callbackArg);
}

static void func_801B032C(s32 targetMask, s32 callbackArg) {
    D_801D322C = D_801B9930;
    D_801D3230 = 0;
    func_801B0D58(targetMask, callbackArg);
}

static void func_801B0364(s32 targetMask, s32 callbackArg) {
    D_801D322C = D_801BA4C4;
    D_801D3230 = 0;
    func_801B0D58(targetMask, callbackArg);
}

static s32 func_801B039C(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B0478(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

static void func_801B05F4(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static s16 func_801B06D0(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

void func_801B07B4(void) {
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
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    func_801B0478(func_801B039C(&D_801BB1D8, &D_801D321C, &axis), &rotation, &axis);
    MulMatrix2(&rotation, &matrix);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 0x17C;
    ApplyMatrixLV(&matrix, &offset, &offset);
    matrix.t[0] += offset.vx;
    matrix.t[1] += offset.vy;
    matrix.t[2] += offset.vz;
    SetTransMatrix(&matrix);
    model = D_801D322C;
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
    D_801D31E8 = func_800D29D4((ModelRenderDesc*)0x1F800000, (u_long**)g_cDb->unk70, 0xC, D_801D31E8);
    if (effect->AnimationFrame >= 0x1E) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 4) {
            effect->Pos.vx = (u16)effect->Pos.vx + effect->Velocity.vx;
            effect->Pos.vy = (u16)effect->Pos.vy + effect->Velocity.vy;
            effect->Pos.vz = (u16)effect->Pos.vz + effect->Velocity.vz;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0A0C(void) {
    s32 unused[4];
    WpbaData* effect;
    WpbaData* spawned;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801D321C.vx = D_801D31FC.vx - D_801D3204.vx;
            D_801D321C.vy = D_801D31FC.vy - D_801D3204.vy;
            D_801D321C.vz = D_801D31FC.vz - D_801D3204.vz;
            scale = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&D_801D321C, &D_801D321C)) / 4;
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B07B4)];
            *(Block*)&spawned->Pos = *(Block*)&D_801D3204;
            spawned->Velocity.vx = (scale * D_801D321C.vx) >> 12;
            spawned->Velocity.vy = (scale * D_801D321C.vy) >> 12;
            spawned->Velocity.vz = (scale * D_801D321C.vz) >> 12;
        }
        if (effect->AnimationFrame == 4) {
            func_800D5774(D_801D31F4);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801D31FC), 0x12);
        }
        if (effect->AnimationFrame >= 30) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0BDC(void) {
    SVECTOR rot;
    MATRIX matrix;
    WpbiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleGetPartPosition(D_801D31F4, g_BattleModels[D_801D31F4].boneIndices[0], &D_801D31FC);
    BattleGetPartPosition(D_801D31F8, g_BattleModels[D_801D31F8].boneIndices[0], &D_801D3204);
    D_801D3204.pad = g_BattleModels[D_801D31F8].rootRot.vy;
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = D_801D3204.pad;
    RotMatrix(&rot, &matrix);
    ApplyMatrixLV(&matrix, &D_801BB1D8, &D_801D320C);
    if (D_801D3230 == 0) {
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0A0C)];
    }
    effect->unk1C = 0;
}

void func_801B0D58(s32 targetMask, s32 callbackArg) {
    s32 i;
    s32 count;

    D_801D31EC = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    D_801D31F0 = targetMask;
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801D31F4 = i;
            }
        }
    }
    D_801D31F8 = callbackArg;
    BattleEffectRegister(func_801B0BDC);
}
