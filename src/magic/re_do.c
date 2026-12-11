//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

extern s16 D_801D56D0;
extern VECTOR D_801D56D4;
extern s16 D_801D56EE[3];
extern SVECTOR D_801D5700;
extern s16 D_801D5708;
extern s32 D_801D2810[];
extern s32 D_801D37B4[];
extern s32 D_801D4758[];

typedef struct {
    CVECTOR color;
    u16 frameIndex;
    s16 clutBias;
} SpriteRenderState;
extern SpriteRenderState D_801D5634;
extern SpriteRenderState D_801D56F8;

extern s32 D_801D1C08[];
extern s32 D_801D220C[];
extern s16 D_801D56B4;
extern s16 D_801D56C2[3];
extern SVECTOR D_801D56C8;

extern s32 D_801D549C;
extern u16 D_801D56A4[4];

extern SVECTOR D_801D5684;
extern s16 D_801D5696[3];

extern SVECTOR D_801D566C;
extern s16 D_801D567E[3];
extern MATRIX D_801D570C;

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
    /* 0x1E */ s16 unk1E;
} HadohoData;
extern VECTOR D_801D563C;
extern s16 D_801D5656[3];
extern s32* D_801D565C[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern s32 D_801D5264;
extern u16 D_801D562C[2];
extern void* D_80163C74;
extern JinraiData g_BattleDetachedSlots[];
extern s16 g_BattleDetachedCursor;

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
extern u8 D_801D5738[2][0xC000];
extern void* D_801ED738;
extern Hari1000Data g_BattleEffectSlots[];

void func_801B1A54(s32 targetMask, s32 arg1);

static void func_801B0000(s32 targetMask, s32 arg1) { func_801B1A54(targetMask, arg1); }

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
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801ED738 = D_801D5738[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

s32 func_800C4FC8(s16 r, s16 g, s16 b);
extern s16 D_801D5620;

void func_801B04C8(void) {
    Hari1000Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_80163C74 = func_800C4FC8(0, 0, D_801D5620);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x10) {
            D_801D5620 += 0xF;
        }
        if (effect->AnimationFrame >= 0x23) {
            D_801D5620 -= 0xF;
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x32) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B05A8(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2800, 0);
    D_801D562C[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D562C - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D5264) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0664(void) {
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
    D_801D5634.frameIndex = effect->Kind;
    D_801D5634.color.cd = brightness == 8 ? 0x2C : 0x2E;
    D_801D5634.color.r = D_801D5634.color.g = D_801D5634.color.b = brightness << 4;
    desc = (SpriteRenderDesc*)((u8*)&D_801D5634 - 4);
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

static void func_801B0880(void) {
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
    ScaleMatrix(&matrix, &D_801D563C);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    fade = 0x80 - effect->AnimationFrame * 6;
    D_801D5656[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801D5656 - 10);
    desc->model = D_801D565C[effect->Kind];
    D_801ED738 = func_800D29D4(desc, g_cDb->unk70, 12, D_801ED738);
    if (D_80062D98 == 0) {
        effect->Pos.vy -= 200;
        effect->Angle += 0x100;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B09E0(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    HadohoData* effect;
    ModelRenderDesc* desc;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D566C, &matrix);
    MulMatrix0(&D_801D570C, &matrix, &matrix);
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
    D_801D567E[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801D567E - 10);
    D_801ED738 = func_800D29D4(desc, g_cDb->unk70, 12, D_801ED738);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0B3C(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    HadohoData* effect;
    ModelRenderDesc* desc;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame >= 3) {
        RotMatrixYXZ(&D_801D5684, &matrix);
        MulMatrix0(&D_801D570C, &matrix, &matrix);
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
        D_801D5696[0] = fade;
        desc = (ModelRenderDesc*)((u8*)D_801D5696 - 10);
        D_801ED738 = func_800D29D4(desc, g_cDb->unk70, 12, D_801ED738);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0CC0(void) {
    HadohoData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x4000, 0);
    D_801D56A4[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D56A4 - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D549C) {
            effect->StartFrame = -1;
        }
    }
}

extern s16 D_801D56B0;

void func_801B0DAC(void) {
    Hari1000Data* effect;
    s16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(
        &effect->Pos, (s16)((rsin(effect->AnimationFrame * 0x33) << 11 >> 16) * 128 + 0x1000), -0x1F4);
    frameSlot = &D_801D56B0;
    *frameSlot = effect->AnimationFrame % 2;
    D_801ED738 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 12, D_801ED738);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x28) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0EAC(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    HadohoData* effect;
    ModelRenderDesc* desc;
    s32 fade;
    s16* color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D56C8, &matrix);
    MulMatrix0(&D_801D570C, &matrix, &matrix);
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
    color = D_801D56C2;
    desc = (ModelRenderDesc*)((u8*)color - 10);
    desc->model = D_801D1C08;
    fade = 0x1000 - (D_801D56B4 << 8);
    color[0] = fade;
    D_801ED738 = func_800D29D4(desc, g_cDb->unk70, 12, D_801ED738);
    desc->model = D_801D220C;
    D_801ED738 = func_800D29D4(desc, g_cDb->unk70, 12, D_801ED738);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 13) {
            D_801D56B4--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B10A0(void) {
    MATRIX matrix;
    MATRIX view;
    HadohoData* effect;
    HadohoData* particle;
    ModelRenderDesc* desc;
    SpriteRenderDesc* sprite;
    CVECTOR* tint;
    s16* color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D5700, &matrix);
    MulMatrix0(&D_801D570C, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801D56D4);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    color = D_801D56EE;
    desc = (ModelRenderDesc*)((u8*)color - 10);
    desc->model = D_801D2810;
    color[0] = D_801D56D0 << 4;
    D_801ED738 = func_800D29D4(desc, g_cDb->unk70, 12, D_801ED738);
    desc->model = D_801D37B4;
    D_801ED738 = func_800D29D4(desc, g_cDb->unk70, 12, D_801ED738);
    desc->model = D_801D4758;
    D_801ED738 = func_800D29D4(desc, g_cDb->unk70, 12, D_801ED738);
    BattleSetBillboardMatrix(&effect->Pos, 0x4000, 0);
    tint = &D_801D56F8.color;
    sprite = (SpriteRenderDesc*)((u8*)tint - 4);
    tint->r = tint->g = tint->b = D_801D56D0 * 20;
    D_801D56F8.frameIndex = effect->AnimationFrame % 2;
    D_801ED738 = func_800D4D90(sprite, g_cDb->unk70, 12, D_801ED738);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        if (!(effect->AnimationFrame & 1)) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B3C)];
            particle->Pos.vx = effect->Pos.vx;
            particle->Pos.vy = effect->Pos.vy;
            particle->Pos.vz = effect->Pos.vz;
        }
        if (effect->Pos.vy < 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0664)];
            particle->Pos.vx = effect->Pos.vx;
            particle->Pos.vz = effect->Pos.vz;
            particle->Pos.vy = 0;
            D_801D5708 = rand() % 4096;
            particle->Velocity.vx = (rcos(D_801D5708) * 15U) >> 9;
            particle->Velocity.vz = (rsin(D_801D5708) * 15U) >> 9;
            particle->Velocity.vy = -rand() % 300 - 50;
            particle->Kind = rand() % 7;
            if ((s16)(effect->AnimationFrame % 3) == 0) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0880)];
                particle->Pos.vx = effect->Pos.vx + rand() % 4000 - 2000;
                particle->Pos.vz = effect->Pos.vz + rand() % 4000 - 2000;
                particle->Pos.vy = 0;
                particle->Kind = rand() % 4;
            }
        }
        if (effect->AnimationFrame >= 13) {
            D_801D56D0--;
        }
        if (++effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

extern s16 D_801D572C;
extern SVECTOR D_801D5730;
extern u16 D_801031EA;
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);

