//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR unkC;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 SpriteIndex;
    /* 0x1C */ char pad1C[4];
} ScopeData; // size:0x20

extern SVECTOR D_801BD938;
s32 func_801B06D0(void);
extern SpriteAnim D_801BD720;
extern SpriteAnim D_801BD7E8;
extern SpriteRenderDesc D_801BD910;

extern ScopeData g_BattleEffectSlots[];
extern void* D_801D5964;
extern u8 D_801BD964[2][0xC000];

static void func_801B0028(s16 targetMask, SVECTOR* center) {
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

static void func_801B01D4(s32 base, s16 range, SVECTOR* out) {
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

static void func_801B0304(SVECTOR* pos, SVECTOR* rot, s16 scale, s32 depthBias) {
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

static void func_801B0464(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D5964 = D_801BD964[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B04D0(SVECTOR* pos, SVECTOR* rot, s16 scale) {
    MATRIX rotation;
    MATRIX matrix = {0};
    VECTOR translation;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = scale;
    MulMatrix(&matrix, &g_BattleWorldView.m);
    RotMatrixYXZ(rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
}

void func_801B05B4(void) {
    SpriteAnim* frames[2] = {&D_801BD720, &D_801BD7E8};
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2400, 0);
    D_801BD910.frames = frames[effect->SpriteIndex];
    D_801BD910.frameIndex = effect->AnimationFrame;
    D_801D5964 = func_800D4D90(&D_801BD910, g_cDb->unk70, 12, D_801D5964);
    if (D_80062D98 == 0) {
        if (++effect->AnimationFrame >= frames[effect->SpriteIndex]->frameCount) {
            if (effect->SpriteIndex == 0) {
                effect->SpriteIndex = 1;
                effect->AnimationFrame = 0;
            } else {
                effect->StartFrame = -1;
            }
        }
    }
}

extern MATRIX D_801BD940;
extern s16 D_801BD91C;
extern ModelRenderDesc D_801BD920;
extern s32 D_801BCE38[];
extern s32 D_801BD21C[];

s32 func_801B06D0(void) {
    MATRIX matrix;
    MATRIX unused;
    SVECTOR rotation;
    SVECTOR spriteRotation;
    SVECTOR offset;
    VECTOR scale;
    s32 flag;
    ScopeData* effect;
    ScopeData* sprite;
    s16 direction;
    s16* color;
    ModelRenderDesc* desc;
    s32* model;
    s32 intensity;
    s32 width;
    s32 alternate;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    direction = ((effect->unk16 >> 1) << 1) - 1;
    spriteRotation.vx = rotation.vx = (rsin(effect->AnimationFrame << 8) / 40) * direction;
    spriteRotation.vy = rotation.vy = (rsin(effect->AnimationFrame << 7) >> 4) * direction;
    spriteRotation.vz = rotation.vz = 0;
    rotation.vx -= 0x400;
    RotMatrixYXZ(&rotation, &matrix);
    MulMatrix0(&D_801BD940, &matrix, &matrix);
    scale.vy = effect->unk14;
    width = 0x4000;
    if (!(effect->unk16 & 1)) {
        width = 0x3000;
    }
    scale.vx = scale.vz = width;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    desc = &D_801BD920;
    model = D_801BCE38;
    alternate = effect->unk16 & 1;
    if (!alternate) {
        model = D_801BD21C;
    }
    color = &desc->color;
    desc->model = model;
    if (!(effect->unk16 & 1)) {
        intensity = 0x1000 - (D_801BD91C << 5);
    } else {
        intensity = 0x1000 - D_801BD91C * 24;
    }
    *color = intensity;
    D_801D5964 = func_800D29D4(&D_801BD920, g_cDb->unk70, 12, D_801D5964);
    if (D_80062D98 == 0) {
        if (!(effect->unk16 & 1)) {
            sprite = &g_BattleEffectSlots[BattleEffectRegister(func_801B05B4)];
            sprite->Pos.vx = effect->Pos.vx;
            sprite->Pos.vy = effect->Pos.vy;
            sprite->Pos.vz = effect->Pos.vz;
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = effect->unk18;
            RotMatrixYXZ(&spriteRotation, &matrix);
            MulMatrix0(&D_801BD940, &matrix, &matrix);
            matrix.t[0] = sprite->Pos.vx;
            matrix.t[1] = sprite->Pos.vy;
            matrix.t[2] = sprite->Pos.vz;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&offset, &sprite->Pos, &flag);
            sprite->unkC.vx = 0;
            sprite->unkC.vy = effect->unkC.vy;
            sprite->unkC.vz = 0;
            sprite->SpriteIndex = 0;
        }
        if (effect->AnimationFrame < 8) {
            D_801BD91C++;
        }
        if (effect->AnimationFrame >= 25) {
            D_801BD91C--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 32) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0A48(void) {
    s32 unused[12]; // 48 bytes of frame that the function never uses
    ScopeData* effect;
    ScopeData* slot;
    s16 deltaX;
    s16 deltaY;
    s16 deltaZ;
    s16 distance;
    s16 count;
    s16 frame;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            deltaX = (u16)effect->unkC.vx - (u16)effect->Pos.vx;
            D_801BD938.vx = deltaX;
            deltaY = (u16)effect->unkC.vy - (u16)effect->Pos.vy;
            D_801BD938.vy = deltaY;
            deltaZ = (u16)effect->unkC.vz - (u16)effect->Pos.vz;
            D_801BD938.vz = deltaZ;
            distance = SquareRoot0((deltaX * deltaX) + (deltaY * deltaY) + (deltaZ * deltaZ));
            for (count = 0; count < 4; count++) {
                slot = &g_BattleEffectSlots[BattleEffectRegister((void (*)(void))func_801B06D0)];
                slot->Pos.vx = (u16)effect->Pos.vx;
                slot->Pos.vy = (u16)effect->Pos.vy;
                slot->Pos.vz = (u16)effect->Pos.vz;
                angle = ratan2(effect->unkC.vx - effect->Pos.vx, effect->unkC.vz - effect->Pos.vz);
                slot->unk16 = count;
                slot->unkC.vy = (s16)angle;
                slot->unk18 = distance;
                slot->unk14 = (slot->unk18 * 0x1500) / 2800;
            }
        }
        if (effect->AnimationFrame == 0x20) {
            for (count = 0; count < 10; count++) {
                if ((g_BattleCurrentTargetMask >> count) & 1) {
                    func_800D5774(count);
                }
            }
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x28) {
            effect->StartFrame = -1;
            BattleFixedPointRampUpdateInit(0, 10);
        }
    }
}

void func_801B0A48(void);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* m);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B0DD8[];
extern MATRIX D_801BD940;
extern s16 D_801BD960;

void func_801B0C94(s32 arg0, s32 arg1) {
    SVECTOR direction;
    ScopeData* effect;

    BattleSetLoadTimToVram(D_801B0DD8, 0, 0, 0);
    BattleEffectRegister(func_801B0464);
    D_801BD960 = arg0;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0A48)];
    BattleGetPartPosition(arg1, g_BattleModels[arg1].boneIndices[9], &effect->Pos);
    func_801B0028(arg0, &effect->unkC);
    direction.vx = (u16)effect->unkC.vx - (u16)effect->Pos.vx;
    direction.vy = (u16)effect->unkC.vy - (u16)effect->Pos.vy;
    direction.vz = (u16)effect->unkC.vz - (u16)effect->Pos.vz;
    BattleMatrixFromDirection(&direction, &D_801BD940);
    D_800F5B72 = 0;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    BattleFixedPointRampUpdateInit(0x400, 0xA);
    func_800BBA84(0x62, arg1, 0x40);
}
