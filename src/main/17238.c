//! PSYQ=3.3 CC1=2.6.3 G=8 COMM=true
#include "game.h"
#include "main_private.h"

static u8 D_80062E54[8];
static u8 D_80062E5C;                   // Pre-emptive materia is at maximum level.
static ActiveCharacterData* D_80062E60; // Current active character.
static u32 D_80062E64;
static u32 D_80062E68;
static s16 D_80062E6C[4];
static s16 D_80062E74;
static u32 D_80062E78;
static s32 D_80062E7C;
static s32 D_80062E80;
static s32 D_80062E84;
static u16 D_80062E88;
static u32 D_80062E8C;
static u32 D_80062E90;

// Stat changes per materia equip effect (MateriaData.equipEffect), read by
// SysAddMateriaEquipStatBonus: columns 0-5 go to D_800694FC, 6-7 to D_800694E4[8-9].
static s16 D_80049060[21][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},    {-2, -1, 2, 1, 0, 0, -5, 5}, {-4, -2, 4, 2, 0, 0, -10, 10},
    {0, 0, 0, 0, 2, -2, 0, 0},   {-1, -1, 1, 1, 0, 0, 0, 0},  {1, 1, -1, -1, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 0, 0, 0},    {0, 0, 0, 0, 0, 1, 0, 0},    {0, 0, 0, 0, 0, -1, 0, 0},
    {0, 0, 0, 0, -2, 0, 0, 0},   {0, 0, 0, 0, 2, 0, 0, 0},    {-1, 0, 1, 0, 0, 0, -2, 2},
    {0, 0, 1, 0, 0, 0, -2, 2},   {0, 0, 1, 1, 0, 0, -5, 5},   {0, 0, 2, 2, 0, 0, -10, 10},
    {0, 0, 4, 4, 0, 0, -10, 15}, {0, 0, 8, 8, 0, 0, -10, 20}, {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},    {0, 0, 0, 0, 0, 0, 0, 0},    {0, 0, 0, 0, 0, 0, 0, 0},
};

static u16 g_ElementIdToBitmask[16] = {
    0x0001, 0x0002, 0x0004, 0x0008, 0x0010, 0x0020, 0x0040, 0x0080,
    0x0100, 0x0200, 0x0400, 0x0800, 0x1000, 0x2000, 0x4000, 0x8000,
};

s32 g_BattleCharIdToCharId[14] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 6, 7, 0, 0, 0};

s32 SysGetMateriaActivatedStars(u8 arg0, s32 arg1);
void SysAddMagicSummonSkillToUnitStructure(u8 id, u8 slot, u8 attackId);
void SysRemoveStealIfMug(void);
void SysAddMagicToTemp(u8 magicId);
void SysAddMateriaEquipStatBonus(u8 materiaId);
static void SysAddMateriaX0(u8 materiaSubType, u8 materiaId, s32 materiaAp);
void SysAddMateriaX1(u8 materiaSubType, u8 materiaId, s32 materiaAp);
void SysAddMateriaX2(u8 materiaSubType, u8 materiaId, s32 materiaAp);
void SysAddMateriaX3(u8 materiaSubType, u8 materiaId, s32 materiaAp);
void SysAddMateriaX4(u8 arg0, s32 arg1);
void SysAddMateriaX5(u8 materiaSubType, u8 materiaId, s32 materiaAp);
void SysAddMateriaX6(u8 materiaId, s32 materiaAp);
void SysAddMateriaX7(s32 arg0, s32 arg1, s32 arg2);
void SysAddMateriaX8(void);
void SysAddMateriaX9(u8 materiaId, s32 materiaAp);
void SysAddMateriaXa(void);
void SysAddMateriaXb(u8 materiaId, s32 materiaAp);
void SysAddMateriaXc(void);
s32 SysGetCommandOrder(s32 commandId);
void SysCopyCommandToUnitStructure(u8 commandId, u8 order);
void SysAddPairMateriaUnordered(u32 materia1, u32 materia2, u8 arg2, u8 arg3, u8 arg4);
u8* GetPartySlotArmorMateriaSlots(s32 arg0);
ActiveCharacterData* SysGetPartyPlayerStructureAddressByPartyId(s32 partyId);
u8 D_80063020; // %gp_rel
extern s32 D_80062FBC;
s32 SysSearchExistedCommand(u8 commandId);
s32 SysSearchExistedMagic(u8 magicId);
void SysAddPairMagicWithQuadraMagic(u8 allCount, u8 materiaId, s32 ap);
void SysAddPairMasterMagicWithQuadraMagic(u8 allCount);
void SysAddPairSummonWithQuadraMagic(u8 allCount, u8 materiaId);
void SysAddPairMasterSummonWithQuadraMagic(u8 allCount);

static s32 func_80017238(u32 arg0, u32* arg1, u8* arg2) {
    *arg2 = arg0;
    *arg1 = arg0 >> 8;
    return SysGetMateriaActivatedStars(*arg2, *arg1);
}

void SysGiveApToEquippedMateria(s16 partyId, u16 ap) {
    ArmorRecord* armor;
    u32* materia_weapon;
    u32* materia_armor;
    u32 materiaAp;
    u8 materiaId;
    s32 stars;
    s32 grownStars;
    s32 i;

    D_80063020 = 0;
    D_80062F34[partyId] = 0;
    if (Savemap.partyID[partyId] == 0xFF) {
        return;
    }
    D_80062E60 = SysGetPartyPlayerStructureAddressByPartyId(partyId);
    materia_weapon = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partyId]]].materia_weapon;
    for (i = 0; i < NUM_MATERIA_ROW; i++) {
        stars = func_80017238(materia_weapon[i], &materiaAp, &materiaId);
        if (materiaId == 0xFF || materiaId == 0x2C || materiaAp == 0xFFFFFF) {
            continue;
        }
        switch (D_80062E60->weapon.materiaGrowth) {
        case 0:
            break;
        case 1:
        default:
            materiaAp += ap;
            break;
        case 2:
            materiaAp += ap * 2;
            break;
        case 3:
            materiaAp += ap * 3;
            break;
        }
        materia_weapon[i] = ((materiaAp & 0xFFFFFF) << 8) | materiaId;
        grownStars = func_80017238(materia_weapon[i], &materiaAp, &materiaId);
        if (stars < grownStars) {
            D_80062F34[partyId] |= 1 << i;
            if (grownStars == D_80062FBC) {
                SysAddMateriaReplacingLowest(materiaId);
                materia_weapon[i] = materiaId | 0xFFFFFF00;
            }
        }
    }
    armor = SysGetArmorAddressById(Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partyId]]].armor);
    materia_armor = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partyId]]].materia_armor;
    for (i = 0; i < NUM_MATERIA_ROW; i++) {
        stars = func_80017238(materia_armor[i], &materiaAp, &materiaId);
        if (materiaId == 0xFF || materiaId == 0x2C || materiaAp == 0xFFFFFF) {
            continue;
        }
        switch (armor->materiaGrowth) {
        case 0:
            break;
        case 1:
        default:
            materiaAp += ap;
            break;
        case 2:
            materiaAp += ap * 2;
            break;
        case 3:
            materiaAp += ap * 3;
            break;
        }
        materia_armor[i] = ((materiaAp & 0xFFFFFF) << 8) | materiaId;
        grownStars = func_80017238(materia_armor[i], &materiaAp, &materiaId);
        if (stars < grownStars) {
            D_80062F34[partyId] |= 1 << (i + 8);
            if (grownStars == D_80062FBC) {
                SysAddMateriaReplacingLowest(materiaId);
                materia_armor[i] = materiaId | 0xFFFFFF00;
            }
        }
    }
}

void SysCalcTotalLureGilPreempVal(void) {
    s32 i;
    s32 encounterDown;
    s32 encounterUp;

    encounterUp = 0;
    encounterDown = 0;
    D_80062F18 = 16;
    D_80062F19 = 16;
    D_80062F1A = 0;
    D_80062F1B = 16;
    Savemap.memory_bank_1[0x7A] &= ~0x80;
    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] != 0xFF) {
            D_80062E60 = SysGetPartyPlayerStructureAddressByPartyId(i);
            D_80062F18 += D_80062E60->gilBonus;
            encounterUp += D_80062E60->encounterRate;
            encounterDown += D_80062E60->encounterDownRate;
            D_80062F1A += D_80062E60->chocoboChance;
            D_80062F1B += D_80062E60->preemptiveChance;
            if (D_80062E60->characterFlags & 1) {
                Savemap.memory_bank_1[0x7A] |= 0x80;
            }
        }
    }
    if (encounterUp + 16 < encounterDown) {
        D_80062F19 = 2;
    } else {
        D_80062F19 = encounterUp + 16 - encounterDown;
    }
    if (D_80062F18 > 32) {
        D_80062F18 = 32;
    }
    if (D_80062F19 > 32) {
        D_80062F19 = 32;
    }
    if (D_80062F1A > 32) {
        D_80062F1A = 32;
    }
    if (D_80062F1B > 85) {
        D_80062F1B = 85;
    }
    if (D_80062E5C) {
        D_80062F1B |= 0x80;
    }
}

