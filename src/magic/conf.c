//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    s16 Angle;
    s16 Rotation;
    s16 Scale;
    s16 pad1A;
    s16 Acceleration;
    s16 pad1E;
} ConfParticleData;

extern CVECTOR D_801C747C;
extern VECTOR D_801B001C;
void func_801B1AA8(void);

extern s8 D_801C7464;
extern s8 D_801C7465;
extern s8 D_801C7466;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ u16 unk1C;
    /* 0x1E */ s16 unk1E;
} Lv5DeathData; // size:0x20

typedef struct {
    /* 0x00 */ u8 bytes[8];
} Lv5Block;

typedef struct {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ Lv5Block pos;
    /* 0x0C */ char pad0C[4];
    /* 0x10 */ u16 scale;
} Lv5QueueEvent;

extern EffectModel D_801BBB4C;
void func_801B2618(s32 targetMask, s32 callbackArg, s32 mode);

extern void* D_801DF484;
extern char D_801C7484[];
extern char D_801D3484[];
extern Lv5DeathData* D_801DF488;
extern Lv5DeathData g_BattleEffectSlots[];
extern s32 D_801DF48C;
extern s32 D_801DF494;
extern s32 D_801DF490;
extern SVECTOR D_801DF498;
extern s32 D_801DF4A8;
extern VECTOR D_801DF4AC;
extern VECTOR D_801C7434;
extern VECTOR D_801C7444;
void func_801B0F00(void);

extern u16 D_800D3544;
extern u16 D_80153D18;
extern u16 D_80153D1C;
extern SVECTOR D_80153D20;
extern s16 D_801DF4A0;
extern s16 D_801DF4A4;
extern u16 D_801C745C;

static void func_801B002C(void) {
    D_801DF484 = g_dbIndex == 0 ? D_801C7484 : D_801D3484;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801DF488 = -1;
    }
}

