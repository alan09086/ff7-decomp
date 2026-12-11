//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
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
void func_801B08EC(void);
void func_801B0728(void);
void func_801B0298(void);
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
} Hari1000Data;
extern u8 D_801C9498[2][0xC000];
extern void* D_801E1498;
extern Hari1000Data g_BattleEffectSlots[];
extern Hari1000Data D_801E149C[150];
extern s16 D_801E275C;
extern s16 D_801C943C;
extern s16 D_801C945E;
extern SVECTOR D_801C9464;
void func_801B0554(void);
static void func_801B0B70(void);
void func_800BBA84(u16 soundId, s32 actor, s32 pan);

void func_801B0D14(s32 targetMask, s32 callbackArg);
void func_801B008C(void);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0D14(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E1498 = D_801C9498[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void* func_800C4FC8(s16 arg0, s32 arg1, s16 arg2);
extern void* D_80163C74;
extern s16 D_801C943E;

void func_801B008C(void) {
    Hari1000Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_80163C74 = func_800C4FC8(D_801C943E, 0, D_801C943E);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x10) {
            D_801C943E = (u16)D_801C943E + 3;
        }
        if (effect->AnimationFrame >= 0x55) {
            D_801C943E = (u16)D_801C943E - 3;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x64) {
            D_801C943C = 1;
            effect->StartFrame = -1;
        }
    }
}

extern u16 D_801C9448;
extern SpriteAnim* D_801C944C[];

void func_801B0178(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;
    u16* frameSlot;
    s16 frame;
    s32 scale = 0x2000;
    SVECTOR* pos;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    pos = &effect->Pos;
    if (effect->Rotation == 0) {
        scale = 0x3000;
    }
    BattleSetBillboardMatrix(pos, scale, 0);
    frameSlot = &D_801C9448;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    desc->frameIndex = (u16)effect->AnimationFrame;
    desc->frames = D_801C944C[effect->Rotation];
    D_801E1498 = func_800D4D90(desc, g_cDb->unk70, 0xC, D_801E1498);
    if (D_80062D98 == 0) {
        if (effect->Rotation == 0) {
            effect->Pos.vy = (u16)effect->Pos.vy + 0x14;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == D_801C944C[effect->Rotation]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0298(void) {
    MATRIX scaleMatrix;
    MATRIX rotMatrix;
    s32 viewFlag;
    s16 i;
    s16 scale;
    s16 angle;
    s16* frameSlot;
    Hari1000Data* spawnEffect;
    Hari1000Data* effect;
    s16 frame;
    s32 brightnessFrame;
    s32 height;
    s32 baseHeight;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 3; i++) {
        scaleMatrix.m[2][i] = 0;
        scaleMatrix.m[1][i] = 0;
        scaleMatrix.m[0][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)scaleMatrix.t, &viewFlag);
    scale = (effect->AnimationFrame * 0x12C) + 0x800;
    scaleMatrix.m[2][2] = scale;
    scaleMatrix.m[1][1] = scale;
    scaleMatrix.m[0][0] = scale;
    RotMatrixYXZ(&D_801C9464, &rotMatrix);
    MulMatrix(&scaleMatrix, &rotMatrix);
    SetRotMatrix(&scaleMatrix);
    SetTransMatrix(&scaleMatrix);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801C945E;
    brightnessFrame = effect->AnimationFrame;
    *frameSlot = brightnessFrame << 7;
    D_801E1498 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), g_cDb->unk70, 0xC, D_801E1498);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x14) {
            for (i = 0; i < 2; i++) {
                angle = rand() % 4096;
                spawnEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0178)];
                spawnEffect->Pos.vx = (u16)effect->Pos.vx + ((s32)(rsin(angle) * 0x258) >> 0xC);
                height = rand();
                baseHeight = (u16)effect->Pos.vy + effect->AnimationFrame * 50;
                spawnEffect->Pos.vy = height % 800 + baseHeight - 1000;
                spawnEffect->Pos.vz = (u16)effect->Pos.vz + ((rcos(angle) * 600) >> 12);
                spawnEffect->Rotation = 0;
            }
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

extern s32 D_801C9000;
extern s32 D_801C9188;
extern u16 D_801C9474;
extern s16 D_801C9480;

