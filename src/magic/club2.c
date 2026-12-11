//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"
#include "psxsdk/inline_c.h"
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
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[8];
    /* 0x14 */ u16 Scale;
    /* 0x16 */ u16 TargetIndex;
    /* 0x18 */ char pad18[4];
    /* 0x1C */ s16 HeightOffset;
    /* 0x1E */ s16 SpawnIndex;
} Club2Effect;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 AngleX;
    /* 0x16 */ s16 SpinX;
    /* 0x18 */ s16 AngleZ;
    /* 0x1A */ s16 SpinZ;
    /* 0x1C */ u16 Scale;
    /* 0x1E */ u16 ScaleStep;
} Club2Fragment;
extern s32* D_801D8768[];
extern s32 D_801D2BE0[];
extern s32 D_801D3CD8[];
extern s32 D_801D2FD0[];
extern s32 D_801D2E8C[];
extern void* D_801F080C;
extern Heart1Data g_BattleEffectSlots[];
void BattleSpawnFloatingIcon(s32 actor, s32 arg1);
extern s32 D_801F0818;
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
    /* 0x16 */ char pad16[6];
    /* 0x1C */ u16 BillboardScale;
    /* 0x1E */ char pad1E[2];
} Lv5DeathData;
extern char D_801D880C[];
extern char D_801E480C[];
extern s32* D_801D8780[];
extern Lv5DeathData* D_801F0810;
extern VECTOR D_801D87C8;
extern VECTOR D_801D87D8;
extern VECTOR D_801F0848;
extern VECTOR D_801F0858;
extern s32 D_801F081C;
extern u16 D_801D8808;
extern u_long D_801B2EC0[];
extern s32 D_801F0814;
extern SVECTOR D_801F0820;
extern SVECTOR g_BattleCameraPos;
extern MATRIX D_801F0828;
extern VECTOR D_801D87A8;
extern VECTOR D_801D87B8;
extern SpriteRenderDesc D_801D87E8[2];
extern CVECTOR D_800F5B70;
void func_801B0E9C(void);
void func_801B2BD8(void);
void func_801B048C(void);
void func_801B2DF4(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801F080C = g_dbIndex == 0 ? D_801D880C : D_801E480C;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801F0810 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B2DF4(targetMask, callbackArg); }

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
    turn.vy = D_801F0820.pad;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    func_801B0150(-angle, &tilt, &D_801D87D8);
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
    desc->model = D_801D2BE0;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801F080C = func_800D29D4(desc, g_cDb->unk70, 12, D_801F080C);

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

static void func_801B06E0(void) {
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
    desc->model = D_801D2BE0;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801F080C = func_800D29D4(desc, g_cDb->unk70, 12, D_801F080C);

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

static void func_801B08F8(void) {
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
    desc->model = D_801D2BE0;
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
    D_801F080C = func_800D29D4(desc, g_cDb->unk70, 12, D_801F080C);

    if (effect->AnimationFrame >= 20) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 10) {
            pan = BattlePositionToStereoPan(&effect->Pos);
            if (pan > 0x40) {
                BattleSpawnFloatingIcon(D_801F0818, 0x118);
            } else {
                BattleSpawnFloatingIcon(D_801F0818, 0x18);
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

static void func_801B0B30(void) {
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
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B048C)];
            child->Pos = D_801F0820;
            speed = g_BattleModels[D_801F081C].rootTrans.vy - D_801F0820.vy;
            if (speed < 0) {
                speed = -speed;
            }
            child->Velocity.vy = -300;
            child->Pos.pad = speed;
            child->Scale = 0x2000;
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&D_801F0820), 0x1D5);
        }
        if (effect->AnimationFrame == 24) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B06E0)];
            child->Pos.vy = -266;
            child->Velocity.vy = 33;
            child->Angle = 0;
            BattleAkaoCommand(AKAO_PLAY_SOUND, 0x40, 0x1D6);
        }
        if (effect->AnimationFrame == 72) {
            BattleGetPartPosition(D_801F0818, g_BattleModels[D_801F0818].boneIndices[0], &effect->Pos);
            delta.vx = effect->Pos.vx - g_BattleCameraPos.vx;
            delta.vy = 0;
            delta.vz = effect->Pos.vz - g_BattleCameraPos.vz;
            // libgte.h declares VectorNormal as void. The library returns the squared length.
            speed = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&delta, &delta)) / 12;
            angle = func_801B0074(&D_801D87C8, &delta, &axis);
            func_801B0150(angle, &matrix, &axis);
            ApplyMatrixLV(&matrix, &D_801D87C8, &delta);
            if (axis.vy < 0) {
                angle = -angle;
            }
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B08F8)];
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

