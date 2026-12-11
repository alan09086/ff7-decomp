//! PSYQ=4.0 CC1=2.7.2 UNROLL=true FORCE_ADDR=true
#include <game.h>
#include <libgte.h>
#include "chocobo_private.h"
#include "libgpu.h"
#include <libetc.h>

extern s32 D_800B22D0[];
extern s32 D_800B232C[];
extern s32 D_800B2380[];
extern s32 D_800B23C0[];
extern ChocoboPrizePtr D_800B7458[1];
extern Unk800B7480 D_800B7480[5][3];
extern u8* D_800F502C;
extern u8 D_800B23EC[][16];
extern POLY_FT3 D_800B1584;
extern s32 D_800B14A8;
extern s32 D_800B14AC;
extern s32 D_800B14B0;
extern s32 D_800B15A4;
extern s32 D_800B7444;
extern s32 D_800B7448;
extern s32 D_800B744C;

// One slot of GpuBuffer::prims. The slots have the size of a POLY_FT4 and also take smaller primitives.
typedef union {
    POLY_FT4 ft4;
    POLY_FT3 ft3;
    SPRT sprt;
    SPRT_16 sprt16;
} ChocoboPrim;

// The start of GpuBuffer, with the slots as ChocoboPrim.
typedef struct {
    /* 0x0000 */ OT_TYPE ot[0x1000];
    /* 0x4000 */ u8 unk4000[0x10];
    /* 0x4010 */ ChocoboPrim prims[2500];
} ChocoboPrimBuffer;

#ifdef __psyz
#define SPRT_TAG(len) 0, len
#else
#define SPRT_TAG(len) (len) << 24
#endif

const SPRT D_800A00DC[11] = {
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 14, 14, 0, 0, 0x79A4, 168, 24},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 191, 10, 0, 32, 0x79A4, 80, 24},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 194, 40, 136, 32, 0x79A4, 64, 9},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 194, 63, 136, 48, 0x79A4, 64, 9},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 194, 86, 152, 64, 0x79A4, 32, 9},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 11, 155, 216, 64, 0x79A4, 32, 12},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 295, 48, 216, 48, 0x79A4, 24, 12},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 290, 218, 216, 32, 0x79A4, 32, 12},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 256, 192, 184, 240, 0x79E4, 26, 16},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 276, 10, 80, 32, 0x7AE4, 28, 32},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 286, 181, 0, 208, 0x79E4, 20, 24},
};

const SPRT D_800A01B8[11] = {
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 11, 155, 216, 64, 0x79A4, 32, 12},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 187, 36, 176, 112, 0x7AA4, 32, 26},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 187, 68, 176, 143, 0x7AA4, 32, 24},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 195, 108, 208, 112, 0x79E4, 28, 16},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 195, 139, 208, 128, 0x79E4, 28, 16},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 195, 168, 176, 176, 0x79E4, 28, 16},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 195, 198, 176, 192, 0x79E4, 28, 16},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 20, 10, 0, 64, 0x79A4, 144, 24},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 220, 37, 0, 88, 0x7A24, 24, 16},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 220, 70, 32, 88, 0x7A24, 16, 16},
    {SPRT_TAG(4), 0x80, 0x80, 0x80, 0x66, 232, 15, 192, 216, 0x7D24, 12, 10},
};

// The prize flags of each slot of the betting board.
typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
} ChocoboBetSlot; // size:0x8

extern ChocoboBetSlot D_800B14E4[15];
extern s32 D_800B7468;
extern s32 D_800B746C;
extern s32 D_800B7470;
extern s32 D_800B7474;

extern s32 D_800B1460[4][4]; // cost of 0 to 3 bets, by race class
extern RECT D_800B14A0;
extern SPRT D_800B155C;
extern SPRT D_800B1570;
extern POLY_FT4 D_800B15A8[40]; // ten panels for each race class

void func_800AAC00(u32 value, s32 x, s32 y);
void func_800AAF1C(s32 id);
void ChocoboSetPrizeTable(void);
void ChocoboDrawPrizes(void);
void func_800ABABC(s32 arg0);

