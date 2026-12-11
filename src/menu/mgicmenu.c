//! PSYQ=3.3 CC1=2.7.2
#include <game.h>

extern s32 D_80062F6C;
extern s32 D_801D2930;
extern MenuTable D_801D2A7C[];
extern s32 D_801D2AE8; // party slot shown

extern char D_801D2934[][20];
extern char D_801D2970[10][20];
extern u8 D_801D2A38[];
extern MenuRect D_801D2A4C[6];
extern s32 D_801D2AEC;
extern MenuScrollbar D_801D2AF0;

void SysMenuDrawCursor(s32 x, s32 y);
void SysMenuDrawDigitsWithLeadingZeroes(s32 x, s32 y, s32 value, s32 digits, s32 color);
void SysMenuDrawMenuList(s32 bufferIndex);
void SysMenuDrawScrollbar(MenuScrollbar* bar);
void SysMenuDrawTexturedRect(s16 x, s16 y, u8 u, u8 v, s16 w, s16 h, s16 clutY, s16 semiTrans);
void SysMenuDrawWindow(MenuRect* window);
void SysMenuLoadMenuFileById(s32 menuId);
void SysMenuRemoveMpByPartyId(s32 partyId, s32 mp);
void SysMenuRequestAddWindow(u8* text, s8 palette);
void SysMenuSetDrawenv(DRAWENV* env, RECT* rect);
void SysMenuSetWindowRect(MenuRect* rect, s32 x, s32 y, s32 w, s32 h);
void SystemMenuAddHpByPartyId(s32 partyId, s32 hp);

void func_801D0124(u16 soundEffectId) {
    g_AkaoCmd.opcode = AKAO_PLAY_MENU_SOUND;
    g_AkaoCmd.params[0] = soundEffectId;
    g_AkaoCmd.params[1] = soundEffectId;
    AkaoExec();
}

// Opens the magic menu: five cursor tables, the party slot from
// D_80062F6C, then for the three party members clears quadraAttacksLeft of
// every enabled magic whose target flags do not have both multiple-target bits.
void func_801D0164(void) {
    s32 partyIdx;
    s32 magicIdx;
    MagicRecord* magic;

    SysMenuSetCursorMovement(&D_801D2A7C[0], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0);
    SysMenuSetCursorMovement(&D_801D2A7C[1], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0);
    SysMenuSetCursorMovement(&D_801D2A7C[2], 0, 0, 3, 7, 0, 0, 3, 18, 0, 0, 2, 0, 0);
    SysMenuSetCursorMovement(&D_801D2A7C[3], 0, 0, 2, 7, 0, 0, 2, 8, 0, 0, 2, 0, 0);
    SysMenuSetCursorMovement(&D_801D2A7C[4], 0, 0, 2, 7, 0, 0, 2, 12, 0, 0, 2, 0, 0);
    D_801D2930 = 0;
    D_801D2AE8 = D_80062F6C;
    for (partyIdx = 0; partyIdx < 3; partyIdx++) {
        for (magicIdx = 0; magicIdx < NUM_MAGICS; magicIdx++) {
            magic = &g_ActiveCharacters[partyIdx].enabledMagic[magicIdx];
            if (magic->id != 0xFF && magic->quadraAttacksLeft != 0 &&
                (magic->targetFlags & (TARGET_MULTIPLE_DEFAULT | TARGET_TOGGLE_MULTIPLE)) !=
                    (TARGET_MULTIPLE_DEFAULT | TARGET_TOGGLE_MULTIPLE)) {
                magic->quadraAttacksLeft = 0;
            }
        }
    }
}

s32 func_801D0378(s32 charIdx) { return g_ActiveCharacters[charIdx].baseHp == g_ActiveCharacters[charIdx].hp; }

s32 func_801D03B4(s32 charIdx) { return g_ActiveCharacters[charIdx].baseMp == g_ActiveCharacters[charIdx].mp; }

void SysMenuDrawCharNameLvHpMpByPartyId(s32 x, s32 y, s32 partyId);
void SysMenuDrawAvatar(s32 x, s32 y, s32 w, s32 h, s32 tx, s32 ty, s32 tw, s32 th, s32 clut, s32 tex);

