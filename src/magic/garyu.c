//! PSYQ=3.3 CC1=2.7.2

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR unk0C;
    /* 0x14 */ s16 TargetIndex;
    /* 0x16 */ s16 Scale;     // 0x1000 == 1.0
    /* 0x18 */ u16 ScaleStep; // seeded 0x200
    /* 0x1A */ u16 Flags;
    /* 0x1C */ s16 DepthBias;
    /* 0x1E */ char pad1E[2];
} ThunderData; // size:0x20

extern ThunderData g_BattleEffectSlots[];
extern CVECTOR D_801D62D0;
extern u16 D_801D62D4[];
extern EffectModel D_801D48D8;
extern s32 D_801D62F4;
extern s32 D_801D62E8;
extern s32 D_801D62EC;
extern s32* D_801D62F0;
extern s32 D_801D62F8;
extern u32 D_801D9F90;
extern s16 D_80161DE8;

typedef struct {
    s16 unk00;
    s16 unk02;
    s32 Targets[10];
} GaryuModelState;

extern SVECTOR D_801D62FC;
extern SVECTOR D_801D6304[10];
extern SVECTOR D_801D6354[10];
extern u8 D_801D63A4[10];
extern GaryuModelState D_801D9DD8[10];
void func_801B2D34(void);
s32 BattleDetachedRegister(void (*callback)(void));

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 RotationX;
    /* 0x16 */ s16 RotationStepX;
    /* 0x18 */ s16 RotationZ;
    /* 0x1A */ s16 RotationStepZ;
    /* 0x1C */ s16 Scale;
    /* 0x1E */ s16 ModelIndex;
} GaryuDetachedData; // size:0x20

extern s32* D_801D6268[];
extern s16 g_BattleDetachedCursor;
extern GaryuDetachedData g_BattleDetachedSlots[];

void func_801B35F0(void);
void func_801B36B0(s32 targetMask, s32 callbackArg);
void func_801B3780(s32 targetMask, s32 callbackArg);

void func_801B0000(void) {
    s32 value;

    if (g_dbIndex != 0) {
        value = D_801D62E8 + 0xE000;
    } else {
        value = D_801D62E8;
    }
    D_801D62EC = value;
    if (g_BattleEffectCount < 2) {
        *D_801D62F0 = -1;
    }
}

EffectModel* func_801B0060(s32 targetMask, s32 callbackArg) {
    func_801B36B0(targetMask, callbackArg);
    return &D_801D48D8;
}

EffectModel* func_801B0088(s32 targetMask, s32 callbackArg) {
    func_801B3780(targetMask, callbackArg);
    return &D_801D48D8;
}

void func_801B00B0(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    GaryuDetachedData* slot;
    ModelRenderDesc* desc = (ModelRenderDesc*)0x1F800000;
    s32* model;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    rot.vx = slot->RotationX;
    rot.vy = 0;
    rot.vz = slot->RotationZ;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = slot->Pos.vx;
    matrix.t[1] = slot->Pos.vy;
    matrix.t[2] = slot->Pos.vz;
    scale.vx = scale.vy = scale.vz = slot->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    model = D_801D6268[slot->ModelIndex];
    desc->color = 0x80;
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    desc->clut = 0;
    desc->model = model;
    if (slot->AnimationFrame >= 0xE) {
        desc->flags = 8;
        desc->color = 0x80 - ((slot->AnimationFrame - 0xE) * 0x15);
    }
    D_801D62EC = (s32)func_800D29D4((ModelRenderDesc*)0x1F800000, (u_long**)g_cDb->unk70, 0xC, (void*)D_801D62EC);
    if (slot->AnimationFrame >= 0x14) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        slot->Pos.vy += slot->Velocity.vy;
        slot->Velocity.vy += slot->Velocity.vy >> 3;
        slot->RotationX += slot->RotationStepX;
        slot->RotationZ += slot->RotationStepZ;
        slot->AnimationFrame++;
    }
}

typedef struct {
    /* 0x00 */ SVECTOR Pos;
    /* 0x08 */ SVECTOR Angles;
    /* 0x10 */ s32 Radius;
} GaryuParticle;
extern GaryuParticle D_801D9F94[16];
extern POLY_FT4 D_801DA0D4[15][16][2];

typedef struct {
    /* 0x00 */ SVECTOR Center;
    /* 0x08 */ char pad08[8];
    /* 0x10 */ SVECTOR Vertices[2][16];
    /* 0x110 */ s32 Depth;
    /* 0x114 */ s32 Perspective;
    /* 0x118 */ s32 Flag;
} GaryuRingTransform;

extern s32 D_801D6274;
extern GaryuRingTransform* D_801D6278;

