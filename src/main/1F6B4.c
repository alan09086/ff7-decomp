//! PSYQ=3.3 CC1=2.7.2 G=8 COMM=true
#include "game.h"
#include "main_private.h"

#ifdef PLATFORM_PSYZ
// src/pc/main.c: with FF7_TRACE the native build logs the name entry cursor
// while NAMEMENU_Main runs (the walker confirms a name by it)
void NativeTraceNameMenu(s32 on);
#define TRACE_NAME_MENU(on) NativeTraceNameMenu(on)
#else
#define TRACE_NAME_MENU(on)
#endif

s32 D_80062DCC = 0x00000000;
s32 D_80062DD0 = 0x00000000;
s32 D_80062DD4 = 0x00000000;
s16 g_RewardMenuState = 0x0000;
u8 D_80062DDA = 0x00;
u8 D_80062DDB = 0x00;
u8 D_80062DDC = 0x02;
static s8 _D_80062DDD = 0x00;
static s8 _D_80062DDE = 0x00;
static s8 _D_80062DDF = 0x00;
s32 D_80062DE0 = 0x00000000;
u8 D_80062DE4 = 0x00;
u8 D_80062DE5 = 0x00;
s16 D_80062DE6 = 0x00B4;
s16 D_80062DE8 = 0x0068;
s16 D_80062DEA = 0x0000;
u32 D_80062DEC = 0x801D0000;
s32 D_80062DF0 = 0x00000084;
s32 D_80062DF4 = 0xFFFFFFFF;
s32 g_PartyMenuListState = 0x00000001;

// clang-format off
MainMenuColorLabels g_Labels = {
    {0x69, 0x99, 0x53, 0xFF}, // not sure if these are actually colors or is it a JP unused string
    {
        _SL(12, "Item"),
        _SL(12, "Magic"),
        _SL(12, "Materia"),
        _SL(12, "Equip"),
        _SL(12, "Status"),
        _SL(12, "Order"),
        _SL(12, "Limit"),
        _SL(12, "Config"),
        _SL(12, "PHS"),
        _SL(12, "Save"),
        _SL(12, "Uso"),
        _SL(12, "Beginner"),
        _SL(12, "Uso"),
        _SL(12, "Uso"),
        _SL(12, "Time"),
        _SL(12, "Gil"),
        _SL(12, "next level"),
        _SL(12, "Limit level"),
        _SL(12, "Tutorial"),
        _SL(12, "Under"),
        _SL(12, "LEVEL UP"),
        _SL(12, "Fury"),
        _SL(12, "Sadness"),
    },
};
// clang-format on

// kernel tables that hold equipment and materia records
static void* D_8004935C[5] = {
    D_800722CC, g_WeaponTable, g_ArmorTable, g_AccessoryTable, g_MateriaData,
};

static s32 D_80049370[5] = {0xE00, 0x1600, 0x480, 0x200, 0x7D0};
static u8 D_80049384[12] = {
    0x70, 0x00, 0xB0, // RGB for something
    0x70, 0x00, 0x80, // RGB for something
    0x70, 0x00, 0x50, // RGB for something
    0x70, 0x00, 0x20, // RGB for something
};
static u8 D_80049390[3][8] = {
    {0xBB, 0xC3, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0xC0, 0xC3, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0xBF, 0xC9, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00},
};

s32 g_RewardMenuHasEarnedItems;
u_long* g_CurrentMenuOrderingTable;
s16 D_80062EA8;
s16 D_80062EAC;
s16 D_80062EB0;
u8 D_80062EB4;
u8* D_80062EB8;
u8 D_80062EBC;
u8 D_80062EC0;
u8 D_80062EC4;
u8 D_80062EC8;
s32 D_80062ECC;

s32 g_PartyMenuPreviousMenuId;       // %gp_rel
s32 g_PartyMenuListTransitionFactor; // %gp_rel
s32 g_MenuRenderBufferIndex;         // %gp_rel
u16 D_80062F4C;                      // %gp_rel
u16 g_MenuLocationFlags;             // %gp_rel
s32 D_80062F64;                      // %gp_rel
s32 D_80062F90;                      // %gp_rel
s32 g_PartyMenuSelectedMenuId;       // %gp_rel
s32 D_80062FC0;                      // %gp_rel
u8 D_80062FEC;                       // %gp_rel
u8 D_80062F98;                       // %gp_rel
s16 D_80062FF4;                      // %gp_rel
u8 D_80063024;                       // %gp_rel
s16 D_80063018;                      // %gp_rel
s32 D_80062F6C;                      // %gp_rel
s32 D_80062F80;                      // %gp_rel
s32 D_8006301C;                      // %gp_rel

typedef struct {
    /* 0x0 */ u8 level;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 unk2;
    /* 0x3 */ u8 unk3;
    /* 0x4 */ u8 unk4;
    /* 0x5 */ u8 unk5;
} Unk80069830; // size: 0x6

extern Unk80069830 D_80069830[3];
s32 func_80015668(s32 arg0);

void func_800212A8(void);
void func_80021F58(void);
void func_80022FE0(void);
void func_80026090(void);

extern void* D_800493A8[];
extern void (*D_800493FC[])(s32 frame);
extern OT_TYPE D_80069844[2][20];
// EXP, AP and gil won in the last battle (BattleResults in batres.c); [2] is the gil.
extern s32 D_8009D7D8[];
extern u8 D_80049450[];
extern u8 D_8004945C[];
extern u8 D_8004948C[][3];
// Savemap.time and Savemap.game_timer_fraction are aliases of the save map.
#ifndef PLATFORM_PSYZ
extern u32 D_8009D264;
extern u32 D_8009D26C;
#else
// Native code reads the fields of the host Savemap object.
#define D_8009D264 Savemap.time
#define D_8009D26C Savemap.game_timer_fraction
#endif
extern u8 D_80049470[]; // cursor rows of the reward menu, see ovl.c
void TutorialInit(u8* tutorial);

void SysMenuDrawTexturedRect(s16 x, s16 y, u8 u, u8 v, s16 w, s16 h, s16 clutY, s16 semiTrans);

void SysMenuDrawHpMpBar(MenuHpMpBar* bar);

u8 SysMenuIsWindowActive(void) { return D_80062DDB; }

void SysMenuRequestAddWindow(u8* text, s8 palette) {
    D_80062DDB = 1;
    D_80062DDC = palette;
    D_80062DE0 = 0x28;
    D_80062EB8 = text;
    D_80062DE5 = 1;
}

void SysMenuSetPosAddWindow(s16 enabled, s16 x, s16 y) {
    D_80062DE4 = enabled;
    if (enabled) {
        D_80062DE6 = x;
        D_80062DE8 = y;
    } else {
        D_80062DDB = 0;
    }
}

void SysMenuDrawAddWindow(void) {
    MenuRect rect;
    s32 x;
    s32 y;
    s32 textWidth;
    s32 w;
    u32 h;

    if (D_80062DDB == 0) {
        return;
    }
    textWidth = SysGetSingleStringWidth(D_80062EB8);
    switch (D_80062DDB) {
    case 1:
        w = textWidth / 3 * D_80062DE5;
        h = D_80062DE5 * 8;
        if (D_80062DE4 == 0) {
            x = 180;
            y = 104;
            SysMenuSetWindowRect(&rect, x - w / 2, y - h / 2, w, h);
        } else {
            x = D_80062DE6;
            y = D_80062DE8;
            SysMenuSetWindowRect(&rect, x + (textWidth + 16) / 2 - w / 2, y + 12 - h / 2, w, h);
        }
        D_80062DE5++;
        if (D_80062DE5 == 3) {
            D_80062DE5 = 2;
            D_80062DDB = 2;
        }
        break;
    case 2:
        if (D_80062DE4 == 0) {
            x = 180;
            SysMenuDrawString(x - textWidth / 2, 98, D_80062EB8, D_80062DDC);
            SysMenuSetWindowRect(&rect, x - textWidth / 2 - 8, 92, textWidth + 16, 24);
        } else {
            x = D_80062DE6;
            y = D_80062DE8;
            SysMenuDrawString(x + 8, y + 6, D_80062EB8, D_80062DDC);
            SysMenuSetWindowRect(&rect, x, y, textWidth + 16, 24);
        }
        if (D_80062DE0 != 0) {
            D_80062DE0--;
        }
        if (D_80062DE0 < 20 && SystemCdromReadChain() == 0) {
            if ((D_80062DE4 == 0 && D_80062DE0 == 0) || InputReadPad0Raw() != 0) {
                D_80062DDB = 3;
            }
        }
        break;
    case 3:
        w = textWidth / 3 * D_80062DE5;
        h = D_80062DE5 * 8;
        if (D_80062DE4 == 0) {
            x = 180;
            y = 104;
            SysMenuSetWindowRect(&rect, x - w / 2, y - h / 2, w, h);
        } else {
            x = D_80062DE6;
            y = D_80062DE8;
            SysMenuSetWindowRect(&rect, x + (textWidth + 16) / 2 - w / 2, y + 12 - h / 2, w, h);
        }
        D_80062DE5--;
        if (D_80062DE5 == 0) {
            D_80062DDB = 0;
        }
        break;
    }
    SysMenuStoreWindowColor();
    MENU_SetWindowColors(D_80049384);
    SysMenuDrawWindow(&rect);
    SysMenuRestoreWindowColor();
}

static void SysMenuSound(u16 arg0) {
    g_AkaoCmd.opcode = AKAO_PLAY_MENU_SOUND;
    g_AkaoCmd.params[0] = arg0;
    g_AkaoCmd.params[1] = arg0;
    AkaoExec();
}

static void func_8001FA68(u16 arg0) {
    g_AkaoCmd.opcode = 0x28;
    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
    g_AkaoCmd.params[1] = arg0;
    AkaoExec();
}

static void func_8001FAAC(u16 arg0) {
    g_AkaoCmd.opcode = AKAO_PLAY_SLOT1;
    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
    g_AkaoCmd.params[1] = arg0;
    AkaoExec();
}

static void func_8001FAF0(void) {}

u16 SysMenuGetInventoryRestrictionMask(s32 itemId) {
    if (itemId < 0x80) {
        return D_800722CC[itemId].cameraMultiID;
    }
    if (itemId < 0x100) {
        return g_WeaponTable[itemId - 0x80].restrictionMask;
    }
    if (itemId < 0x120) {
        return g_ArmorTable[itemId - 0x100].restrictionMask;
    }
    return g_AccessoryTable[itemId - 0x120].restrictionMask;
}

s32 SysGetPlayerBaseAttackDefense(s32 partyIdx, s32 kind, s32 fallback) {
    s32 charId;

    charId = g_BattleCharIdToCharId[Savemap.partyID[partyIdx]];
    switch (kind) {
    case 0:
        fallback = g_WeaponTable[Savemap.party[g_BattleCharIdToCharId[charId]].weapon].attack;
        break;
    case 1:
        fallback = g_ArmorTable[Savemap.party[g_BattleCharIdToCharId[charId]].armor].defense;
        break;
    case 2:
        fallback = 0;
        break;
    case 3:
        fallback = 0;
        break;
    }
    return fallback;
}

void SysAddStats(s32 charId, s32 statId, u8 amount) {
    switch (statId) {
    case 0:
        g_ActiveCharacters[charId].strength += amount;
        break;
    case 1:
        g_ActiveCharacters[charId].vitality += amount;
        break;
    case 2:
        g_ActiveCharacters[charId].magic += amount;
        break;
    case 3:
        g_ActiveCharacters[charId].spirit += amount;
        break;
    case 4:
        g_ActiveCharacters[charId].dexterity += amount;
        break;
    case 5:
        g_ActiveCharacters[charId].luck += amount;
        break;
    }
}