void SysInitPlayerStatFromMateria(s32 arg0) {
    u32 materia1;
    u32 materia2;
    s32 mpCost;
    s32 i;
    u8 slot2;
    u32* materia;
    u8 slot1;
    u8* armorSlots;
    u8* slots;
    u8 partyId;

    partyId = arg0;
    if (Savemap.partyID[partyId] == 0xFF) {
        return;
    }
    slots = GetPartySlotArmorMateriaSlots(partyId);
    D_80062E60 = SysGetPartyPlayerStructureAddressByPartyId(partyId);
    SysInitPlayerTempStat(partyId, D_80062E60);
    D_80063020 = 0;
    materia = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partyId]]].materia_weapon;
    for (i = 0; i < 8; i++) {
        D_8006966C[i] = *materia++;
    }
    materia = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partyId]]].materia_armor;
    for (i = 8; i < 16; i++) {
        D_8006966C[i] = *materia++;
    }
    for (i = 0; i < 16; i++) {
        SysParseMateriaEquip(D_8006966C[i]);
    }
    armorSlots = slots;
    materia = D_8006966C;
    for (i = 0; i < 4; i++) {
        materia1 = *materia++;
        materia2 = *materia++;
        SysAddPairMateriaWithSlotCheck(D_80062E60->weapon.materiaSlot[i * 2], D_80062E60->weapon.materiaSlot[i * 2 + 1],
                                       materia1, materia2, 0, 0, 0);
    }
    materia = &D_8006966C[8];
    for (i = 0; i < 4; i++) {
        slot1 = *armorSlots++;
        slot2 = *armorSlots++;
        materia1 = *materia++;
        materia2 = *materia++;
        SysAddPairMateriaWithSlotCheck(slot1, slot2, materia1, materia2, 0, 0, 1);
    }
    SysCopyTempMagicToUnitStructure();
    SysCopyAndSortCommand();
    SysCopySummonToUnitStructure();
    SysCopyBoostedStatToUnitStructure();
    D_80069538.physAttack += D_80062E60->strength;
    D_80069538.physDefence += D_80062E60->vitality;
    D_80069538.magAttack += D_80062E60->magic;
    D_80069538.magDefence += D_80062E60->spirit;
    if (D_80069538.physAttack > 255) {
        D_80069538.physAttack = 255;
    }
    if (D_80069538.physDefence > 255) {
        D_80069538.physDefence = 255;
    }
    if (D_80069538.magAttack > 255) {
        D_80069538.magAttack = 255;
    }
    if (D_80069538.magDefence > 255) {
        D_80069538.magDefence = 255;
    }
    if (D_80069538.physAttack < 0) {
        D_80069538.physAttack = 0;
    }
    if (D_80069538.physDefence < 0) {
        D_80069538.physDefence = 0;
    }
    if (D_80069538.magAttack < 0) {
        D_80069538.magAttack = 0;
    }
    if (D_80069538.magDefence < 0) {
        D_80069538.magDefence = 0;
    }
    D_80062E60->physAttack = D_80069538.physAttack;
    D_80062E60->physDefence = D_80069538.physDefence;
    D_80062E60->magAttack = D_80069538.magAttack;
    D_80062E60->magDefence = D_80069538.magDefence;
    func_8001AE08();
    for (i = 0; i < 16; i++) {
        SysParseMegaallMateria(D_8006966C[i]);
    }
    SysSortMagicInUnitStructure(partyId);
    for (i = 0; i < 72; i++) {
        if (D_80062E60->enabledMagic[i].costModifier & 0xE0) {
            mpCost =
                D_80062E60->enabledMagic[i].mpCost +
                (D_80062E60->enabledMagic[i].mpCost * ((D_80062E60->enabledMagic[i].costModifier & 0xE0) >> 5) / 10 +
                 1);
            if (mpCost > 255) {
                mpCost = 255;
            }
            D_80062E60->enabledMagic[i].mpCost = mpCost;
        }
    }
    if (D_80062E60->characterFlags & 8) {
        i = D_80062E60->baseHp;
        D_80062E60->baseHp = D_80062E60->baseMp;
        D_80062E60->baseMp = i;
    }
    if (D_80062E60->baseHp < 10) {
        D_80062E60->baseHp = 10;
    }
    if (D_80062E60->baseMp < 10) {
        D_80062E60->baseMp = 10;
    }
    if (D_80062E60->baseHp < D_80062E60->hp) {
        D_80062E60->hp = D_80062E60->baseHp;
        Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partyId]]].curHP = D_80062E60->hp;
    }
    if (D_80062E60->baseMp < D_80062E60->mp) {
        D_80062E60->mp = D_80062E60->baseMp;
        Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partyId]]].curMP = D_80062E60->mp;
    }
    Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partyId]]].hp_max = D_80062E60->baseHp;
    Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partyId]]].mp_max = D_80062E60->baseMp;
}

void SysAddPairMateriaWithSlotCheck(u8 slot1, u8 slot2, u32 materia1, u32 materia2, u8 arg4, u8 arg5, u8 arg6) {
    if (slot1 == 2 && slot2 == 3) {
        SysAddPairMateriaUnordered(materia1, materia2, arg4, arg5, arg6);
    }
    if (slot1 == 6 && slot2 == 7) {
        SysAddPairMateriaUnordered(materia1, materia2, arg4, arg5, arg6);
    }
}

void SysAddPairMateriaOrdered(u32 materia1, u32 materia2, u8 arg2, u8 arg3);
void SysAddPairMateriaUnordered(u32 materia1, u32 materia2, u8 arg2, u8 arg3, u8 arg4) {
    u8 type[2];
    u8 id[2];

    id[0] = materia1;
    type[0] = g_MateriaData[id[0]].materiaType & 0xF;
    id[1] = materia2;
    type[1] = g_MateriaData[id[1]].materiaType & 0xF;
    if (id[0] == 0xFF || id[1] == 0xFF) {
        return;
    }
    // exactly one of the two is a support materia
    if ((type[0] == 5 || type[1] == 5) && (type[0] != 5 || type[1] != 5)) {
        if (type[0] == 5) {
            SysAddPairMateriaOrdered(materia1, materia2, arg3, arg4);
        } else {
            SysAddPairMateriaOrdered(materia2, materia1, arg2, arg4);
        }
    }
}

// No parameter list: the third parameter is a `Materia` struct, and the caller below passes the same word as `u32`.
void SysAddPairWithQuadraMagic();
void SysAddPairWithAll(s32 arg0, s32 allCount, u32 materia);
void SysAddPairWithMpTurbo(s32 level, u32 materia);
void SysAddPairFlagToCommandMagicSummon(u32 materia);
void SysAddPairWithSneakFinalAttack(s32 arg0, s32 arg1, u32 materia);
void SysAddPairWithMagicCounter(s32 arg0, s32 arg1, u32 materia);
void SysAddPairWithCounter(s32 arg0, s32 arg1, u32 materia);
void SysAddPairWithElemental(u8 arg0, u32 materia, u8 arg2);
void SysAddPairWithAddedEffect(u8 arg0, u32 materia, u8 arg2);

void SysAddPairMateriaOrdered(u32 materia1, u32 materia2, u8 arg2, u8 arg3) {
    u8 id;
    s32 ap;
    u8 stars;
    s32 i;

    id = materia1;
    ap = materia1 >> 8;
    stars = SysGetMateriaActivatedStars(id, ap);
    for (i = 0; i < 5; i++) {
        D_80062E54[i] = g_MateriaData[id].materiaAttributes[i + 1];
    }
    switch (g_MateriaData[id].materiaAttributes[0]) {
    case 0x63:
        SysAddPairWithQuadraMagic(id, stars, materia2);
        break;
    case 0x51:
        SysAddPairWithAll(id, stars, materia2);
        break;
    case 0x59:
        *(u8*)&D_80062E78 = 1;
        SysAddPairFlagToCommandMagicSummon(materia2);
        break;
    case 0x5A:
        *(u8*)&D_80062E78 = 2;
        SysAddPairFlagToCommandMagicSummon(materia2);
        break;
    case 0x58:
        SysAddPairWithMpTurbo(stars, materia2);
        break;
    case 0x5D:
        *(u8*)&D_80062E78 = 8;
        SysAddPairFlagToCommandMagicSummon(materia2);
        break;
    case 0x5C:
        *(u8*)&D_80062E78 = 0x10;
        SysAddPairFlagToCommandMagicSummon(materia2);
        break;
    case 0x57:
        D_80062E84 = 1;
        SysAddPairWithSneakFinalAttack(id, stars, materia2);
        break;
    case 0x56:
        D_80062E84 = 4;
        SysAddPairWithSneakFinalAttack(id, stars, materia2);
        break;
    case 0x55:
        D_80062E84 = 7;
        SysAddPairWithMagicCounter(id, stars, materia2);
        break;
    case 0x54:
        D_80062E84 = 8;
        SysAddPairWithCounter(id, stars, materia2);
        break;
    case 0x5E:
        SysAddPairWithElemental(stars, materia2, arg3);
        break;
    case 0x5F:
        SysAddPairWithAddedEffect(stars, materia2, arg3);
        break;
    }
}

