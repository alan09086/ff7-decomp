//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

extern ModelRenderDesc D_801D4804;
extern u16 D_801D4800;
extern u16 D_801031EA;
extern s32 D_801D2524[];
extern s32 D_801D42C8[];
extern ModelRenderDesc D_801D4824;
extern SpriteRenderDesc D_801D4834;
extern SpriteRenderDesc D_801D4840;
extern VECTOR D_801D4814;
extern s32 D_801D44A0;

extern SVECTOR D_801D47E8;
extern s16 D_801D47FA;

void func_801B134C(void);
void func_801B0DA0(void);
void func_801B0994(void);

extern s32 D_801D4638;
extern u16 D_801D47D8[2];
extern void* D_80163C74;
extern s16 g_BattleDetachedCursor;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern JinraiData g_BattleDetachedSlots[];
extern s32 D_801D4700;
extern u16 D_801D47CC[2];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 Scale;
    /* 0x18 */ s16 DepthBias;
    /* 0x1A */ s16 Rotation;
    /* 0x1C */ s16 FrameIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000Data;

typedef struct {
    CVECTOR color;
    u16 frameIndex;
    s16 clutBias;
} SpriteRenderState;
extern SpriteRenderState D_801D47E0;
extern u8 D_801D4850[2][0xC000];
extern void* D_801EC850;
extern Hari1000Data g_BattleEffectSlots[];
extern u_long D_801B178C[];

