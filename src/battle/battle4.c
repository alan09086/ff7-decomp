//! PSYQ=3.3 CC1=2.7.2
#include "battle_private.h"
#include "game.h"
#include <libetc.h>

// The second object of the battle menu. Its .rodata starts at 0x800A1038: the
// jump tables from there on sit on 8 bytes from that address, and the ones
// before it on 8 bytes from 0x800A0DD4 (battle3.c). The last function with a
// table in battle3.c is func_800E0BE0 and the first one here is func_800E4C08.
// The code boundary is at a function start after the first and no later than
// the second; the bytes do not say which. This file starts at the selector
// group (BattleMenuResetSelectorState, 0x800E4B88).
void BattleMenuUpdateSelectorIcons(void);
void BattleMenuResetSelectorState(void);
s32 BattleMenuGetSelectorStatus(void);
void BattleMenuSetTargetMask(void);
s32 BattleMenuGetSelectorStatusAlt(void);
void func_800E58CC(void);
void func_800D9BF4(s16 id);
void func_800E5530(void);
void BattleMenuResetSelectorCursor(void);
extern u32 D_800F5778[];
extern u8 D_800F3450[];
extern u8 D_800F346C[];
extern u8 D_800F3478[];
extern u8 D_800F3490[];
extern u8 D_800F34A6[];
extern u8 D_800F34BC[];
extern u8 D_800F34E8[][0x20];
extern s32 D_800F1998;
extern u8 D_800F38A8;
extern u8 D_80158CFC;
extern u8 D_800F335C[3][8][2];
extern u8 D_800F33AC[];
extern u8 D_800F5768;
extern u8 D_800F576C[3];
extern u8 D_800F5770[2];
extern s16 D_800F3808[];
extern u8 g_BattleStartFXFlags;
s32 SysGetHoursFromSeconds(s32 seconds);
void BattleMenuDrawItemDescription(void);
void BattleMenuResetSelectorStateAlt();
s16 BattleGetStatusFlashState(s16 arg0);

void BattleMenuResetSelectorState(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        D_800F33A0[i] = 0;
    }

    D_800F5760 = 10;
    D_800F33AA = 0;
    D_800F5764 = 2;
}

s32 BattleMenuGetSelectorStatus(void) {
    if (D_800F33A0[0] == 0) {
        return 0;
    }
    if (D_800F33AA == 3) {
        return 2;
    }
    return 1;
}