// The polygon-buffer alias D_80078F64 lies inside D_80077F64.
void func_800A9D94(void) {
    s32 bets[3];
    s32 nBets;
    s32 slot;
    s32 sound;
    s32 n;
    s32 i;
    GpuBuffer* gfx;
    void* poly;

    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    g_AkaoCmd.params[0] = (u_long)(s8*)D_80077F64 + 0x3000;
    AkaoExec();
    nBets = 0;
    ClearImage(&D_800B14A0, 0, 0, 0);
    D_800B7444 = 900;
    D_800B7448 = 240;
    D_800B744C = 320;
    slot = 0;
    ChocoboSetPrizeTable();
    D_800B7474 = 0;
    D_800B7470 = 0;
    D_800B7468 = 0;
    D_800B746C = bets[0] = bets[1] = bets[2] = -1;
    while (1) {
        sound = 0;
        D_800B66CC.index ^= 1;
        gfx = &D_800B7A68[0];
        if (D_800F5074 == &D_800B7A68[0]) {
            gfx++;
        }
        D_800F5074 = gfx;
        ClearOTagR(gfx->ot, LEN(gfx->ot));
        ClearOTagR((u_long*)D_800F5074->unk4000, 1);
        SysMenuSetOtag((u_long*)D_800F5074->unk4000);
        if (D_800B66CC.index) {
            poly = D_80078F64;
        } else {
            poly = D_80077F64;
        }
        SysMenuSetPoly(poly);
        D_800F5034 = 0;
        D_800B66CC.cur = D_800F5074;
        func_800ABABC(1);
        if (D_800B7514 >= 0x100 && D_800F5070 > 0) {
            D_800F5070 = 0;
            *(u32*)D_800F502C -= D_800B1460[D_800F5098][nBets];
            return;
        }
        D_800B7538++;
        D_800B7468++;
        D_800B7534 = InputReadPadsRaw();
        if (D_800B7534 != D_800F5080) {
            if (D_800B7534 & 0x800) {
                D_800F5070 = 0x10;
            }
            D_800B7468 = 0;
            if (D_800B7534 & 4) {
                D_800B753C--;
                if (D_800B753C < 0) {
                    D_800B753C = 5;
                }
                sound = -1;
            }
            if (D_800B7534 & 9) {
                D_800B753C++;
                if (D_800B753C >= 6) {
                    D_800B753C = 0;
                }
                sound = -1;
            }
            if (D_800B7534 & 0x120) {
                if (!D_800B7A48) {
                    sound = -1;
                    for (n = 0; n < 3; n++) {
                        slot++;
                        if (slot >= 3) {
                            slot = 0;
                        }
                        if (bets[slot] == D_800B7470 * 10 + D_800B7474) {
                            D_800B7480[D_800B7470][D_800B7474].unk5 = 2;
                            bets[slot] = -1;
                            break;
                        }
                    }
                    if (n == 3) {
                        for (n = 0; n < 3; n++) {
                            slot++;
                            if (slot >= 3) {
                                slot = 0;
                            }
                            if (bets[slot] == -1 || bets[slot] == D_800B7470 * 10 + D_800B7474) {
                                D_800B7480[D_800B7470][D_800B7474].unk5 = 1;
                                bets[slot] = D_800B7470 * 10 + D_800B7474;
                                break;
                            }
                        }
                        if (n == 3) {
                            slot++;
                            if (slot >= 3) {
                                slot = 0;
                            }
                            D_800B7480[bets[slot] / 10][bets[slot] % 10].unk5 = 2;
                            D_800B7480[D_800B7470][D_800B7474].unk5 = 1;
                            bets[slot] = D_800B7470 * 10 + D_800B7474;
                        }
                    }
                    nBets = 0;
                    for (i = 0; i < 3; i++) {
                        if (bets[i] != -1) {
                            nBets++;
                        }
                    }
                    if (*(u32*)D_800F502C < *(u32*)D_800F502C - D_800B1460[D_800F5098][nBets]) {
                        nBets--;
                        D_800B7480[D_800B7470][D_800B7474].unk5 = 2;
                        bets[slot] = -1;
                    }
                }
            }
        }
        if (!D_800B7A48 && D_800F5080 != D_800B7534) {
            if (D_800B7534 & 0x8000) {
                D_800B7470--;
                if (D_800B7470 < 0) {
                    D_800B7470 = 4;
                }
                sound = -1;
            }
            if (D_800B7534 & 0x2000) {
                D_800B7470++;
                if (D_800B7470 >= 5) {
                    D_800B7470 = 0;
                }
                sound = -1;
            }
            if (D_800B7534 & 0x1000) {
                D_800B7474--;
                if (D_800B7474 < 0) {
                    D_800B7474 = 2;
                }
                sound = -1;
            }
            if (D_800B7534 & 0x4000) {
                D_800B7474++;
                if (D_800B7474 >= 3) {
                    D_800B7474 = 0;
                }
                sound = -1;
            }
        }
        D_800F5080 = D_800B7534;
        VSync(1);
        DrawSync(0);
        VSync(1);
        if (sound) {
            g_AkaoCmd.opcode = AKAO_PLAY_SOUND;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 1;
            AkaoExec();
        }
        VSync(2);
        PutDrawEnv(&D_800F5074->draw);
        PutDispEnv(&D_800F5074->disp);
        ClearImage(&D_800F5074->draw.clip, 0, 0, 0);
        D_800B1584.tpage = GetTPage(1, 0, 448, 256);
        DrawPrim(&D_800B1584);
        DrawPrim(&D_800B155C);
        D_800B1584.tpage = GetTPage(1, 0, 576, 256);
        DrawPrim(&D_800B1584);
        DrawPrim(&D_800B1570);
        func_800AAF1C(D_800B753C);
        for (i = 0; i < 10; i++) {
            ((ChocoboPrimBuffer*)D_800F5074)->prims[D_800F5034].ft4 = D_800B15A8[D_800F5098 * 10 + i];
            addPrim(&D_800F5074->ot[0xFA0], &D_800F5074->prims[D_800F5034]);
            D_800F5034++;
        }
        D_800B1584.tpage = GetTPage(0, 0, 640, 256);
        ((ChocoboPrimBuffer*)D_800F5074)->prims[D_800F5034].ft3 = D_800B1584;
        addPrim(&D_800F5074->ot[0x83], &D_800F5074->prims[D_800F5034]);
        D_800F5034++;
        for (i = 0; i < 10; i++) {
            ((ChocoboPrimBuffer*)D_800F5074)->prims[D_800F5034].sprt = D_800A00DC[i];
            addPrim(&D_800F5074->ot[0x82], &D_800F5074->prims[D_800F5034]);
            D_800F5034++;
        }
        ((ChocoboPrimBuffer*)D_800F5074)->prims[D_800F5034].sprt = D_800A00DC[i];
        D_800F5074->prims[D_800F5034].u0 = D_800B753C << 5;
        addPrim(&D_800F5074->ot[0x82], &D_800F5074->prims[D_800F5034]);
        D_800F5034++;
        func_800AAC00(*(u32*)D_800F502C - D_800B1460[D_800F5098][nBets], 276, 214);
        func_800AAC00(D_800B75CC[D_800B753C].unk58 / 34, 284, 43);
        func_800AAC00(D_800B75CC[D_800B753C].unk68 / 10, 284, 66);
        ChocoboDrawPrizes();
        ChocoboDrawText(D_800B75CC[D_800B753C].unk88, 6, 240, 88);
        DrawOTag(&D_800F5074->ot[0xFFF]);
        DrawOTag((u_long*)D_800F5074->unk4000);
        ChocoboDrawFade();
    }
}

