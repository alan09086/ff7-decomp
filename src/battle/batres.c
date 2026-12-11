#include "battle.h"

// Growth curves are stored as a multiplier and an offset per (stat, tier).
typedef struct {
    /* 0x0 */ u8 mul;
    /* 0x1 */ s8 add;
} StatGrowth; // size:0x2

// A party member's row on the results screen. Gauges 0..5 are the primary
// stats, 6 is HP and 7 is MP, in SavePartyMember order.
typedef struct {
    /* 0x00 */ s32 tier; // level bracket, 0..7, indexes the growth curve
    /* 0x04 */ u8 charId;
    /* 0x05 */ u8 level;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u16 baseStat[8];
    /* 0x18 */ u16 stat[8];
    /* 0x28 */ u8* curve;
    /* 0x2C */ u32 expStart;
    /* 0x30 */ u32 exp;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C[16];
    /* 0x7C */ u32 expLevelStart;
    /* 0x80 */ u32 expLevelEnd;
} BatresRow; // size:0x84

extern u8 D_80082268[];
extern u8 D_80082460[3][12]; // one 12-entry roll table per gauge kind
extern StatGrowth D_80082484[][8];
extern s32 D_8009D7D8;
extern s32 D_8009D7DC;
extern s32 D_8009D7E0;
extern u8 D_80163790[]; // the char_id occupying each of the three party slots
extern SavePartyMember D_80167938;

typedef struct {
    s32 exp[4];
    s32 levelExp[4][12];
} BatresExpCounters;
extern BatresExpCounters D_80075D14;
extern u8 D_80075DE4[4];
extern u8 D_80075DE8[4];

void GivePartyMemberExp(SavePartyMember* c, s32 exp, s32 slot);

// Shared results area starts with EXP, AP and gil, followed by the menu rows.
typedef struct {
    /* 0x00 */ s32 exp;
    /* 0x04 */ s32 ap;
    /* 0x08 */ s32 gil;
    /* 0x0C */ CharacterLevelData character[NUM_PARTY];
    /* 0x30 */ BattleItemReward items[4];
} BattleResults; // size:0x48

extern u16 D_800FA6B8;
extern u16 D_80163B80;
extern BattleItemEntry D_801671B8[];

void BattleRunUnitScript(s32 actorId, s32 scriptType, s32 priority);
void BattleQueueIntroCamera(s32 camera);
void BattleReqReturnReservedItems(s16 actor);
s32 BattleGetRndItemIdForSteal(SceneEnemy* enemy, s32 kind, s32 always, s32 multiplier);
void func_80014540(void);
void func_80022DE4(void);
void func_800254D8(void);
void func_800A31A0(s32 actor, s32 command, s32 arg2, s32 arg3);
void func_800A4ACC();
void func_800BB944(void);
s32 func_801B17CC(SavePartyMember* c, s32 kills, s32 limits);
static void CommitBattleResults(s32 hpOverride, s32 mpOverride);
static void LearnEnemySkills(SavePartyMember* c, u32 skills);
static void GiveSharedExp(s32 mask);
static void ResetBattleResults(void);

