#include "battle_private.h"

// The third object of the overlay: code from func_800A2CC4, .rodata from
// 0x800A01A8. The code before it is in battle_main.c (BATTLE_Main to
// func_800A2B28) and battle_2BF4.c (func_800A2BF4).
extern s32 D_80062F14;
extern s32 D_80062F54;
void func_80014578(s32 fileNo, void* dst, void (*cb)(void));
void func_800A345C(void);
s32 func_800A35F8(void);
s32 BattleRunEscapeSequence(void);
u8 func_800A4B3C(s32 index, s32 arg1);
void BattleProcessEventQueue(s32 queue);
s32 func_800AF65C(void);
void BattleProcessTimers(void);
void func_800A23BC(s32 arg0);
s32 BattleGetRndItemIdForSteal(SceneEnemy* enemyData, s32 kind, s32 always, s32 multiplier);
void BattleAddStringToDisplay(s32 arg0, s32 arg1, s32 arg2, s16* args);
void func_800A2974(void);

static void BattleQueueEffect(
    s32 actorId, s32 animeId, s32 actioId, s32 effectParam, s32 arg4, s32 flags, s32 statusMask);
static void func_800A2CC4(s32 arg0) {
    BattleQueueEffect(g_CurrentAction->actorId, arg0, g_CurrentAction->cmdIndex, g_CurrentAction->unk24,
                      g_CurrentAction->unk98, 0, 0);
}

const u8 D_800A01A8[] = {0x05, 0x06, 0x07, 0x12, 0x0F, 0x00, 0x03, 0xA6};
static s32 func_800A2D0C(void) {
    if (g_CurrentAction->targetId >= NUM_PARTY) {
        return g_BattleState.combatant[g_CurrentAction->targetId].hurtActionId;
    }
    return D_800A01A8[g_CurrentAction->unkCC];
}

static void func_800A2D68(s32 arg0) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (g_CurrentAction->unkD0[i] == 0xFF) {
            g_CurrentAction->unkD0[i] = arg0;
            return;
        }
    }
}

// Morph: gives the attacker the morph item of the enemy target, once per enemy.
void func_800A2DB0(void) {
    u16 item;

    if (g_CurrentAction->targetId >= 4 && !(g_BattleWork.turn[g_CurrentAction->targetId].turnFlags & 0x10)) {
        item = g_BattleSceneContext.enemy[g_BattleData.activeEncounter.formation[g_CurrentAction->targetId - 4].enemyID]
                   .morphItem;
        if (item != 0xFFFF) {
            if (g_BattleData.actors[g_CurrentAction->targetId].D_801636BC <= 0x10) {
                g_BattleData.actors[g_CurrentAction->targetId].D_801636BC = 7;
            }
            BattleQueueEvent(0, g_CurrentAction->actorId, 3, item);
            BattleAddStringToDisplay(g_CurrentAction->actorId, 0x56, 1, (s16*)&item);
            g_BattleWork.turn[g_CurrentAction->targetId].turnFlags |= 0x10;
        }
    }
}

static void func_800A2EFC(void) {
    D_800F3950 = g_BattleActionQueueIndex;
    D_800F3954 = g_BattleActionQueueTargIndex;
}

static void func_800A2F24(void) {
    g_BattleActionQueueIndex = D_800F3950;
    g_BattleActionQueueTargIndex = D_800F3954;
}

static BattleActionQueueEntry* BattleActionQueueAlloc(void) {
    BattleActionQueueEntry* entry = &g_BattleActionQueue[g_BattleActionQueueIndex];
    entry->unk3 = 0;
    entry->unk2 = 0;
    entry->targetIndex = g_BattleActionQueueTargIndex;
    if (g_BattleActionQueueIndex < LEN(g_BattleActionQueue)) {
        g_BattleActionQueueIndex++;
    } else {
        SysSetEngineErrorCode(40);
    }
    return entry;
}

static BattleQueueTargetEntry* BattleQueue2GetPtr(void) {
    BattleQueueTargetEntry* ptr = &g_BattleQueueTargets[g_BattleActionQueueTargIndex];
    ptr->extraDataIndex = -1;
    if (g_BattleActionQueueTargIndex < LEN(g_BattleQueueTargets)) {
        g_BattleActionQueueTargIndex++;
    } else {
        SysSetEngineErrorCode(40);
    }
    return ptr;
}

void BattleDropSupersededQueuedActions(void) {
    s32 slot[NUM_BATTLE_ACTOR];
    s32 i;
    s32 actor;
    s32 prev;
    s32 none;

    none = -1;
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        slot[i] = none;
    }
    for (i = 0; i < g_BattleActionQueueTargIndex; i++) {
        actor = g_BattleQueueTargets[i].targetId;
        if (actor != -1 && (g_BattleQueueTargets[i].flags & 4)) {
            prev = slot[actor];
            if (prev != -1) {
                g_BattleQueueTargets[prev].flags &= ~4;
            }
            slot[actor] = i;
        }
    }
}

static BattleImpactData* BattleAllocImpactData(BattleQueueTargetEntry* entry) {
    BattleImpactData* ptr = &D_800F9F3C[D_800F394C];

    entry->extraDataIndex = D_800F394C;
    ptr->targetId = entry->targetId;
    ptr->currentHp = -1;
    ptr->currentMp = -1;
    D_800F394C = (D_800F394C + 1) & 0x7F;
    return ptr;
}

static void func_800A317C(void) {
    BattleQueueTargetEntry* ret = BattleQueue2GetPtr();
    ret->targetId = -1;
}

void func_800A31A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    BattleActionQueueEntry* unk = BattleActionQueueAlloc();
    unk->actionId = arg0;
    unk->unk1 = arg1;
    unk->unk5 = arg2;
    unk->unk6 = arg3;
    unk->unk8 = -1;
    unk->targetIndex = -1;
}

static void BattleSetLastMsgTimeAndSfx(s32 msgDisplayTime, s32 playSfx) {
    if (g_BattleActionQueueIndex != 0) {
        BattleActionQueueEntry* ptr = &g_BattleActionQueue[g_BattleActionQueueIndex - 1];
        ptr->unk3 = msgDisplayTime;
        ptr->unk2 = playSfx;
    }
}

static void func_800A3240(void) {
    if (g_BattleActionQueueIndex != 0) {
        g_BattleActionQueue[g_BattleActionQueueIndex - 1].unk8 = -1;
    }
}

void BattleActionQueueReset(void) {
    g_BattleActionQueueIndex = 0;
    g_BattleActionQueueTargIndex = 0;
    g_BattleActionQueue[0].actionId = -1;
}

static void func_800A329C(void) {
    if (g_BattleActionQueueIndex) {
        g_BattleActionQueueIndex--;
    }
}

void BattleQueueEvent(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
static s32 func_800A37F8(s32 arg0);
static s32 func_800A4A80(void);

void func_800A32C0(s32 arg0) {
    s32 var_a3;

    if (g_BattleSceneContext.atbWaitMode != 0) {
        if (arg0 != 0) {
            if (g_BattleSceneContext.currentQueuePriority == 6) {
                var_a3 = 1;
                if (g_BattleSceneContext.nextOrderToExecute[6] != g_BattleSceneContext.nextOrderToAssign[6]) {
                    var_a3 = 3;
                }
                BattleQueueEvent(0, 0, 7, var_a3);
            }
        } else if (func_800A37F8(-1) != 0) {
            BattleQueueEvent(0, 0, 7, 0);
        }
    }
}

void BattleRunFrame();
void func_800155B0(void);
void BattleQueue1Execute();
void BattleRunFrame(void) {
    s32 i;
    s32 a;

    func_800A32C0(g_BattleActionQueueIndex);
    if (g_BattleActionQueueIndex != 0) {
        BattleActionQueueAlloc()->actionId = -1;
    }
    func_800155B0();
    for (i = 0; i < 0x40; i++) {
        a = g_BattleActionQueue[i].actionId;
        if (a == -1) {
            break;
        }
        if (a > NUM_PARTY && a < NUM_BATTLE_ACTOR) {
            g_BattleData.actors[a].idleActionId = g_BattleState.combatant[a].idleActionId;
        }
    }
    BattleQueue1Execute();
    BattleActionQueueReset();
    for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
        g_BattleData.actors[i].idleActionId = g_BattleState.combatant[i].idleActionId;
    }
}

void func_800A345C(void) {
    if (g_BattleActionQueueIndex) {
        BattleRunFrame();
    }
}

static void func_800A3488(s32 arg0) {
    s32 i;

    for (i = 0; i < LEN(g_BattleQueueTargets); i++) {
        BattleQueueTargetEntry* p = &g_BattleQueueTargets[i];
        if (p->targetId == arg0) {
            p->flags &= ~4;
        }
    }
}

static void func_800A34CC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 i = 0;

    for (; i < LEN(g_BattleQueueTargets); i++) {
        BattleQueueTargetEntry* p = &g_BattleQueueTargets[i];
        if (p->targetId != arg0 || p->hurtAnimScript != arg1) {
            continue;
        }
        if (arg3 != 1 || (p->flags & 4)) {
            p->hurtAnimScript = arg2;
        }
    }
}

// Copies the HP and MP of an impact record to a party member's turn work.
void func_800A3534(s32 arg0, s16 index) {
    s32 target;

    if (index >= 0) {
        target = D_800F9F3C[index].targetId;
        if ((u32)target < NUM_PARTY) {
            if (g_BattleState.combatant[target].maxHP >= D_800F9F3C[index].currentHp) {
                g_BattleWork.turn[target].prevHP = D_800F9F3C[index].currentHp;
            }
            if (g_BattleState.combatant[target].maxMP >= D_800F9F3C[index].currentMp) {
                g_BattleWork.turn[target].prevMP = D_800F9F3C[index].currentMp;
            }
        }
    }
}

void SysGzipSetDataBlock(u8* arg0);
u16 SysGzipGetType(void);
u32 SysGzipPackDecompressNextBlock(u8* dst);
void SysLoadUncompressImg(u8* tim);
static s32 BattleRunToResultScreen(void);

// Battle arena: loads the next round's data, writes the party's HP and MP back
// to the savemap, and picks one of the follow-up scenes at random.
s32 func_800A35F8(void) {
    s32 next;
    s32 mask;
    s32 i;
    s32 j;
    s32 kind;
    s32 pick;
    s32 id;
    u8* dst;

    next = 0xFFFF;
    mask = 0;
    for (i = 0; i < 4; i++) {
        if (g_BattleData.activeEncounter.setup.D_8016361C[i] != 0xFFFF) {
            mask |= 1 << i;
        }
    }
    if (mask) {
        func_80014578(9, (void*)0x801C0000, 0);
        SystemCdWaitCallback(BattleRunFrame);
        SysGzipSetDataBlock((u8*)0x801C0000);
        while (1) {
            kind = SysGzipGetType();
            if (kind == 0xFFFF) {
                break;
            }
            dst = (u8*)0x801B0000 + kind * 0x8000;
            SysGzipPackDecompressNextBlock(dst);
            if (kind == 1) {
                SysLoadUncompressImg(dst);
            }
        }
        pick = SysGetLsbNumber(SysSelectRandomBit(mask));
        for (i = 0; i < 3; i++) {
            id = Savemap.partyID[i];
            for (j = 0; j < 9; j++) {
                if (Savemap.party[j].char_id == id) {
                    Savemap.party[j].curHP = g_BattleState.combatant[i].curHP;
                    Savemap.party[j].curMP = g_BattleState.combatant[i].curMP;
                    break;
                }
            }
        }
        g_BattleData.isMultiBattle++;
        if (g_BattleData.isMultiBattle < 8) {
            if (BattleRunToResultScreen()) {
                next = g_BattleData.activeEncounter.setup.D_8016361C[pick];
            } else {
                g_BattleState.cycleFlags |= 4;
            }
        }
    }
    return next;
}

static s32 func_800A37F8(s32 arg0) {
    if (arg0 >= 0) {
        D_800F39E0 = arg0;
        D_800F39E4 = 0;
        return 0;
    }
    return D_800F39E0;
}

static s32 func_800A3828(void) {
    s32 ret = 0;
    if (D_800F39E0 == 3) {
        D_800F39E4 += g_BattleSceneContext.battleSpeed;
    }
    if (g_BattleSceneContext.atbWaitMode == 2) {
        switch (D_800F3896) {
        case 0:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 24:
        case 26:
        case 27:
            ret = 1;
            break;
        }
    }
    ret |= func_800A4A80();
    ret |= (g_BattleState.setupFlags & 3) ? 1 : 0;
    if (D_800F39E4 > 0x4000) {
        ret = 1;
    }
    return ret;
}

extern s32 D_800F39E8;
void BattleAdvanceTimers(void);
void BattleReturnReservedItems(void);
void func_800B0234(void);
static void func_800A4D2C(s32 arg0);

void func_800A38FC(void) {
    const u16 escapePadKeys = PAD_L1 | PAD_R1;
    u16 padKeys = g_Pad0Keys;
    s32 i;

    BattleProcessEventQueue(0);
    D_800F7DE8 |= 1;

    if (!func_800A3828()) {
        D_800F7DE8 &= ~1;

        if (g_BattleSceneContext.escapeCounter1 &&
            g_BattleSceneContext.escapeCounter1 == g_BattleSceneContext.escapeCounter2) {
            if ((padKeys & escapePadKeys) == escapePadKeys) {
                g_BattleSceneContext.pad1E6A++;
            }

            g_BattleSceneContext.pad1E6C++;
            g_BattleSceneContext.escapeSubCounter += g_BattleSceneContext.battleSpeed;

            // Each time the counter exceeds 8192, if L1+R1 were held for more than half the
            // ticks, lower escapeCounter1 (25% chance unless preemptive/side attack)
            if (g_BattleSceneContext.escapeSubCounter > 0x2000) {
                g_BattleSceneContext.escapeSubCounter -= 0x2000;

                if (g_BattleSceneContext.pad1E6C < g_BattleSceneContext.pad1E6A * 2 &&
                    (g_BattleSceneContext.unk1E8C < 0x4000 || g_BattleSceneContext.encounterType == SETUP_PREEMPTIVE ||
                     g_BattleSceneContext.encounterType == SETUP_SIDE_ATTACK)) {
                    g_BattleSceneContext.escapeCounter1--;
                }

                g_BattleSceneContext.pad1E6C = 0;
                g_BattleSceneContext.pad1E6A = 0;
            }
        }

        BattleAdvanceTimers();

        {
            BattleContext* context = (BattleContext*)&g_BattleWork;

            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                BattleTurnWork* turnWork;
                s32 atbIncrement;
                s32 atbGauge;

                // ATB gauges only fill for party members in unitPresentMask, or enemies whose bit in unk15C is set
                if (!((((g_BattleData.unitPresentMask | 0x3F0) & (g_BattleData.unk15C | 7)) >> i) & 1)) {
                    continue;
                }

                turnWork = &context->work.turn[i];
                atbIncrement = (u16)turnWork->atbIncrement;
                atbGauge = turnWork->atbGauge;
                if (atbGauge == 0xFFFF) {
                    continue;
                }

                if (turnWork->limitSpeedFlag & 1) {
                    atbIncrement *= 4;
                }

                if ((BATTLE_CONTEXT_SCENE(context).manipulatedUnitMask >> i) & 1) {
                    atbIncrement = 0;
                }

                atbGauge += atbIncrement;
                if (atbGauge > 0xFFFF) {
                    atbGauge = 0xFFFF;
                }

                turnWork->atbGauge = atbGauge;
                if (atbGauge != 0xFFFF) {
                    continue;
                }

                // A party member with the stateFlags 0x10 bit set will also meet this condition
                if (i >= NUM_PARTY || (g_BattleState.combatant[i].stateFlags & 0x10)) {
                    func_800A4350(i, -1, 0, 0);
                } else if ((BATTLE_CONTEXT_SCENE(context).disabledUnitMask >> i) & 1) {
                    func_800A4350(i, BattleGetBerserkToadAttackTypeId(i), 0, 0);
                } else {
                    func_800A4D2C(i);
                    BATTLE_CONTEXT_SCENE(context).activeUnitCmdMask |= 1 << i;
                }

                turnWork->limitSpeedFlag &= ~1;
                D_800F39E0 |= 2;
            }
        }
    }

    func_800B0234();

    for (i = 0; i < NUM_PARTY; i++) {
        ActiveCharacterData* charData = &g_ActiveCharacters[i];
        s32 targetGauge = g_BattleWork.party[i].limitBarUI;
        s32 curGauge = charData->unk1A >> 8;

        // Automatically fill over time the limit bar gauge with the SETUP_NO_VICTORY_POSE
        // flag. This might be used for the final fight between Cloud and Sephiroth.
        if (g_BattleState.setupFlags & SETUP_NO_VICTORY_POSE) {
            targetGauge = (D_800F39E8 * 255) / g_BattleState.arenaRound;
            if (targetGauge > 255) {
                targetGauge = 255;
            }
        }

        if (curGauge >= targetGauge) {
            continue;
        }

        curGauge += 4;
        if (curGauge > targetGauge) {
            curGauge = targetGauge;
        }

        if (curGauge == 255) {
            BattleEnableLimitToPlayerWithSpeed(i);
            BattleQueueEvent(1, i, 1, 0);
        }

        charData->unk1A = curGauge << 8;
    }

    for (i = 0; i < NUM_PARTY; i++) {
        g_ActiveCharacters[i].atbTimer = g_BattleWork.turn[i].atbGauge;
    }

    BattleReturnReservedItems();
}

static void BattleCopyBattleActionToBattleQueue(BattleActionEntry* action) {
    s32 priorityTier;
    s32 i;

    priorityTier = action->priority;
    for (i = 0; i < LEN(g_BattleSceneContext.actionQueue); i++) {
        if (g_BattleSceneContext.actionQueue[i].priority == 0xFF) {
            action->orderInPriority = g_BattleSceneContext.nextOrderToAssign[priorityTier];
            g_BattleSceneContext.actionQueue[i] = *action;
            g_BattleSceneContext.nextOrderToAssign[priorityTier]++;
            g_BattleSceneContext.pendingActionPriority = priorityTier;
            if (action->priority >= 2) {
                g_BattleState.combatant[action->unitID].stateFlags &= ~COMBATANT_DEFENDING;
                if ((action->actionType & 0x3F) == 0x13) {
                    g_BattleState.combatant[action->unitID].stateFlags |= COMBATANT_DEFENDING;
                }
            }
            return;
        }
    }
}

void BattleAddBattleActionToBattleQueue(s32 unitId, s32 prio, s32 type, s32 index, s32 target) {
    BattleActionEntry battleAction;

    battleAction.unitID = unitId;
    battleAction.priority = prio;
    battleAction.actionType = type;
    battleAction.attackIndex = index;
    battleAction.targetMask = target;
    BattleCopyBattleActionToBattleQueue(&battleAction);
}

extern s32 D_800F39E8;
extern s32 D_80062F60;
static s32 BattleAddMessageToStringBuffer(u8* src, u16* args);
static s32 BattleUnitGetPendingConstTicks(s32 arg0);

// Once per frame: shows the engine error banner, or tracks the escape input,
// drains the queued actions and sets each unit's idle animation and timers.
void func_800A3ED0(void) {
    u16 args[2];
    BattleTurnWork* turn;
    BattleUnit* unit;
    ActiveCharacterData* chr;
    s32 holdEscape;
    s32 mask;
    s32 i;
    s32 bit;
    s32 count;
    s32 id;
    s32 anim;
    s32 status;
    s32 lowHp;
    s32 ticks;

    D_800F39E8++;
    holdEscape = (g_Pad0Keys & 0xC) == 0xC;
    mask = 0;
    if (D_80062F14 >= 0x100) {
        count = D_80062F60++;
        id = (count / 32) % 3 + 0x6E;
        args[0] = D_80062F54;
        args[1] = D_80062F14 & 0xFF;
        BattleBannerSetEncounterString(BattleAddMessageToStringBuffer((u8*)SysGetKernBattleTextPtr(id), args) + 0x100);
        return;
    }
    g_BattleSceneContext.unk1E8C = SysRandomTwoBytes();
    BattleProcessEventQueue(1);
    for (i = 0; i < NUM_PARTY; i++) {
        bit = 1 << i;
        if ((g_BattleState.playerUnitMask & bit) && (u16)g_BattleWork.turn[i].atbIncrement == 0) {
            mask |= bit;
        }
    }
    if (g_BattleState.cycleFlags == 0 && holdEscape) {
        if (!(g_BattleData.flags & 8) && mask != g_BattleState.playerUnitMask && g_BattleData.unk174 < 2) {
            if (g_BattleSceneContext.escapeCounter2 != g_BattleSceneContext.escapeCounter1 &&
                g_BattleSceneContext.escapeCounter1 == 0) {
                g_BattleState.cycleFlags |= 4;
                for (i = 0; i < NUM_PARTY; i++) {
                    g_BattleState.combatant[i].unk16 = 0xD;
                }
            }
            g_BattleSceneContext.escapeCounter2 = g_BattleSceneContext.escapeCounter1;
        } else {
            BattleBannerSetEncounterString(0x36);
        }
    }
    if (g_BattleSceneContext.lucky7777ActionParam != 0) {
        BattleBannerSetEncounterString((s16)g_BattleSceneContext.lucky7777StringID);
        g_BattleSceneContext.lucky7777ActionParam--;
    }
    while (D_800F39D8 != D_800F39DC) {
        BattleCopyBattleActionToBattleQueue((BattleActionEntry*)&D_800F3958[D_800F39D8]);
        D_800F39D8 = (D_800F39D8 + 1) & 0xF;
    }
    for (i = 0; i < NUM_PARTY; i++) {
        chr = &g_ActiveCharacters[i];
        unit = &g_BattleState.combatant[i];
        lowHp = chr->hp * 4;
        lowHp = lowHp < chr->baseHp;
        anim = (u8)unit->unk16;
        status = g_BattleData.actors[i].D_801636C4;
        if (status & 1) {
            anim = 2;
        } else if (g_BattleState.cycleFlags == 0 && anim == 0) {
            if (lowHp || (status & 0x0E20008C)) {
                anim = 1;
            }
            if (holdEscape && !((mask >> i) & 1)) {
                anim = 0xD;
            }
        }
        unit->idleActionId = anim;
    }
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        turn = &g_BattleWork.turn[i];
        ticks = 0xFF;
        if (g_BattleData.actors[i].D_801636C4 & 0x200000) {
            ticks = turn->statusTimers[TIMER_D_SENTENCE];
            if (ticks != 0xFF) {
                ticks -= BattleUnitGetPendingConstTicks(i);
            }
            if (ticks < 0) {
                ticks = 0;
            }
        }
        g_BattleData.actors[i].D_801636BA = ticks;
        ticks = 0xFF;
        if (g_BattleData.actors[i].D_801636C4 & 0x2000) {
            ticks = turn->statusTimers[TIMER_SLOW_NUMB] - BattleUnitGetPendingConstTicks(i);
            if (ticks < 0) {
                ticks = 0;
            }
        }
        g_BattleData.actors[i].D_801636BB = ticks;
    }
    for (i = 0; i < NUM_PARTY; i++) {
        g_BattleData.actors[i].idleActionId = g_BattleState.combatant[i].idleActionId;
    }
}

static void func_800A4D88(s32 arg0);
static void BattleAddUnitReservedItem(s16 arg0, s16 arg1);
static s32 BattleGetManipulatorIdByEnemyUnitId(s32 enemyId);
void func_800A4350(s16 actorId, s16 cmdIndex, s16 attackIndex, u16 targetMask) {
    QueuedAction* entry;

    if (D_800F39D8 == ((D_800F39DC + 1) & 0xF)) {
        return;
    }

    entry = &D_800F3958[D_800F39DC];
    entry->priority = (cmdIndex == CMD_LIMIT) ? 5 : 6;
    entry->actorId = actorId;
    entry->cmdIndex = cmdIndex;
    entry->attackIndex = attackIndex;
    entry->targetMask = targetMask;

    // The three inventory-consuming commands all get this extra call --
    // compiles to retail's exact branch shape only as a switch (GCC's
    // binary-search lowering for these 3 sparse case values: pivot on
    // CMD_THROW, then a cmdIndex<9 range split between CMD_ITEM and
    // CMD_W_ITEM), not as a flat "||" chain.
    switch (cmdIndex) {
    case CMD_THROW:
    case CMD_ITEM:
    case CMD_W_ITEM:
        BattleAddUnitReservedItem(actorId, attackIndex);
        break;
    }

    func_800A4D88(BattleGetManipulatorIdByEnemyUnitId(actorId));
    g_BattleSceneContext.activeUnitCmdMask &= ~(1 << actorId);
    g_BattleSceneContext.turnReadyUnitMask |= 1 << actorId;
    D_800F39DC = (D_800F39DC + 1) & 0xF;
}

void BattleInitTurnWorkHPMP(void) {
    s32 i;

    for (i = 0; i < LEN(g_BattleWork.turn); i++) {
        g_BattleWork.turn[i].prevHP = g_BattleState.combatant[i].curHP;
        g_BattleWork.turn[i].prevMP = g_BattleState.combatant[i].curMP;
    }
}

// Manipulate redirect: if enemyId (an enemy id) is currently manipulated
// (manipulatedUnitMask bit), return the party slot whose g_BattleWork.party[].unk6 is
// tracking it in place of enemyId; otherwise enemyId passes through unchanged.
static s32 BattleGetManipulatorIdByEnemyUnitId(s32 enemyId) {
    s32 i;

    if (enemyId < START_ENEMY) {
        goto end;
    }
    if (!((g_BattleSceneContext.manipulatedUnitMask >> enemyId) & 1)) {
        goto end;
    }
    for (i = 0; i < LEN(g_BattleWork.party); i++) {
        if (g_BattleWork.party[i].unk6 == enemyId) {
            enemyId = i;
            goto end;
        }
    }
end:
    return enemyId;
}

void BattleUpdateUnitMasks(void) {
    u16 var_t3 = 0;
    s16 coveredEnemies = 0;
    u16 var_s1 = 0;
    u16 petrifiedActors = 0;
    u16 downedActors = 0;
    s32 frontCoverFlags;
    s32 enemyFrontRow;
    s32 i;
    s32 j;
    s32 k;
    s32 actorMask;
    u16 enemyMask;
    u32 stateFlags;
    s32 status;
    u16 row;

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        actorMask = 1 << i;
        stateFlags = g_BattleState.combatant[i].stateFlags;
        status = g_BattleState.combatant[i].status;

        if (stateFlags & 8) {
            var_t3 |= actorMask;
        }
        if (stateFlags & 0x10) {
            var_s1 |= actorMask;
        }
        if (status & STATUS_PETRIFY) {
            petrifiedActors |= actorMask;
        }
        if (status & STATUS_DEATH) {
            downedActors |= actorMask;
        }
        if (status & STATUS_IMPRISONED &&
            (g_BattleSceneContext.imprisonedType == 0 || g_BattleSceneContext.imprisonedType == 3)) {
            downedActors |= actorMask;
        }
    }

    enemyFrontRow = 0xFFFF; // This was probably defined as a constant somewhere (eg: INVALID_INDEX)
    g_BattleSceneContext.petrifiedMask = petrifiedActors;
    g_BattleData.unk14C = var_t3;
    g_BattleData.unk15C = var_s1;
    g_BattleData.downedActors = downedActors;

    for (j = 0; j < NUM_ENEMY; j++) {
        frontCoverFlags = 0;
        enemyMask = 1 << j + START_ENEMY;
        if (var_t3 & enemyMask) {
            row = g_BattleState.combatant[j + START_ENEMY].formationRow;
            g_BattleState.combatant[j + START_ENEMY].stateFlags &= ~0x840;
            for (k = 0; k < NUM_ENEMY; k++) {
                if (((var_t3 >> (k + START_ENEMY)) & 1) &&
                    g_BattleState.combatant[k + START_ENEMY].formationRow < row) {
                    frontCoverFlags |= g_BattleData.activeEncounter.formation[k].coverFlags;
                }
            }

            if (g_BattleData.activeEncounter.formation[j].coverFlags & frontCoverFlags) {
                coveredEnemies |= enemyMask;
                g_BattleState.combatant[j + START_ENEMY].stateFlags |= 0x800;
            }

            if (row < enemyFrontRow) {
                enemyFrontRow = row;
            }
        }
    }

    for (i = 0; i < NUM_ENEMY; i++) {
        if ((var_t3 >> (i + START_ENEMY)) & 1 &&
            g_BattleState.combatant[i + START_ENEMY].formationRow != enemyFrontRow) {
            g_BattleState.combatant[i + START_ENEMY].stateFlags |= 0x40;
        }
    }

    g_BattleData.unk150 = var_t3 ^ coveredEnemies;
    g_BattleData.unk152 = var_t3;
    actorMask = g_BattleState.presentMask & ((~downedActors & 0xF) | ((var_s1 | var_t3) & 0x3F0));
    g_BattleData.unitPresentMask = actorMask;

    if (g_BattleSceneContext.encounterType == SETUP_PINCER) {
        actorMask &= 0x3F0;
        // Odd loop, looks like it indexes out of bounds at first glance but checks
        // [0] and [2]; i represents the index of the first zone without an actor
        for (i = 0; i < 2; i++) {
            if (!(actorMask & g_BattleData.unitZoneMask[i * 2])) {
                break;
            }
        }
        g_BattleData.unk174 = i;
    }
}

void func_800A4844(s32 arg0) {
    s32 var_v0 = arg0 ? 3 : 1;
    D_800F39EC = var_v0;
}

static s32 BattleRunToResultScreen(void) {
    s32 ret;
    s32 i;

    ret = 0;
    D_800F39EC = 0;
    g_BattleState.setupFlags |= 2;
    for (i = 0; i < NUM_PARTY; i++) {
        BattleQueueEvent(0, i, 4, 0);
    }
    for (i = 0; i < 4; i++) {
        BattleRunFrame();
    }
    D_800F3896 = 0x1C;
    BattleMenuWidgetOpen(-1, -1, 0x1C);
    while (D_800F39EC == 0) {
        BattleRunFrame();
    }
    if (D_800F39EC & 2) {
        func_800E60F8();
        ret = 1;
    }
    return ret;
}

s32 BattleRunEscapeSequence(void) {
    s32 ret;
    s32 i;

    ret = 0;
    D_800F39EC = 0;
    g_BattleState.setupFlags |= 2;
    for (i = 0; i < NUM_PARTY; i++) {
        BattleQueueEvent(0, i, 4, 0);
    }
    for (i = 0; i < 4; i++) {
        BattleRunFrame();
    }
    D_800F3896 = 9;
    BattleMenuWidgetOpen(-1, -1, 9);
    while (D_800F39EC == 0) {
        BattleRunFrame();
    }
    g_BattleState.setupFlags &= ~2;
    for (i = 0; i < NUM_PARTY; i++) {
        BattleQueueEvent(0, i, 6, 0);
    }
    if (D_800F39EC & 2) {
        ret = 1;
    }
    return ret;
}

static s32 func_800A4A80(void) {
    s32 ret;

    ret = 1;
    if (D_80163C7C > 3 && D_80163C7C < 6 && !(D_800F9DA4 & 1)) {
        if (D_800FAFDC) {
            ret = 1;
        } else {
            ret = 0;
        }
    }
    return ret;
}

void func_800A4ACC(s16 arg0, u16 arg1) { SysGiveApToEquippedMateria(arg0, arg1); }

// opcode 0x14 handler (g_BattleCmdOpcodeJmpTbl[0x14]): spins on BattleQueue1Execute() until
// status bit D_800F9DA4 & 2 clears. Not itself a damage dealer -- injecting
// cmdIndex 0x23 (single-opcode sequence: just this one) produced ~3.1%
// max-HP damage, but BattleQueue1Execute (still nonmatching, battle1 overlay) is
// just a generic drainer for the g_BattleActionQueue event queue (HP-counter ticks,
// status-icon show/hide, sound cues -- see its own comment in battle1.c),
// gated one-per-frame on D_800F7DE4 which BattleUpdateRender sets. So this
// opcode is "wait for already-queued visual/counter effects to finish",
// not the source of the damage -- whatever queues an HP-tick entry into
// g_BattleActionQueue before this opcode runs is the real damage source, still
// untraced
void BattleQueue1Execute();
void BattleActionType14(void) {
    while (D_800F9DA4 & 2) {
        BattleQueue1Execute();
    }
}

u8 func_800A4B3C(s32 index, s32 arg1) {
    if (arg1 != -1) {
        g_BattleModels[index].boneIndices[0] = arg1;
    }
    return g_BattleModels[index].boneIndices[0];
}

static void func_800A4B9C(void) {}

