//! PSYQ=3.3 CC1=2.7.2
#include <game.h>
#ifdef PLATFORM_PSYZ
// Names another native menu overlay defines too: the native build links
// every menu overlay into one program, so each copy gets a prefix.
#define func_801D0164 EQIPMENU_func_801D0164
#define func_801D0124 EQIPMENU_func_801D0124
#endif

typedef s32 (*SortCmp)(s32, s32, s32*);
typedef void (*SortSwap)(s32, s32, s32*);

// The record behind the materia detail panel.
typedef struct {
    /* 0x00 */ u8 level;     // stars drawn filled
    /* 0x01 */ u8 numLevels; // stars drawn
    /* 0x02 */ u8 unk2[2];
    /* 0x04 */ u32 nextLevelAp;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ s16 statChange[8]; // signed change of each stat, 0 when none
    /* 0x1A */ Unk80062F7CMateriaAttribute materiaAttributes[5];
} MateriaDetail;

#define TMD_MAX_PRIMS 1

typedef struct {
    SVECTOR n0, n1, n2; // normals
    SVECTOR v0, v1, v2; // vertices
} TmdVert;              // size: 0x30

// A model read from a TMD: its triangles, and two copies of each primitive
// for the two frame buffers.
typedef struct {
    /* 0x00 */ s32 n;
    /* 0x04 */ TmdVert vert[TMD_MAX_PRIMS];
    /* 0x34 */ POLY_FT3 prim[2][TMD_MAX_PRIMS];
} TmdObject; // size: 0x74

#define copyVector(v0, v1) (v0)->vx = (v1)->vx, (v0)->vy = (v1)->vy, (v0)->vz = (v1)->vz

extern MateriaDetail D_801DF510;
extern MateriaDetail* D_80062F7C;
extern u8 D_801D84C0[];
extern MenuRect D_801D8868;
extern MenuRect D_801D8878;
extern MenuRect D_801D8888;
void SysMenuRequestAddWindow(u8* text, s8 palette);
u8* GetPartySlotWeaponMateriaSlots(s32 partyIdx);
void func_801D7FDC(void);
void func_801D7FEC(void);

extern u8 D_801D831C[][12]; // the seven stat names
extern s16 D_80062FA4;
extern u8 D_80063024;
extern u8 D_801D82A4[][12];
extern u8 D_801D8370[][12];
extern u8 D_801D8388[][12];
extern MenuRect D_801D83D0[];
extern MenuScrollbar D_801D8AF4;
extern u8 D_801D8454[][36];
extern u8 D_801D84E4[][20];
extern u8 D_801D85AC[][20];
extern s32 D_801D882C;
extern s32 D_801D88C0;
extern s32 D_801D88C4;
extern s32 D_801D88C8;
extern s32 D_801D88CC;
extern s32 D_801D88D0;
extern s32 D_801D88D4;
extern s32 D_801DF6D8;
extern s32 D_801DF6DC;
extern s32 D_801DF6E0;
extern s32 D_801DF6E4;
s32 SysMenuAddMateria(s32 materia);

extern u16 D_80062D80;
extern s32 D_80062D9C;
extern s32 D_80062F6C;
extern u8 D_80063020;
extern s32 D_801D8830;
extern MenuRect D_801D8890;
extern MenuRect D_801D8898;
extern MenuRect D_801D88A0[3];
extern MenuRect D_801D88B8;
// The code reads D_801D88E0 and D_801D88EC with the address in a register,
// which CC1 2.7.2 does for an array element and not for a plain variable.
extern u16 D_801D88E0[];
extern s32 D_801D88EC[];
extern s16 D_801D8834;      // command window: x
extern s16 D_801D8836;      // y
extern s16 D_801D883A;      // height
extern MenuRect D_801D883C; // window of the summon and enemy skill lists
extern s16 D_801D8848;      // width of the window beside it
extern s16 D_801D884A[];    // [0]: its height; then the command window width by number of columns
extern s16 D_801D8872;      // y of the description line
extern u8 D_801D8674[][20];
extern u8 D_801D88F8[0x30]; // equippable items of the chosen kind
extern MenuTable D_801D8AA0[];
extern s32 D_801D8AE8;
extern s32 D_801D8AEC;
extern s32 D_801D8AF0;
extern s32 D_801D8B04;           // number of entries in D_801D88F8
extern s32 D_801D8B0C;           // index of the character in D_801DF6C0
extern s8 D_801D8B10[2][0x3500]; // primitive buffers of the materia list
extern u8 D_80062FFC;            // attribute type of the materia on show
extern u8 D_801D83F8[][10];      // element names
extern u8 D_801D8584[];          // detail labels, 20 bytes apart
extern u8 D_801D8598[];
extern u8 D_801D8610[];
extern u8 D_801D8624[];
extern u8 D_801D8638[];
extern u8 D_801D864C[];
extern u8 D_801D86D8[][20];
extern MateriaDetail* D_801D8B08;
extern MenuTable D_801DF590[];
extern s32 D_801DF6B0;
extern s32 D_801DF6B8; // id of the materia under the cursor, or -1
extern s32 D_801DF6BC;
extern SavePartyMember* D_801DF6C0;
extern ActiveCharCommandMenu* D_801DF6C4; // the commands of the character shown
extern MenuScrollbar D_801DF6C8;          // scrollbar of the materia list
extern u8 D_801DF6E8;
extern u8 D_801DF6EC[9];