void func_801B02B0(void) {
    POLY_FT4* quad;
    s32 row;
    s32 col;
    s32 side;
    s32 k;
    s32 phase;
    s32 clut = 0x3FF0;
    s8 vRow;
    s8 vNext;
    s8 uStart;
    s8 uEnd;

    for (row = 0; row < 15; row++) {
        phase = (row << 12) / 16;
        vRow = -2 - ((phase * 0xFE) >> 12);
        phase = ((row + 1) << 12) / 16;
        vNext = -2 - ((phase * 0xFE) >> 12);
        for (col = 0; col < 16; col++) {
            k = col % 8;
            if (k < 4) {
                uStart = k << 4;
                uEnd = (k << 4) | 0xF;
            } else {
                k = 8 - k;
                uStart = (k << 4) - 1;
                uEnd = (k << 4) - 0x10;
            }
            for (side = 0; side < 2; side++) {
                quad = &D_801DA0D4[row][col][side];
                *(s32*)&quad->tag = 0x09000000;
                PSYZ_TAG_WORD(quad, 0x09000000);
                *(s32*)&quad->r0 = 0x2E808080;
                quad->u2 = uStart;
                quad->u0 = uStart;
                quad->u3 = uEnd;
                quad->u1 = uEnd;
                quad->v1 = vNext;
                quad->v0 = vNext;
                quad->v3 = vRow;
                quad->v2 = vRow;
                quad->clut = clut;
                quad->tpage = 0xAC;
            }
        }
    }

    for (row = 0; row < 16; row++) {
        D_801D9F94[row].Pos.vx = 0;
        D_801D9F94[row].Pos.vz = 0;
        D_801D9F94[row].Pos.vy = (row * 10) / 15;
        D_801D9F94[row].Radius = 0x258;
    }
}

void func_801B0480(s32 angle, s32 brightness) {
    s32 vertex;
    s32 color;
    s32 ring;
    s32 buffer;
    s32 i;
    s32 radius;
    POLY_FT4* quad;

    color = brightness | (brightness << 8) | (brightness << 16) | 0x2E000000;
    buffer = 0;
    D_801D6278->Center = D_801D9F94[0].Pos;
    radius = D_801D9F94[0].Radius;
    for (vertex = 0; vertex < 16; vertex++) {
        D_801D6278->Vertices[buffer][vertex].vx =
            D_801D6278->Center.vx + ((radius * rsin(angle + vertex * 0x100)) >> 12);
        D_801D6278->Vertices[buffer][vertex].vy = D_801D6278->Center.vy;
        D_801D6278->Vertices[buffer][vertex].vz =
            D_801D6278->Center.vz + ((radius * rcos(angle + vertex * 0x100)) >> 12);
    }
    for (ring = 1; ring < 16; ring++) {
        buffer ^= 1;
        angle -= 0x40;
        D_801D6278->Center = D_801D9F94[ring].Pos;
        radius = D_801D9F94[ring].Radius;
        for (i = 0; i < 16; i++) {
            D_801D6278->Vertices[buffer][i].vx = D_801D6278->Center.vx + ((radius * rsin(angle + i * 0x100)) >> 12);
            D_801D6278->Vertices[buffer][i].vy = D_801D6278->Center.vy;
            D_801D6278->Vertices[buffer][i].vz = D_801D6278->Center.vz + ((radius * rcos(angle + i * 0x100)) >> 12);
        }
        for (i = 0; i < 16; i++) {
            quad = &D_801DA0D4[ring - 1][i][D_801D6274];
            D_801D6278->Depth = RotAverage4(
                &D_801D6278->Vertices[buffer][i], &D_801D6278->Vertices[buffer][(i + 1) % 16],
                &D_801D6278->Vertices[buffer ^ 1][i], &D_801D6278->Vertices[buffer ^ 1][(i + 1) % 16], (s32*)&quad->x0,
                (s32*)&quad->x1, (s32*)&quad->x2, (s32*)&quad->x3, &D_801D6278->Perspective, &D_801D6278->Flag);
            if (!(D_801D6278->Flag & 0x60000)) {
                *(s32*)&quad->r0 = color;
                AddPrim(&g_cDb->unk70[D_801D6278->Depth >> 2], quad);
            }
        }
    }
    D_801D6274 ^= 1;
}

typedef struct {
    /* 0x00 */ SVECTOR Vector;
    /* 0x08 */ char pad08[0x10];
    /* 0x18 */ MATRIX Matrix;
} GaryuRingScratch;

extern SVECTOR D_801D627C;
extern SVECTOR D_801D6284;
extern GaryuRingScratch* D_801D628C;

