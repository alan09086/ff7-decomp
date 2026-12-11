//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"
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
extern void* D_80163C74;
extern s16 D_801D7320;
s32 func_800C4FC8(s16 r, s16 g, s16 b);
extern Hari1000Data g_BattleEffectSlots[];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern s32 D_801D6F2C;
extern u16 D_801D732C[2];
extern s16 g_BattleDetachedCursor;
extern JinraiData g_BattleDetachedSlots[];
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
extern VECTOR D_801D7354;
extern ModelRenderDesc D_801D7364;
extern s32* D_801D7374[];
extern void* D_801EF498;
extern SVECTOR D_801D7384;
extern ModelRenderDesc D_801D738C;
extern MATRIX D_801D746C;
extern u8 D_801D7498[2][0xC000];
extern s32 D_801D2430[];
extern s32 D_801D2A34[];
extern s16 D_801D73E4;
extern s16 D_801D73F2[3];
extern SVECTOR D_801D73F8;
typedef struct {
    CVECTOR color;
    u16 frameIndex;
    s16 clutBias;
} SpriteRenderState;
extern SpriteRenderState D_801D734C;
extern s32 D_801D7164;
extern SpriteRenderDesc D_801D73B4;
extern ModelRenderDesc D_801D7330;
extern SVECTOR D_801D7340;
void func_801B2028(s32 targetMask, s32 callbackArg);
extern CVECTOR D_800F5B70;
extern u_long D_801B21F0[];
extern s16 D_801D748C;
extern SVECTOR D_801D7490;
extern SVECTOR D_801D739C;
extern ModelRenderDesc D_801D73A4;
extern SpriteRenderDesc D_801D73C0;
extern ModelRenderDesc D_801D73CC;
extern SVECTOR D_801D73DC;
extern VECTOR D_801D7458;
extern s32 D_801D61A8[];
extern s32 D_801D684C[];
extern SpriteRenderDesc D_801D7438;
extern s16 D_801D7400;
extern VECTOR D_801D7404;
extern ModelRenderDesc D_801D7414;
extern SpriteRenderDesc D_801D7424;
extern SVECTOR D_801D7430;
extern s16 D_801D7468;
extern s32 D_801D3038[];
extern s32 D_801D3FDC[];
extern s32 D_801D4F80[];
void BattleSpawnFloatingIconAt(void* arg0, s32 arg1, s32 arg2);
extern u16 D_801031EA;
s32 BattleDetachedRegister(void (*func)(void));
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0F24(void);
void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* matrix);
void func_801B1B3C(void);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B2028(targetMask, callbackArg); }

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
    D_801EF498 = D_801D7498[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B04C8(void) {
    Hari1000Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_80163C74 = func_800C4FC8(0, 0, D_801D7320);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x10) {
            D_801D7320 += 0xF;
        }
        if (effect->AnimationFrame >= 0x23) {
            D_801D7320 -= 0xF;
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
    D_801D732C[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D732C - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D6F2C) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0664(void) {
    MATRIX matrix;
    MATRIX rotation;
    s32 flag;
    Hari1000Data* effect;
    s32 fade;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = effect->AnimationFrame * 800 + 0x1000;
    RotMatrixYXZ(&D_801D7340, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    fade = effect->AnimationFrame << 8;
    D_801D7330.color = fade;
    D_801EF498 = func_800D29D4(&D_801D7330, g_cDb->unk70, 12, D_801EF498);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B07DC(void) {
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
    D_801D734C.frameIndex = effect->Kind;
    D_801D734C.color.cd = brightness == 8 ? 0x2C : 0x2E;
    D_801D734C.color.r = D_801D734C.color.g = D_801D734C.color.b = brightness << 4;
    desc = (SpriteRenderDesc*)((u8*)&D_801D734C - 4);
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

static void func_801B09F8(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rot;
    HadohoData* effect;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = rot.vy = 0;
    rot.vz = effect->Angle;
    RotMatrix(&rot, &matrix);
    ScaleMatrix(&matrix, &D_801D7354);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    fade = 0x80 - effect->AnimationFrame * 6;
    D_801D7364.color = fade;
    D_801D7364.model = D_801D7374[effect->Kind];
    D_801EF498 = func_800D29D4(&D_801D7364, g_cDb->unk70, 12, D_801EF498);
    if (D_80062D98 == 0) {
        effect->Pos.vy -= 200;
        effect->Angle += 0x100;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0B58(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    HadohoData* effect;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D7384, &matrix);
    MulMatrix0(&D_801D746C, &matrix, &matrix);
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
    D_801D738C.color = fade;
    D_801EF498 = func_800D29D4(&D_801D738C, g_cDb->unk70, 12, D_801EF498);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0CB4(void) {
    MATRIX matrix;
    MATRIX composed;
    VECTOR scale;
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame >= 3) {
        RotMatrixYXZ(&D_801D739C, &matrix);
        MulMatrix0(&D_801D746C, &matrix, &matrix);
        scale.vx = scale.vy = scale.vz = 0x4000 - effect->AnimationFrame * 400;
        ScaleMatrix(&matrix, &scale);
        matrix.t[0] = effect->Pos.vx;
        matrix.t[1] = effect->Pos.vy;
        matrix.t[2] = effect->Pos.vz;
        CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
        SetRotMatrix(&composed);
        SetTransMatrix(&composed);
        D_801D73A4.color = effect->AnimationFrame * 200;
        SetFarColor(0, 0, 0);
        D_801EF498 = func_800D29D4(&D_801D73A4, g_cDb->unk70, 12, D_801EF498);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0E38(void) {
    HadohoData* effect;

    effect = (HadohoData*)&g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x6000, 0);
    D_801D73B4.frameIndex = effect->AnimationFrame;
    D_80163C74 = func_800D4D90(&D_801D73B4, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D7164) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0F24(void) {
    MATRIX matrix;
    MATRIX composed;
    Hari1000Data* effect;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale = ((rsin(effect->AnimationFrame * 51) << 11) >> 16) * 0x80 + 0x1000;
    BattleSetBillboardMatrix(&effect->Pos, (s16)scale, 0);
    D_801D73C0.frameIndex = effect->AnimationFrame % 2;
    D_801EF498 = func_800D4D90(&D_801D73C0, (u_long**)&g_cDb->unk70, 12, D_801EF498);
    D_801D7458.vx = D_801D7458.vy = D_801D7458.vz = scale;
    D_801D73DC.vz = effect->AnimationFrame * 0x100;
    RotMatrixYXZ(&D_801D73DC, &matrix);
    MulMatrix0(&D_801D746C, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801D7458);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    D_801D73CC.model = D_801D61A8;
    SetFarColor(0, 0, 0);
    D_801EF498 = func_800D29D4(&D_801D73CC, g_cDb->unk70, 12, D_801EF498);
    D_801D73DC.vz = -effect->AnimationFrame * 0x100;
    RotMatrixYXZ(&D_801D73DC, &matrix);
    MulMatrix0(&D_801D746C, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801D7458);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    D_801D73CC.model = D_801D684C;
    D_801EF498 = func_800D29D4(&D_801D73CC, g_cDb->unk70, 12, D_801EF498);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 40) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B11F4(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    HadohoData* effect;
    ModelRenderDesc* desc;
    s32 fade;
    s16* color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D73F8, &matrix);
    MulMatrix0(&D_801D746C, &matrix, &matrix);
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
    color = D_801D73F2;
    desc = (ModelRenderDesc*)((u8*)color - 10);
    desc->model = D_801D2430;
    fade = 0x1000 - (D_801D73E4 << 8);
    color[0] = fade;
    D_801EF498 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EF498);
    desc->model = D_801D2A34;
    D_801EF498 = func_800D29D4(desc, g_cDb->unk70, 12, D_801EF498);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 13) {
            D_801D73E4--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B13E8(void) {
    MATRIX matrix;
    MATRIX composed;
    SVECTOR pos;
    Hari1000Data* effect;
    Hari1000Data* child;
    s32 flag;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D7430, &matrix);
    MulMatrix0(&D_801D746C, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801D7404);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    D_801D7414.color = D_801D7400 << 4;
    D_801D7414.model = D_801D3038;
    D_801EF498 = func_800D29D4(&D_801D7414, g_cDb->unk70, 12, D_801EF498);
    D_801D7414.model = D_801D3FDC;
    D_801EF498 = func_800D29D4(&D_801D7414, g_cDb->unk70, 12, D_801EF498);
    D_801D7414.model = D_801D4F80;
    D_801EF498 = func_800D29D4(&D_801D7414, g_cDb->unk70, 12, D_801EF498);
    BattleSetBillboardMatrix(&effect->Pos, 0x4000, 0);
    D_801D7424.color.r = D_801D7424.color.g = D_801D7424.color.b = D_801D7400 * 20;
    D_801D7424.frameIndex = effect->AnimationFrame % 2;
    D_801EF498 = func_800D4D90(&D_801D7424, (u_long**)&g_cDb->unk70, 12, D_801EF498);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        D_801D746C.t[0] = effect->Pos.vx;
        D_801D746C.t[1] = effect->Pos.vy;
        D_801D746C.t[2] = effect->Pos.vz;
        SetRotMatrix(&D_801D746C);
        SetTransMatrix(&D_801D746C);
        D_801D7468 = rand() % 4096;
        pos.vx = (u32)(rcos(D_801D7468) * 75) >> 8;
        pos.vy = (u32)(rsin(D_801D7468) * 75) >> 8;
        pos.vz = 0;
        RotTransSV(&pos, &pos, &flag);
        BattleSpawnFloatingIconAt(&pos, 0x44, 0);
        if ((effect->AnimationFrame & 1) == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0CB4)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
        }
        if (effect->Pos.vy < 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B07DC)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vz = effect->Pos.vz;
            child->Pos.vy = 0;
            D_801D7468 = rand() % 4096;
            child->Velocity.vx = (u32)(rcos(D_801D7468) * 15) >> 9;
            child->Velocity.vz = (u32)(rsin(D_801D7468) * 15) >> 9;
            child->Velocity.vy = -rand() % 300 - 50;
            child->DepthBias = rand() % 7;
            if (effect->AnimationFrame % 3 == 0) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B09F8)];
                child->Pos.vx = effect->Pos.vx + rand() % 4000 - 2000;
                child->Pos.vz = effect->Pos.vz + rand() % 4000 - 2000;
                child->Pos.vy = 0;
                child->DepthBias = rand() % 4;
            }
        }
        if (effect->AnimationFrame >= 13) {
            D_801D7400--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B19C4(void) {
    SVECTOR pos;
    s32 flag;
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D746C.t[0] = effect->Pos.vx;
    D_801D746C.t[1] = effect->Pos.vy;
    D_801D746C.t[2] = effect->Pos.vz;
    SetRotMatrix(&D_801D746C);
    SetTransMatrix(&D_801D746C);
    RotTransSV(&effect->Velocity, &pos, &flag);
    BattleSetBillboardMatrix(&pos, 0x2000, 0);
    D_801D7438.frameIndex = effect->AnimationFrame % 2;
    D_801EF498 = func_800D4D90(&D_801D7438, (u_long**)&g_cDb->unk70, 12, D_801EF498);
    if (D_80062D98 == 0) {
        effect->Velocity.vx += -effect->Velocity.vx / 4;
        effect->Velocity.vy += -effect->Velocity.vy / 4;
        effect->Velocity.vz -= 200;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 10) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1B3C(void) {
    SVECTOR in;
    SVECTOR rot;
    MATRIX matrix;
    s32 flag;
    Hari1000Data* effect;
    Hari1000Data* child;
    s16 i;
    s16 angle;
    u16* u16p;
    u16 t;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B58)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0F24)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0664)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            func_800BBA84(0x18B, effect->unk1E, 0x40);
        }
        if (effect->AnimationFrame < 16) {
            for (i = 0; i < 4; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B19C4)];
                child->Pos.vx = effect->Pos.vx;
                child->Pos.vy = effect->Pos.vy;
                child->Pos.vz = effect->Pos.vz;
                angle = rand() % 4096;
                child->Velocity.vx = (u32)(rcos(angle) * 125) >> 8;
                child->Velocity.vy = (u32)(rsin(angle) * 125) >> 8;
                child->Velocity.vz = 2000;
            }
        }
        if (effect->AnimationFrame == 20) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B11F4)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B13E8)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child->Velocity.vx = effect->Velocity.vx;
            child->Velocity.vy = effect->Velocity.vy;
            child->Velocity.vz = effect->Velocity.vz;
            func_800BBA84(0x176, effect->unk1E, 0x40);
        }
        if (effect->AnimationFrame == 20) {
            BattleEffectRegister(func_801B04C8);
        }
        if (effect->AnimationFrame == 54) {
            BattleFixedPointRampUpdateInit(0, 16);
        }
        if (effect->AnimationFrame >= 37 && effect->AnimationFrame < 44) {
            for (i = 0; i < 10; i++) {
                if ((D_801D748C >> i) & 1) {
                    // One pointer serves both slot arrays: Pos and Velocity here are the detached
                    // slot's SourcePos and Pos. A separate JinraiData* local compiles to 372 of 374.
                    child = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B0E38)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &child->Pos);
                    in.vy = 0x64;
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
                if ((D_801D748C >> i) & 1) {
                    func_800D5774(i);
                }
            }
            func_800BBA84(0xFA, -1, 0x40);
        }
        if (effect->AnimationFrame >= 21) {
            u16p = &D_801031EA;
            t = *u16p + 0x10;
            *u16p = t - (effect->AnimationFrame % 2) * 32;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 70) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B2028(s32 targetMask, s32 callbackArg) {
    VECTOR direction;
    SVECTOR delta;
    HadohoData* effect;

    BattleEffectRegister(func_801B045C);
    D_801D748C = targetMask;
    effect = (HadohoData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1B3C)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[15], &effect->Pos);
    func_801B0020(targetMask, &D_801D7490);
    direction.vx = delta.vx = D_801D7490.vx - effect->Pos.vx;
    direction.vy = delta.vy = D_801D7490.vy - effect->Pos.vy;
    direction.vz = delta.vz = D_801D7490.vz - effect->Pos.vz;
    BattleMatrixFromDirection(&delta, &D_801D746C);
    VectorNormal(&direction, &direction);
    effect->Velocity.vx = (u32)(direction.vx * 75) >> 9;
    effect->Velocity.vy = (u32)(direction.vy * 75) >> 9;
    effect->Velocity.vz = (u32)(direction.vz * 75) >> 9;
    effect->CallbackArg = callbackArg;
    BattleSetLoadTimToVram(D_801B21F0, 0, 0, 0);
    D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
    BattleFixedPointRampUpdateInit(0x1000, 16);
}
