#include "battle_private.h"

// Per-command defaults that BattleCmdScriptDispatch copies into g_CurrentAction.
typedef struct {
    /* 0x0 */ u8 unk20;
    /* 0x1 */ u8 unk40;
    /* 0x2 */ u16 unk90;
} BattleCmdDefaults;
const BattleCmdDefaults D_800A0000[] = {
    {0x00, 0x00, 0x0000}, {0x14, 0x11, 0x0000}, {0x1D, 0x00, 0x0000}, {0x1F, 0x00, 0x0000}, {0x21, 0x37, 0x0000},
    {0x22, 0x00, 0x0006}, {0x26, 0x00, 0x0412}, {0x21, 0x0A, 0x0000}, {0x21, 0x09, 0x0000}, {0x28, 0xB1, 0x2000},
    {0x2A, 0x11, 0x0000}, {0x2C, 0x90, 0x0000}, {0x00, 0x00, 0x0000}, {0x1E, 0x00, 0x0000}, {0x00, 0x00, 0x0000},
    {0x00, 0x00, 0x0000}, {0x00, 0x00, 0x0000}, {0x24, 0x11, 0x0004}, {0x00, 0x11, 0x0002}, {0x00, 0x00, 0x0000},
    {0x00, 0x00, 0x0000}, {0x1D, 0x00, 0x0000}, {0x1F, 0x00, 0x0000}, {0x21, 0x00, 0x0000}, {0x15, 0x11, 0x0000},
    {0x16, 0x11, 0x1000}, {0x1C, 0x11, 0x0002}, {0x18, 0x11, 0x1000}, {0x00, 0x00, 0x0000}, {0x00, 0x00, 0x0000},
    {0x00, 0x00, 0x0000}, {0x00, 0x00, 0x0000}, {0x00, 0x00, 0x0000}, {0x00, 0x00, 0x0000}, {0x00, 0x00, 0x0000},
    {0x2E, 0x04, 0x0000}, {0x00, 0x00, 0x0000}, {0x00, 0x00, 0x0000}};
// opcode-byte program for BattleCmdScriptDispatch's dispatch loop: a 0x1F-delimited
// stream of per-command opcode sequences, sliced by g_BattleCmdOpcodeOffs[cmdIndex]
// (see BattleCmdScriptInitTbl) into per-command runs; each byte indexes g_BattleCmdOpcodeJmpTbl
// (function-pointer table) for BattleCmdScriptDispatch to jalr through in order
const u8 g_BattleCmdOpcodeStream[] = {
    0x1F, 0x0E, 0x09, 0x1F, 0x00, 0x0C, 0x09, 0x1F, 0x01, 0x0C, 0x09, 0x1F, 0x02, 0x0D, 0x09, 0x1F, 0x1E, 0x09, 0x1F,
    0x0A, 0x16, 0x09, 0x1F, 0x1D, 0x09, 0x1F, 0x19, 0x09, 0x1F, 0x0E, 0x1C, 0x09, 0x1F, 0x0E, 0x1B, 0x09, 0x1F, 0x1A,
    0x09, 0x1F, 0x17, 0x1F, 0x03, 0x0C, 0x09, 0x1F, 0x1F, 0x1F, 0x1F, 0x0E, 0x09, 0x1F, 0x04, 0x0B, 0x0F, 0x1F, 0x05,
    0x1F, 0x06, 0x0C, 0x09, 0x1F, 0x00, 0x0C, 0x09, 0x1F, 0x01, 0x0C, 0x09, 0x1F, 0x02, 0x0D, 0x09, 0x1F, 0x0E, 0x09,
    0x1F, 0x12, 0x0E, 0x09, 0x1F, 0x0E, 0x18, 0x09, 0x1F, 0x10, 0x0E, 0x09, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x07, 0x0C,
    0x09, 0x1F, 0x08, 0x1F, 0x11, 0x1F, 0x13, 0x09, 0x1F, 0x14, 0x1F, 0x15, 0x0F, 0x1F, 0x00, 0x00, 0x00};