void func_800AAC00(u32 value, s32 x, s32 y) {
    SPRT_16 sprts[11];
    s32 i;
    u32 digit;

    D_800B1584.tpage = GetTPage(0, 0, 640, 256);
    ((ChocoboPrimBuffer*)D_800F5074)->prims[D_800F5034].ft3 = D_800B1584;
    addPrim(&D_800F5074->ot[61], &D_800F5074->prims[D_800F5034]);
    D_800F5034++;
    if (value == 0) {
        sprts[0].x0 = x;
        sprts[0].y0 = y;
        sprts[0].u0 = 8;
        sprts[0].v0 = 0xF0;
        sprts[0].clut = 0x79E4;
        setlen(&sprts[0], 3);
        *(u32*)&sprts[0].r0 = 0x7C808080; // setSprt16, rgb at 128, 128, 128
        ((ChocoboPrimBuffer*)D_800F5074)->prims[D_800F5034].sprt16 = sprts[0];
        addPrim(&D_800F5074->ot[60], &D_800F5074->prims[D_800F5034]);
        D_800F5034++;
    } else {
        for (i = 0; i < 11; i++) {
            sprts[i].x0 = x - i * 12;
            sprts[i].y0 = y;
            digit = value % 10;
            if (value) {
                sprts[i].u0 = digit * 16 + 8;
            } else {
                sprts[i].u0 = 0xF0;
            }
            sprts[i].v0 = 0xF0;
            sprts[i].clut = 0x79E4;
            setlen(&sprts[i], 3);
            *(u32*)&sprts[i].r0 = 0x7C808080;
            ((ChocoboPrimBuffer*)D_800F5074)->prims[D_800F5034].sprt16 = sprts[i];
            addPrim(&D_800F5074->ot[60], &D_800F5074->prims[D_800F5034]);
            D_800F5034++;
            value /= 10;
        }
    }
}

void func_800AAF1C(s32 id) {
    MATRIX m;
    SVECTOR rot;
    VECTOR trans;
    Chocobo* chocobo;
    ChocoboModel* model;
    ChocoboModelAnim* anims;
    s32 flag;
    u32 pad;

    chocobo = &D_800B75CC[id];
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0x800;
    RotMatrix(&rot, &m);
    trans.vx = D_800B744C;
    trans.vy = D_800B7448;
    trans.vz = D_800B7444;
    TransMatrix(&m, &trans);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    PushMatrix();
    flag = chocobo->unk4C == 2;
    model = &D_800B1254.unk0->models[chocobo->unk92];
    anims = (ChocoboModelAnim*)(model->data + model->animOffset);
    if (D_800B7534 & 2) {
        pad = D_800B7534 >> 16;
        if (pad & 0x8000) {
            D_800B14AC++;
        }
        if (pad & 0x2000) {
            D_800B14AC--;
        }
        if (pad & 0x1000) {
            D_800B14A8++;
        }
        if (pad & 0x4000) {
            D_800B14A8--;
        }
        if (pad & 4) {
            D_800B14B0++;
        }
        if (pad & 1) {
            D_800B14B0--;
        }
        if (pad & 8) {
            D_800B7444 -= 0x14;
            if (D_800B7444 < 0x96) {
                D_800B7444 = 0x96;
            }
        }
        if (pad & 2) {
            D_800B7444 += 0x14;
            if (D_800B7444 > 0x800) {
                D_800B7444 = 0x800;
            }
        }
        if (pad & 0x80) {
            D_800B744C -= 0x14;
            if (D_800B744C < -0x400) {
                D_800B744C = -0x400;
            }
        }
        if (pad & 0x20) {
            D_800B744C += 0x14;
            if (D_800B744C > 0x400) {
                D_800B744C = 0x400;
            }
        }
        if (pad & 0x10) {
            D_800B7448 -= 0x14;
            if (D_800B7448 < -0x400) {
                D_800B7448 = -0x400;
            }
        }
        if (pad & 0x40) {
            D_800B7448 += 0x14;
            if (D_800B7448 > 0x400) {
                D_800B7448 = 0x400;
            }
        }
        if (pad & 0x100) {
            D_800B7444 = 0x384;
            D_800B7448 = 0xF0;
            D_800B744C = 0x140;
        }
    } else if (D_800B7538 & 2) {
        D_800B14AC++;
    }
    D_800B1254.unk0->models[chocobo->unk90].r = model->r = -D_800B14A8;
    D_800B1254.unk0->models[chocobo->unk90].g = model->g = -D_800B14AC;
    D_800B1254.unk0->models[chocobo->unk90].b = model->b = -D_800B14B0;
    D_800B15A4 += 0x100;
    if ((D_800B15A4 >> 8) >= anims[flag].nValues) {
        D_800B15A4 &= 0xFF;
    }
    *(u_long*)getScratchAddr(0) = 3;
    func_800AF11C(model, &m, flag, D_800B15A4 >> 8);
    func_800AE534(model);
    *(u_long*)getScratchAddr(0) = 3;
    func_800AF11C(&D_800B1254.unk0->models[chocobo->unk90], &m, flag, D_800B15A4 >> 8);
    func_800AE534(&D_800B1254.unk0->models[chocobo->unk90]);
    PopMatrix();
}

