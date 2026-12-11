//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

extern VECTOR D_801C29CC;
extern ModelRenderDesc D_801C29DC;
extern void* D_801C29EC[];
void func_801B0520(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[6];
    /* 0x1A */ s16 TargetIndex;
    /* 0x1C */ char pad1C[4];
} RakusekiTargetData; // size:0x20
void func_801B0D04(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern SVECTOR g_BattleCameraTarget;
extern s32 D_801C26A8;
extern u16 D_801C2988[2];

extern u_long D_801B2604[];
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0F88(s32 target, s32 callbackArg);
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 TargetIndex;
    /* 0x1C */ char pad1C[4];
} ScopeData;
extern u8 D_801C2A3C[2][0xC000];
extern void* D_801DAA3C;
extern ScopeData g_BattleEffectSlots[];
extern VECTOR D_801C29F8;
extern ModelRenderDesc D_801C2A08;
void func_801B07E4(void);

void func_801B1048(s32 targetMask, s32 callbackArg);

static void func_801B0020(s32 targetMask, s32 callbackArg) { func_801B1048(targetMask, callbackArg); }

static void func_801B0040(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801DAA3C = D_801C2A3C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

extern const MATRIX D_801B0000;
extern MATRIX D_801C2A18;

MATRIX* func_801B00AC(SVECTOR* arg0, SVECTOR* arg1, s16 arg2) {
    MATRIX scaleMatrix;
    s32 flag;

    scaleMatrix = D_801B0000;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(arg0, (VECTOR*)scaleMatrix.t, &flag);
    scaleMatrix.m[2][2] = arg2;
    scaleMatrix.m[1][1] = arg2;
    scaleMatrix.m[0][0] = arg2;
    MulMatrix(&scaleMatrix, &g_BattleWorldView.m);
    RotMatrixYXZ(arg1, &D_801C2A18);
    MulMatrix(&scaleMatrix, &D_801C2A18);
    SetRotMatrix(&scaleMatrix);
    SetTransMatrix(&scaleMatrix);
    D_801C2A18.t[0] = scaleMatrix.t[0];
    D_801C2A18.t[1] = scaleMatrix.t[1];
    D_801C2A18.t[2] = scaleMatrix.t[2];
    return &D_801C2A18;
}

MATRIX* func_801B00AC(SVECTOR* arg0, SVECTOR* arg1, s16 arg2);
extern u16 D_801C297C;

void func_801B01D4(void) {
    SVECTOR vec;
    ScopeData* effect;
    u16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    vec.vy = 0;
    vec.vx = 0;
    vec.vz = effect->AnimationFrame << 8;
    func_801B00AC(&effect->SourcePos, &vec, 0x1800);
    frameSlot = &D_801C297C;
    *frameSlot = effect->unk14;
    D_801DAA3C = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 12, D_801DAA3C);
    if (D_80062D98 == 0) {
        effect->Pos.vy += 0x28;
        effect->SourcePos.vx += effect->Pos.vx;
        effect->SourcePos.vy += effect->Pos.vy;
        effect->SourcePos.vz += effect->Pos.vz;
        if (effect->SourcePos.vy > 0) {
            effect->SourcePos.vy = -effect->SourcePos.vy;
            effect->Pos.vy = -effect->Pos.vy;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

s32 rand(void);

typedef struct {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u16 unk8;
} RakusekiSource;

void func_801B02F8(RakusekiSource* source, s16 posY) {
    ScopeData* effect;
    s16 angle;
    s16 radius;
    s16 i;
    s32 random;
    s32 angleRandom;
    s32 zProduct;
    s32 heightRandom;

    for (i = 0; i < 6; i++) {
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B01D4)];
        effect->SourcePos.vx = source->unk4;
        effect->SourcePos.vy = source->unk6;
        effect->SourcePos.vz = source->unk8;
        random = rand();
        radius = (random % 100) + 100;
        angleRandom = rand();
        angle = angleRandom % 0x1000;
        effect->Pos.vx = (rcos(angle) * radius) >> 12;
        zProduct = rsin(angle) * radius;
        effect->Pos.vy = posY;
        effect->Pos.vz = zProduct >> 12;
        heightRandom = rand();
        effect->unk14 = heightRandom % 16;
    }
}

static void func_801B0464(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1800, 0);
    D_801C2988[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801C2988 - 8);
    D_801DAA3C = func_800D4D90(desc, g_cDb->unk70, 12, D_801DAA3C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801C26A8) {
            effect->StartFrame = -1;
        }
    }
}

