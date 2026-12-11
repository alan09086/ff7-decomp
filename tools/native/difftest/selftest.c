// Checks of the interpreter itself (difftest -T): short instruction
// sequences with results known from the R3000 manual and psx-spx. A PASS of
// the differential test means only as much as the interpreter is right, so
// these cover the parts the first functions do not reach: lwl/lwr/swl/swr,
// the load delay slot, HI/LO, division by zero, and the trapping add/sub.
#include "difftest.h"
#include <stdio.h>
#include <string.h>

enum { ZERO = 0, AT = 1, V0 = 2, A0 = 4, A1 = 5, T0 = 8, T1 = 9, T2 = 10, RA = 31 };

#define RT(fn, rs, rt, rd, sa) (((rs) << 21) | ((rt) << 16) | ((rd) << 11) | ((sa) << 6) | (fn))
#define IT(op, rs, rt, imm) (((uint32_t)(op) << 26) | ((rs) << 21) | ((rt) << 16) | ((uint32_t)(imm) & 0xFFFF))
#define NOP 0U
#define JR(rs) RT(0x08, rs, 0, 0, 0)
#define ADDU(rd, rs, rt) RT(0x21, rs, rt, rd, 0)
#define ADD(rd, rs, rt) RT(0x20, rs, rt, rd, 0)
#define SUB(rd, rs, rt) RT(0x22, rs, rt, rd, 0)
#define SRA(rd, rt, sa) RT(0x03, 0, rt, rd, sa)
#define SRAV(rd, rt, rs) RT(0x07, rs, rt, rd, 0)
#define MULT(rs, rt) RT(0x18, rs, rt, 0, 0)
#define MULTU(rs, rt) RT(0x19, rs, rt, 0, 0)
#define DIV(rs, rt) RT(0x1A, rs, rt, 0, 0)
#define DIVU(rs, rt) RT(0x1B, rs, rt, 0, 0)
#define MFHI(rd) RT(0x10, 0, 0, rd, 0)
#define MFLO(rd) RT(0x12, 0, 0, rd, 0)
#define ADDIU(rt, rs, imm) IT(0x09, rs, rt, imm)
#define ADDI(rt, rs, imm) IT(0x08, rs, rt, imm)
#define BEQ(rs, rt, off) IT(0x04, rs, rt, off)
#define BGEZ(rs, off) IT(0x01, rs, 1, off)
#define LB(rt, off, rs) IT(0x20, rs, rt, off)
#define LW(rt, off, rs) IT(0x23, rs, rt, off)
#define LWL(rt, off, rs) IT(0x22, rs, rt, off)
#define LWR(rt, off, rs) IT(0x26, rs, rt, off)
#define SWL(rt, off, rs) IT(0x2A, rs, rt, off)
#define SWR(rt, off, rs) IT(0x2E, rs, rt, off)
#define CTC2(rt, rd) (((uint32_t)0x12 << 26) | (6U << 21) | ((rt) << 16) | ((rd) << 11))
#define CFC2(rt, rd) (((uint32_t)0x12 << 26) | (2U << 21) | ((rt) << 16) | ((rd) << 11))

#define CODE 0x80100000U
#define DATA 0x80110000U

static int g_fails, g_checks;

// Runs `n` words at CODE with $a0 = a0, $a1 = a1 and the data area filled
// with 00 11 22 ... 77. Returns the stop code.
static int run(const uint32_t* code, int n, uint32_t a0, uint32_t a1, Cpu* c) {
    static const uint32_t stops[1] = {SENTINEL_RA};
    uint8_t* d = ps1_ptr(DATA, 16);
    int i;
    memcpy(ps1_ptr(CODE, 4U * n), code, 4U * n);
    for (i = 0; i < 16; i++) {
        d[i] = (uint8_t)(i * 0x11);
    }
    cpu_reset(c);
    c->r[A0] = a0;
    c->r[A1] = a1;
    c->r[T0] = 0xDEADBEEFU;
    c->r[T1] = 0xAABBCCDDU;
    c->r[RA] = SENTINEL_RA;
    c->pc = CODE;
    c->npc = CODE + 4;
    c->fn_start = CODE;
    c->fn_end = CODE + 4U * n;
    return cpu_run(c, stops, 1, 1000);
}

static void check(const char* what, uint32_t got, uint32_t want) {
    g_checks++;
    if (got != want) {
        g_fails++;
        printf("selftest FAIL %s: got %08X, want %08X\n", what, got, want);
    }
}