void func_801B0E9C(void) {
    SVECTOR rot;
    MATRIX matrix;

    BattleGetPartPosition(D_801F081C, g_BattleModels[D_801F081C].boneIndices[10], &D_801F0820);
    D_801F0820.vy -= 224;
    D_801F0820.pad = g_BattleModels[D_801F081C].rootRot.vy;
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = D_801F0820.pad;
    RotMatrix(&rot, &matrix);
    ApplyMatrixLV(&matrix, &D_801D87C8, &D_801F0848);
    ApplyMatrixLV(&matrix, &D_801D87D8, &D_801F0858);
}

void func_801B0F9C(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    Club2Effect* effect;
    ModelRenderDesc* desc;
    u16 heightOffset;
    u16 spawnIndex;
    u16 scaleValue;
    u16 animFrame;

    rotation.vx = 0;
    effect = (Club2Effect*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vy = effect->Scale;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vz = effect->HeightOffset;
    scale.vy = effect->SpawnIndex;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801D2E8C;
    desc->flags = 0x28;
    desc->uvOffset = 0;
    desc->color = 0x80 - (s16)effect->AnimationFrame * 12;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801F080C = func_800D29D4(desc, g_cDb->unk70, 12, D_801F080C);
    if ((s16)effect->AnimationFrame >= 10) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        scaleValue = effect->Scale;
        animFrame = effect->AnimationFrame;
        animFrame++;
        heightOffset = (u16)effect->HeightOffset;
        effect->Scale = scaleValue + effect->TargetIndex;
        effect->TargetIndex -= (s16)effect->TargetIndex >> 3;
        effect->AnimationFrame = animFrame;
        spawnIndex = (u16)effect->SpawnIndex;
        effect->HeightOffset = heightOffset + ((s16)heightOffset >> 3);
        effect->SpawnIndex = spawnIndex - ((s16)spawnIndex >> 3);
    }
}

void func_801B1164(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    Club2Fragment* effect;
    Club2Effect* child;
    ModelRenderDesc* desc;
    s32* model;

    effect = (Club2Fragment*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = effect->AngleX;
    rotation.vy = 0;
    rotation.vz = effect->AngleZ;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = (s16)effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    desc = (ModelRenderDesc*)0x1F800000;
    model = D_801D8768[effect->Velocity.pad];
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    desc->model = model;
    D_801F080C = func_800D29D4(desc, g_cDb->unk70, 12, D_801F080C);
    if (effect->AnimationFrame >= effect->Pos.pad + 4 || effect->Pos.vy >= -120) {
        child = (Club2Effect*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0F9C)];
        child->Pos = effect->Pos;
        child->Pos.vy = 0;
        child->Scale = effect->AngleX;
        child->TargetIndex = rand() % 68 + 78;
        child->HeightOffset = (effect->Scale + 0x100) + (rand() % 0x200);
        child->SpawnIndex = effect->Scale * 2;
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Velocity.vx -= effect->Velocity.vx >> 6;
        effect->Velocity.vy -= effect->Velocity.vy >> 6;
        effect->Velocity.vz -= effect->Velocity.vz >> 6;
        effect->AngleX += effect->SpinX;
        effect->AngleZ += effect->SpinZ;
        effect->Scale += effect->ScaleStep;
        effect->ScaleStep += (s16)effect->ScaleStep >> 6;
        effect->AnimationFrame++;
    }
}