s32 SysMenuDrawCursor(s32 x, s32 y);
void SysMenuDrawAvatar(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void SysMenuDrawCharNameLvHpMpByPartyId(s32, s32, s32);
void SysMenuDrawDigitsWithLeadingZeroes(s32 x, s32 y, s32 value, s32 digits, s32 color);
void SysMenuDrawDigitsWithoutLeadingZeroes(s32 x, s32 y, s32 value, s32 digits, s32 color);
void SysMenuDrawScrollbar(MenuScrollbar* bar);
void SysMenuDrawScrollbarTrack(RECT* rect);
void SysMenuDrawSingleFontLetter(s32 x, s32 y, s32 letter, s32 color);
void SysMenuDrawTexturedRect(s16 x, s16 y, u8 u, u8 v, s16 w, s16 h, s16 clutY, s16 semiTrans);
void SysMenuDrawWindow(MenuRect* window);
void SysMenuSetWindowRect(MenuRect* rect, s32 x, s32 y, s32 w, s32 h);

u8* GetPartySlotArmorMateriaSlots(s32 partyIdx);
void SysAddMateriaReplacingLowest(s32 materia);
void SysMenuAddItem(s32 item);
u16 SysMenuRemoveItem(s32 item);
void SysMenuDrawMenuList(s32 bufferIdx);
void SysMenuLoadMenuFileById(s32 menuId);
const char* func_80021280(s32 itemId);
void func_800254D8(void);
void SysParseMateriaEquip(u32 materia);
const char* func_80021258(s32 materiaId); // the name of a materia

void func_801D1D5C(s32 materia, s32 scroll, DRAWENV* drawEnv);
void func_801D26A4(s32 x, s32 y, s32 index, s32 partyIdx, s32 kind);
s32 func_801D2A94(s32 base, s32 count, SortCmp cmp, SortSwap swap);
const char* func_801D2EBC(s32 kind, s32 index);
void func_801D3074(AttackData* attacks);
void func_801D4760(s32 tableIdx);
s32 func_801D2CF8(u8 keyA, u8 keyB, u32 valueA, u32 valueB);
s16 func_801D2D40(u16 slotA, u16 slotB, s32* base);
void func_801D827C(s32 arg0, s32 arg1);

// Plays a menu sound effect.
void func_801D0124(u16 soundEffectId) {
    g_AkaoCmd.opcode = AKAO_PLAY_MENU_SOUND;
    g_AkaoCmd.params[0] = soundEffectId;
    g_AkaoCmd.params[1] = soundEffectId;
    AkaoExec();
}

void func_801D0164(void) { func_8001F6AC(); }

// Draws the eight materia slots of a weapon or armor at (x, y): the links
// between paired slots, then the slot frames, then the bar behind them.
void func_801D0184(s32 x, s32 y, u8* slots) {
    RECT rect;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (slots[i] != 0) {
            if (slots[i] == 3 || slots[i] == 7) {
                SysMenuDrawTexturedRect(x + i * 0x10 - 8, y, 0x70, 0x30, 0x10, 0x10, 1, 0);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (slots[i] != 0) {
            if (slots[i] >= 5) {
                SysMenuDrawTexturedRect(x + i * 0x10, y, 0x80, 0x30, 0x10, 0x10, 1, 0);
            } else {
                SysMenuDrawTexturedRect(x + i * 0x10, y, 0x70, 0x20, 0x10, 0x10, 1, 0);
            }
        }
    }
    rect.x = x - 2;
    rect.y = y;
    rect.w = 0x80;
    rect.h = 0xB;
    SysMenuDrawScrollbarTrack(&rect);
    SysMenuSetDrawMode(0, 1, 0x1F, NULL);
}

// Lists in D_801D88F8 the weapons (kind 0), armors (kind 1) or accessories
// (kind 2) of the inventory that the character of party slot D_801D8AE8 can
// equip, as indices into the kernel table. Stores the count in D_801D8B04 and
// fills the rest of the 48 entries with 0xFF.
void func_801D0314(s32 kind) {
    s32 i;
    s32 count;
    s32 id;

    switch (kind) {
    case 0:
        for (i = 0, count = 0; i < MAX_INVENTORY_COUNT; i++) {
            if (Savemap.inventory[i] != 0xFFFF) {
                id = Savemap.inventory[i] & 0x1FF;
                if (id >= 0x80 && id < 0x100) {
                    id -= 0x80;
                    if ((g_WeaponTable[id].equipMask >> Savemap.partyID[D_801D8AE8]) & 1) {
                        D_801D88F8[count++] = id;
                    }
                }
            }
        }
        break;
    case 1:
        for (i = 0, count = 0; i < MAX_INVENTORY_COUNT; i++) {
            if (Savemap.inventory[i] != 0xFFFF) {
                id = Savemap.inventory[i] & 0x1FF;
                if (id >= 0x100 && id < 0x120) {
                    id -= 0x100;
                    if ((g_ArmorTable[id].equipMask >> Savemap.partyID[D_801D8AE8]) & 1) {
                        D_801D88F8[count++] = id;
                    }
                }
            }
        }
        break;
    case 2:
        for (i = 0, count = 0; i < MAX_INVENTORY_COUNT; i++) {
            if (Savemap.inventory[i] != 0xFFFF) {
                id = Savemap.inventory[i] & 0x1FF;
                if (id >= 0x120 && id < 0x160) {
                    id -= 0x120;
                    if ((g_AccessoryTable[id].equipMask >> Savemap.partyID[D_801D8AE8]) & 1) {
                        D_801D88F8[count++] = id;
                    }
                }
            }
        }
        break;
    }
    D_801D8B04 = count;
    for (; count < 0x30; count++) {
        D_801D88F8[count] = 0xFF;
    }
}

// Sets up the two cursor tables of this menu (3 rows, then 8 of 16 rows) and
// clears its state.
void func_801D0574(void) {
    D_801D8AE8 = D_80062F6C;
    D_801D8AEC = 0;
    D_801D8AF0 = 0;
    SysMenuSetCursorMovement(&D_801D8AA0[0], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0);
    SysMenuSetCursorMovement(&D_801D8AA0[1], 0, 0, 1, 8, 0, 0, 1, 0x10, 0, 0, 0, 0, 0);
}

void func_801D064C(void) {}

// Draws the seven stat names and the stats of the equipped weapon and armor.
// While an item is highlighted (D_801D8AEC), it also draws the stats with that
// item, in color 6 where a stat rises and color 2 where it falls.
void func_801D0654(s32 x, s32 y) {
    s32 oldDefense;
    s32 oldDefensePercent;
    s32 oldMagicDefense;
    s32 oldMagicDefensePercent;
    s32 magicDefensePercent;
    s32 i;
    s32 partyId;
    s32 memberId;
    u8 weaponId;
    u8 armorId;
    s32 digitsX;
    s32 color;
    s32 attack;
    s32 attackPercent;
    s32 defense;
    s32 defensePercent;
    s32 magicDefense;
    s32 oldAttack;
    s32 oldAttackPercent;
    s32 magicAttack;
    s32 oldMagicAttack;

    partyId = Savemap.partyID[D_801D8AE8];
    for (i = 0; i < 7; i++) {
        SysMenuDrawString(x, y + i * 12 - 3, D_801D831C[i], 5);
    }
    for (i = 0; i < 7; i++) {
        SysMenuDrawSingleFontLetter(x + 0x74, y + i * 12, 0xDA, 5);
    }
    digitsX = x + 0x58;
    memberId = g_BattleCharIdToCharId[partyId];
    weaponId = Savemap.party[memberId].weapon;
    attack = g_WeaponTable[weaponId].attack;
    attackPercent = g_WeaponTable[weaponId].attackPercent;
    magicAttack = 0;
    armorId = Savemap.party[memberId].armor;
    defense = g_ArmorTable[armorId].defense;
    defensePercent = g_ArmorTable[armorId].defensePercent;
    magicDefense = g_ArmorTable[armorId].magicDefense;
    magicDefensePercent = g_ArmorTable[armorId].magicDefensePercent;
    oldAttack = attack;
    oldAttackPercent = attackPercent;
    oldDefense = defense;
    oldDefensePercent = defensePercent;
    oldMagicDefense = magicDefense;
    oldMagicDefensePercent = magicDefensePercent;
    oldMagicAttack = magicAttack;
    SysMenuDrawDigitsWithoutLeadingZeroes(digitsX, y, attack, 3, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(digitsX, y + 12, attackPercent, 3, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(digitsX, y + 24, defense, 3, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(digitsX, y + 36, defensePercent, 3, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(digitsX, y + 48, magicAttack, 3, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(digitsX, y + 60, magicDefense, 3, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(digitsX, y + 72, magicDefensePercent, 3, 7);
    if (D_801D8AEC != 0) {
        if (D_801D8AA0[0].row != 2) {
            switch (D_801D8AA0[0].row) {
            case 0:
                weaponId = D_801D88F8[D_801D8AA0[1].row + D_801D8AA0[1].rowOffset];
                attack = g_WeaponTable[weaponId].attack;
                attackPercent = g_WeaponTable[weaponId].attackPercent;
                break;
            case 1:
                armorId = D_801D88F8[D_801D8AA0[1].row + D_801D8AA0[1].rowOffset];
                defense = g_ArmorTable[armorId].defense;
                defensePercent = g_ArmorTable[armorId].defensePercent;
                magicDefense = g_ArmorTable[armorId].magicDefense;
                magicDefensePercent = g_ArmorTable[armorId].magicDefensePercent;
                break;
            }
        }
        if (oldAttack < attack) {
            color = 6;
        } else if (attack < oldAttack) {
            color = 2;
        } else {
            color = 7;
        }
        SysMenuDrawDigitsWithoutLeadingZeroes(x + 0x82, y + 0, attack, 3, color);
        if (oldAttackPercent < attackPercent) {
            color = 6;
        } else if (attackPercent < oldAttackPercent) {
            color = 2;
        } else {
            color = 7;
        }
        SysMenuDrawDigitsWithoutLeadingZeroes(x + 0x82, y + 12, attackPercent, 3, color);
        if (oldDefense < defense) {
            color = 6;
        } else if (defense < oldDefense) {
            color = 2;
        } else {
            color = 7;
        }
        SysMenuDrawDigitsWithoutLeadingZeroes(x + 0x82, y + 24, defense, 3, color);
        if (oldDefensePercent < defensePercent) {
            color = 6;
        } else if (defensePercent < oldDefensePercent) {
            color = 2;
        } else {
            color = 7;
        }
        SysMenuDrawDigitsWithoutLeadingZeroes(x + 0x82, y + 36, defensePercent, 3, color);
        if (oldMagicAttack < magicAttack) {
            color = 6;
        } else if (magicAttack < oldMagicAttack) {
            color = 2;
        } else {
            color = 7;
        }
        SysMenuDrawDigitsWithoutLeadingZeroes(x + 0x82, y + 48, magicAttack, 3, color);
        if (oldMagicDefense < magicDefense) {
            color = 6;
        } else if (magicDefense < oldMagicDefense) {
            color = 2;
        } else {
            color = 7;
        }
        SysMenuDrawDigitsWithoutLeadingZeroes(x + 0x82, y + 60, magicDefense, 3, color);
        if (oldMagicDefensePercent < magicDefensePercent) {
            color = 6;
        } else if (magicDefensePercent < oldMagicDefensePercent) {
            color = 2;
        } else {
            color = 7;
        }
        SysMenuDrawDigitsWithoutLeadingZeroes(x + 0x82, y + 72, magicDefensePercent, 3, color);
    }
}

// Draws the equipment screen and handles its input: the list of equippable
// items, the materia slots and growth of the highlighted item, the equipped
// items, and the swap of weapon, armor or accessory. It is declared s32 and
// returns no value: v0 stays live at the exit, as in the original.
s32 func_801D0BD0(s32 frame) {
    s32 unused[2];
    RECT rect;
    SavePartyMember* party;
    u8* slots;
    s32 characterId;
    s32 i;
    s32 slot;
    s32 rows;
    s32 item;
    s32 growth;
    s32 rowY;
    s32 scrollY;
    const char* name;
    u8* text;

    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    characterId = g_BattleCharIdToCharId[Savemap.partyID[D_801D8AE8]];
    party = Savemap.party;
    if (D_801D8AEC == 1) {
        if (D_801D8B04 >= 9) {
            D_801D8AF4.visibleRows = 8;
            D_801D8AF4.totalRows = D_801D8B04;
            D_801D8AF4.track.x = 0x160;
            D_801D8AF4.track.y = 0x55;
            D_801D8AF4.track.w = 10;
            D_801D8AF4.track.h = 0x85;
            D_801D8AF4.topRow = D_801D8AA0[1].rowOffset;
            SysMenuDrawScrollbar(&D_801D8AF4);
        }
        SysMenuUnkNoop(9);
        rows = 8;
        if (D_801D8B04 < 9) {
            rows = D_801D8B04;
        }
        if (D_801D8AA0[1].scrolling != 0) {
            rows++;
        }
        for (i = 0; i < rows; i++) {
            switch (D_801D8AA0[0].row) {
            case 0:
                item = D_801D88F8[i + D_801D8AA0[1].rowOffset] + 0x80;
                break;
            case 1:
                item = D_801D88F8[i + D_801D8AA0[1].rowOffset] + 0x100;
                break;
            case 2:
                item = D_801D88F8[i + D_801D8AA0[1].rowOffset] + 0x120;
                break;
            }
            name = func_80021280(item);
            rowY = i * 16;
            scrollY = D_801D8AA0[1].scrollAnimY * 4 + 0x5A;
            SysMenuDrawString(0xF6, rowY + scrollY, name, 7);
        }
    }
    rect.x = 0xB2;
    rect.y = 0x55;
    rect.w = 0xBA;
    rect.h = 0x85;
    SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
    switch (D_801D8AEC) {
    case 0:
        SysMenuDrawCursor(0x7C, D_801D8AA0[0].row * 16 + 0xD);
        if (D_801D8AA0[0].row != 2) {
            SysMenuDrawString(0x10, D_801D83D0[2].y + 10, D_801D8370[0], 5);
            SysMenuDrawString(0x10, D_801D83D0[2].y + 30, D_801D8370[1], 5);
            switch (D_801D8AA0[0].row) {
            case 0:
                item = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801D8AE8]]].weapon;
                func_801D0184(0x5C, D_801D83D0[2].y + 10, g_WeaponTable[item].materiaSlot);
                growth = g_WeaponTable[item].materiaGrowth;
                break;
            case 1:
                item = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801D8AE8]]].armor;
                func_801D0184(0x5C, D_801D83D0[2].y + 10, g_ArmorTable[item].materiaSlot);
                growth = g_ArmorTable[item].materiaGrowth;
                break;
            }
            if (growth < 4) {
                if (growth < 0) {
                    growth = 4;
                }
            } else {
                growth = 4;
            }
            SysMenuDrawString(
                0x92 - SysGetSingleStringWidth(D_801D8388[growth]) / 2, D_801D83D0[2].y + 30, D_801D8388[growth], 7);
        }
        break;
    case 1:
        if (frame & 2) {
            SysMenuDrawCursor(0x7C, D_801D8AA0[0].row * 16 + 0xD);
        }
        SysMenuDrawCursor(0xDD, D_801D8AA0[1].row * 16 + 0x5C);
        if (D_801D8AA0[0].row != 2) {
            SysMenuDrawString(0x10, D_801D83D0[2].y + 10, D_801D8370[0], 5);
            SysMenuDrawString(0x10, D_801D83D0[2].y + 30, D_801D8370[1], 5);
            switch (D_801D8AA0[0].row) {
            case 0:
                item = D_801D88F8[D_801D8AA0[1].row + D_801D8AA0[1].rowOffset];
                func_801D0184(0x5C, D_801D83D0[2].y + 10, g_WeaponTable[item].materiaSlot);
                growth = g_WeaponTable[item].materiaGrowth;
                break;
            case 1:
                item = D_801D88F8[D_801D8AA0[1].row + D_801D8AA0[1].rowOffset];
                func_801D0184(0x5C, D_801D83D0[2].y + 10, g_ArmorTable[item].materiaSlot);
                growth = g_ArmorTable[item].materiaGrowth;
                break;
            }
            if (growth < 4) {
                if (growth < 0) {
                    growth = 4;
                }
            } else {
                growth = 4;
            }
            SysMenuDrawString(
                0x92 - SysGetSingleStringWidth(D_801D8388[growth]) / 2, D_801D83D0[2].y + 30, D_801D8388[growth], 7);
        }
        break;
    }
    SysMenuUnkNoop(8);
    for (i = 0; i < 3; i++) {
        SysMenuDrawString(0x96, i * 16 + 11, D_801D82A4[i], 5);
    }
    func_801D0654(0x20, D_801D83D0[3].y + 12);
    setRECT(&rect, 0, 0, 0x100, 0x100);
    SysMenuSetDrawMode(0, 1, 0x7F, &rect);
    SysMenuDrawCharNameLvHpMpByPartyId(0x42, 0xD, D_801D8AE8);
    SysMenuDrawAvatar(0xA, 9, 0x30, 0x30, 0, D_801D8AE8 * 0x30 + 0x38, 0x30, 0x30, D_801D8AE8 + 0xD, 0);
    setRECT(&rect, 0, 0, 0x100, 0x100);
    SysMenuSetDrawMode(0, 1, 0x7F, &rect);
    SysMenuUnkNoop(10);
    SysMenuDrawString(0xB6, 11, func_80021280(party[characterId].weapon + 0x80), 7);
    SysMenuDrawString(0xB6, 27, func_80021280(party[characterId].armor | 0x100), 7);
    if (party[characterId].accessory != 0xFF) {
        SysMenuDrawString(0xB6, 43, func_80021280(party[characterId].accessory + 0x120), 7);
    }
    if (D_801D8AEC == 1) {
        switch (D_801D8AA0[0].row) {
        case 0:
            SysMenuDrawString(
                24, D_801D83D0[1].y + 6,
                SysKernGetString(4, D_801D88F8[D_801D8AA0[1].rowOffset + D_801D8AA0[1].row] + 0x80, 0), 7);
            break;
        case 1:
            SysMenuDrawString(
                24, D_801D83D0[1].y + 6,
                SysKernGetString(4, D_801D88F8[D_801D8AA0[1].rowOffset + D_801D8AA0[1].row] | 0x100, 0), 7);
            break;
        case 2:
            SysMenuDrawString(
                24, D_801D83D0[1].y + 6,
                SysKernGetString(4, D_801D88F8[D_801D8AA0[1].rowOffset + D_801D8AA0[1].row] + 0x120, 0), 7);
            break;
        }
    } else {
        switch (D_801D8AA0[0].row) {
        case 0:
            SysMenuDrawString(
                24, D_801D83D0[1].y + 6,
                SysKernGetString(
                    4, Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801D8AE8]]].weapon + 0x80, 0),
                7);
            break;
        case 1:
            SysMenuDrawString(
                24, D_801D83D0[1].y + 6,
                SysKernGetString(
                    4, Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801D8AE8]]].armor | 0x100, 0),
                7);
            break;
        case 2:
            if (Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801D8AE8]]].accessory != 0xFF) {
                SysMenuDrawString(
                    24, D_801D83D0[1].y + 6,
                    SysKernGetString(
                        4, Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801D8AE8]]].accessory + 0x120, 0),
                    7);
            }
            break;
        }
    }
    for (slot = 0; slot < 5; slot++) {
        SysMenuDrawWindow(&D_801D83D0[slot]);
    }
    if (SysMenuGetMenuListState() != 0) {
        return;
    }
    SysMenuHandleButtons(&D_801D8AA0[D_801D8AEC]);
    switch (D_801D8AEC) {
    case 0:
        if (g_Pad0KeysRepeat & 4) {
            do {
                D_801D8AE8--;
                if (D_801D8AE8 < 0) {
                    D_801D8AE8 = 2;
                }
            } while (Savemap.partyID[D_801D8AE8] == 0xFF);
        } else if (g_Pad0KeysRepeat & 8) {
            do {
                D_801D8AE8++;
                if (D_801D8AE8 >= 3) {
                    D_801D8AE8 = 0;
                }
            } while (Savemap.partyID[D_801D8AE8] == 0xFF);
        }
        if (g_Pad0KeysRepeat & 0x40) {
            if (D_801D8AF0 == 0 || (D_80062FA4 == 0 && D_80063024 == 0)) {
                func_801D0124(4);
                SysMenuSetMenuListAnimation(5, 0);
                SysMenuLoadMenuFileById(0);
            } else {
                func_801D0124(1);
                SysMenuSetMenuListAnimation(4, 3);
                SysMenuLoadMenuFileById(3);
                D_80062F6C = D_801D8AE8;
            }
        } else if (g_Pad0KeysPressed & 0x20) {
            func_801D0314(D_801D8AA0[0].row);
            if (D_801D8B04 == 0 || (Savemap.memory_bank_3[0x6F] & 1)) {
                func_801D0124(3);
            } else {
                func_801D0124(1);
                D_801D8AEC = 1;
                rows = 8;
                if (D_801D8B04 < 9) {
                    rows = D_801D8B04;
                }
                SysMenuSetCursorMovement(&D_801D8AA0[1], 0, 0, 1, rows, 0, 0, 1, D_801D8B04, 0, 0, 0, 0, 0);
            }
        } else if ((g_Pad0KeysRepeat & 0x80) && (D_80062FA4 != 0 || D_80063024 != 0)) {
            func_801D0124(1);
            SysMenuSetMenuListAnimation(4, 3);
            SysMenuLoadMenuFileById(3);
            D_80062F6C = D_801D8AE8;
        } else if ((g_Pad0KeysRepeat & 0x10) && !(Savemap.memory_bank_3[0x6F] & 1) && D_801D8AA0[0].row == 2) {
            func_801D0124(4);
            if (party[characterId].accessory != 0xFF) {
                SysMenuAddItem((party[characterId].accessory + 0x120) | 0x200);
            }
            party[characterId].accessory = 0xFF;
            SysInitPlayerStatFromEquip(D_801D8AE8);
            SysInitPlayerStatFromMateria((u8)D_801D8AE8);
            SysCalcTotalLureGilPreempVal();
        }
        break;
    case 1:
        if (g_Pad0KeysPressed & 0x20) {
            func_801D0124(0x1BF);
            D_801D8AEC = 0;
            item = D_801D88F8[D_801D8AA0[1].row + D_801D8AA0[1].rowOffset];
            switch (D_801D8AA0[0].row) {
            case 0:
                growth = party[characterId].weapon;
                party[characterId].weapon = item;
                slots = g_WeaponTable[item].materiaSlot;
                item += 0x80;
                D_801D8AF0 = 1;
                growth += 0x80;
                for (slot = 0; slot < 8; slot++) {
                    if (slots[slot] == 0 && party[characterId].materia_weapon[slot] != -1) {
                        func_800254D8();
                        SysAddMateriaReplacingLowest(party[characterId].materia_weapon[slot]);
                        func_800254D8();
                        party[characterId].materia_weapon[slot] = -1;
                    }
                }
                SysMenuAddItem(growth | 0x200);
                break;
            case 1:
                growth = party[characterId].armor;
                party[characterId].armor = item;
                item += 0x100;
                D_801D8AF0 = 1;
                growth += 0x100;
                slots = GetPartySlotArmorMateriaSlots(D_801D8AE8);
                for (slot = 0; slot < 8; slot++) {
                    if (slots[slot] == 0 && party[characterId].materia_armor[slot] != -1) {
                        func_800254D8();
                        SysAddMateriaReplacingLowest(party[characterId].materia_armor[slot]);
                        func_800254D8();
                        party[characterId].materia_armor[slot] = -1;
                    }
                }
                SysMenuAddItem(growth | 0x200);
                break;
            case 2:
                growth = party[characterId].accessory;
                party[characterId].accessory = item;
                if (growth != 0xFF) {
                    growth += 0x120;
                    SysMenuAddItem(growth | 0x200);
                }
                item += 0x120;
                break;
            }
            SysMenuRemoveItem(item | 0x200);
            SysInitPlayerStatFromEquip(D_801D8AE8);
            SysInitPlayerStatFromMateria((u8)D_801D8AE8);
            SysCalcTotalLureGilPreempVal();
        } else if (g_Pad0KeysPressed & 0x40) {
            D_801D8AEC = 0;
        }
        break;
    }
}

