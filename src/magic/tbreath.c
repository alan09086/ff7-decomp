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
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Rot;
    /* 0x14 */ s16 Rotation;
    /* 0x16 */ s16 SpriteIndex;
    /* 0x18 */ char pad18[8];
} TbreathData;
extern void* D_801D715C[2];
extern s16 D_801D7178;
extern void* D_80163C74;
extern VECTOR D_801D72B0;
extern s16 D_801D7252[1];
extern s32* D_801D7258[];
extern u16 D_801D7270[2];
extern void* D_801E72D0;
extern s32 D_801D69C4;
extern u16 D_801D7244[2];
extern JinraiData g_BattleEffectSlots[];
extern TbreathData g_BattleDetachedSlots[];
extern s16 g_BattleDetachedCursor;
extern u16 D_801D71A0[2];
extern u16 D_801D716C[2];
extern SpriteAnim* D_801D7170[];
extern SpriteAnim* D_801D71A4[];
extern u16 D_801D71AC[];
extern s32 D_801D1AB4[];
extern s32 D_801D1CA8[];
extern s16 D_801D727E[3];
extern SVECTOR D_801D7284;
extern VECTOR D_801D72C0;

void func_801B0A2C(void);
void func_801B10E4(void);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
extern s16 D_801E72D4;
void BattleFixedPointRampUpdateInit(s32 rampIndex, s32 rampFrames);
extern s32 D_801D728C;
extern VECTOR D_801D7290;
extern s16 D_801D7186[1];
extern SpriteRenderDesc D_801D718C;
extern s32 D_801D6498[];
extern s32 D_801D673C[];

void func_801B1840(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B1840(targetMask, callbackArg); }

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
    JinraiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E72D0 = D_801D715C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B04C0(void) {
    MATRIX rotation;
    MATRIX matrix;
    SVECTOR pos;
    s32 flag;
    TbreathData* effect;
    SpriteRenderDesc* desc;
    s16 i;

    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x3000;
    RotMatrixYXZ(&effect->Rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D716C[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D716C - 8);
    desc->frames = D_801D7170[effect->SpriteIndex];
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D7170[effect->SpriteIndex]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B063C(void) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_80163C74 = (void*)func_800C4FC8(0, 0, D_801D7178);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 16) {
            D_801D7178 += 15;
        }
        if (effect->AnimationFrame > 16) {
            D_801D7178 -= 15;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 32) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B071C(void) {
    MATRIX rotation;
    MATRIX view;
    SVECTOR angles;
    JinraiData* effect;
    ModelRenderDesc* desc;
    s16* color;
    s32 shade;
    u16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame >= 20) {
        shade = 28 - effect->AnimationFrame;
    } else {
        shade = 8;
    }
    angles.vz = 0;
    angles.vx = 0;
    D_801D728C = shade;
    angles.vy = (u16)effect->AnimationFrame << 6;
    RotMatrixYXZ(&angles, &rotation);
    D_801D7290.vx = D_801D7290.vy = D_801D7290.vz = effect->AnimationFrame * 600;
    ScaleMatrix(&rotation, &D_801D7290);
    rotation.t[0] = effect->SourcePos.vx;
    rotation.t[1] = effect->SourcePos.vy;
    rotation.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    color = D_801D7186;
    desc = (ModelRenderDesc*)((u8*)color - 10);
    desc->model = D_801D6498;
    *color = D_801D728C * 16;
    D_801E72D0 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E72D0);
    desc->model = D_801D673C;
    D_801E72D0 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E72D0);
    frame = effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->SourcePos, (s16)((((s16)frame % 2) << 16 >> 6) + 0x1000), 0);
    D_801E72D0 = func_800D4D90(&D_801D718C, g_cDb->unk70, 12, D_801E72D0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 28) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0948(void) {
    TbreathData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801D71A0[0] = D_801D71AC[effect->AnimationFrame];
    desc = (SpriteRenderDesc*)((u8*)D_801D71A0 - 8);
    desc->frames = D_801D71A4[effect->SpriteIndex];
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 28) {
            effect->StartFrame = -1;
        }
    }
}

extern VECTOR D_801D72A0;
extern ModelRenderDesc D_801D71E4;
extern s32 D_801D1E9C[];
extern s32* D_801D71F4[];
extern SpriteRenderDesc D_801D7214;
extern s16 D_801D7238;
extern s16 D_801D7220[];
extern u16 D_801031EA;

