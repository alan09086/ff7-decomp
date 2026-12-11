//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"
#include "magic.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u8 u;
    /* 0x0D */ u8 v;
    /* 0x0E */ u16 Clut;
    /* 0x10 */ s16 Scale;
    /* 0x12 */ char pad12[4];
    /* 0x16 */ u16 Tpage;
    /* 0x18 */ char pad18[8];
} Heart1SpriteData;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos; // Pos.pad is the height of the first model
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Angle;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 Scale;
    /* 0x1A */ char pad1A[6];
} Heart1Data;
typedef struct {
    /* 0x00 */ u8 bytes[8];
} Heart1Block;
typedef struct {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ Heart1Block pos;
    /* 0x0C */ char pad0C[4];
    /* 0x10 */ s16 unk10;
} Heart1QueueEvent;
extern u8 D_801B6278[];
extern u16 D_801B6284[5];
extern Heart1Data g_BattleEffectSlots[];

extern void* D_801CE290;
extern char D_801B6290[];
extern char D_801C2290[];
extern s32* D_801CE294;
extern s32 D_801CE298;
extern s32 D_801CE29C;
void func_801B0678(void);

extern EffectModel D_801B07C8;
s32 BattleCountSetBits(s32 targetMask);

void func_801B0754(s32 targetMask, s32 callbackArg);

static void func_801B0000(void) {
    D_801CE290 = g_dbIndex == 0 ? D_801B6290 : D_801C2290;
    if (g_BattleEffectCount < 2) {
        *D_801CE294 = -1;
    }
}

EffectModel* func_801B0054(s32 targetMask, s32 callbackArg) {
    func_801B0754(targetMask, callbackArg);
    return &D_801B07C8;
}

static void func_801B007C(void) {
    Heart1SpriteData* effect;
    BattleSpriteDesc* desc;
    s32 frame;

    effect = (Heart1SpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, -500);
    desc = (BattleSpriteDesc*)0x1F800000;
    desc->x = desc->y = -16;
    desc->u = D_801B6278[effect->AnimationFrame];
    desc->v = effect->v;
    desc->w = 31;
    desc->h = 31;
    desc->tpage = effect->Tpage;
    *(u32*)&desc->r = 0x2E808080;
    desc->clut = effect->Clut;
    D_801CE290 = BattleEffectSpriteAdd(desc, g_cDb->unk70, 12, D_801CE290);
    if (D_80062D98 == 0) {
        frame = ++effect->AnimationFrame;
        if ((effect->v == 0x80 && frame >= 8) || (effect->v != 0x80 && frame >= 9)) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B01B8(void) {
    Heart1Data* effect;
    Heart1SpriteData* child;
    s32 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        i = 0;
        do {
            i += 1;
            child = (Heart1SpriteData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B007C)];
            effect->Angle = (effect->Angle + (rand() & 3) + 1) % g_BattleModels[effect->Velocity.pad].numBones;
            BattleGetPartPosition(effect->Velocity.pad, effect->Angle, &child->Pos);
            child->Pos.vx += rand() % 500 - 250;
            child->Pos.vy += rand() % 500 - 250;
            child->Pos.vz += rand() % 500 - 250;
            child->v = (rand() % 3) << 5;
            child->Clut = D_801B6284[rand() % 5];
            child->Scale = (rand() & 0xFFF) + 0x1000;
            child->Tpage = (u16)effect->unk16;
        } while (i < 2);
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x1E) {
            func_800D5774(effect->Velocity.pad);
            effect->StartFrame = -1;
        }
    }
}

void func_801B01B8(void);

void func_801B0460(s16 value) {
    Heart1Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B01B8)];
    effect->Velocity.pad = value;
    effect->Angle = 0;
    effect->unk16 = 0x3A;
}

void func_801B04B4(s32 targetMask, s32 callbackArg) {
    s32 frameStep;

    frameStep = BattleCountSetBits(targetMask) >= 5 ? 10 : 0;
    MagicAnimationRegister(targetMask, callbackArg, frameStep, (void (*)(s32, s32))func_801B0460);
    BattleAkaoCommand(0x29, BattleEntityGetStereoPan(targetMask), 8);
}

void func_801B04B4(s32 targetMask, s32 callbackArg);
extern u16 D_80153D1A;

void func_801B0524(void) {
    Heart1Data* effect;
    Heart1QueueEvent* event;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 6) {
            event = (Heart1QueueEvent*)BattleEventQueuePush(1);
            event->pos = *(Heart1Block*)&effect->Pos;
            event->unk10 = (u16)effect->Velocity.vx + 0x800;
        }
        if ((effect->AnimationFrame == 0x15) || (effect->AnimationFrame == 0x1D) || (effect->AnimationFrame == 0x25) ||
            (effect->AnimationFrame == 0x2C) || (effect->AnimationFrame == 0x32)) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x263);
        }
        if (effect->AnimationFrame == 0x24) {
            u16* value = &D_80153D1A;

            *value += 0x800;
        }
        if (effect->AnimationFrame == 0x32) {
            BattleEventQueuePush(2);
            effect->StartFrame = -1;
        }
        if (effect->AnimationFrame == 0x30) {
            func_801B04B4(D_801CE298, D_801CE29C);
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0678(void) {
    Heart1Data* effect;
    s16 newZ;
    u16 rootY;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0524)];
    BattleEntityGetCenter(D_801CE298, &effect->Pos);
    rootY = g_BattleModels[D_801CE29C].rootRot.vy;
    effect->Velocity.vx = (s16)rootY;
    if ((s16)rootY == 0x800) {
        newZ = (u16)effect->Pos.vz + 0x384;
    } else {
        newZ = (u16)effect->Pos.vz - 0x384;
    }
    effect->Pos.vz = newZ;
}

void func_801B0754(s32 targetMask, s32 callbackArg) {
    D_801CE294 = (s32*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleEffectRegister(func_801B0678);
    D_801CE298 = targetMask;
    D_801CE29C = callbackArg;
}