void SysAddElementalDefense(s32 charId, s32 effect, u16 mask) {
    switch (effect) {
    case 0:
        g_ActiveCharacters[charId].absorbedElements |= mask;
        break;
    case 1:
        g_ActiveCharacters[charId].nullifiedElements |= mask;
        break;
    case 2:
        g_ActiveCharacters[charId].halvedElements |= mask;
        break;
    }
}

void SysAddAttackType(s32 charId, u16 element) { g_ActiveCharacters[charId].physicalAttackElements |= element; }

void SysAddStatusAttackBit(s32 charId, s32 statusId) {
    if (statusId < 0x41) {
        g_ActiveCharacters[charId].physicalAttackStatuses |= 1 << statusId;
    }
}

void SysAddStatusProtectBit(s32 charId, s32 statusId) {
    if (statusId < 0x41) {
        g_ActiveCharacters[charId].immuneStatuses |= 1 << statusId;
    }
}

void SysAddStatusProtect(s32 charId, s32 statusMask) { g_ActiveCharacters[charId].immuneStatuses |= statusMask; }

void SysInitPlayerStatFromEquip(s32 charId) {
    ArmorRecord* armor;
    AccessoryRecord* accessory;
    s32 battleCharId;
    s32 i;
    s32 strength;
    s32 dexterity;
    s32 vitality;
    s32 spirit;
    s32 magic;
    s32 luck;

    if (Savemap.partyID[charId] == 0xFF) {
        return;
    }

    battleCharId = g_BattleCharIdToCharId[Savemap.partyID[charId]];

    g_ActiveCharacters[charId].physicalAttackElements = 0;
    g_ActiveCharacters[charId].halvedElements = 0;
    g_ActiveCharacters[charId].nullifiedElements = 0;
    g_ActiveCharacters[charId].absorbedElements = 0;
    g_ActiveCharacters[charId].physicalAttackStatuses = 0;
    g_ActiveCharacters[charId].immuneStatuses = 0;
    g_ActiveCharacters[charId].weapon = g_WeaponTable[Savemap.party[battleCharId].weapon];
    g_ActiveCharacters[charId].hp = Savemap.party[battleCharId].curHP;
    g_ActiveCharacters[charId].mp = Savemap.party[battleCharId].curMP;
    g_ActiveCharacters[charId].baseHp = Savemap.party[battleCharId].hp_base;
    g_ActiveCharacters[charId].baseMp = Savemap.party[battleCharId].mp_base;
    g_ActiveCharacters[charId].strength = 0;
    g_ActiveCharacters[charId].dexterity = 0;
    g_ActiveCharacters[charId].vitality = 0;
    g_ActiveCharacters[charId].spirit = 0;
    g_ActiveCharacters[charId].magic = 0;
    g_ActiveCharacters[charId].luck = 0;

    for (i = 0; i < 4; i++) {
        SysAddStats(charId, g_ActiveCharacters[charId].weapon.statBonusId[i],
                    g_ActiveCharacters[charId].weapon.statBonusValue[i]);
    }
    SysAddAttackType(charId, g_ActiveCharacters[charId].weapon.attackElement);
    SysAddStatusAttackBit(charId, g_ActiveCharacters[charId].weapon.statusAttack);

    armor = SysGetArmorAddressById(Savemap.party[battleCharId].armor);
    for (i = 0; i < 4; i++) {
        SysAddStats(charId, armor->statBonusId[i], armor->statBonusValue[i]);
    }
    SysAddElementalDefense(charId, armor->elementalEffect, armor->elementalMask);
    SysAddStatusProtectBit(charId, armor->statusDefense);

    if (Savemap.party[battleCharId].accessory != 0xFF) {
        accessory = SysGetAccessoryAddressById(Savemap.party[battleCharId].accessory);
        for (i = 0; i < 2; i++) {
            SysAddStats(charId, accessory->statBonusId[i], accessory->statBonusValue[i]);
        }
        SysAddElementalDefense(charId, accessory->elementalStrength, *(u16*)accessory->elementMask);
        SysAddStatusProtect(charId, *(u32*)accessory->statusProtect);
    }

    strength = (Savemap.party[battleCharId].strength + Savemap.party[battleCharId].strength_bonus) +
               g_ActiveCharacters[charId].strength;
    dexterity = (Savemap.party[battleCharId].dexterity + Savemap.party[battleCharId].dexterity_bonus) +
                g_ActiveCharacters[charId].dexterity;
    vitality = (Savemap.party[battleCharId].vitality + Savemap.party[battleCharId].vitality_bonus) +
               g_ActiveCharacters[charId].vitality;
    spirit = (Savemap.party[battleCharId].spirit + Savemap.party[battleCharId].spirit_bonus) +
             g_ActiveCharacters[charId].spirit;
    magic = (Savemap.party[battleCharId].magic + Savemap.party[battleCharId].magic_bonus) +
            g_ActiveCharacters[charId].magic;
    luck =
        (Savemap.party[battleCharId].luck + Savemap.party[battleCharId].luck_bonus) + g_ActiveCharacters[charId].luck;

    if ((Savemap.party[battleCharId].accessory + 0x120) == 0x139) {
        // Curse Ring stat boost
        strength += 15;
        dexterity += 15;
        vitality += 15;
        spirit += 15;
        magic += 15;
        luck += 10;
    }

    if (strength > 255) {
        strength = 255;
    }
    if (dexterity > 255) {
        dexterity = 255;
    }
    if (vitality > 255) {
        vitality = 255;
    }
    if (spirit > 255) {
        spirit = 255;
    }
    if (magic > 255) {
        magic = 255;
    }
    if (luck > 255) {
        luck = 255;
    }

    g_ActiveCharacters[charId].strength = strength;
    g_ActiveCharacters[charId].dexterity = dexterity;
    g_ActiveCharacters[charId].vitality = vitality;
    g_ActiveCharacters[charId].spirit = spirit;
    g_ActiveCharacters[charId].magic = magic;
    g_ActiveCharacters[charId].luck = luck;
}

void SysMenuDrawCharNameLvHpMpBySaveCharId(s32 x, s32 y, s32 charId) {
    RECT tw;
    MenuHpMpBar bar;
    s32 hpColor;
    s32 mpColor;
    s32 isDead;

    bar.x = x + 18;
    bar.y = y + 31;
    bar.w = 60;
    bar.h = 1;
    bar.barValue = Savemap.party[charId].curHP;
    bar.fillValue = Savemap.party[charId].curHP;
    bar.max = Savemap.party[charId].hp_max;
    bar.barMode = 0;
    bar.r = 0;
    bar.g = 128;
    bar.b = 255;
    SysMenuDrawHpMpBar(&bar);
    bar.x = x + 18;
    bar.y = y + 41;
    bar.w = 60;
    bar.h = 1;
    bar.barValue = Savemap.party[charId].curMP;
    bar.fillValue = Savemap.party[charId].curMP;
    bar.max = Savemap.party[charId].mp_max;
    bar.barMode = 0;
    bar.r = 0;
    bar.g = 255;
    bar.b = 128;
    SysMenuDrawHpMpBar(&bar);
    hpColor = 6;
    isDead = Savemap.party[charId].curHP == 0;
    if (Savemap.party[charId].curHP > (u32)Savemap.party[charId].hp_max / 4) {
        hpColor = 7;
    }
    mpColor = 6;
    if ((u32)Savemap.party[charId].mp_max / 4 < Savemap.party[charId].curMP) {
        mpColor = 7;
    }
    if (Savemap.party[charId].status_flags & 0x10) {
        SysMenuDrawString(x + 36, y + 11, g_Labels.labels[LABEL_SADNESS], 3);
    }
    if (Savemap.party[charId].status_flags & 0x20) {
        SysMenuDrawString(x + 36, y + 11, g_Labels.labels[LABEL_FURY], 3);
    }
    SysMenuDrawString(x, y, Savemap.party[charId].name, isDead ? 2 : 7);
    SysMenuDraw8widthFont(x, y + 13, D_80049390[2], 5);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 18, y + 13, Savemap.party[charId].level, 2, isDead ? 2 : 7);
    SysMenuDraw8widthFont(x, y + 24, D_80049390[0], 5);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 18, y + 23, Savemap.party[charId].curHP, 4, !isDead ? hpColor : 2);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 50, y + 23, Savemap.party[charId].hp_max, 4, isDead ? 2 : 7);
    SysMenuDraw8widthFont(x, y + 34, D_80049390[1], 5);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 18, y + 33, Savemap.party[charId].curMP, 4, !isDead ? mpColor : 2);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 50, y + 33, Savemap.party[charId].mp_max, 4, isDead ? 2 : 7);
    SysMenuDrawTexturedRect(x + 46, y + 33, 0xD8, 0, 4, 8, 1, 0);
    SysMenuDrawTexturedRect(x + 46, y + 23, 0xD8, 0, 4, 8, 1, 0);
    tw.x = 0;
    tw.y = 0;
    tw.w = 256;
    tw.h = 256;
    SysMenuSetDrawMode(0, 1, 0x7F, &tw);
}

void SysMenuDrawCharNameLvHpMpByPartyId(s32 x, s32 y, s32 partyId) {
    RECT tw;
    MenuHpMpBar bar;
    s32 charId;
    s32 hpColor;
    s32 mpColor;
    s32 isDead;

    charId = g_BattleCharIdToCharId[Savemap.partyID[partyId]];
    bar.x = x + 18;
    bar.y = y + 31;
    bar.w = 60;
    bar.h = 1;
    bar.barValue = g_ActiveCharacters[partyId].hp;
    bar.fillValue = g_ActiveCharacters[partyId].hp;
    bar.max = g_ActiveCharacters[partyId].baseHp;
    bar.barMode = 0;
    bar.r = 0;
    bar.g = 128;
    bar.b = 255;
    SysMenuDrawHpMpBar(&bar);
    bar.x = x + 18;
    bar.y = y + 41;
    bar.w = 60;
    bar.h = 1;
    bar.barValue = g_ActiveCharacters[partyId].mp;
    bar.fillValue = g_ActiveCharacters[partyId].mp;
    bar.max = g_ActiveCharacters[partyId].baseMp;
    bar.barMode = 0;
    bar.r = 0;
    bar.g = 255;
    bar.b = 128;
    SysMenuDrawHpMpBar(&bar);
    isDead = g_ActiveCharacters[partyId].hp == 0;
    hpColor = g_ActiveCharacters[partyId].hp > g_ActiveCharacters[partyId].baseHp / 4 ? 7 : 6;
    mpColor = g_ActiveCharacters[partyId].baseMp / 4 < g_ActiveCharacters[partyId].mp ? 7 : 6;
    if (Savemap.party[charId].status_flags & 0x10) {
        SysMenuDrawString(x + 36, y + 11, g_Labels.labels[LABEL_SADNESS], 3);
    }
    if (Savemap.party[charId].status_flags & 0x20) {
        SysMenuDrawString(x + 36, y + 11, g_Labels.labels[LABEL_FURY], 3);
    }
    SysMenuDrawString(x, y, Savemap.party[charId].name, isDead ? 2 : 7);
    SysMenuDraw8widthFont(x, y + 13, D_80049390[2], 5);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 18, y + 13, Savemap.party[charId].level, 2, isDead ? 2 : 7);
    SysMenuDraw8widthFont(x, y + 24, D_80049390[0], 5);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 18, y + 23, g_ActiveCharacters[partyId].hp, 4, !isDead ? hpColor : 2);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 50, y + 23, g_ActiveCharacters[partyId].baseHp, 4, isDead ? 2 : 7);
    SysMenuDraw8widthFont(x, y + 34, D_80049390[1], 5);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 18, y + 33, g_ActiveCharacters[partyId].mp, 4, !isDead ? mpColor : 2);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 50, y + 33, g_ActiveCharacters[partyId].baseMp, 4, isDead ? 2 : 7);
    SysMenuDrawTexturedRect(x + 46, y + 33, 0xD8, 0, 4, 8, 1, 0);
    SysMenuDrawTexturedRect(x + 46, y + 23, 0xD8, 0, 4, 8, 1, 0);
    tw.x = 0;
    tw.y = 0;
    tw.w = 256;
    tw.h = 256;
    SysMenuSetDrawMode(0, 1, 0x7F, &tw);
}

