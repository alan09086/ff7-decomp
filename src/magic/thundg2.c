//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ u8 Rotation[3];
    /* 0x17 */ u8 pad17;
    /* 0x18 */ u8 Spin[3];
    /* 0x1B */ u8 pad1B;
    /* 0x1C */ s16 Scale;
    /* 0x1E */ s16 DepthBias;
} LightningShardData;

extern ModelRenderDesc D_801D1DD8;
extern ModelRenderDesc D_801D1DE8;
extern MATRIX D_801D1DF8;

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    s16 unk04;
    s16 unk06;
    SVECTOR Pos;
    char pad10[0x10];
} Bioga1Data;
extern u8 D_801B0FDC[];
extern u8 D_801D1E8C[];
extern void* D_801EDE8C;
extern Bioga1Data g_BattleEffectSlots[];
extern u8 D_800FA6D4;
extern u8 D_801517BC;
extern s32 D_801D1E80;
extern SVECTOR D_801D1E84;
extern SpriteAnim D_801D17E4;
extern SpriteAnim D_801D1844;
extern SpriteRenderDesc D_801D1E18;
extern MATRIX D_801D1E24;
extern SpriteRenderDesc D_801D1E44;
extern s32 D_801D1738;

void func_801B0908(void);
void func_801B0F1C(s32 targetMask, s32 callbackArg);

static void func_801B000C(s32 targetMask, s32 callbackArg) { func_801B0F1C(targetMask, callbackArg); }

extern SpriteAnim D_801D109C;
extern MATRIX D_801D1DB8;
extern ModelRenderDesc D_801D1E50;
extern MATRIX D_801D1E60;

MATRIX* BattleSetMatrixPosition(SVECTOR* pos, s32 depthBias, MATRIX* m);
void BattleSpawnSparkleEffect(SVECTOR* pos, s16 scaleX, s16 scaleY);

const SpriteRenderDesc D_801B0000 = {&D_801D109C, {0x80, 0x80, 0x80, 0x2E}, 0, 0};

