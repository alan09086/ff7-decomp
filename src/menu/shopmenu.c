//! PSYQ=3.3 CC1=2.7.2
#include <game.h>
#ifdef PLATFORM_PSYZ
// Names another native menu overlay defines too: the native build links
// every menu overlay into one program, so each copy gets a prefix.
#define func_801D01D8 SHOPMENU_func_801D01D8
#define func_801D00C4 SHOPMENU_func_801D00C4
#endif

// The same tables as in itemmenu.c: the shop draws the same item type icons.
typedef enum {
    WEAPON_INDEX_CLOUD_MAX = 0x10,
    WEAPON_INDEX_BARRET_MAX = 0x20,
    WEAPON_INDEX_TIFA_MAX = 0x30,
    WEAPON_INDEX_AERIS_MAX = 0x3E,
    WEAPON_INDEX_RED_XIII_MAX = 0x49,
    WEAPON_INDEX_YUFFIE_MAX = 0x57,
    WEAPON_INDEX_CAIT_SITH_MAX = 0x65,
    WEAPON_INDEX_VINCENT_MAX = 0x72
} WeaponIndex;

typedef enum {
    ITEM_ICON_ITEM = 0,
    ITEM_ICON_SWORD = 1,
    ITEM_ICON_GLOVE = 2,
    ITEM_ICON_GUN_ARM = 3,
    ITEM_ICON_CLIP = 4,
    ITEM_ICON_STAFF = 5,
    ITEM_ICON_MEGAPHONE = 6,
    ITEM_ICON_GUN = 7,
    ITEM_ICON_SPEAR = 8,
    ITEM_ICON_SHURIKEN = 9,
    ITEM_ICON_ARMOR = 0xA,
    ITEM_ICON_ACCESSORY = 0xB
} ItemIcon;

#define ITEM_TYPE_WEAPON_BASE 0x80
#define ITEM_TYPE_ARMOR_BASE 0x100
#define ITEM_TYPE_ACCESSORY_BASE 0x120
#define ITEM_TYPE_END 0x140

#define ITEM_ICON_BASE_U 0x60
#define ITEM_ICON_BASE_V 0x70
#define ITEM_ICON_SIZE 0x10
#define ITEM_ICON_CLUT 1

// One line of a shop's stock.
typedef struct {
    /* 0x00 */ s16 type; // 0: item, 1: materia, 2: counts as zero owned
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s32 id;
} ShopItem; // size: 0x8

typedef struct {
    /* 0x00 */ u8 unk0; // index into D_801D42C8, the 20-byte title strings
    /* 0x01 */ u8 unk1;
    /* 0x02 */ s16 numItems;
    /* 0x04 */ ShopItem items[10];
} ShopEntry; // size: 0x54

typedef struct {
    /* 0x000 */ u32 itemPrice[0x180]; // indexed by item id
    /* 0x600 */ s32 materiaPrice[1];  // indexed by materia id
} ShopData;

// The record behind the stat lines of the item detail panel.
typedef struct {
    /* 0x00 */ u8 level;     // stars drawn filled
    /* 0x01 */ u8 numLevels; // stars drawn
    /* 0x02 */ u8 unk2[2];
    /* 0x04 */ u32 nextLevelAp;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ s16 statChange[8]; // signed change of each stat, 0 when none
    /* 0x1A */ Unk80062F7CMateriaAttribute materiaAttributes[5];
} ItemDetail;

extern u8 D_80062FFC; // attribute type of the materia on show
extern u8 D_801D42C8[][20];
extern u8 D_801D6154[][10]; // element names
extern u8 D_801D62E0[];     // detail labels, 20 bytes apart
extern u8 D_801D62F4[];
extern u8 D_801D636C[];
extern u8 D_801D6380[];
extern u8 D_801D6394[];
extern u8 D_801D63A8[];
extern ShopEntry D_801D4714[];
extern u8 D_801D63D0[][20];
extern u8 D_801D678A[]; // "D" label; the "A" label is the 2 bytes before it
extern ShopData D_801D6854;
extern s32 D_801D6588; // fade brightness
extern s32 D_801D7058;
extern MenuRect D_801D70D4;
extern ItemDetail* D_801D70DC;
extern ShopData* D_801D70E0;
extern s32 D_801D70E4;
extern s32 D_801D70E8;
extern s32 D_801D70EC;
extern s32 D_801D70F0;
extern s32 D_801D70F4;      // -1 ends the frame loop
extern s32 D_801D70F8;      // frame buffer index
extern OT_TYPE* D_801D70FC; // ordering table of this frame
extern OT_TYPE D_801D7100[2];
extern DRAWENV D_801D9508[2];
extern DISPENV D_801D95C0[2];
extern MenuTable D_801D95E8[];
extern u_long D_801D96BC[];
extern u_long D_801DBEBC[];
extern u_long D_801DEBBC[];

const char* func_80021258(s32 materiaId); // the name of a materia
void SysMenuSetDrawenv(DRAWENV* drawEnv, RECT* rect);
void SysMenuDrawScrollbarTrack(RECT* rect);
void SysMenuDrawDigitsWithLeadingZeroes(s32 x, s32 y, s32 value, s32 digits, s32 color);
void SysMenuDrawDigitsWithoutLeadingZeroes(s32 x, s32 y, s32 value, s32 digits, s32 color);
void SysMenuDrawSingleFontLetter(s32 x, s32 y, s32 letter, s32 color);
void SysMenuDrawTexturedRect(s16, s16, s32, s32, s32, s32, s32, s32);
void SysMenuDrawWindow(MenuRect* window);
void SysMenuLoadAvatars(void);
void SysMenuLoadCharacterClutFromRam(u_long* image);
void SysMenuStoreCharacterClutToRam(u_long* image);
// The definition returns u16 (1F6B4.c). The PS1 code matches with this s32
// declaration; natively the upper half of the return register is not
// extended (see FieldEntityGetDirVectorY in field_bg.c).
#ifdef PLATFORM_PSYZ
u16 SysMenuSearchItem(s32 item);
#else
s32 SysMenuSearchItem(s32 item);
#endif
void InputUpdateKeyStates(void);
void func_801D0FE0(s32 arg0);
s32 func_801D16D4(void);
void func_801D1AE0(void);
s32 func_801D1CC4(s32 frame);
void func_801D40A8(void);
s32 func_801D1868(void);
void func_80026B64(s32 value);
#ifdef PLATFORM_PSYZ
// The PS1 links this call by address (config/sym_export.us.txt); the native
// build has only the name of the C function in src/main/26B70.c.
#define func_80027990 MENU_OutlineRect
#endif
void func_80027990(s32 x, s32 y, s32 w, s32 h, s32 brightness);
void SysMenuDrawAvatar2(s32 x, s32 y, s32 w, s32 h, s32 tx, s32 ty, s32 tw, s32 th, s32 clut, s32 tex);

// Plays a menu sound effect.
void func_801D0084(u16 soundEffectId) {
    g_AkaoCmd.opcode = AKAO_PLAY_MENU_SOUND;
    g_AkaoCmd.params[0] = soundEffectId;
    g_AkaoCmd.params[1] = soundEffectId;
    AkaoExec();
}