void func_801B0808(s32 height, s32 scale, s32 radius, s32 taper) {
    s32 i;
    s32 j;
    s32 fraction;
    s32 curve;

    for (i = 15; i >= 0; i--) {
        fraction = (i << 12) / 15;
        if (i > 0) {
            D_801D9F94[i].Angles.vx = (u16)D_801D9F94[i - 1].Angles.vx + (rand() % 32 - 16);
            D_801D9F94[i].Angles.vy = (u16)D_801D9F94[i - 1].Angles.vy + (rand() % 32 - 16);
            D_801D9F94[i].Angles.vz = (u16)D_801D9F94[i - 1].Angles.vz + (rand() % 32 - 16);
        } else {
            D_801D9F94[i].Angles.vx = D_801D627C.vx;
            D_801D9F94[i].Angles.vy = D_801D627C.vy;
            D_801D9F94[i].Angles.vz = D_801D627C.vz;
            D_801D6284.vx += rand() % 256 - 128;
            D_801D6284.vy += rand() % 256 - 128;
            D_801D6284.vz += rand() % 256 - 128;
            D_801D627C.vx += (rsin(D_801D6284.vx) << 9) >> 12;
            D_801D627C.vy += (rsin(D_801D6284.vy) << 9) >> 12;
            D_801D627C.vz += (rsin(D_801D6284.vz) << 9) >> 12;
        }
        D_801D628C->Vector.vx = (u32)rsin(D_801D9F94[i].Angles.vx) >> 3;
        D_801D628C->Vector.vy = (u32)rsin(D_801D9F94[i].Angles.vy) >> 3;
        D_801D628C->Vector.vz = (u32)rsin(D_801D9F94[i].Angles.vz) >> 3;
        RotMatrixYXZ(&D_801D628C->Vector, &D_801D628C->Matrix);
        D_801D628C->Vector.vy = 0;
        D_801D628C->Vector.vz = 0;
        D_801D628C->Vector.vx = (radius * (((fraction * 0xE00) >> 12) + 0x200)) >> 12;
        ApplyMatrixSV(&D_801D628C->Matrix, &D_801D628C->Vector, &D_801D628C->Vector);
        D_801D9F94[i].Pos.vx = D_801D628C->Vector.vx;
        D_801D9F94[i].Pos.vy = (D_801D628C->Vector.vy >> 4) - ((height * fraction) >> 12);
        D_801D9F94[i].Pos.vz = D_801D628C->Vector.vz;
        curve = rsin((fraction << 11) >> 12);
        for (j = 0; j < 1; j++) {
            curve = rsin(curve / 4);
        }
        D_801D9F94[i].Radius = (scale * (0x1000 - (((0x1000 - taper) * curve) >> 12))) >> 12;
    }
}

extern s16 g_BattleDetachedCount;
extern MATRIX D_801D6294;
extern SVECTOR D_801D9DD0;

void func_801B0C9C(void) {
    MATRIX matrix;
    GaryuDetachedData* effect;
    GaryuDetachedData* particle;
    s32 brightness;
    s32 angle;
    s32 frame;
    s16 brightnessFrame;
    s32 width;
    s32 radius;
    s32 height;
    s32 depth;
    s32 i;
    s32 random;

    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    if (effect->AnimationFrame == 0 && D_80062D98 == 0) {
        func_801B02B0();
    }
    brightnessFrame = effect->AnimationFrame;
    if (brightnessFrame < 10) {
        brightness = (brightnessFrame << 7) / 10;
    } else {
        if (brightnessFrame < 54) {
            brightness = 0x80;
        } else {
            brightness = 0x80 - (((brightnessFrame - 54) << 7) / 12);
        }
    }
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 17) {
            depth = 0xE00;
            frame = (frame << 12) / 17;
            width = ((frame * 0x316) >> 12) + 10;
            radius = ((frame * 500) >> 12) + 600;
            height = ((frame * 200) >> 12) + 50;
        } else {
            frame -= 17;
            if (frame < 10) {
                effect->Pos.vx += effect->Velocity.vx;
                effect->Pos.vz += effect->Velocity.vz;
                effect->Velocity.vx -= effect->Velocity.vx >> 3;
                effect->Velocity.vz -= effect->Velocity.vz >> 3;
                frame = (frame << 12) / 10;
                width = ((frame * 1800) >> 12) + 800;
                radius = ((frame * 1000) >> 12) + 1100;
                height = ((frame * 250) >> 12) + 250;
                depth = ((-(frame * 1280)) >> 12) + 0xE00;
            } else {
                frame -= 10;
                if (frame < 22) {
                    frame = (frame << 12) / 22;
                    width = ((frame * 6400) >> 12) + 2600;
                    radius = ((frame * 2000) >> 12) + 2100;
                    height = ((frame * 1200) >> 12) + 500;
                    depth = ((-(frame * 992)) >> 12) + 0x900;
                } else {
                    frame -= 22;
                    if (frame >= 17) {
                        effect->StartFrame = -1;
                        return;
                    }
                    frame = (frame << 12) / 17;
                    width = ((-(frame * 4000)) >> 12) + 9000;
                    radius = ((-(frame * 2300)) >> 12) + 4100;
                    height = ((-(frame * 800)) >> 12) + 1700;
                    depth = ((frame << 10) >> 12) + 0x520;
                }
            }
        }
        func_801B0808(width, radius, height, depth);
    }
    D_801D6294.t[0] = effect->Pos.vx;
    D_801D6294.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801D6294, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    func_801B0480(effect->AnimationFrame << 7, brightness);
    D_801D9DD0 = effect->Pos;
    // radius is not set on a paused frame: retail reads whatever s3 holds.
    D_801D9DD0.pad = radius;
    if (D_80062D98 == 0) {
        if ((u32)((u16)effect->AnimationFrame - 32) < 23) {
            for (i = 0; i < 3; i++) {
                if (g_BattleDetachedCount >= 51) {
                    break;
                }
                particle = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B00B0)];
                angle = rand() % 4096;
                rand();
                particle->Pos.vx = (u16)effect->Pos.vx + ((rcos(angle) * radius) >> 12);
                particle->Pos.vy = (u16)effect->Pos.vy;
                particle->Pos.vz = (u16)effect->Pos.vz - ((rsin(angle) * radius) >> 12);
                random = rand();
                particle->RotationZ = 0;
                particle->RotationX = 0;
                particle->Velocity.vy = -(random % 108 + 38);
                particle->RotationStepX = rand() % 230 + 64;
                particle->RotationStepZ = rand() % 180 + 48;
                particle->Scale = rand() % 1408 + 608;
                particle->ModelIndex = particle->Scale % 3;
            }
        }
        effect->AnimationFrame++;
    }
}

MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);

void func_801B12FC(MATRIX* parentMatrix, SVECTOR* inVec, SVECTOR* outVec) {
    SVECTOR offset;
    MATRIX transposed;
    MATRIX combined;
    s32 x;
    s32 y;
    s32 z;

    x = parentMatrix->t[0] - g_BattleWorldView.m.t[0];
    offset.vx = x;
    y = parentMatrix->t[1] - g_BattleWorldView.m.t[1];
    offset.vy = y;
    z = parentMatrix->t[2] - g_BattleWorldView.m.t[2];
    offset.vz = z;
    TransposeMatrix(&g_BattleWorldView.m, &transposed);
    ApplyMatrixSV(&transposed, &offset, &offset);
    MulMatrix0(&transposed, parentMatrix, &combined);
    ApplyMatrixSV(&combined, inVec, outVec);
    outVec->vx = (u16)outVec->vx + (u16)offset.vx;
    outVec->vy = (u16)outVec->vy + (u16)offset.vy;
    outVec->vz = (u16)outVec->vz + (u16)offset.vz;
}

typedef struct {
    /* 0x00 */ s16 Active;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 Scale;
} GaryuSpark; // size:0x18

extern GaryuSpark D_801D90B0[0x8C];
extern u16 D_801D62BC[2];

void func_801B1400(void) {
    GaryuDetachedData* effect;
    s32 i;
    s32 j;
    s32 angle;
    s32 radius;
    s16 scale;
    s32 size;
    u16* frameIndex;
    u16 sparkScale;
    s32 product;

    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    for (i = 0; i < 0x8C; i++) {
        if (D_801D90B0[i].Active != 0) {
            D_801D62BC[0] = (u16)D_801D90B0[i].AnimationFrame * 2;
            sparkScale = D_801D90B0[i].Scale;
            BattleSetBillboardMatrix(&D_801D90B0[i].Pos, (s16)sparkScale, -((s16)sparkScale >> 3));
            frameIndex = D_801D62BC;
            D_801D62EC = (s32)func_800D4D90(
                (SpriteRenderDesc*)((u8*)frameIndex - 8), (u_long**)g_cDb->unk70, 12, (void*)D_801D62EC);
            if (D_80062D98 == 0) {
                D_801D90B0[i].Pos.vx += D_801D90B0[i].Velocity.vx;
                D_801D90B0[i].Pos.vz += D_801D90B0[i].Velocity.vz;
                D_801D90B0[i].Velocity.vx -= D_801D90B0[i].Velocity.vx >> 3;
                D_801D90B0[i].Velocity.vz -= D_801D90B0[i].Velocity.vz >> 3;
                if (D_801D90B0[i].AnimationFrame >= 7) {
                    D_801D90B0[i].Active = 0;
                }
                D_801D90B0[i].AnimationFrame++;
            }
        }
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 0x4B) {
            effect->StartFrame = -1;
        }
        if (effect->AnimationFrame < 0x41) {
            scale = D_801D9DD0.pad / 3;
            size = scale * 16;
            for (i = 0; i < 9; i++) {
                for (j = 0; j < 0x8C; j++) {
                    if (D_801D90B0[j].Active == 0) {
                        break;
                    }
                }
                if (j >= 0x8C) {
                    break;
                }
                D_801D90B0[j].Active = 1;
                D_801D90B0[j].AnimationFrame = 0;
                angle = rand() % 0x1000;
                radius = D_801D9DD0.pad + (rand() % (D_801D9DD0.pad >> 2));
                product = rcos(angle) * radius;
                D_801D90B0[j].Pos.vx = D_801D9DD0.vx + (product >> 12);
                D_801D90B0[j].Pos.vy = 0;
                product = rsin(angle) * radius;
                D_801D90B0[j].Pos.vz = D_801D9DD0.vz - (product >> 12);
                radius = rand() % 50 + 0x3C + effect->AnimationFrame * 8;
                D_801D90B0[j].Velocity.vx = (rcos(angle) * radius) >> 12;
                D_801D90B0[j].Velocity.vz = -((rsin(angle) * radius) >> 12);
                angle = rand() % 2560 + 0x800 + effect->AnimationFrame * 8;
                D_801D90B0[j].Scale = (size * angle) >> 12;
            }
        }
        effect->AnimationFrame++;
    }
}

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 Speed;
    /* 0x0E */ s16 SpeedRange;
    /* 0x10 */ s16 Size;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 Radius;
    /* 0x16 */ s16 RadiusRange;
    /* 0x18 */ s16 SpawnFrames;
    /* 0x1A */ s16 SpawnCount;
    /* 0x1C */ s16 SparkSet;
    /* 0x1E */ s16 unk1E;
} GaryuSparkEmitter; // size:0x20

