// Native build only: definitions for what the battle overlay still takes from
// assembly on the PS1. Drafted from a failed link by a local script, then
// edited by hand. One definition per line, sorted by name. When a function
// here is matched in C, delete its line.
#include <game.h>
#include "../battle/battle_private.h"
#include "../magic/magic.h"
#include "magic_native.h"

// An array that the C declares with no size gets the room it has on the PS1:
// the distance to the next symbol, and 0x100 bytes at least.
#define PS1_COUNT(type, bytes) (((bytes) + sizeof(type) - 1) / sizeof(type))

// Where the data lives. main loads BATTLE.X to 0x800A0000 and KERNEL.BIN to
// its PS1 addresses, and src/pc/main.c maps that range. In the 32-bit build
// AT_PS1 binds a symbol to its PS1 address. That gives the initialised data
// its values from the file, keeps the pointers in that data valid (they point
// into the overlay's bss), and keeps symbols that overlap on the PS1
// overlapping. The 64-bit build is a link check only: there AT_PS1 is the
// plain definition, with zero for every value.
// Not bound: g_db, D_800F5740, D_800F57D8 and the four menu objects of
// func_800D8D78 (D_800F4E8C, D_800F508C, D_800F50AC, D_800F512C), all larger
// here than on the PS1: a native primitive tag has 8 bytes. Also not bound:
// D_80163C74, and the tables of function pointers, which have their C
// initialisers below: a PS1 table holds PS1 code addresses.
// BATRES reads EXP/AP/gil, level rows and item rewards as one results area.
// Bind those names together; the 64-bit link check reserves the full view.
// D_800707BC and g_BattleMode are one word on the PS1 (g_BattleMode is
// D_800707BC.mode), so both are bound.
#if __SIZEOF_POINTER__ == 4
#define AT_PS1(decl, name, addr) __asm__(".globl " #name "\n.set " #name ", " #addr)
#else
#define AT_PS1(decl, name, addr) decl
#endif

