//! PSYQ=4.0 CC1=2.7.2 UNROLL=true FORCE_ADDR=true
#include <game.h>
#include <libgte.h>
#include <psxsdk/inline_c.h>
#include "chocobo_private.h"

extern s32 D_800B75B4[NUM_CHOCOBO];

// An Akao command that a track segment plays when the camera racer reaches it.
typedef struct ChocoboTrackSound {
    /* 0x0 */ u16 opcode;
    /* 0x2 */ u16 params[6];
    /* 0xE */ u8 unkE[0x2];
} ChocoboTrackSound; // size:0x10

void ChocoboSetNodeStep(s16 node);

void func_800A500C(s16 id);

// Expanded view of the existing Chocobo record; no new global or interior-symbol aliases.
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 speed;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u8 unk8[0x2];
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC[0x4];
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u8 unk16[0x2];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ u8 unk1C[0x4];
    /* 0x20 */ s32 unk20;
    /* 0x24 */ u8 unk24[0x4];
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ u8 unk2E[0x2];
    s16 unk30;
    /* 0x32 */ s16 unk32;
    /* 0x34 */ s16 unk34;
    u8 unk36[2];
    s16 unk38;
    /* 0x3A */ s16 unk3A;
    /* 0x3C */ s16 unk3C;
    u8 unk3E[2];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    u8 unk46[2];
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ s16 unk4C;
    /* 0x4E */ s16 unk4E;
    s16 unk50;
    /* 0x52 */ s16 unk52;
    /* 0x54 */ s16 unk54;
    s16 unk56;
    /* 0x58 */ s16 unk58;
    /* 0x5A */ s16 unk5A;
    s16 unk5C;
    s16 unk5E;
    /* 0x60 */ s16 unk60;
    /* 0x62 */ s16 unk62;
    /* 0x64 */ s16 unk64;
    /* 0x66 */ s16 unk66;
    /* 0x68 */ s32 unk68;
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s16 unk70;
    /* 0x72 */ s16 unk72;
    /* 0x74 */ s16 unk74;
    /* 0x76 */ s16 unk76;
    /* 0x78 */ s16 unk78;
    /* 0x7A */ u8 unk7A[0x2];
    /* 0x7C */ s16 unk7C;
    /* 0x7E */ s16 unk7E;
    /* 0x80 */ s16 unk80;
    /* 0x82 */ s16 rank;
    /* 0x84 */ s16 unk84;
    /* 0x86 */ s16 unk86;
    /* 0x88 */ u8 unk88[0x8];
    /* 0x90 */ s16 unk90;
    /* 0x92 */ s16 unk92;
    /* 0x94 */ s16 unk94;
    /* 0x96 */ s16 unk96;
    /* 0x98 */ s16 unk98;
    /* 0x9A */ s16 unk9A;
    /* 0x9C */ s16 unk9C;
    /* 0x9E */ s16 unk9E;
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ s16 unkA2;
} ChocoboRacer;

// The base stats of the racers of each race class.
typedef struct {
    /* 0x0 */ s16 stamina;
    /* 0x2 */ s16 staminaRange;
    /* 0x4 */ s16 speed;
    /* 0x6 */ s16 speedRange;
} ChocoboClassStats; // size:0x8

extern u8* D_800B1250;
extern ChocoboClassStats D_800B12E8[];
extern u8 D_800B22C8[];
extern u8 D_800B256C[][8];

void ChocoboQueueEvent(s16 id, s16 racer);

static inline s32 ChocoboRacerAbs(s32 distance) {
    if (distance < 0) {
        return -distance;
    }
    return distance;
}

static inline ChocoboTrackSegment* ChocoboRacerSegment(s32 index) {
    return (ChocoboTrackSegment*)(index * sizeof(ChocoboTrackSegment) + (unsigned long)D_800B7500);
}

static inline s32 ChocoboRacerNextPosition(ChocoboRacer* c) {
    ChocoboTrackSegment* segment =
        (ChocoboTrackSegment*)(c->unk2 * sizeof(ChocoboTrackSegment) + (unsigned long)D_800B7500);
    s32 weight = 256 - c->unk7C;

    c->unk28 = (segment->p0.vx * c->unk7C + segment->p1.vx * weight) / 256;
    c->unk2A = (segment->p0.vy * c->unk7C + segment->p1.vy * weight) / 256;
    c->unk2C = (segment->p0.vz * c->unk7C + segment->p1.vz * weight) / 256;
    return weight;
}

void ChocoboApplyItemEffect(s32 id, s32 effect) {
    Chocobo* c = &D_800B75CC[id];

    switch (effect) {
    case 1:
        c->unk98 = D_800F5084->unk4 + 20;
        break;
    case 2:
        c->unk6C += c->unk6C * 4 / 3;
        c->unk68 = c->unk6C;
        break;
    case 3:
        c->unk98 = D_800F5084->unk4 - 20;
        break;
    case 4:
        c->unk4C = 2;
        break;
    case 5:
        c->unk9A = 0;
        break;
    case 6:
        c->unk64 = 100;
        c->unk52 = 0;
        c->unk6 = 3;
        break;
    case 7:
        c->unk9C = -1;
        break;
    case 8:
        c->unk6C /= 2;
        c->unk68 = c->unk6C;
        break;
    case 9:
        c->unk86 &= 2;
        break;
    case 10:
        c->unk86 &= 1;
        break;
    case 11:
        c->unkA0 = -1;
        if (rand() & 1) {
            c->unk6C /= 2;
        }
        break;
    case 12:
        c->unkA2 = -1;
        break;
    case 13:
        c->unk52 = 3;
        break;
    }
}

