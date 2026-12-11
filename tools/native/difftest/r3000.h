// A small R3000A interpreter for the differential test (tools/native/difftest).
//
// It runs one function of the original game at its PS1 address. The
// harness is a 32-bit program that maps PS1 RAM and the scratchpad at their
// PS1 addresses, so a PS1 address in the allowed ranges is a host pointer.
// COP2 goes to the PSY-Z GTE through gte_glue.c.
#ifndef DIFFTEST_R3000_H
#define DIFFTEST_R3000_H

#include <stdint.h>

enum {
    STOP_RETURN = 0, // pc reached one of the stop addresses
    STOP_OVERFLOW,   // add, addi or sub overflowed: the R3000 raises an exception
    STOP_ADDRESS,    // unaligned load, store or jump: address error exception
    STOP_BUS,        // an address outside RAM and the scratchpad
    STOP_CALL,       // a call outside [call_lo, call_hi) without a configured stub
    STOP_LEFT,       // pc left the function (and the call range) without reaching a stop
    STOP_RESERVED,   // an instruction this interpreter does not know
    STOP_SYSCALL,    // syscall or break
    STOP_STEPS,      // the step limit was reached
};

typedef struct Cpu Cpu;
struct Cpu {
    uint32_t r[32];
    uint32_t hi, lo;
    uint32_t pc, npc;
    // A load's value reaches its register one instruction late (load delay
    // slot). ld_* is the load of the previous instruction, nld_* the load of
    // the current one.
    uint32_t ld_reg, ld_val;
    uint32_t nld_reg, nld_val;
    uint64_t steps;
    // The function's own range. A pc outside it and outside the stop
    // addresses ends the run with STOP_LEFT.
    uint32_t fn_start, fn_end;
    // Calls into [call_lo, call_hi) run in the interpreter (the original
    // callee's bytes); other calls need a stub or stop. Empty by default.
    uint32_t call_lo, call_hi;
    // When set, one byte per instruction of the range: 1 once it ran.
    uint8_t* cover;
    // Where the run stopped and why.
    uint32_t stop_pc;  // pc of the instruction that stopped the run
    uint32_t stop_arg; // the address of a bad access, or the stop index
    uint32_t stop_insn;
    // Query (execute=0) before a call; execute after its delay slot and loads.
    int (*stub_call)(Cpu* cpu, uint32_t addr, int execute, void* context);
    void* stub_context;
    uint32_t stub_pending, stub_target, stub_link;
};

void cpu_reset(Cpu* c);
// Runs from c->pc until pc equals one of `stops`. Returns a STOP_* code. On
// STOP_RETURN, c->stop_arg is the index into `stops`.
int cpu_run(Cpu* c, const uint32_t* stops, int nstops, uint64_t max_steps);
const char* cpu_stop_name(int code);

// Translates a PS1 address to a host pointer, or NULL when it is outside
// RAM (2 MB, all three segments) and the scratchpad.
void* ps1_ptr(uint32_t addr, uint32_t size);

// gte_glue.c: COP2 as the R3000 sees it.
// Select native LZCS/LZCR for call effects and the post-call GTE snapshot.
// gte_load initializes both implementations and selects the interpreter.
void gte_native_mode(int native);
void GteNativeLoadLzcs(unsigned int value);
unsigned int GteNativeDataRead(unsigned int reg);
uint32_t gte_data_read(unsigned reg);
void gte_data_write(unsigned reg, uint32_t value);
uint32_t gte_ctrl_read(unsigned reg);
void gte_ctrl_write(unsigned reg, uint32_t value);
void gte_command(uint32_t cmd);
// The whole GTE state as the 64 registers read through COP2. gte_load writes
// it back without the side effects of a register write (no SXY FIFO push).
void gte_save(uint32_t regs[64]);
void gte_load(const uint32_t regs[64]);

#endif
