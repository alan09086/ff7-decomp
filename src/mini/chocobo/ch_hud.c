//! PSYQ=4.0 CC1=2.7.2 UNROLL=true FORCE_ADDR=true
#include <game.h>
#include "chocobo_private.h"

void SysMenuDrawDigitsWithoutLeadingZeroes(s32 x, s32 y, s32 value, s32 digits, s32 color);

extern u_long D_800B2188[0x30];
extern u_long D_800B2248[8];
extern u_long D_800B2268[8];
extern u_long D_800B2288[8];
extern u_long D_800B22A8[8];
extern CVECTOR D_800B1370[NUM_CHOCOBO];
extern CVECTOR D_800B1388[];

extern s32 D_800B13A0[5];
extern s32 D_800B13B4[7];
extern SPRT D_800B13D0;
extern SPRT D_800B13E4;
extern POLY_FT4 D_800B13F8;
extern POLY_FT4 D_800B1420;
extern s32 D_800B1448[NUM_CHOCOBO];
extern SPRT D_800B7354[NUM_CHOCOBO];
extern SPRT D_800B73CC[NUM_CHOCOBO];

// One slot of GpuBuffer::prims. The slots have the size of a POLY_FT4 and also take sprites.
typedef union {
    POLY_FT4 ft4;
    SPRT sprt;
} ChocoboPrim;

// The start of GpuBuffer, with the slots as ChocoboPrim.
typedef struct {
    /* 0x0000 */ OT_TYPE ot[0x1000];
    /* 0x4000 */ u8 unk4000[0x10];
    /* 0x4010 */ ChocoboPrim prims[2500];
} ChocoboPrimBuffer;

// One racer in the order of the race.
typedef struct {
    /* 0x0 */ s32 id;
    /* 0x4 */ s32 key;
} ChocoboOrder; // size:0x8

