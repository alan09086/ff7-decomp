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

extern ModelRenderDesc D_801D3C04;
extern ModelRenderDesc D_801D3C14;
extern MATRIX D_801D3C24;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Rot;
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ char pad1A[6];
} BarrierData; // size:0x20

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s8 RotationStepX;
    /* 0x19 */ s8 RotationStepY;
    /* 0x1A */ s8 RotationStepZ;
    /* 0x1B */ s8 pad1B;
    /* 0x1C */ s16 Scale;
    /* 0x1E */ s16 pad1E;
} ThundgParticleData;

extern u8 D_800F5B70;
extern u8 D_800F5B71;
extern u8 D_800F5B72;
s32 rand(void);
void func_801B0174(void);
void func_801B055C(void);
extern BarrierData g_BattleEffectSlots[];
extern void* D_801D3BE0;
extern s32 D_801D3C90;
extern MATRIX D_801D3BE4;
extern ModelRenderDesc D_801D3C60;
extern MATRIX D_801D3C70;
extern SpriteAnim D_801D1060;
void func_801B0890(void);
void func_801B0F00(s32 targetMask, s32 callbackArg);

static void func_801B000C(s32 targetMask, s32 callbackArg) { func_801B0F00(targetMask, callbackArg); }

const SpriteRenderDesc D_801B0000 = {&D_801D1060, {0x80, 0x80, 0x80, 0x2E}, 0, 0};