void SysMenuCreateDrawenvDispenv(DRAWENV* drawEnv, DISPENV* dispEnv) {
    VSync(0);
    SetDefDrawEnv(drawEnv, 0, 0, 0x180, 0x1D8);
    drawEnv[0].dfe = 1;
    drawEnv[0].isbg = 1;
    PutDrawEnv(drawEnv);
    VSync(0);
    SetDefDrawEnv(drawEnv, 0, 8, 0x180, 0xE0);
    SetDefDrawEnv(&drawEnv[1], 0, 0xF0, 0x180, 0xE0);
    SetDefDispEnv(&dispEnv[0], 0, 0xE8, 0x16C, 0xF0);
    SetDefDispEnv(&dispEnv[1], 0, 0, 0x16C, 0xF0);
    drawEnv[1].isbg = 1;
    drawEnv[0].isbg = 1;
    drawEnv[1].dfe = 1;
    drawEnv[0].dfe = 1;
    drawEnv[1].dtd = 1;
    drawEnv[0].dtd = 1;
    drawEnv[0].r0 = 0;
    drawEnv[0].g0 = 0;
    drawEnv[0].b0 = 0;
    drawEnv[1].r0 = 0;
    drawEnv[1].g0 = 0;
    drawEnv[1].b0 = 0;
    drawEnv[0].tpage = drawEnv[1].tpage = GetGraphType() != 1 && GetGraphType() != 2 ? 0x3F : 0xAF;
    VSync(0);
    PutDispEnv(dispEnv);
    PutDrawEnv(drawEnv);
    SetDispMask(1);
}

static void func_800211B8(s32 arg0) { D_80062DEC = arg0; }

static void LoadMenuOvl(s32 yamaOvlId) {
    SystemLoadFileBySector(*&D_80048F60[yamaOvlId].loc, *&D_80048F60[yamaOvlId].len, (u_long*)D_80062DEC, NULL);
    SystemCdromReadChain();
}

void SysMenuLoadMenuFileById(s32 yamaOvlId) {
    s32 prev;

    prev = D_80062DD4;
    D_80062DD4 = yamaOvlId;
    D_80062DD0 = prev;
    if (yamaOvlId != 0 && (prev < 3 || prev > 4 || yamaOvlId < 3 || yamaOvlId > 4)) {
        LoadMenuOvl(yamaOvlId);
    }
}

// Not static: SHOPMENU.MNU calls it.
const char* func_80021258(s32 arg0) { return SysKernGetString(13, arg0, 8); }

// Not static: STATMENU.MNU calls it.
void func_80021280(s32 arg0) { SysKernGetString(4, arg0, 8); }

void func_800212A8(void) {
    RECT tw;
    MenuRect rect;
    TILE* tile;
    TILE* greenTile;
    TILE* blueTile;
    s16 delta;
    s16 x;
    s16 y;
    s16 i;
    s16 prevRow;

    if (g_RewardMenuState == 2 && (g_Pad0KeysRepeat & 0x820) && D_80062EAC == 0 && g_RewardMenuTable.row == 5) {
        SysMenuSound(1);
        if (D_8009D7D8[2] != 0) {
            Savemap.gil += D_8009D7D8[2];
            D_8009D7D8[2] = 0;
        }
        g_RewardMenuState = 3;
        D_80063018 = -D_80063018;
    }
    D_80062EAC += D_80063018;
    if (D_80062EAC <= 0 && g_RewardMenuState != 3) {
        g_RewardMenuState = 2;
        D_80062EAC = 0;
        if (D_80062EB4) {
            D_80062EB4 = 0;
        }
        if (g_RewardMenuHasEarnedItems) {
            prevRow = g_RewardMenuTable.row;
            SysMenuHandleButtons(&g_RewardMenuTable);
            delta = g_RewardMenuTable.row - prevRow;
            // skip the rows of item slots that are empty
            while (g_RewardMenuTable.row != 0 && g_RewardMenuTable.row != 5 &&
                   g_BattleItemsEarned[g_RewardMenuTable.row - 1].id == -1) {
                g_RewardMenuTable.row += delta;
            }
            if (g_Pad0KeysPressed & 0x820 & g_Pad0KeysPressed) {
                if (g_RewardMenuTable.row == 0) {
                    SysMenuSound(1);
                    for (i = 0; i < 4; i++) {
                        g_BattleItemsEarned[i].enabled = 1;
                    }
                    g_RewardMenuTable.row = 5;
                } else if (g_RewardMenuTable.row != 5) {
                    SysMenuSound(1);
                    g_BattleItemsEarned[g_RewardMenuTable.row - 1].enabled ^= 1;
                }
            }
        }
        // count the won gil into the party's gil, one per frame
        if (D_8009D7D8[2] != 0) {
            D_8009D7D8[2]--;
            Savemap.gil++;
            if (D_80062FEC & 2) {
                func_8001FA68(0x2C);
            }
        }
    } else {
        SetTile(&D_800696FC[g_MenuRenderBufferIndex]);
        SetSemiTrans(&D_800696FC[g_MenuRenderBufferIndex], 1);
        tile = &D_800696FC[g_MenuRenderBufferIndex];
        tile->w = 384;
        tile->r0 = D_80062EAC;
        tile->x0 = 0;
        tile->y0 = 0;
        tile->h = 224;
        greenTile = &D_800696FC[g_MenuRenderBufferIndex];
        greenTile->g0 = D_80062EAC;
        blueTile = &D_800696FC[g_MenuRenderBufferIndex];
        blueTile->b0 = D_80062EAC;
        AddPrim(g_CurrentMenuOrderingTable, &D_800696FC[g_MenuRenderBufferIndex]);
        tw.x = 0;
        tw.y = 0;
        tw.w = 256;
        tw.h = 256;
        SysMenuSetDrawMode(0, 1, 0x5F, &tw);
        if (D_80062EAC >= 0x100 && g_RewardMenuState == 3) {
            D_80062EAC = 0xFF;
            g_RewardMenuState = 4;
        }
    }
    SysMenuDrawTexturedRect(336, 40, 0xF8, 0x10, 8, 8, 7, 0);
    SysMenuDrawDigitsWithoutLeadingZeroes(266, 40, Savemap.gil, 10, 7);
    SysMenuDrawTexturedRect(160, 40, 0xF8, 0x10, 8, 8, 7, 0);
    SysMenuDrawDigitsWithoutLeadingZeroes(111, 40, D_8009D7D8[2], 7, 7);
    if (g_RewardMenuHasEarnedItems) {
        if (g_RewardMenuTable.row == 0) {
            x = 0;
            y = D_80049470[0];
        } else if (g_RewardMenuTable.row == 5) {
            x = 0;
            y = D_80049470[2];
        } else {
            x = 20;
            y = D_80049470[1] + (g_RewardMenuTable.row - 1) * 32;
        }
        SysMenuDrawTexturedRect(x, y, 0xE0, 8, 24, 16, 1, 1);
        for (i = 0; i < 4; i++) {
            if (g_BattleItemsEarned[i].id != -1) {
                SysMenuDrawDigitsWithoutLeadingZeroes(
                    156, i * 32 + 85, g_BattleItemsEarned[i].quantity, 2, g_BattleItemsEarned[i].enabled ? 0 : 7);
                if (g_BattleItemsEarned[i].enabled) {
                    SysMenuDrawDigitsWithoutLeadingZeroes(332, i * 32 + 85, g_BattleItemsEarned[i].quantity, 2, 7);
                }
            }
        }
    }
    tw.x = 0;
    tw.y = 0;
    tw.w = 256;
    tw.h = 256;
    SysMenuSetDrawMode(0, 1, 0x5F, &tw);
    SysMenuDrawString(32, 38, SysKernGetString(8, 0x18, 8), 7);
    SysMenuDrawString(200, 38, SysKernGetString(8, 0x19, 8), 7);
    if (g_RewardMenuHasEarnedItems) {
        SysMenuDrawString(16, 12, SysKernGetString(8, 0x15, 8), 7);
        SysMenuDrawString(24, 62, SysKernGetString(8, 0x1A, 8), 7);
        SysMenuDrawString(192, 62, SysKernGetString(8, 0x1C, 8), 7);
        SysMenuDrawString(24, 202, SysKernGetString(8, 0x1B, 8), 7);
        for (i = 0; i < 4; i++) {
            if (g_BattleItemsEarned[i].id != -1) {
                SysMenuDrawString(48, i * 32 + 83, SysKernGetString(4, g_BattleItemsEarned[i].id, 8),
                                  g_BattleItemsEarned[i].enabled ? 0 : 7);
                if (g_BattleItemsEarned[i].enabled) {
                    SysMenuDrawString(224, i * 32 + 83, SysKernGetString(4, g_BattleItemsEarned[i].id, 8), 7);
                }
            }
        }
    } else {
        SysMenuDrawString(16, 12, SysKernGetString(8, 0x16, 8), 7);
        SysMenuDrawString(24, 62, SysKernGetString(8, 0x1D, 8), 7);
    }
    SysMenuSetWindowRect(&rect, 0, 0, 364, 32);
    SysMenuDrawWindow(&rect);
    SysMenuSetWindowRect(&rect, 0, 32, 184, 24);
    SysMenuDrawWindow(&rect);
    SysMenuSetWindowRect(&rect, 176, 32, 188, 24);
    SysMenuDrawWindow(&rect);
    if (g_RewardMenuHasEarnedItems) {
        SysMenuSetWindowRect(&rect, 0, 56, 184, 168);
        SysMenuDrawWindow(&rect);
        SysMenuSetWindowRect(&rect, 176, 56, 188, 168);
        SysMenuDrawWindow(&rect);
    } else {
        SysMenuSetWindowRect(&rect, 0, 56, 364, 168);
        SysMenuDrawWindow(&rect);
    }
}

void func_80021BAC(s32 x, s32 y) {
    RECT tw;
    MenuRect rect;

    tw.x = 0;
    tw.y = 0;
    tw.w = 0x100;
    tw.h = 0x100;
    SysMenuSetDrawMode(0, 1, 0x7F, &tw);
    SysMenuDrawString(x + 8, y + 6, g_Labels.labels[LABEL_LEVEL_UP], 6);
    SysMenuSetWindowRect(&rect, x, y, 0x50, 0x14);
    SysMenuDrawWindow(&rect);
}

void func_80021C4C(s32 x, s32 y, s32 materiaId) {
    RECT tw;
    MenuRect rect;

    SysMenuDrawTexturedRect(x + 8, y + 5, 0x80, 0x20, 0x10, 0x10, SysMenuGetMateriaColorByType(materiaId), 0);
    tw.x = 0;
    tw.y = 0;
    tw.w = 0x100;
    tw.h = 0x100;
    SysMenuSetDrawMode(0, 1, 0x7F, &tw);
    SysMenuDrawString(x + 0x18, y + 5, func_80021258(materiaId), 7);
    SysMenuDrawString(x + 0x38, y + 0x12, g_Labels.labels[LABEL_LEVEL_UP], 6);
    SysMenuSetWindowRect(&rect, x, y, 0x82, 0x20);
    SysMenuDrawWindow(&rect);
}