static s32 func_801B0080(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B015C(s32 angle, MATRIX* matrix, VECTOR* axis) {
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

static void func_801B02D8(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static s16 func_801B03B4(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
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

static EffectModel* func_801B0498(s32 targetMask, s32 callbackArg) {
    func_801B2618(targetMask, callbackArg, 0);
    return &D_801BBB4C;
}

static EffectModel* func_801B04C0(s32 targetMask, s32 callbackArg) {
    func_801B2618(targetMask, callbackArg, 1);
    return &D_801BBB4C;
}

void func_801B04E8(void) {
    Lv5DeathData* slot;
    u16* frameIndex;
    u16 unk18;
    s32 unk18Shifted;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameIndex = &D_801C745C;
    *frameIndex = (u16)slot->AnimationFrame;
    unk18 = slot->unk18;
    unk18Shifted = unk18 << 0x10;
    BattleSetBillboardMatrix(&slot->Pos, unk18Shifted >> 0x10, -(unk18Shifted >> 0x13));
    D_801DF484 = func_800D4D90((SpriteRenderDesc*)((u8*)frameIndex - 8), (u_long**)g_cDb->unk70, 0xC, D_801DF484);
    if (slot->AnimationFrame >= 0xB) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        SVECTOR* pos = &slot->Pos;
        u16 frame = slot->AnimationFrame + 1;

        pos->vx = (u16)pos->vx + slot->Scale;
        pos->vz = (u16)pos->vz + (u16)slot->unk10;
        slot->AnimationFrame = frame;
    }
}

void func_801B05D0(void) {
    Lv5DeathData* effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    Lv5DeathData* spawn;
    VECTOR dir;
    s32 unk12;
    s32 speed;
    s32 i;

    if (effect->AnimationFrame <= 0) {
        effect->AnimationFrame = effect->AnimationFrame + 1;
    } else {
        unk12 = effect->unk12;
        for (i = 0; i < 0x16; i++) {
            if (g_BattleEffectCount >= 0x60) {
                break;
            }
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B04E8)];
            *(Lv5Block*)&spawn->Pos = *(Lv5Block*)&effect->Pos;
            spawn->Pos.vy -= 0x3C;

            dir.vx = rand() % 0x1000 - 0x800;
            dir.vy = 0;
            dir.vz = rand() % 0x1000 - 0x800;
            VectorNormal(&dir, &dir);

            speed = effect->unk10 + rand() % 448;
            spawn->Scale = (speed * dir.vx >> 12) / 12;
            spawn->u.TargetIndex = 0;
            spawn->unk10 = (speed * dir.vz >> 12) / 12;
            speed = rand() % 0x800 + 0xA00;
            spawn->unk18 = (unk12 * speed) >> 0xC;
        }
        effect->StartFrame = -1;
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0800(void) {
    Lv5DeathData* effect;
    s16 frame;
    s32 brightness;
    s8* shade;
    s32 unk18Shifted;
    s32 randomValue;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    unk18Shifted = effect->unk18 << 0x10;
    BattleSetBillboardMatrix(&effect->Pos, unk18Shifted >> 0x10, -(unk18Shifted >> 0x13));

    frame = effect->AnimationFrame;
    if (frame < 6) {
        brightness = frame * 0x11;
    } else if (frame < 0xC) {
        brightness = 0x68;
    } else {
        brightness = 0x68 - ((frame - 0xC) * 0xD);
    }
    if ((s16)(effect->AnimationFrame % 4) == effect->unk1A) {
        brightness *= 2;
    }
    shade = &D_801C7464;
    D_801C7466 = brightness;
    D_801C7465 = brightness;
    *shade = brightness;
    D_801DF484 = func_800D4D90((SpriteRenderDesc*)((u8*)shade - 4), (u_long**)g_cDb->unk70, 0xC, D_801DF484);
    if (effect->AnimationFrame >= 0x14) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Scale;
        effect->Pos.vy += effect->u.TargetIndex;
        effect->Pos.vz += effect->unk10;
        effect->u.TargetIndex += effect->unk1C;
        effect->unk1C -= (s16)effect->unk1C >> 4;
        effect->unk14 += effect->unk16;
        if (effect->Pos.vy >= 0) {
            randomValue = rand();
            effect->u.TargetIndex = -((randomValue % 300) + 0x28);
            effect->unk1C += rand() % 50;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0A40(void) {
    Lv5DeathData* effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    Lv5DeathData* spawn;
    VECTOR dir;
    s32 unk12;
    s32 speed;
    s32 i;

    if (effect->AnimationFrame <= 0) {
        effect->AnimationFrame = effect->AnimationFrame + 1;
    } else {
        unk12 = effect->unk12;
        for (i = 0; i < 0x18; i++) {
            if (g_BattleEffectCount >= 0x60) {
                break;
            }
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0800)];
            *(Lv5Block*)&spawn->Pos = *(Lv5Block*)&effect->Pos;

            dir.vx = rand() % 0x1000 - 0x800;
            dir.vy = 0;
            dir.vz = rand() % 0x1000 - 0x800;
            VectorNormal(&dir, &dir);

            speed = effect->unk10 + rand() % 672 + 224;
            spawn->Scale = (speed * dir.vx >> 12) / 10;
            spawn->u.TargetIndex = -(rand() % 380 + 60);
            spawn->unk10 = (speed * dir.vz >> 12) / 10;
            speed = rand() % 3072 + 0xA00;
            spawn->unk18 = (unk12 * speed) >> 0xC;
            spawn->unk1A = rand() % 4;
            spawn->unk1C = rand() % 72 + 28;
        }
        effect->StartFrame = -1;
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0D24(void) {
    Lv5DeathData* effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    Lv5QueueEvent* event;
    s32 slot;

    if (effect->AnimationFrame == 1) {
        event = (Lv5QueueEvent*)BattleEventQueuePush(1);
        event->pos = *(Lv5Block*)&effect->Pos;
        event->scale = effect->Scale;
        BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x19F);
    } else if (effect->AnimationFrame == 0x2A) {
        BattleEventQueuePush(2);
    }
    if ((u16)effect->AnimationFrame - 1U < 0x10U) {
        u16* total = (u16*)&D_80153D20.vy;
        *total += effect->unk16;
    }
    if ((u16)effect->AnimationFrame - 0x2AU < 0x10U) {
        u16* total = (u16*)&D_80153D20.vy;
        *total -= effect->unk16;
    }
    if (effect->AnimationFrame == 0x36) {
        for (slot = 0; slot < 0xA; slot++) {
            if ((1 << slot) & D_801DF48C) {
                func_800D5774(slot);
            }
        }
    }
    if (effect->AnimationFrame >= 0x3C) {
        effect->StartFrame = -1;
    }
    effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
}

static s32 func_801B0EB4(s32 position, s32 velocity, s32 acceleration, s32 target) {
    s32 frame;

    position += velocity;
    velocity += acceleration;
    for (frame = 0; frame < 99; frame++) {
        position += velocity;
        velocity += acceleration;
        acceleration -= acceleration >> 4;
        if (position >= target && velocity > 0) {
            break;
        }
    }
    return frame;
}

void func_801B0F00(void) {
    VECTOR direction;
    char unused[0x28]; // The original reserves this local space.
    Lv5DeathData* effect;
    Lv5DeathData* child;
    Lv5QueueEvent* event;
    s32 horizontalSpeed;
    s32 flightFrames;
    s32 magnitude;
    s16 turn;
    s32 randomTurn;
    s32 pitch;
    s16* heading;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    switch ((s16)effect->unk1C) {
    case 0:
        event = (Lv5QueueEvent*)BattleEventQueuePush(1);
        event->pos = *(Lv5Block*)&effect->Pos;
        event->scale = effect->unk14;
        effect->unk1C = 1;
        ((void (*)(s32, s32, s32))BattleAkaoCommand)(0x20, BattlePositionToStereoPan(&effect->Pos), 0x1A1);
        break;
    case 1:
        effect->Pos.vy += effect->unk1A;
        if (effect->AnimationFrame >= 17) {
            effect->Scale = (D_801DF4A8 * D_801DF4AC.vx) >> 12;
            effect->u.TargetIndex = -300;
            effect->unk10 = (D_801DF4A8 * D_801DF4AC.vz) >> 12;
            effect->unk12 = 68;
            horizontalSpeed = D_801DF4A8 + 20;
            D_801DF4A8 = horizontalSpeed;
            effect->unk1C = 2;
            ((void (*)(s32, s32, s32))BattleAkaoCommand)(0x20, BattlePositionToStereoPan(&effect->Pos), 0x19F);
        }
        break;
    case 2:
        if (effect->Pos.vy < 0) {
            effect->Pos.vx += effect->Scale;
            effect->Pos.vy += effect->u.TargetIndex;
            effect->Pos.vz += effect->unk10;
            effect->u.TargetIndex += effect->unk12;
            effect->unk12 -= effect->unk12 >> 4;
            if (effect->Pos.vy > 0) {
                effect->Pos.vy = 0;
            }
        } else {
            if (D_801DF490 == D_801DF494) {
                BattleGetPartPosition(D_801DF490, g_BattleModels[D_801DF490].boneIndices[10], &D_801DF498);
            }
            flightFrames = func_801B0EB4(0, -380, 96, 0) * (D_801DF4A8 << 1);
            flightFrames *= flightFrames;
            direction.vx = D_801DF498.vx - effect->Pos.vx;
            direction.vy = 0;
            direction.vz = D_801DF498.vz - effect->Pos.vz;
            magnitude = ((long (*)(VECTOR*, VECTOR*))VectorNormal)(&direction, &direction);
            D_801DF4AC = direction;
            if (flightFrames < magnitude) {
                effect->Scale = (D_801DF4A8 * direction.vx) >> 12;
                effect->u.TargetIndex = -380;
                effect->unk10 = (D_801DF4A8 * direction.vz) >> 12;
                effect->unk12 = 96;
                D_801DF4A8 += 20;
                effect->Pos.vy += effect->u.TargetIndex;
                effect->u.TargetIndex += effect->unk12;
                ((void (*)(s32, s32, s32))BattleAkaoCommand)(0x20, BattlePositionToStereoPan(&effect->Pos), 0x99);
            } else {
                flightFrames = func_801B0EB4(0, -1800, 220, D_801DF498.vy);
                if (flightFrames == 0) {
                    flightFrames = 1;
                }
                horizontalSpeed = SquareRoot0(magnitude);
                horizontalSpeed /= flightFrames;
                effect->Scale = (horizontalSpeed * direction.vx) >> 12;
                effect->u.TargetIndex = -1800;
                effect->unk10 = (horizontalSpeed * direction.vz) >> 12;
                effect->unk12 = 220;
                effect->Pos.vy += effect->u.TargetIndex;
                effect->u.TargetIndex += effect->unk12;
                effect->unk1C = 3;
                ((void (*)(s32, s32, s32))BattleAkaoCommand)(0x20, BattlePositionToStereoPan(&effect->Pos), 0x1A9);
            }
        }
        break;
    case 3:
        if (effect->Pos.vy < D_801DF498.vy || effect->u.TargetIndex < 0) {
            effect->Pos.vx += effect->Scale;
            effect->Pos.vy += effect->u.TargetIndex;
            effect->Pos.vz += effect->unk10;
            effect->u.TargetIndex += effect->unk12;
            effect->unk12 -= effect->unk12 >> 4;
            if (D_801DF498.vy < effect->Pos.vy) {
                effect->Pos.vy = D_801DF498.vy;
            }
        } else {
            randomTurn = rand();
            heading = &D_801DF4A0;
            turn = randomTurn % 66 + 132;
            magnitude = D_801DF4AC.vx * D_801C7444.vx + (D_801DF4AC.vy + D_801C7444.vy) + D_801DF4AC.vz * D_801C7444.vz;
            *heading = turn;
            if (magnitude < 0) {
                *heading = -turn;
            }
            pitch = rand();
            D_801DF4A4 = (pitch % 24 + 48) * (rand() % 2 - 1);
            magnitude = rand() % 80 + 160;
            effect->Scale = (magnitude * D_801DF4AC.vx) >> 12;
            effect->u.TargetIndex = -(rand() % 120 + 400);
            effect->unk10 = (magnitude * D_801DF4AC.vz) >> 12;
            effect->unk12 = rand() % 40 + 70;
            effect->unk1C = 4;
            effect->unk1E = 0;
            effect->Pos.vy += effect->u.TargetIndex;
            effect->u.TargetIndex += effect->unk12;
        }
        break;
    case 4:
        if (effect->unk1E < 20) {
            effect->Pos.vx += effect->Scale;
            effect->Pos.vy += effect->u.TargetIndex;
            effect->Pos.vz += effect->unk10;
            effect->u.TargetIndex += effect->unk12;
            effect->unk12 -= effect->unk12 >> 4;
            if (effect->Pos.vy >= -159) {
                effect->Pos.vy = -160;
            }
        } else {
            effect->unk1C = 5;
        }
        if (effect->unk1E == 4) {
            BattleEventQueuePush(2);
            func_800D5774(D_801DF490);
        }
        if (effect->Pos.vy >= -160) {
            effect->u.TargetIndex = -(rand() % 50 + 250);
            effect->unk12 = rand() % 30 + 50;
            effect->Pos.vy += effect->u.TargetIndex;
            effect->u.TargetIndex += effect->unk12;
        }
        effect->unk1E++;
        break;
    case 5:
        effect->unk1C = 6;
        effect->StartFrame = -1;
        break;
    case 6:
        break;
    }
    D_80153D20 = effect->Pos;
    if (effect->unk1E < 20) {
        D_80153D18 += D_801DF4A0;
        D_80153D1C += D_801DF4A4;
    }
    if (effect->Pos.vy >= 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(func_801B05D0)];
        child->Pos = effect->Pos;
        child->unk10 = effect->unk18;
        child->unk12 = 0x1555;
    }
    if (effect->unk1E == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0A40)];
        child->Pos = effect->Pos;
        child->unk10 = effect->unk18;
        child->unk12 = 0xAAA;
    }
    D_800D3544 = D_801DF498.vy;
    effect->AnimationFrame++;
}

extern s8 D_801C7470;
extern s8 D_801C7471;
extern s8 D_801C7472;

void func_801B18D8(void) {
    SVECTOR rot;
    SVECTOR pos;
    MATRIX transform;
    MATRIX* matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    s16 factor;
    s16 animFrame;
    s8 color;
    s8* slot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = &transform;
    rot.vx = 0;
    rot.vy = effect->Scale;
    rot.vz = 0;
    RotMatrix(&rot, matrix);
    pos.vx = 0;
    pos.vy = 0;
    pos.vz = effect->unk14;
    ApplyMatrix(matrix, &pos, (VECTOR*)&matrix->t[0]);
    matrix->t[0] += effect->Pos.vx;
    matrix->t[1] += effect->Pos.vy;
    matrix->t[2] += effect->Pos.vz;
    factor = effect->unk10;
    scale.vz = (s32)factor;
    scale.vy = (s32)factor;
    scale.vx = (s32)factor;
    ScaleMatrix(matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    animFrame = effect->AnimationFrame;
    if (animFrame < 8) {
        color = animFrame * 0xD;
    } else if (animFrame >= 0x15) {
        color = 0x68 - ((animFrame - 0x15) * 0xD);
    } else {
        color = 0x68;
    }
    slot = &D_801C7470;
    D_801C7472 = color;
    D_801C7471 = color;
    *slot = color;
    D_801DF484 = func_800D4D90((SpriteRenderDesc*)(slot - 4), (u32**)g_cDb->unk70, 0xC, D_801DF484);
    if (effect->AnimationFrame >= 0x1D) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        u16 scale = effect->Scale;
        u16 frame = (u16)effect->AnimationFrame + 1;

        effect->Scale = scale + (u16)effect->u.TargetIndex;
        effect->AnimationFrame = frame;
    }
}

void func_801B1AA8(void) {
    SVECTOR rotation;
    s32 unused[2]; // 8 bytes of frame that the function never uses
    MATRIX matrix;
    VECTOR scale;
    ConfParticleData* effect;
    s16 animFrame;
    u8* colorSlot;
    s8 color;
    s32 spread;

    effect = (ConfParticleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = effect->Angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = (s16)effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    animFrame = effect->AnimationFrame;
    if (animFrame < 6) {
        color = animFrame * 0x11;
    } else if (animFrame >= 0x15) {
        color = 0x68 - ((animFrame - 0x15) * 0xD);
    } else {
        color = 0x68;
    }
    colorSlot = &D_801C747C.r;
    D_801C747C.b = color;
    D_801C747C.g = color;
    *colorSlot = color;
    D_801DF484 = func_800D4D90((SpriteRenderDesc*)(colorSlot - 4), (u_long**)g_cDb->unk70, 0xC, D_801DF484);
    if (effect->AnimationFrame >= 0x1D) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx = effect->Pos.vx + effect->Velocity.vx;
        effect->Pos.vy = effect->Pos.vy + effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Velocity.vy = effect->Velocity.vy + effect->Acceleration;
        effect->Acceleration -= effect->Acceleration >> 4;
        effect->Angle += effect->Rotation;
        if (effect->Pos.vy >= 0) {
            spread = rand();
            effect->Velocity.vy = -((spread % 80) + 0xFA);
            effect->Acceleration += rand() % 50;
            effect->Rotation = rand() % 48 + 16;
            if (effect->Angle < 0) {
                effect->Rotation = -effect->Rotation;
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B1D64(void) {
    Lv5DeathData* effect;
    Lv5DeathData* slot;
    s32 i;
    s32 step;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 0x11) {
        step = 0xAAA;
        for (i = 0; i < 8; i++) {
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B18D8)];
            *(Lv5Block*)&slot->Pos = *(Lv5Block*)&effect->Pos;
            slot->Scale = i << 9;
            slot->u.TargetIndex = 0x55;
            slot->unk10 = step;
            slot->unk14 = effect->unk10;
        }
        BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x19E);
    }
    if (effect->AnimationFrame >= 0x3C) {
        effect->StartFrame = -1;
    }
    effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
}

void func_801B1E7C(void) {
    VECTOR direction;
    VECTOR reference = D_801B001C;
    VECTOR axis;
    Lv5DeathData* effect;
    ConfParticleData* particle;
    s32 i;
    s32 angle;
    s32 speed;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if ((u32)((u16)effect->AnimationFrame - 17) < 4) {
        scale = 0xAAA;
        for (i = 0; i < 18; i++) {
            particle = (ConfParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1AA8)];
            particle->Pos = effect->Pos;
            direction.vx = rand() % 4096 - 2048;
            direction.vy = 0;
            direction.vz = rand() % 4096 - 2048;
            VectorNormal(&direction, &direction);
            angle = func_801B0080(&reference, &direction, &axis);
            particle->Angle = angle;
            if (axis.vy < 0) {
                particle->Angle = -angle;
            }
            particle->Rotation = 0;
            speed = effect->unk10 + rand() % 448;
            particle->Velocity.vx = particle->Pos.vx + ((speed * direction.vx) >> 12);
            particle->Velocity.vy = 0;
            particle->Velocity.vz = particle->Pos.vz + ((speed * direction.vz) >> 12);
            particle->Velocity.vx = (particle->Velocity.vx - particle->Pos.vx) / 16;
            particle->Velocity.vy = -(rand() % 60 + 250);
            particle->Velocity.vz = (particle->Velocity.vz - particle->Pos.vz) / 16;
            particle->Scale = scale;
            particle->Acceleration = -particle->Pos.vy / 24;
        }
    }
    if (effect->AnimationFrame == 17) {
        BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x19E);
    }
    if (effect->AnimationFrame >= 60) {
        effect->StartFrame = -1;
    }
    effect->AnimationFrame++;
}

