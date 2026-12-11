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
extern u8 D_801B9668[2][0x8000];
extern void* D_801C9668;
extern JinraiData g_BattleEffectSlots[];

extern EffectModel D_801B6C2C;
extern u_long D_801B0830[];
extern u8 D_801517F0[0x4E];
extern s16 D_801B9654;
extern s16 D_801B9658[];
void func_800BBA84(s32 sound, s32 actor, s32 arg2);
extern s16 D_801C966C;
extern SVECTOR D_801C9670;
void func_801B0170(void);

void func_801B079C(s32 targetMask, s32 callbackArg);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ char pad14[0xC];
} BoostSpriteData;
extern void* D_80163C74;
extern s32 D_801B6874;
extern u16 D_801B9650[2];

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B079C(targetMask, callbackArg);
    return &D_801B6C2C;
}

static void func_801B0028(void) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801C9668 = D_801B9668[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B0088(void) {
    BoostSpriteData* effect;
    SpriteRenderDesc* desc;

    effect = (BoostSpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x4000, 0);
    D_801B9650[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801B9650 - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801B6874) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0170(void) {
    JinraiData* effect;
    BoostSpriteData* particle;
    SVECTOR position;
    SVECTOR source;
    SVECTOR* modelPositions;
    SVECTOR* actorPositions;
    SVECTOR* targetPos;
    SVECTOR* rotations;
    s16 target;
    s16 angle;
    s16 radius;
    s16 i;
    s16* event;
    u16 coordinate;
    u16 eventIndex;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (D_801B9654 < 8 && effect->AnimationFrame == D_801B9658[D_801B9654]) {
            target = D_801517F0[D_801B9654];
            modelPositions = &g_BattleModels[0].rootTrans;
            targetPos = (SVECTOR*)((u8*)modelPositions + target * (s32)sizeof(BattleModel));
            position.vx = targetPos->vx;
            position.vy = targetPos->vy;
            position.vz = targetPos->vz;
            angle = rand() % 4096;
            radius = g_BattleModels[target].collisionRadius + 1500;
            coordinate = position.vx + ((rsin(angle) * radius) >> 12);
            source.vy = 0;
            position.vx = coordinate;
            source.vx = coordinate;
            coordinate = position.vz + ((rcos(angle) * radius) >> 12);
            position.vz = coordinate;
            source.vz = coordinate;
            ((SVECTOR*)((u8*)modelPositions + effect->CallbackArg * (s32)sizeof(BattleModel)))->vx = source.vx;
            ((SVECTOR*)((u8*)modelPositions + effect->CallbackArg * (s32)sizeof(BattleModel)))->vy = source.vy;
            ((SVECTOR*)((u8*)modelPositions + effect->CallbackArg * (s32)sizeof(BattleModel)))->vz = source.vz;
            rotations = modelPositions - 1;
            ((SVECTOR*)((u8*)rotations + effect->CallbackArg * (s32)sizeof(BattleModel)))->vx = 0;
            ((SVECTOR*)((u8*)rotations + effect->CallbackArg * (s32)sizeof(BattleModel)))->vy = angle;
            ((SVECTOR*)((u8*)rotations + effect->CallbackArg * (s32)sizeof(BattleModel)))->vz = 0;
            event = BattleEventQueuePush(10);
            eventIndex = D_801B9654;
            event[0] = target;
            event[8] = eventIndex;
            func_800BBA84(0x15A, target, 0);
            D_801B9654++;
        }
        if ((u32)((u16)effect->AnimationFrame - 31) < 40) {
            for (i = 0; i < 2; i++) {
                actorPositions = &g_BattleModels[0].rootTrans;
                particle = (BoostSpriteData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0088)];
                particle->Pos.vx =
                    ((SVECTOR*)((u8*)actorPositions + effect->CallbackArg * (s32)sizeof(BattleModel)))->vx;
                particle->Pos.vy =
                    ((SVECTOR*)((u8*)actorPositions + effect->CallbackArg * (s32)sizeof(BattleModel)))->vy;
                particle->Pos.vz =
                    ((SVECTOR*)((u8*)actorPositions + effect->CallbackArg * (s32)sizeof(BattleModel)))->vz;
                angle = rand() % 4096;
                particle->Velocity.vx = (rsin(angle) * 25U) >> 9;
                particle->Velocity.vy = -rand() % 100;
                particle->Velocity.vz = (rcos(angle) * 25U) >> 9;
            }
            for (i = 0; i < 2; i++) {
                particle = (BoostSpriteData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0088)];
                angle = rand() % 4096;
                radius = rand() % 4000;
                coordinate = D_801C9670.vx + ((rsin(angle) * radius) >> 12);
                particle->Pos.vy = 0;
                particle->Pos.vx = coordinate;
                particle->Pos.vz = D_801C9670.vz + ((rcos(angle) * radius) >> 12);
                angle = rand() % 4096;
                particle->Velocity.vx = (rsin(angle) * 25U) >> 10;
                particle->Velocity.vy = -rand() % 100;
                particle->Velocity.vz = (rcos(angle) * 25U) >> 10;
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 80) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B079C(s32 targetMask, s32 callbackArg) {
    JinraiData* effect;

    BattleEffectRegister(func_801B0028);
    BattleSetLoadTimToVram(D_801B0830, 0, 0, 0);
    D_801C966C = targetMask;
    BattleEntityGetCenter(targetMask, &D_801C9670);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0170)];
    effect->CallbackArg = callbackArg;
}