void func_80021D5C(s32 x, s32 y) {
    RECT tw;
    MenuRect rect;

    SysMenuDrawTexturedRect(x + 8, y + 5, 0x80, 0x20, 0x10, 0x10, SysMenuGetMateriaColorByType(D_80062EC0), 0);
    tw.x = 0;
    tw.y = 0;
    tw.w = 0x100;
    tw.h = 0x100;
    SysMenuSetDrawMode(0, 1, 0x7F, &tw);
    SysMenuDrawString(x + 0x20, y + 0x12, SysKernGetString(8, 0x25, 8), 7);
    SysMenuDrawString(x + 0x18, y + 5, func_80021258(D_80062EC0), 7);
    SysMenuSetWindowRect(&rect, x, y, 0x82, 0x23);
    SysMenuDrawWindow(&rect);
}

void func_80021E70(s32 x, s32 y, s32 partyId, s32 limitIndex) {
    RECT tw;
    MenuRect rect;

    SysMenuDrawString(x + 0x2F, y + 0x12, SysKernGetString(8, 0x24, 8), 7);
    SysMenuDrawString(
        x + 8, y + 5,
        SysKernGetString(3, SysGetLimitCmdId(g_BattleCharIdToCharId[Savemap.partyID[partyId]], limitIndex), 8), 6);
    SysMenuSetWindowRect(&rect, x, y, 0x82, 0x23);
    SysMenuDrawWindow(&rect);
}

// Draws the battle reward panels and the level, materia and limit notifications.
void func_80021F58(void) {
    RECT tw;
    MenuRect rect;
    s32 counting;
    s32 topY;
    s32 expX;
    s32 apX;
    s32 expY;
    s32 apY;
    s16 charY;
    s16 i;
    u8 charId;
    s16 color;
    s32 materia;

#ifdef PLATFORM_PSYZ
    // Set to 0: the original reads counting unset when D_80062DDA turns on below.
    counting = 0;
#endif
    if (D_80062DDA) {
        counting = func_80015668(g_Pad0KeysPressed);
    }
    topY = 32 - D_80062EA8 * 32 / 20;
    expX = 184 - D_80062EA8 * 184 / 20;
    apX = D_80062EA8 * 176 / 20;
    expY = 32;
    apY = 32;
    if (D_80062DDA) {
        if (D_80062EC8 == 0 && D_80062EC4 < D_80062EBC) {
            func_8001FAAC(0x1E1);
            D_80062EC8 = 150;
            D_80062EC0 = D_80069800[D_80062EC4];
            D_80062EC4++;
        }
        if (D_80062EC8 != 0) {
            func_80021D5C(117, topY + 12);
            D_80062EC8--;
        }
    }
    SysMenuDrawTexturedRect(expX + 158, expY + 8, 0xF8, 8, 8, 8, 7, 0);
    SysMenuDrawDigitsWithoutLeadingZeroes(expX + 95, expY + 8, D_8009D7D8[0], 9, 7);
    SysMenuDrawTexturedRect(apX + 158, apY + 8, 0xF8, 8, 8, 8, 7, 0);
    SysMenuDrawDigitsWithoutLeadingZeroes(apX + 95, apY + 8, D_8009D7D8[1], 9, 7);
    tw.x = 0;
    tw.y = 0;
    tw.w = 256;
    tw.h = 256;
    SysMenuSetDrawMode(0, 1, GetTPage(0, 1, 0x3C0, 0x100), &tw);
    SysMenuDrawString(16, topY + 12, SysKernGetString(8, 0x10, 8), 7);
    SysMenuDrawString(expX + 32, expY + 6, SysKernGetString(8, 0x13, 8), 7);
    SysMenuDrawString(apX + 48, apY + 6, SysKernGetString(8, 0x14, 8), 7);
    SysMenuSetWindowRect(&rect, 0, topY, 364, 32);
    SysMenuDrawWindow(&rect);
    SysMenuSetWindowRect(&rect, expX, expY, 184, 24);
    SysMenuDrawWindow(&rect);
    SysMenuSetWindowRect(&rect, apX, apY, 188, 24);
    SysMenuDrawWindow(&rect);
    for (i = 0; i < 3; i++) {
        charId = g_BattleCharIdToCharId[Savemap.partyID[i]];
        charY = (i * 56 + 56) * D_80062EA8 / 20;
        if (Savemap.partyID[i] != 0xFF && g_CharacterLevelData[i].level != 0) {
            if (D_80069830[i].level != g_CharacterLevelData[i].level) {
                SysMenuSound(0x180);
                D_80069830[i].unk3 = 80;
            }
            if (D_80069830[i].unk3 != 0) {
                func_80021BAC(36, charY + 30);
                D_80069830[i].unk3--;
            }
            D_80069830[i].level = g_CharacterLevelData[i].level;
            if (D_80062DDA) {
                // Both searches are goto loops: a for or while
                // loop gets its test rotated and i * 6 hoisted, the original has neither.
                if (D_80069830[i].unk2 == 0) {
                next_materia:
                    if (D_80069830[i].unk1 != 16) {
                        if (!((D_80062F34[i] >> D_80069830[i].unk1) & 1)) {
                            D_80069830[i].unk1++;
                            goto next_materia;
                        }
                        func_8001FAAC(0x1E1);
                        D_80069830[i].unk2 = 80;
                        D_80062F34[i] &= ~(1 << D_80069830[i].unk1);
                        D_80069830[i].unk1++;
                    }
                }
                if (D_80069830[i].unk5 == 0 && D_80069830[i].unk2 == 0) {
                next_limit:
                    if (D_80069830[i].unk4 != 10) {
                        if (!(((u16)g_CharacterLevelData[i].newLimitBreaks >> D_80069830[i].unk4) & 1)) {
                            D_80069830[i].unk4++;
                            goto next_limit;
                        }
                        func_8001FAAC(0x1E1);
                        D_80069830[i].unk5 = 80;
                        D_80069830[i].unk4++;
                    }
                }
            }
            if (D_80069830[i].unk2 != 0) {
                // unk1 is one past the slot: slots 0-7 are the weapon's, 8-15 the armor's
                if (D_80069830[i].unk1 <= 8) {
                    materia = (u8)Savemap.party[charId].materia_weapon[D_80069830[i].unk1 - 1];
                } else {
                    materia = (u8)Savemap.party[charId].materia_armor[D_80069830[i].unk1 - 9];
                }
                func_80021C4C(117, charY + 4, materia);
                D_80069830[i].unk2--;
            }
            if (D_80069830[i].unk5 != 0) {
                func_80021E70(117, charY + 4, i, D_80069830[i].unk4 - 1);
                D_80069830[i].unk5--;
            }
            color = 2;
            if (g_ActiveCharacters[i].hp != 0) {
                if (g_ActiveCharacters[i].hp < g_ActiveCharacters[i].baseHp / 4) {
                    color = 6;
                } else {
                    color = 7;
                }
            }
            SysMenuDrawString(107, charY + 34, SysKernGetString(8, 0x2B, 8), color);
            SysMenuDrawString(184, charY + 34, SysKernGetString(8, 0x2C, 8), color);
            SysMenuDrawString(226, charY + 9, SysKernGetString(8, 9, 8), color);
            SysMenuDrawString(88, charY + 11, Savemap.party[charId].name, color);
            SysMenuDrawProgressBar(281, charY + 25, g_CharacterLevelData[i].levelProgressBar, 6, 0x80, 0x20, 0x20);
            SysMenuDrawTexturedRect(280, charY + 24, 0x88, 8, 64, 8, 7, 0);
            SysMenuDrawTexturedRect(338, charY + 12, 0xF8, 8, 8, 8, color, 0);
            SysMenuDrawTexturedRect(338, charY + 36, 0xF8, 8, 8, 8, color, 0);
            SysMenuDrawDigitsWithoutLeadingZeroes(267, charY + 12, g_CharacterLevelData[i].xp, 10, color);
            SysMenuDrawDigitsWithoutLeadingZeroes(267, charY + 36, g_CharacterLevelData[i].xpNextLevel, 10, color);
            SysMenuDrawDigitsWithoutLeadingZeroes(145, charY + 36, g_CharacterLevelData[i].level, 2, color);
            tw.x = 0;
            tw.y = 0;
            tw.w = 256;
            tw.h = 256;
            SysMenuSetDrawMode(0, 1, 0x3F, &tw);
            SysMenuDrawAvatar(22, charY + 4, 48, 48, 0, i * 48 + 56, 48, 48, i + 13, 0);
            tw.x = 0;
            tw.y = 0;
            tw.w = 256;
            tw.h = 256;
            SysMenuSetDrawMode(0, 1, 0x7F, &tw);
        }
        SysMenuSetWindowRect(&rect, 0, charY, 364, 56);
        SysMenuDrawWindow(&rect);
    }
    if (D_80062EA8 == 20 && D_80062DDA && g_Pad0KeysPressed && !counting) {
        D_80062EB4 = 1;
        D_80063018 = -6;
        g_RewardMenuState = 1;
        D_80062EAC = 0xFF;
        D_80062FF4 = -D_80062FF4;
    }
    D_80062EA8 += D_80062FF4;
    if (g_RewardMenuState == 0 && D_80062EA8 < 20) {
        D_80062EA8 = 20;
        if (g_Pad0KeysPressed) {
            D_80062DDA = 1;
            for (i = 0; i < 4; i++) {
                g_BattleItemsEarned[i].enabled = 0;
            }
        }
    }
    if (D_80062EA8 > 100) {
        D_80062EA8 = 100;
    }
    if (D_80062DDA && counting && (D_80062FEC & 2)) {
        func_8001FA68(0x2D);
    }
}

void SysMenuDrawBattleResult(void) {
    RECT tw;
    TILE* tile;
    TILE* greenTile;
    TILE* blueTile;

    if (DrawSync(1) != 0) {
        return;
    }
    PutDispEnv(&D_8007075C[g_MenuRenderBufferIndex]);
    PutDrawEnv(&D_800706A4[g_MenuRenderBufferIndex]);
    if (D_80062EB0 == 0) {
        D_80062EB0 = 1;
        ResetGraph(1);
        SysMenuLoadCharacterClutFromRam((u_long*)g_PartyPortraitClut);
    } else {
        DrawOTag(g_CurrentMenuOrderingTable);
    }
    g_MenuRenderBufferIndex ^= 1;
    if (g_RewardMenuState == 5) {
        D_80062F98 = 0xFF;
        func_80022FE0();
        D_80095DD4 = 0;
    }
    InputUpdateKeyStates();
    g_CurrentMenuOrderingTable = (u_long*)((OT_TYPE(*)[20])g_MenuOrderingTables)[g_MenuRenderBufferIndex];
    ClearOTag(g_CurrentMenuOrderingTable, 20);
    SysMenuSetPoly(D_80077F64[g_MenuRenderBufferIndex]);
    SysMenuSetOtag(g_CurrentMenuOrderingTable);
    switch (g_RewardMenuState) {
    case 0:
        func_80021F58();
        break;
    case 1:
        func_80021F58();
        // fall through
    case 2:
    case 3:
        func_800212A8();
        break;
    case 4:
        SetTile(&D_800696FC[g_MenuRenderBufferIndex]);
        SetSemiTrans(&D_800696FC[g_MenuRenderBufferIndex], 1);
        tile = &D_800696FC[g_MenuRenderBufferIndex];
        tile->w = 384;
        tile->r0 = D_80062EAC;
        tile->x0 = 0;
        tile->y0 = 0;
        tile->h = 224;
        greenTile = &D_800696FC[g_MenuRenderBufferIndex];
        greenTile->g0 = D_80062EAC;
        blueTile = &D_800696FC[g_MenuRenderBufferIndex];
        blueTile->b0 = D_80062EAC;
        AddPrim(g_CurrentMenuOrderingTable, &D_800696FC[g_MenuRenderBufferIndex]);
        tw.x = 0;
        tw.y = 0;
        tw.w = 256;
        tw.h = 256;
        SysMenuSetDrawMode(0, 1, 0x5F, &tw);
        g_RewardMenuState = 5;
        break;
    }
    D_80062FEC++;
}

