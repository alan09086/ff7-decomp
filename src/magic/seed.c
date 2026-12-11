//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData; // size:0x20
void func_801B038C(void);

extern u_long D_801B1D04[];
extern u_long D_801B0CC4[];
extern u_long D_801B2D44[];
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0810(s32 target, s32 callbackArg);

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

extern u8 D_801B3E8C[2][0xC000];
extern void* D_801CBE8C;
extern Hari1000Data g_BattleEffectSlots[];
extern s32 D_801B3D88;
extern u16 D_801B3E54;
extern u8 D_800FA6D4;
void func_801B0128(void);

static void func_801B0000(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801CBE8C = D_801B3E8C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B006C(void) {
    Hari1000Data* effect;
    u16* animFrame;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x1000, effect->DepthBias);
    animFrame = &D_801B3E54;
    *animFrame = (u16)effect->AnimationFrame;
    D_801CBE8C = func_800D4D90((SpriteRenderDesc*)((u8*)animFrame - 8), g_cDb->unk70, 12, D_801CBE8C);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= D_801B3D88) {
            effect->StartFrame = -1;
        }
    }
}

extern VECTOR D_801B3E5C;
extern ModelRenderDesc D_801B3E6C;
extern ModelRenderDesc D_801B3E7C;

void func_801B0128(void) {
    MATRIX transform;
    MATRIX composed;
    SVECTOR rotation;
    Hari1000Data* effect;
    s16 speed;
    s16 nextFrame;
    s32 velocityZ;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = effect->Rotation;
    rotation.vy = effect->unk18;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &transform);
    ScaleMatrix(&transform, &D_801B3E5C);
    transform.t[0] = effect->Pos.vx;
    transform.t[1] = effect->Pos.vy;
    transform.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &transform, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    D_801B3E6C.clut = 0;
    D_801B3E6C.color = 0x80;
    if (effect->Scale != 0) {
        D_801CBE8C = func_800D29D4(&D_801B3E6C, g_cDb->unk70, 0xC, D_801CBE8C);
    } else {
        D_801CBE8C = func_800D29D4(&D_801B3E7C, g_cDb->unk70, 0xC, D_801CBE8C);
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 8) {
            angle = rand() & 0xFFF;
            speed = rand() % 6;
            effect->Velocity.vx = (rcos(angle) * speed) >> 8;
            velocityZ = rsin(angle) * speed;
            effect->Velocity.vy = -0x100;
            effect->Velocity.vz = velocityZ >> 8;
            effect->Rotation = rand() & 0xFFF;
            effect->unk18 = rand() & 0xFFF;
        }
        if (effect->AnimationFrame >= 9) {
            effect->Rotation = (u16)effect->Rotation + 0x80;
            effect->Velocity.vy = (u16)effect->Velocity.vy + 0x34;
        }
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Velocity.vz;
        if (effect->Pos.vy > 0) {
            effect->Pos.vy = 0;
            effect->Velocity.vy = -((s32)((u16)effect->Velocity.vy << 16) >> 17);
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B038C(void) {
    SVECTOR angles;
    SVECTOR offset;
    SVECTOR velocity;
    MATRIX rotation;
    s32 flag;
    Hari1000TargetData* effect;
    Hari1000Data* particle;
    s16 i;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 15) {
            angles.vy = ratan2(effect->Pos.vx - effect->SourcePos.vx, effect->Pos.vz - effect->SourcePos.vz);
            angles.vx = angles.vz = 0;
            RotMatrixYXZ(&angles, &rotation);
            rotation.t[0] = rotation.t[1] = rotation.t[2] = 0;
            SetRotMatrix(&rotation);
            SetTransMatrix(&rotation);
            velocity.vx = (effect->Pos.vx - effect->SourcePos.vx) / 8;
            velocity.vy = (effect->Pos.vy - effect->SourcePos.vy) / 8;
            velocity.vz = (effect->Pos.vz - effect->SourcePos.vz) / 8;
            for (i = 0; i < 2; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0128)];
                offset.vx = rand() % 300 - 150;
                offset.vy = rand() % 300 - 150;
                offset.vz = rand() % 100 - 50;
                RotTransSV(&offset, &offset, &flag);
                particle->Pos.vx = effect->SourcePos.vx + offset.vx;
                particle->Pos.vy = effect->SourcePos.vy + offset.vy;
                particle->Pos.vz = effect->SourcePos.vz + offset.vz;
                particle->Velocity.vx = velocity.vx;
                particle->Velocity.vy = velocity.vy;
                particle->Velocity.vz = velocity.vz;
                particle->unk18 = angles.vy;
                particle->Rotation = -0x400;
                particle->Scale = rand() % 2;
            }
        }
        if (effect->AnimationFrame == 15) {
            func_800D5774(effect->TargetIndex);
        }
        if ((u32)((u16)effect->AnimationFrame - 9) < 19) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B006C)];
            BattleGetPartPosition(effect->TargetIndex, g_BattleModels[D_800FA6D4].boneIndices[0], &particle->Pos);
            particle->Pos.vx += -400 + rand() % 800;
            particle->Pos.vy += -400 + rand() % 800;
            particle->Pos.vz += -400 + rand() % 800;
            particle->Scale = 0x3000;
            particle->DepthBias = -g_BattleModels[D_800FA6D4].collisionRadius;
        }
        if (++effect->AnimationFrame == 40) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0810(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B038C)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

static void func_801B08D0(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0000);
    BattleSetLoadTimToVram(D_801B0CC4, 0, 0, 0);
    BattleSetLoadTimToVram(D_801B1D04, 0, 0, 0);
    BattleSetLoadTimToVram(D_801B2D44, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0810);
    func_800BBA84(0x64, callbackArg, 0x40);
}