// Cait Sith's slot reels: steps the three reels, draws three icons per reel, stops
// the next reel on circle, and stores the icons on the middle row in D_800F576C.
void func_800E4C08(void) {
    s32 i;
    s32 j;
    s32 pageX;
    s32 pageY;
    s32 x;
    s32 y;
    s32 frame;
    s32 u;
    s32 v;
    s32 scroll;

    SysMenuDrawReelShade(0x6C, 3, 0x60, 0x32);
    for (i = 0; i < 3; i++) {
        if (D_800F33A0[i] == 0) {
            D_800F338C[i]++;
        } else if (D_800F338C[i] & (D_800F33AC[D_800F5764] - 1)) {
            D_800F338C[i]++;
        } else {
            switch (i) {
            case 1:
                if (D_800F5768 != 0 && D_800F576C[0] != D_800F576C[1] && D_800F5770[0] != 0) {
                    D_800F5770[0]--;
                    D_800F338C[1]++;
                }
                break;
            case 2:
                if (D_800F5768 != 0) {
                    if (D_800F576C[1] != D_800F576C[2] && D_800F5770[1] != 0) {
                        D_800F5770[1]--;
                        D_800F338C[2]++;
                    }
                } else if (D_800F576C[0] == D_800F576C[1] && D_800F576C[0] == D_800F576C[2]) {
                    D_800F338C[2]++;
                }
                break;
            }
        }
    }
    switch (D_800F38A1) {
    case 0:
        pageX = 0x140;
        pageY = 0;
        break;
    case 1:
        pageX = 0x140;
        pageY = 0x100;
        break;
    case 2:
        pageX = 0x180;
        pageY = 0x100;
        break;
    }
    for (i = 0; i < 3; i++) {
        frame = (D_800F338C[i] >> (D_800F5764 + 1)) & 0xF;
        scroll = (0x30 / D_800F33AC[D_800F5764]) * (D_800F338C[i] & (D_800F33AC[D_800F5764] - 1));
        for (j = 0; j < 3; j++) {
            x = i * 32 + 0x6C;
            y = scroll + j * 0x30;
            u = D_800F335C[i][D_800F332C[i][(j - frame) & 0xF]][0];
            v = D_800F335C[i][D_800F332C[i][(j - frame) & 0xF]][1];
            SetPolyFT4(g_PolyPtr.ft4);
            SetShadeTex(g_PolyPtr.ft4, 1);
            g_PolyPtr.ft4->x0 = x;
            g_PolyPtr.ft4->y0 = y - 0x2C;
            g_PolyPtr.ft4->x1 = x + 0x20;
            g_PolyPtr.ft4->y1 = y - 0x2C;
            g_PolyPtr.ft4->x2 = x;
            g_PolyPtr.ft4->y2 = y + 4;
            g_PolyPtr.ft4->x3 = x + 0x20;
            g_PolyPtr.ft4->y3 = y + 4;
            g_PolyPtr.ft4->u0 = u;
            g_PolyPtr.ft4->v0 = v;
            g_PolyPtr.ft4->u1 = u + 0x20;
            g_PolyPtr.ft4->v1 = v;
            g_PolyPtr.ft4->u2 = u;
            g_PolyPtr.ft4->v2 = v + 0x30;
            g_PolyPtr.ft4->u3 = u + 0x20;
            g_PolyPtr.ft4->v3 = v + 0x30;
            g_PolyPtr.ft4->clut = GetClut(0x10, D_800F332C[i][(j - frame) & 0xF] == 0 ? 0x1E1 : 0x1E2);
            g_PolyPtr.ft4->tpage = GetTPage(0, 2, pageX, pageY);
            AddPrim(g_CurrentOT, g_PolyPtr.ft4);
            g_PolyPtr.ft4++;
        }
    }
    if (D_800F5760 != 0) {
        D_800F5760--;
    }
    if ((g_Pad0KeysPressed & PAD_CIRCLE) && D_800F5760 == 0 && !g_SavemapBusy) {
        switch (D_800F33AA) {
        case 1:
            if (D_800F5768 != 0) {
                D_800F5770[0] = 4;
            }
            break;
        case 2:
            if (D_800F5768 != 0) {
                D_800F5770[1] = 4;
            }
            break;
        }
        if (D_800F33AA == 0) {
            D_800F5768 = 0;
            switch (D_800F576C[0]) {
            case 0:
                if (!(Savemap.time & 0x3F)) {
                    D_800F5768 = 1;
                }
                break;
            case 1:
            case 5:
                if (!(Savemap.time & 1)) {
                    D_800F5768 = 1;
                }
                break;
            case 3:
                if (!(Savemap.time & 3)) {
                    D_800F5768 = 1;
                }
                break;
            case 2:
            case 4:
                D_800F5768 = 1;
                break;
            }
        }
        D_800F33A0[D_800F33AA] = 1;
        if (D_800F33AA < 4) {
            if (D_800F33AA == 2) {
                func_800BB9FC(0x1E3);
            }
            D_800F33AA++;
        }
    }
    for (i = 0; i < 3; i++) {
        frame = ((D_800F338C[i] >> (D_800F5764 + 1)) & 0xF) + ((D_800F338C[i] & (D_800F33AC[D_800F5764] - 1)) != 0);
        D_800F576C[i] = D_800F332C[i][(1 - frame) & 0xF];
    }
    func_800D9BF4(0x1A);
}

void BattleMenuUpdateSelectorIcons(void) {
    s32 i;
    s32 index;

    for (i = 0; i < 3; i++) {
        index = (1 - ((D_800F338C[i] >> (D_800F5764 + 1)) & 0xF)) & 0xF;
        g_BattleData.caitSithRolls[i] = D_800F332C[i][index];
    }
}

void BattleMenuResetSelectorStateAlt();
void BattleMenuResetSelectorStateAlt(void) {
    s32 i;
    s32 count;
    u8* p;

    for (i = 0; i < 7; i++) {
        D_800F33A0[i] = 0;
    }
    D_800F5760 = 10;
    D_800F5764 = 2;
    D_800F33AA = 0;
    switch (Savemap.party[2].limit_level) {
    case 1:
        count = 3;
        break;
    case 2:
        count = 6;
        break;
    case 3:
        count = 9;
        break;
    case 4:
        count = 10;
        break;
    }
    D_800F5774 = 0;
    for (i = 0; i < count; i++) {
        if ((Savemap.party[2].limit_learn >> i) & 1) {
            D_80163B70[D_800F5774] = i;
            D_800F5774++;
        }
    }
}

s32 BattleMenuGetSelectorStatusAlt(void) {
    if (D_800F33A0[0] == 0) {
        return 0;
    }
    if (D_800F33AA == D_800F5774) {
        return 2;
    }
    return 1;
}