extern GaryuSpark D_801D63B0[][48];
extern SpriteRenderDesc D_801D62C0;

void func_801B18DC(void) {
    GaryuSparkEmitter* effect;
    GaryuSpark* sparks;
    GaryuSpark* spark;
    u16* frameIndex;
    s32 i;
    s32 slot;
    s32 angle;
    s32 radius;
    s32 size;
    s32 product;
    u16 scale;

    i = 0;
    effect = (GaryuSparkEmitter*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frameIndex = &D_801D62C0.frameIndex;
    sparks = D_801D63B0[effect->SparkSet];
    for (; i < 48; i++) {
        spark = &sparks[i];
        if (spark->Active) {
            *frameIndex = spark->AnimationFrame;
            scale = spark->Scale;
            BattleSetBillboardMatrix(&spark->Pos, (s16)scale, -((s16)scale >> 3));
            D_801D62EC = (s32)func_800D4D90(
                (SpriteRenderDesc*)((u8*)frameIndex - 8), (u_long**)g_cDb->unk70, 0xC, (void*)D_801D62EC);
            if (D_80062D98 == 0) {
                spark->Pos.vx += spark->Velocity.vx;
                spark->Pos.vz += spark->Velocity.vz;
                spark->Velocity.vx -= spark->Velocity.vx >> 3;
                spark->Velocity.vz -= spark->Velocity.vz >> 3;
                if (spark->AnimationFrame >= 15) {
                    spark->Active = 0;
                }
                spark->AnimationFrame++;
            }
        }
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 20) {
            effect->StartFrame = -1;
        }
        if (effect->AnimationFrame < effect->SpawnFrames) {
            size = effect->Size << 4;
            for (i = 0; i < effect->SpawnCount; i++) {
                for (slot = 0; slot < 48; slot++) {
                    if (!sparks[slot].Active) {
                        break;
                    }
                }
                if (slot >= 48) {
                    break;
                }
                sparks[slot].Active = 1;
                sparks[slot].AnimationFrame = 0;
                angle = rand() % 4096;
                radius = effect->Radius + rand() % effect->RadiusRange;
                product = rcos(angle) * radius;
                sparks[slot].Pos.vx = effect->Pos.vx + (product >> 12);
                sparks[slot].Pos.vy = effect->Pos.vy;
                product = rsin(angle) * radius;
                sparks[slot].Pos.vz = effect->Pos.vz - (product >> 12);
                radius = effect->Speed + rand() % effect->SpeedRange + (effect->Radius >> 4);
                product = rcos(angle) * radius;
                sparks[slot].Velocity.vx = product >> 12;
                product = rsin(angle) * radius;
                sparks[slot].Velocity.vz = -(product >> 12);
                angle = rand() % 2816 + 0x600;
                product = size * angle;
                sparks[slot].Scale = product >> 12;
            }
        }
        effect->AnimationFrame++;
    }
}

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    s16 AngleStep;
    s16 AngularAcceleration;
    char pad10[4];
    s16 Actor;
    s16 Delay;
    s16 OffsetY;
    s16 Variant;
    s16 DelayFrame;
    s16 pad1E;
} GaryuLiftData;