extern VECTOR D_801C298C;
extern ModelRenderDesc D_801C299C;
extern s32* D_801C29AC[];
extern SpriteRenderDesc D_801C29BC;

void func_801B0520(void) {
    MATRIX matrix;
    s32 unused[8]; // 32 bytes of frame that the function never uses
    SVECTOR rot;
    SVECTOR pos;
    ScopeData* effect;
    s16 frame;
    s16 scale;
    s32 height;
    s32 depth;
    u8 shade;
    s32* flags;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 12) {
        scale = 8;
    } else {
        scale = 20 - effect->AnimationFrame;
    }
    rot.vy = 0;
    rot.vx = 0;
    rot.vz = effect->unk16;
    RotMatrixYXZ(&rot, &matrix);
    ScaleMatrix(&matrix, &D_801C298C);
    matrix.t[0] = effect->SourcePos.vx;
    matrix.t[1] = effect->SourcePos.vy;
    matrix.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    flags = &D_801C299C.flags;
    if (scale != 8) {
        *flags = 8;
    } else {
        *flags = 0;
    }
    D_801C299C.color = scale << 4;
    D_801C299C.model = D_801C29AC[(s16)effect->unk14];
    D_801DAA3C = func_800D29D4(&D_801C299C, g_cDb->unk70, 0xC, D_801DAA3C);
    height = 0x80 - (-effect->SourcePos.vy >> 4);
    if (height > 0) {
        rot.vx = 0x400;
        rot.vz = 0;
        rot.vy = 0;
        pos.vx = effect->SourcePos.vx;
        pos.vz = effect->SourcePos.vz;
        pos.vy = 0;
        depth = func_801B00AC(&pos, &rot, 0x2000)->t[2];
        if (depth > 0) {
            BattleAddDrawModePrim(g_cDb->unk70[depth >> 4], 0x20);
            shade = (height * scale) >> 3;
            D_801C29BC.color.r = D_801C29BC.color.g = D_801C29BC.color.b = shade;
            D_801DAA3C = func_800D4D90(&D_801C29BC, g_cDb->unk70, 0xC, D_801DAA3C);
        }
    }
    if (D_80062D98 == 0) {
        effect->Pos.vy += 0x50;
        effect->SourcePos.vx += effect->Pos.vx;
        effect->SourcePos.vy += effect->Pos.vy;
        effect->SourcePos.vz += effect->Pos.vz;
        if (effect->SourcePos.vy >= -0x63) {
            effect->SourcePos.vy = -0x64;
            effect->Pos.vy = -effect->Pos.vy;
        }
        effect->unk16 += effect->unk18;
        // Identical arms: the target has both.
        if (effect->AnimationFrame < 10) {
            frame = effect->AnimationFrame + 1;
            effect->AnimationFrame = frame;
        } else {
            frame = effect->AnimationFrame + 1;
            effect->AnimationFrame = frame;
        }
        if (frame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B07E4(void) {
    MATRIX matrix;
    s32 unused[8]; // 32 bytes of frame that the function never uses
    SVECTOR rot;
    ScopeData* slot;
    ScopeData* effect;
    s16 frame;
    s32 posX;
    s16 index;

    rot.vy = 0;
    rot.vx = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vz = effect->unk16;
    RotMatrixYXZ(&rot, &matrix);
    ScaleMatrix(&matrix, &D_801C29CC);
    matrix.t[0] = (s32)effect->SourcePos.vx;
    matrix.t[1] = (s32)effect->SourcePos.vy;
    matrix.t[2] = (s32)effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801C29DC.model = D_801C29EC[(s16)effect->unk14];
    D_801DAA3C = func_800D29D4(&D_801C29DC, (u_long**)g_cDb->unk70, 0xC, D_801DAA3C);
    if (D_80062D98 == 0) {
        effect->Pos.vy += 10;
        effect->SourcePos.vx += effect->Pos.vx;
        effect->SourcePos.vy += effect->Pos.vy;
        effect->SourcePos.vz += effect->Pos.vz;
        effect->unk16 += effect->unk18;
        frame = ++effect->AnimationFrame;
        if (frame == 0xA) {
            effect->StartFrame = -1;
            for (index = 0; index < 2; index++) {
                slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0520)];
                slot->SourcePos.vx = effect->SourcePos.vx;
                slot->SourcePos.vy = effect->SourcePos.vy;
                slot->SourcePos.vz = effect->SourcePos.vz;
                posX = effect->Pos.vx;
                if (index == 0) {
                    slot->Pos.vx = posX + 40;
                } else {
                    slot->Pos.vx = posX - 40;
                }
                slot->Pos.vy = effect->Pos.vy;
                slot->Pos.vz = rand() % 200 - 100;
                slot->unk16 = effect->unk16;
                if (index == 0) {
                    slot->unk18 = 100;
                } else {
                    slot->unk18 = -100;
                }
                slot->unk14 = index + (s16)effect->unk14 * 2;
            }
            func_801B02F8((RakusekiSource*)effect, effect->Pos.vy);
        }
    }
}