// Command index remaps: D_800A0108[i][0] becomes D_800A0108[i][1].
const s32 D_800A0108[][2] = {{21, 2}, {22, 3}, {23, 4}};

extern struct {
    u16 sceneId;
    u16 mode;
} D_800707BC;
extern u8 D_80163790[];
extern s32 D_80062F14;
extern s32 D_801517B8;
extern s32 D_80062F54;
extern volatile s16 g_GameState;

void func_80014578(s32 fileNo, void* dst, void (*cb)(void));
void BattleInitMain(s32 sceneID);
void BattleInitSetup(s32 sceneID);
void BattleNormalStartSeq(void);
void BattleNextStartSeq(void);
void func_801B0000(void);
s32 BattleBattleActionQueueExecute(s32 numPriorities);
void func_800A345C(void);
s32 func_800A35F8(void);
s32 BattleRunEscapeSequence(void);
u8 func_800A4B3C(s32 index, s32 arg1);
void BattleProcessEventQueue(s32 queue);
s32 func_800AF65C(void);
void BattleProcessTimers(void);

// entrypoint: runs every battle of a series, then the result screen
void BATTLE_Main(void) {
    void (*startSeq)(void);
    void (*init)(s32);
    void (*cb)(void);
    s32 sceneId;
    s32 battleCount;
    s32 prevMask;
    s32 done;
    s32 mask;
    u16 activeMask;
    s32 i;
    s32 unsetBoneIndex;

    for (i = 0; i < 4; i++) {
        D_80163790[i] = Savemap.partyID[i];
    }
    sceneId = D_800707BC.sceneId;
    D_80062F14 = -1;
    D_801517B8 = 0;
    g_BattleData.flags = D_800707BC.mode;
    battleCount = 0;
    if (sceneId != 0xFFFF) {
        u32 statusMask = 0x0FFFFFFF;
        u16* cycleFlags = &g_BattleState.cycleFlags;
        do {
            battleCount++;
            D_80062F54 = sceneId;
            D_800707BC.mode = 0;
            if (battleCount != 1) {
                startSeq = BattleNextStartSeq;
                cb = BattleRunFrame;
                init = BattleInitSetup;
            } else {
                cb = NULL;
                startSeq = BattleNormalStartSeq;
                init = BattleInitMain;
            }
            func_80014578(BATTLE_BATINI, (void*)0x801C0000, 0);
            SystemCdWaitCallback(cb);
            SysGzipBinDecompress((void*)0x801C0000, (u8*)0x801B0000);
            init(sceneId);
            g_BattleState.setupFlags &= ~2;
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                g_BattleData.actors[i].D_801636C0 = g_BattleState.combatant[i].status & statusMask;
                g_BattleData.actors[i].D_801636C4 = g_BattleData.actors[i].D_801636C0;
                g_BattleWork.turn[i].hasLimitBreak |= 0xF;
            }
            startSeq();
            for (i = START_ENEMY, unsetBoneIndex = 0xFF; i < NUM_BATTLE_ACTOR; i++) {
                if (g_BattleState.combatant[i].unk4F != unsetBoneIndex) {
                    func_800A4B3C(i, g_BattleState.combatant[i].unk4F);
                }
                g_BattleWork.turn[i].deathEffectState = g_BattleData.actors[i].D_801636BC;
            }
            for (i = 0; i < NUM_PARTY; i++) {
                if ((u16)g_BattleWork.turn[i].atbIncrement != 0) {
                    BattleQueueEvent(0, i, 6, 0);
                }
            }
            *cycleFlags = 0;
            prevMask = g_BattleData.unitPresentMask;
            func_800A345C();
            do {
                done = BattleBattleActionQueueExecute((g_BattleState.cycleFlags & 0x25) ? 1 : 7);
                g_BattleSceneContext.pendingActionPriority = -1;
                for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                    g_BattleData.actors[i].D_801636C0 = g_BattleState.combatant[i].status & statusMask;
                }
                BattleRunFrame();
                BattleProcessTimers();
                BattleProcessEventQueue(2);
                while (func_800AF65C()) {
                }
                BattleReqReturnReservedItems(10);
                for (i = 0; i < NUM_PARTY; i++) {
                    g_BattleWork.party[i].limitBarUI = g_BattleWork.party[i].limitBar;
                }
                for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                    g_BattleData.actors[i].D_801636C0 = g_BattleState.combatant[i].status & statusMask;
                    g_BattleData.actors[i].D_801636C4 = g_BattleData.actors[i].D_801636C0;
                }
                func_800A345C();
                BattleProcessEventQueue(2);
                BattleUpdateUnitMasks();
                BattleInitTurnWorkHPMP();
                if (g_BattleSceneContext.pendingActionPriority != -1) {
                    done = 0;
                }
                for (i = 0; i < NUM_PARTY; i++) {
                    if (g_BattleWork.party[i].curMP != g_BattleState.combatant[i].curMP) {
                        BattleQueueEvent(0, i, 12, 15);
                    }
                    g_BattleWork.party[i].curMP = g_BattleState.combatant[i].curMP;
                }
                *cycleFlags &= ~0x22;
                activeMask = g_BattleData.unitPresentMask & ~g_BattleSceneContext.petrifiedMask;
                if (!(activeMask & 0xF)) {
                    *cycleFlags |= 0x22;
                } else if (!(activeMask & 0x3F0)) {
                    *cycleFlags |= 0x20;
                }
                if (g_BattleData.flags & 2) {
                    if (Savemap.countdown_timer_seconds == 0) {
                        *cycleFlags |= 0x30;
                        D_800707BC.mode |= 2;
                        g_BattleData.activeEncounter.setup.flags &= ~8;
                    }
                }
                if (g_BattleState.setupFlags & 4) {
                    if (g_BattleSceneContext.nextOrderToAssign[0] == g_BattleSceneContext.nextOrderToExecute[0]) {
                        mask = (g_BattleData.unitPresentMask & prevMask) & 0x3F0;
                        if ((prevMask & 0x3F0) != mask && mask != 0) {
                            if (BattleRunEscapeSequence()) {
                                break;
                            }
                        }
                        prevMask = g_BattleData.unitPresentMask;
                    }
                }
            } while (!(g_BattleState.cycleFlags & 8) && (!g_BattleState.cycleFlags || !done));
            if (g_BattleData.flags & EVENT_BATTLE_SQUARE) {
                if (*cycleFlags & 4) {
                    *cycleFlags &= ~4;
                    *cycleFlags |= 2;
                }
            }
            sceneId = 0xFFFF;
            if (!(g_BattleState.cycleFlags & 0x1E)) {
                sceneId = (u16)g_BattleData.activeEncounter.setup.nextStageID;
                if (g_BattleData.flags & EVENT_BATTLE_SQUARE) {
                    sceneId = func_800A35F8();
                }
            }
        } while (sceneId != 0xFFFF);
    }
    func_80014578(BATTLE_BATRES, (void*)0x801C0000, 0);
    SystemCdWaitCallback(BattleRunFrame);
    SysGzipBinDecompress((void*)0x801C0000, (u8*)0x801B0000);
    func_801B0000();