void SysAddPairWithElemental(u8 arg0, u32 materia, u8 arg2) {
    u8 id;
    u8 elementIndex;
    u16 element;

    id = materia;
    elementIndex = g_MateriaData[id].elementIndex;
    if (elementIndex < 32) {
        element = g_ElementIdToBitmask[elementIndex];
        if (arg2 == 0) {
            D_80062E60->physicalAttackElements |= element;
        } else {
            switch (arg0) {
            case 1:
                D_80062E60->halvedElements |= element;
                break;
            case 2:
                D_80062E60->nullifiedElements |= element;
                break;
            case 3: // inferred: the compare tree needs a third case above 2
            default:
                D_80062E60->absorbedElements |= element;
                break;
            }
        }
    }
}

void SysAddPairWithAddedEffect(u8 arg0, u32 materia, u8 arg2) {
    u8 id;
    s32 statuses;

    id = materia;
    statuses = g_MateriaData[id].statusEffects[0] + (g_MateriaData[id].statusEffects[1] << 8) +
               (g_MateriaData[id].statusEffects[2] << 16);
    if (arg2 == 0) {
        D_80062E60->physicalAttackStatuses |= statuses;
    } else {
        D_80062E60->immuneStatuses |= statuses;
    }
}

void SysAddPairCommandWithCounter(u8 arg0, u8 materiaId, s32 ap);
void SysAddPairMasterMateriaWithCounter(u8 arg0, u8 arg1);
void SysAddPairWithCounter(s32 arg0, s32 arg1, u32 materia) {
    u8 id;
    s32 ap;
    s32 type;

    id = materia;
    ap = materia >> 8;
    type = g_MateriaData[id].materiaType & 0xF;
    D_80062E88 = 0;
    switch (type) {
    case 6:
        SysAddPairCommandWithCounter(arg1, id, ap);
        break;
    case 8:
        SysAddPairMasterMateriaWithCounter(arg1, 0xFD);
        break;
    }
}

void SysAddPairMagicWithMagicCounter(u8 arg0, u8 materiaId, s32 ap);
void SysAddPairSummonWithMagicCounter(u8 arg0, u8 materiaId, s32 ap);
void SysAddPairWithMagicCounter(s32 arg0, s32 arg1, u32 materia) {
    u8 id;
    s32 ap;
    s32 type;

    id = materia;
    ap = materia >> 8;
    type = g_MateriaData[id].materiaType & 0xF;
    D_80062E88 = 0;
    switch (type) {
    case 9:
        SysAddPairMagicWithMagicCounter(arg1, id, ap);
        break;
    case 0xA:
        SysAddPairMasterMateriaWithCounter(arg1, 0xFE);
        break;
    case 0xB:
        SysAddPairSummonWithMagicCounter(arg1, id, ap);
        break;
    case 0xC:
        SysAddPairMasterMateriaWithCounter(arg1, 0xFF);
        break;
    }
}

void SysAddPairWithSneakFinalAttack(s32 arg0, s32 arg1, u32 materia) {
    u8 id;
    s32 ap;
    s32 type;

    id = materia;
    ap = materia >> 8;
    type = g_MateriaData[id].materiaType & 0xF;
    D_80062E88 = 0;
    switch (type) {
    case 6:
        D_80062E88 = 1;
        SysAddPairCommandWithCounter(arg1, id, ap);
        break;
    case 8:
        D_80062E88 = 1;
        SysAddPairMasterMateriaWithCounter(arg1, 0xFD);
        break;
    case 9:
        SysAddPairMagicWithMagicCounter(arg1, id, ap);
        break;
    case 0xA:
        SysAddPairMasterMateriaWithCounter(arg1, 0xFE);
        break;
    case 0xB:
        SysAddPairSummonWithMagicCounter(arg1, id, ap);
        break;
    case 0xC:
        SysAddPairMasterMateriaWithCounter(arg1, 0xFF);
        break;
    }
}

void SysAddPairMasterMateriaWithCounter(u8 arg0, u8 arg1) {
    if (D_80062E80 != 8) {
        D_80062E60->enabledCounters[D_80062E80].counterType = (u8)D_80062E84 + (u8)D_80062E88;
        D_80062E60->enabledCounters[D_80062E80].battleCommand = arg1;
        D_80062E60->enabledCounters[D_80062E80++].materiaAttribute = D_80062E54[arg0 - 1];
    }
}

void SysAddPairCommandWithCounter(u8 arg0, u8 materiaId, s32 ap) {
    SysGetMateriaActivatedStars(materiaId, ap);
    // Two case ranges: the original tests 5, 7, 13 and 8 in that order, and has no jump table.
    switch (g_MateriaData[materiaId].materiaAttributes[0]) {
    case 5 ... 6:
    case 8 ... 12:
        if (SysSearchExistedCommand(g_MateriaData[materiaId].materiaAttributes[0]) != -1) {
            if (D_80062E80 != 8) {
                D_80062E60->enabledCounters[D_80062E80].counterType = (u8)D_80062E84 + (u8)D_80062E88;
                D_80062E60->enabledCounters[D_80062E80].battleCommand = g_MateriaData[materiaId].materiaAttributes[0];
                D_80062E60->enabledCounters[D_80062E80++].materiaAttribute = D_80062E54[arg0 - 1];
            }
        }
        break;
    }
    switch (g_MateriaData[materiaId].materiaAttributes[1]) {
    case 7:
    case 0x11:
        if (SysSearchExistedCommand(g_MateriaData[materiaId].materiaAttributes[1]) != -1) {
            if (D_80062E80 != 8) {
                D_80062E60->enabledCounters[D_80062E80].counterType = (u8)D_80062E84 + (u8)D_80062E88;
                D_80062E60->enabledCounters[D_80062E80].battleCommand = g_MateriaData[materiaId].materiaAttributes[1];
                D_80062E60->enabledCounters[D_80062E80++].materiaAttribute = D_80062E54[arg0 - 1];
            }
        }
        break;
    }
}

void SysAddPairMagicWithMagicCounter(u8 arg0, u8 materiaId, s32 ap) {
    s32 i;

    for (i = SysGetMateriaActivatedStars(materiaId, ap); i > 0; i--) {
        if (g_MateriaData[materiaId].materiaAttributes[i - 1] != 0xFF) {
            if (D_80062E80 != 8) {
                D_80062E60->enabledCounters[D_80062E80].counterType = (u8)D_80062E84 + (u8)D_80062E88;
                D_80062E60->enabledCounters[D_80062E80].battleCommand =
                    g_MateriaData[materiaId].materiaAttributes[i - 1];
                D_80062E60->enabledCounters[D_80062E80++].materiaAttribute = D_80062E54[arg0 - 1];
            }
            break;
        }
    }
}

void SysAddPairSummonWithMagicCounter(u8 arg0, u8 materiaId, s32 ap) {
    SysGetMateriaActivatedStars(materiaId, ap);
    if (D_80062E80 != 8) {
        D_80062E60->enabledCounters[D_80062E80].counterType = (u8)D_80062E84 + (u8)D_80062E88;
        D_80062E60->enabledCounters[D_80062E80].battleCommand = g_MateriaData[materiaId].materiaAttributes[0];
        D_80062E60->enabledCounters[D_80062E80++].materiaAttribute = D_80062E54[arg0 - 1];
    }
}

void SysAddPairSummonWithMpTurbo(u8 level, u8 materiaId, s32 ap) {
    s32 i;
    s32 turbo;
    u8 costModifier;

    for (i = SysGetMateriaActivatedStars(materiaId, ap); i > 0; i--) {
        costModifier = D_80062E60->enabledMagic[g_MateriaData[materiaId].materiaAttributes[i - 1]].costModifier;
        turbo = (costModifier >> 5) + level;
        if (turbo > 5) {
            turbo = 5;
        }
        D_80062E60->enabledMagic[g_MateriaData[materiaId].materiaAttributes[i - 1]].costModifier =
            (costModifier & 0x1F) | ((turbo & 7) << 5);
    }
}

void SysAddPairMasterSummonWithMpTurbo(u8 level) {
    s32 i;
    s32 turbo;
    u8 costModifier;

    for (i = 0; i < NUM_SUMMONS; i++) {
        costModifier = D_80062E60->enabledMagic[NUM_MAGICS + i].costModifier;
        turbo = (costModifier >> 5) + level;
        if (turbo > 5) {
            turbo = 5;
        }
        D_80062E60->enabledMagic[NUM_MAGICS + i].costModifier = (costModifier & 0x1F) | ((turbo & 7) << 5);
    }
}

void SysAddPairMasterMagicWithMpTurbo(u8 level) {
    s32 i;
    s32 foundIdx;
    s32 turbo;
    u8 costModifier;

    for (i = 0; i < NUM_MAGICS; i++) {
        foundIdx = SysSearchExistedMagic(i);
        if (foundIdx != -1) {
            costModifier = D_80069554[foundIdx].costModifier;
            turbo = (costModifier >> 5) + level;
            if (turbo > 5) {
                turbo = 5;
            }
            D_80069554[foundIdx].costModifier = (costModifier & 0x1F) | ((turbo & 7) << 5);
        }
    }
}

