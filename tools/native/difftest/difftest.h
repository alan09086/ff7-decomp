// Shared types for the differential test harness (harness.c) and the
// per-function cases (cases.c).
#ifndef DIFFTEST_H
#define DIFFTEST_H

#include "r3000.h"
#include <stddef.h>
#include <stdint.h>

// PS1 RAM and the scratchpad, mapped at their PS1 addresses.
#define RAM_BASE 0x80000000U
#define RAM_SIZE 0x200000U
#define SPAD_BASE 0x1F800000U
#define SPAD_SIZE 0x400U
// The interpreter's stack. The native body runs on the host stack, so this
// range is left out of the RAM comparison.
#define GUEST_SP 0x801FFF00U
#define GUEST_STACK_LO 0x801FF000U
// Where the cases put the memory a function reads and writes.
#define TEST_AREA 0x80180000U
#define TEST_AREA_SIZE 0x60000U

// Return addresses the interpreter stops at. They are outside every mapped
// range, so no instruction can be fetched from them.
#define SENTINEL_RA 0x0BAD0000U
#define SENTINEL_AT 0x0BAD1000U

typedef struct {
    uint64_t s;
} Rng;

uint32_t rng_u32(Rng* r);
uint32_t rng_below(Rng* r, uint32_t n);              // 0 .. n-1
int32_t rng_range(Rng* r, int32_t lo, int32_t hi);   // lo .. hi
void rng_fill(Rng* r, uint32_t addr, uint32_t size); // random bytes at a PS1 address

// RAM as a byte array from RAM_BASE (the native result, after the native call)
uint8_t* g_ram_base(void);

typedef struct {
    int index; // the trial number: a case can enumerate edge values first
    uint32_t args[4];
    uint32_t aux[4]; // for the case: the native side's own buffers
    char desc[320];  // the inputs, for a FAIL line
} Trial;

enum {
    CMP_RET = 1,      // compare a return value
    CMP_GTE = 2,      // compare all 64 GTE registers
    MUTANT = 4,       // a wrong native call on purpose: -M expects it to FAIL
    CMP_GTE_CTRL = 8, // compare GTE control registers 0-30 only (matrices, vectors, offsets; not FLAG)
};

#define CALL_MAX_ARGS 12
#define CALL_MAX_RECORDS 4096

typedef struct {
    const char* name;
    uint32_t addr;
    unsigned nargs; // declared argument words; unused register slots are ignored
    int returns_v1;
    // Zero keeps the full seeded word; a mask restricts a return to a valid domain.
    uint32_t return_mask;
    void (*effect)(const uint32_t* args, uint32_t seed);
    int32_t return_bias; // added after masking, for signed return domains
} CallStub;

typedef struct {
    uint32_t callee, nargs, args[CALL_MAX_ARGS];
} CallRecord;

typedef struct Case Case;
struct Case {
    const char* name;    // printed, and matched by the command line
    const char* func;    // the function; the command line matches this too
    const char* overlay; // loaded at its vram start; "main" is always loaded
    uint32_t addr;
    uint32_t ninsn;
    uint32_t first_word; // the function's first instruction, as a check
    unsigned flags;
    int variant;
    void (*gen)(Rng* r, Trial* t, const Case* c);
    // Interpreter registers from the trial; NULL puts args in $a0-$a3.
    void (*setup)(Cpu* cpu, const Trial* t);
    // The interpreter's compared value; NULL takes $v0.
    uint32_t (*result)(const Cpu* cpu);
    // Calls the C body; returns the compared value (0 for void bodies).
    uint32_t (*native)(const Trial* t);
    const char* note;
    // Optional: compares what the two sides lay out differently (GPU packets,
    // ordering tables), then makes those ranges equal in `orig` (the
    // original's RAM) and in RAM (the native result), so the byte compare
    // checks everything else. Returns 1 with the difference in `out`.
    int (*check)(const Trial* t, uint32_t ret_orig, uint32_t ret_nat, uint8_t* orig, char* out, size_t outlen);
    // Optional: calls into [call_lo, call_hi) run the original callee too.
    uint32_t call_lo, call_hi;
    const CallStub* stubs;
    unsigned nstubs;
    // Canonicalize layout-dependent pointer arguments before recording them.
    void (*normalize_call)(uint32_t callee, uint32_t* args, int native);
};

typedef struct {
    const Case* test;
    Rng rng;
    unsigned count;
    int native, overflow;
    CallRecord records[CALL_MAX_RECORDS];
} CallState;

void calls_reset(CallState* state, const Case* c, uint64_t seed, int native);
int calls_interpret(Cpu* cpu, uint32_t addr, int execute, void* context);
uint64_t calls_native(const char* name, const uint32_t* args);
int calls_compare(const CallState* orig, const CallState* native, char* out, size_t outlen);

typedef struct {
    const char* name;
    const char* file; // under the build directory
    uint32_t vram;
    uint32_t offset; // file offset of the first byte (0x800 for a PS-X EXE)
} Overlay;

extern const Case g_cases[];
extern const int g_ncases;
extern const Overlay g_overlays[];
extern const int g_noverlays;

// Fills all 64 GTE registers with random values (an edge-biased mix).
void gen_gte_random(Rng* r);
int16_t edge16(Rng* r);

int selftest(void); // selftest.c

// gte_glue.c, which sees the PSY-Z headers: native primitive sizes
extern const uint32_t g_native_poly_ft4_size;
extern const uint32_t g_native_poly_gt3_size;
extern const uint32_t g_native_poly_ft3_size;
extern const uint32_t g_native_field_packet_sizes[8];

#endif