void ChocoboSetPrizeTable(void) {
    s32 ids[16];
    s32 groups[16];
    ChocoboPrizePtr* table;
    s32* out;
    s32 i;
    s32 j;
    s32 nPrize;
    s32 prizeIndex;
    s32 x;
    s32 k;
    s32 locked;
    s32 strIndex;
    s32 id;
    s32 swap;
    ChocoboPrize* e;

    switch (D_800F5098) {
    case 0:
        D_800B7458->entries = (ChocoboPrize*)&D_800B23C0;
        break;
    case 1:
        D_800B7458->entries = (ChocoboPrize*)&D_800B2380;
        break;
    case 2:
        D_800B7458->entries = (ChocoboPrize*)&D_800B232C;
        break;
    case 3:
        D_800B7458->entries = (ChocoboPrize*)&D_800B22D0;
        break;
    }
    i = 0;
    locked = 0;
    nPrize = *(s32*)D_800B7458->entries;
    D_800B7458->entries++; // skip the header with the amount of entries
    D_800B745C[0] = D_800B745C[1] = D_800B745C[2] = -1;
    strIndex = -1;
    table = D_800B7458;
    out = D_800B745C;
    while (i != 3) {
        prizeIndex = rand() % nPrize;
        id = table->entries[prizeIndex].strIndex;
        if (id == D_800B745C[0] || id == D_800B745C[1] || id == D_800B745C[2]) {
            continue;
        }
        if (table->entries[prizeIndex].unk1) {
            if (locked && table->entries[prizeIndex].unk3) {
                continue;
            }
            if (D_800B747C) {
                *out++ = id;
                i++;
            }
            if (table->entries[prizeIndex].unk3) {
                strIndex = table->entries[prizeIndex].strIndex;
                locked = -1;
            }
        } else {
            e = &table->entries[prizeIndex];
            if (locked && e->unk3) {
                continue;
            }
            *out++ = id;
            i++;
            if (e->unk3) {
                strIndex = e->strIndex;
                locked = -1;
            }
        }
        if (i >= 3) {
            break;
        }
    }

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            if (D_800B745C[j] > D_800B745C[j + 1]) {
                swap = D_800B745C[j];
                D_800B745C[j] = D_800B745C[j + 1];
                D_800B745C[j + 1] = swap;
            }
        }
    }

    if (strIndex != -1) {
        if (D_800B745C[0] == strIndex) {
            D_800B745C[0] = D_800B745C[2];
            D_800B745C[2] = strIndex;
        } else if (D_800B745C[1] == strIndex) {
            D_800B745C[1] = D_800B745C[2];
            D_800B745C[2] = strIndex;
        }
    }

    for (i = 0; i < 7; i++) {
        ids[i] = D_800B745C[0];
        groups[i] = 0;
    }
    for (i = 7; i < 12; i++) {
        ids[i] = D_800B745C[1];
        groups[i] = 1;
    }
    for (i = 12; i < 15; i++) {
        ids[i] = D_800B745C[2];
        groups[i] = 2;
    }

    for (i = 0; i < 100; i++) {
        x = rand() % 15;
        j = rand() % 15;
        swap = ids[x];
        ids[x] = ids[j];
        ids[j] = swap;
        swap = groups[x];
        groups[x] = groups[j];
        groups[j] = swap;
    }

    for (k = 0; k < 3; k++) {
        for (i = 0; i < 5; i++) {
            (&D_800B7480[i][k])->unk0 = 0;
            (&D_800B7480[i][k])->unk2 = 0;
            (&D_800B7480[i][k])->unk3 = 0;
            (&D_800B7480[i][k])->unk6 = ids[k * 5 + i];
            (&D_800B7480[i][k])->unk7 = groups[k * 5 + i];
            (&D_800B7480[i][k])->unk5 = 2;
            setlen(&D_800B7A68[0].unk1E368[i][k], 9);
            setlen(&D_800B7A68[1].unk1E368[i][k], 9);
        }
    }
    D_800F502C = (u8*)&Savemap.gil;
    D_800B753C = 0;
}