void func_801D1B8C(void) {}

// Plays a menu sound effect.
void func_801D1B94(u16 soundEffectId) {
    g_AkaoCmd.opcode = AKAO_PLAY_MENU_SOUND;
    g_AkaoCmd.params[0] = soundEffectId;
    g_AkaoCmd.params[1] = soundEffectId;
    AkaoExec();
}

// Returns 1 when value is negative.
s32 func_801D1BD4(s32 value) { return value < 0; }

// Returns the absolute value.
s32 func_801D1BDC(s32 value) {
    if (value < 0) {
        value = -value;
    }
    return value;
}

// Draws one line for each stat that the materia changes: its name, a plus or
// minus sign, the two-digit amount, and a percent sign for the last two stats.
void func_801D1BF4(void) {
    s32 i;
    s32 row;
    s32 color;

    row = 0;
    for (i = 0; i < 8; i++) {
        if (D_801D8B08->statChange[i] != 0) {
            if (func_801D1BD4(D_801D8B08->statChange[i])) {
                SysMenuDrawSingleFontLetter(0xB4, row * 11 + 0x9A, 0xE1, 7);
                color = 2;
            } else {
                SysMenuDrawSingleFontLetter(0xB4, row * 11 + 0x9A, 0xB3, 7);
                color = 6;
            }
            SysMenuDrawDigitsWithLeadingZeroes(
                0xBC, row * 11 + 0x9A, func_801D1BDC(D_801D8B08->statChange[i]), 2, color);
            SysMenuSetDrawMode(0, 1, 0x1F, NULL);
            SysMenuDrawString(0x78, row * 11 + 0x98, D_801D8674[i], 7);
            if (i >= 6) {
                SysMenuDrawSingleFontLetter(0xCA, row * 11 + 0x9A, 0xD3, 7);
            }
            row++;
        }
    }
    SysMenuSetDrawMode(0, 1, 0x1F, NULL);
}

// Draws the materia detail panel, with the learned enemy skills.
void func_801D1D5C(s32 materia, s32 scroll, DRAWENV* drawEnv) {
    RECT rect;
    s32 materiaId;
    s32 color;
    s32 i;
    s32 j;
    s32 row;
    s32 skill;
    s32 skills;
    s32 offset;

    materiaId = materia & 0xFF;
    if (materia == -1) {
        return;
    }
    SysKernGetString(8, 11, 8);
    // The element index shares j with the Enemy Skill columns below.
    j = g_MateriaData[materiaId].elementIndex;
    if (j < 9) {
        SysMenuDrawString(0x18, 0x72, D_801D83F8[j], 6);
    }
    SysMenuDrawString(0x18, 0x64, func_80021258(materiaId), 7);
    color = SysMenuGetMateriaColorByType(materiaId);
    SysMenuDrawTexturedRect(8, 0x63, 0x80, 0x20, 0x10, 0x10, (s16)color, 0);
    if (materiaId != 0x30 && materiaId != 0x49 && materiaId != 0x5A && materiaId != 0x2C) {
        for (i = 0; i < D_801D8B08->numLevels; i++) {
            if (i < D_801D8B08->level) {
                SysMenuDrawTexturedRect(i * 15 + 0x7C, 0x63, 0x90, 0x20, 16, 16, (s16)color, 0);
            } else {
                SysMenuDrawTexturedRect(i * 15 + 0x7C, 0x63, 0x90, 0x30, 16, 16, (s16)color, 0);
            }
        }
        SysMenuDrawDigitsWithoutLeadingZeroes(0x96, 0x7E, D_801D8B08->nextLevelAp, 7, 7);
        if (((u32)materia >> 8) != 0xFFFFFF) {
            SysMenuDrawDigitsWithoutLeadingZeroes(0x8F, 0x72, (u32)materia >> 8, 8, 7);
            SysMenuSetDrawMode(0, 1, 0x1F, NULL);
        } else {
            SysMenuSetDrawMode(0, 1, 0x1F, NULL);
            SysMenuDrawString(0x96, 0x72, D_801D8598, 7);
        }
        SysMenuDrawString(0x3C, 0x7E, D_801D8584, 5);
        SysMenuDrawString(0x70, 0x8C, D_801D8584 - 0x64, 5);
        SysMenuDrawString(0x7C, 0x72, D_801D8584 - 0x14, 5);
        SysMenuDrawString(8, 0x8C, D_801D8584 - 0x78, 5);
        SysMenuDrawString(0x70, 0x8C, D_801D8584 - 0x64, 5);
        switch (D_80062FFC) {
        case 1:
            for (i = 0, row = 0; i < 5; i++) {
                if (D_801D8B08->materiaAttributes[i].value != 0xFF) {
                    color = D_801D8B08->materiaAttributes[i].selected ? 7 : 0;
                    SysMenuDrawString(
                        0x18, row * 12 + 0x98, SysKernGetString(0, D_801D8B08->materiaAttributes[i].value, 8), color);
                    row++;
                }
            }
            break;
        case 2:
            SysMenuDrawString(0x14, 0x98, SysKernGetString(1, D_801D8B08->materiaAttributes[0].value, 8), 7);
            break;
        case 3:
        case 0x13:
            for (i = 0, row = 0; i < 5; i++) {
                if (D_801D8B08->materiaAttributes[i].value != 0xFF) {
                    color = D_801D8B08->materiaAttributes[i].selected ? 7 : 0;
                    SysMenuDrawString(
                        0x18, row * 12 + 0x98, SysKernGetString(5, D_801D8B08->materiaAttributes[i].value, 8), color);
                    row++;
                }
            }
            break;
        default:
            switch (materiaId) {
            case 0:
                SysMenuDrawString(0x12, 0x98, D_801D86D8[4], 7);
                SysMenuDrawDigitsWithLeadingZeroes(84, 0x9A, D_801D8B08->materiaAttributes[0].selected, 2, 6);
                SysMenuDrawSingleFontLetter(76, 0x9A, 0xB3, 7);
                SysMenuDrawSingleFontLetter(98, 0x9A, 0xD3, 7);
                break;
            case 1:
                SysMenuDrawString(0x12, 0x98, D_801D86D8[3], 7);
                SysMenuDrawDigitsWithLeadingZeroes(84, 0x9A, D_801D8B08->materiaAttributes[0].selected, 2, 6);
                SysMenuDrawSingleFontLetter(76, 0x9A, 0xB3, 7);
                SysMenuDrawSingleFontLetter(98, 0x9A, 0xD3, 7);
                break;
            case 2:
                SysMenuDrawString(0x12, 0x98, D_801D8610, 7);
                SysMenuDrawDigitsWithLeadingZeroes(86, 0x9A, D_801D8B08->materiaAttributes[0].selected, 2, 6);
                SysMenuDrawSingleFontLetter(78, 0x9A, 0xB3, 7);
                SysMenuDrawSingleFontLetter(100, 0x9A, 0xD3, 7);
                break;
            case 3:
                SysMenuDrawString(0x12, 0x98, D_801D8638, 7);
                SysMenuDrawDigitsWithLeadingZeroes(68, 0x9A, D_801D8B08->materiaAttributes[0].selected, 2, 6);
                SysMenuDrawSingleFontLetter(60, 0x9A, 0xB3, 7);
                SysMenuDrawSingleFontLetter(82, 0x9A, 0xD3, 7);
                break;
            case 4:
                SysMenuDrawString(0x12, 0x98, D_801D864C, 7);
                SysMenuDrawDigitsWithLeadingZeroes(60, 0x9A, D_801D8B08->materiaAttributes[0].selected, 2, 6);
                SysMenuDrawSingleFontLetter(52, 0x9A, 0xB3, 7);
                SysMenuDrawSingleFontLetter(74, 0x9A, 0xD3, 7);
                break;
            case 16:
                SysMenuDrawString(0x12, 0x98, D_801D8624, 7);
                SysMenuDrawDigitsWithLeadingZeroes(68, 0x9A, D_801D8B08->materiaAttributes[0].selected, 3, 6);
                SysMenuDrawSingleFontLetter(61, 0x9A, 0xB3, 7);
                SysMenuDrawSingleFontLetter(89, 0x9A, 0xD3, 7);
                break;
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
                SysMenuDrawString(0x12, 0x98, D_801D86D8[materiaId], 7);
                break;
            default:
                SysMenuDrawString(0x12, 0x98, func_80021258(materiaId), 7);
                break;
            }
            SysMenuSetDrawMode(0, 1, 0x1F, NULL);
            break;
        }
        func_801D1BF4();
    } else {
        switch (materiaId) {
        case 0x49:
        case 0x5A:
            break;
        case 0x2C:
            SysMenuSetDrawMode(0, 1, 0x1F, NULL);
            rect.x = 0;
            rect.y = 5;
            rect.w = 0x16C;
            rect.h = 0xDB;
            SysMenuSetDrawenv(drawEnv, &rect);
            skills = materia >> 8;
            for (i = 0; i < 7; i++) {
                for (j = 0; j < 2; j++) {
                    row = i * 12;
                    skill = i * 2 + j + scroll / 12 * 2;
                    skill %= 24;
                    offset = scroll % 12 - 0x90;
                    if ((skills >> skill) & 1) {
                        SysMenuDrawString(j != 0 ? 0x7A : 0x1D, row - offset, SysKernGetString(2, skill, 8), 7);
                    }
                }
            }
            rect.x = 0x18;
            rect.y = 0x8F;
            rect.w = 0xB4;
            rect.h = 0x49;
            SysMenuSetDrawenv(drawEnv, &rect);
            rect.x = 0x18;
            rect.y = 0x8E;
            rect.w = 0xB4;
            rect.h = 0x4B;
            SysMenuDrawScrollbarTrack(&rect);
            for (i = 0; i < 24; i++) {
                if ((skills >> i) & 1) {
                    SysMenuDrawTexturedRect(i % 12 * 15 + 24, i / 12 * 13 + 0x73, 0x90, 0x20, 16, 16, (s16)color, 0);
                } else {
                    SysMenuDrawTexturedRect(i % 12 * 15 + 24, i / 12 * 13 + 0x73, 0x90, 0x30, 16, 16, (s16)color, 0);
                }
            }
            SysMenuSetDrawMode(0, 1, 0x1F, NULL);
            break;
        }
    }
}

// Draws the selected spell's MP cost and remaining uses beside the list.
void func_801D26A4(s32 x, s32 y, s32 index, s32 partyIdx, s32 kind) {
    MagicRecord* magic;
    x += 12;
    SysMenuDrawTexturedRect(x + 3, y, 0, 0x10, 0x28, 0x10, 1, 0);
    switch (kind) {
    case 0:
        magic = g_ActiveCharacters[partyIdx].enabledMagic;
        if (magic[index].id == 0xFF) {
            break;
        }
        if (magic[index].quadraAttacksLeft != 0) {
            SysMenuSetDrawMode(0, 1, 0x3F, NULL);
            SysMenuDrawString(x - 5, y + 0x27, SysKernGetString(5, 0xE, 8), 7);
        }
        break;
    case 1:
        magic = &g_ActiveCharacters[partyIdx].enabledMagic[NUM_MAGICS];
        break;
    case 2:
        magic = &g_ActiveCharacters[partyIdx].enabledMagic[NUM_MAGICS + 16];
        break;
    }
    if (magic[index].id != 0xFF) {
        if (kind != 2) {
            if (magic[index].allAttacksLeft != 0) {
                SysMenuSetDrawMode(0, 1, 0x3F, NULL);
                SysMenuDrawString(x - 5, y + 0x1C, SysKernGetString(5, 0xF, 8), 7);
                if (magic[index].allAttacksLeft != 0xFF) {
                    // The original passes a sixth argument here and in the quadra count below.
                    ((void (*)())SysMenuDrawDigitsWithoutLeadingZeroes)(
                        x + 0x13, y + 0x1E, magic[index].allAttacksLeft, 2, 7, 0);
                } else {
                    SysMenuDrawTexturedRect(x + 0x13, y + 0x1E, 0x90, 0x60, 0x10, 8, 6, 0);
                }
                SysMenuDrawTexturedRect(x + 0x23, y + 0x1E, 0x78, 8, 8, 8, 7, 0);
            }
            if (magic[index].quadraAttacksLeft != 0) {
                if (magic[index].quadraAttacksLeft != 0xFF) {
                    ((void (*)())SysMenuDrawDigitsWithoutLeadingZeroes)(
                        x + 0x13, y + 0x2A, magic[index].quadraAttacksLeft, 2, 7, 0);
                } else {
                    SysMenuDrawTexturedRect(x + 0x13, y + 0x2A, 0x90, 0x60, 0x10, 8, 6, 0);
                }
                SysMenuDrawTexturedRect(x + 0x23, y + 0x2A, 0x78, 8, 8, 8, 7, 0);
            }
        }
        SysMenuDrawDigitsWithoutLeadingZeroes(x, y + 0x12, magic[index].mpCost, 3, 7);
    }
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 0x19, y + 0x12, g_ActiveCharacters[partyIdx].mp, 3, 7);
    SysMenuDrawTexturedRect(x + 0x15, y + 0x12, 0xD8, 0, 4, 8, 1, 0);
}

