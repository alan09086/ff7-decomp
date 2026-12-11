//! PSYQ=3.3 CC1=2.7.2
#include <game.h>

void func_801D002C(u16 soundEffectId) {
    g_AkaoCmd.opcode = AKAO_PLAY_MENU_SOUND;
    g_AkaoCmd.params[0] = soundEffectId;
    g_AkaoCmd.params[1] = soundEffectId;
    AkaoExec();
}

extern s32 D_80062F6C;
extern u8 D_801D21DC[][0x24]; // the two labels under the limit bar
extern s32 D_801D2320;
extern u8 D_801D2344[8][3]; // limit bar colours (r, g, b)
extern MenuTable D_801D235C[];
extern s32 D_801D2410; // party slot shown

void SysMenuDrawAvatar(s32 x, s32 y, s32 w, s32 h, s32 tx, s32 ty, s32 tw, s32 th, s32 clut, s32 tex);
void SysMenuDrawCharNameLvHpMpByPartyId(s32 x, s32 y, s32 partyId);
void SysMenuDrawProgressBar(s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);
void SysMenuDrawDigitsWithoutLeadingZeroes(s32 x, s32 y, s32 value, s32 digits, s32 color);
void SysMenuDrawTexturedRect(s16 x, s16 y, u8 u, u8 v, s16 w, s16 h, s16 clutY, s16 semiTrans);

void func_801D006C(void) {
    SysMenuSetCursorMovement(&D_801D235C[0], 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, 1, 1, 0);
    SysMenuSetCursorMovement(&D_801D235C[1], 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, 1, 0, 0);
    D_801D2320 = 1;
    D_801D2410 = D_80062F6C;
}

// Draws the header of the limit menu for party slot D_801D2410: name, level,
// HP, MP and avatar, the limit bar (it cycles through eight colours when
// full, and takes the Sadness or Fury colour otherwise) and the limit level.
void func_801D013C(s32 frame) {
    RECT rect;
    u8 charId;
    s32 phase;
    s32 r;
    s32 g;
    s32 b;

    SysMenuDrawCharNameLvHpMpByPartyId(0x3E, 0xE, D_801D2410);
    SysMenuDrawAvatar(0xA, 9, 0x30, 0x30, 0, D_801D2410 * 0x30 + 0x38, 0x30, 0x30, D_801D2410 + 0xD, 0);
    SysMenuDrawString(0xBA, 0xE, g_Labels.labels[LABEL_LIMIT_LEVEL], 7);
    charId = g_BattleCharIdToCharId[Savemap.partyID[D_801D2410]];
    if (Savemap.party[charId].limit_charge == 0xFF) {
        phase = (frame >> 1) & 7;
        r = D_801D2344[phase][0];
        g = D_801D2344[phase][1];
        b = D_801D2344[phase][2];
    } else if (Savemap.party[charId].status_flags & 0x10) {
        r = D_801D2344[0][0];
        g = D_801D2344[0][1];
        b = D_801D2344[0][2];
    } else if (Savemap.party[charId].status_flags & 0x20) {
        r = D_801D2344[2][0];
        g = D_801D2344[2][1];
        b = D_801D2344[2][2];
    } else {
        r = 0x80;
        g = 0x20;
        b = 0x50;
    }
    SysMenuDrawProgressBar(0xCB, 0x1A, Savemap.party[charId].limit_charge * 61 / 256, 6, r, g, b);
    SysMenuDrawTexturedRect(0xCA, 0x19, 0x88, 8, 0x40, 8, 7, 0);
    SysMenuDrawDigitsWithoutLeadingZeroes(
        0xFA, 0x10, Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801D2410]]].limit_level, 1, 7);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x100;
    rect.h = 0x100;
    SysMenuSetDrawMode(0, 1, 0x3F, &rect);
    SysMenuDrawString(0xCA, 0x2B, D_801D21DC[0], 7);
    SysMenuDrawString(0xFA, 0x2B, D_801D21DC[1], 7);
}

extern AttackData D_801D1324[]; // the attack record of each limit command
extern u8 D_801D2128[][0x24];
extern u8 D_801D21B8[];
extern u8 D_801D2224[][0x24];
extern u8 D_801D22D8[];
extern u8 D_801D22FC[];
extern MenuRect D_801D2324[];

void SysMenuDrawCursor(s32 x, s32 y);
void SysMenuDrawMenuList(s32 bufferIndex);
void SysMenuDrawWindow(MenuRect* window);
void SysMenuLoadMenuFileById(s32 menuId);
void SysMenuRequestAddWindow(u8* text, s8 palette);

