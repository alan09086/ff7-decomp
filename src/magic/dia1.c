//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    s16 RotationX;
    s16 RotationStepX;
    s16 RotationZ;
    s16 RotationStepZ;
    s16 Scale;
    s16 pad1E;
} Dia1ParticleData;

extern s32 D_801C6D18;
extern SpriteRenderDesc D_801C6F7C;
extern SpriteRenderDesc D_801C6F88;
extern SVECTOR D_801DEFAC[];
extern s32 D_801DEFA8;

extern VECTOR D_801C6F6C;
extern VECTOR D_801DF5F4;
extern VECTOR D_801DF604;

void func_801B0E9C(void);

extern VECTOR D_801C6F5C;
extern SVECTOR D_801DF5EC;
extern SVECTOR g_BattleCameraPos;
static void func_801B048C(void);

void func_801B1BCC(s32 target, s32 arg1);

void BattleSpawnFloatingIcon(s32 actor, s32 arg1);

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
extern s32 D_801C6BA4[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR unk4;
    /* 0x0C */ char padC[0x10];
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ char pad1E[2];
} DiseData;
extern u_long D_801B1F24[];
extern s32 D_801DEF9C;
extern s32 D_801DEFA0;
extern s32 D_801DEFA4;
static void func_801B1D5C(void);
extern DiseData g_BattleEffectSlots[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ char pad10[0x10];
} Lv5DeathData; // size:0x20

extern void* D_801DEF94;
extern char D_801C6F94[];
extern char D_801D2F94[];
extern Lv5DeathData* D_801DEF98;

void func_801B1E58(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801DEF94 = g_dbIndex == 0 ? D_801C6F94 : D_801D2F94;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801DEF98 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B1E58(targetMask, callbackArg); }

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

static void func_801B048C(void) {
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
    turn.vy = D_801DF5EC.pad;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    func_801B0150(-angle, &tilt, &D_801C6F6C);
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
    desc->model = D_801C6BA4;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801DEF94 = func_800D29D4(desc, g_cDb->unk70, 12, D_801DEF94);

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
    desc->model = D_801C6BA4;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801DEF94 = func_800D29D4(desc, g_cDb->unk70, 12, D_801DEF94);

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
    desc->model = D_801C6BA4;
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
    D_801DEF94 = func_800D29D4(desc, g_cDb->unk70, 12, D_801DEF94);

    if (effect->AnimationFrame >= 20) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 10) {
            pan = BattlePositionToStereoPan(&effect->Pos);
            if (pan > 0x40) {
                BattleSpawnFloatingIcon(D_801DEFA0, 0x118);
            } else {
                BattleSpawnFloatingIcon(D_801DEFA0, 0x18);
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
            child->Pos = D_801DF5EC;
            speed = g_BattleModels[D_801DEFA4].rootTrans.vy - D_801DF5EC.vy;
            if (speed < 0) {
                speed = -speed;
            }
            child->Velocity.vy = -300;
            child->Pos.pad = speed;
            child->Scale = 0x2000;
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&D_801DF5EC), 0x1D5);
        }
        if (effect->AnimationFrame == 24) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B06E0)];
            child->Pos.vy = -266;
            child->Velocity.vy = 33;
            child->Angle = 0;
            BattleAkaoCommand(AKAO_PLAY_SOUND, 0x40, 0x1D6);
        }
        if (effect->AnimationFrame == 72) {
            BattleGetPartPosition(D_801DEFA0, g_BattleModels[D_801DEFA0].boneIndices[0], &effect->Pos);
            delta.vx = effect->Pos.vx - g_BattleCameraPos.vx;
            delta.vy = 0;
            delta.vz = effect->Pos.vz - g_BattleCameraPos.vz;
            // libgte.h declares VectorNormal as void. The library returns the squared length.
            speed = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&delta, &delta)) / 12;
            angle = func_801B0074(&D_801C6F5C, &delta, &axis);
            func_801B0150(angle, &matrix, &axis);
            ApplyMatrixLV(&matrix, &D_801C6F5C, &delta);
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

    BattleGetPartPosition(D_801DEFA4, g_BattleModels[D_801DEFA4].boneIndices[10], &D_801DF5EC);
    D_801DF5EC.vy -= 224;
    D_801DF5EC.pad = g_BattleModels[D_801DEFA4].rootRot.vy;
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = D_801DF5EC.pad;
    RotMatrix(&rot, &matrix);
    ApplyMatrixLV(&matrix, &D_801C6F5C, &D_801DF5F4);
    ApplyMatrixLV(&matrix, &D_801C6F6C, &D_801DF604);
}

