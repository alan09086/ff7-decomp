//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include "choco0.h"
#include <libc.h>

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
    /* 0x12 */ u16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} Lv5DeathData; // size:0x20
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ VECTOR Direction;
    /* 0x1C */ s16 Speed;
    /* 0x1E */ s16 InitialSpeed;
} EraveFragmentData;

typedef struct {
    s16 Active;
    s16 Frame;
    SVECTOR Pos;
    s16 VelocityX;
    s16 VelocityY;
    s16 VelocityZ;
    s16 Acceleration;
    s16 unk14;
    s16 Scale;
} EraveParticle;
extern EraveParticle D_801E9428[][100];
extern CVECTOR D_801D1374;

void func_801B0494(void);
void func_801B0AB0(void);
void func_801B0E58(void);

extern char D_801D1418[];
extern char D_801DD418[];
extern void* D_801E9418;
extern Lv5DeathData* D_801E941C;
extern s32 D_801E9420;
extern s32 D_801E9424;
extern Lv5DeathData g_BattleEffectSlots[];
extern u_long D_801B22F8[];
extern u8 D_801517F0[0x4E];
extern SVECTOR D_801EC310;

void func_801B1AD0(void);
void func_801B2200(void);
void func_801B226C(s32 targetMask, s32 callbackArg);
extern EffectModel D_801CBD74;

extern void* D_80163C74;
extern SVECTOR D_801EC308;
extern SVECTOR D_801EC318;
extern SVECTOR D_801EC320;
extern SVECTOR D_801EC328;
extern s32 D_801D1388[];
extern s32 D_801D139C[];
extern s32 D_801D13B0[];
extern s32 D_801D13D8[];
extern s32 D_801D13F8[];
extern u16 D_800F99EC[][6];
void func_801B1074(void);
void BattleSpawnPartFlickerEffect(s32 actor);
void* func_800C4FC8(s32 r, s32 g, s32 b);

static void func_801B0000(void) {
    D_801E9418 = g_dbIndex == 0 ? D_801D1418 : D_801DD418;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801E941C = -1;
    }
}

EffectModel* func_801B0054(s32 targetMask, s32 callbackArg) {
    func_801B226C(targetMask, callbackArg);
    return &D_801CBD74;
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

void func_801B0494(void) {
    EraveParticle* particle;
    EraveParticle* particles;
    Lv5DeathData* effect;
    CVECTOR* color;
    s32 i;
    s32 j;
    s32 angle;
    s32 speed;
    s32 baseScale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    color = &D_801D1374;
    particles = D_801E9428[effect->unk18];
    for (i = 0; i < 100; i++) {
        if (particles[i].Active) {
            color->r = color->g = color->b = 0x80 - (particles[i].Frame << 3);
            BattleSetBillboardMatrix(&particles[i].Pos, particles[i].Scale, -(particles[i].Scale >> 3));
            D_801E9418 = func_800D4D90((SpriteRenderDesc*)((u8*)color - 4), (u32**)g_cDb->unk70, 12, D_801E9418);
            if (D_80062D98 == 0) {
                particles[i].Pos.vx += particles[i].VelocityX;
                particles[i].Pos.vy += particles[i].VelocityY;
                particles[i].Pos.vz += particles[i].VelocityZ;
                particles[i].VelocityY += particles[i].Acceleration;
                particles[i].Acceleration += particles[i].Acceleration >> 4;
                particles[i].Scale -= 0x40;
                if (particles[i].Pos.vy > 0 || particles[i].Frame >= 15) {
                    particles[i].Active = 0;
                }
                particles[i].Frame++;
            }
        }
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 20) {
            effect->StartFrame = -1;
        }
        if (effect->AnimationFrame < 2) {
            baseScale = 0x1800;
            for (i = 0; i < 12; i++) {
                for (j = 0; j < 100; j++) {
                    if (!particles[j].Active) {
                        break;
                    }
                }
                if (j >= 100) {
                    break;
                }
                particle = (EraveParticle*)(j * sizeof(*particle) + (u_long)particles);
                particle->Active = 1;
                particle->Frame = 0;
                particle->Pos.vx = effect->Pos.vx + rand() % 200 - 100;
                particle->Pos.vy = effect->Pos.vy + rand() % 200 - 100;
                particle->Pos.vz = effect->Pos.vz + rand() % 200 - 100;
                if (effect->unk1A > 0) {
                    angle = rand() % 4096;
                    speed = rand() % 190 + 140;
                    particle->VelocityX = -((rsin(angle) * speed) >> 12);
                    particle->VelocityY = -(rand() % 270 + 120);
                    particle->VelocityZ = (rcos(angle) * speed) >> 12;
                    particle->Acceleration = rand() % 20 + 16;
                    // angle then holds the scale offset.
                    angle = rand() % 2304 + 0x600 - effect->AnimationFrame * 0x200;
                    particle->Scale = (baseScale * angle) >> 12;
                } else {
                    angle = rand() % 4096;
                    speed = rand() % 90 + 70;
                    particle->VelocityX = -((rsin(angle) * speed) >> 12);
                    particle->VelocityY = -(rand() % 140 + 60);
                    particle->VelocityZ = (rcos(angle) * speed) >> 12;
                    particle->Acceleration = rand() % 10 + 8;
                    angle = rand() % 1792 + 0x400 - effect->AnimationFrame * 0x180;
                    particle->Scale = (baseScale * angle) >> 12;
                }
            }
        }
        effect->AnimationFrame++;
    }
}