void func_800A34A8(void) {
    VECTOR dir;
    s32 names[43];
    SVECTOR pos;
    SVECTOR next;
    ChocoboRacer* c;
    ChocoboModel* model;
    s16 i;
    s32 j;
    s32 k;
    u8* name;
    s32 w;

    for (i = 0; i < NUM_CHOCOBO; i++) {
        c = &((ChocoboRacer*)D_800B75CC)[i];
        c->unk7C = i * 224 / 6 + 16;
    }
    for (i = 0; i < 40; i++) {
        s32 from;
        s32 to;
        s32 tmp;
        from = rand() % NUM_CHOCOBO;
        to = rand() % NUM_CHOCOBO;
        tmp = ((ChocoboRacer*)D_800B75CC)[from].unk7C;
        ((ChocoboRacer*)D_800B75CC)[from].unk7C = ((ChocoboRacer*)D_800B75CC)[to].unk7C;
        ((ChocoboRacer*)D_800B75CC)[to].unk7C = tmp;
    }
    for (i = 0; i < NUM_CHOCOBO; i++) {
        c = &((ChocoboRacer*)D_800B75CC)[i];
        if (D_800B7A48 && i == 0) {
            c->unk58 = Savemap.memory_bank_3[10] + (Savemap.memory_bank_3[11] << 8);
            c->unk56 = Savemap.memory_bank_3[12] + (Savemap.memory_bank_3[13] << 8);
            c->unk5E = Savemap.memory_bank_3[14];
            c->unk62 = Savemap.memory_bank_3[15];
            c->unk6 = rand() % 4;
            c->unk68 = c->unk6C = Savemap.memory_bank_3[26] + (Savemap.memory_bank_3[27] << 8);
            c->unk60 = 1;
            c->unk4C = Savemap.memory_bank_3[18];
            c->unk5C = c->unk64 / 10;
            switch (Savemap.memory_bank_3[17]) {
            case 3:
            case 4:
                c->unk86 = 0;
                break;
            case 1:
                c->unk86 = 1;
                break;
            case 2:
                c->unk86 = 2;
                break;
            default:
                c->unk86 = 3;
                break;
            }
            c->unk64 = Savemap.memory_bank_3[16];
        } else {
            // The do-while wrapper preserves the target register allocation.
            do {
                c->unk58 = D_800B12E8[Savemap.memory_bank_3[23]].stamina +
                           rand() % D_800B12E8[Savemap.memory_bank_3[23]].staminaRange;
                c->unk56 = D_800B12E8[Savemap.memory_bank_3[23]].speed +
                           rand() % D_800B12E8[Savemap.memory_bank_3[23]].speedRange;
                c->unk5E = 50;
                c->unk62 = 100;
                c->unk6 = rand() % 4;
                c->unk68 = c->unk6C = D_800B12E8[Savemap.memory_bank_3[23]].stamina + rand() % 300;
                c->unk60 = 1;
                c->unk4C = (rand() & 7) == 0 ? 2 : 0;
                c->unk86 = 3;
                c->unk5C = c->unk64 / 10;
                c->unk64 = (rand() & 1) * 50 + 50;
            } while (0);
        }
        if (c->unk64 < 40) {
            c->unk52 = 3;
            c->unk66 = (40 - c->unk64) / 10;
        } else if (c->unk64 < 60) {
            c->unk52 = 2;
            c->unk66 = (60 - c->unk64) / 5;
        } else if (c->unk64 < 80) {
            c->unk52 = 1;
            c->unk66 = (80 - c->unk64) / 5;
        } else {
            c->unk52 = 0;
            c->unk66 = (110 - c->unk64) / 5;
        }
        c->unk5C = c->unk64 / 8;
        c->unk98 = D_800F5084->unk4;
        c->rank = i;
        c->speed = c->unk56 / 2;
        c->unk84 = 0;
        c->unkA0 = 0;
        c->unk9E = 0;
        c->unk9C = 0;
        c->unkA2 = 0;
        w = 0x100 - c->unk7C;
        c->unk96 = c->unk7C;
        c->unk4E = c->unk56;
        c->unk0 = 10;
        c->unk2 = 11;
        c->unk9A = -1;
        c->unk10 = (D_800B7500[c->unk0].p0.vx * c->unk7C + D_800B7500[c->unk0].p1.vx * w) / 256;
        c->unk12 = (D_800B7500[c->unk0].p0.vy * c->unk7C + D_800B7500[c->unk0].p1.vy * w) / 256;
        c->unk14 = (D_800B7500[c->unk0].p0.vz * c->unk7C + D_800B7500[c->unk0].p1.vz * w) / 256;
        c->unk40 = c->unk10;
        c->unk42 = c->unk12;
        c->unk44 = c->unk14;
        c->unk28 = (D_800B7500[c->unk2].p0.vx * c->unk7C + D_800B7500[c->unk2].p1.vx * w) / 256;
        c->unk2A = (D_800B7500[c->unk2].p0.vy * c->unk7C + D_800B7500[c->unk2].p1.vy * w) / 256;
        c->unk2C = (D_800B7500[c->unk2].p0.vz * c->unk7C + D_800B7500[c->unk2].p1.vz * w) / 256;
        c->unk30 = 0;
        c->unk32 = 0;
        c->unk34 = 0;
        c->unk38 = 0;
        c->unk3A = 0;
        c->unk3C = 0;
        c->unk32 = ChocoboCalcAngleToPoint(&D_800B7500[10].p0, &D_800B7500[11].p0);
        c->unk70 = 0;
        c->unk72 = 0;
        c->unk7E = 0;
        c->unk80 = 0;
        c->unk76 = c->speed / D_800F5050;
        dir.vx = c->unk28 - c->unk10;
        dir.vy = c->unk2A - c->unk12;
        dir.vz = c->unk2C - c->unk14;
        VectorNormal(&dir, &dir);
        c->unk32 = c->unk3A = ChocoboCalcAngle(dir.vx, dir.vz);
    }
    if (Savemap.memory_bank_3[22]) {
        pos = *(SVECTOR*)&((ChocoboRacer*)D_800B75CC)[1].unk10;
        next = *(SVECTOR*)&((ChocoboRacer*)D_800B75CC)[1].unk28;
        ((ChocoboRacer*)D_800B75CC)[1] = ((ChocoboRacer*)D_800B75CC)[0];
        *(SVECTOR*)&((ChocoboRacer*)D_800B75CC)[1].unk10 = pos;
        *(SVECTOR*)&((ChocoboRacer*)D_800B75CC)[1].unk40 = pos;
        *(SVECTOR*)&((ChocoboRacer*)D_800B75CC)[1].unk28 = next;
        ((ChocoboRacer*)D_800B75CC)[1].unk6C += ((ChocoboRacer*)D_800B75CC)[1].unk6C / 4;
        ((ChocoboRacer*)D_800B75CC)[1].unk68 += ((ChocoboRacer*)D_800B75CC)[1].unk68 / 4;
        ((ChocoboRacer*)D_800B75CC)[1].unk56 += ((ChocoboRacer*)D_800B75CC)[1].unk56 / 10;
        ((ChocoboRacer*)D_800B75CC)[1].unk58 += ((ChocoboRacer*)D_800B75CC)[1].unk58 / 10;
        ((ChocoboRacer*)D_800B75CC)[1].unk5E = 100;
        ((ChocoboRacer*)D_800B75CC)[1].unk64 = 100;
        // Retain the target dead store before unk90 becomes 9.
        ((ChocoboRacer*)D_800B75CC)[1].unk90 = 2;
        ((ChocoboRacer*)D_800B75CC)[1].unk6 = 3;
        ((ChocoboRacer*)D_800B75CC)[1].unk86 = 0;
        ((ChocoboRacer*)D_800B75CC)[1].unk90 = 9;
        ((ChocoboRacer*)D_800B75CC)[1].unk92 = 1;
    }
    for (j = 0; j < 43; j++) {
        names[j] = j;
    }
    for (j = 0; j < 200; j++) {
        s32 from;
        s32 to;
        s32 tmp;
        from = rand() % 43;
        to = rand() % 43;
        tmp = names[from];
        names[from] = names[to];
        names[to] = tmp;
    }
    for (i = 0; i < NUM_CHOCOBO; i++) {
        if (Savemap.memory_bank_3[22] && i == 1) {
            for (k = 0; k < 7; k++) {
                ((ChocoboRacer*)D_800B75CC)[i].unk88[k] = D_800B22C8[k];
            }
        } else {
            name = D_800B256C[names[i]];
            for (k = 0; k < 6; k++) {
                ((ChocoboRacer*)D_800B75CC)[i].unk88[k] = *name++;
            }
            ((ChocoboRacer*)D_800B75CC)[i].unk88[6] = 0xFF;
            if (D_800B7A48 && i != 0) {
                ChocoboApplyItemEffect(i, 0);
                ChocoboApplyItemEffect(i, 0);
            }
        }
    }
    if (D_800B7A48) {
        ((ChocoboRacer*)D_800B75CC)[0].unk88[6] = 0xFF;
        *(u32*)&((ChocoboRacer*)D_800B75CC)[0].unk88[0] = *(u32*)&Savemap.memory_bank_3[0];
        *(u16*)&((ChocoboRacer*)D_800B75CC)[0].unk88[4] = *(u16*)&Savemap.memory_bank_3[4];
    }
    for (i = 0; i < NUM_CHOCOBO; i++) {
        c = &((ChocoboRacer*)D_800B75CC)[i];
        model = &D_800B1254.unk0->models[c->unk90];
        if (Savemap.memory_bank_3[22] && i == 1) {
            continue;
        }
        if (D_800B7A48 && i == 0) {
            continue;
        }
        switch (c->unk6) {
        case 0:
            D_800B1250[0] = 0;
            D_800B1250[1] = 0;
            D_800B1250[2] = 0;
            D_800B1250[3] = 0;
            D_800B1250[4] = 0;
            D_800B1250[5] = 0;
            D_800B1250[6] = 1;
            break;
        case 1:
            D_800B1250[0] = 0x40;
            D_800B1250[1] = 0;
            D_800B1250[2] = 0x40;
            D_800B1250[3] = 0;
            D_800B1250[4] = 0;
            D_800B1250[5] = 0;
            D_800B1250[6] = 1;
            break;
        case 2:
            D_800B1250[0] = 0x40;
            D_800B1250[1] = 0;
            D_800B1250[2] = 0x10;
            D_800B1250[3] = 0;
            D_800B1250[4] = 0;
            D_800B1250[5] = 0;
            D_800B1250[6] = 1;
            break;
        case 3:
            D_800B1250[0] = 0;
            D_800B1250[1] = 0;
            D_800B1250[2] = 0x10;
            D_800B1250[3] = 0;
            D_800B1250[4] = 0x40;
            D_800B1250[5] = 0;
            D_800B1250[6] = 1;
            break;
        }
        D_800B66CC.index = 0;
        ChocoboModelApplyPartRotation(model, D_800B1250);
        D_800B66CC.index = 1;
        ChocoboModelApplyPartRotation(model, D_800B1250);
    }
}