void BattleInitCharCmdState(s32 slot) {
    D_800F39F0[slot] = g_ActiveCharacters[slot].commandMenu[0];
    D_800F3A04[slot] = D_800F39F0[slot];
    D_800F3A04[slot].id = CMD_ATTACK;
    D_800F3A04[slot].initialCursorAction = (g_BattleWork.turn[slot].turnFlags & 2) ? 0 : 7;
    D_800F3A04[slot].targetFlags = g_BattleWork.setup[slot].targetFlags;
}

s32 BattleGetBerserkToadAttackTypeId(s32 arg0) { return D_800F39F0[arg0].id; }

static s32 BattleGetManipIdByPlayerUnitId(s32 arg0) {
    s32 temp_v1;

    if (arg0 < NUM_PARTY) {
        temp_v1 = g_BattleWork.party[arg0].unk6;
        if ((temp_v1 >= START_ENEMY) && ((g_BattleSceneContext.manipulatedUnitMask >> temp_v1) & 1)) {
            arg0 = temp_v1;
        }
    }
    return arg0;
}

static void func_800A4D2C(s32 arg0) {
    u32 i;

    if (g_BattleState.cycleFlags) {
        return;
    }
    for (i = 0; i < LEN(D_800E7A48); i++) {
        if (D_800E7A48[i] == arg0) {
            return;
        }
        if (D_800E7A48[i] == 0xFF) {
            D_800E7A48[i] = arg0;
            return;
        }
    }
}

static void func_800A4D88(s32 arg0) {
    u32 i;

    for (i = 0; i < LEN(D_800E7A48); i++) {
        if (D_800E7A48[i] == arg0) {
            for (; i < LEN(D_800E7A48) - 1; i++) {
                D_800E7A48[i] = D_800E7A48[i + 1];
                if (D_800E7A48[i] == 0xFF) {
                    break;
                }
            }
            return;
        }
    }
}

s16 func_800A4E00(void) {
    s32 arg;
    s32 result;

    result = -1;
    arg = D_800E7A48[0] & 0xFF;
    if (arg != 0xFF) {
        arg = -1;
        result = BattleGetManipIdByPlayerUnitId(D_800E7A48[0]);
    }
    return result;
}

void func_800A4E40(void) {
    u8 temp_s0;

    temp_s0 = D_800E7A48[0];
    if (temp_s0 != 0xFF) {
        func_800A4D88(temp_s0);
        func_800A4D2C(temp_s0);
    }
}

void BattleEnableLimitToPlayerWithSpeed(s32 index) {
    if (g_BattleWork.party[index].limitLevel != 0xFF) {
        g_BattleData.limitReadyMask |= (1 << index);
        g_BattleWork.turn[index].limitSpeedFlag |= 1;
        g_BattleWork.turn[index].hasLimitBreak |= 1;
    }
}

static void BattleEnableLimitToPlayerWithoutSpeed(s32 turnIdx) {
    g_BattleWork.turn[turnIdx].limitSpeedFlag &= ~1;
    g_BattleWork.turn[turnIdx].hasLimitBreak |= 1;
}

void func_800A5250(s32 actor, u32 status);
s32 func_800A50E0(s32 actor, s32 status, s32 start, s32 count);
// Clears one pending refresh bit of a party member's command menu and runs
// that refresh: 0 the command list, 1 the spells, 2 the summons, 3 the enemy
// skills. Bits 5 to 7 mark a magic section with nothing selectable.
void func_800A4F60(s32 actor, s32 section) {
    s32 flags;
    s32 status;

    if (actor < NUM_PARTY) {
        flags = g_BattleWork.turn[actor].hasLimitBreak;
        if ((flags >> section) & 1) {
            status = g_BattleData.actors[actor].D_801636C0;
            flags &= ~(1 << section);
            g_BattleWork.turn[actor].hasLimitBreak = flags;
            switch (section) {
            case 0:
                func_800A5250(actor, status);
                break;
            case 1:
                g_BattleWork.turn[actor].hasLimitBreak = flags & ~0x20;
                if (func_800A50E0(actor, status, 0, 0x38)) {
                    g_BattleWork.turn[actor].hasLimitBreak |= 0x20;
                }
                break;
            case 2:
                g_BattleWork.turn[actor].hasLimitBreak = flags & ~0x40;
                if (func_800A50E0(actor, status, 0x38, 0x10)) {
                    g_BattleWork.turn[actor].hasLimitBreak |= 0x40;
                }
                break;
            case 3:
                g_BattleWork.turn[actor].hasLimitBreak = flags & ~0x80;
                if (func_800A50E0(actor, status, 0x48, 0x18)) {
                    g_BattleWork.turn[actor].hasLimitBreak |= 0x80;
                }
                break;
            }
        }
    }
}

// Refreshes the target and menu flags of one section of an actor's magic list
// (count entries from start). An entry is selectable when the actor has the MP,
// has uses left, and is not silenced; a toad may cast only spell 10. Returns 1
// when no entry of the section is selectable.
s32 func_800A50E0(s32 actor, s32 status, s32 start, s32 count) {
    MagicRecord* list;
    s32 allDisabled;
    s32 notSilenced;
    s32 notToad;
    s32 mp;
    s32 i;
    s32 flags;
    s32 index;
    s32 targetFlags;
    s32 blocked;

    allDisabled = 1;
    notSilenced = !(status & 0x80);
    notToad = !(status & 0x800);
    mp = g_BattleWork.turn[actor].prevMP;
    list = &g_ActiveCharacters[actor].enabledMagic[start];
    for (i = 0; i < count; i++) {
        flags = 2;
        if (list[i].id != 0xFF) {
            index = list[i].id + start;
            targetFlags = D_800708C4[index].targetFlags;
            blocked = 0;
            if (index < 0x38) {
                if (targetFlags & 8) {
                    if (list[i].quadraAttacksLeft == 0 && list[i].allAttacksLeft == 0) {
                        targetFlags &= 0xF3;
                    }
                    if (targetFlags & 8) {
                        flags |= 0x10;
                    }
                }
                if (list[i].allAttacksLeft != 0) {
                    flags |= 0x10;
                    targetFlags &= ~8;
                    targetFlags |= 4;
                }
            } else if (index < 0x48) {
                if (list[i].quadraAttacksLeft == 0) {
                    blocked = 1;
                }
            }
            list[i].targetFlags = targetFlags;
            if (mp >= list[i].mpCost && !blocked && notSilenced && (notToad || index == 10)) {
                flags &= ~2;
                allDisabled = 0;
            }
        }
        list[i].menuflags = flags;
    }
    return allDisabled;
}

extern u8 g_BattleStartFXFlags;

// Refreshes the command list of a party member: the first command becomes
// Limit when a limit is ready, and each command gets its disabled flag (2).
// status bit 11 limits the usable commands to Magic, Item, W-Magic and W-Item.
void func_800A5250(s32 actor, u32 status) {
    ActiveCharCommandMenu* menu;
    s32 restricted;
    s32 id;
    s32 flags;
    s32 i;

    restricted = status >> 11;
    restricted &= 1;
    menu = g_ActiveCharacters[actor].commandMenu;
    menu[0].unk4 = 0;
    if (((g_BattleData.limitReadyMask >> actor) & 1) && !restricted || g_BattleState.setupFlags & 8) {
        menu[0].id = CMD_LIMIT;
        menu[0].initialCursorAction = D_800707C4[CMD_LIMIT].initialCursorAction;
        menu[0].targetFlags = D_800707C4[CMD_LIMIT].targetFlags;
        menu[0].materiaEffectFlags = 0;
    } else if (menu[0].allCount && !restricted) {
        menu[0].id = D_800F39F0[actor].id;
        menu[0].initialCursorAction = D_800F39F0[actor].initialCursorAction;
        menu[0].targetFlags = D_800F39F0[actor].targetFlags;
        menu[0].materiaEffectFlags = D_800F39F0[actor].materiaEffectFlags;
    } else {
        menu[0].id = D_800F3A04[actor].id;
        menu[0].initialCursorAction = D_800F3A04[actor].initialCursorAction;
        menu[0].targetFlags = D_800F3A04[actor].targetFlags;
        menu[0].materiaEffectFlags = D_800F3A04[actor].materiaEffectFlags;
    }
    for (i = 1; i < 16; i++) {
        id = menu[i].id;
        if (id == 0xFF) {
            continue;
        }
        flags = menu[i].unk4;
        flags &= ~0x12;
        switch (id) {
        case CMD_MAGIC:
        case CMD_W_MAGIC:
            func_800A4F60(actor, 1);
            if (g_BattleWork.turn[actor].hasLimitBreak & 0x20) {
                flags |= 2;
            }
            break;
        case CMD_SUMMON:
        case CMD_W_SUMMON:
            func_800A4F60(actor, 2);
            if (g_BattleWork.turn[actor].hasLimitBreak & 0x40) {
                flags |= 2;
            }
            break;
        case CMD_ENEMY_SKILL:
            func_800A4F60(actor, 3);
            if (g_BattleWork.turn[actor].hasLimitBreak & 0x80) {
                flags |= 2;
            }
            break;
        case CMD_ITEM:
        case CMD_W_ITEM:
            if (g_BattleStartFXFlags & 0x20) {
                flags |= 2;
            }
            break;
        case CMD_STEAL:
        case CMD_MELEE_ATTACK:
            if (!menu[i].allCount) {
                menu[i].initialCursorAction = 7;
            }
            break;
        }
        if (restricted) {
            switch (id) {
            case CMD_MAGIC:
            case CMD_ITEM:
            case CMD_W_MAGIC:
            case CMD_W_ITEM:
                break;
            default:
                flags |= 2;
                break;
            }
        }
        if (menu[i].targetFlags & 8 && !menu[i].allCount) {
            menu[i].targetFlags &= ~0xC;
        }
        if ((menu[i].targetFlags & 0xC) == 0xC) {
            flags |= 0x10;
        }
        menu[i].unk4 = flags;
    }
}

static void func_800A555C(s32 charIdx, s32 magicId) {
    MagicRecord* magic;
    u16 mpCost;

    magic = &g_ActiveCharacters[charIdx].enabledMagic[magicId];

    magic->menuflags = 2;
    magic->targetFlags = D_800708C4[magicId].targetFlags;
    magic->mpCost = D_800708C4[magicId].mpCost;
    magic->id = magicId - 0x48;
}

typedef struct {
    s16 a;
    s16 b;
} Unk800F3A40;

extern Unk800F3A40 D_800F3A40[16];

void BattleResetReservedItems(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        D_800F3A40[i].a = -1;
        D_800F3A40[i].b = -1;
    }
}

static void BattleRemoveUnitReservedItem(s16 arg0, s16 arg1) {
    s32 i;

    for (i = 0; i < LEN(D_800F3A40); i++) {
        if (D_800F3A40[i].a == arg0 && D_800F3A40[i].b == arg1) {
            D_800F3A40[i].a = -1;
            D_800F3A40[i].b = -1;
            return;
        }
    }
}

static void BattleAddUnitReservedItem(s16 arg0, s16 arg1) {
    s32 i;

    for (i = 0; i < LEN(D_800F3A40); i++) {
        if (D_800F3A40[i].b == -1) {
            D_800F3A40[i].a = arg0;
            D_800F3A40[i].b = arg1;
            return;
        }
    }
}

// finds the free-list slot (D_800F3A40, see BattleResetReservedItems/55F4/5660) whose
// `.b` matches arg0, and moves it into the D_800F3A20 ring buffer (write
// index D_800F3A1C, wraps at 16) before clearing the slot.
void BattleReqReturnReservedItems(s16 arg0) {
    s32 i;
    s16 entry;
    s32 nextIdx;
    s16* dst;

    for (i = 0; i < LEN(D_800F3A40); i++) {
        entry = D_800F3A40[i].b;
        if ((entry != -1) && (D_800F3A40[i].a == arg0)) {
            nextIdx = D_800F3A1C + 1;
            dst = &D_800F3A20[D_800F3A1C];
            D_800F3A1C = nextIdx;
            *dst = entry;
            D_800F3A1C = nextIdx & 0xF;
            D_800F3A40[i].a = -1;
            D_800F3A40[i].b = -1;
        }
    }
}

extern s32 D_800F3A18; // read index into D_800F3A20

// Drains the D_800F3A20 ring: each id goes back into the battle item list,
// into its own slot when one exists, or into the first free slot with the
// target and restriction flags of its kernel record.
void BattleReturnReservedItems(void) {
    s32 unused[2];
    BattleItemEntry* entry;
    BattleItemEntry* slot;
    s32 freeSlot;
    s32 rows;
    s32 i;
    s32 id;
    s16 item;

    while (D_800F3A1C != D_800F3A18) {
        freeSlot = -1;
        id = D_800F3A20[D_800F3A18];
        D_800F3A18++;
        item = id;
        if (id < 0x180) {
            rows = 0;
            for (i = 0; i < 0x140; i++) {
                slot = &D_801671B8[i];
                if (slot->id == id) {
                    if (slot->count < 99) {
                        slot->count++;
                    }
                    break;
                }
                if (slot->id == 0xFFFF && freeSlot == -1) {
                    freeSlot = i;
                }
            }
            if (i == 0x140 && freeSlot != -1) {
                entry = &D_801671B8[freeSlot];
                entry->count = 1;
                entry->targetFlags = 3;
                entry->id = item;
                if (item < 0x80) {
                    entry->targetFlags = D_800722CC[item].targetFlags;
                    entry->unk4 = D_800722CC[item].cameraMultiID;
                } else if (item < 0x100) {
                    entry->targetFlags = g_WeaponTable[item - 0x80].targetFlags;
                    entry->unk4 = g_WeaponTable[item - 0x80].restrictionMask;
                } else if (item < 0x120) {
                    entry->unk4 = g_ArmorTable[item - 0x100].restrictionMask;
                } else if (item < 0x140) {
                    entry->unk4 = g_AccessoryTable[item - 0x120].restrictionMask;
                }
                rows = (freeSlot + 1) / 2;
                entry->unk4 &= 0xB;
            }
            D_80166F75 = 0xFF;
            if (D_80166F74 < rows) {
                D_80166F74 = rows;
            }
        }
        D_800F3A18 &= 0xF;
    }
}

// 0xFFFF when nothing is throwable, or the pick falls outside the range
static s32 BattlePickRandomThrowItem(void) {
    u16 list[320];
    s32 n;
    s32 i;
    s32 ret;
    s32 pick;
    s32 id;
    s32 flags;

    ret = 0xFFFF;
    n = 0;
    for (i = 0; i < 320; i++) {
        id = D_801671B8[i].id;
        flags = D_801671B8[i].unk4;
        if (id != 0xFFFF && !(flags & 9)) {
            list[n] = id;
            n++;
        }
    }
    if (n != 0) {
        pick = list[SysGetRandomByteRange(n)];
        if (pick >= 0x80 && pick < 0x100) {
            BattleQueueEvent(0, 0, 0x10, pick);
            ret = pick;
        }
    }
    return ret;
}

static s32 BattleGetRndMasterCommand(s32 _) {
    static const u8 masterCommands[] = {
        CMD_STEAL, CMD_SENSE, CMD_THROW, CMD_MORPH, CMD_DEATHBLOW, CMD_MANIPULATE, CMD_MIME};
    return masterCommands[SysGetRandomByteRange(LEN(masterCommands))];
}

static s32 BattleGetRndMasterMagic(s32 _) {
    return SysGetRandomByteRange(NUM_MAGICS - 2); // Ignore last two magic entries, they are empty
}

static s32 BattleGetRndMasterSummon(s32 _) { return SysGetRandomByteRange(NUM_SUMMONS) + NUM_MAGICS; }

s32 (* const g_BattleRndMasterJmpTbl[])(s32) = {
    BattleGetRndMasterCommand,
    BattleGetRndMasterMagic,
    BattleGetRndMasterSummon,
};

// 0xFF: the id passed in is used as the command itself
const u8 g_BattleAutoActionKindTable[] = {CMD_MAGIC, 0xFF, CMD_ATTACK};

// Updates the auto battle action based on the kind and returns the targetFlags
u8 BattleGetRndAutoBattleAction(s32 arg0, s32 kind, s32 actionId, BattleAutoAction* autoAction) {
    u8 targetFlags;

    autoAction->cmdIndex = g_BattleAutoActionKindTable[kind];
    autoAction->attackIndex = -1;

    targetFlags = (TARGET_ENABLE_SELECTION | TARGET_START_ENEMY_ROW);
    if (autoAction->cmdIndex != CMD_ATTACK) {
        autoAction->attackIndex = actionId;

        // Values of 0xFD, 0xFE, and 0xFF seem to be reserved for "pick a random command/magic/summon"
        if (actionId >= 0xFD) {
            autoAction->attackIndex = g_BattleRndMasterJmpTbl[actionId - 0xFD](arg0);
        }

        if (autoAction->cmdIndex == CMD_MAGIC) {
            // If the action index is out of the magic range, switch to a summon instead
            targetFlags = D_800708C4[autoAction->attackIndex].targetFlags;
            if (autoAction->attackIndex >= NUM_MAGICS) {
                autoAction->cmdIndex = CMD_SUMMON;
                autoAction->attackIndex -= NUM_MAGICS;
            }
        } else {
            autoAction->cmdIndex = autoAction->attackIndex;
            autoAction->attackIndex = -1;
            targetFlags = D_800707C4[autoAction->cmdIndex].targetFlags;
        }
    }
    return targetFlags;
}

// Unreferenced byte between g_BattleAutoActionKindTable above and D_800A0290; owner unknown
const u8 D_800A028F = 0x86;

void BattleAddAutoBattleActionByChance(s32 arg0, s32 mode) {
    ActiveCharEnabledCounter* counters;
    BattleAutoAction autoAction;
    s32 chance;
    s32 target;
    s32 priority;
    s32 i;
    s32 kind;

    const s32 inactionStatuses = STATUS_SLEEP | STATUS_CONFU | STATUS_STOP | STATUS_FROG | STATUS_PETRIFY |
                                 STATUS_BERSERK | STATUS_PARALYSIS | STATUS_IMPRISONED;

    if (mode != 0 && (g_BattleState.combatant[arg0].status & inactionStatuses)) {
        return;
    }
    if (arg0 >= NUM_PARTY) {
        return;
    }
    if (g_BattleState.combatant[arg0].stateFlags & 0x10) {
        return;
    }

    if (!(g_BattleState.combatant[arg0].stateFlags & 0x10)) {
        ActiveCharEnabledCounter* counters = g_ActiveCharacters[arg0].enabledCounters;
        for (i = 0; i < LEN(g_ActiveCharacters[arg0].enabledCounters); i++) {
            // Takes the mode and turns it into an offset (1, 4, 7) which suggests
            // there are three "groups" of counter types depending on the mode
            s32 counterGroupStart = mode * LEN(g_BattleAutoActionKindTable) + 1;
            for (kind = 0; kind < LEN(g_BattleAutoActionKindTable); kind++) {
                if (counters[i].counterType != counterGroupStart + kind) {
                    continue;
                }

                chance = counters[i].materiaAttribute;
                if (!chance) {
                    continue;
                }

                if (mode == 0) {
                    chance = 100;
                    counters[i].materiaAttribute--;
                }

                if (SysGetRandomByteRange(100) >= chance) {
                    continue;
                }

                if (BattleGetRndAutoBattleAction(arg0, kind, counters[i].battleCommand, &autoAction) &
                    TARGET_START_ENEMY_ROW) {
                    target = g_BattleState.combatant[arg0].attackerMask;
                } else {
                    target = 1 << arg0;
                }

                switch (mode) {
                case 0:
                    priority = 0;
                    target &= 0xF; // Party side only
                    break;
                case 1:
                    priority = 1;
                    g_BattleWork.turn[arg0].turnFlags |= 4;
                    target = 0;
                    break;
                case 2:
                    priority = 1;
                    break;
                }

                BattleAddBattleActionToBattleQueue(arg0, priority, autoAction.cmdIndex, autoAction.attackIndex, target);
            }
        }
    }
}

s32 BattleCopyMessageWithArgs(u8* dst, const u8* src, const u16* args) {
    s32 len = 0;
    u8 value;

    while (1) {
        value = *src++;
        len++;
        *dst++ = value;

        if (value == 0xFF) {
            break;
        }

        // The byte after F9 is copied through without being checked for some reason
        if (value == 0xF9) {
            *dst++ = *src++;
            len++;
        } else if (value >= BATTLE_MSG_ARG_START && value <= BATTLE_MSG_ARG_END) { // expanded by SysExpandBattleString
            u8 curr = *src++;
            u8 next = *src++;

            // Fill in the placeholder bytes with real data from args
            if (curr == 0xFF && next == 0xFF) {
                u16 arg = *args++;
                curr = arg >> 8;
                next = arg;
            }

            *dst++ = curr;
            *dst++ = next;
            len += 2;
        }
    }
    return len;
}

// Prepares a battle message with args, stores it in the string buffer, and
// returns the slot index. Some callers add 0x100 to make a string ID
static s32 BattleAddMessageToStringBuffer(u8* src, u16* args) {
    u8 buf[0x100];
    s32 len;
    s32 slot;
    s32 i;

    len = BattleCopyMessageWithArgs(buf, src, args);
    if (D_800F4300 + len > 0x800) {
        D_800F4300 = 0;
    }
    slot = D_800F4304++;
    D_800F4280[slot] = D_800F4300;
    D_800F4304 &= 0x3F;
    for (i = 0; i < len; i++) {
        D_800F3A80[D_800F4300 + i] = buf[i];
    }
    D_800F4300 += len;
    return slot;
}

s8* BattleGetStringPtrFromStringBuffer(s32 arg0) { return &D_800F3A80[D_800F4280[arg0]]; }

static s32 GetEnemyAiScriptOffs(u16* arg0, s32 arg1, s32 arg2) {
    s32 var_v1 = 0;
    u16* temp_a0;

    if (arg1 != -1) {
        arg1 = arg0[arg1];
        if (arg1 != 0xFFFF) {
            temp_a0 = arg0 + (arg1 >> 1);
            arg1 = temp_a0[arg2];
            if (arg1 != 0xFFFF) {
                var_v1 = (s32)temp_a0 + arg1;
            }
        }
    }
    return var_v1;
}

extern u16 D_80082884[];

void BattleOpcodeCycle(s32 actorId, s32 script, s32 presetIdx);

// scriptType 0 is run when the battle starts (see BattleInitPartyScripts/BattleInitEnemyAI)
// scriptType 1 is run when a unit runs its own logic under normal conditions (see BattleBattleActionQueueExecute)
// scriptType 3 is run when a unit is KO'd (see func_800A6278)
// priority is the queue tier for actions the script queues: main runs at 2, KO and battle start at 0
void BattleRunUnitScript(s32 actorId, s32 scriptType, s32 priority) {
    s32 scriptOffset = 0;
    s32 presetIdx = -1;
    s32 remapped;
    s32 i;
    struct {
        u8 rowFlags;
        u8 idleActionId; // captured but never compared back below
        u8 hurtActionId;
        u8 unk3;
        u8 unk4;
    } snapshot[NUM_BATTLE_ACTOR];

    g_BattleSceneContext.activeScriptMask |= 1 << scriptType;

    if (actorId >= START_ENEMY) {
        s32 enemySlot = actorId - START_ENEMY;
        scriptOffset = GetEnemyAiScriptOffs(&g_BattleSceneContext.activeScriptMask - 0x80C,
                                            g_BattleData.activeEncounter.formation[enemySlot].enemyID, scriptType);
    } else if (actorId < NUM_PARTY) {
        presetIdx = g_BattleData.actors[actorId].charId;
        if (presetIdx != -1) {
            remapped = D_800E7A58[presetIdx];
            if (remapped != 0xFF) {
                presetIdx = remapped;
            }
        }
        scriptOffset = GetEnemyAiScriptOffs(D_80082884, presetIdx, scriptType);
    }

    if (scriptOffset) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            snapshot[i].rowFlags = g_BattleState.combatant[i].rowFlags;
            snapshot[i].idleActionId = g_BattleState.combatant[i].idleActionId;
            snapshot[i].hurtActionId = g_BattleState.combatant[i].hurtActionId;
        }
        BattleInitScriptContext(actorId, priority);
        BattleOpcodeCycle(actorId, scriptOffset, presetIdx);
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if (snapshot[i].rowFlags != g_BattleState.combatant[i].rowFlags) {
                func_800A31A0(i, 4, g_BattleState.combatant[i].rowFlags, 0x10);
            }
            if (snapshot[i].hurtActionId != g_BattleState.combatant[i].hurtActionId) {
                func_800A34CC(i, snapshot[i].hurtActionId, g_BattleState.combatant[i].hurtActionId, 0);
            }
        }
    }
}

void BattleExecFormationAIScripts(void) {
    s32 scriptOffset;
    s32 i;

    BattleInitScriptContext(-1, 0);
    for (i = 0; i < 8; i++) {
        if ((g_BattleSceneContext.activeScriptMask >> i) & 1) {
            g_BattleSceneContext.activeScriptMask &= ~(1 << i);
            scriptOffset =
                GetEnemyAiScriptOffs(g_BattleSceneContext.formationAI.scriptOffsets, g_BattleState.sceneID & 3, i);
            if (scriptOffset != 0) {
                BattleOpcodeCycle(3, scriptOffset, -1);
            }
        }
    }
}

// Seems to be a KO handler when a unit is killed on the battlefield
// arg0 is the killer, arg1 is the victim, arg2: 1 from BattleProcessTimers, 0 from BattleCmdScriptDispatch
void func_800A6278(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_s3;
    u8 nextAssignedOrder;

    var_s3 = 0;
    if (arg1 >= START_ENEMY) {
        // Enemy's kill not already counted
        if (!(g_BattleWork.turn[arg1].turnFlags & 0x20)) {
            g_BattleWork.turn[arg1].turnFlags |= 0x20;
            if (arg0 < NUM_PARTY) {
                g_BattleWork.party[arg0].killCount++;
            }
        }
    }

    if (!(g_BattleState.combatant[arg1].stateFlags & 0x2000)) {
        nextAssignedOrder = g_BattleSceneContext.nextOrderToAssign[0];
        g_BattleState.combatant[arg1].stateFlags |= 0x2000;

        if (arg0 >= START_ENEMY) {
            BattleAddAutoBattleActionByChance(arg1, 0);
        }

        if (arg0 != arg1) {
            g_BattleState.combatant[arg1].attackerMask = 1 << arg0;
        } else {
            g_BattleState.combatant[arg1].attackerMask = 0;
        }

        BattleRunUnitScript(arg1, 3, 0);

        // Queue action only if the above script queued something at tier 0 or arg2 is set
        if ((g_BattleSceneContext.nextOrderToAssign[0] != nextAssignedOrder) || (arg2 != 0)) {
            if (!(g_BattleState.combatant[arg1].stateFlags & 0x1000)) {
                g_BattleState.scriptOpponentNonPetrifiedMask = 1 << arg1;
                BattleQueueOpcodeAction(arg1, 0x25, 0);
            }
            var_s3 = 1;
        }
    }
    if (g_BattleState.combatant[arg1].stateFlags & 0x1000) {
        var_s3 = 1;
    }

    if (var_s3 != 0 && arg2 == 0) {
        func_800A3488(arg1);
    }
}

static void func_800A64A0(s32 arg0, s32 arg1) { D_800E7A58[arg0] = arg1; }

static u16 BattleGetItemFromSlot(s32 arg0) {
    u16 var_a0;
    u8* countPtr;

    var_a0 = 0xFFFF;
    if (D_801671B8[arg0].count != 0) {
        D_801671B8[arg0].count -= 1;
        countPtr = &D_801671B8[arg0].count;
        var_a0 = D_801671B8[arg0].id;
        if (*countPtr == 0) {
            D_801671B8[arg0].id = 0xFFFF;
            D_801671B8[arg0].unk4 = 0xA;
        }
        D_80166F75 = 0xFF;
    }
    return var_a0;
}

void BattleResetManipulatorTimer(s32 arg0) {
    s32 index = BattleGetManipulatorIdByEnemyUnitId(arg0);
    g_BattleWork.turn[index].atbGauge = 0;
    g_BattleSceneContext.turnReadyUnitMask &= ~(1 << index);
}

void func_800A6590(s32 arg0) { func_800A4D88(arg0); }

void BattleEnableLimitToPlayerResettingBar(s32 charIdx, s32 arg1) {
    if (charIdx < NUM_PARTY) {
        BattleEnableLimitToPlayerWithoutSpeed(charIdx);
        g_ActiveCharacters[charIdx].unk1A = 0;
        g_BattleData.limitReadyMask &= ~(1 << charIdx);
    }
}

void BattleUnitChkClearActiveTurn(s32 unitIdx) {
    func_800A4D88(unitIdx);
    if ((g_BattleSceneContext.activeUnitCmdMask >> unitIdx) & 1) {
        if (g_BattleWork.turn[unitIdx].atbGauge == 0xFFFF) {
            func_800A4D2C(unitIdx);
            return;
        }
        g_BattleSceneContext.activeUnitCmdMask &= ~(1 << unitIdx);
    }
}

void BattleUnitSetCtrlState(s32 unitIdx, s32 limitParam) {
    BattleResetManipulatorTimer(unitIdx);
    BattleEnableLimitToPlayerResettingBar(unitIdx, limitParam);
    func_800A4D88(unitIdx);
    g_BattleSceneContext.activeUnitCmdMask &= ~(1 << unitIdx);
    g_BattleSceneContext.disabledUnitMask &= ~(1 << unitIdx);
}

void BattleAddStolenItemToReservedItem(s32 arg0, s16 arg1) { BattleAddUnitReservedItem(10, arg1); }

void func_800A6748(s32 arg0) {
    BattleResetManipulatorTimer(arg0);
    func_800A4D88(arg0);
    g_BattleSceneContext.activeUnitCmdMask &= ~(1 << arg0);
}

void func_800A6798(s32 arg0, s32 arg1) { func_800A37F8(arg1); }

void BattleUnitEnableBerserkToad(s32 unitIdx) {
    func_800A4D88(unitIdx);
    g_BattleSceneContext.disabledUnitMask |= 1 << unitIdx;
    if ((g_BattleSceneContext.activeUnitCmdMask >> unitIdx) & 1) {
        func_800A4350(unitIdx, BattleGetBerserkToadAttackTypeId(unitIdx), 0, 0);
    }
}

void BattleUnitClrDisabledTurn(s32 unitIdx) { g_BattleSceneContext.disabledUnitMask &= ~(1 << unitIdx); }

void BattleUnitSetManipulated(s32 unitIdx, s32 isManipulated) {
    if (isManipulated) {
        BattleUnitSetCtrlState(unitIdx, isManipulated);
        g_BattleSceneContext.manipulatedUnitMask |= 1 << unitIdx;
        return;
    }

    g_BattleSceneContext.manipulatedUnitMask &= ~(1 << unitIdx);
    if ((g_BattleSceneContext.activeUnitCmdMask >> unitIdx) & 1) {
        func_800A4D88(unitIdx);
        func_800A4350(unitIdx, -1, 0, 0);
    }
}

// Takes one item at random from the battle item list, skipping the entries
// with flag 1, and queues event 2 with it for the given unit.
void func_800A68FC(s32 arg0) {
    s32 count;
    u16 item;
    s32 i;

    count = 0;
    item = 0xFFFF;
    for (i = 0; i < 320; i++) {
        if (D_801671B8[i].id != 0xFFFF && !(D_801671B8[i].unk4 & 1)) {
            count++;
        }
    }
    if (count != 0) {
        count = g_BattleSceneContext.unk1E8C % count;
        for (i = 0; i < 320; i++) {
            if (D_801671B8[i].id != 0xFFFF && !(D_801671B8[i].unk4 & 1)) {
                count--;
                if (count < 0) {
                    item = BattleGetItemFromSlot(i);
                    break;
                }
            }
        }
        if (item != 0xFFFF) {
            BattleQueueEvent(1, arg0, 2, item);
        }
    }
}

void func_800A6A3C(s32 arg0, s32 arg1) { g_BattleWork.turn[arg0].hasLimitBreak |= arg1; }

void func_800A6A70(s32 arg0, s32 arg1) {
    func_800A555C(arg0, arg1);
    g_BattleWork.turn[arg0].hasLimitBreak |= 9;
}

void BattleUnitFlushEnemyTurnMasks(void) {
    g_BattleSceneContext.disabledUnitMask &= 0xFC0F;
    g_BattleSceneContext.manipulatedUnitMask &= 0xFC0F;
    g_BattleSceneContext.activeUnitCmdMask &= 0xFC0F;
    g_BattleSceneContext.turnReadyUnitMask &= 0xFC0F;
}

