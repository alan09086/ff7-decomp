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
} JinraiData; // size:0x20

extern JinraiData g_BattleEffectSlots[];
extern void* D_80163C74;
extern s32 D_801B471C;
extern u16 D_801B8034[2];
extern EffectModel D_801B47E0;
extern u8 D_801B8080[2][0x8000];
extern void* D_801C8080;

void BattleSpawnBlinkEffect(s32 part, s16 duration, u32 color, s32 mode, s32 frames);
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
extern u8 D_801517F0[0x4E];
extern s16 D_801B8038[];
extern s16 D_801B8050[];
extern s16 D_801B8064;
extern s16 D_801B8066;
extern SVECTOR D_801B8068;
extern SVECTOR D_801B8070;
extern s16 D_801B8078;
extern s16 D_801B807C;

void func_801B061C(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B061C(targetMask, callbackArg);
    return &D_801B47E0;
}

static void func_801B0028(void) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801C8080 = D_801B8080[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B0088(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801B8034[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801B8034 - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801B471C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0140(void) {
    JinraiData* effect;
    s16 angle;
    s16 radius;
    s16* event;
    s16 target;
    u16 eventTarget;
    u16 eventIndex;
    SVECTOR* modelPositions;
    SVECTOR* position;
    SVECTOR* rotations;
    SVECTOR* source;
    BattleModelSub* parts;
    u16 coordinate;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (D_801B8064 < 10 && effect->AnimationFrame == D_801B8038[D_801B8064]) {
            D_801B807C = effect->CallbackArg;
            target = D_801517F0[D_801B8064];
            // Keep the root-translation base shared across the interleaved model records.
            modelPositions = &g_BattleModels[0].rootTrans;
            position = (SVECTOR*)((u8*)modelPositions + target * (s32)sizeof(BattleModel));
            D_801B8068.vx = position->vx;
            D_801B8068.vy = position->vy;
            D_801B8078 = target;
            D_801B8068.vz = position->vz;
            angle = rand() % 0x1000;
            radius = g_BattleModels[D_801B8078].collisionRadius + 0x5DC;
            source = &D_801B8070;
            coordinate = D_801B8068.vx + ((rsin(angle) * radius) >> 12);
            source->vy = 0;
            D_801B8068.vx = coordinate;
            source->vx = coordinate;
            coordinate = D_801B8068.vz + ((rcos(angle) * radius) >> 12);
            D_801B8068.vz = coordinate;
            D_801B8070.vz = coordinate;
            ((SVECTOR*)((u8*)modelPositions + effect->CallbackArg * (s32)sizeof(BattleModel)))->vx = source->vx;
            ((SVECTOR*)((u8*)modelPositions + effect->CallbackArg * (s32)sizeof(BattleModel)))->vy = D_801B8070.vy;
            ((SVECTOR*)((u8*)modelPositions + effect->CallbackArg * (s32)sizeof(BattleModel)))->vz = D_801B8070.vz;
            rotations = modelPositions - 1;
            ((SVECTOR*)((u8*)rotations + effect->CallbackArg * (s32)sizeof(BattleModel)))->vx = 0;
            ((SVECTOR*)((u8*)rotations + effect->CallbackArg * (s32)sizeof(BattleModel)))->vy = angle;
            ((SVECTOR*)((u8*)rotations + effect->CallbackArg * (s32)sizeof(BattleModel)))->vz = 0;
            D_801B8066 = D_801B8050[D_801B8064] - D_801B8038[D_801B8064];
            // The camera matrix pointer follows rootTrans, then the bone transforms.
            parts = (BattleModelSub*)((u8*)modelPositions + 0xC);
            BattleSpawnBlinkEffect((s32)((BattleModelSub*)((u8*)parts + D_801B807C * (s32)sizeof(BattleModel)) +
                                         g_BattleModels[D_801B807C].boneIndices[6]),
                                   0xC8, 0x208020, 4, D_801B8038[D_801B8064 + 1] - D_801B8038[D_801B8064]);
        }
        if (D_801B8066 > 0) {
            D_801B8066--;
            if (D_801B8066 == 0) {
                event = BattleEventQueuePush(0xA);
                eventTarget = D_801B8078;
                eventIndex = D_801B8064;
                event[0] = eventTarget;
                event[8] = eventIndex;
                BattleGetPartPosition(D_801B8078, g_BattleModels[D_801B8078].boneIndices[0],
                                      &g_BattleEffectSlots[BattleEffectRegister(func_801B0088)].SourcePos);
                g_AkaoCmd.opcode = 0x21;
                g_AkaoCmd.params[0] = BattlePositionToStereoPan(&D_801B8070);
                g_AkaoCmd.params[1] = 0x159;
                g_AkaoCmd.params[2] = 0x142;
                AkaoExec();
                D_801B8064++;
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x82) {
            BattleFixedPointRampUpdateInit(0, 0xA);
            effect->StartFrame = -1;
        }
    }
}

void func_801B0140(void);
extern u8 D_800F5B70;
extern u8 D_800F5B71;
extern u8 D_800F5B72;
extern u_long D_801B06D8[];
extern s16 D_801C8084;
extern SVECTOR D_801C8088;

void func_801B061C(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0028);
    BattleSetLoadTimToVram(D_801B06D8, 0, 0, 0);
    D_801C8084 = (s16)targetMask;
    BattleEntityGetCenter(targetMask, &D_801C8088);
    g_BattleEffectSlots[BattleEffectRegister(func_801B0140)].CallbackArg = (s16)callbackArg;
    D_800F5B71 = 0;
    D_800F5B72 = 0;
    D_800F5B70 = 0x40;
    BattleFixedPointRampUpdateInit(0x1000, 0xA);
}