void ChocoboUpdateRanking(void) {
    s32 keys[NUM_CHOCOBO];
    s32 ids[NUM_CHOCOBO];
    s32 i;
    s32 j;
    s32 tmp;
    Chocobo* c;

    for (i = 0; i < NUM_CHOCOBO; i++) {
        c = &D_800B75CC[i];
        keys[i] = c->unk0;
        ids[i] = i;
    }
    for (i = 0; i < NUM_CHOCOBO; i++) {
        for (j = i; j < NUM_CHOCOBO; j++) {
            if (keys[i] < keys[j]) {
                tmp = keys[i];
                keys[i] = keys[j];
                keys[j] = tmp;
                tmp = ids[i];
                ids[i] = ids[j];
                ids[j] = tmp;
            }
        }
    }
    for (i = 0; i < NUM_CHOCOBO; i++) {
        D_800B75CC[ids[i]].rank = i;
    }
    D_800B733C = ids[NUM_CHOCOBO - 1];
    for (i = 0; i < NUM_CHOCOBO; i++) {
        ChocoboUpdateRacer(i);
    }
    if (D_800B7A48) {
        func_800A6E50(1);
    } else {
        func_800A6E50(0);
    }
}

void ChocoboUpdateRacer(s32 id) {
    s16 sxy[2];
    VECTOR dir;
    s32 flag;
    s32 otz;
    ChocoboModels* models;
    ChocoboModel* model;
    ChocoboModelAnim* anims;
    Chocobo* c;
    Chocobo* other;
    s32 i;
    s32 dist;
    s32 push;
    s32 pushOther;
    s32 volume;
    s32 angle;
    s16 self; // the racer's id; the target keeps it as 16 bits on the stack

    self = id;
    c = &D_800B75CC[self];
    if (!D_800B7A64) {
        c->unk80 = 3;
        c->unk76 = 0x100;
        c->speed = 10;
    } else if (c->speed) {
        func_800A500C(self);
        c->unk76 = c->speed / D_800F5050;
    } else {
        D_800F5048++;
        if (Savemap.memory_bank_3[22] && c->unk92 == 1) {
            switch (c->unk70) {
            case 1:
                c->unk80 = 2;
                break;
            case 2:
                c->unk80 = 3;
                break;
            default:
                c->unk80 = 4;
                break;
            }
        } else {
            switch (c->unk70) {
            case 1:
                c->unk80 = 2;
                break;
            case 6:
                c->unk80 = 4;
                break;
            default:
                c->unk80 = 3;
                break;
            }
        }
        c->unk76 = 0x100;
    }
    c->unk72 += c->unk76;
    c->unk74 += c->unk76;
    model = &D_800B1254.unk0->models[c->unk92];
    anims = (ChocoboModelAnim*)(model->data + model->animOffset);
    if ((c->unk72 >> 8) >= anims[c->unk80].nValues) {
        if (c->unk78 != c->unk80) {
            c->unk78 = c->unk80;
            c->unk72 = 0;
        } else {
            c->unk72 &= 0xFF;
        }
    }
    for (i = 0; i < NUM_CHOCOBO; i++) {
        if (i == self) {
            continue;
        }
        other = &D_800B75CC[i];
        dist = c->unk10 - other->unk10;
        dist = SquareRoot0(dist * dist + (c->unk14 - other->unk14) * (c->unk14 - other->unk14));
        if (dist < 150) {
            if (other->unk7E) {
                other->speed = c->speed;
                c->speed = 10;
            }
            if (!other->speed) {
                continue;
            }
            if (!c->speed) {
                continue;
            }
            dir.vx = c->unk10 - other->unk10;
            dir.vy = 0;
            dir.vz = c->unk14 - other->unk14;
            push = 0x80000 / other->speed;
            VectorNormal(&dir, &dir);
            pushOther = 0x80000 / c->speed;
            angle = (s16)ChocoboCalcAngle(dir.vx, dir.vz);
            if (c->unk92 == 0 && c->unk94 < 0) {
                c->unk94 = 30;
                volume = 0x7F - (D_800B75B4[self] >> 5);
                g_AkaoCmd.opcode = 0xA3;
                g_AkaoCmd.params[0] = volume;
                AkaoExec();
                g_AkaoCmd.opcode = 0x2B;
                g_AkaoCmd.params[0] = c->unk7C / 2;
                g_AkaoCmd.params[1] = (rand() & 1) + 0x114;
                AkaoExec();
            }
            if (push) {
                c->unk10 += rsin(angle) / push;
                c->unk14 += -rcos(angle) / push;
                c->speed -= c->speed / 8;
                if (c->speed < 100) {
                    c->speed = 100;
                }
            }
            if (pushOther) {
                other->unk10 -= rsin(angle) / pushOther;
                other->unk14 -= -rcos(angle) / pushOther;
            }
        }
        if (c->unk4C == 2 && dist < 170) {
            rand();
        }
    }
    gte_ldv0(&c->unk10);
    gte_rtps();
    D_800B7564[self] = 0;
    gte_stflg(&flag);
    if (flag < 0) {
        return;
    }
    gte_stsxy(sxy);
    gte_stszotz(&otz);
    if (otz >= 2200) {
        return;
    }
    if (sxy[0] <= -20 || sxy[0] >= 350) {
        return;
    }
    if (sxy[1] <= 0 || sxy[1] >= 300) {
        return;
    }
    D_800B1254.unk0->models[c->unk90].g = D_800B1254.unk0->models[c->unk92].g = -(c->unk32 >> 4);
    models = D_800B1254.unk0;
    models->models[c->unk90].x = models->models[c->unk92].x = c->unk10;
    models->models[c->unk90].y = models->models[c->unk92].y = c->unk12;
    models->models[c->unk90].z = models->models[c->unk92].z = c->unk14;
    D_800B7564[self] = -1;
    D_800B75B4[self] = otz;
}

