// Native build only: the data of the itemmenu overlay (ITEMMENU.MNU, loaded at
// 0x801D0000). In the 32-bit build each name is bound to its PS1 address, so
// after the main menu loads the file the C reads the tables from it; a type
// that is larger natively gets a plain object. The 64-bit build is a link
// check only: plain definitions, zero for every value. Written by a
// generator script when the overlay joined the native build.
#include <game.h>

#if __SIZEOF_POINTER__ == 4
#define AT_PS1(decl, name, addr) __asm__(".globl " #name "\n.set " #name ", " #addr)
#else
#define AT_PS1(decl, name, addr) decl
#endif

AT_PS1(s8 g_ArrangeMenuCursorRow[0x100], g_ArrangeMenuCursorRow, 0x801D3E2F);
AT_PS1(u8 g_CoinTextureTim[0x100], g_CoinTextureTim, 0x801D3890);
AT_PS1(s32 g_ItemArrangeLabels, g_ItemArrangeLabels, 0x801D3CF8);
AT_PS1(RECT g_ItemArrangeWindow, g_ItemArrangeWindow, 0x801D3D74);
AT_PS1(s16 g_ItemListOffet, g_ItemListOffet, 0x801D3DF0);
AT_PS1(s16 g_ItemListScrolling, g_ItemListScrolling, 0x801D3DF6);
AT_PS1(s32 g_ItemMenuCurrentScreen, g_ItemMenuCurrentScreen, 0x801D3E48);
AT_PS1(u8 g_ItemMenuNotificationText[0x100], g_ItemMenuNotificationText, 0x801D3E60);
AT_PS1(s16 g_ItemMenuScrollbar[0x100], g_ItemMenuScrollbar, 0x801D3E4C);
AT_PS1(u16 g_ItemMenuScrollbarTopRow, g_ItemMenuScrollbarTopRow, 0x801D3E50);
AT_PS1(s16 g_ItemMenuScrollbarTotalRows, g_ItemMenuScrollbarTotalRows, 0x801D3E4E);
AT_PS1(s16 g_ItemMenuScrollbarTrackH, g_ItemMenuScrollbarTrackH, 0x801D3E58);
AT_PS1(s16 g_ItemMenuScrollbarTrackW, g_ItemMenuScrollbarTrackW, 0x801D3E56);
AT_PS1(s16 g_ItemMenuScrollbarTrackX, g_ItemMenuScrollbarTrackX, 0x801D3E52);
AT_PS1(s16 g_ItemMenuScrollbarTrackY, g_ItemMenuScrollbarTrackY, 0x801D3E54);
AT_PS1(s32 g_ItemMenuTabLabels, g_ItemMenuTabLabels, 0x801D3CD4);
AT_PS1(s32 g_ItemMenuTargetSelectDelay, g_ItemMenuTargetSelectDelay, 0x801D3E5C);
AT_PS1(MenuTable g_ItemMenuWidgets[0x100], g_ItemMenuWidgets, 0x801D3DDC);
AT_PS1(s32 g_ItemMenuWindows, g_ItemMenuWindows, 0x801D3D5C);
AT_PS1(u16 g_ItemNameSortKeys[0x100], g_ItemNameSortKeys, 0x801D35B4);
AT_PS1(s8 g_ItemSwapCursorColumn, g_ItemSwapCursorColumn, 0x801D3E40);
AT_PS1(s8 g_ItemSwapCursorRow[0x100], g_ItemSwapCursorRow, 0x801D3E41);
AT_PS1(s16 g_ItemSwapListOffset, g_ItemSwapListOffset, 0x801D3E38);
AT_PS1(s8 g_ItemSwapScrollAnimY, g_ItemSwapScrollAnimY, 0x801D3E45);
AT_PS1(s32 g_ItemSwapSourceColumn, g_ItemSwapSourceColumn, 0x801D3D88);
AT_PS1(s32 g_ItemSwapSourceSlot, g_ItemSwapSourceSlot, 0x801D3D8C);
AT_PS1(s32 g_ItemSwapState, g_ItemSwapState, 0x801D3D84);
AT_PS1(s8 g_ItemUseListCursorPos[0x100], g_ItemUseListCursorPos, 0x801D3DF9);
AT_PS1(s8 g_KeyItemCursorColumn[0x100], g_KeyItemCursorColumn, 0x801D3E1C);
AT_PS1(s8 g_KeyItemCursorRow, g_KeyItemCursorRow, 0x801D3E1D);
AT_PS1(u8 g_KeyItemList[0x100], g_KeyItemList, 0x801D3D90);
AT_PS1(s16 g_KeyItemListOffset, g_KeyItemListOffset, 0x801D3E14);
AT_PS1(s8 g_KeyItemScrollAnimY, g_KeyItemScrollAnimY, 0x801D3E21);
AT_PS1(s32 g_LimitManualAlreadyLearnedMsg, g_LimitManualAlreadyLearnedMsg, 0x801D3282);
AT_PS1(u8 g_LimitManualCharIds[0x100], g_LimitManualCharIds, 0x801D3D25);
AT_PS1(u8 g_LimitManualMsgs[1], g_LimitManualMsgs, 0x801D3260);
AT_PS1(s32 g_LimitManualNoUserMsg, g_LimitManualNoUserMsg, 0x801D3590);
AT_PS1(u8 g_MateriaPriority[0x100], g_MateriaPriority, 0x801D3834);
AT_PS1(s32 g_MateriaStealLoot[0x100], g_MateriaStealLoot, 0x801D3F60);
AT_PS1(s8 g_PartySlotSelected[0x100], g_PartySlotSelected, 0x801D3E0B);
