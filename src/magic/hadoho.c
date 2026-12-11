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
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern s32 D_801D5174;
extern u16 D_801D553C[2];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Angle;
    /* 0x16 */ s16 Kind;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 Rotation;
    /* 0x1C */ s16 FrameIndex;
    /* 0x1E */ s16 CallbackArg;
} HadohoData;

typedef struct {
    CVECTOR color;
    u16 frameIndex;
    s16 clutBias;
} SpriteRenderState;

extern SpriteRenderState D_801D5544;
extern u8 D_801D5648[2][0xC000];
extern void* D_801ED648;
extern HadohoData g_BattleEffectSlots[];
extern HadohoData g_BattleDetachedSlots[];
extern s16 g_BattleDetachedCursor;
extern void* D_80163C74;
extern u16 D_801D55B4[4];
extern s32 D_801D53AC;
extern SVECTOR D_801D557C;
extern MATRIX D_801D561C;
extern s16 D_801D558E[3];
extern VECTOR D_801D554C;
extern s16 D_801D5566[3];
extern s32* D_801D556C[];
extern SVECTOR D_801D5594;
extern s16 D_801D55A6[3];
extern SVECTOR D_801D55D8;
extern s16 D_801D55D2[3];
extern s16 D_801D55C4;
extern s32 D_801D1C40[];
extern s32 D_801D2244[];

extern s16 D_801031EA[1];
void func_800BBA84(u16 sound, s32 actor, s32 parameter);

extern s16 D_801D563C;
extern SVECTOR D_801D5640;
extern u_long D_801B1B40[];
extern CVECTOR D_800F5B70;
void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* matrix);
void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_801B1598(void);
void func_801B1978(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B1978(targetMask, callbackArg); }