void func_801B1468(void) {
    SVECTOR rot;
    MATRIX matrix;
    MATRIX tilt;
    VECTOR scale;
    VECTOR delta;
    VECTOR axis;
    Heart1Data* effect;
    s32 angle;
    s32 speed;
    s32 yScale;
    s16 frame;
    s32 spriteAlpha;
    u8* colorR;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    MulMatrix2(&D_801F0828, &matrix);
    delta.vx = effect->Velocity.vx - effect->Pos.vx;
    delta.vy = effect->Velocity.vy - effect->Pos.vy;
    delta.vz = effect->Velocity.vz - effect->Pos.vz;
    speed = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&delta, &delta));
    angle = func_801B0074(&D_801D87A8, &delta, &axis);
    func_801B0150(angle, &tilt, &axis);
    MulMatrix2(&tilt, &matrix);
    yScale = (speed << 12) / 1920;
    scale.vz = 0x2000;
    scale.vx = 0x2000;
    scale.vy = yScale;
    if (yScale > 0x7FFF) {
        scale.vy = 0x7FFF;
    }
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    frame = effect->AnimationFrame;
    if (frame < 0xC) {
        D_801D87E8[0].frameIndex = frame;
    } else {
        s32 part = frame - 0xC;
        s32 rem = part;
        if (part < 0) {
            rem = frame - 9;
        }
        D_801D87E8[0].frameIndex = (part - ((rem >> 2) * 4)) + 0xC;
    }
    if (effect->AnimationFrame >= 0x24) {
        spriteAlpha = -0x80 - ((effect->AnimationFrame - 0x24) * 0xA);
    } else {
        spriteAlpha = 0x80;
    }
    colorR = &D_801D87E8[0].color.r;
    D_801D87E8[0].color.b = spriteAlpha;
    D_801D87E8[0].color.g = spriteAlpha;
    *colorR = spriteAlpha;
    D_801F080C = func_800D4D90(&D_801D87E8[0], (u32**)g_cDb->unk70, 0xC, D_801F080C);
    if (effect->AnimationFrame >= 0x30) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B16F8(void) {
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX tilt;
    VECTOR scale;
    VECTOR delta;
    VECTOR axis;
    Heart1Data* effect;
    s32 speed;
    s32 angle;
    s32 yScale;
    s16 frame;
    s32 part;
    s32 remainder;
    s32 color;
    u8* colorR;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    MulMatrix2(&D_801F0828, &matrix);
    delta.vx = effect->Velocity.vx - effect->Pos.vx;
    delta.vy = effect->Velocity.vy - effect->Pos.vy;
    delta.vz = effect->Velocity.vz - effect->Pos.vz;
    speed = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&delta, &delta));
    angle = func_801B0074(&D_801D87A8, &delta, &axis);
    func_801B0150(angle, &tilt, &axis);
    MulMatrix2(&tilt, &matrix);
    yScale = (speed << 12) / 1920;
    scale.vz = 0x2000;
    scale.vx = 0x2000;
    scale.vy = yScale;
    if (yScale > 0x7FFF) {
        scale.vy = 0x7FFF;
    }
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    frame = effect->AnimationFrame;
    if (frame < 4) {
        D_801D87E8[1].frameIndex = frame;
    } else {
        part = frame - 4;
        remainder = part;
        if (part < 0) {
            remainder = frame - 1;
        }
        D_801D87E8[1].frameIndex = (part - ((remainder >> 2) * 4)) + 4;
    }
    if (effect->AnimationFrame >= 0x24) {
        color = -0x80 - ((effect->AnimationFrame - 0x24) * 0xA);
    } else {
        color = 0x80;
    }
    colorR = &D_801D87E8[1].color.r;
    D_801D87E8[1].color.b = color;
    D_801D87E8[1].color.g = color;
    *colorR = color;
    D_801F080C = func_800D4D90((SpriteRenderDesc*)(colorR - 4), (u32**)g_cDb->unk70, 0xC, D_801F080C);
    if (effect->AnimationFrame >= 0x30) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1988(void) {
    Lv5DeathData* effect;
    u16* frameIndex;
    s32 scaleWord;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameIndex = &D_801D8808;
    *frameIndex = effect->AnimationFrame;
    scaleWord = effect->BillboardScale << 0x10;
    BattleSetBillboardMatrix(&effect->Pos, scaleWord >> 0x10, -(scaleWord >> 0x14));
    D_801F080C = func_800D4D90((SpriteRenderDesc*)((u8*)frameIndex - 8), g_cDb->unk70, 12, D_801F080C);
    if (effect->AnimationFrame >= 3) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B1A54(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    Heart1Data* effect;
    ModelRenderDesc* desc;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = effect->Angle;
    rotation.vy = effect->Scale;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = *(s16*)&effect->pad1A[2];
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801D3CD8;
    desc->flags = 0xA8;
    desc->uvOffset = 0;
    desc->tpage = 0;
    desc->clut = 0;
    frame = effect->AnimationFrame;
    if (frame < 8) {
        desc->color = 0x1000 - (frame << 9);
    } else if (frame >= 0x2E) {
        desc->color = (frame - 0x2E) << 9;
    } else {
        desc->color = 0;
    }
    SetFarColor(0, 0, 0);
    D_801F080C = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801F080C);
    if (effect->AnimationFrame >= 0x36) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Angle += effect->unk16;
        effect->Scale += *(u16*)effect->pad1A;
        effect->AnimationFrame++;
    }
}