// Data that still lives in assembly
s32 D_80062F54;                                             // battle.c
s32 D_80062F60;                                             // battle.c
s32 D_80062FDC;                                             // battle3.c
AT_PS1(s32 D_800707BC, D_800707BC, 0x800707BC);             // battle.c
AT_PS1(AttackData D_800708C4[256], D_800708C4, 0x800708C4); // game.h
AT_PS1(AttackData D_800722CC[256], D_800722CC, 0x800722CC); // game.h
// The EXP counters at their PS1 addresses: batres.c writes the four start values through
// D_80075D14 - 16, and 14C70.c func_80015668 reads them the same way.
AT_PS1(s32 D_80075D04, D_80075D04, 0x80075D04);                        // game.h
AT_PS1(s32 D_80075D08[PS1_COUNT(s32, 0x100)], D_80075D08, 0x80075D08); // game.h
AT_PS1(u8 D_80075D14[0xD0], D_80075D14, 0x80075D14);                   // batres.c, a BatresExpCounters
AT_PS1(u8 D_80075DE4[4], D_80075DE4, 0x80075DE4);                      // batres.c
AT_PS1(u8 D_80075DE8[4], D_80075DE8, 0x80075DE8);                      // batres.c
AT_PS1(u8 D_80082268[9 * 0x38], D_80082268, 0x80082268);               // 14C70.c
AT_PS1(KernelLimitRecord D_80082290[PS1_COUNT(KernelLimitRecord, 0x1D0)], D_80082290, 0x80082290); // game.h
AT_PS1(u8 D_80082460[3][12], D_80082460, 0x80082460);                                              // batres.c
AT_PS1(u8 D_80082484[0x400], D_80082484, 0x80082484);                  // batres.c, StatGrowth[][8], 2 bytes each
AT_PS1(u16 D_80082884[PS1_COUNT(u16, 0x800)], D_80082884, 0x80082884); // battle.c
AT_PS1(u8 D_80083184[0x40], D_80083184, 0x80083184);                   // game.h
AT_PS1(u8 D_800831C4[PS1_COUNT(u8, 0x100)], D_800831C4, 0x800831C4);   // game.h, magic order (1C0EC.c)
AT_PS1(u8 D_8009D7D8[0x48], D_8009D7D8, 0x8009D7D8);                   // batres.c
AT_PS1(s32 D_8009D7DC, D_8009D7DC, 0x8009D7DC);                        // batres.c
AT_PS1(s32 D_8009D7E0, D_8009D7E0, 0x8009D7E0);                        // batres.c
AT_PS1(u16 D_800D3544, D_800D3544, 0x800D3544);      // battle2.c, in the text behind BattleModelUpdateBoneHeight
AT_PS1(u16 D_800D3546, D_800D3546, 0x800D3546);      // battle2.c
AT_PS1(s32 D_800E7A38, D_800E7A38, 0x800E7A38);      // battle_private.h
AT_PS1(u8 D_800E7A48[0x10], D_800E7A48, 0x800E7A48); // battle_private.h
AT_PS1(u8 D_800E7A58[PS1_COUNT(u8, 0x100)], D_800E7A58, 0x800E7A58); // battle_private.h
// battle.c: the event handlers that BattleProcessEventQueue runs, one table per queue, in the order
// of the PS1 tables at 0x800E7A64, 0x800E7AA8 and 0x800E7AB4 (g_StatusExpireTable).
// D_800E7B1C points to the three. A handler that takes fewer arguments, or an s16, is
// called through the same pointer type on the PS1.
typedef void (*BattleEventHandler)(s32 unitId, s32 param);
void BattleResetManipulatorTimer(s32 arg0);
void BattleEnableLimitToPlayerResettingBar(s32 charIdx, s32 arg1);
void BattleUnitSetCtrlState(s32 unitIdx, s32 limitParam);
void BattleAddStolenItemToReservedItem(s32 arg0, s16 arg1);
void func_800A6590(s32 arg0);
void func_800A6748(s32 arg0);
void BattleUnitChkClearActiveTurn(s32 unitIdx);
void func_800A6798(s32 arg0, s32 arg1);
void BattleUnitEnableBerserkToad(s32 unitIdx);
void BattleUnitClrDisabledTurn(s32 unitIdx);
void BattleUnitSetManipulated(s32 unitIdx, s32 isManipulated);
void func_800A68FC(s32 arg0);
void func_800A6A3C(s32 arg0, s32 arg1);
void func_800A6A70(s32 arg0, s32 arg1);
void BattleUnitFlushEnemyTurnMasks(void);
void BattleTurnSchedUpdateParty(void);
void BattleSearchAndRemoveItemFromSlot(s32 arg0, s32 arg1);
void func_800A6BFC(void);
void BattleSetLimitBreakStringToDisplay(s32 arg0);
void func_800A6C5C(s32 arg0, s32 arg1);
void BattleClearStatusBit(s32 arg0, s32 arg1);
void BattleExpireDeathSentence(s32 arg0);
void BattleChangeSlownumbToPetrify(s32 arg0);
void BattleTickPoison(s32 arg0);
void func_800A6DFC(void);
void func_800A6E04(void);
void BattleHudResetLimit(s32 arg0);
void func_800A6E6C(s32 arg0, s32 arg1);
void BattleRemovePlayersFromBattle(s32 arg0, s32 mask);
void BattleSetItemWasStolenStringToDisplay(s32 arg0, s16 arg1);
void func_800A7060(s32 arg0, s32 arg1);
void func_800A7090(s32 arg0);
void func_800A70C4(s32 arg0, s32 arg1);
void func_800A7130(s32 actor, s32 arg1);
void func_800A71E0(void);
BattleEventHandler D_800E7A64[17] = {
    (BattleEventHandler)BattleResetManipulatorTimer,       // 0
    BattleEnableLimitToPlayerResettingBar,                 // 1
    BattleUnitSetCtrlState,                                // 2
    (BattleEventHandler)BattleAddStolenItemToReservedItem, // 3
    (BattleEventHandler)func_800A6590,                     // 4
    (BattleEventHandler)func_800A6748,                     // 5
    (BattleEventHandler)BattleUnitChkClearActiveTurn,      // 6
    func_800A6798,                                         // 7
    (BattleEventHandler)BattleUnitEnableBerserkToad,       // 8
    (BattleEventHandler)BattleUnitClrDisabledTurn,         // 9
    BattleUnitSetManipulated,                              // 10
    (BattleEventHandler)func_800A68FC,                     // 11
    func_800A6A3C,                                         // 12
    func_800A6A70,                                         // 13
    (BattleEventHandler)BattleUnitFlushEnemyTurnMasks,     // 14
    (BattleEventHandler)BattleTurnSchedUpdateParty,        // 15
    BattleSearchAndRemoveItemFromSlot,                     // 16
};
BattleEventHandler D_800E7AA8[3] = {
    (BattleEventHandler)func_800A6BFC,                      // 0
    (BattleEventHandler)BattleSetLimitBreakStringToDisplay, // 1
    func_800A6C5C,                                          // 2
};
BattleEventHandler g_StatusExpireTable[26] = {
    BattleClearStatusBit,                                      // 0
    BattleClearStatusBit,                                      // 1
    (BattleEventHandler)BattleExpireDeathSentence,             // 2
    (BattleEventHandler)BattleChangeSlownumbToPetrify,         // 3
    BattleClearStatusBit,                                      // 4
    BattleClearStatusBit,                                      // 5
    (BattleEventHandler)BattleTickPoison,                      // 6
    BattleClearStatusBit,                                      // 7
    BattleClearStatusBit,                                      // 8
    BattleClearStatusBit,                                      // 9
    BattleClearStatusBit,                                      // 10
    BattleClearStatusBit,                                      // 11
    (BattleEventHandler)func_800A6DFC,                         // 12
    (BattleEventHandler)func_800A6DFC,                         // 13
    (BattleEventHandler)func_800A6DFC,                         // 14
    (BattleEventHandler)func_800A6DFC,                         // 15
    (BattleEventHandler)func_800A6E04,                         // 16
    (BattleEventHandler)BattleHudResetLimit,                   // 17
    func_800A6E6C,                                             // 18
    BattleRemovePlayersFromBattle,                             // 19
    (BattleEventHandler)BattleSetItemWasStolenStringToDisplay, // 20
    func_800A7060,                                             // 21
    (BattleEventHandler)func_800A7090,                         // 22
    func_800A70C4,                                             // 23
    func_800A7130,                                             // 24
    (BattleEventHandler)func_800A71E0,                         // 25
};
BattleEventHandler* D_800E7B1C[3] = {D_800E7A64, D_800E7AA8, g_StatusExpireTable};
// battle_main.c: the command opcodes that BattleCmdScriptDispatch runs, in the order of the PS1
// table at 0x800E7B28.
void BattleResolveMagicActionIndex(void);
void BattleResolveSummonActionIndex(void);
void BattlePrepareTmpFromItemForUse(void);
void BattleResolveEnemySkillActionIndex(void);
void BattleActionType04(void);
void BattlePrepareTmpForDefend(void);
void BattleResolveLimitActionIndex(void);
void BattleActionType07(void);
void func_800A795C(void);
void BattleActionType09(void);
void BattleActionType0A(void);
void BattleActionType0B(void);
void BattleActionType0C(void);
void BattleLoadActionAttackData(void);
void BattleActionType0E(void);
void BattleQueueCurrentActionEffect(void);
void BattleActionType10(void);
void func_800A853C(void);
void BattleActionType12(void);
void func_800A85B4(void);
void BattleActionType14(void);
void BattleActionType15(void);
void BattleActionType16(void);
void func_800A8A6C(void);
void BattleActionType18(void);
void BattleSetupThrowAction(void);
void BattlePrepareTmpForManip(void);
void BattleActionType1B(void);
void BattleActionType1C(void);
void BattleSetupCoinThrowAction(void);
void BattleActionType1E(void);
void (*g_BattleCmdOpcodeJmpTbl[31])(void) = {
    BattleResolveMagicActionIndex,      // 0x00
    BattleResolveSummonActionIndex,     // 0x01
    BattlePrepareTmpFromItemForUse,     // 0x02
    BattleResolveEnemySkillActionIndex, // 0x03
    BattleActionType04,                 // 0x04
    BattlePrepareTmpForDefend,          // 0x05
    BattleResolveLimitActionIndex,      // 0x06
    BattleActionType07,                 // 0x07
    func_800A795C,                      // 0x08
    BattleActionType09,                 // 0x09
    BattleActionType0A,                 // 0x0A
    BattleActionType0B,                 // 0x0B
    BattleActionType0C,                 // 0x0C
    BattleLoadActionAttackData,         // 0x0D
    BattleActionType0E,                 // 0x0E
    BattleQueueCurrentActionEffect,     // 0x0F
    BattleActionType10,                 // 0x10
    func_800A853C,                      // 0x11
    BattleActionType12,                 // 0x12
    func_800A85B4,                      // 0x13
    BattleActionType14,                 // 0x14
    BattleActionType15,                 // 0x15
    BattleActionType16,                 // 0x16
    func_800A8A6C,                      // 0x17
    BattleActionType18,                 // 0x18
    BattleSetupThrowAction,             // 0x19
    BattlePrepareTmpForManip,           // 0x1A
    BattleActionType1B,                 // 0x1B
    BattleActionType1C,                 // 0x1C
    BattleSetupCoinThrowAction,         // 0x1D
    BattleActionType1E,                 // 0x1E
};
AT_PS1(u8 D_800E7BA4[7][3], D_800E7BA4, 0x800E7BA4);                 // battle_private.h
AT_PS1(u8 D_800E7BBC[0x30], D_800E7BBC, 0x800E7BBC);                 // battle.c, pairs of animation ids
AT_PS1(u8 D_800E7BEC[PS1_COUNT(u8, 0x100)], D_800E7BEC, 0x800E7BEC); // battle.c
// battle.c: handlers run when a status bit changes, in the order of the PS1 table at 0x800E7C7C.
// Four of them take the unit only; the PS1 code calls them through the same pointer type.
typedef void (*BattleStatusHandler)(s32 unit, s32 statusBit, s32 isSet);
void BattlePostAddDeath(s32 arg0, s32 arg1, s32 arg2);
void BattlePostRemoveDeath(s32 arg0, s32 arg1, s32 arg2);
void func_800AEBF0(s32 arg0, s32 arg1, s32 arg2);
void func_800AF380(s32 arg0);
void func_800AF264(s32 arg0, s32 arg1, s32 arg2);
void func_800AF320(s32 arg0, s32 arg1, s32 arg2);
void BattleUnitSetHpChangeRate(s32 arg0, s32 arg1, s32 arg2);
void func_800AF470(s32 arg0);
void func_battle_800AF1A8(s32 arg0);
void BattleRestoreBattleActionIfCan(s32 arg0, s32 arg1, s32 arg2);
void BattleTryApplyHitEffect(s32 arg0, s32 arg1, s32 arg2);
void func_800AF494(s32 arg0, s32 arg1, s32 arg2);
void BattleClearActorSlotReferences(s32 arg0, s32 arg1, s32 arg2);
void BattleUnitInitStatusTimer(s32 arg0, s32 arg1, s32 arg2);
void func_800AEB80(s32 arg0, s32 arg1, s32 arg2);
void func_800AF63C(s32 arg0);
void (*D_800E7C7C[16])(s32 unit, s32 statusBit, s32 isSet) = {
    BattlePostAddDeath,                        // 0
    BattlePostRemoveDeath,                     // 1
    func_800AEBF0,                             // 2
    (BattleStatusHandler)func_800AF380,        // 3
    func_800AF264,                             // 4
    func_800AF320,                             // 5
    BattleUnitSetHpChangeRate,                 // 6
    (BattleStatusHandler)func_800AF470,        // 7
    (BattleStatusHandler)func_battle_800AF1A8, // 8
    BattleRestoreBattleActionIfCan,            // 9
    BattleTryApplyHitEffect,                   // 10
    func_800AF494,                             // 11
    BattleClearActorSlotReferences,            // 12
    BattleUnitInitStatusTimer,                 // 13
    func_800AEB80,                             // 14
    (BattleStatusHandler)func_800AF63C,        // 15
};
AT_PS1(u8 D_800E7CBC[32], D_800E7CBC, 0x800E7CBC);                                             // battle.c
AT_PS1(u8 D_800E7CDC[32], D_800E7CDC, 0x800E7CDC);                                             // battle.c
AT_PS1(s32 D_800E7CFC[3], D_800E7CFC, 0x800E7CFC);                                             // battle.c
AT_PS1(SVECTOR D_800E7D08, D_800E7D08, 0x800E7D08);                                            // battle1.c
AT_PS1(VECTOR D_800E7D10, D_800E7D10, 0x800E7D10);                                             // battle_private.h
AT_PS1(VECTOR D_800E7D20, D_800E7D20, 0x800E7D20);                                             // battle_private.h
AT_PS1(MATRIX D_800E7D30, D_800E7D30, 0x800E7D30);                                             // battle1.c
AT_PS1(Yamada D_800E7D50[PS1_COUNT(Yamada, 0x100)], D_800E7D50, 0x800E7D50);                   // battle1.c
AT_PS1(Yamada D_800E7D98[PS1_COUNT(Yamada, 0x2B8)], D_800E7D98, 0x800E7D98);                   // battle1.c
AT_PS1(Yamada D_800E8050[PS1_COUNT(Yamada, 0x100)], D_800E8050, 0x800E8050);                   // battle_private.h
AT_PS1(Yamada D_800E8068[PS1_COUNT(Yamada, 0xD90)], D_800E8068, 0x800E8068);                   // battle_private.h
AT_PS1(Yamada D_800E8C90[PS1_COUNT(Yamada, 0x100)], D_800E8C90, 0x800E8C90);                   // battle1.c
AT_PS1(s32 D_800E8DF8[0x22], D_800E8DF8, 0x800E8DF8);                                          // battle1.c
AT_PS1(u16 D_800E8E80, D_800E8E80, 0x800E8E80);                                                // battle1.c
AT_PS1(u16 D_800E8E82, D_800E8E82, 0x800E8E82);                                                // battle1.c
AT_PS1(ShortVectorXYZ D_800E8E84[9][NUM_PARTY], D_800E8E84, 0x800E8E84);                       // battle1.c
AT_PS1(ShortVectorXYZ D_800E8F28[9][2], D_800E8F28, 0x800E8F28);                               // battle1.c
AT_PS1(s16 D_800E8F94[9][NUM_PARTY], D_800E8F94, 0x800E8F94);                                  // battle1.c
AT_PS1(s16 D_800E8FCC[9][2], D_800E8FCC, 0x800E8FCC);                                          // battle1.c
AT_PS1(u8 D_800EA19C[PS1_COUNT(u8[4], 0x100)][4], D_800EA19C, 0x800EA19C);                     // battle_private.h
AT_PS1(u8* D_800E9E5C[103], D_800E9E5C, 0x800E9E5C);                                           // battle1.c
AT_PS1(u8* D_800E9FF8[103], D_800E9FF8, 0x800E9FF8);                                           // battle1.c
AT_PS1(u8 D_800EA194[4], D_800EA194, 0x800EA194);                                              // battle1.c
AT_PS1(u8 D_800EA198[4], D_800EA198, 0x800EA198);                                              // battle1.c
AT_PS1(SVECTOR D_800EA1C8[4], D_800EA1C8, 0x800EA1C8);                                         // battle1.c
AT_PS1(u8 D_800EA1E8[4], D_800EA1E8, 0x800EA1E8);                                              // battle1.c
AT_PS1(u16 D_800EA1EC, D_800EA1EC, 0x800EA1EC);                                                // battle1.c
AT_PS1(SVECTOR D_800EA1F0[2][4], D_800EA1F0, 0x800EA1F0);                                      // battle1.c
AT_PS1(u8 D_800EA230[PS1_COUNT(u8, 0x100)], D_800EA230, 0x800EA230);                           // battle1.c
AT_PS1(u16 D_800EA23A[15], D_800EA23A, 0x800EA23A);                                            // battle1.c
AT_PS1(s32 D_800EA258, D_800EA258, 0x800EA258);                                                // battle_private.h
AT_PS1(s32 D_800EA25C, D_800EA25C, 0x800EA25C);                                                // battle_private.h
AT_PS1(s32 D_800EA260, D_800EA260, 0x800EA260);                                                // battle_private.h
AT_PS1(SVECTOR D_800EA264[4], D_800EA264, 0x800EA264);                                         // battle1.c
AT_PS1(SVECTOR D_800EA284[2], D_800EA284, 0x800EA284);                                         // battle1.c
AT_PS1(s32 D_800EA470[PS1_COUNT(s32, 0x100)], D_800EA470, 0x800EA470);                         // battle1.c
AT_PS1(s16 D_800EA4F4[12], D_800EA4F4, 0x800EA4F4);                                            // battle_private.h
AT_PS1(s32 D_800EA50C[PS1_COUNT(s32, 0x461C)], D_800EA50C, 0x800EA50C);                        // battle_private.h
AT_PS1(s32 D_800EEA48[PS1_COUNT(s32, 0x38)], D_800EEA48, 0x800EEA48);                          // battle2.c
AT_PS1(u16 D_800EEA80[16], D_800EEA80, 0x800EEA80);                                            // battle2.c
AT_PS1(u8 D_800EEAA0[0x10], D_800EEAA0, 0x800EEAA0);                                           // battle2.c
AT_PS1(u8 D_800EEAB0[8], D_800EEAB0, 0x800EEAB0);                                              // battle2.c
AT_PS1(u8 D_800EEAB8[0x10], D_800EEAB8, 0x800EEAB8);                                           // battle2.c
AT_PS1(u8 D_800EEAC8[4], D_800EEAC8, 0x800EEAC8);                                              // battle2.c
AT_PS1(u8 D_800EEACC[4], D_800EEACC, 0x800EEACC);                                              // battle2.c
AT_PS1(u8 D_800EEAD0[8], D_800EEAD0, 0x800EEAD0);                                              // battle2.c
AT_PS1(u8 D_800EEAD8[8], D_800EEAD8, 0x800EEAD8);                                              // battle2.c
AT_PS1(u8 D_800EEAE0[0xC], D_800EEAE0, 0x800EEAE0);                                            // battle2.c
AT_PS1(u8 D_800EEAEC[0xC], D_800EEAEC, 0x800EEAEC);                                            // battle2.c
AT_PS1(u8 D_800EEAF8[0xC], D_800EEAF8, 0x800EEAF8);                                            // battle2.c
AT_PS1(u8 D_800EEB04[0xC], D_800EEB04, 0x800EEB04);                                            // battle2.c
AT_PS1(u8 D_800EEB10[0xC], D_800EEB10, 0x800EEB10);                                            // battle2.c
AT_PS1(u8 D_800EEB1C[8], D_800EEB1C, 0x800EEB1C);                                              // battle2.c
AT_PS1(u8 D_800EEB24, D_800EEB24, 0x800EEB24);                                                 // battle2.c
AT_PS1(short D_800EEB28[9][8], D_800EEB28, 0x800EEB28);                                        // battle_private.h
AT_PS1(Yamada D_800EEBB8[PS1_COUNT(Yamada, 0x9F8)], D_800EEBB8, 0x800EEBB8);                   // battle2.c
AT_PS1(Unk800F01DC* D_800F01DC, D_800F01DC, 0x800F01DC);                                       // battle_private.h
AT_PS1(s32 D_800F01E0, D_800F01E0, 0x800F01E0);                                                // battle_private.h
AT_PS1(s32 D_800F01E4, D_800F01E4, 0x800F01E4);                                                // battle_private.h
AT_PS1(BattleSpriteDesc D_800F01E8, D_800F01E8, 0x800F01E8);                                   // battle_private.h
AT_PS1(MATRIX D_800F01F8, D_800F01F8, 0x800F01F8);                                             // battle_private.h
AT_PS1(BattleSpriteDesc D_800F0218, D_800F0218, 0x800F0218);                                   // battle2.c
AT_PS1(SpriteAnim* D_800F0B14[8], D_800F0B14, 0x800F0B14);                                     // battle_private.h
AT_PS1(s8* D_800F0C44[PS1_COUNT(s8*, 0x354)], D_800F0C44, 0x800F0C44);                         // battle_private.h
AT_PS1(s8* D_800F0F98[72], D_800F0F98, 0x800F0F98);                                            // battle_private.h
AT_PS1(MATRIX D_800F10B8, D_800F10B8, 0x800F10B8);                                             // battle_private.h
AT_PS1(s32 D_800F10D8, D_800F10D8, 0x800F10D8);                                                // battle2.c
AT_PS1(s32 D_800F10DC, D_800F10DC, 0x800F10DC);                                                // battle_private.h
AT_PS1(Unk80162978* D_800F10E0, D_800F10E0, 0x800F10E0);                                       // battle2.c
AT_PS1(s32 D_800F10E4, D_800F10E4, 0x800F10E4);                                                // battle2.c
AT_PS1(s32 D_800F10E8, D_800F10E8, 0x800F10E8);                                                // battle2.c
AT_PS1(u8 D_800F10EC[PS1_COUNT(u8, 0x100)], D_800F10EC, 0x800F10EC);                           // battle2.c
AT_PS1(u8 D_800F11E8[PS1_COUNT(u8, 0x11C)], D_800F11E8, 0x800F11E8);                           // battle2.c
AT_PS1(u8 D_800F1304[PS1_COUNT(u8, 0x1CC)], D_800F1304, 0x800F1304);                           // battle2.c
AT_PS1(ModelRenderDesc D_800F14D0, D_800F14D0, 0x800F14D0);                                    // battle2.c
AT_PS1(s32 D_800F14E0[PS1_COUNT(s32, 0x100)], D_800F14E0, 0x800F14E0);                         // battle_private.h
AT_PS1(s32 D_800F15AC[PS1_COUNT(s32, 0x100)], D_800F15AC, 0x800F15AC);                         // battle_private.h
AT_PS1(ModelRenderDesc D_800F1698, D_800F1698, 0x800F1698);                                    // battle_private.h
AT_PS1(MATRIX D_800F16A8, D_800F16A8, 0x800F16A8);                                             // battle_private.h
AT_PS1(MATRIX* D_800F16C8, D_800F16C8, 0x800F16C8);                                            // battle_private.h
AT_PS1(MATRIX D_800F16CC, D_800F16CC, 0x800F16CC);                                             // battle_private.h
AT_PS1(MATRIX* D_800F16EC, D_800F16EC, 0x800F16EC);                                            // battle_private.h
AT_PS1(MATRIX D_800F16F0, D_800F16F0, 0x800F16F0);                                             // battle_private.h
AT_PS1(MATRIX* D_800F1710, D_800F1710, 0x800F1710);                                            // battle_private.h
AT_PS1(SpriteRenderDesc D_800F1714, D_800F1714, 0x800F1714);                                   // battle_private.h
AT_PS1(s16 D_800F1720[6], D_800F1720, 0x800F1720);                                             // battle_private.h
AT_PS1(ModelRenderDesc D_800F1904, D_800F1904, 0x800F1904);                                    // battle_private.h
AT_PS1(SVECTOR D_800F1914, D_800F1914, 0x800F1914);                                            // battle_private.h
AT_PS1(SVECTOR D_800F191C, D_800F191C, 0x800F191C);                                            // battle_private.h
AT_PS1(SVECTOR D_800F1924, D_800F1924, 0x800F1924);                                            // battle_private.h
AT_PS1(SVECTOR D_800F192C, D_800F192C, 0x800F192C);                                            // battle_private.h
AT_PS1(MATRIX D_800F1934, D_800F1934, 0x800F1934);                                             // battle_private.h
AT_PS1(SVECTOR D_800F1954, D_800F1954, 0x800F1954);                                            // battle_private.h
AT_PS1(MATRIX D_800F195C, D_800F195C, 0x800F195C);                                             // battle_private.h
AT_PS1(ModelRenderDesc D_800F197C, D_800F197C, 0x800F197C);                                    // battle_private.h
AT_PS1(u16 D_800F198C, D_800F198C, 0x800F198C);                                                // battle_private.h
AT_PS1(s32 D_800F1990, D_800F1990, 0x800F1990);                                                // battle3.c
AT_PS1(s32 D_800F1994, D_800F1994, 0x800F1994);                                                // battle3.c
AT_PS1(s32 D_800F1998, D_800F1998, 0x800F1998);                                                // battle3.c
AT_PS1(s32 D_800F199C, D_800F199C, 0x800F199C);                                                // battle_private.h
AT_PS1(u8 D_800F19A4, D_800F19A4, 0x800F19A4);                                                 // battle_private.h
AT_PS1(BattleMenuFrame D_800F1E54[PS1_COUNT(BattleMenuFrame, 0x100)], D_800F1E54, 0x800F1E54); // battle_private.h
AT_PS1(s16 D_800F1EF0, D_800F1EF0, 0x800F1EF0);                                                // battle_private.h
AT_PS1(s16 D_800F1F02, D_800F1F02, 0x800F1F02);                                                // battle_private.h
// The battle menu calls its widgets through these two tables. The entries and
// their order are those of the PS1 data at 0x800F2F8C and 0x800F300C.
void BattleClampBattleTimer(void);
void BattleMenuEnterStateA(void);
void BattleMenuEnterStateB(void);
void BattleMenuFlagTableReset(void);
void BattleMenuInitCommandCursor(void);
void BattleMenuInputState13(void);
void BattleMenuInputState18(void);
void BattleMenuInputState1A(void);
void BattleMenuInputState1B(void);
void BattleMenuInputState3(void);
void BattleMenuInputState7(void);
void BattleMenuInputState9(void);
void BattleMenuNoop1(void);
void BattleMenuNoop10(void);
void BattleMenuNoop2(void);
void BattleMenuNoop3(void);
void BattleMenuNoop4(void);
void BattleMenuNoop5(void);
void BattleMenuNoop6(void);
void BattleMenuNoop7(void);
void BattleMenuNoop8(void);
void BattleMenuNoop9(void);
void BattleMenuWidgetCommandReset(void);
void BattleMenuWidgetInit(void);
void BattleMenuWidgetNoop1(void);
void BattleMenuWidgetNoop2(void);
void BattleMenuWidgetSub2Reset(void);
void BattleMenuWidgetSub4Reset(void);
void BattleMenuWidgetSubReset(void);
void BattleSetupScreenNoop1(void);
void BattleSetupScreenNoop10(void);
void BattleSetupScreenNoop11(void);
void BattleSetupScreenNoop2(void);
void BattleSetupScreenNoop3(void);
void BattleSetupScreenNoop4(void);
void BattleSetupScreenNoop5(void);
void BattleSetupScreenNoop6(void);
void BattleSetupScreenNoop7(void);
void BattleSetupScreenNoop8(void);
void BattleSetupScreenNoop9(void);
void func_800DE3CC(void);
void func_800DE618(void);
void func_800DE94C(void);
void func_800DEC10(void);
void func_800DF2CC(void);
void func_800DF5C8(void);
void func_800DF7CC(void);
void func_800DFC40(void);
void func_800DFE34(void);
void func_800E05E4(void);
void (*D_800F2F8C[32])(void) = {
    BattleSetupScreenNoop8,
    BattleMenuWidgetCommandReset,
    BattleMenuNoop1,
    BattleMenuNoop3,
    func_800DFC40,
    BattleMenuWidgetInit,
    BattleMenuWidgetSubReset,
    BattleMenuWidgetSub2Reset,
    BattleSetupScreenNoop2,
    BattleMenuFlagTableReset,
    BattleSetupScreenNoop2,
    BattleClampBattleTimer,
    BattleSetupScreenNoop5,
    BattleSetupScreenNoop2,
    BattleSetupScreenNoop2,
    BattleMenuWidgetSub4Reset,
    BattleSetupScreenNoop2,
    BattleSetupScreenNoop2,
    BattleSetupScreenNoop2,
    func_800DE3CC,
    BattleClampBattleTimer,
    BattleSetupScreenNoop5,
    BattleSetupScreenNoop2,
    BattleSetupScreenNoop2,
    BattleMenuWidgetSub4Reset,
    BattleSetupScreenNoop2,
    BattleMenuEnterStateB,
    BattleMenuEnterStateA,
    BattleMenuInitCommandCursor,
    BattleSetupScreenNoop2,
    BattleSetupScreenNoop2,
    BattleSetupScreenNoop2,
}; // battle_private.h
void (*D_800F300C[64])() = {
    func_800DE618,           func_800DEC10,           func_800DF7CC,          BattleMenuInputState3,
    func_800DFE34,           func_800DF2CC,           func_800DF5C8,          BattleMenuInputState7,
    BattleSetupScreenNoop4,  BattleMenuInputState9,   BattleSetupScreenNoop4, func_800DE94C,
    BattleSetupScreenNoop6,  BattleSetupScreenNoop4,  BattleSetupScreenNoop4, BattleMenuInputState18,
    BattleSetupScreenNoop4,  BattleSetupScreenNoop4,  BattleSetupScreenNoop4, BattleMenuInputState13,
    func_800DE94C,           BattleSetupScreenNoop6,  BattleSetupScreenNoop4, BattleSetupScreenNoop4,
    BattleMenuInputState18,  BattleSetupScreenNoop4,  BattleMenuInputState1A, BattleMenuInputState1B,
    func_800E05E4,           BattleSetupScreenNoop4,  BattleSetupScreenNoop4, BattleSetupScreenNoop4,
    BattleSetupScreenNoop9,  BattleSetupScreenNoop11, BattleMenuNoop2,        BattleMenuNoop4,
    BattleMenuNoop6,         BattleMenuWidgetNoop1,   BattleMenuWidgetNoop2,  BattleMenuNoop5,
    BattleSetupScreenNoop3,  BattleSetupScreenNoop3,  BattleSetupScreenNoop3, BattleSetupScreenNoop10,
    BattleSetupScreenNoop7,  BattleSetupScreenNoop3,  BattleSetupScreenNoop3, BattleMenuNoop7,
    BattleSetupScreenNoop3,  BattleSetupScreenNoop3,  BattleSetupScreenNoop3, BattleSetupScreenNoop1,
    BattleSetupScreenNoop10, BattleSetupScreenNoop7,  BattleSetupScreenNoop3, BattleSetupScreenNoop3,
    BattleMenuNoop7,         BattleSetupScreenNoop3,  BattleMenuNoop9,        BattleMenuNoop8,
    BattleMenuNoop10,        BattleSetupScreenNoop3,  BattleSetupScreenNoop3, BattleSetupScreenNoop3,
}; // battle_private.h
AT_PS1(s16 D_800F310E, D_800F310E, 0x800F310E);                                            // battle_private.h
AT_PS1(s16 D_800F3110, D_800F3110, 0x800F3110);                                            // battle_private.h
AT_PS1(s32 D_800F311C, D_800F311C, 0x800F311C);                                            // battle_private.h
AT_PS1(s16 D_800F3120, D_800F3120, 0x800F3120);                                            // battle_private.h
AT_PS1(s16 D_800F3122, D_800F3122, 0x800F3122);                                            // battle_private.h
AT_PS1(u16 D_800F3124[5], D_800F3124, 0x800F3124);                                         // battle_private.h
AT_PS1(s32 D_800F3138, D_800F3138, 0x800F3138);                                            // battle_private.h
AT_PS1(s32 D_800F313C, D_800F313C, 0x800F313C);                                            // battle_private.h
AT_PS1(s32 D_800F3140, D_800F3140, 0x800F3140);                                            // battle_private.h
AT_PS1(char D_800F3144[4], D_800F3144, 0x800F3144);                                        // battle3.c
AT_PS1(u8 D_800F3148[PS1_COUNT(u8, 0x100)], D_800F3148, 0x800F3148);                       // battle3.c
AT_PS1(u16 D_800F314E, D_800F314E, 0x800F314E);                                            // battle_private.h
AT_PS1(u8 D_800F3150, D_800F3150, 0x800F3150);                                             // battle_private.h
AT_PS1(u8 D_800F3163[PS1_COUNT(u8, 0x100)], D_800F3163, 0x800F3163);                       // battle_private.h
AT_PS1(u8 D_800F3168[PS1_COUNT(u8, 0x100)], D_800F3168, 0x800F3168);                       // battle3.c
AT_PS1(s32 D_800F316C[PS1_COUNT(s32, 0x100)], D_800F316C, 0x800F316C);                     // battle3.c
AT_PS1(u8 D_800F3184[PS1_COUNT(u8, 0x140)], D_800F3184, 0x800F3184);                       // battle_private.h
AT_PS1(u8 D_800F32CC[8][3], D_800F32CC, 0x800F32CC);                                       // battle3.c
AT_PS1(s32 D_800F32E4[3], D_800F32E4, 0x800F32E4);                                         // battle3.c
AT_PS1(u8 D_800F32EF[4], D_800F32EF, 0x800F32EF);                                          // battle3.c
AT_PS1(u8 D_800F32F3[5], D_800F32F3, 0x800F32F3);                                          // battle3.c
AT_PS1(u8 D_800F32F8[PS1_COUNT(u8, 0x100)], D_800F32F8, 0x800F32F8);                       // battle3.c
AT_PS1(u8 D_800F3314[PS1_COUNT(u8, 0x100)], D_800F3314, 0x800F3314);                       // battle3.c
AT_PS1(u8 D_800F3318[PS1_COUNT(u8, 0x100)], D_800F3318, 0x800F3318);                       // battle3.c
AT_PS1(u8 D_800F3320[PS1_COUNT(u8, 0x100)], D_800F3320, 0x800F3320);                       // battle3.c
AT_PS1(u8 D_800F332C[3][0x10], D_800F332C, 0x800F332C);                                    // battle_private.h
AT_PS1(u8 D_800F335C[3][8][2], D_800F335C, 0x800F335C);                                    // battle4.c
AT_PS1(s16 D_800F338C[PS1_COUNT(s16, 0x100)], D_800F338C, 0x800F338C);                     // battle_private.h
AT_PS1(u8 D_800F33A0[7], D_800F33A0, 0x800F33A0);                                          // battle_private.h
AT_PS1(u8 D_800F33AA, D_800F33AA, 0x800F33AA);                                             // battle_private.h
AT_PS1(u8 D_800F33AC[4], D_800F33AC, 0x800F33AC);                                          // battle4.c
AT_PS1(u8 D_800F33B0[PS1_COUNT(u8[0x10], 0x100)][0x10], D_800F33B0, 0x800F33B0);           // battle_private.h
AT_PS1(u8 D_800F3450[0x18], D_800F3450, 0x800F3450);                                       // battle4.c
AT_PS1(s8 D_800F3468, D_800F3468, 0x800F3468);                                             // battle_private.h
AT_PS1(u8 D_800F346C[0xC], D_800F346C, 0x800F346C);                                        // battle4.c
AT_PS1(u8 D_800F3478[0x18], D_800F3478, 0x800F3478);                                       // battle4.c
AT_PS1(u8 D_800F3490[0x16], D_800F3490, 0x800F3490);                                       // battle4.c
AT_PS1(u8 D_800F34A6[0x16], D_800F34A6, 0x800F34A6);                                       // battle4.c
AT_PS1(u8 D_800F34BC[0x2C], D_800F34BC, 0x800F34BC);                                       // battle4.c
AT_PS1(u8 D_800F34E8[25][0x20], D_800F34E8, 0x800F34E8);                                   // battle4.c
AT_PS1(s16 D_800F3808[10], D_800F3808, 0x800F3808);                                        // battle4.c
AT_PS1(u8 D_800F381C[PS1_COUNT(u8, 0x100)], D_800F381C, 0x800F381C);                       // battle_private.h
AT_PS1(u8 D_800F3828[PS1_COUNT(u8, 0x100)], D_800F3828, 0x800F3828);                       // battle_private.h
AT_PS1(unsigned char D_800F384A[PS1_COUNT(unsigned char, 0x100)], D_800F384A, 0x800F384A); // battle_private.h
AT_PS1(u16 D_800F3894, D_800F3894, 0x800F3894);                                            // battle_private.h
AT_PS1(s16 D_800F3896, D_800F3896, 0x800F3896);                                            // battle_private.h
AT_PS1(s16 D_800F3898[2], D_800F3898, 0x800F3898);                                         // battle3.c
AT_PS1(u8 D_800F389C, D_800F389C, 0x800F389C);                                             // battle_private.h
AT_PS1(u8 D_800F389D, D_800F389D, 0x800F389D);                                             // battle_private.h
AT_PS1(s16 D_800F389E, D_800F389E, 0x800F389E);                                            // battle_private.h
AT_PS1(u8 D_800F38A0, D_800F38A0, 0x800F38A0);                                             // battle_private.h
AT_PS1(u8 D_800F38A1, D_800F38A1, 0x800F38A1);                                             // battle_private.h
AT_PS1(s16 D_800F38A2, D_800F38A2, 0x800F38A2);                                            // battle_private.h
AT_PS1(u8 D_800F38A4, D_800F38A4, 0x800F38A4);                                             // battle_private.h
AT_PS1(u8 D_800F38A5, D_800F38A5, 0x800F38A5);                                             // battle_private.h
AT_PS1(u8 D_800F38A6, D_800F38A6, 0x800F38A6);                                             // battle_private.h
AT_PS1(u8 D_800F38A7, D_800F38A7, 0x800F38A7);                                             // battle_private.h
AT_PS1(u8 D_800F38A8, D_800F38A8, 0x800F38A8);                                             // battle3.c
AT_PS1(u8 D_800F38A9, D_800F38A9, 0x800F38A9);                                             // battle_private.h
AT_PS1(s32 D_800F394C, D_800F394C, 0x800F394C);                                            // battle_private.h
AT_PS1(s32 D_800F3950, D_800F3950, 0x800F3950);                                            // battle_private.h
AT_PS1(s32 D_800F3954, D_800F3954, 0x800F3954);                                            // battle_private.h
AT_PS1(QueuedAction D_800F3958[16], D_800F3958, 0x800F3958);                               // battle_private.h
AT_PS1(s32 D_800F39D8, D_800F39D8, 0x800F39D8);                                            // battle_private.h
AT_PS1(s32 D_800F39DC, D_800F39DC, 0x800F39DC);                                            // battle_private.h
AT_PS1(s32 D_800F39E0, D_800F39E0, 0x800F39E0);                                            // battle_private.h
AT_PS1(s32 D_800F39E4, D_800F39E4, 0x800F39E4);                                            // battle_private.h
AT_PS1(s32 D_800F39E8, D_800F39E8, 0x800F39E8);                                            // battle.c
AT_PS1(volatile s32 D_800F39EC, D_800F39EC, 0x800F39EC);                                   // battle_private.h
AT_PS1(ActiveCharCommandMenu D_800F39F0[PS1_COUNT(ActiveCharCommandMenu, 0x100)], D_800F39F0,
       0x800F39F0); // battle_private.h