// Resets the battle result screen: the three level records, the menu table
// (row 0 when an item was won, else row 5) and the draw environments.
void func_80022DE4(void) {
    RECT unused; // the frame has 8 bytes that nothing reads
    s32 i;

    D_80062EB0 = 0;
    _D_80062DFD = 1;
    func_80015668(0);
    D_80062EC4 = 0;
    D_80062EC8 = 0;
    for (i = 0; i < 3; i++) {
        D_80069830[i].level = g_CharacterLevelData[i].level;
        D_80069830[i].unk1 = 0;
        D_80069830[i].unk2 = 0;
        D_80069830[i].unk3 = 0;
        D_80069830[i].unk4 = 0;
        D_80069830[i].unk5 = 0;
    }
    D_80062EA8 = 100;
    g_MenuRenderBufferIndex = 0;
    g_RewardMenuState = 0;
    D_80062DDA = 0;
    D_80062F98 = 0;
    D_80062FF4 = -3;
    SysMenuCreateDrawenvDispenv(D_800706A4, D_8007075C);
    g_RewardMenuHasEarnedItems = 0;
    g_CurrentMenuOrderingTable = g_MenuOrderingTables[g_MenuRenderBufferIndex];
    for (i = 0; i < 4; i++) {
        if (g_BattleItemsEarned[i].id != -1) {
            g_RewardMenuHasEarnedItems = 1;
        }
    }
    g_RewardMenuTable.column = 0;
    g_RewardMenuTable.row = g_RewardMenuHasEarnedItems ? 0 : 5;
    g_RewardMenuTable.colOffset = 0;
    g_RewardMenuTable.rowOffset = 0;
    g_RewardMenuTable.numColumns = 1;
    g_RewardMenuTable.numRowsPerPage = 6;
    g_RewardMenuTable.numTotalColumns = 1;
    g_RewardMenuTable.numTotalRows = 6;
    g_RewardMenuTable.wrapModeX = 0;
    g_RewardMenuTable.wrapModeY = 1;
    g_RewardMenuTable.scrollAnimX = 0;
    g_RewardMenuTable.scrollAnimY = 0;
    g_RewardMenuTable.scrolling = 0;
    SetDispMask(1);
    VSync(40);
}

void func_80022FE0(void) {
    func_800159B0();
    PutDispEnv(&D_8007075C[g_MenuRenderBufferIndex]);
    PutDrawEnv(&D_800706A4[g_MenuRenderBufferIndex]);
}

s32 SysMenuGetMenuListState(void) { return g_PartyMenuListState; }

void SysMenuSetMenuListAnimation(s32 state, s32 menuId) {
    s32 prev;

    prev = g_PartyMenuSelectedMenuId;
    g_PartyMenuListState = state;
    g_PartyMenuSelectedMenuId = menuId - 1;
    g_PartyMenuPreviousMenuId = prev;
    switch (state) {
    case 1: // no code; the compare order shows a case below 2
        break;
    case 2:
        g_PartyMenuListTransitionFactor = 0x10;
        break;
    case 4:
        g_PartyMenuListTransitionFactor = 0x10;
        break;
    case 5:
        g_PartyMenuTables[0].row = prev;
        D_80062ECC = 0;
        g_PartyMenuListTransitionFactor = 0x10;
        break;
    }
}

void SysMenuDrawMenuList(s32 frame) {
    RECT clip;
    MenuRect window;
    s32 cdBusy;
    s32 labelY;
    s32 animatedY;
    u8* label;
    s32 yOffset;
    s32 menuId;
    s32 shade;
    TILE* tile;
    TILE* greenTile;
    TILE* blueTile;

    cdBusy = SystemCdromReadChain();
    clip.x = 0;
    clip.y = 5;
    clip.w = 364;
    clip.h = 219;
    SysMenuSetDrawenv(&D_800706A4[frame], &clip);
    yOffset = 0;
    switch (g_PartyMenuListState) {
    case 2:
        if (g_PartyMenuListTransitionFactor != 0) {
            g_PartyMenuListTransitionFactor--;
        } else if (cdBusy == 0) {
            ((void (*)(s32))D_800493A8[D_80062DD4])(0);
            g_PartyMenuListState = 3;
        }
        // Twelve-pixel row spacing, scaled by the transition factor in sixteenths.
        animatedY = g_PartyMenuSelectedMenuId * ((g_PartyMenuListTransitionFactor * 3) << 2) / 16;
        SysMenuDrawString(294, animatedY + 11, g_Labels.labels[g_PartyMenuSelectedMenuId], 7);
        D_80062DF0 = 108 * g_PartyMenuListTransitionFactor / 16 + 24;
        break;
    case 4:
        if (g_PartyMenuListTransitionFactor != 0) {
            g_PartyMenuListTransitionFactor--;
        } else {
            g_PartyMenuListState = 3;
            ((void (*)(void))D_800493A8[D_80062DD4])();
        }
        SysMenuDrawString(294, 11, g_Labels.labels[g_PartyMenuPreviousMenuId], 7);
        D_80062DF0 = 24;
        break;
    case 3:
        if (g_PartyMenuListTransitionFactor < 15) {
            g_PartyMenuListTransitionFactor++;
        } else {
            g_PartyMenuListState = 0;
        }
        // fall through
    case 0:
        D_80062DF0 = 24;
        SysMenuDrawString(294, 11, g_Labels.labels[g_PartyMenuSelectedMenuId], 7);
        break;
    case 1:
        D_80062DF0 = 132;
        if (D_80062FC0 != 1) {
            yOffset = D_80062EA8 * 5 - 100;
        }
        for (menuId = 0, label = g_Labels.labels[0], labelY = 11; menuId < 10; label += 12, menuId++, labelY += 12) {
            if ((D_80062F4C >> menuId) & 1) {
                SysMenuDrawString(294, yOffset + labelY, label, ((g_MenuLocationFlags >> menuId) & 1) ? 0 : 7);
            }
        }
        break;
    case 5:
        if (g_PartyMenuListTransitionFactor != 0) {
            g_PartyMenuListTransitionFactor--;
            if (g_PartyMenuListTransitionFactor == 0 && D_80062FC0 == 2) {
                D_80062FC0 = -1;
                g_PartyMenuListState = 1;
            }
        } else {
            g_PartyMenuListState = 6;
        }
        SysMenuDrawString(294, 11, g_Labels.labels[g_PartyMenuPreviousMenuId], 7);
        D_80062DF0 = 24;
        break;
    case 6:
        if (g_PartyMenuListTransitionFactor < 15) {
            g_PartyMenuListTransitionFactor++;
        } else {
            g_PartyMenuListState = 1;
        }
        animatedY = g_PartyMenuPreviousMenuId * ((D_80062ECC * 3) << 2) / 16;
        SysMenuDrawString(294, animatedY + 11, g_Labels.labels[g_PartyMenuPreviousMenuId], 7);
        D_80062DF0 = 108 * D_80062ECC / 16 + 24;
        D_80062ECC++;
        break;
    }
    if (D_80062FC0 == 1) {
        clip.x = 282;
        clip.y = yOffset + 8;
        clip.w = 86;
        clip.h = D_80062DF0 - 6;
        SysMenuSetDrawenv(&D_800706A4[frame], &clip);
    }
    SysMenuSetWindowRect(&window, 278, yOffset + 5, 86, D_80062DF0);
    SysMenuDrawWindow(&window);
    if (g_PartyMenuListState != 0 && g_PartyMenuListState != 1) {
        shade = 255 - (g_PartyMenuListTransitionFactor << 4);
        SetTile(&D_800696FC[g_MenuRenderBufferIndex]);
        SetSemiTrans(&D_800696FC[g_MenuRenderBufferIndex], 1);
        tile = &D_800696FC[g_MenuRenderBufferIndex];
        tile->w = 384;
        tile->r0 = shade;
        tile->x0 = 0;
        tile->y0 = 0;
        tile->h = 224;
        greenTile = &D_800696FC[g_MenuRenderBufferIndex];
        greenTile->g0 = shade;
        blueTile = &D_800696FC[g_MenuRenderBufferIndex];
        blueTile->b0 = shade;
        AddPrim(g_CurrentMenuOrderingTable, &D_800696FC[g_MenuRenderBufferIndex]);
    }
    clip.x = 0;
    clip.y = 0;
    clip.w = 255;
    clip.h = 255;
    SysMenuSetDrawMode(0, 1, 0x5F, &clip);
    clip.x = 0;
    clip.y = 5;
    clip.w = 364;
    clip.h = 219;
    SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &clip);
}

void SysMenuInitInput(void) {
    D_80062F64 = 0;
    SysMenuSetCursorMovement(&g_PartyMenuTables[0], 0, 0, 1, 10, 0, 0, 1, 10, 0, 0, 0, 1, 0);
    SysMenuSetCursorMovement(&g_PartyMenuTables[1], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0);
    SysMenuSetCursorMovement(&g_PartyMenuTables[2], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0);
}

s32 SysGetHoursFromSeconds(s32 arg0) {
    if (arg0 > 359999) { // clamp to 99:59:59, in seconds
        arg0 = 359999;
    }
    return (arg0 / D_80049474[0]) * 10 + (arg0 % D_80049474[0]) / D_80049474[1];
}

s32 SysGetMinutesFromSeconds(s32 arg0) {
    if (arg0 > 359999) { // clamp to 99:59:59, in seconds
        arg0 = 359999;
    }
    arg0 %= D_80049474[0];
    arg0 %= D_80049474[1];
    return (arg0 / D_80049474[2]) * 10 + (arg0 % D_80049474[2]) / D_80049474[3];
}

s32 SysGetSecondsFromSeconds(s32 arg0) {
    if (arg0 > 359999) { // clamp to 99:59:59, in seconds
        arg0 = 359999;
    }
    arg0 %= D_80049474[0];
    arg0 %= D_80049474[1];
    arg0 %= D_80049474[2];
    arg0 %= D_80049474[3];
    return (arg0 / D_80049474[4]) * 10 + (arg0 % D_80049474[4]) / D_80049474[5];
}

void SysMenuClose(void) { D_80062FC0 = 2; }

