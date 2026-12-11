//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

extern u8 D_800FA6D4;
extern ModelRenderDesc D_801B0020;
extern VECTOR D_801B4530;
void func_801B07A0(void);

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
    s32 frameCount;
    SpriteFrame frames[8];
    SpriteAnim* anim;
    CVECTOR color;
} Hari1000SpriteAnim;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData; // size:0x20

extern Hari1000SpriteAnim D_801B4448;
// The descriptor prefix ends D_801B4448; its frame fields follow it.
extern u16 D_801B4514[4];
extern Hari1000Data g_BattleEffectSlots[];
extern u16 D_801B4528;
extern s32 D_801B4260;
extern void* D_801CC540;
extern u8 D_801B4540[2][0xC000];
extern u_long D_801B21DC[];
extern u_long D_801B119C[];
extern u_long D_801B321C[];

void func_801B0F04(s32 target, s32 callbackArg);
void func_801B0A38(void);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);

// Writes the mean root position of the actors in targetMask to center.
static void func_801B0030(s16 targetMask, SVECTOR* center) {
    VECTOR sum;
    SVECTOR pos;
    s16 i;
    s16 count;

    count = 0;
    sum.vx = sum.vy = sum.vz = 0;
    for (i = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &pos);
            count++;
            sum.vx += pos.vx;
            sum.vy += pos.vy;
            sum.vz += pos.vz;
        }
    }
    center->vx = sum.vx / count;
    center->vy = sum.vy / count;
    center->vz = sum.vz / count;
}

// Picks a random point: height within range of base, then a random tilt of up to 400 on two axes.
static void func_801B01DC(s32 base, s16 range, SVECTOR* out) {
    SVECTOR offset;
    SVECTOR rot;
    MATRIX matrix;

    offset.vx = offset.vz = 0;
    offset.vy = base + ((rand() % range) * 2 - range);
    rot.vy = 0;
    rot.vx = rand() % 800 - 400;
    rot.vz = rand() % 800 - 400;
    RotMatrix(&rot, &matrix);
    ApplyMatrixSV(&matrix, &offset, out);
}

// BattleSetBillboardMatrix with a rotation: installs scale * YXZ(rot) at pos as the rot/trans matrix.
static void func_801B030C(SVECTOR* pos, SVECTOR* rot, s16 scale, s32 depthBias) {
    MATRIX matrix;
    MATRIX rotation;
    VECTOR normal;
    s32 flag;
    s16 i;

    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(pos, (VECTOR*)matrix.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)matrix.t, &normal);
        matrix.t[0] = ((depthBias * normal.vx) >> 12) + matrix.t[0];
        matrix.t[1] = ((depthBias * normal.vy) >> 12) + matrix.t[1];
        matrix.t[2] = ((depthBias * normal.vz) >> 12) + matrix.t[2];
    }
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = scale;
    RotMatrixYXZ(rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
}