void func_801B1590(void) {
    SVECTOR in;
    SVECTOR rot;
    MATRIX matrix;
    s32 flag;
    Hari1000Data* effect;
    Hari1000Data* child;
    s16 i;
    u16* cameraAngle;
    u16 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 4) {
            BattleGetPartPosition(effect->unk1E, g_BattleModels[effect->unk1E].boneIndices[8], &effect->Pos);
            in.vx = D_801D5730.vx - effect->Pos.vx;
            in.vy = D_801D5730.vy - effect->Pos.vy;
            in.vz = D_801D5730.vz - effect->Pos.vz;
            BattleMatrixFromDirection(&in, &D_801D570C);
            VectorNormalSS(&in, &in);
            effect->Velocity.vx = in.vx * 75 >> 9;
            effect->Velocity.vy = in.vy * 75 >> 9;
            effect->Velocity.vz = in.vz * 75 >> 9;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B09E0)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0DAC)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            func_800BBA84(0x174, effect->unk1E, 0x40);
        }
        if (effect->AnimationFrame == 20) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0EAC)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B10A0)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child->Velocity.vx = effect->Velocity.vx;
            child->Velocity.vy = effect->Velocity.vy;
            child->Velocity.vz = effect->Velocity.vz;
            func_800BBA84(0x164, effect->unk1E, 0x40);
        }
        if (effect->AnimationFrame == 20) {
            BattleEffectRegister(func_801B04C8);
        }
        if (effect->AnimationFrame == 54) {
            BattleFixedPointRampUpdateInit(0, 16);
        }
        if (effect->AnimationFrame >= 37 && effect->AnimationFrame < 44) {
            for (i = 0; i < 10; i++) {
                if ((D_801D572C >> i) & 1) {
                    child = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B0CC0)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &child->Pos);
                    in.vy = 0x50;
                    in.vz = 0;
                    in.vx = 0;
                    rot.vx = rand() % 4096;
                    rot.vz = rand() % 4096;
                    rot.vy = 0;
                    RotMatrixYXZ(&rot, &matrix);
                    matrix.t[2] = 0;
                    matrix.t[1] = 0;
                    matrix.t[0] = 0;
                    SetRotMatrix(&matrix);
                    SetTransMatrix(&matrix);
                    RotTransSV(&in, &child->Velocity, &flag);
                }
            }
        }
        if (effect->AnimationFrame == 40) {
            for (i = 0; i < 10; i++) {
                if ((D_801D572C >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        if (effect->AnimationFrame >= 21) {
            cameraAngle = &D_801031EA;
            angle = *cameraAngle + 0x10;
            *cameraAngle = angle - (effect->AnimationFrame % 2) * 32;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 70) {
            effect->StartFrame = -1;
        }
    }
}

extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B1B08[];

void func_801B1A54(s32 targetMask, s32 arg1) {
    s32 unused[6]; // 24 bytes of frame that the function never uses

    BattleEffectRegister(func_801B045C);
    D_801D572C = targetMask;
    g_BattleEffectSlots[BattleEffectRegister(func_801B1590)].unk1E = arg1;
    func_801B0020(targetMask, &D_801D5730);
    BattleSetLoadTimToVram(D_801B1B08, 0, 0, 0);
    D_800F5B72 = 0;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    BattleFixedPointRampUpdateInit(0x1000, 0x10);
}