void func_801B1C9C(void) {
    GaryuLiftData* effect;
    GaryuSparkEmitter* impact;
    s32 actor;
    s32 target;
    s32 i;
    s16 radius;

    if (D_80062D98 == 0) {
        effect = (GaryuLiftData*)&g_BattleDetachedSlots[g_BattleDetachedCursor];
        actor = effect->Actor;
        if (effect->DelayFrame < effect->Delay) {
            effect->DelayFrame++;
            if (effect->DelayFrame == effect->Delay && D_801D9DD8[actor].unk00 > 0) {
                g_BattleModels[actor].specialFlags |= 0x11;
                for (i = 0; i < D_801D9DD8[actor].unk02; i++) {
                    target = D_801D9DD8[actor].Targets[i];
                    g_BattleModels[target].specialFlags |= 0x11;
                }
            }
        } else {
            if (D_801D9F90 & 0x20000000) {
                effect->StartFrame = -1;
                return;
            }
            if (!(D_801D9F90 & 0x40000000)) {
                if (D_801D9DD8[actor].unk00 > 0) {
                    if (effect->AnimationFrame < 35) {
                        if (g_BattleModels[actor].rootTrans.vy >= -9999) {
                            g_BattleModels[actor].rootTrans.vy += effect->Pos.vy;
                            effect->Pos.vy += effect->Pos.vy / 6;
                            g_BattleModels[actor].rootRot.vy += effect->AngleStep;
                            effect->AngleStep += effect->AngularAcceleration;
                            effect->AngularAcceleration += effect->AngularAcceleration >> 4;
                        }
                    } else if (effect->Variant == 0) {
                        if (effect->AnimationFrame == 35) {
                            effect->Pos.vy = g_BattleModels[actor].rootTrans.vy;
                            effect->Pos.pad = effect->Pos.vy / 10;
                        }
                        effect->Pos.vy -= effect->Pos.pad;
                        g_BattleModels[actor].rootTrans.vy = effect->Pos.vy + effect->OffsetY;
                        g_BattleModels[actor].rootRot.vz = 0x800;
                        g_BattleModels[actor].rootRot.vy += effect->AngleStep;
                        effect->AngleStep += effect->AngularAcceleration;
                        effect->AngularAcceleration -= effect->AngularAcceleration >> 3;
                    }
                    for (i = 0; i < D_801D9DD8[actor].unk02; i++) {
                        target = D_801D9DD8[actor].Targets[i];
                        g_BattleModels[target].rootTrans = g_BattleModels[actor].rootTrans;
                        g_BattleModels[target].rootRot = g_BattleModels[actor].rootRot;
                    }
                }
                if (effect->AnimationFrame >= 45) {
                    if (D_801D9DD8[actor].unk00 > 0) {
                        if (effect->Variant == 0) {
                            impact = (GaryuSparkEmitter*)&g_BattleEffectSlots[BattleEffectRegister(func_801B18DC)];
                            impact->Pos = D_801D6304[actor];
                            impact->Speed = 90;
                            impact->SpeedRange = 70;
                            impact->Pos.vy = 0;
                            radius = g_BattleModels[actor].collisionRadius / 3;
                            impact->SpawnFrames = 2;
                            impact->SpawnCount = 10;
                            impact->Radius = radius * 2;
                            impact->RadiusRange = impact->Radius >> 3;
                            impact->Size = impact->Radius + 224;
                            if (impact->Size > 1266) {
                                impact->Size = 1266;
                            }
                            impact->SparkSet = actor;
                            for (i = 47; i >= 0; i--) {
                                D_801D63B0[actor][i].Active = 0;
                            }
                            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&impact->Pos), 0xA6);
                        }
                        g_BattleModels[actor].rootTrans.vy = D_801D6304[actor].vy;
                        g_BattleModels[actor].rootRot = D_801D6354[actor];
                        if (!(D_801D63A4[actor] & 0x10)) {
                            g_BattleModels[actor].specialFlags &= ~0x10;
                        }
                        if (!(D_801D63A4[actor] & 1)) {
                            g_BattleModels[actor].specialFlags &= ~1;
                        }
                        for (i = 0; i < D_801D9DD8[actor].unk02; i++) {
                            target = D_801D9DD8[actor].Targets[i];
                            g_BattleModels[target].rootTrans.vy = D_801D6304[target].vy;
                            g_BattleModels[target].rootRot = D_801D6354[target];
                            if (!(D_801D63A4[target] & 0x10)) {
                                g_BattleModels[target].specialFlags &= ~0x10;
                            }
                            if (!(D_801D63A4[target] & 1)) {
                                g_BattleModels[target].specialFlags &= ~1;
                            }
                        }
                    }
                    effect->StartFrame = -1;
                }
                effect->AnimationFrame++;
            }
        }
    }
}

void func_801B2654(void) {
    ThunderData* slot;
    CVECTOR* color;
    s8 intensity;
    u16 depth;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D62D4[0] = (u16)slot->AnimationFrame;
    if (slot->AnimationFrame >= 7) {
        intensity = 0x60 - ((slot->AnimationFrame - 7) * 0xC);
    } else {
        intensity = 0x60;
    }
    color = &D_801D62D0;
    color->r = D_801D62D0.g = D_801D62D0.b = intensity;
    depth = slot->DepthBias;
    BattleSetBillboardMatrix(&slot->Pos, (s16)depth, -((s16)depth >> 3));
    D_801D62EC =
        (s32)func_800D4D90((SpriteRenderDesc*)((u8*)color - 4), (u_long**)g_cDb->unk70, 0xC, (void*)D_801D62EC);
    if (slot->AnimationFrame >= 0xF) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        slot->Pos.vx += slot->unk0C.vx;
        slot->Pos.vz += slot->unk0C.vz;
        slot->AnimationFrame++;
        slot->unk0C.vx -= slot->unk0C.vx >> 3;
        slot->unk0C.vz -= slot->unk0C.vz >> 3;
    }
}

extern long D_801D62D8[];
extern s32 D_801D3A04;
MATRIX* BattleSetMatrixPosition(SVECTOR* pos, s32 depthBias, MATRIX* matrix);

