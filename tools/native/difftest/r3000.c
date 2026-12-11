// A small R3000A interpreter for the differential test. See r3000.h.
//
// What it models: the MIPS I integer instructions, the branch delay slot, the
// load delay slot (also for mfc2 and cfc2, with the lwl/lwr merge from a
// pending load), HI and LO, the R3000 results of a division by zero, and the
// exceptions a leaf function can raise: overflow, address error, syscall and
// break. An exception ends the run; the harness reports it. A call runs only
// into the range a case allows (call_lo, call_hi), or through a case stub;
// any other call ends the run.
//
// What it does not model: COP0, interrupts, instruction timing, the cache,
// I/O ports, and the hazards of mfhi/mflo followed by mult/div (the
// assembler and the hand-written code both avoid them).
#include "r3000.h"
#include <stddef.h>
#include <string.h>

void* ps1_ptr(uint32_t addr, uint32_t size) {
    uint32_t phys = addr & 0x1FFFFFFF;
    uint32_t seg = addr >> 29;

    // KUSEG (0), KSEG0 (4) and KSEG1 (5) all see the same RAM.
    if (seg == 0 || seg == 4 || seg == 5) {
        if (phys + size <= 0x200000) {
            return (void*)(uintptr_t)(0x80000000U | phys);
        }
        if (phys >= 0x1F800000 && phys + size <= 0x1F800400 && seg != 5) {
            return (void*)(uintptr_t)phys;
        }
    }
    return NULL;
}

void cpu_reset(Cpu* c) { memset(c, 0, sizeof(*c)); }

const char* cpu_stop_name(int code) {
    switch (code) {
    case STOP_RETURN:
        return "return";
    case STOP_OVERFLOW:
        return "overflow exception";
    case STOP_ADDRESS:
        return "address error exception";
    case STOP_BUS:
        return "bus error (address outside RAM and scratchpad)";
    case STOP_CALL:
        return "call outside the allowed range";
    case STOP_LEFT:
        return "pc left the function";
    case STOP_RESERVED:
        return "unsupported instruction";
    case STOP_SYSCALL:
        return "syscall or break";
    case STOP_STEPS:
        return "step limit";
    }
    return "?";
}

static inline void wr(Cpu* c, uint32_t r, uint32_t v) {
    c->r[r] = v;
    if (c->ld_reg == r) {
        c->ld_reg = 0; // the write in the delay slot wins over the load
    }
}

static inline void wr_delayed(Cpu* c, uint32_t r, uint32_t v) {
    if (c->ld_reg == r) {
        c->ld_reg = 0;
    }
    c->nld_reg = r;
    c->nld_val = v;
}

// The value lwl and lwr merge into: a pending load to the same register
// forwards its value on the R3000.
static inline uint32_t merge_base(Cpu* c, uint32_t r) { return (c->ld_reg == r && r != 0) ? c->ld_val : c->r[r]; }

#define STOP(code, arg)                                                                                                \
    do {                                                                                                               \
        c->stop_pc = pc;                                                                                               \
        c->stop_insn = insn;                                                                                           \
        c->stop_arg = (arg);                                                                                           \
        return (code);                                                                                                 \
    } while (0)