// Draws the type icon of an item at (x, y). The same function as
// ITEMMENU_DrawItemTypeIcon in itemmenu.c.
void func_801D00C4(s16 x, s16 y, s32 itemId) {
    s32 icon;

    if (itemId < ITEM_TYPE_WEAPON_BASE) {
        icon = ITEM_ICON_ITEM;
    } else if (itemId < ITEM_TYPE_ARMOR_BASE) {
        itemId -= ITEM_TYPE_WEAPON_BASE;
        if (itemId < WEAPON_INDEX_CLOUD_MAX) {
            icon = ITEM_ICON_SWORD;
        } else if (itemId < WEAPON_INDEX_BARRET_MAX) {
            icon = ITEM_ICON_GUN_ARM;
        } else if (itemId < WEAPON_INDEX_TIFA_MAX) {
            icon = ITEM_ICON_GLOVE;
        } else if (itemId < WEAPON_INDEX_AERIS_MAX) {
            icon = ITEM_ICON_STAFF;
        } else if (itemId < WEAPON_INDEX_RED_XIII_MAX) {
            icon = ITEM_ICON_CLIP;
        } else if (itemId < WEAPON_INDEX_YUFFIE_MAX) {
            icon = ITEM_ICON_SHURIKEN;
        } else if (itemId < WEAPON_INDEX_CAIT_SITH_MAX) {
            icon = ITEM_ICON_MEGAPHONE;
        } else if (itemId < WEAPON_INDEX_VINCENT_MAX) {
            icon = ITEM_ICON_GUN;
        } else {
            icon = ITEM_ICON_SPEAR;
        }
    } else if (itemId < ITEM_TYPE_ACCESSORY_BASE) {
        icon = ITEM_ICON_ARMOR;
    } else {
        icon = ITEM_ICON_ACCESSORY;
    }
    {
        s32 texU = ((icon & 1) << 4) | ITEM_ICON_BASE_U;
        s32 texV = (((u32)icon >> 1) << 4) + ITEM_ICON_BASE_V;
        SysMenuDrawTexturedRect(x, y, texU, texV, ITEM_ICON_SIZE, ITEM_ICON_SIZE, ITEM_ICON_CLUT, 0);
    }
}

s32 func_801D01B8(s32 arg0) { return arg0 < 0; }

s32 func_801D01C0(s32 arg0) {
    if (arg0 < 0) {
        arg0 = -arg0;
    }
    return arg0;
}

// Draws one line for each stat that the item changes: its name, a plus or
// minus sign, the two-digit amount, and a percent sign for the last two stats.
void func_801D01D8(void) {
    s32 i;
    s32 row;
    s32 color;

    row = 0;
    for (i = 0; i < 8; i++) {
        if (D_801D70DC->statChange[i] != 0) {
            if (func_801D01B8(D_801D70DC->statChange[i])) {
                SysMenuDrawSingleFontLetter(0xB4, row * 11 + 0x9A, 0xE1, 7);
                color = 2;
            } else {
                SysMenuDrawSingleFontLetter(0xB4, row * 11 + 0x9A, 0xB3, 7);
                color = 6;
            }
            SysMenuDrawDigitsWithLeadingZeroes(
                0xBC, row * 11 + 0x9A, func_801D01C0(D_801D70DC->statChange[i]), 2, color);
            SysMenuSetDrawMode(0, 1, 0x1F, NULL);
            SysMenuDrawString(0x78, row * 11 + 0x98, D_801D63D0[i], 7);
            if (i >= 6) {
                SysMenuDrawSingleFontLetter(0xCA, row * 11 + 0x9A, 0xD3, 7);
            }
            row++;
        }
    }
    SysMenuSetDrawMode(0, 1, 0x1F, NULL);
}

// Draws the materia detail panel: element, name and orb, then either the level
// stars, AP and the effect lines, or for Enemy Skill (0x2C) the scrolling list
// of learned skills and the 24 skill marks.
void func_801D0340(s32 materia, s32 scroll, DRAWENV* drawEnv) {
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
        SysMenuDrawString(0x18, 0x72, D_801D6154[j], 6);
    }
    SysMenuDrawString(0x18, 0x64, func_80021258(materiaId), 7);
    color = SysMenuGetMateriaColorByType(materiaId);
    SysMenuDrawTexturedRect(8, 0x63, 0x80, 0x20, 0x10, 0x10, (s16)color, 0);
    if (materiaId != 0x30 && materiaId != 0x49 && materiaId != 0x5A && materiaId != 0x2C) {
        for (i = 0; i < D_801D70DC->numLevels; i++) {
            if (i < D_801D70DC->level) {
                SysMenuDrawTexturedRect(i * 15 + 0x7C, 0x63, 0x90, 0x20, 16, 16, (s16)color, 0);
            } else {
                SysMenuDrawTexturedRect(i * 15 + 0x7C, 0x63, 0x90, 0x30, 16, 16, (s16)color, 0);
            }
        }
        SysMenuDrawDigitsWithoutLeadingZeroes(0x96, 0x7E, D_801D70DC->nextLevelAp, 7, 7);
        if (((u32)materia >> 8) != 0xFFFFFF) {
            SysMenuDrawDigitsWithoutLeadingZeroes(0x8F, 0x72, (u32)materia >> 8, 8, 7);
            SysMenuSetDrawMode(0, 1, 0x1F, NULL);
        } else {
            SysMenuSetDrawMode(0, 1, 0x1F, NULL);
            SysMenuDrawString(0x96, 0x72, D_801D62F4, 7);
        }
        SysMenuDrawString(0x3C, 0x7E, D_801D62E0, 5);
        SysMenuDrawString(0x70, 0x8C, D_801D62E0 - 0x64, 5);
        SysMenuDrawString(0x7C, 0x72, D_801D62E0 - 0x14, 5);
        SysMenuDrawString(8, 0x8C, D_801D62E0 - 0x78, 5);
        SysMenuDrawString(0x70, 0x8C, D_801D62E0 - 0x64, 5);
        switch (D_80062FFC) {
        case 1:
            for (i = 0, row = 0; i < 5; i++) {
                if (D_801D70DC->materiaAttributes[i].value != 0xFF) {
                    color = D_801D70DC->materiaAttributes[i].selected ? 7 : 0;
                    SysMenuDrawString(
                        0x18, row * 12 + 0x98, SysKernGetString(0, D_801D70DC->materiaAttributes[i].value, 8), color);
                    row++;
                }
            }
            break;
        case 2:
            SysMenuDrawString(0x14, 0x98, SysKernGetString(1, D_801D70DC->materiaAttributes[0].value, 8), 7);
            break;
        case 3:
        case 0x13:
            for (i = 0, row = 0; i < 5; i++) {
                if (D_801D70DC->materiaAttributes[i].value != 0xFF) {
                    color = D_801D70DC->materiaAttributes[i].selected ? 7 : 0;
                    SysMenuDrawString(
                        0x18, row * 12 + 0x98, SysKernGetString(5, D_801D70DC->materiaAttributes[i].value, 8), color);
                    row++;
                }
            }
            break;
        default:
            switch (materiaId) {
            case 0:
                SysMenuDrawString(0x12, 0x98, D_801D63D0[9], 7);
                SysMenuDrawDigitsWithLeadingZeroes(84, 0x9A, D_801D70DC->materiaAttributes[0].selected, 2, 6);
                SysMenuDrawSingleFontLetter(76, 0x9A, 0xB3, 7);
                SysMenuDrawSingleFontLetter(98, 0x9A, 0xD3, 7);
                break;
            case 1:
                SysMenuDrawString(0x12, 0x98, D_801D63D0[8], 7);
                SysMenuDrawDigitsWithLeadingZeroes(84, 0x9A, D_801D70DC->materiaAttributes[0].selected, 2, 6);
                SysMenuDrawSingleFontLetter(76, 0x9A, 0xB3, 7);
                SysMenuDrawSingleFontLetter(98, 0x9A, 0xD3, 7);
                break;
            case 2:
                SysMenuDrawString(0x12, 0x98, D_801D636C, 7);
                SysMenuDrawDigitsWithLeadingZeroes(86, 0x9A, D_801D70DC->materiaAttributes[0].selected, 2, 6);
                SysMenuDrawSingleFontLetter(78, 0x9A, 0xB3, 7);
                SysMenuDrawSingleFontLetter(100, 0x9A, 0xD3, 7);
                break;
            case 3:
                SysMenuDrawString(0x12, 0x98, D_801D6394, 7);
                SysMenuDrawDigitsWithLeadingZeroes(68, 0x9A, D_801D70DC->materiaAttributes[0].selected, 2, 6);
                SysMenuDrawSingleFontLetter(60, 0x9A, 0xB3, 7);
                SysMenuDrawSingleFontLetter(82, 0x9A, 0xD3, 7);
                break;
            case 4:
                SysMenuDrawString(0x12, 0x98, D_801D63A8, 7);
                SysMenuDrawDigitsWithLeadingZeroes(60, 0x9A, D_801D70DC->materiaAttributes[0].selected, 2, 6);
                SysMenuDrawSingleFontLetter(52, 0x9A, 0xB3, 7);
                SysMenuDrawSingleFontLetter(74, 0x9A, 0xD3, 7);
                break;
            case 16:
                SysMenuDrawString(0x12, 0x98, D_801D6380, 7);
                SysMenuDrawDigitsWithLeadingZeroes(68, 0x9A, D_801D70DC->materiaAttributes[0].selected, 3, 6);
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
                SysMenuDrawString(0x12, 0x98, D_801D63D0[materiaId + 5], 7);
                break;
            default:
                SysMenuDrawString(0x12, 0x98, func_80021258(materiaId), 7);
                break;
            }
            SysMenuSetDrawMode(0, 1, 0x1F, NULL);
            break;
        }
        func_801D01D8();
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

// Draws the full-screen fade tile at brightness D_801D6588, then moves the
// brightness by fadeDirection and clamps it to 0..255. Returns the new value.
s32 func_801D0C88(s32 fadeDirection) {
    RECT rect;

    setTile(g_PolyPtr.tile);
    SetSemiTrans(g_PolyPtr.tile, 1);
    g_PolyPtr.tile->x0 = 0;
    g_PolyPtr.tile->y0 = 0;
    g_PolyPtr.tile->w = 384;
    g_PolyPtr.tile->h = 232;
    g_PolyPtr.tile->r0 = D_801D6588;
    g_PolyPtr.tile->g0 = D_801D6588;
    g_PolyPtr.tile->b0 = D_801D6588;
    AddPrim(g_CurrentOT, g_PolyPtr.tile++);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, 0x5F, &rect);
    D_801D6588 += fadeDirection;
    if (D_801D6588 < 0) {
        D_801D6588 = 0;
    }
    if (D_801D6588 >= 0x100) {
        D_801D6588 = 0xFF;
    }
    return D_801D6588;
}