#define RUN(code, a0, a1) run(code, (int)(sizeof(code) / sizeof(code[0])), a0, a1, &c)

static void stub_effect(const uint32_t* args, uint32_t seed) {
    *(uint32_t*)(uintptr_t)args[5] = seed ^ args[0];
}

static void check_stub_calls(void) {
    static const uint32_t target = CODE + 0x100;
    static const CallStub stubs[] = {{"selftest", CODE + 0x100, 6, 1, 0, stub_effect}};
    static const Case test = {.stubs = stubs, .nstubs = 1};
    static CallState orig, native;
    static const uint32_t stops[] = {SENTINEL_RA};
    const uint32_t args[] = {7, target, 3, 4, 5, DATA + 0x80};
    uint64_t ret;
    unsigned variant;
    char diff[256];
    for (variant = 0; variant < 5; variant++) {
        Cpu cpu;
        uint32_t code[] = {
            ADDU(16, RA, ZERO),
            (3U << 26) | ((target >> 2) & 0x3FFFFFF),
            ADDIU(A0, ZERO, 7),
            ADDU(16 + 1, V0, ZERO), ADDU(16 + 2, 3, ZERO),
            JR(16), NOP,
        };
        uint32_t effect;
        Rng expected = {0x12345678};
        uint32_t expected_v0 = rng_u32(&expected), expected_v1 = rng_u32(&expected);
        uint32_t expected_effect_seed = rng_u32(&expected);
        if (variant == 1) {
            code[1] = RT(0x09, A1, 0, RA, 0); // jalr ra, a1
        } else if (variant == 2) {
            code[1] = IT(0x01, ZERO, 0x11, (target - (CODE + 8)) / 4); // bgezal
        } else if (variant == 3) {
            code[1] = IT(0x01, A0, 0x10, (target - (CODE + 8)) / 4); // bltzal
        } else if (variant == 4) {
            code[2] = LW(A0, 0, 29); // load in the call delay slot
        }
        memcpy(ps1_ptr(CODE, sizeof(code)), code, sizeof(code));
        cpu_reset(&cpu);
        cpu.r[A0] = 0xFFFFFFFF;
        cpu.r[A1] = target;
        cpu.r[6] = 3;
        cpu.r[7] = 4;
        cpu.r[29] = DATA + 0x20;
        cpu.r[RA] = SENTINEL_RA;
        cpu.r[28] = 0x12345678;
        *(uint32_t*)ps1_ptr(DATA + 0x20, 4) = 7;
        *(uint32_t*)ps1_ptr(DATA + 0x30, 4) = 5;
        *(uint32_t*)ps1_ptr(DATA + 0x34, 4) = DATA + 0x80;
        cpu.pc = CODE;
        cpu.npc = CODE + 4;
        cpu.fn_start = CODE;
        cpu.fn_end = CODE + sizeof(code);
        cpu.stub_call = calls_interpret;
        cpu.stub_context = &orig;
        calls_reset(&orig, &test, 0x12345678, 0);
        calls_reset(&native, &test, 0x12345678, 1);
        check("stub call returns", cpu_run(&cpu, stops, 1, 100), STOP_RETURN);
        effect = *(uint32_t*)ps1_ptr(DATA + 0x80, 4);
        ret = calls_native("selftest", args);
        check("stub log (register and stack arguments)", calls_compare(&orig, &native, diff, sizeof(diff)), 0);
        check("stub seeded v0", cpu.r[17], expected_v0);
        check("stub seeded v1", cpu.r[18], expected_v1);
        check("stub seeded effect", effect, expected_effect_seed ^ 7);
        check("stub v0", cpu.r[17], (uint32_t)ret);
        check("stub v1", cpu.r[18], (uint32_t)(ret >> 32));
        check("stub effect", effect, *(uint32_t*)ps1_ptr(DATA + 0x80, 4));
        check("stub preserves sp", cpu.r[29], DATA + 0x20);
        check("stub preserves gp", cpu.r[28], 0x12345678);
        check("stub clobbers caller registers", cpu.r[A0] != 7 && cpu.r[8] != 0 && cpu.r[24] != 0 && cpu.r[1] != 0, 1);
        check("stub count", orig.count, 1);
        native.records[0].args[4] ^= 1;
        check("stub stack argument difference", calls_compare(&orig, &native, diff, sizeof(diff)), 1);
        native.records[0].args[4] ^= 1;
        native.records[0].callee ^= 4;
        check("stub callee difference", calls_compare(&orig, &native, diff, sizeof(diff)), 1);
        native.records[0].callee ^= 4;
        native.overflow = 1;
        check("stub overflow cannot pass", calls_compare(&orig, &native, diff, sizeof(diff)), 1);
        native.overflow = 0;
        native.count = 0;
        check("stub missing call difference", calls_compare(&orig, &native, diff, sizeof(diff)), 1);
    }
    // A branch-and-link that is not taken links but never invokes a stub.
    {
        Cpu cpu;
        uint32_t code[] = {ADDU(16, RA, ZERO), IT(0x01, ZERO, 0x10, 0x3E), NOP, JR(16), NOP};
        memcpy(ps1_ptr(CODE, sizeof(code)), code, sizeof(code));
        cpu_reset(&cpu);
        cpu.pc = CODE;
        cpu.npc = CODE + 4;
        cpu.fn_start = CODE;
        cpu.fn_end = CODE + sizeof(code);
        cpu.r[RA] = SENTINEL_RA;
        cpu.stub_call = calls_interpret;
        cpu.stub_context = &orig;
        calls_reset(&orig, &test, 1, 0);
        check("untaken bltzal returns", cpu_run(&cpu, stops, 1, 100), STOP_RETURN);
        check("untaken bltzal links", cpu.r[RA], CODE + 12);
        check("untaken bltzal has no stub call", orig.count, 0);
    }
}