void BattleTurnSchedUpdateParty(void) {
    s32 i;
    u32 scratch;
    u16 pending;

    for (i = 0; i < NUM_PARTY; i++) {
        if (!((g_BattleSceneContext.disabledUnitMask >> i) & 1)) {
            scratch = g_BattleSceneContext.turnReadyUnitMask;
            pending = scratch;

            if ((pending >> i) & 1) {
                g_BattleSceneContext.turnReadyUnitMask = pending & ~(1 << i);
                g_BattleSceneContext.activeUnitCmdMask |= 1 << i;
            }
        }
    }
}

void BattleSearchAndRemoveItemFromSlot(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < 0x140; i++) {
        if (D_801671B8[i].id == arg1) {
            if (!(D_801671B8[i].unk4 & 9)) {
                BattleGetItemFromSlot(i);
            }
            return;
        }
    }
}

void func_800A6BFC(void) {}

void BattleSetLimitBreakStringToDisplay(s32 arg0) {
    s16 msgArgs = (s16)g_BattleData.actors[arg0].charId;
    g_BattleSceneContext.lucky7777StringID =
        BattleAddMessageToStringBuffer(SysGetKernBattleTextPtr(0x26), &msgArgs) + 0x100;
    g_BattleSceneContext.lucky7777ActionParam = 0xF;
}

void func_800A6C5C(s32 arg0, s32 arg1) {
    BattleQueueEvent(2, arg0, 0x14, arg1);
    *(u16*)((u8*)&g_BattleState.combatant[arg0].unk52) = arg1;
}

extern const u8 g_StatusBitTable[];

void BattleClearStatusBit(s32 arg0, s32 arg1) {
    u32 mask = ~(1 << g_StatusBitTable[arg1]);
    g_BattleState.combatant[arg0].status &= mask;
}

void BattleExpireDeathSentence(s32 arg0) { BattleAddBattleActionToBattleQueue(arg0, 3, 2, 54, 0); }

void BattleChangeSlownumbToPetrify(s32 arg0) {
    s32 temp_v1;

    temp_v1 = g_BattleState.combatant[arg0].status;
    if (temp_v1 & 0x2000) {
        g_BattleState.combatant[arg0].status = (temp_v1 & ~0x2000) | 0x4000;
    }
}

void BattleTickPoison(s32 arg0) {
    if (g_BattleState.combatant[arg0].status & STATUS_POISON) {
        g_BattleWork.turn[arg0].statusTimers[TIMER_POISON] = 0xA;
        BattleAddBattleActionToBattleQueue(arg0, 3, 0x23, 0, 0);
    }
}

void func_800A6DFC(void) {}

void func_800A6E04(void) {}

void BattleHudResetLimit(s32 arg0) {
    if (arg0 < NUM_PARTY) {
        g_BattleWork.party[arg0].limitBarUI = 0;
        g_BattleWork.party[arg0].limitBar = 0;
        BattleQueueEvent(0, arg0, 1, 0);
    }
}

void BattleQueueEvent(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800A6E6C(s32 arg0, s32 arg1) { BattleQueueEvent(0, arg0, 13, arg1); }

// Takes the party members of the mask out of the battle: clears their unit
// state, timers and queued actions, and returns their reserved items.
void BattleRemovePlayersFromBattle(s32 arg0, s32 mask) {
    s32 i;
    s32 j;
    s32 bit;

    for (i = 0; i < NUM_PARTY; i++) {
        bit = 1 << i;
        if (mask & bit) {
            g_BattleState.presentMask &= ~bit;
            g_BattleState.playerUnitMask &= ~bit;
            Savemap.partyID[i] = 0xFF;
            g_BattleData.actors[i].charId = -1;
            g_BattleState.combatant[i].actorId = -1;
            g_BattleState.combatant[i].formationIndex = 0xFF;
            g_BattleState.combatant[i].status = 0;
            g_BattleState.combatant[i].stateFlags = 0;
            g_BattleWork.turn[i].hpChangeRate = 0;
            for (j = NUM_STATUS_TIMERS - 1; j >= 0; j--) {
                g_BattleWork.turn[i].statusTimers[j] = 0;
            }
            for (j = 0; j < 64; j++) {
                if (g_BattleSceneContext.actionQueue[j].unitID == i) {
                    g_BattleSceneContext.actionQueue[j].unitID = -1;
                }
            }
            BattleUnitCalcSpeed(i);
            BattleReqReturnReservedItems(i);
            BattleQueueEvent(0, i, 2, 0);
        }
    }
}

void BattleAddStringToDisplay(s32 arg0, s32 arg1, s32 arg2, s16* args);
void BattleSetItemWasStolenStringToDisplay(s32 arg0, s16 arg1) {
    s16 out = arg1;
    BattleAddStringToDisplay(arg0, 0x53, 1, &out);
}

void func_800A7060(s32 arg0, s32 arg1) { BattleQueueEvent(0, arg0, 12, arg1); }

void func_800A7090(s32 arg0) { g_BattleWork.turn[arg0].turnFlags |= 0x40; }

void func_800A70C4(s32 arg0, s32 arg1) {
    BattleQueueEffect(arg0, 0x34, 2, D_800708C4[arg1].attackEffectID, 0, 9, g_BattleState.combatant[arg0].status);
}

void func_800A7130(s32 actor, s32 arg1) {
    if (actor < NUM_PARTY) {
        if (arg1) {
            g_ActiveCharacters[actor].baseHp = g_BattleState.combatant[actor].maxHP;
            g_ActiveCharacters[actor].baseMp = g_BattleState.combatant[actor].maxMP;
        } else {
            g_ActiveCharacters[actor].baseHp = g_BattleWork.party[actor].maxHP;
            g_ActiveCharacters[actor].baseMp = g_BattleWork.party[actor].maxMP;
        }
    }
}

void func_800A71E0(void) {}

s32 func_800A71E8(s32 arg0) { return (arg0 + 1) & 0x7F; }

void BattleEventQueueInit(void) {
    s32 i;
    s32 j;

    for (i = 0; i < NUM_PARTY; i++) {
        for (j = BATTLE_EVENT_QUEUE_SIZE - 1; j >= 0; j--) {
            g_BattleCallbackEvent[i][j].unitId = 0xFF;
        }
        g_BattlePartyEventReadIdx[i] = 0;
        g_BattlePartyEventWriteIdx[i] = 0;
    }
}

void BattleQueueEvent(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32* base;
    s32* temp_s0;
    s32 temp_t0;
    BattleCallbackEvent* temp_a0;

    base = g_BattlePartyEventWriteIdx;
    temp_s0 = base + arg0;
    temp_t0 = *temp_s0;
    temp_a0 = &g_BattleCallbackEvent[arg0][temp_t0];
    if (temp_a0->unitId == 0xFF) {
        temp_a0->param = arg3;
        temp_a0->callbackId = arg2;
        temp_a0->unitId = arg1;
        *temp_s0 = func_800A71E8(temp_t0);
    }
}

void BattleProcessEventQueue(s32 queue) {
    BattleCallbackEvent* e;
    s32 i;

    // Reassigns the read index each pass (verified in PC build also)
    while ((e = &g_BattleCallbackEvent[queue][i = g_BattlePartyEventReadIdx[queue]])->unitId != 0xFF) {
        D_800E7B1C[queue][(u8)e->callbackId](e->unitId, (u16)e->param);
        e->unitId = 0xFF;
        g_BattlePartyEventReadIdx[queue] = func_800A71E8(i);
    }
}

void BattleResolveMagicActionIndex(void) {
    g_CurrentAction->absoluteActionIndex = g_CurrentAction->relativeActionIndex;
}

void BattleResolveSummonActionIndex(void) {
    g_CurrentAction->absoluteActionIndex = g_CurrentAction->relativeActionIndex + 56;
}

static void BattleRemoveUnitReservedItem(s16 arg0, s16 arg1);
void BattlePrepareTmpFromItemForUse(void) {
    g_CurrentAction->absoluteActionIndex = g_CurrentAction->relativeActionIndex;
    g_CurrentAction->unk24 = g_CurrentAction->relativeActionIndex;
    BattleRemoveUnitReservedItem(g_CurrentAction->actorId, (s16)g_CurrentAction->absoluteActionIndex);
    if (!(g_CurrentAction->allowedTargetsMask & 0xF)) {
        g_CurrentAction->unk20 = 0x21;
    } else {
        g_CurrentAction->unk20 = 0x20;
    }
}

void BattleSetupThrowAction(void) {
    s32 id;
    s32 weapon;

    if (g_CurrentAction->relativeActionIndex == 0xFFFF) {
        g_CurrentAction->relativeActionIndex = BattlePickRandomThrowItem() & 0xFFFF;
    }
    id = g_CurrentAction->relativeActionIndex;
    if (id != 0xFFFF) {
        g_CurrentAction->absoluteActionIndex = id;
        g_CurrentAction->unk98 = g_CurrentAction->relativeActionIndex;
        g_CurrentAction->unk24 = g_CurrentAction->relativeActionIndex - 0x80;
        BattleRemoveUnitReservedItem(g_CurrentAction->actorId, g_CurrentAction->absoluteActionIndex);
        g_CurrentAction->power = 0x10;
        weapon = g_CurrentAction->unk24;
        g_CurrentAction->unkD8 = g_WeaponTable[weapon].attack + g_ActiveCharacters[g_CurrentAction->actorId].strength;
        g_CurrentAction->unk68 = g_WeaponTable[weapon].impactEffect;
    } else {
        g_CurrentAction->unk20 = -1;
    }
}

void BattleSetupCoinThrowAction(void) {
    s32 cost = g_CurrentAction->relativeActionIndex * 10;
    s32 i;

    // no fixed amount chosen: cost scales with the strongest enemy's HP × the number of enemies
    if (g_CurrentAction->relativeActionIndex == 0xFFFF) {
        s32 highestHp = 0;
        s32 numEnemies = 0;

        for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
            if (((g_BattleData.unk14C & 0x3F0) >> i) & 1) {
                if (highestHp < g_BattleState.combatant[i].curHP) {
                    highestHp = g_BattleState.combatant[i].curHP;
                }
                numEnemies++;
            }
        }

        if (highestHp > 10000) {
            highestHp = 10000;
        }

        cost = highestHp * numEnemies * 10;
    }

    if (cost > 600000) {
        cost = 600000;
    }

    if (!(g_CurrentAction->unk90 & 0x400000)) {
        if (Savemap.gil < cost) {
            cost = Savemap.gil;
        }
        Savemap.gil -= cost;
    }

    g_CurrentAction->relativeActionIndex = cost / 10;
    g_CurrentAction->power = cost / 10;
    g_CurrentAction->unk98 = g_CurrentAction->relativeActionIndex;
}

void BattleResolveEnemySkillActionIndex(void) {
    g_CurrentAction->absoluteActionIndex = g_CurrentAction->relativeActionIndex + NUM_MAGICS + NUM_SUMMONS;
}

static u32 func_800B12DC(void);
void BattleActionType04(void) {
    s32 val;

    g_CurrentAction->unk20 = -1;
    if (func_800B12DC() != 0) {
        val = 4;
        if (g_BattleState.combatant[g_CurrentAction->actorId].stateFlags & COMBATANT_BACK_ROW) {
            val = 3;
        }
        g_CurrentAction->unk20 = val;
        g_BattleState.combatant[g_CurrentAction->actorId].stateFlags ^= COMBATANT_BACK_ROW;
    }
}

void BattlePrepareTmpForDefend(void) {}

// actorId here is the live party slot (0-2, indexes g_BattleWork.party's 3-element
// gauge table below) -- NOT the per-character Limit-name block index. Each
// of the 9 playable characters has a uniform 7-slot block in the shared
// name table (relativeActionIndex 0x00=Cloud, 0x07=Barret, 0x0E=Aerith,
// 0x15=Tifa, 0x1C=Cid, 0x23=Red XIII, 0x2A=Cait Sith+Vincent shared,
// 0x31=Yuffie); which block applies for the current actor is resolved
// elsewhere, not yet found in decompiled code.
void BattleResolveLimitActionIndex(void) {
    s32 actorId;
    s32 relativeActionIndex;

    actorId = g_CurrentAction->actorId;
    if (actorId >= START_ENEMY) {
        SysSetEngineErrorCode(0x25, actorId);
        return;
    }
    relativeActionIndex = g_CurrentAction->relativeActionIndex;
    g_CurrentAction->absoluteActionIndex = relativeActionIndex;
    if (relativeActionIndex < 0x60) {
        s32 off = actorId * 0x34;
        g_CurrentAction->absoluteActionIndex = relativeActionIndex + 0x80;
        *(u16*)((u8*)g_BattleWork.party + off + 8) = 0; // ideally g_BattleWork.party[actorId].limitBar = 0;
        g_BattleWork.party[actorId].limitCount++;
        if (!(g_BattleState.setupFlags & 8)) {
            BattleQueueEvent(2, actorId, 0x11, 0);
        }
    }
}

// Maps an attack id of the shared name table to its command and to the index
// inside that command's category. `bases` was D_800A0290 as a file-level table.
void BattleActionType07(void) {
    g_CurrentAction->absoluteActionIndex = g_BattleSceneContext.attackIDs[g_CurrentAction->relativeActionIndex];
    if (g_CurrentAction->unkC == 0x20) {
        u16 bases[5] = {0, 56, 72, 96, 256};
        u8 cmds[4] = {CMD_MAGIC, CMD_SUMMON, CMD_ENEMY_SKILL, CMD_LIMIT};
        u32 i;

        for (i = 0; i < LEN(cmds); i++) {
            if (g_CurrentAction->absoluteActionIndex < bases[i + 1]) {
                g_CurrentAction->cmdIndex = cmds[i];
                g_CurrentAction->unk98 = g_CurrentAction->absoluteActionIndex - bases[i];
                return;
            }
        }
    }
}

// Animation ids of actions 0x60 to 0x7F, read by BattleActionType0C; 0xFF keeps the default.
const u8 D_800A02A0[] = {
    0xFF, 0xFF, 0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x42, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x43, 0x48, 0x44, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

void BattlePrepareTmpForManip(void) {
    g_CurrentAction->unk80[0] = 0x400000;
    g_CurrentAction->unkE4 = 0x59;
}

void BattleQueueIntroCamera(s32 arg0);
void func_800A795C(void) { BattleQueueIntroCamera(g_CurrentAction->relativeActionIndex); }

void BattleActionType0A(void) { func_800AF9C8(); }

void BattleActionType0B(void) {
    g_CurrentAction->targetFlags = 0;
    g_CurrentAction->allowedTargetsMask = 1 << g_CurrentAction->actorId;
}

static void BattleCopyTargTypeDatToTmp(s32 arg0);
static void SetActionStatusChange(u32 arg0, s32 statusMask);
static void func_800A8D88(s32 arg0, s32 arg1);
void func_800A8E54(s32 arg0);
void BattleActionType0C(void) {
    s32 camera = 0xFFFF;
    AttackData* record = NULL;
    s32 forceAnim36 = 0;

    g_CurrentAction->unk38 = -1;
    if (g_CurrentAction->cmdIndex == 0x20) {
        s32 idx;

        idx = BattleGetAttackIdInSceneByAttackId(g_CurrentAction->absoluteActionIndex);
        record = &g_BattleSceneContext.attacks[idx];
        g_CurrentAction->unk98 = idx;
    } else if (g_CurrentAction->absoluteActionIndex < 0x80) {
        s32 idx = g_CurrentAction->absoluteActionIndex;

        record = &D_800708C4[idx];
        if (idx >= 0x60) {
            u8 anim = D_800A02A0[idx - 0x60];

            if (anim != 0xFF) {
                g_CurrentAction->unk20 = anim;
            }
            g_CurrentAction->unk14 = -1;
        }
    } else {
        s32 actor = g_CurrentAction->actorId;

        if (actor < 3) {
            s32 charId = g_BattleData.actors[actor].charId;
            BattleLimitData* limits = &g_ActiveCharacters[actor].limits;
            s32 i;

            for (i = 0; i < 3; i++) {
                s32 limitId = limits->limitId[i];

                if (limitId + 0x80 == g_CurrentAction->absoluteActionIndex) {
                    s32 slot = 0;
                    s32 j;

                    for (j = 0; j < 12; j++) {
                        s32 cmd = SysGetLimitCmdId(charId, j);

                        if (cmd != 0x7F) {
                            if (cmd == limitId) {
                                break;
                            }
                            slot++;
                        }
                    }
                    record = (AttackData*)&limits->limitData[i];
                    g_CurrentAction->unk20 = slot + 0x3C;
                    break;
                }
            }
        }
    }

    if (record == NULL) {
        SysSetEngineErrorCode(0x20);
        return;
    }

    if (g_CurrentAction->unkC == 2 && g_CurrentAction->absoluteActionIndex == 0x36) {
        forceAnim36 = 1;
    }

    if (g_CurrentAction->unk14 != -1 && !(g_CurrentAction->unk90 & 0x400000)) {
        MagicRecord* row = &g_ActiveCharacters[g_CurrentAction->actorId].enabledMagic[g_CurrentAction->unk14];

        g_CurrentAction->unk38 = row->mpCost;
        if (row->allAttacksLeft != 0 && row->quadEnabled != 0) {
            row->allAttacksLeft--;
            func_800A8E54(row->quadEnabled);
            BattleQueueEvent(2, g_CurrentAction->actorId, 0x15, 6);
        } else if (g_CurrentAction->cmdIndex == 3) {
            if (row->quadraAttacksLeft != 0) {
                if (row->quadraAttacksLeft != 0xFF) {
                    row->quadraAttacksLeft--;
                    BattleQueueEvent(2, g_CurrentAction->actorId, 0x15, 4);
                }
            } else {
                g_CurrentAction->unkDC = 0x79;
            }
        } else if (g_CurrentAction->unk90 & 0x200) {
            if (row->quadraAttacksLeft != 0) {
                if (row->quadraAttacksLeft != 0xFF) {
                    row->quadraAttacksLeft--;
                    BattleQueueEvent(2, g_CurrentAction->actorId, 0x15, 2);
                }
            } else if (record->targetFlags & 8) {
                g_CurrentAction->unk90 |= 0x100000;
            }
        }

        if (g_BattleSceneContext.currentAction.priority >= 5 && !(g_CurrentAction->unk90 & 0x400000)) {
            g_CurrentAction->unkF0 = row->costModifier;
        }
    }

    if (!forceAnim36) {
        if (g_CurrentAction->actorId >= 4) {
            SceneEnemy* enemy = &g_BattleSceneContext.enemy[g_CurrentAction->unk8];
            s32 i;

            for (i = 0; i < 16; i++) {
                if (g_CurrentAction->absoluteActionIndex == enemy->attackID[i]) {
                    g_CurrentAction->unk20 = enemy->actionAnimeIdx[i];
                    camera = enemy->cameraMovementIDs[i];
                    break;
                }
            }
            if (i == 16) {
                SysSetEngineErrorCode(0x20);
                return;
            }
        }
    } else {
        g_CurrentAction->unk20 = 0x34;
    }

    if (g_CurrentAction->unk38 < 0) {
        g_CurrentAction->unk38 = record->mpCost;
    }

    if (g_BattleSceneContext.currentAction.priority == 3 || (g_CurrentAction->unk90 & 0x400000)) {
        g_CurrentAction->unk38 = 0;
    }

    g_CurrentAction->unk3C = record->accuracyRate;
    g_CurrentAction->unk40 = record->damageCalcID;
    g_CurrentAction->elements = (record->elements == 0xFFFF) ? 0 : record->elements;
    g_CurrentAction->power = record->strength;
    g_CurrentAction->unkCC = record->impactAnimID;
    BattleCopyTargTypeDatToTmp(record->targetFlags);

    if (g_CurrentAction->cmdIndex == 0x14) {
        camera = *(u16*)((u8*)record + 8 + ((g_BattleState.setupFlags >> 2) & 2));
    }
    if (camera == 0xFFFF) {
        g_CurrentAction->unk60 = record->cameraSingleID;
        g_CurrentAction->unk64 = record->cameraMultiID;
    } else {
        g_CurrentAction->unk60 = camera;
        g_CurrentAction->unk64 = camera;
    }
    if (record->impactEffectID != 0xFF) {
        g_CurrentAction->unk68 = record->impactEffectID;
    }
    g_CurrentAction->unk24 = record->attackEffectID;
    g_CurrentAction->unk6C = record->flags;

    g_CurrentAction->unk54 = (s16)record->impactSfxID;
    g_CurrentAction->unk58 = (s16)record->impactSfxID;
    g_CurrentAction->unk5C = (s16)record->impactSfxID;
    if (!(g_CurrentAction->unk6C & 4)) {
        if (g_BattleState.combatant[g_CurrentAction->actorId].status & 0x4000000) {
            g_CurrentAction->unk3C >>= 1;
        }
    }

    SetActionStatusChange(record->statusChange, record->statuses);

    if (forceAnim36) {
        g_BattleState.combatant[g_CurrentAction->actorId].status &= ~0x200000;
    }

    func_800A8D88(record->additionalEffects, record->effectsModifier);
}

void BattleLoadActionAttackData(void) {
    AttackData* atk;
    u16 elements;

    g_CurrentAction->unk3C = 0xFF;
    atk = &D_800722CC[g_CurrentAction->absoluteActionIndex];
    g_CurrentAction->unk40 = atk->damageCalcID;
    g_CurrentAction->power = atk->strength;
    elements = atk->elements;
    if (elements != 0xFFFF) {
        g_CurrentAction->elements = elements;
    }
    g_CurrentAction->unk60 = atk->cameraSingleID;
    g_CurrentAction->unk64 = atk->cameraSingleID;
    g_CurrentAction->unk24 = atk->attackEffectID;
    g_CurrentAction->unk6C = atk->flags;
    BattleCopyTargTypeDatToTmp(atk->targetFlags);
    SetActionStatusChange(atk->statusChange, atk->statuses);
    func_800A8D88(atk->additionalEffects, atk->effectsModifier);
}

void BattleActionType0E(void) {
    s32 actorId = g_CurrentAction->actorId;

    g_CurrentAction->power = 0x10;
    if (actorId < 3) {
        BattleUnitAttackSetup* setup = &g_BattleWork.setup[actorId];
        s32 i;

        g_CurrentAction->unk24 = setup->attackEffectId;
        g_CurrentAction->unk40 = setup->damageFormulaId;
        g_CurrentAction->unk3C = setup->hitChance;
        g_CurrentAction->unk68 = setup->impactEffectId;
        g_CurrentAction->elements = setup->attackElement;
        SetActionStatusChange(5, setup->attackStatusMask);
        if (g_CurrentAction->unk60 == 0xFFFF) {
            g_CurrentAction->unk60 = setup->cameraMovementId;
        }
        if (g_CurrentAction->unk64 == 0xFFFF) {
            g_CurrentAction->unk64 = setup->cameraMovementId;
        }
        g_CurrentAction->unk6C = setup->specialAttackFlags;
        BattleCopyTargTypeDatToTmp(setup->targetFlags);
        for (i = 0; i < 3; i++) {
            (&g_CurrentAction->unk54)[i] = (s16)setup->attackSound[i];
        }
        g_CurrentAction->elements |= g_ActiveCharacters[g_CurrentAction->actorId].physicalAttackElements;
    }
    if (g_BattleState.combatant[g_CurrentAction->actorId].status & 0x4000000) {
        g_CurrentAction->unk3C >>= 1;
    }
    if (g_BattleState.combatant[g_CurrentAction->actorId].status & 0x800) {
        g_CurrentAction->unk54 = 0x16B;
        g_CurrentAction->unk58 = 0x16C;
        g_CurrentAction->unk5C = 5;
        g_CurrentAction->unk68 = 0;
    }
    if (g_BattleWork.turn[g_CurrentAction->actorId].prevHP == 7777) {
        g_CurrentAction->elements = 0;
        g_CurrentAction->unk80[0] = 0;
        g_CurrentAction->unk80[1] = 0;
        g_CurrentAction->unk80[2] = 0;
    }
}

void BattleQueueCurrentActionEffect(void) {
    BattleActionQueueEntry* unk;
    BattleQueueTargetEntry* act;

    if (g_CurrentAction->unk20 >= 0) {
        unk = BattleActionQueueAlloc();
        unk->actionId = g_CurrentAction->actorId;
        unk->unk1 = g_CurrentAction->unk1C;
        unk->unk5 = g_CurrentAction->unk20;
        unk->unk3 = g_CurrentAction->cmdIndex;
        unk->unk2 = g_CurrentAction->unk24;
        unk->unk8 = g_CurrentAction->unk60;
        unk->unk4 = 0;
        act = BattleQueue2GetPtr();
        act->targetId = g_CurrentAction->actorId;
        act->attackerId = g_CurrentAction->actorId;
        act->hurtAnimScript = 0;
        act->flags = 0;
        func_800A317C();
    }
}

void BattleActionType10(void) { g_CurrentAction->unkB4 = 4; }

void func_800A853C(void) {
    s32 i;

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if ((g_CurrentAction->allowedTargetsMask >> i) & 1) {
            BattleRunUnitScript(i, g_CurrentAction->relativeActionIndex, 0);
        }
    }
}

void BattleActionType12(void) { g_CurrentAction->unkB4 = 2; }

void func_800A85B4(void) {
    g_CurrentAction->elements = 0x10;
    g_CurrentAction->power = 1;
    g_CurrentAction->targetFlags = 0;
    if (!((g_BattleData.unitPresentMask >> g_CurrentAction->actorId) & 1)) {
        g_CurrentAction->unk20 = -1;
    }
}

void BattleActionType15(void) {
    u16 allowedTargetsMask;

    // Don't continue if this actor is a party member
    if (g_CurrentAction->actorId < NUM_PARTY) {
        g_CurrentAction->unk20 = -1;
    } else {
        g_CurrentAction->unkC = 1;
        g_CurrentAction->targetFlags = 0;
        allowedTargetsMask = BattleOpcodeGetRndBit((u16)g_CurrentAction->allowedTargetsMask);
        g_CurrentAction->allowedTargetsMask = allowedTargetsMask;
        g_CurrentAction->actorId = SysGetLsbNumber(allowedTargetsMask);
        g_CurrentAction->unk20 = 0x2F;
    }
}

static s32 func_800AE6C0(s32 arg0, s32 arg1, s32 arg2);

void BattleActionType16(void) {
    s32 weakElemMasks[NUM_BATTLE_ACTOR];
    s32 sensedEnemyIds[3];
    u16 msgArgs[4];
    s32 targetMask = g_CurrentAction->allowedTargetsMask;
    s32 msgDelay = 0x20;
    s32 numWeaknesses = 0;
    s32 numTargets = 0;
    s32 totalMsgs;
    s32 msgTime;
    s32 msgId;
    s32 enemyId;
    s32 i;
    s32 j;

    for (i = 0; i < LEN(sensedEnemyIds); i++) {
        sensedEnemyIds[i] = -1;
    }

    // Targets with 30000 or more max HP are immune to sense
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if (((targetMask >> i) & 1) && g_BattleState.combatant[i].maxHP >= 30000) {
            targetMask &= ~(1 << i);
        }
    }

    if (!targetMask) {
        // "Couldn't sense."
        BattleAddStringToDisplay(g_CurrentAction->actorId, 0x76, msgDelay, (s16*)msgArgs);
        return;
    }

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        weakElemMasks[i] = 0;
        if (!((targetMask >> i) & 1)) {
            continue;
        }

        enemyId = g_BattleState.combatant[i].enemyId;
        for (j = 0; j < LEN(sensedEnemyIds); j++) {
            if (enemyId == sensedEnemyIds[j]) {
                break;
            }
        }

        // Weaknesses are listed once per enemy type, for the first target of
        // each type. Bit j of weakElemMasks is element j (16 elements).
        if (j == LEN(sensedEnemyIds)) {
            for (j = 0; j < LEN(sensedEnemyIds); j++) {
                if (sensedEnemyIds[j] == -1) {
                    sensedEnemyIds[j] = enemyId;
                    break;
                }
            }

            for (j = 0; j < 16; j++) {
                // First 3 affinities count as a weakness: death, always-hit, double damage
                if (func_800AE6C0(i, 1 << j, 0) < 3) {
                    numWeaknesses++;
                    weakElemMasks[i] |= 1 << j;
                }
            }
        }

        numTargets++;
    }

    // Split the display time (60 frames, 90 for several targets) across all messages
    msgTime = numTargets >= 2 ? 90 : 60;
    totalMsgs = numTargets * 2 + numWeaknesses;

    if (totalMsgs) {
        msgTime /= totalMsgs;
    }

    if (msgTime < 4) {
        msgTime = 4;
    }

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if (!((targetMask >> i) & 1)) {
            continue;
        }

        BattleQueueEvent(2, i, 0x16, 0);

        msgArgs[0] = i;
        msgArgs[1] = -1;
        if (g_BattleWork.turn[i].formationIndex != 0xFF) {
            msgArgs[1] = g_BattleWork.turn[i].formationIndex;
        }
        msgArgs[2] = g_BattleState.combatant[i].level;

        // "{name}{enemy letter}  Level:{level}"
        BattleAddStringToDisplay(g_CurrentAction->actorId, 0x74, msgDelay, (s16*)msgArgs);

        // Initial message plays a sfx but the value here is really an on/off switch; the real
        // value is truncated along the way and hardcoded in func_800C5CC0 during the render loop
        BattleSetLastMsgTimeAndSfx(msgTime, SFX_2D7);

        msgArgs[0] = g_BattleState.combatant[i].curHP;
        msgArgs[1] = g_BattleState.combatant[i].maxHP;
        msgArgs[2] = g_BattleState.combatant[i].curMP;
        msgArgs[3] = g_BattleState.combatant[i].maxMP;

        msgId = 0x72;
        if (g_BattleState.combatant[i].maxMP) {
            msgId = 0x75;
        }

        // "HP:{cur}/{max}", plus "  MP:{cur}/{max}" when the target has MP
        BattleAddStringToDisplay(g_CurrentAction->actorId, msgId, 1, (s16*)msgArgs);
        BattleSetLastMsgTimeAndSfx(msgTime, 0);

        for (j = 0; j < 16; j++) {
            if ((weakElemMasks[i] >> j) & 1) {
                msgArgs[0] = j + 0x5D;

                // "Weak against {element}.", where msgArgs[0] is the name of element
                BattleAddStringToDisplay(g_CurrentAction->actorId, 0x6D, 1, (s16*)msgArgs);
                BattleSetLastMsgTimeAndSfx(msgTime, 0);
            }
        }

        msgDelay = 1;
    }
}

extern s32 D_801517B8;

// On the PS1 g_BattleSceneContext directly follows g_BattleWork (0x800F5BB8 +
// 0x38C), and this function reaches playerContextOffset from the address of
// g_BattleWork: one addiu from &g_BattleWork.party[0].unk18. The native build
// keeps the two objects apart, so there the macro names the field itself.
#ifdef PLATFORM_PSYZ
#define PLAYER_CONTEXT_OFFSET g_BattleSceneContext.playerContextOffset
#else
#define PLAYER_CONTEXT_OFFSET ((u16*)((u8*)&g_BattleWork + sizeof(BattleWork) + 0x1E96))
#endif

void func_800A8A6C(void) {
    s16 args[2];
    s32 charId;
    s32 msgId;
    s32 anim;
    s32 actor;
    s32 queued;
    s32 i;
    s32 j;
    s32 type;
    s32 index;
    u16 target;
    s32 prio;

    queued = 0;
    msgId = -1;
    anim = 3;
    actor = g_CurrentAction->actorId;
    args[0] = actor;
    charId = g_BattleData.actors[actor].charId;
    for (i = 0; i < 2; i++) {
        g_BattleWork.party[actor].unk18[i] = 0xFFFF;
        if (g_BattleSceneContext.postExecAction[i].unitID == -1) {
            continue;
        }
        type = g_BattleSceneContext.postExecAction[i].actionType & 0x3F;
        index = g_BattleSceneContext.postExecAction[i].attackIndex;
        target = g_BattleSceneContext.postExecAction[i].targetMask;
        if (type == 0xC) {
            continue;
        }
        if (type == 0x14) {
            for (j = 0; j < 12; j++) {
                if (SysGetLimitCmdId(charId, j) == index) {
                    break;
                }
            }
            if (j == 12) {
                msgId = 0x57;
                anim = 0x35;
                g_CurrentAction->unk98 = index;
                args[1] = index + 0x80;
                continue;
            }
        }
        prio = g_BattleSceneContext.currentQueuePriority;
        if (prio != 1) {
            prio = 4;
        }
        D_801517B8++;
        BattleAddBattleActionToBattleQueue(actor, prio, type | 0x40, index, target);
        queued++;
        g_BattleWork.party[actor].unk18[i] = PLAYER_CONTEXT_OFFSET[i];
    }
    if (!queued) {
        if (msgId == -1) {
            msgId = 0x58;
        }
        func_800A2CC4(anim);
        BattleAddStringToDisplay(actor, msgId, 1, args);
        if (anim == 3) {
            func_800A2CC4(0x3B);
            func_800A2CC4(4);
        }
    }
}

