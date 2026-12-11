//! PSYQ=3.3 CC1=2.6.3
#include "battle_private.h"
#include <libetc.h>
#include <libgpu.h>
#include <psxsdk/inline_c.h>

void BattleLoadPlayerFinish(void);
void func_800B8B48(void);
void BattleEffectModelTick(void);
s32 BattleEventQueuePop(s16** event);
void BattleTriggerActorFlashMode2(s32 actor);
extern Yamada D_800E8C90[];
extern s8 D_800F8378;
void BattleGetModelBoneNumAndInitBones(s16* count, u16* data, s16 actor);
void BattleGetWeaponBoneNumAndInitBones(s16* count, u16* data, s16 actor);
void BattleBoneSetParentMatrix(MATRIX* parent, BattleModelSub* bone);

static void func_800B37A0(void);
void func_800B383C(void);
void func_800B3FFC(void);
void func_800B430C(void);
void func_800C57B0(void);
void func_800BB4F8(void);
s32 func_800C60F4(void);
static void func_800B37EC(void);
static void BattleLoadFirstEnemy(void);
static void BattleLoadSeffects(void);
static void BattleEnemyInitBonesAndAnims(void);
static void BattlePlayersInitBonesAndAnims(void);
static void func_800B3E2C(void);
static s32 func_800B3FAC(s32 arg0);
static void BattleQueue1ClearTargs(void);
static void BattleUpdateRender(void);
static void func_800B8360(s32 arg0);
static void func_800B85E0();
static void func_800B88CC(s32 arg0);
void func_800B8E48(s32 arg0);
static void func_800BA24C(void);
static void func_800BA4C8(void);
void func_800B9568(void);
void func_800BA598(s16 actor);
static void func_800BB030(s16 arg0);
void BattleQueue1CameraInit(void);
static void func_800BB75C(BattleWorldView* view, MATRIX* camera, SVECTOR* cameraPos, SVECTOR* cameraTarget);
static void func_800BB804(void);
static void func_800BB864(void);
s32 BattleDetachedRegister(void (*callback)(void));
s32 BattleMovementRegister(void (*callback)(void));
static s32 BattleCameraRegister(void (*callback)(void));
static void BattleCallbacksReset(void);
static void BattleCameraResetCallbacks(void);
static void BattleEffectUpdate(void);
static void BattleMovementUpdate(void);
static void BattleDetachedUpdate(void);
static void BattleCameraUpdate(void);
static void func_800C0410(void);
static void func_800C0900(void);
static void BattleGet4DigitsFromValue(s16 arg0, s16* arg1);
static void func_800C4D10(void);
DR_MODE* func_800C4DC8(s16 x, s16 y, s16 w, s16 h, s32* colors);
static void BattleStoreUnitClut(u_long* pTim, s32 palIndex);
static void func_800C627C(void);
void func_800C62F4(u8 arg0);
static void func_800BC81C(s16 arg0, s16 arg1);
static void BattleLoadSecondEnemy(void);
static void func_800B950C(void);
void BattleFadeOutUntargetedEnemies(void);
void func_800C679C(void);
void BattleLoadEffectModel(void);
void BattleFadeInAfterSummon(void);
void BattleFadeInUntargetedEnemies(void);
static void func_800C74A4(void);
void BattleUnitInitBonesAndMatrixes(s16 actor, void* arg1, s32 arg2);
void func_800B905C(void);
void func_800B91CC(void);
void BattleParseEnemyModels(void);
void func_800BC8B0(s16 arg0);
void func_800C5CC0(void);
static void BattleLoadSecondPlayer(void);
void BattleLoadPlayerModel(s32 actor);
void BattleLoadPlayerTexture(s32 actor);
void BattleLoadThirdPlayer(void);
static void func_800C5BEC(void);
void BattleModelStartFades(s16 actor);
void func_800B5FE8(s16 actor);
void BattleModelFadeOutTick(void);
void BattleModelFadeInTick(void);
static void func_800BB89C(void);
void func_800BCA58(s16 category);
void func_800B8EE4(void);
void func_800C61C0(void);
static void BattleUpdateMatrixWithSelfAndParentAndSetToGte(BattleModelSub* modelSub);

// The scratchpad at 0x1F800020 while a bone is composed
typedef struct {
    /* 0x00 */ MATRIX* parent;
    /* 0x04 */ MATRIX m;
} BattleBoneScratch; // size:0x24
void func_800C1104(void);
void func_800BA360(s32 arg0, u_long** arg1, s32 arg2, s32 arg3);
void func_800BCB1C(u8 arg0, s16 arg1, s16 arg2);
void func_800BEA38(u8 arg0, s16 arg1, s16 arg2);
void func_800C0DD8(s16 actor, s32 categoryArg, s32 flagsArg);
s32 func_800C0314(s32 arg0, s32 actor);
static void func_800C5468(u8 arg0);
void func_800C5170(u8 arg0);
static u_long* func_800C5004(u8 r, u8 g, u8 b);
static u_long* func_800C5040(u8 r, u8 g, u8 b, s32 tpage, u_long* ot);
void func_800C55B8(void);