void func_800A8AE8(void) {
    ChocoboOrder order[NUM_CHOCOBO];
    ChocoboOrder swap;
    Chocobo* c;
    Chocobo* racer;
    u32 i;
    u32 j;
    s32 k;
    s32 top;
    s16 x;
    s16 y;
    s32 blink;

    if (!(D_800B7538 & 0xF)) {
        for (i = 0; i < NUM_CHOCOBO; i++) {
            c = &D_800B75CC[i];
            if (c->unk7E) {
                order[i].key = c->unk70;
            } else {
                order[i].key = c->rank + 10;
            }
            order[i].id = i;
        }
        for (i = 0; i < NUM_CHOCOBO; i++) {
            for (j = 0; j < NUM_CHOCOBO - 1; j++) {
                if (order[j].key > order[j + 1].key) {
                    swap = order[j];
                    order[j] = order[j + 1];
                    order[j + 1] = swap;
                }
            }
        }
        for (i = 0; i < NUM_CHOCOBO; i++) {
            racer = &D_800B75CC[order[i].id];
            if (D_800B7A48) {
                D_800B7354[i].x0 = i * 40 + 8;
                D_800B73CC[i].x0 = i * 40 + 16;
                D_800B7354[i].y0 = (D_800B73CC[i].y0 = D_800B1448[i]) + 22;
            } else {
                D_800B7354[i].x0 = i * 50 + 16;
                D_800B73CC[i].x0 = i * 50 + 24;
                top = D_800B1448[i];
                D_800B73CC[i].y0 = top + 140;
                D_800B7354[i].y0 = top + 162;
            }
            D_800B73CC[i].u0 = racer->unk92 * 24 + 48;
            D_800B73CC[i].v0 = 0xC7;
            if (racer->unk7E) {
                D_800B7354[i].u0 = D_800B13B4[racer->unk70] << 5;
            } else {
                D_800B7354[i].u0 = D_800B13A0[racer->unk80] << 5;
            }
            D_800B7354[i].v0 = 0xDF;
            D_800B73CC[i].clut = 0x3D67;
            D_800B7354[i].clut = getClut(0x270, racer->unk92 + 0xFA);
            D_800B73CC[i].w = D_800B73CC[i].h = 24;
            D_800B7354[i].w = D_800B7354[i].h = 32;
            *(u32*)&D_800B73CC[i].r0 = 0x64808080; // setSprt, rgb at 128, 128, 128
            *(u32*)&D_800B7354[i].r0 = 0x64808080;
            setlen(&D_800B73CC[i], 4);
            setlen(&D_800B7354[i], 4);
        }
    }
    if (D_800B7A48) {
        if (D_800B75CC[0].unk60) {
            ((ChocoboPrimBuffer*)D_800F5074)->prims[D_800F5034].ft4 = D_800B13F8;
        } else {
            ((ChocoboPrimBuffer*)D_800F5074)->prims[D_800F5034].ft4 = D_800B1420;
        }
        addPrim(&D_800F5074->ot[2], &D_800F5074->prims[D_800F5034]);
        D_800F5034++;
    }
    for (k = 0; k < NUM_CHOCOBO; k++) {
        if (D_800B7478) {
            blink = D_800B7538 & 8;
            ((ChocoboPrimBuffer*)D_800F5074)->prims[D_800F5034].sprt = D_800B13D0;
            if (blink) {
                D_800F5074->prims[D_800F5034].clut = 0x3CE7;
            } else {
                D_800F5074->prims[D_800F5034].clut = 0x3D27;
            }
            if (!D_800B7A48) {
                D_800F5074->prims[D_800F5034].y0 += 140;
                D_800F5074->prims[D_800F5034].x0 += 8;
            }
            addPrim(&D_800F5074->ot[3], &D_800F5074->prims[D_800F5034]);
            D_800F5034++;
            ((ChocoboPrimBuffer*)D_800F5074)->prims[D_800F5034].sprt = D_800B13E4;
            if (blink) {
                D_800F5074->prims[D_800F5034].clut = 0x3CE7;
            } else {
                D_800F5074->prims[D_800F5034].clut = 0x3D27;
            }
            if (!D_800B7A48) {
                D_800F5074->prims[D_800F5034].y0 += 140;
                D_800F5074->prims[D_800F5034].x0 += 18;
            }
            addPrim(&D_800F5074->ot[3], &D_800F5074->prims[D_800F5034]);
            D_800F5034++;
        }
        if (D_800B7A64) {
            ((ChocoboPrimBuffer*)D_800F5074)->prims[D_800F5034].sprt = D_800B73CC[k];
            addPrim(&D_800F5074->ot[3], &D_800F5074->prims[D_800F5034]);
            D_800F5034++;
            ((ChocoboPrimBuffer*)D_800F5074)->prims[D_800F5034].sprt = D_800B7354[k];
            addPrim(&D_800F5074->ot[3], &D_800F5074->prims[D_800F5034]);
            D_800F5034++;
        }
        c = &D_800B75CC[k];
        if (!c->unk7E) {
            x = c->unk10 / 650;
            D_800F5074->unk1C6B0[k].x0 = D_800F5074->unk1C6B0[k].x2 = x + 0x11A;
            D_800F5074->unk1C6B0[k].x1 = D_800F5074->unk1C6B0[k].x3 = x + 0x11D;
            y = c->unk14 / 610;
            D_800F5074->unk1C6B0[k].y0 = D_800F5074->unk1C6B0[k].y1 = y + 0x28;
            D_800F5074->unk1C6B0[k].y2 = D_800F5074->unk1C6B0[k].y3 = y + 0x2B;
            if (k == D_800B753C && (D_800B7538 & 8)) {
                setRGB0(&D_800F5074->unk1C6B0[k], D_800B1370[k].r, D_800B1370[k].g, D_800B1370[k].b);
            } else {
                setRGB0(&D_800F5074->unk1C6B0[k], D_800B1370[k].r >> 1, D_800B1370[k].g >> 1, D_800B1370[k].b >> 1);
            }
            if (k == D_800B753C) {
                addPrim(&D_800F5074->ot[1], &D_800F5074->unk1C6B0[k]);
            } else {
                addPrim(&D_800F5074->ot[2], &D_800F5074->unk1C6B0[k]);
            }
        }
    }
    c = &D_800B75CC[0];
    addPrim(&D_800F5074->ot[3], &D_800F5074->unk1C740);
    if (D_800B7A48) {
        if (c->unk48 && (D_800B7538 & 4)) {
            D_800F5074->unk1C7C0.clut = 0x3CA7;
        } else {
            D_800F5074->unk1C7C0.clut = 0x2064;
        }
        addPrim(&D_800F5074->ot[2], &D_800F5074->unk1C7C0);
        k = 0xD0 - c->unk68 * 68 / c->unk6C;
        if (k > 0xD1) {
            k = 0xD1;
        }
        D_800F5074->unk1C780.y0 = D_800F5074->unk1C780.y1 = k;
        D_800F5074->unk1C780.r0 = 0xFF;
        D_800F5074->unk1C780.g0 = 0x14;
        D_800F5074->unk1C780.b0 = 0x14;
        addPrim(&D_800F5074->ot[3], &D_800F5074->unk1C780);
    }
}