void BattleActionType18(void) {
    g_CurrentAction->unk8C = 0xFF;
    g_CurrentAction->unk40 = 0xB0;
    g_CurrentAction->unk80[0] |= 1;
    g_CurrentAction->unk3C = (s32)g_CurrentAction->unk3C >> 1;
}

void BattleActionType1B(void) {
    g_CurrentAction->unk6C &= ~0x2000;
    g_CurrentAction->unk3C /= 3;
}

void BattleActionType1C(void) { g_CurrentAction->power = 2; }

void BattleActionType1E(void) { BattleCopyTargTypeDatToTmp(g_BattleWork.setup[g_CurrentAction->actorId].targetFlags); }

static void BattleCopyTargTypeDatToTmp(s32 arg0) {
    if (g_CurrentAction->targetFlags == 0xFF) {
        g_CurrentAction->targetFlags = arg0;
    }
}

static void func_800A8D88(s32 arg0, s32 arg1) {
    g_CurrentAction->unkBC = -1;
    if (arg0 != 0xFF) {
        g_CurrentAction->unkBC = arg0;
        g_CurrentAction->unkC0 = arg1;
        func_800A8E84(2);
    }
}

static void SetActionStatusChange(u32 arg0, s32 statusMask) {
    u8 unused[8]; // retail reserves it, nothing reads it
    Unk800A8D04* act = g_CurrentAction;
    s32 idx = arg0 >> 6;
    s32 chance;
    s32 mask;

    act->unk80[0] = 0;
    act->unk80[1] = 0;
    act->unk80[2] = 0;

    if (idx < 3) {
        chance = (arg0 & 0x3F) * 4;
        mask = 0x80000000;
        if (statusMask < 0) {
            act->unk80[0] = mask;
            g_BattleSceneContext.imprisonedType = statusMask & 3;
        } else {
            mask = statusMask;
            act->unk8C = chance;
            act->unk80[idx] = mask;
        }
    }
}

static void func_800A8E34(void) { BattleActionType0C(); }

void func_800A8E54(s32 arg0) {
    g_CurrentAction->unkF8 = arg0;
    g_CurrentAction->unkAC = arg0 + 3;
    if (g_CurrentAction->unkAC > 8) {
        g_CurrentAction->unkAC = 8;
    }
}

const s16 D_800A02C0[] = {
    0x04, 0x3C, 0x04, 0x20, 0x01, 0x24, 0x10, 0x10, 0x04, 0x02, 0x02, 0x02, 0x02, 0x01, 0x20, 0x04, 0x24, 0x10,
    0x10, 0x04, 0x20, 0x10, 0x10, 0x10, 0x30, 0x10, 0x20, 0x10, 0x10, 0x14, 0x01, 0x01, 0x01, 0x01, 0x01, 0x18};
void BattleApplyVincentLimitTransform(void);
void func_800A9DA0(void);
void func_800AA574(void);
static void BattleResolveCaitSithSlotsResult(void);
static void func_800AA468(void);
static void func_800AA4FC(void);
static void func_800AA688(void);
static void BattleAddStatMult(s32 unitId, s32 deltaPct, s32 statMask);

s32 func_800A8E84(s32 phase) {
    u16 stolenGil;
    s32 effect;
    s32 actor;
    BattlePartyWork* party;
    s32 i;
    s32 j;
    s32 total;
    s32 count;
    s32 target;
    s32 mask;
    s32 limit;
    s32 firstLimit;
    s32 character;
    s32 learnedLimits;
    s32 reel;
    s32 enemy;
    s32 state;
    s32 animation;
    s32 rowTarget;
    u32 targets;
    s32 untargeted;
    s32 sideMask;
    s32 amount;
    s32 fleeingMask;
    s32 removedMask;
    s32 nextAction;

    effect = g_CurrentAction->unkBC;
    if (effect == -1) {
        return -1;
    }
    if (((u16)D_800A02C0[effect] >> phase) & 1) {
        actor = g_CurrentAction->actorId;
        party = &g_BattleWork.party[actor];
        switch (effect) {
        case 0:
            g_CurrentAction->unkB0 = g_CurrentAction->unkC0;
            break;
        case 1:
            switch (phase) {
            case 2:
                g_CurrentAction->unk90 |= 0x40000;
                break;
            case 5:
                if (!g_CurrentAction->unkE0) {
                    g_CurrentAction->unk98 = 0x61;
                    g_CurrentAction->unkB4++;
                    func_800A2F24();
                    func_800A2D68(g_CurrentAction->unk98);
                }
                break;
            case 4:
                target = g_CurrentAction->targetId;
                if (target >= 4) {
                    D_800F7DE0[0] |= 1 << target;
                }
                break;
            case 3:
                if (g_CurrentAction->affinityFlags & 0x80) {
                    g_CurrentAction->unk218 |= 1;
                }
                break;
            }
            break;
        case 2:
            if ((SysGetRandomByteFromTable() & 0xFF) < g_CurrentAction->unkC0) {
                g_CurrentAction->absoluteActionIndex = 0x60;
                g_CurrentAction->unk98 = 0x60;
                func_800A8E34();
            }
            break;
        case 3:
            BattleApplyVincentLimitTransform();
            break;
        case 4:
            state = (g_BattleState.combatant[g_CurrentAction->targetId].stateFlags >> 7) & 1;
            g_CurrentAction->unk234 &= ~1;
            g_CurrentAction->damageFlags &= ~2;
            if (state == g_CurrentAction->unkC0) {
                g_CurrentAction->unk234 |= 1;
            }
            break;
        case 5:
            switch (phase) {
            case 2:
                if (!(g_BattleData.activeEncounter.setup.flags & 4)) {
                    g_CurrentAction->unkDC = 0x36;
                }
                break;
            case 5:
                g_BattleState.cycleFlags |= 8;
                break;
            }
            break;
        case 6:
            if (g_CurrentAction->targetId < 3) {
                stolenGil = g_CurrentAction->characterLevel * 20;
                if (Savemap.gil < stolenGil) {
                    stolenGil = Savemap.gil;
                }
                if (stolenGil) {
                    if (g_BattleState.combatant[actor].unk50 + stolenGil <= 0xFFFE) {
                        g_BattleState.combatant[actor].unk50 += stolenGil;
                        Savemap.gil -= stolenGil;
                        BattleAddStringToDisplay(actor, 0x55, 1, (s16*)&stolenGil);
                    }
                }
            }
            if (!g_CurrentAction->power) {
                g_CurrentAction->unk218 |= 2;
                g_CurrentAction->hurtAnimScript = g_BattleState.combatant[g_CurrentAction->targetId].hurtActionId;
            }
            break;
        case 7:
            if (g_BattleState.combatant[actor].unk52 == 0xFFFF && g_CurrentAction->targetId < 3) {
                BattleQueueEvent(0, actor, 0xB, 0);
            }
            if (!g_CurrentAction->power) {
                g_CurrentAction->unk218 |= 2;
                g_CurrentAction->hurtAnimScript = g_BattleState.combatant[g_CurrentAction->targetId].hurtActionId;
            }
            break;
        case 8:
            g_CurrentAction->power = SysGetRandomByteRange(7) & 0xFF;
            g_CurrentAction->unk24 += g_CurrentAction->power;
            g_CurrentAction->power = (g_CurrentAction->power + 4) * 8;
            break;
        case 9:
            if (g_CurrentAction->characterLevel == g_CurrentAction->targetLevel) {
                g_CurrentAction->tmpDamage *= 8;
            }
            break;
        case 10:
            func_800AA468();
            break;
        case 11:
            func_800AA4FC();
            break;
        case 12:
            func_800AA688();
            break;
        case 13:
            total = 0;
            count = 0;
            for (enemy = 4; enemy < 10; enemy++) {
                if ((g_CurrentAction->allowedTargetsMask >> enemy) & 1) {
                    count++;
                    total += g_BattleState.combatant[enemy].level;
                }
            }
            if (count) {
                total /= count;
            }
            g_CurrentAction->power = total;
            break;
        case 14:
            for (i = 0; i < 3; i++) {
                if (g_BattleState.combatant[i].status & STATUS_DEATH) {
                    g_BattleState.combatant[i].status &= ~STATUS_DEATH;
                    g_BattleState.combatant[i].curHP = g_BattleState.combatant[i].maxHP;
                }
            }
            break;
        case 15:
            BattleResolveCaitSithSlotsResult();
            break;
        case 16:
            switch (phase) {
            case 2:
                count = 0;
                for (i = 0; i < 3; i++) {
                    if (g_BattleState.combatant[i].actorId != -1) {
                        count++;
                    }
                }
                if (count < 2) {
                    g_CurrentAction->unkDC = 0x50;
                }
                break;
            case 5:
                func_800A9DA0();
                break;
            }
            break;
        case 17:
            target = g_CurrentAction->targetId;
            if (target < 3) {
                BattleQueueEvent(2, target, 0x13, 1 << target);
            }
            g_CurrentAction->hurtAnimScript = func_800A2D0C();
            break;
        case 18:
            target = g_CurrentAction->targetId;
            mask = 1 << target;
            if (target < 3) {
                BattleQueueEvent(2, target, 0x13, mask);
            }
            g_BattleSceneContext.unk1E88 |= mask;
            g_CurrentAction->hurtAnimScript = func_800A2D0C();
            break;
        case 19:
            g_CurrentAction->allowedTargetsMask = 0;
            g_CurrentAction->unkB4 = 0;
            character = g_BattleData.actors[actor].charId;
            learnedLimits = g_BattleWork.party[actor].partyMember->limit_learn;
            firstLimit = SysGetLimitCmdId(character, 0);
            for (i = 0; i < 7; i++) {
                reel = g_BattleData.unk16C[i];
                limit = 0x7F;
                for (j = 0; j < 12; j++) {
                    if ((learnedLimits >> j) & 1) {
                        limit = SysGetLimitCmdId(character, j);
                        learnedLimits &= ~(1 << j);
                        break;
                    }
                }
                limit -= firstLimit;
                if (reel && limit < 7) {
                    limit += 0x62;
                    if (reel >= 2) {
                        limit |= 0x80;
                    }
                    func_800A2D68(limit);
                    g_CurrentAction->unkB4++;
                }
            }
            g_CurrentAction->unk90 |= 0x10000;
            break;
        case 20:
            for (i = 0; i < 3; i++) {
                if (actor != i) {
                    g_BattleWork.party[i].limitBar = 0xFF;
                }
            }
            break;
        case 21:
            BattleAddStatMult(g_CurrentAction->targetId, g_CurrentAction->unkC0 - 100, 0xF);
            break;
        case 22:
            BattleAddStatMult(actor, g_CurrentAction->unkC0 - 100, 0x10);
            break;
        case 23:
            BattleAddStatMult(actor, g_CurrentAction->unkC0 - 100, 1);
            break;
        case 24:
            switch (phase) {
            case 4:
                target = g_CurrentAction->targetId;
                if (target >= 4) {
                    D_800F7DE0[0] |= 1 << target;
                }
                break;
            case 5:
                g_CurrentAction->unk98 = g_CurrentAction->unkC0;
                g_CurrentAction->unkEC = g_CurrentAction->allowedTargetsMask;
                g_CurrentAction->unkB4++;
                func_800A2D68(g_CurrentAction->unk98);
                g_CurrentAction->unk90 |= 0x81000;
                break;
            }
            break;
        case 25:
            if (func_800B12DC()) {
                rowTarget = g_CurrentAction->targetId;
                if (rowTarget < 3) {
                    animation = 0x31;
                    if (g_BattleState.combatant[rowTarget].stateFlags & 0x40) {
                        animation = 0x32;
                    }
                    g_CurrentAction->hurtAnimScript = animation;
                    g_BattleState.combatant[g_CurrentAction->targetId].stateFlags ^= 0x40;
                }
            }
            break;
        case 26:
            targets = g_CurrentAction->allowedTargetsMask;
            sideMask = 0x3F0;
            if (targets & 0xF) {
                sideMask = 0xF;
            }
            untargeted = g_BattleData.unk14C & ~g_BattleData.downedActors & sideMask;
            untargeted &= ~targets;
            g_CurrentAction->unkEC = untargeted;
            g_CurrentAction->unkB4++;
            nextAction = g_CurrentAction->unkC0;
            g_CurrentAction->unk98 = nextAction;
            func_800A2D68(nextAction);
            g_CurrentAction->unk90 |= 0x281000;
            break;
        case 27:
            target = g_CurrentAction->targetId;
            if (target >= 4) {
                fleeingMask = 1 << target;
                g_BattleSceneContext.unk1E88 |= fleeingMask;
            }
            break;
        case 28:
            BattleAddStatMult(g_CurrentAction->targetId, g_CurrentAction->unkC0 - 100, 0xC);
            break;
        case 29:
            switch (phase) {
            case 2:
                g_CurrentAction->unk90 |= 0x1000000;
                break;
            case 4:
                g_CurrentAction->hurtAnimScript = 0x33;
                break;
            }
            break;
        case 30:
            amount = g_BattleWork.turn[actor].prevHP * 3;
            g_CurrentAction->power = (g_CurrentAction->unkC4 * amount) / g_BattleState.combatant[actor].maxHP + 1;
            break;
        case 31:
            amount = g_BattleWork.turn[actor].prevMP * 3;
            g_CurrentAction->power = (g_CurrentAction->unkC4 * amount) / g_BattleState.combatant[actor].maxMP + 1;
            break;
        case 32:
            func_800AA574();
            break;
        case 33:
            g_CurrentAction->power = ((party->partyMember->kill_count >> 7) * g_CurrentAction->unkC4) / 16 + 10;
            break;
        case 34:
            g_CurrentAction->power =
                ((party->limitBarUI * (party->limitLevel + 1) >> 4) * g_CurrentAction->unkC4) / 16 + 1;
            break;
        case 35:
            switch (phase) {
            case 3:
                if (g_CurrentAction->affinityFlags & 0x80) {
                    g_CurrentAction->unk218 |= 1;
                }
                break;
            case 4:
                target = g_CurrentAction->targetId;
                if (target >= 4) {
                    removedMask = 1 << target;
                    D_800F7DE0[0] |= removedMask;
                    g_BattleWork.turn[g_CurrentAction->targetId].turnFlags |= 1;
                    g_BattleState.combatant[g_CurrentAction->targetId].gil = 0;
                }
                break;
            }
            break;
        }
    }
    return 0;
}

// Cait Sith's "Slots" limit: check the 3 landed reel symbols against each of
// D_800E7BA4's 7 known combos in order. comboIndex==0 (Bar/Bar/Bar) means
// "cast a random Summon"; comboIndex 1-6 select one of the other 6 named
// results (Game Over, Death Joker, Toy Soldier, Lucky Girl, Moogle Dance,
// Transform -- kernel.bin section 18, absolute 105-110); falling off the end
// unmatched (comboIndex==7) lands on the generic "Toy Box" fallback (111).
static void BattleResolveCaitSithSlotsResult(void) {
    s32 savedUnk20;
    s32 rollSum;
    s32 comboIndex;

    comboIndex = 0;
    while (comboIndex < 7) {
        if (g_BattleData.caitSithRolls[0] == D_800E7BA4[comboIndex][0] &&
            g_BattleData.caitSithRolls[1] == D_800E7BA4[comboIndex][1] &&
            g_BattleData.caitSithRolls[2] == D_800E7BA4[comboIndex][2]) {
            break;
        }
        comboIndex++;
    }
    if (comboIndex) {
        g_CurrentAction->absoluteActionIndex = comboIndex + 0x68;
    } else {
        // Random Summon ID: sum of four Rnd(1..10) rolls, + Level/21, /2, -4,
        // clamped [0,15], then the Summon category base (D_800A0290[1] ==
        // 0x38 == 56).
        rollSum = 4;
        for (comboIndex = 0; comboIndex < 4; comboIndex++) {
            rollSum += SysGetRandomByteRange(10) & 0xFF;
            SysIncSeedForRandom();
        }
        rollSum += g_CurrentAction->characterLevel / 21;
        rollSum /= 2;
        rollSum -= 4;
        if (rollSum < 0) {
            rollSum = 0;
        }
        if (rollSum > 0xF) {
            rollSum = 0xF;
        }
        g_CurrentAction->absoluteActionIndex = rollSum + 0x38;
        g_CurrentAction->cmdIndex = 3;
    }
    g_CurrentAction->targetFlags = 0xFF;
    g_CurrentAction->unk98 = g_CurrentAction->absoluteActionIndex;
    savedUnk20 = g_CurrentAction->unk20;
    func_800A8E34();
    g_CurrentAction->unk20 = savedUnk20;
    g_CurrentAction->unk38 = 0;
}

const s8 D_800A0398[] = {100, 20, 20, 20, -20, -50, -50, 0};
// Merges the living party members into the actor: each stat becomes the party
// average plus the bonus percentage in D_800A0398, at most 255; HP and MP
// become the party sums, at most the actor's caps.
void func_800A9DA0(void) {
    s32 stats[8];
    s32 actor;
    s32 count;
    s32 hp;
    s32 mp;
    s32 maxHp;
    s32 maxMp;
    s32 capHp;
    s32 capMp;
    s32 i;

    count = 0;
    hp = 0;
    mp = 0;
    maxHp = 0;
    maxMp = 0;
    actor = g_CurrentAction->actorId;
    capHp = g_BattleWork.party[actor].capHP;
    capMp = g_BattleWork.party[actor].capMP;
    for (i = 7; i >= 0; i--) {
        stats[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        if (g_BattleState.combatant[i].actorId == -1) {
            continue;
        }
        stats[0] += g_BattleState.combatant[i].physAttack;
        stats[1] += (u8)g_BattleState.combatant[i].magAttack;
        stats[2] += g_BattleState.combatant[i].physDefence;
        stats[3] += g_BattleState.combatant[i].magDefence;
        stats[4] += g_BattleState.combatant[i].physEvade;
        stats[5] += g_BattleState.combatant[i].magEvade;
        stats[6] += g_BattleState.combatant[i].dexterity;
        stats[7] += g_BattleState.combatant[i].luck;
        hp += g_BattleState.combatant[i].curHP;
        mp += g_BattleState.combatant[i].curMP;
        maxHp += g_BattleState.combatant[i].maxHP;
        maxMp += g_BattleState.combatant[i].maxMP;
        if (actor != i) {
            BattleQueueEvent(2, i, 0x13, 1 << i);
        }
        count++;
        g_BattleSceneContext.reviveMask |= 1 << i;
    }
    for (i = 0; i < 8; i++) {
        stats[i] /= count;
        stats[i] += stats[i] * D_800A0398[i] / 100;
        if (stats[i] > 0xFF) {
            stats[i] = 0xFF;
        }
    }
    if (hp > capHp) {
        hp = capHp;
    }
    if (maxHp > capHp) {
        maxHp = capHp;
    }
    if (mp > capMp) {
        mp = capMp;
    }
    if (maxMp > capMp) {
        maxMp = capMp;
    }
    g_BattleState.combatant[actor].physAttack = stats[0];
    g_BattleState.combatant[actor].magAttack = stats[1];
    g_BattleState.combatant[actor].physDefence = stats[2];
    g_BattleState.combatant[actor].magDefence = stats[3];
    g_BattleState.combatant[actor].physEvade = stats[4];
    g_BattleState.combatant[actor].magEvade = stats[5];
    g_BattleState.combatant[actor].dexterity = stats[6];
    g_BattleState.combatant[actor].luck = stats[7];
    g_BattleState.combatant[actor].curHP = hp;
    g_BattleState.combatant[actor].curMP = mp;
    g_BattleState.combatant[actor].maxHP = maxHp;
    g_BattleState.combatant[actor].maxMP = maxMp;
    BattleQueueEvent(2, actor, 0x18, 1);
    g_BattleWork.party[actor].limitLevel = 0xFF;
}

static void BattleAddStatMult(s32 unitId, s32 deltaPct, s32 statMask);

// attack additional-effect handler for Vincent's transformation Limits; the effect modifier (unkC0) picks the form
void BattleApplyVincentLimitTransform(void) {
    s32 unitId;

    unitId = g_CurrentAction->actorId;
    g_BattleState.combatant[unitId].stateFlags |= 0x10;
    g_BattleState.combatant[unitId].status &= ~(STATUS_CONFU | STATUS_FROG | STATUS_BERSERK);
    g_BattleWork.turn[unitId].turnFlags |= 8;
    BattleAddBattleActionToBattleQueue(unitId, 0, -1, 0, 0);
    D_800F83AB[0] = g_CurrentAction->unkC0;
    switch (g_CurrentAction->unkC0) {
    case 0: // Lvl 1. Galian Beast
        BattleAddStatMult(unitId, 0x14, 0x10);
        BattleAddStatMult(unitId, 0x32, 0x20);
        g_BattleState.combatant[unitId].maxHP = g_BattleState.combatant[unitId].maxHP * 13 / 10;
        break;
    case 1: // Lvl 2. Death Gigas
        BattleAddStatMult(unitId, 0x32, 4);
        BattleAddStatMult(unitId, -0x46, 8);
        BattleAddStatMult(unitId, -0x14, 0x20);
        g_BattleState.combatant[unitId].maxHP *= 2;
        break;
    case 2: // Lvl 3. Hellmasker
        BattleAddStatMult(unitId, 0x32, 4);
        BattleAddStatMult(unitId, 0x32, 0x10);
        break;
    case 3: // Lvl 4. Chaos
        BattleAddStatMult(unitId, 0x64, 4);
        BattleAddStatMult(unitId, 0x64, 8);
        break;
    }
    if (g_BattleState.combatant[unitId].maxHP > g_BattleWork.party[unitId].capHP) {
        g_BattleState.combatant[unitId].maxHP = g_BattleWork.party[unitId].capHP;
    }
    g_BattleState.combatant[unitId].curHP = g_BattleState.combatant[unitId].maxHP;
    BattleUnitCalcSpeed(unitId);
    BattleQueueEvent(2, unitId, 0x18, 1);
}

static s32 func_800B10B4(s32 arg0);

static void func_800AA468(void) {
    s32 temp_s0;
    s32 var_s1;

    var_s1 = g_CurrentAction->attackerStatus;
    if (func_800B10B4(g_CurrentAction->actorId)) {
        var_s1 |= 2;
    }
    temp_s0 = SysCountActiveBits(var_s1 & 0x0400029A);
    temp_s0 += SysCountActiveBits(var_s1 & 0x202000) * 2;
    g_CurrentAction->tmpDamage *= temp_s0 + 1;
}

static void func_800AA4FC(void) {
    s32 var_s0;

    var_s0 = 1;
    if (func_800B10B4(g_CurrentAction->actorId) != 0) {
        var_s0 = 2;
    }
    if (g_CurrentAction->attackerStatus & 0x200000) {
        var_s0 *= 4;
    }
    g_CurrentAction->tmpDamage *= var_s0;
}

// Sets the power from the AP of the attacker's weapon materia: each one counts
// up to its master level, and the total is taken in units of 10000 AP.
void func_800AA574(void) {
    SavePartyMember* pm;
    u32 materia;
    s32 total;
    s32 ap;
    s32 maxAp;
    s32 i;
    s32 j;

    total = 0;
    pm = g_BattleWork.party[g_CurrentAction->actorId].partyMember;
    for (i = 0; i < 8; i++) {
        materia = pm->materia_weapon[i];
        if (materia != -1) {
            ap = materia >> 8;
            maxAp = 0;
            for (j = 0; j < 4; j++) {
                if (g_MateriaData[materia & 0xFF].levelUpApLimits[j] != 0xFFFF) {
                    maxAp = g_MateriaData[materia & 0xFF].levelUpApLimits[j] * 100;
                }
            }
            if (maxAp < ap) {
                ap = maxAp;
            }
            total += ap;
        }
    }
    g_CurrentAction->power = (total / 10000) * g_CurrentAction->unkC4 / 16 + 1;
}

static void func_800AA688(void) {
    s32 var_a0;
    s32 var_a1;

    var_a1 = 1;
    for (var_a0 = 0; var_a0 < NUM_PARTY; var_a0++) {
        if (g_BattleState.combatant[var_a0].status & STATUS_DEATH) {
            var_a1 += 1;
        }
    }
    g_CurrentAction->tmpDamage *= var_a1;
}

static s32 func_800AA6E8(s32 arg0, s32 arg1) {
    arg0 = arg0 < START_ENEMY ? 1 : 0;
    if (arg1 < START_ENEMY) {
        arg0++;
    }
    return arg0 & 1;
}

static s32 BattleGetRndOpponentBit(s32 arg0) {
    s32 var_v0;

    var_v0 = 0xF;
    if (arg0 < START_ENEMY) {
        var_v0 = 0x3F0;
    }
    return BattleOpcodeGetRndBit(g_BattleData.unk14C & var_v0) & 0xFFFF;
}

extern u8 D_800E7BBC[]; // pairs: single-target animation, all-target animation

// Queues the display entry of the current action for the targets in mask.
void func_800AA738(s32 mask) {
    BattleActionQueueEntry* entry;
    s32 animId;
    s32 i;

    entry = BattleActionQueueAlloc();
    g_CurrentAction->unkB8 = SysCountActiveBits(mask);
    entry->actionId = g_CurrentAction->actorId;
    entry->unk1 = g_CurrentAction->unk1C;
    entry->unk5 = g_CurrentAction->unk20;
    if (g_CurrentAction->actorId >= START_ENEMY && (g_CurrentAction->attackerStatus & STATUS_FROG) &&
        entry->unk5 != 0x34) {
        if (g_CurrentAction->cmdIndex == 0x20 && g_CurrentAction->unk24 == 0xFF) {
            entry->unk5 = 0x14;
        } else if (g_CurrentAction->cmdIndex <= 0x20) {
            entry->unk5 = 0x1D;
        }
    }
    if (g_CurrentAction->actorId < NUM_PARTY && (g_CurrentAction->unkB8 >= 2 || (g_CurrentAction->unk90 & 0x20000))) {
        animId = entry->unk5;
        for (i = 0; i < 14; i += 2) {
            if (animId == D_800E7BBC[i]) {
                entry->unk5 = D_800E7BBC[i + 1];
                break;
            }
        }
    }
    entry->unk3 = g_CurrentAction->cmdIndex;
    entry->unk2 = g_CurrentAction->unk24;
    entry->unk8 = (g_CurrentAction->unkB8 >= 2) ? g_CurrentAction->unk64 : g_CurrentAction->unk60;
    entry->unk6 = g_CurrentAction->unk98;
    entry->unk4 = 0;
}

// Cover: a party member in the target's zone may take the hit for it.
void func_800AA950(BattleQueueTargetEntry* entry) {
    s32 target;
    s32 cover;
    s32 candidates;
    s32 flags;
    s32 i;
    s32 zone;
    u16 zoneMask;

    target = entry->targetId;
    for (zone = 0; zone < NUM_ZONES; zone++) {
        zoneMask = g_BattleData.unitZoneMask[zone];
        if ((zoneMask >> target) & 1) {
            break;
        }
    }
    if (target >= 3 || !g_CurrentAction->power || target == g_CurrentAction->actorId || g_CurrentAction->unkB8 != 1) {
        return;
    }
    flags = g_CurrentAction->unk80[0] | g_CurrentAction->unk80[1] | g_CurrentAction->unk80[2];
    if (g_CurrentAction->unk6C & 4 || flags & 0x800) {
        return;
    }
    if (g_CurrentAction->cmdIndex == 0x20 && g_CurrentAction->unk24 != 0xFF) {
        return;
    }
    candidates = 0;
    for (i = 0; i < 3; i++) {
        if (g_BattleWork.turn[i].turnFlags & 8 || !((zoneMask >> i) & 1)) {
            continue;
        }
        cover = g_ActiveCharacters[i].coverChance;
        if (!cover || g_CurrentAction->actorId == i || target == i || g_BattleState.combatant[i].status & 0x86805C45) {
            continue;
        }
        if ((u8)SysGetRandomByteRange(100) < cover) {
            candidates |= 1 << i;
        }
    }
    candidates = SysSelectRandomBit(candidates & g_BattleState.playerUnitMask);
    if (candidates) {
        entry->targetId = SysGetLsbNumber(candidates);
        entry->attackerId = target;
        g_BattleState.combatant[entry->targetId].coverTargetSlot = g_BattleState.combatant[target].formationIndex;
    }
}

extern u16 D_800F4924[];
void func_800A2B28(s32 arg0);
static void BattleDropDyingEnemiesFromTargets(void);
static void BattleMainDmgCalculation(s32 arg0, s32 arg1);
static void func_800AB9C4(s32 arg0, s32 arg1);
void func_800ACA4C(s32 arg0);
s32 func_800ACB98(void);
void BattleSetFormulaAndBaseDmg(void);

void BattleActionType09(void) {
    s32 i;
    s32 j;
    s32 mask;
    s32 pick;
    s32 cmd;
    s32 targets;
    s32 action;
    s32 k;

    D_800F4920 = 0;
    if (g_CurrentAction->unk20 == -1) {
        return;
    }
    cmd = g_CurrentAction->unkDC;
    if (cmd != -1) {
        func_800ACA4C(cmd);
        return;
    }
    if (g_CurrentAction->cmdIndex < 0x21 && func_800ACB98()) {
        return;
    }
    if (g_CurrentAction->unkF0) {
        func_800A2B28(g_CurrentAction->unkF0);
    }
    g_CurrentAction->unkEC = g_CurrentAction->allowedTargetsMask;
    g_CurrentAction->unkC4 = g_CurrentAction->power;
    if (--g_CurrentAction->unkB4 != -1) {
        do {
            for (i = 0; i < 8; i++) {
                action = g_CurrentAction->unkD0[i];
                if (action != 0xFF) {
                    g_CurrentAction->unkD0[i] = 0xFF;
                    g_CurrentAction->unk98 = g_CurrentAction->absoluteActionIndex = action & ~0x80;
                    g_CurrentAction->targetFlags = 0xFF;
                    func_800A8E34();
                    if (action & 0x80) {
                        g_CurrentAction->unk6C &= ~0x2000;
                    }
                    break;
                }
            }
            D_800F4958 = 0;
            g_CurrentAction->allowedTargetsMask = g_CurrentAction->unkEC;
            g_CurrentAction->unkFC = g_CurrentAction->unkB0;
            func_800AF9C8();
            BattleDropDyingEnemiesFromTargets();
            if (g_CurrentAction->unk90 & 0x80000) {
                for (i = 0; i < 10; i++) {
                    if ((g_CurrentAction->allowedTargetsMask >> i) & 1 && g_BattleState.combatant[i].status & 1) {
                        g_CurrentAction->allowedTargetsMask &= ~(1 << i);
                    }
                }
                if (!g_CurrentAction->allowedTargetsMask) {
                    func_800A2CC4(g_CurrentAction->unk20);
                    break;
                }
            } else if (!g_CurrentAction->allowedTargetsMask) {
                func_800ACA4C(g_CurrentAction->unkDC);
                break;
            }
            for (i = 0; i < 10; i++) {
                D_800F4938[i] = 0;
                D_800F494C[i] = -1;
            }
            BattleSetFormulaAndBaseDmg();
            D_800F4920 |= 9;
            D_800F4938[g_CurrentAction->actorId] = g_CurrentAction->allowedTargetsMask;
            while (D_800F4920 & 1) {
                if (D_800F4920 & 6) {
                    D_800F4920 &= ~2;
                    if (g_CurrentAction->cmdIndex != 3) {
                        g_CurrentAction->unk1C = 3;
                    }
                }
                for (i = 0; i < 10; i++) {
                    D_800F4924[i] = D_800F4938[i];
                    D_800F4938[i] = 0;
                }
                for (i = 0; i < 10; i++) {
                    targets = D_800F4924[i];
                    if (targets) {
                        g_CurrentAction->unkF4 = i;
                        g_CurrentAction->unkE0 = 0;
                        g_CurrentAction->unkB0 = g_CurrentAction->unkFC;
                        func_800A2EFC();
                        func_800AA738(targets);
                        do {
                            g_CurrentAction->allowedTargetsMask = targets;
                            pick = g_CurrentAction->unkB0 != 0;
                            if (g_CurrentAction->unkAC && (g_CurrentAction->targetFlags & 0xC) != 4) {
                                pick = 1;
                            }
                            if (g_CurrentAction->targetFlags & 0x80) {
                                pick = 1;
                            }
                            if (g_CurrentAction->cmdIndex == 3) {
                                pick = 0;
                            }
                            if (pick) {
                                g_CurrentAction->allowedTargetsMask =
                                    SysSelectRandomBit(g_CurrentAction->allowedTargetsMask);
                            }
                            for (j = 0; j < 10; j++) {
                                if ((g_CurrentAction->allowedTargetsMask >> j) & 1) {
                                    BattleMainDmgCalculation(i, j);
                                }
                            }
                        } while (g_CurrentAction->unkB0 && --g_CurrentAction->unkB0);
                        func_800A317C();
                        func_800A8E84(5);
                    }
                }
                for (i = 0; i < 10; i++) {
                    if (g_BattleWork.turn[i].action09Data1) {
                        func_800AB9C4(i, 0);
                    }
                    if (g_BattleWork.turn[i].action09Data2) {
                        func_800AB9C4(i, 1);
                    }
                }
                if (!(D_800F4920 & 2)) {
                    if (g_CurrentAction->unkAC && --g_CurrentAction->unkAC) {
                        mask = g_CurrentAction->allowedTargetsMask;
                        if (g_CurrentAction->cmdIndex == 3) {
                            mask = g_BattleData.unk14C & 0x3F0;
                        }
                        if (mask) {
                            for (k = 0; k < 10; k++) {
                                if (g_BattleState.combatant[k].status & 1) {
                                    mask &= ~(1 << k);
                                }
                            }
                            D_800F4938[g_CurrentAction->actorId] = mask;
                            if (!mask) {
                                g_CurrentAction->unkAC = 0;
                            }
                        }
                        if (g_CurrentAction->unkAC) {
                            D_800F4920 |= 4;
                        } else {
                            D_800F4920 &= ~1;
                        }
                    } else {
                        D_800F4920 &= ~1;
                    }
                }
                if (!(g_CurrentAction->unk90 & 0x1000)) {
                    g_CurrentAction->unk60 = -1;
                } else {
                    g_CurrentAction->unk60 = -4;
                }
                g_CurrentAction->unk64 = g_CurrentAction->unk60;
            }
            if (g_CurrentAction->unk20 == 0x18) {
                g_CurrentAction->unk20 = 0x19;
            } else if (g_CurrentAction->unk20 == 0x19) {
                g_CurrentAction->unk20 = 0x1A;
            } else if (g_CurrentAction->unk20 == 0x1A) {
                g_CurrentAction->unk20 = 0x1B;
            } else if (g_CurrentAction->unk20 == 0x16) {
                g_CurrentAction->unk20 = 0x17;
                g_CurrentAction->unkEC = g_CurrentAction->allowedTargetsMask;
            }
        } while (--g_CurrentAction->unkB4 != -1);
    }
    if (g_CurrentAction->unk90 & 0x10000) {
        func_800A2CC4(0x47);
    }
    if (g_CurrentAction->unkE4 != -1) {
        BattleQueueIntroCamera(g_CurrentAction->unkE4);
    }
}

void BattleResolveAffinityPreDamage(void) {
    s32 tmp;

    if (g_CurrentAction->affinityFlags & AFFINITY_ABSORB) {
        tmp = g_CurrentAction->unk238[1];
        g_CurrentAction->unk238[1] = g_CurrentAction->unk238[0];
        g_CurrentAction->unk238[0] = tmp;

        if (tmp & 1) {
            g_CurrentAction->unk238[0] = tmp & ~1;
            g_CurrentAction->affinityFlags = AFFINITY_DEATH;
        }
        if (g_CurrentAction->unk238[1] & 1) {
            g_CurrentAction->unk238[1] &= ~1;
            g_CurrentAction->affinityFlags = AFFINITY_FULL_CURE;
        }
    }

    if (g_CurrentAction->affinityFlags & AFFINITY_DEATH) {
        switch (g_CurrentAction->unkA4) {
        case 3:
        case 4:
            if ((u8)SysGetRandomByteRange(0x20) >= g_CurrentAction->power) {
                g_CurrentAction->affinityFlags = (g_CurrentAction->affinityFlags & ~AFFINITY_DEATH) | AFFINITY_NULLIFY;
            }
            break;
        }
    }

    if (g_CurrentAction->power == 0) {
        if (g_CurrentAction->affinityFlags & AFFINITY_DOUBLE) {
            g_CurrentAction->attackPercent *= 2;
        }
        if (g_CurrentAction->affinityFlags & AFFINITY_HALF) {
            g_CurrentAction->attackPercent >>= 1;
        }
    }
}

void BattleResolveAffinityPostDamage(void) {
    if (g_CurrentAction->affinityFlags & AFFINITY_ABSORB) {
        g_CurrentAction->damageFlags ^= 1;
    } else {
        if (g_CurrentAction->affinityFlags & AFFINITY_DOUBLE) {
            g_CurrentAction->tmpDamage *= 2;
        }
        if (g_CurrentAction->affinityFlags & AFFINITY_HALF) {
            g_CurrentAction->tmpDamage++;
            g_CurrentAction->tmpDamage >>= 1;
        }
    }

    if (g_CurrentAction->affinityFlags & AFFINITY_DEATH) {
        if (g_CurrentAction->targetStatus & STATUS_DEATH) {
            g_CurrentAction->unk218 |= 3;
            func_800ACA24();
        } else {
            g_CurrentAction->unk250 = -2;
            g_CurrentAction->unk238[0] |= 1;
            g_CurrentAction->unk238[1] &= ~1;
            g_CurrentAction->unk218 &= ~2;
            g_CurrentAction->damageFlags &= ~1;
        }
    } else if (g_CurrentAction->affinityFlags & AFFINITY_FULL_CURE) {
        g_BattleState.combatant[g_CurrentAction->targetId].curHP =
            g_BattleState.combatant[g_CurrentAction->targetId].maxHP;
        g_BattleState.combatant[g_CurrentAction->targetId].curMP =
            g_BattleState.combatant[g_CurrentAction->targetId].maxMP;

        g_CurrentAction->damageFlags = 1;
        g_CurrentAction->unk250 = -3;
        g_CurrentAction->unk218 &= ~2;
        g_CurrentAction->unk238[0] &= ~1;
    } else if (g_CurrentAction->affinityFlags & AFFINITY_NULLIFY) {
        if ((g_CurrentAction->unk244 != 0) || (g_CurrentAction->elements & 8)) {
            g_CurrentAction->unk218 |= 1;
        }
        func_800ACA24();
    }
}

static void BattleDropDyingEnemiesFromTargets(void) {
    s32 mask;
    s32 i;

    if (!(g_CurrentAction->unk90 & 0x10) && g_CurrentAction->actorId < NUM_PARTY &&
        ((g_CurrentAction->elements & 0x1C00) || g_CurrentAction->cmdIndex == 5)) {
        mask = g_CurrentAction->allowedTargetsMask;
        for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
            if (g_BattleState.combatant[i].formationRow >= 16) {
                mask &= ~(1 << i);
            }
        }
        if (mask != g_CurrentAction->allowedTargetsMask) {
            if (g_ActiveCharacters[g_CurrentAction->actorId].characterFlags & 4) {
                g_CurrentAction->unk90 |= 0x20000;
            } else {
                g_CurrentAction->allowedTargetsMask = mask;
                if (mask == 0) {
                    g_CurrentAction->unkDC = 0x77;
                }
            }
        }
    }
}