void func_801B0A54(void) {
    MATRIX matrix;
    s32 unused[8]; // 32 bytes of frame that the function never uses
    SVECTOR rotation;
    ScopeData* effect;
    ScopeData* spark;
    s16 frame;
    s16 side;
    s32 randomValue;

    rotation.vz = 0;
    rotation.vy = 0;
    rotation.vx = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&rotation, &matrix);
    ScaleMatrix(&matrix, &D_801C29F8);
    matrix.t[0] = effect->SourcePos.vx;
    matrix.t[1] = effect->SourcePos.vy;
    matrix.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801DAA3C = func_800D29D4(&D_801C2A08, (u_long**)g_cDb->unk70, 0xC, D_801DAA3C);
    if (D_80062D98 == 0) {
        effect->Pos.vy += 0x1E;
        effect->SourcePos.vy += effect->Pos.vy;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 5) {
            effect->StartFrame = -1;
            for (side = 0; side < 2; side++) {
                spark = &g_BattleEffectSlots[BattleEffectRegister(func_801B07E4)];
                spark->SourcePos.vx = (u16)effect->SourcePos.vx;
                spark->SourcePos.vy = (u16)effect->SourcePos.vy;
                spark->SourcePos.vz = (u16)effect->SourcePos.vz;
                spark->Pos.vx = side == 0 ? 0x32 : -0x32;
                spark->Pos.vy = -0x8C;
                randomValue = rand();
                spark->unk16 = 0;
                spark->Pos.vz = (randomValue % 200) - 100;
                spark->unk18 = side == 0 ? 0x64 : -0x64;
                spark->unk14 = side;
            }
            func_801B02F8((RakusekiSource*)effect, -0x8C);
        }
    }
}

void func_801B0C58(void) {
    ScopeData* effect;
    s32 remaining;
    s32 step;
    s16 frame;
    s16 parity;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        remaining = 6 - frame;
        parity = frame % 2;
        step = (1 - parity * 2) * 5;
        g_BattleCameraTarget.vy += remaining * step;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 6) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0D04(void) {
    s32 unused[16]; // 64 bytes of frame that the function never uses
    ScopeData* effect;
    ScopeData* particle;
    s16 actor;
    s16 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0A54)];
            actor = effect->TargetIndex;
            BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[0], &particle->SourcePos);
            particle->SourcePos.vy = -0x7D0;
            particle->Pos.vy = 0x64;
        }
        if (effect->AnimationFrame == 4) {
            for (i = 0; i < 5; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0464)];
                actor = effect->TargetIndex;
                BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[0], &particle->SourcePos);
                particle->SourcePos.vx += rand() % 800 - 400;
                particle->SourcePos.vy += rand() % 400 - 800;
                particle->SourcePos.vz += rand() % 800 - 400;
            }
        }
        if ((effect->AnimationFrame == 5) || (effect->AnimationFrame == 0x14)) {
            BattleEffectRegister(func_801B0C58);
        }
        if (effect->AnimationFrame == 5) {
            func_800D5774((u32)effect->TargetIndex);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x32) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0F88(s32 target, s32 callbackArg) {
    RakusekiTargetData* effect;

    effect = (RakusekiTargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0D04)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[5], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B1048(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0040);
    BattleSetLoadTimToVram(D_801B2604, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0F88);
    func_800BBA84(0xD6, callbackArg, 0x40);
}

const MATRIX D_801B0000 = {0};