AT_PS1(ActiveCharCommandMenu D_800F3A04[PS1_COUNT(ActiveCharCommandMenu, 0x100)], D_800F3A04,
       0x800F3A04);                                                                    // battle_private.h
AT_PS1(s32 D_800F3A18, D_800F3A18, 0x800F3A18);                                        // battle.c
AT_PS1(s32 D_800F3A1C, D_800F3A1C, 0x800F3A1C);                                        // battle_private.h
AT_PS1(s16 D_800F3A20[16], D_800F3A20, 0x800F3A20);                                    // battle_private.h
AT_PS1(s16 D_800F3A40[16][2], D_800F3A40, 0x800F3A40);                                 // battle.c, Unk800F3A40[16]
AT_PS1(s8 D_800F3A80[PS1_COUNT(s8, 0x800)], D_800F3A80, 0x800F3A80);                   // battle_private.h
AT_PS1(u16 D_800F4280[PS1_COUNT(u16, 0x100)], D_800F4280, 0x800F4280);                 // battle_private.h
AT_PS1(s32 D_800F4300, D_800F4300, 0x800F4300);                                        // battle_private.h
AT_PS1(s32 D_800F4304, D_800F4304, 0x800F4304);                                        // battle_private.h
AT_PS1(s32 D_800F4920, D_800F4920, 0x800F4920);                                        // battle_private.h
AT_PS1(u16 D_800F4924[10], D_800F4924, 0x800F4924);                                    // battle.c
AT_PS1(u16 D_800F4938[PS1_COUNT(u16, 0x100)], D_800F4938, 0x800F4938);                 // battle_private.h
AT_PS1(s8 D_800F494C[PS1_COUNT(s8, 0x100)], D_800F494C, 0x800F494C);                   // battle_private.h
AT_PS1(u16 D_800F4958, D_800F4958, 0x800F4958);                                        // battle_private.h
AT_PS1(u8* D_800F4AC0, D_800F4AC0, 0x800F4AC0);                                        // battle_private.h
AT_PS1(BattleScriptVm* D_800F4AC4, D_800F4AC4, 0x800F4AC4);                            // battle_private.h
AT_PS1(s32 D_800F4ACC, D_800F4ACC, 0x800F4ACC);                                        // battle_private.h
AT_PS1(s16 D_800F4AD0, D_800F4AD0, 0x800F4AD0);                                        // battle_private.h
AT_PS1(s32 D_800F4AD4, D_800F4AD4, 0x800F4AD4);                                        // battle_private.h
AT_PS1(s32 D_800F4AD8, D_800F4AD8, 0x800F4AD8);                                        // battle_private.h
AT_PS1(DR_MODE* D_800F4AF4, D_800F4AF4, 0x800F4AF4);                                   // battle_private.h
AT_PS1(DR_MODE* D_800F4AF8, D_800F4AF8, 0x800F4AF8);                                   // battle_private.h
AT_PS1(u8 D_800F4B00, D_800F4B00, 0x800F4B00);                                         // battle1.c
AT_PS1(SVECTOR* D_800F4B04, D_800F4B04, 0x800F4B04);                                   // battle1.c
AT_PS1(SVECTOR* D_800F4B08, D_800F4B08, 0x800F4B08);                                   // battle1.c
AT_PS1(s16 D_800F4B0C[4], D_800F4B0C, 0x800F4B0C);                                     // battle1.c
AT_PS1(s16 D_800F4B14[4], D_800F4B14, 0x800F4B14);                                     // battle1.c
AT_PS1(RECT D_800F4B1C, D_800F4B1C, 0x800F4B1C);                                       // battle_private.h
AT_PS1(RECT D_800F4B2C[PS1_COUNT(RECT, 0x100)], D_800F4B2C, 0x800F4B2C);               // battle_private.h
AT_PS1(RECT D_800F4B6C[PS1_COUNT(RECT, 0x100)], D_800F4B6C, 0x800F4B6C);               // battle_private.h
AT_PS1(Unk800F01DC D_800F4BAC[PS1_COUNT(Unk800F01DC, 0x140)], D_800F4BAC, 0x800F4BAC); // battle_private.h
AT_PS1(s32 D_800F4CEC[16], D_800F4CEC, 0x800F4CEC);                                    // battle2.c
AT_PS1(s16 D_800F4D2C[16][10], D_800F4D2C, 0x800F4D2C);                                // battle2.c
OT_TYPE D_800F4E8C[2][0x40];                                                           // battle3.c
OT_TYPE D_800F508C[2][4];                                                              // battle3.c
DR_ENV D_800F50AC;                                                                     // battle3.c
TILE D_800F512C[2];                                                                    // battle3.c
AT_PS1(SVECTOR D_800F4E6C[4], D_800F4E6C, 0x800F4E6C);                                 // battle2.c
AT_PS1(u8 D_800F514C[PS1_COUNT(u8, 0x100)], D_800F514C, 0x800F514C);                   // battle_private.h
AT_PS1(u8 D_800F514D, D_800F514D, 0x800F514D);                                         // battle_private.h
AT_PS1(u8 D_800F515F, D_800F515F, 0x800F515F);                                         // battle_private.h
AT_PS1(u8 D_800F5161, D_800F5161, 0x800F5161);                                         // battle_private.h
AT_PS1(u8 D_800F5166, D_800F5166, 0x800F5166);                                         // battle_private.h
AT_PS1(u8 D_800F5167, D_800F5167, 0x800F5167);                                         // battle_private.h
AT_PS1(u8 D_800F5168, D_800F5168, 0x800F5168);                                         // battle_private.h
SPRT D_800F516C[2];                                                                    // battle3.c
SPRT D_800F5194[2][4];                                                                 // battle3.c
SPRT D_800F5234[2];                                                                    // battle3.c
TILE D_800F525C[2][6];                                                                 // battle3.c
DR_ENV D_800F531C[2];                                                                  // battle3.c
DR_ENV D_800F539C[2];                                                                  // battle3.c
DR_ENV D_800F541C[2];                                                                  // battle3.c
DR_ENV D_800F549C[2];                                                                  // battle3.c
DRAWENV D_800F551C[2];                                                                 // battle3.c
AT_PS1(const char* D_800F55D4, D_800F55D4, 0x800F55D4);                                // battle3.c
AT_PS1(u8 D_800F55D8[PS1_COUNT(u8, 0x100)], D_800F55D8, 0x800F55D8);                   // battle_private.h
AT_PS1(u8 D_800F5628, D_800F5628, 0x800F5628);                                         // battle_private.h
AT_PS1(u16 D_800F562C, D_800F562C, 0x800F562C);                                        // battle_private.h
AT_PS1(u8 D_800F5630, D_800F5630, 0x800F5630);                                         // battle_private.h
AT_PS1(u16 D_800F5634, D_800F5634, 0x800F5634);                                        // battle_private.h
AT_PS1(u8 D_800F5638, D_800F5638, 0x800F5638);                                         // battle_private.h
AT_PS1(u8 D_800F563C, D_800F563C, 0x800F563C);                                         // battle_private.h
TILE D_800F5740[2];                                                                    // battle3.c
AT_PS1(u8 D_800F5760, D_800F5760, 0x800F5760);                                         // battle_private.h
AT_PS1(u8 D_800F5764, D_800F5764, 0x800F5764);                                         // battle_private.h
AT_PS1(u8 D_800F5768, D_800F5768, 0x800F5768);                                         // battle4.c
AT_PS1(u8 D_800F576C[3], D_800F576C, 0x800F576C);                                      // battle4.c
AT_PS1(u8 D_800F5770[2], D_800F5770, 0x800F5770);                                      // battle4.c
AT_PS1(u8 D_800F5774, D_800F5774, 0x800F5774);                                         // battle_private.h
AT_PS1(u32 D_800F5778[PS1_COUNT(u32, 0x100)], D_800F5778, 0x800F5778);                 // battle3.c
AT_PS1(s32 D_800F57CC, D_800F57CC, 0x800F57CC);                                        // battle_private.h
AT_PS1(EffectModel* D_800F57D0, D_800F57D0, 0x800F57D0);                               // battle_private.h
AT_PS1(u8 D_800F57D4, D_800F57D4, 0x800F57D4);                                         // battle_private.h
DRAWENV D_800F57D8;                                                                    // battle3.c
AT_PS1(u8 D_800F5B70, D_800F5B70, 0x800F5B70);                                         // battle1.c
AT_PS1(u8 D_800F5B71, D_800F5B71, 0x800F5B71);                                         // battle1.c
AT_PS1(u8 D_800F5B72, D_800F5B72, 0x800F5B72);                                         // battle1.c
AT_PS1(u8 D_800F5B73, D_800F5B73, 0x800F5B73);                                         // battle1.c
AT_PS1(s16 D_800F5B74, D_800F5B74, 0x800F5B74);                                        // battle.h
AT_PS1(u16 D_800F7DE0[PS1_COUNT(u16, 0x100)], D_800F7DE0, 0x800F7DE0);                 // battle_private.h
AT_PS1(u16 D_800F7DE2[PS1_COUNT(u16, 0x100)], D_800F7DE2, 0x800F7DE2);                 // battle_private.h
AT_PS1(u8 D_800F7DE4, D_800F7DE4, 0x800F7DE4);                                         // battle_private.h
AT_PS1(u16 D_800F7DE8, D_800F7DE8, 0x800F7DE8);                                        // battle.h
AT_PS1(BattleEnemyModelFiles D_800F7DF4, D_800F7DF4, 0x800F7DF4);                      // battle_private.h
AT_PS1(u8 D_800F7ED4, D_800F7ED4, 0x800F7ED4);                                         // battle_private.h
AT_PS1(BattleModelSub D_800F8158[PS1_COUNT(BattleModelSub, 0x208)], D_800F8158, 0x800F8158); // battle_private.h
AT_PS1(s16 D_800F836C, D_800F836C, 0x800F836C);                                              // battle_private.h
AT_PS1(s16 D_800F8370, D_800F8370, 0x800F8370);                                              // battle_private.h
AT_PS1(s8 D_800F8378, D_800F8378, 0x800F8378);                                               // battle1.c
AT_PS1(u8 D_800F837C, D_800F837C, 0x800F837C);                                               // battle_private.h
AT_PS1(u8 D_800F8380, D_800F8380, 0x800F8380);                                               // battle_private.h
AT_PS1(u8* D_800F8384[7], D_800F8384, 0x800F8384);                                           // battle_private.h
AT_PS1(u8 D_800F83A4[PS1_COUNT(u8, 0x100)], D_800F83A4, 0x800F83A4);                         // battle_private.h
AT_PS1(u8 D_800F83A6, D_800F83A6, 0x800F83A6);                                               // battle_private.h
AT_PS1(s8 D_800F83AB[PS1_COUNT(s8, 0x100)], D_800F83AB, 0x800F83AB);                         // battle_private.h
AT_PS1(s32 D_800F87F0[NUM_BATTLE_ACTOR][32], D_800F87F0, 0x800F87F0);                        // battle.h
AT_PS1(s8 D_800F8CF0, D_800F8CF0, 0x800F8CF0);                                               // battle_private.h
AT_PS1(u32 D_800F8CF4[PS1_COUNT(u32[0x18], 0x3C0)][0x18], D_800F8CF4, 0x800F8CF4);           // battle_private.h
AT_PS1(BattleMenuSlot D_800F90B4[PS1_COUNT(BattleMenuSlot, 0x6C0)], D_800F90B4, 0x800F90B4); // battle_private.h
AT_PS1(MenuTable D_800F92E2, D_800F92E2, 0x800F92E2);                        // battle3.c, D_800F90B4[0].table22E
AT_PS1(u8 D_800F9774, D_800F9774, 0x800F9774);                               // battle1.c
AT_PS1(u8 D_800F977C, D_800F977C, 0x800F977C);                               // battle_private.h
AT_PS1(s32 D_800F9780[PS1_COUNT(s32, 0x204)], D_800F9780, 0x800F9780);       // battle_private.h
AT_PS1(u8 D_800F9980, D_800F9980, 0x800F9980);                               // battle1.c
AT_PS1(u32 D_800F9984[PS1_COUNT(u32[8], 0x100)][8], D_800F9984, 0x800F9984); // battle2.c
AT_PS1(s32 D_800F99E4, D_800F99E4, 0x800F99E4);                              // battle_private.h
AT_PS1(u8 D_800F99E8, D_800F99E8, 0x800F99E8);                               // battle_private.h
AT_PS1(s16 D_800F99EC[0x3A8 / 2], D_800F99EC, 0x800F99EC);                   // battle1.c, Unk800F99EC[], 0xC bytes each
AT_PS1(u8 D_800F9D94, D_800F9D94, 0x800F9D94);                               // battle_private.h
AT_PS1(u8 D_800F9D98, D_800F9D98, 0x800F9D98);                               // battle_private.h
AT_PS1(u8 D_800F9D9C, D_800F9D9C, 0x800F9D9C);                               // battle_private.h
AT_PS1(u16 D_800F9DA4, D_800F9DA4, 0x800F9DA4);                              // battle_private.h
AT_PS1(Unk800F9DA8 D_800F9DA8[0x40], D_800F9DA8, 0x800F9DA8);                // battle_private.h
AT_PS1(u32 D_800F9F28[PS1_COUNT(u32, 0x100)], D_800F9F28, 0x800F9F28);       // battle_private.h
AT_PS1(u8 D_800F9F34, D_800F9F34, 0x800F9F34);                               // battle_private.h
AT_PS1(BattleImpactData D_800F9F3C[PS1_COUNT(BattleImpactData, 0x700)], D_800F9F3C, 0x800F9F3C); // battle_private.h
AT_PS1(RECT D_800FA674[3], D_800FA674, 0x800FA674);                                              // battle3.c
AT_PS1(s16 D_800FA69C, D_800FA69C, 0x800FA69C);                                                  // battle_private.h
AT_PS1(u8 D_800FA6A0, D_800FA6A0, 0x800FA6A0);                                                   // battle_private.h
AT_PS1(u16 D_800FA6B8, D_800FA6B8, 0x800FA6B8);                                                  // battle_private.h
AT_PS1(u8 D_800FA6D0, D_800FA6D0, 0x800FA6D0);                                                   // battle_private.h
AT_PS1(u8 D_800FA6D4, D_800FA6D4, 0x800FA6D4);                                                   // battle_private.h
AT_PS1(Unk800FA6D8 D_800FA6D8[PS1_COUNT(Unk800FA6D8, 0x280)], D_800FA6D8, 0x800FA6D8);           // battle_private.h
AT_PS1(MATRIX D_800FA958, D_800FA958, 0x800FA958);                                               // battle_private.h
AT_PS1(s32 D_800FA9B8, D_800FA9B8, 0x800FA9B8);                                                  // battle_private.h
AT_PS1(u8 D_800FA9C0, D_800FA9C0, 0x800FA9C0);                                                   // battle2.c
AT_PS1(BattlePlayerModelFile D_800FA9C4[3], D_800FA9C4, 0x800FA9C4);                             // battle_private.h
AT_PS1(s16 D_800FAFD4, D_800FAFD4, 0x800FAFD4);                                                  // battle_private.h
AT_PS1(u8 D_800FAFD8, D_800FAFD8, 0x800FAFD8);                                                   // battle2.c
AT_PS1(u8 D_800FAFDC, D_800FAFDC, 0x800FAFDC);                                                   // battle_private.h
AT_PS1(u8 D_800FAFE0, D_800FAFE0, 0x800FAFE0);                                                   // battle1.c
AT_PS1(s16 D_800FAFE4, D_800FAFE4, 0x800FAFE4);                                                  // battle3.c
AT_PS1(s32 D_800FAFEC, D_800FAFEC, 0x800FAFEC);                                                  // battle_private.h
AT_PS1(s32 D_800FAFF0, D_800FAFF0, 0x800FAFF0);                                                  // battle_private.h
AT_PS1(u8 D_801031E0, D_801031E0, 0x801031E0);                                                   // battle_private.h
AT_PS1(s32 D_801031E4, D_801031E4, 0x801031E4);                                                  // battle_private.h
AT_PS1(u8 D_801031F0, D_801031F0, 0x801031F0);                                                   // battle_private.h
AT_PS1(u8 D_801031F4[12], D_801031F4, 0x801031F4);                                               // battle_private.h
AT_PS1(u8 D_80103200[PS1_COUNT(u8, 0x2D000)], D_80103200, 0x80103200);                           // battle_private.h
AT_PS1(u8 D_80130200[PS1_COUNT(u8, 0x21000)], D_80130200, 0x80130200);                           // battle_private.h
AT_PS1(Unk80151200 D_80151200[NUM_BATTLE_ACTOR], D_80151200, 0x80151200);                        // battle_private.h
AT_PS1(Unk80151360 D_80151360, D_80151360, 0x80151360);                                          // battle_private.h
AT_PS1(u8 D_80151688[12], D_80151688, 0x80151688);                                               // battle_private.h
AT_PS1(u16 D_80151694, D_80151694, 0x80151694);                                                  // battle_private.h
AT_PS1(u8 D_80151698, D_80151698, 0x80151698);                                                   // battle_private.h
AT_PS1(u16 D_801516A0, D_801516A0, 0x801516A0);                                                  // battle_private.h
AT_PS1(s32 D_801516A4[10], D_801516A4, 0x801516A4);                                              // battle_private.h
AT_PS1(s32 D_801516CC[10], D_801516CC, 0x801516CC);                                              // battle_private.h
AT_PS1(u8 D_801516F4, D_801516F4, 0x801516F4);                                                   // battle_private.h
AT_PS1(u16 D_801516F8, D_801516F8, 0x801516F8);                                                  // battle_private.h
AT_PS1(s32 D_8015174C[10], D_8015174C, 0x8015174C);                                              // battle_private.h
AT_PS1(s32 D_8015178C[10], D_8015178C, 0x8015178C);                                              // battle_private.h
AT_PS1(s16 D_801517B4, D_801517B4, 0x801517B4);                                                  // battle1.c
AT_PS1(s32 D_801517B8, D_801517B8, 0x801517B8);                                                  // battle.c
AT_PS1(u8 D_801517BC, D_801517BC, 0x801517BC);                                                   // battle_private.h
AT_PS1(u8 D_801517C4, D_801517C4, 0x801517C4);                                                   // battle_private.h
AT_PS1(s32 D_801517C8[10], D_801517C8, 0x801517C8);                                              // battle_private.h
AT_PS1(u8 D_801517F0[0x4E], D_801517F0, 0x801517F0);                                             // battle1.c
AT_PS1(u32 D_80151840, D_80151840, 0x80151840);                                                  // battle_private.h
AT_PS1(BattleQueue1CamTrack D_80151844[4], D_80151844, 0x80151844);                              // battle_private.h
AT_PS1(s32 D_8015187C[10], D_8015187C, 0x8015187C);                                              // battle_private.h
AT_PS1(BattleQueue1CamTrack D_801518A4[4], D_801518A4, 0x801518A4);                              // battle_private.h
AT_PS1(u8 D_801518DC, D_801518DC, 0x801518DC);                                                   // battle_private.h
AT_PS1(s16 D_801518E0, D_801518E0, 0x801518E0);                                                  // battle3.c
AT_PS1(s16 D_80153BCE, D_80153BCE, 0x80153BCE);                                                  // battle_private.h
AT_PS1(u8 D_80153BDD, D_80153BDD, 0x80153BDD);                                                   // battle_private.h
AT_PS1(u8 D_80158CFC, D_80158CFC, 0x80158CFC);                                                   // battle3.c
AT_PS1(s32 D_80158D08, D_80158D08, 0x80158D08);                                                  // battle_private.h
AT_PS1(u_long D_80158D0C[PS1_COUNT(u_long, 0x3C0)], D_80158D0C, 0x80158D0C);                     // battle_private.h
AT_PS1(u8 D_801590CC, D_801590CC, 0x801590CC);                                                   // battle_private.h
AT_PS1(u8 D_801590D8, D_801590D8, 0x801590D8);                                                   // battle_private.h
AT_PS1(u8 D_801590DC, D_801590DC, 0x801590DC);                                                   // battle_private.h
AT_PS1(u8 D_801590E0, D_801590E0, 0x801590E0);                                                   // battle_private.h
AT_PS1(u8 D_801590E4[0x8D04] __attribute__((aligned(4))) = {0}, D_801590E4,
       0x801590E4); // battle1.c, the stage file: func_800B383C copies 0x8D04 bytes in