void func_801B0000(void) {
    s32 flags = g_BattleState.cycleFlags;
    s32 mode = 0;
    s32 sharedMask = Savemap.phs_visibility_mask;
    s32 hp = 0;
    s32 mp = 0;
    s32 frames = 0;
    s32 itemCount = 0;
    s32 i;
    s32 j;
    s32 partyOffset;
    s32 action;
    s32 enemyOffset;
    s32 arenaRound;
    s32 reviveCount;
    s32 partyCount;
    s32 pending;
    s32 id;
    s32 exp;
    u32 skills;
    u16 item;
    s32 droppedItem;
    s32* savedHp;
    s32* round;
    s32* status;
    u16* battleMode;
    BattleItemEntry* entry;
    SceneEnemy* enemy;
    BattleSceneContext* scene;
    SavePartyMember* c;
    ActiveCharacterData* active;
    BattleResults* results;

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if (g_BattleState.combatant[i].actorId != -1) {
            BattleRunUnitScript(i, 6, 6);
        }
    }
    if (g_BattleState.setupFlags & 4) {
        i = 0;
        enemyOffset = START_ENEMY * sizeof(BattleUnit);
        round = D_80075D08;
        arenaRound = *round++;
        savedHp = round + arenaRound * NUM_ENEMY;
        for (; i < NUM_ENEMY; i++) {
            *savedHp++ = ((BattleUnit*)((u8*)g_BattleState.combatant + enemyOffset))->curHP;
            enemyOffset += sizeof(BattleUnit);
        }
    }
    if (g_BattleSceneContext.reviveMask != 0) {
        reviveCount = SysCountActiveBits(g_BattleSceneContext.reviveMask);
        partyCount = 0;
        for (i = 0; i < START_ENEMY; i++) {
            if (g_BattleState.combatant[i].actorId != -1) {
                hp += g_BattleState.combatant[i].curHP;
                mp += g_BattleState.combatant[i].curMP;
                partyCount++;
            }
        }
        hp /= reviveCount;
        mp /= reviveCount;
        if (partyCount == 0) {
            g_BattleSceneContext.reviveMask = 0;
        }
    }
    if (g_BattleData.flags & 0x40) {
        flags |= 0x40;
    }
    if (g_BattleData.flags & 0x80) {
        flags |= 0x80;
    }
    if (flags & 0x40) {
        flags &= ~0x20;
    }
    if (flags & 0x20) {
        flags &= ~4;
    }
    if (flags & 2) {
        flags &= ~8;
        if (g_BattleSceneContext.unk1E88 & 0xF) {
            flags &= ~2;
            flags |= 8;
        }
    }
    ResetBattleResults();
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        BattleQueueEvent(0, i, 4, 0);
    }
    i = 0;
    status = &g_BattleData.actors[0].D_801636C0;
    do {
        *status &= 0x1831;
        g_BattleData.actors[i].D_801636C4 = *status;
        status += sizeof(BattleActor) / sizeof(s32);
        i++;
    } while ((long)status < (long)&g_BattleData.actors[NUM_PARTY].D_801636C0);
    if (!(flags & 8)) {
        if (flags & 2) {
            if (!(flags & 0x40)) {
                frames = 30;
                BattleQueueIntroCamera(8);
                D_80163B80 = 1;
            }
        } else if (flags & 4) {
            if (!(flags & 0x40)) {
                action = 14;
                frames = 8;
                for (partyOffset = (NUM_PARTY - 1) * sizeof(BattleUnit); partyOffset >= 0;
                     partyOffset -= sizeof(BattleUnit)) {
                    ((BattleUnit*)((u8*)g_BattleState.combatant + partyOffset))->unk16 = action;
                }
            }
        } else if ((g_BattleData.activeEncounter.setup.flags & 8) && !(g_BattleData.flags & 0x100)) {
            action = 12;
            for (partyOffset = (NUM_PARTY - 1) * sizeof(BattleUnit); partyOffset >= 0;
                 partyOffset -= sizeof(BattleUnit)) {
                ((BattleUnit*)((u8*)g_BattleState.combatant + partyOffset))->unk16 = action;
            }
            frames = 49;
            D_800FA6B8 = 1;
        }
    }
    pending = D_800FA6B8 | D_80163B80;
    if (pending == 0) {
        func_80014540();
    }
    for (i = 0; i < frames; i++) {
        BattleRunFrame();
    }
    while (D_800FA6B8 | D_80163B80) {
        BattleRunFrame();
    }
    if (pending != 0) {
        func_80014540();
    }
    if (!(g_BattleState.setupFlags & 8)) {
        func_800A31A0(0, 0, 0, 0);
    }
    if (flags & 2) {
        battleMode = &g_BattleMode;
        *battleMode |= 1;
    } else if (flags & 0xC) {
        battleMode = &g_BattleMode;
        *battleMode |= 8;
    }
    for (i = 0; i < NUM_ENEMY; i++) {
        if (g_BattleState.combatant[i + START_ENEMY].actorId != -1 &&
            !((g_BattleSceneContext.unk1E88 >> (i + START_ENEMY)) & 1)) {
            break;
        }
    }
    if (i == NUM_ENEMY) {
        battleMode = &g_BattleMode;
        *battleMode |= 8;
    }
    for (i = 0; i < 16; i++) {
        BattleRunFrame();
        BattleReqReturnReservedItems(10);
        for (j = 0; j < NUM_PARTY; j++) {
            BattleReqReturnReservedItems(j);
        }
    }
    BattleBannerSetEncounterString(-1);
    for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
        Savemap.inventory[i] = 0xFFFF;
        entry = &D_801671B8[i];
        item = entry->id;
        if (item != 0xFFFF) {
            Savemap.inventory[i] = (item & 0x1FF) | ((entry->count << 9) & ~0x1FF);
        }
    }
    if (!(flags & 0xDE) && !(g_BattleState.setupFlags & 0x20)) {
        mode = 4;
        i = 0;
        scene = &g_BattleSceneContext;
        results = (BattleResults*)&D_8009D7D8;
        for (; i < NUM_ENEMY; i++) {
            id = g_BattleData.activeEncounter.formation[i].enemyID;
            if (id != -1) {
                enemy = (SceneEnemy*)(id * sizeof(SceneEnemy) + (u_long)scene);
                if ((g_BattleState.combatant[i + START_ENEMY].status & 0x4001) &&
                    !((scene->unk1E88 >> (i + START_ENEMY)) & 1)) {
                    results->exp += g_BattleState.combatant[i + START_ENEMY].exp;
                    results->gil += g_BattleState.combatant[i + START_ENEMY].gil;
                    results->ap += enemy->ap;
                    if (!(g_BattleWork.turn[i + START_ENEMY].turnFlags & 0x11)) {
                        droppedItem = BattleGetRndItemIdForSteal(enemy, 0, 0, 0x100);
                        if ((u16)droppedItem != 0xFFFF) {
                            for (j = 0; j < itemCount; j++) {
                                if (g_BattleItemsEarned[j].id == (u16)droppedItem) {
                                    results->items[j].quantity = g_BattleItemsEarned[j].quantity + 1;
                                    break;
                                }
                            }
                            if (j == itemCount) {
                                itemCount++;
                                g_BattleItemsEarned[j].id = droppedItem;
                                g_BattleItemsEarned[j].quantity = 1;
                            }
                        }
                    }
                }
            }
        }
        if (D_80062F18 != 0) {
            s32* gil = &D_8009D7E0;
            *gil = (*gil * D_80062F18) >> 4;
        }
        func_800254D8();
        for (i = 0; i < NUM_PARTY; i++) {
            for (j = 0; j < NUM_CHARACTERS; j++) {
                exp = 0;
                if (Savemap.partyID[i] == Savemap.party[j].char_id) {
                    sharedMask &= ~(1 << Savemap.partyID[i]);
                    c = &Savemap.party[j];
                    active = &g_ActiveCharacters[i];
                    if (!(g_BattleState.combatant[i].status & 0x4001)) {
                        func_800A4ACC(i, D_8009D7DC);
                        exp = D_8009D7D8;
                        if (active->id != 0) {
                            exp = (u32)(exp * active->id) >> 4;
                        }
                    }
                    GivePartyMemberExp(c, exp, i);
                    g_CharacterLevelData[i].newLimitBreaks =
                        func_801B17CC(c, g_BattleWork.party[i].killCount, g_BattleWork.party[i].limitCount);
                    skills = g_BattleWork.party[i].enemySkillMateriaData ^ g_BattleWork.party[i].enemySkillMateriaData2;
                    if (skills != 0) {
                        LearnEnemySkills(c, skills);
                    }
                }
            }
        }
        GiveSharedExp(sharedMask);
    }
    CommitBattleResults(hp, mp);
    func_800BB944();
    D_80095DD4 = mode;
    if ((s16)(u16)D_80095DD4 == 4) {
        func_80022DE4();
    }
}