void func_801B27B0(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    ThunderData* effect;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    scale.vx = scale.vy = scale.vz = (effect->TargetIndex * D_801D62D8[effect->AnimationFrame]) >> 12;
    ScaleMatrix(&matrix, &scale);
    BattleSetMatrixPosition(&effect->Pos, -((s32)((u16)effect->TargetIndex << 16) >> 19), &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801D3A04;
    desc->flags = MODEL_SEMI_TRANS | MODEL_DEPTH_CUE;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    D_801D62EC = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, (void*)D_801D62EC);

    if (effect->AnimationFrame >= 3) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B12FC(MATRIX* parentMatrix, SVECTOR* inVec, SVECTOR* outVec);
extern MATRIX D_800FA6E0[][2];
extern s32 D_801D3DE0;

void func_801B2918(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    SVECTOR offset;
    ThunderData* effect;
    SVECTOR* pos;
    ModelRenderDesc* desc;
    s16 targetIndex;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = effect->unk0C.vx;
    RotMatrix(&rot, &matrix);
    targetIndex = effect->TargetIndex;
    scale.vz = targetIndex;
    scale.vy = targetIndex;
    scale.vx = targetIndex;
    ScaleMatrix(&matrix, &scale);
    pos = &effect->Pos;
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -0x22B;
    func_801B12FC(D_800FA6E0[D_801D62F8], &offset, pos);
    BattleSetMatrixPosition(pos, -((s32)((u16)effect->TargetIndex << 0x10) >> 0x13), &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801D3DE0;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    D_801D62EC = func_800D29D4(desc, (u32**)g_cDb->unk70, 12, (void*)D_801D62EC);
    if (effect->AnimationFrame >= 0xC) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->unk0C.vx = (u16)effect->unk0C.vx + (u16)effect->unk0C.vy;
        if (effect->AnimationFrame < 5) {
            effect->TargetIndex = (u16)effect->TargetIndex + (u16)effect->Scale;
        }
        if (effect->AnimationFrame >= 6) {
            effect->TargetIndex = (u16)effect->TargetIndex - effect->Flags;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2AF4(void) {
    ThunderData* effect;
    ThunderData* particle;
    s32 radius;
    s32 angle;
    s32 product;
    s32 depthScale;
    s32 i;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        depthScale = 0xDC0;
        for (i = 0; i < (s16)effect->Flags; i++) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B2654)];
            angle = rand() % 4096;
            radius = effect->TargetIndex + rand() % effect->Scale;
            particle->Pos.vx = (u16)effect->Pos.vx + ((rcos(angle) * radius) >> 12);
            particle->Pos.vy = effect->Pos.vy;
            particle->Pos.vz = (u16)effect->Pos.vz + ((rsin(angle) * radius) >> 12);
            radius = effect->unk0C.vx + rand() % effect->unk0C.vy;
            product = rcos(angle) * radius;
            particle->unk0C.vy = 0;
            particle->unk0C.vx = product >> 12;
            particle->unk0C.vz = (rsin(angle) * radius) >> 12;
            angle = rand() % 2560 + 0x800;
            particle->DepthBias = (depthScale * angle) >> 12;
        }
        if (effect->AnimationFrame >= (s16)effect->ScaleStep) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B2D34(void) {
    SVECTOR offset;
    s32 overlaps[10];
    // The active callback slot uses either the effect or detached record layout.
    union {
        ThunderData* effect;
        GaryuDetachedData* spawned;
    } slot;
    GaryuDetachedData* detached;
    GaryuDetachedData* projectile;
    s32 i;
    s32 j;
    s32 k;
    s32 count;
    s16 velocity;

    if (!(D_801D9F90 & 0x40000000) && D_80062D98 == 0) {
        detached = &g_BattleDetachedSlots[g_BattleDetachedCursor];
        if (detached->AnimationFrame == 0x18) {
            slot.effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B2918)];
            slot.effect->Pos = D_801D62FC;
            slot.effect->unk0C.vy = 0x12C;
            slot.effect->Scale = 0x3D7;
            slot.effect->TargetIndex = 0x3D7;
            slot.effect->unk0C.vx = 0;
            slot.effect->Flags = 0x333;
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&detached->Pos), 0x130);
        }
        if (detached->AnimationFrame == 0x1E) {
            slot.effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B27B0)];
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = -0x22B;
            func_801B12FC(D_800FA6E0[D_801D62F8], &offset, &slot.effect->Pos);
            slot.effect->TargetIndex = 0x1CCC;
        }
        if (detached->AnimationFrame == 0x25) {
            projectile = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B0C9C)];
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = 0;
            func_801B12FC(D_800FA6E0[D_801D62F8], &offset, &D_801D62FC);
            projectile->Pos = D_801D62FC;
            projectile->Velocity.vx = ((detached->Pos.vx - D_801D62FC.vx) / 10) * 2;
            projectile->Velocity.vz = ((detached->Pos.vz - D_801D62FC.vz) / 10) * 2;
        }
        if (detached->AnimationFrame == 0x35) {
            BattleAkaoCommand(0x20, 0x40, 0x182);
        } else if (detached->AnimationFrame == 0x69 || (D_801D9F90 & 0x20000000)) {
            BattleAkaoCommand(0x20, 0x40, 0);
        }
        if (detached->AnimationFrame == 0x25) {
            BattleDetachedRegister(func_801B1400);
            D_801D9DD0 = D_801D62FC;
            D_801D9DD0.pad = 0x258;
        }
        if (detached->AnimationFrame == 0x3C) {
            for (i = 0; i < 10; i++) {
                if (D_801D62F4 & (u32)(1 << i)) {
                    count = 0;
                    for (j = 0; j < 10; j++) {
                        if (i != j && g_BattleModels[i].rootTrans.vx == g_BattleModels[j].rootTrans.vx &&
                            g_BattleModels[i].rootTrans.vz == g_BattleModels[j].rootTrans.vz) {
                            overlaps[count] = j;
                            count++;
                        }
                    }
                    slot.spawned = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B1C9C)];
                    slot.spawned->RotationX = i;
                    slot.spawned->RotationStepZ = D_80161DE8 & (1 << i);
                    for (j = 0; j < count; j++) {
                        k = overlaps[j];
                        if (D_801D9DD8[k].unk00 >= 0) {
                            slot.spawned->RotationStepX = D_801D9DD8[k].unk00;
                            break;
                        }
                    }
                    if (j >= count) {
                        slot.spawned->Pos.vy = -(rand() % 30 + 40);
                        slot.spawned->Velocity.vx = 0;
                        velocity = rand() % 34 + 28;
                        slot.spawned->Velocity.vy = velocity;
                        if (slot.spawned->Pos.vy & 1) {
                            slot.spawned->Velocity.vy = -velocity;
                        }
                        slot.spawned->RotationStepX = rand() % 7 + 1;
                        slot.spawned->Scale = 0;
                        BattleGetPartPosition(i, g_BattleModels[i].boneIndices[10], &offset);
                        slot.spawned->RotationZ = offset.vy;
                        D_801D9DD8[i].unk00 = slot.spawned->RotationStepX;
                        D_801D9DD8[i].unk02 = count;
                        for (k = 0; k < count; k++) {
                            D_801D9DD8[i].Targets[k] = overlaps[k];
                        }
                    }
                }
            }
        }
        if (detached->AnimationFrame == 0x5F) {
            for (i = 0; i < 10; i++) {
                if (D_801D62F4 & (u32)(1 << i)) {
                    func_800D5774(i);
                }
            }
            D_801D9F90 = 0x40000040;
        }
        if (detached->AnimationFrame == 0x6E && !(D_801D9F90 & 0x20000000)) {
            for (i = 0; i < 10; i++) {
                if (D_801D62F4 & (u32)(1 << i)) {
                    func_800D5774(i);
                }
            }
        }
        if (detached->AnimationFrame >= 0x78 || (D_801D9F90 & 0x20000000)) {
            detached->StartFrame = -1;
            D_801D9F90 |= 0x800000C0;
        }
        detached->AnimationFrame++;
    }
}