// Draws the eight materia slots of a weapon or armor at (x, y): the links
// between paired slots, then the slot frames, then the bar behind them.
void func_801D0E00(s32 x, s32 y, u8* slots) {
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

// Counts the materia with this id in the party's materia stock.
s32 func_801D0F90(s32 materiaId) {
    s32 i;
    s32 count;

    if (materiaId == 0xFF) {
        return 0;
    }
    for (i = 0, count = 0; i < MAX_MATERIA_COUNT; i++) {
        if ((Savemap.materia[i] & 0xFF) == materiaId) {
            count++;
        }
    }
    return count;
}

// Selects shop arg0 and resets the shop menu state.
void func_801D0FE0(s32 arg0) {
    _D_80062DFD = 1;
    D_801D70E4 = arg0;
    D_801D70EC = D_801D4714[arg0].unk1;
    D_801D70E8 = D_801D4714[arg0].unk0;
    D_801D70F0 = 0;
}

// Sell price of a materia (id in the low byte, AP above it): its AP, or 70
// times its price when the AP field says it is mastered.
s32 func_801D104C(u32 materia) {
    s32 price;

    if (materia == -1) {
        return 0;
    }
    price = D_801D70E0->materiaPrice[materia & 0xFF];
    if (price == 1) {
        return 1;
    }
    materia >>= 8;
    if (materia == 0xFFFFFF) {
        materia = price * 70;
    }
    return materia;
}

// Price of a mastered materia: 70 times its price.
s32 func_801D10B0(s32 materia) {
    s32 price;

    if (materia == -1) {
        return 0;
    }
    price = D_801D70E0->materiaPrice[materia & 0xFF];
    if (price == 1) {
        return 1;
    }
    return price * 70;
}

// Draws the shop's title string and the window around it. The string is
// centered on a point 59 pixels right of the window's left edge.
void func_801D1104(void) {
    s32 width;
    s32 offset;
    s32 x;

    SysMenuUnkNoop(0x80);
    width = SysGetSingleStringWidth(D_801D42C8[D_801D70E8]);
    x = D_801D70D4.x;
    offset = width / 2 - 0x3B;
    SysMenuDrawString(x - offset, 0xB, D_801D42C8[D_801D70E8], 7);
    SysMenuDrawWindow(&D_801D70D4);
}

// Draws the party highlights, then each visible character's portrait with
// the attack and defense the selected stock line would give them.
void func_801D11A4(s32 frame) {
    RECT rect;
    s32 i;
    s32 character;
    s32 x;
    s32 y;
    s32 color;
    s32 attack;
    s32 defense;
    s32 oldAttack;
    s32 oldDefense;
    s32 rowOffset;
    s16 weapon;
    s16 armor;

    for (i = 0; i < 3; i++) {
        character = Savemap.partyID[i];
        if (character != 0xFF) {
            color = frame & 0x7F;
            x = character % 3 * 114 + 14;
            y = character / 3 * 25 + 145;
            if (color >= 0x40) {
                color = 0x7F - color;
            }
            func_80027990(x, y, 24, 24, color * 4);
        }
    }
    func_80026B64(2);
    for (i = 0; i < NUM_CHARACTERS; i++) {
        if ((Savemap.phs_visibility_mask >> i) & 1) {
            x = i % 3 * 114 + 14;
            y = i / 3 * 25 + 145;
            SysMenuDrawAvatar2(x, y, 24, 24, i >= 5 ? 48 : 0, i % 5 * 48, 48, 48, i, 0);
            rect.x = 0;
            rect.y = 0;
            rect.w = 256;
            rect.h = 256;
            SysMenuSetDrawMode(0, 1, 0x3F, &rect);
            weapon = Savemap.party[i].weapon;
            armor = Savemap.party[i].armor;
            attack = g_WeaponTable[weapon].attack;
            defense = g_ArmorTable[armor].defense;
            rowOffset = D_801D95E8[1].rowOffset;
            character = D_801D4714[D_801D70E4].items[D_801D95E8[1].row + rowOffset].id;
            oldDefense = defense;
            oldAttack = attack;
            switch (D_801D4714[D_801D70E4].items[D_801D95E8[1].row + rowOffset].type) {
            case 1:
                continue;
            case 0:
                if (character < ITEM_TYPE_WEAPON_BASE) {
                    continue;
                } else if (character < ITEM_TYPE_ARMOR_BASE) {
                    if (!((g_WeaponTable[character - ITEM_TYPE_WEAPON_BASE].equipMask >> i) & 1)) {
                        continue;
                    }
                    attack = g_WeaponTable[character - ITEM_TYPE_WEAPON_BASE].attack;
                } else if (character < ITEM_TYPE_ACCESSORY_BASE) {
                    if (!((g_ArmorTable[character - ITEM_TYPE_ARMOR_BASE].equipMask >> i) & 1)) {
                        continue;
                    }
                    defense = g_ArmorTable[character - ITEM_TYPE_ARMOR_BASE].defense;
                } else if (character < ITEM_TYPE_END) {
                    continue;
                }
                break;
            case 2:
                continue;
            }
            if (oldAttack < attack) {
                color = 6;
            } else {
                color = 7;
                if (attack < oldAttack) {
                    color = 2;
                }
            }
            SysMenuDrawString(x + 29, y + 14, D_801D678A, 5);
            SysMenuDrawString(x + 29, y + 2, D_801D678A - 2, 5);
            SysMenuDrawDigitsWithoutLeadingZeroes(x + 48, y + 4, oldAttack, 3, 7);
            SysMenuDrawSingleFontLetter(x + 69, y + 4, 0xDA, 5);
            SysMenuDrawDigitsWithoutLeadingZeroes(x + 77, y + 4, attack, 3, color);
            if (oldDefense < defense) {
                color = 6;
            } else {
                color = 7;
                if (defense < oldDefense) {
                    color = 2;
                }
            }
            SysMenuDrawDigitsWithoutLeadingZeroes(x + 48, y + 16, oldDefense, 3, 7);
            SysMenuDrawSingleFontLetter(x + 69, y + 16, 0xDA, 5);
            SysMenuDrawDigitsWithoutLeadingZeroes(x + 77, y + 16, defense, 3, color);
            rect.x = 0;
            rect.y = 0;
            rect.w = 256;
            rect.h = 256;
            SysMenuSetDrawMode(0, 1, 0x3F, &rect);
        }
    }
    func_80026B64(0x80);
}

// How many of the selected stock line the party holds in its inventory or
// its materia stock.
s32 func_801D16D4(void) {
    s32 index;
    s32 type;
    s32 id;
    s32 count;

    index = D_801D95E8[1].row + D_801D95E8[1].rowOffset;
    type = D_801D4714[D_801D70E4].items[index].type;
    id = D_801D4714[D_801D70E4].items[index].id;
    switch (type) {
    case 0:
        count = SysMenuSearchItem(id) & 0xFFFF;
        if (count == 0xFFFF) {
            count = 0;
        } else {
            count >>= 9;
        }
        break;
    case 1:
        count = func_801D0F90(id & 0xFF);
        break;
    case 2:
        count = 0;
        break;
    }
    return count;
}

// Counts the materia with this id that visible party members have in their
// weapon and armor slots.
s32 func_801D17B0(s32 materiaId) {
    s32 i;
    s32 j;
    s32 count;

    if (materiaId == 0xFF) {
        return 0;
    }
    count = 0;
    for (i = 0; i < NUM_CHARACTERS; i++) {
        if ((Savemap.phs_visibility_mask >> i) & 1) {
            for (j = 0; j < 8; j++) {
                if ((Savemap.party[i].materia_weapon[j] & 0xFF) == (materiaId & 0xFF)) {
                    count++;
                }
            }
            for (j = 0; j < 8; j++) {
                if ((Savemap.party[i].materia_armor[j] & 0xFF) == (materiaId & 0xFF)) {
                    count++;
                }
            }
        }
    }
    return count;
}

// Counts how many of the selected stock line the visible members have
// equipped: a weapon, armor or accessory for an item, a materia in any
// weapon or armor slot for a materia.
s32 func_801D1868(void) {
    s32 i;
    s32 j;
    s32 count;
    s32 id;

    count = 0;
    id = D_801D4714[D_801D70E4].items[D_801D95E8[1].row + D_801D95E8[1].rowOffset].id;
    for (i = 0; i < NUM_CHARACTERS; i++) {
        if ((Savemap.phs_visibility_mask >> i) & 1) {
            switch (D_801D4714[D_801D70E4].items[D_801D95E8[1].row + D_801D95E8[1].rowOffset].type) {
            case 0:
                if (id < ITEM_TYPE_WEAPON_BASE) {
                } else if (id < ITEM_TYPE_ARMOR_BASE) {
                    if (Savemap.party[i].weapon + ITEM_TYPE_WEAPON_BASE == id) {
                        count++;
                    }
                } else if (id < ITEM_TYPE_ACCESSORY_BASE) {
                    if (Savemap.party[i].armor + ITEM_TYPE_ARMOR_BASE == id) {
                        count++;
                    }
                } else if (id < ITEM_TYPE_END) {
                    if (Savemap.party[i].accessory + ITEM_TYPE_ACCESSORY_BASE == id) {
                        count++;
                    }
                }
                break;
            case 1:
                for (j = 0; j < 8; j++) {
                    if ((Savemap.party[i].materia_weapon[j] & 0xFF) == (id & 0xFF)) {
                        count++;
                    }
                }
                for (j = 0; j < 8; j++) {
                    if ((Savemap.party[i].materia_armor[j] & 0xFF) == (id & 0xFF)) {
                        count++;
                    }
                }
                break;
            case 2:
                break;
            }
        }
    }
    return count;
}

// Counts the visible party members who have this weapon or armor equipped.
s32 func_801D1A2C(s32 itemId) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < NUM_CHARACTERS; i++) {
        if ((Savemap.phs_visibility_mask >> i) & 1) {
            if (itemId < ITEM_TYPE_WEAPON_BASE) {
            } else if (itemId < ITEM_TYPE_ARMOR_BASE) {
                if (Savemap.party[i].weapon + ITEM_TYPE_WEAPON_BASE == itemId) {
                    count++;
                }
            } else if (itemId < ITEM_TYPE_ACCESSORY_BASE) {
                if (Savemap.party[i].armor + ITEM_TYPE_ARMOR_BASE == itemId) {
                    count++;
                }
            } else if (itemId < ITEM_TYPE_END) {
                // The original reads the armor slot here, not the accessory.
                if (Savemap.party[i].armor + ITEM_TYPE_ACCESSORY_BASE == itemId) {
                    count++;
                }
            }
        }
    }
    return count;
}