static void CommitBattleResults(s32 hpOverride, s32 mpOverride) {
    SavePartyMember* c;
    SavePartyMember* src;
    SavePartyMember* dst;
    u8 gil[4];
    u32 i;
    s32 slot;
    s32 j;
    s32 k;
    s32 hp;
    s32 mp;
    s32 id;
    s32 leader;

    for (i = 0; i < 4; i++) { // the save's gil field is not aligned
        gil[i] = Savemap.memory_bank_4[i + 2];
    }
    *(s32*)gil += D_8009D7DC;
    for (i = 0; i < 4; i++) {
        Savemap.memory_bank_4[i + 2] = gil[i];
    }
    for (slot = 0; slot < NUM_PARTY; slot++) {
        hp = g_BattleState.combatant[slot].curHP;
        mp = g_BattleState.combatant[slot].curMP;
        id = D_80163790[slot];
        if ((g_BattleSceneContext.reviveMask >> slot) & 1) {
            hp = hpOverride;
            mp = mpOverride;
        }
        if (hp == 7777) { // all sevens does not survive the battle
            hp = 1;
        }
        for (j = 0; j < 9; j++) {
            c = &Savemap.party[j];
            if (id == c->char_id) {
                c->curHP = hp;
                c->curMP = mp;
                c->limit_charge = g_BattleWork.party[slot].limitBar;
                c->status_flags = g_BattleState.combatant[slot].status & 0x30;
                if (g_BattleState.setupFlags & 0x10) {
                    if (c->char_id == 0) {
                        for (k = 0; k < 12; k++) {
                            if (SysGetLimitCmdId(id, k) != 0x7F) {
                                c->limit_learn |= 1 << k;
                            }
                        }
                        c->limit_level = 4;
                        c->limit_charge = 0;
                    }
                }
                break;
            }
        }
    }
    if (g_BattleData.flags & 0x40) {
        leader = D_80167938.char_id;
        for (j = 0; j < 9; j++) {
            if (leader == Savemap.party[j].char_id) {
                dst = &Savemap.party[j];
                src = &D_80167938;
                *dst = *src;
                return;
            }
        }
    }
}