void func_800E5530(void) {
    s32 i;
    s32 j;
    s32 x;
    s16 v;

    x = 0xA0 - D_800F5774 * 16;
    SysMenuDrawReelShade(x, 3, D_800F5774 * 32, 0x32);
    for (i = 0; i < D_800F5774; i++) {
        for (j = 0; j < 5; j++) {
            switch (D_800F33B0[D_80163B70[i]][(j - D_800F338C[i] / 4) & 0xF]) {
            case 2:
                v = 0xA0;
                break;
            case 1:
                v = 0xC0;
                break;
            case 0:
                v = 0xE0;
                break;
            }
            SysMenuDrawTexturedRect(
                (s16)(x + i * 0x20), (s16)(j * 16 - 0xC + (D_800F338C[i] & 3) * 4), v, 0x40, 0x20, 0x10, 0xB, 0);
        }
    }
    SysMenuSetDrawMode(0, 1, 0x5F, 0);
    func_800D9BF4(0x1B);
    for (i = 0; i < D_800F5774; i++) {
        if (D_800F33A0[i] == 0) {
            D_800F338C[i]++;
        } else if (D_800F338C[i] & 3) {
            D_800F338C[i]++;
        }
    }
    if (D_800F5760 != 0) {
        D_800F5760--;
    }
    if ((g_Pad0KeysPressed & PAD_CIRCLE) && D_800F5760 == 0 && !g_SavemapBusy) {
        D_800F33A0[D_800F33AA] = 1;
        if (D_800F33AA < D_800F5774) {
            D_800F33AA++;
            if (D_800F33AA == D_800F5774) {
                func_800BB9FC(0x1E3);
            }
        }
    }
}

void BattleMenuUpdateSelectorIconsAlt(void) {
    s32 i;

    for (i = 0; i < D_800F5774; i++) {
        g_BattleData.unk16C[i] = D_800F33B0[D_80163B70[i]][(2 - D_800F338C[i] / 4) & 0xF];
    }
}

void BattleMenuResetSelectorCursor(void) {
    D_800F3468 = 0;
    D_800F5760 = 10;
}

void func_800E58CC(void) {
    u32* data = (u32*)0x801B0000;
    s32 i;

    for (i = 0; i < 3; i++) {
        D_800F5778[D_80163604 * 3 + i] = data[D_80163600 * 21 + i * 7 + D_80163604];
    }
}

u8 BattleMenuGetActivePartyByte(void) { return D_800F381C[D_80163604]; }

static s32 BattleAbsS32(s32 arg0) { return arg0 < 0 ? -arg0 : arg0; }

// Draws D_80163604 + 1 icon reels, steps them, and stops the current one on circle.
void func_800E5978(void) {
    RECT rect;
    s32 i;
    s32 j;
    s32 count;
    s32 x;
    s32 y;
    s32 icon;
    s32 u;
    s32 v;
    s32 points;

    switch (D_800F57D4) {
    case 0:
        Savemap.memory_bank_1[0x74] = D_80163604 + 1;
        SysMenuDrawString(0x10, 8, D_800F346C, 7);
        SysMenuDrawString(0x2E, 0x1C, D_800F3478, 7);
        points = Savemap.memory_bank_1[0x70] + (Savemap.memory_bank_1[0x71] << 8) +
                 (Savemap.memory_bank_1[0x72] << 16) + (Savemap.memory_bank_1[0x73] << 24);
        SysMenuDrawString(0xB0, 0xC, D_800F3490, 5);
        SysMenuDrawDigitsWithoutLeadingZeroes(0xF0, 0x1C, points, 10, 7);
        break;
    case 1:
        count = D_80163604 + 1;
        x = 0xA0 - count * 16;
        SysMenuDrawReelShade(x, 3, count * 32, 0x32);
        for (i = 0; i < count; i++) {
            for (j = 0; j < 4; j++) {
                icon = (s32)D_800F5778[i * 3 + BattleAbsS32((j - 1 - D_800F3808[i] / 8) % 3)] >> 24;
                u = icon % 5;
                v = icon / 5;
                u *= 32;
                v *= 32;
                y = j * 32 - 0x34 + (D_800F3808[i] & 7) * 4;
                SetSprt(g_PolyPtr.sprt);
                SetShadeTex(g_PolyPtr.sprt, 1);
                g_PolyPtr.sprt->x0 = x + i * 32;
                g_PolyPtr.sprt->y0 = y;
                g_PolyPtr.sprt->u0 = u;
                g_PolyPtr.sprt->v0 = v;
                g_PolyPtr.sprt->w = 0x20;
                g_PolyPtr.sprt->h = 0x20;
                g_PolyPtr.sprt->clut = GetClut(0x120, D_800F3450[icon] + 0x1E0);
                AddPrim(g_CurrentOT, g_PolyPtr.sprt++);
            }
        }
        rect.x = 0;
        rect.y = 0;
        rect.w = 0x100;
        rect.h = 0x100;
        // The original passes RECT by value: its first word supplies a null texture window.
        // Wider pointers require an explicit null instead of the packed RECT argument.
        if (sizeof(void*) == sizeof(s32)) {
            ((void (*)(s32, s32, s32, RECT))SysMenuSetDrawMode)(0, 1, 0x58, rect);
        } else {
            SysMenuSetDrawMode(0, 1, 0x58, NULL);
        }
        func_800D9BF4(0x1C);
        for (i = 0; i < count; i++) {
            if (D_800F381C[i] == 0) {
                D_800F3808[i]++;
            } else if (D_800F3808[i] & 7) {
                D_800F3808[i]++;
            }
        }
        if (D_800F5760 != 0) {
            D_800F5760--;
        }
        if ((g_Pad0KeysPressed & PAD_CIRCLE) && D_800F5760 == 0 && !g_SavemapBusy) {
            D_800F381C[D_80163604] = 1;
            func_800BB9FC(0x1E3);
        }
        break;
    case 2:
        SysMenuDrawString(0xA0 - SysGetSingleStringWidth(D_800F34A6) / 2, 0x16, D_800F34A6, D_800F1998 & 7);
        break;
    case 3:
        SysMenuDrawString(0x89, 0x1C, D_800F34E8[0], 7);
        SysMenuDrawString(
            0x55, 0xC,
            D_800F34E8[((s32)D_800F5778[D_80163604 * 3 + BattleAbsS32((1 - D_800F3808[D_80163604] / 8) % 3)] >> 24) +
                       1],
            D_800F1998 & 7);
        break;
    case 5:
        SysMenuDrawString(0xA0 - SysGetSingleStringWidth(D_800F34BC) / 2, 0xC, D_800F34BC, D_800F1998 & 7);
        break;
    }
}