void func_801B2170(void) {
    SVECTOR pos;
    Lv5DeathData* effect;
    Lv5DeathData* child;
    Lv5DeathData* slots;
    s32 i;
    s32 count;
    s32 target;
    s16 scale;

    for (i = 0, count = 0; i < 10; i++) {
        if ((1 << i) & D_801DF48C) {
            count++;
            if (count == 1) {
                target = i;
            }
        }
    }
    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    i = BattleEffectRegister(func_801B0D24);
    slots = g_BattleEffectSlots;
    effect = &slots[i];
    if (count == 1) {
        BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
        scale = 0x460;
        BattleGetPartPosition(target, g_BattleModels[target].boneIndices[10], &pos);
        effect->Pos.vy = pos.vy - 0x1C0;
        child = &slots[BattleEffectRegister(func_801B1D64)];
    } else {
        BattleEntityGetCenter(D_801DF48C, &effect->Pos);
        scale = 0xA80;
        effect->Pos.vy = -0x620;
        child = &slots[BattleEffectRegister(func_801B1E7C)];
    }
    child->Pos = effect->Pos;
    child->unk10 = scale;
    effect->Pos.vy -= 0x2A0;
    effect->Scale = (g_BattleModels[D_801DF494].rootRot.vy + 0x800) & 0xFFF;
    effect->unk16 = 0x2A;
}