void func_801B0F9C(void) {
    DiseData* effect;
    SVECTOR* pos;
    s32 offset;
    s32 i;
    u16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801C6F7C.frameIndex = effect->AnimationFrame;
    offset = effect->unk1C * sizeof(SVECTOR);
    for (i = 0; i < 4; i++) {
        pos = (SVECTOR*)((u8*)D_801DEFAC + offset);
        scale = *(u16*)((u8*)&D_801DEFAC[0].pad + offset);
        offset += sizeof(SVECTOR);
        BattleSetBillboardMatrix(pos, (s16)scale, -((s16)scale >> 3));
        D_801DEF94 = func_800D4D90(&D_801C6F7C, g_cDb->unk70, 12, D_801DEF94);
        if (offset >= 1600) {
            offset = 0;
        }
    }
    if (effect->AnimationFrame >= 2) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B10B8(void) {
    DiseData* effect;
    SVECTOR* pos;
    s32 offset;
    s32 i;
    u16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801C6F88.frameIndex = effect->AnimationFrame;
    offset = effect->unk1C * sizeof(SVECTOR);
    for (i = 0; i < 2; i++) {
        pos = (SVECTOR*)((u8*)D_801DEFAC + offset);
        scale = *(u16*)((u8*)&D_801DEFAC[0].pad + offset);
        offset += sizeof(SVECTOR);
        BattleSetBillboardMatrix(pos, (s16)scale, -((s16)scale >> 3));
        D_801DEF94 = func_800D4D90(&D_801C6F88, g_cDb->unk70, 12, D_801DEF94);
        if (offset >= 1600) {
            offset = 0;
        }
    }
    if (effect->AnimationFrame >= 7) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B11D4(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    Dia1ParticleData* effect;
    ModelRenderDesc* desc;
    u16 velocityX;
    u16 velocityZ;
    u16 nextFrame;
    s32 random;

    effect = (Dia1ParticleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = effect->RotationX;
    rotation.vy = 0;
    rotation.vz = effect->RotationZ;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801C6D18;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= 24) {
        desc->flags = 8;
        desc->color = 0x80 - (effect->AnimationFrame - 24) * 21;
    }
    D_801DEF94 = func_800D29D4(desc, g_cDb->unk70, 12, D_801DEF94);
    if (effect->AnimationFrame >= 30) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += (u16)effect->Velocity.vx;
        effect->Pos.vz += (u16)effect->Velocity.vz;
        if (effect->Pos.vy < 0) {
            effect->Pos.vy += (u16)effect->Velocity.vy;
            effect->Velocity.vy += (u16)effect->Velocity.pad;
            effect->Velocity.pad -= effect->Velocity.pad >> 4;
        } else {
            velocityX = effect->Velocity.vx;
            velocityZ = effect->Velocity.vz;
            effect->Velocity.vx = (s16)((s16)velocityX / 3) * 2;
            effect->Velocity.vz = (s16)((s16)velocityZ / 3) * 2;
            effect->Velocity.vy = -((effect->Velocity.vy >> 2) + rand() % 45);
            random = rand();
            effect->Pos.vy += (u16)effect->Velocity.vy;
            effect->Velocity.pad = (effect->Velocity.pad >> 3) + random % 25;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->RotationX += (u16)effect->RotationStepX;
        effect->RotationZ += (u16)effect->RotationStepZ;
        effect->AnimationFrame = nextFrame;
    }
}

void func_801B1500(void) {
    VECTOR direction;
    DiseData* effect;
    Dia1ParticleData* particle;
    DiseData* trail;
    s32 i;
    s32 value;
    s32 radius;
    s32 diameter;
    s32 height;
    s32 scale;
    s32 rotation;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if ((u32)((u16)effect->AnimationFrame - 4) < 7) {
            for (i = 0; i < 6; i++) {
                particle = (Dia1ParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B11D4)];
                particle->Pos = effect->unk4;
                direction.vx = rand() % 4096 - 2048;
                direction.vy = 0;
                direction.vz = rand() % 4096 - 2048;
                VectorNormal(&direction, &direction);
                radius = rand() % 80 + 60;
                particle->Velocity.vx = (radius * direction.vx) >> 12;
                particle->Velocity.vy = -(rand() % 60 + 165);
                particle->Velocity.vz = (radius * direction.vz) >> 12;
                particle->Velocity.pad = rand() % 22 + 26;
                value = rand() % 6 - 3;
                if (value == 0) {
                    value = 3;
                }
                rotation = (rand() % 72 + 84) * value;
                particle->RotationStepX = rotation;
                particle->RotationX = rotation * 2;
                rotation = (rand() % 67 + 46) * value;
                particle->Scale = 0x492;
                particle->RotationStepZ = rotation;
                particle->RotationZ = rotation;
            }
        }
        if ((u32)((u16)effect->AnimationFrame - 1) < 13) {
            value = D_801DEFA8;
            trail = &g_BattleEffectSlots[BattleEffectRegister(func_801B10B8)];
            radius = 0x100;
            diameter = radius * 2;
            scale = 0x1400;
            trail->unk1C = value;
            for (i = 0; i < 2; i++) {
                D_801DEFAC[value].vx = (u16)effect->unk4.vx + (rand() % diameter - radius);
                D_801DEFAC[value].vy = (u16)effect->unk4.vy + (rand() % diameter - radius);
                D_801DEFAC[value].vz = (u16)effect->unk4.vz + (rand() % diameter - radius);
                D_801DEFAC[value].pad = (scale * (rand() % 4096 + 0xA00)) >> 12;
                value++;
                if (value >= 200) {
                    value = 0;
                }
            }
            D_801DEFA8 = value;
        }
        if ((u32)((u16)effect->AnimationFrame - 8) < 12) {
            value = D_801DEFA8;
            scale = 0x1400;
            g_BattleEffectSlots[BattleEffectRegister(func_801B0F9C)].unk1C = value;
            radius = effect->unk1C;
            diameter = radius * 2;
            height = -effect->unk4.vy;
            for (i = 0; i < 4; i++) {
                D_801DEFAC[value].vx = (u16)effect->unk4.vx + (rand() % diameter - radius);
                D_801DEFAC[value].vy = (u16)effect->unk4.vy + rand() % height;
                D_801DEFAC[value].vz = (u16)effect->unk4.vz + (rand() % diameter - radius);
                D_801DEFAC[value].pad = (scale * (rand() % 3584 + 0x800)) >> 12;
                value++;
                if (value >= 200) {
                    value = 0;
                }
            }
            D_801DEFA8 = value;
        }
        if (effect->AnimationFrame == 35) {
            func_800D5774(D_801DEFA0);
        }
        if (effect->AnimationFrame >= 40) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B1500(void);

void func_801B1BCC(s32 target, s32 arg1) {
    SVECTOR pos;
    DiseData* effect;
    s32 radius;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1500)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->unk4);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[10], &pos);
    effect->unk4.vy = pos.vy - 0x200;
    radius = g_BattleModels[target].collisionRadius + 0x300;
    if (radius >= 0x76D) {
        radius = 0x76C;
    }
    effect->unk1C = radius;
    D_801DEFA8 = 0;
    BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->unk4), 0x1DB);
}

static void func_801B1CD8(void) {
    Heart1Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 90) {
            func_801B1BCC(D_801DEFA0, D_801DEFA4);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B1D5C(void) {
    SVECTOR pos;
    Heart1Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleGetPartPosition(D_801DEFA0, g_BattleModels[D_801DEFA0].boneIndices[0], &pos);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B30)];
    effect->Pos = pos;
    func_801B0E9C();
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1CD8)];
    effect->Pos = pos;
}

void func_801B1E58(s32 targetMask, s32 callbackArg) {
    s32 i;
    s32 count;

    D_801DEF98 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B1F24, 0, 0, 0);
    D_801DEF9C = targetMask;
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801DEFA0 = i;
            }
        }
    }
    D_801DEFA4 = callbackArg;
    BattleEffectRegister(func_801B1D5C);
}