void func_801B002C(void) {
    SpriteRenderDesc desc = D_801B0000;
    BarrierData* effect;
    s32 frame;
    s8 shade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0) {
        D_801D3BE4.m[0][0] = 0x100;
    } else if (frame <= 0) {
        D_801D3BE4.m[0][0] = 0x2500;
    } else {
        frame--;
        if (frame < 8) {
            shade = -0x80 - (frame << 4);
            D_801D3BE4.m[0][0] = 0x2500;
            desc.color.r = desc.color.g = desc.color.b = shade;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    BattleSetMatrixPosition(&effect->Pos, (s16)effect->FaceIndex, &D_801D3BE4);
    SetRotMatrix(&D_801D3BE4);
    SetTransMatrix(&D_801D3BE4);
    D_801D3BE0 = func_800D4D90(&desc, g_cDb->unk70, 0xC, D_801D3BE0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0174(void) {
    MATRIX matrix;
    VECTOR scale;
    SVECTOR rotation;
    LightningShardData* effect;
    MATRIX* worldView;
    s16* color;

    effect = (LightningShardData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->StartFrame <= 0) {
        D_801D3C04.flags = 0x80;
        D_801D3C04.color = 0;
    } else {
        D_801D3C04.flags = 0x88;
        D_801D3C04.color = effect->AnimationFrame * 512;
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
    D_801D3BE0 = func_800D29D4(&D_801D3C04, (u32**)g_cDb->unk70, 12, D_801D3BE0);
    D_801D3C24.t[0] = effect->Pos.vx;
    D_801D3C24.t[1] = 0;
    D_801D3C24.t[2] = effect->Pos.vz;
    CompMatrix(worldView, &D_801D3C24, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    color = &D_801D3C14.color;
    *color = D_801D3C04.color;
    D_801D3BE0 = func_800D29D4(&D_801D3C14, (u32**)g_cDb->unk4078, 1, D_801D3BE0);
    if (D_80062D98 == 0) {
        if (effect->StartFrame > 0) {
            if (++effect->AnimationFrame >= 8) {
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

extern s32 D_801D16FC;
extern s16 D_801D3C4C;

void func_801B0490(void) {
    BarrierData* effect;
    s16* frameVar;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameVar = &D_801D3C4C;
    *frameVar = effect->AnimationFrame >> 8;
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801D3BE0 = func_800D4D90((SpriteRenderDesc*)((u8*)frameVar - 8), g_cDb->unk70, 0xC, D_801D3BE0);
    if (D_80062D98 == 0) {
        nextFrame = effect->AnimationFrame + 0x100;
        effect->AnimationFrame = nextFrame;
        if ((nextFrame >> 8) >= D_801D16FC) {
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801D3C50;

void func_801B055C(void) {
    MATRIX matrix;
    VECTOR scale;
    s32 unused[2]; // The original frame has eight unused bytes.
    BarrierData* effect;
    s16 frame;
    s32 scaleFactor;
    s32 textureFrame;
    s32 fadeFrame;
    u32 textureBits;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    textureFrame = (u16)effect->AnimationFrame & 0xF;
    textureBits = textureFrame << 16;
    D_801D3C50.uvOffset = ((textureFrame & 1) << 7) | ((textureBits >> 3) & 0xC000);
    D_801D3C50.tpage = ((s32)textureBits >> 19) | 0x20;
    scaleFactor = (effect->AnimationFrame * 0x2800) / 23;
    scale.vz = scaleFactor;
    scale.vy = scaleFactor;
    scale.vx = scaleFactor;
    frame = effect->AnimationFrame;
    if (frame < 0xF) {
        D_801D3C50.color = 0x80;
    } else {
        fadeFrame = frame - 0xF;
        if (fadeFrame < 8) {
            D_801D3C50.color = -(fadeFrame << 7) / 8 + 0x80;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    RotMatrixYXZ(&effect->Rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D3BE0 = func_800D29D4(&D_801D3C50, g_cDb->unk70, 0xC, D_801D3BE0);
    if (D_80062D98 == 0) {
        // The target reloads and stores these fields: original code.
        effect->Rot.vx += 0;
        effect->Rot.vy += 0;
        effect->Rot.vz += 0;
        effect->AnimationFrame++;
    }
}

void func_801B0724(void) {
    MATRIX matrix;
    BarrierData* effect;
    s32 spin;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 8) {
        D_801D3C60.color = 0x80;
    } else {
        frame = effect->AnimationFrame - 8;
        if (frame < 8) {
            D_801D3C60.color = -(frame << 7) / 8 + 0x80;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }

    spin = effect->AnimationFrame * 0x600;
    D_801D3C70.m[0][0] = D_801D3C70.m[2][1] = spin;
    D_801D3C70.m[1][2] = -spin;
    D_801D3C70.t[0] = effect->Pos.vx;
    D_801D3C70.t[1] = effect->Pos.vy;
    D_801D3C70.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801D3C70, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D3BE0 = func_800D29D4(&D_801D3C60, (u32**)g_cDb->unk70, 0xC, D_801D3BE0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0890(void) {
    SVECTOR position;
    BarrierData* effect;
    BarrierData* spawn;
    ThundgParticleData* particle;
    s32 frame;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            BattleFixedPointRampUpdateInit(0x800, 4);
            D_800F5B70 = 0;
            D_800F5B71 = 0;
            D_800F5B72 = 0;
        }
        frame = effect->AnimationFrame - 4;
        if (frame == 0) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B002C)];
            spawn->Pos.vx = effect->Pos.vx;
            spawn->Pos.vy = 0;
            spawn->Pos.vz = effect->Pos.vz;
            spawn->FaceIndex = -g_BattleModels[effect->TargetIndex].collisionRadius;
        }
        if (frame == 4) {
            func_800D5774(effect->TargetIndex);
        }
        if (frame == 2) {
            for (i = 0; i < 10; i++) {
                particle = (ThundgParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0174)];
                particle->Pos.vx = effect->Pos.vx;
                particle->Pos.vy = 0;
                particle->Pos.vz = effect->Pos.vz;
                particle->Velocity.vx = rand() % 200 - 100;
                particle->Velocity.vy = -(rand() % 200 + 200);
                particle->Velocity.vz = rand() % 200 - 100;
                particle->RotationStepX = rand() % 40 - 20;
                particle->RotationStepY = rand() % 20 - 10;
                particle->RotationStepZ = rand() % 10 - 5;
                particle->Scale = rand() % 7680 + 512;
                particle->StartFrame = 0;
            }
        }
        if ((u32)frame < 16) {
            for (i = 0; i < 3; i++) {
                position.vx = (u16)effect->Pos.vx + rand() % 1600 - 800;
                position.vy = 0;
                position.vz = (u16)effect->Pos.vz + rand() % 1600 - 800;
                BattleSpawnSparkleEffect(&position, 0x3000, 0x3000);
            }
        }
        if ((u32)(frame - 1) < 15) {
            for (i = 0; i < 1; i++) {
                spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0490)];
                spawn->Pos.vx = (u16)effect->Pos.vx + rand() % 2000 - 1000;
                spawn->Pos.vy = (u16)effect->Pos.vy + rand() % 2000 - 1000;
                spawn->Pos.vz = (u16)effect->Pos.vz + rand() % 2000 - 1000;
            }
        }
        if (frame == 2) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B055C)];
            spawn->Pos = effect->Pos;
            spawn->Rot.vx = spawn->Rot.vy = spawn->Rot.vz = 0;
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0724)];
            spawn->Pos.vx = effect->Pos.vx;
            spawn->Pos.vy = 0;
            spawn->Pos.vz = effect->Pos.vz;
        }
        if (frame == 30) {
            BattleFixedPointRampUpdateInit(0, 4);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0E0C(s32 target, s32 callbackArg) {
    BarrierData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0890)];
    effect->TargetIndex = target;
    effect->unk6 = callbackArg;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
}

void func_801B0E98(void) {
    BarrierData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D3BE0 = (effect->AnimationFrame * 0xE000) + (s32)&D_801D3C90;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
    effect->AnimationFrame = (u16)effect->AnimationFrame ^ 1;
}

extern u_long D_801B0F80[];

void func_801B0F00(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B0F80, 0, 0, 0);
    BattleEffectRegister(func_801B0E98);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B0E0C);
    BattleAkaoCommand(0x20, 0x40, 0x46);
}