void func_801B1C2C(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    Heart1Data* effect;
    ModelRenderDesc* desc;
    s32* model;
    s16 index;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = effect->Angle;
    rot.vy = 0;
    rot.vz = effect->Scale;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = *(s16*)&effect->pad1A[2];
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    index = effect->AnimationFrame % 10;
    desc = (ModelRenderDesc*)0x1F800000;
    model = D_801D8780[index];
    desc->flags = 0x28;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    desc->clut = 0;
    desc->model = model;
    if (effect->AnimationFrame < 8) {
        desc->color = effect->AnimationFrame * 24;
    } else if (effect->AnimationFrame >= 0x2E) {
        desc->color = 0xC0 - (effect->AnimationFrame - 0x2E) * 24;
    } else {
        desc->color = 0xC0;
    }
    D_801F080C = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801F080C);
    if (effect->AnimationFrame >= 0x36) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Angle += effect->unk16;
        effect->Scale += *(u16*)effect->pad1A;
        effect->AnimationFrame++;
    }
}

void func_801B1E38(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    Heart1Data* effect;
    ModelRenderDesc* desc;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = effect->Angle;
    rot.vy = 0;
    rot.vz = effect->Scale;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = *(s16*)&effect->pad1A[2];
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801D2FD0;
    desc->flags = 0x28;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    frame = effect->AnimationFrame % 6;
    desc->color = frame < 3 ? frame * 42 : 0x80 - (frame - 3) * 42;
    D_801F080C = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801F080C);
    if (effect->AnimationFrame >= 0x36) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Angle += effect->unk16;
        effect->Scale += *(u16*)effect->pad1A;
        effect->AnimationFrame++;
    }
}

void func_801B2040(void) {
    VECTOR direction;
    VECTOR axis;
    Club2Fragment* effect;
    Club2Fragment* child;
    s32 count; // Camera angle, spawn count, then fragment lifetime.
    s32 spreadOffset;
    s32 spreadRange;
    s32 fragmentRadius;
    s32 scaleFactor;
    s32 scale;
    u16 frame;

    effect = (Club2Fragment*)&g_BattleEffectSlots[g_BattleEffectCursor];
    direction.vx = g_BattleCameraPos.vx - ((D_801F0820.vx + effect->Pos.vx) >> 1);
    direction.vy = 0;
    direction.vz = g_BattleCameraPos.vz - ((D_801F0820.vz + effect->Pos.vz) >> 1);
    VectorNormal(&direction, &direction);
    count = func_801B0074(&D_801D87B8, &direction, &axis);
    func_801B0150(count, &D_801F0828, &axis);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            child = (Club2Fragment*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1E38)];
            child->Pos = D_801F0820;
            child->AngleX = 0;
            child->SpinX = rand() % 72 + 64;
            child->AngleZ = 0;
            child->SpinZ = rand() % 58 + 44;
            child->Scale = 0x5B6;
        }
        if (effect->AnimationFrame == 0) {
            child = (Club2Fragment*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1C2C)];
            child->Pos = D_801F0820;
            child->AngleX = 224;
            child->SpinX = -(rand() % 30 + 24);
            child->AngleZ = -100;
            child->SpinZ = rand() % 20 + 12;
            child->Scale = 0x560;
        }
        if (effect->AnimationFrame == 0) {
            child = (Club2Fragment*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1A54)];
            child->Pos = D_801F0820;
            child->AngleX = 18;
            child->SpinX = -(rand() % 40 + 36);
            child->AngleZ = 36;
            child->SpinZ = rand() % 32 + 22;
            child->Scale = 0x53B;
        }
        if (effect->AnimationFrame == 6) {
            spreadOffset = (s16)effect->Scale;
            spreadRange = spreadOffset * 2;
            for (count = 0; count < 5; count++) {
                child = (Club2Fragment*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1468)];
                child->Pos = D_801F0820;
                child->Velocity = effect->Pos;
                child->Velocity.vx += rand() % spreadRange - spreadOffset;
                child->Velocity.vy = 0;
                child->Velocity.vz += rand() % spreadRange - spreadOffset;
            }
            for (count = 0; count < 5; count++) {
                child = (Club2Fragment*)&g_BattleEffectSlots[BattleEffectRegister(func_801B16F8)];
                child->Pos = D_801F0820;
                child->Velocity = effect->Pos;
                child->Velocity.vx += rand() % spreadRange - spreadOffset;
                child->Velocity.vy = 0;
                child->Velocity.vz += rand() % spreadRange - spreadOffset;
            }
        }
        if ((u16)effect->AnimationFrame >= 10 && (u16)effect->AnimationFrame < 50) {
            spreadRange = (s16)effect->Scale;
            spreadOffset = spreadRange >> 1;
            scaleFactor = 3200;
            for (count = 0; count < 1; count++) {
                child = (Club2Fragment*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1988)];
                child->Pos = effect->Pos;
                child->Pos.vx += rand() % spreadRange - spreadOffset;
                child->Pos.vy += rand() % spreadRange - spreadOffset;
                child->Pos.vz += rand() % spreadRange - spreadOffset;
                child->Scale = (scaleFactor * (rand() % 3584 + 2560)) >> 12;
            }
        }
        frame = effect->AnimationFrame;
        if (frame >= 14 && frame < 40 && (frame & 1)) {
            count = rand() % 4 + 12;
            fragmentRadius = (s16)((s16)effect->Scale / 3);
            spreadOffset = fragmentRadius * 2;
            spreadRange = fragmentRadius * 4;
            child = (Club2Fragment*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1164)];
            child->Pos = D_801F0820;
            child->Pos.pad = count;
            child->Velocity = effect->Pos;
            child->Velocity.vx += rand() % spreadRange - spreadOffset;
            child->Velocity.vy = 0;
            child->Velocity.vz += rand() % spreadRange - spreadOffset;
            child->Velocity.vx = (child->Velocity.vx - child->Pos.vx) / count;
            child->Velocity.vy = (child->Velocity.vy - child->Pos.vy) / count;
            child->Velocity.vz = (child->Velocity.vz - child->Pos.vz) / count;
            child->Velocity.pad = rand() % 6;
            child->AngleZ = 0;
            child->AngleX = 0;
            child->SpinX = rand() % 96 + 48;
            child->SpinZ = (s16)child->SpinX >> 1;
            scaleFactor = rand() % 3584 + 2560;
            scale = (scaleFactor * 1764) >> 13;
            child->Scale = scale;
            child->ScaleStep = scale / count;
        }
        if (effect->AnimationFrame == 55) {
            func_800D5774(D_801F0818);
        }
        if (effect->AnimationFrame >= 60) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

