//! PSYQ=3.3 CC1=2.7.2
// NAMEMENU.MNU was linked from two objects. This file is the menu. The level-up
// code that it calls when a character joins is namemenu2.c, which was assembled
// under other rules.
#include <game.h>
#include <libetc.h>

extern s32 D_801D1E78;       // fade level, 0..255
extern u_long* D_801D8DE4[]; // one TIM per character
extern u8 D_801D8E0C[][16];  // the debug names, see func_801D07D8
extern u8 D_801D8E6C[][12];  // default name per character
extern u8 D_801D8EFC[][8];   // action labels
extern u8 D_801D8F24[];      // three character grids, 10 columns each
extern u8 D_801D8F80[];
extern u8 D_801D8FDC[];
extern s32 D_801D9024;
extern s32 D_801D9028;
extern s32 D_801D9048; // the character to name
extern SavePartyMember D_801D904C[];
extern s32 D_801D9680[21]; // four materia lists for the debug names
extern s32 D_801D96D4[16];
extern s32 D_801D9714[7];
extern s32 D_801D9730[2];
extern OT_TYPE* D_801D9738;
extern OT_TYPE D_801D973C[2][1];
extern MenuTable D_801D9744[2];
extern u8 D_801D977C[16]; // the name being typed, 0xFF ends it
extern u8 D_801D978C;     // its length
extern DRAWENV D_801D9790[2];
extern DISPENV D_801D9848[2];
extern u_long D_801D9870[0xA00]; // font VRAM backup
extern s32 D_801DC070;           // back buffer index
extern s32 D_801DC074;           // -1 leaves the menu loop

void SysMenuDrawSingleFontLetter(s32 x, s32 y, s32 letter, s32 color);
s32 SysMenuDrawSingleLetter(s32 x, s32 y, s32 color, s32 character);
void SysMenuDrawAvatar2(s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 tw, s32 th, s32 clut, s32 semiTrans);
void func_8001D47C(s32 x0, s32 x1, s32 y, s32 color);
void SysMenuSetWindowRect(MenuRect* rect, s32 x, s32 y, s32 w, s32 h);
void SysMenuDrawWindow(MenuRect* window);

void func_801D0400(void);
void func_801D099C(s32 frame);
void func_801D1254(void);
void func_801D14E8(SavePartyMember* c);

// Plays a menu sound effect.
static void func_801D0014(u16 arg0) {
    g_AkaoCmd.opcode = AKAO_PLAY_MENU_SOUND;
    g_AkaoCmd.params[0] = arg0;
    g_AkaoCmd.params[1] = arg0;
    AkaoExec();
}

// Draws the full-screen fade tile, then steps the fade level and clamps it.
static s32 func_801D0054(s32 fadeDirection) {
    RECT rect;

    setTile(g_PolyPtr.tile);
    SetSemiTrans(g_PolyPtr.tile, 1);
    g_PolyPtr.tile->x0 = 0;
    g_PolyPtr.tile->y0 = 0;
    g_PolyPtr.tile->w = 384;
    g_PolyPtr.tile->h = 232;
    g_PolyPtr.tile->r0 = D_801D1E78;
    g_PolyPtr.tile->g0 = D_801D1E78;
    g_PolyPtr.tile->b0 = D_801D1E78;
    AddPrim(g_CurrentOT, g_PolyPtr.tile++);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, 0x5F, &rect);
    D_801D1E78 += fadeDirection;
    if (D_801D1E78 < 0) {
        D_801D1E78 = 0;
    }
    if (D_801D1E78 >= 0x100) {
        D_801D1E78 = 0xFF;
    }
    return D_801D1E78;
}

// Debug: 99 of every item, a materia in every slot, every character in the PHS.
static void func_801D01CC(void) {
    s32 i;
    s32 id;

    for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
        Savemap.inventory[i] = i | (99 << 9);
    }
    for (i = 0; i < 256; i++) {
        // `id = i % 91;` in one statement swaps two registers of the division.
        id = i;
        id %= 91;
        if (id != 0x2E && id != 0x2F && id != 0x2D && id != 0x26 && id != 0x3F && id != 0x42 && id != 0x43 &&
            id != 0x11) {
            Savemap.materia[i] = id;
        } else {
            Savemap.materia[i] = 0x1D;
        }
    }
    Savemap.materia[0] = 0x35;
    Savemap.phs_visibility_mask = 0xFFFF;
}

// Puts a character's record back to its initial state.
static void func_801D02C8(s32 charId) { Savemap.party[charId] = D_801D904C[charId]; }