AT_PS1(__asm__(".globl D_801590E8\n.set D_801590E8, D_801590E4 + 4"), D_801590E8,
       0x801590E8); // battle1.c, inside D_801590E4 on the PS1
AT_PS1(__asm__(".globl D_8015E1E8\n.set D_8015E1E8, D_801590E4 + 0x5104"), D_8015E1E8,
       0x8015E1E8);                               // battle1.c, Unk8015E1E8 (0x3A00 bytes), inside D_801590E4 on the PS1
AT_PS1(s16 D_80161DE8, D_80161DE8, 0x80161DE8);   // battle1.c
AT_PS1(u8 D_80161EEC, D_80161EEC, 0x80161EEC);    // battle1.c
AT_PS1(s16 D_80162084, D_80162084, 0x80162084);   // battle_private.h
AT_PS1(s16 D_80162088, D_80162088, 0x80162088);   // battle1.c
AT_PS1(s16 D_8016208C, D_8016208C, 0x8016208C);   // battle3.c
AT_PS1(u8 D_80162090, D_80162090, 0x80162090);    // battle1.c
AT_PS1(s8 D_80162094, D_80162094, 0x80162094);    // battle_private.h
AT_PS1(u8* D_8016209C, D_8016209C, 0x8016209C);   // battle1.c
AT_PS1(u8 D_801620A0, D_801620A0, 0x801620A0);    // battle_private.h
AT_PS1(u8 D_801620A4, D_801620A4, 0x801620A4);    // battle_private.h
AT_PS1(s32 D_801620A8, D_801620A8, 0x801620A8);   // battle.h
AT_PS1(s16 D_80162970, D_80162970, 0x80162970);   // battle3.c
AT_PS1(u8 D_80162974, D_80162974, 0x80162974);    // battle_private.h
AT_PS1(u8 D_801635F8, D_801635F8, 0x801635F8);    // battle_private.h
AT_PS1(u8 D_801635FC, D_801635FC, 0x801635FC);    // battle_private.h
AT_PS1(u8 D_80163600, D_80163600, 0x80163600);    // battle_private.h
AT_PS1(u8 D_80163604, D_80163604, 0x80163604);    // battle_private.h
AT_PS1(s16 D_80163608, D_80163608, 0x80163608);   // battle_private.h
AT_PS1(u8 D_80163784[3], D_80163784, 0x80163784); // battle_private.h
AT_PS1(s8 D_80163787, D_80163787, 0x80163787);    // battle_private.h
AT_PS1(u8 D_80163788[4], D_80163788, 0x80163788); // battle1.c
AT_PS1(u8 D_80163790[PS1_COUNT(u8, 0x100)], D_80163790, 0x80163790);                           // batres.c
AT_PS1(s8 D_80163A98, D_80163A98, 0x80163A98);                                                 // battle_private.h
AT_PS1(BattleModelSub D_80163A9C[3], D_80163A9C, 0x80163A9C);                                  // battle1.c
AT_PS1(u8 D_80163B38, D_80163B38, 0x80163B38);                                                 // battle_private.h
AT_PS1(u8 D_80163B3C, D_80163B3C, 0x80163B3C);                                                 // battle_private.h
AT_PS1(s16 D_80163B44[PS1_COUNT(s16, 0x100)], D_80163B44, 0x80163B44);                         // battle_private.h
AT_PS1(u8 D_80163B70[PS1_COUNT(u8, 0x100)], D_80163B70, 0x80163B70);                           // battle_private.h
AT_PS1(u16 D_80163B80, D_80163B80, 0x80163B80);                                                // battle_private.h
void* D_80163C74;                                                                              // battle_private.h
AT_PS1(u8 D_80163C7C, D_80163C7C, 0x80163C7C);                                                 // battle_private.h
AT_PS1(ShortVectorXYZ D_80163C80[PS1_COUNT(ShortVectorXYZ, 0x100)], D_80163C80, 0x80163C80);   // battle_private.h
AT_PS1(Unk80163CC0 D_80163CC0[PS1_COUNT(Unk80163CC0, 0x270)], D_80163CC0, 0x80163CC0);         // battle_private.h
AT_PS1(u8 D_80163F30, D_80163F30, 0x80163F30);                                                 // battle1.c
AT_PS1(u8 D_80163F34[NUM_PARTY][0x100C], D_80163F34, 0x80163F34);                              // battle_private.h
AT_PS1(s8 D_80166F58, D_80166F58, 0x80166F58);                                                 // battle_private.h
AT_PS1(s8 D_80166F64, D_80166F64, 0x80166F64);                                                 // battle_private.h
AT_PS1(u8 D_80166F68, D_80166F68, 0x80166F68);                                                 // battle_private.h
AT_PS1(u8 D_80166F74, D_80166F74, 0x80166F74);                                                 // battle_private.h
AT_PS1(u8 D_80166F75, D_80166F75, 0x80166F75);                                                 // battle_private.h
AT_PS1(Unk80166F78 D_80166F78[NUM_ENEMY][16], D_80166F78, 0x80166F78);                         // battle.h
AT_PS1(BattleItemEntry D_801671B8[PS1_COUNT(BattleItemEntry, 0x780)], D_801671B8, 0x801671B8); // battle_private.h
AT_PS1(SavePartyMember D_80167938, D_80167938, 0x80167938);                                    // battle.h
AT_PS1(u32 D_801679BC[PS1_COUNT(u32[8], 0x100)][8], D_801679BC, 0x801679BC);                   // battle2.c
AT_PS1(void* D_80167A80, D_80167A80, 0x80167A80);                                              // battle3.c
AT_PS1(u8** D_801A0000, D_801A0000, 0x801A0000);                                               // battle1.c
AT_PS1(u8** D_801A0004, D_801A0004, 0x801A0004);                                               // battle1.c
AT_PS1(u8** D_801A0008, D_801A0008, 0x801A0008);                                               // battle1.c
AT_PS1(u8** D_801A000C, D_801A000C, 0x801A000C);                                               // battle1.c
AT_PS1(s16 g_ActiveCharsHPMPInited, g_ActiveCharsHPMPInited, 0x800F32C8);                      // battle_private.h
AT_PS1(s16 g_AtbBarPulseColor, g_AtbBarPulseColor, 0x800F32C4);                                // battle_private.h
AT_PS1(s16 g_AtbBarPulseValue, g_AtbBarPulseValue, 0x800F32C6);                                // battle_private.h
AT_PS1(BattleActionQueueEntry g_BattleActionQueue[0x40], g_BattleActionQueue, 0x80163798);     // battle_private.h
AT_PS1(s32 g_BattleActionQueueIndex, g_BattleActionQueueIndex, 0x800F3944);                    // battle_private.h
AT_PS1(s32 g_BattleActionQueueTargIndex, g_BattleActionQueueTargIndex, 0x800F3948);            // battle_private.h
AT_PS1(MATRIX g_BattleBillboardMatrix, g_BattleBillboardMatrix, 0x800F0228);                   // battle_private.h
AT_PS1(BattleCallbackEvent g_BattleCallbackEvent[PS1_COUNT(BattleCallbackEvent[128], 0x600)][128],
       g_BattleCallbackEvent, 0x800F4308);                                              // battle_private.h
