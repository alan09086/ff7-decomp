//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern CVECTOR D_801D11BC;
extern VECTOR D_801D1178;
extern VECTOR D_801D1188[];
extern MATRIX D_801E91DC;
extern s32 D_801E91FC;
extern s32 D_801E91D8;
extern SVECTOR g_BattleCameraPos;
void func_801B048C(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ s16 HeightOffset;
    /* 0x12 */ s16 HeightOffsetStep;
    /* 0x14 */ s16 SpawnIndex;
    /* 0x16 */ char pad16[0xA];
} Lv5DeathData; // size:0x20
extern Lv5DeathData g_BattleEffectSlots[];
extern u16 D_801D11CC[2];
extern char D_801D11D0[];
extern char D_801DD1D0[];
extern void* D_801E91D0;
extern Lv5DeathData* D_801E91D4;

void func_801B0BFC(s32 targetMask);

static void func_801B0000(void) {
    D_801E91D0 = g_dbIndex == 0 ? D_801D11D0 : D_801DD1D0;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801E91D4 = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B0BFC(targetMask); }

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

void func_801B048C(void) {
    Lv5DeathData* effect;
    MATRIX* matrix;
    u32* drawPtr;
    CVECTOR* color;
    DB* db;
    s16 frame;
    s8 fade;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 6) {
        fade = frame * 0x10;
    } else if (frame >= 0x11) {
        fade = 0x60 - ((frame - 0x11) * 0xC);
    } else {
        fade = 0x60;
    }
    color = &D_801D11BC;
    color->r = color->g = color->b = fade;
    scale = effect->Scale << 16;
    matrix = BattleSetBillboardMatrix(&effect->Pos, scale >> 16, -(scale >> 18));
    if (matrix->t[2] > 0) {
        drawPtr = D_801E91D0;
        SetDrawMode((DR_MODE*)drawPtr, 0, 1, 0x20, NULL);
        db = g_cDb;
#ifdef PLATFORM_PSYZ
        // the PS1 links 24-bit addresses by hand; a PSY-Z tag is a pointer
        addPrim(&db->unk70[matrix->t[2] >> 4], drawPtr);
#else
        *drawPtr = (*drawPtr & 0xFF000000) | (db->unk70[matrix->t[2] >> 4] & 0xFFFFFF);
        db->unk70[matrix->t[2] >> 4] = (db->unk70[matrix->t[2] >> 4] & 0xFF000000) | ((u32)drawPtr & 0xFFFFFF);
#endif
        drawPtr += sizeof(DR_MODE) / sizeof(*drawPtr);
    }
    D_801E91D0 = func_800D4D90((SpriteRenderDesc*)((u8*)color - 4), (u_long**)g_cDb->unk70, 12, drawPtr);
    if (effect->AnimationFrame >= 0x19) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

static void func_801B0640(void) {
    Lv5DeathData* effect;
    SpriteRenderDesc* desc;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D11CC[0] = effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, (s16)effect->Scale, -((s16)effect->Scale >> 2));
    desc = (SpriteRenderDesc*)((u8*)D_801D11CC - 8);
    D_801E91D0 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E91D0);
    if (effect->AnimationFrame >= 11) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B070C(void) {
    VECTOR direction;
    VECTOR normal;
    VECTOR axis;
    SVECTOR offset;
    Lv5DeathData* effect;
    Lv5DeathData* child;
    s32 radius;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 2 || effect->AnimationFrame == 6 || effect->AnimationFrame == 9) {
            if (D_801E91FC != 0) {
                direction.vx = g_BattleCameraPos.vx - effect->Pos.vx;
                direction.vy = 0;
                direction.vz = g_BattleCameraPos.vz - effect->Pos.vz;
                VectorNormal(&direction, &normal);
                func_801B0150(func_801B0074(&D_801D1178, &normal, &axis), &D_801E91DC, &axis);
                D_801E91FC = 0;
            }
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0640)];
            child->Pos = effect->Pos;
            radius = rand() % ((s16)effect->Scale >> 1) + ((s16)effect->Scale >> 1);
            offset.vx = (radius * D_801D1188[effect->SpawnIndex].vx) >> 12;
            offset.vy = (radius * D_801D1188[effect->SpawnIndex].vy) >> 12;
            offset.vz = 0;
            ApplyMatrixSV(&D_801E91DC, &offset, &offset);
            child->Pos.vx += offset.vx;
            child->Pos.vy += offset.vy;
            child->Pos.vz += offset.vz;
            radius = rand() % 0x800 + 0xA00;
            child->Scale = ((((s16)effect->Scale << 12) / 350) * radius) >> 12;
            effect->SpawnIndex++;
        }
        if (effect->AnimationFrame == 2) {
            ((void (*)(s32, s32, s32))BattleAkaoCommand)(0x20, BattlePositionToStereoPan(&effect->Pos), 0x1A5);
        }
        if (effect->AnimationFrame == 12) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B048C)];
            child->Pos = effect->Pos;
            child->Scale = ((s16)effect->Scale << 12) / 800;
            ((void (*)(s32, s32, s32))BattleAkaoCommand)(0x20, BattlePositionToStereoPan(&effect->Pos), 0x1A4);
        }
        if (effect->AnimationFrame == 35) {
            func_800D5774(D_801E91D8);
            ((void (*)(s32, s32, s32))BattleAkaoCommand)(0x20, BattlePositionToStereoPan(&effect->Pos), 0x1A8);
        }
        if (effect->AnimationFrame >= 40) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0AB0(void) {
    Lv5DeathData* effect;
    s32 scale;
    s32 offset;
    s32 i;
    Lv5DeathData* slots;
    s32 slotIndex;
    s32 target;

    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    slotIndex = BattleEffectRegister(func_801B070C);
    // Do-while wrapper around slot and target selection.
    do {
        slots = g_BattleEffectSlots;
        effect = &slots[slotIndex];
        target = D_801E91D8;
    } while (0);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    scale = g_BattleModels[D_801E91D8].collisionRadius + 0xE0;
    if (scale > 0x4F2) {
        scale = 0x4F2;
    }
    effect->Scale = scale;
    effect->u.TargetIndex = scale * 2;
    effect->SpawnIndex = 0;
    offset = (s32)((u16)effect->Pos.vy << 0x10) >> 0x11;
    offset = -offset;
    effect->HeightOffset = offset;
    effect->HeightOffsetStep = offset * 2;
    for (i = 0; i < 3; i++) {
        VectorNormal(&D_801D1188[i], &D_801D1188[i]);
    }
}
void func_801B0AB0(void);
extern u_long D_801B0CBC[];
void func_801B0BFC(s32 targetMask) {
    s32 count;
    s32 i;

    D_801E91D4 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0CBC, 0, 0, 0);
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801E91D8 = i;
            }
        }
    }
    BattleEffectRegister(func_801B0AB0);
    D_801E91FC = 1;
}