static void BattleLearnEnemySkill(void) {
    u16 id;
    s32 bit = 1 << (g_CurrentAction->absoluteActionIndex - 0x48);

    if (!(g_BattleData.flags & 0x40)) {
        if (!(g_CurrentAction->partyWork->enemySkillMateriaData & bit)) {
            g_CurrentAction->partyWork->enemySkillMateriaData |= bit;
            id = (u16)g_CurrentAction->absoluteActionIndex;
            BattleAddStringToDisplay(g_CurrentAction->targetId, 0x73, 1, &id);
            BattleQueueEvent(2, g_CurrentAction->targetId, 0x12, id);
            g_CurrentAction->hurtAnimScript = 0xA;
        }
    }
}

void func_800AB830(s32 arg0, s32 arg1) {
    BattleQueueTargetEntry* entry;
    s32 damage;
    u16 flags = 1;

    if (arg1 != 0) {
        damage = g_BattleWork.turn[arg0].action09Data2;
        g_BattleWork.turn[arg0].action09Data2 = 0;
    } else {
        damage = g_BattleWork.turn[arg0].action09Data1;
        g_BattleWork.turn[arg0].action09Data1 = 0;
    }

    g_CurrentAction->targetId = arg0;
    g_CurrentAction->damageFlags = arg1 != 0 ? 4 : 0;

    if (damage < 0) {
        damage = -damage;
        g_CurrentAction->damageFlags |= 1;
    }

    if (BattleIsDamageNullified(arg0) != 0) {
        damage = 0;
    }

    g_CurrentAction->tmpDamage = damage;
    BattleApplyDamageAndChargeLimitGauge();

    if (g_BattleState.combatant[arg0].status & STATUS_DEATH) {
        flags |= 4;
        g_CurrentAction->unk7C |= 1 << arg0;
    }

    entry = BattleQueue2GetPtr();
    entry->targetId = arg0;
    entry->attackerId = arg0;
    entry->hurtAnimScript = 0x2E;
    entry->flags = flags;
    entry->targetStatus = g_BattleState.combatant[arg0].status;
    BattleCreateImpactData(entry, g_CurrentAction->tmpDamage, g_CurrentAction->damageFlags, -1, -1);
}

static void func_800AB9C4(s32 arg0, s32 arg1) {
    BattleActionQueueEntry* temp_v0;

    if (!(g_BattleState.combatant[arg0].status & STATUS_DEATH)) {
        temp_v0 = BattleActionQueueAlloc();
        temp_v0->unk1 = 1;
        temp_v0->unk5 = 0x2E;
        temp_v0->actionId = arg0;
        temp_v0->unk3 = 0;
        temp_v0->unk2 = 0;
        temp_v0->unk8 = -1;
        temp_v0->unk6 = 0;
        temp_v0->unk4 = 0;
        func_800AB830(arg0, arg1);
        func_800A317C();
    }
}

void BattleCreateImpactData(
    BattleQueueTargetEntry* entry, s16 damage, u16 damageFlags, s16 impactSfxId, s16 impactEffectId) {
    s32 targetId = entry->targetId;

    BattleImpactData* impactData = BattleAllocImpactData(entry);
    impactData->damage = damage;
    impactData->damageFlags = damageFlags;
    impactData->impactSfxId = impactSfxId;
    impactData->impactEffectId = impactEffectId;
    impactData->currentHp = g_BattleState.combatant[targetId].curHP;
    impactData->currentMp = g_BattleState.combatant[targetId].curMP;
}

// mutually exclusive status pairs -- row 0 Slow/Haste, row 1 Sadness/Fury.
// BattleMainDmgCalculation queues the partner for removal when one is applied; for
// row 1 an already-held partner cancels the incoming status instead
const s32 D_800A03A0[2][2] = {{0x200, 0x100}, {0x010, 0x020}};

static void BattleMainDmgCalculation(s32 arg0, s32 arg1) {
    BattleQueueTargetEntry* act;
    s32 cap;
    s32 capMP;
    s32 oldStatus;
    s32 newStatus;
    s32 mask;
    s32 flags;
    s32 bounceTarget;
    s32 i;
    s32 j;
    s32 isReflected;
    BattleTurnWork* entry;

    // grab a free action-result slot, tag it attacker/target, clear the
    // "just processed" marker on the target
    act = BattleQueue2GetPtr();
    act->targetId = arg1;
    act->attackerId = arg0;
    act->flags = 0;
    g_BattleState.combatant[arg1].coverTargetSlot = 0xFF;
    func_800AA950(act);
    BattleCalcTargStats(act->targetId);
    if (act->targetId != arg1) {
        // target got redirected (e.g. covered by another actor) -- flag it
        func_800A3240();
        g_CurrentAction->unk218 |= 0x20;
    }

    // reload the (possibly redirected) target id, then run the damage/effect
    // calculation pipeline for this hit
    arg1 = g_CurrentAction->targetId;
    BattleCalcAffinityFlags();
    BattleResolveAffinityPreDamage();
    if (g_CurrentAction->elements & 0x200) {
        g_CurrentAction->damageFlags |= 1;
    }
    if (!(g_CurrentAction->unk6C & 1)) {
        g_CurrentAction->damageFlags |= 4;
    }
    if (g_BattleState.combatant[arg1].stateFlags & 0x4000) {
        // target already marked -- treat as an automatic miss/no-effect
        g_CurrentAction->unk218 |= 1;
    }
    if (!(g_CurrentAction->unk218 & 1)) {
        BattleDmgFormulaRun();
    }
    func_800A8E84(3);
    if (g_CurrentAction->power == 0) {
        g_CurrentAction->unk218 |= 2;
    }
    if (func_800ACD88(arg1) != 0) {
        g_CurrentAction->affinityFlags = AFFINITY_NULLIFY;
    }

    // Reflect check: bounce the effect back instead of applying it here
    isReflected = 0;
    BattleResolveAffinityPostDamage();
    if (!(g_CurrentAction->unk6C & 0x200) && !((D_800F4958 >> arg1) & 1)) {
        isReflected = (g_CurrentAction->targetStatus >> 18) & 1;
    }
    if (!(g_CurrentAction->unk6C & 0x100) && !isReflected && !(g_CurrentAction->targetStatus & STATUS_DEATH) &&
        !(g_CurrentAction->affinityFlags & (AFFINITY_DEATH | AFFINITY_ABSORB | AFFINITY_FULL_CURE))) {
        g_CurrentAction->unk218 |= 1;
    }

    if (!(g_CurrentAction->unk218 & 1)) {
        // hit actually lands on the target
        g_CurrentAction->unkE0++;
        act->flags |= 1;
        func_800A8E84(4);
        if (g_CurrentAction->actorId != arg1) {
            g_CurrentAction->unk78 |= 1 << arg1;
        }
        if ((g_CurrentAction->unk218 & 4) && (g_CurrentAction->unkB0 < 9)) {
            func_800A2974();
        }
        if (isReflected) {
            // pick who the effect bounces to (self, or a cycled ally) and
            // flag the reflect on the caster's status entry
            if (func_800AA6E8(arg0, arg1) != 0) {
                bounceTarget = arg0;
            } else {
                if (D_800F494C[arg1] == -1) {
                    D_800F494C[arg1] = SysGetLsbNumber(BattleGetRndOpponentBit(arg1));
                }
                bounceTarget = D_800F494C[arg1];
            }
            D_800F4920 |= 2;
            D_800F4938[arg1] |= 1 << bounceTarget;
            func_800ACA24();
            entry = g_CurrentAction->turnWork;
            if (entry->statusProtectionMask & 0x40000) {
                D_800F4958 |= 1 << arg1;
            } else if (entry->unk28 != 0) {
                entry->unk28--;
            } else {
                g_CurrentAction->unk238[1] |= 0x40000;
            }
            g_CurrentAction->unk218 |= 2;
            act->flags |= 2;
            if (arg1 < NUM_PARTY) {
                g_CurrentAction->hurtAnimScript = 0xA;
            }
        }
        if (g_CurrentAction->unk218 & 0x4000) {
            act->flags |= 0x10;
        }
        if (g_CurrentAction->unk218 & 0x8000) {
            act->flags |= 0x20;
        }
    } else {
        // hit missed/had no effect -- wipe any accumulated status/damage
        func_800ACA24();
    }

    // clamp the computed damage to this target's HP or MP cap
    if (arg1 < NUM_PARTY) {
        cap = g_BattleWork.party[arg1].capHP;
        capMP = g_BattleWork.party[arg1].capMP;
    } else {
        cap = 9999;
        capMP = 999;
    }
    if (g_CurrentAction->damageFlags & 4) {
        cap = capMP;
    }
    if (cap < g_CurrentAction->tmpDamage) {
        g_CurrentAction->tmpDamage = cap;
    }
    if (BattleIsDamageNullified(arg1) != 0) {
        g_CurrentAction->tmpDamage = 0;
    }
    if (g_CurrentAction->tmpDamage != 0) {
        // All Lucky 7s: force the damage display to the "7777" value
        cap = g_BattleWork.turn[g_CurrentAction->actorId].prevHP;
        if (cap == 0x1E61) {
            g_CurrentAction->tmpDamage = cap;
        }
    }

    // pick which damage-number/message params to show for this hit
    flags = g_CurrentAction->unk218;
    if (!(flags & 3)) {
        if (!(g_CurrentAction->damageFlags & 1) && (g_CurrentAction->actorId != arg1)) {
            g_CurrentAction->unkA8 |= 1 << arg1;
        }
        if (g_CurrentAction->unk250 == -1) {
            g_CurrentAction->unk250 = g_CurrentAction->tmpDamage;
        }
        g_CurrentAction->unk24C = g_CurrentAction->unk68;
        if (g_CurrentAction->damageFlags & 2) {
            g_CurrentAction->unk248 = g_CurrentAction->unk58;
        } else {
            g_CurrentAction->unk248 = g_CurrentAction->unk54;
        }
        if ((g_CurrentAction->damageFlags & 1) || (g_CurrentAction->unk250 == 0)) {
            g_CurrentAction->hurtAnimScript = 0x33;
        } else {
            func_800AC6B4(0);
        }
    } else if (flags & 1) {
        g_CurrentAction->unk248 = g_CurrentAction->unk5C;
    } else {
        g_CurrentAction->unk248 = g_CurrentAction->unk54;
        if (g_CurrentAction->affinityFlags & AFFINITY_DEATH) {
            func_800AC6B4(0);
        }
    }

    if (!(g_CurrentAction->unk218 & 1)) {
        // apply the pending status changes, honoring immunities (mask) and
        // the mutually-exclusive status pairs (Slow/Haste, Sadness/Fury)
        mask = ~g_CurrentAction->targetProtectionStatus;
        oldStatus = g_CurrentAction->targetStatus;
        newStatus = oldStatus;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                if (g_CurrentAction->unk238[0] & D_800A03A0[i][j]) {
                    if ((i == 1) && (newStatus & D_800A03A0[1][j ^ 1])) {
                        // e.g. casting Fury on an already-Sad target just
                        // cancels the Sadness instead of stacking
                        g_CurrentAction->unk238[0] &= ~D_800A03A0[1][j];
                    }
                    // queue the paired status for removal
                    g_CurrentAction->unk238[1] |= D_800A03A0[i][j ^ 1];
                }
            }
        }
        if (g_CurrentAction->unk250 == -2) {
            mask |= 1;
        }
        // apply / remove / toggle against the immunity mask
        newStatus |= g_CurrentAction->unk238[0] & mask;
        newStatus &= ~(g_CurrentAction->unk238[1] & mask);
        newStatus ^= g_CurrentAction->unk238[2] & mask;
        g_CurrentAction->targetStatus = newStatus;
        g_BattleState.combatant[arg1].status = newStatus;
        if (oldStatus != newStatus) {
            if (newStatus & g_CurrentAction->unk244) {
                if (g_CurrentAction->actorId != arg1) {
                    g_CurrentAction->unkA8 |= 1 << arg1;
                }
            }
            if ((oldStatus ^ newStatus) & STATUS_DEATH) {
                // Death bit flipped -- pick the death/revive message
                func_800AC6B4(oldStatus & STATUS_DEATH);
            } else {
                act->flags |= 8;
            }
        } else {
            g_CurrentAction->unk218 |= 0x800000;
        }
    } else {
        g_CurrentAction->unk218 |= 0x800000;
    }

    BattleApplyDamageAndChargeLimitGauge();
    if ((g_CurrentAction->unk218 & 0x40001) == 0x40001) {
        g_CurrentAction->unk218 &= ~2;
    }
    if (!(g_CurrentAction->unk218 & 2)) {
        // queue the hit's damage/message display
        BattleCreateImpactData(act, g_CurrentAction->unk250, g_CurrentAction->damageFlags, g_CurrentAction->unk248,
                               g_CurrentAction->unk24C);
    } else if (g_CurrentAction->unk218 & 0x800000) {
        BattleQueueUnassignedResultDisplay(act);
    }
    if (!(g_CurrentAction->unk6C & 0x10)) {
        BattleApplyDefaultAbsorbEffect();
    }
    if (g_CurrentAction->unk90 & 0x80) {
        // HP-absorb / MP-absorb bonus effects
        func_800AD324(g_CurrentAction->unkF4, g_CurrentAction->targetId, g_CurrentAction->tmpDamage / 100, 1);
    }
    if (g_CurrentAction->unk90 & 0x40) {
        func_800AD324(g_CurrentAction->unkF4, g_CurrentAction->targetId, g_CurrentAction->tmpDamage / 10, 2);
    }
    if (arg1 < NUM_PARTY && g_CurrentAction->actorId >= START_ENEMY) {
        if (g_CurrentAction->partyWork->enemySkillMateriaData && (g_CurrentAction->cmdIndex == 0xD)) {
            BattleLearnEnemySkill();
        }
    }

    // finalize the action-result descriptor for whatever consumes it next
    act->targetStatus = g_BattleState.combatant[arg1].status;
    act->hurtAnimScript = g_CurrentAction->hurtAnimScript;
    if (g_CurrentAction->unk218 & 0x20) {
        act->hurtAnimScript = 9;
    }
    if (g_BattleState.combatant[arg1].status & STATUS_DEATH) {
        // target just died -- mark it and re-queue a death message if the
        // current message slot isn't already showing one
        act->flags = (act->flags | 4) & ~8;
        g_CurrentAction->unk7C |= 1 << arg1;
        if (g_CurrentAction->cmdIndex == 0x1A) {
            if (g_BattleData.actors[arg1].D_801636BC < 0x11) {
                g_BattleData.actors[arg1].D_801636BC = 8;
            }
            BattleCreateImpactData(act, -2, 0, g_CurrentAction->unk248, g_CurrentAction->unk68);
        }
    }
}

void func_800AC6B4(s32 arg0) {
    if (arg0 != 0) {
        if (g_CurrentAction->targetId >= 4) {
            g_CurrentAction->hurtAnimScript = 0x39;
        }
    } else {
        if (g_CurrentAction->targetStatus & STATUS_STOP) {
            g_CurrentAction->hurtAnimScript = 0x30;
        } else if (g_CurrentAction->targetStatus & STATUS_FROG) {
            g_CurrentAction->hurtAnimScript = 5;
        } else {
            g_CurrentAction->hurtAnimScript = func_800A2D0C();
        }
    }
}

void BattleCalcTargStats(s32 arg0) {
    s32 i;

    g_CurrentAction->targetId = arg0;
    g_CurrentAction->targetEnemyId = -1;
    g_CurrentAction->unk21C = 0;
    g_CurrentAction->damageFlags = 0;
    g_CurrentAction->targetDefense = 0;
    g_CurrentAction->tmpDamage = 0;
    g_CurrentAction->unk234 = 0;
    g_CurrentAction->unk218 = g_CurrentAction->unk90;
    g_CurrentAction->attackPercent = g_CurrentAction->unk3C;
    g_CurrentAction->hurtAnimScript = g_BattleState.combatant[arg0].unk56;
    g_CurrentAction->targetStatus = g_BattleState.combatant[arg0].status;
    g_CurrentAction->targetLevel = g_BattleState.combatant[arg0].level;
    g_CurrentAction->targetHP = g_BattleState.combatant[arg0].curHP;
    g_CurrentAction->targetMP = g_BattleState.combatant[arg0].curMP;
    g_CurrentAction->turnWork = &g_BattleWork.turn[arg0];

    if (arg0 < NUM_PARTY) {
        g_CurrentAction->partyWork = &g_BattleWork.party[arg0];
    } else {
        g_CurrentAction->partyWork = -1;
    }

    g_CurrentAction->unk248 = -1;
    g_CurrentAction->unk24C = -1;
    g_CurrentAction->unk250 = -1;

    func_800ACA24();

    if (g_CurrentAction->power == 0) {
        g_CurrentAction->hurtAnimScript = 0x33;
    }

    if (func_800ACE88()) {
        g_CurrentAction->unk244 = 0;
        for (i = 0; i < 3; i++) {
            g_CurrentAction->unk238[i] = g_CurrentAction->unk80[i];
            if (i == 0 && (g_CurrentAction->targetStatus & STATUS_PETRIFY)) {
                g_CurrentAction->unk238[i] = 0;
            }
            g_CurrentAction->unk244 |= g_CurrentAction->unk238[i];
        }
    } else if (g_CurrentAction->power == 0) {
        g_CurrentAction->unk218 |= 1;
    }

    g_CurrentAction->targetProtectionStatus =
        BattleGetStatusProtectionMask(g_CurrentAction->targetId, 1, g_CurrentAction->unk238[1] & 1);
    if (g_CurrentAction->unk6C & 0x400) {
        if (!(g_CurrentAction->unk6C & 4)) {
            g_CurrentAction->targetDefense =
                BattleApplyStatMult(arg0, g_BattleState.combatant[arg0].physDefence, STAT_MULT_PHYS_DEFENCE);
        } else {
            g_CurrentAction->targetDefense =
                BattleApplyStatMult(arg0, g_BattleState.combatant[arg0].magDefence, STAT_MULT_MAG_DEFENCE);
        }
    }

    if (g_CurrentAction->targetDefense > 0x200) {
        g_CurrentAction->targetDefense = 0x200;
    }

    if (arg0 >= START_ENEMY) {
        g_CurrentAction->targetEnemyId = g_BattleData.activeEncounter.formation[arg0 - START_ENEMY].enemyID;
    }
}

void func_800ACA24(void) {
    g_CurrentAction->unk238[0] = 0;
    g_CurrentAction->unk238[1] = 0;
    g_CurrentAction->unk238[2] = 0;
    g_CurrentAction->unk244 = 0;
    g_CurrentAction->affinityFlags = 0;
    g_CurrentAction->tmpDamage = 0;
}

void func_800ACA4C(s32 arg0) {
    u16 strArgs[2];
    s32 animId = 3;
    u8 formationIndex;

    // Pick the animation ID based on the current command; default is a two part effect (3 -> 4)
    switch (g_CurrentAction->cmdIndex) {
    case CMD_MAGIC:
        animId = 0x38;
        break;
    case CMD_SUMMON:
        animId = 0x36;
        break;
    case CMD_ENEMY_SKILL:
        animId = 0x37;
        break;
    case CMD_LIMIT:
        animId = 0x35;
        break;
    }

    if (g_CurrentAction->actorId < NUM_PARTY) {
        func_800A2CC4(animId);
        if (arg0 != -1) {
            BattleQueueIntroCamera(arg0);
            func_800A2CC4(0x3B);
        }
        if (animId == 3) {
            func_800A2CC4(4);
        }
    } else if (arg0 != -1) {
        strArgs[0] = g_CurrentAction->actorId;
        strArgs[1] = -1;
        formationIndex = g_BattleWork.turn[g_CurrentAction->actorId].formationIndex;
        if (formationIndex != 0xFF) {
            strArgs[1] = formationIndex;
        }
        BattleAddStringToDisplay(g_CurrentAction->actorId, arg0, 1, (s16*)strArgs);
    }
}

// Checks if an action can be performed for a unit, and deducts the required MP cost
// stateFlags & 0x400 skips the MP cost and various checks (also skipped when unk20 == 0x34)
// Returns 1 if the action is cancelled due to status effects or insufficient MP, 0 otherwise
s32 func_800ACB98(void) {
    s32 blocked;
    s32 result;
    s32 msg;

    result = 0;
    if (!(g_BattleState.combatant[g_CurrentAction->actorId].stateFlags & 0x400) && (g_CurrentAction->unk20 != 0x34)) {
        blocked = 0;

        if (g_CurrentAction->attackerStatus & STATUS_SILENCE) {
            switch (g_CurrentAction->cmdIndex) {
            case CMD_MAGIC:
            case CMD_SUMMON:
            case CMD_ENEMY_SKILL:
            case CMD_W_MAGIC:
            case CMD_W_SUMMON:
                blocked = 1;
                break;
            case CMD_ENEMY_ATTACK:
                if (g_CurrentAction->unk38 != 0) {
                    blocked = 1;
                }
                break;
            }
        }

        if (g_CurrentAction->attackerStatus & STATUS_FROG) {
            switch (g_CurrentAction->cmdIndex) {
            case CMD_ATTACK:
            case CMD_ITEM:
                break;
            case CMD_MAGIC:
            case CMD_W_MAGIC:
                // Toad can still be cast while a frog
                if (g_CurrentAction->absoluteActionIndex != 0xA) {
                    blocked = 1;
                }
                break;
            case CMD_ENEMY_ATTACK:
                if (g_CurrentAction->unk38 != 0) {
                    blocked = 1;
                }
                break;
            default:
                blocked = 1;
                break;
            }
        }

        msg = -1;
        if (blocked == 0) {
            if (g_BattleState.combatant[g_CurrentAction->actorId].curMP >= g_CurrentAction->unk38) {
                g_BattleState.combatant[g_CurrentAction->actorId].curMP -= g_CurrentAction->unk38;
            } else {
                msg = (g_CurrentAction->actorId < NUM_PARTY) ? 0x5B : 0x5C;
                func_800ACA4C(msg);
                result = 1;
            }
        } else {
            func_800ACA4C(msg);
            result = 1;
        }
    }
    g_CurrentAction->unk38 = 0;
    return result;
}

s32 func_800ACD88(s32 arg0) {
    s32 result;
    s32 flags;

    result = 0;
    if (g_CurrentAction->unk6C & 4) {
        flags = g_BattleState.combatant[arg0].stateFlags & 0x200;
        result = flags != 0;
    } else if (g_BattleState.combatant[arg0].stateFlags & 0x100) {
        result = 1;
    }

    return result;
}

static s32 BattleIsDamageNullified(s32 arg0) {
    return func_800ACD88(arg0) != 0 || (g_BattleState.combatant[arg0].status & (STATUS_PEERLESS | STATUS_PETRIFY)) != 0;
}

// Rolls the chance to inflict the action's statuses on the current target.
s32 func_800ACE88(void) {
    s32 chance;
    s32 diff;
    s32 statuses;
    s32 result;

    chance = g_CurrentAction->unk8C;
    diff = (u8)g_BattleState.combatant[g_CurrentAction->actorId].magAttack -
           g_BattleState.combatant[g_CurrentAction->targetId].magDefence;
    statuses = g_CurrentAction->unk80[0] | g_CurrentAction->unk80[1] | g_CurrentAction->unk80[2];
    result = 1;
    // Dead code: diff is clamped and never read again. The compiler keeps only
    // the subtraction. The upper bound is read from memory (a constant gives
    // another schedule), but the load is dropped too, so the binary does not
    // show which value it was: unk94 is a stand-in that gives the same code.
    if (diff > g_CurrentAction->unk94) {
        diff = g_CurrentAction->unk94;
    } else if (diff < 0) {
        diff = 0;
    }
    if ((g_CurrentAction->targetStatus & STATUS_FROG) == statuses) {
        chance = 0xFC;
    }
    if ((g_CurrentAction->targetStatus & STATUS_SMALL) == statuses) {
        chance = 0xFC;
    }
    if (g_CurrentAction->targetId < NUM_PARTY && (statuses & 0x900100)) {
        chance = 0xFC;
    }
    if (chance < 0xFC) {
        chance += chance * g_CurrentAction->unkE8 / 100;
        if ((g_CurrentAction->targetFlags & 0xC) != 4 && g_CurrentAction->unkB8 >= 2) {
            chance = chance * 2 / 3;
        }
        if (g_CurrentAction->unkAC) {
            chance >>= 1;
        }
        if ((SysGetRandomByteRange(100) & 0xFF) + 1 >= chance) {
            result = 0;
        }
    }
    if ((statuses & STATUS_DEATH) && ((g_BattleSceneContext.unk1E88 >> g_CurrentAction->targetId) & 1)) {
        result = 0;
    }
    return result;
}

// arg0 never got a ring slot from BattleAllocImpactData (still unassigned) --
// queue a placeholder display entry via BattleCreateImpactData anyway. targetProtectionStatus here
// is the same status-immunity mask BattleMainDmgCalculation (this function's only
// caller) uses earlier.
static void BattleQueueUnassignedResultDisplay(BattleQueueTargetEntry* entry) {
    s8 impactEffectId;

    if ((g_CurrentAction->unk80[0] | g_CurrentAction->unk80[1] | g_CurrentAction->unk80[2]) &
        ~g_CurrentAction->targetProtectionStatus) {
        impactEffectId = entry->extraDataIndex;
        if (impactEffectId == -1) {
            BattleCreateImpactData(entry, -1, 0, -1, impactEffectId);
        }
    }
}