void SysAddPairMagicWithMpTurbo(u8 level, u8 materiaId, s32 ap) {
    s32 i;
    s32 foundIdx;
    s32 turbo;
    u8 costModifier;

    for (i = SysGetMateriaActivatedStars(materiaId, ap); i > 0; i--) {
        foundIdx = SysSearchExistedMagic(g_MateriaData[materiaId].materiaAttributes[i - 1]);
        if (foundIdx != -1) {
            costModifier = D_80069554[foundIdx].costModifier;
            turbo = (costModifier >> 5) + level;
            if (turbo > 5) {
                turbo = 5;
            }
            D_80069554[foundIdx].costModifier = (costModifier & 0x1F) | ((turbo & 7) << 5);
        }
    }
}

void SysAddPairWithMpTurbo(s32 level, u32 materia) {
    u8 id;
    s32 ap;

    id = materia;
    ap = materia >> 8;
    switch (g_MateriaData[id].materiaType & 0xF) {
    case 9:
        SysAddPairMagicWithMpTurbo(level, id, ap);
        break;
    case 0xA:
        SysAddPairMasterMagicWithMpTurbo(level);
        break;
    case 0xB:
        SysAddPairSummonWithMpTurbo(level, id, ap);
        break;
    case 0xC:
        SysAddPairMasterSummonWithMpTurbo(level);
        break;
    }
}

void SysAddPairFlagToActiveCommand(u8 materiaId, s32 ap);
void SysAddPairFlagToAllActiveCommands(void);
void SysAddPairFlagToMagic(u8 materiaId, s32 ap);
void SysAddPairFlagToAllMagics(void);
void SysAddPairFlagToSummon(u8 materiaId, s32 ap);
void SysAddPairFlagToAllSummons(void);
void SysAddPairFlagToCommandMagicSummon(u32 materia) {
    u8 id;
    s32 ap;

    id = materia;
    ap = materia >> 8;
    switch (g_MateriaData[id].materiaType & 0xF) {
    case 6:
        SysAddPairFlagToActiveCommand(id, ap);
        break;
    case 8:
        SysAddPairFlagToAllActiveCommands();
        break;
    case 9:
        SysAddPairFlagToMagic(id, ap);
        break;
    case 10:
        SysAddPairFlagToAllMagics();
        break;
    case 11:
        SysAddPairFlagToSummon(id, ap);
        break;
    case 12:
        SysAddPairFlagToAllSummons();
        break;
    }
}

void SysAddPairFlagToSummon(u8 materiaId, s32 ap) {
    s32 i;

    for (i = SysGetMateriaActivatedStars(materiaId, ap); i > 0; i--) {
        D_80062E60->enabledMagic[g_MateriaData[materiaId].materiaAttributes[i - 1]].costModifier |= D_80062E78;
    }
}

void SysAddPairFlagToAllSummons(void) {
    s32 i;

    for (i = 0; i < NUM_SUMMONS; i++) {
        D_80062E60->enabledMagic[NUM_MAGICS + i].costModifier |= D_80062E78;
    }
}

void SysAddPairFlagToActiveCommand(u8 materiaId, s32 ap) {
    s32 foundIdx;

    foundIdx = SysSearchExistedCommand(g_MateriaData[materiaId].materiaAttributes[0]);
    if (foundIdx != -1) {
        D_80069508[foundIdx].materiaEffectFlags |= D_80062E78;
    }
    if (g_MateriaData[materiaId].materiaAttributes[1] == 7 || g_MateriaData[materiaId].materiaAttributes[1] == 17) {
        foundIdx = SysSearchExistedCommand(g_MateriaData[materiaId].materiaAttributes[1]);
        if (foundIdx != -1) {
            D_80069508[foundIdx].materiaEffectFlags |= D_80062E78;
        }
    }
}

void SysAddPairFlagToAllActiveCommands(void) {
    s32 i;
    s32 foundIdx;

    for (i = 0; i < NUM_BATTLE_COMMANDS; i++) {
        foundIdx = SysSearchExistedCommand(D_80069508[i].id);
        if (foundIdx != -1) {
            D_80069508[foundIdx].materiaEffectFlags |= D_80062E78;
        }
    }
}

void SysAddPairFlagToAllMagics(void) {
    s32 i;
    s32 foundIdx;

    for (i = 0; i < NUM_MAGICS; i++) {
        foundIdx = SysSearchExistedMagic(i);
        if (foundIdx != -1) {
            D_80069554[foundIdx].costModifier |= D_80062E78;
        }
    }
}

void SysAddPairFlagToMagic(u8 materiaId, s32 ap) {
    s32 i;
    s32 foundIdx;

    for (i = SysGetMateriaActivatedStars(materiaId, ap); i > 0; i--) {
        foundIdx = SysSearchExistedMagic(g_MateriaData[materiaId].materiaAttributes[i - 1]);
        if (foundIdx != -1) {
            D_80069554[foundIdx].costModifier |= D_80062E78;
        }
    }
}

void SysAddPairWithQuadraMagic(s32 arg0, s32 allCount, Materia materia) {
    s32 materiaId;
    s32 ap;
    s32 type;

    materiaId = materia.materiaId;
    ap = materia.ap;
    type = g_MateriaData[materiaId].materiaType & 0xF;
    switch (type) {
    case 9:
        SysAddPairMagicWithQuadraMagic(allCount & 0xFF, materiaId, ap);
        break;
    case 0xA:
        SysAddPairMasterMagicWithQuadraMagic(allCount & 0xFF);
        break;
    case 0xB:
        SysAddPairSummonWithQuadraMagic(allCount & 0xFF, materiaId);
        break;
    case 0xC:
        SysAddPairMasterSummonWithQuadraMagic(allCount & 0xFF);
        break;
    }
}

void SysAddPairMagicWithQuadraMagic(u8 allCount, u8 materiaId, s32 ap) {
    s32 i;
    s32 stars;
    s32 foundIdx;

    stars = SysGetMateriaActivatedStars(materiaId, ap);
    for (i = stars; i > 0; i--) {
        foundIdx = SysSearchExistedMagic(g_MateriaData[materiaId].materiaAttributes[i - 1]);
        if (foundIdx != -1) {
            D_80069554[foundIdx].quadEnabled++;
            D_80069554[foundIdx].allCount += allCount;
        }
    }
}

void SysAddPairMasterMagicWithQuadraMagic(u8 allCount) {
    s32 i;

    for (i = 0; i < LEN(D_80069554); i++) {
        D_80069554[i].quadEnabled = D_80069554[i].quadEnabled + 1;
        D_80069554[i].allCount = allCount + D_80069554[i].allCount;
    }
}

void SysAddPairSummonWithQuadraMagic(u8 allCount, u8 materiaId) {
    s32 idx;

    idx = g_MateriaData[materiaId].materiaAttributes[0] - 0x38;
    D_800694C4[idx] = D_800694C4[idx] + 1;
    D_800694D4[idx] = D_800694D4[idx] + allCount;
}

void SysAddPairMasterSummonWithQuadraMagic(u8 allCount) {
    s32 i;

    for (i = 0; i < LEN(D_800694C4); i++) {
        D_800694C4[i]++;
        D_800694D4[i] += allCount;
    }
}

void SysAddPairMagicWithAll(u8 allCount, u8 materiaId, s32 ap);
void SysAddPairMasterMagicWithAll(u8 allCount);
void SysAddPairWithAll(s32 arg0, s32 allCount, u32 materia) {
    u8 id;
    s32 ap;

    id = materia;
    ap = materia >> 8;
    switch (g_MateriaData[id].materiaType & 0xF) {
    case 9:
        SysAddPairMagicWithAll(allCount, id, ap);
        break;
    case 0xA:
        SysAddPairMasterMagicWithAll(allCount);
        break;
    }
}

void SysAddPairMasterMagicWithAll(u8 allCount) {
    s32 i;
    s32 foundIdx;

    for (i = 0; i < NUM_MAGICS; i++) {
        foundIdx = SysSearchExistedMagic(i);
        if (foundIdx != -1) {
            D_80069554[foundIdx].quadCount += allCount;
        }
    }
}

void SysAddPairMagicWithAll(u8 allCount, u8 materiaId, s32 ap) {
    s32 i;
    s32 foundIdx;

    for (i = SysGetMateriaActivatedStars(materiaId, ap); i > 0; i--) {
        foundIdx = SysSearchExistedMagic(g_MateriaData[materiaId].materiaAttributes[i - 1]);
        if (foundIdx != -1) {
            D_80069554[foundIdx].quadCount += allCount;
        }
    }
}

s32 SysSearchExistedCommand(u8 commandId) {
    s32 i;

    for (i = 0; i < NUM_BATTLE_COMMANDS; i++) {
        if (D_80069508[i].id == commandId) {
            return i;
        }
    }
    return -1;
}

s32 SysSearchExistedMagic(u8 magicId) {
    s32 i;

    for (i = 0; i < NUM_MAGICS; i++) {
        if (D_80069554[i].id == magicId) {
            return i;
        }
    }
    return -1;
}