static void LearnEnemySkills(SavePartyMember* c, u32 skills) {
    u32 bits;
    s32 i;
    u8 id;

    bits = skills << 8;
    for (i = 0; i < 8; i++) {
        id = c->materia_weapon[i];
        if (id != 0xFF && (g_MateriaData[id].materiaType & 0xF) == MATERIA_TYPE_ENEMY_SKILL) {
            c->materia_weapon[i] |= bits;
        }
        id = c->materia_armor[i];
        if (id != 0xFF && (g_MateriaData[id].materiaType & 0xF) == MATERIA_TYPE_ENEMY_SKILL) {
            c->materia_armor[i] |= bits;
        }
    }
}

static void GiveSharedExp(s32 mask) {
    SavePartyMember* c;
    s32 hp;
    s32 mp;
    s32 i;
    u8 id;

    for (i = 0; i < 9; i++) {
        id = Savemap.party[i].char_id;
        if (id < 9 && ((mask >> id) & 1)) {
            c = &Savemap.party[i];
            hp = c->hp_base;
            mp = c->mp_base;
            GivePartyMemberExp(c, D_8009D7D8 / 2, -1);
            if (c->curHP != 0) {
                if (hp < c->hp_base) {
                    c->curHP += c->hp_base - hp;
                }
                if (mp < c->mp_base) {
                    c->curMP += c->mp_base - mp;
                }
            }
        }
    }
}

static void ResetBattleResults(void) {
    s32 mask;
    s32 i;

    mask = 0;
    D_8009D7D8 = 0;
    D_8009D7DC = 0;
    D_8009D7E0 = 0;
    for (i = 0; i < 4; i++) {
        g_BattleItemsEarned[i].id = -1;
        g_BattleItemsEarned[i].enabled = 0;
    }
    for (i = 0; i < NUM_PARTY; i++) {
        g_CharacterLevelData[i].newLimitBreaks = 0;
        g_CharacterLevelData[i].level = 0;
    }
    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] == 0xFF) {
            mask |= 1 << i;
        }
    }
    func_80015654(mask);
}

static void LoadResultsRow(BatresRow* p, SavePartyMember* c);
static void StoreResultsRow(BatresRow* p, SavePartyMember* c);
static void InitResultsRow(BatresRow* p);
static void GiveExp(BatresRow* p);