// Applies the pending damage or healing to the target, and fills the limit
// bar of a party member that an enemy hit.
void BattleApplyDamageAndChargeLimitGauge(void) {
    BattleUnit* target = &g_BattleState.combatant[g_CurrentAction->targetId];
    s32 isHeal = g_CurrentAction->damageFlags & 1;
    u32 oldValue;
    u32 baseCharge;
    s32 mult;
    s32 limitBar;

    if (g_CurrentAction->tmpDamage == 0) {
        return;
    }

    // oldValue is shared by the MP and HP paths; separate temps don't match (copy-paste from HP branch, or a macro?)
    if (g_CurrentAction->damageFlags & 4) {
        oldValue = target->curMP;
        target->curMP = SysAddSubWithMaxMinBound(oldValue, g_CurrentAction->tmpDamage, target->maxMP, isHeal);
        return;
    }

    oldValue = target->curHP;
    target->curHP = SysAddSubWithMaxMinBound(oldValue, g_CurrentAction->tmpDamage, target->maxHP, isHeal);
    if (target->curHP == 0 && oldValue != 0) {
        target->status |= STATUS_DEATH;

        if (g_CurrentAction->unk90 & 0x2000) {
            func_800A2DB0();
        }
    }

    // only party members charge their limit gauge, and only from enemy attacks
    if (g_CurrentAction->targetId >= NUM_PARTY || g_CurrentAction->actorId < START_ENEMY || isHeal) {
        return;
    }

    if (g_CurrentAction->partyWork->limitLevel >= 4 || g_BattleWork.turn[g_CurrentAction->targetId].turnFlags & 8) {
        return;
    }

    mult = 256;
    limitBar = g_CurrentAction->partyWork->limitBar;
    if (g_CurrentAction->partyWork->limitBreakHPDivisor == 0) {
        SysSetEngineErrorCode(0x22);
        return;
    }

    // charge = damage * 300 / maxHP * 256 / limitBreakHPDivisor, doubled under
    // Fury and halved under Sadness, capped at a full gauge (255)
    baseCharge = g_CurrentAction->tmpDamage * 300 / target->maxHP;
    if (g_CurrentAction->targetStatus & STATUS_FURY) {
        mult = 512;
    } else if (g_CurrentAction->targetStatus & STATUS_SADNESS) {
        mult = 128;
    }
    limitBar += baseCharge * mult / g_CurrentAction->partyWork->limitBreakHPDivisor;
    if (limitBar > 255) {
        limitBar = 255;
    }

    g_CurrentAction->partyWork->limitBar = limitBar;
}

void func_800AD324(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_t0;
    s32 var_a2;

    var_a2 = arg2;
    temp_t0 = g_CurrentAction->damageFlags & 1;
    if (arg3 & 1) {
        if (arg1 == g_CurrentAction->targetId) {
            if (g_CurrentAction->targetMP < var_a2) {
                var_a2 = g_CurrentAction->targetMP;
            }
        }
        if (temp_t0) {
            var_a2 = -var_a2;
        }
        g_BattleWork.turn[arg0].action09Data2 -= var_a2;
    }
    if (arg3 & 2) {
        if (arg1 == g_CurrentAction->targetId) {
            if (g_CurrentAction->targetHP < var_a2) {
                var_a2 = g_CurrentAction->targetHP;
            }
        }
        if (temp_t0) {
            var_a2 = -var_a2;
        }
        g_BattleWork.turn[arg0].action09Data1 -= var_a2;
    }
}

// same target (unk208) and value (unk214) forwarded to func_800AD324 as
// the absorb-effect calls below; result picks HP (bit0) / MP (bit1)
static void BattleApplyDefaultAbsorbEffect(void) {
    s32 t0;
    s32 a3;
    s32 result;

    t0 = 2;
    if (g_CurrentAction->damageFlags & 4) {
        t0 = 1;
    }

    a3 = g_CurrentAction->unk6C;
    a3 = a3 & 0x20;
    a3 = (a3 == 0) ? 3 : 0;
    result = t0 | a3;

    func_800AD324(g_CurrentAction->unkF4, g_CurrentAction->targetId, g_CurrentAction->tmpDamage, result);
}

void BattleHitFormulaInit(void) {
    s32 count;
    s32 next;
    u32 i;

    count = 0;
    i = 0;
    next = 0;
    for (; i < 0x1E; i++) {
        if (count < 0x10) {
            if (i == next) {
                g_BattleHitFormulaOffs[count] = i;
                count++;
            }
            if (g_BattleHitFormulaOpcodeStream[i] == HIT_OPCODE_DELIM) {
                next = i + 1;
            }
        }
    }
}

extern int (* const g_BattleHitFormulaJmpTbl[])();

// Runs the hit formula opcodes of the action up to the delimiter, then the
// damage formula when the action has power.
void BattleDmgFormulaRun(void) {
    s32 pos = g_BattleHitFormulaOffs[g_CurrentAction->unkA0];
    void (*dmgFormula)(void) = g_BattleDmgFormulaJmpTbl[g_CurrentAction->unkA4];
    s32 opcode;

    while ((opcode = g_BattleHitFormulaOpcodeStream[pos++]) != HIT_OPCODE_DELIM) {
        g_BattleHitFormulaJmpTbl[opcode]();
    }
    if (g_CurrentAction->power != 0 && dmgFormula) {
        func_800A8E84(0);
        dmgFormula();
        func_800A8E84(1);
    }
}

extern u8 D_800E7BEC[];

const u8 D_800A04B0[] = {0x0A, 0x0B, 0x0C, 0x0D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x7F, 0x03, 0x34};
// Splits the damage byte into the formula class (high nibble) and the formula
// (low nibble), applies the class flags of D_800E7BEC, and sets the attack stat
// from the attacker's magic or physical attack.
void BattleSetFormulaAndBaseDmg(void) {
    s32 damageType;
    s32 flags;

    damageType = g_CurrentAction->unk40;
    g_CurrentAction->unkA0 = (damageType & 0xF0) >> 4;
    g_CurrentAction->unkA4 = damageType & 0xF;
    flags = D_800E7BEC[g_CurrentAction->unkA0];
    if (flags & 1) {
        g_CurrentAction->unk6C &= ~4;
    }
    if (flags & 2) {
        g_CurrentAction->unkA4 |= 0x10;
    }
    if (flags & 4) {
        g_CurrentAction->unkBC = D_800A04B0[g_CurrentAction->unkA4];
        g_CurrentAction->unkA4 = 1;
    }
    if (g_CurrentAction->unk6C & 4) {
        g_CurrentAction->attackStat = BattleApplyStatMult(
            g_CurrentAction->actorId, (u8)g_BattleState.combatant[g_CurrentAction->actorId].magAttack,
            STAT_MULT_MAG_ATTACK);
    } else {
        g_CurrentAction->attackStat = BattleApplyStatMult(
            g_CurrentAction->actorId, g_BattleState.combatant[g_CurrentAction->actorId].physAttack,
            STAT_MULT_PHYS_ATTACK);
    }
}

static s32 BattleAddBarriersModifier(s32 arg0) {
    if (g_CurrentAction->unk6C & 4) {
        if (g_CurrentAction->targetStatus & STATUS_M_BARRIER) {
            g_CurrentAction->unk218 |= 0x8000;
        }
    } else if (g_CurrentAction->targetStatus & STATUS_BARRIER) {
        g_CurrentAction->unk218 |= 0x4000;
    }

    if (g_CurrentAction->unk218 & 0xC000) {
        arg0 = arg0 / 2;
    }
    if (g_CurrentAction->unkE8 != 0) {
        arg0 += (arg0 * g_CurrentAction->unkE8) / 100;
    }

    return arg0;
}

// multi-target damage-reduction formula, s32 BattleAddSplitQuaterModifier(s32 damage, s32
// fullDamage): if fullDamage is false, it still gets forced true when
// unkB8 < 2 (single target) or unk50 & 0x80 is set (the exemption bit
// documented on unk50's seed at BattleActionType1E/BattleCopyTargTypeDatToTmp above); then
// if unkAC != 0 (hit-sequence position, see func_800A8E54) returns
// damage>>1, else returns damage unchanged when fullDamage else damage/3
// (magic-number signed divide) -- this is the classic "multi-target hits
// deal reduced per-target damage" mechanic
static s32 BattleAddSplitQuaterModifier(s32 arg0, s32 arg1) {
    if (arg1 == 0) {
        if ((g_CurrentAction->unkB8 < 2) || (g_CurrentAction->targetFlags & 0x80)) {
            arg1 = 1;
        }
    }

    if (g_CurrentAction->unkAC != 0) {
        arg0 >>= 1;
    } else if (arg1 == 0) {
        arg0 = (arg0 * 2) / 3;
    }

    return arg0;
}

// Reduces damage by 30% if the target is afflicted by sadness
// Returns the reduced damage
static s32 BattleApplySadnessDamageReduction(s32 damage) {
    if (g_CurrentAction->targetStatus & STATUS_SADNESS) {
        damage -= (damage * 3) / 10;
    }
    return damage;
}

// scale arg0 by a fixed-point random variance factor (~93.77%..100%), then
// clamp the result to a minimum of 1
static s32 BattleAddRndModifierAndZeroCheck(s32 arg0) {
    s32 temp_s0;
    s32 var_v0;

    var_v0 = arg0;
    temp_s0 = ((s32)(var_v0 * (SysGetRandomByteFromTable() + 0xF01))) >> 0xC;
    var_v0 = temp_s0;
    if (temp_s0 == 0) {
        var_v0 = 1;
    }
    return var_v0;
}

void BattleLowerFunc00(void) { g_CurrentAction->unk218 |= 2; }

void BattleSetTmpDmgAsPhysical(void) {
    s32 stat;
    s32 level;
    s32 target;
    s32 raw;
    s32 damage;
    s32 halve;
    s32 sumTerm;
    s32 mulTerm;
    s32 isBackRow;

    if (!(g_CurrentAction->unk6C & 0x2000)) {
        g_CurrentAction->damageFlags |= 2;
    }
    stat = g_CurrentAction->attackStat;
    level = g_CurrentAction->characterLevel;
    mulTerm = (level * stat) / 32;
    sumTerm = (level + stat) / 32;
    raw = ((mulTerm * sumTerm) + stat) * (0x200 - g_CurrentAction->targetDefense) * g_CurrentAction->power;
    damage = raw / 0x2000;
    if (g_CurrentAction->damageFlags & 2) {
        damage *= 2;
    }
    if (g_CurrentAction->attackerStatus & STATUS_BERSERK) {
        damage *= 3;
        damage >>= 1;
    }
    isBackRow = g_BattleState.combatant[g_CurrentAction->targetId].stateFlags & COMBATANT_BACK_ROW;
    halve = isBackRow != 0;
    if ((g_CurrentAction->targetFlags & TARGET_SHORT_RANGE) || (g_CurrentAction->cmdIndex == CMD_ENEMY_ATTACK)) {
        if (g_BattleState.combatant[g_CurrentAction->actorId].stateFlags & COMBATANT_BACK_ROW) {
            halve = 1;
        }
    } else {
        halve = 0;
    }
    if (halve) {
        damage = damage / 2;
    }
    target = g_CurrentAction->targetId;
    if (g_BattleState.combatant[target].stateFlags & COMBATANT_DEFENDING) {
        damage = damage / 2;
    }
    if (g_CurrentAction->unk234 & 1) {
        damage = damage * g_BattleState.combatant[target].backDamageMult >> 3;
    }
    if (g_CurrentAction->attackerStatus & STATUS_FROG) {
        damage >>= 2;
    }
    damage = BattleAddBarriersModifier(BattleAddSplitQuaterModifier(BattleApplySadnessDamageReduction(damage), 0));
    if (g_CurrentAction->attackerStatus & STATUS_SMALL) {
        damage = 0;
    }
    g_CurrentAction->tmpDamage = BattleAddRndModifierAndZeroCheck(damage);
}

void BattleSetTmpDmgAsMagical(void) {
    s32 temp_s0;
    s32 var_v1;
    s32 base;

    base = (g_CurrentAction->attackStat + g_CurrentAction->characterLevel) * 6;

    var_v1 = base * (0x200 - g_CurrentAction->targetDefense) * g_CurrentAction->power;
    temp_s0 = (g_CurrentAction->targetFlags & 0xC) == 4;
    if (var_v1 < 0) {
        var_v1 += 0x1FFF;
    }
    g_CurrentAction->tmpDamage = BattleAddRndModifierAndZeroCheck(BattleAddBarriersModifier(
        BattleAddSplitQuaterModifier(BattleApplySadnessDamageReduction(var_v1 >> 0xD), temp_s0)));
}

// Damage from a fraction (power / 32) of the target's current HP or MP.
void func_800ADC70(void) {
    s32 damage;

    if (g_CurrentAction->unk6C & 1) {
        damage = g_BattleState.combatant[g_CurrentAction->targetId].curHP;
    } else {
        damage = g_BattleState.combatant[g_CurrentAction->targetId].curMP;
    }
    damage = damage * g_CurrentAction->power / 32;
    if (g_CurrentAction->unkAC) {
        damage >>= 1;
    }
    g_CurrentAction->tmpDamage = damage;
}

// Damage from a fraction (power / 32) of the target's maximum HP or MP.
void BattleLowerFunc04(void) {
    s32 damage;

    if (g_CurrentAction->unk6C & 1) {
        damage = g_BattleState.combatant[g_CurrentAction->targetId].maxHP;
    } else {
        damage = g_BattleState.combatant[g_CurrentAction->targetId].maxMP;
    }
    damage = damage * g_CurrentAction->power / 32;
    if (g_CurrentAction->unkAC) {
        damage >>= 1;
    }
    g_CurrentAction->tmpDamage = damage;
}

static s32 BattleAddSplitQuaterModifier(s32 arg0, s32 arg1);
static s32 BattleAddBarriersModifier(s32 arg0);

void BattleLowerFunc05(void) {
    s32 base = g_CurrentAction->attackStat + g_CurrentAction->characterLevel;
    s32 term1 = base * 3;
    s32 term2 = g_CurrentAction->power * 0xB;
    s32 damage = (term2 + term1) * 2;
    g_CurrentAction->tmpDamage =
        BattleAddRndModifierAndZeroCheck(BattleAddBarriersModifier(BattleAddSplitQuaterModifier(damage, 0)));
}

void BattleLowerFunc06(void) { g_CurrentAction->tmpDamage = g_CurrentAction->power * 20; }

// Item attack damage formula.
void BattleLowerFunc07(void) {
    s32 value = g_CurrentAction->power * (0x200 - g_CurrentAction->targetDefense);
    g_CurrentAction->tmpDamage = BattleAddRndModifierAndZeroCheck(value / 32);
}

void BattleLowerFunc08(void) {
    if (g_CurrentAction->affinityFlags & AFFINITY_ABSORB) {
        g_CurrentAction->affinityFlags = AFFINITY_DEATH;
    } else {
        g_CurrentAction->affinityFlags = AFFINITY_FULL_CURE;
    }
}

void BattleLowerFunc09(void) {
    g_CurrentAction->attackStat = g_CurrentAction->unkD8 * 2;
    BattleSetTmpDmgAsPhysical();
}

void BattleLowerFunc0a(void) {
    s32 divisor = SysCountActiveBits(g_CurrentAction->allowedTargetsMask);
    s32 result = 0;
    if (divisor != 0) {
        result = (g_CurrentAction->power + (divisor - 1)) / divisor;
    }
    g_CurrentAction->tmpDamage = result;
}

// White Wind "damage" formula. Restores HP equal to caster's HP to all allies.
void func_battle_800ADFC0(void) {
    g_CurrentAction->tmpDamage = *(u16*)(&g_BattleWork.turn[g_CurrentAction->actorId].prevHP);
}

void BattleSetTmpDmgAsMaxHpMinusCurrentHp(void) {
    s32 index = g_CurrentAction->actorId;
    g_CurrentAction->tmpDamage = g_BattleState.combatant[index].maxHP - g_BattleWork.turn[index].prevHP;
}

void func_800AE050(void) {}

void func_800AE058(void) {}

void func_800AE060(void) {}

void func_800AE068(void) {}

void func_800AE070(void) {}

void func_800AE078(void) {}

// Cait Sith's Dice attack damage formula.
void BattleLowerFunc18(void) {
    s32 i;
    s32 j;
    s32 numDice;
    s32 dieValue;
    s32 dieValues[8];
    s32 diceSum;
    s32 repeat;
    s32 maxRepeat;

    numDice = g_CurrentAction->characterLevel / 10;
    if (numDice < 2) {
        numDice = 2;
    }
    if (numDice > 6) {
        numDice = 6;
    }

    for (i = 0; i < 4; i++) {
        g_BattleData.caitSithRolls[i] = 0xFF;
    }

    diceSum = 0;
    for (i = 0; i < numDice; i++) {
        dieValue = SysGetRandomByteRange(6);
        dieValues[i] = dieValue;
        diceSum += dieValue + 1;
        if (i & 1) {
            g_BattleData.caitSithRolls[i / 2] = dieValue << 4 | g_BattleData.caitSithRolls[i / 2] & 0xF;
        } else {
            g_BattleData.caitSithRolls[i / 2] = dieValue | 0xF0;
        }
        SysIncSeedForRandom();
    }

    maxRepeat = 0;
    for (i = 0; i < 6; i++) {
        repeat = 0;
        for (j = 0; j < numDice; j++) {
            if (dieValues[j] == i) {
                repeat++;
            }
        }
        if (maxRepeat < repeat) {
            maxRepeat = repeat;
        }
    }

    diceSum *= 100 * maxRepeat;
    g_CurrentAction->tmpDamage = diceSum;
}

// Chocobuckle attack damage formula.
void BattleSetTmpDmgAsNumOfEscapes(void) {
    g_CurrentAction->tmpDamage =
        Savemap.memory_bank_1[26] + Savemap.memory_bank_1[27] * 256; // Number of escapes from battles.
}

// Sephiroth's Heartless Angel attack damage formula.
void BattleSetTmpDmgAsTargHpMinusOne(void) {
    g_CurrentAction->tmpDamage = g_BattleState.combatant[g_CurrentAction->targetId].curHP - 1;
}

// Tonberry's Time Damage attack damage formula.
void func_800AE2A0(void) {
    s32 minutes = Savemap.time / 60;
    g_CurrentAction->tmpDamage = (minutes / 60) * 100 + minutes % 60;
}

// target-side damage/effect scaling from the target's save-file kill count
// (party members only -- targetIdx >= 3 is an enemy, contributes 0)
void BattleApplyKillCountBonus(void) {
    s32 var_v1;

    var_v1 = 0;
    if (g_CurrentAction->targetId < NUM_PARTY) {
        var_v1 = g_BattleWork.party[g_CurrentAction->targetId].partyMember->kill_count;
    }
    g_CurrentAction->tmpDamage = var_v1 * 0xA;
}

void BattleCalcMateriaSlotScore(void) {
    SavePartyMember* pm;
    s32 slot;
    s32 count;
    s32 i;
    s32 none;

    slot = g_CurrentAction->targetId;
    count = 0;
    if (slot < NUM_PARTY) {
        i = 0;
        none = -1;
        pm = g_BattleWork.party[slot].partyMember;
        for (; i < 8; i++) {
            if (pm->materia_weapon[i] != none) {
                count++;
            }
            if (pm->materia_armor[i] != none) {
                count++;
            }
        }
    }
    g_CurrentAction->tmpDamage = count * 1111;
}

// masks: 16 s32 masks, 0..7 elements (bank0), 8..15 statuses (bank1);
// index = bank * 8 + type (4 halve, 5 nullify, 6 absorb)
void BattleGetAffinityMasks(s32 elementMask, s32 statusMask, s32 arg2, s32* masks, s32 arg4, s32 arg5) {
    ActiveCharacterData* charData;
    s32 i;

    for (i = 0; i < 8; i++) {
        masks[i] = 0;
        masks[i + 8] = 0;
    }

    if (arg2 < NUM_PARTY) {
        charData = &g_ActiveCharacters[arg2];
        masks[4] = charData->halvedElements;
        masks[5] = charData->nullifiedElements;
        masks[6] = charData->absorbedElements;
    } else if (arg2 >= START_ENEMY) {
        SceneEnemy* enemy =
            &g_BattleSceneContext.enemy[g_BattleData.activeEncounter.formation[arg2 - START_ENEMY].enemyID];
        for (i = 0; i < sizeof(enemy->affinityIds); i++) {
            s32 id = enemy->affinityIds[i];
            s32 type = enemy->affinityTypes[i];
            if (id != 0xFF) {
                masks[(id / 32) * 8 + type] |= 1 << (id % 32);
            }
        }
    }

    masks[13] |= BattleGetStatusProtectionMask(arg2, arg4, arg5);

    if (arg4 != 0 && (g_BattleState.combatant[arg2].status & STATUS_SHIELD)) {
        masks[6] |= 0x1FF;
        masks[5] |= 0x7E00;
    }

    masks[6] |= g_BattleState.combatant[arg2].elemAbsorbExtra;
    masks[5] |= g_BattleState.combatant[arg2].elemImmuneExtra;

    if ((masks[5] & 0x10) || (masks[13] & STATUS_POISON)) {
        masks[5] |= 0x10;
        masks[13] |= STATUS_POISON;
    }

    for (i = 0; i < 8; i++) {
        masks[i] &= elementMask;
        masks[i + 8] &= statusMask;
        if (i == 5 && masks[13] != statusMask) {
            masks[13] = 0;
        }
    }
}

static s32 func_800AE6C0(s32 arg0, s32 arg1, s32 arg2) {
    s32 masks[2][8];
    s32 i;

    BattleGetAffinityMasks(arg1, arg2, arg0, (s32*)masks, 0, 0);

    for (i = 0; i < 8; i++) {
        if ((masks[0][i] & arg1) || (masks[1][i] & arg2)) {
            break;
        }
    }

    if (i == 8) {
        i = 3;
    }

    return i;
}

static void func_800AE764(s32 mask, s32 arg1, s32 arg2) {
    u8 unused[64]; // retail reserves it, nothing reads it
    s32 i;
    s32 result;
    s32 v;

    result = 0;
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        g_BattleState.combatant[i].minElemInfluence = 3;
        if ((mask >> i) & 1) {
            v = func_800AE6C0(i, arg1, arg2);
            if (v != 3) {
                g_BattleState.combatant[i].minElemInfluence = v;
                result |= 1 << i;
            }
        }
    }
    g_BattleState.scriptOpponentNonPetrifiedMask = result;
}

void BattleCalcAffinityFlags(void) {
    s32 masks[16];
    s32 elements = g_CurrentAction->elements;
    s32 result = 0;
    s32 statusMask = 0;
    s32 i;
    s32 unkC;
    s32 unk84;

    for (i = 0; i < 3; i++) {
        statusMask |= g_CurrentAction->unk80[i];
    }

    unkC = g_CurrentAction->unkC != 4;
    unk84 = g_CurrentAction->unk80[1] & 1;
    BattleGetAffinityMasks(elements, statusMask, g_CurrentAction->targetId, masks, unkC, unk84);

    if (g_CurrentAction->power != 0 && masks[13] != 0) {
        masks[13] = 0;
    }

    for (i = 0; i < LEN(masks); i++) {
        if (masks[i] != 0) {
            result |= 1 << (i % 8);
        }
    }

    g_CurrentAction->affinityFlags = result & 0xFFFF;
    if (!(g_CurrentAction->unk6C & 0x80)) {
        g_CurrentAction->affinityFlags = 0;
    }
}

void BattleUnitCalcSpeed(s32 index) {
    // Status alterations in this function are local only; the unit status is never written back
    s32 status = g_BattleState.combatant[index].status;
    s32 varSpeed = 0;
    s16 constSpeed = 0;
    s32 atbIncrement;

    if (status & STATUS_IMPRISONED) {
        switch (g_BattleSceneContext.imprisonedType) {
        case 0:
        case 3:
            status |= STATUS_STOP;
            break;
        case 1:
            status |= STATUS_PARALYSIS;
            break;
        }
    }

    if (!(status & (STATUS_STOP | STATUS_DEATH))) {
        varSpeed = g_BattleSceneContext.battleSpeed;
        constSpeed = BATTLE_CONST_SPEED_NORMAL / 2; // Slow

        if (!(status & STATUS_SLOW)) {
            varSpeed *= 2;
            constSpeed = BATTLE_CONST_SPEED_NORMAL; // Normal
            if (status & STATUS_HASTE) {
                varSpeed *= 2;
                constSpeed = BATTLE_CONST_SPEED_NORMAL * 2; // Haste
            }
        }
    }

    if (index < NUM_PARTY) {
        s32 totalDex = BattleApplyStatMult(index, g_BattleState.combatant[index].dexterity, STAT_MULT_DEXTERITY) + 50;
        atbIncrement = varSpeed * totalDex / g_BattleSceneContext.avgPartyDexterity;
    } else {
        atbIncrement = (varSpeed * g_BattleState.combatant[index].dexterity) / g_BattleSceneContext.avgPartyDexterity;
    }

    if (status & (STATUS_PARALYSIS | STATUS_PETRIFY | STATUS_SLEEP)) {
        atbIncrement = 0;
    }

    g_BattleWork.turn[index].varSpeed = varSpeed;
    g_BattleWork.turn[index].atbIncrement = atbIncrement;
    g_BattleWork.turn[index].constSpeed = constSpeed;
}

const u8 g_StatusTimerInitValues[] = {
    0x1E, 0x14, 0x3C, 0x1E, 0x7F, 0x7F, 0x0A, 0x64, 0x7F, 0x7F, 0x40, 0x40, 0x00, 0x00, 0x00, 0x00};

static const s32 UnkStatusTimerMask = 1 << TIMER_STOP | 1 << TIMER_PARALYSIS | 1 << TIMER_SLOW_NUMB | 1 << TIMER_SLEEP |
                                      1 << TIMER_REGEN | 1 << TIMER_SHIELD | 1 << TIMER_PEERLESS;

static s32 BattleStatusBitToTimerIndex(s32 statusBit);

void BattleUnitInitStatusTimer(s32 arg0, s32 statusBit, s32 arg2) {
    s32 index = BattleStatusBitToTimerIndex(statusBit);
    if (index >= 0) {
        g_BattleWork.turn[arg0].statusTimers[index] = g_StatusTimerInitValues[index];
    }
}

// this data belong to functions located above:
const u8 g_StatusBitTable[] = {
    0x0A, 0x19, 0x15, 0x0D, 0x10, 0x11, 0x03, 0x02, 0x0F, 0x1B, 0x14, 0x18, 0xFF, 0xFF, 0xFF, 0xFF};
void BattleRollPhysicalHit();
void BattleRollMagicalHit();
static void BattleRollCriticalHit(void);
static int BattleUpperFunc03();
void BattleUpperFunc06(void);
static void BattleUpperFunc07(void);
int (* const g_BattleHitFormulaJmpTbl[])() = {
    (void*)BattleRollPhysicalHit,
    (void*)BattleRollMagicalHit,
    (void*)BattleRollCriticalHit,
    BattleUpperFunc03,
    BattleUpperFunc03,
    BattleUpperFunc03,
    (void*)BattleUpperFunc06,
    (void*)BattleUpperFunc07,
};
// ___end

void BattleInitUnitAction(s32 index);

void func_800AEB80(s32 arg0, s32 statusBit, s32 arg2) {
    s32 index = BattleStatusBitToTimerIndex(statusBit);
    if (index >= 0) {
        g_BattleWork.turn[arg0].statusTimers[index] = 0;
        if ((UnkStatusTimerMask >> index) & 1) {
            BattleInitUnitAction(arg0);
        }
    }
}

void func_800AEBF0(s32 index, s32 arg1, s32 arg2) { BattleUnitCalcSpeed(index); }

#ifndef PLATFORM_PSYZ
// Original call in BattlePostAddDeath had no prototype in scope, but signature is correct according to other callers
void BattleReqReturnReservedItems();
#endif

void BattlePostAddDeath(s32 arg0, s32 arg1, s32 arg2) {
    u16 unk50;
    u16 unk52;
    s32 target;
    s32 i;

    if (arg0 >= NUM_PARTY) {
        g_BattleState.combatant[arg0].stateFlags &= ~0x18;
    } else {
        g_BattleWork.party[arg0].limitBar = 0;
        if (g_BattleWork.turn[arg0].turnFlags & 8) {
            g_BattleWork.turn[arg0].turnFlags &= ~8;
            g_BattleState.combatant[arg0].stateFlags &= ~0x10;
            BattleQueueEffect(arg0, 3, 0, 0, 0, 0, 0);
        }
        g_BattleState.combatant[arg0].maxHP = g_BattleWork.party[arg0].maxHP;
        BattleQueueEvent(2, arg0, 0x18, 0);
    }

    target = g_BattleWork.party[arg0].unk6;
    if (target >= START_ENEMY) {
        g_BattleState.combatant[target].status &= ~STATUS_MANIPULATE;
    }

    g_BattleState.combatant[arg0].curHP = 0;
    func_800AEBF0(arg0, arg1, arg2);

    g_BattleWork.turn[arg0].hpChangeRate = 0;
    g_BattleSceneContext.subActionSlots[arg0].priority = 0xFF;
    BattleReqReturnReservedItems(arg0);

    for (i = 0; i < NUM_STATUS_TIMERS; i++) {
        g_BattleWork.turn[arg0].statusTimers[i] = 0;
    }

    for (i = 0; i < NUM_STAT_MULTS; i++) {
        g_BattleWork.turn[arg0].statMults[i] = 0;
    }

    if (!((g_BattleSceneContext.unk1E88 >> arg0) & 1)) {
        // This is probably stolen gil being returned on kill
        unk50 = g_BattleState.combatant[arg0].unk50;
        if (unk50 != 0) {
            s16 strArg = unk50;
            g_BattleState.combatant[arg0].unk50 = 0;
            Savemap.gil += unk50;
            BattleAddStringToDisplay(0xA, 0x54, 1, &strArg);
        }

        // This is probably stolen items being returned on kill
        unk52 = g_BattleState.combatant[arg0].unk52;
        if (unk52 != 0xFFFF) {
            s16 strArg = unk52;
            g_BattleState.combatant[arg0].unk52 = 0xFFFF;
            BattleQueueEvent(0, g_CurrentAction->actorId, 3, unk52);
            BattleAddStringToDisplay(0xA, 0x52, 1, &strArg);
        }
    }

    BattleQueueEvent(0, arg0, 2, 0);
    BattleInitUnitAction(arg0);
    BattleInvalidateQueuedMessages(arg0, 1);
}

void BattlePostRemoveDeath(s32 arg0, s32 arg1, s32 arg2) {
    if (g_BattleState.combatant[arg0].curHP == 0) {
        g_BattleState.combatant[arg0].curHP = g_BattleState.combatant[arg0].maxHP;
    }

    if (arg0 >= NUM_PARTY) {
        g_BattleState.combatant[arg0].stateFlags |= 0x18;
    }

    g_BattleState.combatant[arg0].stateFlags &= ~0x2000;
    g_BattleData.actors[arg0].D_801636BC = g_BattleWork.turn[arg0].deathEffectState;

    func_800AEBF0(arg0, arg1, arg2);

    if (g_BattleState.combatant[arg0].status & STATUS_D_SENTENCE) {
        BattleUnitInitStatusTimer(arg0, 0x15, 1); // 0x15 = index of STATUS_D_SENTENCE
    }

    if (g_BattleState.combatant[arg0].status & STATUS_BERSERK) {
        BattleQueueEvent(0, arg0, 8, 0);
    }

    D_800F7DE0[0] &= ~(1 << arg0);
}

void BattleRestoreBattleActionIfCan(s32 arg0, s32 arg1, s32 arg2) {
    if (!(g_BattleState.combatant[arg0].status & 0x2804444)) {
        BattleQueueEvent(0, arg0, 6, 0);
    }
    if (!(g_BattleState.combatant[arg0].status & 0x2004404)) {
        if ((g_BattleSceneContext.turnReadyUnitMask >> arg0) & 1) {
            if (g_BattleSceneContext.subActionSlots[arg0].priority != 0xFF) {
                BattleCopyBattleActionToBattleQueue(&g_BattleSceneContext.subActionSlots[arg0]);
                g_BattleSceneContext.subActionSlots[arg0].priority = 0xFF;
            }
        }
    }
}