void func_801D03F0(void) {
    RECT rect;

    SysMenuDrawCharNameLvHpMpByPartyId(0x3E, 0x1C, D_801D2AE8);
    SysMenuDrawAvatar(0xA, 0x17, 0x30, 0x30, 0, D_801D2AE8 * 0x30 + 0x38, 0x30, 0x30, D_801D2AE8 + 0xD, 0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x100;
    rect.h = 0x100;
    SysMenuSetDrawMode(0, 1, 0x7F, &rect);
}

// Draws the magic lists and handles selection, healing and party navigation.
// Declared s32 with bare returns: a void return drops four delay-slot nops.
s32 func_801D0490(s32 frame) {
    MenuRect window;
    RECT rect;
    MagicRecord* magicList;
    MenuRect* panel;
    s32 magicIndex;
    s32 nameWidth;
    s32 nameCenterX;
    s32 cursorInset;
    s32 labelInsetY;
    s32 partyY;
    s32 partySlot;
    s32 x;
    s32 y;
    s32 i;
    s32 row;
    s32 avatarY;
    s32 enabled;
    s32 color;
    s32 numRows;
    s32 topOffset;
    s32 colX;
    s32 needsHealing;
    u8 magicId;
    u16 soundEffectId;

    if (D_801D2930 != 0) {
        SysMenuDrawString(D_801D2A4C[5].x + 0x10, D_801D2A4C[5].y + 6, D_801D2934[D_801D2A7C[0].row], 7);
        SysMenuDrawWindow(&D_801D2A4C[5]);
    }
    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    switch (D_801D2930) {
    case 0:
        SysMenuDrawCursor(D_801D2A4C[3].x - 0xA, D_801D2A4C[3].y + (D_801D2A7C[0].row * 0x10) + 9);
        SysMenuDrawString(D_801D2A4C[3].x + 0x10, D_801D2A4C[3].y + 6, D_801D2934[0], 7);
        if (Savemap.memory_bank_1[0x4B] & 1) {
            SysMenuDrawString(D_801D2A4C[3].x + 0x10, D_801D2A4C[3].y + 0x16, D_801D2934[1], 7);
        }
        if (Savemap.memory_bank_1[0x4B] & 2) {
            SysMenuDrawString(D_801D2A4C[3].x + 0x10, D_801D2A4C[3].y + 0x26, D_801D2934[2], 7);
        }
        SysMenuDrawWindow(&D_801D2A4C[3]);
        break;
    case 1:
    case 2:
        magicList = g_ActiveCharacters[D_801D2AE8].enabledMagic;
        magicIndex = D_801D2A7C[2].column + (D_801D2A7C[2].row * 3) + (D_801D2A7C[2].rowOffset * 3);
        cursorInset = 0x14;
        if (D_801D2930 == 1) {
            x = 0x64;
            y = 0x32;
            if (D_801D2AEC != 0) {
                SysMenuDrawCursor(0x64, (frame % 3) * 0x38 + 0x4E);
            } else {
                SysMenuDrawCursor(0x64, D_801D2A7C[1].row * 0x38 + 0x4E);
            }
            for (i = 0; i < 3; i++) {
                if (Savemap.partyID[i] != 0xFF) {
                    partyY = i * 0x38 + 0xA;
                    avatarY = i * 0x38 + 5;
                    SysMenuDrawCharNameLvHpMpByPartyId(x + 0x50, y + partyY, i);
                    SysMenuDrawAvatar(x + 0x16, y + avatarY, 0x30, 0x30, 0, i * 0x30 + 0x38, 0x30, 0x30, i + 0xD, 0);
                    rect.x = 0;
                    rect.y = 0;
                    rect.w = 0x100;
                    rect.h = 0x100;
                    SysMenuSetDrawMode(0, 1, 0x7F, &rect);
                }
            }
            nameWidth = SysGetSingleStringWidth((u8*)SysKernGetString(0, (s32)magicList[magicIndex].id, 8));
            nameCenterX = 0x88;
            SysMenuDrawString(
                x - (nameWidth / 2 - nameCenterX), y - 0xE, SysKernGetString(0, magicList[magicIndex].id, 8), 7);
            SysMenuSetWindowRect(&window, x + 0x5B, y - 0x14, 0x5B, 0x18);
            SysMenuDrawWindow(&window);
            SysMenuSetWindowRect(&window, x, y, 0xAA, 0xAB);
            SysMenuDrawWindow(&window);
            if (frame & 2) {
                SysMenuDrawCursor(D_801D2A4C[2].x + (D_801D2A7C[2].column * 0x68 + cursorInset),
                                  D_801D2A4C[2].y + D_801D2A7C[2].row * 0x10 + 0xB);
            }
        } else {
            SysMenuDrawCursor(D_801D2A4C[2].x + (D_801D2A7C[2].column * 0x68 + cursorInset),
                              D_801D2A4C[2].y + D_801D2A7C[2].row * 0x10 + 0xB);
        }
        magicId = magicList[magicIndex].id;
        if (magicId != 0xFF) {
            SysMenuDrawString(0x10, D_801D2A4C[1].y + 6, SysKernGetString(0, (s32)magicId, 0), 7);
        }
        SysMenuDrawString(D_801D2A4C[0].x + 0x8E, D_801D2A4C[0].y + 0xA, D_801D2970[0], 5);
        row = 0;
        if (magicList[magicIndex].id != 0xFF) {
            i = 0;

            do {
                switch (i) {
                case 0:
                    enabled = magicList[magicIndex].quadraAttacksLeft != 0;
                    break;
                case 1:
                    enabled = magicList[magicIndex].allAttacksLeft != 0;
                    break;
                default:
                    if (i == 7) {
                        enabled = (magicList[magicIndex].costModifier >> 5) != 0;
                    } else {
                        enabled = (magicList[magicIndex].costModifier >> (i - 2)) & 1;
                    }
                    break;
                }
                color = enabled ? 7 : 0;
                if (color != 0) {
                    s32 baseX = D_801D2A4C[0].x;
                    s32 labelX;
                    x = (row / 4) * 0x48;
                    labelX = x + 0x95;
                    labelInsetY = 0x18;
                    SysMenuDrawString(
                        baseX + labelX, D_801D2A4C[0].y + ((row & 3) * 0xC + labelInsetY), D_801D2970[i + 1], 7);
                    if (i == 0) {
                        labelInsetY = 0x1A;
                        colX = 0xB8;
                        SysMenuDrawDigitsWithoutLeadingZeroes(
                            D_801D2A4C[0].x + ((row / 4) * 0x48 + colX),
                            D_801D2A4C[0].y + ((row & 3) * 0xC + labelInsetY), magicList[magicIndex].quadraAttacksLeft,
                            3, 7);
                        colX = 0xCE;
                        SysMenuDrawTexturedRect(D_801D2A4C[0].x + ((row / 4) * 0x48 + colX),
                                                D_801D2A4C[0].y + ((row & 3) * 0xC + labelInsetY), 0x78, 8, 8, 8, 7, 0);
                    } else if (i == 1) {
                        labelInsetY = 0x1A;
                        colX = 0xB8;
                        SysMenuDrawDigitsWithoutLeadingZeroes(
                            D_801D2A4C[0].x + ((row / 4) * 0x48 + colX),
                            D_801D2A4C[0].y + ((row & 3) * 0xC + labelInsetY), magicList[magicIndex].allAttacksLeft, 3,
                            7);
                        colX = 0xCE;
                        SysMenuDrawTexturedRect(D_801D2A4C[0].x + ((row / 4) * 0x48 + colX),
                                                D_801D2A4C[0].y + ((row & 3) * 0xC + labelInsetY), 0x78, 8, 8, 8, 7, 0);
                    } else {
                        if (i == 7) {
                            colX = 0xBD;
                            labelInsetY = 0x1A;
                            SysMenuDrawDigitsWithoutLeadingZeroes(
                                D_801D2A4C[0].x + ((row / 4) * 0x48 + colX),
                                D_801D2A4C[0].y + ((row & 3) * 0xC + labelInsetY),
                                magicList[magicIndex].costModifier >> 5, 3, i);
                        }
                    }
                    row++;
                }
                rect.x = 0;
                rect.y = 0;
                rect.w = 0xFF;
                rect.h = 0xFF;
                SysMenuSetDrawMode(0, 1, 0x7F, &rect);
                i += 1;

            } while (i < 8);
            if (row == 0) {
                SysMenuDrawString(D_801D2A4C[0].x + 0x9A, D_801D2A4C[0].y + 0x1A, D_801D2970[9], 7);
            }
        }
        SysMenuDrawTexturedRect((s16)(D_801D2A4C[4].x + 0x10), (s16)(D_801D2A4C[4].y + 6), 0, 0x10, 0x28, 0x10, 1, 0);
        if (magicList[magicIndex].id != 0xFF) {
            SysMenuDrawDigitsWithLeadingZeroes(
                (s16)D_801D2A4C[4].x + 0x18, (s16)D_801D2A4C[4].y + 0x24, magicList[magicIndex].mpCost, 3, 7);
        }
        rect.x = 0;
        rect.y = 0;
        rect.w = 0xFF;
        rect.h = 0xFF;
        SysMenuSetDrawMode(0, 1, 0x7F, &rect);
        D_801D2AF0.visibleRows = 7;
        D_801D2AF0.totalRows = 0x12;
        D_801D2AF0.track.x = 0x160;
        D_801D2AF0.track.w = 0xA;
        D_801D2AF0.topRow = (u16)D_801D2A7C[2].rowOffset;
        D_801D2AF0.track.y = (u16)D_801D2A4C[2].y + 4;
        D_801D2AF0.track.h = D_801D2A4C[2].h - 7;
        numRows = 7;
        SysMenuDrawScrollbar(&D_801D2AF0);
        rect.y = 5;
        rect.w = 0x16C;
        rect.h = 0xDB;
        rect.x = 0;
        SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
        if (D_801D2A7C[2].scrolling != 0) {
            numRows = 8;
        }
        for (x = 0; x < numRows; x++) {
            for (i = 0; i < 3; i++) {
                magicId = magicList[x * 3 + (D_801D2A7C[2].rowOffset * 3 + i)].id;
                switch (magicId) {
                case 0:
                case 1:
                case 2:
                case 7:
                case 8:
                case 0x33:
                    color = 7;
                    break;
                default:
                    color = 0;
                    break;
                }
                topOffset = D_801D2A7C[2].rowOffset * 3;
                if (magicList[x * 3 + (topOffset + i)].id != 0xFF) {
                    SysMenuDrawString(
                        i * 0x68 + 0x30, D_801D2A4C[2].y + (x * 2 + 1) * 8 + (D_801D2A7C[2].scrollAnimY * 4),
                        SysKernGetString(0, (s32)magicList[topOffset + (x * 3 + i)].id, 8), color);
                }
            }
        }
        rect.w = 0x16C;
        rect.x = 0;
        rect.y = D_801D2A4C[2].y + 4;
        rect.h = D_801D2A4C[2].h - 7;
        SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
        SysMenuDrawWindow(&D_801D2A4C[4]);
        break;
    case 3:
        SysMenuDrawCursor(
            D_801D2A4C[2].x + (D_801D2A7C[3].column * 0xB0), D_801D2A4C[2].y + (D_801D2A7C[3].row * 0x10) + 0xB);
        magicList = &g_ActiveCharacters[D_801D2AE8].enabledMagic[NUM_MAGICS];
        magicIndex = D_801D2A7C[3].column + (D_801D2A7C[3].row * 2) + (D_801D2A7C[3].rowOffset * 2);
        if (magicList[magicIndex].id != 0xFF) {
            SysMenuDrawString(0x10, D_801D2A4C[1].y + 6, SysKernGetString(1, magicIndex, 0), 7);
        }
        SysMenuDrawString(D_801D2A4C[0].x + 0x8E, D_801D2A4C[0].y + 0xA, D_801D2970[0], 5);
        row = 0;
        if (magicList[magicIndex].id != 0xFF) {
            i = 0;

            do {
                switch (i) {
                case 0:
                    color = 0;
                    break;
                case 1:
                    enabled = magicList[magicIndex].allAttacksLeft != 0;
                    color = enabled ? 7 : 0;
                    break;
                default:
                    if (i == 7) {
                        enabled = (magicList[magicIndex].costModifier >> 5) != 0;
                    } else {
                        enabled = (magicList[magicIndex].costModifier >> (i - 2)) & 1;
                    }
                    color = enabled ? 7 : 0;
                    break;
                }
                if (color != 0) {
                    if (i != 0) {
                        s32 baseX = D_801D2A4C[0].x;
                        s32 labelX;
                        x = (row / 4) * 0x48;
                        labelX = x + 0x95;
                        labelInsetY = 0x18;
                        SysMenuDrawString(
                            baseX + labelX, D_801D2A4C[0].y + ((row & 3) * 0xC + labelInsetY), D_801D2970[i + 1], 7);
                        if (i == 1) {
                            labelInsetY = 0x1A;
                            colX = 0xB8;
                            SysMenuDrawDigitsWithoutLeadingZeroes(
                                D_801D2A4C[0].x + ((row / 4) * 0x48 + colX),
                                ((RECT*)D_801D2A4C)->y + ((row & 3) * 0xC + labelInsetY),
                                (s32)magicList[magicIndex].allAttacksLeft, 3, 7);
                            colX = 0xCE;
                            SysMenuDrawTexturedRect(
                                D_801D2A4C[0].x + ((row / 4) * 0x48 + colX),
                                D_801D2A4C[0].y + ((row & 3) * 0xC + labelInsetY), 0x78, 8, 8, 8, 7, 0);
                        } else {
                            if (i == 7) {
                                colX = 0xBD;
                                labelInsetY = 0x1A;
                                SysMenuDrawDigitsWithoutLeadingZeroes(
                                    D_801D2A4C[0].x + ((row / 4) * 0x48 + colX),
                                    D_801D2A4C[0].y + ((row & 3) * 0xC + labelInsetY),
                                    (s32)((u8)magicList[magicIndex].costModifier >> 5), 3, i);
                            }
                        }
                        row++;
                    }
                }
                rect.x = 0;
                rect.y = 0;
                rect.w = 0xFF;
                rect.h = 0xFF;
                SysMenuSetDrawMode(0, 1, 0x7F, &rect);
                i += 1;

            } while (i < 8);
            if (row == 0) {
                SysMenuDrawString(D_801D2A4C[0].x + 0x9A, D_801D2A4C[0].y + 0x1A, D_801D2970[9], 7);
            }
        }
        SysMenuDrawTexturedRect((s16)(D_801D2A4C[4].x + 0x10), (s16)(D_801D2A4C[4].y + 6), 0, 0x10, 0x28, 0x10, 1, 0);
        if (magicList[magicIndex].id != 0xFF) {
            SysMenuDrawDigitsWithLeadingZeroes(
                (s16)D_801D2A4C[4].x + 0x18, (s16)D_801D2A4C[4].y + 0x24, magicList[magicIndex].mpCost, 3, 7);
        }
        rect.x = 0;
        rect.y = 0;
        rect.w = 0xFF;
        rect.h = 0xFF;
        SysMenuSetDrawMode(0, 1, 0x7F, &rect);
        D_801D2AF0.visibleRows = 7;
        D_801D2AF0.totalRows = 8;
        D_801D2AF0.track.x = 0x160;
        D_801D2AF0.track.w = 0xA;
        D_801D2AF0.topRow = (u16)D_801D2A7C[3].rowOffset;
        D_801D2AF0.track.y = (u16)D_801D2A4C[2].y + 4;
        D_801D2AF0.track.h = D_801D2A4C[2].h - 7;
        numRows = 7;
        SysMenuDrawScrollbar(&D_801D2AF0);
        rect.y = 5;
        rect.w = 0x16C;
        rect.h = 0xDB;
        rect.x = 0;
        SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
        if (D_801D2A7C[3].scrolling != 0) {
            numRows = 8;
        }
        for (x = 0; x < numRows; x++) {
            for (i = 0; i < 2; i++) {
                magicId = magicList[D_801D2A7C[3].rowOffset * 2 + (x * 2 + i)].id;
                if (magicId != 0xFF) {
                    SysMenuDrawString(
                        i * 0xB0 + 0x1C, D_801D2A4C[2].y + (x * 4 + 2) * 4 + (D_801D2A7C[3].scrollAnimY * 4),
                        SysKernGetString(1, (s32)magicId, 8), 7);
                }
            }
        }
        rect.w = 0x16C;
        rect.x = 0;
        rect.y = D_801D2A4C[2].y + 4;
        rect.h = D_801D2A4C[2].h - 7;
        SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
        SysMenuDrawWindow(&D_801D2A4C[4]);
        break;

    case 4:
        SysMenuDrawCursor(
            D_801D2A4C[2].x + (D_801D2A7C[4].column * 0xB0), D_801D2A4C[2].y + (D_801D2A7C[4].row * 0x10) + 0xB);
        magicList = &g_ActiveCharacters[D_801D2AE8].enabledMagic[NUM_MAGICS + 16];
        magicIndex = D_801D2A7C[4].column + (D_801D2A7C[4].row * 2) + (D_801D2A7C[4].rowOffset * 2);
        if (magicList[magicIndex].id != 0xFF) {
            SysMenuDrawString(0x10, D_801D2A4C[1].y + 6, SysKernGetString(2, magicIndex, 0), 7);
        }
        SysMenuDrawString(D_801D2A4C[0].x + 0x8E, D_801D2A4C[0].y + 0xC, D_801D2970[0], 5);
        if (magicList[magicIndex].id != 0xFF) {
            SysMenuDrawString(D_801D2A4C[0].x + 0x9A, D_801D2A4C[0].y + 0x1A, D_801D2970[9], 7);
        }
        SysMenuDrawTexturedRect((s16)(D_801D2A4C[4].x + 0x10), (s16)(D_801D2A4C[4].y + 6), 0, 0x10, 0x28, 0x10, 1, 0);
        if (magicList[magicIndex].id != 0xFF) {
            SysMenuDrawDigitsWithLeadingZeroes(
                (s16)D_801D2A4C[4].x + 0x18, (s16)D_801D2A4C[4].y + 0x24, magicList[magicIndex].mpCost, 3, 7);
        }
        rect.x = 0;
        rect.y = 0;
        rect.w = 0xFF;
        rect.h = 0xFF;
        SysMenuSetDrawMode(0, 1, 0x7F, &rect);
        D_801D2AF0.visibleRows = 7;
        D_801D2AF0.totalRows = 0xC;
        D_801D2AF0.track.x = 0x160;
        D_801D2AF0.track.w = 0xA;
        D_801D2AF0.topRow = (u16)D_801D2A7C[4].rowOffset;
        D_801D2AF0.track.y = (u16)D_801D2A4C[2].y + 4;
        D_801D2AF0.track.h = D_801D2A4C[2].h - 7;
        numRows = 7;
        SysMenuDrawScrollbar(&D_801D2AF0);
        rect.y = 5;
        rect.w = 0x16C;
        rect.h = 0xDB;
        rect.x = 0;
        SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
        if (D_801D2A7C[4].scrolling != 0) {
            numRows = 8;
        }
        for (x = 0; x < numRows; x++) {
            for (i = 0; i < 2; i++) {
                magicId = magicList[D_801D2A7C[4].rowOffset * 2 + (x * 2 + i)].id;
                if (magicId != 0xFF) {
                    SysMenuDrawString(
                        i * 0xB0 + 0x1C, D_801D2A4C[2].y + (x * 4 + 2) * 4 + (D_801D2A7C[4].scrollAnimY * 4),
                        SysKernGetString(2, (s32)magicId, 8), 7);
                }
            }
        }
        rect.w = 0x16C;
        rect.x = 0;
        rect.y = D_801D2A4C[2].y + 4;
        rect.h = D_801D2A4C[2].h - 7;
        SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
        SysMenuDrawWindow(&D_801D2A4C[4]);
        break;
    }
    i = 0;
    func_801D03F0();
    panel = D_801D2A4C;
    do {
        SysMenuDrawWindow(panel);
        i += 1;
        panel++;
    } while (i < 3);
    SysMenuHandleButtons(&D_801D2A7C[D_801D2930]);
    if (SysMenuGetMenuListState() == 0) {
        switch (D_801D2930) {
        case 0:
            if (g_Pad0KeysPressed & 0x20) {
                switch (D_801D2A7C[0].row) {
                case 1:
                    if (Savemap.memory_bank_1[0x4B] & 1) {
                        D_801D2930 = 3;
                        func_801D0124(1);
                    } else {
                        func_801D0124(3);
                    }
                    break;
                case 2:
                    if (Savemap.memory_bank_1[0x4B] & 2) {
                        D_801D2930 = 4;
                        func_801D0124(1);
                    } else {
                        func_801D0124(3);
                    }
                    break;
                default:
                    D_801D2930 = D_801D2A7C[0].row + 2;
                    func_801D0124(1);
                    break;
                }
            } else {
                if (g_Pad0KeysRepeat & 0x40) {
                    func_801D0124(4U);
                    SysMenuSetMenuListAnimation(5, 0);
                    SysMenuLoadMenuFileById(0);
                    return;
                }
                if (g_Pad0KeysRepeat & 4) {
                    func_801D0124(1U);
                    do {
                        partySlot = D_801D2AE8 - 1;
                        D_801D2AE8 = partySlot;
                        if (partySlot < 0) {
                            D_801D2AE8 = 2;
                        }
                    } while (Savemap.partyID[D_801D2AE8] == 0xFF);
                    return;
                }
                if (g_Pad0KeysRepeat & 8) {
                    func_801D0124(1U);
                    do {
                        partySlot = D_801D2AE8 + 1;
                        D_801D2AE8 = partySlot;
                        if (partySlot >= 3) {
                            D_801D2AE8 = 0;
                        }
                    } while (Savemap.partyID[D_801D2AE8] == 0xFF);
                    return;
                }
            }
            break;
        case 1:
            magicIndex = D_801D2A7C[2].column + D_801D2A7C[2].row * 3 + D_801D2A7C[2].rowOffset * 3;
            magicList = g_ActiveCharacters[D_801D2AE8].enabledMagic;
            if (g_Pad0KeysPressed & 0x20) {
                if (g_ActiveCharacters[D_801D2AE8].mp >= magicList[magicIndex].mpCost) {
                    if (D_801D2AEC == 0) {
                        if (Savemap.partyID[D_801D2A7C[1].row] == 0xFF) {
                            func_801D0124(3);
                            return;
                        }
                        switch (magicList[magicIndex].id) {
                        case 0x0:
                            if (func_801D0378(D_801D2A7C[1].row) == 0 &&
                                g_ActiveCharacters[D_801D2A7C[1].row].hp != 0) {
                                if (Savemap.partyID[D_801D2AE8] != 0xA) {
                                    SysMenuRemoveMpByPartyId(D_801D2AE8, magicList[magicIndex].mpCost);
                                }
                                x = (g_ActiveCharacters[D_801D2AE8].magAttack +
                                     Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801D2AE8]]].level) *
                                    6;
                                SystemMenuAddHpByPartyId(D_801D2A7C[1].row, x + 0x6E);
                                func_801D0124(0x107);
                            } else {
                                func_801D0124(3);
                            }
                            return;
                        case 0x1:
                            if (func_801D0378(D_801D2A7C[1].row) == 0 &&
                                g_ActiveCharacters[D_801D2A7C[1].row].hp != 0) {
                                if (Savemap.partyID[D_801D2AE8] != 0xA) {
                                    SysMenuRemoveMpByPartyId(D_801D2AE8, magicList[magicIndex].mpCost);
                                }
                                x = (g_ActiveCharacters[D_801D2AE8].magAttack +
                                     Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801D2AE8]]].level) *
                                    6;
                                SystemMenuAddHpByPartyId(D_801D2A7C[1].row, x + 0x294);
                                func_801D0124(0x107);
                            } else {
                                func_801D0124(3);
                            }
                            return;
                        case 0x2:
                            if (func_801D0378(D_801D2A7C[1].row) == 0 &&
                                g_ActiveCharacters[D_801D2A7C[1].row].hp != 0) {
                                if (Savemap.partyID[D_801D2AE8] != 0xA) {
                                    SysMenuRemoveMpByPartyId(D_801D2AE8, magicList[magicIndex].mpCost);
                                }
                                x = (g_ActiveCharacters[D_801D2AE8].magAttack +
                                     Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801D2AE8]]].level) *
                                    6;
                                SystemMenuAddHpByPartyId(D_801D2A7C[1].row, x + 0x6E0);
                                func_801D0124(0x107);
                            } else {
                                func_801D0124(3);
                            }
                            return;
                        case 0x33:
                            if (func_801D0378(D_801D2A7C[1].row) == 0 &&
                                g_ActiveCharacters[D_801D2A7C[1].row].hp != 0) {
                                if (Savemap.partyID[D_801D2AE8] != 0xA) {
                                    SysMenuRemoveMpByPartyId(D_801D2AE8, magicList[magicIndex].mpCost);
                                }
                                SystemMenuAddHpByPartyId(D_801D2A7C[1].row, 10000);
                                func_801D0124(0x107);
                            }
                            return;
                        case 0x7:
                            if (g_ActiveCharacters[D_801D2A7C[1].row].hp == 0) {
                                if (Savemap.partyID[D_801D2AE8] != 0xA) {
                                    SysMenuRemoveMpByPartyId(D_801D2AE8, magicList[magicIndex].mpCost);
                                }
                                SystemMenuAddHpByPartyId(
                                    D_801D2A7C[1].row, g_ActiveCharacters[D_801D2A7C[1].row].baseHp / 4);
                                func_801D0124(0x107);
                            } else {
                                func_801D0124(3);
                            }
                            return;
                        case 0x8:
                            if (g_ActiveCharacters[D_801D2A7C[1].row].hp == 0) {
                                if (Savemap.partyID[D_801D2AE8] != 0xA) {
                                    SysMenuRemoveMpByPartyId(D_801D2AE8, magicList[magicIndex].mpCost);
                                }
                                SystemMenuAddHpByPartyId(D_801D2A7C[1].row, 10000);
                                func_801D0124(0x107);
                            } else {
                                func_801D0124(3);
                            }
                            return;
                        }
                    } else {
                        switch (magicList[magicIndex].id) {
                        case 0:
                            i = 0;
                            needsHealing = 0;
                            for (; i < 3; i++) {
                                if (Savemap.partyID[i] != 0xFF && func_801D0378(i) == 0) {
                                    needsHealing = 1;
                                }
                            }
                            if (needsHealing) {
                                if (Savemap.partyID[D_801D2AE8] != 0xA) {
                                    SysMenuRemoveMpByPartyId(D_801D2AE8, magicList[magicIndex].mpCost);
                                }
                                x = ((g_ActiveCharacters[D_801D2AE8].magAttack +
                                      Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801D2AE8]]].level) *
                                     6);
                                for (i = 0; i < 3; i++) {
                                    if (Savemap.partyID[i] != 0xFF && g_ActiveCharacters[i].hp != 0) {
                                        SystemMenuAddHpByPartyId(i, (x + 0x6E) * 2 / 3);
                                    }
                                }
                                func_801D0124(0x107);
                            } else {
                                func_801D0124(3);
                            }
                            return;
                        case 1:
                            i = 0;
                            needsHealing = 0;
                            for (; i < 3; i++) {
                                if (Savemap.partyID[i] != 0xFF && func_801D0378(i) == 0) {
                                    needsHealing = 1;
                                }
                            }
                            if (needsHealing) {
                                if (Savemap.partyID[D_801D2AE8] != 0xA) {
                                    SysMenuRemoveMpByPartyId(D_801D2AE8, magicList[magicIndex].mpCost);
                                }
                                x = ((g_ActiveCharacters[D_801D2AE8].magAttack +
                                      Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801D2AE8]]].level) *
                                     6);
                                for (i = 0; i < 3; i++) {
                                    if (Savemap.partyID[i] != 0xFF && g_ActiveCharacters[i].hp != 0) {
                                        SystemMenuAddHpByPartyId(i, (x + 0x294) * 2 / 3);
                                    }
                                }
                                func_801D0124(0x107);
                            } else {
                                func_801D0124(3);
                            }
                            return;
                        case 2:
                            i = 0;
                            needsHealing = 0;
                            for (; i < 3; i++) {
                                if (Savemap.partyID[i] != 0xFF && func_801D0378(i) == 0) {
                                    needsHealing = 1;
                                }
                            }
                            if (needsHealing) {
                                if (Savemap.partyID[D_801D2AE8] != 0xA) {
                                    SysMenuRemoveMpByPartyId(D_801D2AE8, magicList[magicIndex].mpCost);
                                }
                                x = ((g_ActiveCharacters[D_801D2AE8].magAttack +
                                      Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801D2AE8]]].level) *
                                     6);
                                for (i = 0; i < 3; i++) {
                                    if (Savemap.partyID[i] != 0xFF && g_ActiveCharacters[i].hp != 0) {
                                        SystemMenuAddHpByPartyId(i, (x + 0x6E0) * 2 / 3);
                                    }
                                }
                                func_801D0124(0x107);
                            } else {
                                func_801D0124(3);
                            }
                            return;
                        case 7:
                            i = 0;
                            needsHealing = 0;
                            for (; i < 3; i++) {
                                if (Savemap.partyID[i] != 0xFF && g_ActiveCharacters[i].hp == 0) {
                                    needsHealing = 1;
                                }
                            }
                            if (needsHealing) {
                                if (Savemap.partyID[D_801D2AE8] != 0xA) {
                                    SysMenuRemoveMpByPartyId(D_801D2AE8, magicList[magicIndex].mpCost);
                                }
                                for (i = 0; i < 3; i++) {
                                    if (Savemap.partyID[i] != 0xFF && g_ActiveCharacters[i].hp == 0) {
                                        // The original takes max HP from the cursor's member for every revived member.
                                        SystemMenuAddHpByPartyId(i, g_ActiveCharacters[D_801D2A7C[1].row].baseHp / 8);
                                    }
                                }
                                func_801D0124(0x107);
                            } else {
                                func_801D0124(3);
                            }
                            return;
                        case 8:
                            i = 0;
                            needsHealing = 0;
                            for (; i < 3; i++) {
                                if (Savemap.partyID[i] != 0xFF && g_ActiveCharacters[i].hp == 0) {
                                    needsHealing = 1;
                                }
                            }
                            if (needsHealing) {
                                if (Savemap.partyID[D_801D2AE8] != 0xA) {
                                    SysMenuRemoveMpByPartyId(D_801D2AE8, magicList[magicIndex].mpCost);
                                }
                                for (i = 0; i < 3; i++) {
                                    if (Savemap.partyID[i] != 0xFF && g_ActiveCharacters[i].hp == 0) {
                                        SystemMenuAddHpByPartyId(i, 5000);
                                    }
                                }
                                func_801D0124(0x107);
                            } else {
                                func_801D0124(3);
                            }
                            return;
                        }
                    }
                } else {
                    SysMenuRequestAddWindow(D_801D2A38, 7);
                    func_801D0124(3);
                }
            } else if (g_Pad0KeysPressed & 0x40) {
                func_801D0124(4);
                D_801D2930 = 2;
            } else if (magicList[magicIndex].quadraAttacksLeft != 0 && (g_Pad0KeysPressed & 0xA00C)) {
                func_801D0124(1);
                D_801D2AEC ^= 1;
            }
            break;
        case 2:
            if (g_Pad0KeysPressed & 0x20) {
                magicIndex = D_801D2A7C[2].column + D_801D2A7C[2].row * 3 + D_801D2A7C[2].rowOffset * 3;
                magicList = g_ActiveCharacters[D_801D2AE8].enabledMagic;
                magicId = magicList[magicIndex].id;
                if (magicId != 0xFF && g_ActiveCharacters[D_801D2AE8].hp != 0) {
                    switch (magicId) {
                    case 0:
                    case 1:
                    case 2:
                    case 7:
                    case 8:
                    case 0x33:
                        D_801D2AEC = 0;
                        func_801D0124(1);
                        D_801D2930 = 1;
                        break;
                    default:
                        func_801D0124(3);
                        break;
                    }
                    return;
                }
                func_801D0124(3);
                return;
            }
            // fallthrough
        case 3:
        case 4:
            soundEffectId = 4;
            if (g_Pad0KeysRepeat & 0x40) {
                D_801D2930 = 0;
                func_801D0124(soundEffectId);
                return;
            }
            break;
        }
    }
}

void func_801D2928(void) {}