void SysMenuDrawMainMenu(s32 frame) {
    MenuRect rect;
    RECT area;
    ActiveCharacterData swap;
    s32 x;
    s32 y;
    s32 rowY;
    s32 i;
    u8 charId;
    s32 rowOffset;
    u8 partyId;
    u8 r;
    u8 g;
    u8 b;
    u16 pressed;

    if (D_80062F90) {
        func_80026090();
    }
    D_80062F4C = Savemap.memory_bank_1[0x1C];
    D_80062F4C |= Savemap.memory_bank_1[0x1D] << 8;
    g_MenuLocationFlags = Savemap.memory_bank_1[0x1E];
    g_MenuLocationFlags |= Savemap.memory_bank_1[0x1F] << 8;
    if (Savemap.memory_bank_3[0x6F] & 1) {
        g_MenuLocationFlags |= 0x41;
    }
    if (SysMenuGetMenuListState() == 1 && D_80062FC0 == 1) {
        SysMenuHandleButtons(&g_PartyMenuTables[D_80062F64]);
        switch (D_80062F64) {
        case 0:
            if ((g_Pad0KeysPressed & 0x20) && ((D_80062F4C >> g_PartyMenuTables[0].row) & 1) &&
                !((g_MenuLocationFlags >> g_PartyMenuTables[0].row) & 1)) {
                if (g_PartyMenuTables[0].row == 5) {
                    D_80062F64 = 2;
                    D_80062F80 = 0;
                } else {
                    SysMenuSound(1);
                    switch (D_8004945C[g_PartyMenuTables[0].row]) {
                    case 0:
                        break;
                    case 1:
                        SysMenuSetMenuListAnimation(2, D_80049450[g_PartyMenuTables[0].row]);
                        SysMenuLoadMenuFileById(D_80049450[g_PartyMenuTables[0].row]);
                        if (g_PartyMenuTables[0].row == 8) {
                            SysMenuSound(0x1C3);
                        }
                        break;
                    case 2:
                        D_80062F64 = 1;
                        break;
                    }
                }
            } else if (g_Pad0KeysPressed & 0x40) {
                SysMenuSound(4);
                D_80062FF4 = 3;
                D_80062FC0 = 2;
            }
            break;
        case 1:
            pressed = g_Pad0KeysPressed;
            if (pressed & 0x20) {
                if (Savemap.partyID[g_PartyMenuTables[1].row] == 0xFF) {
                    SysMenuSound(3);
                } else {
                    SysMenuSound(1);
                    SysMenuSetMenuListAnimation(2, D_80049450[g_PartyMenuTables[0].row]);
                    SysMenuLoadMenuFileById(D_80049450[g_PartyMenuTables[0].row]);
                    D_80062F64 = 0;
                    D_80062F6C = g_PartyMenuTables[1].row;
                }
            } else if (pressed & 0x40) {
                SysMenuSound(4);
                D_80062F64 = 0;
            }
            break;
        case 2:
            pressed = g_Pad0KeysPressed;
            if (pressed & 0x20) {
                if (D_80062F80 == 0) {
                    SysMenuSound(1);
                    D_80062F80++;
                    D_8006301C = g_PartyMenuTables[2].row;
                } else {
                    D_80062F80 = 0;
                    if (D_8006301C == g_PartyMenuTables[2].row) {
                        // the same member twice: swap its front and back row
                        if (Savemap.partyID[D_8006301C] != 0xFF) {
                            Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_8006301C]]].order ^= 1;
                            SysMenuSound(1);
                        }
                    } else {
                        // two members: swap their party slots, battle data and portraits
                        SysMenuSound(1);
                        partyId = Savemap.partyID[D_8006301C];
                        Savemap.partyID[D_8006301C] = Savemap.partyID[g_PartyMenuTables[2].row];
                        Savemap.partyID[g_PartyMenuTables[2].row] = partyId;
                        swap = g_ActiveCharacters[g_PartyMenuTables[2].row];
                        g_ActiveCharacters[g_PartyMenuTables[2].row] = g_ActiveCharacters[D_8006301C];
                        g_ActiveCharacters[D_8006301C] = swap;
                        area.x = 0x100;
                        area.y = g_PartyMenuTables[2].row + 0x1ED;
                        area.w = 0x100;
                        area.h = 1;
                        StoreImage(&area, (u_long*)&g_PartyPortraitClut[D_8006301C * 128]);
                        area.x = 0x100;
                        area.y = D_8006301C + 0x1ED;
                        area.w = 0x100;
                        area.h = 1;
                        StoreImage(&area, (u_long*)&g_PartyPortraitClut[g_PartyMenuTables[2].row * 128]);
                        area.x = 0x3C0;
                        area.y = D_8006301C * 48 + 0x138;
                        area.w = 24;
                        area.h = 48;
                        MoveImage(&area, 0x340, 0x100);
                        DrawSync(0);
                        area.x = 0x3C0;
                        area.y = g_PartyMenuTables[2].row * 48 + 0x138;
                        area.w = 24;
                        area.h = 48;
                        MoveImage(&area, 0x3C0, D_8006301C * 48 + 0x138);
                        DrawSync(0);
                        area.x = 0x340;
                        area.y = 0x100;
                        area.w = 24;
                        area.h = 48;
                        MoveImage(&area, 0x3C0, g_PartyMenuTables[2].row * 48 + 0x138);
                        DrawSync(0);
                        SysMenuLoadCharacterClutFromRam((u_long*)g_PartyPortraitClut);
                        DrawSync(0);
                    }
                }
            } else if (pressed & 0x40) {
                SysMenuSound(4);
                if (D_80062F80 != 0) {
                    D_80062F80--;
                } else {
                    D_80062F64 = 0;
                }
            }
            break;
        }
    }
    if (SysMenuGetMenuListState() == 1 && D_80062FC0 == 1) {
        switch (D_80062F64) {
        case 0:
            SysMenuDrawCursor(0x10B, g_PartyMenuTables[0].row * 12 + 13);
            break;
        case 2:
            if ((frame & 2) && D_80062F80) {
                SysMenuDrawCursor(-4, D_8006301C * 60 + 43);
            }
            // fall through
        case 1:
            if (frame & 2) {
                SysMenuDrawCursor(0x10B, g_PartyMenuTables[0].row * 12 + 13);
            }
            SysMenuDrawCursor(0, g_PartyMenuTables[D_80062F64].row * 60 + 47);
            break;
        }
    }
    area.x = 0;
    area.y = 5;
    area.w = 364;
    area.h = 219;
    SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &area);
    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    y = 284 - D_80062EA8 * 84 / 20;
    SysMenuDrawString(192, y + 6, &Savemap.memory_bank_4[0x68], 7);
    SysMenuSetWindowRect(&rect, 184, y, 180, 24);
    SysMenuDrawWindow(&rect);
    x = 462 - D_80062EA8 * 184 / 20;
    SysMenuDrawString(x + 4, 170, g_Labels.labels[LABEL_TIME], 7);
    SysMenuDrawString(x + 5, 184, g_Labels.labels[LABEL_GIL], 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 31, 172, SysGetHoursFromSeconds(D_8009D264), 2, 7);
    // The original caller passes full-width coordinates.
    ((void (*)(s32 x, s32 y, s32 ch, u8 color))SysMenuDrawSingleFontLetter)(
        x + 44, 173, 0xD5, D_8009D26C <= 0x7FFF ? 7 : 0);
    SysMenuDrawDigitsWithLeadingZeroes(x + 50, 172, SysGetMinutesFromSeconds(D_8009D264), 2, 7);
    ((void (*)(s32 x, s32 y, s32 ch, u8 color))SysMenuDrawSingleFontLetter)(x + 62, 173, 0xD5, 7);
    SysMenuDrawDigitsWithLeadingZeroes(x + 67, 172, SysGetSecondsFromSeconds(D_8009D264), 2, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 11, 186, Savemap.gil, 10, 7);
    area.x = 0;
    area.y = 0;
    area.w = 256;
    area.h = 256;
    SysMenuSetDrawMode(0, 1, 0x7F, &area);
    SysMenuSetWindowRect(&rect, x, 164, 86, 36);
    SysMenuDrawWindow(&rect);
    x = D_80062EA8 * 184 / 20 - 184;
    y = 17;
    for (i = 0; i < 3; i++) {
        if (Savemap.partyID[i] == 0xFF) {
            continue;
        }
        rowY = i * 60 + 18;
        charId = g_BattleCharIdToCharId[Savemap.partyID[i]];
        rowOffset = ((Savemap.party[charId].order ^ 1) & 1) * 24;
        SysMenuDrawCharNameLvHpMpByPartyId(x + 102, i * 60 + 31, i);
        SysMenuDrawAvatar(x + rowOffset + 22, i * 60 + 29, 48, 48, 0, i * 48 + 56, 48, 48, i + 13, 0);
        SysMenuDrawProgressBar(x + 203, i * 60 + 46, Savemap.party[charId].level_progress_bar, 6, 0x80, 0x20, 0x20);
        if (Savemap.party[charId].limit_charge == 0xFF) {
            r = D_8004948C[(frame >> 1) & 7][0];
            g = D_8004948C[(frame >> 1) & 7][1];
            b = D_8004948C[(frame >> 1) & 7][2];
        } else if (Savemap.party[charId].status_flags & 0x10) {
            r = D_8004948C[0][0];
            g = D_8004948C[0][1];
            b = D_8004948C[0][2];
        } else if (Savemap.party[charId].status_flags & 0x20) {
            r = D_8004948C[2][0];
            g = D_8004948C[2][1];
            b = D_8004948C[2][2];
        } else {
            r = 0x80;
            g = 0x20;
            b = 0x50;
        }
        SysMenuDrawProgressBar(x + 203, rowY + 49, Savemap.party[charId].limit_charge * 61 / 256, 6, r, g, b);
        SysMenuDrawTexturedRect(x + 202, rowY + 27, 0x88, 8, 64, 8, 7, 0);
        SysMenuDrawTexturedRect(x + 202, rowY + 48, 0x88, 8, 64, 8, 7, 0);
        SysMenuDrawDigitsWithoutLeadingZeroes(
            x + 250, rowY + 39, Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[i]]].limit_level, 1, 7);
        area.x = 0;
        area.y = 0;
        area.w = 256;
        area.h = 256;
        SysMenuSetDrawMode(0, 1, 0x3F, &area);
        SysMenuDrawString(x + 186, rowY + 16, g_Labels.labels[LABEL_NEXT_LEVEL], 7);
        SysMenuDrawString(x + 186, rowY + 37, g_Labels.labels[LABEL_LIMIT_LEVEL], 7);
    }
    SysMenuSetWindowRect(&rect, x, y, 300, 190);
    SysMenuDrawWindow(&rect);
    switch (D_80062FC0) {
    case 0:
        D_80062EA8 += D_80062FF4;
        if (D_80062EA8 < 20) {
            D_80062EA8 = 20;
            D_80062FC0 = 1;
        }
        break;
    case 2:
        D_80062EA8 += D_80062FF4;
        if (D_80062EA8 > 100) {
            D_80062FC0 = -1;
        }
        break;
    }
}

// Push the current display and draw environments to the GPU: the per-frame
// double-buffer flip (activate the finished buffer for scanout, point drawing
// at the other one).
static void func_80024A04(void) {
    PutDispEnv(&D_8007075C[0]);
    PutDrawEnv(&D_800706A4[1]);
}

