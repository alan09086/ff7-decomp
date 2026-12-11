// Case-scoped call recording, shared by the interpreter and native stubs.
#include "difftest.h"
#include <signal.h>
#include <stdio.h>
#include <string.h>

static CallState* g_native_calls;

void calls_reset(CallState* state, const Case* c, uint64_t seed, int native) {
    memset(state, 0, sizeof(*state));
    state->test = c;
    state->rng.s = seed;
    state->native = native;
    if (native) {
        g_native_calls = state;
    }
}

static const CallStub* find_stub(const CallState* state, uint32_t addr, const char* name) {
    unsigned i;
    for (i = 0; i < state->test->nstubs; i++) {
        const CallStub* stub = &state->test->stubs[i];
        if (name ? !strcmp(name, stub->name) : addr == stub->addr) {
            return stub;
        }
    }
    return NULL;
}

static int record_call(CallState* state, const CallStub* stub, const uint32_t* args, uint32_t ret[2]) {
    CallRecord* record;
    uint32_t effect_seed;
    unsigned i;
    if (stub->nargs > CALL_MAX_ARGS || state->count == CALL_MAX_RECORDS) {
        state->overflow = 1;
        return STOP_STEPS;
    }
    record = &state->records[state->count++];
    record->callee = stub->addr;
    record->nargs = stub->nargs;
    for (i = 0; i < stub->nargs; i++) {
        record->args[i] = args[i];
    }
    if (state->test->normalize_call) {
        state->test->normalize_call(stub->addr, record->args, state->native);
    }
    ret[0] = rng_u32(&state->rng);
    ret[1] = rng_u32(&state->rng);
    if (stub->return_mask) {
        ret[0] &= stub->return_mask;
    }
    ret[0] += (uint32_t)stub->return_bias;
    effect_seed = rng_u32(&state->rng);
    if (stub->effect) {
        stub->effect(args, effect_seed);
    }
    return 0;
}

int calls_interpret(Cpu* cpu, uint32_t addr, int execute, void* context) {
    CallState* state = context;
    const CallStub* stub = find_stub(state, addr, NULL);
    uint32_t args[CALL_MAX_ARGS] = {0}, ret[2];
    unsigned i;
    int status;
    if (!execute) {
        return stub != NULL;
    }
    if (!stub) {
        return STOP_CALL;
    }
    if (stub->nargs > CALL_MAX_ARGS) {
        state->overflow = 1;
        return STOP_STEPS;
    }
    for (i = 0; i < stub->nargs; i++) {
        if (i < 4) {
            args[i] = cpu->r[4 + i];
        } else {
            uint32_t addr_arg = cpu->r[29] + 0x10 + 4 * (i - 4);
            uint32_t* p = ps1_ptr(addr_arg, 4);
            if (addr_arg & 3) {
                cpu->stop_arg = addr_arg;
                return STOP_ADDRESS;
            }
            if (!p) {
                cpu->stop_arg = addr_arg;
                return STOP_BUS;
            }
            args[i] = *p;
        }
    }
    status = record_call(state, stub, args, ret);
    if (status) {
        return status;
    }
    // The ABI leaves these registers, HI and LO unspecified after a call.
    cpu->r[1] = rng_u32(&state->rng);
    for (i = 4; i <= 15; i++) {
        cpu->r[i] = rng_u32(&state->rng);
    }
    cpu->r[24] = rng_u32(&state->rng);
    cpu->r[25] = rng_u32(&state->rng);
    cpu->hi = rng_u32(&state->rng);
    cpu->lo = rng_u32(&state->rng);
    cpu->r[2] = ret[0];
    cpu->r[3] = stub->returns_v1 ? ret[1] : rng_u32(&state->rng);
    return 0;
}

uint64_t calls_native(const char* name, const uint32_t* args) {
    const CallStub* stub;
    uint32_t ret[2];
    unsigned i;
    if (!g_native_calls || !(stub = find_stub(g_native_calls, 0, name)) ||
        record_call(g_native_calls, stub, args, ret)) {
        raise(SIGILL); // the harness reports an unconfigured call as a failed native run
        return 0;
    }
    // Consume the interpreter's clobber stream too: subsequent returns agree.
    for (i = 0; i < 17 + !stub->returns_v1; i++) {
        rng_u32(&g_native_calls->rng);
    }
    return ret[0] | ((uint64_t)ret[1] << 32);
}

int calls_compare(const CallState* orig, const CallState* native, char* out, size_t outlen) {
    unsigned i, j, n = orig->count < native->count ? orig->count : native->count;
    if (orig->overflow || native->overflow) {
        snprintf(out, outlen, "call log overflow (limit %u)", CALL_MAX_RECORDS);
        return 1;
    }
    for (i = 0; i < n; i++) {
        const CallRecord* a = &orig->records[i];
        const CallRecord* b = &native->records[i];
        if (a->callee != b->callee || a->nargs != b->nargs) {
            snprintf(out, outlen, "call %u callee: original %08X/%u args, C %08X/%u args", i, a->callee, a->nargs,
                     b->callee, b->nargs);
            return 1;
        }
        for (j = 0; j < a->nargs; j++) {
            if (a->args[j] != b->args[j]) {
                snprintf(out, outlen, "call %u callee %08X arg %u: original %08X, C %08X", i, a->callee, j,
                         a->args[j], b->args[j]);
                return 1;
            }
        }
    }
    if (orig->count != native->count) {
        snprintf(out, outlen, "call %u missing: original count %u, C count %u (next callee %08X)", n, orig->count,
                 native->count, n < orig->count ? orig->records[n].callee : native->records[n].callee);
        return 1;
    }
    return 0;
}