void SysParseMegaallMateria(u32 materia) {
    s32 i;
    s32 stars;
    u8 id;
    s32 ap;

    id = materia;
    ap = materia >> 8;
    if ((g_MateriaData[id].materiaType & 0xF) != 4) {
        return;
    }
    stars = SysGetMateriaActivatedStars(id, ap);
    for (i = 0; i < NUM_MAGICS; i++) {
        if (D_80062E60->enabledMagic[i].id != 0xFF) {
            D_80062E60->enabledMagic[i].quadraAttacksLeft += stars;
        }
    }
    for (i = 0; i < NUM_BATTLE_COMMANDS; i++) {
        if (D_80062E60->commandMenu[i].id != 0xFF) {
            switch (D_80062E60->commandMenu[i].id) {
            case 5:
            case 6:
            case 9:
            case 10:
            case 11:
            case 17:
                D_80062E60->commandMenu[i].allCount += stars;
                break;
            }
        }
    }
    if (D_80062E60->commandMenu[0].id != 26) {
        SysCopyCommandToUnitStructure(24, 0);
    }
}

void SysParseMateriaEquip(u32 materia) {
    Unk80062F7C* attr;
    u8 i;
    u32 m;
    u8 materiaId;
    u8 subType;
    s32 materiaAp;

    if (D_80063020) {
        attr = D_80062F7C;
        for (i = 0; i < 8; i++) {
            attr->unkA[i] = 0;
        }
    }
    materiaId = materia & 0xFF;
    materiaAp = materia >> 8;
    if (materiaId == 0xFF) {
        return;
    }
    SysAddMateriaEquipStatBonus(materiaId);
    subType = g_MateriaData[materiaId].materiaType >> 4;
    switch (g_MateriaData[materiaId].materiaType & 0xF) {
    case 0:
        SysAddMateriaX0(subType, materiaId, materiaAp);
        break;
    case 1:
        SysAddMateriaX1(subType, materiaId, materiaAp);
        break;
    case 2:
        SysAddMateriaX2(subType, materiaId, materiaAp);
        break;
    case 3:
        SysAddMateriaX3(subType, materiaId, materiaAp);
        break;
    case 4:
        SysAddMateriaX4(materiaId, materiaAp);
        break;
    case 5:
        SysAddMateriaX5(subType, materiaId, materiaAp);
        break;
    case 6:
        SysAddMateriaX6(materiaId, materiaAp);
        break;
    case 7:
        SysAddMateriaX7(subType, materiaId, materiaAp);
        break;
    case 8:
        SysAddMateriaX8();
        break;
    case 9:
        SysAddMateriaX9(materiaId, materiaAp);
        break;
    case 10:
        SysAddMateriaXa();
        break;
    case 11:
        SysAddMateriaXb(materiaId, materiaAp);
        break;
    case 12:
        SysAddMateriaXc();
        break;
    }
}

void SysAddMateriaEquipStatBonus(u8 materiaId) {
    Unk80062F7C* attr;

    if (D_80063020 == 0) {
        if (g_MateriaData[materiaId].equipEffect != 0xFF) {
            D_800694FC[0] += D_80049060[g_MateriaData[materiaId].equipEffect][0];
            D_800694FC[1] += D_80049060[g_MateriaData[materiaId].equipEffect][1];
            D_800694FC[2] += D_80049060[g_MateriaData[materiaId].equipEffect][2];
            D_800694FC[3] += D_80049060[g_MateriaData[materiaId].equipEffect][3];
            D_800694FC[4] += D_80049060[g_MateriaData[materiaId].equipEffect][4];
            D_800694FC[5] += D_80049060[g_MateriaData[materiaId].equipEffect][5];
            D_800694E4[8] += D_80049060[g_MateriaData[materiaId].equipEffect][6];
            D_800694E4[9] += D_80049060[g_MateriaData[materiaId].equipEffect][7];
        }
    } else if (g_MateriaData[materiaId].equipEffect != 0xFF) {
        attr = D_80062F7C;
        attr->unkA[0] = D_80049060[g_MateriaData[materiaId].equipEffect][0];
        attr->unkA[1] = D_80049060[g_MateriaData[materiaId].equipEffect][1];
        attr->unkA[2] = D_80049060[g_MateriaData[materiaId].equipEffect][2];
        attr->unkA[3] = D_80049060[g_MateriaData[materiaId].equipEffect][3];
        attr->unkA[4] = D_80049060[g_MateriaData[materiaId].equipEffect][4];
        attr->unkA[5] = D_80049060[g_MateriaData[materiaId].equipEffect][5];
        attr->unkA[6] = D_80049060[g_MateriaData[materiaId].equipEffect][6];
        attr->unkA[7] = D_80049060[g_MateriaData[materiaId].equipEffect][7];
    }
}

void SysAddMateria12(u8 materiaLevel, u8 materiaId);
void SysAddMateriaX2(u8 materiaSubType, u8 materiaId, s32 materiaAp) {
    u8 materiaLevel;

    materiaLevel = SysGetMateriaActivatedStars(materiaId, materiaAp);
    if (materiaSubType == 1) {
        SysAddMateria12(materiaLevel, materiaId);
    }
}

void SysAddMateriaLongRange(u8 materiaLevel);
static void SysAddMateria30(u8 arg0, u8 arg1) {
    if (arg1 == 0xB) {
        SysAddMateriaLongRange(arg0);
    }
}

s8 D_80062FFC; // %gp_rel
void SysAddMateriaCounterAttack(u8 materiaLevel, u8 materiaId) {
    if (D_80063020 == 0) {
        if (D_80062E80 != 8) {
            D_80062E60->enabledCounters[D_80062E80].counterType = 9;
            D_80062E60->enabledCounters[D_80062E80].battleCommand = 9;
            D_80062E60->enabledCounters[D_80062E80++].materiaAttribute =
                g_MateriaData[materiaId].materiaAttributes[materiaLevel];
        }
        return;
    }
    D_80062FFC = 0x12;
}

void SysAddMateriaLongRange(u8 materiaLevel) {
    if (D_80063020 == 0) {
        D_80062E60->characterFlags |= CHARFLAG_LONG_RANGE;
        return;
    }
    D_80062FFC = 0x12;
}

void SysAddMateria12(u8 materiaLevel, u8 materiaId) {
    Unk80062F7C* attr;
    s32 i;

    if (D_80063020 == 0) {
        for (i = materiaLevel - 1; i > 0; i--) {
            if (g_MateriaData[materiaId].materiaAttributes[i] != 0xFF) {
                break;
            }
        }
        D_80069508[0].id = g_MateriaData[materiaId].materiaAttributes[i];
        return;
    }
    attr = D_80062F7C;
    for (i = 0; i < 5; i++) {
        attr->materiaAttributes[i].value = g_MateriaData[materiaId].materiaAttributes[i];
        attr->materiaAttributes[i].selected = 0;
    }
    if (attr->unk1 == materiaLevel) {
        attr->materiaAttributes[materiaLevel - 2].selected = 1;
    } else {
        attr->materiaAttributes[materiaLevel - 1].selected = 1;
    }
    D_80062FFC = 0x13;
}

void SysAddMateriaX3(u8 materiaSubType, u8 materiaId, s32 materiaAp) {
    Unk80062F7C* attr;
    s32 stars;
    s32 index;

    stars = SysGetMateriaActivatedStars(materiaId, materiaAp);
    if (D_80063020 == 0) {
        switch (g_MateriaData[materiaId].materiaAttributes[0]) {
        case 0x15:
            *(u8*)&D_80062E8C = 2;
            index = SysSearchExistedCommand(2);
            if (index == -1) {
                D_80069508[SysAddCommandToTemp(2)].allCount = stars;
            } else {
                D_80069508[index].id = 2;
                D_80069508[index].allCount = stars;
            }
            break;
        case 0x16:
            *(u8*)&D_80062E90 = 2;
            index = SysSearchExistedCommand(3);
            if (index == -1) {
                D_80069508[SysAddCommandToTemp(3)].allCount = stars;
            } else {
                D_80069508[index].id = 3;
                D_80069508[index].allCount = stars;
            }
            break;
        case 0x17:
            index = SysSearchExistedCommand(4);
            D_80069508[index].id = g_MateriaData[materiaId].materiaAttributes[0];
            D_80069508[index].allCount = stars;
            break;
        }
        return;
    }
    D_80062FFC = 0xE;
    attr = D_80062F7C;
    attr->materiaAttributes[0].value = g_MateriaData[materiaId].materiaAttributes[0];
    attr->materiaAttributes[0].selected = stars;
}

void SysAddMateria25(u8 materiaId, s32 materiaAp);
void SysAddMateria35(u8 materiaId, s32 materiaAp);
void SysAddMateriaX5(u8 materiaSubType, u8 materiaId, s32 materiaAp) {
    switch (materiaSubType) {
    case 2:
        SysAddMateria25(materiaId, materiaAp);
        break;
    case 3:
        SysAddMateria35(materiaId, materiaAp);
        break;
    }
}