extern u8 D_8015190F[];
extern u8 D_801518F6[];
extern u8 D_80151919[];

void func_801B2AA8(s32 actor, s32 targetMask) {
    Lv5DeathData* effect;
    SVECTOR* pos;
    s32 unused[2];
    s32 height;
    s32 offset;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B2040)];
    pos = &effect->Pos;
    offset = actor * 2972;
    BattleGetPartPosition(actor, D_8015190F[offset], pos);
    height = *(s16*)&D_801518F6[offset] + 0x2A0;
    if (height >= 0x76D) {
        height = 0x76C;
    }
    effect->BillboardScale = height;
    BattleGetPartPosition(targetMask, D_80151919[targetMask * 2972], &D_801F0820);
    D_801F0820.vy = (u16)D_801F0820.vy - 0x1F8;
    BattleAkaoCommand(0x20, BattlePositionToStereoPan(pos), 0x1D9);
}

void func_801B2BD8(void) {
    Heart1Data* effect;
    s32 intensity;
    u16* animationFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 != 0) {
        return;
    }
    if (effect->AnimationFrame == 0x5A) {
        func_801B2AA8(D_801F0818, D_801F081C);
    }
    if (effect->AnimationFrame < 0x4E) {
        intensity = 0;
    } else if (effect->AnimationFrame < 0x5A) {
        D_800F5B70.b = 0;
        D_800F5B70.g = 0;
        D_800F5B70.r = 0;
        intensity = 341 * (effect->AnimationFrame - 0x4E);
    } else {
        if (effect->AnimationFrame >= 0x8E) {
            intensity = 0x1000 - ((effect->AnimationFrame - 0x8E) << 9);
        } else {
            intensity = 0x1000;
        }
    }
    if (effect->AnimationFrame >= 0x96) {
        intensity = 0;
        effect->StartFrame = -1;
    }
    animationFrame = (u16*)&effect->AnimationFrame;
    D_800F5B74 = intensity;
    (*animationFrame)++;
}
static void func_801B2CF8(void) {
    SVECTOR pos;
    Heart1Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleGetPartPosition(D_801F0818, g_BattleModels[D_801F0818].boneIndices[0], &pos);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B30)];
    effect->Pos = pos;
    func_801B0E9C();
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B2BD8)];
    effect->Pos = pos;
}

void func_801B2DF4(s32 targetMask, s32 callbackArg) {
    s32 i;
    s32 count;

    D_801F0810 = (Lv5DeathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B2EC0, 0, 0, 0);
    D_801F0814 = targetMask;
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801F0818 = i;
            }
        }
    }
    D_801F081C = callbackArg;
    BattleEffectRegister(func_801B2CF8);
}
