// Native build only: the data of the mgicmenu overlay (MGICMENU.MNU, loaded at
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

AT_PS1(s32 D_801D2930, D_801D2930, 0x801D2930);
AT_PS1(char D_801D2934[0x100][20], D_801D2934, 0x801D2934);
AT_PS1(char D_801D2970[10][20], D_801D2970, 0x801D2970);
AT_PS1(u8 D_801D2A38[0x100], D_801D2A38, 0x801D2A38);
AT_PS1(MenuRect D_801D2A4C[6], D_801D2A4C, 0x801D2A4C);
AT_PS1(MenuTable D_801D2A7C[0x100], D_801D2A7C, 0x801D2A7C);
AT_PS1(s32 D_801D2AE8, D_801D2AE8, 0x801D2AE8);
AT_PS1(s32 D_801D2AEC, D_801D2AEC, 0x801D2AEC);
AT_PS1(MenuScrollbar D_801D2AF0, D_801D2AF0, 0x801D2AF0);