void SysAddMateria35(u8 materiaId, s32 materiaAp) {
    Unk80062F7C* attr;
    s32 stars;

    stars = SysGetMateriaActivatedStars(materiaId, materiaAp);
    if (D_80063020) {
        attr = D_80062F7C;
        attr->materiaAttributes[0].value = g_MateriaData[materiaId].materiaAttributes[0];
        attr->materiaAttributes[0].selected = stars;
        switch (g_MateriaData[materiaId].materiaAttributes[0]) {
        case 0x57:
            D_80062FFC = 0x10;
            break;
        case 0x51:
        case 0x63:
            D_80062FFC = 0xF;
            break;
        }
    }
}

void SysAddMateria25(u8 materiaId, s32 materiaAp) {
    Unk80062F7C* attr;
    s32 stars;

    stars = SysGetMateriaActivatedStars(materiaId, materiaAp);
    if (D_80063020) {
        attr = D_80062F7C;
        attr->materiaAttributes[0].value = g_MateriaData[materiaId].materiaAttributes[0];
        attr->materiaAttributes[0].selected = stars * 10;
        switch (g_MateriaData[materiaId].materiaAttributes[0]) {
        case 0x64:
            D_80062FFC = 0x10;
            break;
        case 0x58:
            D_80062FFC = 0x10;
            break;
        case 0x59:
            D_80062FFC = 0x10;
            break;
        case 0x5A:
            D_80062FFC = 0x10;
            break;
        case 0x56:
            D_80062FFC = 0x10;
            break;
        case 0x5C:
            D_80062FFC = 0x10;
            break;
        case 0x5D:
            D_80062FFC = 0x10;
            break;
        case 0x5E:
            D_80062FFC = 0x10;
            break;
        case 0x5F:
            D_80062FFC = 0x10;
            break;
        case 0x54:
        case 0x55:
            D_80062FFC = 0xF;
            break;
        }
    }
}

void SysAddMateriaX4(u8 arg0, s32 arg1) {
    SysGetMateriaActivatedStars(arg0, arg1);
    if (D_80063020) {
        D_80062FFC = 11;
    }
}

void SysAddMateriaX7(s32 arg0, s32 arg1, s32 arg2) {
    u8 param;
    s32 i;
    s32 enabled;
    s32 bits;

    if (D_80063020 == 0) {
        bits = arg2 & 0xFFFFFF;
        for (i = 0; i < 0x18; i++) {
            enabled = bits & 1;
            bits >>= 1;
            if (enabled) {
                param = i + 0x48;
                SysAddMagicSummonSkillToUnitStructure(i, param, param);
            }
        }

        SysAddCommandToTemp(13);
        return;
    }
    D_80062FFC = 8;
}

void SysAddMateriaX8(void) {
    if (D_80063020 == 0) {
        SysAddCommandToTemp(5);
        SysAddCommandToTemp(6);
        SysAddCommandToTemp(7);
        SysAddCommandToTemp(9);
        SysAddCommandToTemp(10);
        SysAddCommandToTemp(11);
        SysAddCommandToTemp(12);
        return;
    }
    D_80062FFC = 5;
}

void SysAddMateriaXa(void) {
    s32 i;

    if (D_80063020 == 0) {
        for (i = 0; i < 0x38; i++) {
            SysAddMagicToTemp(i);
        }
        SysAddCommandToTemp(2);
        if (*(u8*)&D_80062E8C == 0) {
            *(u8*)&D_80062E8C = 1;
        }
        return;
    }
    D_80062FFC = 6;
}

void SysAddMateriaXc(void) {
    s32 i;

    if (D_80063020 == 0) {
        for (i = 0; i < 16; i++) {
            D_800694B4[i] = 0xFF;
        }
        for (i = 0x38; i < 0x48; i++) {
            SysAddMagicSummonSkillToUnitStructure(i - 0x38, i, i);
        }
        SysAddCommandToTemp(3);
        if (*(u8*)&D_80062E90 == 0) {
            *(u8*)&D_80062E90 = 1;
        }
        return;
    }
    D_80062FFC = 7;
}

void SysAddMateria00(u8 materiaId, s32 materiaAp);
void SysAddMateria20(u8 materiaId, s32 materiaAp);
void SysAddMateria40(u8 materiaId, s32 materiaAp);
static void SysAddMateriaX0(u8 materiaSubType, u8 materiaId, s32 materiaAp) {
    u8 id;
    u8 materiaLevel;

    id = materiaId;
    materiaLevel = SysGetMateriaActivatedStars(id, materiaAp);
    switch (materiaSubType) {
    case 0:
        SysAddMateria00(id, materiaAp);
        break;
    case 2:
        SysAddMateria20(id, materiaAp);
        break;
    case 4:
        SysAddMateria40(id, materiaAp);
        break;
    case 3:
        SysAddMateria30(materiaLevel, id);
        break;
    }
}

void SysAddMateria00(u8 materiaId, s32 materiaAp) {
    SysGetMateriaActivatedStars(materiaId, materiaAp);
    if (D_80063020 == 0) {
        if (g_MateriaData[materiaId].materiaAttributes[0] == 0x62) {
            D_80062E60->characterFlags |= CHARFLAG_HP_MP_SWAP;
        }
        if (g_MateriaData[materiaId].materiaAttributes[0] == 0xC) {
            D_80062E60->characterFlags |= 1;
        }
        return;
    }
    if (g_MateriaData[materiaId].materiaAttributes[0] == 0x62) {
        D_80062FFC = 0x11;
    }
    if (g_MateriaData[materiaId].materiaAttributes[0] == 0xC) {
        D_80062FFC = 0x11;
    }
}

void SysAddMateria20(u8 materiaId, s32 materiaAp) {
    Unk80062F7C* attr;
    s32 stars;

    stars = SysGetMateriaActivatedStars(materiaId, materiaAp);
    if (materiaId == 13) {
        SysAddMateriaCounterAttack(stars, materiaId);
        return;
    }
    if (D_80063020 == 0) {
        D_800694E4[g_MateriaData[materiaId].materiaAttributes[0]] += g_MateriaData[materiaId].materiaAttributes[stars];
        return;
    }
    attr = D_80062F7C;
    attr->materiaAttributes[0].value = g_MateriaData[materiaId].materiaAttributes[0];
    attr->materiaAttributes[0].selected = g_MateriaData[materiaId].materiaAttributes[stars];
    D_80062FFC = 4;
}

void SysAddMateria40(u8 materiaId, s32 materiaAp) {
    Unk80062F7C* attr;
    s32 i;
    s32 value;

    for (i = SysGetMateriaActivatedStars(materiaId, materiaAp); i > 0; i--) {
        if (g_MateriaData[materiaId].materiaAttributes[i] != 0xFF) {
            value = g_MateriaData[materiaId].materiaAttributes[i];
            break;
        }
    }
    if (D_80063020 == 0) {
        D_800694E4[g_MateriaData[materiaId].materiaAttributes[0]] += value;
        return;
    }
    attr = D_80062F7C;
    attr->materiaAttributes[0].value = g_MateriaData[materiaId].materiaAttributes[0];
    attr->materiaAttributes[0].selected = value;
    D_80062FFC = 0xD;
}

void SysAddMateriaX1(u8 materiaSubType, u8 materiaId, s32 materiaAp) {
    switch (materiaSubType) {
    case 4:
        SysAddMateria41(materiaId, materiaAp);
        break;
    case 2:
        SysAddMateria21(materiaId, materiaAp);
        break;
    }
}

void SysAddMateria21(u8 materiaId, s32 materiaAp) {
    Unk80062F7C* attr;
    s32 stars;
    s32 i;
    s32 value;

    stars = SysGetMateriaActivatedStars(materiaId, materiaAp);
    for (i = stars; i > 0; i--) {
        if (g_MateriaData[materiaId].materiaAttributes[i] != 0xFF) {
            value = g_MateriaData[materiaId].materiaAttributes[i];
            break;
        }
    }
    if (D_80063020 == 0) {
        D_80062E6C[g_MateriaData[materiaId].materiaAttributes[0]] += value;
        if (materiaId == 10) {
            if (D_80062E6C[3] > 0x55) {
                D_80062E6C[3] = 0x55;
            }
            if (stars == 5) {
                D_80062E5C = 1;
            }
        }
        return;
    }
    attr = D_80062F7C;
    attr->materiaAttributes[0].value = g_MateriaData[materiaId].materiaAttributes[0];
    attr->materiaAttributes[0].selected = stars;
    D_80062FFC = 0xA;
}

void SysAddMateria41(u8 materiaId, s32 materiaAp) {
    Unk80062F7C* attr;
    s32 stars;
    s32 i;
    s32 value;
    s32 bonus;

    stars = SysGetMateriaActivatedStars(materiaId, materiaAp);
    if (materiaId == 7) {
        for (i = stars; i > 0; i--) {
            if (g_MateriaData[materiaId].materiaAttributes[i] != 0xFF) {
                bonus = g_MateriaData[materiaId].materiaAttributes[i];
                break;
            }
        }
    } else {
        for (i = stars; i > 0; i--) {
            if (g_MateriaData[materiaId].materiaAttributes[i] != 0xFF) {
                value = g_MateriaData[materiaId].materiaAttributes[i];
                break;
            }
        }
    }
    if (D_80063020 == 0) {
        if (materiaId == 7) {
            D_80062E74 += bonus;
        } else {
            D_80062E6C[g_MateriaData[materiaId].materiaAttributes[0]] += value;
        }
        return;
    }
    attr = D_80062F7C;
    attr->materiaAttributes[0].value = g_MateriaData[materiaId].materiaAttributes[0];
    attr->materiaAttributes[0].selected = value;
    D_80062FFC = 9;
}