void func_800A9828(void) {
    RECT rect = {0x270, 0xFA, 0x10, 6};
    u_long clut[0x30];
    u_long* src;
    u32 i;

    for (i = 0; i < 0x30; i++) {
        clut[i] = D_800B2188[i];
    }
    if (D_800B7A48) {
        switch (Savemap.memory_bank_3[17]) {
        case 1:
            src = D_800B2288;
            break;
        case 2:
            src = D_800B2268;
            break;
        case 3:
            src = D_800B2248;
            break;
        case 0:
        case 4:
            src = D_800B22A8;
            break;
        }
        for (i = 0; i < 8; i++) {
            clut[i] = src[i];
        }
    }
    if (Savemap.memory_bank_3[22]) {
        for (i = 8; i < 16; i++) {
            clut[i] = D_800B2248[i - 8];
        }
    }
    LoadImage(&rect, clut);
    if (D_800B7A48) {
        D_800B1370[0] = D_800B1388[Savemap.memory_bank_3[17]];
    }
    if (Savemap.memory_bank_3[22]) {
        D_800B1370[1].b = 0x80;
        D_800B1370[1].g = 0x80;
        D_800B1370[1].r = 0x80;
    }
}

// The debug screen of func_800A9A94 shows the first 64 bytes of memory bank 3 in four columns of 16.
// The target adds the index to the address of the bank in a register and works out each argument before the
// next, which three inline helpers give. Plain expressions in the call give 248 instructions against 228.
static inline u8* ChocoboDebugValue(s32 i) { return &Savemap.memory_bank_3[i]; }

static inline s32 ChocoboDebugX(s32 i) { return (i / 16) * 32; }

static inline s32 ChocoboDebugY(s32 i) { return (i & 0xF) * 12 + 0x10; }

void func_800A9A94(void) {
    RECT rect;
    s32 cursor;
    GpuBuffer** gfx;
    s32 i;

    cursor = 0;
    gfx = &D_800F5074;
    while (1) {
        *gfx = &D_800B7A68[0];
        ClearOTagR((*gfx)->ot, 1);
        VSync(3);
        rect.x = 0;
        rect.y = 0;
        rect.w = 0x140;
        rect.h = 0x1E0;
        ClearImage(&rect, 0, 0, 0);
        SysMenuSetOtag((*gfx)->ot);
        SysMenuSetPoly(D_80077F64);
        for (i = 0; i < 0x40; i++) {
            if (cursor == i) {
                SysMenuDrawDigitsWithoutLeadingZeroes(ChocoboDebugX(i), ChocoboDebugY(i), *ChocoboDebugValue(i), 4, 2);
            } else {
                SysMenuDrawDigitsWithoutLeadingZeroes(ChocoboDebugX(i), ChocoboDebugY(i), *ChocoboDebugValue(i), 4, 7);
            }
        }
        D_800B7534 = InputReadPadsRaw();
        if (D_800B7534 != D_800F5080) {
            if (D_800B7534 & 0x8000) {
                cursor--;
                if (cursor < 0) {
                    cursor = 0x3F;
                }
            }
            if (D_800B7534 & 0x2000) {
                cursor++;
                if (cursor >= 0x40) {
                    cursor = 0;
                }
            }
            if (D_800B7534 & 0x20) {
                (*ChocoboDebugValue(cursor))++;
            }
            if (D_800B7534 & 0x40) {
                (*ChocoboDebugValue(cursor))--;
            }
            if (D_800B7534 & 0x100) {
                break;
            }
        }
        D_800F5080 = D_800B7534;
        rect.x = 0;
        rect.y = 0;
        rect.w = 0x100;
        rect.h = 0x100;
        SysMenuSetDrawMode(0, 1, GetTPage(0, 1, 0x3C0, 0x100) & 0xFFFF, &rect);
        DrawOTag(D_800F5074->ot);
    }
}