// BUG: ret is not initialized
static s32 BattleMenuGetLastActivePartyId() {
    s32 i;
    s32 ret;

    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] != 0xFF) {
            ret = Savemap.partyID[i];
        }
    }
    return ret;
}

// BUG: ret is not initialized
static s32 BattleMenuGetLastActivePartyIndex(void) {
    s32 i;
    s32 ret;

    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] != 0xFF) {
            ret = i;
        }
    }

    return ret;
}

s32 BattleMenuIsMateriaColorBanned(u32 arg0, s32 arg1) {
    s32 ret;

    ret = 0;
    switch (arg0) {
    case 0:
        if (arg1 == 4) {
            ret = 1;
        }
        break;
    case 1:
        if (arg1 == 10) {
            ret = 1;
        }
        break;
    case 2:
        if (arg1 == 5) {
            ret = 1;
        }
        break;
    case 3:
        if (arg1 == 9) {
            ret = 1;
        }
        break;
    case 4:
        if (arg1 == 8) {
            ret = 1;
        }
        break;
    case 5:
        ret = 1;
        break;
    }
    return ret;
}

void BattleMenuStripRestrictedMateria(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (Savemap.party[arg0].materia_weapon[i] != -1 &&
            BattleMenuIsMateriaColorBanned(arg1, SysMenuGetMateriaColorByType(Savemap.party[arg0].materia_weapon[i])) !=
                0) {
            Savemap.party[arg0].materia_weapon[i] = -1;
        }
        if (Savemap.party[arg0].materia_armor[i] != -1 &&
            BattleMenuIsMateriaColorBanned(arg1, SysMenuGetMateriaColorByType(Savemap.party[arg0].materia_armor[i])) !=
                0) {
            Savemap.party[arg0].materia_armor[i] = -1;
        }
    }
}