s32 D_80062F10;          // %gp_rel
Unk80062F7C* D_80062F7C; // %gp_rel
s32 D_80062FBC;          // %gp_rel
s32 SysGetMateriaActivatedStars(u8 arg0, s32 arg1) {
    s32 i;
    s32 found;
    u16 temp_a2;
    Unk80062F7C* new_var;

    found = 1;
    for (i = 3; i >= 0; i--) {
        temp_a2 = g_MateriaData[arg0].levelUpApLimits[i];
        if (temp_a2 == 0xFFFF || arg1 < temp_a2 * 100) {
            continue;
        }
        found = i + 2;
        break;
    }
    D_80062FBC = 1;
    for (i = 0; i < 4; i++) {
        temp_a2 = g_MateriaData[arg0].levelUpApLimits[i];
        if (temp_a2 != 0xFFFF) {
            D_80062FBC++;
        }
    }
    if (D_80063020) {
        temp_a2 = g_MateriaData[arg0].levelUpApLimits[found - 1];
        if (temp_a2 == 0xFFFF || found == D_80062FBC) {
            D_80062F10 = 0;
        } else {
            D_80062F10 = temp_a2 * 100 - arg1;
        }
        new_var = D_80062F7C;
        new_var->unk0 = found;
        new_var->unk1 = *(u8*)&D_80062FBC;
        new_var->unk4 = D_80062F10;
    }
    return found;
}

void func_8001AE08(void) {
    if (D_80062E6C[0] > 32) {
        D_80062E6C[0] = 32;
    }
    if (D_80062E6C[2] > 32) {
        D_80062E6C[2] = 32;
    }
    if (D_80062E6C[1] > 255) {
        D_80062E6C[1] = 255;
    }
    if (D_80062E74 > 255) {
        D_80062E74 = 255;
    }
    D_80062E60->gilBonus += D_80062E6C[0];
    D_80062E60->encounterRate += D_80062E6C[1];
    D_80062E60->encounterDownRate += D_80062E74;
    D_80062E60->chocoboChance += D_80062E6C[2];
    D_80062E60->preemptiveChance += D_80062E6C[3];
}

void SysCopyBoostedStatToUnitStructure(void) {
    s32 i;

    for (i = 0; i < 11; i++) {
        if (D_800694E4[i] > 100) {
            D_800694E4[i] = 100;
        }
    }
    if (D_800694E4[10] > 32) {
        D_800694E4[10] = 32;
    }
    for (i = 0; i < 6; i++) {
        if (!(D_800694FC[i] & 0x8000)) {
            D_800694FC[i] &= 0xFF;
        }
    }
    D_80069538.strength = D_80069538.strength + D_80069538.strength * D_800694E4[0] / 100 + D_800694FC[0];
    D_80069538.vitality = D_80069538.vitality + D_80069538.vitality * D_800694E4[1] / 100 + D_800694FC[1];
    D_80069538.magic = D_80069538.magic + D_80069538.magic * D_800694E4[2] / 100 + D_800694FC[2];
    D_80069538.spirit = D_80069538.spirit + D_80069538.spirit * D_800694E4[3] / 100 + D_800694FC[3];
    D_80069538.dexterity = D_80069538.dexterity + D_80069538.dexterity * D_800694E4[4] / 100 + D_800694FC[4];
    D_80069538.luck = D_80069538.luck + D_80069538.luck * D_800694E4[5] / 100 + D_800694FC[5];
    D_80069538.baseHp = D_80069538.baseHp + D_80069538.baseHp * D_800694E4[8] / 100;
    D_80069538.physAttack = D_80069538.physAttack + D_80069538.physAttack * D_800694E4[6] / 100;
    D_80069538.physDefence = D_80069538.physDefence + D_80069538.physDefence * D_800694E4[7] / 100;
    D_80069538.baseMp = D_80069538.baseMp + D_80069538.baseMp * D_800694E4[9] / 100;
    if (D_80069538.strength > 255) {
        D_80069538.strength = 255;
    }
    if (D_80069538.vitality > 255) {
        D_80069538.vitality = 255;
    }
    if (D_80069538.magic > 255) {
        D_80069538.magic = 255;
    }
    if (D_80069538.spirit > 255) {
        D_80069538.spirit = 255;
    }
    if (D_80069538.dexterity > 255) {
        D_80069538.dexterity = 255;
    }
    if (D_80069538.luck > 255) {
        D_80069538.luck = 255;
    }
    if (D_80069538.baseHp > 9999) {
        D_80069538.baseHp = 9999;
    }
    if (D_80069538.baseMp > 999) {
        D_80069538.baseMp = 999;
    }
    if (D_80069538.strength < 0) {
        D_80069538.strength = 0;
    }
    if (D_80069538.vitality < 0) {
        D_80069538.vitality = 0;
    }
    if (D_80069538.magic < 0) {
        D_80069538.magic = 0;
    }
    if (D_80069538.spirit < 0) {
        D_80069538.spirit = 0;
    }
    if (D_80069538.dexterity < 0) {
        D_80069538.dexterity = 0;
    }
    if (D_80069538.luck < 0) {
        D_80069538.luck = 0;
    }
    if (D_80069538.baseHp < 0) {
        D_80069538.baseHp = 0;
    }
    if (D_80069538.baseMp < 0) {
        D_80069538.baseMp = 0;
    }
    D_80062E60->magAttack = D_80069538.magAttack;
    D_80062E60->magDefence = D_80069538.magDefence;
    D_80062E60->strength = D_80069538.strength;
    D_80062E60->vitality = D_80069538.vitality;
    D_80062E60->magic = D_80069538.magic;
    D_80062E60->spirit = D_80069538.spirit;
    D_80062E60->dexterity = D_80069538.dexterity;
    D_80062E60->luck = D_80069538.luck;
    D_80062E60->baseHp = D_80069538.baseHp;
    D_80062E60->baseMp = D_80069538.baseMp;
    D_80062E60->id = D_800694E4[10];
    D_80062E60->coverChance = D_800694E4[11];
}

void SysAddMateriaXb(u8 materiaId, s32 materiaAp) {
    Unk80062F7C* attr;
    s32 stars;
    s32 summonId;

    stars = SysGetMateriaActivatedStars(materiaId, materiaAp);
    summonId = g_MateriaData[materiaId].materiaAttributes[0];
    if (D_80063020 == 0) {
        if (D_800694B4[summonId - 0x38] != 0xFF) {
            D_800694B4[summonId - 0x38] += stars;
        }
        SysAddMagicSummonSkillToUnitStructure(summonId - 0x38, summonId, summonId);
        SysAddCommandToTemp(3);
        if (*(u8*)&D_80062E90 == 0) {
            *(u8*)&D_80062E90 = 1;
        }
        return;
    }
    attr = D_80062F7C;
    attr->materiaAttributes[0].value = summonId - 0x38;
    attr->materiaAttributes[0].selected = stars;
    D_80062FFC = 2;
}

void SysCopySummonToUnitStructure(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        D_80062E60->enabledMagic[56 + i].quadraAttacksLeft = D_800694B4[i];
        D_80062E60->enabledMagic[56 + i].quadEnabled = D_800694C4[i];
        D_80062E60->enabledMagic[56 + i].allAttacksLeft = D_800694D4[i];
    }
}

void SysAddMateriaX9(u8 materiaId, s32 materiaAp) {
    Unk80062F7C* attr;
    s32 stars;
    s32 i;

    stars = SysGetMateriaActivatedStars(materiaId, materiaAp);
    if (D_80063020 == 0) {
        for (i = stars - 1; i >= 0; i--) {
            if (g_MateriaData[materiaId].materiaAttributes[i] != 0xFF) {
                SysAddMagicToTemp(g_MateriaData[materiaId].materiaAttributes[i]);
            }
        }
        SysAddCommandToTemp(2);
        if (*(u8*)&D_80062E8C == 0) {
            *(u8*)&D_80062E8C = 1;
        }
        return;
    }
    attr = D_80062F7C;
    for (i = 0; i < 5; i++) {
        attr->materiaAttributes[i].value = g_MateriaData[materiaId].materiaAttributes[i];
        attr->materiaAttributes[i].selected = 0;
    }
    for (i = 0; i < stars; i++) {
        attr->materiaAttributes[i].selected = 1;
    }
    D_80062FFC = 1;
}