void GivePartyMemberExp(SavePartyMember* c, s32 exp, s32 slot) {
    BatresRow row;
    s32 i;

    LoadResultsRow(&row, c);
    if (slot != -1) {
        D_80075DE4[slot] = 0;
        D_80075DE8[slot] = row.level;
    }
    InitResultsRow(&row);
    row.unk34 = exp;
    GiveExp(&row);
    if (slot != -1) {
        D_80075D14.exp[slot] = row.exp;
        ((s32*)&D_80075D14 - 4)[slot] = row.expStart;
        D_80075D14.levelExp[slot][0] = row.unk38;
        for (i = 0; i < LEN(D_80075D14.levelExp[0]) - 1; i++) {
            D_80075D14.levelExp[slot][i + 1] = row.unk3C[i];
        }
    }
    StoreResultsRow(&row, c);
}

// Load a party member's saved stats into a results row.
static void LoadResultsRow(BatresRow* p, SavePartyMember* c) {
    p->charId = c->char_id;
    p->level = c->level;
    p->baseStat[0] = c->strength;
    p->baseStat[1] = c->vitality;
    p->baseStat[2] = c->magic;
    p->baseStat[3] = c->spirit;
    p->baseStat[4] = c->dexterity;
    p->baseStat[5] = c->luck;
    p->baseStat[6] = c->hp_base;
    p->baseStat[7] = c->mp_base;
    p->expStart = c->exp;
}

static void StoreResultsRow(BatresRow* p, SavePartyMember* c) {
    c->level = p->level;
    c->strength = p->stat[0];
    c->vitality = p->stat[1];
    c->magic = p->stat[2];
    c->spirit = p->stat[3];
    c->dexterity = p->stat[4];
    c->luck = p->stat[5];
    c->hp_base = p->stat[6];
    c->mp_base = p->stat[7];
    c->exp = p->exp;
    c->exp_to_next_level = p->expLevelEnd - p->exp;
    c->level_progress_bar = 0;
    if (p->expLevelEnd != p->expLevelStart) {
        c->level_progress_bar = (p->exp - p->expLevelStart) * 61 / (p->expLevelEnd - p->expLevelStart);
    }
    if (p->level >= 99) {
        c->exp_to_next_level = 0;
        c->level_progress_bar = 61;
    }
}

static void InitResultsRow(BatresRow* p) {
    s32 i;

    p->curve = &D_80082268[p->charId * 56];
    for (i = 0; i < 8; i++) {
        if (p->baseStat[i] == 0) {
            p->baseStat[i] = 1;
        }
        p->stat[i] = p->baseStat[i];
    }
    for (i = 15; i >= 0; i--) {
        p->unk3C[i] = 0;
    }
}

static void GrowStat(BatresRow* p, s32 gauge);
static void GrowMaxHp(BatresRow* p);
static void GrowMaxMp(BatresRow* p);
static s32 CalcTotalExp(BatresRow* r, s32 level);
static void GiveExp(BatresRow* p) {
    s32 i;
    s32 g;
    s32 lv;
    u32 next;

    p->exp = p->expStart + p->unk34;
    i = 0;
    if (p->exp > 999999999) {
        p->exp = 999999999;
    }
    p->unk38 = CalcTotalExp(p, p->level - 1);
    p->expLevelStart = p->unk38;
    lv = p->level;
    while (lv < 99) {
        next = CalcTotalExp(p, lv);
        p->expLevelEnd = next;
        if (i < 16) {
            p->unk3C[i] = next;
            i++;
        }
        if (p->exp < next) {
            break;
        }
        for (g = 0; g < 6; g++) {
            GrowStat(p, g);
        }
        GrowMaxHp(p);
        GrowMaxMp(p);
        p->level++;
        p->expLevelStart = next;
        lv = p->level;
    }
}

static s32 CalcTotalExp(BatresRow* r, s32 level) {
    s32 total;
    s32 i;
    s32 m;
    s32 step;

    total = 0;
    r->tier = 0;
    if (level != 0) {
        if (level < 61) {
            r->tier = (level - 1) / 10;
        } else {
            r->tier = (level - 61) / 20 + 6;
        }
    }
    i = 1;
    if (i <= level) {
        step = D_80082484[r->curve[8]][r->tier].mul;
        m = step;
        do {
            total += (m * i) / 10;
            i++;
            m += step;
        } while (i <= level);
    }
    return total;
}

static s32 RollGrowthRank(s32 arg0) {
    s32 v;

    v = arg0 + (SysGetRandomByteFromTable() & 7) + 1;
    if (v < 0) {
        v = 0;
    } else if ((u32)v >= 12) {
        v = 11;
    }
    return v;
}

