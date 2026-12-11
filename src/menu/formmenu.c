//! PSYQ=3.3 CC1=2.7.2
#include <game.h>
#include <libgpu.h>
#include <libetc.h>
#ifdef PLATFORM_PSYZ
// Names another native menu overlay defines too: the native build links
// every menu overlay into one program, so each copy gets a prefix.
#define func_801D0198 FORMMENU_func_801D0198
#endif

extern s32 D_80062F90;
extern s32 D_801D1CF8;
extern u8 D_801D1CFC[][38];
extern u8 D_801D1FDA[][22];
extern s32 D_801D2034;
extern s32 D_801D2038;
extern MenuRect D_801D2074;
extern MenuRect D_801D2084[];
extern s32 D_801D20FC;
extern OT_TYPE* D_801D2100;
extern OT_TYPE D_801D2104[];
extern MenuTable D_801D210C[];
extern DRAWENV D_801D2144[];
extern DISPENV D_801D21FC[];
extern u8 D_801D3424[];
extern s32 D_801D3430;
extern s32 D_801D3434;
extern s32 D_801D3438;
extern s32 D_801D343C;
extern u8 D_801D3440;
extern u8* D_801D3444;
extern u_long D_801D3460[];
extern u_long D_801D8460[];
extern u_long D_801DDE60[];
extern u8 D_801D3448;
extern u8* D_801D344C;
extern s32 D_801DEA60;
extern s32 D_801DEA64;
extern s32 D_801DEA68;
extern s32 D_801DEA6C;
extern s32 D_801DEA70;

void SysMenuDrawProgressBar(s16 x, s16 y, s16 w, s16 h, u8 r, u8 g, u8 b);
void SysMenuDrawScrollbarTrack(RECT* rect);
void SysMenuDrawDigitsWithoutLeadingZeroes(s32 x, s32 y, s32 value, s32 digits, s32 color);
void InputUpdateKeyStates(void);
void SysMenuDrawAvatar2(s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 texW, s32 texH, s32 character, s32 texture);
void SysMenuDrawCharNameLvHpMpByPartyId(s32 x, s32 y, s32 partyId);
void SysMenuDrawCharNameLvHpMpBySaveCharId(s32 x, s32 y, s32 character);
void SysMenuDrawWindow(MenuRect* rect);
void SysMenuDrawCursor(s32 x, s32 y);
void SysMenuDrawMenuList(s32 bufferIndex);
void SysMenuLoadMenuFileById(s32 menuId);
void func_800260DC(void);
void SysMenuLoadAvatars(void);
void SysMenuLoadCharacterClutFromRam(u_long* image);
void SysMenuStoreCharacterClutToRam(u_long* image);
void SysMenuDrawTexturedRect(s16 x, s16 y, u8 u, u8 v, s16 w, s16 h, s16 clutY, s16 semiTrans);
const char* func_80021280(s32 itemId); // main: name of an item, weapon, armor or accessory

void func_801D0198(u16 soundEffectId);
void func_801D0350(s32 x, s32 y, u8* slots, u32* materia);
void func_801D08E0(void);
void func_801D0A00(void);
void func_801D0C1C(s32 arg0);
void func_801D0E94(s32 frame);

// File names of the portrait textures: strings that the data table points to.
INCLUDE_RODATA("asm/us/menu/nonmatchings/formmenu", D_801D0000);

// Plays a menu sound effect.
void func_801D0198(u16 soundEffectId) {
    g_AkaoCmd.opcode = AKAO_PLAY_MENU_SOUND;
    g_AkaoCmd.params[0] = soundEffectId;
    g_AkaoCmd.params[1] = soundEffectId;
    AkaoExec();
}

// Draws a full-screen tile of brightness D_801D1CF8, then moves the
// brightness by fadeDirection and clamps it to 0..255. Returns the new value.
s32 func_801D01D8(s32 fadeDirection) {
    RECT rect;

    setTile(g_PolyPtr.tile);
    SetSemiTrans(g_PolyPtr.tile, 1);
    g_PolyPtr.tile->x0 = 0;
    g_PolyPtr.tile->y0 = 0;
    g_PolyPtr.tile->w = 384;
    g_PolyPtr.tile->h = 232;
    g_PolyPtr.tile->r0 = D_801D1CF8;
    g_PolyPtr.tile->g0 = D_801D1CF8;
    g_PolyPtr.tile->b0 = D_801D1CF8;
    AddPrim(g_CurrentOT, g_PolyPtr.tile++);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, 0x5F, &rect);
    D_801D1CF8 += fadeDirection;
    if (D_801D1CF8 < 0) {
        D_801D1CF8 = 0;
    }
    if (D_801D1CF8 >= 0x100) {
        D_801D1CF8 = 0xFF;
    }
    return D_801D1CF8;
}