// Opens the shop: three cursor tables, backups of the character CLUT, the
// avatars and the font, then the avatars of the party.
void func_801D1AE0(void) {
    s32 unused[2];

    D_801D70E0 = &D_801D6854;
    SysMenuSetCursorMovement(&D_801D95E8[0], 0, 0, 3, 1, 0, 0, 3, 1, 0, 0, 1, 0, 0);
    SysMenuSetCursorMovement(&D_801D95E8[2], 0, 0, 2, 10, 0, 0, 2, 160, 0, 0, 2, 0, 0);
    SysMenuSetCursorMovement(&D_801D95E8[3], 0, 0, 1, 10, 0, 0, 1, 200, 0, 0, 0, 0, 0);
    SysMenuStoreCharacterClutToRam(D_801DEBBC);
    DrawSync(0);
    SysMenuStoreAvatarVram(D_801DBEBC);
    DrawSync(0);
    SysMenuStoreFontVram(D_801D96BC);
    DrawSync(0);
    SysMenuLoadAvatars();
    D_801D7058 = 0;
}

// How many more of the selected stock line the party can take: 99 less the
// number it holds and the number func_801D1868 counts.
s32 func_801D1C4C(void) { return 99 - func_801D16D4() - func_801D1868(); }

// Returns 1 when the materia stock has an empty slot.
s32 func_801D1C84(void) {
    s32 i;
    s32 hasEmpty;

    hasEmpty = 0;
    for (i = 0; i < MAX_MATERIA_COUNT; i++) {
        if (Savemap.materia[i] == -1) {
            hasEmpty = 1;
        }
    }
    return hasEmpty;
}

extern Unk80062F7C* D_80062F7C;
extern s8 D_80063020;
extern u8 D_801D437C[][10][46];
extern u8 D_801D672E[][22];
extern u8 D_801D678C[][20];
extern MenuRect D_801D705C[15];
extern ItemDetail D_801D7108;
extern MenuScrollbar D_801D969C;
extern s32 D_801DF1BC;
extern s32 D_801DF1C0;

void SysMenuAddItem(s32 item);
s32 SysMenuAddMateria(s32 materia);
void SysMenuDrawCursor(s32 x, s32 y);
void SysMenuDrawScrollbar(MenuScrollbar* bar);
u16 SysMenuGetInventoryRestrictionMask(s32 itemId);
u16 SysMenuRemoveItem(s32 item);
void SysMenuSetDrawenv(DRAWENV* drawEnv, RECT* rect);
void SysMenuSetWindowRect(MenuRect* window, s32 x, s32 y, s32 width, s32 height);
void SysParseMateriaEquip(u32 materia);
void SystemMenuAddPartyGold(u32 amount);
u32 SystemMenuRemovePartyGold(u32 amount);
void func_801D11A4(s32 frame);