void BattleQueueEvent(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_battle_800AF1A8(s32 arg0) { BattleQueueEvent(0, arg0, 8, 0); }

void BattleRestoreBattleActionIfCan(s32 arg0, s32 arg1, s32 arg2);

// skips (does nothing) while combatant[arg0].status has Berserk or Confusion
void BattleTryApplyHitEffect(s32 arg0, s32 arg1, s32 arg2) {
    if (!(g_BattleState.combatant[arg0].status & (STATUS_BERSERK | STATUS_CONFU))) {
        BattleQueueEvent(0, arg0, 9, 0);
        BattleRestoreBattleActionIfCan(arg0, arg1, arg2);
    }
}

void func_800AF264(s32 arg0, s32 arg1, s32 arg2) {
    s32 status;

    func_800AEBF0(arg0, arg1, arg2);
    BattleUnitInitStatusTimer(arg0, arg1, arg2);
    BattleQueueEvent(0, arg0, 4, 0);

    status = g_BattleState.combatant[arg0].status & 0xFFBFFFFF;
    g_BattleState.combatant[arg0].status = status;

    if (arg1 == 0xE) {
        g_BattleState.combatant[arg0].status = status & 0xF7FF7FB3;
    }
}

void func_800AF320(s32 arg0, s32 arg1, s32 arg2) {
    func_800AEBF0(arg0, arg1, arg2);
    func_800AEB80(arg0, arg1, arg2);
    BattleRestoreBattleActionIfCan(arg0, arg1, arg2);
}

void func_800AF380(s32 arg0) { BattleQueueEvent(2, arg0, 0x15, 0xF); }

void BattleUnitSetHpChangeRate(s32 arg0, s32 arg1, s32 arg2) {
    s32 amount;
    s32 status;
    s32 step;

    amount = 0;
    step = g_BattleState.combatant[arg0].maxHP >> 5;
    status = g_BattleState.combatant[arg0].status;
    if (status < 0) {
        if (g_BattleSceneContext.imprisonedType == 1) {
            status |= STATUS_DUAL_DRAIN;
        }
    }
    if (status & STATUS_REGEN) {
        amount += step;
    }
    if (status & STATUS_DUAL_DRAIN) {
        amount -= step;
    }
    g_BattleWork.turn[arg0].hpChangeRate = amount;
    if (arg2 != 0) {
        BattleUnitInitStatusTimer(arg0, arg1, arg2);
    } else {
        func_800AEB80(arg0, arg1, 0);
    }
}

void func_800AF470(s32 arg0) { g_BattleWork.turn[arg0].unk28 = 3; }

void func_800AF494(s32 arg0, s32 arg1, s32 arg2) {
    switch (g_BattleSceneContext.imprisonedType) {
    case 1:
        BattleUnitSetHpChangeRate(arg0, arg1, arg2);
        /* fallthrough */
    case 0:
    case 3:
        if (arg2 != 0) {
            func_800AF264(arg0, arg1, arg2);
        } else {
            func_800AF320(arg0, arg1, 0);
        }
        break;
    }

    if (g_BattleSceneContext.imprisonedType == 3) {
        g_BattleState.combatant[arg0].unk16 = arg2 ? 0x13 : 0;
    }
}

void BattleClearActorSlotReferences(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;

    BattleQueueEvent(0, arg0, 0xA, arg2);
    if (arg2 != 0) {
        func_800A23BC(arg0);
        return;
    }
    for (i = 0; i < LEN(g_BattleWork.party); i++) {
        if (g_BattleWork.party[i].unk6 == arg0) {
            g_BattleWork.party[i].unk6 = 0;
            BattleQueueEvent(0, i, 6, 0);
        }
    }
    BattleInitUnitAction(arg0);
}

void BattleInitUnitAction(s32 index);
void func_800AF63C(s32 arg0) { BattleInitUnitAction(arg0); }

extern u8 D_800E7CBC[32];
extern u8 D_800E7CDC[32];
extern void (*D_800E7C7C[])(s32 unit, s32 statusBit, s32 isSet);

// Drops the statuses a dead unit may not keep, then runs one handler for each
// status bit that changed since the last call: D_800E7CBC names the handler
// for a bit that was set and D_800E7CDC for one that was cleared. A handler
// runs once per unit and call. Returns 1 when a handler changed a status again.
s32 func_800AF65C(void) {
    s32 changed;
    s32 i;
    s32 j;
    s32 status;
    s32 prevStatus;
    s32 diff;
    s32 bit;
    s32 applied;
    s32 isSet;
    s32 mask;
    u8 handler;

    changed = 0;
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if (g_BattleState.combatant[i].status & 1) {
            g_BattleState.combatant[i].status &= g_BattleWork.turn[i].statusProtectionMask | 0x80001801;
        }
    }
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        status = g_BattleState.combatant[i].status;
        prevStatus = g_BattleState.combatant[i].prevStatus;
        g_BattleState.combatant[i].prevStatus = status;
        applied = 0;
        if (g_BattleState.combatant[i].actorId != -1) {
            if (prevStatus != status) {
                bit = 1;
                diff = prevStatus ^ status;
                for (j = 0; j < 32; j++) {
                    if (bit & diff) {
                        isSet = (bit & status) != 0;
                        if (isSet) {
                            handler = D_800E7CBC[j];
                        } else {
                            handler = D_800E7CDC[j];
                        }
                        if (handler != 0xFF) {
                            mask = (1 << handler) & ~0x6000;
                            if (!(applied & mask)) {
                                applied |= mask;
                                D_800E7C7C[handler](i, j, isSet);
                            }
                        }
                    }
                    bit <<= 1;
                }
            }
            if (g_BattleState.combatant[i].prevStatus != g_BattleState.combatant[i].status) {
                changed = 1;
            }
        }
    }
    return changed;
}

static s32 BattleStatusBitToTimerIndex(s32 statusBit) {
    s32 result;
    s32 i;

    result = -1;
    for (i = 0; i < LEN(g_StatusBitTable); i++) {
        if (g_StatusBitTable[i] == statusBit) {
            result = i;
        }
    }
    return result;
}

// Returns a new status protection mask for a unit based on the current status and stateFlags
s32 BattleGetStatusProtectionMask(s32 arg0, s32 arg1, s32 arg2) {
    s32 statusProtectionMask;

    statusProtectionMask = g_BattleWork.turn[arg0].statusProtectionMask;
    if (g_BattleWork.turn[arg0].turnFlags & 8) {
        statusProtectionMask |= (STATUS_BERSERK | STATUS_FROG | STATUS_CONFU);
    }

    if (arg1 != 0) {
        if (g_BattleState.combatant[arg0].status & STATUS_RESIST) {
            statusProtectionMask |= ~(STATUS_RESIST | STATUS_IMPRISONED);
        }
        if (g_BattleState.combatant[arg0].status & STATUS_DEATH_FORCE) {
            statusProtectionMask |= STATUS_DEATH;
        }
    }

    if (g_BattleState.combatant[arg0].status & STATUS_PEERLESS) {
        statusProtectionMask |= ~STATUS_IMPRISONED;
    }

    // Haste and Slow cancel each other, so locking one locks both
    if (statusProtectionMask & (STATUS_HASTE | STATUS_SLOW)) {
        statusProtectionMask |= (STATUS_HASTE | STATUS_SLOW);
    }

    if ((arg0 < NUM_PARTY) && (arg2 != 0)) {
        statusProtectionMask &= ~STATUS_DEATH;
    }

    if (g_BattleState.combatant[arg0].stateFlags & 0x1000) {
        statusProtectionMask |= STATUS_DEATH;
    }

    // Protection against death is also protection against D.Sentence
    if (statusProtectionMask & STATUS_DEATH) {
        statusProtectionMask |= STATUS_D_SENTENCE;
    }

    if (!(g_CurrentAction->unk6C & 0x80)) {
        statusProtectionMask = 0;
    }

    return statusProtectionMask;
}

void func_800AF9C8(void) {
    s32 targetFlags = g_CurrentAction->targetFlags;
    s32 validTargets = g_BattleData.unitPresentMask;
    s32 invalidTargets;
    s32 targetMultiple;
    s32 i;

    if (!(g_CurrentAction->unk90 & 0x01000000)) {
        validTargets &= g_BattleData.unk14C;
        if ((g_CurrentAction->unk6C & 0x900) != 0x900) {
            validTargets |= g_BattleData.downedActors & ~g_BattleSceneContext.unk1E88;
        }
    } else {
        validTargets |= g_BattleData.downedActors;
    }

    invalidTargets = (g_CurrentAction->allowedTargetsMask ^ validTargets) & g_CurrentAction->allowedTargetsMask;
    if (invalidTargets != 0) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if (((invalidTargets >> i) & 1) && g_BattleWork.turn[i].senseTargetMask != 0xFF) {
                g_CurrentAction->allowedTargetsMask |= (1 << g_BattleWork.turn[i].senseTargetMask);
            }
        }
    }

    if (targetFlags == 0) {
        g_CurrentAction->allowedTargetsMask = 1 << g_CurrentAction->actorId;
    } else {
        targetMultiple = 0;
        if (targetFlags & TARGET_ALL_ROWS) {
            g_CurrentAction->allowedTargetsMask = g_BattleData.unk14C & ~g_BattleData.downedActors;
        } else {
            s32 isConfused = 0;
            s32 startEnemyRow = targetFlags & TARGET_START_ENEMY_ROW;
            s32 targetTeamMask;
            s32 targetParty;

            targetParty = startEnemyRow != 0;
            if (g_CurrentAction->actorId < START_ENEMY) {
                targetParty ^= 1;
            }

            if (g_CurrentAction->cmdIndex != CMD_SUMMON && g_CurrentAction->cmdIndex != CMD_LIMIT) {
                if (g_BattleState.combatant[g_CurrentAction->actorId].status & (STATUS_CONFU | STATUS_MANIPULATE)) {
                    targetParty ^= 1;
                }

                if (g_BattleState.combatant[g_CurrentAction->actorId].status & STATUS_CONFU) {
                    isConfused = 1;
                }
            }

            if ((targetFlags & (TARGET_MULTIPLE_DEFAULT | TARGET_TOGGLE_MULTIPLE)) == TARGET_MULTIPLE_DEFAULT) {
                targetMultiple = 1;
            }

            if (g_CurrentAction->unkAC != 0) {
                targetMultiple = 1;
                targetFlags |= TARGET_MULTIPLE_DEFAULT;
            }

            targetTeamMask = targetParty ? 0xF : 0x3F0;

            if (isConfused) {
                g_CurrentAction->allowedTargetsMask = targetTeamMask;
                if (!(g_CurrentAction->unk90 & 0x200)) {
                    g_CurrentAction->allowedTargetsMask = SysSelectRandomBit(targetTeamMask);
                }
            }

            if (targetFlags & TARGET_ONE_ROW_ONLY) {
                validTargets &= targetTeamMask;
            } else if (targetFlags & TARGET_SHORT_RANGE) {
                validTargets &= g_BattleData.unk150;
            }

            g_CurrentAction->allowedTargetsMask &= validTargets;
            targetTeamMask &= validTargets;

            if (!(g_CurrentAction->unk90 & 0x200000)) {
                if ((g_CurrentAction->allowedTargetsMask && (SysCountActiveBits(g_CurrentAction->unk94) >= 2)) ||
                    targetMultiple) {
                    if (g_CurrentAction->allowedTargetsMask & 0xF) {
                        validTargets &= 0xF;
                    } else {
                        validTargets &= 0x3F0;
                    }

                    if (!(g_CurrentAction->allowedTargetsMask & g_BattleData.unitZoneMask[0])) {
                        validTargets &= ~g_BattleData.unitZoneMask[0];
                    }
                    if (!(g_CurrentAction->allowedTargetsMask & g_BattleData.unitZoneMask[2])) {
                        validTargets &= ~g_BattleData.unitZoneMask[2];
                    }
                    g_CurrentAction->allowedTargetsMask = validTargets;
                }

                if (g_CurrentAction->allowedTargetsMask == 0) {
                    if (targetFlags & TARGET_MULTIPLE_DEFAULT) {
                        if ((targetFlags & TARGET_TOGGLE_MULTIPLE) && !(g_CurrentAction->unk90 & 0x200)) {
                            targetTeamMask = SysSelectRandomBit(targetTeamMask);
                        }
                    }
                    g_CurrentAction->allowedTargetsMask = targetTeamMask;
                }

                if (!(targetFlags & TARGET_MULTIPLE_DEFAULT) || ((g_CurrentAction->unk90 & 0x100200) == 0x100200)) {
                    g_CurrentAction->allowedTargetsMask = SysSelectRandomBit(g_CurrentAction->allowedTargetsMask);
                }
            }

            // Restrict targets to either side in the case of a pincer/side attack
            if ((g_CurrentAction->allowedTargetsMask & g_BattleData.unitZoneMask[0]) &&
                (g_CurrentAction->allowedTargetsMask & g_BattleData.unitZoneMask[2])) {
                s32 zoneIndex = SysGetRandomByteFromTable() & 2; // 0 or 2
                g_CurrentAction->allowedTargetsMask &= g_BattleData.unitZoneMask[zoneIndex];
                g_CurrentAction->unkEC &= g_BattleData.unitZoneMask[zoneIndex];
            }
        }
    }

    if (g_CurrentAction->unk94 == 0) {
        g_CurrentAction->unk94 = g_CurrentAction->allowedTargetsMask;
    }
}

static s32 BattleUnitGetPendingConstTicks(s32 arg0) {
    return BATTLE_CONST_TICKS(g_BattleConstTimerAccum[g_BattleTimerBufferIndex][arg0]);
}

// Called from BATTLE_Main; consumes the set filled by BattleAdvanceTimers
void BattleProcessTimers(void) {
    s32* varTimerAccum;
    s32* constTimerAccum;
    s32 bufferIndex = g_BattleTimerBufferIndex;
    s32 globalTicks;
    s32 i;
    s32 k;

    constTimerAccum = g_BattleConstTimerAccum[bufferIndex];
    varTimerAccum = g_BattleVarTimerAccum[bufferIndex];

    g_BattleTimerBufferIndex ^= 1;
    globalTicks = BATTLE_TICKS(g_BattleGlobalTimerAccum[bufferIndex]);
    g_BattleGlobalTimerAccum[bufferIndex] = BATTLE_TIMER_FRAC(g_BattleGlobalTimerAccum[bufferIndex]);

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        s32 hpChangeRate = g_BattleWork.turn[i].hpChangeRate;
        s32 varTimerInc = varTimerAccum[i];
        s32 constTimerInc = constTimerAccum[i];
        s32 varTicks;
        s32 constTicks;
        s32 hpChange;
        s32 deltaHP;
        s32 varTimer;
        s32 constTimer;

        varTimer = g_BattleVarTimerFrac[i] + varTimerInc;
        g_BattleVarTimerFrac[i] = BATTLE_TIMER_FRAC(varTimer);

        constTimer = g_BattleConstTimerFrac[i] + constTimerInc;
        g_BattleConstTimerFrac[i] = BATTLE_CONST_FRAC(constTimer);

        hpChange = g_BattleHpChangeFrac[i] + varTimerInc * hpChangeRate;
        g_BattleHpChangeFrac[i] = BATTLE_HP_FRAC(hpChange);

        varTimerAccum[i] = 0;
        constTimerAccum[i] = 0;

        varTicks = BATTLE_TICKS(varTimer);
        constTicks = BATTLE_CONST_TICKS(constTimer);
        deltaHP = BATTLE_HP_DELTA(hpChange);

        if (!(g_BattleState.combatant[i].status & STATUS_DEATH)) {
            s32 maxHP = g_BattleState.combatant[i].maxHP;
            s32 newHP = g_BattleState.combatant[i].curHP + deltaHP;
            if (newHP < 0) {
                g_BattleState.combatant[i].status |= STATUS_DEATH;
                func_800A6278(i, i, 1);
                BattleExecFormationAIScripts();
                newHP = 0;
            } else if (maxHP < newHP) {
                newHP = maxHP;
            }
            g_BattleState.combatant[i].curHP = newHP;
        }

        for (k = 0; k < NUM_STATUS_TIMERS; k++) {
            s32 timer = g_BattleWork.turn[i].statusTimers[k];
            s32 delta;

            if (timer) {
                switch (k) {
                case TIMER_STOP:
                    delta = globalTicks;
                    break;

                case TIMER_D_SENTENCE:
                case TIMER_SLOW_NUMB:
                    delta = constTicks;
                    break;

                default:
                    delta = varTicks;
                    break;
                }

                timer -= delta;

                if (timer < 0) {
                    timer = 0;
                }
                if (timer == 0) {
                    BattleQueueEvent(2, i, k, k);
                }

                g_BattleWork.turn[i].statusTimers[k] = timer;
            }
        }
    }
}

// Called on every VSync from the interrupt callback
void BattleAdvanceTimers(void) {
    s32* varTimerAccum = g_BattleVarTimerAccum[g_BattleTimerBufferIndex];
    s32* constTimerAccum = g_BattleConstTimerAccum[g_BattleTimerBufferIndex];
    s32 i;

    g_BattleGlobalTimerAccum[g_BattleTimerBufferIndex] += g_BattleSceneContext.battleSpeed;

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        varTimerAccum[i] += g_BattleWork.turn[i].varSpeed;
        constTimerAccum[i] += g_BattleWork.turn[i].constSpeed;
    }
}

// Copies party HP/MP and Barrier/M-Barrier timers, adjusted
// by the pending var ticks, into g_ActiveCharacters
void func_800B0234(void) {
    s32* varTimerAccum = g_BattleVarTimerAccum[g_BattleTimerBufferIndex];
    s32 i;

    for (i = 0; i < NUM_PARTY; i++) {
        s32 hpChangeRate = g_BattleWork.turn[i].hpChangeRate;
        s32 varTimerInc = varTimerAccum[i];
        s32 prevMP = g_BattleWork.turn[i].prevMP;
        s32 newHP = g_BattleWork.turn[i].prevHP;
        s32 barrierTimer = g_BattleWork.turn[i].statusTimers[TIMER_BARRIER];
        s32 mbarrierTimer = g_BattleWork.turn[i].statusTimers[TIMER_M_BARRIER];

        newHP += BATTLE_HP_DELTA(hpChangeRate * varTimerInc);

        if (newHP < 0) {
            newHP = 0;
        } else if (g_BattleState.combatant[i].maxHP < newHP) {
            newHP = g_BattleState.combatant[i].maxHP;
        }

        barrierTimer -= BATTLE_TICKS(varTimerInc);
        mbarrierTimer -= BATTLE_TICKS(varTimerInc);
        if (barrierTimer < 0) {
            barrierTimer = 0;
        }
        if (mbarrierTimer < 0) {
            mbarrierTimer = 0;
        }

        if (!(g_BattleState.setupFlags & SETUP_UNK2)) {
            g_ActiveCharacters[i].hp = newHP;
            g_ActiveCharacters[i].mp = prevMP;
        }

        g_ActiveCharacters[i].counterActionIndex = barrierTimer * 2;
        g_ActiveCharacters[i].counterChance = mbarrierTimer * 2;
    }
}

void BattleRollPhysicalHit(void) {
    BattleUnit* attacker = &g_BattleState.combatant[g_CurrentAction->actorId];
    s32 attackerDefPercent;
    s32 targetDefPercent;
    s32 baseHitChance;
    s32 luckyRoll;
    s32 hitChance;
    s32 dexterity;

    const s32 vulnerableStatusMask = STATUS_DEATH | STATUS_SLEEP | STATUS_CONFU | STATUS_STOP | STATUS_PETRIFY |
                                     STATUS_MANIPULATE | STATUS_PARALYSIS;

    func_800B0C14();

    hitChance = -1;
    if (g_CurrentAction->unk234 & 1) {
        hitChance = 255;
    }

    // Auto-hit on element Death-weakness, Auto-Hit weakness, Immune or Absorb
    if (g_CurrentAction->affinityFlags & (AFFINITY_DEATH | AFFINITY_UNK2 | AFFINITY_NULLIFY | AFFINITY_ABSORB)) {
        hitChance = 255;
    }

    // Auto-hit if the target has a vulnerable status; sleep, confuse, and manipulate are removed on hit
    if (g_CurrentAction->targetStatus & vulnerableStatusMask) {
        if (g_CurrentAction->targetStatus & STATUS_SLEEP) {
            g_CurrentAction->unk238[1] |= STATUS_SLEEP;
        }
        if (g_CurrentAction->targetStatus & STATUS_CONFU) {
            g_CurrentAction->unk238[1] |= STATUS_CONFU;
        }
        if (g_CurrentAction->targetStatus & STATUS_MANIPULATE) {
            g_CurrentAction->unk238[1] |= STATUS_MANIPULATE;
        }
        hitChance = 255;
    }

    if (g_CurrentAction->unk218 & 0x20) {
        hitChance = 255;
    }

    dexterity = BattleApplyStatMult(g_CurrentAction->actorId, attacker->dexterity, STAT_MULT_DEXTERITY);
    baseHitChance = g_CurrentAction->attackPercent + dexterity / 4;
    attackerDefPercent = BattleCalcDefPercent(g_CurrentAction->actorId);
    targetDefPercent = BattleCalcDefPercent(g_CurrentAction->targetId);

    // Calculate the actual hit chance if we haven't guaranteed a hit
    // Hit% = ([Attacker's Dex / 4] + At%) + Attacker's Df% - Target's Df%
    if (hitChance == -1) {
        hitChance = (baseHitChance + attackerDefPercent) - targetDefPercent;

        // Apply 30% reduction if the attacker has fury status
        hitChance = BattleApplyFuryHitChanceReduction(hitChance);
    }

    // Floor is 1, but a value of 1 can never hit
    if (hitChance <= 0) {
        hitChance = 1;
    }

    // Calculate lucky hits (affects all) and evades (party only when attacked by enemy)
    luckyRoll = SysGetRandomByteRange(100);
    if (luckyRoll < (g_BattleState.combatant[g_CurrentAction->actorId].luck >> 2)) {
        hitChance = 255;
    } else if (g_CurrentAction->actorId >= START_ENEMY && (g_CurrentAction->targetId < NUM_PARTY) &&
               (luckyRoll < (g_BattleState.combatant[g_CurrentAction->targetId].luck >> 2))) {
        hitChance = 0;
    }

    // Roll for hit in range 1..100 inclusive
    if (BattleGetRnd164() < hitChance) {
        func_800B0DF8();
        return;
    }

    // Mark a miss
    g_CurrentAction->unk218 |= 1;
}

void BattleRollMagicalHit(void) {
    s32 hitChance = g_CurrentAction->attackPercent;
    s32 halfTargetLevel = g_BattleState.combatant[g_CurrentAction->targetId].level >> 1;
    s32 levelAdjustment = g_CurrentAction->characterLevel - halfTargetLevel;
    s32 evadeRoll = SysGetRandomByteRange(100);
    s32 hitRoll = SysGetRandomByteRange(100) + 1;

    const s32 vulnerableStatusMask =
        STATUS_DEATH | STATUS_SLEEP | STATUS_CONFU | STATUS_STOP | STATUS_PETRIFY | STATUS_PARALYSIS;

    // Auto-hit if the ability's At% is 255
    if (hitChance >= 255) {
        return;
    }

    // Auto-hit on element Death-weakness, Auto-Hit weakness, Immune or Absorb
    if (g_CurrentAction->affinityFlags & (AFFINITY_DEATH | AFFINITY_UNK2 | AFFINITY_NULLIFY | AFFINITY_ABSORB)) {
        return;
    }

    // Auto-hit if the ability is reflectable and the target has Reflect
    if (!(g_CurrentAction->unk6C & 0x200) && (g_CurrentAction->targetStatus & STATUS_REFLECT)) {
        return;
    }

    // Auto-hit if the ability inflicts no status and the target has a vulnerable status
    if (!g_CurrentAction->unk80[0] && (g_CurrentAction->targetStatus & vulnerableStatusMask)) {
        return;
    }

    // Apply 30% reduction if the attacker has fury status
    hitChance = BattleApplyFuryHitChanceReduction(hitChance);

    // Finally must pass the check against target's m.evade and level-adjusted hit chance to hit
    if (evadeRoll >= g_BattleState.combatant[g_CurrentAction->targetId].magEvade &&
        hitRoll < hitChance + levelAdjustment) {
        return;
    }

    // Mark a miss
    g_CurrentAction->unk218 |= 1;
}

static void BattleRollCriticalHit(void) {
    s32 critChance;
    s32 attacker;
    s32 target;
    s32 v;

    attacker = g_CurrentAction->actorId;
    target = g_CurrentAction->targetId;
    if (!(g_CurrentAction->unk218 & 1)) {
        critChance = 0xFF;
        if (!(g_CurrentAction->attackerStatus & STATUS_LUCKY_GIRL)) {
            v = (g_CurrentAction->characterLevel + g_BattleState.combatant[attacker].luck) -
                g_BattleState.combatant[target].level;
            critChance = v / 4;
            if (attacker < NUM_PARTY) {
                critChance += g_BattleWork.setup[attacker].criticalHitChance;
            }
        }
        if (critChance >= BattleGetRnd164()) {
            g_CurrentAction->damageFlags |= 2;
        }
    }
}

static void BattleUpperFunc07(void) {
    if ((g_CurrentAction->unk3C != 0) && ((g_CurrentAction->targetLevel % g_CurrentAction->unk3C) != 0)) {
        g_CurrentAction->unk218 |= 1;
    }
}

// Manipulate: the hit check. One manipulated enemy per party member, and none twice.
void BattleUpperFunc06(void) {
    s32 success;
    s32 target;
    s32 chance;
    s32 i;
    u16 args[2];
    u8 formationIndex;

    success = 0;
    target = g_CurrentAction->targetId;
    for (i = 0; i < 3; i++) {
        if (g_BattleWork.party[i].unk6 == target) {
            break;
        }
    }
    if (i == 3 && target >= 4 && g_CurrentAction->actorId < 3 && !g_BattleWork.party[g_CurrentAction->actorId].unk6 &&
        !(g_CurrentAction->targetStatus & 0x400000) && (u16)g_BattleWork.turn[target].atbIncrement != 0 &&
        !(g_CurrentAction->affinityFlags & 0x20)) {
        chance = g_CurrentAction->characterLevel + 50 - g_CurrentAction->targetLevel;
        if (chance < 0) {
            chance = 0;
        }
        if (g_CurrentAction->unkB8 >= 2) {
            chance = chance * 4 / 5;
        }
        if (g_CurrentAction->unkAC) {
            chance >>= 1;
        }
        if (g_CurrentAction->affinityFlags & 2) {
            chance = 0xFF;
        }
        if (g_BattleWork.turn[g_CurrentAction->actorId].accessoryEffectId == 5 && chance < 100) {
            chance = 100;
        }
        if (SysGetRandomByteRange(100) < chance) {
            success = 1;
        }
    }
    if (success) {
        args[1] = 0xFFFF;
        args[0] = target;
        formationIndex = g_BattleWork.turn[target].formationIndex;
        if (formationIndex != 0xFF) {
            args[1] = formationIndex;
        }
        g_BattleWork.party[g_CurrentAction->actorId].unk6 = target;
        BattleAddStringToDisplay(g_CurrentAction->actorId, 0x5A, 1, (s16*)args);
        g_CurrentAction->unkE4 = -1;
    } else {
        g_CurrentAction->unk218 |= 1;
    }
}

static int BattleUpperFunc03(void) {}

s32 BattleCalcDefPercent(s32 arg0) {
    s32 evade;

    if (arg0 < START_ENEMY) {
        evade = g_BattleState.combatant[arg0].dexterity / 4 + g_BattleState.combatant[arg0].physEvade;
    } else {
        evade = g_BattleState.combatant[arg0].physEvade;
    }
    return BattleApplyStatMult(arg0, evade, STAT_MULT_PHYS_EVADE);
}

void func_800B0C14(void) {
    s32 actorGroup = 0;
    s32 targetGroup = 0;
    s32 flagsDiffer = 0;
    s32 actorId = g_CurrentAction->actorId;
    s32 actorBitMask = 1 << actorId;
    s32 targetId = g_CurrentAction->targetId;
    s32 targetBitMask = 1 << targetId;
    s32 prevStateMask;
    s32 stateMask;
    s32 flipActor;
    s32 i;

    // Branchless calculation of a mask if the actor is in a specific state, 0 otherwise
    stateMask = actorBitMask & -((g_BattleState.combatant[actorId].stateFlags & 0x80) != 0);
    if (g_BattleState.combatant[targetId].stateFlags & 0x80) {
        stateMask |= targetBitMask;
    }
    prevStateMask = stateMask;

    for (i = 0; i < NUM_ZONES; i++) {
        if (g_BattleData.unitZoneMask[i] & actorBitMask) {
            actorGroup = i;
        }
        if (g_BattleData.unitZoneMask[i] & targetBitMask) {
            targetGroup = i;
        }
    }

    if (actorGroup == 1) {
        flipActor = 0;

        switch (targetGroup) {
        case 0:
            flipActor = 1;
            /* fallthrough */
        case 2:
            if (stateMask & actorBitMask) {
                flipActor ^= 1;
            }
            if (flipActor) {
                stateMask ^= actorBitMask;
            }
            break;
        }
    }

    if (actorBitMask & stateMask) {
        flagsDiffer ^= 1;
    }
    if (targetBitMask & stateMask) {
        flagsDiffer ^= 1;
    }

    if ((actorGroup != targetGroup) && (flagsDiffer == 0)) {
        stateMask ^= targetBitMask;
        g_CurrentAction->unk234 |= 1;
    }

    // Store only the changed bits back to stateMask
    stateMask ^= prevStateMask;
    if (stateMask & actorBitMask) {
        g_BattleState.combatant[g_CurrentAction->actorId].stateFlags ^= 0x80;
    }
    if (stateMask & targetBitMask) {
        g_CurrentAction->unk234 |= 2;
    }
}

static void func_800B0DF8(void) {
    if (g_CurrentAction->unk234 & 2) {
        g_BattleState.combatant[g_CurrentAction->targetId].stateFlags ^= 0x80;
    }
}

// Reduces hit chance by 30% if the attacker is afflicted by fury
// Returns the reduced hit chance
static s32 BattleApplyFuryHitChanceReduction(s32 hitChance) {
    if ((hitChance < 0xFF) && (g_CurrentAction->attackerStatus & STATUS_FURY)) {
        hitChance -= (hitChance * 3) / 10;
    }
    return hitChance;
}

static s32 BattleUnitIsOnPartyTeam(s32 arg0) {
    s32 status = g_BattleState.combatant[arg0].status;
    s32 count = arg0 < START_ENEMY;

    if (status & STATUS_CONFU) {
        count++;
    }
    if (status & STATUS_MANIPULATE) {
        count++;
    }

    return count & 1;
}

// Picks one of the enemy's four drop slots of the given kind (the top two bits
// of the rate byte). The low six bits are the chance out of 64, scaled by
// `multiplier` / 256. Returns the item id, or 0xFFFF when no slot wins.
s32 BattleGetRndItemIdForSteal(SceneEnemy* enemyData, s32 kind, s32 always, s32 multiplier) {
    SceneEnemy* enemy;
    s32 item = 0xFFFF;
    s32 i;
    s32 chance;

    for (i = 0, enemy = enemyData; i < 4; i++) {
        if ((enemy->dropItemRates[i] & ~0x3F) == kind) {
            chance = enemy->dropItemRates[i] & 0x3F;
            if (always) {
                chance = 0x100;
            } else {
                chance = chance * multiplier / 256;
            }
            if (chance >= (SysGetRandomByteFromTable() & 0x3F)) {
                item = enemy->dropItemIDs[i];
                break;
            }
        }
    }
    return item;
}

void BattleAddStringToDisplay(s32 arg0, s32 arg1, s32 arg2, s16* args) {
    func_800A31A0(arg0, 2, arg2, BattleAddMessageToStringBuffer((u8*)SysGetKernBattleTextById(arg1), args) + 0x100);
}

void BattleQueueIntroCamera(s32 arg0) { func_800A31A0(10, 2, 1, arg0); }

void BattleInitUnitAction(s32 index) { func_800A31A0(index, 5, 0, 0); }

// true when the combatant's HP is at or below a quarter of max -- the "Near
// Death" threshold used by weapon-specific damage formulas (e.g. Powersoul's
// HP-based multiplier).
static s32 func_800B10B4(s32 arg0) {
    return g_BattleState.combatant[arg0].curHP <= g_BattleState.combatant[arg0].maxHP / 4;
}

static void BattleQueueEffect(
    s32 actorId, s32 animeId, s32 actioId, s32 effectParam, s32 arg4, s32 flags, s32 statusMask) {
    BattleActionQueueEntry* action;
    BattleQueueTargetEntry* target;

    action = BattleActionQueueAlloc();
    target = BattleQueue2GetPtr();
    action->unk1 = 1;
    action->unk8 = -1;
    action->actionId = actorId;
    action->unk5 = animeId;
    action->unk3 = actioId;
    action->unk2 = effectParam;
    action->unk4 = 0;
    action->unk6 = arg4;

    target->targetId = actorId;
    target->attackerId = actorId;
    target->hurtAnimScript = 0x33;
    target->flags = flags;
    target->targetStatus = statusMask;
    func_800A317C();
}