void func_800E60F8(void) {
    s32 reel;
    s32 points;
    s32 icon;
    s32 character;
    s32 slot;
    s32 i;
    u8* pointsBytes;
    u8* endBytes;
    u8* secondByte;
    u8* thirdByte;
    u8* highByte;

    reel = D_80163604 - 1;
    pointsBytes = Savemap.memory_bank_1;
    pointsBytes += 0x70;
    // Derive the byte cursors from the end of the four-byte points value.
    // This keeps the accesses register-relative with the original compiler.
    endBytes = pointsBytes;
    endBytes += 4;
    secondByte = endBytes;
    secondByte -= 3;
    thirdByte = secondByte;
    ++thirdByte;
    highByte = thirdByte;
    ++highByte;
    points = pointsBytes[0] + (*secondByte << 8) + (*thirdByte << 16) + (*highByte << 24);
    points += D_800F5778[reel * 3 + BattleAbsS32((1 - D_800F3808[reel] / 8) % 3)] & 0xFFFFFF;
    *secondByte = points >> 8;
    *thirdByte = points >> 16;
    pointsBytes[0] = points;
    *highByte = points >> 24;
    icon = (s32)D_800F5778[reel * 3 + BattleAbsS32((1 - D_800F3808[reel] / 8) % 3)] >> 24;
    character = BattleMenuGetLastActivePartyId();
    slot = BattleMenuGetLastActivePartyIndex();
    g_BattleStartFXFlags = 0;
    switch (icon) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        BattleMenuStripRestrictedMateria(character, icon);
        D_800F90B4[slot].table00.column = 0;
        D_800F90B4[slot].table00.row = 0;
        break;
    case 6:
        Savemap.party[character].accessory = 0xFF;
        break;
    case 10:
        Savemap.party[character].dexterity >>= 1;
        break;
    case 15:
        Savemap.party[character].curHP -= SysGetHoursFromSeconds(Savemap.time) * 30;
        break;
    case 16:
        Savemap.party[character].level -= 5;
        break;
    case 17:
        Savemap.party[character].level -= 10;
        break;
    case 18:
        Savemap.party[character].hp_base >>= 1;
        break;
    case 19:
        Savemap.party[character].mp_base >>= 1;
        break;
    case 20:
        Savemap.party[character].hp_base >>= 1;
        Savemap.party[character].mp_base >>= 1;
        break;
    case 21:
        Savemap.party[character].curMP = 0;
        break;
    case 23:
        g_BattleStartFXFlags |= 0x10;
        break;
    case 12:
        g_BattleStartFXFlags |= 2;
        break;
    case 13:
        g_BattleStartFXFlags |= 4;
        break;
    case 14:
        g_BattleStartFXFlags |= 8;
        break;
    }
    if (Savemap.party[character].level >= 101 || Savemap.party[character].level == 0) {
        Savemap.party[character].level = 1;
    }
    if (Savemap.party[character].curHP >= 10000 || Savemap.party[character].curHP == 0) {
        Savemap.party[character].curHP = 1;
    }
    SysInitPlayerStatFromEquip(slot);
    SysInitPlayerStatFromMateria((u8)slot);
    for (i = 0; i < D_80163604; i++) {
        icon = (s32)D_800F5778[i * 3 + BattleAbsS32((1 - D_800F3808[i] / 8) % 3)] >> 24;
        switch (icon) {
        case 7:
            g_BattleStartFXFlags |= 0x20;
            break;
        case 8:
            g_ActiveCharacters[slot].physDefence >>= 1;
            break;
        case 9:
            g_ActiveCharacters[slot].physAttack >>= 1;
            break;
        case 11:
            g_ActiveCharacters[slot].weapon.attackPercent >>= 1;
            break;
        }
    }
    D_801516A4[slot] = g_ActiveCharacters[slot].hp << 8;
    D_801516CC[slot] = g_ActiveCharacters[slot].mp << 8;
    D_800F90B4[slot].table00.column = 0;
    D_800F90B4[slot].table00.row = 0;
}

s32 BattleMenuGetStringWidth(void) { return SysGetSingleStringWidth(D_800F384A); }

void BattleMenuDrawItemDescription(void) {
    SysMenuDrawString(0x10, 8, &D_800F3828[0], 7);
    SysMenuDrawString(0x2C, 0x1C, &D_800F3828[0x22], 7);
    SysMenuDrawString(BattleMenuGetStringWidth() + 0x4C, 0x1C, &D_800F3828[0x44], 7);
}

void BattleMenuSetTargetMask(void) {
    switch (D_800F38A5) {
    case 0:
        D_801516F8 = g_BattleData.unk150;
        break;
    case 1:
        D_801516F8 = g_BattleData.unk152;
        break;
    }
}

void func_800E6904(s32 arg0) {
    s32 i;

    if (D_801516F8 != 0) {
        switch (arg0 & 3) {
        case 0:
            if (D_800F38A7 < 4 && (D_801516F8 & 0xF)) {
            allies:
                for (i = 0; i < 20; i++) {
                    D_800F38A7 = (D_800F38A7 + 1) & 3;
                    if ((D_801516F8 >> D_800F38A7) & 1) {
                        break;
                    }
                }
            } else {
                for (i = 0; i < 20; i++) {
                    D_800F38A7++;
                    if (D_800F38A7 >= 12) {
                        D_800F38A7 = 4;
                    }
                    if ((D_801516F8 >> D_800F38A7) & 1) {
                        break;
                    }
                }
                if (!((D_801516F8 >> D_800F38A7) & 1)) {
                    goto allies;
                }
            }
            break;
        case 1:
            if (D_801516F8 & 0xF) {
                for (i = 0; i < 20; i++) {
                    D_800F38A7 = (D_800F38A7 + 1) & 3;
                    if ((D_801516F8 >> D_800F38A7) & 1) {
                        break;
                    }
                }
            }
            break;
        case 2:
            if (D_801516F8 & ~0xF) {
                for (i = 0; i < 20; i++) {
                    D_800F38A7++;
                    if (D_800F38A7 >= 12) {
                        D_800F38A7 = 4;
                    }
                    if ((D_801516F8 >> D_800F38A7) & 1) {
                        break;
                    }
                }
            }
            break;
        }
        D_800F38A9 = D_800F38A8 = D_800F38A7;
    }
}