uint32_t dt_fixture_lzcr(uint32_t value, unsigned variant);

static void check_lzcr(void) {
    static const uint32_t values[] = {0, 0xFFFFFFFFU, 1, 0x7FFFFFFFU, 0x80000000U};
    static const uint32_t counts[] = {32, 32, 31, 1, 1};
    uint32_t code[] = {
        (0x12U << 26) | (4U << 21) | (A0 << 16) | (30U << 11), // mtc2 a0,LZCS
        NOP, NOP,
        (0x12U << 26) | (T0 << 16) | (31U << 11), // mfc2 t0,LZCR
        NOP, JR(RA), NOP,
    };
    Rng rng = {1};
    unsigned i, variant;
    Cpu c;
    for (i = 0; i < 1005; i++) {
        uint32_t value = i < 5 ? values[i] : rng_u32(&rng);
        gte_native_mode(0);
        check("LZCR interpreter returns", RUN(code, value, 0), STOP_RETURN);
        if (i < 5) {
            check("LZCR interpreter edge", c.r[T0], counts[i]);
        }
        for (variant = 0; variant < 3; variant++) {
            check("LZCR native macro", dt_fixture_lzcr(value, variant), c.r[T0]);
            check("LZCS native read", GteNativeDataRead(30), value);
        }
        // LZCR is read-only, on both paths.
        gte_data_write(31, 0);
        check("LZCR interpreter read-only", gte_data_read(31), c.r[T0]);
        gte_native_mode(1);
        gte_data_write(31, 0);
        check("LZCR native read-only", gte_data_read(31), c.r[T0]);
    }
    // A native write must not repair or overwrite the interpreter's state.
    gte_native_mode(0);
    gte_data_write(30, 1);
    GteNativeLoadLzcs(0xFFFFFFFFU);
    check("independent interpreter LZCS", gte_data_read(30), 1);
    check("independent interpreter LZCR", gte_data_read(31), 31);
    check("independent native LZCS", GteNativeDataRead(30), 0xFFFFFFFFU);
    check("independent native LZCR", GteNativeDataRead(31), 32);
    gte_native_mode(1);
    gte_data_write(30, 0x7FFFFFFFU);
    gte_native_mode(0);
    check("native stub leaves interpreter LZCS", gte_data_read(30), 1);
    check("native stub writes native LZCS", GteNativeDataRead(30), 0x7FFFFFFFU);
    {
        uint32_t regs[64];
        gte_save(regs);
        gte_load(regs);
        check("trial load interpreter LZCS", gte_data_read(30), 1);
        check("trial load native LZCS", GteNativeDataRead(30), 1);
        check("trial load native LZCR", GteNativeDataRead(31), 31);
    }
}

