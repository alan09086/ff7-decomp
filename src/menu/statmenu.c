//! PSYQ=3.3 CC1=2.7.2 g=false gcoff=false
#include <game.h>
#include <libgpu.h>
#ifdef PLATFORM_PSYZ
// Names another native menu overlay defines too: the native build links
// every menu overlay into one program, so each copy gets a prefix.
#define func_801D0000 STATMENU_func_801D0000
#endif

extern s32 D_80062F6C;
extern s32 D_801D1968;
extern u8 D_801D1D3D[][15];
// Three records in a row: the window of this menu, the command window widths
// for 1 to 4 columns (s16 each, in place of a second rectangle), and a
// rectangle whose height is the command window height.
extern MenuRect D_801D1D7C[];
extern MenuTable D_801D1DE4[];
extern s32 D_801D1E1C;
extern u8 D_801D1DCC[8][3];
extern u8 D_801D1D6A[];
extern u8 D_801D1C7A[6][15];
extern u8 D_801D1CD4[7][15];

void SysMenuDrawProgressBar(s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);

void SysMenuDrawAvatar(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void SysMenuDrawMenuList(s32);
void SysMenuDrawScrollbarTrack(RECT* rect);
void SysMenuDrawDigitsWithoutLeadingZeroes(s32 x, s32 y, s32 value, s32 digits, s32 color);
void SysMenuLoadMenuFileById(s32 yamaOvlId);
s32 SysMenuDrawSingleLetter(s32 x, s32 y, s32 color, s32 character);
void SysMenuDrawTexturedRect(s16 x, s16 y, u8 u, u8 v, s16 w, s16 h, s16 clutY, s16 semiTrans);
void SysMenuDrawWindow(MenuRect* window);
void SysMenuSetWindowRect(MenuRect* rect, s32 x, s32 y, s32 w, s32 h);
const char* func_80021280(s32 itemId); // main: name of an item, weapon, armor or accessory

void func_801D0000(u16 soundEffectId);
void func_801D0114(void);
void func_801D053C(s32 x, s32 y);
void func_801D0964(s32 x, s32 y, u8* slots, u32* materia);
void func_801D0B74(s32 x, s32 y);
void func_801D0D28(s32 x, s32 y);
void func_801D116C(s32 frame);
void func_801D14E0(s32 x, s32 y);
void SysMenuDrawCharNameLvHpMpByPartyId(s32, s32, s32);

// Plays a menu sound effect.
void func_801D0000(u16 soundEffectId) {
    g_AkaoCmd.opcode = AKAO_PLAY_MENU_SOUND;
    g_AkaoCmd.params[0] = soundEffectId;
    g_AkaoCmd.params[1] = soundEffectId;
    AkaoExec();
}

// Sets up the two cursor tables of this menu (3 rows, then 3 of 9 rows),
// clears the page number and takes the party slot the main menu selected.
void func_801D0040(void) {
    s32 unused[2]; // the frame holds 8 bytes that no code reads

    SysMenuSetCursorMovement(&D_801D1DE4[0], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0);
    SysMenuSetCursorMovement(&D_801D1DE4[1], 0, 0, 1, 3, 0, 0, 1, 9, 0, 0, 0, 0, 0);
    D_801D1968 = 0;
    D_801D1E1C = D_80062F6C;
}

// Draws name, level, HP, MP and avatar of party slot D_801D1E1C.
void func_801D0114(void) {
    RECT rect;

    SysMenuDrawCharNameLvHpMpByPartyId(0x3E, 0xE, D_801D1E1C);
    SysMenuDrawAvatar(0xA, 9, 0x30, 0x30, 0, D_801D1E1C * 0x30 + 0x38, 0x30, 0x30, D_801D1E1C + 0xD, 0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x100;
    rect.h = 0x100;
    SysMenuSetDrawMode(0, 1, 0x7F, &rect);
}

// Draws one row pair of status letters at (x, y + kind * 32): bright for each
// status bit the party member has. kind 0 reads the statuses of the physical
// attack, kind 1 the immunities. The letters come two bytes each from kernel
// string 8/11, after the nine element letters. Status 19 has no letter, so
// the ones after it move one place to the left, and the last one closes the
// second row.
void func_801D01B4(s32 x, s32 y, s32 kind) {
    s32 i;
    s32 set;
    s32 letterX;
    s32 letterY;
    u8* letters;
    s32 unused[4]; // the frame holds 16 bytes that no code reads
    s32 baseX;

    for (i = 0; i < 27; i++) {
        if (i != 19) {
            letters = (u8*)SysKernGetString(8, 0xB, 8);
            switch (kind) {
            case 0:
                set = g_ActiveCharacters[D_801D1E1C].physicalAttackStatuses & (1 << i);
                break;
            case 1:
                set = g_ActiveCharacters[D_801D1E1C].immuneStatuses & (1 << i);
                break;
            }
            if (i != 26) {
                baseX = x + 0x6A;
                letterX = baseX + (i % 13) * 0xE;
                if (i >= 20) {
                    letterX -= 0xE;
                }
                letterY = y + kind * 0x20;
                if (i / 13 != 0) {
                    letterY += 0x10;
                }
                SysMenuDrawSingleLetter(
                    letterX, letterY, set ? 7 : 0, (letters[i * 2 + 0x13] << 8) | letters[i * 2 + 0x12]);
            } else {
                SysMenuDrawSingleLetter(
                    x + 0x112, y + kind * 0x20 + 0x10, set ? 7 : 0, (letters[0x47] << 8) | letters[0x46]);
            }
        }
    }
}

// Draws the nine element letters of row kind at (x, y + kind * 16): bright
// for each element bit the party member has. kind 0 is the element of the
// physical attack, then halved, nullified and absorbed elements.
void func_801D037C(s32 x, s32 y, s32 kind) {
    s32 i;
    s32 set;
    u8* letters;
    s32 unused[4]; // the frame holds 16 bytes that no code reads

    for (i = 0; i < 9; i++) {
        letters = (u8*)SysKernGetString(8, 0xB, 8);
        switch (kind) {
        case 0:
            set = g_ActiveCharacters[D_801D1E1C].physicalAttackElements & (1 << i);
            break;
        case 1:
            set = g_ActiveCharacters[D_801D1E1C].halvedElements & (1 << i);
            break;
        case 2:
            set = g_ActiveCharacters[D_801D1E1C].nullifiedElements & (1 << i);
            break;
        case 3:
            set = g_ActiveCharacters[D_801D1E1C].absorbedElements & (1 << i);
            break;
        }
        SysMenuDrawSingleLetter(
            x + 0x6A + i * 0xE, y + kind * 0x10, set ? 7 : 0, (letters[i * 2 + 1] << 8) | letters[i * 2]);
    }
}

extern u8 D_801D196C[][10]; // element names
extern u8 D_801D19C8[][20]; // status names
extern u8 D_801D1BE4[][15]; // headings of the element and status pages
extern u8 D_801D1E20[2][0x2000];

// Draws the element or status names, highlighting the selected character's bits.
void func_801D053C(s32 x, s32 y) {
    s32 kind;
    u32 bit;
    s32 nameOffset;
    s32 baseY;
    s32 i;
    s32 lineX;
    s32 lineY;
    s32 set;
    u8* name;

    switch (D_801D1968) {
    case 1:
        SysMenuDrawString(x - 0x10, y - 0x10, D_801D1BE4[0], 5);
        SysMenuDrawString(x, y, D_801D1BE4[2], 5);
        SysMenuDrawString(x, y + 0x22, D_801D1BE4[4], 5);
        SysMenuDrawString(x, y + 0x44, D_801D1BE4[5], 5);
        SysMenuDrawString(x, y + 0x66, D_801D1BE4[6], 5);
        for (kind = 0, baseY = y; kind < 4; kind++, baseY += 0x22) {
            lineX = x + 0x2D;
            for (i = 0, nameOffset = 0, lineY = baseY; i < 9; i++, nameOffset += 10) {
                bit = 1U << i;
                switch (kind) {
                case 0:
                    set = g_ActiveCharacters[D_801D1E1C].physicalAttackElements & bit;
                    break;
                case 1:
                    set = g_ActiveCharacters[D_801D1E1C].halvedElements & bit;
                    break;
                case 2:
                    set = g_ActiveCharacters[D_801D1E1C].nullifiedElements & bit;
                    break;
                case 3:
                    set = g_ActiveCharacters[D_801D1E1C].absorbedElements & bit;
                    break;
                }
                name = (u8*)D_801D196C + nameOffset;
                if (SysGetSingleStringWidth(name) + lineX >= 0x15F) {
                    lineY += 0xE;
                    lineX = x + 0x2D;
                }
                SysMenuDrawString(lineX, lineY, name, set ? 7 : 0);
                lineX += SysGetSingleStringWidth(name) + 0xA;
            }
        }
        break;
    case 2:
        x -= 0x10;
        y -= 2;
        SysMenuDrawString(x - 0xE, y - 0xE, D_801D1BE4[1], 5);
        SysMenuDrawString(x - 0xA, y, D_801D1BE4[2], 5);
        SysMenuDrawString(x - 0xA, y + 0x48, D_801D1BE4[3], 5);
        for (kind = 0, baseY = y; kind < 2; kind++, baseY += 0x48) {
            lineX = x + 0x23;
            if (kind == 1) {
                SysMenuSavePoly();
                SysMenuSetPoly(D_801D1E20[g_MenuRenderBufferIndex]);
            }
            for (i = 0, nameOffset = 0, lineY = baseY; i < 27; i++, nameOffset += 20) {
                if (i != 19) {
                    bit = 1U << i;
                    switch (kind) {
                    case 0:
                        set = g_ActiveCharacters[D_801D1E1C].physicalAttackStatuses & bit;
                        break;
                    case 1:
                        set = g_ActiveCharacters[D_801D1E1C].immuneStatuses & bit;
                        break;
                    }
                    name = (u8*)D_801D19C8 + nameOffset;
                    if (SysGetSingleStringWidth(name) + lineX >= 0x15F) {
                        lineY += 0xE;
                        lineX = x + 0x23;
                    }
                    SysMenuDrawString(lineX, lineY, name, set ? 7 : 0);
                    lineX += SysGetSingleStringWidth(name) + 6;
                }
            }
        }
        SysMenuRestorePoly();
        break;
    }
}

// Draws the eight materia slots of a weapon or an armor at (x, y): the link
// between the two slots of a pair, the materia in each slot, the slot itself
// (the plain picture for equipment without materia growth) and a track
// under the row. Same body as func_801D0350 of the formation menu.
void func_801D0964(s32 x, s32 y, u8* slots, u32* materia) {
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

// Draws the equipment of the party member at (x, y): the three labels, the
// weapon, armor and accessory names, and the materia slots of the weapon and
// the armor.
void func_801D0B74(s32 x, s32 y) {
    SavePartyMember* party;
    SavePartyMember* member;

    party = Savemap.party;
    member = &party[g_BattleCharIdToCharId[Savemap.partyID[D_801D1E1C]]];
    SysMenuDrawString(x + 0x38, y, func_80021280(member->weapon + 0x80), 7);
    SysMenuDrawString(x + 0x38, y + 0x20, func_80021280(member->armor | 0x100), 7);
    if (member->accessory != 0xFF) {
        SysMenuDrawString(x + 0x38, y + 0x40, func_80021280(member->accessory + 0x120), 7);
    }
    SysMenuDrawString(x + 0x10, y, D_801D1D3D[0], 5);
    SysMenuDrawString(x + 0x10, y + 0x20, D_801D1D3D[1], 5);
    SysMenuDrawString(x + 0x10, y + 0x40, D_801D1D3D[2], 5);
    func_801D0964(x + 0x30, y + 0x10, g_WeaponTable[member->weapon].materiaSlot, member->materia_weapon);
    func_801D0964(x + 0x30, y + 0x30, g_ArmorTable[member->armor].materiaSlot, member->materia_armor);
}

// Draws the selected character's attributes and combat statistics.
void func_801D0D28(s32 x, s32 y) {
    RECT rect;
    s32 i;
    u8 partyId;
    s32 attack;
    s32 valueX;
    s32 hit;
    s32 defence;
    u32 dexterity;
    s32 dodge;
    s32 magicAttack;
    s32 magicDefence;
    s32 magicDodge;

    partyId = Savemap.partyID[D_801D1E1C];
    for (i = 0; i < 6; i++) {
        SysMenuDrawString(x, y + i * 0xC - 2, D_801D1C7A[i], 5);
    }
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 0x4A, y, g_ActiveCharacters[D_801D1E1C].strength, 5, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 0x4A, y + 0xC, g_ActiveCharacters[D_801D1E1C].dexterity, 5, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 0x4A, y + 0x18, g_ActiveCharacters[D_801D1E1C].vitality, 5, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 0x4A, y + 0x24, g_ActiveCharacters[D_801D1E1C].magic, 5, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 0x4A, y + 0x30, g_ActiveCharacters[D_801D1E1C].spirit, 5, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 0x4A, y + 0x3C, g_ActiveCharacters[D_801D1E1C].luck, 5, 7);
    y += 0x4D;
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, 0x3F, &rect);
    for (i = 0; i < 7; i++) {
        SysMenuDrawString(x, y + i * 0xC - 2, D_801D1CD4[i], 5);
    }
    valueX = x + 0x4A;
    attack = g_ActiveCharacters[D_801D1E1C].physAttack;
    defence = g_ActiveCharacters[D_801D1E1C].physDefence;
    dexterity = g_ActiveCharacters[D_801D1E1C].dexterity;
    magicAttack = g_ActiveCharacters[D_801D1E1C].magAttack;
    magicDefence = g_ActiveCharacters[D_801D1E1C].magDefence;
    hit = g_WeaponTable[Savemap.party[g_BattleCharIdToCharId[partyId]].weapon].attackPercent;
    dodge = (dexterity >> 2) + g_ArmorTable[Savemap.party[g_BattleCharIdToCharId[partyId]].armor].defensePercent;
    magicDodge = g_ArmorTable[Savemap.party[g_BattleCharIdToCharId[partyId]].armor].magicDefensePercent;
    SysMenuDrawDigitsWithoutLeadingZeroes(valueX, y, attack, 5, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(valueX, y + 0xC, hit, 5, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(valueX, y + 0x18, defence, 5, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(valueX, y + 0x24, dodge, 5, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(valueX, y + 0x30, magicAttack, 5, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(valueX, y + 0x3C, magicDefence, 5, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(valueX, y + 0x48, magicDodge, 5, 7);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, 0x3F, &rect);
}

// Draws the limit and experience bars and their labels for the selected character.
void func_801D116C(s32 frame) {
    RECT rect;
    s32 charId;
    u32 limitCharId;
    s32 phase;
    u8 r;
    u8 g;
    u8 b;

    charId = g_BattleCharIdToCharId[Savemap.partyID[D_801D1E1C]];
    limitCharId = charId;
    if (Savemap.party[limitCharId].limit_charge == 0xFF) {
        phase = (frame >> 1) & 7;
        r = D_801D1DCC[phase][0];
        g = D_801D1DCC[phase][1];
        b = D_801D1DCC[phase][2];
    } else if (Savemap.party[limitCharId].status_flags & 0x10) {
        r = D_801D1DCC[0][0];
        g = D_801D1DCC[0][1];
        b = D_801D1DCC[0][2];
    } else if (Savemap.party[limitCharId].status_flags & 0x20) {
        r = D_801D1DCC[2][0];
        g = D_801D1DCC[2][1];
        b = D_801D1DCC[2][2];
    } else {
        r = 0x80;
        g = 0x20;
        b = 0x50;
    }
    SysMenuDrawProgressBar(0xFD, 0x33, Savemap.party[limitCharId].limit_charge * 61 / 256, 6, r, g, b);
    SysMenuDrawString(0x94, 0xB, SysKernGetString(8, 9, 8), 7);
    SysMenuDrawString(0x94, 0x24, SysKernGetString(8, 0x2C, 8), 7);
    SysMenuDrawString(0x94, 0x30, D_801D1D6A, 7);
    SysMenuDrawProgressBar(0xCE, 0x1B, Savemap.party[charId].level_progress_bar, 6, 0x80, 0x20, 0x20);
    SysMenuDrawTexturedRect(0xCD, 0x1A, 0x88, 8, 0x40, 8, 7, 0);
    SysMenuDrawTexturedRect(0x10A, 0xD, 0xF8, 8, 8, 8, 7, 0);
    SysMenuDrawTexturedRect(0x132, 0x26, 0xF8, 8, 8, 8, 7, 0);
    SysMenuDrawDigitsWithoutLeadingZeroes(0xC4, 0xD, Savemap.party[charId].exp, 0xA, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(0xEC, 0x26, Savemap.party[charId].exp_to_next_level, 0xA, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(0xD4, 0x32, Savemap.party[charId].limit_level, 1, 7);
    SysMenuDrawTexturedRect(0xFC, 0x32, 0x88, 8, 0x40, 8, 7, 0);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, 0x3F, &rect);
}

// Draws the battle command window of the party member at (x, y): up to four
// commands per column. With two or more columns, every column after the
// first is moved 8 pixels to the right.
// Draws the battle command names of party slot D_801D1E1C at (x, y), up to
// four rows in each column, and the window around them.
void func_801D14E0(s32 x, s32 y) {
    RECT rect;
    MenuRect window;
    ActiveCharacterData* chr;
    s32 numColumns;
    s32 col;
    s32 row;
    s32 indent;
    s32 commandId;
    s32 colX;
    s32 px;
    s32 single;

    chr = &g_ActiveCharacters[D_801D1E1C];
    numColumns = chr->unk21;
    for (col = 0; col < numColumns; col++) {
        single = numColumns < 2;
        colX = col * 0x2C + 6;
        for (row = 0; row < 4; row++) {
            commandId = chr->commandMenu[row + col * 4].id;
            if (commandId != 0xFF) {
                indent = 0;
                if (!single) {
                    indent = col > 0 ? 8 : 0;
                }
                px = x + colX;
                SysMenuDrawString(px + indent, y + row * 0xC + 5, SysKernGetString(5, commandId, 8), 7);
            }
        }
    }
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, 0x7F, &rect);
    SysMenuSetWindowRect(&window, x, y, ((s16*)&D_801D1D7C[1])[numColumns - 1], D_801D1D7C[2].h);
    SysMenuDrawWindow(&window);
}

// Frame handler of the status menu. Draws the page D_801D1968 (0: stats and
// equipment, 1 and 2: the element and status pages), then reads the pad:
// circle goes to the next page, cross leaves, and L1 and R1 step to the
// previous or next party member that is present.
void func_801D167C(s32 frame) {
    s32 unused[2]; // the frame holds 8 bytes that no code reads
    RECT rect;
    s32 i;

    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, 0x7F, &rect);
    func_801D0114();
    switch (D_801D1968) {
    case 0:
        func_801D14E0(0xB2, 0x45);
        func_801D0B74(0xAA, 0x8D);
        func_801D0D28(0x24, 0x3D);
        func_801D116C(frame);
        break;
    case 1:
    case 2:
        func_801D053C(0x26, 0x4D);
        func_801D116C(frame);
        break;
    }
    for (i = 0; i < 1; i++) {
        SysMenuDrawWindow(&D_801D1D7C[i]);
    }
    if (SysMenuGetMenuListState() != 0) {
        return;
    }
    switch (D_801D1968) {
    case 0:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            func_801D0000(1);
            D_801D1968 = 1;
        } else if (g_Pad0KeysRepeat & PAD_CROSS) {
            func_801D0000(4);
            SysMenuSetMenuListAnimation(5, 0);
            SysMenuLoadMenuFileById(0);
        }
        break;
    case 1:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            func_801D0000(1);
            D_801D1968 = 2;
        } else if (g_Pad0KeysRepeat & PAD_CROSS) {
            func_801D0000(4);
            SysMenuSetMenuListAnimation(5, 0);
            SysMenuLoadMenuFileById(0);
        }
        break;
    case 2:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            func_801D0000(1);
            D_801D1968 = 0;
        } else if (g_Pad0KeysRepeat & PAD_CROSS) {
            func_801D0000(4);
            SysMenuSetMenuListAnimation(5, 0);
            SysMenuLoadMenuFileById(0);
        }
        break;
    }
    if (g_Pad0KeysRepeat & PAD_L1) {
        func_801D0000(1);
        do {
            D_801D1E1C--;
            if (D_801D1E1C < 0) {
                D_801D1E1C = 2;
            }
        } while (Savemap.partyID[D_801D1E1C] == 0xFF);
    } else if (g_Pad0KeysRepeat & PAD_R1) {
        func_801D0000(1);
        do {
            D_801D1E1C++;
            if (D_801D1E1C >= 3) {
                D_801D1E1C = 0;
            }
        } while (Savemap.partyID[D_801D1E1C] == 0xFF);
    }
}

void func_801D1960(void) {}
