//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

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
} GasData;
typedef struct {
    CVECTOR color;
    u16 frameIndex;
    s16 clutBias;
} SpriteRenderState;
extern void* D_80163C74;
extern SpriteRenderState D_801D3EE4;

extern u_long D_801B0FE8[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData; // size:0x20
void func_800BBA84(u16 sound, s32 callbackArg, s32 flags);
void func_801B0AEC(void);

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
extern u8 D_801D3F30[2][0xC000];
extern void* D_801EBF30;
extern Hari1000Data g_BattleEffectSlots[];
extern SpriteRenderDesc D_801D3EC8;
extern SpriteAnim* D_801D3ED4[];
extern s16 g_BattleDetachedCursor;
extern GasData g_BattleDetachedSlots[];
extern VECTOR D_801B0000;
extern SVECTOR D_801D3EEC;
extern ModelRenderDesc D_801D3EF4;
extern SpriteRenderDesc D_801D3F04;
extern s32* D_801D3F10[];

void func_801B0F6C(s32 targetMask, s32 callbackArg);

static void func_801B0010(s32 targetMask, s32 callbackArg) { func_801B0F6C(targetMask, callbackArg); }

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
    D_801EBF30 = D_801D3F30[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B04D8(void) {
    s32 scale = 0x3000;
    GasData* slot = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    SVECTOR* pos = &slot->Pos;

    if (slot->Kind == 2) {
        scale = 0x2000;
    }
    BattleSetBillboardMatrix(pos, scale, 0);
    D_801D3EC8.frames = D_801D3ED4[slot->Kind];
    D_801D3EC8.frameIndex = slot->AnimationFrame;
    D_80163C74 = func_800D4D90(&D_801D3EC8, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        slot->AnimationFrame++;
        if ((s16)slot->AnimationFrame == D_801D3ED4[slot->Kind]->frameCount) {
            slot->StartFrame = -1;
        }
    }
}

static void func_801B05DC(void) {
    MATRIX rotation;
    MATRIX matrix;
    SVECTOR rot;
    s32 flag;
    GasData* effect;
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
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = effect->Kind < 4 ? 0x1400 : 0x2000;
    RotMatrixYXZ(&rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D3EE4.frameIndex = effect->Kind;
    D_801D3EE4.color.cd = brightness == 8 ? 0x2C : 0x2E;
    D_801D3EE4.color.r = D_801D3EE4.color.g = D_801D3EE4.color.b = brightness << 4;
    desc = (SpriteRenderDesc*)((u8*)&D_801D3EE4 - 4);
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

static void func_801B080C(void) {
    MATRIX direction;
    MATRIX matrix;
    MATRIX view;
    char pad[8]; // The original reserves an unused vector-sized local.
    VECTOR scale = D_801B0000;
    GasData* effect;
    GasData* next;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleMatrixFromDirection(&effect->Velocity, &direction);
    RotMatrixYXZ(&D_801D3EEC, &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    D_801D3EF4.model = D_801D3F10[(s16)(effect->AnimationFrame % 8)];
    D_801EBF30 = func_800D29D4(&D_801D3EF4, g_cDb->unk70, 12, D_801EBF30);
    BattleSetBillboardMatrix(&effect->Pos, 0x1000, 0);
    D_80163C74 = func_800D4D90(&D_801D3F04, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 8) {
            next = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B04D8)];
            next->Pos.vx = effect->Pos.vx + rand() % 800 - 400;
            next->Pos.vy = effect->Pos.vy + rand() % 800 - 400;
            next->Pos.vz = effect->Pos.vz + rand() % 800 - 400;
            next->Kind = 0;
            effect->StartFrame = -1;
        }
    }
}

void func_801B0AEC(void) {
    s32 pad[12]; // The original stack frame reserves unused words.
    Hari1000Data* effect;
    GasData* child;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            child = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B04D8)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child->Kind = 2;
            child = (GasData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B080C)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child->Velocity.vx = (effect->Velocity.vx - effect->Pos.vx) / 8;
            child->Velocity.vy = (effect->Velocity.vy - effect->Pos.vy) / 8;
            child->Velocity.vz = (effect->Velocity.vz - effect->Pos.vz) / 8;
        }
        if (effect->AnimationFrame == 8) {
            for (i = 0; i < 8; i++) {
                child = (GasData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B05DC)];
                child->Pos.vx = effect->Velocity.vx + rand() % 400 - 200;
                child->Pos.vz = effect->Velocity.vz + rand() % 400 - 200;
                child->Pos.vy = 0;
                func_801B01DC(-250, 100, &child->Velocity);
                child->Kind = rand() % 20;
            }
            func_800BBA84(0xFA, effect->FrameIndex, 0);
        }
        if (effect->AnimationFrame >= 12 && effect->AnimationFrame < 19) {
            child = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B04D8)];
            child->Pos.vx = effect->Velocity.vx + rand() % 1200 - 600;
            child->Pos.vy = effect->Velocity.vy + rand() % 1200 - 600;
            child->Pos.vz = effect->Velocity.vz + rand() % 1200 - 600;
            child->Kind = 1;
        }
        if (effect->AnimationFrame == 15) {
            func_800D5774(effect->FrameIndex);
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0EAC(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0AEC)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B0F6C(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B046C);
    BattleSetLoadTimToVram(D_801B0FE8, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0EAC);
    func_800BBA84(0x163, callbackArg, 0);
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/kaen", D_801B0000);