void func_801B0554(void) {
    Hari1000Data* particle;
    SVECTOR offsetPos;
    u16* rotationSlot;
    s16* frameSlot;
    s16 frame;

    particle = &D_801E149C[D_801E275C];
    BattleSetBillboardMatrix(&particle->Pos, 0x2000, 0);
    rotationSlot = &D_801C9474;
    *rotationSlot = particle->Rotation;
    D_801E1498 = func_800D4D90((SpriteRenderDesc*)((u8*)rotationSlot - 8), g_cDb->unk70, 0xC, D_801E1498);
    offsetPos.vx = (u16)particle->Pos.vx + ((s32)(rcos(particle->Scale) * particle->DepthBias) >> 0xC);
    offsetPos.vy = (u16)particle->Pos.vy + ((s32)(rsin(particle->Scale) * particle->DepthBias) >> 0xC);
    offsetPos.vz = (u16)particle->Pos.vz;
    BattleSetBillboardMatrix(&offsetPos, particle->unk18, 0);
    frameSlot = &D_801C9480;
    *frameSlot = particle->AnimationFrame % D_801C9188;
    D_801E1498 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801E1498);
    if (D_80062D98 == 0) {
        particle->Pos.vx = (u16)particle->Pos.vx + (u16)particle->Velocity.vx;
        particle->Pos.vy = (u16)particle->Pos.vy + (u16)particle->Velocity.vy;
        particle->Pos.vz = (u16)particle->Pos.vz + (u16)particle->Velocity.vz;
        particle->Scale = (u16)particle->Scale + 0x100;
        frame = (u16)particle->AnimationFrame + 1;
        particle->AnimationFrame = frame;
        if (((s32)(frame << 0x10) >> 0x11) == D_801C9000) {
            particle->StartFrame = -1;
        }
    }
}

static s16 func_801B0CA4(void);

void func_801B0728(void) {
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX matrix;
    s32 flag;
    Hari1000Data* effect;
    Hari1000Data* particle;
    s16 depthBias;
    s32 angle;
    s32 random;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame % 2 == 0) {
            depthBias = ((s32)(rsin(effect->AnimationFrame << 6) * 0x140) >> 12) + 0x140;
            particle = &D_801E149C[func_801B0CA4()];
            particle->Pos.vx = effect->Pos.vx;
            particle->Pos.vy = effect->Pos.vy;
            particle->Pos.vz = effect->Pos.vz;
            particle->Rotation = effect->AnimationFrame >> 1;
            particle->unk18 = (depthBias * 0xA) + 0x1000;
            particle->DepthBias = depthBias;
            random = rand();
            particle->Scale = random % 0x1000;
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = (u16)effect->unk18;
            rotation.vx = 0;
            angle = -rsin(effect->AnimationFrame * 0x88);
            rotation.vy = angle / 16;
            rotation.vz = 0x200;
            RotMatrixZYX(&rotation, &matrix);
            RotMatrixY(effect->Scale, &matrix);
            matrix.t[2] = 0;
            matrix.t[1] = 0;
            matrix.t[0] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&offset, &particle->Velocity, &flag);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B08EC(void) {
    s32 unused[2]; // 8 bytes of frame that the function never uses
    SVECTOR delta;
    s32 unusedTail[8]; // 32 bytes of frame that the function never uses
    Hari1000Data* aimEffect;
    Hari1000Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            aimEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0728)];
            aimEffect->Scale = ratan2(effect->Velocity.vx - effect->Pos.vx, effect->Velocity.vz - effect->Pos.vz);
            aimEffect->Pos.vx = (u16)effect->Pos.vx;
            aimEffect->Pos.vy = (u16)effect->Pos.vy;
            aimEffect->Pos.vz = (u16)effect->Pos.vz;
            delta.vx = (u16)effect->Velocity.vx - (u16)aimEffect->Pos.vx;
            delta.vz = (u16)effect->Velocity.vz - (u16)aimEffect->Pos.vz;
            aimEffect->unk18 = SquareRoot0(delta.vx * delta.vx + delta.vz * delta.vz) / 24;
        }
        if (effect->AnimationFrame == 0x46) {
            func_800D5774(effect->FrameIndex);
        }
        if (effect->AnimationFrame == 0x30) {
            aimEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0298)];
            aimEffect->Pos.vx = (u16)effect->Velocity.vx;
            aimEffect->Pos.vy = (u16)effect->Velocity.vy;
            aimEffect->Pos.vz = (u16)effect->Velocity.vz;
            func_800BBA84(0x19B, effect->FrameIndex, 0);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x50) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0AB0(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B08EC)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

static void func_801B0B70(void) {
    Hari1000Data* particle;
    Hari1000Data* effect;

    particle = D_801E149C;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (D_801E275C = 0; D_801E275C < 150; D_801E275C++) {
        if (particle->StartFrame == 1) {
            func_801B0554();
            if (particle->StartFrame == -1) {
                particle->StartFrame = particle->AnimationFrame = 0;
            }
        }
        particle++;
    }
    if (D_801C943C == 1) {
        effect->StartFrame = -1;
    }
}

static void func_801B0C4C(void) {
    Hari1000Data* particle;
    s16 i;

    particle = D_801E149C;
    for (i = 0; i < 150; i++) {
        particle->AnimationFrame = 0;
        particle->StartFrame = 0;
        particle++;
    }
    BattleEffectRegister(func_801B0B70);
}

static s16 func_801B0CA4(void) {
    Hari1000Data* particle;
    s16 i;

    particle = D_801E149C;
    for (i = 0; i < 150; i++, particle++) {
        if (particle->StartFrame == 0) {
            particle->StartFrame = 1;
            return i;
        }
    }
    func_800BBA84(6, -1, 0x40);
}

extern u_long D_801B0DA8[];

void func_801B0D14(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B0DA8, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0AB0);
    func_800BBA84(0x11E, callbackArg, 0);
    func_801B0C4C();
    BattleEffectRegister(func_801B008C);
}