#ifdef PLATFORM_PSYZ
    // BATRES is MIPS code, so natively func_801B0000 is a stub. On the PS1 it
    // ends by setting the VSync mode to 0 when no result screen is open, and
    // FIELD_Main waits for that before its first frame. Without the line the
    // mode stays 2 (the battle's frame handler) and the field never draws.
    D_80095DD4 = 0;
#endif
    for (i = 0; i < 4; i++) {
        Savemap.partyID[i] = D_80163790[i];
    }
    g_GameState = GAMESTATE_FIELD;
}

extern void (*g_BattleCmdOpcodeJmpTbl[])(void);
void BattleDropSupersededQueuedActions(void);
s32 SysCountActiveBits(u32 mask);
u32 SysSelectRandomBit(u32 mask);
void func_800A2BF4(s32 actor);
void func_800A6278(s32 arg0, s32 arg1, s32 arg2);
void func_800A8E54(s32 arg0);
void BattleAddStringToDisplay(s32 arg0, s32 arg1, s32 arg2, s16* args);

// per-command opcode dispatcher: reads cmdIndex from the turn context
// (g_CurrentAction->unkC), looks up its opcode-sequence start via
// g_BattleCmdOpcodeOffs[cmdIndex] into g_BattleCmdOpcodeStream, then for each byte until the 0x1F
// delimiter, jalr's through g_BattleCmdOpcodeJmpTbl[opcode]. After each call, checks
// D_80062F14 -- if it goes >= 0 the whole sequence aborts immediately
// (handler requested a suspend, e.g. to wait on an animation), otherwise
// continues to the next opcode byte
void BattleCmdScriptDispatch(BattleActionEntry* action) {
    s16 msgArg;
    s32 i;
    s32 unitId;
    s32 item;
    s32 type;
    ActiveCharCommandMenu* cmd;
    s32 pos;
    s32 op;
    s32 order;
    s32 j;
    s32 value;
    s32 mask;
    s32 hitMask;
    s32 reactMask;
    s32 killedMask;

    g_BattleSceneContext.isQueueExecuting = 0;
    SysIncSeedForRandom();
    if (action->priority >= 2) {
        g_BattleSceneContext.attackerUnitMask = 1 << action->unitID;
    }
    D_800F83A4[0] = action->actionType & 0x3F;
    D_800F83A4[1] = action->attackIndex;
    if (action->priority != 0) {
        for (i = 0; i < 10; i++) {
            BattleRunUnitScript(i, 7, 0);
        }
    }
    // g_CurrentAction is the 1 KB scratchpad: clear all of it
    for (i = 0; i < 0x100; i++) {
        ((s32*)g_CurrentAction)[i] = 0;
    }

    unitId = action->unitID;
    item = -1;
    if (action->actionType & 0x40) {
        for (i = 0; i < 2; i++) {
            if (g_BattleWork.party[unitId].unk18[i] != 0xFFFF) {
                item = g_BattleWork.party[unitId].unk18[i];
                g_BattleWork.party[unitId].unk18[i] = 0xFFFF;
                break;
            }
        }
    }
    type = action->actionType & 0x3F;
    action->actionType = type;
    if (unitId < 3 && (g_BattleState.combatant[unitId].status & 0x800) &&
        type == BattleGetBerserkToadAttackTypeId(unitId)) {
        action->actionType = 1;
        action->targetMask = SysSelectRandomBit((u16)action->targetMask);
    }

    g_CurrentAction->actorId = unitId;
    g_CurrentAction->unkC = (s8)action->actionType;
    g_CurrentAction->relativeActionIndex = (u16)action->attackIndex;
    g_CurrentAction->allowedTargetsMask = (u16)action->targetMask;
    g_CurrentAction->characterLevel = g_BattleState.combatant[unitId].level;
    g_CurrentAction->attackerStatus = g_BattleState.combatant[unitId].status;
    g_CurrentAction->unk1C = 1;
    g_CurrentAction->unk20 = D_800A0000[g_CurrentAction->unkC].unk20;
    g_CurrentAction->unk40 = D_800A0000[g_CurrentAction->unkC].unk40;
    g_CurrentAction->unk90 = D_800A0000[g_CurrentAction->unkC].unk90;
    g_CurrentAction->unk14 = -1;
    g_CurrentAction->unk54 = -1;
    g_CurrentAction->unk58 = -1;
    g_CurrentAction->unk5C = -1;
    g_CurrentAction->unk68 = -1;
    g_CurrentAction->unk8 = -1;
    g_CurrentAction->unk6C = -1;
    g_CurrentAction->unk60 = -1;
    g_CurrentAction->unk64 = -1;
    g_CurrentAction->unkBC = -1;
    g_CurrentAction->unkDC = -1;
    g_CurrentAction->unkE4 = -1;
    g_CurrentAction->unk30 = 1 << unitId;
    g_CurrentAction->unkB4 = 1;
    g_CurrentAction->unk8C = 0xFF;
    g_CurrentAction->unk94 = g_CurrentAction->allowedTargetsMask;
    g_CurrentAction->unk98 = g_CurrentAction->relativeActionIndex;
    for (i = 0; i < 8; i++) {
        g_CurrentAction->unkD0[i] = 0xFF;
    }

    if (g_CurrentAction->unk94 == 0) {
        if (unitId < 3) {
            g_CurrentAction->unk90 |= 0x200;
        }
    } else if (SysCountActiveBits(g_CurrentAction->unk94) >= 2) {
        g_CurrentAction->unk90 |= 0x200;
    }
    g_CurrentAction->targetFlags = 0xFF;
    if (g_CurrentAction->unkC < 0x20) {
        g_CurrentAction->targetFlags = D_800707C4[g_CurrentAction->unkC].targetFlags;
    }
    if (item != -1) {
        if (item >> 8) {
            func_800A8E54(item >> 8);
        }
        g_CurrentAction->unkF0 = item & 0xFF;
        g_CurrentAction->unk90 |= 0x400000;
    }

    if (unitId < 3) {
        func_800A2BF4(unitId);
        cmd = g_ActiveCharacters[unitId].commandMenu;
        if (!(g_CurrentAction->unk90 & 0x400000)) {
            for (i = 0; i < 16; i++) {
                if (cmd[i].id == g_CurrentAction->unkC) {
                    if (g_BattleSceneContext.currentAction.priority >= 5) {
                        g_CurrentAction->unkF0 = cmd[i].materiaEffectFlags;
                    }
                    switch (g_CurrentAction->unkC) {
                    case 5:
                    case 6:
                    case 9:
                    case 10:
                    case 11:
                    case 17:
                        if (g_CurrentAction->unk90 & 0x200) {
                            if (cmd[i].allCount != 0) {
                                cmd[i].allCount--;
                                BattleQueueEvent(2, unitId, 0x15, 1);
                            } else {
                                g_CurrentAction->unk90 |= 0x100000;
                            }
                        }
                        g_CurrentAction->targetFlags = cmd[i].targetFlags;
                        break;
                    }
                    break;
                }
            }
        }
    }

    if (g_BattleWork.turn[unitId].turnFlags & 0x80) {
        g_BattleWork.turn[unitId].turnFlags &= ~0x80;
        if (g_BattleWork.turn[unitId].prevHP == 7777) {
            g_BattleSceneContext.lucky7777StringID = 0x51;
            g_BattleSceneContext.lucky7777ActionParam = 0x2F;
        }
    }
    g_CurrentAction->cmdIndex = g_CurrentAction->unkC;
    for (i = 0; i < 3; i++) {
        if (g_CurrentAction->cmdIndex == D_800A0108[i][0]) {
            g_CurrentAction->cmdIndex = D_800A0108[i][1];
        }
    }
    if (g_CurrentAction->unkC < 0x20) {
        g_CurrentAction->unk60 = D_800707C4[g_CurrentAction->unkC].cameraMovementSingleTarget;
        g_CurrentAction->unk64 = D_800707C4[g_CurrentAction->unkC].cameraMovementMultipleTargets;
    }
    if (unitId >= 4) {
        g_CurrentAction->unk8 = g_BattleData.activeEncounter.formation[unitId - 4].enemyID;
    }
    if (g_BattleWork.turn[unitId].turnFlags & 4) {
        msgArg = unitId;
        BattleAddStringToDisplay(unitId, 0x7A, 1, &msgArg);
        g_BattleWork.turn[unitId].turnFlags &= ~4;
    }

    pos = g_BattleCmdOpcodeOffs[g_CurrentAction->unkC];
    while ((op = g_BattleCmdOpcodeStream[pos++]) != 0x1F) {
        g_BattleCmdOpcodeJmpTbl[op]();
        if (D_80062F14 >= 0) {
            return;
        }
    }

    BattleDropSupersededQueuedActions();
    if (unitId < 3 && g_CurrentAction->unkC != 0xC && g_CurrentAction->unkC < 0x20) {
        order = g_BattleWork.turn[unitId].unk2A;
        for (j = 0; j < 2; j++) {
            if (action->priority != 3 &&
                (g_BattleSceneContext.postExecAction[j].unitID != unitId ||
                 (u8)g_BattleSceneContext.postExecAction[j].orderInPriority != order || g_CurrentAction->unkC < 0x15)) {
                g_BattleSceneContext.postExecAction[j].unitID = unitId;
                g_BattleSceneContext.postExecAction[j].orderInPriority = order;
                g_BattleSceneContext.postExecAction[j].actionType = g_CurrentAction->unkC;
                g_BattleSceneContext.postExecAction[j].attackIndex = g_CurrentAction->relativeActionIndex;
                g_BattleSceneContext.postExecAction[j].targetMask = g_CurrentAction->unk94;
                value = g_CurrentAction->unkF0;
                g_BattleSceneContext.playerContextOffset[j] = value;
                if (g_CurrentAction->unkF8 != 0) {
                    g_BattleSceneContext.playerContextOffset[j] = value | (g_CurrentAction->unkF8 << 8);
                }
                if (j + 1 < 2) {
                    g_BattleSceneContext.postExecAction[j + 1].unitID = -1;
                }
                break;
            }
        }
    }
    if (g_CurrentAction->unk90 & 0x800) {
        BattleAddBattleActionToBattleQueue(unitId, 3, 1, 0, g_CurrentAction->unk94);
    }
    if (g_CurrentAction->cmdIndex == 6) {
        g_CurrentAction->unk78 = 0;
        g_CurrentAction->unkA8 = 0;
    }
    g_BattleState.attackCategoryFlags = g_CurrentAction->unk6C;
    D_800F83A4[0] = g_CurrentAction->unkC;
    D_800F83A4[1] = g_CurrentAction->relativeActionIndex;
    g_BattleState.pad22 = g_CurrentAction->absoluteActionIndex;
    g_BattleState.unk1C = g_CurrentAction->elements;
    mask = ~(g_BattleSceneContext.unk1E88 | D_800F7DE0[0]);
    hitMask = g_CurrentAction->unk78 & mask;
    reactMask = g_CurrentAction->unkA8 & mask;
    killedMask = g_CurrentAction->unk7C & mask;
    for (i = 0; i < 10; i++) {
        if ((killedMask >> i) & 1) {
            g_BattleState.combatant[i].attackerMask = 1 << unitId;
            func_800A6278(unitId, i, 0);
        } else if (((hitMask >> i) & 1) && !((g_BattleSceneContext.attackerUnitMask >> i) & 1) &&
                   !(g_BattleState.combatant[i].status & 0x02404404)) {
            g_BattleSceneContext.attackerUnitMask |= 1 << i;
            g_BattleState.combatant[i].attackerMask = 1 << unitId;
            BattleRunUnitScript(i, 2, 0);
            if ((reactMask >> i) & 1) {
                if (unitId >= 4) {
                    BattleAddAutoBattleActionByChance(i, 2);
                }
                if (g_BattleState.attackCategoryFlags & 4) {
                    g_BattleState.combatant[i].unk1E = 1 << unitId;
                    BattleRunUnitScript(i, 5, 0);
                } else {
                    g_BattleState.combatant[i].statusAppliedMask = 1 << unitId;
                    BattleRunUnitScript(i, 4, 0);
                }
            }
        }
    }
    BattleCheckAllLucky7s();
    if (D_801517B8 != 0) {
        D_801517B8--;
        return;
    }
    if (action->priority < 3) {
        g_BattleWork.turn[unitId].unk2A++;
    }
}