s32 SysMenuShow(u8* tutorial) {
    u8 unused[8]; // original stack space before the CLUT buffer
    u8 characterClut[0x700];
    MenuRect rect;
    u8 padding[16]; // original stack space after the window rectangle
    u16 partyId;
    s32 frame;
    s32 menuState;

    g_PartyMenuListState = 1;
    D_80062FC0 = 0;
    g_PartyMenuPreviousMenuId = 0;
    g_PartyMenuSelectedMenuId = 0;
    D_80062DD0 = 0;
    D_80062DD4 = 0;
    _D_80062DFD = 0;
    if (tutorial == NULL) {
        SysMenuSetPosAddWindow(0, 0, 0);
        g_TutorialActive = 0;
    } else {
        TutorialInit(tutorial);
        g_TutorialActive = 1;
    }
    partyId = Savemap.memory_bank_1[0x1C];
    if (partyId & 4) {
        D_80063024 = 1;
    } else {
        D_80063024 = 0;
    }
    for (partyId = 0; partyId < 3; partyId++) {
        if (Savemap.partyID[partyId] != 0xFF) {
            SysInitPlayerStatFromEquip(partyId);
            SysInitPlayerStatFromMateria((u8)partyId);
            SysCalcTotalLureGilPreempVal();
        }
    }
    SysMenuCreateDrawenvDispenv(D_800706A4, D_8007075C);
    frame = 0;
    D_80062EA8 = 100;
    D_80062FF4 = -3;
    SysMenuStoreCharacterClutToRam((u_long*)characterClut);
    SysMenuLoadCharacterClutFromRam((u_long*)g_PartyPortraitClut);
    D_80062FC0 = 0;
    SysMenuInitInput();
    g_MenuRenderBufferIndex = 0;
    do {
        InputUpdateKeyStates();
        SysMenuSetPoly(D_80077F64[g_MenuRenderBufferIndex]);
        g_CurrentMenuOrderingTable = (u_long*)D_80069844[g_MenuRenderBufferIndex];
        ClearOTag(g_CurrentMenuOrderingTable, 20);
        SysMenuSetOtag(g_CurrentMenuOrderingTable);
        if (g_TutorialActive && D_80062FC0 != -1 && (frame & 0x10)) {
            SysMenuDrawString(40, 206, g_Labels.labels[LABEL_TUTORIAL], 4);
            SysMenuSetWindowRect(&rect, 32, 200, SysGetSingleStringWidth(g_Labels.labels[LABEL_TUTORIAL]) + 16, 24);
            SysMenuDrawWindow(&rect);
        }
        SysMenuDrawAddWindow();
        menuState = SysMenuGetMenuListState();
        if (menuState == 2 || (u32)(menuState - 4) < 2) {
            D_800493FC[D_80062DD0](frame);
        } else {
            D_800493FC[D_80062DD4](frame);
        }
        DrawSync(0);
        VSync(0);
        PutDispEnv(&D_8007075C[g_MenuRenderBufferIndex]);
        PutDrawEnv(&D_800706A4[g_MenuRenderBufferIndex]);
        DrawOTag(g_CurrentMenuOrderingTable);
        frame++;
        g_MenuRenderBufferIndex ^= 1;
    } while (D_80062FC0 != -1);
    SysMenuLoadCharacterClutFromRam((u_long*)characterClut);
    func_80024A04();
    g_TutorialActive = 0;
    VSync(4);
    return 0;
}

// Index into D_80048F60. Ids 1 to 10 follow the order of the main menu entries.
typedef enum {
    YAMA_NONE,
    YAMA_ITEMMENU,
    YAMA_MGICMENU,
    YAMA_EQIPMENU_MATERIA,
    YAMA_EQIPMENU_EQUIP,
    YAMA_STATMENU,
    YAMA_CHNGMENU,
    YAMA_LIMTMENU,
    YAMA_CNFGMENU,
    YAMA_FORMMENU,
    YAMA_SAVEMENU,
    YAMA_PATYMENU,
    YAMA_BGINMENU,
    YAMA_NAMEMENU,
    YAMA_FORMMENU_EVENT,
    YAMA_SHOPMENU,
    YAMA_SAVEMENU_TITLE,
} YamadaOvl;

void HandleNameMenu(s32 arg0) {
    LoadMenuOvl(YAMA_NAMEMENU);
    do {
    } while (SystemCdromReadChain());
    VSync(30);
    TRACE_NAME_MENU(1);
    NAMEMENU_Main(arg0);
    TRACE_NAME_MENU(0);
}

void HandlePartySelectMenu(s32 arg0) {
    LoadMenuOvl(YAMA_FORMMENU_EVENT);
    do {
    } while (SystemCdromReadChain());
    FORMMENU_Main(arg0);
}

void HandleShopMenu(s32 arg0) {
    LoadMenuOvl(YAMA_SHOPMENU);
    do {
    } while (SystemCdromReadChain());
    SHOPMENU_Main(arg0);
}

int HandleTitle(void) {
    LoadMenuOvl(YAMA_SAVEMENU_TITLE);
    do {
    } while (SystemCdromReadChain());
    SAVEMENU_Title();
}

void HandleSaveMenu(void) {
    LoadMenuOvl(YAMA_SAVEMENU);
    do {
    } while (SystemCdromReadChain());
    SAVEMENU_Main();
}

void HandleStealAllMateria(void) {
    LoadMenuOvl(YAMA_ITEMMENU);
    do {
    } while (SystemCdromReadChain());
    ITEMMENU_StealAllMateria();
}

void HandleReturnStolenMateria(void) {
    LoadMenuOvl(YAMA_ITEMMENU);
    do {
    } while (SystemCdromReadChain());
    ITEMMENU_ReturnStolenMateria();
}

void HandleUnequipCharacterMateria(s32 arg0) {
    LoadMenuOvl(YAMA_ITEMMENU);
    do {
    } while (SystemCdromReadChain());
    ITEMMENU_UnequipCharacterMateria(arg0);
}

void HandleRestoreCharacterMateria(s32 arg0) {
    LoadMenuOvl(YAMA_ITEMMENU);
    do {
    } while (SystemCdromReadChain());
    ITEMMENU_RestoreCharacterMateria(arg0);
}

void HandleBackupCharacterMateria(s32 arg0) {
    LoadMenuOvl(YAMA_ITEMMENU);
    do {
    } while (SystemCdromReadChain());
    ITEMMENU_BackupCharacterMateria(arg0);
}

void HandleLoadCoinTexture(void) {
    LoadMenuOvl(YAMA_ITEMMENU);
    do {
    } while (SystemCdromReadChain());
    ITEMMENU_LoadCoinTexture();
}

// MENU event 0x18: snapshot each present party member's level into
// Savemap.memory_bank_2+0xC4. The endgame battle AI (Jenova-SYNTHESIS) counts how many of
// these are 99 to scale Safer-Sephiroth's HP.

void SnapshotPartyLevels(void) {
    s32 i;
    u16* present;
    for (i = 0, present = &Savemap.phs_visibility_mask; i < 8; i++) {
        if ((*present >> D_80049500[i]) & 1) {
            Savemap.memory_bank_2[0xC4 + i] = Savemap.party[D_80049500[i]].level;
        }
    }
}

void HandleScalePartyHp(void) {
    LoadMenuOvl(YAMA_BGINMENU);
    do {
    } while (SystemCdromReadChain());
    BGINMENU_ScalePartyHp();
}

void HandleMasterMateriaCheck(s32 arg0) {
    LoadMenuOvl(YAMA_BGINMENU);
    do {
    } while (SystemCdromReadChain());
    BGINMENU_CheckMasterMateria(arg0);
}

void HandleAddMasterMateria(s32 arg0) {
    LoadMenuOvl(YAMA_BGINMENU);
    do {
    } while (SystemCdromReadChain());
    BGINMENU_AddMasterMateria(arg0);
}

// Debug entry: the pad buttons held choose the menu that opens.
void func_80025174(void) {
    s32 i;
    s32 j;
    s32 pad;

    pad = InputReadPadsRaw();
    if (pad & 4) {
        HandleShopMenu(0);
    } else if (pad & 8) {
        HandleTitle();
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 6; j++) {
                Savemap.inventory[MAX_INVENTORY_COUNT - 1 - j - i * 6] = (j + 0x47) | (99 << 9);
            }
        }
        HandleSaveMenu();
    } else if (pad & 1) {
        HandlePartySelectMenu(0);
    } else if (pad & 2) {
        for (i = 0; i < 9; i++) {
            HandleNameMenu(i);
        }
        HandleNameMenu(100);
    } else {
        Savemap.memory_bank_1[28] = 0xFF;
        Savemap.memory_bank_1[29] = 0xFF;
        SysMenuShow(NULL);
    }
}

u16 SysMenuRemoveItem(s32 item) {
    s32 i;
    s32 id;
    s32 count;
    s32 slotCount;
    u16 result;

    id = item & 0x1FF;
    result = 0xFFFF;
    count = (u16)item >> 9;
    for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
        if (Savemap.inventory[i] != 0xFFFF && id == (Savemap.inventory[i] & 0x1FF)) {
            slotCount = Savemap.inventory[i] >> 9;
            if (count < slotCount) {
                result = item | (count << 9);
                Savemap.inventory[i] = ((slotCount - count) << 9) | id;
            } else {
                result = Savemap.inventory[i];
                Savemap.inventory[i] = 0xFFFF;
            }
            return result;
        }
    }
    return result;
}

u16 SysMenuSearchItem(s32 item) {
    s32 i;
    u16 notFound;

    item &= 0x1FF;
    notFound = 0xFFFF;
    for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
        if (Savemap.inventory[i] != 0xFFFF && item == (Savemap.inventory[i] & 0x1FF)) {
            return Savemap.inventory[i];
        }
    }
    return notFound;
}

static void func_80025360() { SysMenuSound(SFX_19F); }

void SysMenuAddItem(s32 item) {
    s32 i;
    s32 id;
    s32 count;

    id = item & 0x1FF;
    count = (u16)item >> 9;
    for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
        if (Savemap.inventory[i] != 0xFFFF && id == (Savemap.inventory[i] & 0x1FF)) {
            count += Savemap.inventory[i] >> 9;
            if (count > 99) {
                count = 99;
            }
            Savemap.inventory[i] = (count << 9) | id;
            return;
        }
    }
    for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
        if (Savemap.inventory[i] == 0xFFFF) {
            Savemap.inventory[i] = item;
            return;
        }
    }
}

s32 SysMenuAddMateria(s32 arg0) {
    s32 i;
    for (i = 0; i < MAX_MATERIA_COUNT; i++) {
        if (Savemap.materia[i] == -1) {
            Savemap.materia[i] = arg0;
            if (SysMenuGetMateriaColorByType(arg0 & 0xFF) == 10) {
                Savemap.memory_bank_1[75] |= 1;
            }
            if ((arg0 & 0xFF) == 44) {
                Savemap.memory_bank_1[75] |= 2;
            }
            return -1;
        }
    }
    return arg0;
}

void func_800254D8(void) { D_80062EBC = 0; }

void SysPushObtainedMateria(u8 materiaId) {
    D_80069800[D_80062EBC] = materiaId;
    D_80062EBC++;
}

void SysAddMateriaReplacingLowest(s32 materia) {
    s32 i;
    s32 lowestMateria;
    u32 lowestRank;
    u8 materiaId;

    materiaId = materia;
    for (i = 0; i < MAX_MATERIA_COUNT; i++) {
        if (Savemap.materia[i] == -1) {
            Savemap.materia[i] = materia;
            if (SysMenuGetMateriaColorByType(materiaId) == 10) {
                Savemap.memory_bank_1[75] |= 1;
            }
            if (materiaId == 44) {
                Savemap.memory_bank_1[75] |= 2;
            }
            SysPushObtainedMateria(materiaId);
            return;
        }
    }
    lowestMateria = -1;
    lowestRank = 0xFF;
    for (i = 0; i < MAX_MATERIA_COUNT; i++) {
        if (D_800494A4[Savemap.materia[i] & 0xFF] < lowestRank) {
            lowestRank = D_800494A4[Savemap.materia[i] & 0xFF];
            lowestMateria = Savemap.materia[i];
        }
    }
    for (i = 0; i < MAX_MATERIA_COUNT; i++) {
        if (Savemap.materia[i] == lowestMateria) {
            Savemap.materia[i] = materia;
            return;
        }
    }
}

void SysMenuRemoveMateria(void) {}

u8 func_80025650(s32 arg0, u8 arg1) {}

// get party leader (Cloud) level
s32 func_80025658() { return Savemap.party[0].level; }