// BUG function can return undefined value
static s32 BattleMenuFindTargetCharacterIndex(void) {
    s32 i;

    for (i = 0; i < NUM_ZONES; i++) {
        if ((1 << D_800F38A7) & D_801516F8 & g_BattleData.unitZoneMask[i]) {
            return i;
        }
    }
}

void func_800E6B94(void) {
    s32 state;

    state = BattleGetStatusFlashState(1);
    BattleMenuSetTargetMask();
    if (D_800F38A2 & 4) {
        if (!(D_800F38A2 & 0x40)) {
            if (state == 2) {
                if (D_800F38A2 & 2) {
                    D_800F38A6 = 2;
                    D_800F38A7 = 4;
                } else {
                    D_800F38A6 = 1;
                    D_800F38A7 = D_800F38A0;
                }
            } else {
                if (D_800F38A2 & 2) {
                    D_800F38A6 = 1;
                    D_800F38A7 = 0;
                } else {
                    D_800F38A6 = 2;
                    D_800F38A7 = 4;
                }
            }
            D_80151698 = BattleMenuFindTargetCharacterIndex();
            D_800F38A6 |= 4;
        } else {
            D_800F38A6 = 4;
        }
    } else if (D_800F38A2 & 2) {
        if (state == 2) {
            if (D_800F38A2 & 0x10) {
                D_800F38A6 = 2;
            } else {
                D_800F38A6 = 0;
            }
            D_800F38A7 = 4;
        } else {
            if (D_800F38A2 & 0x10) {
                D_800F38A6 = 1;
            } else {
                D_800F38A6 = 0;
            }
            D_800F38A7 = 0;
        }
    } else {
        if (state == 2) {
            if (D_800F38A2 & 0x10) {
                D_800F38A6 = 1;
            } else {
                D_800F38A6 = 0;
            }
            D_800F38A7 = D_800F38A0;
        } else {
            if (D_800F38A2 & 0x10) {
                D_800F38A6 = 2;
            } else {
                D_800F38A6 = 0;
            }
            D_800F38A7 = D_80158CFC;
        }
    }
    if (!((D_801516F8 >> D_800F38A7) & 1)) {
        func_800E6904(D_800F38A6);
        D_80151698 = BattleMenuFindTargetCharacterIndex();
    }
    D_800F38A9 = D_800F38A8 = D_800F38A7;
}

// Picks the next target in a direction: arg0 is the current actor, arg1 limits
// the search to one side (1: the party, 2: the enemies), arg2 is the direction.
// Returns the nearest candidate, or arg0 when there is none.
s16 func_800E6DCC(s16 arg0, s16 arg1, s16 arg2) {
    s16 ids[12];
    s16 xs[12];
    s16 ys[12];
    s16 count;
    s16 i;
    s16 x0;
    s16 y0;
    s16 x;
    s16 y;
    s16 ok;
    s16 dist;
    s16 bestDist;
    s16 best;

    count = 0;
    x0 = g_modelScreenPos[arg0].prevX;
    y0 = g_modelScreenPos[arg0].prevY;
    for (i = 0; i < 12; i++) {
        if (i == arg0) {
            continue;
        }
        if (arg1 == 1 && i >= 3) {
            continue;
        }
        if (arg1 == 2 && i < 3) {
            continue;
        }
        if (!((D_801516F8 >> i) & 1)) {
            continue;
        }
        x = g_modelScreenPos[i].prevX;
        y = g_modelScreenPos[i].prevY;
        switch (arg2) {
        case 0:
            ok = abs(x0 - x) <= abs(y0 - y) && y0 >= y;
            break;
        case 4:
            ok = abs(x0 - x) <= abs(y0 - y) && y >= y0;
            break;
        case 2:
            ok = abs(x0 - x) >= abs(y0 - y) && x >= x0;
            break;
        case 6:
            ok = abs(x0 - x) >= abs(y0 - y) && x0 >= x;
            break;
        case 1:
            ok = y0 >= y && x >= x0;
            break;
        case 7:
            ok = y0 >= y && x0 >= x;
            break;
        case 3:
            ok = y >= y0 && x >= x0;
            break;
        case 5:
            ok = y >= y0 && x0 >= x;
            break;
        }
        if (ok) {
            ids[count] = i;
            xs[count] = x;
            ys[count] = y;
            count++;
        }
    }
    if (count == 0) {
        return arg0;
    }
    bestDist = 0x7D00;
    for (i = 0; i < count; i++) {
        dist = (abs(x0 - xs[i]) + abs(y0 - ys[i])) >> 1;
        if (dist < bestDist) {
            bestDist = dist;
            best = ids[i];
        }
    }
    return best;
}

