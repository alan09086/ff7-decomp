// Native build only: the data of the statmenu overlay (STATMENU.MNU, loaded at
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

AT_PS1(s32 D_801D1968, D_801D1968, 0x801D1968);
AT_PS1(u8 D_801D196C[0x100][10], D_801D196C, 0x801D196C);
AT_PS1(u8 D_801D19C8[0x100][20], D_801D19C8, 0x801D19C8);
AT_PS1(u8 D_801D1BE4[0x100][15], D_801D1BE4, 0x801D1BE4);
AT_PS1(u8 D_801D1C7A[6][15], D_801D1C7A, 0x801D1C7A);
AT_PS1(u8 D_801D1CD4[7][15], D_801D1CD4, 0x801D1CD4);
AT_PS1(u8 D_801D1D3D[0x100][15], D_801D1D3D, 0x801D1D3D);
AT_PS1(u8 D_801D1D6A[0x100], D_801D1D6A, 0x801D1D6A);
AT_PS1(MenuRect D_801D1D7C[0x100], D_801D1D7C, 0x801D1D7C);
AT_PS1(u8 D_801D1DCC[8][3], D_801D1DCC, 0x801D1DCC);
AT_PS1(MenuTable D_801D1DE4[0x100], D_801D1DE4, 0x801D1DE4);
AT_PS1(s32 D_801D1E1C, D_801D1E1C, 0x801D1E1C);
AT_PS1(u8 D_801D1E20[2][0x2000], D_801D1E20, 0x801D1E20);