void func_800A500C(s16 id) {
    VECTOR edge;
    VECTOR offset;
    VECTOR normal;
    VECTOR direction;
    VECTOR ahead;
    ChocoboRacer* c;
    Chocobo* other;
    ChocoboTrackSegment* segment;
    ChocoboTrackSegment* aheadSegment;
    s32 end;
    s32 next;
    s32 leaderSpeed;
    s32 leaderRequest;
    s32 baseSpeed;
    s32 requestedSpeed;
    s8 event;
    s32 x;
    s32 self;
    s32 racerOffset;
    s32 weight;
    s32 backWeight;
    s32 speed;
    s32 i;

    c = (ChocoboRacer*)&D_800B75CC[(s16)id];
    if (c->unk7E) {
        c->speed -= (c->unk70 + 1) * 80 + c->speed / 64;
        if (c->speed < 100) {
            c->speed = 0;
        } else {
            c->unk80 = 0;
            c->unk48 = 0;
            if (c->unk4C == 2) {
                c->unk72 = 0;
                c->unk80 = 1;
                c->speed -= 50;
            }
        }
    }
    speed = c->speed;
    segment = &D_800B7500[c->unk2];
    edge.vx = segment->p1.vx - segment->p0.vx;
    edge.vy = 0;
    edge.vz = segment->p1.vz - segment->p0.vz;
    offset.vx = c->unk10 - segment->p0.vx;
    offset.vy = 0;
    offset.vz = c->unk14 - segment->p0.vz;
    OuterProduct12(&edge, &offset, &edge);
    if (edge.vy >= 0) {
        c->unk84 = 0;
        end = c->unk0 + 20;
        for (i = c->unk0 - 5; i < end; i++) {
            next = (i + D_800B74FC) % D_800B74FC;
            segment = &D_800B7500[next];
            edge.vx = segment->p1.vx - segment->p0.vx;
            edge.vy = 0;
            edge.vz = segment->p1.vz - segment->p0.vz;
            offset.vx = c->unk10 - segment->p0.vx;
            offset.vy = 0;
            offset.vz = c->unk14 - segment->p0.vz;
            OuterProduct12(&edge, &offset, &edge);
            if (edge.vy < 0) {
                break;
            }
        }
        c->unk0 = c->unk2;
        c->unk2 = (s16)(next + D_800B74FC) % D_800B74FC;
        if ((s16)id != 0 || !D_800B7A48 || c->unk60) {
            if (rand() < 5000) {
                switch (c->unk6) {
                case 3:
                    if (c->unk98 < c->unk0) {
                        c->unk7C = (c->unk7C * 7 + c->unk96) / 8;
                    }
                    // The third strategy falls through to the leader check.
                case 0:
                    for (i = 0; i < NUM_CHOCOBO; i++) {
                        if (!D_800B75CC[i].rank) {
                            break;
                        }
                    }
                    if (i != (s16)id) {
                        if (D_800B75CC[i].rank - c->rank < 31) {
                            leaderSpeed = c->unk56;
                            leaderRequest = c->unk4E;
                            if (leaderSpeed * 5 / 4 < leaderRequest) {
                                c->unk5A = -5;
                            } else if (leaderRequest < leaderSpeed) {
                                c->unk5A = 3;
                            } else {
                                c->unk5A = 0;
                            }
                        } else {
                            c->unk5A = 10;
                        }
                    }
                    break;
                case 1:
                    if (D_800B733C == (s16)id) {
                        if (!c->unk48) {
                            c->unk48 = rand() & 0x28;
                        }
                    } else {
                        baseSpeed = c->unk56;
                        requestedSpeed = c->unk4E;
                        if (baseSpeed * 5 / 4 < requestedSpeed) {
                            c->unk5A = -5;
                        } else if (requestedSpeed < baseSpeed * 9 / 10) {
                            c->unk5A = 3;
                        } else {
                            c->unk5A = 0;
                        }
                    }
                    break;
                case 2:
                    if (c->unk6C / 3 < c->unk68) {
                        c->unk5A = 20;
                        if (c->unk98 > c->unk0 && c->unk9A) {
                            c->unk48 = 10;
                        }
                    } else {
                        if (c->unk56 * 10 / 9 < c->unk4E) {
                            c->unk5A = -10;
                        } else {
                            c->unk5A = 2;
                        }
                    }
                    break;
                }
                if (c->unk98 < c->unk0 && c->unk6 != 2) {
                    if (c->unk9A) {
                        c->unk48 = 50;
                    }
                    if (c->unk48) {
                        D_800F5044 = -1;
                    }
                    c->unk7C = (c->unk7C * 7 + c->unk96) / 8;
                }
            }
            c->unk4A = (c->unk4A + c->unk7C) / 2;
        } else {
            if (c->unk98 < c->unk0 && c->unk48) {
                D_800F5044 = -1;
            }
            if (c->unk68 > 0 && !c->unk7E) {
                if (D_800B7534 & 0x80) {
                    c->unk5A = 2;
                }
                if (D_800B7534 & 0x40) {
                    c->unk5A = -2;
                }
                if ((D_800B7534 & 0x20) && c->unk68 > 0) {
                    c->unk48 = 2;
                }
            }
        }
        if ((rand() & 0x3F) < c->unk62 && !c->unk48) {
            c->unk4E += c->unk4E * c->unk5A / 100;
            i = c->unk56 * 5 / 4;
            if (i < c->unk4E) {
                c->unk4E = i;
            }
            if (c->unk68 < 0) {
                c->unk4E = c->unk56;
            }
            if (c->unk4E > c->unk56) {
                c->unk68 -= (c->unk4E - c->unk56) / 128;
            }
            if (c->unk5A > 0) {
                c->unk5A--;
            } else if (c->unk5A < 0) {
                c->unk5A++;
            }
        }
        if (c->unk48) {
            c->unk48--;
            if (c->unk48 < 0) {
                c->unk48 = 0;
            }
            c->unk68 -= c->unk6C / 300;
            if (c->unk68 <= 0) {
                c->unk48 = 0;
                c->unk68 = 0;
            }
            if (!c->unk48) {
                c->unk80 = 0;
            } else {
                c->unk80 = 1;
            }
            if (c->unkA0 && D_800F5040 < 150) {
                c->unk54 = 5500;
            } else {
                c->unk54 = c->unk58;
            }
        } else if (c->unkA2) {
            c->unk54 = c->unk56;
        } else {
            c->unk54 += (c->unk4E - c->unk54) * c->unk5E / 100;
        }
        if (c->rank >= 2 && c->unk4C == 1) {
            c->unk54 = c->unk54 * 9 / 10;
        }
        if (!c->unk60 && D_800B7A48) {
            if ((rand() & 0x3F) < c->unk62) {
                if (D_800B7534 & 0x8000) {
                    c->unk7C += c->unk66 + c->unk62 / 32;
                }
                if (D_800B7534 & 0x2000) {
                    c->unk7C -= c->unk66 + c->unk62 / 32;
                }
            }
            if ((u16)D_800B7534) {
                if (c->unk62 < (rand() & 0x1F)) {
                    i = 25 - c->unk62 / 2;
                    c->unk7C += ((rand() & 3) - 1) * i;
                    if (c->unk68 > 0 && !(rand() & 7)) {
                        c->unk68 -= c->unk6C / 500;
                        if (c->unk4C == 2) {
                            c->unk48 = 10;
                        } else {
                            c->speed -= c->speed / 4;
                        }
                    }
                }
            }
        } else {
            i = *((u8*)*(u8**)D_800F5084->unk34 + c->unk0 * 8 + c->unk52);
            i -= c->unk7C;
            if (i < 0) {
                if (c->unk66 < -i) {
                    i = c->unk50 - c->unk66;
                }
            } else {
                if (c->unk66 < i) {
                    i = c->unk66 + c->unk50;
                }
            }
            end = 0;
            self = (s16)id;
            racerOffset = 0;
            for (;;) {
                if (end != self) {
                    other = (Chocobo*)((u8*)D_800B75CC + racerOffset);
                    next = c->unk0 - other->unk0;
                    if (ChocoboRacerAbs(next) < 20) {
                        next = c->unk7C - other->unk7C;
                        if ((ChocoboRacerAbs(next) < 16 && !(rand() & 0x1F)) || c->unk7E) {
                            i += ((rand() & 7) - 3) * 16;
                        }
                    }
                }
                end++;
                racerOffset += sizeof(Chocobo);
                if (end >= NUM_CHOCOBO) {
                    break;
                }
            }
            c->unk7C += i;
        }
        if (!c->unk7E) {
            c->speed = c->unk54 + *((s8*)*(s8**)D_800F5084->unk34 + c->unk0 * 8 + c->unk52 + 4) * c->unk54 / 1024;
            if (c->unk68 < 6) {
                c->speed -= c->speed / 4;
                c->unk80 = 5;
            } else if (D_800B733C == (s16)id) {
                c->speed += c->speed / 8;
            }
        }
        if (!c->unk48 && c->rank < 3) {
            if (c->unk6 != 2) {
                if (c->unk0 < c->unk98) {
                    c->speed -= c->speed / (c->rank + 7);
                }
            } else if (c->unk0 < c->unk98) {
                c->speed -= c->speed / (c->rank + 8);
            }
        }
        i = c->unk86 & D_800B7500[c->unk0].unk13;
        if (i) {
            c->speed -= c->speed * i / 4;
        }
        if (c->unk7C > 216) {
            c->unk7C = 216;
        } else if (c->unk7C < 48) {
            c->unk7C = 48;
        }
        weight = ChocoboRacerNextPosition(c);
        aheadSegment = ChocoboRacerSegment((c->unk2 + 1) % D_800B74FC);
        ahead.vx = (aheadSegment->p0.vx * c->unk7C + aheadSegment->p1.vx * weight) / 256;
        ahead.vy = (aheadSegment->p0.vy * c->unk7C + aheadSegment->p1.vy * weight) / 256;
        ahead.vz = (aheadSegment->p0.vz * c->unk7C + aheadSegment->p1.vz * weight) / 256;
        direction.vx = ahead.vx - c->unk10;
        direction.vy = 0;
        direction.vz = ahead.vz - c->unk14;
        VectorNormal(&direction, &direction);
        c->unk3A = ChocoboCalcAngle(direction.vx, direction.vz);
        event = D_800B7500[c->unk0].unk10;
        if (event) {
            ChocoboQueueEvent(event, id);
            D_800B7500[c->unk0 - 1].unk10 = 0;
            D_800B7500[c->unk0].unk10 = 0;
            D_800B7500[c->unk0 + 1].unk10 = 0;
        }
        if (D_800B7500[c->unk0].p1.pad) {
            ChocoboSetNodeStep(D_800B7500[c->unk0].p1.pad);
        }
    } else {
        c->unk84++;
        backWeight = 256 - c->unk7C;
        if (c->unk84 >= 16 && D_800B7A64 && !c->unk7E) {
            c->unk0 += 2;
            c->unk2 += 2;
            c->unk10 = (D_800B7500[c->unk0].p0.vx * c->unk7C + D_800B7500[c->unk0].p1.vx * backWeight) / 256;
            c->unk12 = (D_800B7500[c->unk0].p0.vy * c->unk7C + D_800B7500[c->unk0].p1.vy * backWeight) / 256;
            c->unk14 = (D_800B7500[c->unk0].p0.vz * c->unk7C + D_800B7500[c->unk0].p1.vz * backWeight) / 256;
            c->unk28 = (D_800B7500[c->unk2].p0.vx * c->unk7C + D_800B7500[c->unk2].p1.vx * backWeight) / 256;
            c->unk2A = (D_800B7500[c->unk2].p0.vy * c->unk7C + D_800B7500[c->unk2].p1.vy * backWeight) / 256;
            c->unk2C = (D_800B7500[c->unk2].p0.vz * c->unk7C + D_800B7500[c->unk2].p1.vz * backWeight) / 256;
            c->unk84 = 0;
            c->speed = c->unk54 = c->unk4E = c->unk56;
            direction.vx = c->unk28 - c->unk10;
            direction.vy = 0;
            direction.vz = c->unk2C - c->unk14;
            VectorNormal(&direction, &direction);
            c->unk3A = ChocoboCalcAngle(direction.vx, direction.vz);
            c->unk32 = c->unk3A;
        }
    }
    if (D_800B74FC - 10 < c->unk0 && !c->unk7E) {
        c->unk7E = -1;
        c->unk28 = c->unk40;
        c->unk2A = c->unk42;
        c->unk2C = c->unk44;
        i = 1;
        if (D_800B75CC[0].unk70 >= i) {
            i = D_800B75CC[0].unk70 + 1;
        }
        if (D_800B75CC[1].unk70 >= i) {
            i = D_800B75CC[1].unk70 + 1;
        }
        if (D_800B75CC[2].unk70 >= i) {
            i = D_800B75CC[2].unk70 + 1;
        }
        if (D_800B75CC[3].unk70 >= i) {
            i = D_800B75CC[3].unk70 + 1;
        }
        if (D_800B75CC[4].unk70 >= i) {
            i = D_800B75CC[4].unk70 + 1;
        }
        if (D_800B75CC[5].unk70 >= i) {
            i = D_800B75CC[5].unk70 + 1;
        }
        c->unk70 = i;
        if (i == 1) {
            D_800B7594 = (s16)id;
            if (!D_800B7A48) {
                g_AkaoCmd.opcode = 0x10;
                g_AkaoCmd.params[0] = (u_long)&D_80077F64[1][0xC00];
                AkaoExec();
            }
        }
        if (i == 2) {
            D_800B7478 = -1;
        }
        if (D_800B7A48 && (s16)id == 0) {
            if (D_800B75CC[0].unk70 == 1) {
                g_AkaoCmd.params[0] = (u_long)&D_80077F64[1][0xC00];
            } else {
                g_AkaoCmd.params[0] = (u_long)&D_80077F64[1][0x1400];
            }
            g_AkaoCmd.opcode = 0x10;
            AkaoExec();
        }
    }
    if (c->unk32 - c->unk3A > 3000) {
        c->unk32 -= 4096;
    }
    if (c->unk32 - c->unk3A < -3000) {
        c->unk32 += 4096;
    }
    c->unk32 = (c->unk32 * 3 + c->unk3A) / 4;
    if (speed) {
        c->unk18 += rsin(c->unk32) * speed / 64;
        c->unk20 += -rcos(c->unk32) * speed / 64;
        c->unk10 += c->unk18 / 4096;
        c->unk14 += c->unk20 / 4096;
        c->unk18 &= 0x80000FFF;
        c->unk20 &= 0x80000FFF;
    }
    edge.vx = D_800B7500[c->unk2].p1.vx - D_800B7500[c->unk2].p0.vx;
    edge.vy = D_800B7500[c->unk2].p1.vy - D_800B7500[c->unk2].p0.vy;
    edge.vz = D_800B7500[c->unk2].p1.vz - D_800B7500[c->unk2].p0.vz;
    offset.vx = D_800B7500[c->unk2].p0.vx - D_800B7500[c->unk0].p0.vx;
    offset.vy = D_800B7500[c->unk2].p0.vy - D_800B7500[c->unk0].p0.vy;
    offset.vz = D_800B7500[c->unk2].p0.vz - D_800B7500[c->unk0].p0.vz;
    OuterProduct12(&offset, &edge, &normal);
    if (normal.vy) {
        x = (D_800B7500[c->unk0].p0.vx - c->unk10) * normal.vx;
        next = c->unk0;
        i = (x + (D_800B7500[next].p0.vz - c->unk14) * normal.vz + normal.vy * D_800B7500[next].p0.vy) / normal.vy;
    } else {
        i = c->unk12;
    }
    c->unk12 = (c->unkA + i) / 2;
    c->unkA = c->unk12;
}