// find arg0 in g_BattleSceneContext.attackIDs[]; returns its index, or 0x20 (and signals
// SysSetEngineErrorCode) if it is not present
s32 BattleGetAttackIdInSceneByAttackId(s32 arg0) {
    s32 i;
    u16* p;

    for (i = 0, p = g_BattleSceneContext.attackIDs; i < LEN(g_BattleSceneContext.attackIDs); i++) {
        if (*p == arg0) {
            break;
        }
        p++;
    }
    if (i == LEN(g_BattleSceneContext.attackIDs)) {
        SysSetEngineErrorCode(0x20);
    }
    return i;
}

// Applies the stat multiplier for the given value and returns it
// statIndex: BattleStatMultIndex
static s32 BattleApplyStatMult(s32 arg0, s32 value, s32 statIndex) {
    s32 mult = g_BattleWork.turn[arg0].statMults[statIndex];

    return value + ((value * mult) / 100);
}

// adds deltaPct to each stat multiplier selected by statMask (bit i = index into statMults), clamped to +-100
static void BattleAddStatMult(s32 unitId, s32 deltaPct, s32 statMask) {
    s32 i;

    for (i = 0; i < NUM_STAT_MULTS; i++) {
        if ((statMask >> i) & 1) {
            s32 value = g_BattleWork.turn[unitId].statMults[i] + deltaPct;

            if (value > 100) {
                value = 100;
            }
            if (value < -100) {
                value = -100;
            }
            g_BattleWork.turn[unitId].statMults[i] = value;
        }
    }
}

// nonzero if g_BattleSceneContext.encounterType is < 3
static u32 func_800B12DC(void) {
    u32 result = 0;
    s32 cmp = (s32)g_BattleSceneContext.encounterType;

    if (cmp < 3) {
        result = (u32)~g_BattleSceneContext.encounterType >> 0x1F;
    }
    return result;
}

// invalidates (unk2 = -1) any occupied actionQueue entry (unk0 != 0xFF)
// of category arg0 whose priority is >= arg1; see BattleCopyBattleActionToBattleQueue, which pushes
// entries into this same queue
void BattleInvalidateQueuedMessages(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < LEN(g_BattleSceneContext.actionQueue); i++) {
        if (g_BattleSceneContext.actionQueue[i].unitID == arg0) {
            u8 val = g_BattleSceneContext.actionQueue[i].priority;
            if (val != 0xFF && val >= arg1) {
                g_BattleSceneContext.actionQueue[i].unitID = -1;
            }
        }
    }
}

static s32 BattleScriptReadU16(void) {
    s32 value;

    value = D_800F4AC0[D_800F4AC4->pc++];
    value |= D_800F4AC0[D_800F4AC4->pc++] << 8;

    return value;
}

// Resolve a packed variable reference for the battle-script VM (BattleOpcodeCycle):
// map combatant arg0 + descriptor arg1 to a backing pointer (*arg2) and return
// a bit offset into it. arg1 < 0x2000 selects the per-combatant variable bank
// D_800F87F0[arg0] (0x80 bytes each); arg1 < 0x4000 selects the shared,
// battle-wide bank D_800F83A4; otherwise the per-combatant stat record
// g_BattleState.combatant[arg0] (0x68 bytes each). BattleOpcodeReadVal /
// BattleOpcodeWriteVal then read or write at that bit offset.
static s32 BattleOpcodeValOffs(s32 arg0, s32 arg1, void** arg2) {
    s32 var_a1;

    var_a1 = arg1;
    if (var_a1 < 0x2000) {
        *arg2 = &D_800F87F0[arg0];
    } else if (var_a1 < 0x4000) {
        *arg2 = D_800F83A4;
        var_a1 -= 0x2000;
    } else {
        *arg2 = &g_BattleState.combatant[arg0];
        var_a1 -= 0x4000;
    }
    return var_a1;
}

// Writes `value` to the battle-script VM's variable storage at the
// specified bit offset with the specified access width type.
// A width type outside of the 0-3 range is undefined behaviour.
void BattleOpcodeWriteVal(s32 arg0, s32 widthType, s32 arg2, s32 value) {
    void* buffer;
    s32 bitOffset;
    u8 bitmask;
    u8* u8buffer;
    u16* u16buffer;

    bitOffset = BattleOpcodeValOffs(arg0, arg2, &buffer);
    switch (widthType) {
    case WIDTH_BIT:
        u8buffer = (u8*)buffer;
        u8buffer += bitOffset >> 3;
        bitmask = 1 << (bitOffset & 7);

        // Clear the bit before setting it
        *u8buffer = *u8buffer & ~bitmask;
        if (value != 0) {
            *u8buffer |= bitmask;
        }
        break;
    case WIDTH_BYTE:
        u8buffer = (u8*)buffer;
        u8buffer += bitOffset / 8;
        *u8buffer = value;
        break;
    case WIDTH_HALF:
        u16buffer = (u16*)buffer;
        u16buffer += bitOffset / 16;
        *u16buffer = value;
        break;
    case WIDTH_WORD:
        // Advances buffer itself (the target stores the pointer back to the stack)
        buffer = (u32*)buffer + (bitOffset / 32);
        *((u32*)buffer) = value;
        break;
    }
}

// Reads a value from the battle-script VM's variable storage at the
// specified bit offset with the specified access width type.
// A width type outside of the 0-3 range is undefined behaviour.
s32 BattleOpcodeReadVal(s32 arg0, s32 widthType, s32 arg2) {
    s32 result;
    void* buffer;
    s32 bitOffset;

    // Casting buffer directly in the byte cases doesn't match;
    // the original likely used typed pointers per width
    u8* u8buffer;
    u16* u16buffer;
    u32* u32buffer;

    bitOffset = BattleOpcodeValOffs(arg0, arg2, &buffer);
    switch (widthType) {
    case WIDTH_BIT:
        u8buffer = (u8*)buffer;
        result = (u8buffer[bitOffset >> 3] >> (bitOffset & 7)) & 1;
        break;
    case WIDTH_BYTE:
        u8buffer = (u8*)buffer;
        result = u8buffer[bitOffset >> 3];
        break;
    case WIDTH_HALF:
        u16buffer = (u16*)buffer;
        result = u16buffer[bitOffset >> 4];
        break;
    case WIDTH_WORD:
        u32buffer = (u32*)buffer;
        result = u32buffer[bitOffset >> 5];
        break;
    }
    return result;
}

// Push `value` onto the operand stack as `size` bytes, most significant byte
// first. Sizes above 3 (or negative) push nothing; the cases deliberately fall
// through so that each one pushes one fewer byte than the last.
static void BattleOpcodePushToStack(s32 size, u32 value) {
    switch (size) {
    case 3:
        D_800F4AC4->stack[--D_800F4AC4->sp] = value;
        value >>= 8;
    case 2:
        D_800F4AC4->stack[--D_800F4AC4->sp] = value;
        value >>= 8;
    case 1:
    case 0:
        D_800F4AC4->stack[--D_800F4AC4->sp] = value;
    }
}

// Stores a value to the battle-script VM's variable storage based on `arg0`. This
// seems to be a "header" that encodes the type and size of the payload to be stored.
void BattleOpcodeStoreVal(s32 arg0) {
    // arg0 >> 4 seems to represent the type of payload layout,
    // while the lower nibble represents the size of the payload (if applicable).
    s32 selector = arg0 >> 4;
    s32 size = arg0 & 0xF;
    s32 i;

    switch (selector) {
    case 0:
        BattleOpcodePushToStack(size, D_800F4AC4->var[0][0]);
        break;
    case 1:
        BattleOpcodePushToStack(2, D_800F4AC4->var[0][0]);
        break;
    case 2:
        for (i = LEN(D_800F4AC4->var[0]); i > 0; --i) {
            if ((D_800F4AC4->unk28[0] >> i - 1) & 1) {
                BattleOpcodePushToStack(size, D_800F4AC4->var[0][i - 1]);
            }
        }
        BattleOpcodePushToStack(2, D_800F4AC4->unk28[0]);
        break;
    }

    D_800F4AC4->sp--;
    D_800F4AC4->stack[D_800F4AC4->sp] = arg0;
}

// Pop a `size`-byte big-endian value off the operand stack. The inverse of
// BattleOpcodePushToStack, and likewise falls through so each case consumes one byte.
static s32 BattleOpcodePopFromStack(s32 size) {
    s32 value = 0;
    u8 byte;

    switch (size) {
    case 3:
        value = D_800F4AC4->stack[D_800F4AC4->sp++];
    case 2:
        byte = D_800F4AC4->stack[D_800F4AC4->sp++];
        value <<= 8;
        value |= byte;
    case 1:
    case 0:
        byte = D_800F4AC4->stack[D_800F4AC4->sp++];
        value <<= 8;
        value |= byte;
    }
    return value;
}

// Loads a value from the battle-script VM's operand stack into the specified variable slot.
// Returns the header byte that was popped from the stack.
s32 BattleOpcodeLoadVal(s32 arg0) {
    s32 header = D_800F4AC4->stack[D_800F4AC4->sp++];
    s32 payload;
    s32 selector;
    s32 size;
    s32 i;

    // Header byte: upper nibble seems to represent the type of payload stored,
    // while the lower nibble represents the size of the payload (if applicable).
    selector = header >> 4;
    size = header & 0xF;

    D_800F4AC4->unk18[arg0] = selector;
    D_800F4AC4->unk20[arg0] = size;

    switch (selector) {
    case 0:
        D_800F4AC4->unk28[arg0] = 0x3FF;
        payload = BattleOpcodePopFromStack(size);
        for (i = LEN(D_800F4AC4->var[arg0]) - 1; i >= 0; i--) {
            D_800F4AC4->var[arg0][i] = payload;
        }
        break;
    case 1:
        D_800F4AC4->var[arg0][0] = BattleOpcodePopFromStack(2);
        break;
    case 2:
        D_800F4AC4->unk28[arg0] = BattleOpcodePopFromStack(2);
        for (i = 0; i < LEN(D_800F4AC4->var[arg0]); i++) {
            if ((D_800F4AC4->unk28[arg0] >> i) & 1) {
                D_800F4AC4->var[arg0][i] = BattleOpcodePopFromStack(size);
            }
        }
        break;
    }
    return header;
}

// Evaluate the operand at the script cursor without consuming it: run the
// normal operand fetch, then rewind the stack pointer to where it started so
// the operand bytes it popped stay available to the next read.
static s32 BattleOpcodeLoadValWithoutPop(s32 arg0) {
    s32 sp = D_800F4AC4->sp;
    s32 result = BattleOpcodeLoadVal(arg0);

    D_800F4AC4->sp = sp;
    return result;
}

u32 BattleOpcodeMakeMath(s32 lhs, s32 rhs) {
    s32 a = D_800F4AC4->var[0][lhs];
    s32 b = D_800F4AC4->var[1][rhs];
    u32 result = 0;

    switch (D_800F4AC4->opcode) {
    case 0x30:
        result = a + b;
        break;
    case 0x31:
        result = a - b;
        break;
    case 0x32:
        result = a * b;
        break;
    case 0x33:
        result = (u32)a / (u32)b;
        break;
    case 0x34:
        result = (u32)a % (u32)b;
        break;
    case 0x35:
        result = a & b;
        break;
    case 0x36:
        result = a | b;
        break;
    case 0x37:
        result = ~a;
        break;
    }
    return result;
}

static s32 BattleScriptCompare(s32 lhs, s32 rhs) {
    u32 a = D_800F4AC4->var[0][lhs];
    u32 b = D_800F4AC4->var[1][rhs];
    s32 result = 0;

    switch (D_800F4AC4->opcode) {
    case 0x40:
        if (a == b) {
            result = 1;
        }
        break;
    case 0x41:
        if (a != b) {
            result = 1;
        }
        break;
    case 0x42:
        if (a >= b) {
            result = 1;
        }
        break;
    case 0x43:
        if (a <= b) {
            result = 1;
        }
        break;
    case 0x44:
        if (a > b) {
            result = 1;
        }
        break;
    case 0x45:
        if (a < b) {
            result = 1;
        }
        break;
    }

    return result;
}

static s32 BattleOpcodeValueConvertToBool(s32 arg0) {
    s32 result;
    s32 i;
    u16 mask;

    result = 0;
    i = 0;
    mask = D_800F4AC4->unk28[arg0];
    for (; i < LEN(D_800F4AC4->var[arg0]); i++) {
        if (((mask >> i) & 1) && (D_800F4AC4->var[arg0][i] != 0)) {
            result |= 1 << i;
        }
    }

    return (result & 0xFFFF) != 0;
}

static s32 BattleScriptCollapseVarBank(s32 arg0) {
    s32 i;
    s32 v;
    s32 mask;

    i = 0;
    if (D_800F4AC4->unk18[arg0] == 2) {
        v = 0;
        mask = D_800F4AC4->unk28[arg0];
        for (i = 0; i < 10; i++) {
            if ((mask >> i) & 1) {
                v = D_800F4AC4->var[arg0][i];
                break;
            }
        }
        D_800F4AC4->unk28[arg0] = 0x3FF;
        for (i = 9; i >= 0; i--) {
            D_800F4AC4->var[arg0][i] = v;
        }
        i = 1;
    }
    return i;
}

extern s32 D_800E7CFC[];
static s32 func_800B2C60(s32 arg0);
static void func_800B2CAC(s32 arg0, s32 arg1);
void func_800B2CFC(s32 arg0, s32 arg1);
u16 BattleGetRndU16(void);
static s32 BattleOpcodeCountActiveBits(u16 arg0);
static void BattleQueueOpcodeAction(s16 unitId, s16 actionType, s16 attackIndex);

void BattleOpcodeCycle(s32 actorId, s32 script, s32 presetIdx) {
    s32 args[82];
    s32 done;
    s32 i;
    s32 j;
    s32 bit;

    done = 0;
    D_800F4AC0 = (u8*)script;
    D_800F4AC4 = (BattleScriptVm*)g_CurrentAction;
    D_800F4AC4->unk0 = actorId;
    D_800F4AC4->pc = 0;
    D_800F4AC4->sp = 0x200;
    while (!done) {
        bit = 1;
        D_800F4AC4->opcode = D_800F4AC0[D_800F4AC4->pc++];
        D_800F4AC4->unk10 = D_800F4AC4->opcode & 0xF;
        D_800F4AC4->unk14 = D_800F4AC4->opcode >> 4;
        switch (D_800F4AC4->unk14) {
        case 0: {
            s32 addr = BattleScriptReadU16() & 0xFFFF;

            if (addr >= 0x4000) {
                for (i = 0; i < 10; i++) {
                    D_800F4AC4->var[0][i] = BattleOpcodeReadVal(i, D_800F4AC4->opcode, addr);
                }
                D_800F4AC4->unk28[0] = 0x3FF;
                BattleOpcodeStoreVal(D_800F4AC4->unk10 + 0x20);
            } else {
                D_800F4AC4->var[0][0] = BattleOpcodeReadVal(D_800F4AC4->unk0, D_800F4AC4->opcode, addr);
                BattleOpcodeStoreVal(D_800F4AC4->opcode);
            }
            break;
        }
        case 1:
            D_800F4AC4->var[0][0] = BattleScriptReadU16() & 0xFFFF;
            BattleOpcodeStoreVal(D_800F4AC4->opcode);
            break;
        case 3: {
            s32 width;

            D_800F4AC4->unk20[1] = 0;
            D_800F4AC4->unk18[1] = 0;
            D_800F4AC4->unk28[1] = 0x3FF;
            if (D_800F4AC4->unk10 != 7) {
                BattleOpcodeLoadVal(1);
            }
            BattleOpcodeLoadVal(0);
            for (i = 0; i < 10; i++) {
                if (((D_800F4AC4->unk28[0] & D_800F4AC4->unk28[1]) >> i) & 1) {
                    D_800F4AC4->var[0][i] = BattleOpcodeMakeMath(i, i);
                }
            }
            width = D_800F4AC4->unk20[0];
            if (width < D_800F4AC4->unk20[1]) {
                width = D_800F4AC4->unk20[1];
            }
            if (D_800F4AC4->unk18[0] || D_800F4AC4->unk18[1]) {
                D_800F4AC4->unk28[0] &= D_800F4AC4->unk28[1];
                width |= 0x20;
            }
            BattleOpcodeStoreVal(width);
            break;
        }
        case 4: {
            s32 mask = 0;

            BattleOpcodeLoadVal(1);
            BattleOpcodeLoadVal(0);
            for (i = 0; i < 10; i++) {
                if (((D_800F4AC4->unk28[0] & D_800F4AC4->unk28[1]) >> i) & 1) {
                    if (BattleScriptCompare(i, i)) {
                        mask |= 1 << i;
                    }
                }
            }
            if (!D_800F4AC4->unk18[0] && !D_800F4AC4->unk18[1]) {
                D_800F4AC4->var[0][0] = mask != 0;
                BattleOpcodeStoreVal(0);
            } else {
                D_800F4AC4->var[0][0] = mask;
                BattleOpcodeStoreVal(2);
            }
            break;
        }
        case 5:
            switch (D_800F4AC4->unk10) {
            case 0:
                BattleOpcodeLoadVal(1);
                BattleOpcodeLoadVal(0);
                D_800F4AC4->var[0][0] = BattleOpcodeValueConvertToBool(1) & BattleOpcodeValueConvertToBool(0);
                BattleOpcodeStoreVal(0);
                break;
            case 1:
                BattleOpcodeLoadVal(1);
                BattleOpcodeLoadVal(0);
                D_800F4AC4->var[0][0] = BattleOpcodeValueConvertToBool(1) | BattleOpcodeValueConvertToBool(0);
                BattleOpcodeStoreVal(0);
                break;
            case 2:
                BattleOpcodeLoadVal(0);
                D_800F4AC4->var[0][0] = !BattleOpcodeValueConvertToBool(0);
                BattleOpcodeStoreVal(0);
                break;
            }
            break;
        case 6: {
            s32 n = 0;

            D_800F4AC4->var[0][0] = 0;
            switch (D_800F4AC4->unk10) {
            case 2:
                n = 1;
                D_800F4AC4->var[0][0] |= D_800F4AC0[D_800F4AC4->pc + 2] << 16;
            case 1:
                n++;
                D_800F4AC4->var[0][0] |= D_800F4AC0[D_800F4AC4->pc + 1] << 8;
            case 0:
                D_800F4AC4->var[0][0] |= D_800F4AC0[D_800F4AC4->pc];
                D_800F4AC4->pc += n + 1;
                BattleOpcodeStoreVal(D_800E7CFC[n]);
                break;
            }
            break;
        }
        case 7: {
            switch (D_800F4AC4->unk10) {
            case 0: {
                s32 addr = (u16)BattleScriptReadU16();

                BattleOpcodeLoadVal(0);
                BattleScriptCollapseVarBank(0);
                if (!D_800F4AC4->var[0][0]) {
                    D_800F4AC4->pc = addr;
                }
                break;
            }
            case 1: {
                s32 addr = (u16)BattleScriptReadU16();

                BattleOpcodeLoadVal(1);
                BattleScriptCollapseVarBank(1);
                BattleOpcodeLoadValWithoutPop(0);
                BattleScriptCollapseVarBank(0);
                if (D_800F4AC4->var[0][0] != D_800F4AC4->var[1][0]) {
                    D_800F4AC4->pc = addr;
                }
                break;
            }
            case 2:
                D_800F4AC4->pc = BattleScriptReadU16() & 0xFFFF;
                break;
            case 3:
                done = 1;
                break;
            case 4:
                BattleOpcodeLoadVal(0);
                break;
            case 5:
                BattleOpcodeLoadVal(0);
                if (presetIdx >= 0) {
                    func_800A64A0(presetIdx, D_800F4AC4->var[0][0]);
                }
                break;
            }
            break;
        }
        case 8:
            switch (D_800F4AC4->unk10) {
            case 0:
                BattleOpcodeLoadValWithoutPop(0);
                if (D_800F4AC4->unk18[0] != 1) {
                    s32 header = BattleOpcodeLoadVal(0);

                    BattleOpcodeLoadVal(1);
                    D_800F4AC4->unk28[0] &= D_800F4AC4->var[1][0];
                    BattleOpcodeStoreVal(header);
                }
                break;
            case 2:
                BattleOpcodeLoadVal(0);
                D_800F4AC4->var[0][0] = BattleOpcodeGetRndBit(D_800F4AC4->var[0][0]) & 0xFFFF;
                BattleOpcodeStoreVal(2);
                break;
            case 1:
                D_800F4AC4->var[0][0] = BattleGetRndU16();
                BattleOpcodeStoreVal(2);
                break;
            case 3: {
                s32 size = 1;

                BattleOpcodeLoadVal(0);
                if (BattleScriptCollapseVarBank(0)) {
                    size = D_800F4AC4->unk20[0];
                } else {
                    D_800F4AC4->var[0][0] = BattleOpcodeCountActiveBits(D_800F4AC4->var[0][0] & 0x3FF);
                }
                BattleOpcodeStoreVal(size);
                break;
            }
            case 4: {
                u32 best = 0;
                s32 mask = 0;
                s32 k;

                BattleOpcodeLoadVal(0);
                for (k = 0; k < 10; k++) {
                    if ((D_800F4AC4->unk28[0] >> k) & 1) {
                        if (D_800F4AC4->var[0][k] == best) {
                            mask |= 1 << k;
                        } else if (D_800F4AC4->var[0][k] > best) {
                            best = D_800F4AC4->var[0][k];
                            mask = 1 << k;
                        }
                    }
                }
                D_800F4AC4->var[0][0] = mask & 0xFFFF;
                BattleOpcodeStoreVal(2);
                break;
            }
            case 5: {
                u32 best = 0xFFFFFF;
                s32 mask = 0;
                s32 k;

                BattleOpcodeLoadVal(0);
                for (k = 0; k < 10; k++) {
                    if ((D_800F4AC4->unk28[0] >> k) & 1) {
                        if (D_800F4AC4->var[0][k] == best) {
                            mask |= 1 << k;
                        } else if (D_800F4AC4->var[0][k] < best) {
                            best = D_800F4AC4->var[0][k];
                            mask = 1 << k;
                        }
                    }
                }
                D_800F4AC4->var[0][0] = mask & 0xFFFF;
                BattleOpcodeStoreVal(2);
                break;
            }
            case 6:
                BattleOpcodeLoadVal(0);
                D_800F4AC4->var[0][0] = func_800B2C60(D_800F4AC4->var[0][0]);
                BattleOpcodeStoreVal(2);
                break;
            case 7:
                BattleOpcodeLoadVal(0);
                D_800F4AC4->var[0][0] = 1 << D_800F4AC4->var[0][0];
                BattleOpcodeStoreVal(2);
                break;
            }
            break;
        case 9:
            switch (D_800F4AC4->unk10) {
            case 0: {
                s32 width;
                s32 addr;
                s32 mask;

                BattleOpcodeLoadVal(0);
                BattleScriptCollapseVarBank(0);
                BattleOpcodeLoadVal(1);
                width = D_800F4AC4->unk20[1];
                if ((u32)D_800F4AC4->var[1][0] >= 0x4000) {
                    addr = D_800F4AC4->var[1][0];
                    BattleOpcodeLoadVal(1);
                    mask = BattleOpcodeReadVal(D_800F4AC4->unk0, D_800F4AC4->unk20[1], D_800F4AC4->var[1][0]);
                    for (i = 0; i < 10; i++) {
                        if ((1 << i) & mask) {
                            BattleOpcodeWriteVal(i, width, addr, D_800F4AC4->var[0][0]);
                        }
                    }
                } else {
                    BattleOpcodeWriteVal(D_800F4AC4->unk0, width, D_800F4AC4->var[1][0], D_800F4AC4->var[0][0]);
                }
                break;
            }
            case 1:
                BattleOpcodeLoadVal(0);
                break;
            case 2:
                BattleOpcodeLoadVal(1);
                BattleOpcodeLoadVal(0);
                BattleQueueOpcodeAction(
                    SysGetLsbNumber(g_BattleState.scriptSelfMask), D_800F4AC4->var[0][0], D_800F4AC4->var[1][0]);
                break;
            case 3: {
                u8 c;

                BattleQueueOpcodeAction(
                    D_800F4AC4->unk0, 0x21,
                    BattleAddMessageToStringBuffer(&D_800F4AC0[D_800F4AC4->pc], &g_BattleState.unk2C) + 0x100);
                while ((c = D_800F4AC0[D_800F4AC4->pc++]) != 0xFF) {
                    if (c >= 0xEA && c < 0xF2) {
                        D_800F4AC4->pc += 2;
                    }
                }
                break;
            }
            case 4: {
                BattleOpcodeLoadVal(1);
                BattleOpcodeLoadVal(0);
                for (j = 0; j < 10; j++) {
                    if (D_800F4AC4->var[1][0] & (bit << j)) {
                        for (i = 0; i < 10; i++) {
                            if (D_800F4AC4->var[0][0] & (bit << i)) {
                                func_800B2CFC(i, j);
                            }
                        }
                        break;
                    }
                }
                break;
            }
            case 5:
                BattleOpcodeLoadVal(1);
                BattleOpcodeLoadVal(0);
                func_800B2CAC(D_800F4AC4->var[0][0], D_800F4AC4->var[1][0]);
                break;
            case 6:
                BattleOpcodeLoadVal(1);
                BattleOpcodeLoadVal(0);
                func_800AE764(D_800F4AC4->var[0][0], D_800F4AC4->var[1][0], 0);
                break;
            }
            break;
        case 10:
            switch (D_800F4AC4->unk10) {
            case 0: {
                s32 n = D_800F4AC0[D_800F4AC4->pc++];

                args[0] = (s32)&D_800F4AC0[D_800F4AC4->pc];
                while (D_800F4AC0[D_800F4AC4->pc++]) {
                }
                for (i = 0; i < n; i++) {
                    BattleOpcodeLoadVal(0);
                    BattleScriptCollapseVarBank(0);
                    args[i + 1] = D_800F4AC4->var[0][0];
                }
                break;
            }
            case 1:
                BattleOpcodeLoadVal(1);
                BattleOpcodeLoadVal(0);
                break;
            }
            break;
        }
    }
}

void BattleInitScriptContext(s32 arg0, s32 priority, s32 arg2) {
    s32 opponentAliveMask;
    s32 opponentDeadMask;
    s32 allyAliveMask;
    s32 allyDeadMask;
    s32 activeOpponents;
    s32 activeAllies;
    s32 swapTmp;

    g_BattleScriptActionPriority = priority;
    D_800F4ACC = arg2;

    if (arg0 < 0) {
        return;
    }

    // Masks default to the enemy's perspective (opponents = party, allies = enemies)
    activeOpponents = g_BattleState.playerUnitMask & g_BattleData.unk152;
    activeAllies = g_BattleState.enemyUnitMask & g_BattleData.unk152;

    opponentAliveMask = activeOpponents & ~g_BattleData.downedActors;
    opponentDeadMask = activeOpponents & g_BattleData.downedActors;
    allyAliveMask = activeAllies & ~g_BattleData.downedActors;
    allyDeadMask = activeAllies & g_BattleData.downedActors;

    // Swap to the party's perspective when the actor is on the party team
    if (BattleUnitIsOnPartyTeam(arg0)) {
        swapTmp = opponentAliveMask;
        opponentAliveMask = allyAliveMask;
        allyAliveMask = swapTmp;

        swapTmp = opponentDeadMask;
        opponentDeadMask = allyDeadMask;
        allyDeadMask = swapTmp;
    }

    opponentAliveMask &= ~g_BattleSceneContext.petrifiedMask;

    g_BattleState.scriptSelfMask = 1 << arg0;
    g_BattleState.scriptAllyAliveMask = allyAliveMask;
    g_BattleState.scriptAllyDeadMask = allyDeadMask;
    g_BattleState.scriptOpponentDeadMask = opponentDeadMask;
    g_BattleState.scriptOpponentAliveMask = opponentAliveMask;
    g_BattleState.scriptOpponentNonPetrifiedMask = opponentAliveMask;

    g_BattleState.allUnitsMask = g_BattleData.unitPresentMask & g_BattleState.presentMask;
    g_BattleState.partyGil = Savemap.gil;
}

static void BattleQueueOpcodeAction(s16 unitId, s16 actionType, s16 attackIndex) {
    BattleActionEntry action;
    u8 categories[2] = {CMD_SUMMON, CMD_ENEMY_SKILL};
    u8 categoryBases[2] = {0x38, 0x48}; // D_800A0290[1], D_800A0290[2]
    u32 i;
    u16 mask;

    for (i = 0; i < LEN(categories); i++) {
        if (actionType == categories[i]) {
            attackIndex -= categoryBases[i];
        }
    }
    if (actionType == 0x20) { // non-player: monster/counter scene-attack id
        attackIndex = BattleGetAttackIdInSceneByAttackId(attackIndex);
    }

    mask = g_BattleState.scriptOpponentNonPetrifiedMask;
    g_BattleState.combatant[unitId].attackMask = mask;
    action.priority = g_BattleScriptActionPriority;
    action.unitID = unitId;
    action.actionType = actionType;
    action.attackIndex = attackIndex;
    action.targetMask = mask;
    BattleCopyBattleActionToBattleQueue(&action);
}

static AttackData* BattleGetAttackData(s32 id);
static s32 func_800B2C60(s32 arg0) {
    s32 var_s0;
    AttackData* ret;

    var_s0 = 0;
    if (arg0 <= 0xFFFE) {
        ret = BattleGetAttackData(arg0);
        if (ret) {
            var_s0 = ret->mpCost;
        }
    }
    return var_s0;
}

static void func_800B2CAC(s32 arg0, s32 arg1) {
    switch (arg0) {
    case 0:
        D_800F83A6 = Savemap.memory_bank_1[arg1];
        return;
    case 1:
        Savemap.memory_bank_1[arg1] = D_800F83A6;
        return;
    }
}

void func_800B2CFC(s32 arg0, s32 arg1) {
    s32 i;

    g_BattleWork.turn[arg1].senseTargetMask = arg0;
    g_BattleWork.turn[arg1].statusProtectionMask |= 1;

    g_BattleState.combatant[arg0].curHP = g_BattleState.combatant[arg1].curHP;
    g_BattleState.combatant[arg0].curMP = g_BattleState.combatant[arg1].curMP;
    g_BattleState.combatant[arg0].status = g_BattleState.combatant[arg1].status;
    g_BattleState.combatant[arg0].prevStatus = g_BattleState.combatant[arg1].prevStatus;

    g_BattleWork.turn[arg0].hpChangeRate = g_BattleWork.turn[arg1].hpChangeRate;
    g_BattleWork.turn[arg0].unk28 = g_BattleWork.turn[arg1].unk28;
    g_BattleWork.turn[arg0].turnFlags = g_BattleWork.turn[arg1].turnFlags;

    for (i = 0; i < NUM_STATUS_TIMERS; ++i) {
        g_BattleWork.turn[arg0].statusTimers[i] = g_BattleWork.turn[arg1].statusTimers[i];
    }

    for (i = 0; i < NUM_STAT_MULTS; ++i) {
        g_BattleWork.turn[arg0].statMults[i] = g_BattleWork.turn[arg1].statMults[i];
    }

    BattleUnitCalcSpeed(arg0);
    BattleInitUnitAction(arg0);
}

// ids below 256 index the kernel table; higher ones are the scene's own
static AttackData* BattleGetAttackData(s32 id) {
    AttackData* ret;
    s32 i;

    ret = NULL;
    if (id < 256) {
        ret = &D_800708C4[id];
    } else {
        for (i = 0; i < 32; i++) {
            if (g_BattleSceneContext.attackIDs[i] == id) {
                ret = &g_BattleSceneContext.attacks[i];
                break;
            }
        }
    }
    return ret;
}

static u8 func_800B2F30(void) { return SysGetRandomByteFromTable(); }

u16 BattleGetRndU16(void) { return SysRandomTwoBytes(); }

// scale a 16-bit value into the range 1..100
static s32 BattleGetRnd164(void) { return (((BattleGetRndU16() & 0xFFFF) * 0x63) / 0xFFFF) + 1; }

static s32 func_800B2FC4(s32 arg0) { return (arg0 * (func_800B2F30() + 0xF01)) >> 12; }

static s32 BattleOpcodeCountActiveBits(u16 arg0) {
    s32 count = 0;

    while (arg0 != 0) {
        if (arg0 & 1) {
            count++;
        }
        arg0 >>= 1;
    }
    return count;
}

// Returns the value of a randomly selected set bit in arg0
s32 BattleOpcodeGetRndBit(u16 arg0) {
    u16 bit = 0;

    // Count the set bits in arg0
    s32 n = BattleOpcodeCountActiveBits(arg0);
    if (n != 0) {
        // Get a random index within the range of set bits
        n = func_800B2F30() % n;

        // Loop through each bit of arg0 until we find the random one
        for (bit = 1; bit != 0; bit <<= 1) {
            // Count down on each set bit, stop at the chosen one
            if (arg0 & bit && --n < 0) {
                break;
            }
        }
    }
    return bit;
}