void func_800ABABC(s32 arg0) {
    s32 j;
    s32 i;
    s32 x;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 5; j++) {
            x = j * 34;
            switch (D_800B7480[j][i].unk5) {
            case 0:
                break;
            case 1:
                switch (D_800B7480[j][i].unk0) {
                case 0:
                    D_800B7480[j][i].unk2 = 0;
                    D_800B7480[j][i].unk0 = 4;
                    break;
                case 2:
                    D_800B7480[j][i].unk2 = 0x10;
                    D_800B7480[j][i].unk0 = 5;
                    break;
                case 3:
                    D_800B7480[j][i].unk0 = 4;
                    break;
                case 6:
                    D_800B7480[j][i].unk0 = 5;
                    break;
                case 1:
                    D_800B7480[j][i].unk5 = 0xFF;
                    break;
                }
                break;
            case 2:
                switch (D_800B7480[j][i].unk0) {
                case 0:
                    D_800B7480[j][i].unk2 = 0;
                    D_800B7480[j][i].unk0 = 6;
                    break;
                case 1:
                    D_800B7480[j][i].unk2 = 0x10;
                    D_800B7480[j][i].unk0 = 3;
                    break;
                case 2:
                    D_800B7480[j][i].unk5 = 0xFF;
                    break;
                case 4:
                    D_800B7480[j][i].unk0 = 3;
                    break;
                case 5:
                    D_800B7480[j][i].unk0 = 6;
                    break;
                case 6:
                    break;
                }
                break;
            }
            switch (D_800B7480[j][i].unk0) {
            case 3:
                D_800B7480[j][i].unk4 = 0;
                D_800B7480[j][i].unk2 -= 2;
                if (!D_800B7480[j][i].unk2) {
                    D_800B7480[j][i].unk0 = 0;
                }
                break;
            case 4:
                D_800B7480[j][i].unk4 = 0;
                D_800B7480[j][i].unk2 += 2;
                if (D_800B7480[j][i].unk2 >= 0x10) {
                    D_800B7480[j][i].unk0 = 1;
                }
                break;
            case 5:
                D_800B7480[j][i].unk4 = 0xFF;
                D_800B7480[j][i].unk2 -= 2;
                if (!D_800B7480[j][i].unk2) {
                    D_800B7480[j][i].unk0 = 0;
                }
                break;
            case 6:
                D_800B7480[j][i].unk4 = 0xFF;
                D_800B7480[j][i].unk2 += 2;
                if (D_800B7480[j][i].unk2 >= 0x10) {
                    D_800B7480[j][i].unk0 = 2;
                }
                break;
            }
            D_800F5074->unk1E368[j][i].x0 = D_800F5074->unk1E368[j][i].x2 = x - (D_800B7480[j][i].unk2 - 23);
            D_800F5074->unk1E368[j][i].x1 = D_800F5074->unk1E368[j][i].x3 = x + (D_800B7480[j][i].unk2 + 23);
            if (D_800B7A48 && arg0) {
                *(u32*)&D_800F5074->unk1E368[j][i].r0 = 0x2E808080;
                if (!D_800B14E4[i * 5 + j].unk0 || !D_800B14E4[i * 5 + j].unk2) {
                    D_800B7480[j][i].unk5 = 1;
                }
            } else if (j == D_800B7470 && i == D_800B7474 && D_800B746C) {
                D_800F5074->unk1E368[j][i].r0 = D_800F5074->unk1E368[j][i].b0 = D_800F5074->unk1E368[j][i].g0 =
                    D_800B7468 & 8 ? 0xB0 : 0x50;
                D_800F5074->unk1E368[j][i].code = 0x2E;
            } else {
                *(u32*)&D_800F5074->unk1E368[j][i].r0 = 0x2E808080;
            }
            D_800F5074->unk1E368[j][i].u0 = D_800F5074->unk1E368[j][i].u2 = 0x40;
            D_800F5074->unk1E368[j][i].u1 = D_800F5074->unk1E368[j][i].u3 = 0x62;
            if (!D_800B7480[j][i].unk4) {
                D_800F5074->unk1E368[j][i].tpage = GetTPage(1, 1, 576, 256);
                D_800F5074->unk1E368[j][i].clut = GetClut(320, 490);
                D_800F5074->unk1E368[j][i].v0 = D_800F5074->unk1E368[j][i].v1 = 0;
                D_800F5074->unk1E368[j][i].v2 = D_800F5074->unk1E368[j][i].v3 = 0x22;
                D_800F5074->unk1E368[j][i].y0 = i * 34 - (D_800B7480[j][i].unk2 >> 2) + 45;
                D_800F5074->unk1E368[j][i].y1 = (D_800B7480[j][i].unk2 >> 2) + i * 34 + 37;
                D_800F5074->unk1E368[j][i].y2 = (D_800B7480[j][i].unk2 >> 2) + i * 34 + 71;
                D_800F5074->unk1E368[j][i].y3 = i * 34 - (D_800B7480[j][i].unk2 >> 2) + 79;
            } else {
                D_800F5074->unk1E368[j][i].tpage = GetTPage(1, 1, 576, 256);
                D_800F5074->unk1E368[j][i].clut = GetClut(320, 491);
                D_800F5074->unk1E368[j][i].v0 = D_800F5074->unk1E368[j][i].v1 = 0x22;
                D_800F5074->unk1E368[j][i].v2 = D_800F5074->unk1E368[j][i].v3 = 0x44;
                D_800F5074->unk1E368[j][i].y0 = (D_800B7480[j][i].unk2 >> 2) + i * 34 + 37;
                D_800F5074->unk1E368[j][i].y1 = i * 34 - (D_800B7480[j][i].unk2 >> 2) + 45;
                D_800F5074->unk1E368[j][i].y2 = i * 34 - (D_800B7480[j][i].unk2 >> 2) + 79;
                D_800F5074->unk1E368[j][i].y3 = (D_800B7480[j][i].unk2 >> 2) + i * 34 + 71;
            }
            D_800F5074->unk1E5C0[j][i] = D_800F5074->unk1E368[j][i];
            D_800F5074->unk1E5C0[j][i].tpage = GetTPage(0, 0, 640, 256);
            D_800F5074->unk1E5C0[j][i].clut = 0x7A24;
            D_800F5074->unk1E5C0[j][i].u0 = D_800F5074->unk1E5C0[j][i].u2 = x;
            D_800F5074->unk1E5C0[j][i].u1 = D_800F5074->unk1E5C0[j][i].u3 = x + 34;
            D_800F5074->unk1E5C0[j][i].v0 = D_800F5074->unk1E5C0[j][i].v1 = i * 34 + 104;
            D_800F5074->unk1E5C0[j][i].v2 = D_800F5074->unk1E5C0[j][i].v3 = i * 34 - 118;
            if (D_800B7480[j][i].unk3) {
                D_800F5074->unk1E818[j][i] = D_800F5074->unk1E368[j][i];
                D_800F5074->unk1E818[j][i].tpage = GetTPage(0, 0, 640, 256);
                D_800F5074->unk1E818[j][i].clut = 0x7A64;
                D_800F5074->unk1E818[j][i].u0 = D_800F5074->unk1E818[j][i].u2 = 0xD0;
                D_800F5074->unk1E818[j][i].u1 = D_800F5074->unk1E818[j][i].u3 = 0xF2;
                D_800F5074->unk1E818[j][i].v0 = D_800F5074->unk1E818[j][i].v1 = D_800B7480[j][i].unk7 * 34 - 112;
                D_800F5074->unk1E818[j][i].v2 = D_800F5074->unk1E818[j][i].v3 = D_800B7480[j][i].unk7 * 34 - 78;
                *(u32*)&D_800F5074->unk1E818[j][i].r0 = 0x2E808080;
                addPrim(&D_800F5074->ot[0x3EA], &D_800F5074->unk1E818[j][i]);
            }
            addPrim(&D_800F5074->ot[0x3EB], &D_800F5074->unk1E5C0[j][i]);
            addPrim(&D_800F5074->ot[0x3EC], &D_800F5074->unk1E368[j][i]);
        }
    }
}