// Swap the two 32-bit values pointed to by left and right.
void func_801D2A80(s32* left, s32* right) {
    s32 valRight = *right;
    s32 valLeft = *left;
    *left = valRight;
    *right = valLeft;
}

// Sorts count slots with the cmp and swap callbacks. The same function as
// Quicksort in itemmenu.c, and the same body: an explicit 64-deep bounds
// stack, the smaller partition first. Returns 1 when done, 0 when the bounds
// stack is full. The gotos and the temporaries come with that body.
s32 func_801D2A94(s32 base, s32 count, SortCmp cmp, SortSwap swap) {
    s32 stack[128];
    s32 tmp4;
    s32 tmp5;
    s32 j;
    s32 lo;
    s32 i;
    int tmp;
    s32 tmp3;
    s32* stackPtr;
    s32 depth;
    s32 cont;
    int tmp2;
    s32 va1;

    if (((u32)count) >= 2U) {
        goto body;
    }
    return 1;
ret0:
    return 0;

    do {
    body:
        depth = 0;
        stackPtr = stack;
        stack[0] = 0;
        stack[64] = count - 1;
    loop_4:
        lo = stackPtr[0];
        tmp = (i = lo + 1);
        j = stackPtr[64];
        count = j;
        if (((u32)i) < ((u32)j)) {
        loop_5:
            if (cmp(i, lo, &base) <= 0) {
                i += 1;
                if (((u32)i) < ((u32)j)) {
                    goto loop_5;
                }
            }
            va1 = j;
            if (((u32)va1) >= ((u32)i)) {
            loop_8:
                if (cmp(lo, va1, &base) <= 0) {
                    j -= 1;
                    va1 = j;
                    if (((u32)va1) >= ((u32)i)) {
                        goto loop_8;
                    }
                }
            }
            if (((u32)i) < ((u32)j)) {
                s32 oi = i;
                s32 oj = j;
                i += 1;
                tmp3 = oi;
                j -= 1;
                swap(tmp3, oj, &base);
                if (((u32)i) < ((u32)j)) {
                    goto loop_5;
                }
            }
        }
        if (cmp(lo, j, &base) > 0) {
            swap(lo, j, &base);
        }
        if (((u32)lo) < ((u32)j)) {
            j -= 1;
            if (((u32)lo) < ((u32)j)) {
                if ((((u32)i) < (va1 = (u32)count)) && (((u32)(j - lo)) < ((u32)(count - i)))) {
                    func_801D2A80(&j, &count);
                    func_801D2A80(&lo, &i);
                }
                tmp5 = j;
                if (((u32)lo) < ((u32)tmp5)) {
                    stackPtr[0] = lo;
                    stackPtr[64] = tmp5;
                    stackPtr += 1;
                    depth += 1;
                }
            }
        }
        cont = ((u32)depth) < 0x40U;
        tmp4 = count;
        if (((u32)i) < tmp4) {
            stackPtr[0] = i;
            stackPtr[64] = tmp4;
            stackPtr += 1;
            depth += 1;
        }
        cont = ((u32)depth) < 0x40U;
        depth -= 1;
    } while (0);
    if (cont != 0) {
        stackPtr -= 1;
        if (depth == (-1)) {
            return 1;
        }
        goto loop_4;
    }
    goto ret0;
}

// Swap the two 32-bit values pointed to by left and right.
void func_801D2CE4(s32* left, s32* right) {
    s32 valRight = *right;
    s32 valLeft = *left;
    *left = valRight;
    *right = valLeft;
}

// Orders two (key, value) pairs: by key first, then by value, the larger
// value first. Returns -1, 0 or 1.
s32 func_801D2CF8(u8 keyA, u8 keyB, u32 valueA, u32 valueB) {
    if (keyA == keyB) {
        if (valueA == valueB) {
            return 0;
        }
        if (valueA > valueB) {
            return -1;
        }
        return 1;
    }
    if (keyA > keyB) {
        return 1;
    }
    return -1;
}

// The compare callback of the materia sort: orders slots slotA and slotB of
// the s32 array at *base by materia colour, then by the rest of the word (AP
// above the id). An empty slot (-1) sorts as colour 0x80, value 0.
s16 func_801D2D40(u16 slotA, u16 slotB, s32* base) {
    s32 colorA;
    u32 valueA;
    s32 colorB;
    u32 valueB;

    if (*(s32*)(*base + slotA * 4) == -1) {
        colorA = 0x80;
        valueA = 0;
    } else {
        colorA = SysMenuGetMateriaColorByType(*(s32*)(*base + slotA * 4));
        valueA = (*(u32*)(*base + slotA * 4) >> 8) + (*(u32*)(*base + slotA * 4) << 24);
    }
    if (*(s32*)(*base + slotB * 4) == -1) {
        colorB = 0x80;
        valueB = 0;
    } else {
        colorB = SysMenuGetMateriaColorByType(*(s32*)(*base + slotB * 4));
        valueB = (*(u32*)(*base + slotB * 4) >> 8) + (*(u32*)(*base + slotB * 4) << 24);
    }
    return func_801D2CF8(colorA, colorB, valueA, valueB);
}

// Swap two materia slots (indices slotA and slotB in the s32 array at *base).
// The swap callback of the materia sort.
void func_801D2E40(u16 slotA, u16 slotB, s32* base) {
    func_801D2CE4((s32*)(*base + slotA * 4), (s32*)(*base + slotB * 4));
}

// Sorts the 200 materia slots of the savemap when mode is 0.
void func_801D2E78(s32 mode) {
    if (mode == 0) {
        func_801D2A94((s32)Savemap.materia, MAX_MATERIA_COUNT, (SortCmp)func_801D2D40, (SortSwap)func_801D2E40);
    }
}

void func_801D2EB4(void) {}

// Returns the kernel string of index: section 5 for kind 0, section 0xD for
// kind 1. Any other kind returns an unset value, as the original does.
const char* func_801D2EBC(s32 kind, s32 index) {
    const char* str;

    switch (kind) {
    case 1:
        str = SysKernGetString(0xD, index, 0);
        break;
    case 0:
        str = SysKernGetString(5, index, 0);
        break;
    }
    return str;
}

// Draws the battle command names of party slot D_801DF6B0 (up to four rows
// in each column) and the window around them.
void func_801D2EFC(void) {
    s32 unused[2];
    MenuRect window;
    ActiveCharacterData* chr;
    s32 numColumns;
    s32 col;
    s32 row;
    s32 indent;
    s32 commandId;
    s32 single;
    s32 colX;

    chr = &g_ActiveCharacters[D_801DF6B0];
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
                SysMenuDrawString(
                    D_801D8834 + colX + indent, D_801D8836 + row * 0xC + 5, SysKernGetString(5, commandId, 8), 7);
            }
        }
    }
    SysMenuSetWindowRect(&window, D_801D8834, D_801D8836, D_801D884A[numColumns], D_801D883A);
    SysMenuDrawWindow(&window);
}

// Draws the magic list of party slot D_801DF6B0: its scrollbar, three rows
// of names (four while it scrolls), a mark beside each spell that can hit
// every target, then the cost panel of the spell under the cursor.
void func_801D3074(AttackData* attacks) {
    RECT rect;
    MenuRect window;
    MenuScrollbar bar;
    s32 numRows;
    s32 top;
    MagicRecord* magic;
    s32 i;
    s32 j;
    s32 rowIndex;
    s32 rowY;
    s32 colX;
    s32 id;
    s32 multiple;

    rect.x = 0;
    rect.y = 5;
    rect.w = 0x16C;
    rect.h = 0xDB;
    SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
    bar.visibleRows = 3;
    bar.totalRows = 0x12;
    bar.topRow = D_801DF590[5].rowOffset;
    bar.track.x = D_801D883C.x + 0xEE;
    bar.track.y = D_801D883C.y + 3;
    bar.track.w = 0xA;
    bar.track.h = 0x32;
    SysMenuDrawScrollbar(&bar);
    numRows = 4;
    magic = g_ActiveCharacters[D_801DF6B0].enabledMagic;
    if (D_801DF590[5].scrolling == 0) {
        numRows = 3;
    }
    top = D_801DF590[5].rowOffset * 3;
    for (i = 0; i < numRows; i++) {
        j = 0;
        rowIndex = i * 3;
        rowY = i * 0x10 + 6;
        for (; j < 3; j++) {
            colX = j * 0x4E + 0x18;
            id = magic[rowIndex + j + top].id;
            if (id != 0xFF) {
                SysMenuDrawString(D_801D883C.x + colX - 3, D_801D883C.y + rowY + D_801DF590[5].scrollAnimY * 4,
                                  SysKernGetString(0, id, 8), 7);
            }
        }
    }
    for (i = 0; i < numRows; i++) {
        rowIndex = i * 3;
        rowY = i * 0x10 + 8;
        for (j = 0; j < 3; j++) {
            colX = j * 0x4E + 0x44;
            if (magic[rowIndex + (j + top)].id != 0xFF) {
                if ((magic[rowIndex + (j + top)].quadraAttacksLeft != 0 ||
                     magic[rowIndex + (j + top)].allAttacksLeft != 0) &&
                    (magic[rowIndex + (j + top)].targetFlags & 0xC) == 0xC) {
                    multiple = 1;
                } else {
                    multiple = 0;
                }
                if (multiple) {
                    SysMenuDrawTexturedRect(D_801D883C.x + colX + 5,
                                            D_801D883C.y + rowY + D_801DF590[5].scrollAnimY * 4, 0x80, 8, 8, 8, 2, 0);
                }
            }
        }
    }
    rect.x = 0;
    rect.y = D_801D883C.y + 3;
    rect.w = 0x16C;
    rect.h = D_801D883C.h - 6;
    SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
    i = D_801D883C.y;
    j = D_801D883C.x + D_801D883C.w;
    func_801D26A4(j, i, D_801DF590[5].column + D_801DF590[5].row * 3 + D_801DF590[5].rowOffset * 3, D_801DF6B0, 0);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, 0x7F, &rect);
    SysMenuDrawWindow(&D_801D883C);
    SysMenuSetWindowRect(&window, j, i, D_801D8848, D_801D884A[0]);
    SysMenuDrawWindow(&window);
}

// Draws the summon list of party slot D_801DF6B0: its scrollbar, three rows
// of names (four while it scrolls), the detail of the summon under the
// cursor, and the two windows. The caller passes the attack records of the
// summons; the function does not read them.
void func_801D3490(AttackData* attacks) {
    RECT rect;
    MenuRect window;
    MenuScrollbar bar;
    MagicRecord* summons;
    s32 numRows;
    s32 top;
    s32 i;
    s32 rowY;
    s32 id;
    s32 x;

    rect.x = 0;
    rect.y = 5;
    rect.w = 0x16C;
    rect.h = 0xDB;
    SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
    bar.visibleRows = 3;
    bar.totalRows = 0x10;
    bar.topRow = D_801DF590[6].rowOffset;
    bar.track.x = D_801D883C.x + 0xEE;
    bar.track.y = D_801D883C.y + 3;
    bar.track.w = 0xA;
    bar.track.h = 0x32;
    SysMenuDrawScrollbar(&bar);
    numRows = 4;
    summons = &g_ActiveCharacters[D_801DF6B0].enabledMagic[NUM_MAGICS];
    if (D_801DF590[6].scrolling == 0) {
        numRows = 3;
    }
    top = D_801DF590[6].rowOffset;
    for (i = 0; i < numRows; i++) {
        rowY = i * 0x10 + 6;
        id = summons[i + top].id;
        if (id != 0xFF) {
            SysMenuDrawString(D_801D883C.x + 0x38, D_801D883C.y + rowY + D_801DF590[6].scrollAnimY * 4,
                              SysKernGetString(1, id, 8), 7);
        }
    }
    rect.x = 0;
    rect.y = D_801D883C.y + 3;
    rect.w = 0x16C;
    rect.h = D_801D883C.h - 6;
    SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
    // The original keeps y in the variable of the loop above.
    i = D_801D883C.y;
    x = D_801D883C.x + D_801D883C.w;
    func_801D26A4(x, i, D_801DF590[6].column + D_801DF590[6].row + D_801DF590[6].rowOffset, D_801DF6B0, 1);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, 0x7F, &rect);
    SysMenuDrawWindow(&D_801D883C);
    SysMenuSetWindowRect(&window, x, i, D_801D8848, D_801D884A[0]);
    SysMenuDrawWindow(&window);
}

