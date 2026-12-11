//! PSYQ=3.6
// The second object of NAMEMENU.MNU: the level-up code, a copy of the code in
// src/battle/batres.c. The menu itself is namemenu.c. The two objects were
// assembled under different rules (2.34 here, 2.21 there), so each has its own
// file and first line.
#include <game.h>
#include <libetc.h>

// Growth curves are stored as a multiplier and an offset per (stat, tier).
// Same layout as StatGrowth in src/battle/batres.c.
typedef struct {
    /* 0x0 */ u8 mul;
    /* 0x1 */ s8 add;
} StatGrowth; // size:0x2

// A character's level-up work area. Gauges 0..5 are the primary stats, 6 is HP
// and 7 is MP, in SavePartyMember order. Same layout as BatresRow in
// src/battle/batres.c: this overlay carries its own copy of the level-up code.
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
} GrowthRow; // size:0x84

extern u8 D_80082268[];
extern u8 D_80082460[3][12]; // one 12-entry roll table per gauge kind
extern StatGrowth D_80082484[][8];

static void func_801D16B4(GrowthRow* p, SavePartyMember* c);
static void func_801D1738(GrowthRow* p, SavePartyMember* c);
static void func_801D1838(GrowthRow* p);
static void func_801D18B0(GrowthRow* p);
static s32 func_801D19CC(GrowthRow* r, s32 level);

// Levels a character who joins: to the average level of the other visible
// characters, moved by the character's offset, or to the level the field
// script stored when the offset has bit 0 set.
void func_801D14E8(SavePartyMember* c) {
    GrowthRow row;
    s32 level;
    s32 count;
    s32 offset;
    s32 i;
    s32 j;

    level = 0;
    count = 0;
    offset = 0;
    if (c->char_id < 9) {
        offset = D_80082268[c->char_id * 56 + 10];
    }
    for (i = 0; i < 9; i++) {
        if ((Savemap.phs_visibility_mask >> i) & 1) {
            for (j = 0; j < 9; j++) {
                if (Savemap.party[j].char_id == i) {
                    if (i != c->char_id) {
                        count++;
                        level += Savemap.party[j].level;
                    }
                    break;
                }
            }
        }
    }
    if (count == 0) {
        count = 1;
        level = c->level;
    }
    level /= count;
    if (offset & 1) {
        level = Savemap.memory_bank_1[2];
    } else {
        level += (s8)offset / 2;
    }
    if (level <= 0) {
        level = 1;
    }
    func_801D16B4(&row, c);
    if (offset & 1) {
        row.expStart = 0;
        row.level = 1;
        for (i = 7; i >= 0; i--) {
            row.baseStat[i] = 0;
        }
    }
    func_801D1838(&row);
    row.unk34 = func_801D19CC(&row, level - 1);
    func_801D18B0(&row);
    func_801D1738(&row, c);
}

// Loads a party member's saved stats into a growth row.
// Twin of LoadResultsRow in src/battle/batres.c.
static void func_801D16B4(GrowthRow* p, SavePartyMember* c) {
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

// Writes a growth row back to the party member, with the experience left to
// the next level and the level bar. Twin of StoreResultsRow.
static void func_801D1738(GrowthRow* p, SavePartyMember* c) {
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

// Picks the character's growth curve and copies the base stats to the working
// stats. Twin of InitResultsRow.
static void func_801D1838(GrowthRow* p) {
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

static void func_801D1C10(GrowthRow* p, s32 gauge);
static void func_801D1C90(GrowthRow* p);
static void func_801D1D84(GrowthRow* p);
static s32 func_801D19CC(GrowthRow* r, s32 level);

// Adds unk34 experience and levels the row up while the total reaches the
// next level. Twin of GiveExp.
static void func_801D18B0(GrowthRow* p) {
    s32 i;
    s32 g;
    s32 lv;
    u32 next;

    p->exp = p->expStart + p->unk34;
    i = 0;
    if (p->exp > 999999999) {
        p->exp = 999999999;
    }
    p->unk38 = func_801D19CC(p, p->level - 1);
    p->expLevelStart = p->unk38;
    lv = p->level;
    while (lv < 99) {
        next = func_801D19CC(p, lv);
        p->expLevelEnd = next;
        if (i < 16) {
            p->unk3C[i] = next;
            i++;
        }
        if (p->exp < next) {
            break;
        }
        for (g = 0; g < 6; g++) {
            func_801D1C10(p, g);
        }
        func_801D1C90(p);
        func_801D1D84(p);
        p->level++;
        p->expLevelStart = next;
        lv = p->level;
    }
}

// Total experience needed to finish `level`. Sets the row's tier on the way.
// Twin of CalcTotalExp.
static s32 func_801D19CC(GrowthRow* r, s32 level) {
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

// Random rank 0..11 around `arg0`, an index into a roll table.
// Twin of RollGrowthRank.
static s32 func_801D1AA0(s32 arg0) {
    s32 v;

    v = arg0 + (SysGetRandomByteFromTable() & 7) + 1;
    if (v < 0) {
        v = 0;
    } else if ((u32)v >= 12) {
        v = 11;
    }
    return v;
}

// Curve value of a primary stat at `level`. Twin of CalcStatGrowth.
static s32 func_801D1AF4(GrowthRow* p, s32 level, s32 gauge) {
    return D_80082484[p->curve[gauge]][p->tier].mul * level / 100 + D_80082484[p->curve[gauge]][p->tier].add;
}

// Curve value of max HP at `level`. Twin of CalcHpGrowth.
static s32 func_801D1B58(GrowthRow* p, s32 level) {
    return D_80082484[p->curve[6]][p->tier].mul * level + D_80082484[p->curve[6]][p->tier].add * 40;
}

// Curve value of max MP at `level`. Twin of CalcMpGrowth.
static s32 func_801D1BAC(GrowthRow* p, s32 level) {
    return D_80082484[p->curve[7]][p->tier].mul * level / 10 + D_80082484[p->curve[7]][p->tier].add * 2;
}

// Raises one primary stat for a level-up, capped at 100. Twin of GrowStat.
static void func_801D1C10(GrowthRow* p, s32 gauge) {
    s32 v;

    v = p->stat[gauge] + D_80082460[0][func_801D1AA0(func_801D1AF4(p, p->level + 1, gauge) - p->stat[gauge])];
    if (v >= 101) {
        v = 100;
    }
    p->stat[gauge] = v;
}

// Raises max HP for a level-up, capped at 9999. Twin of GrowMaxHp.
static void func_801D1C90(GrowthRow* p) {
    s32 cur;
    s32 next;
    s32 v;

    cur = func_801D1B58(p, p->level);
    next = func_801D1B58(p, p->level + 1);
    v = p->stat[6] + (next - cur) * D_80082460[1][func_801D1AA0(cur * 100 / p->stat[6] - 100)] / 100;
    if (v >= 10000) {
        v = 9999;
    }
    p->stat[6] = v;
}

// Raises max MP for a level-up, capped at 999. Twin of GrowMaxMp.
static void func_801D1D84(GrowthRow* p) {
    s32 cur;
    s32 next;
    s32 v;

    cur = func_801D1BAC(p, p->level);
    next = func_801D1BAC(p, p->level + 1);
    v = p->stat[7] + (next - cur) * D_80082460[2][func_801D1AA0(cur * 100 / p->stat[7] - 100)] / 100;
    if (v >= 1000) {
        v = 999;
    }
    p->stat[7] = v;
}