void ChocoboSelectRacer(s32 id) {
    VECTOR dir;
    Chocobo* c;
    s32 w;

    if (D_800F5088 != id) {
        D_800F5088 = id;
        c = &D_800B75CC[6];
        *c = D_800B75CC[id];
        c->unk7C = 0x7F;
        w = 0x81;
        c->unk10 = (D_800B7500[c->unk0].p0.vx * c->unk7C + D_800B7500[c->unk0].p1.vx * w) / 256;
        c->unk12 = (D_800B7500[c->unk0].p0.vy * c->unk7C + D_800B7500[c->unk0].p1.vy * w) / 256;
        c->unk14 = (D_800B7500[c->unk0].p0.vz * c->unk7C + D_800B7500[c->unk0].p1.vz * w) / 256;
        c->unk28 = (D_800B7500[c->unk2].p0.vx * c->unk7C + D_800B7500[c->unk2].p1.vx * w) / 256;
        c->unk2A = (D_800B7500[c->unk2].p0.vy * c->unk7C + D_800B7500[c->unk2].p1.vy * w) / 256;
        c->unk2C = (D_800B7500[c->unk2].p0.vz * c->unk7C + D_800B7500[c->unk2].p1.vz * w) / 256;
        dir.vx = c->unk28 - c->unk10;
        dir.vy = 0;
        dir.vz = c->unk2C - c->unk14;
        VectorNormal(&dir, &dir);
        c->unk3A = ChocoboCalcAngle(dir.vx, dir.vz);
    }
}