extern VECTOR D_801D1340;
extern u16 D_801D1384;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 X;
    /* 0x06 */ s16 Y;
    /* 0x08 */ s16 Z;
    /* 0x0A */ u16 Speed;
    /* 0x0C */ VECTOR Velocity;
    /* 0x1C */ s16 ScaleX;
    /* 0x1E */ u16 ScaleY;
} EraveParticleData; // size:0x20

void func_801B0AB0(void) {
    MATRIX matrix;
    VECTOR scale;
    VECTOR velocity;
    VECTOR screenPos;
    EraveParticleData* effect;
    u16* frameSlot;

    effect = (EraveParticleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    velocity = effect->Velocity;
    func_801B0158(func_801B007C(&D_801D1340, &velocity, &screenPos), &matrix, &screenPos);
    matrix.t[0] = (s32)effect->X;
    matrix.t[1] = (s32)effect->Y;
    matrix.t[2] = (s32)effect->Z;
    scale.vx = scale.vz = effect->ScaleX;
    scale.vy = (s16)effect->ScaleY;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    frameSlot = &D_801D1384;
    *frameSlot = (u16)effect->AnimationFrame;
    D_801E9418 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)g_cDb->unk70, 0xC, D_801E9418);
    if (effect->AnimationFrame >= 0xF) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->X = (u16)effect->X + ((s32)((s16)effect->Speed * velocity.vx) >> 0xC);
        effect->Y = (u16)effect->Y + ((s32)((s16)effect->Speed * velocity.vy) >> 0xC);
        effect->Z += ((s16)effect->Speed * velocity.vz) >> 12;
        effect->Speed -= (s16)effect->Speed >> 4;
        effect->ScaleY += (s16)effect->ScaleY >> 4;
        effect->AnimationFrame++;
    }
}

extern s32 D_801CACD0;