// Target selection input. Left and right move a group cursor (5: the party
// side, 6: the enemy side) between zones; the d-pad moves a single cursor;
// L1 or R1 toggles between one target and a group when the command allows it.
void func_800E7170(void) {
    s32 dir;
    s32 i;
    u16 mask;
    s32 dpad;

    dpad = g_Pad0KeysRepeat >> 12;
    switch (D_800F38A6) {
    case 5:
        if ((g_Pad0KeysRepeat & PAD_RIGHT) || (g_Pad0KeysRepeat & PAD_LEFT)) {
            func_800BB9B8(1);
            switch (g_BattleData.activeEncounter.setup.type) {
            case SETUP_SIDE_ATTACK:
            case SETUP_PINCER_2:
            case SETUP_SIDE_ATTACK_2:
            case SETUP_SIDE_ATTACK_3:
                if (!(D_800F38A2 & 0x10)) {
                    if (D_800F38A2 & 1) {
                        if (g_Pad0KeysRepeat & PAD_RIGHT) {
                            if (D_80151698 == 0) {
                                if (D_801516F8 & g_BattleData.unitZoneMask[2]) {
                                    D_80151698 = 2;
                                }
                            } else if (D_801516F8 & g_BattleData.unitZoneMask[1]) {
                                D_800F38A6 = 6;
                                D_80151698 = 1;
                            }
                        } else if (g_Pad0KeysRepeat & PAD_LEFT) {
                            if (D_80151698 != 0) {
                                if (D_801516F8 & g_BattleData.unitZoneMask[0]) {
                                    D_80151698 = 0;
                                }
                            } else if (D_801516F8 & g_BattleData.unitZoneMask[1]) {
                                D_80151698 = 1;
                                D_800F38A6 = 6;
                            }
                        }
                    }
                } else if (D_800F38A2 & 1) {
                    if (D_80151698 == 0) {
                        if (D_801516F8 & g_BattleData.unitZoneMask[2]) {
                            D_80151698 = 2;
                        }
                    } else {
                        if (D_801516F8 & g_BattleData.unitZoneMask[0]) {
                            D_80151698 = 0;
                        }
                    }
                }
                break;
            case SETUP_PINCER:
                if (!(D_800F38A2 & 0x10) && (D_800F38A2 & 1)) {
                    if (g_Pad0KeysRepeat & PAD_LEFT) {
                        if (D_801516F8 & g_BattleData.unitZoneMask[0]) {
                            D_800F38A6 = 6;
                            D_80151698 = 0;
                        }
                    } else if (g_Pad0KeysRepeat & PAD_RIGHT) {
                        if (D_801516F8 & g_BattleData.unitZoneMask[2]) {
                            D_800F38A6 = 6;
                            D_80151698 = 2;
                        }
                    }
                }
                break;
            default:
                if (!(D_800F38A2 & 0x10) && (D_800F38A2 & 1)) {
                    D_800F38A6 = 6;
                }
                break;
            }
        }
        break;
    case 6:
        if ((g_Pad0KeysRepeat & PAD_RIGHT) || (g_Pad0KeysRepeat & PAD_LEFT)) {
            func_800BB9B8(1);
            switch (g_BattleData.activeEncounter.setup.type) {
            case SETUP_SIDE_ATTACK:
            case SETUP_PINCER_2:
            case SETUP_SIDE_ATTACK_2:
            case SETUP_SIDE_ATTACK_3:
                if (!(D_800F38A2 & 0x10) && (D_800F38A2 & 1)) {
                    if (g_Pad0KeysRepeat & PAD_RIGHT) {
                        if (D_801516F8 & g_BattleData.unitZoneMask[0]) {
                            D_800F38A6 = 5;
                            D_80151698 = 0;
                        }
                    } else if (g_Pad0KeysRepeat & PAD_LEFT) {
                        if (D_801516F8 & g_BattleData.unitZoneMask[2]) {
                            D_800F38A6 = 5;
                            D_80151698 = 2;
                        }
                    }
                }
                break;
            case SETUP_PINCER:
                if (!(D_800F38A2 & 0x10)) {
                    if (D_800F38A2 & 1) {
                        if (g_Pad0KeysRepeat & PAD_LEFT) {
                            if (D_80151698 == 0) {
                                if (D_801516F8 & g_BattleData.unitZoneMask[2]) {
                                    D_80151698 = 2;
                                }
                            } else if (D_801516F8 & g_BattleData.unitZoneMask[1]) {
                                D_80151698 = 1;
                                D_800F38A6 = 5;
                            }
                        } else if (g_Pad0KeysRepeat & PAD_RIGHT) {
                            if (D_80151698 != 0) {
                                if (D_801516F8 & g_BattleData.unitZoneMask[0]) {
                                    D_80151698 = 0;
                                }
                            } else if (D_801516F8 & g_BattleData.unitZoneMask[1]) {
                                D_80151698 = 1;
                                D_800F38A6 = 5;
                            }
                        }
                    }
                } else if (D_800F38A2 & 1) {
                    if (D_80151698 == 0) {
                        if (D_801516F8 & g_BattleData.unitZoneMask[2]) {
                            D_80151698 = 2;
                        }
                    } else {
                        if (D_801516F8 & g_BattleData.unitZoneMask[0]) {
                            D_80151698 = 0;
                        }
                    }
                }
                break;
            default:
                if (!(D_800F38A2 & 0x10) && (D_800F38A2 & 1)) {
                    D_800F38A6 = 5;
                }
                break;
            }
        }
        break;
    }

    switch (D_800F38A6) {
    case 0:
    case 1:
    case 2:
        if (!((D_801516F8 >> D_800F38A7) & 1)) {
            func_800E6904(D_800F38A6);
        } else if (dpad) {
            func_800BB9B8(1);
            switch (dpad) {
            case PAD_UP >> 12:
                dir = 0;
                break;
            case PAD_DOWN >> 12:
                dir = 4;
                break;
            case PAD_RIGHT >> 12:
                dir = 2;
                break;
            case PAD_LEFT >> 12:
                dir = 6;
                break;
            case (PAD_UP | PAD_RIGHT) >> 12:
                dir = 1;
                break;
            case (PAD_UP | PAD_LEFT) >> 12:
                dir = 7;
                break;
            case (PAD_DOWN | PAD_RIGHT) >> 12:
                dir = 3;
                break;
            case (PAD_DOWN | PAD_LEFT) >> 12:
                dir = 5;
                break;
            }
            if (D_800F38A2 & 1) {
                D_800F38A7 = func_800E6DCC(D_800F38A7, D_800F38A6, dir);
            }
        }
        D_800F38A9 = D_800F38A7;
        break;
    case 3:
        break;
    case 4:
        if (D_801516F8 != 0) {
            for (i = 0; i < 20; i++) {
                D_800F38A8 = (u8)(D_800F38A8 + 1) % 12;
                if ((D_801516F8 >> D_800F38A8) & 1) {
                    break;
                }
            }
            D_800F38A9 = D_800F38A8;
            BattleMenuFindTargetCharacterIndex();
        }
        break;
    case 5:
        mask = D_801516F8;
        switch (g_BattleData.activeEncounter.setup.type) {
        case SETUP_SIDE_ATTACK:
        case SETUP_PINCER:
        case SETUP_PINCER_2:
        case SETUP_SIDE_ATTACK_2:
        case SETUP_SIDE_ATTACK_3:
            mask &= g_BattleData.unitZoneMask[D_80151698];
            break;
        }
        if (mask & 0xF) {
            for (i = 0; i < 20; i++) {
                D_800F38A8 = (D_800F38A8 + 1) & 3;
                if ((mask >> D_800F38A8) & 1) {
                    break;
                }
            }
            D_800F38A9 = D_800F38A8;
            BattleMenuFindTargetCharacterIndex();
        }
        break;
    case 6:
        mask = D_801516F8;
        switch (g_BattleData.activeEncounter.setup.type) {
        case SETUP_SIDE_ATTACK:
        case SETUP_PINCER:
        case SETUP_PINCER_2:
        case SETUP_SIDE_ATTACK_2:
        case SETUP_SIDE_ATTACK_3:
            mask &= g_BattleData.unitZoneMask[D_80151698];
            break;
        }
        if (mask & ~0xF) {
            for (i = 0; i < 20; i++) {
                D_800F38A8++;
                if (D_800F38A8 >= 12) {
                    D_800F38A8 = 4;
                }
                if ((mask >> D_800F38A8) & 1) {
                    break;
                }
            }
            D_800F38A9 = D_800F38A8;
            BattleMenuFindTargetCharacterIndex();
        }
        break;
    case 7:
    case 8:
        break;
    }

    if ((g_Pad0KeysRepeat & (PAD_L1 | PAD_R1)) && (D_800F38A2 & 8) && (D_800F38A2 & 1) && !(D_800F38A2 & 0x40)) {
        func_800BB9B8(1);
        if (D_800F38A6 & 4) {
            D_800F38A6 &= ~4;
            if (!(D_800F38A2 & 0x10)) {
                D_800F38A6 = 0;
            }
        } else {
            D_800F38A6 |= 4;
            if (D_800F38A6 == 4) {
                if (D_800F38A9 < 4) {
                    D_800F38A6 = 5;
                } else {
                    D_800F38A6 = 6;
                }
            }
            D_80151698 = BattleMenuFindTargetCharacterIndex();
        }
    }
}