void func_801B1720();

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B1720(targetMask, callbackArg); }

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
    D_801EC850 = D_801D4850[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B04C8(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801D47CC[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D47CC - 8);
    D_801EC850 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EC850);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D4700) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0584(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2800, 0);
    D_801D47D8[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D47D8 - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D4638) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0640(void) {
    MATRIX rotation;
    MATRIX matrix;
    SVECTOR rot;
    s32 flag;
    Hari1000Data* effect;
    SpriteRenderDesc* desc;
    s16 brightness;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    brightness = 8;
    if (effect->AnimationFrame >= 22) {
        brightness = 30 - effect->AnimationFrame;
    }
    rot.vx = rot.vy = 0;
    rot.vz = effect->Scale;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x2000;
    RotMatrixYXZ(&rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D47E0.frameIndex = effect->DepthBias;
    D_801D47E0.color.cd = brightness == 8 ? 0x2C : 0x2E;
    D_801D47E0.color.r = D_801D47E0.color.g = D_801D47E0.color.b = brightness << 4;
    desc = (SpriteRenderDesc*)((u8*)&D_801D47E0 - 4);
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
        effect->Scale += 0x200;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B085C(void) {
    MATRIX matrix;
    MATRIX viewMatrix;
    VECTOR scale;
    Hari1000Data* effect;
    s16* frameSlot;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801D47E8, &matrix);
    scale.vx = scale.vy = scale.vz = effect->AnimationFrame * 0x5DC;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    frameSlot = &D_801D47FA;
    frame = effect->AnimationFrame;
    *frameSlot = frame << 8;
    D_801EC850 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 10), g_cDb->unk70, 12, D_801EC850);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0994(void) {
    MATRIX matrix;
    MATRIX composed;
    SVECTOR rot;
    s32 scratch[6]; // Original stack reservation.
    VECTOR scale;
    Hari1000Data* effect;
    Hari1000Data* chip;
    s32 radius;
    s16 i;
    s16 angle;
    u16* cameraAngle;
    s32 cameraOffset;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vy = effect->AnimationFrame * 64;
    rot.vx = rot.vz = 0;
    RotMatrix(&rot, &matrix);
    scale.vx = scale.vy = scale.vz = effect->AnimationFrame * 300 + 0x1000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    D_801D4804.flags = 0x28;
    D_801D4804.model = D_801D2524;
    D_801D4804.color = D_801D4800 << 3;
    D_801EC850 = func_800D29D4(&D_801D4804, g_cDb->unk70, 12, D_801EC850);
    D_801D4804.flags = 0xA8;
    D_801D4804.model = D_801D42C8;
    D_801D4804.color = 0x1000 - (s16)D_801D4800 * 512;
    D_801EC850 = func_800D29D4(&D_801D4804, g_cDb->unk70, 12, D_801EC850);
    rot.vy = -effect->AnimationFrame * 64;
    rot.vx = rot.vz = 0;
    RotMatrix(&rot, &matrix);
    scale.vx = scale.vy = scale.vz = effect->AnimationFrame * 280 + 0x800;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    D_801D4804.flags = 0x28;
    D_801D4804.model = D_801D2524;
    D_801D4804.color = D_801D4800 << 3;
    D_801EC850 = func_800D29D4(&D_801D4804, g_cDb->unk70, 12, D_801EC850);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x16) {
            for (i = 0, radius = (s16)(effect->AnimationFrame * 5 << 4); i < 6; i++) {
                angle = rand() % 0x1000;
                chip = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B0584)];
                chip->Pos.vx = effect->Pos.vx + (rcos(angle) * radius >> 12);
                chip->Pos.vz = effect->Pos.vz + (rsin(angle) * radius >> 12);
                chip->Pos.vy = -0x96;
                chip->DepthBias = 2;
            }
        }
        cameraAngle = &D_801031EA;
        cameraOffset = *cameraAngle - 8;
        *cameraAngle = cameraOffset + (effect->AnimationFrame % 2) * 16;
        if (effect->AnimationFrame >= 0xF) {
            D_801D4800--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0DA0(void) {
    MATRIX matrix;
    MATRIX composed;
    SVECTOR rot;
    SVECTOR pos;
    SVECTOR ring;
    SVECTOR step;
    long flag;
    long xy;
    Hari1000Data* effect;
    TILE_1* prim;
    s16 i;
    long depth;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = -0x400;
    rot.vy = -0x400;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    RotMatrixY(effect->unk14, &matrix);
    ScaleMatrix(&matrix, &D_801D4814);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    D_801EC850 = func_800D29D4(&D_801D4824, g_cDb->unk70, 12, D_801EC850);
    rot.vy = effect->unk14;
    rot.vz = 0;
    rot.vx = 0;
    pos.vy = 0;
    pos.vx = 0;
    pos.vz = -0x64;
    RotMatrixYXZ(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&pos, &pos, &flag);
    BattleSetBillboardMatrix(&pos, 0x2000, 0);
    D_801D4834.frameIndex = effect->AnimationFrame % D_801D44A0;
    D_801EC850 = func_800D4D90(&D_801D4834, g_cDb->unk70, 12, D_801EC850);
    if (effect->AnimationFrame >= 6) {
        ring.vx = pos.vx;
        ring.vy = pos.vy;
        ring.vz = pos.vz;
        step.vx = -rsin(effect->unk14) * ((effect->AnimationFrame % 2) * 80 + 0x50) >> 12;
        step.vz = -rcos(effect->unk14) * ((effect->AnimationFrame % 2) * 80 + 0x50) >> 12;
        for (i = 0; i < 12; i++) {
            BattleSetBillboardMatrix(&ring, 0x2000, 0);
            D_801D4840.frameIndex = i >> 1;
            D_801EC850 = func_800D4D90(&D_801D4840, g_cDb->unk70, 12, D_801EC850);
            ring.vx += step.vx;
            ring.vz += step.vz;
        }
    }
    if (D_80062D98 == 0) {
        SetRotMatrix(&g_BattleWorldView.m);
        SetTransMatrix(&g_BattleWorldView.m);
        for (i = 0; i < 10; i++) {
            ring.vx = pos.vx + rand() % 400 - 200;
            ring.vy = pos.vy + rand() % 400 - 200;
            ring.vz = pos.vz + rand() % 400 - 200;
            prim = D_801EC850;
            SetTile1(prim);
            prim->code = 0x6A;
            depth = RotTransPers(&ring, (long*)&prim->x0, &xy, &flag);
            if (depth > 0) {
                prim->r0 = 0x80;
                prim->g0 = 0x40;
                prim->b0 = 0x20;
                AddPrim(&g_cDb->unk70[depth >> 2], prim);
                D_801EC850 = prim + 1;
            }
        }
        if (effect->AnimationFrame < 6) {
            effect->Pos.vx += effect->Velocity.vx >> 2;
            effect->Pos.vy += (effect->Velocity.vy >> 2) + effect->Rotation;
            effect->Pos.vz += effect->Velocity.vz >> 2;
            effect->Rotation -= 5;
        }
        if (effect->AnimationFrame >= 6) {
            effect->Pos.vx += effect->Velocity.vx;
            effect->Pos.vy += effect->Velocity.vy - 10;
            effect->Pos.vz += effect->Velocity.vz;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B134C(void) {
    s32 scratch[14]; // Original stack reservation.
    JinraiData* effect;
    Hari1000Data* next;
    s16 i;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 6 && effect->AnimationFrame % 5 == 0) {
            next = &g_BattleEffectSlots[BattleEffectRegister(func_801B0DA0)];
            next->Pos.vx = effect->SourcePos.vx;
            next->Pos.vy = effect->SourcePos.vy - effect->AnimationFrame * 30;
            next->Pos.vz = effect->SourcePos.vz;
            next->unk14 = ratan2(effect->Pos.vx - effect->SourcePos.vx, effect->Pos.vz - effect->SourcePos.vz);
            next->Velocity.vx = (effect->Pos.vx - effect->SourcePos.vx) / 15;
            next->Velocity.vy = (effect->Pos.vy - effect->SourcePos.vy) / 15;
            next->Velocity.vz = (effect->Pos.vz - effect->SourcePos.vz) / 15;
            next->Rotation = 0x32;
            func_800BBA84(0x82, effect->CallbackArg, 0x40);
        }
        if (effect->AnimationFrame == 0x32) {
            func_800D5774(effect->TargetIndex);
        }
        if (effect->AnimationFrame == 0x14) {
            next = &g_BattleEffectSlots[BattleEffectRegister(func_801B0994)];
            next->Pos.vx = effect->Pos.vx;
            next->Pos.vy = 0;
            next->Pos.vz = effect->Pos.vz;
            next->DepthBias = 0;
            next = &g_BattleEffectSlots[BattleEffectRegister(func_801B085C)];
            next->Pos.vx = effect->Pos.vx;
            next->Pos.vy = -0x12C;
            next->Pos.vz = effect->Pos.vz;
            for (i = 0; i < 20; i++) {
                next = &g_BattleEffectSlots[BattleEffectRegister(func_801B0640)];
                next->Pos.vx = effect->Pos.vx;
                next->Pos.vz = effect->Pos.vz;
                next->Pos.vy = 0;
                func_801B01CC(-0xFA, 0x64, &next->Velocity);
                next->DepthBias = rand() % 7;
            }
            func_800BBA84(0x176, effect->TargetIndex, 0x40);
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1654(s32 target, s32 callbackArg) {
    JinraiData* effect;

    effect = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B134C)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
    effect->CallbackArg = callbackArg;
}

void func_801B1720(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B045C);
    BattleSetLoadTimToVram(D_801B178C, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B1654);
}