static void BattleSetFocusedActor(s32 arg0) {
    s32 i;

    if (D_800E7A38 != -1) {
        if (D_800E7A38 == arg0) {
            return;
        }
        for (i = 0; i < LEN(g_BattleSceneContext.actionQueue); i++) {
            if (g_BattleSceneContext.actionQueue[i].priority == 6 &&
                g_BattleSceneContext.actionQueue[i].unitID == D_800E7A38) {
                break;
            }
        }
        if (i == LEN(g_BattleSceneContext.actionQueue)) {
            g_BattleWork.turn[D_800E7A38].unk2A++;
            BattleReqReturnReservedItems(*(s16*)&D_800E7A38);
            BattleQueueEvent(0, D_800E7A38, 0, 0);
        }
    }
    D_800E7A38 = arg0;
}

void func_800A23BC(s32 arg0) {
    if (D_800E7A38 == arg0) {
        D_800E7A38 = -1;
    }
}

// Executes the next queued action from the lowest non-empty priority tier
// below numPriorities, restarting from tier 0 after a unit's AI script runs.
// Returns 1 if every tier was empty.
s32 BattleBattleActionQueueExecute(s32 numPriorities) {
    s32 rescan;
    s32 forceAction;
    s32 slot;
    s32 priority;
    s32 i;
    s32 j;

    do {
        rescan = 0;
        for (priority = 0; priority < numPriorities; priority++) {
            g_BattleSceneContext.currentQueuePriority = priority;
            if (g_BattleSceneContext.nextOrderToExecute[priority] == g_BattleSceneContext.nextOrderToAssign[priority]) {
                continue;
            }

            // Each tier is a FIFO: find the entry holding this tier's next order
            // number (see BattleCopyBattleActionToBattleQueue for the enqueue side)
            for (i = 0; i < LEN(g_BattleSceneContext.actionQueue); i++) {
                if (g_BattleSceneContext.actionQueue[i].priority == priority &&
                    (u8)g_BattleSceneContext.actionQueue[i].orderInPriority ==
                        g_BattleSceneContext.nextOrderToExecute[priority]) {
                    g_BattleSceneContext.currentAction = g_BattleSceneContext.actionQueue[i];
                    g_BattleSceneContext.actionQueue[i].priority = 0xFF;
                    break;
                }
            }

            g_BattleSceneContext.nextOrderToExecute[priority]++;

            if (i == LEN(g_BattleSceneContext.actionQueue)) {
                continue;
            }

            slot = g_BattleSceneContext.currentAction.unitID;
            if (slot == -1) {
                break;
            }

            if (slot != 3) {
                if (g_BattleState.combatant[slot].actorId == -1) {
                    break;
                }

                if (priority > 0 && g_BattleState.combatant[slot].status & STATUS_DEATH) {
                    break;
                }

                if (priority >= 5) {
                    if ((u16)g_BattleWork.turn[slot].atbIncrement == 0) {
                        g_BattleSceneContext.subActionSlots[slot] = g_BattleSceneContext.currentAction;
                        break;
                    }

                    BattleSetFocusedActor(slot);
                }
            }

            forceAction = 0;
            if ((s8)g_BattleSceneContext.currentAction.actionType == -1) {
                s32 attackId = 0;

                if (slot >= START_ENEMY) {
                    SceneEnemy* enemy = g_BattleWork.turn[slot].enemy;
                    s32 status = g_BattleState.combatant[slot].status;
                    if (status & STATUS_SILENCE) {
                        if (!(enemy->unk9A & 1)) {
                            forceAction = 1;
                        }
                    }
                    if (status & STATUS_BERSERK) {
                        forceAction = 1;
                    }

                    if (forceAction) {
                        attackId = enemy->manipAttackIDs[0];
                    }
                }

                if (g_BattleState.combatant[slot].status & STATUS_MANIPULATE) {
                    break;
                }

                if (forceAction) {
                    BattleAddBattleActionToBattleQueue(slot, 2, 0x20, BattleGetAttackIdInSceneByAttackId(attackId), 0);
                } else if (g_BattleState.combatant[slot].stateFlags & 0x10) {
                    func_800A32C0(1);
                    BattleRunUnitScript(slot, 1, 2);

                    // The main script's actions are queued at tier 2 (last argument above);
                    // an empty tier 2 means it queued nothing
                    if (g_BattleSceneContext.nextOrderToExecute[2] == g_BattleSceneContext.nextOrderToAssign[2]) {
                        BattleSetFocusedActor(slot);
                    }
                    rescan = 1;
                }
            } else {
                if (g_BattleState.setupFlags & 8) {
                    for (j = 0; j < NUM_PARTY; j++) {
                        BattleQueueEvent(0, j, 4, 0);
                    }
                }

                if (slot < NUM_PARTY && g_BattleSceneContext.currentAction.priority >= 5U &&
                    g_BattleState.combatant[slot].status & STATUS_BERSERK) {
                    g_BattleSceneContext.currentAction.actionType = BattleGetBerserkToadAttackTypeId(slot);
                    g_BattleSceneContext.currentAction.attackIndex = 0;
                    g_BattleSceneContext.currentAction.targetMask = 0;
                    BattleInvalidateQueuedMessages(slot, 6);
                }

                BattleCmdScriptDispatch(&g_BattleSceneContext.currentAction);
            }

            BattleExecFormationAIScripts();
            break;
        }
    } while (rescan);

    if (priority == numPriorities) {
        BattleSetFocusedActor(-1);
    }
    return priority == numPriorities;
}