void func_801B0C9C(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    u16 scaleAngle;
    s16 unk10;
    u16 targetIndex;
    u16 unk12;

    rotation.vx = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scaleAngle = effect->Scale;
    rotation.vz = 0;
    rotation.vy = scaleAngle;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    unk10 = effect->unk10;
    scale.vz = (s32)unk10;
    scale.vy = (s32)unk10;
    scale.vx = (s32)unk10;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    ((ModelRenderDesc*)0x1F800000)->model = &D_801CACD0;
    ((ModelRenderDesc*)0x1F800000)->flags = 0x28;
    ((ModelRenderDesc*)0x1F800000)->color = 0x80;
    ((ModelRenderDesc*)0x1F800000)->uvOffset = 0;
    ((ModelRenderDesc*)0x1F800000)->tpage = 0x20;
    ((ModelRenderDesc*)0x1F800000)->clut = 0;
    D_801E9418 = func_800D29D4((ModelRenderDesc*)0x1F800000, (u32**)g_cDb->unk70, 0xC, D_801E9418);
    if (effect->AnimationFrame >= 8) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Scale += (u16)effect->u.TargetIndex;
        targetIndex = (u16)effect->u.TargetIndex;
        effect->u.TargetIndex = targetIndex - ((s32)(targetIndex << 0x10) >> 0x15);
        effect->unk10 = (u16)effect->unk10 - effect->unk12;
        unk12 = effect->unk12;
        effect->unk12 = unk12 - ((s32)(unk12 << 0x10) >> 0x14);
        if (effect->unk10 < 0) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern void* D_801D1360[];

void func_801B0E58(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    s32* model;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = (u16)effect->unk14;
    rotation.vy = 0;
    rotation.vz = (u16)effect->unk18;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = (s32)effect->unk1C;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    model = D_801D1360[effect->unk1E];
    ((ModelRenderDesc*)0x1F800000)->color = 0x80;
    ((ModelRenderDesc*)0x1F800000)->flags = 0;
    ((ModelRenderDesc*)0x1F800000)->uvOffset = 0;
    ((ModelRenderDesc*)0x1F800000)->tpage = 0x20;
    ((ModelRenderDesc*)0x1F800000)->clut = 0;
    ((ModelRenderDesc*)0x1F800000)->model = model;
    if (effect->AnimationFrame >= 0xA) {
        ((ModelRenderDesc*)0x1F800000)->flags = 8;
        ((ModelRenderDesc*)0x1F800000)->color = (s16)(0x80 - ((effect->AnimationFrame - 0xA) * 0x15));
    }
    D_801E9418 = func_800D29D4((ModelRenderDesc*)0x1F800000, (u32**)g_cDb->unk70, 0xC, D_801E9418);
    if (effect->AnimationFrame >= 0x10) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vy = (u16)effect->Pos.vy + effect->u.TargetIndex;
        effect->unk14 = (u16)effect->unk14 + (u16)effect->unk16;
        effect->unk18 = (u16)effect->unk18 + (u16)effect->unk1A;
        effect->u.TargetIndex += effect->u.TargetIndex / 7;
        effect->AnimationFrame++;
    }
}