extern s32 D_800B14CC[NUM_CHOCOBO]; // y of each rank on the results board
extern POLY_FT4 D_800B1BE8[36];     // nine panels for each race class

void func_800AC554(void) {
    s32 first;
    s32 second;
    s32 winner;
    s32 frame;
    s32 i;
    s32 j;
    GpuBuffer* gfx;
    void* poly;

    D_800B746C = -1;
    frame = 0;
    g_AkaoCmd.opcode = AKAO_VOL_SLIDE_FROM_CURR;
    g_AkaoCmd.params[0] = 0x1E;
    g_AkaoCmd.params[1] = 0x1E;
    AkaoExec();
    ClearImage(&D_800B14A0, 0, 0, 0);
    ChocoboInitMusic();
    D_800F5070 = -0x10;
    D_800B7514 = 0xFF;
    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    g_AkaoCmd.params[0] = 0;
    AkaoExec();
    for (i = 0; i < NUM_CHOCOBO; i++) {
        if (D_800B75CC[i].unk70 == 1) {
            winner = first = i;
        }
        if (D_800B75CC[i].unk70 == 2) {
            second = i;
        }
    }
    if (second < first) {
        i = first;
        first = second;
        second = i;
    }
    for (i = 0; i < 16; i++) {
        if (first == D_800B14E4[i].unk0 && second == D_800B14E4[i].unk2) {
            break;
        }
    }
    if (i == 16) {
        i = 0;
    }
    D_800B7470 = D_800B14E4[i].unk4;
    D_800B7474 = D_800B14E4[i].unk6;
    while (1) {
        D_800B66CC.index ^= 1;
        gfx = &D_800B7A68[0];
        if (D_800F5074 == &D_800B7A68[0]) {
            gfx++;
        }
        D_800F5074 = gfx;
        ClearOTagR(gfx->ot, LEN(gfx->ot));
        ClearOTagR((u_long*)D_800F5074->unk4000, 1);
        SysMenuSetOtag((u_long*)D_800F5074->unk4000);
        if (D_800B66CC.index) {
            poly = D_80078F64;
        } else {
            poly = D_80077F64;
        }
        SysMenuSetPoly(poly);
        D_800F5034 = 0;
        D_800B66CC.cur = D_800F5074;
        func_800ABABC(0);
        for (i = 0; i < NUM_CHOCOBO; i++) {
            for (j = 0; j < NUM_CHOCOBO; j++) {
                if (D_800B75CC[j].unk70 != i + 1) {
                    continue;
                }
                ChocoboDrawText(D_800B75CC[j].unk88, 7, 220, D_800B14CC[i]);
                *(u32*)&D_800F5074->prims[D_800F5034].r0 = 0x2E808080;
                D_800F5074->prims[D_800F5034].x0 = D_800F5074->prims[D_800F5034].x2 = 0x12A;
                D_800F5074->prims[D_800F5034].x1 = D_800F5074->prims[D_800F5034].x3 = 0x13A;
                D_800F5074->prims[D_800F5034].y0 = D_800F5074->prims[D_800F5034].y1 = D_800B14CC[i];
                D_800F5074->prims[D_800F5034].y2 = D_800F5074->prims[D_800F5034].y3 = D_800B14CC[i] + 16;
                D_800F5074->prims[D_800F5034].u0 = D_800F5074->prims[D_800F5034].u2 = D_800B75CC[j].unk92 * 16 + 0x30;
                D_800F5074->prims[D_800F5034].u1 = D_800F5074->prims[D_800F5034].u3 = D_800B75CC[j].unk92 * 16 + 0x40;
                D_800F5074->prims[D_800F5034].v0 = D_800F5074->prims[D_800F5034].v1 = 0x58;
                D_800F5074->prims[D_800F5034].v2 = D_800F5074->prims[D_800F5034].v3 = 0x68;
                D_800F5074->prims[D_800F5034].clut = 0x7A24;
                D_800F5074->prims[D_800F5034].tpage = GetTPage(0, 0, 640, 256);
                setlen(&D_800F5074->prims[D_800F5034], 9);
                addPrim(&D_800F5074->ot[0xFA0], &D_800F5074->prims[D_800F5034]);
                D_800F5034++;
            }
        }
        if (frame == 10) {
            s32 row;

            g_AkaoCmd.opcode = AKAO_PLAY_SLOT2;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0x84;
            AkaoExec();
            for (row = 0; row < 3; row++) {
                for (j = 0; j < 5; j++) {
                    D_800B7480[j][row].unk5 = D_800B7480[j][row].unk4 ? 1 : 2;
                }
            }
        }
        if (frame == 30 && D_800B7A48 && winner != D_800B75CC[0].unk92) {
            s32 row;

            for (row = 0; row < 3; row++) {
                for (j = 0; j < 5; j++) {
                    D_800B7480[j][row].unk5 = 1;
                }
            }
        }
        if (frame == 110) {
            s32 row;

            for (row = 0; row < 3; row++) {
                for (j = 0; j < 5; j++) {
                    D_800B7480[j][row].unk5 = D_800B7480[j][row].unk4 ? 1 : 2;
                }
            }
        }
        if (frame == 115) {
            s32 row;

            for (row = 0; row < 3; row++) {
                for (j = 0; j < 5; j++) {
                    D_800B7480[j][row].unk3 = 0xFF;
                }
            }
            if (D_800B7480[D_800B7470][D_800B7474].unk4) {
                Savemap.memory_bank_3[28] = D_800B7480[D_800B7470][D_800B7474].unk6;
            }
            Savemap.memory_bank_3[25] = D_800B75CC[0].unk70 - 1;
        }
        frame++;
        D_800B7538++;
        D_800B7468 += 2;
        D_800B7534 = InputReadPadsRaw();
        if (D_800B7534 != D_800F5080 && (D_800B7534 & 0x8F0) && frame >= 160) {
            D_800F5070 = 0x10;
        }
        if (D_800B7514 >= 0x100 && D_800F5070 > 0) {
            D_800F5070 = 0;
            g_AkaoCmd.opcode = AKAO_VOL_SLIDE_FROM_CURR;
            g_AkaoCmd.params[0] = 0x1E;
            g_AkaoCmd.params[1] = 0x1E;
            AkaoExec();
            return;
        }
        VSync(1);
        DrawSync(0);
        VSync(1);
        VSync(2);
        PutDrawEnv(&D_800F5074->draw);
        PutDispEnv(&D_800F5074->disp);
        ClearImage(&D_800F5074->draw.clip, 0, 0, 0);
        D_800B1584.tpage = GetTPage(1, 0, 448, 256);
        DrawPrim(&D_800B1584);
        DrawPrim(&D_800B155C);
        D_800B1584.tpage = GetTPage(1, 0, 576, 256);
        DrawPrim(&D_800B1584);
        DrawPrim(&D_800B1570);
        for (i = 0; i < 9; i++) {
            ((ChocoboPrimBuffer*)D_800F5074)->prims[D_800F5034].ft4 = D_800B1BE8[D_800F5098 * 9 + i];
            addPrim(&D_800F5074->ot[0xFA0], &D_800F5074->prims[D_800F5034]);
            D_800F5034++;
        }
        D_800B1584.tpage = GetTPage(0, 0, 640, 256);
        D_800B1584.code = 0x24;
        ((ChocoboPrimBuffer*)D_800F5074)->prims[D_800F5034].ft3 = D_800B1584;
        addPrim(&D_800F5074->ot[0x1F], &D_800F5074->prims[D_800F5034]);
        D_800F5034++;
        for (i = 0; i < 11; i++) {
            ((ChocoboPrimBuffer*)D_800F5074)->prims[D_800F5034].sprt = D_800A01B8[i];
            addPrim(&D_800F5074->ot[0x1E], &D_800F5074->prims[D_800F5034]);
            D_800F5034++;
        }
        *(u32*)&D_800F5074->prims[D_800F5034].r0 = 0x64808080;
        setlen(&D_800F5074->prims[D_800F5034], 4);
        D_800F5074->prims[D_800F5034].x0 = 0xD5;
        D_800F5074->prims[D_800F5034].y0 = 10;
        D_800F5074->prims[D_800F5034].v0 = 0xD0;
        D_800F5074->prims[D_800F5034].u0 = first << 5;
        D_800F5074->prims[D_800F5034].clut = 0x7D24;
        D_800F5074->prims[D_800F5034].x1 = 20;
        D_800F5074->prims[D_800F5034].y1 = 24;
        addPrim(&D_800F5074->ot[0x1E], &D_800F5074->prims[D_800F5034]);
        D_800F5034++;
        *(u32*)&D_800F5074->prims[D_800F5034].r0 = 0x64808080;
        setlen(&D_800F5074->prims[D_800F5034], 4);
        D_800F5074->prims[D_800F5034].x0 = 0xF3;
        D_800F5074->prims[D_800F5034].y0 = 10;
        D_800F5074->prims[D_800F5034].v0 = 0xD0;
        D_800F5074->prims[D_800F5034].u0 = second << 5;
        D_800F5074->prims[D_800F5034].clut = 0x7D24;
        D_800F5074->prims[D_800F5034].x1 = 20;
        D_800F5074->prims[D_800F5034].y1 = 24;
        addPrim(&D_800F5074->ot[0x1E], &D_800F5074->prims[D_800F5034]);
        D_800F5034++;
        ChocoboDrawPrizes();
        DrawOTag(&D_800F5074->ot[0xFFF]);
        DrawOTag((u_long*)D_800F5074->unk4000);
        ChocoboDrawFade();
    }
}