AT_PS1(void (*g_BattleCameraCallbacks[16])(void), g_BattleCameraCallbacks, 0x800FA978); // battle_private.h
AT_PS1(s16 g_BattleCameraCount, g_BattleCameraCount, 0x800FA9BC);                       // battle_private.h
AT_PS1(s16 g_BattleCameraCursor, g_BattleCameraCursor, 0x800F8360);                     // battle_private.h
AT_PS1(SVECTOR g_BattleCameraPos, g_BattleCameraPos, 0x80158D00);                       // battle_private.h
AT_PS1(Unk800F7ED8 g_BattleCameraSlots[PS1_COUNT(Unk800F7ED8, 0x280)], g_BattleCameraSlots,
       0x800F7ED8);                                                                            // battle_private.h
AT_PS1(SVECTOR g_BattleCameraTarget, g_BattleCameraTarget, 0x801031E8);                        // battle_private.h
AT_PS1(s32 g_BattleCmdOpcodeOffs[PS1_COUNT(s32, 0x100)], g_BattleCmdOpcodeOffs, 0x800F38AC);   // battle_private.h
AT_PS1(s32 g_BattleConstTimerAccum[2][NUM_BATTLE_ACTOR], g_BattleConstTimerAccum, 0x800F49F8); // battle_private.h
AT_PS1(s32 g_BattleConstTimerFrac[NUM_BATTLE_ACTOR], g_BattleConstTimerFrac, 0x800F4A70);      // battle_private.h
AT_PS1(s16 g_BattleCurrentTargetMask, g_BattleCurrentTargetMask, 0x80151774);                  // battle.h
AT_PS1(void (*g_BattleDetachedCallbacks[60])(void), g_BattleDetachedCallbacks, 0x80163B84);    // battle_private.h
AT_PS1(s16 g_BattleDetachedCount, g_BattleDetachedCount, 0x80163C78);                          // battle_private.h
AT_PS1(s16 g_BattleDetachedCursor, g_BattleDetachedCursor, 0x801590D4);                        // battle_private.h
AT_PS1(BattleDetachedSlot g_BattleDetachedSlots[60], g_BattleDetachedSlots, 0x801621F0);       // battle_private.h
// battle_private.h: damage formulas, in the order of the PS1 table at 0x800E7BFC.
void BattleLowerFunc00(void);
void BattleSetTmpDmgAsPhysical(void);
void BattleSetTmpDmgAsMagical(void);
void func_800ADC70(void);
void BattleLowerFunc04(void);
void BattleLowerFunc05(void);
void BattleLowerFunc06(void);
void BattleLowerFunc07(void);
void BattleLowerFunc08(void);
void BattleLowerFunc09(void);
void BattleLowerFunc0a(void);
void func_battle_800ADFC0(void);
void BattleSetTmpDmgAsMaxHpMinusCurrentHp(void);
void func_800AE050(void);
void func_800AE058(void);
void func_800AE060(void);
void func_800AE068(void);
void func_800AE070(void);
void func_800AE078(void);
void BattleLowerFunc18(void);
void BattleSetTmpDmgAsNumOfEscapes(void);
void BattleSetTmpDmgAsTargHpMinusOne(void);
void func_800AE2A0(void);
void BattleApplyKillCountBonus(void);
void BattleCalcMateriaSlotScore(void);
void (*g_BattleDmgFormulaJmpTbl[32])(void) = {
    BattleLowerFunc00,                    // 0x00
    BattleSetTmpDmgAsPhysical,            // 0x01
    BattleSetTmpDmgAsMagical,             // 0x02
    func_800ADC70,                        // 0x03
    BattleLowerFunc04,                    // 0x04
    BattleLowerFunc05,                    // 0x05
    BattleLowerFunc06,                    // 0x06
    BattleLowerFunc07,                    // 0x07
    BattleLowerFunc08,                    // 0x08
    BattleLowerFunc09,                    // 0x09
    BattleLowerFunc0a,                    // 0x0A
    NULL,                                 // 0x0B
    NULL,                                 // 0x0C
    NULL,                                 // 0x0D
    NULL,                                 // 0x0E
    NULL,                                 // 0x0F
    func_battle_800ADFC0,                 // 0x10
    BattleSetTmpDmgAsMaxHpMinusCurrentHp, // 0x11
    func_800AE050,                        // 0x12
    func_800AE058,                        // 0x13
    func_800AE060,                        // 0x14
    func_800AE068,                        // 0x15
    func_800AE070,                        // 0x16
    func_800AE078,                        // 0x17
    BattleLowerFunc18,                    // 0x18
    BattleSetTmpDmgAsNumOfEscapes,        // 0x19
    BattleSetTmpDmgAsTargHpMinusOne,      // 0x1A
    func_800AE2A0,                        // 0x1B
    BattleApplyKillCountBonus,            // 0x1C
    BattleCalcMateriaSlotScore,           // 0x1D
    NULL,                                 // 0x1E
    NULL,                                 // 0x1F
};
AT_PS1(void (*g_BattleEffectCallbacks[100])(void), g_BattleEffectCallbacks, 0x80161EF0);       // battle_private.h
AT_PS1(short g_BattleEffectCount, g_BattleEffectCount, 0x80162080);                            // battle.h
AT_PS1(short g_BattleEffectCursor, g_BattleEffectCursor, 0x8015169C);                          // battle.h
AT_PS1(u8 g_BattleEffectModelNotSummon, g_BattleEffectModelNotSummon, 0x80162098);             // battle_private.h
AT_PS1(ShortVectorXYZ g_BattleEffectModelStartPos, g_BattleEffectModelStartPos, 0x80151778);   // battle_private.h
AT_PS1(s16 g_BattleEffectModelStartRotY, g_BattleEffectModelStartRotY, 0x800FAFE8);            // battle_private.h
AT_PS1(u8 g_BattleEffectModelState, g_BattleEffectModelState, 0x800F8364);                     // battle_private.h
AT_PS1(BattleEffectSlot g_BattleEffectSlots[100], g_BattleEffectSlots, 0x80162978);            // battle_private.h
AT_PS1(s32 g_BattleGlobalTimerAccum[2], g_BattleGlobalTimerAccum, 0x800F49A0);                 // battle_private.h
AT_PS1(s32 g_BattleHitFormulaOffs[PS1_COUNT(s32, 0x100)], g_BattleHitFormulaOffs, 0x800F495C); // battle_private.h
AT_PS1(u8 g_BattleHitFormulaOpcodeStream[PS1_COUNT(u8, 0x100)], g_BattleHitFormulaOpcodeStream,
       0x800E7BCC);                                                                   // battle_private.h