int selftest(void) {
    Cpu c;
    char what[64];
    uint32_t k;
    uint8_t* d = ps1_ptr(DATA, 16);

    // lwl/lwr as a pair, the lwl in the lwr's delay slot: the unaligned word
    for (k = 0; k < 4; k++) {
        uint32_t code[] = {LWR(T0, 0, A0), LWL(T0, 3, A0), JR(RA), NOP};
        uint32_t want = 0;
        int b;
        for (b = 3; b >= 0; b--) {
            want = want << 8 | (uint8_t)((k + b) * 0x11);
        }
        snprintf(what, sizeof(what), "lwr+lwl at +%u", k);
        check(what, RUN(code, DATA + k, 0) == STOP_RETURN ? c.r[T0] : 0xBAD, want);
    }
    // lwl alone keeps the low bytes of the register
    {
        uint32_t code[] = {LWL(T0, 0, A0), NOP, JR(RA), NOP};
        RUN(code, DATA + 1, 0);
        check("lwl alone at +1", c.r[T0], 0x1100BEEFU);
    }
    // swr/swl as a pair: an unaligned store
    for (k = 0; k < 4; k++) {
        uint32_t code[] = {SWR(T1, 0, A0), SWL(T1, 3, A0), JR(RA), NOP};
        uint32_t w0, w1;
        RUN(code, DATA + k, 0);
        memcpy(&w0, d, 4);
        memcpy(&w1, d + 4, 4);
        snprintf(what, sizeof(what), "swr+swl at +%u", k);
        {
            uint8_t want[8];
            uint32_t e0, e1;
            int b;
            for (b = 0; b < 8; b++) {
                want[b] = (uint8_t)(b * 0x11);
            }
            for (b = 0; b < 4; b++) {
                want[k + b] = (uint8_t)(0xAABBCCDDU >> (8 * b));
            }
            memcpy(&e0, want, 4);
            memcpy(&e1, want + 4, 4);
            check(what, w0, e0);
            check(what, w1, e1);
        }
    }
    // the load delay slot: the next instruction sees the old value
    {
        uint32_t code[] = {LW(T0, 0, A0), ADDU(T1, T0, ZERO), ADDU(T2, T0, ZERO), JR(RA), NOP};
        RUN(code, DATA, 0);
        check("load delay: old value", c.r[T1], 0xDEADBEEFU);
        check("load delay: new value", c.r[T2], 0x33221100U);
    }
    // a write in the delay slot wins over the load
    {
        uint32_t code[] = {LW(T0, 0, A0), ADDIU(T0, ZERO, 5), NOP, JR(RA), NOP};
        RUN(code, DATA, 0);
        check("load delay: overwritten", c.r[T0], 5);
    }
    // a load in the delay slot of jr reaches the register at the return
    {
        uint32_t code[] = {JR(RA), LB(T0, 7, A0)};
        RUN(code, DATA, 0);
        check("load in the jr delay slot", c.r[T0], 0x77);
    }
    // cfc2 has the same delay
    {
        uint32_t code[] = {CTC2(A0, 0), CFC2(T0, 0), ADDU(T1, T0, ZERO), ADDU(T2, T0, ZERO), JR(RA), NOP};
        RUN(code, 0x12345678U, 0);
        check("cfc2 delay: old value", c.r[T1], 0xDEADBEEFU);
        check("cfc2 delay: new value", c.r[T2], 0x12345678U);
    }
    // the branch delay slot runs; the branch skips one instruction
    {
        uint32_t code[] = {BEQ(ZERO, ZERO, 2), ADDIU(T0, ZERO, 1), ADDIU(T0, ZERO, 2), ADDIU(T1, ZERO, 3), JR(RA), NOP};
        RUN(code, 0, 0);
        check("branch delay slot", c.r[T0], 1);
        check("branch target", c.r[T1], 3);
    }
    {
        uint32_t code[] = {BGEZ(ZERO, 2), NOP, ADDIU(T0, ZERO, 2), JR(RA), NOP};
        RUN(code, 0, 0);
        check("bgez $zero jumps", c.r[T0], 0xDEADBEEFU);
    }
    // HI and LO
    {
        uint32_t code[] = {MULT(A0, A1), MFHI(T0), MFLO(T1), JR(RA), NOP};
        RUN(code, 0x80000000U, 2);
        check("mult hi", c.r[T0], 0xFFFFFFFFU);
        check("mult lo", c.r[T1], 0);
    }
    {
        uint32_t code[] = {MULTU(A0, A1), MFHI(T0), MFLO(T1), JR(RA), NOP};
        RUN(code, 0x80000000U, 2);
        check("multu hi", c.r[T0], 1);
        check("multu lo", c.r[T1], 0);
    }
    {
        uint32_t code[] = {DIV(A0, A1), MFHI(T0), MFLO(T1), JR(RA), NOP};
        RUN(code, (uint32_t)-7, 2);
        check("div -7/2 hi", c.r[T0], (uint32_t)-1);
        check("div -7/2 lo", c.r[T1], (uint32_t)-3);
        RUN(code, 7, 0);
        check("div 7/0 hi", c.r[T0], 7);
        check("div 7/0 lo", c.r[T1], 0xFFFFFFFFU);
        RUN(code, (uint32_t)-7, 0);
        check("div -7/0 lo", c.r[T1], 1);
        RUN(code, 0x80000000U, 0xFFFFFFFFU);
        check("div min/-1 hi", c.r[T0], 0);
        check("div min/-1 lo", c.r[T1], 0x80000000U);
    }
    {
        uint32_t code[] = {DIVU(A0, A1), MFHI(T0), MFLO(T1), JR(RA), NOP};
        RUN(code, 9, 0);
        check("divu 9/0 hi", c.r[T0], 9);
        check("divu 9/0 lo", c.r[T1], 0xFFFFFFFFU);
    }
    // shifts keep the sign
    {
        uint32_t code[] = {SRA(T0, A0, 4), SRAV(T1, A0, A1), JR(RA), NOP};
        RUN(code, 0x80000000U, 36); // srav takes the low 5 bits
        check("sra", c.r[T0], 0xF8000000U);
        check("srav", c.r[T1], 0xF8000000U);
    }
    // the trapping forms
    {
        uint32_t code[] = {ADD(T0, A0, A1), JR(RA), NOP};
        check("add overflow traps", RUN(code, 0x7FFFFFFFU, 1), STOP_OVERFLOW);
        check("add no overflow", RUN(code, 0x7FFFFFFEU, 1), STOP_RETURN);
        check("add negative overflow traps", RUN(code, 0x80000000U, 0xFFFFFFFFU), STOP_OVERFLOW);
    }
    {
        uint32_t code[] = {ADDI(T0, A0, 1), JR(RA), NOP};
        check("addi overflow traps", RUN(code, 0x7FFFFFFFU, 0), STOP_OVERFLOW);
        check("addi result", RUN(code, 41, 0) == STOP_RETURN ? c.r[T0] : 0, 42);
    }
    {
        uint32_t code[] = {SUB(T0, A0, A1), JR(RA), NOP};
        check("sub overflow traps", RUN(code, 0x80000000U, 1), STOP_OVERFLOW);
        check("sub no overflow", RUN(code, 0, 0x7FFFFFFFU), STOP_RETURN);
        check("sub min-(-1) does not trap", RUN(code, 0x80000000U, 0xFFFFFFFFU), STOP_RETURN);
    }
    // a call runs only into the allowed range, and returns past its delay slot
    {
        // 0: jal 5; 1: addiu t1, zero, 7 (delay slot); 2: jr ra; 3: nop; 4: nop; 5: jr ra; 6: addiu t0, zero, 9
        uint32_t code[] = {
            (3U << 26) | (((CODE + 20) >> 2) & 0x3FFFFFF),
            ADDIU(T1, ZERO, 7),
            JR(RA),
            NOP,
            NOP,
            JR(RA),
            ADDIU(T0, ZERO, 9)};
        int stop;
        memcpy(ps1_ptr(CODE, sizeof(code)), code, sizeof(code));
        RUN(code, 0, 0);
        check("jal outside the call range stops", c.stop_pc == CODE ? 1 : 0, 1);
        cpu_reset(&c);
        c.r[RA] = SENTINEL_RA;
        c.pc = CODE;
        c.npc = CODE + 4;
        c.fn_start = CODE;
        c.fn_end = CODE + 16;
        c.call_lo = CODE + 20;
        c.call_hi = CODE + 28;
        {
            static const uint32_t stop1[1] = {SENTINEL_RA};
            stop = cpu_run(&c, stop1, 1, 100);
        }
        // jal links $ra to CODE + 8, the callee returns there, and the caller's
        // jr $ra then goes to CODE + 8 again: the run ends at the step limit.
        check("jal links past the delay slot", c.r[RA], CODE + 8);
        check("callee ran", c.r[T0], 9);
        check("delay slot of jal ran", c.r[T1], 7);
        check("a jal loop ends at the step limit", stop, STOP_STEPS);
    }
    // an unaligned lw raises the address error exception
    {
        uint32_t code[] = {LW(T0, 0, A0), JR(RA), NOP};
        check("unaligned lw", RUN(code, DATA + 2, 0), STOP_ADDRESS);
    }

    check_stub_calls();
    check_lzcr();
    printf("%s interpreter selftest: %d of %d checks\n", g_fails ? "FAIL" : "PASS", g_checks - g_fails, g_checks);
    return g_fails != 0;
}