void BattleCmdScriptInitTbl(void) {
    s32 next;
    s32* out;
    u32 i;
    u32 delim;

    i = 0;
    next = 0;
    delim = CMD_OPCODE_DELIM;
    out = g_BattleCmdOpcodeOffs;
    for (; i < 0x6D; i++) {
        if (i == next) {
            *out++ = i;
        }
        if (g_BattleCmdOpcodeStream[i] == delim) {
            next = i + 1;
        }
    }
}

void BattleCheckAllLucky7s(void) {
    s32 i;

    for (i = 0; i < NUM_PARTY; i++) {
        if (g_BattleState.combatant[i].curHP == 7777 && !(g_BattleWork.turn[i].turnFlags & 0x80)) {
            if ((*D_800F7DE2)++ < 64) {
                g_BattleWork.turn[i].turnFlags |= 0x80;
                BattleAddBattleActionToBattleQueue(i, 1, 1, 0, 0);
            }
        }
    }
}

s32 BattleGetRndItemIdForSteal(SceneEnemy* enemyData, s32 kind, s32 always, s32 multiplier);
void BattleAddStringToDisplay(s32 arg0, s32 arg1, s32 arg2, s16* args);
// Steal: message 0x31 when the target has nothing to steal or was already
// robbed, 0x30 when the attempt fails, 0x2F with the item when it succeeds.
// The chance grows with the level difference; accessory effect 4 makes it 100.
void func_800A2974(void) {
    u16 item;
    s32 target;
    s32 message;
    SceneEnemy* enemy;
    s32 levelGap;
    s32 chance;

    item = 0;
    target = g_CurrentAction->targetId;
    message = 0x31;
    if (g_CurrentAction->targetEnemyId != -1) {
        enemy = &g_BattleSceneContext.enemy[g_CurrentAction->targetEnemyId];
        if ((u16)BattleGetRndItemIdForSteal(enemy, 0x80, 1, 0) != 0xFFFF) {
            if (!(g_BattleWork.turn[target].turnFlags & 1)) {
                levelGap = g_CurrentAction->targetLevel - 40;
                chance = g_CurrentAction->characterLevel - levelGap;
                if (g_BattleWork.turn[g_CurrentAction->actorId].accessoryEffectId == 4 && chance < 100) {
                    chance = 100;
                }
                item = BattleGetRndItemIdForSteal(enemy, 0x80, 0, (chance << 9) / 100);
                if (item == 0xFFFF) {
                    message = 0x30;
                } else {
                    BattleQueueEvent(0, g_CurrentAction->actorId, 3, item);
                    g_BattleWork.turn[target].turnFlags |= 1;
                    message = 0x2F;
                }
            }
        }
    }
    BattleAddStringToDisplay(g_CurrentAction->actorId, message, 1, (s16*)&item);
}

void func_800A2B28(s32 arg0) {
    if (arg0 & 1) {
        g_CurrentAction->unk90 |= 0x80;
    }
    if (arg0 & 2) {
        g_CurrentAction->unk90 |= 0x40;
    }
    if (arg0 & 8) {
        g_CurrentAction->unk90 |= 0x04;
    }
    if (arg0 & 0x10) {
        g_CurrentAction->unk90 |= 0x800;
    }
    if (arg0 & 0xE0) {
        g_CurrentAction->unkE8 = (arg0 >> 5) * 10;
    }
}