static s32 CalcStatGrowth(BatresRow* p, s32 level, s32 gauge) {
    return D_80082484[p->curve[gauge]][p->tier].mul * level / 100 + D_80082484[p->curve[gauge]][p->tier].add;
}

static s32 CalcHpGrowth(BatresRow* p, s32 level) {
    return D_80082484[p->curve[6]][p->tier].mul * level + D_80082484[p->curve[6]][p->tier].add * 40;
}

static s32 CalcMpGrowth(BatresRow* p, s32 level) {
    return D_80082484[p->curve[7]][p->tier].mul * level / 10 + D_80082484[p->curve[7]][p->tier].add * 2;
}

static void GrowStat(BatresRow* p, s32 gauge) {
    s32 v;

    v = p->stat[gauge] + D_80082460[0][RollGrowthRank(CalcStatGrowth(p, p->level + 1, gauge) - p->stat[gauge])];
    if (v >= 101) {
        v = 100;
    }
    p->stat[gauge] = v;
}

static void GrowMaxHp(BatresRow* p) {
    s32 cur;
    s32 next;
    s32 v;

    cur = CalcHpGrowth(p, p->level);
    next = CalcHpGrowth(p, p->level + 1);
    v = p->stat[6] + (next - cur) * D_80082460[1][RollGrowthRank(cur * 100 / p->stat[6] - 100)] / 100;
    if (v >= 10000) {
        v = 9999;
    }
    p->stat[6] = v;
}

static void GrowMaxMp(BatresRow* p) {
    s32 cur;
    s32 next;
    s32 v;

    cur = CalcMpGrowth(p, p->level);
    next = CalcMpGrowth(p, p->level + 1);
    v = p->stat[7] + (next - cur) * D_80082460[2][RollGrowthRank(cur * 100 / p->stat[7] - 100)] / 100;
    if (v >= 1000) {
        v = 999;
    }
    p->stat[7] = v;
}

typedef struct {
    /* 0x00 */ u8 curve[12];
    /* 0x0C */ u8 limitCmd[12];
    /* 0x18 */ u16 limitKills[2];
    /* 0x1C */ u16 limitUses[3][2];
    /* 0x28 */ u8 unk28[16];
} BatresGrowthData; // size:0x38

// BATRES.X ends at the `jr ra` of this function: its delay-slot `nop` is the first word of the
// overlay's .bss, so the file lacks it. tools/ninja/gen.py cuts batres.exe to the disk size.
s32 func_801B17CC(SavePartyMember* c, s32 kills, s32 limits) {
    s32 killCount;
    s32 learned;
    s32 charId;
    s32 level;
    s32 killMask;
    s32 useMask;
    s32 i;
    s32 j;
    u16* threshold;
    s32 useCount;
    u16 previous;

    killCount = c->kill_count;
    learned = c->limit_learn;
    charId = c->char_id;
    level = (c->limit_level - 1) & 3;
    killCount += kills;
    previous = learned;
    if (killCount > 0xFFFF) {
        killCount = 0xFFFF;
    }
    if (charId < 9) {
        killMask = 8;
        threshold = ((BatresGrowthData*)D_80082268)[charId].limitKills;
        for (i = 0; i < 2; i++) {
            if (!(learned & killMask) && threshold[i] != 0xFFFF && killCount >= threshold[i]) {
                learned |= killMask;
            }
            killMask <<= 3;
        }
    }
    if (level < 3) {
        useCount = (&c->limit_lv1_count)[level];
        useCount += limits;
        if (useCount > 0xFFFF) {
            useCount = 0xFFFF;
        }
        if (charId < 9) {
            useMask = 2;
            threshold = ((BatresGrowthData*)D_80082268)[charId].limitUses[level];
            for (j = 0; j < level; j++) {
                useMask <<= 3;
            }
            for (j = 0; j < 2; j++) {
                if (!(learned & useMask) && threshold[j] != 0xFFFF && useCount >= threshold[j]) {
                    learned |= useMask;
                }
                useMask <<= 1;
            }
        }
        (&c->limit_lv1_count)[level] = useCount;
    }
    c->kill_count = killCount;
    c->limit_learn = learned;
    return (u16)(previous ^ learned);
}