AT_PS1(s32 g_BattleHpChangeFrac[NUM_BATTLE_ACTOR], g_BattleHpChangeFrac, 0x800F4A98); // battle_private.h
AT_PS1(BattleItemReward g_BattleItemsEarned[4], g_BattleItemsEarned, 0x8009D808);     // batres.c, BattleResults.items
AT_PS1(u16 g_BattleMode, g_BattleMode, 0x800707BE);                                   // game.h
AT_PS1(RECT g_BattleModelClutRect, g_BattleModelClutRect, 0x800F4B24);                // battle_private.h
AT_PS1(u8 g_BattleModelFadeFrames, g_BattleModelFadeFrames, 0x800F8374);              // battle_private.h
AT_PS1(BattleModel g_BattleModels[NUM_BATTLE_ACTOR], g_BattleModels, 0x801518E4);     // battle.h
AT_PS1(void (*g_BattleMovementCallbacks[10])(void), g_BattleMovementCallbacks, 0x80163B48);          // battle_private.h
AT_PS1(s16 g_BattleMovementCount, g_BattleMovementCount, 0x80163B7C);                                // battle_private.h
AT_PS1(s16 g_BattleMovementCursor, g_BattleMovementCursor, 0x801590D0);                              // battle_private.h
AT_PS1(Unk801620AC g_BattleMovementSlots[10], g_BattleMovementSlots, 0x801620AC);                    // battle_private.h
AT_PS1(s32 g_BattlePartyEventReadIdx[PS1_COUNT(s32, 0x100)], g_BattlePartyEventReadIdx, 0x800F4908); // battle_private.h
AT_PS1(
    s32 g_BattlePartyEventWriteIdx[PS1_COUNT(s32, 0x100)], g_BattlePartyEventWriteIdx, 0x800F4914); // battle_private.h
