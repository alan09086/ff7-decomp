//! PSYQ=3.3 CC1=2.7.2
#include <game.h>
#ifdef PLATFORM_PSYZ
// Names another native menu overlay defines too: the native build links
// every menu overlay into one program, so each copy gets a prefix.
#define func_801D00C4 CHNGMENU_func_801D00C4
#define func_801D0000 CHNGMENU_func_801D0000
#endif

extern MenuTable D_801D01E0[];
extern s32 D_801D01C4;

void func_801D0000(void) {
    s32 unused[2];

    SysMenuSetCursorMovement(&D_801D01E0[0], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0);
    SysMenuSetCursorMovement(&D_801D01E0[1], 0, 0, 1, 3, 0, 0, 1, 9, 0, 0, 0, 0, 0);
    D_801D01C4 = 0;
}

extern RECT D_801D01C8[];
extern u8 D_801D01D8[];

void func_801D00C4(void) {
    s32 unused[4];
    s32 i;

    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    if (D_801D01C4 == 0) {
        SysMenuDrawCursor(0, D_801D01C8[1].y + (D_801D01E0[0].row << 6) + 0x20);
    }
    SysMenuDrawString(0x10, 0xB, D_801D01D8, 7);
    for (i = 0; i < 2; i++) {
        SysMenuDrawWindow(&D_801D01C8[i]);
    }
    SysMenuHandleButtons(&D_801D01E0[D_801D01C4]);
    if (g_Pad0KeysRepeat & PAD_CROSS) {
        SysMenuSetMenuListAnimation(5, 0);
        SysMenuLoadMenuFileById(0);
    }
}

void func_801D01BC(void) {}