// Party slot -> equipped character -> that character's equipped armor's
// materia-slot configuration (slot count / linked-pair layout / growth rate;
// see ArmorRecord in main_private.h). Returns sentinel (void*)0xFF for an
// empty party slot.
u8* GetPartySlotArmorMateriaSlots(s32 arg0) {
    u8 temp_v1;
    u8* var_v0;

    temp_v1 = Savemap.partyID[arg0];
    var_v0 = (u8*)0xFF;
    if (temp_v1 != 0xFF) {
        u32 idx = g_BattleCharIdToCharId[temp_v1];
        var_v0 = g_ArmorTable[Savemap.party[idx].armor].materiaSlot;
    }
    return var_v0;
}

// Weapon counterpart of GetPartySlotArmorMateriaSlots: party slot -> equipped
// character -> that character's equipped weapon's materia-slot configuration
// (see WeaponRecord in main_private.h). Returns sentinel (void*)0xFF for an
// empty party slot.
// Not static: EQIPMENU.MNU calls it.
void* GetPartySlotWeaponMateriaSlots(s32 arg0) {
    u8 temp_v1;
    void* var_v0;

    temp_v1 = Savemap.partyID[arg0];
    var_v0 = (void*)0xFF;
    if (temp_v1 != 0xFF) {
        u32 idx = g_BattleCharIdToCharId[temp_v1];
        var_v0 = g_WeaponTable[Savemap.party[idx].weapon].materiaSlot;
    }
    return var_v0;
}

ArmorRecord* SysGetArmorAddressById(s32 armorId) { return &g_ArmorTable[armorId]; }

AccessoryRecord* SysGetAccessoryAddressById(s32 accessoryId) { return &g_AccessoryTable[accessoryId]; }

ActiveCharacterData* SysGetPartyPlayerStructureAddressByPartyId(s32 partyId) {
    if (Savemap.partyID[partyId] != 0xFF) {
        return &g_ActiveCharacters[partyId];
    }
    return (ActiveCharacterData*)0xFF;
}

static void func_800257C4(void) {}

u8* GetCharacterName(s32 battleCharId) { return Savemap.party[g_BattleCharIdToCharId[battleCharId]].name; }

void SysMenuRemoveHpByPartyId(s32 partyId, s32 hp) {
    s32 charId;
    s32 value;

    if (Savemap.partyID[partyId] != 0xFF) {
        charId = g_BattleCharIdToCharId[Savemap.partyID[partyId]];
        value = g_ActiveCharacters[partyId].hp - hp;
        if (value < 0) {
            g_ActiveCharacters[partyId].hp = 0;
        } else {
            g_ActiveCharacters[partyId].hp = value;
        }
        Savemap.party[charId].curHP = g_ActiveCharacters[partyId].hp;
    }
}

void SystemMenuAddHpByPartyId(s32 partyId, s32 hp) {
    s32 charId;
    s16 max;

    if (Savemap.partyID[partyId] != 0xFF) {
        charId = g_BattleCharIdToCharId[Savemap.partyID[partyId]];
        g_ActiveCharacters[partyId].hp += hp;
        max = g_ActiveCharacters[partyId].baseHp;
        if (g_ActiveCharacters[partyId].hp > max) {
            g_ActiveCharacters[partyId].hp = max;
        }
        Savemap.party[charId].curHP = g_ActiveCharacters[partyId].hp;
    }
}

void SysMenuRemoveMpByPartyId(s32 partyId, s32 mp) {
    s32 charId;
    s32 value;

    if (Savemap.partyID[partyId] != 0xFF) {
        charId = g_BattleCharIdToCharId[Savemap.partyID[partyId]];
        value = g_ActiveCharacters[partyId].mp - mp;
        if (value < 0) {
            g_ActiveCharacters[partyId].mp = 0;
        } else {
            g_ActiveCharacters[partyId].mp = value;
        }
        Savemap.party[charId].curMP = g_ActiveCharacters[partyId].mp;
    }
}

void SystemMenuAddMpByPartyId(s32 partyId, s32 mp) {
    s32 charId;
    s16 max;

    if (Savemap.partyID[partyId] != 0xFF) {
        charId = g_BattleCharIdToCharId[Savemap.partyID[partyId]];
        g_ActiveCharacters[partyId].mp += mp;
        max = g_ActiveCharacters[partyId].baseMp;
        if (g_ActiveCharacters[partyId].mp > max) {
            g_ActiveCharacters[partyId].mp = max;
        }
        Savemap.party[charId].curMP = g_ActiveCharacters[partyId].mp;
    }
}

u32 SystemMenuRemovePartyGold(u32 amount) {
    u32* gil = &Savemap.gil;
    u32 current = *gil;

    if (current < amount) {
        *gil = 0;
        return current;
    }
    *gil = current - amount;
    return amount;
}

void SystemMenuAddPartyGold(u32 amount) {
    u32* gil = &Savemap.gil;
    u32 total = *gil + amount;

    if (total < *gil) {
        *gil = -1;
    } else {
        *gil = total;
    }
}

s32 SystemMenuGetPartyGold(void) { return Savemap.gil; }

void SysMenuStoreAvatarVram(u_long* image) {
    RECT rect;
    rect.x = 0x340;
    rect.y = 0x184;
    rect.w = 0x30;
    rect.h = 0x78;
    StoreImage(&rect, image);
}

void SysMenuRestoreAvatarVram(u_long* image) {
    RECT rect;
    rect.x = 0x340;
    rect.y = 0x184;
    rect.w = 0x30;
    rect.h = 0x78;
    LoadImage(&rect, image);
}

void SysMenuStoreFontVram(u_long* image) {
    RECT rect;
    rect.x = 0x180;
    rect.y = 0;
    rect.w = 0x100;
    rect.h = 9;
    StoreImage(&rect, image);
}

void SysMenuRestoreFontVram(u_long* image) {
    RECT rect;
    rect.x = 0x180;
    rect.y = 0;
    rect.w = 0x100;
    rect.h = 9;
    LoadImage(&rect, image);
}

void SysMenuLoadCharacterClutFromRam(u_long* image) {
    RECT rect;
    rect.x = 0x100;
    rect.y = 0x1ED;
    rect.w = 0x100;
    rect.h = 3;
    LoadImage(&rect, image);
}

void SysMenuStoreCharacterClutToRam(u_long* image) {
    RECT rect;
    rect.x = 0x100;
    rect.y = 0x1ED;
    rect.w = 0x100;
    rect.h = 3;
    StoreImage(&rect, image);
}

void MENU_LoadTim(u_long* addr, s32 px, s32 py, s32 cx, s32 cy) {
    TIM_IMAGE tim;
    OpenTIM(addr);
    while (ReadTIM(&tim)) {
        if (tim.caddr) {
            tim.crect->x = cx;
            tim.crect->y = cy;
            LoadImage(tim.crect, tim.caddr);
            DrawSync(0);
        }
        if (tim.paddr) {
            tim.prect->x = px;
            tim.prect->y = py;
            LoadImage(tim.prect, tim.paddr);
            DrawSync(0);
        }
    }
}

// this function seems to be responsible of loading the characters' portrait
void SysMenuLoadAvatars(void) {
    u8 dummy[8];
    u8 buf[0x1000];
    u_long* dst;
    s32 i;
    s32* sector_off;
    s32* length;
    s32 cx, cy;

    i = 0;
    dst = (u_long*)buf;
    sector_off = &D_80048FE8->loc;
    length = &D_80048FE8->len;
    for (; i < NUM_CHARACTERS; i++) {
        SysCdromLoadFile(sector_off[i * 2], length[i * 2], dst, 0);
        cx = 0x340 + (i / 5) * 24;
        cy = 0x100 + (i % 5) * 48;
        MENU_LoadTim(dst, cx, cy, 0x180, i);
        DrawSync(0);
    }
}

void SysMenuLoadPartyPortraits(void) {
    RECT rect;
    s32 i;
    s32 portraitId;

    DrawSync(0);
    for (i = 0; i < NUM_PARTY; i++) {
        portraitId = Savemap.partyID[i];
        if (portraitId == -1) {
            continue;
        }
        rect.w = 24;
        rect.h = 48;
        rect.x = 0x340;
        rect.y = 0x100;
        if (portraitId > 4) {
            rect.x = 0x358;
        } else {
            rect.x = 0x340;
        }
        rect.y = rect.y + (portraitId % 5) * 48;
        MoveImage(&rect, 0x3C0, 0x138 + i * 48);
        DrawSync(0);
        rect.x = 0x180;
        rect.y = portraitId;
        rect.w = 0x100;
        rect.h = 1;
        MoveImage(&rect, 0x100, 0x1ED + i);
        DrawSync(0);
    }
    SysMenuStoreCharacterClutToRam((u_long*)g_PartyPortraitClut);
    DrawSync(0);
}

static void func_80026034(void) {}

s32 SysMenuGetMateriaColorByType(s32 materiaId) {
    return D_80049520[D_80049528[g_MateriaData[materiaId & 0xFF].materiaType & 0xF]];
}

// matches once D_80062F90 can be defined here as a gp-relative variable
void func_80026090(void) {
    while (SystemCdromReadChain()) {
    }
    LoadMenuOvl(YAMA_LIMTMENU);
    while (SystemCdromReadChain()) {
    }
    func_801D11A8();
    D_80062F90 = 0;
}

void func_800260DC(void) {
    RECT rect;
    u8 fontVram[0x1200];
    u8 buf[0x1000];
    u_long* dst;
    s32 i;
    s32* sector_off;
    s32* length;
    s32 charId;

    while (SystemCdromReadChain()) {
    }
    DrawSync(0);
    SysMenuStoreFontVram((u_long*)fontVram);
    DrawSync(0);
    i = 0;
    sector_off = &D_80048FE8->loc;
    length = &D_80048FE8->len;
    dst = (u_long*)buf;
    for (; i < 3; i++) {
        charId = Savemap.partyID[i];
        if (charId != 0xFF) {
            SysInitPlayerStatFromEquip(i);
            SysInitPlayerStatFromMateria((u8)i);
            SysCalcTotalLureGilPreempVal();
            SysCdromLoadFile(sector_off[charId * 2], length[charId * 2], dst, 0);
            MENU_LoadTim(dst, 0x3C0, 0x138 + i * 0x30, 0x180, i);
            DrawSync(0);
        }
    }
    rect.x = 0x180;
    rect.y = 0;
    rect.w = 0x100;
    rect.h = 3;
    StoreImage(&rect, (u_long*)g_PartyPortraitClut);
    DrawSync(0);
    SysMenuRestoreFontVram((u_long*)fontVram);
    DrawSync(0);
    VSync(6);
    while (BreakDraw() == -1) {
    }
    while (IsIdleGPU(1)) {
    }
}

void func_80026258(void) {
    s32 i;

    D_80062F90 = 0;
    InputInit();
    func_80026090();
    HandleLoadCoinTexture();
    func_800260DC();
    D_8009D7BC.unk0 = 0x80;
    D_8009D7BC.unk1 = 0x80;
    D_8009D7BC.unk14 = 0x80;
    D_8009D7BC.unk2 = 0x41;
    for (i = 0; i < 16; i++) {
        D_8009D7BC.unk4[i] = i;
    }
}

void func_800262D8(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (Savemap.partyID[i] != 0xFF && Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[i]]].accessory + 0x120 ==
                                              0x13B) { // item id of the accessory
            SystemMenuAddHpByPartyId(i, 3);
            if (g_ActiveCharacters[i].hp != g_ActiveCharacters[i].baseHp) {
                g_ActiveCharacters[i].hp &= ~1;
                Savemap.party[Savemap.partyID[i]].curHP &= ~1;
            }
        }
    }
}