AT_PS1(BattleQueueTargetEntry g_BattleQueueTargets[0x80], g_BattleQueueTargets, 0x800FA9D0);        // battle_private.h
AT_PS1(u8 g_BattleSavedSpecialFlags[10], g_BattleSavedSpecialFlags, 0x80151780);                    // battle_private.h
AT_PS1(u16 g_BattleScreenFadeB, g_BattleScreenFadeB, 0x80166F5C);                                   // battle_private.h
AT_PS1(u16 g_BattleScreenFadeG, g_BattleScreenFadeG, 0x80166F60);                                   // battle_private.h
AT_PS1(u16 g_BattleScreenFadeR, g_BattleScreenFadeR, 0x80166F70);                                   // battle_private.h
AT_PS1(s32 g_BattleScriptActionPriority, g_BattleScriptActionPriority, 0x800F4AC8);                 // battle_private.h
AT_PS1(s32 g_BattleShadowModel[PS1_COUNT(s32, 0x1DC)], g_BattleShadowModel, 0x800EA294);            // battle1.c
AT_PS1(u8 g_BattleStartFXFlags, g_BattleStartFXFlags, 0x800F9DA0);                                  // batini.c
AT_PS1(volatile s32 g_BattleTimerBufferIndex, g_BattleTimerBufferIndex, 0x800F499C);                // battle_private.h
AT_PS1(s32 g_BattleVarTimerAccum[2][NUM_BATTLE_ACTOR], g_BattleVarTimerAccum, 0x800F49A8);          // battle_private.h
AT_PS1(s32 g_BattleVarTimerFrac[NUM_BATTLE_ACTOR], g_BattleVarTimerFrac, 0x800F4A48);               // battle_private.h
AT_PS1(BattleWorldView g_BattleWorldView, g_BattleWorldView, 0x800FA63C);                           // battle.h
AT_PS1(CharacterLevelData g_CharacterLevelData[3], g_CharacterLevelData, 0x8009D7E4);               // game.h
AT_PS1(u8 g_EncounterBannerActive, g_EncounterBannerActive, 0x800F1E4F);                            // battle_private.h
AT_PS1(u16 g_EncounterBannerStringId, g_EncounterBannerStringId, 0x800F1E50);                       // battle_private.h
AT_PS1(u8 g_EncounterType, g_EncounterType, 0x800F83A8);                                            // battle.h
AT_PS1(u8 g_KernRndTable[256], g_KernRndTable, 0x80083084);                                         // game.h
AT_PS1(DB* g_cDb, g_cDb, 0x801517C0);                                                               // battle.h
DB g_db[2];                                                                                         // battle_private.h
AT_PS1(volatile s32 g_dbIndex, g_dbIndex, 0x800F8368);                                              // battle.h
AT_PS1(ModelScreenPos g_modelScreenPos[10], g_modelScreenPos, 0x801516FC);                          // battle_private.h