void func_801B3434(void) {
    s32 i;
    u8 flags;

    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    BattleGetPartPosition(D_801D62F8, g_BattleModels[D_801D62F8].boneIndices[0], &D_801D62FC);
    D_801D62FC.pad = (u16)g_BattleModels[D_801D62F8].collisionRadius;
    BattleEntityGetCenter(D_801D62F4, &g_BattleDetachedSlots[BattleDetachedRegister(func_801B2D34)].Pos);
    for (i = 0; i < 10; i++) {
        D_801D6304[i] = g_BattleModels[i].rootTrans;
        D_801D6354[i] = g_BattleModels[i].rootRot;
        flags = g_BattleModels[i].specialFlags;
        D_801D9DD8[i].unk00 = -1;
        D_801D63A4[i] = flags;
        D_801D9DD8[i].unk02 = 0;
    }
}

void func_801B35F0(void) {
    ThunderData* slot = &g_BattleEffectSlots[g_BattleEffectCursor];

    if (D_801D9F90 & slot->DepthBias) {
        if (++slot->AnimationFrame >= 6) {
            slot->StartFrame = -1;
        }
    }
}

void func_801B3654(void) {
    s32 value;

    if (g_dbIndex != 0) {
        value = D_801D62E8 + 0xE000;
    } else {
        value = D_801D62E8;
    }
    D_801D62EC = value;
    if ((s32)D_801D9F90 < 0) {
        *D_801D62F0 = -1;
    }
}

void func_801B3434(void);
extern u_long D_801B381C[];

void func_801B36B0(s32 targetMask, s32 callbackArg) {
    D_801D62E8 = (s32)D_801B381C;
    D_801D62F0 = (s32*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B3654)];
    BattleSetLoadTimToVram(D_801B381C, 0, 0, 0);
    g_BattleEffectSlots[BattleEffectRegister(func_801B35F0)].DepthBias = 0x40;
    BattleEffectRegister(func_801B3434);
    D_801D62F4 = targetMask;
    D_801D62F8 = callbackArg;
    D_801D9F90 = 0;
}

void func_801B3780(s32 targetMask, s32 callbackArg) {
    g_BattleEffectSlots[BattleEffectRegister(func_801B35F0)].DepthBias = 0x80;
    D_801D9F90 &= ~0x40000000;
    if (targetMask == (1 << callbackArg)) {
        D_801D9F90 |= 0x20000000;
    }
    D_801D62F4 = targetMask;
    D_801D62F8 = callbackArg;
}