void SysAddMateriaX6(u8 materiaId, s32 materiaAp) {
    Unk80062F7C* attr;
    s32 stars;
    s32 level;
    s32 i;

    stars = SysGetMateriaActivatedStars(materiaId, materiaAp);
    if (D_80063020 == 0) {
        for (i = stars - 1; i >= 0; i--) {
            if (g_MateriaData[materiaId].materiaAttributes[i] != 0xFF) {
                break;
            }
        }
        SysAddCommandToTemp(g_MateriaData[materiaId].materiaAttributes[i]);
        return;
    }
    attr = D_80062F7C;
    for (i = 0; i < 5; i++) {
        attr->materiaAttributes[i].value = g_MateriaData[materiaId].materiaAttributes[i];
        attr->materiaAttributes[i].selected = 0;
    }
    if (attr->unk1 == stars) {
        level = stars - 2;
    } else {
        level = stars - 1;
    }
    attr->materiaAttributes[level].selected = 1;
    D_80062FFC = 3;
}

s32 SysAddCommandToTemp(s32 commandId) {
    s32 i;

    for (i = 0; i < NUM_BATTLE_COMMANDS; i++) {
        if (D_80069508[i].id == (commandId & 0xFF)) {
            return i;
        }
    }
    D_80069508[(*(u8*)&D_80062E64)++].id = commandId;
    return *(u8*)&D_80062E64 - 1;
}

void SysRemoveStealIfMug(void) {
    s32 i;
    s32 hasMug;

    hasMug = 0;
    for (i = 0; i < 16; i++) {
        if (D_80069508[i].id == 0x11) {
            hasMug = 1;
            break;
        }
    }
    for (i = 0; i < 16; i++) {
        if (hasMug == 1 && D_80069508[i].id == 5) {
            D_80069508[i].id = 0xFF;
        }
    }
}

void SysCopyAndSortCommand(void) {
    s32 i;

    D_80062E7C = 0;
    D_80062E80 = 0;
    SysRemoveStealIfMug();
    for (i = 0; i < 16; i++) {
        if (D_80069508[i].id != 0xFF) {
            if (D_80069508[i].id == 2 && (u8)D_80062E8C == 2) {
                D_80069508[i].id = 21;
            }
            if (D_80069508[i].id == 3 && (u8)D_80062E90 == 2) {
                D_80069508[i].id = 22;
            }
            SysCopyCommandToUnitStructure(D_80069508[i].id, SysGetCommandOrder(D_80069508[i].id));
            D_80062E7C++;
        }
    }
    D_80062E60->unk21 = (D_80062E7C - 1) / 4 + 1;
}

s32 SysGetCommandOrder(s32 commandId) {
    s32 i;

    // five separate tests: one `||` chain compiles to range checks
    if (commandId == 24) {
        return 0;
    }
    if (commandId == 25) {
        return 0;
    }
    if (commandId == 26) {
        return 0;
    }
    if (commandId == 27) {
        return 0;
    }
    if (commandId == 1) {
        return 0;
    }
    if (commandId == 4 || commandId == 23) {
        return 3;
    }
    if (commandId == 2 || commandId == 21) {
        return 1;
    }
    if (commandId == 3 || commandId == 22) {
        return 2;
    }
    if (*(u8*)&D_80062E8C == 0) {
        *(u8*)&D_80062E8C = 1;
        return 1;
    }
    if (*(u8*)&D_80062E90 == 0) {
        *(u8*)&D_80062E90 = 1;
        return 2;
    }
    for (i = 4; i < NUM_BATTLE_COMMANDS; i++) {
        if (D_80062E60->commandMenu[i].id == 0xFF) {
            return i;
        }
    }
#ifdef PLATFORM_PSYZ
    // the PS1 code has no return here; v0 holds 0 from the last loop test
    return 0;
#endif
}

void SysCopyCommandToUnitStructure(u8 commandId, u8 order) {
    s32 i;

    D_80062E60->commandMenu[order].id = commandId;
    D_80062E60->commandMenu[order].unk4 = 0;
    D_80062E60->commandMenu[order].initialCursorAction = D_800707C4[commandId].initialCursorAction;
    D_80062E60->commandMenu[order].targetFlags = D_800707C4[commandId].targetFlags;
    for (i = 0; i < NUM_BATTLE_COMMANDS; i++) {
        if (commandId == D_80069508[i].id) {
            D_80062E60->commandMenu[order].allCount = D_80069508[i].allCount;
            D_80062E60->commandMenu[order].materiaEffectFlags = D_80069508[i].materiaEffectFlags;
            break;
        }
    }
}

void SysCopyTempMagicToUnitStructure(void) {
    s32 i;

    for (i = 0; i < NUM_MAGICS; i++) {
        SysAddMagicSummonSkillToUnitStructure(D_80069554[i].id, i, D_80069554[i].id);
        D_80062E60->enabledMagic[i].quadraAttacksLeft = D_80069554[i].quadCount;
        D_80062E60->enabledMagic[i].quadEnabled = D_80069554[i].quadEnabled;
        D_80062E60->enabledMagic[i].allAttacksLeft = D_80069554[i].allCount;
        D_80062E60->enabledMagic[i].costModifier = D_80069554[i].costModifier;
    }
}

void SysAddMagicToTemp(u8 magicId) {
    s32 i;

    for (i = 0; i < NUM_MAGICS; i++) {
        if (D_80069554[i].id == magicId) {
            return;
        }
    }
    D_80069554[(*(u8*)&D_80062E68)++].id = magicId;
}

void SysAddMagicSummonSkillToUnitStructure(u8 id, u8 slot, u8 attackId) {
    D_80062E60->enabledMagic[slot].id = id;
    D_80062E60->enabledMagic[slot].mpCost = D_800708C4[attackId].mpCost;
    D_80062E60->enabledMagic[slot].targetFlags = D_800708C4[attackId].targetFlags;
}

void SysInitPlayerTempStat(u8 partyId, ActiveCharacterData* chr) {
    s32 i;
    ActiveCharacterData* unit;
    CurrentCharMagicCommand* magic;

    *(u8*)&D_80062E64 = 0; // HACK: part of array?
    *(u8*)&D_80062E68 = 0; // HACK: part of array?
    *(u8*)&D_80062E90 = 0; // HACK: part of array?
    *(u8*)&D_80062E8C = 0; // HACK: part of array?
    for (i = 0; i < NUM_MAGICS; i++) {
        D_80069554[i].id = 0xFF;
        magic = &D_80069554[i];
        magic->allCount = 0;
        magic->quadEnabled = 0;
        D_80069554[i].quadCount = 0;
        D_80069554[i].costModifier = 0;
    }
    for (i = 0; i < NUM_MAGICS_ALL; i++) {
        chr->enabledMagic[i].id = 0xFF;
        chr->enabledMagic[i].allAttacksLeft = 0;
        chr->enabledMagic[i].quadEnabled = 0;
        chr->enabledMagic[i].quadraAttacksLeft = 0;
        chr->enabledMagic[i].costModifier = 0;
    }
    for (i = 0; i < 16; i++) {
        D_800694D4[i] = 0;
        D_800694C4[i] = 0;
        D_800694B4[i] = 0;
    }
    for (i = 0; i < 12; i++) {
        D_800694E4[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        D_800694FC[i] = 0;
    }
    for (i = 0; i < 16; i++) {
        D_80069508[i].id = 0xFF;
        D_80069508[i].allCount = 0;
        D_80069508[i].materiaEffectFlags = 0;
    }
    for (i = 0; i < NUM_BATTLE_COMMANDS; i++) {
        chr->commandMenu[i].id = 0xFF;
        chr->commandMenu[i].unk4 = 1;
        chr->commandMenu[i].materiaEffectFlags = 0;
    }
    for (i = 0; i < 8; i++) {
        unit = D_80062E60;
        unit->enabledCounters[i].materiaAttribute = 0;
        unit->enabledCounters[i].battleCommand = 0;
        unit->enabledCounters[i].counterType = 0;
    }
    D_80069538.strength = D_80062E60->strength;
    D_80069538.vitality = D_80062E60->vitality;
    D_80069538.magic = D_80062E60->magic;
    D_80069538.spirit = D_80062E60->spirit;
    D_80069538.dexterity = D_80062E60->dexterity;
    D_80069538.luck = D_80062E60->luck;
    D_80069538.baseHp = D_80062E60->baseHp;
    D_80069538.baseMp = D_80062E60->baseMp;
    D_80069538.id = D_80062E60->id;
    D_80069538.coverChance = D_80062E60->coverChance;
    D_80062E60->characterFlags = 0;
    D_80069538.physAttack = SysGetPlayerBaseAttackDefense(partyId, 0);
    D_80069538.physDefence = SysGetPlayerBaseAttackDefense(partyId, 1);
    D_80069538.magAttack = SysGetPlayerBaseAttackDefense(partyId, 2);
    D_80069538.magDefence = SysGetPlayerBaseAttackDefense(partyId, 3);
    SysAddCommandToTemp(1);
    SysAddCommandToTemp(4);
    for (i = 0; i < 4; i++) {
        D_80062E6C[i] = 0;
    }
    D_80062E74 = 0;
    D_80062E60->gilBonus = 0;
    D_80062E60->encounterRate = 0;
    D_80062E60->encounterDownRate = 0;
    D_80062E60->chocoboChance = 0;
    D_80062E60->preemptiveChance = 0;
    D_80062E5C = 0;
}