void ChocoboSelectRacerAtSegment(s32 chocoboId, s32 speed, s32 seg) {
    VECTOR dir;
    Chocobo* c;
    s32 next;
    s32 w;

    D_800F5088 = chocoboId;
    c = &D_800B75CC[NUM_CHOCOBO];
    *c = D_800B75CC[chocoboId];
    next = (seg + 1 + D_800B74FC) % D_800B74FC;
    c->unk7C = 0x7F;
    w = 0x81;
    c->unk0 = seg;
    c->speed = speed;
    c->unk2 = next;
    c->unk10 = (D_800B7500[seg].p0.vx * c->unk7C + D_800B7500[seg].p1.vx * w) / 256;
    c->unk12 = (D_800B7500[seg].p0.vy * c->unk7C + D_800B7500[seg].p1.vy * w) / 256;
    c->unk14 = (D_800B7500[seg].p0.vz * c->unk7C + D_800B7500[seg].p1.vz * w) / 256;
    c->unk28 = (D_800B7500[next].p0.vx * c->unk7C + D_800B7500[next].p1.vx * w) / 256;
    c->unk2A = (D_800B7500[next].p0.vy * c->unk7C + D_800B7500[next].p1.vy * w) / 256;
    c->unk2C = (D_800B7500[next].p0.vz * c->unk7C + D_800B7500[next].p1.vz * w) / 256;
    dir.vx = c->unk28 - c->unk10;
    dir.vy = 0;
    dir.vz = c->unk2C - c->unk14;
    VectorNormal(&dir, &dir);
    c->unk3A = ChocoboCalcAngle(dir.vx, dir.vz);
}