static void func_801B046C(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801CC540 = D_801B4540[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B04D8(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, effect->DepthBias);
    D_801B4514[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801B4514 - 8);
    D_801CC540 = func_800D4D90(desc, g_cDb->unk70, 12, D_801CC540);
    if (D_80062D98 == 0) {
        u16 frame = effect->AnimationFrame;
        s32 frameCount = D_801B4448.frameCount;

        effect->AnimationFrame = frame + 1;
        if (effect->AnimationFrame >= frameCount) {
            effect->StartFrame = -1;
        }
    }
}

extern MATRIX D_801B0000;
extern s16 D_801B451C;

void func_801B0594(SVECTOR* arg0, s16 arg1, s16 arg2) {
    MATRIX rotation;
    MATRIX matrix;
    VECTOR normal;
    s32 flag;
    s16* angle;

    matrix = D_801B0000;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(arg0, (VECTOR*)matrix.t, &flag);
    VectorNormal((VECTOR*)matrix.t, &normal);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = arg1;
    angle = &D_801B451C;
    *angle = arg2;
    RotMatrixYXZ((SVECTOR*)((u8*)angle - 4), &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
}

void func_801B069C(void) {
    Hari1000Data* effect;
    u16* frameSlot;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B0594(&effect->Pos, effect->Scale, effect->Rotation);
    frameSlot = &D_801B4528;
    *frameSlot = effect->FrameIndex;
    D_801CC540 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 12, D_801CC540);
    if (D_80062D98 == 0) {
        effect->Rotation += 0x80;
        effect->Velocity.vy += 0x20;
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Pos.vy += effect->Velocity.vy;
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= D_801B4260) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B07A0(void) {
    MATRIX rotMatrix;
    MATRIX worldMatrix;
    ModelRenderDesc desc = D_801B0020;
    SVECTOR rot;
    s16 angle;
    s16 speed;
    s16 frame;
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = effect->Rotation;
    rot.vy = effect->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &rotMatrix);
    ScaleMatrix(&rotMatrix, &D_801B4530);
    rotMatrix.t[0] = effect->Pos.vx;
    rotMatrix.t[1] = effect->Pos.vy;
    rotMatrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotMatrix, &worldMatrix);
    SetRotMatrix(&worldMatrix);
    SetTransMatrix(&worldMatrix);
    frame = effect->AnimationFrame;
    if (effect->AnimationFrame >= 0x12) {
        desc.color = (0x1A - frame) << 4;
        desc.flags = 8;
    }
    D_801CC540 = func_800D29D4(&desc, (u_long**)g_cDb->unk70, 12, D_801CC540);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 8) {
            angle = rand() & 0xFFF;
            speed = rand() % 16;
            effect->Velocity.vx = (s16)((rcos(angle) * speed) >> 8);
            effect->Velocity.vz = (s16)((rsin(angle) * speed) >> 8);
            func_801B01DC(-0x100, 0x32, &effect->Velocity);
            effect->Rotation = rand() % 0x1000;
            effect->unk18 = rand() % 0x1000;
        }
        if (effect->AnimationFrame >= 9) {
            effect->Rotation = (u16)effect->Rotation + 0x80;
            effect->Velocity.vy = (u16)effect->Velocity.vy + 0x20;
        }
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x1A) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0A38(void) {
    SVECTOR rotation;
    SVECTOR offset;
    SVECTOR velocity;
    MATRIX matrix;
    s32 flag;
    Hari1000TargetData* effect;
    Hari1000Data* child;
    s16 i;
    s32 angle;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            rotation.vy = ratan2(effect->Pos.vx - effect->SourcePos.vx, effect->Pos.vz - effect->SourcePos.vz);
            rotation.vx = rotation.vz = 0;
            RotMatrixYXZ(&rotation, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            velocity.vx = (effect->Pos.vx - effect->SourcePos.vx) / 8;
            velocity.vy = (effect->Pos.vy - effect->SourcePos.vy) / 8;
            velocity.vz = (effect->Pos.vz - effect->SourcePos.vz) / 8;
            for (i = 0; i < 30; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B07A0)];
                angle = rand() & 0xFFF;
                offset.vx = (u32)((rcos(angle) * i) / 30 * 5) >> 6;
                offset.vy = (u32)((rsin(angle) * i) / 30 * 5) >> 6;
                offset.vz = rand() % (rcos((i << 10) / 30) / 6);
                offset.vz = (rand() & 1) ? offset.vz : -offset.vz;
                RotTransSV(&offset, &offset, &flag);
                child->Pos.vx = effect->SourcePos.vx + offset.vx;
                child->Pos.vy = effect->SourcePos.vy + offset.vy;
                child->Pos.vz = effect->SourcePos.vz + offset.vz;
                child->Velocity.vx = velocity.vx;
                child->Velocity.vy = velocity.vy;
                child->Velocity.vz = velocity.vz;
                child->unk18 = rotation.vy;
                child->Rotation = -0x400;
            }
        }
        if (effect->AnimationFrame == 8) {
            func_800D5774(effect->TargetIndex);
        }
        if ((u16)effect->AnimationFrame - 9U < 3) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B04D8)];
            BattleGetPartPosition(effect->TargetIndex, g_BattleModels[D_800FA6D4].boneIndices[0], &child->Pos);
            child->Pos.vx = (s16)(child->Pos.vx - 500) + rand() % 1000;
            child->Pos.vy = (s16)(child->Pos.vy - 500) + rand() % 1000;
            child->Pos.vz = (s16)(child->Pos.vz - 500) + rand() % 1000;
            child->Scale = 0x3000;
            child->DepthBias = -g_BattleModels[D_800FA6D4].collisionRadius;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 40) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0F04(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0A38)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

static void func_801B0FC4(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B046C);
    BattleSetLoadTimToVram(D_801B21DC, 0, 0, 0);
    BattleSetLoadTimToVram(D_801B119C, 0, 0, 0);
    BattleSetLoadTimToVram(D_801B321C, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0F04);
    func_800BBA84(0x63, callbackArg, 0x40);
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/hari1000", D_801B0000);

INCLUDE_RODATA("asm/us/magic/nonmatchings/hari1000", D_801B0020);