void func_801B1074(void) {
    Lv5DeathData* effect;
    Lv5DeathData* spawned;
    s32 scale;
    s32 i;
    s32 speed;
    s32 size;
    u16 frame;
    s16 particleCount;
    s16 ringScale;

    spawned = g_BattleEffectSlots;
    effect = &spawned[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0494)];
            spawned->Pos = effect->Pos;
            spawned->unk18 = effect->unk18;
            if (effect->unk18 == 0) {
                spawned->unk1A = -1;
            } else {
                spawned->unk1A = effect->unk1A;
            }
        }
        if (effect->unk1A < 0) {
            effect->StartFrame = -1;
            return;
        }
        if (effect->AnimationFrame == 1 && effect->unk18 >= 2) {
            for (i = 0; i < 12; i++) {
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0AB0)];
                ((EraveFragmentData*)spawned)->Pos = effect->Pos;
                ((EraveFragmentData*)spawned)->Pos.pad = rand() % 280 + 68;
                ((EraveFragmentData*)spawned)->Direction.vx = rand() % 4096 - 2048;
                ((EraveFragmentData*)spawned)->Direction.vy = rand() % 4096 - 2048;
                ((EraveFragmentData*)spawned)->Direction.vz = rand() % 4096 - 2048;
                VectorNormal(&((EraveFragmentData*)spawned)->Direction, &((EraveFragmentData*)spawned)->Direction);
                scale = 0x2580;
                speed = ((rand() % 1536 + 0xA00) * scale) >> 12;
                ((EraveFragmentData*)spawned)->Speed = speed;
                ((EraveFragmentData*)spawned)->InitialSpeed = speed;
            }
        }
        if (effect->AnimationFrame == 0) {
            if (effect->unk18 >= 3) {
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0C9C)];
                spawned->Pos = effect->Pos;
                spawned->Pos.vy = 0;
                spawned->Scale = rand() % 4096;
                spawned->u.TargetIndex = rand() % 220 + 240;
                ringScale = ((((effect->unk18 - 2) * 200 + 1300) << 12) / 1000);
                spawned->unk10 = ringScale;
                spawned->unk12 = ringScale / 7;
            }
            if (effect->AnimationFrame == 0) {
                particleCount = effect->unk18;
                if (particleCount >= 3) {
                    size = particleCount * 16 + 200;
                    for (i = 0; i < effect->unk18 + 8; i++) {
                        spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0E58)];
                        spawned->Pos.vx = (u16)effect->Pos.vx + rand() % 1800 - 900;
                        spawned->Pos.vy = -(rand() % 780 + (s16)((effect->unk18 - 2) * 30 + 70));
                        spawned->Pos.vz = (u16)effect->Pos.vz + rand() % 1800 - 900;
                        spawned->u.TargetIndex = -(rand() % 98 + (s16)((effect->unk18 - 2) * 10 + 16));
                        spawned->unk18 = rand() % 4096;
                        spawned->unk14 = spawned->unk18;
                        spawned->unk16 = rand() % 72 + 96;
                        spawned->unk1A = rand() % 128 + 74;
                        scale = (size << 12) / 600;
                        spawned->unk1C = (scale * (rand() % 2560 + 1280)) >> 12;
                        spawned->unk1E = rand() % 4;
                    }
                }
            }
        }
        frame = effect->AnimationFrame;
        if (frame < 3U && effect->unk18 >= 3) {
            g_BattleWorldView.u.sub.trans.vy = (((s16)frame + 1) & 1) * 140;
        }
        if (effect->AnimationFrame >= 3) {
            g_BattleWorldView.u.sub.trans.vy = 0;
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

s32 func_801B1784(s32 arg0) {
    u8 actor;
    s32 radius;
    s32 rot;

    actor = D_801517F0[arg0];
    BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[0], &D_801EC310);
    radius = ((g_BattleModels[D_801E9424].collisionRadius * g_BattleModels[D_801E9424].scale) >> 12) +
             ((g_BattleModels[actor].collisionRadius * g_BattleModels[actor].scale) >> 12);
    rot = g_BattleModels[actor].defaultRotX;
    D_801EC310.vx = (u16)D_801EC310.vx + ((rsin(rot) * radius) >> 12);
    D_801EC310.vz = (u16)D_801EC310.vz - ((rcos(rot) * radius) >> 12);
    D_801EC310.pad = rot + 0x800;
    return actor;
}

s32 func_801B1904(s32 arg0) {
    u8 actor;
    s32 radius;
    s32 facing;
    s32 rot;

    actor = D_801517F0[arg0];
    BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[0], &D_801EC310);
    radius = ((g_BattleModels[D_801E9424].collisionRadius * g_BattleModels[D_801E9424].scale) >> 12) +
             ((g_BattleModels[actor].collisionRadius * g_BattleModels[actor].scale) >> 12);
    facing = ratan2(g_BattleModels[actor].rootTrans.vx - g_BattleModels[D_801E9424].rootTrans.vx,
                    g_BattleModels[actor].rootTrans.vz - g_BattleModels[D_801E9424].rootTrans.vz);
    rot = 0x800 - facing;
    D_801EC310.vx = (u16)D_801EC310.vx - ((rsin(rot) * radius) >> 12);
    D_801EC310.vz = (u16)D_801EC310.vz + ((rcos(rot) * radius) >> 12);
    D_801EC310.pad = facing + 0x800;
    return actor;
}