void func_801B002C(void) {
    SpriteRenderDesc desc = D_801B0000;
    SVECTOR sparkle;
    Bioga1Data* effect;
    s32 step;
    s8 fade;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    step = effect->AnimationFrame;
    if (step < 0) {
        D_801D1DB8.m[0][0] = 0;
    } else if (step <= 0) {
        D_801D1DB8.m[0][0] = 0x2500;
    } else {
        step = step - 1;
        if (step >= 4) {
            effect->StartFrame = -1;
            return;
        }
        fade = -0x80 - (step << 5);
        D_801D1DB8.m[0][0] = 0x2500;
        desc.color.r = desc.color.g = desc.color.b = fade;
    }
    BattleSetMatrixPosition(&effect->Pos, -0x1F4, &D_801D1DB8);
    SetRotMatrix(&D_801D1DB8);
    SetTransMatrix(&D_801D1DB8);
    D_801EDE8C = func_800D4D90(&desc, g_cDb->unk70, 12, D_801EDE8C);
    if (D_80062D98 == 0) {
        i = 0;
        do {
            i++;
            sparkle.vx = (u16)effect->Pos.vx + (rand() % 1600) - 0x320;
            sparkle.vy = 0;
            sparkle.vz = (u16)effect->Pos.vz + (rand() % 1600) - 0x320;
            BattleSpawnSparkleEffect(&sparkle, 0x3000, 0x3000);
        } while (i < 3);
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0224(void) {
    MATRIX matrix;
    VECTOR scale;
    SVECTOR rotation;
    LightningShardData* effect;
    MATRIX* worldView;
    s16* color;

    effect = (LightningShardData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->StartFrame <= 0) {
        D_801D1DD8.flags = 0x80;
        D_801D1DD8.color = 0;
    } else {
        D_801D1DD8.flags = 0x88;
        D_801D1DD8.color = effect->AnimationFrame * 1024;
    }
    rotation.vx = effect->Rotation[0] << 4;
    rotation.vy = effect->Rotation[1] << 4;
    rotation.vz = effect->Rotation[2] << 4;
    RotMatrixYXZ(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    worldView = &g_BattleWorldView.m;
    CompMatrix(worldView, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    D_801EDE8C = func_800D29D4(&D_801D1DD8, (u32**)g_cDb->unk70, 12, D_801EDE8C);
    D_801D1DF8.t[0] = effect->Pos.vx;
    D_801D1DF8.t[1] = 0;
    D_801D1DF8.t[2] = effect->Pos.vz;
    CompMatrix(worldView, &D_801D1DF8, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    color = &D_801D1DE8.color;
    *color = D_801D1DD8.color;
    D_801EDE8C = func_800D29D4(&D_801D1DE8, (u32**)g_cDb->unk4078, 1, D_801EDE8C);
    if (D_80062D98 == 0) {
        if (effect->StartFrame > 0) {
            if (++effect->AnimationFrame >= 4) {
                effect->StartFrame = -1;
                return;
            }
        }
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Velocity.vy += 30;
        if (effect->Pos.vy > 0) {
            effect->Pos.vy = -effect->Pos.vy;
            effect->Velocity.vy = -effect->Velocity.vy / 4;
            effect->Velocity.vx >>= 1;
            effect->Velocity.vz >>= 1;
            effect->StartFrame++;
            effect->Spin[0] >>= 1;
            effect->Spin[1] >>= 1;
            effect->Spin[2] >>= 1;
        }
        effect->Rotation[0] += effect->Spin[0];
        effect->Rotation[1] += effect->Spin[1];
        effect->Rotation[2] += effect->Spin[2];
    }
}

void func_801B0540(void) {
    Bioga1Data* effect;
    s32 phase;
    s32 frame;
    MATRIX* matrix;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    phase = (u16)effect->AnimationFrame & 7;
    if (phase < 4) {
        D_801D1E24.m[0][0] = 0x1800;
    } else {
        phase -= 4;
        D_801D1E24.m[0][0] = -0x1800;
    }
    if (phase < 2) {
        D_801D1E18.frames = &D_801D17E4;
    } else {
        D_801D1E18.frames = &D_801D1844;
    }
    D_801D1E18.frameIndex = phase & 1;
    frame = effect->AnimationFrame;
    if (frame < 4) {
        D_801D1E18.color.r = D_801D1E18.color.g = D_801D1E18.color.b = frame << 5;
    } else {
        frame -= 4;
        if (frame < 15) {
            D_801D1E18.color.r = D_801D1E18.color.g = D_801D1E18.color.b = 0x80;
        } else {
            frame -= 15;
            if (frame < 4) {
                D_801D1E18.color.r = D_801D1E18.color.g = D_801D1E18.color.b = -(frame << 7) / 4 - 0x80;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    D_801D1E24.t[2] = ReadGeomScreen() * 8;
    matrix = &D_801D1E24;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801EDE8C = func_800D4D90(&D_801D1E18, (u32**)&g_cDb->unk4080[1], 3, D_801EDE8C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B06D0(void) {
    Bioga1Data* effect;
    u16* frame;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = &D_801D1E44.frameIndex;
    *frame = effect->AnimationFrame >> 8;
    BattleSetBillboardMatrix(&effect->Pos, 0x3000, 0);
    D_801EDE8C = func_800D4D90(&D_801D1E44, g_cDb->unk70, 12, D_801EDE8C);
    if (D_80062D98 == 0) {
        nextFrame = effect->AnimationFrame + 0x100;
        effect->AnimationFrame = nextFrame;
        if ((nextFrame >> 8) >= D_801D1738) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B079C(void) {
    MATRIX matrix;
    Bioga1Data* effect;
    s32 spin;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 8) {
        D_801D1E50.color = 0x80;
    } else {
        frame = effect->AnimationFrame - 8;
        if (frame < 8) {
            D_801D1E50.color = -(frame << 7) / 8 + 0x80;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }

    spin = effect->AnimationFrame * 0x480;
    D_801D1E60.m[0][0] = D_801D1E60.m[2][1] = spin;
    D_801D1E60.m[1][2] = -spin;
    D_801D1E60.t[0] = effect->Pos.vx;
    D_801D1E60.t[1] = effect->Pos.vy;
    D_801D1E60.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801D1E60, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801EDE8C = func_800D29D4(&D_801D1E50, (u32**)g_cDb->unk70, 0xC, D_801EDE8C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

typedef struct {
    u8 bytes[8];
} Thundg2Block;

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    char pad14[4];
    s8 Acceleration[3];
    u8 pad1B;
    s16 Scale;
    s16 pad1E;
} Thundg2ParticleData;

extern CVECTOR D_800F5B70;

void func_801B0908(void) {
    s32 unused[12]; // The original frame reserves 48 unused bytes.
    Bioga1Data* effect;
    Bioga1Data* sprite;
    Bioga1Data* burst;
    Thundg2ParticleData* particle;
    u16 frame;
    s32 i;
    s32 target;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_800F5B70.r = 0;
            D_800F5B70.g = 0;
            D_800F5B70.b = 0;
            BattleFixedPointRampUpdateInit(0x800, 4);
        }
        frame = effect->AnimationFrame;
        if (frame >= 6 && frame < 26 && (effect->AnimationFrame - 6) % 4 == 0) {
            sprite = &g_BattleEffectSlots[BattleEffectRegister(func_801B002C)];
            sprite->Pos.vx = (u16)D_801D1E84.vx + (rand() % 3000) * 2 - 3000;
            sprite->Pos.vy = 0;
            sprite->Pos.vz = (u16)D_801D1E84.vz + (rand() % 1500) * 2 - 1500;
            for (i = 0; i < 3; i++) {
                particle = (Thundg2ParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0224)];
                *(Thundg2Block*)&particle->Pos = *(Thundg2Block*)&sprite->Pos;
                particle->Velocity.vx = rand() % 200 - 100;
                particle->Velocity.vy = -(rand() % 200 + 200);
                particle->Velocity.vz = rand() % 200 - 100;
                particle->Acceleration[0] = rand() % 10 - 5;
                particle->Acceleration[1] = rand() % 20 - 10;
                particle->Acceleration[2] = rand() % 40 - 20;
                particle->Scale = rand() % 0x2400 + 0x400;
                particle->StartFrame = 0;
            }
            burst = &g_BattleEffectSlots[BattleEffectRegister(func_801B079C)];
            *(Thundg2Block*)&burst->Pos = *(Thundg2Block*)&sprite->Pos;
        }
        if (effect->AnimationFrame == 40) {
            for (i = 0; i < 10; i++) {
                if ((D_801D1E80 >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        if (effect->AnimationFrame >= 24 && effect->AnimationFrame < 28) {
            for (i = 0; i < 1; i++) {
                for (target = 0; target < 10; target++) {
                    if ((D_801D1E80 >> target) & 1) {
                        sprite = &g_BattleEffectSlots[BattleEffectRegister(func_801B06D0)];
                        BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &sprite->Pos);
                        sprite->Pos.vx += rand() % 2400 - 1200;
                        sprite->Pos.vy += rand() % 2400 - 1200;
                        sprite->Pos.vz += rand() % 2400 - 1200;
                    }
                }
            }
        }
        if (effect->AnimationFrame == 36) {
            BattleEffectRegister(func_801B0540);
        }
        if (effect->AnimationFrame == 68) {
            BattleFixedPointRampUpdateInit(0, 4);
            if (effect->AnimationFrame == 68) {
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0EB4(void) {
    Bioga1Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EDE8C = effect->AnimationFrame == 0 ? D_801D1E8C : D_801B0FDC;
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B0F1C(s32 targetMask, s32 callbackArg) {
    Bioga1Data* effect;
    s32 akaoArg;

    if (D_801517BC == 0) {
        BattleSetLoadTimToVram((u_long*)D_801B0FDC, 0, 0, 0);
    }
    BattleEffectRegister(func_801B0EB4);
    D_801D1E80 = targetMask;
    BattleEntityGetCenter(targetMask, &D_801D1E84);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0908)];
    effect->unk06 = callbackArg;
    akaoArg = D_800FA6D4;
    effect->unk04 = akaoArg;
    BattleAkaoCommand(0x20, 0x40, 0x56, akaoArg);
}