static void func_801B0020(s16 targetMask, SVECTOR* center) {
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

static void func_801B01CC(s32 base, s16 range, SVECTOR* out) {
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

static void func_801B02FC(SVECTOR* pos, SVECTOR* rot, s16 scale, s32 depthBias) {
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

static void func_801B045C(void) {
    HadohoData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801ED648 = D_801D5648[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void* func_800C4FC8(s16 r, s32 g, s32 b);
extern u16 D_801D5530;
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
extern u16 D_801D55C0[2];
extern s32 D_801D2848[];
extern s32 D_801D37EC[];
extern s32 D_801D4790[];
extern s16 D_801D55E0;
extern VECTOR D_801D55E4;
extern s16 D_801D55FE[3];
extern SpriteRenderState D_801D5608;
extern SVECTOR D_801D5610;
extern s16 D_801D5618;

void func_801B04C8(void) {
    HadohoData* effect;
    s16 offset;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    offset = D_801D5530;
    D_80163C74 = func_800C4FC8(offset, offset >> 1, 0);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x10) {
            D_801D5530 += 0xF;
        }
        if (effect->AnimationFrame >= 0x23) {
            D_801D5530 -= 0xF;
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x32) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B05B0(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2800, 0);
    D_801D553C[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D553C - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D5174) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B066C(void) {
    MATRIX rotation;
    MATRIX matrix;
    SVECTOR rot;
    s32 flag;
    HadohoData* effect;
    SpriteRenderDesc* desc;
    s16 brightness;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    brightness = 8;
    if (effect->AnimationFrame >= 12) {
        brightness = 20 - effect->AnimationFrame;
    }
    rot.vx = rot.vy = 0;
    rot.vz = effect->Angle;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x2000;
    RotMatrixYXZ(&rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D5544.frameIndex = effect->Kind;
    D_801D5544.color.cd = brightness == 8 ? 0x2C : 0x2E;
    D_801D5544.color.r = D_801D5544.color.g = D_801D5544.color.b = brightness << 4;
    desc = (SpriteRenderDesc*)((u8*)&D_801D5544 - 4);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        if (effect->Pos.vy > 0) {
            effect->Pos.vy = 0;
            effect->Velocity.vy *= -1;
        }
        effect->Velocity.vy += 20;
        effect->Angle += 0x200;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0888(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rot;
    HadohoData* effect;
    ModelRenderDesc* desc;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = rot.vy = 0;
    rot.vz = effect->Angle;
    RotMatrix(&rot, &matrix);
    ScaleMatrix(&matrix, &D_801D554C);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    fade = 0x80 - effect->AnimationFrame * 6;
    D_801D5566[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801D5566 - 10);
    desc->model = D_801D556C[effect->Kind];
    D_801ED648 = func_800D29D4(desc, g_cDb->unk70, 12, D_801ED648);
    if (D_80062D98 == 0) {
        effect->Pos.vy -= 200;
        effect->Angle += 0x100;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B09E8(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    HadohoData* effect;
    ModelRenderDesc* desc;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D557C, &matrix);
    MulMatrix0(&D_801D561C, &matrix, &matrix);
    scale.vx = scale.vy = scale.vz = effect->AnimationFrame * 1500;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    fade = effect->AnimationFrame << 8;
    D_801D558E[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801D558E - 10);
    D_801ED648 = func_800D29D4(desc, g_cDb->unk70, 12, D_801ED648);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0B44(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    HadohoData* effect;
    ModelRenderDesc* desc;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame >= 3) {
        RotMatrixYXZ(&D_801D5594, &matrix);
        MulMatrix0(&D_801D561C, &matrix, &matrix);
        scale.vx = scale.vy = scale.vz = 0x4000 - effect->AnimationFrame * 400;
        ScaleMatrix(&matrix, &scale);
        matrix.t[0] = effect->Pos.vx;
        matrix.t[1] = effect->Pos.vy;
        matrix.t[2] = effect->Pos.vz;
        CompMatrix(&g_BattleWorldView.m, &matrix, &view);
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        SetFarColor(0, 0, 0);
        fade = effect->AnimationFrame * 200;
        D_801D55A6[0] = fade;
        desc = (ModelRenderDesc*)((u8*)D_801D55A6 - 10);
        D_801ED648 = func_800D29D4(desc, g_cDb->unk70, 12, D_801ED648);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0CC8(void) {
    HadohoData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x4000, 0);
    D_801D55B4[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D55B4 - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D53AC) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0DB4(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;
    s16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale = rsin(effect->AnimationFrame * 51) << 11 >> 16;
    scale = (scale << 7) + 0x1000;
    BattleSetBillboardMatrix(&effect->Pos, scale, 0);
    D_801D55C0[0] = effect->AnimationFrame % 2;
    desc = (SpriteRenderDesc*)((u8*)D_801D55C0 - 8);
    D_801ED648 = func_800D4D90(desc, g_cDb->unk70, 12, D_801ED648);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 40) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0EB4(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    HadohoData* effect;
    ModelRenderDesc* desc;
    s32 fade;
    s16* color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D55D8, &matrix);
    MulMatrix0(&D_801D561C, &matrix, &matrix);
    scale.vx = scale.vz = 0x4000 - effect->AnimationFrame * 300;
    scale.vy = effect->AnimationFrame * 900;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    color = D_801D55D2;
    desc = (ModelRenderDesc*)((u8*)color - 10);
    desc->model = D_801D1C40;
    fade = 0x1000 - (D_801D55C4 << 8);
    color[0] = fade;
    D_801ED648 = func_800D29D4(desc, g_cDb->unk70, 12, D_801ED648);
    desc->model = D_801D2244;
    D_801ED648 = func_800D29D4(desc, g_cDb->unk70, 12, D_801ED648);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 13) {
            D_801D55C4--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B10A8(void) {
    MATRIX matrix;
    MATRIX view;
    HadohoData* effect;
    HadohoData* particle;
    ModelRenderDesc* desc;
    SpriteRenderDesc* sprite;
    CVECTOR* tint;
    s16* color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D5610, &matrix);
    MulMatrix0(&D_801D561C, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801D55E4);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    color = D_801D55FE;
    desc = (ModelRenderDesc*)((u8*)color - 10);
    desc->model = D_801D2848;
    color[0] = D_801D55E0 << 4;
    D_801ED648 = func_800D29D4(desc, g_cDb->unk70, 12, D_801ED648);
    desc->model = D_801D37EC;
    D_801ED648 = func_800D29D4(desc, g_cDb->unk70, 12, D_801ED648);
    desc->model = D_801D4790;
    D_801ED648 = func_800D29D4(desc, g_cDb->unk70, 12, D_801ED648);
    BattleSetBillboardMatrix(&effect->Pos, 0x4000, 0);
    tint = &D_801D5608.color;
    sprite = (SpriteRenderDesc*)((u8*)tint - 4);
    tint->r = tint->g = tint->b = D_801D55E0 * 20;
    D_801D5608.frameIndex = effect->AnimationFrame % 2;
    D_801ED648 = func_800D4D90(sprite, g_cDb->unk70, 12, D_801ED648);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        if (!(effect->AnimationFrame & 1)) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B44)];
            particle->Pos.vx = effect->Pos.vx;
            particle->Pos.vy = effect->Pos.vy;
            particle->Pos.vz = effect->Pos.vz;
        }
        if (effect->Pos.vy < 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B066C)];
            particle->Pos.vx = effect->Pos.vx;
            particle->Pos.vz = effect->Pos.vz;
            particle->Pos.vy = 0;
            D_801D5618 = rand() % 4096;
            particle->Velocity.vx = (rcos(D_801D5618) * 15U) >> 9;
            particle->Velocity.vz = (rsin(D_801D5618) * 15U) >> 9;
            particle->Velocity.vy = -rand() % 300 - 50;
            particle->Kind = rand() % 7;
            if ((s16)(effect->AnimationFrame % 3) == 0) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0888)];
                particle->Pos.vx = effect->Pos.vx + rand() % 4000 - 2000;
                particle->Pos.vz = effect->Pos.vz + rand() % 4000 - 2000;
                particle->Pos.vy = 0;
                particle->Kind = rand() % 4;
            }
        }
        if (effect->AnimationFrame >= 13) {
            D_801D55E0--;
        }
        if (++effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1598(void) {
    SVECTOR offset;
    SVECTOR rotation;
    MATRIX matrix;
    s32 flag;
    HadohoData* effect;
    HadohoData* child;
    s16 i;
    s16 cameraHeight;
    s16* camera;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B09E8)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0DB4)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            func_800BBA84(0x174, effect->CallbackArg, 0x40);
        }
        if (effect->AnimationFrame == 20) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0EB4)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B10A8)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child->Velocity.vx = effect->Velocity.vx;
            child->Velocity.vy = effect->Velocity.vy;
            child->Velocity.vz = effect->Velocity.vz;
            func_800BBA84(0x176, effect->CallbackArg, 0x40);
            if (effect->AnimationFrame == 20) {
                BattleEffectRegister(func_801B04C8);
            }
        }
        if (effect->AnimationFrame == 54) {
            BattleFixedPointRampUpdateInit(0, 16);
        }
        if ((u32)((u16)effect->AnimationFrame - 37) < 7) {
            for (i = 0; i < 10; i++) {
                if ((D_801D563C >> i) & 1) {
                    child = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B0CC8)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &child->Pos);
                    offset.vy = 80;
                    offset.vx = offset.vz = 0;
                    rotation.vx = rand() % 4096;
                    rotation.vz = rand() % 4096;
                    rotation.vy = 0;
                    RotMatrixYXZ(&rotation, &matrix);
                    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                    SetRotMatrix(&matrix);
                    SetTransMatrix(&matrix);
                    RotTransSV(&offset, &child->Velocity, &flag);
                }
            }
        }
        if (effect->AnimationFrame == 40) {
            for (i = 0; i < 10; i++) {
                if ((D_801D563C >> i) & 1) {
                    func_800D5774(i);
                }
            }
            func_800BBA84(0xFA, -1, 0x40);
        }
        if (effect->AnimationFrame > 20) {
            camera = D_801031EA;
            cameraHeight = (u16)*camera + 16;
            cameraHeight -= (s16)(effect->AnimationFrame % 2) * 32;
            *camera = cameraHeight;
        }
        if (++effect->AnimationFrame == 75) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1978(s32 targetMask, s32 callbackArg) {
    VECTOR direction;
    SVECTOR delta;
    HadohoData* effect;

    BattleEffectRegister(func_801B045C);
    D_801D563C = targetMask;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1598)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->Pos);
    func_801B0020(targetMask, &D_801D5640);
    direction.vx = delta.vx = D_801D5640.vx - effect->Pos.vx;
    direction.vy = delta.vy = D_801D5640.vy - effect->Pos.vy;
    direction.vz = delta.vz = D_801D5640.vz - effect->Pos.vz;
    BattleMatrixFromDirection(&delta, &D_801D561C);
    VectorNormal(&direction, &direction);
    effect->Velocity.vx = (u32)(direction.vx * 75) >> 9;
    effect->Velocity.vy = (u32)(direction.vy * 75) >> 9;
    effect->Velocity.vz = (u32)(direction.vz * 75) >> 9;
    effect->CallbackArg = callbackArg;
    BattleSetLoadTimToVram(D_801B1B40, 0, 0, 0);
    D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
    BattleFixedPointRampUpdateInit(0x1000, 16);
}