// Starts the typed name from the character's default name.
static void func_801D0328(void) {
    s32 i;

    for (i = 0, D_801D978C = 0; i < 15; i++) {
        D_801D977C[i] = D_801D8E6C[D_801D9048][i];
        if (D_801D8E6C[D_801D9048][i] == 0xFF) {
            D_801D977C[i + 1] = 0xFF;
            if (i >= 9) {
                D_801D978C = 8;
            }
            break;
        }
        D_801D978C++;
    }
}

// Sets up the menu: the two cursor tables, the character record, the font
// backup, the character's picture and the default name.
void func_801D0400(void) {
    D_801D9028 = 2;
    D_801D9024 = 0;
    D_801D9744[0].column = 0;
    D_801D9744[0].row = 0;
    D_801D9744[0].numColumns = 10;
    D_801D9744[0].numRowsPerPage = 9;
    D_801D9744[0].colOffset = 0;
    D_801D9744[0].rowOffset = 0;
    D_801D9744[0].numTotalColumns = 10;
    D_801D9744[0].numTotalRows = 9;
    D_801D9744[0].wrapModeX = 0;
    D_801D9744[0].wrapModeY = 0;
    D_801D9744[0].scrollAnimX = 0;
    D_801D9744[0].scrollAnimY = 0;
    D_801D9744[0].scrolling = 0;
    D_801D9744[1].column = 0;
    D_801D9744[1].row = 0;
    D_801D9744[1].numColumns = 1;
    D_801D9744[1].numRowsPerPage = 4;
    D_801D9744[1].colOffset = 0;
    D_801D9744[1].rowOffset = 0;
    D_801D9744[1].numTotalColumns = 1;
    D_801D9744[1].numTotalRows = 4;
    D_801D9744[1].wrapModeX = 0;
    D_801D9744[1].wrapModeY = 1;
    D_801D9744[1].scrollAnimX = 0;
    D_801D9744[1].scrollAnimY = 0;
    D_801D9744[1].scrolling = 0;
    if (D_801D9048 == 6) {
        func_801D02C8(6);
    }
    if (D_801D9048 == 7) {
        func_801D02C8(7);
    }
    if (D_801D9048 >= 100) {
        D_801D9048 = 9;
    }
    SysMenuStoreFontVram(D_801D9870);
    MENU_LoadTim(D_801D8DE4[D_801D9048], 0x340, 0x100, 0x180, 0);
    func_801D0328();
}

// The character at a column and a row of one of the three grids.
static s32 func_801D05BC(s32 grid, s32 column, s32 row) {
    s32 ch;

    switch (grid) {
    case 0:
        ch = D_801D8F24[row * 10 + column];
        break;
    case 1:
        ch = D_801D8F80[row * 10 + column];
        break;
    case 2:
        ch = D_801D8FDC[row * 10 + column];
        break;
    }
    return ch;
}

// Types one character. A full name has its last character replaced: the limit
// is 9 characters, or 6 for character 9.
static void func_801D066C(s32 ch) {
    if (D_801D9048 != 9) {
        if (D_801D978C != 8) {
            D_801D977C[D_801D978C++] = ch;
            D_801D977C[D_801D978C] = 0xFF;
        } else {
            D_801D977C[D_801D978C] = ch;
            D_801D977C[D_801D978C + 1] = 0xFF;
        }
    } else {
        if (D_801D978C != 5) {
            D_801D977C[D_801D978C++] = ch;
            D_801D977C[D_801D978C] = 0xFF;
        } else {
            D_801D977C[D_801D978C] = ch;
            D_801D977C[D_801D978C + 1] = 0xFF;
        }
    }
}

// Deletes the last character of the typed name.
static void func_801D0724(void) {
    if (D_801D978C != 0) {
        if (D_801D9048 != 9) {
            if (D_801D978C != 8 || D_801D977C[D_801D978C] == 0xFF) {
                D_801D978C--;
                D_801D977C[D_801D978C] = 0xFF;
            } else {
                D_801D977C[D_801D978C] = 0xFF;
            }
        } else {
            if (D_801D978C != 5 || D_801D977C[D_801D978C] == 0xFF) {
                D_801D978C--;
                D_801D977C[D_801D978C] = 0xFF;
            } else {
                D_801D977C[D_801D978C] = 0xFF;
            }
        }
    }
}

