//! PSYQ=3.3 CC1=2.7.2
#include <game.h>

// File names of the portrait textures: strings that the data table points to.
INCLUDE_RODATA("asm/us/menu/nonmatchings/patymenu", D_801D0000);

extern u_long D_801D19CC[];
extern u_long D_801D41CC[];
void SysMenuLoadAvatars(void);
extern s32 D_801D0694;
extern s32 D_80062F90;
void SysMenuDrawMenuList(s32 bufferIndex);
void SysMenuDrawCursor(s32 x, s32 y);
void SysMenuDrawDigitsWithoutLeadingZeroes(s32 x, s32 y, s32 value, s32 digits, s32 color);
void SysMenuDrawWindow(MenuRect* window);
void SysMenuSetWindowRect(MenuRect* window, s32 x, s32 y, s32 w, s32 h);
void SysMenuLoadMenuFileById(s32 menuId);
void SysMenuDrawAvatar2(s32 x, s32 y, s32 w, s32 h, s32 tx, s32 ty, s32 tw, s32 th, s32 clut, s32 tex);
void func_800260DC(void);

void func_801D0198(void) {
    RECT r;

    SysMenuStoreAvatarVram(D_801D41CC);
    DrawSync(0);
    SysMenuStoreFontVram(D_801D19CC);
    DrawSync(0);
    SysMenuLoadAvatars();
    DrawSync(0);
}

void func_801D01F0(void) {
    SysMenuLoadCharacterClutFromRam(g_PartyPortraitClut);
    DrawSync(0);
    SysMenuRestoreAvatarVram(D_801D41CC);
    DrawSync(0);
    SysMenuRestoreFontVram(D_801D19CC);
    DrawSync(0);
}

// Draws the party slots and handles character selection and row changes.
void func_801D0250(void) {
    MenuRect window;
    RECT clip;
    s32 unused[1]; // Unused stack space in the original.
    s32 i;
    s32 lastSlot;

    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    SysMenuDrawCursor(0x10, D_801D0694 * 0x38 + 0x34);
    for (i = 0; i < 3; i++) {
        if ((s8)Savemap.partyID[i] != -1 && Savemap.partyID[i] < 9U) {
            SysMenuDrawString(0xA0, i * 0x38 + 0x38, Savemap.party[Savemap.partyID[i]].name, 7);
        } else {
            SysMenuDrawDigitsWithoutLeadingZeroes(0xA0, i * 0x38 + 0x38, Savemap.partyID[i], 5, 7);
        }
        if ((s8)Savemap.partyID[i] != -1 && Savemap.partyID[i] < 9U) {
            SysMenuDrawAvatar2(((Savemap.party[Savemap.partyID[i]].order ^ 1) & 1) * 0x18 + 0x50, i * 0x38 + 0x24, 0x30,
                               0x30, Savemap.partyID[i] >= 5U ? 0x30 : 0, (u8)(Savemap.partyID[i] % 5) * 0x30, 0x30,
                               0x30, Savemap.partyID[i], 0);
        }
        clip.x = 0;
        clip.y = 0;
        clip.w = 0x100;
        clip.h = 0x100;
        SysMenuSetDrawMode(0, 1, 0x7F, &clip);
        SysMenuSetWindowRect(&window, 0, i * 0x38 + 0x20, 0x16C, 0x38);
        SysMenuDrawWindow(&window);
    }
    lastSlot = 2;
    if (g_Pad0KeysRepeat & PAD_DOWN) {
        D_801D0694 = (D_801D0694 + 1) % 3;
    }
    if (g_Pad0KeysRepeat & PAD_UP) {
        D_801D0694--;
        if (D_801D0694 < 0) {
            D_801D0694 = lastSlot;
        }
    }
    if (g_Pad0KeysRepeat & PAD_RIGHT) {
        Savemap.partyID[D_801D0694]++;
        if (Savemap.partyID[D_801D0694] == 0xB) {
            Savemap.partyID[D_801D0694] = 0xFF;
        }
    }
    if (g_Pad0KeysRepeat & PAD_LEFT) {
        Savemap.partyID[D_801D0694]--;
        if ((s8)Savemap.partyID[D_801D0694] == -2) {
            Savemap.partyID[D_801D0694] = 0xA;
        }
    }
    if (g_Pad0KeysRepeat & PAD_CIRCLE) {
        Savemap.party[Savemap.partyID[D_801D0694]].order ^= 1;
    }
    if (g_Pad0KeysRepeat & PAD_CROSS) {
        SysMenuSetMenuListAnimation(5, 0);
        SysMenuLoadMenuFileById(0);
        func_800260DC();
        D_80062F90 = 1;
        func_801D01F0();
    }
}