// The shop's frame update and draw.
s32 func_801D1CC4(s32 frame) {
    MenuRect window;
    RECT rect;
    u8 unused[0x100];
    s32 visibleRows;
    s32 slideX;
    s32 i;
    s32 column;
    s32 y;
    s32 row;
    s32 stockRow;
    s32 materiaId;
    s32 id;
    s32 type;
    s32 owned;
    s32 equipped;
    s32 growth;
    s32 color;
    s32 width;
    s32 offset;
    s32 rows;
    s32 lineY;
    u16 item;
    u16 countEntry;
    u16 nameEntry;
    u32 quantity;
    u8* growthName;

    if (D_801D70F4 == 0) {
        if (func_801D0C88(-10) == 0) {
            D_801D70F4 = 1;
        }
    } else if (D_801D70F4 == 2) {
        if (func_801D0C88(10) == 0xFF) {
            D_801D70F4 = -1;
        }
    }
    D_801D70DC = &D_801D7108;
    D_80062F7C = (Unk80062F7C*)&D_801D7108;
    func_801D1104();
    switch (D_801D7058) {
    case 6:
        SysMenuUnkNoop(0x80);
        offset = D_801D95E8[6].column * 40 + 6;
        SysMenuDrawCursor(D_801D705C[10].x + offset - 0x13, D_801D705C[10].y + 8);
        SysMenuDrawString(D_801D705C[10].x + 12, D_801D705C[10].y + 6, D_801D678C[6], 7);
        SysMenuDrawWindow(&D_801D705C[10]);
        if (frame & 2) {
            SysMenuDrawCursor(D_801D705C[7].x + D_801D95E8[0].column * 30 - 0x13, D_801D705C[7].y + 8);
        }
        SysMenuDrawString(D_801D705C[7].x + 8, D_801D705C[7].y + 6, D_801D678C[0], 7);
        SysMenuDrawWindow(&D_801D705C[7]);
        SysMenuDrawWindow(&D_801D705C[8]);
        SysMenuDrawString(12, 11, D_801D437C[D_801D70EC][3], 7);
        break;
    case 0:
        SysMenuUnkNoop(0x80);
        SysMenuDrawString(12, 11, D_801D437C[D_801D70EC][0], 7);
        SysMenuDrawCursor(D_801D705C[7].x + D_801D95E8[0].column * 30 - 0x13, D_801D705C[7].y + 8);
        SysMenuDrawString(D_801D705C[7].x + 8, D_801D705C[7].y + 6, D_801D678C[0], 7);
        SysMenuDrawWindow(&D_801D705C[7]);
        break;
    case 3:
        owned = func_801D0F90(Savemap.materia[D_801D95E8[3].row + D_801D95E8[3].rowOffset] & 0xFF);
        equipped = func_801D17B0(Savemap.materia[D_801D95E8[3].row + D_801D95E8[3].rowOffset] & 0xFF);
        SysMenuDrawCursor(0xD0, D_801D95E8[3].row * 12 + 0x64);
        SysMenuDrawString(12, 11, D_801D437C[D_801D70EC][3], 7);
        if (Savemap.materia[D_801D95E8[3].row + D_801D95E8[3].rowOffset] != -1) {
            SysMenuDrawString(
                16, D_801D705C[12].y + 6,
                SysKernGetString(13, Savemap.materia[D_801D95E8[3].row + D_801D95E8[3].rowOffset] & 0xFF, 0), 7);
        }
        SysMenuUnkNoop(10);
        D_80063020 = 1;
        SysParseMateriaEquip(Savemap.materia[D_801D95E8[3].row + D_801D95E8[3].rowOffset]);
        func_801D0340(Savemap.materia[D_801D95E8[3].row + D_801D95E8[3].rowOffset], frame, &D_801D9508[D_801D70F8]);
        setRECT(&rect, 0, 5, 0x16C, 0xDB);
        SysMenuSetDrawenv(&D_801D9508[D_801D70F8], &rect);
        visibleRows = 10;
        if (D_801D95E8[3].scrolling) {
            visibleRows = 11;
        }
        for (i = 0; i < visibleRows; i++) {
            if (Savemap.materia[i + D_801D95E8[3].rowOffset] != -1) {
                SysMenuDrawString(0xF6, i * 12 + 0x62 + D_801D95E8[3].scrollAnimY * 3,
                                  func_80021258(Savemap.materia[i + D_801D95E8[3].rowOffset] & 0xFF), 7);
            }
        }
        D_801D969C.visibleRows = 10;
        D_801D969C.totalRows = 200;
        D_801D969C.track.x = 0x160;
        D_801D969C.track.y = 0x61;
        D_801D969C.track.w = 10;
        D_801D969C.track.h = 0x79;
        D_801D969C.topRow = D_801D95E8[3].rowOffset;
        SysMenuDrawScrollbar(&D_801D969C);
        for (i = 0; i < visibleRows; i++) {
            color = SysMenuGetMateriaColorByType(Savemap.materia[i + D_801D95E8[3].rowOffset] & 0xFF);
            if (Savemap.materia[i + D_801D95E8[3].rowOffset] != -1) {
                SysMenuDrawTexturedRect(
                    0xE8, i * 12 + 0x62 + D_801D95E8[3].scrollAnimY * 3, 0x80, 0x20, 16, 16, (s16)color, 0);
            }
        }
        setRECT(&rect, 0, 0x61, 0x16C, 0x79);
        SysMenuSetDrawenv(&D_801D9508[D_801D70F8], &rect);
        SysMenuDrawDigitsWithoutLeadingZeroes(
            D_801D705C[6].x + 0x23, D_801D705C[6].y - 4,
            func_801D104C(Savemap.materia[D_801D95E8[3].row + D_801D95E8[3].rowOffset]) + Savemap.gil, 10, 7);
        SysMenuDrawDigitsWithoutLeadingZeroes(
            0x7C, D_801D705C[6].y - 1, func_801D10B0(Savemap.materia[D_801D95E8[3].row + D_801D95E8[3].rowOffset]), 10,
            7);
        SysMenuDrawDigitsWithoutLeadingZeroes(
            0x7C, D_801D705C[6].y - 13, func_801D104C(Savemap.materia[D_801D95E8[3].row + D_801D95E8[3].rowOffset]), 10,
            7);
        SysMenuDrawDigitsWithoutLeadingZeroes(D_801D705C[6].x + 0x23, D_801D705C[6].y + 11, Savemap.gil, 10, 7);
        SysMenuDrawDigitsWithoutLeadingZeroes(0x23, D_801D705C[6].y + 11, owned, 8, 7);
        SysMenuDrawDigitsWithoutLeadingZeroes(0x8A, D_801D705C[6].y + 11, equipped, 8, 7);
        setRECT(&rect, 0, 0, 255, 255);
        SysMenuSetDrawMode(0, 1, 0x3F, &rect);
        SysMenuDrawString(D_801D705C[6].x + 18, D_801D705C[6].y + 9, D_801D678C[1], 5);
        SysMenuDrawString(18, D_801D705C[6].y + 9, D_801D678C[2], 5);
        SysMenuDrawString(0x71, D_801D705C[6].y + 9, D_801D678C[3], 5);
        SysMenuDrawString(D_801D705C[6].x - 0x26, D_801D705C[6].y - 6, D_801D678C[7], 5);
        SysMenuDrawString(18, D_801D705C[6].y - 3, D_801D678C[8], 5);
        SysMenuDrawString(18, D_801D705C[6].y - 15, D_801D678C[9], 5);
        SysMenuDrawWindow(&D_801D705C[11]);
        SysMenuDrawWindow(&D_801D705C[12]);
        SysMenuDrawWindow(&D_801D705C[13]);
        SysMenuDrawWindow(&D_801D705C[14]);
        break;
    case 4:
        id = D_801D4714[D_801D70E4].items[D_801D95E8[1].row + D_801D95E8[1].rowOffset].id;
        D_801D705C[9].y = D_801D705C[2].y + (s16)(D_801D95E8[1].row * 16 + 6);
        setRECT(&rect, 0, 0, 256, 256);
        SysMenuSetWindowRect(
            &window, D_801D705C[9].x - 0xE6 + D_801D705C[9].w, D_801D705C[9].y + D_801D705C[9].h - 3, 0xE6, 0x30);
        SysMenuDrawDigitsWithoutLeadingZeroes(D_801D705C[9].x + 40, D_801D705C[9].y + 10, D_801DF1BC, 10, 7);
        SysMenuDrawDigitsWithoutLeadingZeroes(
            D_801D705C[9].x + 40, D_801D705C[9].y + 23, D_801D70E0->itemPrice[id & 0x1FF] * D_801DF1BC, 10, 7);
        SysMenuSetDrawMode(0, 1, 0x3F, &rect);
        SysMenuDrawString(D_801D705C[9].x + 6, D_801D705C[9].y + 8, D_801D678C[5], 5);
        SysMenuDrawString(D_801D705C[9].x + 6, D_801D705C[9].y + 21, D_801D678C[4], 5);
        SysMenuDrawWindow(&D_801D705C[9]);
        if (id >= 0x80 && id < 0x100) {
            type = 1;
        } else if (id >= 0x100 && id < 0x120) {
            type = 2;
        } else {
            type = 0;
        }
        if (type) {
            SysMenuDrawString(window.x + 16, window.y + 9, SysKernGetString(8, 0x28, 8), 5);
            SysMenuDrawString(window.x + 16, window.y + 29, SysKernGetString(8, 0x29, 8), 5);
            switch (type) {
            case 1:
                func_801D0E00(window.x + 0x5C, window.y + 9, g_WeaponTable[id - 0x80].materiaSlot);
                growth = g_WeaponTable[id - 0x80].materiaGrowth;
                break;
            case 2:
                func_801D0E00(window.x + 0x5C, window.y + 9, g_ArmorTable[id - 0x100].materiaSlot);
                growth = g_ArmorTable[id - 0x100].materiaGrowth;
                break;
            }
            if (growth < 4) {
                if (growth < 0) {
                    growth = 4;
                }
            } else {
                growth = 4;
            }
            growthName = D_801D672E[growth];
            width = SysGetSingleStringWidth(growthName);
            width = width / 2 - 0x92;
            SysMenuDrawString(window.x - width, window.y + 29, growthName, 7);
            SysMenuSetDrawMode(0, 1, 0x3F, &rect);
            SysMenuDrawWindow(&window);
        }
        // fallthrough
    case 1:
        SysMenuUnkNoop(0x80);
        owned = func_801D16D4();
        equipped = func_801D1868();
        switch (D_801D7058) {
        case 1:
            SysMenuDrawString(12, 11, D_801D437C[D_801D70EC][1], 7);
            break;
        case 4:
            SysMenuDrawString(12, 11, D_801D437C[D_801D70EC][2], 7);
            break;
        }
        SysMenuDrawDigitsWithoutLeadingZeroes(D_801D705C[6].x + 35, D_801D705C[6].y + 22, Savemap.gil, 10, 7);
        SysMenuDrawDigitsWithoutLeadingZeroes(D_801D705C[6].x + 35, D_801D705C[6].y + 56, owned, 10, 7);
        SysMenuDrawDigitsWithoutLeadingZeroes(D_801D705C[6].x + 35, D_801D705C[6].y + 80, equipped, 10, 7);
        setRECT(&rect, 0, 0, 256, 256);
        SysMenuSetDrawMode(0, 1, 0x3F, &rect);
        SysMenuDrawString(D_801D705C[6].x + 18, D_801D705C[6].y + 10, D_801D678C[1], 5);
        SysMenuDrawString(D_801D705C[6].x + 18, D_801D705C[6].y + 44, D_801D678C[2], 5);
        SysMenuDrawString(D_801D705C[6].x + 18, D_801D705C[6].y + 68, D_801D678C[3], 5);
        id = D_801D4714[D_801D70E4].items[D_801D95E8[1].row + D_801D95E8[1].rowOffset].id;
        switch (D_801D4714[D_801D70E4].items[D_801D95E8[1].row + D_801D95E8[1].rowOffset].type) {
        case 0:
            SysMenuDrawString(16, D_801D705C[1].y + 6, SysKernGetString(4, id, 0), 7);
            break;
        case 1:
            SysMenuDrawString(16, D_801D705C[1].y + 6, SysKernGetString(13, id & 0xFF, 0), 7);
            break;
        case 2:
            break;
        }
        setRECT(&rect, 0, 5, 0x16C, 0xDB);
        SysMenuSetDrawenv(&D_801D9508[D_801D70F8], &rect);
        visibleRows = 5;
        if (D_801D95E8[1].scrolling) {
            visibleRows = 6;
        }
        for (stockRow = 0;
             stockRow < visibleRows && stockRow + D_801D95E8[1].rowOffset < D_801D4714[D_801D70E4].numItems;
             stockRow++) {
            id = D_801D4714[D_801D70E4].items[stockRow + D_801D95E8[1].rowOffset].id;
            lineY = D_801D95E8[1].scrollAnimY * 4 + D_801D705C[2].y + 8 + stockRow * 16;
            switch (D_801D4714[D_801D70E4].items[stockRow + D_801D95E8[1].rowOffset].type) {
            case 0:
                SysMenuDrawString(44, lineY, SysKernGetString(4, id, 8), 7);
                ((void (*)())func_801D00C4)(26, lineY - 3, id, 0);
                SysMenuDrawDigitsWithoutLeadingZeroes(0x9C, lineY, D_801D70E0->itemPrice[id & 0x1FF], 10, 7);
                break;
            case 1:
                materiaId = id & 0xFF;
                SysMenuDrawString(40, lineY, SysKernGetString(13, materiaId, 8), 7);
                SysMenuDrawTexturedRect(26, lineY, 0x80, 0x20, 16, 16, (s16)SysMenuGetMateriaColorByType(materiaId), 0);
                SysMenuDrawDigitsWithoutLeadingZeroes(0x9C, lineY, D_801D70E0->materiaPrice[materiaId], 10, 7);
                break;
            case 2:
                break;
            }
            setRECT(&rect, 0, 0, 256, 256);
            SysMenuSetDrawMode(0, 1, 0x3F, &rect);
        }
        if (D_801D4714[D_801D70E4].numItems >= 6) {
            D_801D969C.visibleRows = 5;
            D_801D969C.totalRows = D_801D4714[D_801D70E4].numItems;
            D_801D969C.topRow = D_801D95E8[1].rowOffset;
            D_801D969C.track.x = D_801D705C[2].x + D_801D705C[2].w - 13;
            D_801D969C.track.y = D_801D705C[2].y + 3;
            D_801D969C.track.w = 10;
            D_801D969C.track.h = D_801D705C[2].h - 6;
            SysMenuDrawScrollbar(&D_801D969C);
        }
        setRECT(&rect, D_801D705C[2].x, D_801D705C[2].y + 4, D_801D705C[2].w, D_801D705C[2].h - 7);
        SysMenuSetDrawenv(&D_801D9508[D_801D70F8], &rect);
        if (D_801D7058 != 4 || (frame & 2)) {
            SysMenuDrawCursor(0, D_801D705C[2].y + 11 + D_801D95E8[1].row * 16);
        }
        func_801D11A4(frame);
        SysMenuDrawWindow(&D_801D705C[1]);
        SysMenuDrawWindow(&D_801D705C[3]);
        SysMenuDrawWindow(&D_801D705C[6]);
        SysMenuDrawWindow(&D_801D705C[2]);
        break;
    case 5:
        if (D_801D95E8[2].column == 0) {
            slideX = D_801DF1C0 * 36 + 0xB6;
        } else {
            slideX = -(D_801DF1C0 * 36);
        }
        owned = Savemap.inventory[D_801D95E8[2].column + D_801D95E8[2].row * 2 + D_801D95E8[2].rowOffset * 2] >> 9;
        equipped = func_801D1A2C(
            Savemap.inventory[D_801D95E8[2].column + D_801D95E8[2].row * 2 + D_801D95E8[2].rowOffset * 2] & 0x1FF);
        id = Savemap.inventory[D_801D95E8[2].column + D_801D95E8[2].row * 2 + D_801D95E8[2].rowOffset * 2] & 0x1FF;
        SysMenuDrawString(12, 11, D_801D437C[D_801D70EC][4], 7);
        SysMenuDrawString(slideX + 18, 0x3A, D_801D678C[5], 5);
        SysMenuDrawString(slideX + 18, 0x46, D_801D678C[4], 5);
        SysMenuDrawString(slideX + 18, 0x52, D_801D678C[7], 5);
        SysMenuDrawString(slideX + 66, 0x85, D_801D678C[1], 5);
        SysMenuDrawString(slideX + 66, 0xA7, D_801D678C[2], 5);
        SysMenuDrawString(slideX + 66, 0xBF, D_801D678C[3], 5);
        SysMenuDrawDigitsWithoutLeadingZeroes(slideX + 83, 0x3C, D_801DF1BC, 10, 7);
        SysMenuDrawDigitsWithoutLeadingZeroes(slideX + 83, 0x48, (D_801D70E0->itemPrice[id] >> 1) * D_801DF1BC, 10, 7);
        SysMenuDrawDigitsWithoutLeadingZeroes(
            slideX + 83, 0x60, Savemap.gil + (D_801D70E0->itemPrice[id] >> 1) * D_801DF1BC, 10, 7);
        SysMenuDrawDigitsWithoutLeadingZeroes(slideX + 83, 0x93, Savemap.gil, 10, 7);
        SysMenuDrawDigitsWithoutLeadingZeroes(slideX + 83, 0xB5, owned, 10, 7);
        SysMenuDrawDigitsWithoutLeadingZeroes(slideX + 83, 0xCD, equipped, 10, 7);
        setRECT(&rect, 0, 0, 256, 256);
        SysMenuSetDrawMode(0, 1, 0x3F, &rect);
        SysMenuSetWindowRect(&window, slideX, 0x32, 0xAA, 0xAB);
        SysMenuDrawWindow(&window);
        if (D_801DF1C0) {
            D_801DF1C0--;
        }
        // fallthrough
    case 2:
        if (D_801D7058 == 5) {
            if (frame & 2) {
                SysMenuDrawCursor(D_801D95E8[2].column * 0xA6 + 3, D_801D95E8[2].row * 16 + 0x3C);
            }
        } else {
            SysMenuDrawString(12, 11, D_801D437C[D_801D70EC][3], 7);
            SysMenuDrawCursor(D_801D95E8[2].column * 0xA6 + 3, D_801D95E8[2].row * 16 + 0x3C);
        }
        id = (D_801D95E8[2].row + D_801D95E8[2].rowOffset) * 2 + D_801D95E8[2].column;
        item = Savemap.inventory[id];
        if (item != 0xFFFF) {
            SysMenuDrawString(16, 35, SysKernGetString(4, item & 0x1FF, 0), 7);
        }
        setRECT(&rect, 0, 5, 0x16C, 0xDB);
        SysMenuSetDrawenv(&D_801D9508[D_801D70F8], &rect);
        D_801D969C.visibleRows = 10;
        D_801D969C.totalRows = 160;
        D_801D969C.track.x = 0x160;
        D_801D969C.track.y = 0x35;
        D_801D969C.track.w = 10;
        D_801D969C.track.h = 0xA5;
        D_801D969C.topRow = D_801D95E8[2].rowOffset;
        SysMenuDrawScrollbar(&D_801D969C);
        SysMenuUnkNoop(9);
        visibleRows = 11;
        if (D_801D95E8[2].scrolling == 0) {
            visibleRows = 10;
        }
        for (row = 0; row < visibleRows; row++) {
            slideX = (D_801D95E8[2].rowOffset + row) * 2;
            for (column = 0; column < 2; column++) {
                nameEntry = Savemap.inventory[slideX + column];
                if (nameEntry != 0xFFFF) {
                    id = nameEntry & 0x1FF;
                    color = (SysMenuGetInventoryRestrictionMask(id) & 1) ? 0 : 7;
                    SysMenuDrawString(column * 0xA6 + 44, row * 16 + 0x3A + D_801D95E8[2].scrollAnimY * 4,
                                      SysKernGetString(4, id, 8), color);
                }
            }
        }
        for (row = 0; row < visibleRows; row++) {
            slideX = (D_801D95E8[2].rowOffset + row) * 2;
            for (column = 0; column < 2; column++) {
                y = row * 16;
                countEntry = Savemap.inventory[slideX + column];
                if (countEntry != 0xFFFF) {
                    id = countEntry & 0x1FF;
                    quantity = countEntry >> 9;
                    color = (SysMenuGetInventoryRestrictionMask(id) & 1) ? 0 : 7;
                    ((void (*)())func_801D00C4)(column * 0xA6 + 26, y + 0x38 + D_801D95E8[2].scrollAnimY * 4, id, 0);
                    SysMenuDrawSingleFontLetter(
                        column * 0xA6 + 0x91, y + 0x3C + D_801D95E8[2].scrollAnimY * 4, 0xD5, color);
                    SysMenuDrawDigitsWithoutLeadingZeroes(
                        column * 0xA6 + 0x92, y + 0x3B + D_801D95E8[2].scrollAnimY * 4, quantity, 3, color);
                }
            }
        }
        setRECT(&rect, 0, 0x35, 0x16C, 0xA5);
        SysMenuSetDrawenv(&D_801D9508[D_801D70F8], &rect);
        SysMenuDrawWindow(&D_801D705C[1]);
        SysMenuDrawWindow(&D_801D705C[8]);
        break;
    }
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, 0x3F, &rect);
    SysMenuDrawWindow(&D_801D705C[0]);
    if (D_801D70F4 == 1) {
        SysMenuHandleButtons(&D_801D95E8[D_801D7058]);
        switch (D_801D7058) {
        case 0:
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                switch (D_801D95E8[0].column) {
                case 0:
                    func_801D0084(1);
                    i = 5;
                    if (D_801D4714[D_801D70E4].numItems < 6) {
                        i = D_801D4714[D_801D70E4].numItems;
                    }
                    SysMenuSetCursorMovement(
                        &D_801D95E8[1], 0, 0, 1, i, 0, 0, 1, D_801D4714[D_801D70E4].numItems, 0, 0, 0, 0, 0);
                    D_801D7058 = 1;
                    break;
                case 1:
                    rows = D_801D95E8[0].column;
                    SysMenuSetCursorMovement(&D_801D95E8[6], 0, 0, 2, rows, 0, 0, 2, rows, 0, 0, rows, 0, 0);
                    D_801D7058 = 6;
                    break;
                case 2:
                    func_801D0084(1);
                    D_801D70F4 = -1;
                    break;
                }
            } else if (g_Pad0KeysPressed & PAD_CROSS) {
                D_801D70F4 = 2;
                func_801D0084(4);
            }
            break;
        case 1:
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                id = D_801D4714[D_801D70E4].items[D_801D95E8[1].row + D_801D95E8[1].rowOffset].id;
                switch (D_801D4714[D_801D70E4].items[D_801D95E8[1].row + D_801D95E8[1].rowOffset].type) {
                case 0:
                    if (D_801D70E0->itemPrice[id] <= Savemap.gil && func_801D1C4C() > 0) {
                        func_801D0084(1);
                        D_801D7058 = 4;
                        D_801DF1BC = 1;
                    } else {
                        func_801D0084(3);
                    }
                    break;
                case 1:
                    id &= 0xFF;
                    if ((u32)D_801D70E0->materiaPrice[id] <= Savemap.gil && func_801D1C84()) {
                        SysMenuAddMateria(id);
                        Savemap.gil -= D_801D70E0->materiaPrice[id];
                        func_801D0084(0x108);
                    } else {
                        func_801D0084(3);
                    }
                    break;
                case 2:
                    break;
                }
            } else if (g_Pad0KeysPressed & PAD_CROSS) {
                D_801D7058 = 0;
                func_801D0084(4);
            }
            break;
        case 2:
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                id = Savemap.inventory[D_801D95E8[2].rowOffset * 2 + (D_801D95E8[2].row * 2 + D_801D95E8[2].column)];
                if (id != 0xFFFF && !(SysMenuGetInventoryRestrictionMask(id & 0x1FF) & 1)) {
                    func_801D0084(1);
                    D_801DF1C0 = 10;
                    D_801DF1BC = 1;
                    D_801D7058 = 5;
                } else {
                    func_801D0084(3);
                }
            } else if (g_Pad0KeysPressed & PAD_CROSS) {
                D_801D7058 = 6;
                func_801D0084(4);
            }
            break;
        case 3:
            if (D_801D95E8[3].scrolling == 0) {
                if (g_Pad0KeysPressed & PAD_CIRCLE) {
                    if (Savemap.materia[D_801D95E8[3].row + D_801D95E8[3].rowOffset] != -1) {
                        func_801D0084(0x108);
                        Savemap.gil += func_801D104C(Savemap.materia[D_801D95E8[3].row + D_801D95E8[3].rowOffset]);
                        Savemap.materia[D_801D95E8[3].row + D_801D95E8[3].rowOffset] = -1;
                    } else {
                        func_801D0084(3);
                    }
                } else if (g_Pad0KeysPressed & PAD_CROSS) {
                    D_801D7058 = 6;
                    func_801D0084(4);
                }
            }
            break;
        case 4:
            id = D_801D4714[D_801D70E4].items[D_801D95E8[1].row + D_801D95E8[1].rowOffset].id;
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                SystemMenuRemovePartyGold(D_801D70E0->itemPrice[id] * D_801DF1BC);
                func_801D0084(0x108);
                SysMenuAddItem(id | (D_801DF1BC << 9));
                D_801D7058 = 1;
            } else if ((g_Pad0KeysRepeat & PAD_RIGHT) && D_801DF1BC < func_801D1C4C()) {
                if (Savemap.gil >= D_801D70E0->itemPrice[id] * (D_801DF1BC + 1)) {
                    D_801DF1BC++;
                }
            } else if ((g_Pad0KeysRepeat & PAD_UP) && D_801DF1BC + 10 < func_801D1C4C()) {
                if (Savemap.gil >= D_801D70E0->itemPrice[id] * (D_801DF1BC + 10)) {
                    D_801DF1BC += 10;
                }
            } else if (g_Pad0KeysRepeat & PAD_LEFT) {
                D_801DF1BC--;
                if (D_801DF1BC <= 0) {
                    D_801DF1BC = 1;
                }
            } else if (g_Pad0KeysRepeat & PAD_DOWN) {
                D_801DF1BC -= 10;
                if (D_801DF1BC <= 0) {
                    D_801DF1BC = 1;
                }
            } else if (g_Pad0KeysPressed & PAD_CROSS) {
                D_801D7058 = 1;
                func_801D0084(4);
            }
            break;
        case 5:
            if (D_801DF1C0 == 0) {
                quantity =
                    Savemap.inventory[D_801D95E8[2].rowOffset * 2 + (D_801D95E8[2].row * 2 + D_801D95E8[2].column)] >>
                    9;
                id = Savemap.inventory[D_801D95E8[2].rowOffset * 2 + (D_801D95E8[2].row * 2 + D_801D95E8[2].column)] &
                     0x1FF;
                if (g_Pad0KeysPressed & PAD_CIRCLE) {
                    SysMenuRemoveItem(id | (D_801DF1BC << 9));
                    SystemMenuAddPartyGold((D_801D70E0->itemPrice[id] >> 1) * D_801DF1BC);
                    func_801D0084(0x108);
                    D_801D7058 = 2;
                } else if (g_Pad0KeysPressed & PAD_CROSS) {
                    D_801D7058 = 2;
                    func_801D0084(4);
                } else if ((g_Pad0KeysRepeat & PAD_RIGHT) && D_801DF1BC < (s32)quantity) {
                    D_801DF1BC++;
                } else if ((g_Pad0KeysRepeat & PAD_UP) && D_801DF1BC + 10 < (s32)quantity) {
                    D_801DF1BC += 10;
                } else if (g_Pad0KeysRepeat & PAD_LEFT) {
                    D_801DF1BC--;
                    if (D_801DF1BC <= 0) {
                        D_801DF1BC = 1;
                    }
                } else if (g_Pad0KeysRepeat & PAD_DOWN) {
                    D_801DF1BC -= 10;
                    if (D_801DF1BC <= 0) {
                        D_801DF1BC = 1;
                    }
                }
            }
            break;
        case 6:
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                func_801D0084(1);
                if (D_801D95E8[6].column) {
                    SysMenuSetCursorMovement(&D_801D95E8[3], 0, 0, 1, 10, 0, 0, 1, 200, 0, 0, 0, 0, 0);
                    D_801D7058 = 3;
                } else {
                    D_801D7058 = 2;
                }
            } else if (g_Pad0KeysPressed & PAD_CROSS) {
                D_801D7058 = 0;
                func_801D0084(4);
            }
            break;
        }
    }
}