void func_801B2350(void) {
    SVECTOR bonePos;
    SVECTOR rot;
    MATRIX matrix;
    s32 unused[2]; // 8 bytes of frame that the function never uses
    Lv5DeathData* effect;
    Lv5DeathData* slots;
    s32 count;
    s32 slot;
    s32 slotBit;
    s32 caster;

    slot = 0;
    count = 0;
    for (; slot < 10; slot++) {
        slotBit = 1 << slot;
        if (slotBit & D_801DF48C) {
            count += 1;
            if (count == 1) {
                D_801DF490 = slot;
            }
        }
    }
    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    slot = BattleEffectRegister(func_801B0F00);
    slots = g_BattleEffectSlots;
    effect = &slots[slot];
    caster = D_801DF494;
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[0], &effect->Pos);
    BattleGetPartPosition(D_801DF494, g_BattleModels[D_801DF494].boneIndices[10], &bonePos);
    effect->Pos.vy = (u16)bonePos.vy - 0x460;
    effect->unk14 = g_BattleModels[D_801DF494].rootRot.vy;
    effect->unk18 = 0x460;
    effect->unk1A = 0x2A;
    effect->unk1C = 0;
    effect->unk1E = 0x63;
    BattleGetPartPosition(D_801DF490, g_BattleModels[D_801DF490].boneIndices[10], &D_801DF498);
    if (D_801DF498.vy >= 0) {
        D_801DF498.vy = -0x64;
    }
    if (D_801DF494 != D_801DF490) {
        D_801DF4AC.vx = D_801DF498.vx - effect->Pos.vx;
        D_801DF4AC.vy = 0;
        D_801DF4AC.vz = D_801DF498.vz - effect->Pos.vz;
        VectorNormal(&D_801DF4AC, &D_801DF4AC);
    } else {
        rot.vx = 0;
        rot.vy = effect->unk14;
        rot.vz = 0;
        RotMatrix(&rot, &matrix);
        ApplyMatrixLV(&matrix, &D_801C7434, &D_801DF4AC);
    }
    rot.vx = 0;
    rot.vy = effect->unk14;
    D_801DF4A8 = 0x5A;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    ApplyMatrixLV(&matrix, &D_801C7444, &D_801C7444);
}

void func_801B2170(void);
void func_801B2350(void);
extern u_long D_801B26C0[];

void func_801B2618(s32 targetMask, s32 callbackArg, s32 mode) {
    void (*callback)(void);

    D_801DF488 = &g_BattleEffectSlots[BattleEffectRegister(func_801B002C)];
    BattleSetLoadTimToVram(D_801B26C0, 0, 0, 0);
    callback = func_801B2170;
    if (mode != 0) {
        callback = func_801B2350;
    }
    BattleEffectRegister(callback);
    D_801DF48C = targetMask;
    D_801DF494 = callbackArg;
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/conf", D_801B001C);