// Draws the eight materia slots of a weapon or an armor at (x, y): the link
// between the two slots of a pair, the materia in each slot, the slot itself
// (the plain picture for equipment without materia growth) and a track
// under the row.
void func_801D0350(s32 x, s32 y, u8* slots, u32* materia) {
    RECT rect;
    s32 i;
    s32 materiaId;

    for (i = 0; i < 8; i++) {
        if (slots[i] != 0) {
            if (slots[i] == 3 || slots[i] == 7) {
                SysMenuDrawTexturedRect(x + i * 0x10 - 8, y, 0x70, 0x30, 0x10, 0x10, 1, 0);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (slots[i] != 0) {
            materiaId = materia[i] & 0xFF;
            if (materiaId != 0xFF) {
                SysMenuDrawTexturedRect(
                    x + i * 0x10, y, 0x80, 0x20, 0x10, 0x10, SysMenuGetMateriaColorByType(materiaId), 1);
            }
            if (slots[i] >= 5) {
                SysMenuDrawTexturedRect(x + i * 0x10, y, 0x80, 0x30, 0x10, 0x10, 1, 0);
            } else {
                SysMenuDrawTexturedRect(x + i * 0x10, y, 0x70, 0x20, 0x10, 0x10, 1, 0);
            }
        }
    }
    SysMenuSetDrawMode(0, 1, 0x3F, NULL);
    rect.x = x - 2;
    rect.y = y;
    rect.w = 0x80;
    rect.h = 0xB;
    SysMenuDrawScrollbarTrack(&rect);
    SysMenuSetDrawMode(0, 1, 0x1F, NULL);
}

// Draws the equipment of savemap character D_801D3438 at (x, y): the three
// labels, the weapon, armor and accessory names, and the materia slots of
// the weapon and the armor.
void func_801D0560(s32 x, s32 y) {
    SavePartyMember* party;
    SavePartyMember* member;

    party = Savemap.party;
    member = &party[D_801D3438];
    SysMenuDrawString(x + 0x38, y, func_80021280(member->weapon + 0x80), 7);
    SysMenuDrawString(x + 0x38, y + 0x20, func_80021280(member->armor | 0x100), 7);
    if (member->accessory != 0xFF) {
        SysMenuDrawString(x + 0x38, y + 0x40, func_80021280(member->accessory + 0x120), 7);
    }
    SysMenuDrawString(x + 0x10, y, D_801D1FDA[0], 5);
    SysMenuDrawString(x + 0x10, y + 0x20, D_801D1FDA[1], 5);
    SysMenuDrawString(x + 0x10, y + 0x40, D_801D1FDA[2], 5);
    func_801D0350(x + 0x30, y + 0x10, g_WeaponTable[member->weapon].materiaSlot, member->materia_weapon);
    func_801D0350(x + 0x30, y + 0x30, g_ArmorTable[member->armor].materiaSlot, member->materia_armor);
}

// Draws the experience panel of savemap character D_801D3438: the level
// progress bar, the experience and the experience to the next level, each
// with its label right-aligned.
void func_801D06F0(s32 frame) {
    RECT rect;
    s32 charId;
    s32 expOffset;
    s32 expX;
    s32 nextOffset;
    s32 nextX;

    charId = D_801D3438;
    SysMenuDrawProgressBar(0x111, 0x6C, Savemap.party[charId].level_progress_bar, 6, 0x80, 0x20, 0x20);
    SysMenuDrawTexturedRect(0x110, 0x6B, 0x88, 8, 0x40, 8, 7, 0);
    SysMenuDrawTexturedRect(0x15A, 0x5E, 0xF8, 8, 8, 8, 7, 0);
    SysMenuDrawTexturedRect(0x15A, 0x77, 0xF8, 8, 8, 8, 7, 0);
    SysMenuDrawDigitsWithoutLeadingZeroes(0x114, 0x5E, Savemap.party[charId].exp, 0xA, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(0x114, 0x77, Savemap.party[charId].exp_to_next_level, 0xA, 7);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, 0x3F, &rect);
    expOffset = SysGetSingleStringWidth((u8*)SysKernGetString(8, 9, 8)) - 0xD6;
    expX = 0x20 - expOffset;
    SysMenuDrawString(expX, 0x5C, SysKernGetString(8, 9, 8), 7);
    nextOffset = SysGetSingleStringWidth((u8*)SysKernGetString(8, 0x2C, 8)) - 0xD6;
    nextX = 0x20 - nextOffset;
    SysMenuDrawString(nextX, 0x75, SysKernGetString(8, 0x2C, 8), 7);
}

// Circle on the first page. Picks up the character under the cursor: a
// party slot (list 0) or a cell of the 3-column reserve grid (list 1). A
// character with its bit set in phs_locking_mask cannot be moved.
void func_801D08E0(void) {
    D_801DEA60 = D_801D2038;
    switch (D_801D2038) {
    case 0:
        if ((Savemap.phs_locking_mask >> Savemap.partyID[D_801D210C[0].row]) & 1) {
            func_801D0198(3);
            return;
        }
        D_801D3440 = Savemap.partyID[D_801D210C[0].row];
        D_801D3444 = &Savemap.partyID[D_801D210C[0].row];
        D_801DEA70 = D_801D210C[0].row;
        break;
    case 1:
        if ((Savemap.phs_locking_mask >> D_801D3424[D_801D210C[1].row * 3 + D_801D210C[1].column]) & 1) {
            func_801D0198(3);
            return;
        }
        D_801D3440 = D_801D3424[D_801D210C[1].row * 3 + D_801D210C[1].column];
        D_801D3444 = &D_801D3424[D_801D210C[1].row * 3 + D_801D210C[1].column];
        D_801DEA6C = D_801D210C[1].column;
        D_801DEA70 = D_801D210C[1].row;
        break;
    }
    D_801D3430 = 1;
}

// Circle on the second page. Takes the character under the cursor as the
// second one and swaps it with the first. Choosing the same character twice
// opens its equipment view (page 2) instead. Then the stats of the party are
// computed again.
void func_801D0A00(void) {
    s32 i;
    u8 charId;

    switch (D_801D2038) {
    case 0:
        if ((Savemap.phs_locking_mask >> Savemap.partyID[D_801D210C[0].row]) & 1) {
            func_801D0198(3);
            return;
        }
        D_801D3448 = Savemap.partyID[D_801D210C[0].row];
        D_801D344C = &Savemap.partyID[D_801D210C[0].row];
        break;
    case 1:
        if ((Savemap.phs_locking_mask >> D_801D3424[D_801D210C[1].row * 3 + D_801D210C[1].column]) & 1) {
            func_801D0198(3);
            return;
        }
        D_801D3448 = D_801D3424[D_801D210C[1].row * 3 + D_801D210C[1].column];
        D_801D344C = &D_801D3424[D_801D210C[1].row * 3 + D_801D210C[1].column];
        break;
    }
    D_801D3430 = 0;
    if (*D_801D3444 == *D_801D344C && *D_801D3444 != 0xFF) {
        D_801D2034 = D_801D2038;
        D_801D2038 = 2;
        D_801D3438 = *D_801D344C;
    }
    charId = *D_801D3444;
    *D_801D3444 = *D_801D344C;
    *D_801D344C = charId;
    for (i = 0; i < 3; i++) {
        if (Savemap.partyID[i] != 0xFF) {
            SysInitPlayerStatFromEquip(i);
            SysInitPlayerStatFromMateria((u8)i);
        }
    }
}

// Runs the update of the current page (D_801D3430).
void func_801D0BCC(void) {
    switch (D_801D3430) {
    case 0:
        func_801D08E0();
        break;
    case 1:
        func_801D0A00();
        break;
    }
}

// Opens the screen. Computes the stats of all nine characters by putting
// each one in party slot 0 in turn, saves the VRAM areas the screen draws
// over, sets up the party list (3 rows) and the reserve grid (3 by 3), and
// fills the grid with the visible characters that are not in the party.
void func_801D0C1C(s32 arg0) {
    s32 unused[2]; // the frame holds 8 bytes that no code reads
    s32 i;
    s32 count;
    u8 leader;

    leader = Savemap.partyID[0];
    for (i = 0; i < 9; i++) {
        Savemap.partyID[0] = i;
        SysInitPlayerStatFromEquip(0);
        SysInitPlayerStatFromMateria(0);
    }
    Savemap.partyID[0] = leader;
    SysInitPlayerStatFromEquip(0);
    SysInitPlayerStatFromMateria(0);
    D_801D3434 = arg0;
    D_801D3430 = 0;
    if (arg0 != 0) {
        SysMenuStoreCharacterClutToRam(D_801DDE60);
    }
    DrawSync(0);
    SysMenuStoreAvatarVram(D_801D8460);
    DrawSync(0);
    SysMenuStoreFontVram(D_801D3460);
    DrawSync(0);
    SysMenuLoadAvatars();
    SysMenuSetCursorMovement(&D_801D210C[0], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0);
    SysMenuSetCursorMovement(&D_801D210C[1], 0, 0, 3, 3, 0, 0, 3, 3, 0, 0, 0, 0, 0);
    D_801D2038 = 0;
    for (i = 0; i < 9; i++) {
        D_801D3424[i] = 0xFF;
    }
    count = 0;
    for (i = 0; i < 9; i++) {
        if (Savemap.partyID[0] != i && Savemap.partyID[1] != i && Savemap.partyID[2] != i &&
            ((Savemap.phs_visibility_mask >> i) & 1)) {
            D_801D3424[count++] = i;
        }
    }
}

// Returns 1 when the party holds the number of members this screen asks for:
// D_801D20FC when D_801D3434 is set, 3 otherwise.
s32 func_801D0E24(void) {
    s32 i;
    s32 count;

    for (i = 0, count = 0; i < 3; i++) {
        if (Savemap.partyID[i] != 0xFF) {
            count++;
        }
    }
    if (D_801D3434 != 0) {
        if (count == D_801D20FC) {
            return 1;
        }
    } else if (count == 3) {
        return 1;
    }
    return 0;
}

// Updates the PHS input, then draws the party, reserve grid and equipment view.
void func_801D0E94(s32 frame) {
    s32 unused[2];
    RECT rect;
    s32 cancelled;
    s32 previousColumn;
    s32 character;
    s32 row;
    s32 column;
    s32 x;
    s32 y;
    s32 i;
    MenuRect* window;

    cancelled = 0;
    if (D_801D3434 != 0) {
        if (D_801DEA68 == 0) {
            if (func_801D01D8(-15) == 0) {
                D_801DEA68 = 1;
            }
        } else if (D_801DEA68 == 2) {
            if (func_801D01D8(15) == 255) {
                D_801DEA68 = -1;
            }
        }
    }
    if ((D_801D3434 != 0 && D_801DEA68 == 1) || (SysMenuGetMenuListState() == 0 && D_801D3434 == 0)) {
        previousColumn = D_801D210C[D_801D2038].column;
        SysMenuHandleButtons(&D_801D210C[D_801D2038]);
        switch (D_801D2038) {
        case 0:
            if (g_Pad0KeysPressed & 0x20) {
                func_801D0198(1);
                func_801D0BCC();
            } else if (g_Pad0KeysPressed & 0x2000) {
                D_801D2038 = 1;
            } else if ((g_Pad0KeysPressed & 0x40) && D_801D3430 != 0) {
                func_801D0198(4);
                D_801D3430 = 0;
                cancelled = 1;
            }
            break;
        case 1:
            if (g_Pad0KeysPressed & 0x20) {
                func_801D0198(1);
                func_801D0BCC();
            } else if (previousColumn == 0 && (g_Pad0KeysPressed & 0x8000)) {
                D_801D2038 = 0;
            }
            if ((g_Pad0KeysPressed & 0x40) && D_801D3430 != 0) {
                D_801D3430 = 0;
                cancelled = 1;
            }
            break;
        case 2:
            if (g_Pad0KeysPressed & 0x60) {
                func_801D0198(4);
                cancelled = 1;
                D_801D2038 = D_801D2034;
            }
            break;
        }
        if (D_801D3434 != 0) {
            if (((g_Pad0KeysPressed & 0x800) || ((g_Pad0KeysPressed & 0x40) && D_801D3430 == 0)) && cancelled == 0) {
                if (func_801D0E24() != 0) {
                    func_801D0198(1);
                    D_801DEA68 = 2;
                } else {
                    func_801D0198(3);
                }
            }
        } else if ((g_Pad0KeysPressed & 0x40) && D_801D3430 == 0 && cancelled == 0) {
            if (func_801D0E24() == 0) {
                func_801D0198(3);
            } else {
                DrawSync(0);
                func_800260DC();
                D_80062F90 = 1;
                SysMenuSetMenuListAnimation(5, 0);
                SysMenuLoadMenuFileById(0);
                SysMenuRestoreAvatarVram(D_801D8460);
                DrawSync(0);
                SysMenuRestoreFontVram(D_801D3460);
                DrawSync(0);
                SysMenuLoadCharacterClutFromRam((u_long*)g_PartyPortraitClut);
                DrawSync(0);
                func_801D0198(4);
            }
        }
    }
    if (D_801D3434 != 0) {
        SysMenuUnkNoop(0x80);
        SysMenuDrawString(0x126, 0xB, D_801D1CFC[0], 7);
        SysMenuDrawWindow(&D_801D2074);
        if (frame & 0x80) {
            SysMenuDrawString(0x10, 0xB, D_801D1CFC[D_801D20FC + 1], 7);
        } else if (D_801D343C != 0) {
            if (D_801D343C < 6) {
                SysMenuDrawString(0x10, 0xB, D_801D1CFC[1], 7);
            } else {
                SysMenuDrawString(0x10, 0xB, D_801D1CFC[2], 7);
            }
        } else {
            SysMenuDrawString(0x10, 0xB, D_801D1CFC[5], 7);
        }
    } else {
        SysMenuDrawMenuList(g_MenuRenderBufferIndex);
        SysMenuDrawString(0x10, 0xB, D_801D1CFC[4], 7);
    }
    if (D_801D3430 != 0) {
        switch (D_801DEA60) {
        case 0:
            if (frame & 2) {
                SysMenuDrawCursor(-3, D_801D2084[1].y + (D_801DEA70 << 6) + 0x1D);
            }
            break;
        case 1:
            if (frame & 2) {
                SysMenuDrawCursor(D_801DEA6C * 0x30 + D_801D2084[3].x + 9, D_801DEA70 * 0x2E + D_801D2084[3].y + 0x19);
            }
            break;
        }
    }
    switch (D_801D2038) {
    case 0:
        SysMenuDrawCursor(0, D_801D2084[1].y + (D_801D210C[0].row << 6) + 0x20);
        break;
    case 1:
        SysMenuDrawCursor(
            D_801D210C[1].column * 0x30 + D_801D2084[3].x + 0xC, D_801D210C[1].row * 0x2E + D_801D2084[3].y + 0x1C);
        character = D_801D3424[D_801D210C[1].row * 3 + D_801D210C[1].column];
        if (character != 0xFF) {
            SysMenuDrawCharNameLvHpMpBySaveCharId(D_801D2084[2].x + 0x52, D_801D2084[2].y + 8, character);
            if (SysMenuGetMenuListState() != 5) {
                SysMenuDrawAvatar2(D_801D2084[2].x + 0x18, D_801D2084[2].y + 4, 0x30, 0x30, character >= 5 ? 0x30 : 0,
                                   character % 5 * 0x30, 0x30, 0x30, character, 0);
                setRECT(&rect, 0, 0, 255, 255);
                SysMenuSetDrawMode(0, 1, 0x7F, &rect);
            }
        }
        break;
    case 2:
        if (D_801D2034 == 1) {
            character = D_801D3424[D_801D210C[1].row * 3 + D_801D210C[1].column];
            SysMenuDrawCharNameLvHpMpBySaveCharId(D_801D2084[2].x + 0x52, D_801D2084[2].y + 8, character);
            if (SysMenuGetMenuListState() != 5) {
                SysMenuDrawAvatar2(D_801D2084[2].x + 0x18, D_801D2084[2].y + 4, 0x30, 0x30, character >= 5 ? 0x30 : 0,
                                   character % 5 * 0x30, 0x30, 0x30, character, 0);
                setRECT(&rect, 0, 0, 255, 255);
                SysMenuSetDrawMode(0, 1, 0x7F, &rect);
            }
        } else if (frame & 2) {
            SysMenuDrawCursor(0, D_801D2084[1].y + (D_801D210C[0].row << 6) + 0x20);
        }
        func_801D0560(0xB4, 0x8B);
        func_801D06F0(frame);
        break;
    }
    if (D_801D2038 != 2) {
        for (row = 0; row < 3; row++) {
            for (column = 0; column < 3; column++) {
                x = column * 0x30 + 0x1C;
                character = D_801D3424[row * 3 + column];
                if (character != 0xFF && SysMenuGetMenuListState() != 5) {
                    y = row * 0x2E + 6;
                    SysMenuDrawAvatar2(D_801D2084[3].x + x, D_801D2084[3].y + y, 0x28, 0x28, character >= 5 ? 0x30 : 0,
                                       character % 5 * 0x30, 0x30, 0x30, character, 0);
                    setRECT(&rect, 0, 0, 255, 255);
                    SysMenuSetDrawMode(0, 1, 0x7F, &rect);
                }
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (Savemap.partyID[i] != 0xFF) {
            character = g_BattleCharIdToCharId[Savemap.partyID[i]];
            SysMenuDrawCharNameLvHpMpByPartyId(0x54, D_801D2084[1].y + 0xC + (i << 6), i);
            if (SysMenuGetMenuListState() != 5) {
                SysMenuDrawAvatar2(0x14, D_801D2084[1].y + 8 + (i << 6), 0x30, 0x30, character >= 5 ? 0x30 : 0,
                                   character % 5 * 0x30, 0x30, 0x30, character, 0);
                setRECT(&rect, 0, 0, 255, 255);
                SysMenuSetDrawMode(0, 1, 0x7F, &rect);
            }
        }
    }
    for (i = 0, window = D_801D2084; i < 4; i++, window++) {
        SysMenuDrawWindow(window);
    }
}

// Closes the screen: keeps the party portrait palettes and puts back the
// VRAM areas that func_801D0C1C saved.
void func_801D1A14(void) {
    SysMenuStoreCharacterClutToRam((u_long*)g_PartyPortraitClut);
    SysMenuLoadCharacterClutFromRam(D_801DDE60);
    SysMenuRestoreAvatarVram(D_801D8460);
    SysMenuRestoreFontVram(D_801D3460);
}

// The screen as the field script opens it, with its own frame loop. mode 0
// asks for a full party of 3, 1 to 3 for that many members. From 4 up the
// mode is kept in D_801D343C: 4 to 7 ask for 3 members and 8 for 2.
void FORMMENU_Main(s32 mode) {
    u_long clut[0x180];
    s32 frame;
    s32 i;

    D_801D20FC = mode;
    D_801D343C = 0;
    if (mode == 0) {
        D_801D20FC = 3;
    } else if (mode < 4) {
        D_801D20FC = mode;
    } else {
        D_801D343C = mode;
        switch (mode - 4) {
        case 0:
        case 1:
        case 2:
        case 3:
            D_801D20FC = 3;
            break;
        case 4:
            D_801D20FC = 2;
            break;
        }
    }
    SysMenuStoreCharacterClutToRam(clut);
    SysMenuLoadCharacterClutFromRam((u_long*)g_PartyPortraitClut);
    frame = 0;
    SysMenuCreateDrawenvDispenv(D_801D2144, D_801D21FC);
    D_801DEA68 = 0;
    func_801D0C1C(1);
    D_801DEA64 = 0;
    while (1) {
        InputUpdateKeyStates();
        SysMenuSetPoly(D_80077F64[D_801DEA64]);
        D_801D2100 = &D_801D2104[D_801DEA64];
        ClearOTag(D_801D2100, 1);
        SysMenuSetOtag(D_801D2100);
        func_801D0E94(frame);
        if (D_801DEA68 == -1) {
            break;
        }
        DrawSync(0);
        VSync(0);
        PutDispEnv(&D_801D21FC[D_801DEA64]);
        PutDrawEnv(&D_801D2144[D_801DEA64]);
        DrawOTag(D_801D2100);
        frame++;
        D_801DEA64 ^= 1;
    }
    func_801D1A14();
    SysMenuLoadCharacterClutFromRam(clut);
    for (i = 0; i < 3; i++) {
        if (Savemap.partyID[i] != 0xFF) {
            SysInitPlayerStatFromEquip(i);
            SysInitPlayerStatFromMateria((u8)i);
        }
    }
    VSync(0);
    PutDispEnv(&D_801D21FC[0]);
    PutDrawEnv(&D_801D2144[0]);
    VSync(0);
    PutDispEnv(&D_801D21FC[1]);
    PutDrawEnv(&D_801D2144[1]);
}