void func_800A6E50(s32 arg0) {
    VECTOR a;
    VECTOR b;
    VECTOR n;
    VECTOR dir;
    VECTOR pos;
    Chocobo* c;
    Chocobo* r;
    ChocoboTrackSegment* seg;
    ChocoboTrackSegment* segments;
    ChocoboTrackSegment* currentSegment;
    ChocoboTrackSegment* nextSegment;
    ChocoboTrack* track;
    s32 id;
    s32 i;
    s32 end;
    s32 cur;
    u16 speed;
    s32 h;
    s32 w;
    s32 nodeIndex;

    c = &D_800B75CC[NUM_CHOCOBO];
    seg = &D_800B7500[c->unk2];
    a.vx = seg->p1.vx - seg->p0.vx;
    a.vy = 0;
    a.vz = seg->p1.vz - seg->p0.vz;
    b.vx = c->unk10 - seg->p0.vx;
    b.vy = 0;
    b.vz = c->unk14 - seg->p0.vz;
    OuterProduct12(&a, &b, &a);
    if (a.vy >= 0) {
        c->unk84 = 0;
        end = c->unk0 + 60;
        for (i = c->unk0; i < end; i++) {
            cur = (i + D_800B74FC) % D_800B74FC;
            seg = &D_800B7500[cur];
            a.vx = seg->p1.vx - seg->p0.vx;
            a.vy = 0;
            a.vz = seg->p1.vz - seg->p0.vz;
            b.vx = c->unk10 - seg->p0.vx;
            b.vy = 0;
            b.vz = c->unk14 - seg->p0.vz;
            OuterProduct12(&a, &b, &a);
            if (a.vy < 0) {
                break;
            }
        }
        c->unk0 = c->unk2;
        c->unk2 = (s16)(cur + D_800B74FC) % D_800B74FC;
        segments = D_800B7500;
        nodeIndex = c->unk2;
        // Byte address arithmetic keeps the index first in both target additions.
        currentSegment = (ChocoboTrackSegment*)(nodeIndex * sizeof(*segments) + (unsigned long)segments);
        w = 0x100 - c->unk7C;
        c->unk28 = (currentSegment->p0.vx * c->unk7C + currentSegment->p1.vx * w) / 256;
        h = currentSegment->p0.vy * c->unk7C + currentSegment->p1.vy * w;
        if (h >= 0) {
            c->unk2A = h >> 8;
        } else {
            c->unk2A = (h + 255) >> 8;
        }
        c->unk2C = (currentSegment->p0.vz * c->unk7C + currentSegment->p1.vz * w) / 256;
        nodeIndex = (c->unk2 + 1) % D_800B74FC;
        nextSegment = (ChocoboTrackSegment*)(nodeIndex * sizeof(*segments) + (unsigned long)segments);
        pos.vx = (nextSegment->p0.vx * c->unk7C + nextSegment->p1.vx * w) / 256;
        pos.vy = (nextSegment->p0.vy * c->unk7C + nextSegment->p1.vy * w) / 256;
        pos.vz = (nextSegment->p0.vz * c->unk7C + nextSegment->p1.vz * w) / 256;
        dir.vx = pos.vx - c->unk10;
        dir.vy = 0;
        dir.vz = pos.vz - c->unk14;
        VectorNormal(&dir, &dir);
        c->unk3A = ChocoboCalcAngle(dir.vx, dir.vz);
        if ((id = D_800B7500[c->unk0].p1.pad)) {
            ChocoboSetNodeStep(id);
        }
        if (D_800B7A48 && (id = D_800B7500[c->unk0].p0.pad)) {
            id--;
            track = D_800F5084;
            g_AkaoCmd.opcode = track->sounds[id].opcode;
            g_AkaoCmd.params[0] = track->sounds[id].params[0];
            g_AkaoCmd.params[1] = track->sounds[id].params[1];
            g_AkaoCmd.params[2] = track->sounds[id].params[2];
            g_AkaoCmd.params[3] = track->sounds[id].params[3];
            g_AkaoCmd.params[4] = track->sounds[id].params[4];
            g_AkaoCmd.params[5] = track->sounds[id].params[5];
            AkaoExec();
        }
    }
    if (c->unk32 - c->unk3A > 3000) {
        c->unk32 -= 0x1000;
    }
    if (c->unk32 - c->unk3A < -3000) {
        c->unk32 += 0x1000;
    }
    c->unk32 = (c->unk32 * 7 + c->unk3A) / 8;
    c->unk18 += rsin(c->unk32) * c->speed / 64;
    c->unk20 += -rcos(c->unk32) * c->speed / 64;
    c->unk10 += c->unk18 / 4096;
    c->unk14 += c->unk20 / 4096;
    c->unk18 &= 0x80000FFF;
    c->unk20 &= 0x80000FFF;
    a.vx = D_800B7500[c->unk2].p1.vx - D_800B7500[c->unk2].p0.vx;
    a.vy = D_800B7500[c->unk2].p1.vy - D_800B7500[c->unk2].p0.vy;
    a.vz = D_800B7500[c->unk2].p1.vz - D_800B7500[c->unk2].p0.vz;
    b.vx = D_800B7500[c->unk2].p0.vx - D_800B7500[c->unk0].p0.vx;
    b.vy = D_800B7500[c->unk2].p0.vy - D_800B7500[c->unk0].p0.vy;
    b.vz = D_800B7500[c->unk2].p0.vz - D_800B7500[c->unk0].p0.vz;
    OuterProduct12(&b, &a, &n);
    if (n.vy) {
        r = &D_800B75CC[D_800B753C];
        i = ((D_800B7500[r->unk0].p0.vx - c->unk10) * n.vx + (D_800B7500[r->unk0].p0.vz - c->unk14) * n.vz +
             n.vy * D_800B7500[r->unk0].p0.vy) /
            n.vy;
        D_800B759C.unkC = (D_800B759C.unkC * 7 + i) / 8;
        i = ((D_800B7500[c->unk0].p0.vx - c->unk10) * n.vx + (D_800B7500[c->unk0].p0.vz - c->unk14) * n.vz +
             n.vy * D_800B7500[c->unk0].p0.vy) /
            n.vy;
    } else {
        i = c->unk12;
    }
    h = (c->unkA + i) / 2;
    c->unk12 = h;
    c->unkA = h;
    if (arg0 && D_800B7A64) {
        speed = D_800B75CC[D_800B753C].speed;
        cur = D_800B75CC[D_800B753C].unk0 - c->unk0;
        c->speed = speed;
        if (!D_800B75CC[D_800B753C].unk7E) {
            if (cur <= 0) {
                c->speed = 0;
            } else if (cur >= 3) {
                c->speed = speed + cur * 150;
            }
        }
    }
}