// Debug: when the character's name is debug name `arg0`, gives its reward:
// name 0 fills the inventory, names 1 to 4 each add a list of materia.
// The original returns `int` and has no return statement. With `void` the
// compiler fills the delay slot of the first exit branch.
static s32 func_801D07D8(s32 arg0) {
    s32 i;
    s32 j;

    for (i = 0; i < 9; i++) {
        if (D_801D8E0C[arg0][i] != Savemap.party[D_801D9048].name[i]) {
            break;
        }
        if (i == 8) {
            switch (arg0) {
            case 0:
                func_801D01CC();
                break;
            case 1:
                for (j = 0; j < 21; j++) {
                    SysMenuAddMateria(D_801D9680[j] - 0x100);
                }
                break;
            case 2:
                for (j = 0; j < 16; j++) {
                    SysMenuAddMateria(D_801D96D4[j] - 0x100);
                }
                break;
            case 3:
                for (j = 0; j < 7; j++) {
                    SysMenuAddMateria(D_801D9714[j] - 0x100);
                }
                break;
            case 4:
                for (j = 0; j < 2; j++) {
                    SysMenuAddMateria(D_801D9730[j] - 0x100);
                }
                break;
            }
        }
    }
}

// Updates the name and draws the character grid, action list and name field.
void func_801D099C(s32 frame) {
    s32 i;
    s32 row;
    s8* gridRow;
    s32 oldColumn;
    s32 x0;
    s32 x1;
    MenuRect window;
    RECT rect;

    if (D_801DC074 == 0) {
        if (func_801D0054(-10) == 0) {
            D_801DC074 = 1;
        }
    } else if (D_801DC074 == 2) {
        if (func_801D0054(10) == 255) {
            D_801DC074 = -1;
        }
    }
    if (D_801DC074 == 1) {
        oldColumn = D_801D9744[D_801D9024].column;
        SysMenuHandleButtons(&D_801D9744[D_801D9024]);
        if (g_Pad0KeysRepeat & 4) {
            func_801D0014(1);
        } else if (g_Pad0KeysRepeat & 8) {
            func_801D0014(1);
        }
        if (D_801D9028 == 2) {
            gridRow = &D_801D9744[0].row;
            if (*gridRow >= 7) {
                *gridRow = 6;
            }
        }
        switch (D_801D9024) {
        case 0:
            SysMenuDrawCursor(D_801D9744[0].column * 20 + 20, D_801D9744[0].row * 16 + 100);
            if ((g_Pad0KeysRepeat & 0x2000) && oldColumn == D_801D9744[D_801D9024].column && !(g_Pad0Keys & 0x5000)) {
                func_801D0014(1);
                D_801D9024 = 1;
            } else if (g_Pad0KeysRepeat & 0x20) {
                func_801D0014(1);
                func_801D066C(func_801D05BC(D_801D9028, D_801D9744[0].column, D_801D9744[0].row));
            } else if (g_Pad0KeysRepeat & 0x40) {
                func_801D0014(4);
                func_801D0724();
            }
            break;
        case 1:
            SysMenuDrawCursor(0x114, D_801D9744[1].row * 16 + 0x9B);
            if ((g_Pad0KeysRepeat & 0x8000) && oldColumn == D_801D9744[D_801D9024].column) {
                func_801D0014(1);
                D_801D9024 = 0;
            }
            if (g_Pad0KeysRepeat & 0x20) {
                func_801D0014(1);
                switch (D_801D9744[D_801D9024].row) {
                case 0:
                    func_801D066C(0);
                    break;
                case 1:
                    func_801D0724();
                    break;
                case 2:
                    if (D_801D978C != 0) {
                        if (D_801D9048 != 9) {
                            for (i = 0; i < 9; i++) {
                                Savemap.party[D_801D9048].name[i] = D_801D977C[i];
                                if (D_801D9048 == 0) {
                                    Savemap.party[6].name[i] = D_801D977C[i];
                                }
                            }
                            Savemap.party[D_801D9048].name[i] = 0xFF;
                        } else {
                            for (i = 0; i < 6; i++) {
                                Savemap.memory_bank_3[i] = D_801D977C[i];
                            }
                            Savemap.memory_bank_3[i] = 0xFF;
                        }
                        D_801DC074 = 2;
                    }
                    break;
                case 3:
                    func_801D0328();
                    break;
                }
            }
            break;
        }
        if (g_Pad0KeysRepeat & 0x800) {
            D_801D9024 = 1;
            D_801D9744[1].row = 2;
            func_801D0014(1);
        }
    }
    for (row = 0; row < 9; row++) {
        for (i = 0; i < 10; i++) {
            switch (D_801D9028) {
            case 0:
                SysMenuDrawSingleFontLetter(i * 20 + 48, row * 14 + 98, D_801D8F24[row * 10 + i], 7);
                break;
            case 1:
                SysMenuDrawSingleFontLetter(i * 20 + 48, row * 14 + 98, D_801D8F80[row * 10 + i], 7);
                break;
            case 2:
                if (row < 7) {
                    SysMenuDrawSingleLetter(i * 20 + 48, row * 16 + 98, 7, D_801D8FDC[row * 10 + i]);
                    setRECT(&rect, 0, 0, 256, 256);
                    SysMenuSetDrawMode(0, 1, 0x7E, &rect);
                }
                break;
            }
        }
    }
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, 0x7F, &rect);
    for (row = 0; row < 4; row++) {
        SysMenuDrawString(0x130, row * 16 + 0x9A, D_801D8EFC[row], 7);
    }
    if (D_801D9048 != 9) {
        for (i = 0; i < 9; i++) {
            x0 = i * 13 + 100;
            x1 = i * 13 + 111;
            if (i == D_801D978C) {
                func_8001D47C(x0, x1, 0x42, (frame & 4) ? 0xFFFF00 : 0x808000);
            } else {
                func_8001D47C(x0, x1, 0x42, 0xFFFFFF);
            }
        }
    } else {
        for (i = 0; i < 6; i++) {
            x0 = i * 13 + 100;
            x1 = i * 13 + 111;
            if (i == D_801D978C) {
                func_8001D47C(x0, x1, 0x42, (frame & 4) ? 0xFFFF00 : 0x808000);
            } else {
                func_8001D47C(x0, x1, 0x42, 0xFFFFFF);
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if (D_801D977C[i] == 0xFF) {
            break;
        }
        SysMenuDrawSingleLetter(i * 13 + 100, 0x34, 7, D_801D977C[i]);
    }
    SysMenuDrawString(0x20, 0xE, SysKernGetString(8, 10, 8), 7);
    SysMenuDrawAvatar2(0x16, 0x24, 0x30, 0x30, 0, 0, 0x30, 0x30, 0, 0);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, 0x7F, &rect);
    SysMenuSetWindowRect(&window, 0, 5, 0x16C, 0x1B);
    SysMenuDrawWindow(&window);
    SysMenuSetWindowRect(&window, 0, 0x20, 0x16C, 0x38);
    SysMenuDrawWindow(&window);
    SysMenuSetWindowRect(&window, 0, 0x58, 0x11C, 0x88);
    SysMenuDrawWindow(&window);
    SysMenuSetWindowRect(&window, 0x118, 0x58, 0x54, 0x88);
    SysMenuDrawWindow(&window);
}

