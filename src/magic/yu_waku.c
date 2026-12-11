//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"
#include "magic.h"

extern EffectModel D_801CCF74;
extern s32 D_801D0754;
extern EffectModel* D_801D0760[];
extern s16 D_801D0780;
extern s16 D_801D077C;
s32 rand(void);

extern u16 D_801D0720;
extern SpriteAnim* D_801D0724[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Scale;
    /* 0x16 */ s16 DepthBias;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 Rotation;
    /* 0x1C */ s16 FrameIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000Data; // size:0x20

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData; // size:0x20

extern Hari1000Data g_BattleEffectSlots[];

extern u16 D_801D0714;
extern s32 D_801D0588;
extern void* D_801E8784;
extern u8 D_801D0784[2][0xC000];

void func_801B0DC8(s32 targetMask, s32 callbackArg);
void func_801B0A48(void);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0DC8(targetMask, callbackArg); }

void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E8784 = D_801D0784[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        BattleFixedPointRampUpdateInit(0, 10);
        effect->StartFrame = -1;
    }
}

void func_801B00B0(void) {
    Hari1000Data* effect;
    u16* frameSlot;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x1000, 0);
    frameSlot = &D_801D0714;
    *frameSlot = (u16)effect->AnimationFrame;
    D_801E8784 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801E8784);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Velocity.vx -= effect->Velocity.vx / 8;
        effect->Velocity.vy -= effect->Velocity.vy / 8;
        effect->Velocity.vz -= effect->Velocity.vz / 8;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == D_801D0588) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B01EC(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;
    u16* frameSlot;
    s32 rotation;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    frameSlot = &D_801D0720;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    desc->frameIndex = effect->AnimationFrame % D_801D0724[effect->DepthBias]->frameCount;
    desc->frames = D_801D0724[effect->DepthBias];
    D_801E8784 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E8784);
    if (D_80062D98 == 0) {
        rotation = (u16)effect->Rotation + 1;
        effect->Rotation = rotation;
        effect->Pos.vy = (u16)effect->Pos.vy + ((rsin((s32)(rotation << 16) >> 7) * 0x32) >> 12);
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D0724[effect->DepthBias]->frameCount * 2) {
            effect->StartFrame = -1;
        }
    }
}

extern u16 D_801D073C;
extern SpriteAnim* D_801D0740[];