// MAGIC/ summon entrypoints that are not named yet
EffectModel* func_801B0038(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0040(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0040_2(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0040_3(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0040_4(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0040_5(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0040_6(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0040_7(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0040_8(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0040_9(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0040_10(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0040_11(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0040_12(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0040_13(s32 targetMask, s32 callbackArg);
void func_801B0050(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0054(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0060(s32 targetMask, s32 callbackArg);

// MAGIC/ entrypoints of other effects with a model, not named yet
EffectModel* func_801B0054_9(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0054_2(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0054_3(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0054_4(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0054_5(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0054_6(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0054_7(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0054_8(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0084(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0084_2(s32 targetMask, s32 callbackArg);
EffectModel* func_801B00B4(s32 targetMask, s32 callbackArg);
EffectModel* func_801B00E8(s32 targetMask, s32 callbackArg);
EffectModel* func_801B04C0(s32 targetMask, s32 callbackArg);
EffectModel* func_801B0498(s32 targetMask, s32 callbackArg);

void BattleNormalStartSeq(void) {
    s32 i;

    g_cDb = g_db;
    D_801031E4 = 0;
    g_dbIndex = 0;
    D_80162084 = 0x200;
    func_800B383C();
    func_800B430C();
    VSync(0);
    SetDispMask(0);
    D_800F9F34 = 0;
    *(s8*)&g_BattleWorldView.u.sub.unk34 = 0;
    D_800FA6A0 = 0;
    func_800B37A0();
    func_800B3E2C();
    BattleQueue1CameraInit();
    BattleDetachedRegister(func_800C4D10);
    BattleUpdateRender();
    BattleUpdateRender();
    // the battle swirl ends in the VSync callback, which PSY-Z runs only
    // inside VSync (WAIT_VSYNC_CALLBACK, include/game.h)
    do {
        WAIT_VSYNC_CALLBACK();
    } while (D_80095DD4);
    func_800B37EC();
    SetDispMask(1);
    while (1) {
        switch (D_80163C7C) {
        case 0:
            D_801635FC = 0x3D;
            BattleLoadFirstEnemy();
            BattleUpdateRender();
            D_80163C7C = 1;
            break;
        case 1:
            BattleUpdateRender();
            if (D_800F7DF4.count == (u8)D_80166F64 && D_801518DC == 0) {
                BattleLoadSeffects();
                BattleParseEnemyModels();
                D_80163C7C = 6;
            }
            break;
        case 6:
            BattleUpdateRender();
            BattleEnemyInitBonesAndAnims();
            for (i = 4; i < D_800F7DF4.enemyCount + 4; i++) {
                g_BattleModels[i].animControlFlags |= 4;
            }
            D_80163C7C = 2;
            break;
        case 2:
            BattleUpdateRender();
            if ((u8)D_80166F64 == 3 && D_801518DC == 0) {
                BattlePlayersInitBonesAndAnims();
                D_80163C7C = 3;
                g_BattleModels[0].animControlFlags |= 4;
                g_BattleModels[1].animControlFlags |= 4;
                g_BattleModels[2].animControlFlags |= 4;
            }
            break;
        case 3:
            BattleUpdateRender();
            if (D_801635FC == 0) {
                D_80163C7C = 4;
                func_800C61C0();
            }
            break;
        default:
            return;
        }
    }
}

extern u8 D_80163F30;

void BattleNextStartSeq(void) {
    s32 i;
    volatile s32 waiting;

    D_80163C7C = 5;
    for (i = 4; i < 10; i++) {
        g_BattleModels[i].specialFlags = (g_BattleModels[i].specialFlags | 0x40) & 0x7F;
    }
    BattlePlaySavemapDoneSound();
    func_800B3FFC();
    D_80163F30 = 0x54;
    g_BattleActionQueue[D_801590E0].unk8 = -2;
    BattleQueue1CameraInit();
    waiting = 1;
    D_800F7ED4 = 0;
    D_800F9D9C = 0;
    D_800F9D98 = 0;
    while (waiting) {
        waiting = 1;
        if (!(D_80151200[4].D_8015120C & 0x20) && !(D_80151200[5].D_8015120C & 0x20) &&
            !(D_80151200[6].D_8015120C & 0x20) && !(D_80151200[7].D_8015120C & 0x20) &&
            !(D_80151200[8].D_8015120C & 0x20) && !(D_80151200[9].D_8015120C & 0x20)) {
            waiting = 0;
        }
        BattleUpdateRender();
    }
    for (i = 4; i < 10; i++) {
        func_800B5AAC(i & 0xFF);
    }
    D_80163C7C = 7;
    while (1) {
        switch (D_80163C7C) {
        case 7:
            D_801635FC = 0x1E;
            BattleLoadFirstEnemy();
            BattleUpdateRender();
            D_80163C7C = 8;
            break;
        case 8:
            BattleUpdateRender();
            if (D_800F7DF4.count == (u8)D_80166F64 && D_801518DC == 0) {
                BattleParseEnemyModels();
                D_80163C7C = 9;
            }
            break;
        case 9:
            BattleUpdateRender();
            BattleEnemyInitBonesAndAnims();
            for (i = 4; i < D_800F7DF4.enemyCount + 4; i++) {
                g_BattleModels[i].animControlFlags |= 4;
            }
            D_80163C7C = 10;
            break;
        case 10:
            BattleUpdateRender();
            if (D_801635FC == 0) {
                D_80163C7C = 4;
            }
            break;
        default:
            return;
        }
    }
}

typedef struct {
    u32 numOffsets;
    u32 skeletonOffset;
    u32 settingsAddress;
} BattleModelFileHeader;

// Runs the script of each enemy after the first four more times than the one
// before it, so that their first animations start out of step.
void BattleEnemyPlayInitAnims(void) {
    s32 actor;
    s32 count;
    s32 i;
    u8* data;

    if (!(g_BattleData.activeEncounter.setup.flags & SETUP_UNK2)) {
        count = 4;
        for (actor = START_ENEMY + 1; actor < D_800F7DF4.enemyCount + START_ENEMY; actor++) {
            for (i = 0; i < count; i++) {
                data = D_800F8384[D_800F7DF4.enemies[actor - START_ENEMY].modelIndex];
                BattleExecuteUnitAnimScript(
                    actor, ((BattleModelFileHeader*)data)->settingsAddress + 0x68, data + 0xC, data);
            }
            count += 4;
        }
    }
}

// one-shot setup call centered on the 320x240 screen
static void func_800B37A0(void) {
    func_800D91DC(0x140, 0xF0, D_80162084, D_800FA6A0, g_BattleWorldView.u.sub.unk34, D_800F9F34);
}

static void func_800B37EC(void) {
    D_80162094 = 4;
    BattleSetVsyncMode(4);
    BattleMenuInit();
    BattleMenuWidgetOpen(-1, -1, 0);
    D_80095DD4 = 2;
}

extern Yamada D_800E7D50[];
extern Yamada D_800E7D98[];
extern u8 D_801590E4[];

// Load stage files
void func_800B383C(void) {
    func_800B3FFC();
    SysCdromLoadLzs(*&D_800E7D50[D_800FA6D0].loc, *&D_800E7D50[D_800FA6D0].len, (u_long*)0x801A0000, NULL);
    SysCdromLoadLzs(*&D_800E7D98[g_BattleData.activeEncounter.setup.stageID].loc,
                    *&D_800E7D98[g_BattleData.activeEncounter.setup.stageID].len, (u_long*)0x801B0000, NULL);
    func_800BB4F8();
    func_8001C3CC(D_801590E4, (void*)0x801B0000, 0x8D04);
    DrawSync(0);
}

// load stage entry i (D_800F7DF4.modelIds[0]) into VRAM staging via SysCdromStartLoadLzs
static void BattleLoadFirstEnemy(void) {
    s32 i = D_800F7DF4.modelIds[0];

    SysCdromStartLoadLzs(*&D_800E8050[i].loc, *&D_800E8050[i].len, (u_long*)0x801B0000, &BattleLoadSecondEnemy);
    BattleCdromReadChain();
}

static void BattleLoadEnemyFinish(void) {
    BattleLoadEnemyTexture(2);
    BattleLoadEnemyModel(2);
    D_80166F64 = 3;
}

// third link of the stage-load chain (BattleLoadFirstEnemy -> BattleLoadSecondEnemy ->
// here -> BattleLoadEnemyFinish): unpack the part just read into the staging buffer,
// record where the next part lands (D_800F8384[n + 4] = D_800F8384[n + 3] + size),
// advance the D_80166F64 phase counter BattleNormalStartSeq waits on, and queue the
// next part's read only while entries remain (D_800F7DF4 is the entry count)
static void BattleLoadThirdEnemy(void) {
    s32 size;
    s32 i;

    BattleLoadEnemyTexture(1);
    size = BattleLoadEnemyModel(1);
    D_80166F64 = 2;
    D_800F8384[5] = size + D_800F8384[4];
    if (D_800F7DF4.count >= 3U) {
        i = D_800F7DF4.modelIds[2];
        SysCdromStartLoadLzs(*&D_800E8050[i].loc, *&D_800E8050[i].len, (u_long*)0x801B0000, BattleLoadEnemyFinish);
        BattleCdromReadChain();
    }
}

// second link of the chain: unpack part 0 out of the staging buffer, then
// queue part 1's read
static void BattleLoadSecondEnemy(void) {
    s32 size;
    s32 i;

    D_800F8384[3] = D_80130200;
    BattleLoadEnemyTexture(0);
    size = BattleLoadEnemyModel(0);
    D_80166F64 = 1;
    D_800F8384[4] = size + D_800F8384[3];
    if (D_800F7DF4.count >= 2U) {
        i = D_800F7DF4.modelIds[1];
        SysCdromStartLoadLzs(*&D_800E8050[i].loc, *&D_800E8050[i].len, (u_long*)0x801B0000, BattleLoadThirdEnemy);
        BattleCdromReadChain();
    }
}

static void BattleLoadSecondPlayer(void) {
    s16* s0;
    u8** dst;
    s16 v1;
    s16 cmp;

    s0 = &D_800FA9C4[0].actor;
    v1 = *s0;
    dst = &D_800F8384[v1];
    *dst = D_80103200 + v1 * 0xF000;
    BattleLoadPlayerTexture(*s0);
    BattleLoadPlayerModel(*s0);
    cmp = D_800FA9C4[1].file;
    if (cmp != 0xC8) {
        SysCdromStartLoadLzs(*&D_800E8068[cmp].loc, *&D_800E8068[cmp].len, (u_long*)0x801B0000, BattleLoadThirdPlayer);
        BattleCdromReadChain();
        return;
    }
    D_80166F64 = 3;
}

void BattleLoadThirdPlayer(void) {
    s16* s0;
    u8** dst;
    s16 v1;
    s16 cmp;

    s0 = &D_800FA9C4[1].actor;
    v1 = *s0;
    dst = &D_800F8384[v1];
    *dst = D_80103200 + v1 * 0xF000;
    BattleLoadPlayerTexture(*s0);
    BattleLoadPlayerModel(*s0);
    cmp = D_800FA9C4[2].file;
    if (cmp != 0xC8) {
        SysCdromStartLoadLzs(*&D_800E8068[cmp].loc, *&D_800E8068[cmp].len, (u_long*)0x801B0000, BattleLoadPlayerFinish);
        BattleCdromReadChain();
        return;
    }
    D_80166F64 = 3;
}

void BattleLoadPlayerFinish(void) {
    s16* slot;
    u8** dst;
    s16 actor;

    slot = &D_800FA9C4[2].actor;
    actor = *slot;
    dst = &D_800F8384[actor];
    *dst = D_80103200 + actor * 0xF000;
    BattleLoadPlayerTexture(*slot);
    BattleLoadPlayerModel(*slot);
    D_80166F64 = 3;
}

static void BattleLoadFirstPlayer(void) {
    Yamada* y;
    u_long* dst;

    dst = (u_long*)0x801B0000;
    BattleSetLoadTimToVram(dst, 0, 0, 0);
    y = &D_800E8068[D_800FA9C4[0].file];
    SysCdromStartLoadLzs(y->loc, *&D_800E8068[D_800FA9C4[0].file].len, dst, BattleLoadSecondPlayer);
    BattleCdromReadChain();
}

static void BattleLoadSeffects(void) {
    BattleSelectPlayerModelFiles();
    D_800F8384[6] = (u8*)D_800EA50C;
    SysCdromStartLoadLzs(LBA_ENEMY6_SEFFECT, 0xA800, (u_long*)0x801B0000, BattleLoadFirstPlayer);
    BattleCdromReadChain();
}

static void BattleEnemyInitBonesAndAnims(void) {
    BattleEnemyModelsUpdateBonesPosClut();
    BattleInitModelsAnimAndColor(4, 10);
    BattleEnemyPlayInitAnims();
}

static void BattlePlayersInitBonesAndAnims(void) {
    s32 i;

    BattlePlayerModelsUpdateBonesPos();
    BattleInitModelsAnimAndColor(0, 3);
    BattleInitModelsAnimAndColor(3, 3);
    if (g_BattleData.activeEncounter.setup.stageID == 57) {
        for (i = 0; i < 10; i++) {
            g_BattleModels[i].specialFlags |= BATTLE_MODEL_NO_SHADOW;
        }
    }
}

static void func_800B3E2C(void) {
    s32 i;
    u8 var_a0;

    D_80163C7C = 0;
    D_800F9D94 = 0;
    D_80162974 = 0;
    D_800F7DE4 = 1;
    D_800F837C = 0;
    D_801031E0 = 1;
    D_801590E0 = 0;
    D_801620A0 = 0;
    D_80163B38 = 0;
    D_801590CC = 0;
    D_800FA6D4 = 0;
    D_801517C4 = 0;
    D_801620A4 = 0;
    D_800FAFDC = 0;
    D_800F7ED4 = 0;
    D_800F9D9C = 0;
    D_800F9D98 = 0;
    D_801590D8 = 0;
    D_80166F58 = 0;
    D_801516A0 = 0;
    D_800F8380 = 0;
    for (i = 0; i < LEN(g_BattleModels); i++) {
        g_BattleModels[i].ready = 1;
    }
    for (i = 2; i >= 0; i--) {
        D_800F9F28[i] = 0;
    }
    var_a0 = D_801590CC;
    g_BattleModels[var_a0].attackEffectId = 0;
    g_BattleModelFadeFrames = 0xE;
    g_BattleActionQueue[D_801590E0].unk8 = -2;
    BattleCallbacksReset();
    func_800C5BEC();
}

// search the formation's 6 enemy slots for one whose enemyID matches arg0;
// if found, bump a counter and return 0, else return -1
static s32 func_800B3FAC(s32 arg0) {
    s32 i;
    u8* p = (u8*)&D_800F7DF4;

    for (i = 0; i < (s32)sizeof(g_BattleData.activeEncounter.formation); i += sizeof(FormationEntry)) {
        if (((FormationEntry*)((u8*)g_BattleData.activeEncounter.formation + i))->enemyID == arg0) {
            *p += 1;
            return 0;
        }
    }
    return -1;
}

void func_800B3FFC(void) {
    s32 i;
    s32 j;

    D_80163B3C = 0;
    D_800F7DF4.count = 0;
    D_800FA6D0 = g_BattleData.activeEncounter.setup.type;
    D_80163F30 = g_BattleData.activeEncounter.setup.cameraID;
    for (i = 0; i < 3; i++) {
        if (func_800B3FAC(i) == -1) {
            D_800F7DF4.modelIds[i] = -1;
        } else {
            D_800F7DF4.modelIds[i] = g_BattleData.activeEncounter.enemyModelIDs[i] + 0x14;
        }
    }
    D_800F7DF4.enemyCount = 0;
    for (j = 0; j < 6; j++) {
        if (g_BattleData.activeEncounter.formation[j].enemyID != -1) {
            D_800F7DF4.enemyCount++;
        }
    }
    for (i = 0; i < 6; i++) {
        D_800F7DF4.enemies[i].modelIndex = g_BattleData.activeEncounter.formation[i].enemyID;
        D_800F7DF4.enemies[i].position.vx = g_BattleData.activeEncounter.formation[i].x;
        D_800F7DF4.enemies[i].position.vy = g_BattleData.activeEncounter.formation[i].y;
        D_800F7DF4.enemies[i].position.vz = g_BattleData.activeEncounter.formation[i].z;
        D_800F7DF4.enemies[i].flags = g_BattleData.activeEncounter.formation[i].flags;
    }
    if (D_800F7DF4.modelIds[0] == -1) {
        for (i = 0; i < 6; i++) {
            if (D_800F7DF4.enemies[i].modelIndex != -1) {
                D_800F7DF4.enemies[i].modelIndex -= 1;
            }
        }
    }
    if (D_800F7DF4.modelIds[1] == -1) {
        for (i = 0; i < 6; i++) {
            if (D_800F7DF4.enemies[i].modelIndex != -1) {
                if (D_800F7DF4.enemies[i].modelIndex != 0) {
                    D_800F7DF4.enemies[i].modelIndex -= 1;
                }
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (D_800F7DF4.modelIds[0] == -1) {
            s32 second = D_800F7DF4.modelIds[1];
            s32 third = D_800F7DF4.modelIds[2];

            D_800F7DF4.modelIds[2] = D_800F7DF4.modelIds[0];
            D_800F7DF4.modelIds[0] = second;
            D_800F7DF4.modelIds[1] = third;
        }
    }
    for (i = 0; i < 2; i++) {
        if (D_800F7DF4.modelIds[1] == -1) {
            s32 third = D_800F7DF4.modelIds[2];

            D_800F7DF4.modelIds[2] = D_800F7DF4.modelIds[1];
            D_800F7DF4.modelIds[1] = third;
        }
    }
    for (i = 0; i < 6; i++) {
        if (D_800F7DF4.enemies[i].modelIndex != -1) {
            D_800F7DF4.enemies[i].modelIndex += 3;
        }
    }
}

extern s32 D_801590E8;
extern u8 D_800F5B70;
extern u8 D_800F5B71;
extern u8 D_800F5B72;
extern u8 D_800F5B73;

void func_800B430C(void) {
    s32 i;
    s32* offsets;
    u8* file;

    D_80163B44[0] = 0;
    D_80163B44[1] = 0x10;
    g_BattleWorldView.u.sub.trans.vx = g_BattleWorldView.u.sub.trans.vy = g_BattleWorldView.u.sub.trans.vz = 0;
    g_BattleWorldView.rot.vx = g_BattleWorldView.rot.vy = g_BattleWorldView.rot.vz = 0;
    for (i = 0; i < 10; i++) {
        D_800F8158[i].rot.vx = D_800F8158[i].rot.vy = D_800F8158[i].rot.vz = 0;
        D_800F8158[i].trans.vx = D_800F8158[i].trans.vy = D_800F8158[i].trans.vz = 0;
    }
    BattleBoneSetParentMatrix(&g_BattleWorldView.m, &D_800F8158[0]);
    offsets = &D_801590E8;
    file = (u8*)(offsets - 1);
    switch (file[*offsets]) {
    case 2:
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &D_800F8158[1]);
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &D_800F8158[2]);
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &D_800F8158[3]);
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &D_800F8158[4]);
        D_800F8158[4].trans.vy = 0x30D4;
        break;
    case 0:
        for (i = 0; i < 10; i++) {
            BattleBoneSetParentMatrix(&g_BattleWorldView.m, &D_800F8158[i]);
        }
        D_800F8158[2].trans.vz = 0x7530;
        D_800F8158[3].trans.vz = 0x4E20;
        D_800F8158[4].trans.vz = 0x2710;
        D_800F8158[6].trans.vz = -0x2710;
        D_800F8158[7].trans.vz = -0x4E20;
        D_800F8158[5].trans.vz = 0;
        D_800F8158[8].trans.vz = 0x63C0;
        break;
    case 4:
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &D_800F8158[6]);
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &D_800F8158[5]);
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &D_800F8158[4]);
    case 3:
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &D_800F8158[1]);
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &D_800F8158[2]);
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &D_800F8158[3]);
        break;
    }
    for (i = 0; i < 10; i++) {
        g_BattleModels[i].rootTrans.vx = g_BattleModels[i].rootTrans.vy = g_BattleModels[i].rootTrans.vz = 0;
        D_80151200[i].D_80151234 = 0;
    }
    D_800F5B73 = 0x1F;
    D_800F5B70 = D_800F5B71 = D_800F5B72 = 0;
    D_800F5B74 = 0;
    if (g_BattleData.activeEncounter.setup.stageID == 58) {
        func_800C57B0();
    }
}

extern ShortVectorXYZ D_800E8E84[9][NUM_PARTY];
extern s16 D_800E8F94[9][NUM_PARTY];
void BattlePlayerModifyDefaultPosByFormation(void) {
    s32 i;
    s32 formation;
    i = 0;
    formation = D_800FA6D0;
    do {
        if (g_BattleData.actors[i].D_801636BE & 1) {
            if (D_800E8F94[formation][i] == 0) {
                D_800E8E84[formation][i].vz += 0x204;
            } else {
                D_800E8E84[formation][i].vz -= 0x204;
            }
        }
        i++;
    } while (i < NUM_PARTY);
}

extern struct {
    u16 sceneId;
    u16 mode;
} D_800707BC;

void BattlePlayerSetDefaultRot(void) {
    s32 i;

    for (i = 0; i < NUM_PARTY; i++) {
        g_BattleModels[i].defaultRotX = D_800E8F94[D_800FA6D0][i];
        if (D_800FA6D0 == 2) {
            g_BattleModels[i].rootRot.vy = 0;
        } else if (D_800707BC.sceneId == 0x3D6) {
            g_BattleModels[i].defaultRotX = g_BattleModels[i].rootRot.vy = 0;
        } else {
            g_BattleModels[i].rootRot.vy = D_800E8F94[D_800FA6D0][i];
        }
        g_BattleModels[i].rootRot.vx = g_BattleModels[i].rootRot.vz = 0;
    }
}

typedef struct {
    u16 animDescOffset;
    u8 deathType;
    u8 unk3;
    u16 collisionRadius;
    u16 settings[3];
    u16 height;
    u16 unkE;
    u16 unk10;
    u8 boneIndices[16];
    u16 unk22;
    u32 dataOffsets[8];
    u16 values44[4];
    u16 values4C[6];
    u16 values58[6];
    u16 value64, unk66;
    u32 unk68[74];
} BattleModelSettings;

extern u8 D_800F9980;
extern ShortVectorXYZ D_800E8F28[9][2];
extern s16 D_800E8FCC[9][2];
void BattleStorePlayerAnimScriptsPtr(u8 actor);
void BattlePlayerInitModelWithSettings(u8 arg0);
void BattleModelUpdateAllBonesHeight(s16 actor, s32 delta);

void BattlePlayerModelsUpdateBonesPos(void) {
    s32 i;
    s32 j;
    s32 n;
    BattleModelSettings* settings;

    for (i = 2; i >= 0; i--) {
        D_80151200[i].D_80151232 = i;
    }
    ((BattleModelFileHeader*)D_800F8384[6])->settingsAddress += (u32)D_800F8384[6];
    settings = (BattleModelSettings*)((BattleModelFileHeader*)D_800F8384[6])->settingsAddress;
    for (j = 0; j < 74; j++) {
        settings->unk68[j] += ((BattleModelFileHeader*)D_800F8384[6])->settingsAddress;
    }
    for (j = 0; j < 8; j++) {
        settings->dataOffsets[j] += ((BattleModelFileHeader*)D_800F8384[6])->settingsAddress;
    }
    D_800F9980 = 0;
    for (i = 0; i < NUM_PARTY; i++) {
        if (g_BattleData.actors[i].charId != -1) {
            ((BattleModelFileHeader*)D_800F8384[i])->settingsAddress += (u32)D_800F8384[i];
            D_800F9980++;
        }
    }
    for (i = 0; i < NUM_PARTY; i++) {
        if (g_BattleData.actors[i].charId != -1) {
            settings = (BattleModelSettings*)((BattleModelFileHeader*)D_800F8384[i])->settingsAddress;
            for (j = 0; j < 74; j++) {
                settings->unk68[j] += ((BattleModelFileHeader*)D_800F8384[i])->settingsAddress;
            }
            for (j = 0; j < 8; j++) {
                settings->dataOffsets[j] += ((BattleModelFileHeader*)D_800F8384[i])->settingsAddress;
            }
            BattleStorePlayerAnimScriptsPtr(i);
        }
    }
    BattlePlayerInitModelWithSettings(0);
    BattlePlayerInitModelWithSettings(1);
    BattlePlayerInitModelWithSettings(2);
    BattleModelUpdateAllBonesHeight(0, 0);
    BattleModelUpdateAllBonesHeight(1, 0x10);
    BattleModelUpdateAllBonesHeight(2, 0x11);
    switch (D_800F9980) {
    case 1:
        BattlePlayerModifyDefaultPosByFormation();
        for (i = 0; i < NUM_PARTY; i++) {
            D_80163C80[i].vx = 0;
            D_80163C80[i].vy = D_800E8E84[D_800FA6D0][i].vy;
            D_80163C80[i].vz = D_800E8E84[D_800FA6D0][i].vz;
        }
        BattlePlayerSetDefaultRot();
        break;
    case 2:
        n = 0;
        for (i = 0; i < NUM_PARTY; i++) {
            if (g_BattleData.actors[i].charId != -1) {
                if (g_BattleData.actors[i].D_801636BE & 1) {
                    if (D_800E8FCC[D_800FA6D0][n] == 0) {
                        D_800E8F28[D_800FA6D0][n].vz += 0x204;
                    } else {
                        D_800E8F28[D_800FA6D0][n].vz -= 0x204;
                    }
                }
                n++;
            }
        }
        n = 0;
        for (i = 0; i < NUM_PARTY; i++) {
            if (g_BattleData.actors[i].charId != -1) {
                D_80163C80[i].vx = D_800E8F28[D_800FA6D0][n].vx;
                D_80163C80[i].vy = D_800E8F28[D_800FA6D0][n].vy;
                D_80163C80[i].vz = D_800E8F28[D_800FA6D0][n].vz;
                n++;
            }
        }
        n = 0;
        for (i = 0; i < NUM_PARTY; i++) {
            if (g_BattleData.actors[i].charId != -1) {
                g_BattleModels[i].defaultRotX = D_800E8FCC[D_800FA6D0][n];
                if (D_800FA6D0 == 2) {
                    g_BattleModels[i].rootRot.vy = 0;
                } else {
                    g_BattleModels[i].rootRot.vy = D_800E8FCC[D_800FA6D0][n];
                }
                n++;
                g_BattleModels[i].rootRot.vz = 0;
                g_BattleModels[i].rootRot.vx = 0;
            }
        }
        break;
    default:
        BattlePlayerModifyDefaultPosByFormation();
        for (i = 0; i < NUM_PARTY; i++) {
            D_80163C80[i].vx = D_800E8E84[D_800FA6D0][i].vx;
            D_80163C80[i].vy = D_800E8E84[D_800FA6D0][i].vy;
            D_80163C80[i].vz = D_800E8E84[D_800FA6D0][i].vz;
        }
        BattlePlayerSetDefaultRot();
        break;
    }
    for (i = 0; i < NUM_PARTY; i++) {
        D_80163784[i] = g_BattleData.actors[i].idleActionId;
    }
    for (i = 0; i < NUM_PARTY; i++) {
        g_BattleModels[i].rootTrans.vx = D_80163C80[i].vx;
        g_BattleModels[i].rootTrans.vy = D_80163C80[i].vy;
        g_BattleModels[i].rootTrans.vz = D_80163C80[i].vz;
    }
}

void BattlePlayerInitModelWithSettings(u8 arg0) {
    s16 actor;
    u8** data;
    BattleModelSettings* settings;
    s32 i;
    s32 index;
    u16 height;
    actor = arg0 & 0xFF;
    if (g_BattleData.actors[actor].charId != -1) {
        index = D_80151200[actor].D_80151232;
        data = &D_800F8384[index];
        BattleUnitInitBonesAndMatrixes(
            arg0 & 0xFF, (void*)(((BattleModelFileHeader*)*data)->skeletonOffset + (u_long)*data), 0);
        settings = (BattleModelSettings*)(u_long)(u32)((BattleModelFileHeader*)*data)->settingsAddress;
        g_BattleModels[actor].deathType = settings->deathType;
        g_BattleModels[actor].collisionRadius = settings->collisionRadius;
        g_BattleModels[actor].modelSetting1 = settings->settings[0];
        g_BattleModels[actor].modelSetting2 = settings->settings[1];
        g_BattleModels[actor].modelSetting3 = settings->settings[2];
        g_BattleModels[actor].animDescOffset = settings->animDescOffset;
        D_80151200[actor].height = settings->height;
        D_80151200[actor].unk28 = settings->unkE;
        height = settings->unk10;
        D_80151200[actor].D_8015122E = 0;
        D_80151200[actor].unk2A = height;
        D_80151200[actor].D_80151230 = settings->value64;
        for (i = 0; i < LEN(settings->values44); i++) {
            D_80151200[actor].values4[i] = settings->values44[i];
        }
        for (i = 0; i < LEN(settings->values4C); i++) {
            D_80151200[arg0 & 0xFF].camera[0][i] = settings->values4C[i];
            D_80151200[arg0 & 0xFF].camera[1][i] = settings->values58[i];
        }
        actor = arg0 & 0xFF;
        if (g_BattleModels[actor].deathType & 0x80) {
            BattleBoneSetParentMatrix(&g_BattleModels[actor].stageMatrix, D_800FA6D8[actor].unk8);
            BattleGetWeaponBoneNumAndInitBones(&D_800FA6D8[actor].unk3C, D_80163F34[actor], actor);
        }
        for (index = 0; index < LEN(settings->boneIndices); index++) {
            g_BattleModels[actor].boneIndices[index] = settings->boneIndices[index];
        }
    }
}

typedef struct {
    u32 numOffsets;
    // GCC 2.6 uses a zero-length array for the variable-length offset table.
    u32 offsets[0];
} BattleEnemyOffsets;

typedef struct {
    s16 animDescOffset;
    u8 deathType;
    u8 unk3;
    u16 collisionRadius;
    u16 settings[3];
    u16 height;
    u16 unkE;
    u16 unk10;
    u8 boneIndices[16];
    u16 unk22;
    u32 dataOffsets[8];
    u16 values44[4];
    u16 values4C[6];
    u16 values58[6];
    u16 value64, unk66;
    u32 unk68[32];
} BattleEnemyModelSettings;

void BattleEnemyInitModelWithSettings(u8 arg0);
extern u8 D_80163788[];

void BattleParseEnemyModels(void) {
    s32 i;
    s32 j;
    BattleEnemyModelSettings* settings;

    for (i = 4; i < D_800F7DF4.enemyCount + 4; i++) {
        D_80151200[i].D_80151232 = 0;
    }
    for (i = 3; i < D_800F7DF4.count + 3; i++) {
        ((BattleModelFileHeader*)D_800F8384[i])->settingsAddress += (u32)D_800F8384[i];
    }
    for (i = 3; i < D_800F7DF4.count + 3; i++) {
        settings = (BattleEnemyModelSettings*)((BattleModelFileHeader*)D_800F8384[i])->settingsAddress;
        for (j = 0; j < 8; j++) {
            settings->dataOffsets[j] += ((BattleModelFileHeader*)D_800F8384[i])->settingsAddress;
        }
    }
    for (i = 3; i < D_800F7DF4.count + 3; i++) {
        settings = (BattleEnemyModelSettings*)((BattleModelFileHeader*)D_800F8384[i])->settingsAddress;
        for (j = 0; j < 32; j++) {
            settings->unk68[j] += ((BattleModelFileHeader*)D_800F8384[i])->settingsAddress;
        }
    }
    for (i = 4; i < D_800F7DF4.enemyCount + 4; i++) {
        BattleEnemyInitModelWithSettings(i);
    }
    for (i = 4; i < D_800F7DF4.enemyCount + 4; i++) {
        D_80163788[i - 4] = g_BattleData.actors[i].idleActionId;
        D_80163C80[i].vx = D_800F7DF4.enemies[i - 4].position.vx;
        D_80163C80[i].vy = D_800F7DF4.enemies[i - 4].position.vy;
        D_80163C80[i].vz = D_800F7DF4.enemies[i - 4].position.vz;
        g_BattleModels[i].rootRot.vx = g_BattleModels[i].rootRot.vz = 0;
        switch (D_800FA6D0) {
        case 1:
            g_BattleModels[i].defaultRotX = 0x800;
            g_BattleModels[i].rootRot.vy = 0;
            break;
        case 3:
        case 5:
        case 6:
        case 7:
            if (D_80163C80[i].vz < 0) {
                g_BattleModels[i].defaultRotX = g_BattleModels[i].rootRot.vy = 0;
            } else {
                g_BattleModels[i].defaultRotX = g_BattleModels[i].rootRot.vy = 0x800;
            }
            break;
        case 2:
        case 4:
        default:
            if (D_80163C80[i].vz < 0) {
                g_BattleModels[i].defaultRotX = g_BattleModels[i].rootRot.vy = 0x800;
            } else {
                g_BattleModels[i].defaultRotX = g_BattleModels[i].rootRot.vy = 0;
            }
            break;
        }
    }
}

void BattleEnemyInitModelWithSettings(u8 arg0) {
    s16 actor;
    s32 model;
    u8** data;
    BattleEnemyModelSettings* settings;
    s32 i;
    u8* flags;
    BattleModel* modelState;
    actor = arg0 & 0xFF;
    if (D_80151200[actor].D_80151232 == 6) {
        model = 6;
    } else {
        model = D_800F7DF4.enemies[actor - START_ENEMY].modelIndex;
    }
    data = D_800F8384;
    data += model;
    BattleUnitInitBonesAndMatrixes(
        arg0 & 0xFF, (void*)(((BattleModelFileHeader*)*data)->skeletonOffset + (u_long)*data), 1);
    arg0 &= 0xFF;
    actor = arg0;
    settings = (BattleEnemyModelSettings*)(u_long)(u32)((BattleModelFileHeader*)*data)->settingsAddress;
    g_BattleModels[actor].deathType = settings->deathType;
    g_BattleModels[actor].collisionRadius = settings->collisionRadius;
    g_BattleModels[actor].modelSetting1 = settings->settings[0];
    g_BattleModels[actor].modelSetting2 = settings->settings[1];
    g_BattleModels[actor].modelSetting3 = settings->settings[2];
    modelState = &g_BattleModels[actor];
    modelState->colorB = 0;
    modelState->colorG = 0;
    g_BattleModels[actor].colorR = 0;
    g_BattleModels[actor].animDescOffset = *(u16*)((u8*)&D_800F7DF4 + (model - 2) * sizeof(s32));
    if (settings->animDescOffset != 0) {
        g_BattleModels[actor].deathType |= 0x40;
    }
    D_80151200[actor].height = settings->height;
    D_80151200[actor].unk28 = settings->unkE;
    D_80151200[actor].unk2A = settings->height - 0x384;
    D_80151200[actor].D_8015122E = 0;
    D_80151200[actor].D_80151230 = settings->value64;
    for (i = 0; i < LEN(settings->values44); i++) {
        D_80151200[actor].values4[i] = settings->values44[i];
    }
    for (i = 0; i < LEN(settings->values4C); i++) {
        D_80151200[arg0 & 0xFF].camera[0][i] = settings->values4C[i];
        D_80151200[arg0 & 0xFF].camera[1][i] = settings->values58[i];
    }
    actor = arg0 & 0xFF;
    g_BattleData.actors[actor].D_801636BC = g_BattleModels[actor].deathType & 0x3F;
    if (g_BattleModels[actor].deathType & 0x80) {
        BattleBoneSetParentMatrix(&g_BattleModels[actor].stageMatrix, D_800FA6D8[actor].unk8);
        BattleGetWeaponBoneNumAndInitBones(
            &D_800FA6D8[actor].unk3C,
            (u16*)(((BattleEnemyOffsets*)D_800F8384[model])
                       ->offsets[((BattleEnemyOffsets*)D_800F8384[model])->numOffsets - 2] +
                   (u_long)D_800F8384[model]),
            actor);
    }
    model = 0;
    flags = g_BattleModels[actor].boneIndices;
    for (; model < LEN(settings->boneIndices); model++) {
        *flags++ = settings->boneIndices[model];
    }
}

void BattleModelUpdateAllBonesHeight(s16 actor, s32 delta);

void BattleEnemyModelsUpdateBonesPosClut(void) {
    s32 i;
    s32 j;

    for (i = 0; i < D_800F7DF4.count; i++) {
        for (j = 4; j < NUM_BATTLE_ACTOR; j++) {
            if (g_BattleModels[j].animDescOffset == D_800F7DF4.modelIds[i]) {
                if (g_BattleData.activeEncounter.setup.stageID == 0x4E) {
                    BattleModelUpdateAllBonesHeight(j, (s16)(i + 0x13));
                } else {
                    BattleModelUpdateAllBonesHeight(j, (s16)(i + 0x12));
                }
                break;
            }
        }
    }
    g_BattleModels[EFFECT_MODEL_SLOT].clutOffset = 0x240;
    if (g_BattleData.activeEncounter.setup.stageID == 0x4E) {
        g_BattleModels[4].clutOffset = 0;
    } else {
        g_BattleModels[4].clutOffset = 0x300;
    }
    g_BattleModels[5].clutOffset = 0x3C0;
    g_BattleModels[6].clutOffset = 0x480;
    g_BattleModels[7].clutOffset = 0x540;
    g_BattleModels[8].clutOffset = 0x600;
    g_BattleModels[9].clutOffset = 0x6C0;
    for (i = 4; i < NUM_BATTLE_ACTOR; i++) {
        BattleBoneSetParentMatrix(&g_BattleModels[i].stageMatrix, &g_BattleModels[i].boneTransforms[49]);
        g_BattleModels[i].rootTrans.vx = D_80163C80[i].vx;
        g_BattleModels[i].rootTrans.vy = D_80163C80[i].vy;
        g_BattleModels[i].rootTrans.vz = D_80163C80[i].vz;
    }
}

void func_800B5AAC(s32 arg0) {
    u8 actor = arg0 & 0xFF;
    Unk80151200* state;
    s32 i;
    g_BattleModels[actor].rootTrans.vx = D_80163C80[actor].vx;
    g_BattleModels[actor].rootTrans.vy = D_80163C80[actor].vy;
    g_BattleModels[actor].rootTrans.vz = D_80163C80[actor].vz;
    g_BattleModels[actor].scale = 0x1000;
    state = &D_80151200[actor];
    state->D_8015123C = 0x1000;
    state->D_8015123A = 0x1000;
    D_80151200[actor].D_80151238 = 0x1000;
    D_80151200[actor].D_8015120C = 0;
    D_80151200[actor].D_80151200 = 0;
    for (i = 0; i < g_BattleModels[actor].numBones; i++) {
        g_BattleModels[actor].boneTransforms[i].trans.vy = 0;
    }
}

void BattleLoadPlayerModel(s32 actor) {
    u32* data = (u32*)0x801B0000;
    ActiveCharacterData* player;
    u32 count;

    func_8001C3CC(D_80103200 + actor * 0xF000, data, data[data[0] - 16]);
    player = SysGetPartyPlayerStructureAddressByPartyId(actor);
    count = data[0];
    func_8001C3CC(D_80163F34[actor], (u8*)data + data[count + (player->weapon.weaponModel & 0xF) - 15], 0x1000);
}

s32 BattleLoadEnemyModel(s32 slot) {
    u32* data = (u32*)0x801B0000;

    func_8001C3CC(D_800F8384[slot + 3], data, data[data[0]]);
    return data[data[0]];
}

void BattleLoadEnemyTexture(s32 slot) {
    u32* data = (u32*)0x801B0000;
    u32 offset;
    s32 i;
    if (g_BattleData.activeEncounter.setup.stageID == 0x4E) {
        BattleSetLoadTimToVram((u_long*)(data[data[0]] + (u8*)data), (s16)(slot + 0x13), 0, 0);
    } else {
        BattleSetLoadTimToVram((u_long*)(data[data[0]] + (u8*)data), (s16)(slot + 0x12), 0, (s16)((slot + 3) * 3));
    }
    for (i = 4; i < D_800F7DF4.enemyCount + 4; i++) {
        if (D_800F7DF4.enemies[i - 4].modelIndex == slot + 3) {
            offset = data[0] * 4;
            BattleStoreUnitClut((u_long*)((u8*)data + *(u32*)((u8*)data + offset)), i);
        }
    }
}

void BattleLoadPlayerTexture(s32 actor) {
    s16 texture;
    s32 clutSlot;
    s16 clutOffset;
    u32* data;
    switch (actor) {
    case 0:
        texture = 0;
        clutSlot = 0;
        clutOffset = 0;
        break;
    case 1:
        texture = 16;
        clutSlot = 1;
        clutOffset = 192;
        break;
    case 2:
        texture = 17;
        clutSlot = 2;
        clutOffset = 384;
        break;
    }
    if (g_BattleData.actors[actor].charId != -1) {
        data = (u32*)0x801B0000;
        BattleSetLoadTimToVram((u_long*)((u8*)data + data[data[0] - 16]), texture, 0, (s16)(actor * 3));
        BattleStoreUnitClut((u_long*)((u8*)data + data[data[0] - 16]), clutSlot);
        g_BattleModels[actor].clutOffset = clutOffset;
        BattleBoneSetParentMatrix(&g_BattleModels[actor].stageMatrix, &g_BattleModels[actor].boneTransforms[49]);
    }
}

static void func_800B5FC4(s16 arg0) { BattleModelStartFades(arg0); }

void func_800B5FE8(s16 actor) {
    s32 i;
    u8* flags;
    for (i = 0; i < g_BattleModels[actor].numBones; i++) {
        g_BattleModels[actor].boneFlags[i] |= 8;
    }
    for (i = 0; i < D_800FA6D8[actor].unk3C; i++) {
        flags = (u8*)&D_800FA6D8[actor] + ((u8*)D_800FA6D8[0].unk3E - (u8*)&D_800FA6D8[0]);
        flags[i] |= 8;
    }
}

void BattleModelStartFades(s16 actor) {
    if (g_BattleModels[actor].animControlFlags & ANIM_CTRL_FADE_OUT) {
        g_BattleModels[actor].animControlFlags &= ~ANIM_CTRL_FADE_OUT;
        *(s32*)0x1F800000 = BattleMovementRegister(BattleModelFadeOutTick);
        g_BattleMovementSlots[*(s32*)0x1F800000].D_801620B2 = actor;
        g_BattleMovementSlots[*(s32*)0x1F800000].D_801620B0 = g_BattleModelFadeFrames;
        g_BattleModels[actor].blendAlpha = 0;
        g_BattleMovementSlots[*(s32*)0x1F800000].D_801620B4 = g_BattleModels[actor].colorR / g_BattleModelFadeFrames;
        g_BattleMovementSlots[*(s32*)0x1F800000].D_801620B6 = g_BattleModels[actor].colorG / g_BattleModelFadeFrames;
        g_BattleMovementSlots[*(s32*)0x1F800000].unkC = g_BattleModels[actor].colorB / g_BattleModelFadeFrames;
        g_BattleMovementSlots[*(s32*)0x1F800000].unkE = 0x1000 / g_BattleModelFadeFrames;
        func_800B5FE8(actor);
    }
    if (g_BattleModels[actor].animControlFlags & ANIM_CTRL_FADE_IN) {
        g_BattleModels[actor].animControlFlags &= ~ANIM_CTRL_FADE_IN;
        *(s32*)0x1F800000 = BattleMovementRegister(BattleModelFadeInTick);
        g_BattleMovementSlots[*(s32*)0x1F800000].D_801620B2 = actor;
        g_BattleMovementSlots[*(s32*)0x1F800000].D_801620B0 = g_BattleModelFadeFrames;
        g_BattleModels[actor].blendAlpha = 0x1000;
        g_BattleMovementSlots[*(s32*)0x1F800000].D_801620B4 = g_BattleModels[actor].colorR / g_BattleModelFadeFrames;
        g_BattleMovementSlots[*(s32*)0x1F800000].D_801620B6 = g_BattleModels[actor].colorG / g_BattleModelFadeFrames;
        g_BattleMovementSlots[*(s32*)0x1F800000].unkC = g_BattleModels[actor].colorB / g_BattleModelFadeFrames;
        g_BattleMovementSlots[*(s32*)0x1F800000].unkE = 0x1000 / g_BattleModelFadeFrames;
        if (actor == EFFECT_MODEL_SLOT) {
            D_80153BDD &= ~BATTLE_MODEL_HIDDEN;
            func_800B5FE8(EFFECT_MODEL_SLOT);
        }
        if (actor < START_ENEMY || D_800F7DF4.enemies[actor - START_ENEMY].flags & 1) {
            g_BattleModels[actor].specialFlags &= ~BATTLE_MODEL_HIDDEN;
        }
        func_800B5FE8(actor);
    }
}

void BattleModelFadeOutTick(void) {
    s16 actor = g_BattleMovementSlots[g_BattleMovementCursor].D_801620B2;
    *(s32*)0x1F800008 = actor;
    if (g_BattleMovementSlots[g_BattleMovementCursor].D_801620B0 == 0) {
        g_BattleModels[actor].blendAlpha = 0;
        g_BattleModels[actor].specialFlags |= 4;
        g_BattleMovementSlots[g_BattleMovementCursor].D_801620AC = -1;
        D_80151200[*(s32*)0x1F800008].D_80151235 = 0;
        return;
    }
    g_BattleModels[actor].blendAlpha += g_BattleMovementSlots[g_BattleMovementCursor].unkE;
    g_BattleModels[actor].colorR -= g_BattleMovementSlots[g_BattleMovementCursor].D_801620B4;
    g_BattleModels[*(s32*)0x1F800008].colorG -= g_BattleMovementSlots[g_BattleMovementCursor].D_801620B6;
    g_BattleModels[*(s32*)0x1F800008].colorB -= g_BattleMovementSlots[g_BattleMovementCursor].unkC;
    D_80151200[*(s32*)0x1F800008].D_80151235 = 1;
    g_BattleMovementSlots[g_BattleMovementCursor].D_801620B0--;
}

void BattleModelFadeInTick(void) {
    s16 actor = g_BattleMovementSlots[g_BattleMovementCursor].D_801620B2;
    s32 i;
    *(s32*)0x1F800008 = actor;
    if (g_BattleMovementSlots[g_BattleMovementCursor].D_801620B0 == 0) {
        g_BattleModels[actor].blendAlpha = 0;
        for (i = 0; i < g_BattleModels[*(s32*)0x1F800008].numBones; i++) {
            g_BattleModels[*(s32*)0x1F800008].boneFlags[i] &= 0xF7;
        }
        for (i = 0; i < D_800FA6D8[*(s32*)0x1F800008].unk3C; i++) {
            D_800FA6D8[*(s32*)0x1F800008].unk3E[i] &= 0xF7;
        }
        g_BattleMovementSlots[g_BattleMovementCursor].D_801620AC = -1;
        D_80151200[*(s32*)0x1F800008].D_80151235 = 0;
        g_BattleModels[*(s32*)0x1F800008].animControlFlags |= 0x20;
        return;
    }
    g_BattleModels[actor].blendAlpha -= g_BattleMovementSlots[g_BattleMovementCursor].unkE;
    g_BattleModels[actor].colorR += g_BattleMovementSlots[g_BattleMovementCursor].D_801620B4;
    g_BattleModels[*(s32*)0x1F800008].colorG += g_BattleMovementSlots[g_BattleMovementCursor].D_801620B6;
    g_BattleModels[*(s32*)0x1F800008].colorB += g_BattleMovementSlots[g_BattleMovementCursor].unkC;
    D_80151200[*(s32*)0x1F800008].D_80151235 = 1;
    g_BattleMovementSlots[g_BattleMovementCursor].D_801620B0--;
}

void BattleInitModelsAnimAndColor(s32 first, s32 end) {
    s32 actor;
    Unk80151200* state;
    u8* animControl;
    s32 stateOffset;
    s32 modelIndex;
    s32 one;
    s16 scale;
    actor = first;
    if (actor >= end) {
        return;
    }
    one = 1;
    scale = 0x1000;
    stateOffset = actor * (s32)sizeof(Unk80151200);
    modelIndex = actor;
    animControl = (u8*)&g_BattleModels[modelIndex].animControlFlags;
    for (; actor < end; actor++) {
        g_BattleModels[modelIndex].unk24 = 31;
        g_BattleModels[modelIndex].specialFlags = 0x80;
        g_BattleModels[modelIndex].blendAlpha = 0;
        g_BattleModels[modelIndex].colorR = 0;
        g_BattleModels[modelIndex].colorG = 0;
        g_BattleModels[modelIndex].colorB = 0;
        if (actor >= START_ENEMY) {
            if (!(D_800F7DF4.enemies[modelIndex - START_ENEMY].flags & 4)) {
                g_BattleModels[modelIndex].specialFlags = 0;
            }
            if (!(D_800F7DF4.enemies[modelIndex - START_ENEMY].flags & 1)) {
                g_BattleModels[modelIndex].specialFlags |= 4;
            }
        }
        state = (Unk80151200*)((u8*)D_80151200 + stateOffset);
        *animControl = one;
        g_BattleModels[modelIndex].animId = 0;
        g_BattleModels[modelIndex].scale = scale;
        state->D_8015123C = scale;
        state->D_8015123A = scale;
        ((Unk80151200*)((u8*)D_80151200 + stateOffset))->D_80151238 = scale;
        g_BattleModels[modelIndex].ready = one;
        ((Unk80151200*)((u8*)D_80151200 + stateOffset))->D_80151233 = 0;
        stateOffset += sizeof(Unk80151200);
        animControl += sizeof(BattleModel);
        modelIndex++;
    }
}

// drains g_BattleActionQueue (12-byte entries, -1-terminated, index D_801590E0), one
// entry per pass, dispatched by a type byte (0-5, jtbl_800A05FC):
//   0 callback-driven step (BattleDetachedRegister(&func_800C494C)), immediate
//   1 gated on D_800F7DE4: walks a linked status list (g_BattleQueueTargets/1/2),
//     looks like "hide next status icon" (sets D_800FA6D4/D_80161EEC/
//     D_800F99E8 icon slots, or 0xF when the list is exhausted)
//   2 func_800C5C18(4 entry fields), immediate -- shape matches a sound cue
//   3 gated on D_800F7DE4: same linked-list shape as case 1, opposite flag
//     direction -- looks like "show next status icon"
//   4 gated on D_800F7DE4: HP-counter tick-animation init -- writes to PS1
//     scratchpad (0x1F800004/8), computes abs(diff)/entryField, stores
//     start/target/increment into a g_BattleEffectSlots slot (allocated via
//     BattleEffectRegister)
//   5 immediate: sets a per-actor "step complete" flag, conditionally
//     copies animation-state fields
// D_800F7DE4 (the gate for cases 1/3/4) is set once per frame by
// BattleUpdateRender below, once all actor slots are ready -- so this function
// is a generic "process the next queued visual/counter effect, one per
// frame" drainer, not itself the source of any particular command's
// damage/effect. See BattleActionType14's comment in battle.c: opcode 0x14 just
// spins this to drain whatever's already queued
extern u8 D_800F9774;
extern u8 D_800FAFE0;
extern u8 D_80161EEC;
void func_800C494C(void);
static void func_800C5694(void);
void func_800C5C18(s32 arg0, u8 arg1, s32 arg2, s32 arg3);
void BattleQueue1InitPlayAnim(void);
void BattleQueue1AddNewTarg(void);
void BattleQueue1UpdateTargMasks(void);

void BattleQueue1Execute(void) {
    s32 slot;
    u8 actor;

    while (g_BattleActionQueue[D_801590E0].actionId != -1) {
        switch (g_BattleActionQueue[D_801590E0].unk1) {
        case 5:
            g_BattleModels[g_BattleActionQueue[D_801590E0].actionId].animControlFlags |= 0x20;
            D_80151200[g_BattleActionQueue[D_801590E0].actionId].D_80151200 =
                g_BattleData.actors[g_BattleActionQueue[D_801590E0].actionId].D_801636C0;
            if (D_80151200[g_BattleActionQueue[D_801590E0].actionId].D_80151200 != 0x10 &&
                D_80151200[g_BattleActionQueue[D_801590E0].actionId].D_80151200 != 0x20) {
                g_BattleModels[g_BattleActionQueue[D_801590E0].actionId].rootRot.vy =
                    g_BattleModels[g_BattleActionQueue[D_801590E0].actionId].defaultRotX;
            }
            BattleUpdateRender();
            D_801590E0++;
            break;
        case 0:
            BattleDetachedRegister(func_800C494C);
            BattleUpdateRender();
            D_801590E0++;
            break;
        case 2:
            func_800C5C18(g_BattleActionQueue[D_801590E0].unk6, g_BattleActionQueue[D_801590E0].unk5,
                          (u8)g_BattleActionQueue[D_801590E0].unk3, (u8)g_BattleActionQueue[D_801590E0].unk2);
            BattleUpdateRender();
            D_801590E0++;
            break;
        case 4:
            if (D_800F7DE4) {
                D_800F7DE4 = 0;
                *(s32*)0x1F800004 = g_BattleActionQueue[D_801590E0].unk5 << 8;
                *(s32*)0x1F800008 = g_BattleModels[g_BattleActionQueue[D_801590E0].actionId].scale;
                slot = BattleEffectRegister(func_800C5694);
                if (*(s32*)0x1F800004 < *(s32*)0x1F800008) {
                    g_BattleEffectSlots[slot].modelScale.scaleStep =
                        (*(s32*)0x1F800008 - *(s32*)0x1F800004) / g_BattleActionQueue[D_801590E0].unk6;
                } else {
                    g_BattleEffectSlots[slot].modelScale.scaleStep =
                        (*(s32*)0x1F800004 - *(s32*)0x1F800008) / g_BattleActionQueue[D_801590E0].unk6;
                }
                g_BattleModels[g_BattleActionQueue[D_801590E0].actionId].ready = 0;
                actor = g_BattleActionQueue[D_801590E0].actionId;
                g_BattleEffectSlots[slot].modelScale.actor = (s8)actor;
                g_BattleEffectSlots[slot].modelScale.framesLeft = g_BattleActionQueue[D_801590E0].unk6;
                g_BattleActionQueue[D_801590E0].unk8 = -1;
            }
            BattleUpdateRender();
            if (D_800F7DE4) {
                D_801590E0++;
            }
            break;
        case 3:
            if (D_800F7DE4) {
                D_800F7DE4 = 0;
                BattleQueue1CameraInit();
                D_801590CC = g_BattleQueueTargets[g_BattleActionQueue[D_801590E0].targetIndex].attackerId;
                g_BattleModels[D_801590CC].ready = 1;
                BattleQueue1InitPlayAnim();
                D_800F9774 = 0;
                while (g_BattleQueueTargets[g_BattleActionQueue[D_801590E0].targetIndex].targetId != -1) {
                    BattleQueue1AddNewTarg();
                    g_BattleActionQueue[D_801590E0].targetIndex++;
                }
                D_801517BC = 1;
                BattleQueue1UpdateTargMasks();
            }
            BattleUpdateRender();
            if (D_800F7DE4) {
                D_801590E0++;
            }
            break;
        case 1:
            if (D_800F7DE4) {
                D_800F7DE4 = 0;
                BattleQueue1CameraInit();
                D_801590CC = g_BattleActionQueue[D_801590E0].actionId;
                g_BattleModels[D_801590CC].animControlFlags |= 1;
                g_BattleModels[D_801590CC].ready = 0;
                BattleQueue1InitPlayAnim();
                D_800F9774 = 0;
                while (g_BattleQueueTargets[g_BattleActionQueue[D_801590E0].targetIndex].targetId != -1) {
                    D_800FAFE0 = g_BattleQueueTargets[g_BattleActionQueue[D_801590E0].targetIndex].attackerId;
                    BattleQueue1AddNewTarg();
                    if (D_800F9774 == 1) {
                        D_80161EEC = D_800F99E8 = D_800FA6D4 =
                            g_BattleQueueTargets[g_BattleActionQueue[D_801590E0].targetIndex].targetId;
                        if (g_BattleQueueTargets[g_BattleActionQueue[D_801590E0].targetIndex].hurtAnimScript == 9) {
                            D_800F99E8 = g_BattleQueueTargets[g_BattleActionQueue[D_801590E0].targetIndex].attackerId;
                        }
                        D_801031F0 = 0;
                    } else {
                        D_800F99E8 = D_80161EEC = D_800FA6D4 = 0xF;
                        D_801031F0 = 1;
                    }
                    g_BattleActionQueue[D_801590E0].targetIndex++;
                }
                BattleQueue1UpdateTargMasks();
            }
            D_801517BC = 0;
            BattleUpdateRender();
            if (D_800F7DE4) {
                D_801590E0++;
            }
            break;
        }
    }
    D_801590E0 = 0;
    BattleUpdateRender();
}

extern u8 D_80162090;

#ifdef PLATFORM_PSYZ
// src/pc/drive.c: FF7_BOOT_ACTIONS sees each action start and can give it
// another effect id
void NativeDriveActionStarts(s32 actor);
#endif

void BattleQueue1InitPlayAnim(void) {
    u8 animId;

    if (D_800FA6D0 == 2 && D_801590CC < 4) {
        g_BattleModels[D_801590CC].defaultRotX = 0x800;
        g_BattleModels[D_801590CC].rootRot.vy = 0x800;
    }
    if (D_800FA6D0 == 1 && D_801590CC >= 4) {
        g_BattleModels[D_801590CC].defaultRotX = 0x800;
        g_BattleModels[D_801590CC].rootRot.vy = 0x800;
    }
    animId = g_BattleActionQueue[D_801590E0].unk5;
    g_BattleModels[D_801590CC].animId = (s8)animId;
    g_BattleModels[D_801590CC].attackEffectId = g_BattleActionQueue[D_801590E0].unk2;
    g_BattleModels[D_801590CC].currentActionId = g_BattleActionQueue[D_801590E0].unk3;
#ifdef PLATFORM_PSYZ
    NativeDriveActionStarts(D_801590CC);
#endif
    D_80163B38 = 0;
    D_80162090 = 0;
    D_80151200[D_801590CC].D_8015123E = g_BattleActionQueue[D_801590E0].unk6;
    BattleQueue1ClearTargs();
}

extern u8 D_801517F0[0x4E];

static void BattleQueue1ClearTargs(void) {
    s32 i;

    for (i = 0; i < LEN(D_801517F0); i += 1) {
        D_801517F0[i] = 0xFF;
        D_80163CC0[i].D_80163CC0 = 0;
        D_80163CC0[i].D_80163CC2 = 0;
        D_80163CC0[i].D_80163CC4 = 0;
    }
}

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s16 unk8;
    /* 0xA */ u8 unkA;
} Unk800F99EC; // size:0xC

extern Unk800F99EC D_800F99EC[];

void BattleQueue1AddNewTarg(void) {
    u8 target;
    s32 queueIndex;
    s32 targetSlot;
    s32 firstSlot;
    s16 value;
    s32 payloadOffset;
    firstSlot = D_800F9774;
    target = g_BattleQueueTargets[g_BattleActionQueue[D_801590E0].targetIndex].targetId;
    D_80163CC0[firstSlot].D_80163CC0 = target;
    D_801517F0[firstSlot] = target;
    queueIndex = D_801590E0;
    targetSlot = D_800F9774;
    D_80163CC0[targetSlot].D_80163CC2 = g_BattleQueueTargets[g_BattleActionQueue[queueIndex].targetIndex].flags;
    D_80163CC0[targetSlot].D_80163CC4 = g_BattleQueueTargets[g_BattleActionQueue[queueIndex].targetIndex].targetStatus;
    g_BattleModels[D_80163CC0[targetSlot].D_80163CC0].queuedActionId =
        g_BattleQueueTargets[g_BattleActionQueue[queueIndex].targetIndex].hurtAnimScript;
    payloadOffset = D_800F9774 * (s32)sizeof(Unk800F99EC);
    (*(u16*)((u8*)&D_800F99EC[0].unk0 + payloadOffset)) =
        D_800F9F3C[g_BattleQueueTargets[g_BattleActionQueue[queueIndex].targetIndex].extraDataIndex].damage;
    (*(u16*)((u8*)&D_800F99EC[0].unk2 + payloadOffset)) =
        D_800F9F3C[g_BattleQueueTargets[g_BattleActionQueue[queueIndex].targetIndex].extraDataIndex].damageFlags;
    (*(u16*)((u8*)&D_800F99EC[0].unk8 + payloadOffset)) =
        g_BattleQueueTargets[g_BattleActionQueue[queueIndex].targetIndex].extraDataIndex;
    (*(u16*)((u8*)&D_800F99EC[0].unkA + payloadOffset)) = g_BattleActionQueue[queueIndex].targetIndex;
    if (g_BattleQueueTargets[g_BattleActionQueue[queueIndex].targetIndex].extraDataIndex == -1) {
        value = -1;
        (*(s16*)((u8*)&D_800F99EC[0].unk4 + payloadOffset)) = -1;
    } else {
        (*(s16*)((u8*)&D_800F99EC[0].unk4 + payloadOffset)) =
            D_800F9F3C[g_BattleQueueTargets[g_BattleActionQueue[queueIndex].targetIndex].extraDataIndex].impactSfxId;
        value =
            D_800F9F3C[g_BattleQueueTargets[g_BattleActionQueue[queueIndex].targetIndex].extraDataIndex].impactEffectId;
    }
    (*(s16*)((u8*)&D_800F99EC[0].unk6 + payloadOffset)) = value;
    D_800F9774++;
}

extern u8 D_800F9774;
extern s16 D_801517B4;
extern s16 D_80161DE8;
extern s16 D_80162088;

void BattleQueue1UpdateTargMasks(void) {
    s32 unused[1]; // 8 bytes of frame that the function never uses
    s32 i;

    g_BattleCurrentTargetMask = D_801517B4 = D_800F836C = D_80161DE8 = D_80162088 = D_80163608 = D_800FA69C = 0;
    for (i = 0; i < D_800F9774; i++) {
        g_BattleCurrentTargetMask = (1 << D_80163CC0[i].D_80163CC0) | g_BattleCurrentTargetMask;
        if (D_80163CC0[i].D_80163CC2 & 1) {
            D_801517B4 = (1 << D_80163CC0[i].D_80163CC0) | D_801517B4;
        }
        if (D_80163CC0[i].D_80163CC2 & 2) {
            D_800F836C = (1 << D_80163CC0[i].D_80163CC0) | D_800F836C;
        }
        if (D_80163CC0[i].D_80163CC2 & 4) {
            D_80161DE8 = (1 << D_80163CC0[i].D_80163CC0) | D_80161DE8;
        }
        if (D_80163CC0[i].D_80163CC2 & 8) {
            D_80162088 = (1 << D_80163CC0[i].D_80163CC0) | D_80162088;
        }
        if (D_80163CC0[i].D_80163CC2 & 0x10) {
            D_80163608 = (1 << D_80163CC0[i].D_80163CC0) | D_80163608;
        }
        if (D_80163CC0[i].D_80163CC2 & 0x20) {
            D_800FA69C = (1 << D_80163CC0[i].D_80163CC0) | D_800FA69C;
        }
    }
}

static void func_800B7F6C(void) {
    volatile s32 padding;

    while (g_SavemapBusy) {
        BattleCdromReadChain();
    }
    D_80062D98 = 0;
}

void BattleCdromReadChain(void) { D_801518DC = SystemCdromReadChain(); }

// per-frame tick: pumps the GPU ordering-table draw lists, runs render/vsync,
// drains the action-queue ring buffer (func_800A3ED0 -- see the queue-push
// writeup), and sets D_800F7DE4 = 1 exactly once per frame once every actor
// slot is ready and g_BattleEffectCount (a per-frame counter) reaches 0. BattleQueue1Execute
// gates several of its event-queue steps on this flag, effectively waiting
// for "the next frame is ready" before consuming a queued effect
#ifdef PLATFORM_PSYZ
// src/pc/otcheck.c: with FF7_OT_CHECK, measures the frame's packets against the PS1 buffer
void NativeBattlePacketsEnd(void* end);
#endif

static void BattleUpdateRender(void) {
    s32 i;

#ifdef PLATFORM_PSYZ
    NativeBattlePacketsEnd(D_80163C74);
#endif
    BattleCdromReadChain();
    ClearOTagR((u_long*)g_cDb->unk40A4, LEN(g_cDb->unk40A4));
    ClearOTag((u_long*)g_cDb->unk4070, LEN(g_cDb->unk4070));
    ClearOTag((u_long*)g_cDb->unk4078, LEN(g_cDb->unk4078));
    ClearOTagR((u_long*)g_cDb->unk70, LEN(g_cDb->unk70));
    ClearOTagR((u_long*)g_cDb->unk4080, LEN(g_cDb->unk4080));
    ClearOTag((u_long*)g_cDb->unk40E4, LEN(g_cDb->unk40E4));
    ClearOTag((u_long*)g_cDb->unk40EC, LEN(g_cDb->unk40EC));
    D_80163C74 = g_dbIndex == 0 ? (DR_MODE*)0x80168000 : (DR_MODE*)0x80184000;
    func_800B8360(1);
    func_800C5CC0();
    func_800B8438();
    for (i = 0; i < 10; i++) {
        if (g_BattleModels[i].ready == 0) {
            D_800F7DE4 = 0;
            break;
        }
        if (g_BattleEffectCount == 0) {
            D_800F7DE4 = 1;
        } else {
            D_800F7DE4 = 0;
        }
    }
    func_800A3ED0();
    func_800B8360(2);
    func_800DCFD4((u_long*)g_cDb->unk40E4);
    if (D_800F9D94 == 0) {
        ResetGraph(1);
        D_800F9D94 = 1;
    }
    if (g_BattleData.flags & 2) {
        func_800E16B8(g_cDb->unk40E4, 0x10, 0x10, Savemap.countdown_timer_seconds);
    }
    D_800FA9B8 = VSync(1);
    BattleFlushImageQueue();
    BattleCdromReadChain();
    D_80158D08 = BattleFlipDoubleBuffer();
    SetGeomScreen(D_80162084);
    D_801516F4++;
    func_800B7F6C();
    func_800B950C();
    D_801516A0 = D_800F198C;
}

static void func_800B8234(s32 arg0) {
    if (arg0) {
        func_800D0C80(D_801590CC);
        D_801517BC = 0;
    }
}

static void func_800B8268(void) {
    s32 i;
    u8* var_a1;
    s32 var_t1;

    i = 0;
    var_t1 = 1;
    var_a1 = D_80163784;
    while (i < 10) {
        *var_a1 = g_BattleData.actors[i].idleActionId;
        if (!(D_80151200[i].D_8015120C & 8) && g_BattleModels[i].animId != *var_a1 &&
            g_BattleModels[i].ready == var_t1) {
            g_BattleModels[i].animControlFlags |= 1;
            g_BattleModels[i].animId = *var_a1;
        }
        var_a1++;
        i += 1;
    }
    D_80163787 = 0;
}

// build a draw-mode prim (texture page selected by arg0) and add it to the OT
static void func_800B8360(s32 arg0) {
    DR_MODE* drMode;

    SetDrawMode(D_80163C74, 1, 1, (arg0 & 3) << 5, 0);
    drMode = D_80163C74;
    D_80163C74 = drMode + 1;
    AddPrim(g_cDb->unk4078, drMode);
}

static void func_800B83C4() {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_80151200[i].D_8015120C & 1) {
            func_800BA4C8();
            func_800BA40C();
            return;
        }
    }
    func_800BA40C();
    func_800BA4C8();
}

void func_800B8438(void) {
    func_800B9568();
    if (D_801635FC) {
        D_801635FC--;
    }
    switch (D_80163C7C) {
    case 2:
        func_800B905C();
        BattleMovementUpdate();
        func_800BA4C8();
        break;
    case 0:
    case 1:
    case 6:
        break;
    case 3:
    case 4:
    case 5:
    default:
        func_800B8EE4();
        func_800B905C();
        func_800B8234(D_801517BC);
        BattleMovementUpdate();
        BattleCdromReadChain();
        func_800B83C4();
        func_800B8B48();
        break;
    }
    BattleCdromReadChain();
    func_800B91CC();
    D_80151694 = g_BattleData.unitPresentMask;
    func_800B85E0();
    func_800BC81C(D_800F8370, g_BattleModels[D_801590CC].attackEffectId);
    func_800BC8B0(D_800F8370);
    func_800B8268();
    SetFarColor(0, 0, 0);
    BattleDetachedUpdate();
    BattleEffectUpdate();
    func_800BB75C(&g_BattleWorldView, &D_800FA958, &g_BattleCameraPos, &g_BattleCameraTarget);
    func_800C627C();
}

static void func_800B85E0() {
    s32 i;

    if (D_800F7ED4 != 100 && D_800FA6B8) {
        func_800BB804();
        D_80163C7C = 5;
        BattlePlaySavemapDoneSound();
        D_800F7ED4 = 100;
        g_BattleActionQueue[D_801590E0].unk8 = -3;
        BattleQueue1CameraInit();
        for (i = 0; i < 3; i++) {
            g_BattleModels[i].animControlFlags |= 0x20;
            D_80151200[i].D_80151200 = g_BattleData.actors[i].D_801636C0;
        }
    }
    if (D_800F9D98 != 100 && (g_BattleMode & 1)) {
        D_80163C7C = 5;
        BattlePlaySavemapDoneSound();
        D_800F9D98 = 100;
        g_BattleActionQueue[D_801590E0].unk8 = -1;
        BattleQueue1CameraInit();
    }
    if (!D_801590D8 && D_80163B80) {
        func_800BB864();
        D_801590D8 = 1;
    }
    if (D_800F9D9C != 100) {
        i = 0;
        if (g_BattleMode & 8) {
            for (; i < 3; i++) {
                g_BattleModels[i].animControlFlags |= 1;
                g_BattleModels[i].animId = g_BattleData.actors[i].idleActionId;
                g_BattleModels[i].animControlFlags |= 0x20;
                D_80151200[i].D_80151200 = g_BattleData.actors[i].D_801636C0;
            }
            D_800F9D9C = 100;
            D_80163C7C = 5;
            BattlePlaySavemapDoneSound();
            g_BattleActionQueue[D_801590E0].unk8 = -1;
            BattleQueue1CameraInit();
        }
    }
}

extern u8 D_801517F0[0x4E];

s16 func_800B888C(s32 arg0) {
    s32 i;

    for (i = 0; i < LEN(D_801517F0); i++) {
        if (arg0 == D_801517F0[i]) {
            return i;
        }
    }
}

// initialize g_BattleEffectSlots slot v (registered via BattleEffectRegister) from arg0
// and dispatch
static void func_800B88CC(s32 arg0) {
    s32 v = BattleEffectRegister(&BattleFixedPointRampSpawnChildEffectsWithFade);

    g_BattleEffectSlots[v].raw.D_8016297C = 0;
    g_BattleEffectSlots[v].raw.D_80162980 = arg0;
    func_800B8A34(func_800B888C(arg0), v);
}

void func_800B8944(s32 actor, s32 arg1) {
    s32 v = BattleEffectRegister(&BattleFixedPointRampSpawnChildEffectsWithFade);

    g_BattleEffectSlots[v].raw.D_8016297C = 0;
    g_BattleEffectSlots[v].raw.D_80162980 = actor;
    func_800B8A34(arg1, v);
    if (D_80163CC0[arg1].D_80163CC2 & 4) {
        D_80151200[actor].D_8015120C |= 0x10;
    } else {
        D_80151200[actor].D_8015120C &= ~0x10;
    }
}

// fill the ramp fields of effect slot `slot` from entry `index` of D_800F99EC
void func_800B8A34(s32 index, s32 slot) {
    g_BattleEffectSlots[slot].rampSpawn.unkA = D_800F99EC[index].unk0;
    g_BattleEffectSlots[slot].rampSpawn.unkE = D_800F99EC[index].unk2;
    g_BattleEffectSlots[slot].rampSpawn.unkC = D_801590CC;
    g_BattleEffectSlots[slot].rampSpawn.unk10 = D_800F99EC[index].unk4;
    g_BattleEffectSlots[slot].rampSpawn.unk14 = D_800F99EC[index].unk6;
    g_BattleEffectSlots[slot].rampSpawn.unk6 = D_800F99EC[index].unk8;
    g_BattleEffectSlots[slot].rampSpawn.unk18 = D_800F8CF0;
    g_BattleEffectSlots[slot].rampSpawn.unk19 = D_800F99EC[index].unkA;
}

void func_800B8B48(void) {
    s16* event;
    s32 actor;
    s32 actor9;
    s32 type;
    for (;;) {
        type = BattleEventQueuePop(&event);
        if (type == 0) {
            return;
        }
        switch (type) {
        case 3:
        case 8:
            break;
        case 4:
        case 5:
            actor = event[0];
            D_800F8378 = 0;
            func_800B88CC(actor);
            g_BattleModels[actor].animControlFlags |= 0x20;
            D_80151200[actor].D_80151200 = D_80163CC0[func_800B888C(actor)].D_80163CC4;
            break;
        case 9:
            actor9 = event[0];
            D_800F8378 = 0;
            func_800B88CC(actor9);
            break;
        case 10:
            D_800F8378 = 1;
            actor = event[0];
            func_800B8944(actor, event[8]);
            g_BattleModels[actor].animControlFlags |= 0x20;
            D_80151200[actor].D_80151200 = D_80163CC0[func_800B888C(actor)].D_80163CC4;
            D_80163B38++;
            break;
        case 1:
            g_BattleEffectModelStartPos.vx = event[2];
            g_BattleEffectModelStartPos.vy = event[3];
            g_BattleEffectModelStartPos.vz = event[4];
            g_BattleEffectModelStartRotY = event[8];
            BattleEffectRegister(BattleEffectModelTick);
            g_BattleEffectModelState = 0;
            break;
        case 2:
            g_BattleEffectModelState = 0xFF;
            break;
        case 6:
            actor = event[0];
            BattleTriggerActorFlashMode2(actor);
            g_BattleModels[actor].ready = 1;
            break;
        case 7:
            SysCdromStartLoadLzs(D_800E8C90[event[8]].loc, D_800E8C90[event[8]].len, *(void**)&event[6], NULL);
            BattleCdromReadChain();
            break;
        }
    }
}

void func_800B8E48(s32 arg0) {
    s32 temp_a0;

    temp_a0 = arg0 & 0xFF;
    g_BattleModels[temp_a0].ready = 1;
    g_BattleModels[temp_a0].specialFlags &= 0x7F;
    D_80151200[temp_a0].D_8015120C &= 0xFFDF;
}

void func_800B8EE4(void) {
    s32 i;
    u8* data;

    for (i = 0; i < NUM_PARTY; i++) {
        if (g_BattleData.actors[i].charId != -1) {
            func_800B5FC4(i);
            if (!(g_BattleModels[i].specialFlags & BATTLE_MODEL_INACTIVE)) {
                data = D_800F8384[D_80151200[i].D_80151232];
                BattleExecuteUnitAnimScript(
                    i, ((BattleModelFileHeader*)data)->settingsAddress + 0x68, data + 0xC, data);
            }
        }
    }
}

void func_800B8FCC(s32 actor, s32 arg1, s32 arg2) {
    s32 model;
    u8* data;

    if (D_80151200[actor].D_80151232 == 6) {
        model = 6;
    } else {
        model = D_800F7DF4.enemies[actor - START_ENEMY].modelIndex;
    }
    data = D_800F8384[model];
    BattleExecuteUnitAnimScript(actor, ((BattleModelFileHeader*)data)->settingsAddress + 0x68, data + 0xC, data);
}

void func_800B905C(void) {
    s32 i;
    s32 unused1;
    s32 unused2;

    for (i = START_ENEMY; i < D_800F7DF4.enemyCount + START_ENEMY; i++) {
        func_800B5FC4(i);
        if (!(g_BattleModels[i].specialFlags & 0x40) && !(g_BattleModels[i].specialFlags & BATTLE_MODEL_INACTIVE)) {
            func_800B8FCC(i, unused1, unused2);
        }
    }
    for (i = START_ENEMY; i < D_800F7DF4.enemyCount + START_ENEMY; i++) {
        if (!(g_BattleModels[i].specialFlags & 0x40) && !(g_BattleModels[i].specialFlags & BATTLE_MODEL_INACTIVE) &&
            (g_BattleModels[i].animControlFlags & 1) && (D_80151200[i].D_8015120C & 4)) {
            func_800B8FCC(i, unused1, unused2);
        }
    }
}

extern SVECTOR D_800E7D08;
// The three party transforms of the fixed camera.
extern BattleModelSub D_80163A9C[3];

void func_800B91CC(void) {
    s32 i;
    long sxy;
    long p;
    long flag;

    if ((D_8009D7BC.unk2 & 0x300) == 0x100) {
        for (i = 0; i < 3; i++) {
            D_80163A9C[i].parentMatrix = g_BattleModels[i].pCameraMatrix;
            D_80163A9C[i].trans.vx = g_BattleModels[i].rootTrans.vx;
            D_80163A9C[i].trans.vy = -500;
            D_80163A9C[i].trans.vz = g_BattleModels[i].rootTrans.vz;
            D_80163A9C[i].rot.vx = g_BattleModels[i].rootRot.vx;
            D_80163A9C[i].rot.vy = g_BattleModels[i].rootRot.vy;
            D_80163A9C[i].rot.vz = g_BattleModels[i].rootRot.vz;
            RotMatrixYXZ(&D_80163A9C[i].rot, &D_80163A9C[i].m);
            BattleUpdateMatrixWithSelfAndParentAndSetToGte(&D_80163A9C[i]);
            RotTransPers(&D_800E7D08, &sxy, &p, &flag);
            g_modelScreenPos[i].x = sxy;
            g_modelScreenPos[i].y = sxy >> 16;
        }
        for (i = 4; i < 10; i++) {
            SetRotMatrix(&g_BattleModels[i].boneTransforms[g_BattleModels[i].boneIndices[0]].m);
            SetTransMatrix(&g_BattleModels[i].boneTransforms[g_BattleModels[i].boneIndices[0]].m);
            RotTransPers(&D_800E7D08, &sxy, &p, &flag);
            g_modelScreenPos[i].x = sxy;
            g_modelScreenPos[i].y = sxy >> 16;
        }
    } else {
        for (i = 0; i < 10; i++) {
            SetRotMatrix(&g_BattleModels[i].boneTransforms[g_BattleModels[i].boneIndices[0]].m);
            SetTransMatrix(&g_BattleModels[i].boneTransforms[g_BattleModels[i].boneIndices[0]].m);
            RotTransPers(&D_800E7D08, &sxy, &p, &flag);
            g_modelScreenPos[i].x = sxy;
            g_modelScreenPos[i].y = sxy >> 16;
        }
    }
}

// promote each model's staged (x, y) into its committed (prevX, prevY)
static void func_800B950C(void) {
    s32 i;

    for (i = 0; i < LEN(g_modelScreenPos); i++) {
        g_modelScreenPos[i].prevX = g_modelScreenPos[i].x;
        g_modelScreenPos[i].prevY = g_modelScreenPos[i].y;
    }
}

extern u8* D_8016209C;
void func_800C5864(void);

// D_8016209C = the second stage part, without the semi-transparency bit
// (compare func_800BA360). The pointer is a block-scoped local in the
// original: its address stays in a register, and the file base and the
// part count are read relative to it.
#define SET_STAGE_PART1()                                                                                              \
    {                                                                                                                  \
        u32* part = &((BattleEnemyOffsets*)D_801590E4)->offsets[1];                                                    \
        D_8016209C = D_801590E4 + (*part & 0x7FFFFFFF);                                                                \
    }
void func_800BA11C(u8 index, s32 step, s16 start, s16 end);
void func_800BA2BC(s32 arg0);

// Draws the stage. The first byte of the stage's first part names its layout;
// the parts are drawn through func_800BA360, some of them under bone
// matrices that this function moves each frame.
void func_800B9568(void) {
    s32* offsets;
    u8* file;
    u8* data;
    s32 i;

    if (!(D_800F8380 & 8) && g_BattleData.activeEncounter.setup.stageID == 58) {
        func_800C5864();
    }
    SetFarColor(D_800F5B70, D_800F5B71, D_800F5B72);
    RotMatrixYXZ(&D_800F8158[0].rot, &D_800F8158[0].m);
    BattleUpdateMatrixWithSelfAndParentAndSetToGte(&D_800F8158[0]);
    offsets = &D_801590E8;
    file = (u8*)(offsets - 1);
    data = file + *offsets;
    switch (data[0]) {
    case 0:
        if (!(D_800F8380 & 2)) {
            func_800BA24C();
            func_800BA360(1, g_cDb->unk70, 12, 0);
            func_800BA360(5, g_cDb->unk70, 12, 0);
            func_800BA360(6, g_cDb->unk70, 12, 0);
            func_800BA360(7, g_cDb->unk70, 12, 0);
            func_800BA360(11, g_cDb->unk70, 12, 0);
        }
        SET_STAGE_PART1();
        if (D_800F8380 & 1) {
            break;
        }
        if (!(D_800F8380 & 4)) {
            RotMatrixYXZ(&D_800F8158[1].rot, &D_800F8158[1].m);
            BattleUpdateMatrixWithSelfAndParentAndSetToGte(&D_800F8158[1]);
            func_800BA360(4, g_cDb->unk40A4, 4, 0);
            func_800BA360(3, g_cDb->unk40A4, 4, 0);
            func_800BA360(2, g_cDb->unk40A4, 4, 0);
        }
        func_800BA11C(2, 1000, 30000, -25536);
        func_800BA11C(3, 1000, 20000, 30000);
        func_800BA11C(4, 1000, 10000, 20000);
        func_800BA11C(5, 1000, 0, 10000);
        func_800BA11C(6, 1000, -10000, 0);
        func_800BA11C(7, 1000, -20000, -10000);
        func_800BA11C(8, 1000, -30000, -20000);
        func_800BA11C(9, 1000, 25536, -30000);
        break;
    case 3:
        if (!(D_800F8380 & 2)) {
            func_800BA360(1, g_cDb->unk4070, 0, 0);
        }
        if (!(D_800F8380 & 1)) {
            if (!(D_800F8380 & 4)) {
                func_800BA360(2, g_cDb->unk40A4, 4, 0);
                func_800BA360(3, g_cDb->unk40A4, 4, 0);
                func_800BA360(4, g_cDb->unk40A4, 4, 0);
            }
            D_800F8158[1].rot.vy++;
            RotMatrixYXZ(&D_800F8158[1].rot, &D_800F8158[1].m);
            BattleUpdateMatrixWithSelfAndParentAndSetToGte(&D_800F8158[1]);
            func_800BA360(5, g_cDb->unk70, 12, 0);
            D_800F8158[2].rot.vy += 2;
            RotMatrixYXZ(&D_800F8158[2].rot, &D_800F8158[2].m);
            BattleUpdateMatrixWithSelfAndParentAndSetToGte(&D_800F8158[2]);
            func_800BA360(6, g_cDb->unk70, 12, 0);
            D_800F8158[3].rot.vy += 4;
            RotMatrixYXZ(&D_800F8158[3].rot, &D_800F8158[3].m);
            BattleUpdateMatrixWithSelfAndParentAndSetToGte(&D_800F8158[3]);
            func_800BA360(7, g_cDb->unk70, 12, 0);
        }
        SET_STAGE_PART1();
        break;
    case 1:
        if (!(D_800F8380 & 2)) {
            func_800BA360(1, g_cDb->unk4070, 0, 0);
            for (i = 5; i < data[1]; i++) {
                func_800BA360(i, g_cDb->unk4070, 0, 0);
            }
        }
        SET_STAGE_PART1();
        if (D_800F8380 & 1) {
            break;
        }
        if (!(D_800F8380 & 4)) {
            func_800BA360(2, g_cDb->unk40A4, 4, 0);
            func_800BA360(3, g_cDb->unk40A4, 4, 0);
            func_800BA360(4, g_cDb->unk40A4, 4, 0);
        }
        for (i = data[1]; i < (s32)((BattleEnemyOffsets*)D_801590E4)->numOffsets - 1; i++) {
            func_800BA360(i, g_cDb->unk70, 12, 0);
        }
        break;
    case 2:
        SET_STAGE_PART1();
        if (D_800F8380 & 1) {
            break;
        }
        func_800BA360(1, g_cDb->unk70, 12, 0);
        func_800BA360(7, g_cDb->unk70, 12, 0);
        RotMatrixYXZ(&D_800F8158[1].rot, &D_800F8158[1].m);
        BattleUpdateMatrixWithSelfAndParentAndSetToGte(&D_800F8158[1]);
        func_800BA360(2, g_cDb->unk70, 12, 0);
        func_800BA360(8, g_cDb->unk70, 12, 0);
        RotMatrixYXZ(&D_800F8158[2].rot, &D_800F8158[2].m);
        BattleUpdateMatrixWithSelfAndParentAndSetToGte(&D_800F8158[2]);
        if (D_800F8158[2].trans.vy == -12500) {
            D_800F8158[2].trans.vy = 0;
        }
        D_800F8158[2].trans.vy -= 100;
        for (i = 3; i < 6; i++) {
            func_800BA360(i, g_cDb->unk70, 12, 0);
        }
        for (i = 9; i < 11; i++) {
            func_800BA360(i, g_cDb->unk70, 12, 0);
        }
        RotMatrixYXZ(&D_800F8158[4].rot, &D_800F8158[4].m);
        BattleUpdateMatrixWithSelfAndParentAndSetToGte(&D_800F8158[4]);
        if (D_800F8158[4].trans.vy == 0) {
            D_800F8158[4].trans.vy = 12500;
        }
        D_800F8158[4].trans.vy -= 100;
        for (i = 3; i < 6; i++) {
            func_800BA360(i, g_cDb->unk70, 12, 0);
        }
        for (i = 9; i < 11; i++) {
            func_800BA360(i, g_cDb->unk70, 12, 0);
        }
        RotMatrixYXZ(&D_800F8158[3].rot, &D_800F8158[3].m);
        BattleUpdateMatrixWithSelfAndParentAndSetToGte(&D_800F8158[3]);
        func_800BA360(6, g_cDb->unk70, 12, 0);
        func_800BA2BC(0);
        func_800BA2BC(1);
        break;
    case 4:
        if (!(D_800F8380 & 2)) {
            func_800BA360(1, g_cDb->unk40A4, 3, 0);
            func_800BA360(5, g_cDb->unk40A4, 3, 0);
        }
        SET_STAGE_PART1();
        if (D_800F8380 & 1) {
            break;
        }
        if (!(D_800F8380 & 4)) {
            func_800BA360(2, g_cDb->unk40A4, 4, 0);
            RotMatrixYXZ(&D_800F8158[4].rot, &D_800F8158[4].m);
            BattleUpdateMatrixWithSelfAndParentAndSetToGte(&D_800F8158[4]);
            func_800BA360(3, g_cDb->unk40A4, 4, 0);
            func_800BA360(4, g_cDb->unk40A4, 4, 0);
        }
        D_800F8158[1].rot.vz += 8;
        D_800F8158[1].trans.vy = -2500;
        RotMatrixYXZ(&D_800F8158[1].rot, &D_800F8158[1].m);
        BattleUpdateMatrixWithSelfAndParentAndSetToGte(&D_800F8158[1]);
        func_800BA360(6, g_cDb->unk4070, 0, 0);
        D_800F8158[2].rot.vz += 6;
        D_800F8158[2].trans.vy = -2500;
        RotMatrixYXZ(&D_800F8158[2].rot, &D_800F8158[2].m);
        BattleUpdateMatrixWithSelfAndParentAndSetToGte(&D_800F8158[2]);
        func_800BA360(7, g_cDb->unk4070, 0, 0);
        D_800F8158[3].rot.vz += 4;
        D_800F8158[3].trans.vy = -2500;
        RotMatrixYXZ(&D_800F8158[3].rot, &D_800F8158[3].m);
        BattleUpdateMatrixWithSelfAndParentAndSetToGte(&D_800F8158[3]);
        func_800BA360(8, g_cDb->unk4070, 0, 0);
        break;
    case 5:
        if (!(D_800F8380 & 2)) {
            func_800BA360(1, g_cDb->unk70, 12, 0);
            for (i = 5; i < data[1]; i++) {
                func_800BA360(i, g_cDb->unk70, 12, 0);
            }
        }
        SET_STAGE_PART1();
        if (D_800F8380 & 1) {
            break;
        }
        if (!(D_800F8380 & 4)) {
            func_800BA360(2, g_cDb->unk40A4, 4, 0);
            func_800BA360(3, g_cDb->unk40A4, 4, 0);
            func_800BA360(4, g_cDb->unk40A4, 4, 0);
        }
        for (i = data[1]; i < (s32)((BattleEnemyOffsets*)D_801590E4)->numOffsets - 1; i++) {
            func_800BA360(i, g_cDb->unk70, 12, 0);
        }
        break;
    }
}

void func_800BA11C(u8 index, s32 step, s16 start, s16 end) {
    RotMatrixYXZ(&D_800F8158[index].rot, &D_800F8158[index].m);
    BattleUpdateMatrixWithSelfAndParentAndSetToGte(&D_800F8158[index]);
    if (D_800F8158[index].trans.vz == end) {
        D_800F8158[index].trans.vz = start;
    }
    D_800F8158[index].trans.vz = step + D_800F8158[index].trans.vz;
    func_800BA360(8, g_cDb->unk70, 12, 0);
    func_800BA360(9, g_cDb->unk70, 12, 0);
    func_800BA360(10, g_cDb->unk70, 12, 0);
}

// advances two wrapping counters (mod 4, mod 32) and accumulates an offset
// each time one wraps to 0; func_800BA2BC reads/writes
// the same D_80163B44/D_800F8158 pair with an analogous mod-32 decrement, so
// this is one tick of a periodic effect shared with that function
static void func_800BA24C(void) {
    D_800F8158[0].trans.vy = 0;
    if (D_80163B44[0] == 0) {
        D_800F8158[0].trans.vy = -0x28;
    }
    if (D_80163B44[1] == 0) {
        D_800F8158[0].trans.vy -= 0x50;
    }
    D_80163B44[0] = (D_80163B44[0] - 1) & 3;
    D_80163B44[1] = (D_80163B44[1] - 1) & 0x1F;
}

void func_800BA2BC(s32 arg0) {
    if (D_80163B44[arg0] < 0x10) {
        D_800F8158[arg0].trans.vy -= 0x19;
    } else {
        D_800F8158[arg0].trans.vy += 0x19;
    }
    D_80163B44[arg0] = (D_80163B44[arg0] - 1) & 0x1F;
}

void func_800BA360(s32 arg0, u_long** arg1, s32 arg2, s32 arg3) {
    ModelRenderDesc* desc;
    s32 offset;
    u8 semiTrans;

    desc = (ModelRenderDesc*)0x1F800320;
    offset = ((BattleEnemyOffsets*)D_801590E4)->offsets[arg0];
    arg3 |= MODEL_PRIM_PACKET_BITS | MODEL_DEPTH_CUE;
    desc->tpage = 0x20;
    desc->clut = 0;
    desc->uvOffset = 0;
    desc->model = (s32*)((offset & 0x7FFFFFFF) + (s32)D_801590E4);
    semiTrans = offset < 0;
    desc->flags = (semiTrans << 3) | arg3;
    desc->color = D_800F5B74;
    D_80163C74 = func_800D29D4(desc, arg1, arg2, D_80163C74);
}

void func_800BB2A8(u8 actor);

static void func_800BA40C(void) {
    s32 i;
    u8 param;

    for (i = 0; i < 3; i++) {
        if (!(g_BattleModels[i].specialFlags & BATTLE_MODEL_INACTIVE)) {
            param = i;
            func_800C1908(param);
            func_800BA598(i);
            if (g_BattleModels[i].deathType & 0x80) {
                func_800BB2A8(param);
                func_800BB030(i);
            }
        }
    }
}

static void func_800BA4C8(void) {
    s32 i;

    for (i = 4; i < D_800F7DF4.enemyCount + 4; i++) {
        if (!(g_BattleModels[i].specialFlags & 0x80)) {
            continue;
        }
        if (g_BattleModels[i].specialFlags & BATTLE_MODEL_INACTIVE) {
            continue;
        }
        func_800C1908(i);
        func_800BA598(i);
        if (g_BattleModels[i].deathType & 0x80) {
            func_800BB030(i);
        }
    }
}

void func_800C14C0(u8 actor);
static void BattleUpdateMatrixWithScaleAndSetToGte(MATRIX* m, VECTOR* v);
extern s32 g_BattleShadowModel[];

// The root transform of a unit: stageMatrix, rootRot, rootTrans and
// pCameraMatrix are laid out as a BattleModelSub.
#define UNIT_ROOT(actor) ((BattleModelSub*)&g_BattleModels[actor].stageMatrix)
// The scale that BattleUpdateMatrixWithScaleAndSetToGte takes, on the scratchpad.
// func_800BA598 writes its words as plain s32 stores: through the VECTOR fields
// the compiler keeps the loads of the scale factors behind the stores.
#define UNIT_SCALE ((VECTOR*)0x1F800000)

// Draws one unit. The root transform (stageMatrix, rootRot, rootTrans and
// pCameraMatrix, laid out as a BattleModelSub) gets the unit's scale, every
// bone is composed with its parent and drawn, and then the shadow is drawn
// under the root bone. The shadow pass scales the root again, so the root
// transform is saved to the scratchpad and put back after it.
void func_800BA598(s16 actor) {
    ModelRenderDesc* desc;
    BattleModelSub* shadow;
    s32 i;

    shadow = (BattleModelSub*)0x1F800220;
    desc = (ModelRenderDesc*)0x1F800320;
    *(s32*)0x1F80000C = 0;
    if (D_80151200[actor].D_8015120C & 0x20) {
        *(s32*)0x1F800000 = (D_80151200[actor].D_80151238 * g_BattleModels[actor].scale) >> 12;
        *(s32*)0x1F800004 = (D_80151200[actor].D_8015123A * g_BattleModels[actor].scale) >> 12;
        *(s32*)0x1F800008 = (D_80151200[actor].D_8015123C * g_BattleModels[actor].scale) >> 12;
    } else {
        *(s32*)0x1F800000 = *(s32*)0x1F800004 = *(s32*)0x1F800008 = g_BattleModels[actor].scale;
    }
    RotMatrixYXZ(&UNIT_ROOT(actor)->rot, &UNIT_ROOT(actor)->m);
    BattleUpdateMatrixWithSelfAndParentAndSetToGte(UNIT_ROOT(actor));
    BattleUpdateMatrixWithScaleAndSetToGte(&UNIT_ROOT(actor)->m, UNIT_SCALE);
    SetFarColor(g_BattleModels[actor].colorR, g_BattleModels[actor].colorG, g_BattleModels[actor].colorB);
    func_800C14C0(actor);
    for (i = 0; i < g_BattleModels[actor].numBones; i++) {
        RotMatrixYXZ(&g_BattleModels[actor].boneTransforms[i].rot, &g_BattleModels[actor].boneTransforms[i].m);
    }
    BattleUpdateModelMatrixesWithSelfAndParent(actor);
    for (i = 0; i < g_BattleModels[actor].numBones; i++) {
        if (!g_BattleModels[actor].boneModels[i]) {
            continue;
        }
        gte_SetRotMatrix(&g_BattleModels[actor].boneTransforms[i].m);
        gte_SetTransMatrix(&g_BattleModels[actor].boneTransforms[i].m);
        if (g_BattleModels[actor].animDescOffset == 0x9E) {
            desc->flags = g_BattleModels[actor].boneFlags[i] | MODEL_PRIM_PACKET_BITS | MODEL_DEPTH_CUE |
                          MODEL_NO_CULL | MODEL_NO_DEPTH_CUE | MODEL_SEMI_TRANS;
        } else {
            desc->flags =
                g_BattleModels[actor].boneFlags[i] | MODEL_PRIM_PACKET_BITS | MODEL_DEPTH_CUE | MODEL_NO_DEPTH_CUE;
        }
        desc->model = g_BattleModels[actor].boneModels[i];
        desc->uvOffset = D_80151200[actor].D_8015122E;
        desc->color = g_BattleModels[actor].blendAlpha;
        desc->tpage = 0x20;
        desc->clut = g_BattleModels[actor].clutOffset;
        if (g_BattleModels[actor].specialFlags & BATTLE_MODEL_HIDDEN) {
            continue;
        }
        D_80163C74 = func_800D29D4(desc, g_cDb->unk70, 12, D_80163C74);
    }
    if (!(g_BattleModels[actor].specialFlags & BATTLE_MODEL_HIDDEN) &&
        !(g_BattleModels[actor].specialFlags & BATTLE_MODEL_NO_SHADOW)) {
        if (!((g_BattleData.unitPresentMask >> actor) & 1)) {
            SetFarColor(g_BattleModels[actor].colorR >> 2, g_BattleModels[actor].colorR >> 2,
                        g_BattleModels[actor].colorR >> 2);
        } else {
            SetFarColor(0, 0, 0);
        }
        func_8001C3CC(&shadow[1], UNIT_ROOT(actor), sizeof(BattleModelSub));
        shadow->parentMatrix = &UNIT_ROOT(actor)->m;
        shadow->rot.vx = shadow->rot.vy = shadow->rot.vz = 0;
        *(s32*)0x1F80000C = 0;
        if (g_BattleModels[actor].modelSetting3 == -1) {
            shadow->trans.vy = 0;
            g_BattleModels[actor].rootTrans.vy = 0;
            shadow->trans.vx = 0;
            shadow->trans.vz = 0;
        } else {
            shadow->trans.vy = 0;
            g_BattleModels[actor].rootTrans.vy = 0;
            shadow->trans.vx = g_BattleModels[actor].boneTransforms[0].trans.vx;
            shadow->trans.vz = g_BattleModels[actor].boneTransforms[0].trans.vz + g_BattleModels[actor].modelSetting3;
        }
        *(s32*)0x1F800000 = *(s32*)0x1F800004 = *(s32*)0x1F800008 = g_BattleModels[actor].scale;
        RotMatrixYXZ(&UNIT_ROOT(actor)->rot, &UNIT_ROOT(actor)->m);
        BattleUpdateMatrixWithSelfAndParentAndSetToGte(UNIT_ROOT(actor));
        BattleUpdateMatrixWithScaleAndSetToGte(&UNIT_ROOT(actor)->m, UNIT_SCALE);
        *(s32*)0x1F800000 = g_BattleModels[actor].modelSetting1;
        *(s32*)0x1F800004 = 0x1000;
        *(s32*)0x1F800008 = g_BattleModels[actor].modelSetting2;
        RotMatrixYXZ(&shadow->rot, &shadow->m);
        BattleUpdateMatrixWithSelfAndParentAndSetToGte(shadow);
        BattleUpdateMatrixWithScaleAndSetToGte(&shadow->m, UNIT_SCALE);
        desc->model = g_BattleShadowModel;
        desc->flags = MODEL_PRIM_PACKET_BITS | MODEL_DEPTH_CUE | MODEL_NO_DEPTH_CUE;
        desc->clut = 0;
        desc->uvOffset = 0;
        desc->color = g_BattleModels[actor].blendAlpha;
        desc->tpage = 0x20;
        D_80163C74 = func_800D29D4(desc, g_cDb->unk4078, 0, D_80163C74);
        func_8001C3CC(UNIT_ROOT(actor), &shadow[1], sizeof(BattleModelSub));
    }
}

// Composes every bone matrix of a model with its parent's, in place. Per bone it
// does what BattleUpdateMatrixWithSelfAndParentAndSetToGte does, with the SDK's
// inline GTE macros in place of the library calls.
void BattleUpdateModelMatrixesWithSelfAndParent(s32 modelId) {
    BattleBoneScratch* scratch;
    BattleModelSub* bone;
    s32 i;

    scratch = (BattleBoneScratch*)0x1F800020;
    for (i = 0; i < g_BattleModels[modelId].numBones; i++) {
        bone = &g_BattleModels[modelId].boneTransforms[i];
        scratch->parent = bone->parentMatrix;
        scratch->m = *scratch->parent;
        gte_SetRotMatrix(&scratch->m);
        gte_ldclmv(&bone->m.m[0][0]);
        gte_rtir();
        gte_stclmv(&bone->m.m[0][0]);
        gte_ldclmv(&bone->m.m[0][1]);
        gte_rtir();
        gte_stclmv(&bone->m.m[0][1]);
        gte_ldclmv(&bone->m.m[0][2]);
        gte_rtir();
        gte_stclmv(&bone->m.m[0][2]);
        gte_SetRotMatrix(&scratch->m);
        gte_SetTransMatrix(&scratch->m);
        gte_ldv0(&bone->trans);
        gte_rt();
        gte_stlvnl(bone->m.t);
    }
}

#ifdef PLATFORM_PSYZ
// An empty party slot never gets a parent matrix, and func_800BA40C and
// func_800B91CC still compose its root. The PS1 then reads its low RAM at
// address 0; a native NULL faults, so the native build reads a zero matrix.
static MATRIX s_NoParentMatrix;
#endif

static void BattleUpdateMatrixWithSelfAndParentAndSetToGte(BattleModelSub* modelSub) {
    s32 flag;

    *(MATRIX**)0x1F800020 = modelSub->parentMatrix;
#ifdef PLATFORM_PSYZ
    if (!*(MATRIX**)0x1F800020) {
        *(MATRIX**)0x1F800020 = &s_NoParentMatrix;
    }
#endif
    *(MATRIX*)0x1F800024 = **(MATRIX**)0x1F800020;
    MulMatrix2((MATRIX*)0x1F800024, &modelSub->m);
    SetRotMatrix((MATRIX*)0x1F800024);
    SetTransMatrix((MATRIX*)0x1F800024);
    RotTrans(&modelSub->trans, (VECTOR*)modelSub->m.t, &flag);
    SetRotMatrix(&modelSub->m);
    SetTransMatrix(&modelSub->m);
}

static void BattleUpdateMatrixWithScaleAndSetToGte(MATRIX* m, VECTOR* v) {
    ScaleMatrix(m, v);
    SetRotMatrix(m);
    SetTransMatrix(m);
}

static void func_800BB030(s16 arg0) {
    s32 i;
    ModelRenderDesc* unk;

    unk = (ModelRenderDesc*)0x1F800020;
    SetFarColor(g_BattleModels[arg0].colorR, g_BattleModels[arg0].colorG, g_BattleModels[arg0].colorB);
    SetRotMatrix(&g_BattleModels[arg0].stageMatrix);
    SetTransMatrix(&g_BattleModels[arg0].stageMatrix);
    for (i = 0; i < D_800FA6D8[arg0].unk3C; i++) {
        RotMatrixYXZ(&D_800FA6D8[arg0].unk8[i].rot, &D_800FA6D8[arg0].unk8[i].m);
    }

    for (i = 0; i < D_800FA6D8[arg0].unk3C; i++) {
        BattleUpdateMatrixWithSelfAndParentAndSetToGte(&D_800FA6D8[arg0].unk8[i]);
        if (!D_800FA6D8[arg0].unk4[i]) {
            continue;
        }
        unk->model = D_800FA6D8[arg0].unk4[i];
        unk->flags = D_800FA6D8[arg0].unk3E[i] | MODEL_PRIM_PACKET_BITS | MODEL_DEPTH_CUE;
        unk->uvOffset = 0;
        unk->color = g_BattleModels[arg0].blendAlpha;
        unk->tpage = 0x20;
        unk->clut = g_BattleModels[arg0].clutOffset;
        if (g_BattleModels[arg0].specialFlags & BATTLE_MODEL_HIDDEN) {
            continue;
        }
        D_80163C74 = func_800D29D4(unk, g_cDb->unk70, 12, D_80163C74);
    }
}

extern s32 D_800E8DF8[0x22];
// Two u16 variables. The second one, at 0x800E8E82, has no symbol.
extern u16 D_800E8E80;
extern u16 D_800E8E82;

void func_800BB2A8(u8 actor) {
    u32* color;
    u32 mask;
    s32 i;

    if (g_BattleModels[actor].animDescOffset != 0) {
        return;
    }
    if ((SysGetPartyPlayerStructureAddressByPartyId(actor)->weapon.weaponModel & 0xF) != 0xF) {
        return;
    }
    D_800E8E80 = BattleMenuCalcRatio16();
    if (D_800E8E80 != D_800E8E82) {
        mask = D_800E8E80 >> 8;
        mask = ((mask << 8) + mask) | 0xFFFF0000;
        for (i = 0; i < 0x22; i++) {
            color = (u32*)&D_80163F34[actor][D_800E8DF8[i]];
            color[0] = ((color[0] & 0xFFFF0000) | ((color[0] & 0xFF0000) >> 8) | ((color[0] & 0xFF0000) >> 16)) & mask;
            color[1] = ((color[1] & 0xFFFF0000) | ((color[1] & 0xFF0000) >> 8) | ((color[1] & 0xFF0000) >> 16)) & mask;
            color[2] = ((color[2] & 0xFFFF0000) | ((color[2] & 0xFF0000) >> 8) | ((color[2] & 0xFF0000) >> 16)) & mask;
        }
    }
    D_800E8E82 = D_800E8E80;
}

void BattleModelUpdateBoneHeight(s32* bone, s16 delta);

void BattleModelUpdateAllBonesHeight(s16 actor, s32 delta) {
    s32 i;

    for (i = 0; i < g_BattleModels[actor].numBones; i++) {
        if (g_BattleModels[actor].boneModels[i]) {
            BattleModelUpdateBoneHeight(g_BattleModels[actor].boneModels[i], delta);
        }
    }
}

void func_800BB4F8(void) {
    u32* data = (u32*)0x801B0000;

    BattleSetLoadTimToVram((u_long*)(data[data[0]] + (u8*)data), 0, 0, 0);
}

void BattleUnitInitBonesAndMatrixes(s16 actor, void* arg1, s32 arg2) {
    s32* offsets = &D_801590E8;
    u8* file = (u8*)(offsets - 1);

    if (file[*offsets] == 2) {
        if (arg2 == 0) {
            BattleBoneSetParentMatrix(&D_800F8158[0].m, (BattleModelSub*)&g_BattleModels[actor].stageMatrix);
        } else {
            BattleBoneSetParentMatrix(&D_800F8158[1].m, (BattleModelSub*)&g_BattleModels[actor].stageMatrix);
        }
    } else if (actor == EFFECT_MODEL_SLOT) {
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, (BattleModelSub*)&g_BattleModels[actor].stageMatrix);
    } else {
        BattleBoneSetParentMatrix(&D_800F8158[0].m, (BattleModelSub*)&g_BattleModels[actor].stageMatrix);
    }
    BattleBoneSetParentMatrix(&g_BattleModels[actor].stageMatrix, &g_BattleModels[actor].boneTransforms[0]);
    BattleGetModelBoneNumAndInitBones(&g_BattleModels[actor].numBones, arg1, actor);
}

void BattleBoneSetParentMatrix(MATRIX* parent, BattleModelSub* bone) { bone->parentMatrix = parent; }

void BattleQueue1CameraInit(void) {
    s16 command = g_BattleActionQueue[D_801590E0].unk8;
    u8 category;

    if (command == -4) {
        return;
    }
    D_800F8370 = command;
    D_801590DC = 0;
    D_801518A4[3].pos = 0xFF;
    D_801518A4[2].pos = 0xFF;
    D_801518A4[1].pos = 0xFF;
    D_801518A4[0].pos = 0xFF;
    D_80151844[3].pos = 0xFF;
    D_80151844[2].pos = 0xFF;
    D_80151844[1].pos = 0xFF;
    D_80151844[0].pos = 0xFF;
    BattleCameraResetCallbacks();
    if (D_800F837C != 3) {
        category = D_801516F4 & 3;
        if (category != 3) {
            D_800F837C = category;
        }
    }
}

static void func_800BB75C(BattleWorldView* view, MATRIX* camera, SVECTOR* cameraPos, SVECTOR* cameraTarget) {
    s32 flag;

    BattleLookAt(camera, cameraPos, cameraTarget, &D_800E7D10);
    RotMatrixYXZ(&view->rot, &view->m);
    TransMatrix(&view->m, &view->u.v);
    MulMatrix2(camera, &view->m);
    SetRotMatrix(camera);
    SetTransMatrix(camera);
    RotTrans(&view->u.sub.trans, (VECTOR*)&view->m.t, &flag);
    BattleUpdateMatrixWithScaleAndSetToGte(&view->m, &D_800E7D20);
}

static void func_800BB804(void) {
    if (!(g_BattleData.flags & 0x20)) {
        SystemLoadFileBySector(LBA_ENEMY6_FAN2, 0x1000, (u_long*)0x801D0000, func_800BB89C);
        BattleCdromReadChain();
        return;
    }
    D_80163B80 = 0;
    D_800FA6B8 = 0;
}

static void func_800BB864(void) {
    SystemLoadFileBySector(LBA_ENEMY6_OVER2, 0x800, (u_long*)0x801D0000, func_800BB89C);
    BattleCdromReadChain();
}

static void func_800BB89C(void) {
    D_80163B80 = 0;
    D_800FA6B8 = 0;
    g_AkaoCmd.opcode = !(!(g_BattleData.flags & 0x10) && !g_AkaoPrevBgmLanes[0].activeMask)
                           ? AKAO_PLAY_MUSIC
                           : AKAO_PLAY_MUSIC_SAVE_CURR;
    g_AkaoCmd.params[0] = 0x801D0000;
    AkaoExec();
}

void func_800BB90C(void) {
    g_AkaoCmd.opcode = AKAO_SET_VOL_BALANCE_SLOT2;
    g_AkaoCmd.params[0] = AKAO_VOL_MAX;
    AkaoExec();
}

// queue the 0xF1 sound command after the 0xA0 pair; called from batres
void func_800BB944(void) {
    func_800BB90C();
    g_AkaoCmd.opcode = AKAO_STOP_ALL_SOUNDS;
    AkaoExec();
}

// queue sound command 0xC1
void func_800BB978(void) {
    g_AkaoCmd.opcode = AKAO_VOL_SLIDE_FROM_CURR;
    g_AkaoCmd.params[0] = 0x12C;
    g_AkaoCmd.params[1] = 0;
    AkaoExec();
}

// queue sound command 0x30, dispatched directly via AkaoDispatchCommand (akao.c)
// rather than the g_AkaoCmd staging command used by the sibling functions below
void func_800BB9B8(s32 arg0) {
    s16* ptr;

    ptr = &D_800F4AD0;
    *ptr = AKAO_PLAY_MENU_SOUND;
    D_800F4AD4 = arg0 & 0xFFFF;
    D_800F4AD8 = arg0 & 0xFFFF;
    AkaoDispatchCommand(ptr);
}

// queue sound command 0x2B
void func_800BB9FC(s32 arg0) {
    s32 param;

    g_AkaoCmd.opcode = AKAO_PLAY_SLOT3;
    param = arg0 & 0xFFFF;
    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
    g_AkaoCmd.params[1] = param;
    AkaoExec();
}

// queue sound command 0x20
void func_800BBA40(s32 arg0) {
    s32 param;

    g_AkaoCmd.opcode = AKAO_PLAY_SOUND;
    param = arg0 & 0xFFFF;
    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
    g_AkaoCmd.params[1] = param;
    AkaoExec();
}

void func_800BBA84(u16 arg0, s32 arg1, s32 arg2) {
    s32 pan;
    s16 actor;

    actor = arg1;
    if (actor == -1) {
        pan = arg2 & 0xFF;
    } else {
        pan = ((g_modelScreenPos[actor].prevX / 5) * 2) & 0x7E;
    }
    g_AkaoCmd.params[0] = pan;
    g_AkaoCmd.opcode = AKAO_PLAY_SOUND;
    g_AkaoCmd.params[1] = arg0;
    AkaoExec();
}

// Sets unk1 of the first six queued actions. When the first action id is 1,
// it also fills those six actions, five impact records and twelve target
// entries with fixed values. The statement order is the one that matches.
void func_800BBB20(void) {
    g_BattleActionQueue[0].unk1 = 1;
    g_BattleActionQueue[1].unk1 = 1;
    g_BattleActionQueue[2].unk1 = 1;
    g_BattleActionQueue[3].unk1 = 1;
    g_BattleActionQueue[4].unk1 = 1;
    g_BattleActionQueue[5].unk1 = 1;
    if (g_BattleActionQueue[0].actionId == 1) {
        g_BattleActionQueue[0].actionId = 1;
        g_BattleActionQueue[1].actionId = 1;
        g_BattleActionQueue[2].actionId = 1;
        g_BattleActionQueue[3].actionId = 1;
        g_BattleActionQueue[4].actionId = 1;
        g_BattleActionQueue[5].actionId = 1;
        g_BattleActionQueue[6].actionId = -1;
        g_BattleActionQueue[0].targetIndex = 0;
        g_BattleActionQueue[0].unk8 = 0;
        g_BattleActionQueue[1].targetIndex = 2;
        g_BattleActionQueue[2].targetIndex = 4;
        g_BattleActionQueue[3].targetIndex = 6;
        g_BattleActionQueue[4].targetIndex = 8;
        g_BattleActionQueue[5].targetIndex = 10;
        g_BattleActionQueue[0].unk5 = 0x3C;
        g_BattleActionQueue[1].unk5 = 0x3D;
        g_BattleActionQueue[2].unk5 = 0x3E;
        g_BattleActionQueue[3].unk5 = 0x3F;
        g_BattleActionQueue[4].unk5 = 0x40;
        g_BattleActionQueue[5].unk5 = 0x47;
        g_BattleActionQueue[0].unk3 = 0x14;
        g_BattleActionQueue[1].unk3 = 0x14;
        g_BattleActionQueue[2].unk3 = 0x14;
        g_BattleActionQueue[3].unk3 = 0x14;
        g_BattleActionQueue[4].unk3 = 0x14;
        g_BattleActionQueue[5].unk3 = 0x14;
        g_BattleActionQueue[0].unk2 = 0x1E;
        g_BattleActionQueue[1].unk2 = 0x1E;
        g_BattleActionQueue[2].unk2 = 0x1E;
        g_BattleActionQueue[3].unk2 = 0x1E;
        g_BattleActionQueue[4].unk2 = 0x1E;
        g_BattleActionQueue[5].unk2 = 0x1E;
        g_BattleActionQueue[1].unk8 = -4;
        g_BattleActionQueue[2].unk8 = -4;
        g_BattleActionQueue[3].unk8 = -4;
        g_BattleActionQueue[4].unk8 = -4;
        g_BattleActionQueue[5].unk8 = -4;
        D_800F9F3C[0].damage = 100;
        D_800F9F3C[0].damageFlags = 0;
        D_800F9F3C[0].impactSfxId = -1;
        D_800F9F3C[0].impactEffectId = -1;
        D_800F9F3C[1].damage = 200;
        D_800F9F3C[1].damageFlags = 0;
        D_800F9F3C[1].impactSfxId = -1;
        D_800F9F3C[1].impactEffectId = -1;
        D_800F9F3C[2].damage = 300;
        D_800F9F3C[2].damageFlags = 0;
        D_800F9F3C[2].impactSfxId = -1;
        D_800F9F3C[2].impactEffectId = -1;
        D_800F9F3C[3].damage = 400;
        D_800F9F3C[3].damageFlags = 0;
        D_800F9F3C[3].impactSfxId = -1;
        D_800F9F3C[3].impactEffectId = -1;
        D_800F9F3C[4].damage = 500;
        D_800F9F3C[4].damageFlags = 0;
        D_800F9F3C[4].impactSfxId = -1;
        D_800F9F3C[4].impactEffectId = -1;
        g_BattleQueueTargets[0].targetId = 4;
        g_BattleQueueTargets[0].hurtAnimScript = 1;
        g_BattleQueueTargets[0].extraDataIndex = 0;
        g_BattleQueueTargets[0].flags = 0;
        g_BattleQueueTargets[1].targetId = -1;
        g_BattleQueueTargets[2].targetId = 5;
        g_BattleQueueTargets[2].hurtAnimScript = 1;
        g_BattleQueueTargets[2].extraDataIndex = 1;
        g_BattleQueueTargets[2].flags = 0;
        g_BattleQueueTargets[3].targetId = -1;
        g_BattleQueueTargets[4].targetId = 4;
        g_BattleQueueTargets[4].hurtAnimScript = 1;
        g_BattleQueueTargets[4].extraDataIndex = 2;
        g_BattleQueueTargets[4].flags = 0;
        g_BattleQueueTargets[5].targetId = -1;
        g_BattleQueueTargets[6].targetId = 6;
        g_BattleQueueTargets[6].hurtAnimScript = 1;
        g_BattleQueueTargets[6].extraDataIndex = 3;
        g_BattleQueueTargets[6].flags = 0;
        g_BattleQueueTargets[7].targetId = -1;
        g_BattleQueueTargets[8].targetId = 4;
        g_BattleQueueTargets[8].hurtAnimScript = 1;
        g_BattleQueueTargets[8].extraDataIndex = 4;
        g_BattleQueueTargets[8].flags = 0;
        g_BattleQueueTargets[9].targetId = -1;
        g_BattleQueueTargets[10].targetId = 2;
        g_BattleQueueTargets[10].hurtAnimScript = 0;
        g_BattleQueueTargets[10].extraDataIndex = 0;
        g_BattleQueueTargets[10].flags = 0;
        g_BattleQueueTargets[11].targetId = -1;
    }
}

static void func_800BBDF8(void) {
    if (g_dbIndex == 0) {
        D_800F4AF4 = D_80163C74;
        if ((u32)D_80163C74 > (u32)0x80184000) {
            PadStop();
            ResetGraph(1);
            StopCallback();
            SystemError('b', 0);
        }
    } else {
        D_800F4AF8 = D_80163C74;
        if ((u32)D_80163C74 > (u32)0x801A0000) {
            PadStop();
            ResetGraph(1);
            StopCallback();
            SystemError('b', 1);
        }
    }
}

// the callback writes -1 over field 0 of its slot to have the Update free it
s32 BattleEffectRegister(void (*callback)(void)) {
    s16 i;

    for (i = 0; i < 100; i++) {
        if (!g_BattleEffectCallbacks[i]) {
            if (i >= g_BattleEffectCursor) {
                g_BattleEffectCallbacks[i] = callback;
                g_BattleEffectSlots[i].raw.D_80162978 = g_BattleEffectCursor;
                g_BattleEffectCount++;
                return i;
            }
        }
    }

    PadStop();
    ResetGraph(1);
    StopCallback();
    SystemError('a', 1);
}

s32 BattleMovementRegister(void (*callback)(void)) {
    s16 i;

    for (i = 0; i < 10; i++) {
        if (!g_BattleMovementCallbacks[i]) {
            if (i >= g_BattleMovementCursor) {
                g_BattleMovementCallbacks[i] = callback;
                g_BattleMovementSlots[i].D_801620AC = g_BattleMovementCursor;
                g_BattleMovementCount++;
                return i;
            }
        }
    }

    PadStop();
    ResetGraph(1);
    StopCallback();
    SystemError('a', 2);
}

// q-gears: "add effect callback"
s32 BattleDetachedRegister(void (*callback)(void)) {
    s16 i;

    for (i = 0; i < 60; i++) {
        if (!g_BattleDetachedCallbacks[i]) {
            if (i >= g_BattleDetachedCursor) {
                g_BattleDetachedCallbacks[i] = callback;
                g_BattleDetachedSlots[i].raw.D_801621F0 = g_BattleDetachedCursor;
                g_BattleDetachedCount++;
                return i;
            }
        }
    }

    PadStop();
    ResetGraph(1);
    StopCallback();
    SystemError('a', 4);
}

static s32 BattleCameraRegister(void (*callback)(void)) {
    s16 i;

    for (i = 0; i < 16; i++) {
        if (!g_BattleCameraCallbacks[i]) {
            g_BattleCameraCallbacks[i] = callback;
            g_BattleCameraSlots[i].D_800F7ED8 = g_BattleCameraCursor;
            g_BattleCameraCount++;
            return i;
        }
    }

    PadStop();
    ResetGraph(1);
    StopCallback();
    SystemError('a', 3);
}

// q-gears: "init damage, unit movement, effect and camera callback arrays"
static void BattleCallbacksReset(void) {
    s32 i;

    g_BattleEffectCount = g_BattleMovementCount = g_BattleDetachedCount = 0;

    for (i = 0; i < 100; i++) {
        g_BattleEffectCallbacks[i] = NULL;
        g_BattleEffectSlots[i].raw.D_80162978 = g_BattleEffectSlots[i].raw.D_8016297A = 0;
    }
    for (i = 0; i < 10; i++) {
        g_BattleMovementCallbacks[i] = NULL;
        g_BattleMovementSlots[i].D_801620AC = g_BattleMovementSlots[i].D_801620AE = 0;
    }
    for (i = 0; i < 60; i++) {
        g_BattleDetachedCallbacks[i] = NULL;
        g_BattleDetachedSlots[i].raw.D_801621F0 = g_BattleDetachedSlots[i].raw.D_801621F2 = 0;
    }

    BattleCameraResetCallbacks();
}

static void BattleCameraResetCallbacks(void) {
    s32 i;

    g_BattleCameraCount = 0;
    for (i = 0; i < 0x10; i++) {
        g_BattleCameraCallbacks[i] = 0;
        g_BattleCameraSlots[i].D_800F7ED8 = 0;
        g_BattleCameraSlots[i].D_800F7EDA = 0;
    }
}

// drives the 0x64 queue; q-gears calls that one the damage callbacks
static void BattleEffectUpdate(void) {
    void (*callback)(void);

    for (g_BattleEffectCursor = 0; g_BattleEffectCursor < 100; g_BattleEffectCursor++) {
        callback = g_BattleEffectCallbacks[g_BattleEffectCursor];
        if (callback) {
            callback();
            if (g_BattleEffectSlots[g_BattleEffectCursor].raw.D_80162978 == -1) {
                g_BattleEffectSlots[g_BattleEffectCursor].raw.D_80162978 = 0;
                g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A = 0;
                g_BattleEffectCallbacks[g_BattleEffectCursor] = NULL;
                g_BattleEffectCount--;
            }
        }
    }
    g_BattleEffectCursor = 0;
}

static void BattleMovementUpdate(void) {
    void (*callback)(void);

    for (g_BattleMovementCursor = 0; g_BattleMovementCursor < 10; g_BattleMovementCursor++) {
        callback = g_BattleMovementCallbacks[g_BattleMovementCursor];
        if (callback) {
            callback();
            if (g_BattleMovementSlots[g_BattleMovementCursor].D_801620AC == -1) {
                g_BattleMovementSlots[g_BattleMovementCursor].D_801620AC = 0;
                g_BattleMovementSlots[g_BattleMovementCursor].D_801620AE = 0;
                g_BattleMovementCallbacks[g_BattleMovementCursor] = NULL;
                g_BattleMovementCount--;
            }
        }
    }
    g_BattleMovementCursor = 0;
}

// q-gears: "effects update"
static void BattleDetachedUpdate(void) {
    void (*callback)(void);

    for (g_BattleDetachedCursor = 0; g_BattleDetachedCursor < 60; g_BattleDetachedCursor++) {
        callback = g_BattleDetachedCallbacks[g_BattleDetachedCursor];
        if (callback) {
            callback();
            if (g_BattleDetachedSlots[g_BattleDetachedCursor].raw.D_801621F0 == -1) {
                g_BattleDetachedSlots[g_BattleDetachedCursor].raw.D_801621F0 = 0;
                g_BattleDetachedSlots[g_BattleDetachedCursor].raw.D_801621F2 = 0;
                g_BattleDetachedCallbacks[g_BattleDetachedCursor] = NULL;
                g_BattleDetachedCount--;
            }
        }
    }
    g_BattleDetachedCursor = 0;
}

static void BattleCameraUpdate(void) {
    void (*callback)(void);

    for (g_BattleCameraCursor = 0; g_BattleCameraCursor < 16; g_BattleCameraCursor++) {
        callback = g_BattleCameraCallbacks[g_BattleCameraCursor];
        if (callback) {
            callback();
            if (g_BattleCameraSlots[g_BattleCameraCursor].D_800F7ED8 == -1) {
                g_BattleCameraSlots[g_BattleCameraCursor].D_800F7ED8 = 0;
                g_BattleCameraSlots[g_BattleCameraCursor].D_800F7EDA = 0;
                g_BattleCameraCallbacks[g_BattleCameraCursor] = NULL;
                g_BattleCameraCount--;
            }
        }
    }
    g_BattleCameraCursor = 0;
}

static void func_800BC72C(void) {
    func_800C1104();
    func_800BCA58(3);
}

void CopyCameraStartEndFromBattleSetup(void) {
    g_BattleCameraPos.vx = g_BattleData.activeEncounter.camera[D_80163B3C].start.x;
    g_BattleCameraPos.vy = g_BattleData.activeEncounter.camera[D_80163B3C].start.y;
    g_BattleCameraPos.vz = g_BattleData.activeEncounter.camera[D_80163B3C].start.z;
    g_BattleCameraTarget.vx = g_BattleData.activeEncounter.camera[D_80163B3C].direction.x;
    g_BattleCameraTarget.vy = g_BattleData.activeEncounter.camera[D_80163B3C].direction.y;
    g_BattleCameraTarget.vz = g_BattleData.activeEncounter.camera[D_80163B3C].direction.z;
}

// run both per-slot handlers for each of the three party slots, then the
// shared tail step; skipped entirely while D_801590DC is set
static void func_800BC81C(s16 arg0, s16 arg1) {
    s32 i;

    if (D_801590DC == 0) {
        for (i = 0; i < 3; i++) {
            func_800BEA38(i, arg1, arg0);
            func_800BCB1C(i, arg1, arg0);
        }
        BattleCameraUpdate();
    }
}

void func_800BC8B0(s16 arg0) {
    if (g_BattleData.activeEncounter.setup.stageID == 0x4E) {
        Savemap.config &= 0xFCFF;
    }
    if (D_800F7ED4 == 100) {
        if ((Savemap.config & 0x300) == 0x100) {
            CopyCameraStartEndFromBattleSetup();
        } else {
            D_801031E0 = 1;
            func_800BCA58(D_800F837C);
        }
    } else if (D_800F3896 == 0 && D_800FAFDC == 0) {
        func_800BC72C();
    } else if (arg0 == -2) {
        D_801031E0 = 1;
        func_800BCA58(D_800F837C);
    } else if (arg0 == -1) {
        if ((Savemap.config & 0x300) == 0x100) {
            CopyCameraStartEndFromBattleSetup();
        } else {
            func_800BC72C();
        }
    } else if ((Savemap.config & 0x300) == 0x100) {
        if ((arg0 >= 0x3B && arg0 <= 0x3C) || arg0 == 0x45 || arg0 == 0x59 || arg0 == 0x6D || arg0 == 0x77 ||
            arg0 == 0xCB) {
            if (D_800F7DE4 == 1) {
                func_800BC72C();
            } else {
                D_801031E0 = 1;
                func_800BCA58(D_800F837C);
            }
        } else {
            CopyCameraStartEndFromBattleSetup();
        }
    } else if (D_800F7DE4 == 1 && g_BattleData.activeEncounter.setup.stageID != 0x4E) {
        func_800BC72C();
    } else {
        D_801031E0 = 1;
        func_800BCA58(D_800F837C);
    }
}

// Makes the point of one camera track pair the current camera position and target.
void func_800BCA58(s16 category) {
    g_BattleCameraPos.vx = D_80151844[category].point.vx;
    g_BattleCameraPos.vy = D_80151844[category].point.vy;
    g_BattleCameraPos.vz = D_80151844[category].point.vz;
    g_BattleCameraTarget.vx = D_801518A4[category].point.vx;
    g_BattleCameraTarget.vy = D_801518A4[category].point.vy;
    g_BattleCameraTarget.vz = D_801518A4[category].point.vz;
}

// A camera slot while it moves a point of the camera along a track.
typedef struct {
    /* 0x00 */ s16 D_800F7ED8;
    /* 0x02 */ s16 D_800F7EDA;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6[3];
    /* 0x0C */ s16 unkC[3];
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14[3];
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ u8 unk20[8];
} BattleCameraMoveSlot; // size:0x28

// The scratchpad at 0x1F800020 while a camera script runs
typedef struct {
    /* 0x0 */ u8 running;
    /* 0x1 */ u8 op;
    /* 0x2 */ u8 pad2[2];
    /* 0x4 */ u8* script;
    /* 0x8 */ s16 unk8; // a camera slot, or a distance
    /* 0xA */ s16 angle;
} BattleCameraScript;

extern u8** D_801A0000;
extern u8** D_801A0004;
extern u8** D_801A0008;
extern u8** D_801A000C;
extern u8 D_800EA198[];
extern u8* D_800E9FF8[];
extern u8 D_800EA194[];
extern u8* D_800E9E5C[];
void func_800BFDA0(void);
void func_800BFB88(void);
void BattleApplyToggleFlag(void);
void func_800BFF88(s16 arg0, s16 arg1, s16 arg2, u8 arg3);
void func_800BE49C(void);
void func_800BE69C(s16 arg0, u8 arg1, u8* arg2, u8 arg3);
static s16 func_800BFA98(u8* arg0, s32 arg1);
static s16 func_800BFB10(u8* arg0, s32 arg1);
u_long* func_800C4FC8(u8 r, u8 g, u8 b);
void func_800C0088(s16 arg0, s16 arg1, s16 arg2);

// Runs the camera position script of one track until it waits or ends.
// Case 0xD5 calls func_800BBA84 through an (s32, s32, s32) type: retail passes
// the sound id as an int there, with no u16 conversion. Natively GCC only warns.
void func_800BCB1C(u8 arg0, s16 arg1, s16 arg2) {
    BattleCameraScript* cs = (BattleCameraScript*)0x1F800020;
    BattleCameraMoveSlot* slot;
    s32 index;
    u8** scripts = D_801A0000;
    s32 soundId;
    s32 actor;

    cs->running = 1;
    cs->script = scripts[arg2 * 3 + arg0];
    if (arg2 == -3) {
        scripts = D_801A0008;
        cs->script = scripts[arg0];
    }
    if (arg2 == -1) {
        cs->script = D_800EA194;
    }
    if (arg2 == -2) {
        cs->script = D_800E9E5C[D_80163F30];
    }
    if (D_80151844[arg0].pos == 0xFF) {
        D_80151844[arg0].unkC = 0;
        D_80151844[arg0].pos = 0;
        D_80151844[arg0].unkA = 0;
        D_80151844[arg0].unkD = 0;
    }
    while (cs->running) {
        cs->op = cs->script[D_80151844[arg0].pos++];
        switch (cs->op) {
        case 0xFE:
            if (D_80151844[arg0].unkA == 0) {
                cs->op = cs->script[D_80151844[arg0].pos];
                if (cs->op == 0xC0) {
                    D_80151844[arg0].unkA = D_80151844[arg0].pos = 0;
                }
            }
            break;
        case 0xD7:
            *(s32*)0x1F800000 = cs->script[D_80151844[arg0].pos++];
            *(s32*)0x1F800004 = cs->script[D_80151844[arg0].pos++];
            (&D_80166F68)[*(s32*)0x1F800000] = *(s32*)0x1F800004;
            BattleApplyToggleFlag();
            break;
        case 0xD5:
            soundId = func_800BFA98(cs->script, arg0);
            *(s32*)0x1F800000 = soundId;
            ((void (*)(s32, s32, s32))func_800BBA84)(soundId, -1, 0x40);
            break;
        case 0xD6:
            func_800BBA84(0x10C, -1, 0x40);
            D_80163C74 = (DR_MODE*)func_800C4FC8(0xFA, 0xFA, 0xFA);
            break;
        case 0xD9:
            D_80151844[arg0].point.vx = g_BattleCameraPos.vx;
            D_80151844[arg0].point.vy = g_BattleCameraPos.vy;
            D_80151844[arg0].point.vz = g_BattleCameraPos.vz;
            break;
        case 0xE1:
            D_80151844[arg0].point.vx = g_BattleData.activeEncounter.camera[D_80163B3C].start.x;
            D_80151844[arg0].point.vy = g_BattleData.activeEncounter.camera[D_80163B3C].start.y;
            D_80151844[arg0].point.vz = g_BattleData.activeEncounter.camera[D_80163B3C].start.z;
            break;
        case 0xDD:
            D_80163B3C = cs->script[D_80151844[arg0].pos++];
            break;
        case 0xE2:
            index = BattleCameraRegister(func_800C0410);
            slot = (BattleCameraMoveSlot*)&g_BattleCameraSlots[index];
            slot->unk6[0] = g_BattleData.activeEncounter.camera[D_80163B3C].start.x;
            slot->unk6[1] = g_BattleData.activeEncounter.camera[D_80163B3C].start.y;
            slot->unk6[2] = g_BattleData.activeEncounter.camera[D_80163B3C].start.z;
            slot->unk4 = cs->script[D_80151844[arg0].pos++];
            slot->unkC[0] = D_80151844[arg0].point.vx;
            slot->unkC[1] = D_80151844[arg0].point.vy;
            slot->unkC[2] = D_80151844[arg0].point.vz;
            slot->unk12 = arg0;
            break;
        case 0xDA:
            D_80151844[arg0].unkD = 0;
            break;
        case 0xDB:
            D_80151844[arg0].unkD = 1;
            break;
        case 0xDE:
            if (cs->script[D_80151844[arg0].pos++]) {
                D_80161EEC = 3;
            }
            break;
        case 0xF9:
            D_80151844[arg0].point.vx = func_800BFA98(cs->script, arg0);
            D_80151844[arg0].point.vy = func_800BFA98(cs->script, arg0);
            D_80151844[arg0].point.vz = func_800BFA98(cs->script, arg0);
            break;
        case 0xF8:
            index = BattleCameraRegister(func_800BE49C);
            g_BattleCameraSlots[index].unk6[1] = func_800BFA98(cs->script, arg0);
            g_BattleCameraSlots[index].unk6[2] = func_800BFA98(cs->script, arg0);
            g_BattleCameraSlots[index].unkC[0] = func_800BFA98(cs->script, arg0);
            g_BattleCameraSlots[index].unkC[1] = func_800BFA98(cs->script, arg0);
            g_BattleCameraSlots[index].unk6[0] = func_800BFA98(cs->script, arg0);
            g_BattleCameraSlots[index].unk4 = func_800BFA98(cs->script, arg0);
            g_BattleCameraSlots[index].unk18 = arg0;
            break;
        case 0xF5:
            D_80151844[arg0].unkA = cs->script[D_80151844[arg0].pos++];
            break;
        case 0xF4:
            if (D_80151844[arg0].unkA != 0) {
                D_80151844[arg0].unkA--;
                D_80151844[arg0].pos--;
                cs->running = 0;
            }
            break;
        case 0xDC:
            D_80151844[arg0].unkC = 1;
            break;
        case 0xF1:
            D_80151844[arg0].unkC = 0;
            break;
        case 0xDF:
            D_80161EEC = 0xF;
            break;
        case 0xF3:
            *(s32*)0x1F80000C = cs->script[D_80151844[arg0].pos++];
            *(s32*)0x1F800008 = func_800BFA98(cs->script, arg0);
            cs->angle = (u16)*(s32*)0x1F800008 + 0x800 - g_BattleModels[D_80161EEC].rootRot.vy;
            cs->unk8 = ((g_BattleModels[D_801590CC].collisionRadius * g_BattleModels[D_801590CC].scale) >> 12) +
                       ((g_BattleModels[D_80161EEC].collisionRadius * g_BattleModels[D_80161EEC].scale) >> 12);
            D_80151844[arg0].point.vx =
                g_BattleModels[D_80161EEC].rootTrans.vx - ((rsin(cs->angle) * cs->unk8 / 4096) << *(s32*)0x1F80000C);
            D_80151844[arg0].point.vz =
                g_BattleModels[D_80161EEC].rootTrans.vz + ((rcos(cs->angle) * cs->unk8 / 4096) << *(s32*)0x1F80000C);
            D_80151844[arg0].point.vy = D_801518A4[arg0].point.vy - func_800BFA98(cs->script, arg0);
            break;
        case 0xF2:
            *(s32*)0x1F80000C = cs->script[D_80151844[arg0].pos++];
            *(s32*)0x1F800008 = func_800BFA98(cs->script, arg0);
            cs->angle = (u16)*(s32*)0x1F800008 + 0x800 - g_BattleModels[D_801590CC].rootRot.vy;
            cs->unk8 = ((g_BattleModels[D_801590CC].collisionRadius * g_BattleModels[D_801590CC].scale) >> 12) +
                       ((g_BattleModels[D_80161EEC].collisionRadius * g_BattleModels[D_80161EEC].scale) >> 12);
            D_80151844[arg0].point.vx =
                g_BattleModels[D_801590CC].rootTrans.vx - ((rsin(cs->angle) * cs->unk8 / 4096) << *(s32*)0x1F80000C);
            D_80151844[arg0].point.vz =
                g_BattleModels[D_801590CC].rootTrans.vz + ((rcos(cs->angle) * cs->unk8 / 4096) << *(s32*)0x1F80000C);
            D_80151844[arg0].point.vy = D_801518A4[arg0].point.vy - func_800BFA98(cs->script, arg0);
            break;
        case 0xEF:
            *(s32*)0x1F80000C = cs->script[D_80151844[arg0].pos++];
            *(s32*)0x1F800014 = g_BattleModels[*(s32*)0x1F80000C].boneIndices[cs->script[D_80151844[arg0].pos++]];
            *(s32*)0x1F800000 = func_800BFA98(cs->script, arg0);
            *(s32*)0x1F800004 = func_800BFA98(cs->script, arg0);
            *(s32*)0x1F800008 = func_800BFA98(cs->script, arg0);
            func_800BFF88(*(s32*)0x1F80000C, *(s32*)0x1F800014, arg0, 0);
            cs->running = 0;
            break;
        case 0xF7:
            *(s32*)0x1F800014 = g_BattleModels[D_80161EEC].boneIndices[cs->script[D_80151844[arg0].pos++]];
            *(s32*)0x1F800000 = func_800BFA98(cs->script, arg0);
            *(s32*)0x1F800004 = func_800BFA98(cs->script, arg0);
            *(s32*)0x1F800008 = func_800BFA98(cs->script, arg0);
            func_800BFF88(D_80161EEC, *(s32*)0x1F800014, arg0, 1);
            cs->running = 0;
            break;
        case 0xF0:
            *(s32*)0x1F800014 = g_BattleModels[D_801590CC].boneIndices[cs->script[D_80151844[arg0].pos++]];
            *(s32*)0x1F800000 = func_800BFA98(cs->script, arg0);
            *(s32*)0x1F800004 = func_800BFA98(cs->script, arg0);
            *(s32*)0x1F800008 = func_800BFA98(cs->script, arg0);
            func_800BFF88(D_801590CC, *(s32*)0x1F800014, arg0, 0);
            cs->running = 0;
            break;
        case 0xEB:
            cs->unk8 = BattleCameraRegister(func_800BFB88);
            g_BattleCameraSlots[cs->unk8].unk6[1] = actor = cs->script[D_80151844[arg0].pos++];
            *(s32*)0x1F80000C = actor;
            g_BattleCameraSlots[cs->unk8].unk6[2] =
                g_BattleModels[*(s32*)0x1F80000C].boneIndices[cs->script[D_80151844[arg0].pos++]];
            g_BattleCameraSlots[cs->unk8].unkC[1] = func_800BFA98(cs->script, arg0);
            *(s32*)&g_BattleCameraSlots[cs->unk8].unkC[2] = func_800BFA98(cs->script, arg0);
            g_BattleCameraSlots[cs->unk8].unk6[0] = func_800BFA98(cs->script, arg0);
            g_BattleCameraSlots[cs->unk8].unk4 = cs->script[D_80151844[arg0].pos++];
            g_BattleCameraSlots[cs->unk8].unkC[0] = arg0;
            g_BattleCameraSlots[cs->unk8].unk18 = 0;
            break;
        case 0xE9:
            cs->unk8 = BattleCameraRegister(func_800BFB88);
            g_BattleCameraSlots[cs->unk8].unk6[1] = D_80161EEC;
            g_BattleCameraSlots[cs->unk8].unk6[2] =
                g_BattleModels[D_80161EEC].boneIndices[cs->script[D_80151844[arg0].pos++]];
            g_BattleCameraSlots[cs->unk8].unkC[1] = func_800BFA98(cs->script, arg0);
            *(s32*)&g_BattleCameraSlots[cs->unk8].unkC[2] = func_800BFA98(cs->script, arg0);
            g_BattleCameraSlots[cs->unk8].unk6[0] = func_800BFA98(cs->script, arg0);
            g_BattleCameraSlots[cs->unk8].unk4 = cs->script[D_80151844[arg0].pos++];
            g_BattleCameraSlots[cs->unk8].unkC[0] = arg0;
            g_BattleCameraSlots[cs->unk8].unk18 = 1;
            break;
        case 0xE7:
            cs->unk8 = BattleCameraRegister(func_800BFB88);
            g_BattleCameraSlots[cs->unk8].unk6[1] = D_801590CC;
            g_BattleCameraSlots[cs->unk8].unk6[2] =
                g_BattleModels[D_801590CC].boneIndices[cs->script[D_80151844[arg0].pos++]];
            g_BattleCameraSlots[cs->unk8].unkC[1] = func_800BFA98(cs->script, arg0);
            *(s32*)&g_BattleCameraSlots[cs->unk8].unkC[2] = func_800BFA98(cs->script, arg0);
            g_BattleCameraSlots[cs->unk8].unk6[0] = func_800BFA98(cs->script, arg0);
            g_BattleCameraSlots[cs->unk8].unk4 = cs->script[D_80151844[arg0].pos++];
            g_BattleCameraSlots[cs->unk8].unkC[0] = arg0;
            g_BattleCameraSlots[cs->unk8].unk18 = 0;
            break;
        case 0xE6:
            slot = (BattleCameraMoveSlot*)&g_BattleCameraSlots[BattleCameraRegister(func_800C0410)];
            slot->unk6[0] = func_800BFA98(cs->script, arg0);
            slot->unk6[1] = func_800BFA98(cs->script, arg0);
            slot->unk6[2] = func_800BFA98(cs->script, arg0);
            slot->unk4 = cs->script[D_80151844[arg0].pos++];
            slot->unkC[0] = D_80151844[arg0].point.vx;
            slot->unkC[1] = D_80151844[arg0].point.vy;
            slot->unkC[2] = D_80151844[arg0].point.vz;
            slot->unk12 = arg0;
            break;
        case 0xE0:
            *(s32*)0x1F800014 = cs->script[D_80151844[arg0].pos++];
            *(s32*)0x1F80000C = cs->script[D_80151844[arg0].pos++];
            *(s32*)0x1F800000 =
                D_80151200[D_80161EEC].camera[*(s32*)0x1F800014][0] + g_BattleModels[D_80161EEC].rootTrans.vx;
            *(s32*)0x1F800008 =
                D_80151200[D_80161EEC].camera[*(s32*)0x1F800014][2] + g_BattleModels[D_80161EEC].rootTrans.vz;
            if (*(s32*)0x1F800014 == 0) {
                *(s32*)0x1F800004 = D_80151200[D_80161EEC].camera[0][1];
            } else {
                *(s32*)0x1F800004 =
                    D_80151200[D_80161EEC].camera[*(s32*)0x1F800014][1] + g_BattleModels[D_80161EEC].rootTrans.vy;
            }
            slot = (BattleCameraMoveSlot*)&g_BattleCameraSlots[BattleCameraRegister(func_800C0410)];
            slot->unk6[0] = *(s32*)0x1F800000;
            slot->unk6[1] = *(s32*)0x1F800004;
            slot->unk6[2] = *(s32*)0x1F800008;
            slot->unk4 = *(s32*)0x1F80000C;
            slot->unkC[0] = D_80151844[arg0].point.vx;
            slot->unkC[1] = D_80151844[arg0].point.vy;
            slot->unkC[2] = D_80151844[arg0].point.vz;
            slot->unk12 = arg0;
            break;
        case 0xD8:
            *(s32*)0x1F80001C = D_801517F0[cs->script[D_80151844[arg0].pos++]];
            *(s32*)0x1F800014 = g_BattleModels[*(s32*)0x1F80001C].boneIndices[cs->script[D_80151844[arg0].pos++]];
            func_800BE69C(*(s32*)0x1F80001C, arg0, cs->script, 1);
            break;
        case 0xE5:
            *(s32*)0x1F800014 = g_BattleModels[D_80161EEC].boneIndices[cs->script[D_80151844[arg0].pos++]];
            func_800BE69C(D_80161EEC, arg0, cs->script, 1);
            break;
        case 0xE4:
            *(s32*)0x1F800014 = g_BattleModels[D_801590CC].boneIndices[cs->script[D_80151844[arg0].pos++]];
            func_800BE69C(D_801590CC, arg0, cs->script, 0);
            break;
        case 0xE3:
            *(s32*)0x1F800010 = cs->script[D_80151844[arg0].pos++];
            *(s32*)0x1F800014 = g_BattleModels[*(s32*)0x1F800010].boneIndices[cs->script[D_80151844[arg0].pos++]];
            func_800BE69C(*(s32*)0x1F800010, arg0, cs->script, 0);
            break;
        case 0xFF:
            D_80151844[arg0].pos--;
            cs->running = 0;
            break;
        default:
            cs->running = 0;
            break;
        }
    }
}

void func_800BE49C(void) {
    s32 cursor;
    u8 category;

    cursor = g_BattleCameraCursor;
    category = g_BattleCameraSlots[cursor].unk18;
    if (g_BattleCameraSlots[cursor].unk4 == 1) {
        g_BattleCameraSlots[cursor].D_800F7ED8 = -1;
    }
    g_BattleCameraSlots[cursor].unkC[0] += g_BattleCameraSlots[cursor].unk6[1];
    D_80151844[category].point.vx =
        ((rsin(g_BattleCameraSlots[cursor].unkC[0]) * g_BattleCameraSlots[cursor].unk6[2]) >> 9) +
        D_801518A4[category].point.vx;
    D_80151844[category].point.vz =
        ((rcos(g_BattleCameraSlots[cursor].unkC[0]) * g_BattleCameraSlots[cursor].unk6[2]) >> 9) +
        D_801518A4[category].point.vz;
    D_80151844[category].point.vy += g_BattleCameraSlots[cursor].unk6[0];
    g_BattleCameraSlots[cursor].unk6[2] += g_BattleCameraSlots[cursor].unkC[1];
    g_BattleCameraSlots[cursor].unk4--;
}

static void func_800C018C(s16 arg0, s16 arg1, s32 arg2, s32 arg3);
static void func_800C0254(s16 arg0, s16 arg1);

void func_800BE69C(s16 arg0, u8 arg1, u8* arg2, u8 arg3) {
    BattleCameraMoveSlot* slot;

    *(s32*)0x1F800000 = func_800BFA98(arg2, arg1);
    *(s32*)0x1F800004 = func_800BFA98(arg2, arg1);
    *(s32*)0x1F800008 = func_800BFA98(arg2, arg1);
    *(s32*)0x1F80000C = arg2[D_80151844[arg1].pos++];
    func_800C018C(arg0, *(s16*)0x1F800014, arg1, arg3);
    slot = (BattleCameraMoveSlot*)&g_BattleCameraSlots[BattleCameraRegister(func_800C0410)];
    slot->unk6[0] = *(s32*)0x1F800000;
    slot->unk6[1] = *(s32*)0x1F800004;
    slot->unk6[2] = *(s32*)0x1F800008;
    slot->unk4 = *(s32*)0x1F80000C;
    slot->unkC[0] = D_80151844[arg1].point.vx;
    slot->unkC[1] = D_80151844[arg1].point.vy;
    slot->unkC[2] = D_80151844[arg1].point.vz;
    slot->unk12 = arg1;
}

extern u8 D_800F4B00;

void func_800BE86C(s16 arg0, u8 arg1, u8* arg2) {
    BattleCameraMoveSlot* slot;

    *(s32*)0x1F800000 = func_800BFB10(arg2, arg1);
    *(s32*)0x1F800004 = func_800BFB10(arg2, arg1);
    *(s32*)0x1F800008 = func_800BFB10(arg2, arg1);
    *(s32*)0x1F80000C = arg2[D_801518A4[arg1].pos++];
    func_800C0254(arg0, *(s16*)0x1F800014);
    slot = (BattleCameraMoveSlot*)&g_BattleCameraSlots[BattleCameraRegister(func_800C0900)];
    slot->unk6[0] = *(s32*)0x1F800000;
    if (D_800F4B00 != 0) {
        slot->unk6[1] = 0;
    } else {
        slot->unk6[1] = *(s32*)0x1F800004;
    }
    slot->unk6[2] = *(s32*)0x1F800008;
    slot->unk4 = *(s32*)0x1F80000C;
    slot->unkC[0] = D_801518A4[arg1].point.vx;
    slot->unkC[1] = D_801518A4[arg1].point.vy;
    slot->unkC[2] = D_801518A4[arg1].point.vz;
    slot->unk12 = arg1;
}

// Runs the camera target script of one track until it waits or ends
void func_800BEA38(u8 arg0, s16 arg1, s16 arg2) {
    BattleCameraScript* cs = (BattleCameraScript*)0x1F800020;
    BattleCameraMoveSlot* slot;
    s32 actor;
    u8** scripts = D_801A0004;

    cs->running = 1;
    cs->script = scripts[arg2 * 3 + arg0];
    if (arg2 == -3) {
        scripts = D_801A000C;
        cs->script = scripts[arg0];
    }
    if (arg2 == -1) {
        cs->script = D_800EA198;
    }
    if (arg2 == -2) {
        cs->script = D_800E9FF8[D_80163F30];
    }
    if (D_801518A4[arg0].pos == 0xFF) {
        D_801518A4[arg0].pos = 0;
        D_801518A4[arg0].unkA = 0;
        D_801518A4[arg0].unkC = 0;
        D_800F4B00 = 0;
    }
    while (cs->running) {
        cs->op = cs->script[D_801518A4[arg0].pos++];
        switch (cs->op) {
        case 0xFE:
            if (D_801518A4[arg0].unkA == 0) {
                cs->op = cs->script[D_801518A4[arg0].pos];
                if (cs->op == 0xC0) {
                    D_801518A4[arg0].unkA = D_801518A4[arg0].pos = 0;
                }
            }
            break;
        case 0xFA:
            D_801518A4[arg0].point.vx = func_800BFB10(cs->script, arg0);
            D_801518A4[arg0].point.vy = func_800BFB10(cs->script, arg0);
            D_801518A4[arg0].point.vz = func_800BFB10(cs->script, arg0);
            break;
        case 0xF5:
            D_801518A4[arg0].unkA = cs->script[D_801518A4[arg0].pos++];
            break;
        case 0xF4:
            if (D_801518A4[arg0].unkA != 0) {
                D_801518A4[arg0].unkA--;
                D_801518A4[arg0].pos--;
                cs->running = 0;
            }
            break;
        case 0xDB:
            D_801518A4[arg0].unkC = 0;
            break;
        case 0xDC:
            D_801518A4[arg0].unkC = 1;
            break;
        case 0xF0:
            *(s32*)0x1F80000C = cs->script[D_801518A4[arg0].pos++];
            *(s32*)0x1F800014 = g_BattleModels[*(s32*)0x1F80000C].boneIndices[cs->script[D_801518A4[arg0].pos++]];
            *(s32*)0x1F800000 = func_800BFB10(cs->script, arg0);
            *(s32*)0x1F800004 = func_800BFB10(cs->script, arg0);
            *(s32*)0x1F800008 = func_800BFB10(cs->script, arg0);
            func_800C0088(*(s32*)0x1F80000C, *(s32*)0x1F800014, arg0);
            cs->running = 0;
            break;
        case 0xF8:
            *(s32*)0x1F800014 = g_BattleModels[D_80161EEC].boneIndices[cs->script[D_801518A4[arg0].pos++]];
            *(s32*)0x1F800000 = func_800BFB10(cs->script, arg0);
            *(s32*)0x1F800004 = func_800BFB10(cs->script, arg0);
            *(s32*)0x1F800008 = func_800BFB10(cs->script, arg0);
            func_800C0088(D_80161EEC, *(s32*)0x1F800014, arg0);
            cs->running = 0;
            break;
        case 0xDE:
            if (cs->script[D_801518A4[arg0].pos++]) {
                D_80161EEC = 3;
            }
            break;
        case 0xDF:
            D_80161EEC = 0xF;
            break;
        case 0xF9:
            *(s32*)0x1F800014 = g_BattleModels[D_801590CC].boneIndices[cs->script[D_801518A4[arg0].pos++]];
            *(s32*)0x1F800000 = func_800BFB10(cs->script, arg0);
            *(s32*)0x1F800004 = func_800BFB10(cs->script, arg0);
            *(s32*)0x1F800008 = func_800BFB10(cs->script, arg0);
            func_800C0088(D_801590CC, *(s32*)0x1F800014, arg0);
            cs->running = 0;
            break;
        case 0xEC:
            cs->unk8 = BattleCameraRegister(func_800BFDA0);
            g_BattleCameraSlots[cs->unk8].unk6[1] = actor = cs->script[D_801518A4[arg0].pos++];
            *(s32*)0x1F80000C = actor;
            g_BattleCameraSlots[cs->unk8].unk6[2] =
                g_BattleModels[*(s32*)0x1F80000C].boneIndices[cs->script[D_801518A4[arg0].pos++]];
            g_BattleCameraSlots[cs->unk8].unkC[1] = func_800BFB10(cs->script, arg0);
            *(s32*)&g_BattleCameraSlots[cs->unk8].unkC[2] = func_800BFB10(cs->script, arg0);
            g_BattleCameraSlots[cs->unk8].unk6[0] = func_800BFB10(cs->script, arg0);
            g_BattleCameraSlots[cs->unk8].unk4 = cs->script[D_801518A4[arg0].pos++];
            g_BattleCameraSlots[cs->unk8].unkC[0] = arg0;
            break;
        case 0xEA:
            cs->unk8 = BattleCameraRegister(func_800BFDA0);
            g_BattleCameraSlots[cs->unk8].unk6[1] = D_80161EEC;
            g_BattleCameraSlots[cs->unk8].unk6[2] =
                g_BattleModels[D_80161EEC].boneIndices[cs->script[D_801518A4[arg0].pos++]];
            g_BattleCameraSlots[cs->unk8].unkC[1] = func_800BFB10(cs->script, arg0);
            *(s32*)&g_BattleCameraSlots[cs->unk8].unkC[2] = func_800BFB10(cs->script, arg0);
            g_BattleCameraSlots[cs->unk8].unk6[0] = func_800BFB10(cs->script, arg0);
            g_BattleCameraSlots[cs->unk8].unk4 = cs->script[D_801518A4[arg0].pos++];
            g_BattleCameraSlots[cs->unk8].unkC[0] = arg0;
            break;
        case 0xE8:
            cs->unk8 = BattleCameraRegister(func_800BFDA0);
            g_BattleCameraSlots[cs->unk8].unk6[1] = D_801590CC;
            g_BattleCameraSlots[cs->unk8].unk6[2] =
                g_BattleModels[D_801590CC].boneIndices[cs->script[D_801518A4[arg0].pos++]];
            g_BattleCameraSlots[cs->unk8].unkC[1] = func_800BFB10(cs->script, arg0);
            *(s32*)&g_BattleCameraSlots[cs->unk8].unkC[2] = func_800BFB10(cs->script, arg0);
            g_BattleCameraSlots[cs->unk8].unk6[0] = func_800BFB10(cs->script, arg0);
            g_BattleCameraSlots[cs->unk8].unk4 = cs->script[D_801518A4[arg0].pos++];
            g_BattleCameraSlots[cs->unk8].unkC[0] = arg0;
            break;
        case 0xD9:
            D_801518A4[arg0].point.vx = g_BattleCameraTarget.vx;
            D_801518A4[arg0].point.vy = g_BattleCameraTarget.vy;
            D_801518A4[arg0].point.vz = g_BattleCameraTarget.vz;
            break;
        case 0xDD:
            D_80163B3C = cs->script[D_801518A4[arg0].pos++];
            break;
        case 0xE1:
            D_801518A4[arg0].point.vx = g_BattleData.activeEncounter.camera[D_80163B3C].direction.x;
            D_801518A4[arg0].point.vy = g_BattleData.activeEncounter.camera[D_80163B3C].direction.y;
            D_801518A4[arg0].point.vz = g_BattleData.activeEncounter.camera[D_80163B3C].direction.z;
            break;
        case 0xE2:
            slot = (BattleCameraMoveSlot*)&g_BattleCameraSlots[BattleCameraRegister(func_800C0900)];
            slot->unk6[0] = g_BattleData.activeEncounter.camera[D_80163B3C].direction.x;
            slot->unk6[1] = g_BattleData.activeEncounter.camera[D_80163B3C].direction.y;
            slot->unk6[2] = g_BattleData.activeEncounter.camera[D_80163B3C].direction.z;
            slot->unk4 = cs->script[D_801518A4[arg0].pos++];
            slot->unkC[0] = D_801518A4[arg0].point.vx;
            slot->unkC[1] = D_801518A4[arg0].point.vy;
            slot->unkC[2] = D_801518A4[arg0].point.vz;
            slot->unk12 = arg0;
            break;
        case 0xE6:
            slot = (BattleCameraMoveSlot*)&g_BattleCameraSlots[BattleCameraRegister(func_800C0900)];
            slot->unk6[0] = func_800BFB10(cs->script, arg0);
            slot->unk6[1] = func_800BFB10(cs->script, arg0);
            slot->unk6[2] = func_800BFB10(cs->script, arg0);
            slot->unk4 = cs->script[D_801518A4[arg0].pos++];
            slot->unkC[0] = D_801518A4[arg0].point.vx;
            slot->unkC[1] = D_801518A4[arg0].point.vy;
            slot->unkC[2] = D_801518A4[arg0].point.vz;
            slot->unk12 = arg0;
            break;
        case 0xE0:
            *(s32*)0x1F800014 = cs->script[D_801518A4[arg0].pos++];
            *(s32*)0x1F80000C = cs->script[D_801518A4[arg0].pos++];
            *(s32*)0x1F800000 =
                D_80151200[D_80161EEC].camera[*(s32*)0x1F800014][3] + g_BattleModels[D_80161EEC].rootTrans.vx;
            *(s32*)0x1F800008 =
                D_80151200[D_80161EEC].camera[*(s32*)0x1F800014][5] + g_BattleModels[D_80161EEC].rootTrans.vz;
            if (*(s32*)0x1F800014 == 0) {
                *(s32*)0x1F800004 = D_80151200[D_80161EEC].camera[0][4];
            } else {
                *(s32*)0x1F800004 =
                    D_80151200[D_80161EEC].camera[*(s32*)0x1F800014][4] + g_BattleModels[D_80161EEC].rootTrans.vy;
            }
            slot = (BattleCameraMoveSlot*)&g_BattleCameraSlots[BattleCameraRegister(func_800C0900)];
            slot->unk6[0] = *(s32*)0x1F800000;
            slot->unk6[1] = *(s32*)0x1F800004;
            slot->unk6[2] = *(s32*)0x1F800008;
            slot->unk4 = *(s32*)0x1F80000C;
            slot->unkC[0] = D_801518A4[arg0].point.vx;
            slot->unkC[1] = D_801518A4[arg0].point.vy;
            slot->unkC[2] = D_801518A4[arg0].point.vz;
            slot->unk12 = arg0;
            break;
        case 0xD8:
            D_800F4B00 = 1;
            *(s32*)0x1F80001C = D_801517F0[cs->script[D_801518A4[arg0].pos++]];
            *(s32*)0x1F800014 = g_BattleModels[*(s32*)0x1F80001C].boneIndices[cs->script[D_801518A4[arg0].pos++]];
            func_800BE86C(*(s32*)0x1F80001C, arg0, cs->script);
            break;
        case 0xE5:
            *(s32*)0x1F800014 = g_BattleModels[D_80161EEC].boneIndices[cs->script[D_801518A4[arg0].pos++]];
            func_800BE86C(D_80161EEC, arg0, cs->script);
            break;
        case 0xE4:
            *(s32*)0x1F800014 = g_BattleModels[D_801590CC].boneIndices[cs->script[D_801518A4[arg0].pos++]];
            func_800BE86C(D_801590CC, arg0, cs->script);
            break;
        case 0xE3:
            *(s32*)0x1F800010 = cs->script[D_801518A4[arg0].pos++];
            *(s32*)0x1F800014 = g_BattleModels[*(s32*)0x1F800010].boneIndices[cs->script[D_801518A4[arg0].pos++]];
            func_800BE86C(*(s32*)0x1F800010, arg0, cs->script);
            break;
        case 0xFF:
            D_801518A4[arg0].pos--;
            cs->running = 0;
            break;
        default:
            cs->running = 0;
            break;
        }
    }
}

// Read the next u16 from arg0's byte stream via this category's read cursor.
static s16 func_800BFA98(u8* arg0, s32 arg1) {
    s32 category = arg1 & 0xFF;
    u16 pos = D_80151844[category].pos;
    u32 lo;
    u8 hi;

    D_80151844[category].pos = pos + 1;
    lo = arg0[pos];
    D_80151844[category].pos = pos + 2;
    hi = arg0[(u16)(pos + 1)];
    return (hi << 8) + lo;
}

static s16 func_800BFB10(u8* arg0, s32 arg1) {
    s32 category = arg1 & 0xFF;
    u16 pos = D_801518A4[category].pos;
    u32 lo;
    u8 hi;

    D_801518A4[category].pos = pos + 1;
    lo = arg0[pos];
    D_801518A4[category].pos = pos + 2;
    hi = arg0[(u16)(pos + 1)];
    return (hi << 8) + lo;
}

void func_800BFB88(void) {
    SVECTOR sp;

    if (g_BattleCameraSlots[g_BattleCameraCursor].unk4 == 1) {
        g_BattleCameraSlots[g_BattleCameraCursor].D_800F7ED8 = -1;
    }
    *(s32*)0x1F80000C = g_BattleCameraSlots[g_BattleCameraCursor].unk6[1];
    *(s32*)0x1F800014 = g_BattleCameraSlots[g_BattleCameraCursor].unk6[2];
    *(s32*)0x1F800018 = g_BattleCameraSlots[g_BattleCameraCursor].unkC[0];
    BattleGetPartPosition(*(s32*)0x1F80000C, *(s32*)0x1F800014, &sp);
    *(s32*)0x1F800000 = g_BattleCameraSlots[g_BattleCameraCursor].unkC[1];
    *(s32*)0x1F800004 = g_BattleCameraSlots[g_BattleCameraCursor].unkC[2];
    *(s32*)0x1F800008 = g_BattleCameraSlots[g_BattleCameraCursor].unk6[0];
    func_800C0DD8(*(s32*)0x1F80000C, (u8)g_BattleCameraSlots[g_BattleCameraCursor].unkC[0],
                  g_BattleCameraSlots[g_BattleCameraCursor].unk18);
    D_80151844[*(s32*)0x1F800018].point.vx = sp.vx + *(s32*)0x1F800000;
    D_80151844[*(s32*)0x1F800018].point.vy = sp.vy + *(s32*)0x1F800004;
    D_80151844[*(s32*)0x1F800018].point.vz = sp.vz + *(s32*)0x1F800008;
    g_BattleCameraSlots[g_BattleCameraCursor].unk4--;
}

void func_800BFDA0(void) {
    SVECTOR sp;

    if (g_BattleCameraSlots[g_BattleCameraCursor].unk4 == 1) {
        g_BattleCameraSlots[g_BattleCameraCursor].D_800F7ED8 = -1;
    }
    *(s32*)0x1F80000C = g_BattleCameraSlots[g_BattleCameraCursor].unk6[1];
    *(s32*)0x1F800014 = g_BattleCameraSlots[g_BattleCameraCursor].unk6[2];
    *(s32*)0x1F800018 = g_BattleCameraSlots[g_BattleCameraCursor].unkC[0];
    BattleGetPartPosition(*(s32*)0x1F80000C, *(s32*)0x1F800014, &sp);
    *(s32*)0x1F800004 = func_800C0314(*(s32*)0x1F800004, *(u8*)0x1F80000C);
    *(s32*)0x1F800000 = g_BattleCameraSlots[g_BattleCameraCursor].unkC[1];
    *(s32*)0x1F800004 = g_BattleCameraSlots[g_BattleCameraCursor].unkC[2];
    *(s32*)0x1F800008 = g_BattleCameraSlots[g_BattleCameraCursor].unk6[0];
    D_801518A4[*(s32*)0x1F800018].point.vx = sp.vx + *(s32*)0x1F800000;
    D_801518A4[*(s32*)0x1F800018].point.vy = sp.vy + *(s32*)0x1F800004;
    D_801518A4[*(s32*)0x1F800018].point.vz = sp.vz + *(s32*)0x1F800008;
    g_BattleCameraSlots[g_BattleCameraCursor].unk4--;
}

// Sample sp, then store it plus the scratchpad totals at 0x1F800000 as the
// point of the first camera track arg2.
void func_800BFF88(s16 arg0, s16 arg1, s16 arg2, u8 arg3) {
    SVECTOR sp;

    if (arg0 == 0xF) {
        BattleEntityGetCenter(g_BattleCurrentTargetMask, &sp);
    } else {
        BattleGetPartPosition(arg0, arg1, &sp);
        func_800C0DD8(arg0, (u8)arg2, arg3);
    }
    D_80151844[arg2].point.vx = sp.vx + *(s32*)0x1F800000;
    D_80151844[arg2].point.vy = sp.vy + *(s32*)0x1F800004;
    D_80151844[arg2].point.vz = sp.vz + *(s32*)0x1F800008;
}

void func_800C0088(s16 arg0, s16 arg1, s16 arg2) {
    SVECTOR sp;

    if (arg0 == 0xF) {
        BattleEntityGetCenter(g_BattleCurrentTargetMask, &sp);
    } else {
        BattleGetPartPosition(arg0, arg1, &sp);
        *(s32*)0x1F800004 = func_800C0314(*(s32*)0x1F800004, (u8)arg0);
    }
    D_801518A4[arg2].point.vx = sp.vx + *(s32*)0x1F800000;
    D_801518A4[arg2].point.vy = sp.vy + *(s32*)0x1F800004;
    D_801518A4[arg2].point.vz = sp.vz + *(s32*)0x1F800008;
}

// Sample sp, then accumulate it into the scratchpad totals at 0x1F800000.
static void func_800C018C(s16 arg0, s16 arg1, s32 arg2, s32 arg3) {
    SVECTOR sp;

    if (arg0 == 0xF) {
        BattleEntityGetCenter(g_BattleCurrentTargetMask, &sp);
    } else {
        BattleGetPartPosition(arg0, arg1, &sp);
        func_800C0DD8(arg0, arg2 & 0xFF, arg3 & 0xFF);
    }
    *(s32*)0x1F800000 += sp.vx;
    *(s32*)0x1F800004 += sp.vy;
    *(s32*)0x1F800008 += sp.vz;
}

static void func_800C0254(s16 arg0, s16 arg1) {
    SVECTOR sp;

    if (arg0 == 0xF) {
        BattleEntityGetCenter(g_BattleCurrentTargetMask, &sp);
    } else {
        BattleGetPartPosition(arg0, arg1, &sp);
        *(s32*)0x1F800004 = func_800C0314(*(s32*)0x1F800004, (u8)arg0);
    }
    *(s32*)0x1F800000 += sp.vx;
    *(s32*)0x1F800004 += sp.vy;
    *(s32*)0x1F800008 += sp.vz;
}

s32 func_800C0314(s32 arg0, s32 actor) {
    if (g_BattleModels[actor & 0xFF].animId == 1 && (s16)D_80151200[actor & 0xFF].D_80151230 > 0) {
        return arg0;
    }
    return arg0 + (s16)D_80151200[actor & 0xFF].D_80151230;
}

// magnitude of (arg0 - arg1) via GTE sqrt
static s16 func_800C03B8(s16 arg0, s16 arg1) {
    s32 delta;

    delta = arg0 - arg1;
    return SquareRoot0(delta * delta);
}

static s32 func_800C03FC(s32 arg0, s32 arg1) { return arg0 < 0 ? -arg1 : arg1; }

void func_800C0480(s16 arg0);
static void func_800C0630(s16 slotIndex);
static s32 func_800C1304(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
static void func_800C0410(void) {
    switch (g_BattleCameraSlots[g_BattleCameraCursor].D_800F7EDA) {
    case 0:
        func_800C0480(g_BattleCameraCursor);
        func_800C0630(g_BattleCameraCursor);
        return;
    case 1:
        func_800C0630(g_BattleCameraCursor);
        return;
    }
}

void func_800C0480(s16 arg0) {
    BattleCameraMoveSlot* slot = (BattleCameraMoveSlot*)&g_BattleCameraSlots[arg0];

    slot->D_800F7EDA++;
    if (D_80151844[slot->unk12].unkD == 0) {
        slot->unk1A = slot->unk4;
        slot->unk1E = 0;
    } else {
        slot->unk14[0] =
            (func_800C03FC(slot->unk6[0] - slot->unkC[0], func_800C03B8(slot->unk6[0], slot->unkC[0])) + 1) * 16 /
            slot->unk4;
        slot->unk14[1] =
            (func_800C03FC(slot->unk6[1] - slot->unkC[1], func_800C03B8(slot->unk6[1], slot->unkC[1])) + 1) * 16 /
            slot->unk4;
        slot->unk14[2] =
            (func_800C03FC(slot->unk6[2] - slot->unkC[2], func_800C03B8(slot->unk6[2], slot->unkC[2])) + 1) * 16 /
            slot->unk4;
    }
}

static void func_800C0630(s16 slotIndex) {
    BattleCameraMoveSlot* slot;
    s32 z;
    s32 y;
    s32 x;
    s32 categoryIndex;

    slot = (BattleCameraMoveSlot*)&g_BattleCameraSlots[slotIndex];
    if (slot->unk4 == 1) {
        slot->D_800F7ED8 = -1;
        D_80151844[slot->unk12].point.vx = slot->unk6[0];
        D_80151844[slot->unk12].point.vy = slot->unk6[1];
        D_80151844[slot->unk12].point.vz = slot->unk6[2];
        return;
    }
    categoryIndex = slot->unk12;
    if (D_80151844[categoryIndex].unkD == 0) {
        D_80151844[slot->unk12].point.vx = func_800C1304(slot->unkC[0], slot->unk6[0], slot->unk1A, slot->unk1E);
        D_80151844[slot->unk12].point.vy = func_800C1304(slot->unkC[1], slot->unk6[1], slot->unk1A, slot->unk1E);
        D_80151844[slot->unk12].point.vz = func_800C1304(slot->unkC[2], slot->unk6[2], slot->unk1A, slot->unk1E);
        slot->unk1E = (s16)((u16)slot->unk1E + 1);
    } else {
        x = D_80151844[categoryIndex].point.vx * 0x10;
        *(s32*)0x1F800000 = x;
        y = D_80151844[slot->unk12].point.vy * 0x10;
        *(s32*)0x1F800004 = y;
        z = D_80151844[slot->unk12].point.vz * 0x10;
        *(s32*)0x1F800008 = z;
        D_80151844[slot->unk12].point.vx = (slot->unk14[0] + x) >> 4;
        D_80151844[slot->unk12].point.vy = (slot->unk14[1] + y) >> 4;
        D_80151844[slot->unk12].point.vz = (slot->unk14[2] + z) >> 4;
    }
    slot->unk4 = (s16)((u16)slot->unk4 - 1);
}

void func_800C0970(s16 arg0);
static void func_800C0B20(s16 slotIndex);
static void func_800C0900(void) {
    switch (g_BattleCameraSlots[g_BattleCameraCursor].D_800F7EDA) {
    case 0:
        func_800C0970(g_BattleCameraCursor);
        func_800C0B20(g_BattleCameraCursor);
        return;
    case 1:
        func_800C0B20(g_BattleCameraCursor);
        return;
    }
}

void func_800C0970(s16 arg0) {
    BattleCameraMoveSlot* slot = (BattleCameraMoveSlot*)&g_BattleCameraSlots[arg0];

    slot->D_800F7EDA++;
    if (D_801518A4[slot->unk12].unkC == 0) {
        slot->unk1A = slot->unk4;
        slot->unk1E = 0;
    } else {
        slot->unk14[0] =
            (func_800C03FC(slot->unk6[0] - slot->unkC[0], func_800C03B8(slot->unk6[0], slot->unkC[0])) + 1) * 16 /
            slot->unk4;
        slot->unk14[1] =
            (func_800C03FC(slot->unk6[1] - slot->unkC[1], func_800C03B8(slot->unk6[1], slot->unkC[1])) + 1) * 16 /
            slot->unk4;
        slot->unk14[2] =
            (func_800C03FC(slot->unk6[2] - slot->unkC[2], func_800C03B8(slot->unk6[2], slot->unkC[2])) + 1) * 16 /
            slot->unk4;
    }
}

static void func_800C0B20(s16 slotIndex) {
    BattleCameraMoveSlot* slot;
    s32 z;
    s32 y;
    s32 x;
    s32 categoryIndex;

    slot = (BattleCameraMoveSlot*)&g_BattleCameraSlots[slotIndex];
    if (slot->unk4 == 1) {
        slot->D_800F7ED8 = -1;
        D_801518A4[slot->unk12].point.vx = slot->unk6[0];
        D_801518A4[slot->unk12].point.vy = slot->unk6[1];
        D_801518A4[slot->unk12].point.vz = slot->unk6[2];
        return;
    }
    categoryIndex = slot->unk12;
    if (D_801518A4[categoryIndex].unkC == 0) {
        D_801518A4[slot->unk12].point.vx = func_800C1304(slot->unkC[0], slot->unk6[0], slot->unk1A, slot->unk1E);
        D_801518A4[slot->unk12].point.vy = func_800C1304(slot->unkC[1], slot->unk6[1], slot->unk1A, slot->unk1E);
        D_801518A4[slot->unk12].point.vz = func_800C1304(slot->unkC[2], slot->unk6[2], slot->unk1A, slot->unk1E);
    } else {
        x = D_801518A4[categoryIndex].point.vx * 0x10;
        *(s32*)0x1F800000 = x;
        y = D_801518A4[slot->unk12].point.vy * 0x10;
        *(s32*)0x1F800004 = y;
        z = D_801518A4[slot->unk12].point.vz * 0x10;
        *(s32*)0x1F800008 = z;
        D_801518A4[slot->unk12].point.vx = (slot->unk14[0] + x) >> 4;
        D_801518A4[slot->unk12].point.vy = (slot->unk14[1] + y) >> 4;
        D_801518A4[slot->unk12].point.vz = (slot->unk14[2] + z) >> 4;
    }
    slot->unk1E = (s16)((u16)slot->unk1E + 1);
    slot->unk4 = (s16)((u16)slot->unk4 - 1);
}

void func_800C0DD8(s16 actor, s32 categoryArg, s32 flagsArg) {
    s32 z;
    s32 radius;
    s32 x;
    s32 angle;
    u32 scale;
    s32 category = categoryArg;
    s32 flags = flagsArg;

    scale = D_80151200[actor].values4[0];
    if (g_BattleModels[actor].scale < 0x1000) {
        scale >>= 1;
        if ((s32)scale < 0x100) {
            scale = 0x100;
        }
    }
    (*(s32*)0x1F800000) = (s32)(scale * (*(s32*)0x1F800000)) >> 8;
    scale = D_80151200[actor].values4[1];
    if (g_BattleModels[actor].scale < 0x1000) {
        scale >>= 1;
        if ((s32)scale < 0x100) {
            scale = 0x100;
        }
    }
    (*(s32*)0x1F800004) = (s32)(scale * (*(s32*)0x1F800004)) >> 8;
    scale = D_80151200[actor].values4[2];
    if (g_BattleModels[actor].scale < 0x1000) {
        scale >>= 1;
        if ((s32)scale < 0x100) {
            scale = 0x100;
        }
    }
    z = (s32)(scale * (*(s32*)0x1F800008)) >> 8;
    (*(s32*)0x1F800008) = z;
    if (D_80151844[category & 0xFF].unkC != 0) {
        x = (*(s32*)0x1F800000);
        radius = SquareRoot0((x * x) + (z * z));
        if (flags & 0xFF) {
            angle = ratan2(*(s32*)0x1F800000, *(s32*)0x1F800008) + D_80151200[actor].D_8015122C;
        } else {
            angle = ratan2(*(s32*)0x1F800000, *(s32*)0x1F800008) + g_BattleModels[actor].rootRot.vy;
        }
        (*(s32*)0x1F800000) = (s32)((s32)(rsin(angle) * radius) >> 0xC);
        (*(s32*)0x1F800008) = (s32)((s32)(rcos(angle) * radius) >> 0xC);
    }
}

void func_800C1104(void) {
    s32 dx;
    s32 dy;
    s32 dz;
    s32 tx;
    s32 ty;
    s32 tz;

    D_80151844[3].point.vx = g_BattleCameraPos.vx;
    D_80151844[3].point.vy = g_BattleCameraPos.vy;
    D_80151844[3].point.vz = g_BattleCameraPos.vz;
    D_801518A4[3].point.vx = g_BattleCameraTarget.vx;
    D_801518A4[3].point.vy = g_BattleCameraTarget.vy;
    D_801518A4[3].point.vz = g_BattleCameraTarget.vz;
    if (D_801031E0 != 0) {
        dx = (g_BattleData.activeEncounter.camera[D_80163B3C].start.x - D_80151844[3].point.vx) / 2;
        D_80151844[3].point.vx += dx;
        dy = (g_BattleData.activeEncounter.camera[D_80163B3C].start.y - D_80151844[3].point.vy) / 2;
        D_80151844[3].point.vy += dy;
        dz = (g_BattleData.activeEncounter.camera[D_80163B3C].start.z - D_80151844[3].point.vz) / 2;
        D_80151844[3].point.vz += dz;
        tx = (g_BattleData.activeEncounter.camera[D_80163B3C].direction.x - D_801518A4[3].point.vx) / 2;
        D_801518A4[3].point.vx += tx;
        ty = (g_BattleData.activeEncounter.camera[D_80163B3C].direction.y - D_801518A4[3].point.vy) / 2;
        D_801518A4[3].point.vy += ty;
        tz = (g_BattleData.activeEncounter.camera[D_80163B3C].direction.z - D_801518A4[3].point.vz) / 2;
        D_801518A4[3].point.vz += tz;
        if (dx == 0 && dy == 0 && dz == 0 && tx == 0 && ty == 0 && tz == 0) {
            D_801031E0 = 0;
        }
    }
}

// cosine-eased interpolation between arg0 and arg1
static s32 func_800C1304(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 val;
    s32 delta;

    delta = arg1 - arg0;
    val = (rcos((s16)(((arg3 << 0xB) / arg2) + 0x800)) + 0x1000) * delta;
    return arg0 + val / 0x2000;
}

extern s32 D_800EA470[];

void func_800C1394(u8 actor) {
    ModelRenderDesc* desc;
    BattleModelSub* bones;

    bones = g_BattleModels[actor].boneTransforms;
    g_BattleModels[actor].boneTransforms[49].trans.vy = D_80151200[actor].height;
    g_BattleModels[actor].boneTransforms[49].rot.vy += 0x80;
    RotMatrixYXZ(&bones[49].rot, &bones[49].m);
    BattleUpdateMatrixWithSelfAndParentAndSetToGte(&bones[49]);
    desc = (ModelRenderDesc*)0x1F800020;
    desc->model = D_800EA470;
    desc->flags = MODEL_DEPTH_CUE | MODEL_NO_DEPTH_CUE;
    desc->clut = 0;
    desc->color = 0;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    D_80163C74 = func_800D29D4(desc, g_cDb->unk70, 12, D_80163C74);
}

void BattleAddStatusIconToRender(u8 actor, s16 arg1);
void BattleAddStatusDigitsToRender(u8 actor, u8 value);
s16 BattleGetStatusFlashState(s16 arg0);
extern u8 D_80158CFC;

void func_800C14C0(u8 actor) {
    s32 flags;
    s32 status;

    if (actor == 3) {
        return;
    }
    if (!(g_BattleModels[actor].specialFlags & 4)) {
        flags = g_BattleData.actors[actor].D_801636C4;
        if (flags & 0x200000) {
            BattleAddStatusDigitsToRender(actor, g_BattleData.actors[actor].D_801636BA);
        } else if (flags & 0x2000) {
            BattleAddStatusDigitsToRender(actor, g_BattleData.actors[actor].D_801636BB);
        } else {
            status = D_80151200[actor].D_80151200;
            if (status & 4) {
                BattleAddStatusIconToRender(actor, 0xE0);
            } else if (status & 0x80) {
                BattleAddStatusIconToRender(actor, 0xEF);
            }
        }
    }
    if (!(g_BattleModels[actor].specialFlags & 1)) {
        if (BattleGetStatusFlashState(1) == 2 && D_800F38A0 == actor) {
            func_800C1394(actor);
        }
        if (BattleGetStatusFlashState(0x13) == 2 && D_80158CFC + 4 == actor) {
            func_800C1394(actor);
        }
    }
}

static s32 func_800C169C(u8 arg0) {
    g_BattleModels[arg0].specialFlags |= 8;
    if (D_80151200[arg0].D_80151200 & 0x2000) {
        return 10;
    }
    if (D_80151200[arg0].D_80151200 & 0x4000) {
        return 5;
    }
    if (D_80151200[arg0].D_80151200 & 0x0008) {
        return 1;
    }
    if (D_80151200[arg0].D_80151200 & 0x800000) {
        return 3;
    }
    if (D_80151200[arg0].D_80151200 & 0x01000000) {
        return 6;
    }
    if (D_80151200[arg0].D_80151200 & 0x04000000) {
        return 8;
    }
    if (D_80151200[arg0].D_80151200 & 0x8000) {
        return 9;
    }
    if (D_80151200[arg0].D_80151200 & 0x400000) {
        return 7;
    }
    g_BattleModels[arg0].specialFlags &= ~8;
    return 0;
}

static void func_800C17A0(s32 arg0, s32 arg1) {
    switch (D_800EA19C[arg1][0]) {
    case 0:
        g_BattleModels[arg0].blendAlpha = 0;
        break;
    case 1:
        g_BattleModels[arg0].blendAlpha = 0x800;
        break;
    case 2:
        g_BattleModels[arg0].blendAlpha = 0xC00;
        break;
    }
    g_BattleModels[arg0].colorR = D_800EA19C[arg1][1];
    g_BattleModels[arg0].colorG = D_800EA19C[arg1][2];
    g_BattleModels[arg0].colorB = D_800EA19C[arg1][3];
    g_BattleModels[arg0].unk24 = 0;
}

static void func_800C1908(u8 arg0) {
    s32 temp_a1;
    s16 var_a0;
    u8 temp_s0;

    temp_s0 = arg0;
    if (g_BattleModels[temp_s0].animControlFlags & 0x20) {
        if (temp_s0 < 4) {
            D_800F9F28[temp_s0] = g_BattleData.actors[temp_s0].D_801636C0;
        }
        func_800C5170(temp_s0);
        func_800C5468(temp_s0);
        func_800C17A0(temp_s0, func_800C169C(temp_s0));
        g_BattleModels[temp_s0].animControlFlags &= 0xDF;
    }
    temp_a1 = arg0;
    if (D_80151200[temp_a1].D_80151235 == 0) {
        if (D_80151200[temp_a1].D_80151200 & 0x4000) {
            D_80151200[temp_a1].D_80151233 = 3;
            return;
        }
        D_80151200[temp_a1].D_80151233 = 0;
        if (D_80151200[temp_a1].D_80151200 & 0x100) {
            D_80151200[temp_a1].D_80151233 = 1;
        }
        if (D_80151200[temp_a1].D_80151200 & 0x200) {
            D_80151200[temp_a1].D_80151233 = 2;
        }
        if (D_80151200[temp_a1].D_80151200 & 0x400) {
            D_80151200[temp_a1].D_80151233 = 3;
        }
        if (D_80151200[temp_a1].D_80151200 & 0x02000000) {
            D_80151200[temp_a1].D_80151233 = 3;
        }
        if (D_80151200[temp_a1].D_80151200 & 0x40) {
            if (g_BattleModels[temp_a1].animId == D_80163784[temp_a1]) {
                g_BattleModels[temp_a1].rootRot.vy += 0x100;
            }
        }
        var_a0 = arg0;
        if (D_80151200[var_a0].D_80151200 & 0x400000 && g_BattleModels[var_a0].animId == D_80163784[var_a0]) {
            if (g_BattleModels[var_a0].defaultRotX == 0) {
                g_BattleModels[var_a0].rootRot.vy = 0x800;
            } else {
                g_BattleModels[var_a0].rootRot.vy = 0;
            }
        }
        var_a0 = arg0;
        if (g_BattleModels[var_a0].specialFlags & 8) {
            if (g_BattleModels[var_a0].unk24 < 0x10) {
                g_BattleModels[var_a0].blendAlpha += 0x80;
            } else {
                g_BattleModels[var_a0].blendAlpha -= 0x80;
            }
            g_BattleModels[arg0].unk24--;
            g_BattleModels[arg0].unk24 &= 0x1F;
        }
    }
}

// Not matched: 172 instructions against 171 with the body in the near folder. The two
// setUV4 branches differ (the target copies u to a byte temporary); the rest is equal.
extern MATRIX D_800E7D30;
extern SVECTOR D_800EA1C8[4];

void* BattleCreateStatusIconPacket(OT_TYPE** ot, SVECTOR* pos, s16 u, s16 v) {
    MATRIX* matrix;
    s32* widthFlag;
    s32* heightFlag;
    POLY_FT4* poly;
    s16 top;
    s32 depth;
    s32 height;
    s32 width;
    s32 adjustedWidth;
    s32 otIndex;
    widthFlag = (s32*)0x1F800010;
    heightFlag = (s32*)0x1F800014;
    poly = D_80163C74;
    SetPolyFT4(poly);
    poly->tpage = 0x3F;
    poly->clut = GetClut(0x100, 0x1E1);
    poly->r0 = 0x80;
    poly->g0 = 0x80;
    poly->b0 = 0x80;
    RotTrans(pos, (VECTOR*)D_800E7D30.t, (s32*)0x1F800008);
    matrix = &D_800E7D30;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    *heightFlag = 0;
    *widthFlag = 0;
    depth = RotAverage4(&D_800EA1C8[0], &D_800EA1C8[1], &D_800EA1C8[2], &D_800EA1C8[3], (s32*)&poly->x0,
                        (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3, (s32*)0x1F800000, (s32*)0x1F800008);
    width = poly->x1 - poly->x0;
    *(s32*)0x1F800000 = width;
    if (width < 0x10) {
        poly->x0 = (s16)((u16)poly->x1 - 0xF);
        poly->x2 = (s16)(poly->x3 - 0xF);
        *widthFlag = 1;
    }
    height = poly->y2 - poly->y0;
    *(s32*)0x1F800000 = height;
    if (height < 0x10) {
        top = (u16)poly->y2 - 0x10;
        poly->y1 = top;
        poly->y0 = top;
        *heightFlag = 1;
    }
    adjustedWidth = *widthFlag;
    if ((adjustedWidth == 1) && (*heightFlag == adjustedWidth)) {
        setUV4(poly, u, v, u + 0xF, v, u, v + 0x10, u + 0xF, v + 0x10);
    } else {
        setUV4(poly, u, v, u + 0xF, v, u, v + 0xF, u + 0xF, v + 0xF);
    }
    depth >>= 2;
    if (depth >= 2) {
        if (depth > 0x1000) {
            otIndex = 0x1000;
        } else {
            otIndex = depth;
        }
    } else {
        otIndex = 2;
    }
    addPrim(OT_ENTRY_LINK(ot, otIndex), poly);
    return poly + 1;
}

extern SVECTOR* D_800F4B04;
extern u8 D_800EA1E8[4];
extern u16 D_800EA1EC;
void* BattleCreateStatusIconPacket(OT_TYPE** ot, SVECTOR* pos, s16 u, s16 v);

void BattleAddStatusIconToRender(u8 actor, s16 arg1) {
#ifdef PLATFORM_PSYZ
    // No code sets D_800F4B04: the PS1 writes the vector to address 0, in
    // kernel RAM (docs/native/native-forms.md, "Reads at address 0").
    static SVECTOR s_IconAtZero;
    if (!D_800F4B04) {
        D_800F4B04 = &s_IconAtZero;
    }
#endif
    D_800F4B04->vx = g_BattleModels[actor].boneTransforms[0].trans.vx;
    D_800F4B04->vy = D_80151200[actor].unk2A;
    D_800F4B04->vz = g_BattleModels[actor].boneTransforms[0].trans.vz;
    D_80163C74 = BattleCreateStatusIconPacket(g_cDb->unk70, D_800F4B04, D_800EA1E8[(D_800EA1EC >> 3) & 3], arg1);
    D_800EA1EC++;
}

static void BattleGet4DigitsFromValue(s16 arg0, s16* arg1) {
    s32 i;

    for (i = 0; i < 4; i++) {
        arg1[3 - i] = arg0 % 10;
        arg0 /= 0xA;
    }
}

extern SVECTOR* D_800F4B08;
extern s16 D_800F4B0C[4];
void* BattleCreateStatusDigitsPackets(u_long** ot, SVECTOR* pos, u8 tens, u8 ones);

void BattleAddStatusDigitsToRender(u8 actor, u8 value) {
#ifdef PLATFORM_PSYZ
    // No code sets D_800F4B08 either: the PS1 writes to address 0, as in
    // BattleAddStatusIconToRender.
    static SVECTOR s_DigitsAtZero;
    if (!D_800F4B08) {
        D_800F4B08 = &s_DigitsAtZero;
    }
#endif
    D_800F4B08->vx = g_BattleModels[actor].boneTransforms[0].trans.vx;
    D_800F4B08->vy = D_80151200[actor].unk2A;
    D_800F4B08->vz = g_BattleModels[actor].boneTransforms[0].trans.vz;
    if (value != 0xFF) {
        BattleGet4DigitsFromValue(value, D_800F4B0C);
        D_80163C74 = BattleCreateStatusDigitsPackets(g_cDb->unk70, D_800F4B08, D_800F4B0C[2], D_800F4B0C[3]);
    }
}

extern SVECTOR D_800EA1F0[2][4];

// Two digit sprites (tens, ones) at the screen position of pos, linked into
// ot by depth. Each sprite keeps at least 8 pixels of width and height.
void* BattleCreateStatusDigitsPackets(u_long** ot, SVECTOR* pos, u8 tens, u8 ones) {
    POLY_FT4* poly[2];
    s32 i;
    s32 depth;
    s32 width;
    s32 height;
    s32 flag;
    s32 otIndex;
    s32 u;

    poly[0] = D_80163C74;
    poly[1] = poly[0] + 40;
    for (i = 0; i < 2; i++) {
        SetPolyFT4(poly[i]);
        poly[i]->tpage = 0x3F;
        poly[i]->clut = GetClut(0x100, 0x1E7);
        poly[i]->r0 = 0x80;
        poly[i]->g0 = 0x80;
        poly[i]->b0 = 0x80;
    }
    RotTrans(pos, (VECTOR*)D_800E7D30.t, (s32*)0x1F800008);
    SetRotMatrix(&D_800E7D30);
    SetTransMatrix(&D_800E7D30);
    *(s32*)0x1F800014 = 0;
    *(s32*)0x1F800010 = 0;
    for (i = 0; i < 2; i++) {
        depth =
            RotAverage4(&D_800EA1F0[i][0], &D_800EA1F0[i][1], &D_800EA1F0[i][2], &D_800EA1F0[i][3], (s32*)&poly[i]->x0,
                        (s32*)&poly[i]->x1, (s32*)&poly[i]->x2, (s32*)&poly[i]->x3, (s32*)0x1F800000, (s32*)0x1F800008);
        width = poly[i]->x1 - poly[i]->x0;
        *(s32*)0x1F800000 = width;
        if (width < 8) {
            if (i == 0) {
                poly[0]->x0 = poly[0]->x1 - 7;
                poly[0]->x2 = poly[0]->x3 - 7;
            } else {
                poly[i]->x1 = poly[i]->x0 + 7;
                poly[i]->x3 = poly[i]->x2 + 7;
            }
            *(s32*)0x1F800010 = 1;
        }
        height = poly[i]->y2 - poly[i]->y0;
        *(s32*)0x1F800000 = height;
        if (height < 8) {
            *(s32*)0x1F800014 = 1;
            poly[i]->y0 = poly[i]->y1 = poly[i]->y2 - 8;
        }
    }
    flag = *(s32*)0x1F800010;
    if (flag == 1 && *(s32*)0x1F800014 == flag) {
        u = (tens + 0x11) * 8;
        setUV4(poly[0], u, 0, u + 7, 0, u, 8, u + 7, 8);
        u = (ones + 0x11) * 8;
        setUV4(poly[1], u, 0, u + 7, 0, u, 8, u + 7, 8);
    } else {
        u = (tens + 0x11) * 8;
        setUV4(poly[0], u, 0, u + 7, 0, u, 7, u + 7, 7);
        u = (ones + 0x11) * 8;
        setUV4(poly[1], u, 0, u + 7, 0, u, 7, u + 7, 7);
    }
    depth >>= 2;
    if (depth >= 2) {
        if (depth > 0x1000) {
            otIndex = 0x1000;
        } else {
            otIndex = depth;
        }
    } else {
        otIndex = 2;
    }
    addPrim(OT_ENTRY_LINK(ot, otIndex), poly[1]);
    addPrim(OT_ENTRY_LINK(ot, otIndex), poly[0]);
    poly[1]++;
    return poly[1];
}

// One sprite at (x, y) after a draw mode, linked into ot. Bit 0 of arg7
// picks the second CLUT. Returns the next free packet.
void* func_800C2704(u_long** ot, s16 x, s16 y, s16 u, s16 v, s16 w, s16 h, s32 arg7) {
    DR_MODE* drMode;
    SPRT* sprt;

    drMode = D_80163C74;
    sprt = (SPRT*)(drMode + 20);
    SetDrawMode(drMode, 1, 0, 0x1F, NULL);
    SetSprt(sprt);
    if (!(arg7 & 1)) {
        sprt->clut = GetClut(0x100, 0x1E7);
    } else {
        sprt->clut = GetClut(0x100, 0x1E4);
    }
    sprt->r0 = 0x80;
    sprt->g0 = 0x80;
    sprt->b0 = 0x80;
    sprt->u0 = u;
    sprt->v0 = v;
    sprt->w = w;
    sprt->h = h;
    sprt->x0 = x;
    sprt->y0 = y;
    addPrim(ot, sprt);
    addPrim(ot, drMode);
    sprt++;
    return sprt;
}

void* func_800C2704(u_long** ot, s16 x, s16 y, s16 u, s16 v, s16 w, s16 h, s32 arg7);

void func_800C2864(u8 actor) {
    if (D_80163C7C == 4 && D_800FAFDC == 0 && D_801620A4 == 0) {
        D_80163C74 = func_800C2704(
            &g_cDb->unk4080[1], g_modelScreenPos[actor].x + 3, g_modelScreenPos[actor].y - 14, 0, 0xD0, 0x30, 0x10, 0);
    }
}

extern u8 D_800EA230[];
void func_800C2C1C(s16 x, s16 y, s16 value, s16 offset, s16 flags);

void func_800C2928(void) {
    BattleDetachedSlot* slots = g_BattleDetachedSlots;
    s32 slotOffset = g_BattleDetachedCursor * sizeof(BattleDetachedSlot);
    s16 stateId = *(s16*)((u8*)&g_BattleDetachedSlots[0].damagePopup.state + slotOffset);
    BattleDamagePopupSlot* slot = (BattleDamagePopupSlot*)((u8*)slots + slotOffset);
    BattleModelSub* bone;
    Unk80151200* state;
    s32 depth;
    s16* screen;
    s32 y;
    s32 actor, boneActor, boneIndex;
    s32 stateActor;
    u16 frame;
    switch (stateId) {
    case 0:
        slot->state = 1;
        actor = slot->actor.value;
        slot->framesLeft = 11;
        slot->frame = 0;
        boneActor = slot->actor.value;
        boneIndex = g_BattleModels[boneActor].boneIndices[0];
        *(s32*)0x1F800000 = boneIndex;
        BattleGetPartPosition(actor, boneIndex, &D_80151200[actor].bone.trans);
        stateActor = slot->actor.value;
        state = &D_80151200[stateActor];
        state->bone.rot.vz = 0;
        state->bone.rot.vy = 0;
        D_80151200[stateActor].bone.rot.vx = 0;
        D_80151200[slot->actor.value].bone.parentMatrix = &D_800F8158[0].m;
        break;
    case 1:
        if (slot->framesLeft == 0) {
            slot->unk0 = -1;
            return;
        }
        bone = &D_80151200[slot->actor.value].bone;
        RotMatrixYXZ(&bone->rot, &bone->m);
        BattleUpdateMatrixWithSelfAndParentAndSetToGte(&D_80151200[slot->actor.value].bone);
        depth = RotTransPers(&D_800E7D08, (long*)0x1F800004, (long*)0x1F800008, (long*)0x1F80000C);
        screen = (s16*)0x1F800004;
        slot->screenX = screen[0];
        y = *(s32*)screen >> 16;
        slot->baseY = y;
        *(s32*)0x1F800010 = depth;
        slot->screenY = y - D_800EA230[slot->frame];
        if (slot->screenX < 24) {
            slot->screenX = 24;
        }
        if (slot->screenX > 296) {
            slot->screenX = 296;
        }
        if (slot->screenY < 16) {
            slot->screenY = 16;
        }
        if (slot->screenY > 150) {
            slot->screenY = 150;
        }
        func_800C2C1C(slot->screenX, slot->screenY, slot->unkE, D_800EA230[slot->frame++], slot->unk14);
        g_BattleDetachedSlots[g_BattleDetachedCursor].damagePopup.framesLeft--;
        break;
    }
}

s32 func_800C2F20(s16 value, s16* digits);
extern s16 D_800F4B14[];
void func_800C2C1C(s16 x, s16 y, s16 value, s16 offset, s16 flags) {
    BattleDamagePopupSlot* slot = &g_BattleDetachedSlots[g_BattleDetachedCursor].damagePopup;
    s32 digitX;
    s32 i;

    *(s32*)0x1F800008 = func_800C2F20(value, D_800F4B14) & 0xFF;
    switch (value) {
    case -1:
        D_80163C74 = func_800C2704(&g_cDb->unk4080[1], slot->screenX - 12, slot->screenY, 0x80, 0x88, 24, 11, flags);
        return;
    case -2:
        D_80163C74 = func_800C2704(&g_cDb->unk4080[1], slot->screenX - 16, slot->screenY, 0x20, 0xE0, 32, 10, flags);
        return;
    case -3:
        D_80163C74 = func_800C2704(&g_cDb->unk4080[1], slot->screenX - 24, slot->screenY, 0x20, 0xEA, 32, 10, flags);
        D_80163C74 = func_800C2704(&g_cDb->unk4080[1], slot->screenX + 8, slot->screenY, 0x20, 0xF4, 18, 10, flags);
        break;
    }
    digitX = *(s32*)0x1F800008 * 4;
    if (flags & 4) {
        D_80163C74 =
            func_800C2704(&g_cDb->unk4080[1], slot->screenX + digitX + 1, slot->screenY + 6, 0x80, 0x93, 15, 5, flags);
    }
    for (i = 0; i < *(s32*)0x1F800008; i++) {
        s32 glyphX = digitX - 8;
        digitX -= 9;
        D_80163C74 = func_800C2704(
            &g_cDb->unk4080[1], slot->screenX + glyphX, slot->screenY, D_800F4B14[3 - i], 0x88, 8, 11, flags);
    }
}

// write the four digits of value as texture offsets (0x98 is the digit 0),
// blank the leading zeros and return the number of digits left
s32 func_800C2F20(s16 value, s16* digits) {
    s32 i;
    s32 pos;
    s32 rest;

    for (i = 0; i < 4; i++) {
        pos = 3 - i;
        rest = value;
        value = rest / 10;
        digits[pos] = (rest % 10) * 8 + 0x98;
    }
    for (i = 0; i < 3; i++) {
        if (digits[i] != 0x98) {
            return (u8)(4 - i);
        }
        digits[i] = 0;
    }
    return 1;
}

void func_800C2FD4(s32 actor, s32 arg1, u8 arg2) {
    if (arg2) {
        g_AkaoCmd.opcode = AKAO_PLAY_SLOT0;
        g_AkaoCmd.params[0] = ((g_modelScreenPos[actor & 0xFF].prevX / 5) * 2) & 0x7E;
        g_AkaoCmd.params[1] = (s16)arg1;
        AkaoExec();
    }
}

void func_800C3068(u8 slot) {
    s32 actor;
    s32 i;

    actor = g_BattleEffectSlots[slot].raw.D_80162980;
    if (g_BattleEffectSlots[slot].raw.D_8016297C == 0) {
        g_BattleEffectSlots[slot].raw.D_80162978 = -1;
        g_BattleModels[actor].specialFlags &= 0x7F;
        D_80151200[actor].D_8015120C &= ~0x20;
        g_BattleModels[actor].ready = 1;
        D_80151200[actor].D_80151233 = 0;
        func_800B5AAC(actor & 0xFF);
        return;
    }
    g_BattleModels[actor].blendAlpha += 0x80;
    g_BattleModels[actor].colorR += 0xF0;
    for (i = 0; i < g_BattleModels[actor].numBones; i++) {
        g_BattleModels[actor].boneTransforms[i].rot.vy += 0x40;
    }
    g_BattleEffectSlots[slot].raw.D_8016297C--;
}

void func_800C328C(void) {
    s32 actor;

    switch (g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A) {
    case 0:
        g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297C = 0xE;
        actor = g_BattleEffectSlots[g_BattleEffectCursor].raw.D_80162980;
        g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A++;
        func_800C2FD4(actor & 0xFF, 0x16, g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297E);
        D_80151200[actor].D_80151233 = 3;
        g_BattleModels[actor].colorR = 0xF8;
        g_BattleModels[actor].colorG = 0;
        g_BattleModels[actor].colorB = 0;
        g_BattleModels[actor].blendAlpha = 0x800;
        func_800B5FE8(actor);
    case 1:
        func_800C3068(g_BattleEffectCursor);
        break;
    }
}

void func_800C33F0(u8 slot) {
    s32 actor;

    actor = g_BattleEffectSlots[slot].raw.D_80162980;
    if (g_BattleEffectSlots[slot].raw.D_8016297C == 0) {
        g_BattleEffectSlots[slot].raw.D_80162978 = -1;
        g_BattleModels[actor].specialFlags &= 0x7F;
        D_80151200[actor].D_8015120C &= ~0x20;
        g_BattleModels[actor].ready = 1;
        func_800B5AAC(actor & 0xFF);
        return;
    }
    g_BattleModels[actor].blendAlpha += 0x80;
    g_BattleModels[actor].colorR += 0xF0;
    g_BattleEffectSlots[slot].raw.D_8016297C--;
}

void func_800C3578(void) {
    s32 actor;

    switch (g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A) {
    case 0:
        g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297C = 0xE;
        actor = g_BattleEffectSlots[g_BattleEffectCursor].raw.D_80162980;
        g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A++;
        func_800C2FD4(actor & 0xFF, 0x16, g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297E);
        g_BattleModels[actor].colorR = 0xF8;
        g_BattleModels[actor].colorG = 0;
        g_BattleModels[actor].colorB = 0;
        g_BattleModels[actor].blendAlpha = 0x800;
        func_800B5FE8(actor);
    case 1:
        func_800C33F0(g_BattleEffectCursor);
        break;
    }
}

extern u16 D_800EA23A[15];

void func_800C36B4(u8 slot) {
    s32 actor;
    s32 i;
    s32 dy;

    actor = g_BattleMovementSlots[slot].D_801620B4;
    if (g_BattleMovementSlots[slot].D_801620B0 == 0) {
        g_BattleMovementSlots[slot].D_801620AC = -1;
        g_BattleModels[actor].specialFlags &= 0x7F;
        D_80151200[actor].D_8015120C &= ~0x20;
        g_BattleModels[actor].ready = 1;
        func_800B5AAC(actor & 0xFF);
        return;
    }
    g_BattleModels[actor].blendAlpha += 0x80;
    if (g_BattleModels[actor].colorR) {
        g_BattleModels[actor].colorR += 0xF0;
    }
    for (i = 0; i < g_BattleModels[actor].numBones; i++) {
        dy = D_800EA23A[g_BattleMovementSlots[slot].D_801620B0];
        g_BattleModels[actor].boneTransforms[i].rot.vx += 0x100;
        g_BattleModels[actor].boneTransforms[i].rot.vy += 0x100;
        g_BattleModels[actor].boneTransforms[i].rot.vz += 0x100;
        g_BattleModels[actor].boneTransforms[i].trans.vy += dy;
    }
    g_BattleMovementSlots[slot].D_801620B0--;
}

void func_800C3950(void) {
    s32 actor;

    switch (g_BattleMovementSlots[g_BattleMovementCursor].D_801620AE) {
    case 0:
        g_BattleMovementSlots[g_BattleMovementCursor].D_801620B0 = 0xE;
        actor = g_BattleMovementSlots[g_BattleMovementCursor].D_801620B4;
        g_BattleMovementSlots[g_BattleMovementCursor].D_801620AE++;
        func_800C2FD4(actor & 0xFF, 0x16, g_BattleMovementSlots[g_BattleMovementCursor].D_801620B2);
        g_BattleModels[actor].blendAlpha = 0x800;
        g_BattleModels[actor].colorR = g_BattleMovementSlots[g_BattleMovementCursor].D_801620B6;
        g_BattleModels[actor].colorG = 0;
        g_BattleModels[actor].colorB = 0;
        func_800B5FE8(actor);
    case 1:
        func_800C36B4(g_BattleMovementCursor);
        break;
    }
}

void func_800C3AA0(u8 slot) {
    s32 actor;

    actor = g_BattleEffectSlots[slot].raw.D_80162980;
    if (g_BattleEffectSlots[slot].raw.D_8016297C == 0) {
        g_BattleEffectSlots[slot].raw.D_80162978 = -1;
        g_BattleModels[actor].specialFlags &= 0x7F;
        D_80151200[actor].D_8015120C &= ~0x20;
        g_BattleModels[actor].ready = 1;
        func_800B5AAC(actor & 0xFF);
        return;
    }
    g_BattleModels[actor].blendAlpha += 0x80;
    g_BattleModels[actor].colorR += 0xF0;
    D_80151200[actor].D_80151238 += 0x100;
    D_80151200[actor].D_8015123A -= 0x100;
    D_80151200[actor].D_8015123C += 0x100;
    g_BattleEffectSlots[slot].raw.D_8016297C--;
}

void func_800C3CA8(void) {
    s32 actor;

    switch (g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A) {
    case 0:
        g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297C = 0xE;
        actor = g_BattleEffectSlots[g_BattleEffectCursor].raw.D_80162980;
        g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A++;
        func_800C2FD4(actor & 0xFF, 0x16, g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297E);
        g_BattleModels[actor].colorR = 0xF8;
        g_BattleModels[actor].colorG = 0;
        g_BattleModels[actor].colorB = 0;
        g_BattleModels[actor].blendAlpha = 0x800;
        func_800B5FE8(actor);
    case 1:
        func_800C3AA0(g_BattleEffectCursor);
        break;
    }
}

u_long* func_800C4FC8(u8 r, u8 g, u8 b);

void func_800C3DE4(void) {
    s32 cursor;
    s32 actor;
    s16 frames;

    frames = g_BattleDetachedSlots[g_BattleDetachedCursor].raw.D_801621F4;
    actor = g_BattleDetachedSlots[g_BattleDetachedCursor].raw.unk8;
    cursor = g_BattleDetachedCursor;
    if (frames == 0) {
        g_BattleDetachedSlots[g_BattleDetachedCursor].raw.D_801621F0 = -1;
        return;
    }
    if (frames == 0x3A || frames == 0x40) {
        D_80163C74 = func_800C4FC8(0xFA, 0xFA, 0xFA);
    }
    if (g_BattleDetachedSlots[cursor].raw.D_801621F4 & 1) {
        g_BattleModels[actor].rootTrans.vz = g_BattleDetachedSlots[cursor].raw.unkA + 0x40;
    } else {
        g_BattleModels[actor].rootTrans.vz = g_BattleDetachedSlots[cursor].raw.unkA - 0x40;
    }
    g_BattleDetachedSlots[cursor].raw.D_801621F4--;
}

void func_800C3F44(u8 slot) {
    s32 actor;

    actor = g_BattleEffectSlots[slot].raw.D_80162980;
    if (g_BattleEffectSlots[slot].raw.D_8016297C == 1) {
        g_BattleEffectSlots[slot].raw.D_80162978 = -1;
        g_BattleModels[actor].specialFlags &= 0x7F;
        D_80151200[actor].D_8015120C &= ~0x20;
        g_BattleModels[actor].ready = 1;
        g_BattleModels[actor].colorR = 0;
        g_BattleModels[actor].blendAlpha = 0x1000;
        func_800B5AAC(actor & 0xFF);
        return;
    }
    g_BattleModels[actor].blendAlpha += 0x20;
    g_BattleModels[actor].colorR += 0xFC;
    g_BattleEffectSlots[slot].raw.D_8016297C--;
}

void func_800C40F4(void) {
    s32 actor;
    s32 frames;
    s32 v;

    switch (g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A) {
    case 0:
        frames = 0x40;
        actor = g_BattleEffectSlots[g_BattleEffectCursor].raw.D_80162980;
        g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297C = frames;
        g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A++;
        func_800C2FD4(actor & 0xFF, 0x1C0, g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297E);
        v = BattleDetachedRegister(func_800C3DE4);
        g_BattleDetachedSlots[v].raw.unk8 = actor;
        g_BattleDetachedSlots[v].raw.D_801621F4 = frames;
        g_BattleDetachedSlots[v].raw.unkA = g_BattleModels[actor].rootTrans.vz;
        g_BattleModels[actor].colorR = 0xFF;
        g_BattleModels[actor].colorG = 0;
        g_BattleModels[actor].colorB = 0;
        g_BattleModels[actor].blendAlpha = 0x800;
        func_800B5FE8(actor);
    case 1:
        func_800C3F44(g_BattleEffectCursor);
        break;
    }
}

void func_800C428C(u8 slot) {
    s32 actor;

    actor = g_BattleEffectSlots[slot].raw.D_80162980;
    if (g_BattleEffectSlots[slot].raw.D_8016297C == 0) {
        g_BattleEffectSlots[slot].raw.D_80162978 = -1;
        g_BattleModels[actor].specialFlags &= 0x7F;
        D_80151200[actor].D_8015120C &= ~0x20;
        g_BattleModels[actor].ready = 1;
        return;
    }
    g_BattleModels[actor].blendAlpha += 0x80;
    g_BattleModels[actor].colorR += 0xF8;
    g_BattleModels[actor].colorG += 0xF8;
    g_BattleModels[actor].colorB += 0xF8;
    D_80151200[actor].D_80151238 = 0;
    D_80151200[actor].D_8015123A = 0x1000;
    D_80151200[actor].D_8015123C = 0x1000;
    g_BattleModels[actor].rootRot.vy += 0x100;
    g_BattleEffectSlots[slot].raw.D_8016297C--;
}

void func_800C44B4(void) {
    s32 actor;

    switch (g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A) {
    case 0:
        g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297C = 0x10;
        actor = g_BattleEffectSlots[g_BattleEffectCursor].raw.D_80162980;
        g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A++;
        func_800C2FD4(actor & 0xFF, 0x16, g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297E);
        g_BattleModels[actor].colorR = 0x80;
        g_BattleModels[actor].colorG = 0x80;
        g_BattleModels[actor].colorB = 0x80;
        g_BattleModels[actor].blendAlpha = 0;
        func_800B5FE8(actor);
    case 1:
        func_800C428C(g_BattleEffectCursor);
        break;
    }
}

void func_800C45EC(u8 slot) {
    s32 actor;

    actor = g_BattleEffectSlots[slot].raw.D_80162980;
    if (g_BattleEffectSlots[slot].raw.D_8016297C == 0) {
        g_BattleEffectSlots[slot].raw.D_80162978 = -1;
        g_BattleModels[actor].specialFlags &= 0x7F;
        D_80151200[actor].D_8015120C &= ~0x20;
        g_BattleModels[actor].ready = 1;
        return;
    }
    g_BattleModels[actor].blendAlpha += 0x80;
    g_BattleModels[actor].colorR += 0xF8;
    g_BattleModels[actor].colorG += 0xF8;
    g_BattleModels[actor].colorB += 0xF8;
    D_80151200[actor].D_80151238 = 0x1000;
    D_80151200[actor].D_8015123A = 0x1000;
    D_80151200[actor].D_8015123C = 0;
    g_BattleModels[actor].rootTrans.vy -= 0x80;
    g_BattleEffectSlots[slot].raw.D_8016297C--;
}

void func_800C4814(void) {
    s32 actor;

    switch (g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A) {
    case 0:
        g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297C = 0x10;
        actor = g_BattleEffectSlots[g_BattleEffectCursor].raw.D_80162980;
        g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A++;
        func_800C2FD4(actor & 0xFF, 0x16, g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297E);
        g_BattleModels[actor].colorR = 0x80;
        g_BattleModels[actor].colorG = 0x80;
        g_BattleModels[actor].colorB = 0x80;
        g_BattleModels[actor].blendAlpha = 0;
        func_800B5FE8(actor);
    case 1:
        func_800C45EC(g_BattleEffectCursor);
        break;
    }
}

void func_800C494C(void) {
    switch (g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.state) {
    case 0:
        g_BattleScreenFadeR = 0;
        g_BattleScreenFadeG = 0;
        g_BattleScreenFadeB = 0;
        g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.state = 1;
        g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.framesLeft = 15;
        g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.colorStep = 16;
        D_80162974 = 1;
        D_80163C74 = func_800C5004(g_BattleScreenFadeR, g_BattleScreenFadeG, g_BattleScreenFadeB);
        g_BattleScreenFadeG = g_BattleScreenFadeB = g_BattleScreenFadeR +=
            g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.colorStep;
        g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.framesLeft--;
        break;
    case 1:
        if (g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.framesLeft == 0) {
            g_BattleScreenFadeR = 0xFF;
            g_BattleScreenFadeG = 0xFF;
            g_BattleScreenFadeB = 0xFF;
            g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.state = 2;
            D_80163C74 = func_800C5004(g_BattleScreenFadeR, g_BattleScreenFadeG, g_BattleScreenFadeB);
            SetDispMask(0);
        } else {
            D_80163C74 = func_800C5004(g_BattleScreenFadeR, g_BattleScreenFadeG, g_BattleScreenFadeB);
            g_BattleScreenFadeG = g_BattleScreenFadeB = g_BattleScreenFadeR +=
                g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.colorStep;
            g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.framesLeft--;
        }
        break;
    case 2:
        D_80163C74 = func_800C5004(g_BattleScreenFadeR, g_BattleScreenFadeG, g_BattleScreenFadeB);
        SetDispMask(0);
        break;
    }
}

static void func_800C4B60(s16 arg0) {
    if (g_BattleDetachedSlots[arg0].bands.framesLeft == 0) {
        g_BattleDetachedSlots[arg0].raw.D_801621F0 = -1;
        return;
    }
    D_80163C74 = func_800C4DC8(0, g_BattleDetachedSlots[arg0].bands.upperY, 320, 47, &D_800EA25C);
    D_80163C74 = func_800C4DC8(0, g_BattleDetachedSlots[arg0].bands.upperY + 47, 320, 32, &D_800EA258);
    D_80163C74 = func_800C4DC8(0, g_BattleDetachedSlots[arg0].bands.lowerY, 320, 32, &D_800EA260);
    D_80163C74 = func_800C4DC8(0, g_BattleDetachedSlots[arg0].bands.lowerY + 32, 320, 47, &D_800EA25C);
    g_BattleDetachedSlots[arg0].bands.lowerY += 4;
    g_BattleDetachedSlots[arg0].bands.upperY -= 4;
    g_BattleDetachedSlots[arg0].bands.framesLeft--;
}

static void func_800C4D10(void) {
    int arg0;

    arg0 = g_BattleDetachedCursor;
    switch (g_BattleDetachedSlots[arg0].bands.state) {
    case 0:
        g_BattleDetachedSlots[arg0].bands.framesLeft = 21;
        g_BattleDetachedSlots[arg0].bands.lowerY = 87;
        g_BattleDetachedSlots[arg0].bands.upperY = 8;
        g_BattleDetachedSlots[arg0].bands.state++;
    case 1:
        func_800C4B60(arg0);
        break;
    }
}

// A gradient band: two draw modes and one shaded quad, linked into the
// overlay ordering table. colors[0] shades the top edge, colors[1] the bottom.
DR_MODE* func_800C4DC8(s16 x, s16 y, s16 w, s16 h, s32* colors) {
    DR_MODE* drMode;
    DR_MODE* drMode2;
    POLY_G4* poly;
    u8* color;

    color = (u8*)colors;
    drMode = D_80163C74;
    SetDrawMode(drMode, 1, 0, 0x40, NULL);
    drMode2 = drMode + 12;
    SetDrawMode(drMode2, 1, 0, 0x20, NULL);
    poly = (POLY_G4*)(drMode + 72);
    SetPolyG4(poly);
    SetSemiTrans(poly, 1);
    poly->r0 = color[0];
    poly->g0 = color[0];
    poly->b0 = color[0];
    poly->r1 = color[0];
    poly->g1 = color[0];
    poly->b1 = color[0];
    poly->r2 = color[1];
    poly->g2 = color[1];
    poly->b2 = color[1];
    poly->r3 = color[1];
    poly->g3 = color[1];
    poly->b3 = color[1];
    poly->x0 = x;
    poly->y0 = y;
    poly->x1 = x + w;
    poly->y1 = y;
    poly->x2 = x;
    poly->y2 = y + h;
    poly->x3 = x + w;
    poly->y3 = y + h;
    addPrim(g_cDb->unk40EC, drMode2);
    addPrim(g_cDb->unk40EC, poly);
    addPrim(g_cDb->unk40EC, drMode);
    poly++;
    return (DR_MODE*)poly;
}

u_long* func_800C4FC8(u8 r, u8 g, u8 b) { return func_800C5040(r, g, b, 1, (u_long*)&g_cDb->unk4080[1]); }

static u_long* func_800C5004(u8 r, u8 g, u8 b) { return func_800C5040(r, g, b, 2, (u_long*)&g_cDb->unk40EC); }

static u_long* func_800C5040(u8 r, u8 g, u8 b, s32 tpage, u_long* ot) {
    DR_MODE* drMode;
    POLY_F4* poly;

    drMode = D_80163C74;
    SetDrawMode(drMode, 1, 0, (tpage & 3) << 5, NULL);
    poly = (POLY_F4*)(drMode + 24);
    SetPolyF4(poly);
    SetSemiTrans(poly, 1);
    poly->r0 = r;
    poly->g0 = g;
    poly->b0 = b;
    poly->x0 = 0;
    poly->y0 = 8;
    poly->x1 = 320;
    poly->y1 = 8;
    poly->x2 = 0;
    poly->y2 = 166;
    poly->x3 = 320;
    poly->y3 = 166;
    addPrim(ot, poly);
    addPrim(ot, drMode);
    return (u_long*)(poly + 1);
}

// Sets or clears flag 0x40 of an actor from flag 0x800, reloads its model
// settings and runs its animation script once. On the enemy path the original
// passes `model` and `unused` to func_800B8FCC unset (saved registers s3 and
// s4); func_800B8FCC reads neither.
void func_800C5170(u8 arg0) {
    u8 actor;
    s32 model;
    s32 unused;
    s16 anim;
    u8* data;

    if (D_80151200[arg0].D_80151200 & 0x800) {
        if (D_80151200[arg0].D_8015120C & 0x40) {
            return;
        }
        D_80151200[arg0].D_8015120C |= 0x40;
        D_80151200[arg0].D_80151232 = 6;
        g_BattleModels[arg0].animId = 5;
    } else {
        if (!(D_80151200[arg0].D_8015120C & 0x40)) {
            return;
        }
        D_80151200[arg0].D_8015120C &= ~0x40;
        if (arg0 < 4) {
            D_80151200[arg0].D_80151232 = arg0;
            BattleRestorePlayerAnimScriptsPtr(arg0);
        } else {
            D_80151200[arg0].D_80151232 = 0;
            g_BattleModels[arg0].ready = 1;
        }
    }
    actor = arg0;
    g_BattleModels[actor].animControlFlags |= 1;
    if (actor < 4) {
        BattlePlayerInitModelWithSettings(actor);
        if (actor == D_801590CC) {
            anim = g_BattleModels[actor].animId;
            if (anim == 0x1D || anim == 0x1E || anim == 0x1F || anim == 0x20 || anim == 0x21) {
                g_BattleModels[arg0].ready = 0;
                g_BattleModels[arg0].animId = 0x10;
            }
        }
        model = D_80151200[arg0].D_80151232;
        data = D_800F8384[model];
        BattleExecuteUnitAnimScript(arg0, ((BattleModelFileHeader*)data)->settingsAddress + 0x68, data + 0xC, data);
    } else {
        BattleEnemyInitModelWithSettings(actor);
        func_800B8FCC(actor, model, unused);
    }
}

static void func_800C5468(u8 arg0) {
    s32 var_v0_2;
    s32 var_v0;
    u16 temp_a1;

    var_v0 = arg0;
    if (D_80151200[var_v0].D_80151200 & 0x1000) {
        temp_a1 = D_80151200[var_v0].D_8015120C;
        if (!(temp_a1 & 0x80)) {
            D_80151200[var_v0].D_8015120C |= 0x80;
            var_v0_2 = BattleDetachedRegister(func_800C55B8);
            g_BattleDetachedSlots[var_v0_2].modelScale.actor = arg0;
            g_BattleDetachedSlots[var_v0_2].modelScale.framesLeft = 0x10;
            g_BattleDetachedSlots[var_v0_2].modelScale.scaleStep = -0x80;
        }
    } else {
        temp_a1 = D_80151200[var_v0].D_8015120C;
        if (temp_a1 & 0x80) {
            D_80151200[var_v0].D_8015120C = temp_a1 & (~0x80);
            var_v0_2 = BattleDetachedRegister(func_800C55B8);
            var_v0_2 = var_v0_2;
            g_BattleDetachedSlots[var_v0_2].modelScale.actor = arg0;
            g_BattleDetachedSlots[var_v0_2].modelScale.framesLeft = 0x10;
            g_BattleDetachedSlots[var_v0_2].modelScale.scaleStep = 0x80;
        }
    }
}

void func_800C55B8(void) {
    if (g_BattleDetachedSlots[g_BattleDetachedCursor].modelScale.framesLeft == 0) {
        g_BattleDetachedSlots[g_BattleDetachedCursor].raw.D_801621F0 = -1;
        return;
    }
    g_BattleModels[g_BattleDetachedSlots[g_BattleDetachedCursor].modelScale.actor].scale +=
        g_BattleDetachedSlots[g_BattleDetachedCursor].modelScale.scaleStep;
    g_BattleDetachedSlots[g_BattleDetachedCursor].modelScale.framesLeft--;
}

static void func_800C5694(void) {
    if (g_BattleEffectSlots[g_BattleEffectCursor].modelScale.framesLeft == 0) {
        g_BattleEffectSlots[g_BattleEffectCursor].raw.D_80162978 = -1;
        g_BattleModels[g_BattleEffectSlots[g_BattleEffectCursor].modelScale.actor].ready = 1;
        return;
    }
    g_BattleModels[g_BattleEffectSlots[g_BattleEffectCursor].modelScale.actor].scale +=
        g_BattleEffectSlots[g_BattleEffectCursor].modelScale.scaleStep;
    g_BattleEffectSlots[g_BattleEffectCursor].modelScale.framesLeft--;
}

typedef struct {
    /* 0x0 */ u8 state;
    /* 0x1 */ u8 u;
} Unk8015E1E8Anim; // size:0x2

typedef struct {
    /* 0x0000 */ BattleModelSub bones[0x100];
    /* 0x3400 */ u8 unk3400[0x400];
    /* 0x3800 */ Unk8015E1E8Anim anim[0x100];
} Unk8015E1E8; // size:0x3A00

extern Unk8015E1E8 D_8015E1E8;

#ifdef PLATFORM_PSYZ
u16 BattleGetRndU16(void);
#endif

void func_800C57B0(void) {
    BattleModelSub* bone;
    Unk8015E1E8Anim* anim;
    s32 i;

    bone = D_8015E1E8.bones;
    anim = D_8015E1E8.anim;
    for (i = 0; i < 0x100; i++) {
        bone->trans.vx = (BattleGetRndU16() & 0x3FFF) - 0x2000;
        bone->trans.vy = -0x2710 - BattleGetRndU16() / 2;
        bone->trans.vz = (BattleGetRndU16() & 0x3FFF) - 0x2000;
        bone->rot.vx = 0;
        bone->rot.vy = 0;
        bone->rot.vz = 0;
        bone->parentMatrix = &g_BattleWorldView.m;
        bone++;
        anim->state = 0;
        anim->u = 0;
        anim++;
    }
}

void* func_800C59B8(u_long* ot, s16 u);
void* func_800C5ADC(u_long** ot);

void func_800C5864(void) {
    BattleModelSub* bone;
    u8* state;
    s32 i;
    u8* u;

    bone = D_8015E1E8.bones;
    state = &D_8015E1E8.anim[0].state;
    i = 0;
    u = &D_8015E1E8.anim[0].u;
    do {
        switch (*state) {
        case 0:
            if (bone->trans.vy > 0) {
                *state = 1;
            } else {
                bone->trans.vy += 0x190;
            }
            break;
        case 8:
            *state = 0;
            bone->trans.vy = -0x2710 - BattleGetRndU16() / 2;
            break;
        default:
            bone->trans.vy = 0;
            break;
        }
        RotMatrixYXZ(&bone->rot, &bone->m);
        BattleUpdateMatrixWithSelfAndParentAndSetToGte(bone);
        if (*state == 0) {
            D_80163C74 = func_800C5ADC(g_cDb->unk70);
        } else {
            (*state)++;
            *u += 0x20;
            D_80163C74 = func_800C59B8((u_long*)g_cDb->unk4078, *u);
        }
        bone++;
        u += 2;
        i++;
        state += 2;
    } while (i < 0x100);
}

extern SVECTOR D_800EA264[4];

void* func_800C59B8(u_long* ot, s16 u) {
    POLY_FT4* poly;

    poly = D_80163C74;
    SetPolyFT4(poly);
    poly->tpage = 0x28A;
    poly->clut = GetClut(0x140, 0x1FE);
    poly->r0 = 0x80;
    poly->g0 = 0x80;
    poly->b0 = 0x80;
    RotTransPers4(&D_800EA264[0], &D_800EA264[1], &D_800EA264[2], &D_800EA264[3], (long*)&poly->x0, (long*)&poly->x1,
                  (long*)&poly->x2, (long*)&poly->x3, (long*)0x1F800000, (long*)0x1F800008);
    setUVWH(poly, u, 0xA0, 0x20, 0x20);
    addPrim(ot, poly);
    return poly + 1;
}

extern SVECTOR D_800EA284[2];

void* func_800C5ADC(u_long** ot) {
    LINE_G2* line;
    s32 sz;
    s32 otz;
    long p;
    long flag;

    line = D_80163C74;
    SetLineG2(line);
    RotTransPers(&D_800EA284[0], (long*)&line->x0, &p, &flag);
    sz = RotTransPers(&D_800EA284[1], (long*)&line->x1, &p, &flag);
    line->r1 = 0x80;
    line->g1 = 0x80;
    line->b1 = 0x80;
    line->r0 = 1;
    line->g0 = 1;
    line->b0 = 1;
    if ((sz >> 2) >= 2) {
        otz = sz >> 2;
        if (otz > 0x1000) {
            otz = 0x1000;
        }
    } else {
        otz = 2;
    }
    addPrim(OT_ENTRY_LINK(ot, otz), line);
    return line + 1;
}

// reset each slot's first field to -1 (empty)
static void func_800C5BEC(void) {
    s32 fill;
    s32 i;

    fill = -1;
    for (i = 0x17A; i >= 0; i -= 6) {
        *(s16*)((u8*)D_800F9DA8 + i) = fill;
    }
}

// take the first empty slot
void func_800C5C18(s32 arg0, u8 arg1, s32 arg2, s32 arg3) {
    s32 i;

    for (i = 0; i < 0x40; i++) {
        if (D_800F9DA8[i].unk0 == -1) {
            D_800F9DA8[i].unk0 = arg0;
            D_800F9DA8[i].unk4 = arg1 - 1;
            D_800F9DA8[i].unk2 = arg3;
            if (!(arg2 & 0xFF)) {
                D_800F9DA8[i].unk5 = func_800C60F4();
            } else {
                D_800F9DA8[i].unk5 = arg2;
            }
            break;
        }
    }
}

void func_800C5CC0(void) {
    s32 i;
    s32 j;

    D_800F9DA4 |= 2;
    if (D_800F9DA8[0].unk0 != -1) {
        if (D_800F9DA8[0].unk4 == 0) {
            if (D_800F9DA8[0].unk2 != 0) {
                func_800BBA40(0x2D7);
                D_800F9DA8[0].unk2 = 0;
            }
            if (D_800F9DA8[0].unk5 == 0) {
                D_800F9DA8[0].unk0 = -1;
                for (i = 0; i < 0x40; i++) {
                    if (D_800F9DA8[0].unk0 == -1) {
                        for (j = 0; j < 0x3F; j++) {
                            D_800F9DA8[j].unk0 = D_800F9DA8[j + 1].unk0;
                            D_800F9DA8[j].unk4 = D_800F9DA8[j + 1].unk4;
                            D_800F9DA8[j].unk5 = D_800F9DA8[j + 1].unk5;
                            D_800F9DA8[j].unk2 = D_800F9DA8[j + 1].unk2;
                        }
                        D_800F9DA8[0x3F].unk0 = -1;
                    }
                }
            } else {
                BattleBannerSetEncounterString(D_800F9DA8[0].unk0);
                D_800F9DA8[0].unk5--;
            }
            return;
        }
        D_800F9DA8[0].unk4--;
    }
    BattleBannerSetEncounterString(-1);
    D_800F9DA4 &= ~2;
}

void BattleSelectPlayerModelFiles(void) {
    s32 i;
    s32 pass;
    s32 tmp;

    for (i = 0; i < 3; i++) {
        if (g_BattleData.actors[i].charId == -1) {
            D_800FA9C4[i].file = 0xC8;
        } else {
            switch (g_BattleData.actors[i].charId) {
            case 1:
                switch (SysGetPartyPlayerStructureAddressByPartyId(i)->weapon.weaponModel & 0xF0) {
                case 0x10:
                    D_800FA9C4[i].file = 0xB;
                    break;
                case 0x20:
                    D_800FA9C4[i].file = 0xC;
                    break;
                case 0x30:
                    D_800FA9C4[i].file = 0xD;
                    break;
                default:
                    D_800FA9C4[i].file = 1;
                    break;
                }
                break;
            case 7:
                switch (SysGetPartyPlayerStructureAddressByPartyId(i)->weapon.weaponModel & 0xF0) {
                case 0x10:
                    D_800FA9C4[i].file = 0xE;
                    break;
                case 0x20:
                    D_800FA9C4[i].file = 0xF;
                    break;
                default:
                    D_800FA9C4[i].file = 7;
                    break;
                }
                break;
            default:
                if (g_BattleData.activeEncounter.setup.stageID == 0x4E && g_BattleData.actors[i].charId == 0) {
                    D_800FA9C4[i].file = 0x10;
                } else {
                    D_800FA9C4[i].file = g_BattleData.actors[i].charId;
                }
                break;
            }
        }
        D_800FA9C4[i].actor = i;
    }
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < 2; i++) {
            if (D_800FA9C4[i].file > D_800FA9C4[i + 1].file) {
                tmp = D_800FA9C4[i].file;
                D_800FA9C4[i].file = D_800FA9C4[i + 1].file;
                D_800FA9C4[i + 1].file = tmp;
                tmp = D_800FA9C4[i].actor;
                D_800FA9C4[i].actor = D_800FA9C4[i + 1].actor;
                D_800FA9C4[i + 1].actor = tmp;
            }
        }
    }
}

s32 func_800C60F4(void) { return Savemap.battle_msg_speed / 4 + 4; }

void func_800C610C(void) {
    while (D_801518DC) {
        BattleCdromReadChain();
    }
}

static void BattleStoreUnitClut(u_long* pTim, s32 palIndex) {
    TIM_IMAGE tim;
    u32* dst;
    s32 i;

    palIndex &= 0xFF;
    dst = D_800F8CF4[palIndex];
    OpenTIM(pTim);
    ReadTIM(&tim);
    for (i = 0; i < 0x18; i++) {
        *dst++ = *tim.caddr++;
    }
}

void func_800C61C0(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (g_BattleData.actors[i].charId == CHAR_CAITSITH) {
            D_800F4B1C.x = 16;
            D_800F4B1C.y = 480;
            D_800F4B1C.w = 16;
            D_800F4B1C.h = 3;
            BattleEnqueueLoadImage(&D_800F4B1C, (u_long*)D_800F8CF4[i]);
        }
    }
}

// load an image into VRAM
static void func_800C627C(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        func_800C62F4(i & 0xFF);
    }
    g_BattleModelClutRect.x = 0;
    g_BattleModelClutRect.y = 480;
    g_BattleModelClutRect.w = 16;
    g_BattleModelClutRect.h = 30;
    BattleEnqueueLoadImage(&g_BattleModelClutRect, D_80158D0C);
}

// The scratchpad while one palette is blended: a colour in, the colour out,
// the mask bit of a CLUT entry and the blend amount.
typedef struct {
    /* 0x0 */ CVECTOR in;
    /* 0x4 */ CVECTOR out;
    /* 0x8 */ s16 mask;
    /* 0xC */ s32 depth;
} BattleClutBlend;

// Blends the three 16-colour palettes of a model toward its far colour by
// blendAlpha and writes them to the CLUT image. Colour 0 of each stays.
void func_800C62F4(u8 arg0) {
    BattleClutBlend* blend = (BattleClutBlend*)0x1F800020;
    u16* src;
    u16* dst;
    u16 color;
    s16 i;
    s16 j;
    s32 rowOffset;

    SetFarColor(g_BattleModels[arg0].colorR, g_BattleModels[arg0].colorG, g_BattleModels[arg0].colorB);
    blend->depth = g_BattleModels[arg0].blendAlpha;
    for (i = 0; i < 3; i++) {
        rowOffset = i * 32;
        for (j = 1; j < 16; j++) {
            src = (u16*)D_800F8CF4[arg0];
            dst = (u16*)&D_80158D0C[arg0 * 0x18];
            color = ((u16*)(rowOffset + (u_long)src))[j];
            blend->mask = 0x8000;
            blend->in.b = (color & 0x7C00) >> 7;
            blend->in.g = (color & 0x3E0) >> 2;
            blend->in.r = (color & 0x1F) << 3;
            gte_ldrgb(&blend->in);
            gte_lddp(blend->depth);
            gte_dpcs();
            gte_strgb(&blend->out);
            blend->out.b >>= 3;
            blend->out.g >>= 3;
            blend->out.r >>= 3;
            ((u16*)(rowOffset + (u_long)dst))[j] =
                blend->mask + (blend->out.b << 10) + (blend->out.g << 5) + blend->out.r;
        }
    }
}

void func_800C64AC(void) { BattleEffectRegister(func_800C679C); }

void BattleFadeOutUntargetedEnemies(void) {
    s32 i;
    s32 j;

    for (i = START_ENEMY; i < LEN(g_BattleModels); i++) {
        g_BattleSavedSpecialFlags[i] = g_BattleModels[i].specialFlags;
        g_BattleModels[i].animControlFlags |= ANIM_CTRL_FADE_OUT;
    }
    for (i = START_ENEMY; i < LEN(g_BattleModels); i++) {
        if (g_BattleSavedSpecialFlags[i] & BATTLE_MODEL_HIDDEN) {
            g_BattleModels[i].animControlFlags &= ~ANIM_CTRL_FADE_OUT;
        }
        if ((g_BattleCurrentTargetMask >> i) & 1) {
            for (j = START_ENEMY; j < LEN(g_BattleModels); j++) {
                if (D_80163C80[i].vx == D_80163C80[j].vx && D_80163C80[i].vz == D_80163C80[j].vz) {
                    g_BattleModels[j].animControlFlags &= ~ANIM_CTRL_FADE_OUT;
                }
            }
        }
    }
}

void BattleFadeInUntargetedEnemies(void) {
    s32 i;
    s32 j;

    for (i = START_ENEMY; i < LEN(g_BattleModels); i++) {
        if (!((g_BattleCurrentTargetMask >> i) & 1) && !(g_BattleSavedSpecialFlags[i] & BATTLE_MODEL_HIDDEN)) {
            g_BattleModels[i].animControlFlags |= ANIM_CTRL_FADE_IN;
            g_BattleModels[i].specialFlags &= ~BATTLE_MODEL_HIDDEN;
        }
    }
    for (i = START_ENEMY; i < LEN(g_BattleModels); i++) {
        if ((g_BattleCurrentTargetMask >> i) & 1) {
            for (j = START_ENEMY; j < LEN(g_BattleModels); j++) {
                if (i != j && D_80163C80[i].vx == D_80163C80[j].vx && D_80163C80[i].vz == D_80163C80[j].vz) {
                    g_BattleModels[j].animControlFlags &= ~ANIM_CTRL_FADE_IN;
                    g_BattleModels[j].specialFlags &= ~BATTLE_MODEL_HIDDEN;
                }
            }
        }
    }
}

void func_800C679C(void) {
    s32 i;

    g_BattleEffectModelNotSummon = 0;
    switch (g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A) {
    case 0:
        g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A++;
        g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297C = 14;
        g_BattleModelFadeFrames = 14;
        func_800BBA40(0x29);
        for (i = 0; i < NUM_PARTY; i++) {
            g_BattleModels[i].animControlFlags |= ANIM_CTRL_FADE_OUT;
        }
        if (D_800FA6D0 == 4) {
            BattleFadeOutUntargetedEnemies();
        }
        break;
    case 1:
        if (g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297C == 0) {
            D_800FAFDC = 1;
            g_BattleModels[0].specialFlags |= BATTLE_MODEL_INACTIVE;
            g_BattleModels[1].specialFlags |= BATTLE_MODEL_INACTIVE;
            g_BattleModels[2].specialFlags |= BATTLE_MODEL_INACTIVE;
            g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297C = 45;
            g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A++;
            switch (g_BattleModels[D_801590CC].attackEffectId) {
            case SUMMON_VAHAMUT:
                D_800F57D0 = func_801B0040_5(g_BattleCurrentTargetMask, D_801590CC);
                break;
            case SUMMON_ODIN2:
                D_800F57D0 = func_801B0040_3(g_BattleCurrentTargetMask, D_801590CC);
                break;
            case SUMMON_ODIN1:
                D_800F57D0 = func_801B0040_13(g_BattleCurrentTargetMask, D_801590CC);
                break;
            case SUMMON_HADES:
                D_800F57D0 = func_801B0040_10(g_BattleCurrentTargetMask, D_801590CC);
                break;
            case SUMMON_CHOCO0:
                D_800F57D0 = MAGIC_Choco0(g_BattleCurrentTargetMask, D_801590CC);
                break;
            case SUMMON_TITAN:
                D_800F57D0 = func_801B0040_2(g_BattleCurrentTargetMask, D_801590CC);
                break;
            case SUMMON_RIVA:
                D_800F57D0 = func_801B0040_4(g_BattleCurrentTargetMask, D_801590CC);
                break;
            case SUMMON_SIVA:
                D_800F57D0 = func_801B0054(g_BattleCurrentTargetMask, D_801590CC);
                break;
            case SUMMON_IFLEET:
                D_800F57D0 = func_801B0040(g_BattleCurrentTargetMask, D_801590CC);
                break;
            case SUMMON_LAMU:
                D_800F57D0 = func_801B0038(g_BattleCurrentTargetMask, D_801590CC);
                break;
            case SUMMON_PHOENIX:
                D_800F57D0 = func_801B0040_8(g_BattleCurrentTargetMask, D_801590CC);
                break;
            case SUMMON_KUJATA:
                D_800F57D0 = func_801B0040_6(g_BattleCurrentTargetMask, D_801590CC);
                break;
            case SUMMON_TUPON:
                D_800F57D0 = func_801B0040_11(g_BattleCurrentTargetMask, D_801590CC);
                break;
            case SUMMON_ALEX:
                D_800F57D0 = func_801B0040_7(g_BattleCurrentTargetMask, D_801590CC);
                break;
            case SUMMON_VAHAMUT2:
                D_800F57D0 = func_801B0040_9(g_BattleCurrentTargetMask, D_801590CC);
                break;
            case SUMMON_VAHAMUT0:
                D_800F57D0 = func_801B0060(g_BattleCurrentTargetMask, D_801590CC);
                break;
            case SUMMON_DEBUCHO:
                D_800F57D0 = func_801B0040_12(g_BattleCurrentTargetMask, D_801590CC);
                break;
            case SUMMON_KNIGHTS:
                func_801B0050(g_BattleCurrentTargetMask, D_801590CC);
                g_BattleEffectSlots[g_BattleEffectCursor].raw.D_80162978 = -1;
                return;
            }
            BattleLoadEffectModel();
            g_BattleModels[EFFECT_MODEL_SLOT].specialFlags |= BATTLE_MODEL_NO_SHADOW;
            g_BattleEffectSlots[g_BattleEffectCursor].raw.D_80162978 = -1;
        } else {
            g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297C--;
        }
    }
}

void BattleStartEffectWithModel(s32 targetMask, s32 callbackArg) {
    g_BattleEffectModelNotSummon = 1;
    switch (g_BattleModels[D_801590CC].currentActionId) {
    case CMD_LIMIT:
        switch (g_BattleModels[D_801590CC].attackEffectId) {
        case 61: // DEATH.BIN
            D_800F57D0 = func_801B0054_9(g_BattleCurrentTargetMask, D_801590CC);
            break;
        case 58: // TSOL.BIN
            D_800F57D0 = func_801B0054_2(g_BattleCurrentTargetMask, D_801590CC);
            break;
        case 57: // MDANCE.BIN
            D_800F57D0 = func_801B0054_3(g_BattleCurrentTargetMask, D_801590CC);
            break;
        }
        break;
    case CMD_ENEMY_SKILL:
        switch (g_BattleModels[D_801590CC].attackEffectId) {
        case 20: // SENNKOKU.BIN
            D_800F57D0 = func_801B0054_4(g_BattleCurrentTargetMask, D_801590CC);
            break;
        case 21: // SENNKOKU.BIN
            D_800F57D0 = func_801B0084(g_BattleCurrentTargetMask, D_801590CC);
            break;
        case 18: // CONF.BIN
            D_800F57D0 = func_801B04C0(g_BattleCurrentTargetMask, D_801590CC);
            break;
        case 5: // RAISE.BIN
            D_800F57D0 = func_801B00B4(g_BattleCurrentTargetMask, D_801590CC);
            break;
        }
        break;
    case CMD_ENEMY_ATTACK:
        switch (g_BattleModels[D_801590CC].attackEffectId) {
        case 50: // JOKER1.BIN
            D_800F57D0 = func_801B0054_5(g_BattleCurrentTargetMask, D_801590CC);
            break;
        case 144: // RAISE.BIN
            D_800F57D0 = func_801B00E8(g_BattleCurrentTargetMask, D_801590CC);
            break;
        }
        break;
    case CMD_MAGIC:
        switch (g_BattleModels[D_801590CC].attackEffectId) {
        case 7: // RAISE.BIN
            D_800F57D0 = func_801B0054_6(g_BattleCurrentTargetMask, D_801590CC);
            break;
        case 8: // RAISE.BIN
            D_800F57D0 = func_801B0084_2(g_BattleCurrentTargetMask, D_801590CC);
            break;
        case 24: // DEATH.BIN
            D_800F57D0 = func_801B0054_7(g_BattleCurrentTargetMask, D_801590CC);
            break;
        case 12: // CONF.BIN
            D_800F57D0 = func_801B0498(g_BattleCurrentTargetMask, D_801590CC);
            break;
        }
        break;
    case CMD_ITEM:
        switch (g_BattleModels[D_801590CC].attackEffectId) {
        case 24: // DEATH.BIN
            D_800F57D0 = func_801B0054_8(g_BattleCurrentTargetMask, D_801590CC);
            break;
        case 29: // CONF.BIN
            D_800F57D0 = func_801B0498(g_BattleCurrentTargetMask, D_801590CC);
            break;
        }
        break;
    }
    g_BattleModels[EFFECT_MODEL_SLOT].ready = 0;
    BattleLoadEffectModel();
    g_BattleModels[EFFECT_MODEL_SLOT].specialFlags |= BATTLE_MODEL_NO_SHADOW;
}

void BattleFadeInAfterSummon(void) {
    s32 i;
    s16 timer;

    if (g_BattleDetachedSlots[g_BattleDetachedCursor].fade.state == 0) {
        if (g_BattleEffectCount == 0) {
            for (i = 0; i < NUM_PARTY; i++) {
                g_BattleModels[i].animControlFlags |= ANIM_CTRL_FADE_IN;
                if (Savemap.partyID[i] != 0xFF) {
                    g_BattleModels[i].specialFlags &= ~BATTLE_MODEL_INACTIVE;
                }
            }
            if (D_800FA6D0 == 4) {
                BattleFadeInUntargetedEnemies();
            }
            g_BattleModelFadeFrames = 14;
            g_BattleDetachedSlots[g_BattleDetachedCursor].fade.state = 1;
            g_BattleDetachedSlots[g_BattleDetachedCursor].fade.framesLeft = 14;
        }
    } else {
        timer = g_BattleDetachedSlots[g_BattleDetachedCursor].fade.framesLeft;
        if (timer == 0) {
            g_BattleDetachedSlots[g_BattleDetachedCursor].raw.D_801621F0 = -1;
            D_800FAFDC = 0;
            g_BattleModels[EFFECT_MODEL_SLOT].ready = 1;
        } else {
            g_BattleDetachedSlots[g_BattleDetachedCursor].fade.framesLeft = timer - 1;
        }
    }
}

void BattleFadeOutEffectModel(void) {
    if (g_BattleDetachedSlots[g_BattleDetachedCursor].fade.state == 0) {
        g_BattleModelFadeFrames = 14;
        g_BattleModels[EFFECT_MODEL_SLOT].animControlFlags |= ANIM_CTRL_FADE_OUT;
        g_BattleDetachedSlots[g_BattleDetachedCursor].fade.state = 1;
        g_BattleDetachedSlots[g_BattleDetachedCursor].fade.framesLeft = 14;
    } else if (g_BattleDetachedSlots[g_BattleDetachedCursor].fade.framesLeft == 0) {
        g_BattleModels[EFFECT_MODEL_SLOT].specialFlags |= BATTLE_MODEL_INACTIVE;
        g_BattleModels[EFFECT_MODEL_SLOT].specialFlags &= ~BATTLE_MODEL_NO_SHADOW;
        g_BattleDetachedSlots[g_BattleDetachedCursor].raw.D_801621F0 = -1;
        g_BattleModels[EFFECT_MODEL_SLOT].ready = 1;
        return;
    } else {
        g_BattleDetachedSlots[g_BattleDetachedCursor].fade.framesLeft--;
    }
    BattleModelStartFades(EFFECT_MODEL_SLOT);
    func_800C74A4();
    if (!(D_80153BDD & BATTLE_MODEL_INACTIVE)) {
        func_800BA598(EFFECT_MODEL_SLOT);
    }
}

void BattleEffectModelTick(void) {
    if (g_BattleEffectModelState == EFFECT_MODEL_ENDING) {
        g_BattleEffectSlots[g_BattleEffectCursor].raw.D_80162978 = -1;
        if (g_BattleEffectModelNotSummon == 0) {
            BattleDetachedRegister(BattleFadeInAfterSummon);
        } else {
            BattleDetachedRegister(BattleFadeOutEffectModel);
        }
    }
    if (g_BattleEffectModelState == EFFECT_MODEL_STARTING) {
        g_BattleEffectModelState = EFFECT_MODEL_RUNNING;
        D_801031E0 = 1;
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vx = g_BattleEffectModelStartPos.vx;
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vy = g_BattleEffectModelStartPos.vy;
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vz = g_BattleEffectModelStartPos.vz;
        g_BattleModels[EFFECT_MODEL_SLOT].rootRot.vy = g_BattleEffectModelStartRotY;
    }
    BattleModelStartFades(EFFECT_MODEL_SLOT);
    func_800C74A4();
    if (g_BattleEffectModelNotSummon && g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A == 0) {
        g_BattleEffectSlots[g_BattleEffectCursor].raw.D_8016297A = 1;
    } else if (!(D_80153BDD & BATTLE_MODEL_INACTIVE)) {
        func_800BA598(EFFECT_MODEL_SLOT);
    }
}

static void func_800C74A4(void) {
    if (!(g_BattleModels[EFFECT_MODEL_SLOT].specialFlags & BATTLE_MODEL_INACTIVE)) {
        BattleExecuteUnitAnimScript(
            EFFECT_MODEL_SLOT, D_800F57D0->header.offsets[1], &D_800F57D0->header.offsets[2], D_800F57D0);
    }
}

void BattleLoadEffectModel(void) {
    EffectModelHeader* header;
    s32* offsets;
    u8* bones;
    s32 i;

    header = &D_800F57D0->header;
    if (D_801517BC == 0) {
        header->offsets[1] += (s32)D_800F57D0;
        offsets = (s32*)header->offsets[1];
        for (i = 0; i < 8; i++) {
            *offsets++ += header->offsets[1];
        }
        BattleUnitInitBonesAndMatrixes(
            EFFECT_MODEL_SLOT, D_800F57D0->bytes + header->offsets[EFFECT_MODEL_SKELETON], 0);
        g_BattleModels[EFFECT_MODEL_SLOT].modelSetting1 = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].modelSetting2 = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].deathType = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].scale = 0x1000;
        D_80151360.unk2F = 0;
        D_80151360.unk2C = 0;
        D_80151360.unk0 = 0x1C0;
        D_80151360.unk2 = 0x200;
        D_80151360.unk4 = 0x1C0;
        D_80151360.unk6 = 0;
        for (i = 0; i < LEN(D_80151360.unkA); i++) {
            D_80151360.unkA[i] = D_800EA4F4[i];
            D_80151360.unk16[i] = D_800EA4F4[i + 6];
        }
        D_80153BCE = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].blendAlpha = 0;
        D_80151360.unk2A = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vz = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vy = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vx = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].rootRot.vz = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].rootRot.vx = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].rootRot.vy = 0;
        bones = g_BattleModels[EFFECT_MODEL_SLOT].boneIndices;
        for (i = LEN(g_BattleModels[EFFECT_MODEL_SLOT].boneIndices) - 1; i >= 0; i--) {
            bones[i] = 0;
        }
        BattleSetLoadTimToVram((u_long*)(D_800F57D0->bytes + header->offsets[header->numOffsets - 1]), 0, 0, 0);
    }
    g_BattleModels[EFFECT_MODEL_SLOT].specialFlags = 0x80;
    g_BattleModels[EFFECT_MODEL_SLOT].animControlFlags = 1;
    D_80163787 = 0;
    g_BattleModels[EFFECT_MODEL_SLOT].animId = 0;
}

void BattleGetModelBoneNumAndInitBones(s16* count, u16* data, s16 actor) {
    s32 offset;
    BattleModelSub* bones;
    BattleModel* boneModel;
    BattleModel* model;
    s32 modelOffset;
    s32 boneIndex;
    s32 updatedBoneIndex;
    s32 boneOffset;
    BattleModelSub* actorBones;
    model = &g_BattleModels[actor];
    model->boneTransforms[0].trans.vz = 0;
    model->boneTransforms[0].trans.vy = 0;
    g_BattleModels[actor].boneTransforms[0].trans.vx = 0;
    *count = *data + 1;
    *(s32*)0x1F800000 = 0;
    data += 2;
    while (*(s32*)0x1F800000 < *count) {
        g_BattleModels[actor].boneFlags[*(s32*)0x1F800000] = 0;
        offset = ((BattleModelBoneEntry*)data)[*(s32*)0x1F800000].modelOffset;
        if (offset != 0) {
            if (offset < 0) {
                g_BattleModels[actor].boneFlags[*(s32*)0x1F800000] = 1;
                g_BattleModels[actor].boneModels[*(s32*)0x1F800000] =
                    (s32*)((u8*)data +
                           ((((BattleModelBoneEntry*)data)[*(s32*)0x1F800000].modelOffset & 0x7FFFFFFF) - 4));
            } else {
                g_BattleModels[actor].boneModels[*(s32*)0x1F800000] = (s32*)((u8*)data + (offset - 4));
            }
        } else {
            g_BattleModels[actor].boneModels[*(s32*)0x1F800000] = NULL;
        }
        boneIndex = *(s32*)0x1F800000;
        if (boneIndex != 0) {
            modelOffset = actor * sizeof(BattleModel);
            bones = g_BattleModels[0].boneTransforms;
            actorBones = (BattleModelSub*)((u8*)bones + modelOffset);
            BattleBoneSetParentMatrix(
                &actorBones[((BattleModelBoneEntry*)data)[boneIndex].parent].m, &actorBones[boneIndex]);
            updatedBoneIndex = *(s32*)0x1F800000;
            bones = (BattleModelSub*)((u8*)bones - ((u8*)g_BattleModels[0].boneTransforms - (u8*)g_BattleModels));
            boneOffset = updatedBoneIndex * sizeof(BattleModelSub) + modelOffset;
            boneModel = (BattleModel*)(boneOffset + (u8*)bones);
            boneModel->boneTransforms[0].trans.vy = 0;
            ((BattleModel*)((u8*)g_BattleModels + boneOffset))->boneTransforms[0].trans.vx = 0;
            ((BattleModel*)((u8*)g_BattleModels + boneOffset))->boneTransforms[0].trans.vz =
                ((BattleModelBoneEntry*)data)[((BattleModelBoneEntry*)data)[updatedBoneIndex].parent].z;
        }
        (*(s32*)0x1F800000)++;
    }
}

void BattleGetWeaponBoneNumAndInitBones(s16* count, u16* data, s16 actor) {
    s32 offset;

    D_800FA6D8[actor].unk8[0].trans.vx = D_800FA6D8[actor].unk8[0].trans.vy = D_800FA6D8[actor].unk8[0].trans.vz = 0;
    *count = *data + 1;
    *(s32*)0x1F800000 = 0;
    data += 2;
    while (*(s32*)0x1F800000 < *count) {
        D_800FA6D8[actor].unk3E[*(s32*)0x1F800000] = 0;
        offset = ((BattleModelBoneEntry*)data)[*(s32*)0x1F800000].modelOffset;
        if (offset != 0) {
            if (offset < 0) {
                D_800FA6D8[actor].unk3E[*(s32*)0x1F800000] = 1;
                D_800FA6D8[actor].unk4[*(s32*)0x1F800000] =
                    (s32*)((u8*)data +
                           ((((BattleModelBoneEntry*)data)[*(s32*)0x1F800000].modelOffset & 0x7FFFFFFF) - 4));
            } else {
                D_800FA6D8[actor].unk4[*(s32*)0x1F800000] = (s32*)((u8*)data + (offset - 4));
            }
        } else {
            D_800FA6D8[actor].unk4[*(s32*)0x1F800000] = NULL;
        }
        if (*(s32*)0x1F800000 != 0) {
            BattleBoneSetParentMatrix(
                &D_800FA6D8[actor].unk8[((BattleModelBoneEntry*)data)[*(s32*)0x1F800000].parent].m,
                &D_800FA6D8[actor].unk8[*(s32*)0x1F800000]);
            D_800FA6D8[actor].unk8[*(s32*)0x1F800000].trans.vx = D_800FA6D8[actor].unk8[*(s32*)0x1F800000].trans.vy = 0;
            D_800FA6D8[actor].unk8[*(s32*)0x1F800000].trans.vz =
                ((BattleModelBoneEntry*)data)[((BattleModelBoneEntry*)data)[*(s32*)0x1F800000].parent].z;
        }
        (*(s32*)0x1F800000)++;
    }
}
