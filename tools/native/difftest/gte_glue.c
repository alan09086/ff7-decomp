// COP2 for the interpreter: the PSY-Z GTE, plus what its register endpoints
// leave out.
//
// PSY-Z's Psyz_GteDataRead/Write cover data registers 0-27 and ignore 28-31.
// On the PS1 those are IRGB (28), ORGB (29), LZCS (30) and LZCR (31), and
// hand-written code uses LZCS/LZCR (submar func_800A35F4 counts leading zeros
// with them). This file adds them, and the SXYP push of a write to data
// register 15. Everything else goes to PSY-Z as it is.
//
// Native bodies use the production LZCS/LZCR helpers. The interpreter keeps
// an independent implementation; mode selects the native state for comparison
// and for call-stub effects. Loading a trial initializes both states.
#include "r3000.h"
#include <libgpu.h>
#include <psyz/gte.h>

// The harness cannot include PSY-Z's headers (they bring PSY-Z's libc), so the
// native layout it needs comes from here.
const uint32_t g_native_poly_ft4_size = sizeof(POLY_FT4);
const uint32_t g_native_poly_gt3_size = sizeof(POLY_GT3);
const uint32_t g_native_poly_ft3_size = sizeof(POLY_FT3);

// FieldModelPart's packet order, shared with its colour routines.
const uint32_t g_native_field_packet_sizes[8] = {sizeof(POLY_GT4), sizeof(POLY_GT3), sizeof(POLY_FT4), sizeof(POLY_FT3),
                                               sizeof(POLY_F3), sizeof(POLY_F4), sizeof(POLY_G3), sizeof(POLY_G4)};

static uint32_t lzcs;
static int native_mode;

void gte_native_mode(int native) { native_mode = native; }

static uint32_t lzcr(void) {
    uint32_t v = lzcs;
    uint32_t n = 0;
    if (v & 0x80000000U) {
        v = ~v;
    }
    while (n < 32 && !(v & 0x80000000U)) {
        v <<= 1;
        n++;
    }
    return n;
}

static uint32_t orgb(void) {
    uint32_t out = 0;
    int i;
    for (i = 0; i < 3; i++) {
        int32_t ir = (int16_t)Psyz_GteDataRead(9 + i);
        int32_t c = ir >> 7;
        if (c < 0) {
            c = 0;
        }
        if (c > 0x1F) {
            c = 0x1F;
        }
        out |= (uint32_t)c << (5 * i);
    }
    return out;
}

uint32_t gte_data_read(unsigned reg) {
    switch (reg & 31) {
    case 28:
    case 29:
        return orgb();
    case 30:
        return native_mode ? GteNativeDataRead(30) : lzcs;
    case 31:
        return native_mode ? GteNativeDataRead(31) : lzcr();
    default:
        return Psyz_GteDataRead(reg & 31);
    }
}

void gte_data_write(unsigned reg, uint32_t v) {
    switch (reg & 31) {
    case 15: // SXYP: the screen XY FIFO moves up one
        Psyz_GteDataWrite(12, Psyz_GteDataRead(13));
        Psyz_GteDataWrite(13, Psyz_GteDataRead(14));
        Psyz_GteDataWrite(14, v);
        Psyz_GteDataWrite(15, v);
        break;
    case 28: // IRGB: IR1-IR3 from three 5-bit fields
        Psyz_GteDataWrite(9, (v & 0x1F) << 7);
        Psyz_GteDataWrite(10, ((v >> 5) & 0x1F) << 7);
        Psyz_GteDataWrite(11, ((v >> 10) & 0x1F) << 7);
        break;
    case 29: // ORGB and LZCR are read-only
    case 31:
        break;
    case 30:
        if (native_mode) {
            GteNativeLoadLzcs(v);
        } else {
            lzcs = v;
        }
        break;
    default:
        Psyz_GteDataWrite(reg & 31, v);
        break;
    }
}

uint32_t gte_ctrl_read(unsigned reg) { return Psyz_GteCtrlRead(reg & 31); }

void gte_ctrl_write(unsigned reg, uint32_t v) { Psyz_GteCtrlWrite(reg & 31, v); }

void gte_command(uint32_t cmd) { Psyz_GteCommand(cmd); }

void gte_save(uint32_t regs[64]) {
    unsigned i;
    for (i = 0; i < 32; i++) {
        regs[i] = gte_data_read(i);
        regs[32 + i] = gte_ctrl_read(i);
    }
}

void gte_load(const uint32_t regs[64]) {
    unsigned i;
    for (i = 0; i < 28; i++) {
        Psyz_GteDataWrite(i, regs[i]); // no FIFO push for 15
    }
    native_mode = 0;
    lzcs = regs[30];
    GteNativeLoadLzcs(regs[30]);
    for (i = 0; i < 32; i++) {
        Psyz_GteCtrlWrite(i, regs[32 + i]);
    }
}