// Draws the enemy skill list of party slot D_801DF6B0, two names in a row:
// its scrollbar, three rows (four while it scrolls), the detail of the skill
// under the cursor, and the two windows. The caller passes the attack records
// of the enemy skills; the function does not read them.
void func_801D373C(AttackData* attacks) {
    RECT rect;
    MenuRect window;
    MenuScrollbar bar;
    MagicRecord* skills;
    s32 numRows;
    s32 top;
    s32 i;
    s32 j;
    s32 rowY;
    s32 colX;
    s32 id;

    rect.x = 0;
    rect.y = 5;
    rect.w = 0x16C;
    rect.h = 0xDB;
    SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
    bar.visibleRows = 3;
    bar.totalRows = 0xC;
    bar.topRow = D_801DF590[7].rowOffset;
    bar.track.x = D_801D883C.x + 0xEE;
    bar.track.y = D_801D883C.y + 3;
    bar.track.w = 0xA;
    bar.track.h = 0x32;
    SysMenuDrawScrollbar(&bar);
    numRows = 4;
    skills = &g_ActiveCharacters[D_801DF6B0].enabledMagic[NUM_MAGICS + 16];
    if (D_801DF590[7].scrolling == 0) {
        numRows = 3;
    }
    top = D_801DF590[7].rowOffset * 2;
    for (i = 0; i < numRows; i++) {
        rowY = i * 0x10 + 6;
        for (j = 0; j < 2; j++) {
            colX = j * 0x78 + 0x18;
            id = skills[i * 2 + j + top].id;
            if (id != 0xFF) {
                SysMenuDrawString(D_801D883C.x + colX, D_801D883C.y + rowY + D_801DF590[7].scrollAnimY * 4,
                                  SysKernGetString(2, id, 8), 7);
            }
        }
    }
    rect.x = 0;
    rect.y = D_801D883C.y + 3;
    rect.w = 0x16C;
    rect.h = D_801D883C.h - 6;
    SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
    // The original keeps y and x in the variables of the two loops above.
    i = D_801D883C.y;
    j = D_801D883C.x + D_801D883C.w;
    func_801D26A4(j, i, D_801DF590[7].column + D_801DF590[7].row * 2 + D_801DF590[7].rowOffset * 2, D_801DF6B0, 2);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, 0x7F, &rect);
    SysMenuDrawWindow(&D_801D883C);
    SysMenuSetWindowRect(&window, j, i, D_801D8848, D_801D884A[0]);
    SysMenuDrawWindow(&window);
}