// Restores the VRAM areas and the display state saved on entry to the shop.
void func_801D40A8(void) {
    SysMenuLoadCharacterClutFromRam(D_801DEBBC);
    SysMenuRestoreAvatarVram(D_801DBEBC);
    SysMenuRestoreFontVram(D_801D96BC);
    VSync(0);
    PutDispEnv(&D_801D95C0[0]);
    PutDrawEnv(&D_801D9508[1]);
}

// The entry point of the shop menu (SHOPMENU_Main in main): opens shop
// shopId and runs its own frame loop until D_801D70F4 is -1.
void func_801D4118(s32 shopId) {
    s32 frame;

    SysMenuCreateDrawenvDispenv(D_801D9508, D_801D95C0);
    func_801D0FE0(shopId);
    D_801D70F4 = 0;
    frame = 0;
    func_801D1AE0();
    D_801D70F8 = 0;
    while (1) {
        InputUpdateKeyStates();
        SysMenuSetPoly(D_80077F64[D_801D70F8]);
        D_801D70FC = &D_801D7100[D_801D70F8];
        ClearOTag(D_801D70FC, 1);
        SysMenuSetOtag(D_801D70FC);
        func_801D1CC4(frame);
        if (D_801D70F4 == -1) {
            break;
        }
        DrawSync(0);
        VSync(0);
        PutDispEnv(&D_801D95C0[D_801D70F8]);
        PutDrawEnv(&D_801D9508[D_801D70F8]);
        DrawOTag(D_801D70FC);
        frame++;
        D_801D70F8 ^= 1;
    }
    func_801D40A8();
    VSync(0);
    PutDispEnv(&D_801D95C0[1]);
    PutDrawEnv(&D_801D9508[0]);
}