void func_801B0370(void) {
    Hari1000Data* effect;
    u16* frameSlot;
    SpriteRenderDesc* desc;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    frameSlot = &D_801D073C;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    desc->frameIndex = (u16)effect->AnimationFrame;
    desc->frames = D_801D0740[effect->DepthBias];
    D_801E8784 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E8784);
    if (D_80062D98 == 0) {
        effect->Pos.vy += 0xB4;
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == D_801D0740[effect->DepthBias]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B046C(void) {
    MATRIX rotation;
    MATRIX view;
    VECTOR scale;
    SVECTOR angles;
    Hari1000Data* effect;
    Hari1000Data* particle;
    ModelRenderDesc* desc;
    s32* flags;
    s16 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale.vx = scale.vy = scale.vz = (effect->unk18 * 9) >> 2;
    angles.vx = -1024;
    angles.vy = effect->DepthBias;
    angles.vz = 0;
    RotMatrixYXZ(&angles, &rotation);
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = effect->Pos.vx + (rsin((effect->Rotation << 12) / 20) >> 2);
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    flags = &D_801D0754;
    desc = (ModelRenderDesc*)((u8*)flags - 4);
    desc->flags = 0x88;
    desc->model = &D_801CCF74;
    D_801E8784 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E8784);
    scale.vx = scale.vy = scale.vz = effect->unk18;
    RotMatrixYXZ(&angles, &rotation);
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = effect->Pos.vx + (rsin((effect->Rotation << 12) / 20) >> 2);
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    desc->flags = 0x80;
    desc->model = D_801D0760[(s16)(effect->AnimationFrame % 7)];
    D_801E8784 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E8784);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 20) {
            effect->DepthBias += 128;
            effect->Rotation++;
            effect->Pos.vx += effect->Velocity.vx;
            effect->Pos.vz += effect->Velocity.vz;
            for (i = 0; i < 2; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B01EC)];
                particle->Pos.vx = effect->Pos.vx + rand() % 400 - 200;
                particle->Pos.vy = effect->Pos.vy + rand() % 400 - 200;
                particle->Pos.vz = effect->Pos.vz + rand() % 400 - 200;
                particle->DepthBias = rand() % 4;
                particle->Rotation = rand();
            }
        }
        if (effect->AnimationFrame >= 20) {
            effect->DepthBias += 512;
            effect->Pos.vy += 40;
            effect->unk18 -= 200;
            for (i = 0; i < 2; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0370)];
                D_801D0780 = rand() % 4096;
                particle->Pos.vx = effect->Pos.vx + (((rsin(D_801D0780) * effect->unk18) / 12) >> 12);
                particle->Pos.vz = effect->Pos.vz + (((rcos(D_801D0780) * effect->unk18) / 12) >> 12);
                particle->Pos.vy = effect->Pos.vy + rand() % 200 - 100;
                particle->DepthBias = rand() % 4;
            }
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 40) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0A48(void) {
    SVECTOR angles;
    s32 unused[2]; // 8 bytes of frame that the function never uses
    SVECTOR offset;
    MATRIX matrix;
    Hari1000Data* effect;
    Hari1000Data* spawn;
    s16 i;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B046C)];
            spawn->Pos.vx = effect->Pos.vx;
            spawn->Pos.vy = effect->Pos.vy;
            spawn->Pos.vz = effect->Pos.vz;
            spawn->Rotation = 0;
            spawn->DepthBias = 0;
            spawn->unk18 = 0x1000;
            spawn->Scale = ratan2(effect->Velocity.vx - effect->Pos.vx, effect->Velocity.vz - effect->Pos.vz);
            spawn->Pos.vy = -0x640;
            spawn->Velocity.vx = (effect->Velocity.vx - effect->Pos.vx) / 20;
            spawn->Velocity.vy = 0;
            spawn->Velocity.vz = (effect->Velocity.vz - effect->Pos.vz) / 20;
        }
        if (effect->AnimationFrame == 0x28) {
            i = 0;
            do {
                spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B00B0)];
                BattleGetPartPosition(
                    effect->FrameIndex, g_BattleModels[effect->FrameIndex].boneIndices[0], &spawn->Pos);
                offset.vz = 0x50;
                offset.vx = 0;
                offset.vy = 0;
                angles.vx = (i << 16) >> 8;
                angles.vy = rand();
                angles.vz = 0;
                RotMatrixYXZ(&angles, &matrix);
                ApplyMatrixSV(&matrix, &offset, &spawn->Velocity);
                i++;
                spawn->Pos.vx = (u16)spawn->Pos.vx + (spawn->Velocity.vx * 4);
                spawn->Pos.vy = (u16)spawn->Pos.vy + (spawn->Velocity.vy * 4);
                spawn->Pos.vz = (u16)spawn->Pos.vz + (spawn->Velocity.vz * 4);
            } while (i < 0x10);
            func_800D5774((u32)effect->FrameIndex);
        }
        if (effect->AnimationFrame < 8) {
            D_801D077C += 6;
        }
        if (effect->AnimationFrame >= 0x35) {
            D_801D077C -= 6;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0D08(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0A48)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B0E74[];

void func_801B0DC8(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B0E74, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0D08);
    func_800BBA84(0x7D, callbackArg, 0x40);
    D_800F5B70 = 0x40;
    D_800F5B71 = 0x20;
    D_800F5B72 = 0x60;
    BattleFixedPointRampUpdateInit(0x1000, 0xA);
}