// Functions that are still assembly, and entry points of overlays that load at
// 0x801B0000 (BATINI, BATRES, the magic files).
void BatInitMain(s32 sceneID);
void BattleInitMain(s32 sceneID) { BatInitMain(sceneID); } // the PS1 name of the BATINI entry point
// Calls into the overlay at 0x801B0000 by PS1 address: the native function
// of the loaded MAGIC file (src/pc/magic.c), or a warning and nothing when the
// loaded file is not native.
static void* MagicCallTarget(u32 addr, const char* caller) {
    static const char* lastCaller;
    static const char* lastName;
    void* fn = NativeMagicFind(addr);

    if (!fn) {
        WARNF("%s: no native function at 0x%08X (%s)", caller, addr,
              NativeMagicLoadedName() ? NativeMagicLoadedName() : "the loaded file is not native");
    } else if (caller != lastCaller || NativeMagicLoadedName() != lastName) {
        // once per entry point and file, in the form tools/native/native-effects.sh reads
        lastCaller = caller;
        lastName = NativeMagicLoadedName();
        INFOF("%s[direct]: %s at 0x%08X, native", caller, lastName, addr);
    }
    return fn;
}
#define MAGIC_CALL(addr, ret, params, ...)                                                                             \
    do {                                                                                                               \
        void* fn_ = MagicCallTarget(addr, __func__);                                                                   \
        return fn_ ? ((ret(*) params)fn_)(__VA_ARGS__) : (ret)0;                                                       \
    } while (0)
#define MAGIC_CALL_VOID(addr, params, ...)                                                                             \
    do {                                                                                                               \
        void* fn_ = MagicCallTarget(addr, __func__);                                                                   \
        if (fn_) {                                                                                                     \
            ((void(*) params)fn_)(__VA_ARGS__);                                                                        \
        }                                                                                                              \
    } while (0)
void MAGIC_Barrier(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL_VOID(0x801B0000, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
void MAGIC_Brizad(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL_VOID(0x801B037C, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
void MAGIC_Brizara(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL_VOID(0x801B0714, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* MAGIC_Choco0(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0038, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
void MAGIC_Faira(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL_VOID(0x801B0000, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
void MAGIC_Fire(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL_VOID(0x801B02EC, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
void MAGIC_Lv5Death(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL_VOID(0x801B0054, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
void MAGIC_MBarrier(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL_VOID(0x801B0000, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
void MAGIC_Refrec(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL_VOID(0x801B0000, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
void MAGIC_Thunder(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL_VOID(0x801B0000, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
void MAGIC_Thundera(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL_VOID(0x801B0000, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
void func_801B0000_2(s16 arg0, u8 arg1) { MAGIC_CALL_VOID(0x801B0000, (s16 arg0, u8 arg1), arg0, arg1); }
void func_801B0000_3(s16 arg0, u8 arg1) { MAGIC_CALL_VOID(0x801B0000, (s16 arg0, u8 arg1), arg0, arg1); }
void func_801B000C(s16 arg0, u8 arg1) { MAGIC_CALL_VOID(0x801B000C, (s16 arg0, u8 arg1), arg0, arg1); }
EffectModel* func_801B0038(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0038, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0040(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0040, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0040_10(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0040, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0040_11(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0040, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0040_12(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0040, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0040_13(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0040, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0040_2(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0040, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0040_3(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0040, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0040_4(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0040, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0040_5(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0040, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0040_6(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0040, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0040_7(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0040, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0040_8(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0040, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0040_9(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0040, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
void func_801B0050(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL_VOID(0x801B0050, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0054(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0054, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0054_2(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0054, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0054_3(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0054, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0054_4(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0054, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0054_5(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0054, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0054_6(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0054, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0054_7(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0054, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0054_8(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0054, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0054_9(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0054, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0060(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0060, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0084(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0084, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B0084_2(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0084, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
void func_801B00B0(s16 targetMask, u8 actor) {
    MAGIC_CALL_VOID(0x801B00B0, (s16 targetMask, u8 actor), targetMask, actor);
}
EffectModel* func_801B00B4(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B00B4, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
void func_801B00D0(s16 targetMask, u8 actor) {
    MAGIC_CALL_VOID(0x801B00D0, (s16 targetMask, u8 actor), targetMask, actor);
}
EffectModel* func_801B00E8(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B00E8, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
void func_801B00F0(s16 targetMask, u8 actor) {
    MAGIC_CALL_VOID(0x801B00F0, (s16 targetMask, u8 actor), targetMask, actor);
}
void func_801B0110(s16 targetMask, u8 actor) {
    MAGIC_CALL_VOID(0x801B0110, (s16 targetMask, u8 actor), targetMask, actor);
}
void func_801B0130(s16 targetMask, u8 actor) {
    MAGIC_CALL_VOID(0x801B0130, (s16 targetMask, u8 actor), targetMask, actor);
}
void func_801B0150(s16 targetMask, u8 actor) {
    MAGIC_CALL_VOID(0x801B0150, (s16 targetMask, u8 actor), targetMask, actor);
}
void func_801B0170(s16 targetMask, u8 actor) {
    MAGIC_CALL_VOID(0x801B0170, (s16 targetMask, u8 actor), targetMask, actor);
}
void func_801B037C(s16 arg0, u8 arg1) { MAGIC_CALL_VOID(0x801B037C, (s16 arg0, u8 arg1), arg0, arg1); }
EffectModel* func_801B0498(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B0498, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}
EffectModel* func_801B04C0(s32 targetMask, s32 callbackArg) {
    MAGIC_CALL(0x801B04C0, EffectModel*, (s32 targetMask, s32 callbackArg), targetMask, callbackArg);
}

// battle2.c, EFFECT_ENTRY: the effect tables hold PS1 code addresses. An entry
// in PS1 RAM is code from a MAGIC file (loaded to 0x801B0000), which the native
// build cannot run: log it and return a stand-in that does nothing.
static s32 PsyzSkippedEffect(s32 targetMask, s32 callbackArg) { return 0; }
void* PsyzBattleEffectEntry(void* entry, const char* table, s32 id) {
    void* fn;

    if ((uintptr_t)entry - 0x80000000 < 0x200000) {
        // an address in the MAGIC overlay that BattleLoadOverlaySector
        // loaded: its native function, when the overlay is native
        fn = NativeMagicFind((u32)(uintptr_t)entry);
        if (fn) {
            INFOF("%s[%d]: %s at 0x%08X, native", table, id, NativeMagicLoadedName(), (u32)(uintptr_t)entry);
            return fn;
        }
        WARNF("%s[%d]: PS1 effect code at 0x%08X (%s), skipped", table, id, (u32)(uintptr_t)entry,
              NativeMagicLoadedName() ? NativeMagicLoadedName() : "not native");
        return (void*)PsyzSkippedEffect;
    }
    return entry;
}