// For the three party members: clears quadraAttacksLeft of every enabled
// magic whose target flags do not have both multiple-target bits.
void func_801D3A24(void) {
    s32 partyIdx;
    s32 magicIdx;
    MagicRecord* magic;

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

// Draws the eight materia slots of a weapon or armor at (x, y) with the
// materia in them: the links, an orb in each filled slot, the slot frames,
// then the bar behind them.
void func_801D3AA0(s32 x, s32 y, u8* slots, u32* materia) {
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

// Opens the materia screen: three cursor tables, the stats of the three
// party members from their equipment and materia.
void func_801D3CB0(void) {
    s32 i;

    D_801D8830 = 1;
    D_801DF6B0 = D_80062F6C;
    SysMenuSetCursorMovement(&D_801DF590[0], 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0);
    SysMenuSetCursorMovement(&D_801DF590[1], 0, 0, 8, 2, 0, 0, 8, 2, 0, 0, 0, 0, 0);
    SysMenuSetCursorMovement(&D_801DF590[3], 0, 0, 1, 10, 0, 0, 1, 200, 0, 0, 0, 0, 0);
    for (i = 0; i < 3; i++) {
        SysInitPlayerStatFromEquip(i);
        SysInitPlayerStatFromMateria(i & 0xFF);
    }
    SysCalcTotalLureGilPreempVal();
    func_801D827C(0x73, 0x9D);
    D_80062D9C = 1;
}

// Draws the active and blinking cursors, descriptions, and materia submenus.
s32 func_801D3E14(s32 frame) {
    RECT rect;
    ActiveCharacterData* chr;
    s32 id;
    s32 i;
    s32 rowY;

    chr = &g_ActiveCharacters[D_801DF6B0];
    switch (D_801D8830) {
    case 0:
        SysMenuDrawCursor(0x8A, D_801DF590[0].row * 24 + 0x22);
        break;
    case 1:
        SysMenuDrawCursor(D_801DF590[1].column * 16 + 0xBC, D_801DF590[1].row * 24 + 0x22);
        break;
    case 3:
        if (frame & 2) {
            SysMenuDrawCursor(D_801DF590[1].column * 16 + 0xBC, D_801DF590[1].row * 24 + 0x22);
        }
        SysMenuDrawCursor(0xD0, D_801DF590[3].row * 12 + 0x64);
        break;
    case 4: {
        s32 cursorX;
        s32 cursorY;
        s32 colX;
        if (frame & 2) {
            SysMenuDrawCursor(0x8A, D_801DF590[0].row * 24 + 0x22);
        }
        colX = D_801DF590[4].column * 0x2C - 0x14;
        cursorX = D_801D8834 + colX;
        if (D_801DF590[4].column != 0) {
            cursorX += 8;
        }
        cursorY = D_801DF590[4].row * 12 + 8;
        SysMenuDrawCursor(cursorX, D_801D8836 + cursorY);
        id = chr->commandMenu[D_801DF590[4].row + D_801DF590[4].column * 4].id;
        if (id != 0xFF) {
            SysMenuDrawString(0x10, D_801D8872 + 6, SysKernGetString(5, id, 0), 7);
        }
        break;
    }
    case 5: {
        s32 cursorX;
        s32 cursorY;
        if (frame & 2) {
            SysMenuDrawCursor(0x8A, D_801DF590[0].row * 24 + 0x22);
        }
        cursorX = D_801D883C.x + D_801DF590[5].column * 0x4E - 3;
        cursorY = D_801DF590[5].row * 16 + 8;
        SysMenuDrawCursor(cursorX, D_801D883C.y + cursorY);
        id = chr->enabledMagic[D_801DF590[5].column + D_801DF590[5].row * 3 + D_801DF590[5].rowOffset * 3].id;
        if (id != 0xFF) {
            SysMenuDrawString(0x10, D_801D8872 + 6, SysKernGetString(0, id, 0), 7);
        }
        break;
    }
    case 6: {
        s32 cursorX;
        s32 cursorY;
        s32 magicIndex;
        if (frame & 2) {
            SysMenuDrawCursor(0x8A, D_801DF590[0].row * 24 + 0x22);
        }
        cursorX = D_801D883C.x + 0x1E;
        cursorY = D_801DF590[6].row * 16 + 8;
        SysMenuDrawCursor(cursorX, D_801D883C.y + cursorY);
        magicIndex = D_801DF590[6].rowOffset + NUM_MAGICS;
        id = chr->enabledMagic[D_801DF590[6].row + magicIndex].id;
        if (id != 0xFF) {
            SysMenuDrawString(0x10, D_801D8872 + 6, SysKernGetString(1, id, 0), 7);
        }
        break;
    }
    case 7: {
        s32 cursorX;
        s32 cursorY;
        s32 magicIndex;
        if (frame & 2) {
            SysMenuDrawCursor(0x8A, D_801DF590[0].row * 24 + 0x22);
        }
        cursorX = D_801D883C.x + D_801DF590[7].column * 0x78;
        cursorY = D_801DF590[7].row * 16 + 8;
        SysMenuDrawCursor(cursorX, D_801D883C.y + cursorY);
        magicIndex = D_801DF590[7].row * 2 + NUM_MAGICS + 16;
        id = chr->enabledMagic[D_801DF590[7].column + magicIndex + D_801DF590[7].rowOffset * 2].id;
        if (id != 0xFF) {
            SysMenuDrawString(0x10, D_801D8872 + 6, SysKernGetString(2, id, 0), 7);
        }
        break;
    }
    case 9:
        SysMenuDrawCursor(0xD0, D_801DF590[9].row * 12 + 0x64);
        // fallthrough
    case 8: {
        s32 cursorX;
        s32 cursorY;
        if (D_801D8830 != 9 || (frame & 2)) {
            cursorX = D_801D8890.x - 0x12;
            cursorY = D_801DF590[8].row * 12 + 5;
            SysMenuDrawCursor(cursorX, D_801D8890.y + cursorY);
        }
        for (i = 0; i < 4; i++) {
            rowY = i * 12;
            SysMenuDrawString(D_801D8890.x + 8, D_801D8890.y + rowY + 4, D_801D85AC[i], 7);
        }
        setRECT(&rect, 0, 0, 0x100, 0x100);
        SysMenuSetDrawMode(0, 1, 0x7F, &rect);
        SysMenuDrawWindow(&D_801D8890);
        break;
    }
    case 10: {
        s32 cursorX;
        s32 cursorY;
        if (frame & 2) {
            SysMenuDrawCursor(0xD0, D_801DF590[9].row * 12 + 0x64);
        }
        cursorX = D_801D8898.x + 0x20;
        cursorY = D_801DF590[10].row * 12 + 0x18;
        SysMenuDrawCursor(cursorX, D_801D8898.y + cursorY);
        SysMenuDrawString(D_801D8898.x + 8, D_801D8898.y + 6, D_801D8454[0], 7);
        SysMenuDrawString(D_801D8898.x + 0x40, D_801D8898.y + 0x15, D_801D8454[1], 7);
        SysMenuDrawString(D_801D8898.x + 0x40, D_801D8898.y + 0x22, D_801D8454[2], 7);
        SysMenuDrawWindow(&D_801D8898);
        break;
    }
    }
}

// Sets D_801DF6B8 to the id of the materia under the cursor (-1 when no list
// is active) and draws its description line. Mode 1 reads the weapon or armor
// slots of the character, mode 3 the materia list of the savemap. The
// original has one more case above 3 that does nothing; its value is not known.
// It is an int function without a return value: the compiler keeps v0 alive
// to the exit, which a void function does not.
s32 func_801D4418(void) {
    u32 materia;

    D_801DF6B8 = -1;
    switch (D_801D8830) {
    case 1:
        SysMenuUnkNoop(0x80);
        switch (D_801DF590[1].row) {
        case 0:
            materia = D_801DF6C0[D_801D8B0C].materia_weapon[D_801DF590[1].column];
            if (materia != -1) {
                SysMenuDrawString(0x10, D_801D8872 + 6, func_801D2EBC(1, materia & 0xFF), 7);
            }
            D_801DF6B8 = D_801DF6C0[D_801D8B0C].materia_weapon[D_801DF590[1].column] & 0xFF;
            break;
        case 1:
            materia = D_801DF6C0[D_801D8B0C].materia_armor[D_801DF590[1].column];
            if (materia != -1) {
                SysMenuDrawString(0x10, D_801D8872 + 6, func_801D2EBC(1, materia & 0xFF), 7);
            }
            D_801DF6B8 = D_801DF6C0[D_801D8B0C].materia_armor[D_801DF590[1].column] & 0xFF;
            break;
        }
        break;
    case 3:
        SysMenuUnkNoop(0x80);
        materia = Savemap.materia[D_801DF590[3].row + D_801DF590[3].rowOffset];
        if (materia != -1) {
            SysMenuDrawString(0x10, D_801D8872 + 6, func_801D2EBC(1, materia & 0xFF), 7);
        }
        D_801DF6B8 = Savemap.materia[D_801DF590[3].row + D_801DF590[3].rowOffset] & 0xFF;
        break;
    case 4:
        break;
    }
}

// Parses the materia under the cursor of list tableIdx and draws its detail.
void func_801D4678(s32 tableIdx) {
    D_80063020 = 1;
    SysParseMateriaEquip(Savemap.materia[D_801DF590[tableIdx].row + D_801DF590[tableIdx].rowOffset]);
    func_801D1D5C(Savemap.materia[D_801DF590[tableIdx].row + D_801DF590[tableIdx].rowOffset], D_801DF6BC,
                  &D_800706A4[g_MenuRenderBufferIndex]);
}

// Draws the materia list of the savemap for cursor table tableIdx, in the
// lower panel: ten names (eleven while the list scrolls), the scrollbar,
// then the orb of each materia.
void func_801D4760(s32 tableIdx) {
    RECT rect;
    s32 numRows;
    s32 i;
    s32 materia;
    s32 color;

    SysMenuSavePoly();
    SysMenuSetPoly(D_801D8B10[g_MenuRenderBufferIndex]);
    SysMenuUnkNoop(10);
    rect.x = 0;
    rect.y = 5;
    rect.w = 0x16C;
    rect.h = 0xDB;
    SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
    numRows = 10;
    if (D_801DF590[tableIdx].scrolling != 0) {
        numRows = 11;
    }
    for (i = 0; i < numRows; i++) {
        materia = Savemap.materia[i + D_801DF590[tableIdx].rowOffset];
        if (materia != -1) {
            SysMenuDrawString(
                0xF6, i * 0xC + 0x62 + D_801DF590[tableIdx].scrollAnimY * 3, func_80021258(materia & 0xFF), 7);
        }
    }
    D_801DF6C8.visibleRows = 10;
    D_801DF6C8.totalRows = MAX_MATERIA_COUNT;
    D_801DF6C8.topRow = D_801DF590[tableIdx].rowOffset;
    D_801DF6C8.track.x = 0x160;
    D_801DF6C8.track.y = 0x61;
    D_801DF6C8.track.w = 0xA;
    D_801DF6C8.track.h = 0x79;
    SysMenuDrawScrollbar(&D_801DF6C8);
    for (i = 0; i < numRows; i++) {
        color = SysMenuGetMateriaColorByType(Savemap.materia[i + D_801DF590[tableIdx].rowOffset] & 0xFF);
        if (Savemap.materia[i + D_801DF590[tableIdx].rowOffset] != -1) {
            SysMenuDrawTexturedRect(
                0xE8, i * 0xC + 0x62 + D_801DF590[tableIdx].scrollAnimY * 3, 0x80, 0x20, 0x10, 0x10, color, 0);
        }
    }
    SysMenuSetDrawMode(0, 1, 0x3F, NULL);
    rect.x = 0;
    rect.y = 0x61;
    rect.w = 0x16C;
    rect.h = 0x79;
    SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
    SysMenuRestorePoly();
}

// Draws the materia list of the savemap into its own primitive buffer: ten
// names (eleven while the list scrolls), the scrollbar, then the orb of
// each materia.
void func_801D4AA8(void) {
    RECT rect;
    s32 numRows;
    s32 i;
    s32 x;
    s32 y;
    s32 materia;
    s32 rowY;
    s32 color;

    SysMenuSavePoly();
    SysMenuSetPoly(D_801D8B10[g_MenuRenderBufferIndex]);
    SysMenuUnkNoop(10);
    rect.x = 0;
    rect.y = 5;
    rect.w = 0x16C;
    rect.h = 0xDB;
    SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
    numRows = 10;
    x = 0xF6;
    y = 0x3B;
    if (D_801DF590[11].scrolling != 0) {
        numRows = 11;
    }
    for (i = 0; i < numRows; i++) {
        materia = Savemap.materia[i + D_801DF590[11].rowOffset];
        if (materia != -1) {
            SysMenuDrawString(x, y + i * 0x10 + D_801DF590[11].scrollAnimY * 4, func_80021258(materia & 0xFF), 7);
        }
    }
    D_801DF6C8.visibleRows = 10;
    D_801DF6C8.totalRows = MAX_MATERIA_COUNT;
    D_801DF6C8.topRow = D_801DF590[11].rowOffset;
    D_801DF6C8.track.x = 0x160;
    D_801DF6C8.track.y = 0x38;
    D_801DF6C8.track.w = 0xA;
    D_801DF6C8.track.h = 0xA2;
    SysMenuDrawScrollbar(&D_801DF6C8);
    for (i = 0; i < numRows; i++) {
        rowY = i * 0x10 - 1;
        color = SysMenuGetMateriaColorByType(Savemap.materia[i + D_801DF590[11].rowOffset] & 0xFF);
        if (Savemap.materia[i + D_801DF590[11].rowOffset] != -1) {
            SysMenuDrawTexturedRect(
                x - 0x10, y + rowY + D_801DF590[11].scrollAnimY * 4, 0x80, 0x20, 0x10, 0x10, color, 0);
        }
    }
    SysMenuSetDrawMode(0, 1, 0x3F, NULL);
    rect.x = 0;
    rect.y = 0x38;
    rect.w = 0x16C;
    rect.h = 0xA2;
    SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
    SysMenuRestorePoly();
}

// Draws the panel that goes with the current mode of the materia screen
// (D_801D8830): the detail of a slotted materia, the materia list, or the
// commands of the character and the magic, summon or enemy skill list of the
// command under the cursor. Like func_801D4418 it is an int function
// without a return value (v0 stays alive to the exit).
s32 func_801D4D94(void) {
    s32 unused[2];

    switch (D_801D8830) {
    case 1:
        func_801D2EB4();
        SysMenuUnkNoop(10);
        D_80063020 = 1;
        switch (D_801DF590[1].row) {
        case 0:
            SysParseMateriaEquip(D_801DF6C0[D_801D8B0C].materia_weapon[D_801DF590[1].column]);
            func_801D1D5C(D_801DF6C0[D_801D8B0C].materia_weapon[D_801DF590[1].column], D_801DF6BC,
                          &D_800706A4[g_MenuRenderBufferIndex]);
            break;
        case 1:
            SysParseMateriaEquip(D_801DF6C0[D_801D8B0C].materia_armor[D_801DF590[1].column]);
            func_801D1D5C(D_801DF6C0[D_801D8B0C].materia_armor[D_801DF590[1].column], D_801DF6BC,
                          &D_800706A4[g_MenuRenderBufferIndex]);
            break;
        }
        SysMenuSetDrawMode(0, 1, 0x3F, NULL);
        break;
    case 3:
        func_801D4678(3);
        func_801D4760(3);
        break;
    case 0:
        if (D_801DF590[0].row == 0) {
            func_801D2EFC();
        }
        // fallthrough
    case 8:
    case 9:
    case 10:
        if (D_801DF590[0].row != 0) {
            if (D_801D8830 != 0 && D_801D8830 != 8) {
                func_801D4678(9);
            }
            func_801D4760(9);
        }
        break;
    case 4:
        func_801D2EFC();
        break;
    default:
        func_801D2EFC();
        switch (D_801DF6C4[D_801DF590[4].column * 4 + D_801DF590[4].row].initialCursorAction) {
        case 1:
        case 8:
            func_801D3074(&D_800708C4[0]);
            break;
        case 2:
        case 9:
            func_801D3490(&D_800708C4[NUM_MAGICS]);
            break;
        case 4:
            func_801D373C(&D_800708C4[NUM_MAGICS + 16]);
            break;
        }
        break;
    }
}

// Draws the name, level, HP and MP block and the 48x48 avatar of party slot
// D_801DF6B0, then resets the draw mode.
void func_801D509C(void) {
    RECT rect;

    SysMenuDrawCharNameLvHpMpByPartyId(0x3E, 0x13, D_801DF6B0);
    SysMenuDrawAvatar(0xA, 0xE, 0x30, 0x30, 0, D_801DF6B0 * 0x30 + 0x38, 0x30, 0x30, D_801DF6B0 + 0xD, 0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x100;
    rect.h = 0x100;
    SysMenuSetDrawMode(0, 1, 0x7F, &rect);
}

// Swaps valuesA[i] and valuesB[i] for each of the 8 slots where both
// flagsA[i] and flagsB[i] are set.
void func_801D513C(u8* flagsA, u8* flagsB, s32* valuesA, s32* valuesB) {
    s32 i;
    s32 valB;
    s32 valA;

    for (i = 0; i < 8; i++) {
        if (flagsA[i] != 0 && flagsB[i] != 0) {
            valB = valuesB[i];
            valA = valuesA[i];
            valuesA[i] = valB;
            valuesB[i] = valA;
        }
    }
}

// Lists the characters that the PHS shows in D_801DF6EC (0xFF fills the
// rest), counts them, and sets up three cursor tables.
void func_801D5194(void) {
    s32 i;
    s32 count;

    for (i = 0; i < 9; i++) {
        D_801DF6EC[i] = 0xFF;
    }
    for (i = 0, count = 0; i < 9; i++) {
        if ((Savemap.phs_visibility_mask >> i) & 1) {
            D_801DF6EC[count++] = i;
        }
    }
    D_801DF6E8 = count;
    SysMenuSetCursorMovement(&D_801DF590[11], 0, 0, 1, 10, 0, 0, 1, 200, 0, 0, 0, 0, 0);
    SysMenuSetCursorMovement(&D_801DF590[12], 0, 0, 8, 2, 0, 0, 8, 2, 0, 0, 0, 0, 0);
    SysMenuSetCursorMovement(&D_801DF590[13], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 0, 0);
}

// Draws one materia at (x, y): its name, its orb, and (unless it is one of
// four ids without levels) its stars along the top of the panel. Returns
// the colour of the orb.
s32 func_801D5300(s32 x, s32 y, u32 materia) {
    RECT rect;
    s32 i;
    s32 materiaId;
    s32 color;

    materiaId = materia & 0xFF;
    SysMenuDrawString(x + 0x10, y, func_80021258(materiaId), 7);
    color = SysMenuGetMateriaColorByType(materiaId);
    SysMenuDrawTexturedRect(x, y - 1, 0x80, 0x20, 0x10, 0x10, color, 0);
    SysMenuSetDrawMode(0, 1, 0x3F, NULL);
    SysParseMateriaEquip(materia);
    if (materiaId != 0x30 && materiaId != 0x49 && materiaId != 0x5A && materiaId != 0x2C) {
        for (i = 0; i < D_801D8B08->numLevels; i++) {
            if (i < D_801D8B08->level) {
                SysMenuDrawTexturedRect(i * 0xF + 0xAA, 0xB, 0x90, 0x20, 0x10, 0x10, color, 0);
            } else {
                SysMenuDrawTexturedRect(i * 0xF + 0xAA, 0xB, 0x90, 0x30, 0x10, 0x10, color, 0);
            }
        }
    }
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, 0x7F, &rect);
    return color;
}

// Draws the materia exchange screen: selected materia, character slots and scrollbars.
void func_801D54B0(s32 flags) {
    MenuRect window;
    RECT rect;
    SavePartyMember* chr;
    s32 extraRows;
    s32 numRows;
    s32 i;
    s32 index;
    s32 rowY;
    s32 scrollY;
    u32 materia;

    extraRows = D_801DF6E8 - 4;
    chr = &Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]];
    if (D_801D88D4 != 0) {
        switch (D_801DF6D8) {
        case 0: {
            s32 cursorY;
            s32 slotY;
            s32 selectedY;
            if (flags & 2) {
                cursorY = D_801DF6E4 - D_801D88C8;
                if (cursorY >= 0) {
                    slotY = D_801DF6E0 * 12;
                    selectedY = cursorY * 42 + 0x44;
                    SysMenuDrawCursor(D_801DF6DC * 16 + 0x29, slotY + selectedY + D_801D88CC * 5);
                }
            }
            break;
        }
        case 2: {
            s32 cursorY;
            s32 slotY;
            s32 selectedY;
            if (flags & 2) {
                cursorY = D_801DF6E4 - D_801D88C8;
                if (cursorY >= 0) {
                    slotY = D_801DF6E0 * 12;
                    selectedY = cursorY * 42 + 0x38;
                    SysMenuDrawCursor(7, slotY + selectedY + D_801D88CC * 5);
                }
            }
            break;
        }
        }
    }
    D_80063020 = 1;
    switch (D_801D88C0) {
    case 0: {
        s32 cursorX = D_801DF590[12].column * 16 + 0x2B;
        s32 slotY = D_801DF590[12].row * 12;
        s32 cursorY = D_801D88C4 * 42 + 0x46;
        SysMenuDrawCursor(cursorX, slotY + cursorY);
        SysMenuUnkNoop(0x80);
        switch (D_801DF590[12].row) {
        case 0:
            materia = chr->materia_weapon[D_801DF590[12].column];
            if (materia != -1) {
                SysMenuDrawString(0x10, 0x23, func_801D2EBC(1, materia & 0xFF), 7);
                func_801D5300(0x10, 0xB, chr->materia_weapon[D_801DF590[12].column]);
            }
            break;
        case 1:
            materia = chr->materia_armor[D_801DF590[12].column];
            if (materia != -1) {
                SysMenuDrawString(0x10, 0x23, func_801D2EBC(1, materia & 0xFF), 7);
                func_801D5300(0x10, 0xB, chr->materia_armor[D_801DF590[12].column]);
            }
            break;
        }
        break;
    }
    case 1: {
        s32 cursorX = D_801D88A0[2].x - 0xB;
        s32 cursorY = D_801DF590[11].row * 16 + 8;
        SysMenuDrawCursor(cursorX, D_801D88A0[2].y + cursorY);
        materia = Savemap.materia[D_801DF590[11].row + D_801DF590[11].rowOffset];
        if (materia != -1) {
            SysMenuDrawString(0x10, 0x23, func_801D2EBC(1, materia & 0xFF), 7);
            func_801D5300(0x10, 0xB, Savemap.materia[D_801DF590[11].row + D_801DF590[11].rowOffset]);
        }
        break;
    }
    case 2: {
        s32 slotY = D_801DF590[13].row * 12;
        s32 cursorY = D_801D88C4 * 42 + 0x3A;
        SysMenuDrawCursor(9, slotY + cursorY);
        break;
    }
    }
    func_801D4AA8();
    SysMenuDrawWindow(&D_801D88A0[0]);
    SysMenuDrawWindow(&D_801D88A0[1]);
    SysMenuDrawWindow(&D_801D88A0[2]);
    numRows = 5;
    if (D_801D88D0 == 0) {
        numRows = 4;
    }
    rect.x = 0;
    rect.y = 5;
    rect.w = 0x16C;
    rect.h = 0xDB;
    SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
    for (i = 0; i < numRows; i++) {
        index = D_801D88C8 + i;
        scrollY = D_801D88CC * 5 + 0x35;
        rowY = i * 42 + scrollY;
        if (D_801DF6EC[index] != 0xFF) {
            func_801D3AA0(0x43, rowY + 0xF, g_WeaponTable[D_801DF6C0[D_801DF6EC[index]].weapon].materiaSlot,
                          D_801DF6C0[D_801DF6EC[index]].materia_weapon);
            func_801D3AA0(0x43, rowY + 0x1B, g_ArmorTable[D_801DF6C0[D_801DF6EC[index]].armor].materiaSlot,
                          D_801DF6C0[D_801DF6EC[index]].materia_armor);
            setRECT(&rect, 0, 0, 255, 255);
            SysMenuSetDrawMode(0, 1, 0x7F, &rect);
            SysMenuDrawString(0x21, rowY + 4, Savemap.party[D_801DF6EC[index]].name, 7);
            SysMenuDrawString(0x21, rowY + 0x10, D_801D84E4[0], 5);
            SysMenuDrawString(0x21, rowY + 0x1C, D_801D84E4[1], 5);
        }
        SysMenuSetWindowRect(&window, 0, rowY, 0xCD, 0x2A);
        SysMenuDrawWindow(&window);
    }
    rect.x = 0;
    rect.y = 0x35;
    rect.w = 0x16C;
    rect.h = 0xA8;
    SysMenuSetDrawenv(&D_800706A4[g_MenuRenderBufferIndex], &rect);
    if (extraRows > 0) {
        D_801DF6C8.visibleRows = 4;
        D_801DF6C8.totalRows = D_801DF6E8;
        D_801DF6C8.topRow = D_801D88C8;
        D_801DF6C8.track.x = D_801D88B8.x + 6;
        D_801DF6C8.track.y = 0x38;
        D_801DF6C8.track.w = 0xA;
        D_801DF6C8.track.h = 0xA2;
        SysMenuDrawScrollbar(&D_801DF6C8);
    }
    SysMenuDrawWindow(&D_801D88B8);
}