int cpu_run(Cpu* c, const uint32_t* stops, int nstops, uint64_t max_steps) {
    for (;;) {
        uint32_t pc = c->pc;
        uint32_t insn = 0;
        int i;

        for (i = 0; i < nstops; i++) {
            if (pc == stops[i]) {
                if (c->ld_reg) {
                    c->r[c->ld_reg] = c->ld_val;
                    c->ld_reg = 0;
                }
                c->r[0] = 0;
                STOP(STOP_RETURN, (uint32_t)i);
            }
        }
        if (pc & 3) {
            STOP(STOP_ADDRESS, pc);
        }
        if (c->stub_pending == 2) {
            c->stub_pending = 1; // the next instruction is still the call delay slot
        } else if (c->stub_pending && pc == c->stub_target) {
            int status;
            // A load in the call delay slot reaches the callee too.
            if (c->ld_reg) {
                c->r[c->ld_reg] = c->ld_val;
                c->ld_reg = 0;
            }
            uint32_t return_pc = c->r[c->stub_link];
            c->stub_pending = 0;
            status = c->stub_call(c, pc, 1, c->stub_context);
            if (status) {
                c->stop_pc = pc;
                return status;
            }
            c->pc = return_pc;
            c->npc = c->pc + 4;
            c->r[0] = 0;
            continue;
        }
        if ((pc < c->fn_start || pc >= c->fn_end) && (pc < c->call_lo || pc >= c->call_hi)) {
            STOP(STOP_LEFT, pc);
        }
        if (c->steps >= max_steps) {
            STOP(STOP_STEPS, 0);
        }
        {
            uint32_t* p = ps1_ptr(pc, 4);
            if (!p) {
                STOP(STOP_BUS, pc);
            }
            insn = *p;
        }
        c->steps++;
        if (c->cover && pc >= c->fn_start && pc < c->fn_end) {
            c->cover[(pc - c->fn_start) >> 2] = 1;
        }
        c->pc = c->npc;
        c->npc += 4;

        uint32_t op = insn >> 26;
        uint32_t rs = (insn >> 21) & 31;
        uint32_t rt = (insn >> 16) & 31;
        uint32_t rd = (insn >> 11) & 31;
        uint32_t sa = (insn >> 6) & 31;
        uint32_t fn = insn & 63;
        uint32_t imm = insn & 0xFFFF;
        uint32_t simm = (uint32_t)(int32_t)(int16_t)imm;
        uint32_t vs = c->r[rs];
        uint32_t vt = c->r[rt];
        uint32_t btarget = pc + 4 + (simm << 2);

        switch (op) {
        case 0x00: // SPECIAL
            switch (fn) {
            case 0x00:
                wr(c, rd, vt << sa);
                break;
            case 0x02:
                wr(c, rd, vt >> sa);
                break;
            case 0x03:
                wr(c, rd, (uint32_t)((int32_t)vt >> sa));
                break;
            case 0x04:
                wr(c, rd, vt << (vs & 31));
                break;
            case 0x06:
                wr(c, rd, vt >> (vs & 31));
                break;
            case 0x07:
                wr(c, rd, (uint32_t)((int32_t)vt >> (vs & 31)));
                break;
            case 0x08: // jr
                c->npc = vs;
                break;
            case 0x09: // jalr
                if (vs < c->call_lo || vs >= c->call_hi) {
                    if (!c->stub_call || !c->stub_call(c, vs, 0, c->stub_context)) {
                        STOP(STOP_CALL, vs);
                    }
                    c->stub_pending = 2;
                    c->stub_target = vs;
                    c->stub_link = rd ? rd : 31;
                }
                wr(c, rd, pc + 8);
                c->npc = vs;
                break;
            case 0x0C: // syscall
            case 0x0D: // break
                STOP(STOP_SYSCALL, 0);
            case 0x10:
                wr(c, rd, c->hi);
                break;
            case 0x11:
                c->hi = vs;
                break;
            case 0x12:
                wr(c, rd, c->lo);
                break;
            case 0x13:
                c->lo = vs;
                break;
            case 0x18: { // mult
                int64_t p = (int64_t)(int32_t)vs * (int64_t)(int32_t)vt;
                c->lo = (uint32_t)p;
                c->hi = (uint32_t)((uint64_t)p >> 32);
                break;
            }
            case 0x19: { // multu
                uint64_t p = (uint64_t)vs * (uint64_t)vt;
                c->lo = (uint32_t)p;
                c->hi = (uint32_t)(p >> 32);
                break;
            }
            case 0x1A: { // div: the R3000 results for a zero divisor and 0x80000000 / -1
                int32_t n = (int32_t)vs, d = (int32_t)vt;
                if (d == 0) {
                    c->lo = n >= 0 ? 0xFFFFFFFFU : 1U;
                    c->hi = vs;
                } else if (vs == 0x80000000U && vt == 0xFFFFFFFFU) {
                    c->lo = 0x80000000U;
                    c->hi = 0;
                } else {
                    c->lo = (uint32_t)(n / d);
                    c->hi = (uint32_t)(n % d);
                }
                break;
            }
            case 0x1B: // divu
                if (vt == 0) {
                    c->lo = 0xFFFFFFFFU;
                    c->hi = vs;
                } else {
                    c->lo = vs / vt;
                    c->hi = vs % vt;
                }
                break;
            case 0x20: { // add
                uint32_t r = vs + vt;
                if (((vs ^ r) & (vt ^ r)) & 0x80000000U) {
                    STOP(STOP_OVERFLOW, 0);
                }
                wr(c, rd, r);
                break;
            }
            case 0x21:
                wr(c, rd, vs + vt);
                break;
            case 0x22: { // sub
                uint32_t r = vs - vt;
                if (((vs ^ vt) & (vs ^ r)) & 0x80000000U) {
                    STOP(STOP_OVERFLOW, 0);
                }
                wr(c, rd, r);
                break;
            }
            case 0x23:
                wr(c, rd, vs - vt);
                break;
            case 0x24:
                wr(c, rd, vs & vt);
                break;
            case 0x25:
                wr(c, rd, vs | vt);
                break;
            case 0x26:
                wr(c, rd, vs ^ vt);
                break;
            case 0x27:
                wr(c, rd, ~(vs | vt));
                break;
            case 0x2A:
                wr(c, rd, (int32_t)vs < (int32_t)vt);
                break;
            case 0x2B:
                wr(c, rd, vs < vt);
                break;
            default:
                STOP(STOP_RESERVED, 0);
            }
            break;
        case 0x01: { // REGIMM: bit 0 of rt picks bgez, rt 0x10/0x11 links
            int take = (rt & 1) ? ((int32_t)vs >= 0) : ((int32_t)vs < 0);
            if ((rt & 0x1E) == 0x10) {
                if (take && (btarget < c->call_lo || btarget >= c->call_hi)) {
                    if (!c->stub_call || !c->stub_call(c, btarget, 0, c->stub_context)) {
                        STOP(STOP_CALL, btarget);
                    }
                    c->stub_pending = 2;
                    c->stub_target = btarget;
                    c->stub_link = 31;
                }
                wr(c, 31, pc + 8); // the R3000 links whether or not it branches
            }
            if (take) {
                c->npc = btarget;
            }
            break;
        }
        case 0x02: // j
            c->npc = ((pc + 4) & 0xF0000000U) | ((insn & 0x3FFFFFF) << 2);
            break;
        case 0x03: { // jal
            uint32_t target = ((pc + 4) & 0xF0000000U) | ((insn & 0x3FFFFFF) << 2);
            if (target < c->call_lo || target >= c->call_hi) {
                if (!c->stub_call || !c->stub_call(c, target, 0, c->stub_context)) {
                    STOP(STOP_CALL, target);
                }
                c->stub_pending = 2;
                c->stub_target = target;
                c->stub_link = 31;
            }
            wr(c, 31, pc + 8);
            c->npc = target;
            break;
        }
        case 0x04:
            if (vs == vt) {
                c->npc = btarget;
            }
            break;
        case 0x05:
            if (vs != vt) {
                c->npc = btarget;
            }
            break;
        case 0x06:
            if ((int32_t)vs <= 0) {
                c->npc = btarget;
            }
            break;
        case 0x07:
            if ((int32_t)vs > 0) {
                c->npc = btarget;
            }
            break;
        case 0x08: { // addi
            uint32_t r = vs + simm;
            if (((vs ^ r) & (simm ^ r)) & 0x80000000U) {
                STOP(STOP_OVERFLOW, 0);
            }
            wr(c, rt, r);
            break;
        }
        case 0x09:
            wr(c, rt, vs + simm);
            break;
        case 0x0A:
            wr(c, rt, (int32_t)vs < (int32_t)simm);
            break;
        case 0x0B:
            wr(c, rt, vs < simm);
            break;
        case 0x0C:
            wr(c, rt, vs & imm);
            break;
        case 0x0D:
            wr(c, rt, vs | imm);
            break;
        case 0x0E:
            wr(c, rt, vs ^ imm);
            break;
        case 0x0F:
            wr(c, rt, imm << 16);
            break;
        case 0x12: // COP2
            if (insn & (1U << 25)) {
                gte_command(insn & 0x1FFFFFF);
                break;
            }
            switch (rs) {
            case 0x00: // mfc2
                wr_delayed(c, rt, gte_data_read(rd));
                break;
            case 0x02: // cfc2
                wr_delayed(c, rt, gte_ctrl_read(rd));
                break;
            case 0x04: // mtc2
                gte_data_write(rd, vt);
                break;
            case 0x06: // ctc2
                gte_ctrl_write(rd, vt);
                break;
            default:
                STOP(STOP_RESERVED, 0);
            }
            break;
        case 0x20:
        case 0x21:
        case 0x23:
        case 0x24:
        case 0x25: { // lb lh lw lbu lhu
            uint32_t a = vs + simm;
            uint32_t sz = (op == 0x21 || op == 0x25) ? 2 : (op == 0x23) ? 4 : 1;
            void* p;
            uint32_t v;
            if (a & (sz - 1)) {
                STOP(STOP_ADDRESS, a);
            }
            p = ps1_ptr(a, sz);
            if (!p) {
                STOP(STOP_BUS, a);
            }
            switch (op) {
            case 0x20:
                v = (uint32_t)(int32_t)*(int8_t*)p;
                break;
            case 0x21:
                v = (uint32_t)(int32_t)*(int16_t*)p;
                break;
            case 0x23:
                v = *(uint32_t*)p;
                break;
            case 0x24:
                v = *(uint8_t*)p;
                break;
            default:
                v = *(uint16_t*)p;
                break;
            }
            wr_delayed(c, rt, v);
            break;
        }
        case 0x22:
        case 0x26: { // lwl lwr
            uint32_t a = vs + simm;
            uint32_t* p = ps1_ptr(a & ~3U, 4);
            uint32_t sh = (a & 3) * 8;
            uint32_t old = merge_base(c, rt);
            uint32_t m, v;
            if (!p) {
                STOP(STOP_BUS, a);
            }
            m = *p;
            if (op == 0x22) {
                v = (old & (0x00FFFFFFU >> sh)) | (m << (24 - sh));
            } else {
                v = (old & (0xFFFFFF00U << (24 - sh))) | (m >> sh);
            }
            wr_delayed(c, rt, v);
            break;
        }
        case 0x28:
        case 0x29:
        case 0x2B: { // sb sh sw
            uint32_t a = vs + simm;
            uint32_t sz = op == 0x28 ? 1 : op == 0x29 ? 2 : 4;
            void* p;
            if (a & (sz - 1)) {
                STOP(STOP_ADDRESS, a);
            }
            p = ps1_ptr(a, sz);
            if (!p) {
                STOP(STOP_BUS, a);
            }
            if (sz == 1) {
                *(uint8_t*)p = (uint8_t)vt;
            } else if (sz == 2) {
                *(uint16_t*)p = (uint16_t)vt;
            } else {
                *(uint32_t*)p = vt;
            }
            break;
        }
        case 0x2A:
        case 0x2E: { // swl swr
            uint32_t a = vs + simm;
            uint32_t* p = ps1_ptr(a & ~3U, 4);
            uint32_t sh = (a & 3) * 8;
            if (!p) {
                STOP(STOP_BUS, a);
            }
            if (op == 0x2A) {
                *p = (*p & (0xFFFFFF00U << sh)) | (vt >> (24 - sh));
            } else {
                *p = (*p & (0x00FFFFFFU >> (24 - sh))) | (vt << sh);
            }
            break;
        }
        case 0x32: { // lwc2
            uint32_t a = vs + simm;
            uint32_t* p;
            if (a & 3) {
                STOP(STOP_ADDRESS, a);
            }
            p = ps1_ptr(a, 4);
            if (!p) {
                STOP(STOP_BUS, a);
            }
            gte_data_write(rt, *p);
            break;
        }
        case 0x3A: { // swc2
            uint32_t a = vs + simm;
            uint32_t* p;
            if (a & 3) {
                STOP(STOP_ADDRESS, a);
            }
            p = ps1_ptr(a, 4);
            if (!p) {
                STOP(STOP_BUS, a);
            }
            *p = gte_data_read(rt);
            break;
        }
        default:
            STOP(STOP_RESERVED, 0);
        }

        // The previous instruction's load lands now; the current one's waits.
        if (c->ld_reg) {
            c->r[c->ld_reg] = c->ld_val;
        }
        c->ld_reg = c->nld_reg;
        c->ld_val = c->nld_val;
        c->nld_reg = 0;
        c->r[0] = 0;
    }
}