void func_801B1AD0(void) {
    VECTOR direction;
    Lv5DeathData* effect;
    Lv5DeathData* impact;
    s16* event;
    s32 frame;
    s16 brightness;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame <= 0) {
        brightness = 0;
    } else if (frame < 17) {
        brightness = frame * 3;
    } else if (frame >= 119) {
        brightness = 48 - (frame - 119) * 3;
    } else {
        brightness = 48;
    }
    D_80163C74 = func_800C4FC8(brightness & 0xFF, 0, 0);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801EC320 = g_BattleModels[D_801E9424].rootTrans;
            D_801EC308 = D_801EC320;
            D_801EC328 = g_BattleModels[D_801E9424].rootRot;
            effect->unk18 = func_801B1904(effect->unk1A);
            g_BattleModels[D_801E9424].rootRot.vy = D_801EC310.pad;
        } else {
            if (effect->AnimationFrame >= 15 && effect->AnimationFrame < 21) {
                if (effect->AnimationFrame == 15) {
                    direction.vy = 0;
                    direction.vx = D_801EC310.vx - D_801EC308.vx;
                    direction.vz = D_801EC310.vz - D_801EC308.vz;
                    VectorNormal(&direction, &direction);
                    D_801EC318.vx = (u32)(direction.vx * 25) >> 11;
                    D_801EC318.vz = (u32)(direction.vz * 25) >> 11;
                }
                D_801EC308.vx += D_801EC318.vx;
                D_801EC308.vz += D_801EC318.vz;
            } else if (effect->AnimationFrame >= 21 && effect->AnimationFrame < 24) {
                if (effect->AnimationFrame == 21) {
                    D_801EC318.vx = (D_801EC310.vx - D_801EC308.vx) / 3;
                    D_801EC318.vz = (D_801EC310.vz - D_801EC308.vz) / 3;
                }
                D_801EC308.vx += D_801EC318.vx;
                D_801EC308.vz += D_801EC318.vz;
            } else if (effect->AnimationFrame >= 114 && effect->AnimationFrame < 122) {
                if (effect->AnimationFrame == 114) {
                    D_801EC318.vx = (D_801EC320.vx - D_801EC308.vx) / 8;
                    D_801EC318.vz = (D_801EC320.vz - D_801EC308.vz) / 8;
                }
                D_801EC308.vx += D_801EC318.vx;
                D_801EC308.vz += D_801EC318.vz;
            } else if (effect->AnimationFrame >= 122 && effect->AnimationFrame < 126) {
                D_801EC308 = D_801EC320;
            }
        }
        if (effect->AnimationFrame == D_801D1388[effect->unk1A] && effect->unk1A < 5) {
            effect->unk18 = func_801B1784(effect->unk1A);
            D_801EC308.vx = D_801EC310.vx;
            D_801EC308.vz = D_801EC310.vz;
            g_BattleModels[D_801E9424].rootRot.vy = D_801EC310.pad;
        }
        if (effect->AnimationFrame == D_801D139C[effect->unk1A] && effect->unk1A < 5) {
            event = BattleEventQueuePush(10);
            event[0] = effect->unk18;
            event[8] = effect->unk1A;
            impact = &g_BattleEffectSlots[BattleEffectRegister(func_801B1074)];
            BattleGetPartPosition(D_801E9424, g_BattleModels[D_801E9424].boneIndices[10], &impact->Pos);
            impact->unk18 = effect->unk1A;
            impact->unk1A = D_800F99EC[effect->unk1A][0];
            effect->unk1A++;
        }
        if (effect->AnimationFrame == D_801D13B0[effect->unk14]) {
            BattleSpawnPartFlickerEffect(D_801E9424);
            effect->unk14++;
        }
        if (effect->AnimationFrame == D_801D13D8[effect->unk16]) {
            BattleGetPartPosition(D_801E9424, g_BattleModels[D_801E9424].boneIndices[10], &effect->Pos);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), D_801D13F8[effect->unk16]);
            effect->unk16++;
        }
        g_BattleModels[D_801E9424].rootTrans = D_801EC308;
        if (effect->AnimationFrame >= 135) {
            g_BattleModels[D_801E9424].rootTrans = D_801EC320;
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B2200(void) {
    Lv5DeathData* slots;
    Lv5DeathData* slot;

    slots = g_BattleEffectSlots;
    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    slot = &slots[BattleEffectRegister(func_801B1AD0)];
    slot->unk14 = 0;
    slot->unk16 = 0;
    slot->unk1A = 0;
}

void func_801B226C(s32 targetMask, s32 callbackArg) {
    D_801E941C = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B22F8, 0, 0, 0);
    BattleEffectRegister(func_801B2200);
    D_801E9420 = targetMask;
    D_801E9424 = callbackArg;
}