// Handles the cursors and materia swaps of the character exchange screen.
// Like func_801D4418, the original keeps v0 alive without returning a value.
s32 func_801D5BD0(void) {
    s32 lastRow;
    s32 maxTop;
    s32 i;
    s32 result;
    s32 oldRow;
    s32 oldColumn;
    MenuTable* cursor;
    u8* sourceSlots;
    u8* targetSlots;
    u32* sourceMateria;
    u32* targetMateria;
    u32 materia;

    lastRow = 3;
    if (D_801DF6E8 < 5U) {
        lastRow = D_801DF6E8 - 1;
    }
    maxTop = D_801DF6E8 - 4;
    if (D_801D88D0 == 0) {
        if (g_Pad0KeysPressed & 0x40) {
            if (D_801D88D4 == 0) {
                func_801D1B94(4);
                D_801D882C = 0;
                D_801D8830 = 8;
                for (i = 0; i < 3; i++) {
                    SysInitPlayerStatFromEquip(i);
                    SysInitPlayerStatFromMateria(i & 0xFF);
                }
                SysCalcTotalLureGilPreempVal();
            } else {
                D_801D88D4 = 0;
                if (D_801D88C0 == 1) {
                    D_801D88C0 = 0;
                }
            }
        } else if ((g_Pad0KeysPressed & 0x10) && D_801D88C0 == 0) {
            switch (D_801DF590[12].row) {
            case 0:
                targetSlots = g_WeaponTable[Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]].weapon].materiaSlot;
                sourceMateria =
                    &Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]].materia_weapon[D_801DF590[12].column];
                if (targetSlots[D_801DF590[12].column] != 0 && *sourceMateria != -1) {
                    result = SysMenuAddMateria(*sourceMateria);
                    if (result == -1) {
                        func_801D1B94(0x1BF);
                        *sourceMateria = result;
                        break;
                    }
                }
                func_801D1B94(3);
                break;
            case 1:
                targetSlots = g_ArmorTable[Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]].armor].materiaSlot;
                sourceMateria =
                    &Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]].materia_armor[D_801DF590[12].column];
                // The original checks the column of table 1 for armor.
                if (targetSlots[D_801DF590[1].column] != 0 && *sourceMateria != -1) {
                    result = SysMenuAddMateria(*sourceMateria);
                    if (result == -1) {
                        func_801D1B94(0x1BF);
                        *sourceMateria = result;
                        break;
                    }
                }
                func_801D1B94(3);
                break;
            }
        } else if (g_Pad0KeysPressed & 0x20) {
            if (D_801D88D4 == 0) {
                D_801DF6D8 = D_801D88C0;
                switch (D_801D88C0) {
                case 0:
                    if (D_801DF590[12].row == 0) {
                        targetSlots =
                            g_WeaponTable[Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]].weapon].materiaSlot;
                    } else {
                        targetSlots =
                            g_ArmorTable[Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]].armor].materiaSlot;
                    }
                    if (targetSlots[D_801DF590[12].column] != 0) {
                        D_801DF6DC = D_801DF590[12].column;
                        D_801D88D4 = 1;
                        D_801DF6E0 = D_801DF590[12].row;
                        D_801DF6E4 = D_801D88C8 + D_801D88C4;
                        func_801D1B94(1);
                    } else {
                        func_801D1B94(3);
                    }
                    break;
                case 2:
                    D_801DF6DC = 0;
                    D_801D88D4 = 1;
                    D_801DF6E0 = D_801DF590[13].row;
                    D_801DF6E4 = D_801D88C8 + D_801D88C4;
                    break;
                }
            } else {
                switch (D_801DF6D8) {
                case 0:
                    if (D_801D88C0 == 0) {
                        if (D_801DF590[12].row == 0) {
                            targetSlots =
                                g_WeaponTable[Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]].weapon].materiaSlot;
                        } else {
                            targetSlots =
                                g_ArmorTable[Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]].armor].materiaSlot;
                        }
                        if (targetSlots[D_801DF590[12].column] == 0) {
                            func_801D1B94(3);
                            break;
                        }
                    }
                    if (D_801DF6E0 == 0) {
                        sourceMateria = &Savemap.party[D_801DF6EC[D_801DF6E4]].materia_weapon[D_801DF6DC];
                    } else {
                        sourceMateria = &Savemap.party[D_801DF6EC[D_801DF6E4]].materia_armor[D_801DF6DC];
                    }
                    switch (D_801D88C0) {
                    case 0:
                        if (D_801DF590[12].row == 0) {
                            targetMateria = &Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]]
                                                 .materia_weapon[D_801DF590[12].column];
                        } else {
                            targetMateria = &Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]]
                                                 .materia_armor[D_801DF590[12].column];
                        }
                        break;
                    case 1:
                        targetMateria = &Savemap.materia[D_801DF590[11].row + D_801DF590[11].rowOffset];
                        break;
                    }
                    materia = *sourceMateria;
                    *sourceMateria = *targetMateria;
                    *targetMateria = materia;
                    D_801D88D4 = 0;
                    if (D_801D88C0 == 1) {
                        D_801D88C0 = 0;
                    }
                    break;
                case 2:
                    switch (D_801DF6E0) {
                    case 0:
                        if (D_801DF590[13].row == 0) {
                            func_801D513C(
                                g_WeaponTable[Savemap.party[D_801DF6EC[D_801DF6E4]].weapon].materiaSlot,
                                g_WeaponTable[Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]].weapon].materiaSlot,
                                (s32*)Savemap.party[D_801DF6EC[D_801DF6E4]].materia_weapon,
                                (s32*)Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]].materia_weapon);
                            func_801D513C(
                                g_ArmorTable[Savemap.party[D_801DF6EC[D_801DF6E4]].armor].materiaSlot,
                                g_ArmorTable[Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]].armor].materiaSlot,
                                (s32*)Savemap.party[D_801DF6EC[D_801DF6E4]].materia_armor,
                                (s32*)Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]].materia_armor);
                            D_801D88D4 = 0;
                        } else {
                            func_801D1B94(3);
                        }
                        break;
                    case 1:
                    case 2:
                        if (D_801DF590[13].row == 0) {
                            func_801D1B94(3);
                            break;
                        }
                        if (D_801DF6E0 == 1) {
                            sourceMateria = Savemap.party[D_801DF6EC[D_801DF6E4]].materia_weapon;
                            sourceSlots = g_WeaponTable[Savemap.party[D_801DF6EC[D_801DF6E4]].weapon].materiaSlot;
                        } else {
                            sourceMateria = Savemap.party[D_801DF6EC[D_801DF6E4]].materia_armor;
                            sourceSlots = g_ArmorTable[Savemap.party[D_801DF6EC[D_801DF6E4]].armor].materiaSlot;
                        }
                        if (D_801DF590[13].row == 1) {
                            targetMateria = Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]].materia_weapon;
                            targetSlots =
                                g_WeaponTable[Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]].weapon].materiaSlot;
                        } else {
                            targetMateria = Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]].materia_armor;
                            targetSlots =
                                g_ArmorTable[Savemap.party[D_801DF6EC[D_801D88C8 + D_801D88C4]].armor].materiaSlot;
                        }
                        func_801D513C(sourceSlots, targetSlots, (s32*)sourceMateria, (s32*)targetMateria);
                        D_801D88D4 = 0;
                        break;
                    }
                    break;
                }
            }
        } else {
            switch (D_801D88C0) {
            case 0:
                oldColumn = D_801DF590[12].column;
                oldRow = D_801DF590[12].row;
                SysMenuHandleButtons(&D_801DF590[12]);
                if ((g_Pad0KeysRepeat & 0x2000) && oldColumn == D_801DF590[12].column) {
                    if (D_801D88D4 != 0) {
                        func_801D1B94(1);
                        D_801D88C0 = 1;
                    }
                } else if ((g_Pad0KeysRepeat & 0x4000) && oldRow == D_801DF590[12].row) {
                    if (D_801D88C4 < lastRow) {
                        func_801D1B94(1);
                        D_801DF590[12].row = 0;
                        D_801D88C4++;
                    } else if (D_801D88C4 == 3 && D_801D88C8 < maxTop) {
                        func_801D1B94(1);
                        D_801D88D0 = 1;
                        D_801D88CC = -1;
                        D_801DF590[12].row = 0;
                    }
                } else if ((g_Pad0KeysRepeat & 0x1000) && oldRow == D_801DF590[12].row) {
                    if (D_801D88C4 != 0) {
                        func_801D1B94(1);
                        D_801DF590[12].row = 1;
                        D_801D88C4--;
                    } else if (D_801D88C8 > 0) {
                        func_801D1B94(1);
                        D_801D88D0 = 2;
                        D_801D88CC = -7;
                        D_801DF590[12].row = 1;
                        D_801D88C8--;
                    }
                } else if ((g_Pad0KeysRepeat & 0x8000) && oldColumn == D_801DF590[12].column && D_801D88D4 == 0) {
                    func_801D1B94(1);
                    D_801D88C0 = 2;
                    D_801DF590[13].row = D_801DF590[12].row + 1;
                }
                break;
            case 1:
                SysMenuHandleButtons(&D_801DF590[11]);
                if ((g_Pad0KeysPressed & 0x8000) && D_801DF590[11].scrolling == 0) {
                    func_801D1B94(1);
                    D_801D88C0 = 0;
                }
                break;
            case 2:
                cursor = &D_801DF590[13];
                oldRow = D_801DF590[13].row;
                SysMenuHandleButtons(cursor);
                if ((g_Pad0KeysPressed & 0x2000) && D_801DF590[13].row != 0 && D_801D88D4 == 0) {
                    func_801D1B94(1);
                    D_801D88C0 = 0;
                    D_801DF590[12].row = D_801DF590[13].row - 1;
                } else if ((g_Pad0KeysRepeat & 0x4000) && oldRow == D_801DF590[13].row) {
                    if (D_801D88C4 < lastRow) {
                        func_801D1B94(1);
                        D_801DF590[13].row = 0;
                        D_801D88C4++;
                    } else if (D_801D88C4 == 3 && D_801D88C8 < maxTop) {
                        func_801D1B94(1);
                        D_801D88D0 = 1;
                        D_801D88CC = -1;
                        D_801DF590[13].row = 0;
                    }
                } else if ((g_Pad0KeysRepeat & 0x1000) && oldRow == D_801DF590[13].row) {
                    if (D_801D88C4 != 0) {
                        func_801D1B94(1);
                        D_801DF590[13].row = 2;
                        D_801D88C4--;
                    } else if (D_801D88C8 > 0) {
                        func_801D1B94(1);
                        D_801D88D0 = 2;
                        D_801D88CC = -7;
                        D_801DF590[13].row = 2;
                        D_801D88C8--;
                    }
                }
                break;
            }
        }
    } else {
        switch (D_801D88D0) {
        case 2:
            if (++D_801D88CC == 0) {
                D_801D88CC = 0;
                D_801D88D0 = 0;
            }
            break;
        case 1:
            if (--D_801D88CC == -8) {
                D_801D88CC = 0;
                D_801D88D0 = 0;
                D_801D88C8++;
            }
            break;
        }
    }
}