void ChocoboDrawPrizes(void) {
    s32 i;

    ChocoboDrawText(D_800B23EC[D_800B745C[0]], 16, 0x25, 0xAC);
    ChocoboDrawText(D_800B23EC[D_800B745C[1]], 16, 0x25, 0xC0);
    ChocoboDrawText(D_800B23EC[D_800B745C[2]], 16, 0x25, 0xD4);
    for (i = 0; i < 3; i++) {
        D_800F5074->prims[D_800F5034].x0 = D_800F5074->prims[D_800F5034].x2 = 15;
        D_800F5074->prims[D_800F5034].y0 = D_800F5074->prims[D_800F5034].y1 = i * 21 + 0xA9;
        D_800F5074->prims[D_800F5034].x1 = D_800F5074->prims[D_800F5034].x3 = 15 + 16;
        D_800F5074->prims[D_800F5034].y2 = D_800F5074->prims[D_800F5034].y3 = i * 21 + 0xA9 + 16;
        D_800F5074->prims[D_800F5034].tpage = GetTPage(0, 0, 640, 256);
        D_800F5074->prims[D_800F5034].clut = 0x7A64;
        D_800F5074->prims[D_800F5034].u0 = D_800F5074->prims[D_800F5034].u2 = 0xD8;
        D_800F5074->prims[D_800F5034].u1 = D_800F5074->prims[D_800F5034].u3 = 0xD8 + 16;
        D_800F5074->prims[D_800F5034].v0 = D_800F5074->prims[D_800F5034].v1 = i * 34 + 0x98;
        D_800F5074->prims[D_800F5034].v2 = D_800F5074->prims[D_800F5034].v3 = i * 34 + 0x98 + 16;
        *(u32*)&D_800F5074->prims[D_800F5034].r0 = 0x2E808080; // setPolyFT4, rgb at 128, 128, 128
        setlen(&D_800F5074->prims[D_800F5034], 9);
        addPrim(&D_800F5074->ot[2], &D_800F5074->prims[D_800F5034]);
        D_800F5034++;
    }
}

void ChocoboDrawText(const u8* str, s32 len, s32 x, s32 y) { SysMenuDrawString(x, y, (const char*)str, 7); }

void ChocoboDrawFade(void) {
    DRAWENV env;
    DR_ENV dr;

    if (D_800B7514) {
        env = D_800F5074->draw;
        env.tpage = GetTPage(0, 2, 0, 0);
        env.isbg = 0;
        SetDrawEnv(&dr, &env);
        DrawPrim(&dr);
        D_800B14B4.r0 = D_800B14B4.g0 = D_800B14B4.b0 = D_800B7514;
        DrawPrim(&D_800B14B4);
    }
    D_800B7514 += D_800F5070;
    if (D_800B7514 < 0) {
        D_800B7514 = 0;
        D_800F5070 = 0;
    } else if (D_800B7514 > 0x100) {
        D_800B7514 = 0x100;
    }
}
