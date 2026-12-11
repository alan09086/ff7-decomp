// Native build only: the data of the chngmenu overlay (CHNGMENU.MNU, loaded at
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

AT_PS1(s32 D_801D01C4, D_801D01C4, 0x801D01C4);
AT_PS1(RECT D_801D01C8[0x100], D_801D01C8, 0x801D01C8);
AT_PS1(u8 D_801D01D8[0x100], D_801D01D8, 0x801D01D8);
AT_PS1(MenuTable D_801D01E0[0x100], D_801D01E0, 0x801D01E0);