// Draws the materia menu and handles its equipment, command, exchange and discard states.
s32 func_801D6C2C(s32 flags) {
    RECT rect;
    s32 unused[2];
    MenuRect* window;
    u8* labels;
    s32 i;
    s32 locked;
    u8* slots;
    s32 oldColumn;
    s32* materiaList;
    s32 oldRow;
    s32 columnStep;
    s32 rowStep;
    u32 materia;
    s32 weaponResult;
    s32 armorResult;
    u32 selectedMateria;

    D_801DF6BC = flags;
    if (!(flags & 0xFF)) {
        func_801D7FEC();
    }
    D_801D8B08 = &D_801DF510;
    D_80062F7C = &D_801DF510;
    locked = Savemap.memory_bank_3[0x6F] & 1;
    // The original writes the same byte 128 times, at the cursor table's start.
    for (i = 0; i < 0x80; i++) {
        ((u8*)&D_801DF510)[0x80] = 0xFF;
    }
    D_801DF6C4 = g_ActiveCharacters[D_801DF6B0].commandMenu;
    D_801D8B0C = g_BattleCharIdToCharId[Savemap.partyID[D_801DF6B0]];
    D_801DF6C0 = Savemap.party;
    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    if (D_801D882C == 0) {
        func_801D3E14(D_801DF6BC);
        i = 0;
        func_801D4418();
        func_801D4D94();
        setRECT(&rect, 0, 0, 255, 255);
        SysMenuSetDrawMode(0, 1, 0x7F, &rect);
        func_801D509C();
        SysMenuUnkNoop(10);
        SysMenuDrawString(0xBA, 0x14, func_80021280(D_801DF6C0[D_801D8B0C].weapon + 0x80), 7);
        window = &D_801D8868;
        SysMenuDrawString(0xBA, 0x2C, func_80021280(D_801DF6C0[D_801D8B0C].armor | 0x100), 7);
        labels = D_801D84E4[0];
        SysMenuDrawString(0x9A, 0x14, labels, 5);
        SysMenuDrawString(0x9A, 0x2C, labels + 0x14, 5);
        SysMenuDrawString(0xA2, 0x21, labels + 0x50, 7);
        SysMenuDrawString(0xA2, 0x39, labels + 0x64, locked == 0 ? 7 : 0);
        func_801D3AA0(0xD6, 0x20, g_WeaponTable[D_801DF6C0[D_801D8B0C].weapon].materiaSlot,
                      D_801DF6C0[D_801D8B0C].materia_weapon);
        func_801D3AA0(
            0xD6, 0x38, g_ArmorTable[D_801DF6C0[D_801D8B0C].armor].materiaSlot, D_801DF6C0[D_801D8B0C].materia_armor);
        setRECT(&rect, 0, 0, 255, 255);
        SysMenuSetDrawMode(0, 1, 0x7F, &rect);
        for (; i < 2; i++, window++) {
            SysMenuDrawWindow(window);
        }
        switch (D_801D8830) {
        case 1:
        case 3:
        case 8:
        case 9:
            SysMenuDrawWindow(&D_801D8878);
            SysMenuDrawWindow(&D_801D8878 + 1);
            break;
        default:
            if (D_801DF590[0].row != 0) {
                SysMenuDrawWindow(&D_801D8878);
                SysMenuDrawWindow(&D_801D8878 + 1);
            } else {
                SysMenuDrawWindow(&D_801D8888);
            }
            break;
        }
        // Dead store retained for the original block order.
        i = 0;
    } else {
        func_801D54B0(flags);
    }
    if (SysMenuGetMenuListState() == 0 && !SysMenuIsWindowActive()) {
        if (D_801D8830 >= 0 && (D_801D8830 < 2 || D_801D8830 == 8)) {
            if (g_Pad0KeysRepeat & 4) {
                do {
                    if (--D_801DF6B0 < 0) {
                        D_801DF6B0 = 2;
                    }
                } while (Savemap.partyID[D_801DF6B0] == 0xFF);
            } else if (g_Pad0KeysRepeat & 8) {
                do {
                    if (++D_801DF6B0 >= 3) {
                        D_801DF6B0 = 0;
                    }
                } while (Savemap.partyID[D_801DF6B0] == 0xFF);
            }
        }
        switch (D_801D8830) {
        case 11:
            break;
        case 1:
            oldColumn = D_801DF590[1].column;
            SysMenuHandleButtons(&D_801DF590[1]);
            break;
        case 4:
            oldColumn = D_801DF590[4].column;
            oldRow = D_801DF590[4].row;
            SysMenuHandleButtons(&D_801DF590[4]);
            columnStep = D_801DF590[4].column - oldColumn;
            rowStep = D_801DF590[4].row - oldRow;
            for (;;) {
                if (rowStep == 0 && columnStep == 0) {
                    if (D_801DF6C4[D_801DF590[4].row + D_801DF590[4].column * 4].unk4 != 0) {
                        D_801DF590[4].row = 0;
                        D_801DF590[4].column = 0;
                    } else {
                        break;
                    }
                }
                if (D_801DF6C4[D_801DF590[4].row + D_801DF590[4].column * 4].unk4 == 0) {
                    break;
                }
                D_801DF590[4].row += rowStep;
                D_801DF590[4].column += columnStep;
                D_801DF590[4].row &= 3;
                D_801DF590[4].column %= (s32)g_ActiveCharacters[D_801DF6B0].unk21;
            }
            break;
        default:
            SysMenuHandleButtons(&D_801DF590[D_801D8830]);
            break;
        }
        switch (D_801D8830) {
        case 0:
            // Identical if/else arms preserve the pad reload.
            if (locked != 0) {
                if (g_Pad0KeysPressed & 0x2040) {
                    D_801D8830 = 1;
                    D_801DF590[1].row = D_801DF590[0].row;
                    break;
                }
            } else {
                if (g_Pad0KeysPressed & 0x2040) {
                    D_801D8830 = 1;
                    D_801DF590[1].row = D_801DF590[0].row;
                    break;
                }
            }
            if (g_Pad0KeysPressed & 0x20) {
                if (D_801DF590[0].row == 0) {
                    func_801D1B94(1);
                    D_801D8830 = 4;
                    SysMenuSetCursorMovement(&D_801DF590[4], 0, 0, g_ActiveCharacters[D_801DF6B0].unk21, 4, 0, 0,
                                             g_ActiveCharacters[D_801DF6B0].unk21, 4, 0, 0, 1, 1, 0);
                } else if (locked == 0) {
                    func_801D1B94(1);
                    D_801D8830 = 8;
                    SysMenuSetCursorMovement(&D_801DF590[8], 0, 0, 1, 4, 0, 0, 1, 4, 0, 0, 0, 1, 0);
                    SysMenuSetCursorMovement(&D_801DF590[9], 0, 0, 1, 10, 0, 0, 1, 200, 0, 0, 0, 0, 0);
                } else {
                    func_801D1B94(3);
                }
            }
            break;
        case 1:
            if ((g_Pad0KeysPressed & 0x8000) && oldColumn == D_801DF590[1].column && oldColumn == 0) {
                D_801D8830 = 0;
                D_801DF590[0].row = D_801DF590[1].row;
            } else if (g_Pad0KeysPressed & 0x20) {
                switch (D_801DF590[1].row) {
                case 0:
                    slots = GetPartySlotWeaponMateriaSlots(D_801DF6B0);
                    break;
                case 1:
                    slots = GetPartySlotArmorMateriaSlots(D_801DF6B0);
                    break;
                }
                if (slots[D_801DF590[1].column] != 0 && locked == 0) {
                    func_801D1B94(1);
                    D_801D8830 = 3;
                } else {
                    if (locked != 0 && Savemap.partyID[D_801DF6B0] == 10) {
                        SysMenuRequestAddWindow(D_801D84C0, 7);
                    }
                    func_801D1B94(3);
                }
            } else if (g_Pad0KeysPressed & 0x10) {
                switch (D_801DF590[1].row) {
                case 0:
                    slots = GetPartySlotWeaponMateriaSlots(D_801DF6B0);
                    if (slots[D_801DF590[1].column] != 0 && locked == 0) {
                        selectedMateria = D_801DF6C0[D_801D8B0C].materia_weapon[D_801DF590[1].column];
                        if (selectedMateria != -1 && (weaponResult = SysMenuAddMateria(selectedMateria)) == -1) {
                            func_801D1B94(0x1BF);
                            D_801DF6C0[D_801D8B0C].materia_weapon[D_801DF590[1].column] = weaponResult;
                            SysInitPlayerStatFromEquip(D_801DF6B0);
                            SysInitPlayerStatFromMateria((u8)D_801DF6B0);
                            SysCalcTotalLureGilPreempVal();
                            break;
                        }
                    } else if (locked != 0 && Savemap.partyID[D_801DF6B0] == 10) {
                        SysMenuRequestAddWindow(D_801D84C0, 7);
                    }
                    func_801D1B94(3);
                    break;
                case 1:
                    slots = GetPartySlotArmorMateriaSlots(D_801DF6B0);
                    if (slots[D_801DF590[1].column] != 0 && locked == 0) {
                        selectedMateria = D_801DF6C0[D_801D8B0C].materia_armor[D_801DF590[1].column];
                        if (selectedMateria != -1 && (armorResult = SysMenuAddMateria(selectedMateria)) == -1) {
                            func_801D1B94(0x1BF);
                            D_801DF6C0[D_801D8B0C].materia_armor[D_801DF590[1].column] = armorResult;
                            SysInitPlayerStatFromEquip(D_801DF6B0);
                            SysInitPlayerStatFromMateria((u8)D_801DF6B0);
                            SysCalcTotalLureGilPreempVal();
                            break;
                        }
                    } else if (locked != 0 && Savemap.partyID[D_801DF6B0] == 10) {
                        SysMenuRequestAddWindow(D_801D84C0, 7);
                    }
                    func_801D1B94(3);
                    break;
                }
            } else if (g_Pad0KeysPressed & 0x40) {
                func_801D1B94(4);
                SysMenuSetMenuListAnimation(5, 0);
                SysMenuLoadMenuFileById(0);
                func_801D7FDC();
            } else if (g_Pad0KeysPressed & 0x80) {
                func_801D1B94(1);
                SysMenuSetMenuListAnimation(4, 4);
                SysMenuLoadMenuFileById(4);
                D_80062F6C = D_801DF6B0;
                func_801D7FDC();
            }
            break;
        case 3:
            if (D_801DF590[3].scrolling == 0) {
                if (g_Pad0KeysPressed & 0x20) {
                    func_801D1B94(0x1BF);
                    switch (D_801DF590[1].row) {
                    case 0:
                        materia = D_801DF6C0[D_801D8B0C].materia_weapon[D_801DF590[1].column];
                        D_801DF6C0[D_801D8B0C].materia_weapon[D_801DF590[1].column] =
                            Savemap.materia[D_801DF590[3].rowOffset + D_801DF590[3].row];
                        D_801D8830 = 1;
                        Savemap.materia[D_801DF590[3].rowOffset + D_801DF590[3].row] = materia;
                        break;
                    case 1:
                        materia = D_801DF6C0[D_801D8B0C].materia_armor[D_801DF590[1].column];
                        D_801D8830 = D_801DF590[1].row;
                        D_801DF6C0[D_801D8B0C].materia_armor[D_801DF590[1].column] =
                            Savemap.materia[D_801DF590[3].rowOffset + D_801DF590[3].row];
                        Savemap.materia[D_801DF590[3].rowOffset + D_801DF590[3].row] = materia;
                        break;
                    }
                    SysInitPlayerStatFromEquip(D_801DF6B0);
                    SysInitPlayerStatFromMateria((u8)D_801DF6B0);
                    SysCalcTotalLureGilPreempVal();
                } else if (g_Pad0KeysPressed & 0x40) {
                    func_801D1B94(4);
                    D_801D8830 = 1;
                }
            }
            break;
        case 4:
            if (g_Pad0KeysPressed & 0x20) {
                func_801D1B94(1);
                switch (D_801DF6C4[D_801DF590[4].column * 4 + D_801DF590[4].row].initialCursorAction) {
                case 1:
                case 8:
                    func_801D3A24();
                    D_801D8830 = 5;
                    SysMenuSetCursorMovement(&D_801DF590[5], 0, 0, 3, 3, 0, 0, 3, 18, 0, 0, 2, 0, 0);
                    break;
                case 2:
                case 9:
                    D_801D8830 = 6;
                    SysMenuSetCursorMovement(&D_801DF590[6], 0, 0, 1, 3, 0, 0, 1, 16, 0, 0, 0, 0, 0);
                    break;
                case 4:
                    D_801D8830 = 7;
                    SysMenuSetCursorMovement(&D_801DF590[7], 0, 0, 2, 3, 0, 0, 2, 12, 0, 0, 2, 0, 0);
                    break;
                }
            } else if (g_Pad0KeysPressed & 0x40) {
                func_801D1B94(4);
                D_801D8830 = 0;
            }
            break;
        case 5:
            if (D_801DF590[5].scrolling == 0 && (g_Pad0KeysPressed & 0x40)) {
                func_801D1B94(4);
                D_801D8830 = 4;
            }
            break;
        case 6:
            if (D_801DF590[6].scrolling == 0 && (g_Pad0KeysPressed & 0x40)) {
                func_801D1B94(4);
                D_801D8830 = 4;
            }
            break;
        case 7:
            if (D_801DF590[7].scrolling == 0 && (g_Pad0KeysPressed & 0x40)) {
                func_801D1B94(4);
                D_801D8830 = 4;
            }
            break;
        case 8:
            if (g_Pad0KeysPressed & 0x20) {
                switch (D_801DF590[8].row) {
                case 0:
                    func_801D1B94(1);
                    func_801D2E78(0);
                    break;
                case 1:
                    func_801D5194();
                    func_801D1B94(1);
                    D_801D8830 = 11;
                    D_801D882C = 1;
                    break;
                case 2:
                    func_801D1B94(0x1BF);
                    for (i = 0; i < 8; i++) {
                        materia = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801DF6B0]]].materia_weapon[i];
                        if (materia != -1 && materia != SysMenuAddMateria(materia)) {
                            Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801DF6B0]]].materia_weapon[i] = -1;
                        }
                        materia = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801DF6B0]]].materia_armor[i];
                        if (materia != -1 && materia != SysMenuAddMateria(materia)) {
                            Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_801DF6B0]]].materia_armor[i] = -1;
                        }
                    }
                    SysInitPlayerStatFromEquip(D_801DF6B0);
                    SysInitPlayerStatFromMateria((u8)D_801DF6B0);
                    SysCalcTotalLureGilPreempVal();
                    break;
                case 3:
                    func_801D1B94(1);
                    D_801D8830 = 9;
                    break;
                }
            } else if (g_Pad0KeysPressed & 0x40) {
                func_801D1B94(4);
                D_801D8830 = 0;
            }
            break;
        case 9:
            if (D_801DF590[9].scrolling == 0) {
                if (g_Pad0KeysPressed & 0x20) {
                    if (Savemap.materia[D_801DF590[9].row + D_801DF590[9].rowOffset] != -1) {
                        func_801D1B94(1);
                        SysMenuSetCursorMovement(&D_801DF590[10], 0, 1, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0);
                        D_801D8830 = 10;
                    } else {
                        func_801D1B94(3);
                    }
                } else if (g_Pad0KeysPressed & 0x40) {
                    func_801D1B94(4);
                    D_801D8830 = 8;
                }
            }
            break;
        case 10:
            if (g_Pad0KeysPressed & 0x20) {
                if (D_801DF590[10].row == 0) {
                    func_801D1B94(1);
                    D_801D8830 = 9;
                    materiaList = Savemap.materia;
                    materiaList[D_801DF590[9].row + D_801DF590[9].rowOffset] = -1;
                } else {
                    func_801D1B94(1);
                }
                D_801D8830 = 9;
            } else if (g_Pad0KeysPressed & 0x40) {
                func_801D1B94(4);
                D_801D8830 = 9;
            }
            break;
        case 11:
            func_801D5BD0();
            break;
        }
    }
}

void func_801D7FDC(void) { D_80062D9C = 0; }

void func_801D7FEC(void) {}

// Moves D_801D88EC[0] by 0x80 down or up on pad bits 8 and 2, and advances
// D_801D88E0[0] by 0x20 on every call.
void func_801D7FF4(void) {
    if (D_80062D80 & 8) {
        D_801D88EC[0] -= 0x80;
    }
    if (D_80062D80 & 2) {
        D_801D88EC[0] += 0x80;
    }
    D_801D88E0[0] += 0x20;
}

// Reads the triangles of a TMD into obj (one at most) and prepares a
// textured primitive for each. The loadTMD of the PsyQ tmdview samples.
void func_801D8070(u_long* tmd, TmdObject* obj) {
    TMD_PRIM tmdprim;
    s32 unused[2];
    TmdVert* vert;
    POLY_FT3* prim0;
    POLY_FT3* prim1;
    s32 i;
    s32 numPrims;

    vert = obj->vert;
    prim0 = obj->prim[0];
    prim1 = obj->prim[1];
    if ((numPrims = OpenTMD(tmd, 0)) > TMD_MAX_PRIMS) {
        numPrims = TMD_MAX_PRIMS;
    }
    for (i = 0; i < numPrims && ReadTMD(&tmdprim) != 0; i++, vert++, prim0++, prim1++) {
        SetPolyFT3(prim0);
        SetShadeTex(prim0, 1);
        copyVector(&vert->n0, &tmdprim.n0);
        copyVector(&vert->n1, &tmdprim.n1);
        copyVector(&vert->n2, &tmdprim.n2);
        copyVector(&vert->v0, &tmdprim.x0);
        copyVector(&vert->v1, &tmdprim.x1);
        copyVector(&vert->v2, &tmdprim.x2);
        prim0->clut = GetClut(0, 0x1FE);
        prim0->tpage = GetTPage(1, 1, 0x340, 0);
        *prim1 = *prim0;
    }
    obj->n = i;
}

void func_801D827C(s32 arg0, s32 arg1) {}

void func_801D8284(void) {}

void func_801D828C(void) {}

void func_801D8294(void) {}

void func_801D829C(void) {}