// Draws the limit menu and handles level changes and technique descriptions.
// The attack table is held in a local from the top: with D_801D1324 written in
// the case 4 copy, loop.c keeps the address in the loop (18 more instructions).
s32 func_801D042C(s32 frame) {
    RECT rect;
    u8 learnedLevels[4];
    s32 i;
    s32 j;
    s32 k;
    s32 palette;
    s32 level;
    s32 count;
    s32 charId;
    s32 limitIndex;
    MenuRect* window;
    AttackData* attacks;
    s32 techniqueY;

    attacks = D_801D1324;
    for (j = 0; j < 4; j++) {
        learnedLevels[j] = 0;
        for (i = 0; i < 3; i++) {
            if ((Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801D2410]]].limit_learn >> (j * 3 + i)) & 1) {
                learnedLevels[j] = 1;
            }
        }
    }
    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    if (SysMenuGetMenuListState() == 0) {
        switch (D_801D2320) {
        case 0:
            if (frame & 2) {
                SysMenuDrawCursor(D_801D235C[1].column * 0x30 + 0xB0, 0x2C);
            }
            SysMenuDrawCursor(D_801D235C[0].column * 0xA6, D_801D2324[1].y + 6 + (D_801D235C[0].row << 6) + 0x20);
            SysMenuDrawString(0x18, D_801D2324[1].y + 6, D_801D21B8, 7);
            break;
        case 1:
            SysMenuDrawCursor(D_801D235C[1].column * 0x30 + 0xB0, 0x2C);
            break;
        case 2:
            if (frame & 2) {
                SysMenuDrawCursor(D_801D235C[1].column * 0x30 + 0xB0, 0x2C);
            }
            SysMenuDrawCursor(D_801D235C[2].column * 0xA6, D_801D2324[1].y + 6 + (D_801D235C[2].row << 6) + 0x20);
            SysMenuDrawString(0x18, D_801D2324[1].y + 6, D_801D22FC, 7);
            break;
        case 3:
            if (frame & 2) {
                SysMenuDrawCursor(D_801D235C[1].column * 0x30 + 0xB0, 0x2C);
            }
            SysMenuDrawCursor(D_801D235C[2].column * 0xA6 + 0x10,
                              D_801D2324[1].y + 4 + (D_801D235C[2].row << 6) + 0x2D + D_801D235C[3].row * 0x10);
            SysMenuDrawString(
                0x18, D_801D2324[1].y + 6,
                SysKernGetString(3,
                                 SysGetLimitCmdId(g_BattleCharIdToCharId[Savemap.partyID[D_801D2410]],
                                                  D_801D235C[2].column * 3 + D_801D235C[2].row * 6 + D_801D235C[3].row),
                                 0),
                7);
            break;
        case 4:
            SysMenuDrawCursor(D_801D2324[3].x + 0x32, D_801D235C[4].row * 0xC + D_801D2324[3].y + 0x38);
            SysMenuDrawString(D_801D2324[3].x + 8, D_801D2324[3].y + 6, D_801D2224[0], 7);
            SysMenuDrawString(D_801D2324[3].x + 8, D_801D2324[3].y + 0x16, D_801D2224[1], 7);
            SysMenuDrawString(D_801D2324[3].x + 8, D_801D2324[3].y + 0x26, D_801D2224[2], 7);
            SysMenuDrawString(D_801D2324[3].x + 0x4C, D_801D2324[3].y + 0x36, D_801D2224[3], 7);
            SysMenuDrawString(D_801D2324[3].x + 0x4C, D_801D2324[3].y + 0x42, D_801D2224[4], 7);
            rect.x = 0;
            rect.y = 0;
            rect.w = 0x100;
            rect.h = 0x100;
            SysMenuSetDrawMode(0, 1, 0x3F, &rect);
            SysMenuDrawWindow(&D_801D2324[3]);
            break;
        }
    }
    func_801D013C(frame);
    SysMenuUnkNoop(8);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            palette = learnedLevels[i * 2 + j] ? 7 : 0;
            SysMenuDrawString(j * 0xA6 + 0x20, D_801D2324[2].y + 6 + (i << 6) + 8, D_801D2128[i * 2 + j], palette);
            for (k = 0; k < 3; k++) {
                techniqueY = k * 0x10 + 8;
                charId = g_BattleCharIdToCharId[Savemap.partyID[D_801D2410]];
                limitIndex = i * 6 + j * 3 + k;
                if ((Savemap.party[charId].limit_learn >> limitIndex) & 1) {
                    SysMenuDrawString(j * 0xA6 + 0x2D, D_801D2324[2].y + 6 + (i << 6) + techniqueY + 0xC,
                                      SysKernGetString(3, SysGetLimitCmdId(charId, limitIndex), 8), palette);
                }
            }
        }
    }
    for (k = 0, window = D_801D2324; k < 3; k++, window++) {
        SysMenuDrawWindow(window);
    }
    if (SysMenuGetMenuListState() == 0 && !SysMenuIsWindowActive()) {
        SysMenuHandleButtons(&D_801D235C[D_801D2320]);
        switch (D_801D2320) {
        case 0:
            if (g_Pad0KeysRepeat & 0x40) {
                D_801D2320 = 1;
            } else if (g_Pad0KeysPressed & 0x20) {
                if (learnedLevels[D_801D235C[0].column + D_801D235C[0].row * 2]) {
                    SysMenuSetCursorMovement(&D_801D235C[4], 0, 1, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0);
                    D_801D2320 = 4;
                } else {
                    func_801D002C(3);
                }
            }
            break;
        case 1:
            if (g_Pad0KeysRepeat & 0x40) {
                func_801D002C(4);
                SysMenuSetMenuListAnimation(5, 0);
                SysMenuLoadMenuFileById(0);
            } else if (g_Pad0KeysRepeat & 0x20) {
                if (D_801D235C[1].column == 0) {
                    SysMenuSetCursorMovement(&D_801D235C[0], 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, 1, 1, 0);
                    D_801D2320 = 0;
                } else {
                    SysMenuSetCursorMovement(&D_801D235C[2], 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, 1, 1, 0);
                    D_801D2320 = 2;
                }
            } else if (g_Pad0KeysRepeat & 4) {
                func_801D002C(1);
                do {
                    D_801D2410--;
                    if (D_801D2410 < 0) {
                        D_801D2410 = 2;
                    }
                } while (Savemap.partyID[D_801D2410] == 0xFF);
            } else if (g_Pad0KeysRepeat & 8) {
                func_801D002C(1);
                do {
                    D_801D2410++;
                    if (D_801D2410 >= 3) {
                        D_801D2410 = 0;
                    }
                } while (Savemap.partyID[D_801D2410] == 0xFF);
            }
            break;
        case 2:
            if (g_Pad0KeysRepeat & 0x20) {
                level = D_801D235C[2].row * 2 + D_801D235C[2].column;
                if (learnedLevels[level]) {
                    D_801D2320 = 3;
                    for (i = 0, count = 0; i < 3; i++) {
                        if ((Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801D2410]]].limit_learn >>
                             ((D_801D235C[2].row * 2 + D_801D235C[2].column) * 3 + i)) &
                            1) {
                            count++;
                        }
                    }
                    SysMenuSetCursorMovement(&D_801D235C[3], 0, 0, 1, count, 0, 0, 1, count, 0, 0, 0, 1, 0);
                } else {
                    func_801D002C(3);
                }
            } else if (g_Pad0KeysRepeat & 0x40) {
                D_801D2320 = 1;
                func_801D002C(4);
            }
            break;
        case 3:
            if (g_Pad0KeysRepeat & 0x40) {
                D_801D2320 = 2;
                func_801D002C(4);
            }
            break;
        case 4:
            if (g_Pad0KeysPressed & 0x20) {
                if (D_801D235C[D_801D2320].row == 0) {
                    func_801D002C(1);
                    Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801D2410]]].limit_charge = 0;
                    for (k = 0; k < 3; k++) {
                        g_ActiveCharacters[D_801D2410].limits.limitId[k] =
                            SysGetLimitCmdId(g_BattleCharIdToCharId[Savemap.partyID[D_801D2410]],
                                             D_801D235C[0].column * 3 + D_801D235C[0].row * 6 + k);
                        g_ActiveCharacters[D_801D2410].limits.limitData[k] =
                            attacks[SysGetLimitCmdId(g_BattleCharIdToCharId[Savemap.partyID[D_801D2410]],
                                                     D_801D235C[0].column * 3 + D_801D235C[0].row * 6 + k)];
                    }
                    Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801D2410]]].limit_level =
                        (u8)D_801D235C[0].column + D_801D235C[0].row * 2 + 1;
                    SysMenuRequestAddWindow(D_801D22D8, 7);
                    D_801D2320 = 1;
                } else {
                    func_801D002C(1);
                    D_801D2320 = 0;
                }
            } else if (g_Pad0KeysPressed & 0x40) {
                func_801D002C(4);
                D_801D2320 = 0;
            }
            break;
        }
    }
}

void func_801D11A0(void) {}

// For each party member: the command ids of the three limits of the current
// limit level, and a copy of the attack record of each one.
void func_801D11A8(void) {
    s32 partyIdx;
    s32 i;
    s32 charId;
    s32 limitBase;
    s32 limitIndex;

    for (partyIdx = 0; partyIdx < 3; partyIdx++) {
        if (Savemap.partyID[partyIdx] != 0xFF) {
            charId = g_BattleCharIdToCharId[Savemap.partyID[partyIdx]];
            limitBase = (Savemap.party[charId].limit_level - 1) * 3;
            for (i = 0; i < 3; i++) {
                limitIndex = limitBase + i;
                g_ActiveCharacters[partyIdx].limits.limitId[i] = SysGetLimitCmdId(charId, limitIndex);
                g_ActiveCharacters[partyIdx].limits.limitData[i] = D_801D1324[SysGetLimitCmdId(charId, limitIndex)];
            }
        }
    }
}