// Leaves the menu: levels the named character to the party, fills its HP and
// MP, and restores the font.
void func_801D1254(void) {
    if (D_801D9048 != 9 && D_801D9048 != 0) {
        func_801D14E8(&Savemap.party[g_BattleCharIdToCharId[D_801D9048]]);
        Savemap.party[D_801D9048].curHP = Savemap.party[D_801D9048].hp_base;
        Savemap.party[D_801D9048].curMP = Savemap.party[D_801D9048].mp_base;
    }
    SysMenuRestoreFontVram(D_801D9870);
}

// The name menu, called by HandleNameMenu in the main executable (the name is
// from its symbol table). Runs until D_801DC074 is -1.
void NAMEMENU_Main(s32 charId) {
    s32 i;

    SysMenuCreateDrawenvDispenv(D_801D9790, D_801D9848);
    D_801D9048 = charId;
    D_801DC074 = 0;
    i = 0;
    func_801D0400();
    D_801DC070 = 0;
    for (;; i++) {
        InputUpdateKeyStates();
        SysMenuSetPoly(D_80077F64[D_801DC070]);
        D_801D9738 = D_801D973C[D_801DC070];
        ClearOTag(D_801D9738, 1);
        SysMenuSetOtag(D_801D9738);
        func_801D099C(i);
        if (D_801DC074 == -1) {
            break;
        }
        DrawSync(0);
        VSync(0);
        PutDispEnv(&D_801D9848[D_801DC070]);
        PutDrawEnv(&D_801D9790[D_801DC070]);
        DrawOTag(D_801D9738);
        D_801DC070 ^= 1;
    }
    VSync(0);
    func_801D1254();
    PutDispEnv(&D_801D9848[0]);
    PutDrawEnv(&D_801D9790[0]);
    VSync(0);
    PutDispEnv(&D_801D9848[1]);
    PutDrawEnv(&D_801D9790[1]);
}