void func_801B0A2C(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rot;
    JinraiData* effect;
    TbreathData* particle;
    ModelRenderDesc* desc;
    u16* cameraAngle;
    u16 frame;
    s32 angle;
    u8* rgb;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vz = 0;
    rot.vx = 0;
    rot.vy = 0;
    RotMatrix(&rot, &matrix);
    D_801D72A0.vx = D_801D72A0.vy = D_801D72A0.vz = effect->AnimationFrame << 10;
    ScaleMatrix(&matrix, &D_801D72A0);
    matrix.t[0] = effect->SourcePos.vx;
    matrix.t[1] = effect->SourcePos.vy;
    matrix.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    desc = &D_801D71E4;
    desc->model = D_801D1E9C;
    desc->flags = 0xA8;
    desc->color = 0x1000 - D_801D7238 * 128;
    D_801E72D0 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E72D0);
    desc->model = D_801D71F4[(s16)(effect->AnimationFrame % 8)];
    desc->flags = 0x28;
    desc->color = D_801D7238 * 8;
    D_801E72D0 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E72D0);
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    rgb = &D_801D7214.color.r;
    rgb[0] = rgb[1] = rgb[2] = D_801D7238 * 8;
    D_801E72D0 = func_800D4D90(&D_801D7214, g_cDb->unk70, 12, D_801E72D0);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 12) {
            particle = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B04C0)];
            particle->Pos.vx = effect->SourcePos.vx;
            particle->Pos.vy = effect->SourcePos.vy;
            particle->Pos.vz = effect->SourcePos.vz;
            particle->Rot.vy = 0;
            particle->Rot.vx = 0;
            particle->Rot.vz = D_801D7220[effect->AnimationFrame] * 340 + rand() % 200 - 100;
            particle->SpriteIndex = rand() % 2;
        }
        cameraAngle = &D_801031EA;
        angle = *cameraAngle + 32;
        frame = effect->AnimationFrame;
        *cameraAngle = angle - (((s16)((s16)frame % 2) << 16) >> 10);
        if (effect->AnimationFrame >= 15) {
            D_801D7238--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0DD4(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x3000, 0);
    D_801D7244[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D7244 - 8);
    D_801E72D0 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E72D0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D69C4) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0E8C(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rot;
    TbreathData* effect;
    ModelRenderDesc* desc;
    s32 shade;

    effect = (TbreathData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = rot.vy = 0;
    rot.vz = effect->Rotation;
    RotMatrix(&rot, &matrix);
    D_801D72B0.vx = D_801D72B0.vy = D_801D72B0.vz = 0x1000;
    ScaleMatrix(&matrix, &D_801D72B0);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    shade = 0x80 - (effect->AnimationFrame << 3);
    D_801D7252[0] = shade;
    desc = (ModelRenderDesc*)((u8*)D_801D7252 - 0xA);
    desc->model = D_801D7258[effect->SpriteIndex];
    D_801E72D0 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E72D0);
    if (D_80062D98 == 0) {
        effect->Pos.vy -= 400;
        effect->Rotation += 0x100;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 15) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0FFC(void) {
    TbreathData* effect;
    SpriteRenderDesc* desc;
    s32 shade;

    effect = (TbreathData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801D7270[0] = effect->SpriteIndex;
    desc = (SpriteRenderDesc*)((u8*)D_801D7270 - 8);
    shade = -0x80 - (effect->AnimationFrame << 3);
    desc->color.r = desc->color.g = desc->color.b = shade;
    D_801E72D0 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E72D0);
    if (D_80062D98 == 0) {
        effect->Pos.vy -= 300;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 15) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B10E4(void) {
    MATRIX view;
    MATRIX matrix;
    JinraiData* effect;
    TbreathData* spawned;
    ModelRenderDesc* desc;
    s16* color;
    u16 frame;
    s32 x;
    s32 colorFrame;
    void* buffer;
    s32 scale;
    s32 brightness;
    s16 radius;
    s16 angle;
    s16 i;
    s32 product;

    D_801D7284.vx = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    D_801D7284.vz = 0;
    D_801D7284.vy = frame << 6;
    RotMatrixYXZ(&D_801D7284, &matrix);
    scale = effect->AnimationFrame * 2000;
    D_801D72C0.vx = D_801D72C0.vy = D_801D72C0.vz = scale;
    ScaleMatrix(&matrix, &D_801D72C0);
    matrix.t[0] = effect->SourcePos.vx;
    matrix.t[1] = effect->SourcePos.vy;
    matrix.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    color = D_801D727E;
    desc = (ModelRenderDesc*)((u8*)color - 0xA);
    buffer = D_801E72D0;
    colorFrame = effect->AnimationFrame;
    desc->model = D_801D1AB4;
    brightness = 0x80;
    *color = brightness - colorFrame * 6;
    D_801E72D0 = func_800D29D4(desc, g_cDb->unk70, 12, buffer);
    RotMatrix(&D_801D7284, &matrix);
    scale = effect->AnimationFrame * 800;
    D_801D72C0.vx = D_801D72C0.vy = D_801D72C0.vz = scale;
    ScaleMatrix(&matrix, &D_801D72C0);
    x = effect->SourcePos.vx;
    matrix.t[1] = 0;
    matrix.t[0] = x;
    matrix.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    buffer = D_801E72D0;
    colorFrame = effect->AnimationFrame;
    desc->model = D_801D1CA8;
    *color = brightness - colorFrame * 6;
    D_801E72D0 = func_800D29D4(desc, g_cDb->unk70, 12, buffer);
    if (D_80062D98 == 0) {
        radius = effect->AnimationFrame * 240;
        spawned = (TbreathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0FFC)];
        for (i = 0; i < 2; i++) {
            angle = rand() % 0x1000;
            spawned->Pos.vx = (rcos(angle) * radius) >> 12;
            product = rsin(angle);
            spawned->Pos.vy = 0;
            spawned->Pos.vz = (product * radius) >> 12;
            spawned->SpriteIndex = rand() % 7;
        }
        if (!((u16)effect->AnimationFrame & 1)) {
            spawned = (TbreathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0E8C)];
            angle = rand() % 0x1000;
            spawned->Pos.vx = (rcos(angle) * radius) >> 12;
            product = rsin(angle);
            spawned->Pos.vy = 0;
            spawned->Pos.vz = (product * radius) >> 12;
            spawned->SpriteIndex = rand() % 4;
            spawned->Rotation = rand() % 0x1000;
        }
        for (i = 0; i < 3; i++) {
            spawned = (TbreathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0DD4)];
            angle = rand() % 0x1000;
            spawned->Pos.vx = (rcos(angle) * radius) >> 12;
            product = rsin(angle);
            spawned->Pos.vy = 0;
            spawned->Pos.vz = (product * radius) >> 12;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B15C4(void) {
    JinraiData* effect;
    TbreathData* spawned;
    JinraiData* linked;
    SVECTOR unused[6]; // Preserve the original 0x30-byte local reservation.
    u16 x;
    s32 roll;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if ((u16)effect->AnimationFrame < 8U) {
            spawned = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B0948)];
            roll = rand();
            spawned->Pos.vy = 0;
            spawned->Pos.vx = roll % 6000 - 0xBB8;
            spawned->Pos.vz = rand() % 6000 - 0xBB8;
            spawned->SpriteIndex = rand() % 2;
            linked = &g_BattleEffectSlots[BattleEffectRegister(func_801B071C)];
            x = spawned->Pos.vx;
            linked->SourcePos.vy = 0;
            linked->SourcePos.vx = x;
            linked->SourcePos.vz = spawned->Pos.vz;
        }
        if (effect->AnimationFrame == 0x14) {
            spawned = (TbreathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0A2C)];
            spawned->Pos.vx = 0;
            spawned->Pos.vy = -0x4B0;
            spawned->Pos.vz = 0;
            spawned = (TbreathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B10E4)];
            spawned->Pos.vx = 0;
            spawned->Pos.vy = -0x4B0;
            spawned->Pos.vz = 0;
            func_800BBA84(0x164, -1, 0x40);
        }
        if (effect->AnimationFrame == 0x20) {
            BattleEffectRegister(func_801B063C);
        }
        if (effect->AnimationFrame == 0x30) {
            BattleFixedPointRampUpdateInit(0, 0x10);
        }
        if (effect->AnimationFrame == 0x3C) {
            for (i = 0; i < 10; i++) {
                if ((D_801E72D4 >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x46) {
            effect->StartFrame = -1;
        }
    }
}

extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B1934[];

void func_801B1840(s32 targetMask, s32 callbackArg) {
    JinraiData* effect;

    BattleEffectRegister(func_801B045C);
    BattleSetLoadTimToVram(D_801B1934, 0, 0, 0);
    D_801E72D4 = (s16)targetMask;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B15C4)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->SourcePos);
    BattleEntityGetCenter(targetMask, &effect->Pos);
    D_800F5B72 = 0;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    BattleFixedPointRampUpdateInit(0x1000, 0x10);
    func_800BBA84(0x173, -1, 0x40);
}
